#ifndef  __DEVICES_SERVO_SERVO_H__
#define  __DEVICES_SERVO_SERVO_H__

#include "cybsp.h"
#include "cy_utils.h"

typedef struct {
    XMC_CCU4_MODULE_t * module;
    XMC_CCU4_SLICE_t * slice;
    uint16_t period_register;
    uint16_t deg0;
    uint16_t deg180;
} Servo_t;

// This only initializes a servo struct. You still need to configure PWM for the servo in Device Configurator
void Servo_Init(Servo_t * servo, XMC_CCU4_MODULE_t * module, XMC_CCU4_SLICE_t * slice, uint16_t period_register, uint16_t deg0, uint16_t deg180);

// Outputs an integer angle [0, 180]
uint8_t Servo_GetAngle(Servo_t * servo);

// Set an integer angle [0, 180]
void Servo_SetAngle(Servo_t * servo, uint16_t angle);

#endif //__DEVICES_SERVO_SERVO_H__