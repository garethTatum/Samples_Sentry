#include "devices/turret/turret_pan.h"
#include "utility/math.h"
#include <stdio.h>

void Turret_pan_init(Turret_pan *tp) {
    Gpio_pin gp1 = { P3_12 };
    Gpio_pin gp2 = { P3_13 };
    Hbridge_motor_init(&tp->hm, gp1, gp2, CCU40, CCU40_CC41, 1124, 0);
    tp->adc_channel = 0;
    tp->speed = 0;
    tp->mode = VELOCITY;
    init_pid(&tp->pid, 10.0, 0.5, 0.5, 900, 650);
}

void Turret_pan_set_speed(Turret_pan *tp, const int16_t speed) {
    tp->speed = speed;
}

int16_t Turret_pan_get_position(Turret_pan *tp) {
    XMC_VADC_GROUP_ScanTriggerConversion(VADC_G1);
    uint16_t raw_position = XMC_VADC_GROUP_GetResult(VADC_G1, tp->adc_channel);
    int16_t mapped_position = signed_map16((int16_t)raw_position, RIGHT_PAN, LEFT_PAN, -100, 100);
    int16_t clamped = signed_clamp16(mapped_position, -100, 100);
    return clamped;
}

void Turret_pan_set_position(Turret_pan *tp, const int16_t position) {
    tp->mode = POSITION;
    tp->desired_position = position;
    reset_pid(&tp->pid);
}

void Turret_pan_tick(Turret_pan *tp) {
    // Get the current position
    int16_t mapped_position = Turret_pan_get_position(tp);

    switch (tp->mode) {
        case VELOCITY:
            printf("PAN Velocity mode\n");
            if ((mapped_position >  100 - PAN_BOUNDS && tp->speed > 0)
              ||(mapped_position < -100 + PAN_BOUNDS && tp->speed < 0)) {
                tp->speed = 0;
            }

            printf("Commanding PAN speed: %d\n", tp->speed);
            // Update the speed respecting the bounds check
            Hbridge_motor_set_speed(&tp->hm, tp->speed);
        break;

        case POSITION:
            // Fun pid logic
            double error =(double)mapped_position - tp->desired_position;
            int16_t pid_value = (int16_t)get_pid_value(&tp->pid, error);
            // printf("PAN mapped position: %f, pid: %d\n", error, pid_value);
            printf("PAN Position mode, error: %f, pid: %d\n", error, pid_value);
            Hbridge_motor_set_speed(&tp->hm, -pid_value);
        break;
    }
}
