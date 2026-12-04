#ifndef DRIVERS_AUTOMATIC_H
#define DRIVERS_AUTOMATIC_H

#include "cybsp.h"
#include "cy_utils.h"
#include "utility/printf.h"
#include "utility/uart.h"
#include "utility/math.h"
#include <stdio.h>
#include "devices/ps2/ps2.h"
#include "devices/turret/turret.h"
#include "devices/pixycam/pixycam.h"

static void automatic(void) {
    XMC_SPI_CH_Start( SPI0_HW );
    XMC_SPI_CH_DisableSlaveSelect(SPI0_HW);
    const XMC_GPIO_CONFIG_t att_config = {
        .mode = XMC_GPIO_MODE_OUTPUT_PUSH_PULL,
        .output_level = XMC_GPIO_OUTPUT_LEVEL_HIGH
    };
    XMC_GPIO_Init(XMC_GPIO_PORT0, 2, &att_config);
    XMC_Delay(500);

    ps2_init();
    Turret turret;
    Turret_init(&turret);

    Uart uart_ch2_0;
    Uart_init(&uart_ch2_0, XMC_USIC2_CH0);

    Pixy2 pixy2;
    Pixy2_init(&pixy2, &uart_ch2_0);

    pid_constants tilt_pid, pan_pid;

    init_pid(&tilt_pid, 2.5, 0.01, 0, 1000, 700);
    init_pid(&pan_pid, 3, 0, 0, 1000, 600);
    
    bool inited = false;

    // const int16_t speed = 900;
    const uint16_t shoot_speed = 700;

    uint32_t probe_count = 0;
    while (1)
    {       
        printf("\033[2J\033[H");
        // ====== PIXYCAM INITIALIZATION ======
        // Wait until the pixycam is alive
        if (!inited && Pixy2_is_live(&pixy2) == PIXY_TIMEDOUT) {
            puts("Can't connect to the pixycam.");
            continue;
        } else {
            // Once it is, print the version
            Pixycam_version pixy_ver;
            Pixy2_result ver_res = Pixy2_get_version(&pixy2, &pixy_ver);
            if (ver_res == PIXY_OK) {
                Pixycam_version_print(&pixy_ver);
                uint16_t frame_width, frame_height;
                Pixy2_result resolution_res = Pixy2_get_resolution(&pixy2, &frame_width, &frame_height);
                printf("width %u, height %u\n", frame_width, frame_height);
            } else {
                puts("Couldn't fetch version");
                continue;
            }

            // Initialization finished after we can return version.
            inited = true;
        }

        // ====== PS2 POLLING ======
        printf("Starting digital poll %lu\r\n", (unsigned long)++probe_count);
        char direction = ps2_udlrs();
        // int16_t pan = 0;
        // int16_t tilt = 0;
        // uint16_t shoot = 0;

        if (direction == 's') {
            Turret_shooter_shoot(&turret.ts, shoot_speed);
        } else {
            Turret_shooter_shoot(&turret.ts, 0);
        }
        // switch (direction)
        // {
        //     case 'u':
        //         tilt = speed;
        //         break;
        //     case 'd':
        //         tilt = -speed;
        //         break;
        //     case 'l':
        //         // pan = speed
        //         Turret_pan_set_position(&turret.tp, 50);
        //         break;
        //     case 'r':
        //         // pan = -speed;
        //         Turret_pan_set_position(&turret.tp, -50);
        //         break;
        //     case 's':
        //         shoot = shoot_speed;
        //         break;
        //     default:
        //         Turret_pan_set_speed(&turret.tp, 0);
        //         break;
        // }
        // Turret_pan_set_speed(&turret.tp, pan);
        // Turret_tilt_set_speed(&turret.tt, tilt);
        // Turret_shooter_shoot(&turret.ts, shoot);
        // printf("Pan position: %d\n", Turret_pan_get_position(&turret.tp));
        // printf("Tilt position: %d\n", Turret_tilt_get_position(&turret.tt));

        // ====== MOVE USING PIXYCAM ======
        // We will set a speed to the turret proportional to the area found of the biggest block signature
        uint16_t speed = 0;

        // Get 1 block for the first signature.
        Pixycam_block block;
        uint8_t blocks_written;
        Pixy2_result blocks_res = Pixy2_get_blocks(&pixy2, true, 1, 1, &block, &blocks_written);

        if (blocks_res == PIXY_OK) {
            if (blocks_written > 0) {
                Pixycam_block_print(&block);

                // Set the motor speed proportional to the area of the
                // largest block found.

                // TODO: PID to point turret at object
                double tilt_error = PIXY_TARGET_CENTER_Y - (block.y+(1/2)*block.h);
                int16_t tilt_speed = (int16_t)get_pid_value(&tilt_pid, tilt_error);
                Turret_tilt_set_speed(&turret.tt, tilt_speed);
                printf("Block y: %d, Block h: %d, Error: %f, Speed: %d\n", block.y, block.h, tilt_error, tilt_speed);

                double pan_error = PIXY_TARGET_CENTER_X - (block.x+(1/2)*block.w);
                int16_t pan_speed = (int16_t)get_pid_value(&pan_pid, pan_error);
                Turret_pan_set_speed(&turret.tp, pan_speed);
                printf("Block x: %d, Block w: %d, Error: %f, Speed: %d\n", block.x, block.w, pan_error, pan_speed);
            } else {
                Turret_tilt_set_speed(&turret.tt, 0);
                Turret_pan_set_speed(&turret.tp, 0);
                puts("no block error but also no block found");
            }
        } else {
            puts("could not find the block");
        }

        Turret_tick(&turret);
        XMC_Delay(50);
    }
}

#endif // DRIVERS_AUTOMATIC_H