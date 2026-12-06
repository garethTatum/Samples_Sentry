#include "devices/ps2/ps2_sticks.h"
#include "utility/log.h"

#include <stdint.h>

void PS2_sticks_init_from_bytes(PS2_sticks *sticks, uint8_t *bytes, uint8_t size) {
    if (size != 4) {
        LOG_ERROR("Number of bytes to initialize analog sticks NOT 4\n");
        return;
    }
    sticks->right_stick.x_direction = bytes[0];
    sticks->right_stick.y_direction = bytes[1];
    sticks->left_stick.x_direction = bytes[2];
    sticks->left_stick.y_direction = bytes[3];
}