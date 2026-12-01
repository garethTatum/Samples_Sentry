#ifndef  __TURRET_TILT_H__
#define  __TURRET_TILT_H__

#include "utility/hbridge_motor.h"

// Controls the up and down motion of the turret.
typedef struct Turret_tilt_t {
    // Handle to hbridge motor
    Hbridge_motor hm;

    // Active speed
    int16_t speed;
} Turret_tilt;

void Turret_tilt_init(Turret_tilt *tt);
void Turret_tilt_set_speed(Turret_tilt *tt, const int16_t speed);

#endif //__TURRET_TILT_H__
