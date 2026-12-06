#ifndef  __ROBOT_ARM_H__
#define  __ROBOT_ARM_H__

#include "devices/robot_arm/robot_arm_led.h"
#include "devices/robot_arm/robot_arm_tilt.h"
#include "devices/robot_arm/robot_arm_pan.h"

typedef struct Robot_arm_t {
    Robot_arm_led ts; 
    Robot_arm_tilt    tt;
    Robot_arm_pan     tp;
} Robot_arm;


void Robot_arm_init(Robot_arm *t);
void Robot_arm_tick(Robot_arm *t);

#endif //__ROBOT_ARM_H__