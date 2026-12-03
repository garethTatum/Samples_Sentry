#ifndef  __TURRET_PAN_H__
#define  __TURRET_PAN_H__

#include "utility/hbridge_motor.h"
#include "cybsp.h"
#include "cy_utils.h"

#include "devices/turret/turret_utils.h"
#include "utility/pid.h"

#define CENTER_PAN 2048
#define RIGHT_PAN  2600
#define LEFT_PAN   1400


#define PAN_BOUNDS 8
 
typedef struct Turret_pan_t {
    Hbridge_motor hm;
    uint16_t adc_channel;

    Turret_mode mode;

    // When in VelocityControl
    int16_t speed;

    // When in PositionControl
    int16_t desired_position;
    pid_constants pid;
} Turret_pan;

void Turret_pan_init(Turret_pan *tp);
void Turret_pan_set_speed(Turret_pan *tp, const int16_t speed);
int16_t Turret_pan_get_position(Turret_pan *tp);
void Turret_pan_set_position(Turret_pan *tp, const int16_t position);

// When in velocity mode, read position and stop speed if at edge (safe guard)
// When in position mode, read get position and update duty cycle to 
// rotate towards desired (PID)
void Turret_pan_tick(Turret_pan *tp);

#endif //__TURRET_PAN_H__