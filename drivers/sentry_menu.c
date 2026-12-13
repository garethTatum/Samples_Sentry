#include "drivers/sentry_menu.h"

#include "drivers/automatic_driver.h"
#include "drivers/manual_driver.h"
#include "drivers/ps2_telemetry.h"
#include "drivers/robot_telemetry.h"
#include "drivers/servo_drivers.h"
#include "drivers/testing_leaderboard.h"
#include "utility/serial_protocol.h"

typedef enum {
    PAGE_HOME,
    PAGE_TELEMETRY,
    PAGE_MANUAL,
    PAGE_AUTO,
    PAGE_GAME1,
    PAGE_GAME2,
    PAGE_GAME3,
    PAGE_LEADERBOARD,
    PAGE_COUNT
} Sentry_page;

typedef struct {
    Sentry_page page;
    Sentry_page selected;
    PS2_button_set previous_buttons;
} Sentry_menu;

static const char *const page_names[PAGE_COUNT] = {
    [PAGE_HOME] = "home",
    [PAGE_TELEMETRY] = "telemetry",
    [PAGE_MANUAL] = "manual",
    [PAGE_AUTO] = "auto",
    [PAGE_GAME1] = "game1",
    [PAGE_GAME2] = "game2",
    [PAGE_GAME3] = "game3",
    [PAGE_LEADERBOARD] = "leaderboard",
};

static unsigned int game_number(Sentry_page page)
{
    if (page == PAGE_GAME1) return 1;
    if (page == PAGE_GAME2) return 2;
    if (page == PAGE_GAME3) return 3;
    return 0;
}

static void update_menu(Sentry_menu *menu, PS2_button_set buttons)
{
    PS2_button_set pressed = buttons & ~menu->previous_buttons;
    menu->previous_buttons = buttons;

    const unsigned int active_game = game_number(menu->page);
    if (menu->page != PAGE_HOME) {
        if (PS2_button_includes(&pressed, CIRCLE)) {
            menu->page = PAGE_HOME;
        } else if (active_game != 0 && PS2_button_includes(&pressed, SELECT)) {
            menu->page = PAGE_LEADERBOARD;
            Testing_leaderboard_finish_game(active_game);
        } else if (menu->page == PAGE_LEADERBOARD) {
            Testing_leaderboard_handle(pressed);
        }
        return;
    }

    bool left = PS2_button_includes(&pressed, LEFT);
    bool right = PS2_button_includes(&pressed, RIGHT);
    if (left && !right) {
        menu->selected = menu->selected == PAGE_TELEMETRY ? PAGE_LEADERBOARD : menu->selected - 1;
    } else if (right && !left) {
        menu->selected = menu->selected == PAGE_LEADERBOARD ? PAGE_TELEMETRY : menu->selected + 1;
    }
    if (PS2_button_includes(&pressed, X)) {
        menu->page = menu->selected;
        if (menu->page == PAGE_LEADERBOARD) Testing_leaderboard_enter();
    }
}

enum { LED_PULSE_MS = 320, LED_PULSE_INTENSITY = 1000, LED_HOLD_INTENSITY = 1000 };

static Robot_arm_led *volatile pulsing_led;
static volatile uint32_t pulse_started_ms;
static volatile bool trigger_held;

void vl53_platform_tick_hook(uint32_t now_ms)
{
    if (pulsing_led && now_ms - pulse_started_ms >= LED_PULSE_MS) {
        Robot_arm_led_intensity(pulsing_led, trigger_held ? LED_HOLD_INTENSITY : 0);
        pulsing_led = NULL;
    }
}

static void update_led_controls(Robot_arm_led *led, VL53LX_Dev_t *timebase,
                                bool enabled, bool hold, bool pulse_pressed)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    bool hold_changed = hold != trigger_held;
    trigger_held = hold;

    if (!enabled && pulsing_led) {
        pulsing_led = NULL;
        Robot_arm_led_intensity(led, 0);
    } else if (pulse_pressed) {
        uint32_t now_ms;
        VL53LX_GetTickCount(timebase, &now_ms);
        pulse_started_ms = now_ms;
        pulsing_led = led;
        Robot_arm_led_intensity(led, LED_PULSE_INTENSITY);
    } else if (!pulsing_led && hold_changed) {
        Robot_arm_led_intensity(led, hold ? LED_HOLD_INTENSITY : 0);
    }

    __set_PRIMASK(primask);
}

static void idle_arm(Robot_arm *arm)
{
    Robot_arm_pan_set_speed(&arm->tp, 0);
    Robot_arm_tilt_set_speed(&arm->tt, 0);
    Robot_arm_tick(arm);
}

int Sentry_menu_run(void)
{
    // Initialize board configuration
    cy_rslt_t result;
    result = cybsp_init();
    if (result != CY_RSLT_SUCCESS) CY_ASSERT(0);

    // ====== Initialize components ======
    // PS2 Controller
    PS2 ps2;
    Gpio_pin chip_select;
    chip_select.port = XMC_GPIO_PORT0;
    chip_select.pin  = 2;
    ps2_init(&ps2, SPI0_HW, chip_select);

    // Robot_arm
    Robot_arm robot_arm;
    Robot_arm_init(&robot_arm);
    // PID (for auto mode)
    pid_constants pixy_tilt_pid, pixy_pan_pid;

    init_pid(&pixy_tilt_pid, "Pixy Tilt PID", 0.8, 0, 0.10, 1000, 50, 800);
    init_pid(&pixy_pan_pid,  "Pixy Pan PID", 1.5, 0.3, 0.2, 1000, 100, 675);
    
    // Pixycam
    Uart uart_ch2_0;
    Uart_init(&uart_ch2_0, XMC_USIC2_CH0);
    Pixy2 pixy2;
    Pixy2_init(&pixy2, &uart_ch2_0);
    if (Pixy2_is_live(&pixy2) == PIXY_TIMEDOUT) {
        LOG_ERROR("Pixycam timed out\n");
    }

    Pixycam_version pixy_ver;
    Pixy2_result ver_res = Pixy2_get_version(&pixy2, &pixy_ver);
    if (ver_res == PIXY_OK) {
        Pixycam_version_print(&pixy_ver);
    } else {
        LOG_WARN("Couldn't fetch version\n");
    }

    // Menu
    Sentry_menu menu = { .page = PAGE_HOME, .selected = PAGE_TELEMETRY };

    // Servo and ToF
    static VL53LX_Dev_t              vl53_dev;        // static/global, the struct is large
    static VL53LX_MultiRangingData_t ranging;

    TOF_Init(&vl53_dev, 0x29);
    Servo_Init(&tof_servo, CCU42, CCU42_CC42, 44999, 1350, 5400);

    Servo_SetAngle(&tof_servo, 90);
    int mm;
    bool down = false;
    uint16_t CR_val = 90;
    int i = 0;
    int min_distance = 3000;
    int min_angle = 0;
    bool increment = false;
    int16_t pan_target = 0;
    char state = 't'; 
    bool moving_to_target = false;
    //Sentry_page previous_page = PAGE_HOME;

    bool r1_was_down = false;
    uint32_t game_phase_sequence = 0;
    while (1) {
        LOG("\033[2J\033[H\n");

        // Poll the sticks
        PS2_poll poll = { .sticks = { {128, 128}, {128, 128} } };
        PS2_result poll_status = ps2_send_controller_poll(&ps2, &poll);

        const unsigned int previous_game = game_number(menu.page);
        // Update the menu if o or x is pressed
        if (poll_status == PS2_SUCCESS) {
            update_menu(&menu, poll.buttons);
        }

        // Update the telemetry
        const unsigned int active_game = game_number(menu.page);
        if ((active_game == 2 || active_game == 3) && active_game != previous_game) {
            const char *fields = active_game == 2 ? ",\"game\":2,\"phase\":\"playing\""
                                                  : ",\"game\":3,\"phase\":\"playing\"";
            Serial_protocol_send("game_phase", ++game_phase_sequence, fields);
        }
        bool led_enabled = poll_status == PS2_SUCCESS
            && (menu.page == PAGE_MANUAL || menu.page == PAGE_AUTO || active_game != 0);
        bool r1_down = PS2_button_includes(&poll.buttons, R1);
        bool r2_down = PS2_button_includes(&poll.buttons, R2);
        update_led_controls(&robot_arm.ts, &vl53_dev, led_enabled, led_enabled && active_game == 0 && r2_down,
                            led_enabled && r1_down && !r1_was_down);
        if (poll_status == PS2_SUCCESS) r1_was_down = r1_down;

        if (previous_game != 0 && (active_game != previous_game || poll_status != PS2_SUCCESS)) {
            idle_arm(&robot_arm);
        }

        PS2_telemetry_update(poll_status, &poll);
        if (menu.page == PAGE_LEADERBOARD) Testing_leaderboard_send();

        // Pixycam value
        Pixycam_block block;
        uint8_t blocks_written = 0;
        Pixy2_result camera_result = PIXY_ERROR;

        // Get ToF Measurement
        VL53LX_Error e = TOF_TakeMeasurement(&vl53_dev, &ranging);
        if (e != VL53LX_ERROR_NONE) {
            TOF_Reset(&vl53_dev); // Reset the ToF because otherwise it keeps outputting stale data
        }
        for (int i = 0; e == VL53LX_ERROR_NONE && i < ranging.NumberOfObjectsFound; i++) {
            // LOG_DEBUG("no error\n");
            if (ranging.RangeData[i].RangeStatus == 0) {   // 0 = valid
                mm = ranging.RangeData[i].RangeMilliMeter;
                LOG_DEBUG("obj %d: %d mm\n", i, mm);
                if (mm < min_distance) {
                    min_distance = mm;
                    min_angle = Servo_GetAngle(&tof_servo);
                }
            }
        }

        // If we are in manual mode
        if (poll_status == PS2_SUCCESS) {
            switch (menu.page) {
                case PAGE_GAME1:
                case PAGE_GAME2:
                case PAGE_GAME3:
                    manual(&poll, &robot_arm);
                    break;
                case PAGE_MANUAL: {
                    if (PS2_button_includes(&poll.buttons, L2)) { // Auto-aim
                        camera_result = automatic(&robot_arm, &pixy2, &pixy_tilt_pid, &pixy_pan_pid,
                                            &block, &blocks_written);
                    } else {
                        manual(&poll, &robot_arm);
                    }
                    break;
                }
                case PAGE_AUTO: {
                    LOG_DEBUG("state: %c\n", state);
                    if (state == 't') {
                        if (moving_to_target) {
                            int16_t position = Robot_arm_pan_get_position(&robot_arm.tp);
                            int16_t error = position - pan_target;
                            if (error >= -10 && error <= 10) {
                                Robot_arm_pan_set_speed(&robot_arm.tp, 0);
                                moving_to_target = false;
                                state = 'p';
                            }
                        } else {
                            if (increment) {
                                Servo_SetAngle(&tof_servo, CR_val);
                                // LOG_DEBUG("Servo angle: %d\n", Servo_GetAngle(&tof_servo));
                                if (down) {
                                    CR_val = 135 - 10 * i;
                                } else {
                                    CR_val = 45 + 10 * i;
                                }
                                i++;
                                if (i == 10) {
                                    down = !down;
                                    i = 0;
                                    if (down) {
                                        if (min_distance != 3000) {
                                            // LOG_DEBUG("Closest target is %dmm away at angle %d degrees\n", min_distance, min_angle);
                                            pan_target = 2 * (min_angle - 90);
                                            if (pan_target > 100) pan_target = 100;
                                            if (pan_target < -100) pan_target = -100;
                                            Robot_arm_pan_set_position(&robot_arm.tp, pan_target);
                                            moving_to_target = true;
                                        } else {
                                            // LOG_DEBUG("No target detected\n");
                                        }
                                        min_distance = 3000;
                                    }
                                }
                            }
                            increment = !increment;
                        }
                        Robot_arm_tick(&robot_arm);
                    } else if (state == 'p') {
                        camera_result = automatic(&robot_arm, &pixy2, &pixy_tilt_pid, &pixy_pan_pid,
                                            &block, &blocks_written);
                        if (camera_result == PIXY_OK && blocks_written < 1) {
                            // Reset state for tracking mode
                            state = 't';
                            min_distance = 3000;
                            down = false;
                            i = 0;
                            increment = false;
                            CR_val = 90;

                            // Set the tilt to neutral
                            Robot_arm_tilt_set_position(&robot_arm.tt, -60);
                            Robot_arm_tick(&robot_arm);
                        } else if (camera_result != PIXY_OK) {
                            idle_arm(&robot_arm);
                        }
                    }
                    break;
                }
                default: {
                    idle_arm(&robot_arm);
                    break;
                }
            }
        }


        Robot_telemetry_update(page_names[menu.page], page_names[menu.selected], &robot_arm,
            camera_result, camera_result == PIXY_OK && blocks_written > 0 ? &block : NULL);

        // 20Hz refresh rate
        XMC_Delay(50);
    }
}
