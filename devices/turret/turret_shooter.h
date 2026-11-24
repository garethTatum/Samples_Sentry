#ifndef  __TURRET_SHOOTER_H__
#define  __TURRET_SHOOTER_H__

#include <stdint.h>
#include <xmc_ccu4.h>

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
// Use 15.12 as debug button to trigger the shooter.
// Use 1.2 with CCU40_CC41 as the timer for PWM

#define TIMER_PERIOD 1125-1

typedef struct Turret_shooter_t {
    XMC_CCU4_MODULE_t *module;
    XMC_CCU4_SLICE_t  *slice;
    uint16_t timer_period;
    uint16_t compare_period;
} Turret_shooter;

// Initialize the turret.
void Turret_shooter_init(Turret_shooter *ts);

// Shoot the turret at a certain speed.
// Speed \in [0, 1000] for 0 to 100% throttle.
void Turret_shooter_shoot(Turret_shooter *ts, uint16_t speed);


#endif //__TURRET_SHOOTER_H__