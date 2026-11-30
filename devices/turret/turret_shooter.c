#include "devices/turret/turret_shooter.h"

#include "stdio.h"

#include "utility/math.h"

// Look up pin configuration here: https://docs.google.com/spreadsheets/d/1q_aTg2VMtg-ifD3C1cMwPKBhda8TTqZ1PqezOhmS64o/edit?gid=0#gid=0 
void Turret_shooter_init(Turret_shooter *ts) {
    Pwm_init(&ts->pwm, 
        /*     CCU4_X      MODULE */CCU42, 
        /*     CCU4_X CC4_Y SLICE */CCU42_CC43, 
        /*           TIMER PERIOD */1124, 
        /* INITIAL COMPARE PERIOD */0
    );
}

void Turret_shooter_shoot(Turret_shooter *ts, uint16_t speed) {
    uint16_t mapped_speed = map16(speed, 0, 1000, 0, ts->pwm.timer_period);
    Pwm_update_duty_cycle(&ts->pwm, mapped_speed);
}