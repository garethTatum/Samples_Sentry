#ifndef DRIVERS_AUTOMATIC_H
#define DRIVERS_AUTOMATIC_H

#include "cybsp.h"
#include "cy_utils.h"
#include "utility/printf.h"
#include "utility/uart.h"
#include "utility/math.h"
#include <stdio.h>
#include "devices/ps2/ps2.h"
#include "devices/robot_arm/robot_arm.h"
#include "devices/pixycam/pixycam.h"

static void automatic(PS2_poll * ps2_result, Robot_arm * robot_arm, Pixy2 * pixy2, pid_constants * tilt_pid, pid_constants * pan_pid) {
    printf("\033[2J\033[H");
    const uint16_t intensity = 700;
    if (PS2_button_includes(&(ps2_result->buttons), R2)) {
        Robot_arm_led_intensity(&(robot_arm->ts), intensity);
    } else {
        Robot_arm_led_intensity(&(robot_arm->ts), 0);
    }
    
    // ====== MOVE USING PIXYCAM ======
    // We will set a speed to the robot_arm proportional to the area found of the biggest block signature
    uint16_t speed = 0;

    // Get 1 block for the first signature.
    Pixycam_block block;
    uint8_t blocks_written;
    Pixy2_result blocks_res = Pixy2_get_blocks(pixy2, true, 1, 1, &block, &blocks_written);

    if (blocks_res == PIXY_OK) {
        if (blocks_written > 0) {
            Pixycam_block_print(&block);

            // Set the motor speed proportional to the area of the
            // largest block found.

            // TODO: PID to point robot_arm at object
            double tilt_error = PIXY_TARGET_CENTER_Y - (block.y+(1/2)*block.h);
            int16_t tilt_speed = (int16_t)get_pid_value(tilt_pid, tilt_error);
            Robot_arm_tilt_set_speed(&(robot_arm->tt), tilt_speed);
            printf("Block y: %d, Block h: %d, Error: %f, Speed: %d\n", block.y, block.h, tilt_error, tilt_speed);

            double pan_error = PIXY_TARGET_CENTER_X - (block.x+(1/2)*block.w);
            int16_t pan_speed = (int16_t)get_pid_value(pan_pid, pan_error);
            Robot_arm_pan_set_speed(&(robot_arm->tp), pan_speed);
            printf("Block x: %d, Block w: %d, Error: %f, Speed: %d\n", block.x, block.w, pan_error, pan_speed);
        } else {
            Robot_arm_tilt_set_speed(&(robot_arm->tt), 0);
            Robot_arm_pan_set_speed(&(robot_arm->tp), 0);
            puts("no block error but also no block found");
        }
    } else {
        puts("could not find the block");
    }

    Robot_arm_tick(robot_arm);
}

#endif // DRIVERS_AUTOMATIC_H