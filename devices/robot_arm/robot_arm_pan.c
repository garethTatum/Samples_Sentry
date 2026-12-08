#include "devices/robot_arm/robot_arm_pan.h"
#include "utility/math.h"
#include "utility/log.h"

void Robot_arm_pan_init(Robot_arm_pan *tp) {
    Gpio_pin gp1 = { P3_12 };
    Gpio_pin gp2 = { P3_13 };
    Hbridge_motor_init(&tp->hm, gp1, gp2, CCU40, CCU40_CC41, 1124, 0);
    tp->adc_channel = 0;
    tp->raw_position = 0;
    tp->position = 0;
    tp->speed = 0;
    tp->mode = VELOCITY;
    init_pid(&tp->pid, "Potentiometer Arm Pan", 10.0, 0.5, 0.5, 900, 50, 650);
}

void Robot_arm_pan_set_speed(Robot_arm_pan *tp, const int16_t speed) {
    tp->mode = VELOCITY;
    tp->speed = speed;
}

int16_t Robot_arm_pan_get_position(Robot_arm_pan *tp) {
    XMC_VADC_GROUP_ScanTriggerConversion(VADC_G1);
    tp->raw_position = XMC_VADC_GROUP_GetResult(VADC_G1, tp->adc_channel);
    int16_t mapped_position = signed_map16((int16_t)tp->raw_position, RIGHT_PAN, LEFT_PAN, -100, 100);
    tp->position = signed_clamp16(mapped_position, -100, 100);
    return tp->position;
}

void Robot_arm_pan_set_position(Robot_arm_pan *tp, const int16_t position) {
    tp->mode = POSITION;
    tp->desired_position = position;
    reset_pid(&tp->pid);
}

void Robot_arm_pan_tick(Robot_arm_pan *tp) {
    // Get the current position
    int16_t mapped_position = Robot_arm_pan_get_position(tp);

    switch (tp->mode) {
        case VELOCITY:
            LOG_DEBUG("Desired speed is %d\n", tp->speed);
            if ((mapped_position >  100 - PAN_BOUNDS && tp->speed > 0)
              ||(mapped_position < -100 + PAN_BOUNDS && tp->speed < 0)) {
                tp->speed = 0;
            }

            LOG_DEBUG("Supplied speed is %d\n", tp->speed);
            // Update the speed respecting the bounds check
            Hbridge_motor_set_speed(&tp->hm, tp->speed);
        break;

        case POSITION:
            // Fun pid logic
            double error =(double)mapped_position - tp->desired_position;
            int16_t pid_value = (int16_t)get_pid_value(&tp->pid, error);
            // LOG_DEBUG("PAN mapped position: %f, pid: %d\n", error, pid_value);
            Hbridge_motor_set_speed(&tp->hm, -pid_value);
        break;
    }
}
