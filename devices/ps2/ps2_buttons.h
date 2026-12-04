#ifndef  __DEVICES_PS2_BUTTONS_H__
#define  __DEVICES_PS2_BUTTONS_H__

// For the sake of the buttons, we will append 
// the 2 button bytes into 1 uint16_t in "little endian" form.
// E.g. 0x_B1_B0.

#include "utility/log.h"
#include <stdint.h>
#include <stdbool.h>

typedef uint16_t PS2_button_set;

typedef enum PS2_button_t {
    SELECT   = 0,
    L3       = 1,
    R3       = 2,
    START    = 3,
    UP       = 4,
    RIGHT    = 5,
    DOWN     = 6,
    LEFT     = 7,
    L2       = 8,
    R2       = 9,
    L1       = 10,
    R1       = 11,
    TRIANGLE = 12,
    CIRCLE   = 13,
    X        = 14,
    SQUARE   = 15,
    BUTTONS_MAX      = 16
} PS2_button;

static const char *button_labels[BUTTONS_MAX] = {
    "SELECT",
    "L3",
    "R3",
    "START",
    "UP",
    "RIGHT",
    "DOWN",
    "LEFT",
    "L2",
    "R2",
    "L1",
    "R1",
    "TRIANGLE",
    "CIRCLE",
    "X",
    "SQUARE",
};

void PS2_button_set_init_from_bytes(PS2_button_set *button_set, uint8_t *bytes, uint8_t size);
const char *PS2_button_to_label(PS2_button button);
void PS2_button_print_active(PS2_button_set *buttons);
bool PS2_button_includes(PS2_button_set *button_input, PS2_button query);

#endif //__DEVICES_PS2_BUTTONS_H__
