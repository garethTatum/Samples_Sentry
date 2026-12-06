#ifndef  __ROBOT_ARM_LED_H__
#define  __ROBOT_ARM_LED_H__

#include <stdint.h>

#include "utility/pwm.h"

// Timer characteristics:
// F_Timer   = 144 MHz
// Prescaler = 2^4 = 16
// F_Psc     = 9 MHz
//
// Aiming for 8kHz PWM frequency
// Timer period = 1125
// Compare period, initially 0
// Passive HIGH (means that increasing period increases duty cycle from 0 -> 100)

// Pin configurations:
// Use 15.12 as debug button to trigger the led.
// Use 1.2 with CCU40_CC41 as the timer for PWM

#define TIMER_PERIOD 1125-1

typedef struct Robot_arm_led_t {
    Pwm pwm; // Own the PWM object.
} Robot_arm_led;

// Initialize the robot_arm.
void Robot_arm_led_init(Robot_arm_led *ts);

// Shoot the robot_arm at a certain speed.
// Speed \in [0, 1000] for 0 to 100% throttle.
void Robot_arm_led_intensity(Robot_arm_led *ts, uint16_t speed);


#endif //__ROBOT_ARM_LED_H__