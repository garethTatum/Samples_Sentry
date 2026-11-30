#include "devices/turret/turret_pan.h"

void Turret_pan_init(Turret_pan *tp) {
    Gpio_pin gp1 = { P0_12 };
    Gpio_pin gp2 = { P3_11 };
    Hbridge_motor_init(&tp->hm, gp1, gp2, CCU40, CCU40_CC41, 1124, 0);
    tp->speed = 0;
}

void Turret_pan_set_speed(Turret_pan *tp, const int16_t speed) {
    tp->speed = speed;
    Hbridge_motor_set_speed(&tp->hm, speed);
}