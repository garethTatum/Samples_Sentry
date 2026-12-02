#ifndef DRIVERS_MANUAL_H
#define DRIVERS_MANUAL_H

#include "cybsp.h"
#include "cy_utils.h"
#include "utility/printf.h"
#include <stdio.h>
#include "devices/ps2/ps2.h"
#include "devices/turret/turret.h"

static void manual(void) {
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

    const int16_t speed = 900;
    const uint16_t shoot_speed = 700;

    uint32_t probe_count = 0;
    while (1)
    {
        printf("\033[2J\033[H");
        printf("Starting digital poll %lu\r\n", (unsigned long)++probe_count);
        char direction = ps2_udlrs();
        int16_t pan = 0;
        int16_t tilt = 0;
        uint16_t shoot = 0;
        switch (direction)
        {
            case 'u':
                tilt = speed;
                break;
            case 'd':
                tilt = -speed;
                break;
            case 'l':
                pan = speed;
                break;
            case 'r':
                pan = -speed;
                break;
            case 's':
                shoot = shoot_speed;
                break;
            default:
                break;
        }
        Turret_pan_set_speed(&turret.tp, pan);
        Turret_tilt_set_speed(&turret.tt, tilt);
        Turret_shooter_shoot(&turret.ts, shoot);
        
        XMC_Delay(50);
    }
}

#endif // DRIVERS_MANUAL_H