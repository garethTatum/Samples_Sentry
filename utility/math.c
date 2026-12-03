#include "utility/math.h"

uint16_t map16(
    uint16_t input, 
    uint16_t input_low, uint16_t input_high, 
    uint16_t output_low, uint16_t output_high
) {
    return (input - input_low) * (output_high - output_low) / (input_high - input_low) + output_low;
} 

int16_t signed_map16(
    int16_t input, 
    int16_t input_low, int16_t input_high, 
    int16_t output_low, int16_t output_high
) {
    return (input - input_low) * (output_high - output_low) / (input_high - input_low) + output_low;
} 

uint16_t clamp16(
    const uint16_t input,
    const uint16_t min,
    const uint16_t max
) {
    return input < min ? min : (input > max ? max : input);
}

int16_t signed_clamp16(
    const int16_t input,
    const int16_t min,
    const int16_t max
) {
    return input < min ? min : (input > max ? max : input);
}

double double_clamp(
    const double input,
    const double min,
    const double max
) {
        return input < min ? min : (input > max ? max : input);
}