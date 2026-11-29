#ifndef  __UTILITY_HBRIDGE_MOTOR_H__
#define  __UTILITY_HBRIDGE_MOTOR_H__

#include "utility/gpio_pin.h"
#include "utility/pwm.h"

/** 
 *                          L298N H-Bridge Control Information
 * ---------------------------------------------------------------------------------------
 * | ENABLE | IN1    | IN2    | Mode     | Notes                                         |
 * +--------+--------+--------+----------+------------------------------------------------
 * |   High |    Low |    Low | Brake    | Both motor terminals are driven low           | 
 * +--------+--------+--------+----------+-----------------------------------------------+
 * |   High |   High |   High | Brake    | Both motor terminals are driven high          |
 * +--------+--------+--------+----------+-----------------------------------------------+
 * |   High |   High |    Low | Forward  | High to OUT1 and Low to OUT2 --> Forward      |
 * +--------+--------+--------+----------+-----------------------------------------------+
 * |   High |   Low  |   High | Backward | Low to OUT1 and High to OUT2 --> Backward     |
 * +--------+--------+--------+----------+-----------------------------------------------+
 * |    Low | Either | Either | Coast    | Disables both outputs regardless of in1/in2   |
 * ---------------------------------------------------------------------------------------
*/
typedef enum Hbridge_mode_t {
    FORWARD,
    BACKWARD,
    COAST
} Hbridge_mode;

typedef struct Hbridge_motor_t {
    Gpio_pin     in1;
    Gpio_pin     in2;
    Pwm          enable; 
    Hbridge_mode mode;
} Hbridge_motor;

void Hbridge_motor_init(
    Hbridge_motor *hm, 
    Gpio_pin in1,
    Gpio_pin in2,
    XMC_CCU4_MODULE_t *module, 
    XMC_CCU4_SLICE_t *slice, 
    uint16_t timer_period, 
    uint16_t compare_period
); 

void Hbridge_motor_set_mode(
    Hbridge_motor *hm,
    Hbridge_mode   mode
); 

// Provide a speed in [-1000, 1000] for duty cycles between backwards 100% and forwards 100%.
void Hbridge_motor_set_speed(
    Hbridge_motor *hm,
    const int16_t speed
); 

#endif //__UTILITY_HBRIDGE_MOTOR_H__
