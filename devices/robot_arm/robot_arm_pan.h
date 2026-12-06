#ifndef  __ROBOT_ARM_PAN_H__
#define  __ROBOT_ARM_PAN_H__

#include "utility/hbridge_motor.h"
#include "cybsp.h"
#include "cy_utils.h"

#include "devices/robot_arm/robot_arm_utils.h"
#include "utility/pid.h"

#define CENTER_PAN 2048
#define RIGHT_PAN  2600
#define LEFT_PAN   1400

#define PAN_BOUNDS 8
 
typedef struct Robot_arm_pan_t {
    Hbridge_motor hm;
    uint16_t adc_channel;
    uint16_t raw_position;
    int16_t position;

    Robot_arm_mode mode;

    // When in VelocityControl
    int16_t speed;

    // When in PositionControl
    int16_t desired_position;
    pid_constants pid;
} Robot_arm_pan;

void Robot_arm_pan_init(Robot_arm_pan *tp);
void Robot_arm_pan_set_speed(Robot_arm_pan *tp, const int16_t speed);
int16_t Robot_arm_pan_get_position(Robot_arm_pan *tp);
void Robot_arm_pan_set_position(Robot_arm_pan *tp, const int16_t position);

// When in velocity mode, read position and stop speed if at edge (safe guard)
// When in position mode, read get position and update duty cycle to 
// rotate towards desired (PID)
void Robot_arm_pan_tick(Robot_arm_pan *tp);

#endif //__ROBOT_ARM_PAN_H__