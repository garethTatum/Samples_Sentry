#include "devices/turret/turret.h"

void Turret_init(Turret *t) {
    // Call the initialization for inner objects
    Turret_shooter_init(&t->ts);
    Turret_tilt_init(&t->tt);
    Turret_pan_init(&t->tp);
}