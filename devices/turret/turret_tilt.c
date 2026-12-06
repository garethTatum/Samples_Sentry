#include "devices/turret/turret_tilt.h"
#include "utility/math.h"

#include <stdio.h>

void Turret_tilt_init(Turret_tilt *tt) {
    // Gpio_pin gp1 = { P0_12 };
    // Gpio_pin gp2 = { P3_11 };
    
    Gpio_pin gp1 = { P3_11 };
    Gpio_pin gp2 = { P0_12 };
    Hbridge_motor_init(&tt->hm, gp1, gp2, CCU40, CCU40_CC40, 1124, 0);
    tt->adc_channel = 1;
    tt->speed = 0;
    tt->mode = VELOCITY;
}

void Turret_tilt_set_speed(Turret_tilt *tt, const int16_t speed) {
    tt->mode = VELOCITY;
    tt->speed = speed;
}

// Returns a number between -100 to 100
int16_t Turret_tilt_get_position(Turret_tilt *tt) {
    XMC_VADC_GROUP_ScanTriggerConversion(VADC_G1); 
    uint16_t raw_position = XMC_VADC_GROUP_GetResult(VADC_G1, tt->adc_channel);
    int16_t mapped_position = signed_map16((int16_t)raw_position, DOWN_TILT, UP_TILT, -100, 100);
    int16_t clamped = signed_clamp16(mapped_position, -100, 100);
    return clamped;
}


void Turret_tilt_set_position(Turret_tilt *tt, const int16_t position) {
    tt->mode = POSITION;
    tt->desired_position = position;
}

void Turret_tilt_tick(Turret_tilt *tt) {
    // Get the current position
    int16_t mapped_position = Turret_tilt_get_position(tt);

    switch (tt->mode) {
        case VELOCITY:
            if ((mapped_position >  100 - TILT_BOUNDS && tt->speed > 0)
              ||(mapped_position < -100 + TILT_BOUNDS && tt->speed < 0)) {
                tt->speed = 0;
            }

            // Update the speed respecting the bounds check
            Hbridge_motor_set_speed(&tt->hm, tt->speed);
        break;

        case POSITION:
            // Fun pid logic
        break;
    }
}
