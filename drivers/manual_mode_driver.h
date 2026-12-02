#ifndef  __DRIVERS_MANUAL_MODE_H__
#define  __DRIVERS_MANUAL_MODE_H__

#include <stdbool.h>

#include "utility/printf.h"
#include <stdio.h>
#include "devices/ps2/ps2.h"
#include "devices/turret/turret.h"

void manual_mode_main(void) {
    Turret turret;
    Turret_init(&turret);

    // Start and configure SPI channel for PS2 Controller
    // TODO: How is this different than PS2 init?
    XMC_SPI_CH_Start( SPI0_HW );
    XMC_SPI_CH_DisableSlaveSelect(SPI0_HW);
    const XMC_GPIO_CONFIG_t att_config = {
        .mode = XMC_GPIO_MODE_OUTPUT_PUSH_PULL,
        .output_level = XMC_GPIO_OUTPUT_LEVEL_HIGH
    };
    XMC_GPIO_Init(XMC_GPIO_PORT0, 2, &att_config);
    
    // Wait to init. 
    XMC_Delay(500);

    const int16_t tilt_power = 900;
    const int16_t pan_power = 900;
    while (true) {
        char direction = ps2_udlrs();
        switch (direction) {
            case  'u': break;
            case  'd': break;
            case  'l': break;
            case  'r': break;
            case '\0': break;
        }
    }
}

#endif //__DRIVERS_MANUAL_MODE_H__
