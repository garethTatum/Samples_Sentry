#include "drivers/sentry_menu.h"

#include "drivers/automatic_driver.h"
#include "drivers/manual_driver.h"
#include "drivers/ps2_telemetry.h"
#include "drivers/robot_telemetry.h"

typedef enum {
    PAGE_HOME,
    PAGE_TELEMETRY,
    PAGE_MANUAL,
    PAGE_AUTO,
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
};

static void update_menu(Sentry_menu *menu, PS2_button_set buttons)
{
    PS2_button_set pressed = buttons & ~menu->previous_buttons;
    menu->previous_buttons = buttons;

    if (menu->page != PAGE_HOME) {
        if (PS2_button_includes(&pressed, CIRCLE)) {
            menu->page = PAGE_HOME;
        }
        return;
    }

    bool up = PS2_button_includes(&pressed, UP);
    bool down = PS2_button_includes(&pressed, DOWN);
    if (up && !down) {
        menu->selected = menu->selected == PAGE_TELEMETRY ? PAGE_AUTO : menu->selected - 1;
    } else if (down && !up) {
        menu->selected = menu->selected == PAGE_AUTO ? PAGE_TELEMETRY : menu->selected + 1;
    }
    if (PS2_button_includes(&pressed, X)) {
        menu->page = menu->selected;
    }
}

static void idle_arm(Robot_arm *arm)
{
    Robot_arm_pan_set_speed(&arm->tp, 0);
    Robot_arm_tilt_set_speed(&arm->tt, 0);
    Robot_arm_led_intensity(&arm->ts, 0);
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
    pid_constants tilt_pid, pan_pid;

    init_pid(&tilt_pid, 2.5, 0.01, 0, 1000, 700);
    init_pid(&pan_pid, 3, 0, 0, 1000, 600);
    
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

    Sentry_menu menu = { .page = PAGE_HOME, .selected = PAGE_TELEMETRY };

    while (1) {
        PS2_poll poll = { .sticks = { {128, 128}, {128, 128} } };
        PS2_result poll_status = ps2_send_controller_poll(&ps2, &poll);
        if (poll_status == PS2_SUCCESS) {
            update_menu(&menu, poll.buttons);
        }
        PS2_telemetry_update(poll_status, &poll);

        Pixycam_block block;
        uint8_t blocks_written = 0;
        Pixy2_result camera_result = PIXY_ERROR;
        if (poll_status == PS2_SUCCESS && menu.page == PAGE_MANUAL) {
            manual(&poll, &robot_arm);
        } else if (poll_status == PS2_SUCCESS && menu.page == PAGE_AUTO) {
            camera_result = automatic(&poll, &robot_arm, &pixy2, &tilt_pid, &pan_pid,
                                      &block, &blocks_written);
        } else {
            idle_arm(&robot_arm);
        }

        Robot_telemetry_update(page_names[menu.page], page_names[menu.selected], &robot_arm,
            camera_result, camera_result == PIXY_OK && blocks_written > 0 ? &block : NULL);
        XMC_Delay(50);
    }
}
