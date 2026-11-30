#include "utility/pwm.h"

#include <stdio.h>

void Pwm_init(Pwm *pwm, XMC_CCU4_MODULE_t *module, XMC_CCU4_SLICE_t *slice, uint16_t timer_period, uint16_t compare_period) {
    pwm->module = module;
    pwm->slice = slice;
    
    // Check configure CCU4 timer period 
    pwm->timer_period = XMC_CCU4_SLICE_GetTimerPeriodMatch(pwm->slice);
    if (pwm->timer_period != timer_period) {
        printf("[ALERT] Timer period found in the slice is not %u as expected", timer_period);
    }

    pwm->compare_period = compare_period;

    if (pwm->compare_period != 0) {
        // Flush compare period
        Pwm_update_duty_cycle(pwm, pwm->compare_period);
    }
}

void Pwm_update_duty_cycle(Pwm *pwm, uint16_t new_compare_period) {
    if (new_compare_period > pwm->timer_period) {
        printf("[ALERT] PWM new compare period provided %u is GREATER than timer period %u\nNOT CHANGING.\n", new_compare_period, pwm->timer_period);
        return;
    }
   
    // Persist to pwm struct
    pwm->compare_period = new_compare_period;    

    // Set the new compare register
    XMC_CCU4_SLICE_SetTimerCompareMatch(pwm->slice, pwm->compare_period);

    // Flush this result to the registers.
    // TODO: is this a good idea given multiple timer slices running at once?
    XMC_CCU4_EnableShadowTransfer(pwm->module, 0xFFFFFFFF);
}