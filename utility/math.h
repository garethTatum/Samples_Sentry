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

int16_t signed_map16(
    int16_t input, 
    int16_t input_low, int16_t input_high, 
    int16_t output_low, int16_t output_high
);

int16_t signed_clamp16(
    const int16_t input,
    const int16_t min,
    const int16_t max
);

double double_clamp(
    const double input,
    const double min,
    const double max
);


#endif //__UTILITY_MATH_H__