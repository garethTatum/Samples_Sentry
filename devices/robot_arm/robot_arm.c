#include "devices/robot_arm/robot_arm.h"

void Robot_arm_init(Robot_arm *t) {
    // Call the initialization for inner objects
    Robot_arm_led_init(&t->ts);
    Robot_arm_tilt_init(&t->tt);
    Robot_arm_pan_init(&t->tp);
}

void Robot_arm_tick(Robot_arm *t) {
    Robot_arm_pan_tick(&t->tp);
    Robot_arm_tilt_tick(&t->tt);
}