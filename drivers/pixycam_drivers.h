#ifndef  __DRIVERS_PIXYCAM_H__
#define  __DRIVERS_PIXYCAM_H__


#include "cybsp.h"
#include "cy_utils.h"

#include "utility/printf.h"
#include <stdio.h>

#include "utility/uart.h"
#include "utility/math.h"
#include "devices/pixycam/pixycam.h"
#include "devices/robot_arm/robot_arm.h"

static void pixycam_robot_arm_main(void) {
    Uart uart_ch2_0;
    Uart_init(&uart_ch2_0, XMC_USIC2_CH0);

    Pixy2 pixy2;
    Pixy2_init(&pixy2, &uart_ch2_0);
    
    Robot_arm robot_arm;
    Robot_arm_init(&robot_arm);
    
    bool inited = false;

    for (;;)
    {
        XMC_Delay(50);
        printf("\033[2J\033[H");
       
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
            } else {
                puts("Couldn't fetch version");
                continue;
            }

            // Initialization finished after we can return version.
            inited = true;
        }

        // We will set a speed to the robot_arm proportional to the area found of the biggest block signature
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
                speed = clamp16((block.w * block.h) / 20, 0, 400);
                printf("w=%u, h=%u, A=w*h=%u, clamp(%u / 20=%u, 0, 400)=%u\n", block.w, block.h, block.w*block.h, block.w*block.h, block.w*block.h/20, speed);

                // Robot_arm_led_intensity(&robot_arm.ts, speed);
            } else {
                puts("no block error but also no block found");
            }
        } else {
            puts("could not find the block");
        }
                
        printf("Shooting with speed=%u%%\n", speed/10);
        // Robot_arm_led_intensity(&robot_arm.ts, speed);
    }
}

#endif //__DRIVERS_PIXYCAM_H__