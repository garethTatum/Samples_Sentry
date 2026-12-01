#ifndef  __TURRET_PAN_H__
#define  __TURRET_PAN_H__

#include "utility/hbridge_motor.h"
#include "cybsp.h"
#include "cy_utils.h"

typedef struct Turret_pan_t {
    Hbridge_motor hm;
    uint16_t adc_channel;
    int16_t speed;
} Turret_pan;

void Turret_pan_init(Turret_pan *tp);
void Turret_pan_set_speed(Turret_pan *tp, const int16_t speed);
int Turret_pan_get_position(Turret_pan *tp);

#endif //__TURRET_PAN_H__