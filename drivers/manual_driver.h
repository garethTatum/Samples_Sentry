#ifndef DRIVERS_MANUAL_H
#define DRIVERS_MANUAL_H

#include "cybsp.h"
#include "cy_utils.h"
#include "utility/printf.h"
#include <stdio.h>
#include "devices/ps2/ps2.h"
#include "devices/turret/turret.h"

static void manual(PS2_poll * ps2_result, Turret * turret) {
    const int16_t speed = 1000;
    const uint16_t shoot_speed = 700;

    int16_t pan = 0;
    int16_t tilt = 0;
    uint16_t shoot = 0;

    // Up
    if (ps2_result->sticks.left_stick.y_direction < 128) {
        puts("  Moving the turret up.");
        tilt = speed;
    }
    // Down
    else if (ps2_result->sticks.left_stick.y_direction > 128) {
        puts("  Moving the turret down.");
        tilt = -speed;
    }
    // Left
    if (ps2_result->sticks.right_stick.x_direction < 128) {
        puts("  Moving the turret left.");
        pan = speed;
    }
    // Right
    else if (ps2_result->sticks.right_stick.x_direction > 128) {
        puts("  Moving the turret right.");
        pan = -speed;
    }

    // Shoot
    if (PS2_button_includes(&(ps2_result->buttons), R2)) {
        shoot = shoot_speed;
    }
   
    
    printf("Setting the pan to %d\n", pan);
    Turret_pan_set_speed(&(turret->tp), pan);

    printf("Setting the tilt to %d\n", tilt);
    Turret_tilt_set_speed(&(turret->tt), tilt);
    
    Turret_shooter_shoot(&(turret->ts), shoot);
    printf("Pan position: %d\n", Turret_pan_get_position(&(turret->tp)));
    printf("Tilt position: %d\n", Turret_tilt_get_position(&(turret->tt)));

    Turret_tick(turret);
}

#endif // DRIVERS_MANUAL_H