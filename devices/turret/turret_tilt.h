#ifndef  __TURRET_TILT_H__
#define  __TURRET_TILT_H__

#include "utility/hbridge_motor.h"
#include "cybsp.h"
#include "cy_utils.h"

#include "devices/turret/turret_utils.h"

#define DOWN_TILT  1648
#define LEVEL_TILT 2048
#define UP_TILT    2776

#define TILT_BOUNDS 8 // 5% from 100 and -100

// Controls the up and down motion of the turret.
typedef struct Turret_tilt_t {
    // Handle to hbridge motor
    Hbridge_motor hm;
    uint16_t adc_channel;

    Turret_mode mode;

    // Active speed
    int16_t speed;
    
    // Position (POSITION mode)
    int16_t desired_position;
} Turret_tilt;

void Turret_tilt_init(Turret_tilt *tt);
void Turret_tilt_set_speed(Turret_tilt *tt, const int16_t speed);
int16_t Turret_tilt_get_position(Turret_tilt *tt);

void Turret_tilt_tick(Turret_tilt *tt);


#endif //__TURRET_TILT_H__
