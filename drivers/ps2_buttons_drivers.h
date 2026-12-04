#ifndef  __DRIVERS_PS2_BUTTONS_H__
#define  __DRIVERS_PS2_BUTTONS_H__

#include "devices/ps2/ps2.h"

void ps2_button_main(void) {
    PS2 ps2;
    Gpio_pin chip_select;
    chip_select.port = XMC_GPIO_PORT0;
    chip_select.pin  = 2;

    ps2_init(&ps2, SPI0_HW, chip_select);

    for(;;) {
        printf("\033[2J\033[H");

        PS2_poll result;
        ps2_send_controller_poll(&ps2, &result);

        XMC_Delay(500);
    }
}

#endif //__DRIVERS_PS2_BUTTONS_H__