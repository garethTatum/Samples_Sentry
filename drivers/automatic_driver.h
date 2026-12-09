#ifndef DRIVERS_AUTOMATIC_H
#define DRIVERS_AUTOMATIC_H

#include "cybsp.h"
#include "cy_utils.h"
#include "utility/uart.h"
#include "utility/math.h"
#include "utility/log.h"
#include "devices/ps2/ps2.h"
#include "devices/robot_arm/robot_arm.h"
#include "devices/pixycam/pixycam.h"

// PWM command uses a 0–1000 scale. The assist fades to zero near level.
enum { TILT_ASSIST_END = 20, TILT_ASSIST_MAX = 100 };

static int16_t apply_tilt_assist(int16_t command, int16_t position, int16_t limit)
{
    if (command <= 0 || position >= TILT_ASSIST_END) {
        return command;
    }

    int16_t assist = signed_map16(position, -100, TILT_ASSIST_END, TILT_ASSIST_MAX, 0);
    return signed_clamp16(command + assist, 0, limit);
}

static void capture_pid_terms(double terms[3], const pid_constants *pid, double error)
{
    terms[0] = pid->p * error;
    terms[1] = pid->i * pid->sum_error;
    terms[2] = pid->prev_error_set == 1 ? pid->d * pid->prev_error : 0.0;
}

static Pixy2_result automatic(Robot_arm *robot_arm, Pixy2 *pixy2,
                              pid_constants *tilt_pid, pid_constants *pan_pid,
                              Pixycam_block *block, uint8_t *blocks_written, double pan_terms[3], double tilt_terms[3]) {

    


    // ====== MOVE USING PIXYCAM ======
    // Get 1 block for the first signature.
    *blocks_written = 0;
    Pixy2_result blocks_res = Pixy2_get_blocks(pixy2, true, 1, 1, block, blocks_written);

    if (blocks_res == PIXY_OK) {
        if (*blocks_written > 0) {
            Pixycam_block_print(block);

            // Set the motor speed proportional to the area of the
            // largest block found.

            // TODO: PID to point robot_arm at object
            // First try
            // double tilt_error = PIXY_TARGET_CENTER_Y - (block->y+(1/2)*block->h);

             // Increasing y goes left, increasing x goes down
             // target center x is currently 100, item x is currently 160, which is below, so the error is
            // Second try
            double tilt_error = PIXY_TARGET_CENTER_X - block->x;
            capture_pid_terms(tilt_terms, tilt_pid, tilt_error);
            int16_t tilt_speed = (int16_t)get_pid_value(tilt_pid, tilt_error);
            // Reuse the tilt position sampled by the previous arm tick.
            int16_t tilt_limit = (int16_t)double_clamp(tilt_pid->max_value, 0.0, 1000.0);
            tilt_speed = apply_tilt_assist(tilt_speed, robot_arm->tt.position, tilt_limit);
            Robot_arm_tilt_set_speed(&(robot_arm->tt), tilt_speed);
            LOG_DEBUG("Block x: %d, Block w: %d, Error: %f, Speed: %d\n", block->x, block->w, tilt_error, tilt_speed);

            // First try
            //double pan_error = PIXY_TARGET_CENTER_X - (block->x+(1/2)*block->w);
            
            // Second try
            // double pan_error = PIXY_TARGET_CENTER_X - (block->y+(1/2)*block->h);


            // Increasing y goes left, increasing x goes down
            // Third try
            double pan_error = -PIXY_TARGET_CENTER_Y + block->y;
            capture_pid_terms(pan_terms, pan_pid, pan_error);
            int16_t pan_speed = (int16_t)get_pid_value(pan_pid, pan_error);
            Robot_arm_pan_set_speed(&(robot_arm->tp), pan_speed);
            LOG_DEBUG("Block y: %d, Block h: %d, Error: %f, Speed: %d\n", block->y, block->h, pan_error, pan_speed);
        } else {
            Robot_arm_tilt_set_speed(&(robot_arm->tt), 0);
            Robot_arm_pan_set_speed(&(robot_arm->tp), 0);
            LOG_DEBUG("no block error but also no block found\n");
        }
    } else {
        LOG_WARN("could not find the block\n");
    }

    Robot_arm_tick(robot_arm);
    return blocks_res;
}

#endif // DRIVERS_AUTOMATIC_H