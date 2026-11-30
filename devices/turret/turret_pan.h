#ifndef  __TURRET_PAN_H__
#define  __TURRET_PAN_H__

#include "utility/hbridge_motor.h"

typedef struct Turret_pan_t {
    Hbridge_motor hm;

    int16_t speed;
} Turret_pan;

void Turret_pan_init(Turret_pan *tp);
void Turret_pan_set_speed(Turret_pan *tp, const int16_t speed);

#endif //__TURRET_PAN_H__