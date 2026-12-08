#ifndef  __ROBOT_ARM_TILT_H__
#define  __ROBOT_ARM_TILT_H__

#include "utility/hbridge_motor.h"
#include "cybsp.h"
#include "cy_utils.h"

#include "devices/robot_arm/robot_arm_utils.h"
#include "utility/pid.h"

#define DOWN_TILT  1648
#define LEVEL_TILT 2048
#define UP_TILT    2776

#define TILT_BOUNDS 8 // 5% from 100 and -100

// Controls the up and down motion of the robot_arm.
typedef struct Robot_arm_tilt_t {
    // Handle to hbridge motor
    Hbridge_motor hm;
    uint16_t adc_channel;
    uint16_t raw_position;
    int16_t position;

    Robot_arm_mode mode;

    // Active speed
    int16_t speed;
    
    // Position (POSITION mode)
    pid_constants pid;
    int16_t desired_position;
} Robot_arm_tilt;

void Robot_arm_tilt_init(Robot_arm_tilt *tt);
void Robot_arm_tilt_set_speed(Robot_arm_tilt *tt, const int16_t speed);
int16_t Robot_arm_tilt_get_position(Robot_arm_tilt *tt);
void Robot_arm_tilt_set_position(Robot_arm_tilt *tt, const int16_t position);
void Robot_arm_tilt_tick(Robot_arm_tilt *tt);


#endif //__ROBOT_ARM_TILT_H__
