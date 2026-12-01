#ifndef  __TURRET_TILT_H__
#define  __TURRET_TILT_H__

#include "utility/hbridge_motor.h"
#include "cybsp.h"
#include "cy_utils.h"

// Controls the up and down motion of the turret.
typedef struct Turret_tilt_t {
    // Handle to hbridge motor
    Hbridge_motor hm;
    uint16_t adc_channel;
    // Active speed
    int16_t speed;
} Turret_tilt;

void Turret_tilt_init(Turret_tilt *tt);
void Turret_tilt_set_speed(Turret_tilt *tt, const int16_t speed);
int Turret_tilt_get_position(Turret_tilt *tt);

#endif //__TURRET_TILT_H__
