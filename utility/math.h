#ifndef  __UTILITY_MATH_H__
#define  __UTILITY_MATH_H__

#include <stdint.h>
static uint16_t map16(
    uint16_t input, 
    uint16_t input_low, uint16_t input_high, 
    uint16_t output_low, uint16_t output_high
) {
    return (input - input_low) * (output_high - output_low) / (input_high - input_low) + output_low;
} 

// Clamps a given input between a given min and max 
static uint16_t clamp16(
    const uint16_t input,
    const uint16_t min,
    const uint16_t max
) {
    return input < min ? min : (input > max ? max : input);
}

#endif //__UTILITY_MATH_H__