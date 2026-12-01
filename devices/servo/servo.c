#include "devices/servo/servo.h"

// This only initializes a servo struct. You still need to configure PWM for the servo in Device Configurator
void Servo_Init(Servo_t * servo, XMC_CCU4_MODULE_t * module, XMC_CCU4_SLICE_t * slice, uint16_t period_register, uint16_t deg0, uint16_t deg180) {
    servo->module = module;
    servo->slice = slice;
    servo->period_register = period_register;
    servo->deg0 = deg0;
    servo->deg180 = deg180;
}

// Outputs an integer angle [0, 180]
uint8_t Servo_GetAngle(Servo_t * servo) {
    uint16_t compare_val = XMC_CCU4_SLICE_GetTimerCompareMatch(servo->slice);
    return (compare_val - servo->deg0)*(float)(180.0/(servo->deg180 - servo->deg0));
}

// Set an integer angle [0, 180]
void Servo_SetAngle(Servo_t * servo, uint16_t angle) {
    uint16_t compare_val = (angle / (float)(180.0/(servo->deg180 - servo->deg0))) + servo->deg0;
    XMC_CCU4_SLICE_SetTimerCompareMatch(servo->slice, compare_val);
    XMC_CCU4_EnableShadowTransfer(servo->module, 0xffffffff);
}