#ifndef  __DRIVERS_ROBOT_ARM_H__
#define  __DRIVERS_ROBOT_ARM_H__

#include "cybsp.h"
#include "cy_utils.h"

#include "utility/log.h"

#include "utility/math.h"
#include "devices/robot_arm/robot_arm.h"

static void robot_arm_main(void) {
    Robot_arm robot_arm;
    Robot_arm_init(&robot_arm);

    const int16_t tilt_power = 1000;
    const int16_t pan_power = 1000;
    for (;;) {
        LOG_DEBUG("Tilt power to %d%%\n", tilt_power/10);
        Robot_arm_tilt_set_speed(&robot_arm.tt, tilt_power);
        XMC_Delay(750);
        
        LOG_DEBUG("Turning off power\n");
        Robot_arm_tilt_set_speed(&robot_arm.tt, 0);
        XMC_Delay(2000);
        
        LOG_DEBUG("Tilt power to -%d%%\n", tilt_power/10);
        Robot_arm_tilt_set_speed(&robot_arm.tt, -tilt_power);
        XMC_Delay(750);
        
        LOG_DEBUG("Turning off power\n");
        Robot_arm_tilt_set_speed(&robot_arm.tt, 0);
        XMC_Delay(2000);
        
        LOG_DEBUG("pan power to %d%%\n", pan_power/10);
        Robot_arm_pan_set_speed(&robot_arm.tp, pan_power);
        XMC_Delay(2000);
        
        LOG_DEBUG("Turning off power\n");
        Robot_arm_pan_set_speed(&robot_arm.tp, 0);
        XMC_Delay(1000);
        
        LOG_DEBUG("pan power to -%d%%\n", pan_power/10);
        Robot_arm_pan_set_speed(&robot_arm.tp, -pan_power);
        XMC_Delay(2000);
        
        LOG_DEBUG("Turning off power\n");
        Robot_arm_pan_set_speed(&robot_arm.tp, 0);
        XMC_Delay(2000);
    }
}

#endif //__DRIVERS_ROBOT_ARM_H__