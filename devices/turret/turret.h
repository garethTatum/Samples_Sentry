#ifndef  __TURRET_H__
#define  __TURRET_H__

#include "devices/turret/turret_shooter.h"
#include "devices/turret/turret_tilt.h"
#include "devices/turret/turret_pan.h"

typedef struct Turret_t {
    Turret_shooter ts; 
    Turret_tilt    tt;
    Turret_pan     tp;
} Turret;


void Turret_init(Turret *t);
void Turret_tick(Turret *t);

#endif //__TURRET_H__