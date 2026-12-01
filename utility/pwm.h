#ifndef  __UTILITY_PWM_H__
#define  __UTILITY_PWM_H__

#include <xmc_ccu4.h>

typedef struct Pwm_t {
    XMC_CCU4_MODULE_t *module;
    XMC_CCU4_SLICE_t  *slice;
    uint16_t timer_period;
    uint16_t compare_period;
} Pwm;

void Pwm_init(Pwm *pwm, XMC_CCU4_MODULE_t *module, XMC_CCU4_SLICE_t *slice, uint16_t timer_period, uint16_t compare_period);
void Pwm_update_duty_cycle(Pwm *pwm, uint16_t new_compare_period); 

#endif //__UTILITY_PWM_H__