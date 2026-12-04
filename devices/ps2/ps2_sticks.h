#ifndef  __DEVICES_PS2_ANALOG_H__
#define  __DEVICES_PS2_ANALOG_H__

#include <stdint.h>

typedef struct PS2_stick_t {
    uint8_t x_direction;
    uint8_t y_direction;
} PS2_stick;

typedef struct PS2_sticks_t {
    PS2_stick right_stick;
    PS2_stick left_stick;
} PS2_sticks;

// Size must be 4
void PS2_sticks_init_from_bytes(PS2_sticks *sticks, uint8_t *bytes, uint8_t size);

#endif //__DEVICES_PS2_ANALOG_H__