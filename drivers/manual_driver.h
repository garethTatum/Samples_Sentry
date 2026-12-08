#ifndef DRIVERS_MANUAL_H
#define DRIVERS_MANUAL_H

#include "cybsp.h"
#include "cy_utils.h"
#include "utility/log.h"
#include "devices/ps2/ps2.h"
#include "devices/robot_arm/robot_arm.h"

static void manual(PS2_poll * ps2_result, Robot_arm * robot_arm) {
    const int16_t speed = 1000;
    const uint16_t intensity = 700;

    int16_t pan = 0;
    int16_t tilt = 0;
    uint16_t shoot = 0;

    // Up
    if (ps2_result->sticks.right_stick.y_direction < 128) {
        LOG_DEBUG("  Moving the robot_arm up.\n");
        tilt = speed;
    }
    // Down
    else if (ps2_result->sticks.right_stick.y_direction > 128) {
        LOG_DEBUG("  Moving the robot_arm down.\n");
        tilt = -speed;
    }
    // Left
    if (ps2_result->sticks.left_stick.x_direction < 128) {
        LOG_DEBUG("  Moving the robot_arm left.\n");
        pan = speed;
    }
    // Right
    else if (ps2_result->sticks.left_stick.x_direction > 128) {
        LOG_DEBUG("  Moving the robot_arm right.\n");
        pan = -speed;
    }

    // Shoot
    if (PS2_button_includes(&(ps2_result->buttons), R2)) {
        shoot = intensity;
    }
   
    
    LOG_DEBUG("Setting the pan to %d\n", pan);
    Robot_arm_pan_set_speed(&(robot_arm->tp), pan);

    LOG_DEBUG("Setting the tilt to %d\n", tilt);
    Robot_arm_tilt_set_speed(&(robot_arm->tt), tilt);
    
    Robot_arm_led_intensity(&(robot_arm->ts), shoot);
    LOG_DEBUG("Pan position: %d\n", Robot_arm_pan_get_position(&(robot_arm->tp)));
    LOG_DEBUG("Tilt position: %d\n", Robot_arm_tilt_get_position(&(robot_arm->tt)));

    Robot_arm_tick(robot_arm);
}

#endif // DRIVERS_MANUAL_H