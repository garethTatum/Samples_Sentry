#ifndef DRIVERS_MANUAL_H
#define DRIVERS_MANUAL_H

#include "cybsp.h"
#include "cy_utils.h"
#include "utility/printf.h"
#include <stdio.h>
#include "devices/ps2/ps2.h"
#include "devices/robot_arm/robot_arm.h"

static void manual(PS2_poll * ps2_result, Robot_arm * robot_arm) {
    const int16_t speed = 1000;
    const uint16_t intensity = 700;

    int16_t pan = 0;
    int16_t tilt = 0;
    uint16_t shoot = 0;

    // Up
    if (ps2_result->sticks.left_stick.y_direction < 128) {
        puts("  Moving the robot_arm up.");
        tilt = speed;
    }
    // Down
    else if (ps2_result->sticks.left_stick.y_direction > 128) {
        puts("  Moving the robot_arm down.");
        tilt = -speed;
    }
    // Left
    if (ps2_result->sticks.right_stick.x_direction < 128) {
        puts("  Moving the robot_arm left.");
        pan = speed;
    }
    // Right
    else if (ps2_result->sticks.right_stick.x_direction > 128) {
        puts("  Moving the robot_arm right.");
        pan = -speed;
    }

    // Shoot
    if (PS2_button_includes(&(ps2_result->buttons), R2)) {
        shoot = intensity;
    }
   
    
    printf("Setting the pan to %d\n", pan);
    Robot_arm_pan_set_speed(&(robot_arm->tp), pan);

    printf("Setting the tilt to %d\n", tilt);
    Robot_arm_tilt_set_speed(&(robot_arm->tt), tilt);
    
    Robot_arm_led_intensity(&(robot_arm->ts), shoot);
    printf("Pan position: %d\n", Robot_arm_pan_get_position(&(robot_arm->tp)));
    printf("Tilt position: %d\n", Robot_arm_tilt_get_position(&(robot_arm->tt)));

    Robot_arm_tick(robot_arm);
}

#endif // DRIVERS_MANUAL_H