#include "devices/turret/turret.h"

void Turret_init(Turret *t) {
    // Call the initialization for inner objects
    Turret_shooter_init(&t->ts);
    Turret_tilt_init(&t->tt);
    Turret_pan_init(&t->tp);
}

void Turret_tick(Turret *t) {
    Turret_pan_tick(&t->tp);
    Turret_tilt_tick(&t->tt);
}