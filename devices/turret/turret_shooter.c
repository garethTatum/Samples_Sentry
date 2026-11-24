#include "devices/turret/turret_shooter.h"

#include "stdio.h"

#include "utility/math.h"

void Turret_shooter_init(Turret_shooter *ts) {
    ts->module = CCU40;
    ts->slice  = CCU40_CC41;

    ts->timer_period = XMC_CCU4_SLICE_GetTimerPeriodMatch(ts->slice);
    if (ts->timer_period != 1124) {
        puts("Timer period is not 1124 as expected");
    }

    ts->compare_period = 0;
}

void Turret_shooter_shoot(Turret_shooter *ts, uint16_t speed) {
    uint16_t mapped_speed = map16(speed, 0, 1000, 0, ts->timer_period);
    
    // Set the new compare register
    XMC_CCU4_SLICE_SetTimerCompareMatch(ts->slice, mapped_speed);

    // Flush this result to the registers
    XMC_CCU4_EnableShadowTransfer(ts->module, 0xFFFFFFFF);
}