#ifndef  __DRIVERS_PS2_BUTTONS_H__
#define  __DRIVERS_PS2_BUTTONS_H__

#include "devices/ps2/ps2.h"
#include <stdio.h>

void ps2_button_main(void)
{
    PS2 ps2;
    Gpio_pin chip_select = {
        .port = XMC_GPIO_PORT0,
        .pin = 2
    };

    printf("Initializing the PS2 controller\r\n");
    ps2_init(&ps2, SPI0_HW, chip_select);

    for (;;) {
        printf("\033[2J\033[H");
        
        PS2_poll result = {0};
        PS2_result status = ps2_send_controller_poll(&ps2, &result);

        if (status == PS2_SUCCESS) {
            PS2_button_print_active(&result.buttons);
            printf("Right X=%3u Y=%3u  Left X=%3u Y=%3u\r\n",
                   (unsigned int)result.sticks.right_stick.x_direction,
                   (unsigned int)result.sticks.right_stick.y_direction,
                   (unsigned int)result.sticks.left_stick.x_direction,
                   (unsigned int)result.sticks.left_stick.y_direction);
        } else {
            printf("Poll failed (status=%d)\r\n", (int)status);
        }

        XMC_Delay(50);
    }
}

#endif //__DRIVERS_PS2_BUTTONS_H__