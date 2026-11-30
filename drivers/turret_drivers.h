#ifndef  __DRIVERS_TURRET_H__
#define  __DRIVERS_TURRET_H__

#include "cybsp.h"
#include "cy_utils.h"

#include "utility/printf.h"
#include <stdio.h>

#include "utility/math.h"
#include "devices/turret/turret.h"

static void turret_main(void) {
    Turret turret;
    Turret_init(&turret);

    const int16_t tilt_power = 900;
    const int16_t pan_power = 900;
    for (;;) {
        printf("Tilt power to %d%%\n", tilt_power/10);
        Turret_tilt_set_speed(&turret.tt, tilt_power);
        XMC_Delay(1000);
        
        puts("Turning off power");
        Turret_tilt_set_speed(&turret.tt, 0);
        XMC_Delay(2000);
        
        printf("Tilt power to -%d%%\n", tilt_power/10);
        Turret_tilt_set_speed(&turret.tt, -tilt_power);
        XMC_Delay(2000);
        
        puts("Turning off power");
        Turret_tilt_set_speed(&turret.tt, 0);
        XMC_Delay(2000);
        
        printf("pan power to %d%%\n", pan_power/10);
        Turret_pan_set_speed(&turret.tp, pan_power);
        XMC_Delay(3000);
        
        puts("Turning off power");
        Turret_pan_set_speed(&turret.tp, 0);
        XMC_Delay(2000);
        
        printf("pan power to -%d%%\n", pan_power/10);
        Turret_pan_set_speed(&turret.tp, -pan_power);
        XMC_Delay(3000);
        
        puts("Turning off power");
        Turret_pan_set_speed(&turret.tp, 0);
        XMC_Delay(2000);
    }
}

#endif //__DRIVERS_TURRET_H__