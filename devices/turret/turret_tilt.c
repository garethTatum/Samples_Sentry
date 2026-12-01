#include "devices/turret/turret_tilt.h"

void Turret_tilt_init(Turret_tilt *tt) {
    Gpio_pin gp1 = { P3_12 };
    Gpio_pin gp2 = { P3_13 };
    Hbridge_motor_init(&tt->hm, gp1, gp2, CCU40, CCU40_CC40, 1124, 0);
    tt->adc_channel = 1;
    tt->speed = 0;
}

void Turret_tilt_set_speed(Turret_tilt *tt, const int16_t speed) {
    tt->speed = speed;
    Hbridge_motor_set_speed(&tt->hm, speed);
}


int Turret_tilt_get_position(Turret_tilt *tt) {
    XMC_VADC_GROUP_ScanTriggerConversion(VADC_G0);
    return XMC_VADC_GROUP_GetResult(VADC_G0, tt->adc_channel);
}