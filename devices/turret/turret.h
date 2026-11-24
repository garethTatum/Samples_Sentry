#ifndef  __TURRET_H__
#define  __TURRET_H__

#include "devices/turret/turret_shooter.h"

typedef struct Turret_t {
    Turret_shooter ts; 
} Turret;

void Turret_init(Turret *t);

#endif //__TURRET_H__