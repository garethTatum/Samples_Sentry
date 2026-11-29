#ifndef  __TURRET_H__
#define  __TURRET_H__

#include "devices/turret/turret_shooter.h"
#include "devices/turret/turret_tilt.h"

typedef struct Turret_t {
    Turret_shooter ts; 
    Turret_tilt    tt;
} Turret;

void Turret_init(Turret *t);

#endif //__TURRET_H__