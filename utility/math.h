#ifndef  __UTILITY_MATH_H__
#define  __UTILITY_MATH_H__

#include <stdint.h>
uint16_t map16(
    uint16_t input, 
    uint16_t input_low, uint16_t input_high, 
    uint16_t output_low, uint16_t output_high
);

// Clamps a given input between a given min and max 
uint16_t clamp16(
    const uint16_t input,
    const uint16_t min,
    const uint16_t max
);

#endif //__UTILITY_MATH_H__