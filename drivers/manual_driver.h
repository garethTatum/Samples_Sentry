#ifndef DRIVERS_MANUAL_H
#define DRIVERS_MANUAL_H

#include "cybsp.h"
#include "cy_utils.h"
#include "utility/printf.h"
#include <stdio.h>
#include "devices/ps2/ps2.h"
#include "devices/turret/turret.h"

static void manual(PS2_poll * ps2_result, Turret * turret) {
    // XMC_SPI_CH_Start( SPI0_HW );
    // XMC_SPI_CH_DisableSlaveSelect(SPI0_HW);
    // const XMC_GPIO_CONFIG_t att_config = {
    //     .mode = XMC_GPIO_MODE_OUTPUT_PUSH_PULL,
    //     .output_level = XMC_GPIO_OUTPUT_LEVEL_HIGH
    // };
    // XMC_GPIO_Init(XMC_GPIO_PORT0, 2, &att_config);
    // XMC_Delay(500);

    // ps2_init();
    // Turret turret;
    // Turret_init(&turret);

    // const int16_t speed = 900;
    // const uint16_t shoot_speed = 700;

    // uint32_t probe_count = 0;
    // while (1)
    // {
    // printf("\033[2J\033[H");
    // printf("Starting digital poll %lu\r\n", (unsigned long)++probe_count);
    // char direction = ps2_udlrs();
    const int16_t speed = 900;
    const uint16_t shoot_speed = 700;

    int16_t pan = 0;
    int16_t tilt = 0;
    uint16_t shoot = 0;

    // Up
    if (ps2_result->sticks.left_stick.y_direction > 128) {
        tilt = speed;
    }
    // Down
    else if (ps2_result->sticks.right_stick.y_direction < 128) {
        tilt = -speed;
    }
    // Left
    if (ps2_result->sticks.right_stick.x_direction < 128) {
        pan = speed;
    }
    // Right
    else if (ps2_result->sticks.right_stick.x_direction > 128) {
        pan = -speed;
    }
    // Shoot
    if (PS2_button_includes(&(ps2_result->buttons), R2)) {
        shoot = shoot_speed;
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
    Turret_pan_set_speed(&(turret->tp), pan);
    Turret_tilt_set_speed(&(turret->tt), tilt);
    Turret_shooter_shoot(&(turret->ts), shoot);
    printf("Pan position: %d\n", Turret_pan_get_position(&(turret->tp)));
    printf("Tilt position: %d\n", Turret_tilt_get_position(&(turret->tt)));

    Turret_tick(turret);
    // }
}

#endif // DRIVERS_MANUAL_H