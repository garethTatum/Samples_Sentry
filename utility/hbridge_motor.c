#include "utility/hbridge_motor.h"

#include "utility/math.h"

#include "utility/log.h"

void Hbridge_motor_init(
    Hbridge_motor *hm, 
    Gpio_pin in1,
    Gpio_pin in2,
    XMC_CCU4_MODULE_t *module, 
    XMC_CCU4_SLICE_t *slice, 
    uint16_t timer_period, 
    uint16_t compare_period
) {
    hm->in1.pin  = in1.pin;
    hm->in1.port = in1.port;
    
    hm->in2.pin  = in2.pin;
    hm->in2.port = in2.port;

    Pwm_init(&hm->enable, module, slice, timer_period, compare_period);
    Hbridge_motor_set_mode(hm, COAST);
}

void Hbridge_motor_set_mode(
    Hbridge_motor *hm,
    Hbridge_mode   mode
) {
    hm->mode = mode;

    switch (mode) {
        case COAST:
            // While COAST implies/necessitates speed == 0, it is useful to have a defined GPIO output values never the less. 
            // Fallthrough. Follow FORWARD.
        case FORWARD: {
            // Set IN1/3 high
            XMC_GPIO_SetOutputHigh(hm->in1.port, hm->in1.pin);

            // Set IN2/4 low
            XMC_GPIO_SetOutputLow(hm->in2.port, hm->in2.pin);
            break;
        }
        case BACKWARD: {
            // Set IN1/3 low
            XMC_GPIO_SetOutputLow(hm->in1.port, hm->in1.pin);

            // Set IN2/4 high
            XMC_GPIO_SetOutputHigh(hm->in2.port, hm->in2.pin);
            break;
        }
    }
}

// Provide a speed in [-1000, 1000] for duty cycles between backwards 100% and forwards 100%.
void Hbridge_motor_set_speed(
    Hbridge_motor *hm,
    const int16_t speed
) {
    if (speed < -1000 || speed > 1000) {
        LOG_WARN("The provided speed %d is NOT between -1000 and 1000.\nNOT CHANGING\n", speed);
        return;
    }

    // Coasting
    if (speed == 0) {
        Hbridge_motor_set_mode(hm, COAST);
        Pwm_update_duty_cycle(&hm->enable, 0);
        return;
    } 
   
    // Turn (potentially) negative speed to absolute value
    uint16_t abs_speed, mapped_speed;
    if (speed > 0) {
        Hbridge_motor_set_mode(hm, FORWARD);
        abs_speed = (uint16_t) (speed);
    } else {
        Hbridge_motor_set_mode(hm, BACKWARD);
        abs_speed = (uint16_t) (-speed);
    }

    mapped_speed = map16(abs_speed, 0, 1000, 0, hm->enable.timer_period);
    Pwm_update_duty_cycle(&hm->enable, mapped_speed);
}