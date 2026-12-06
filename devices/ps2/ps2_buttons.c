#include "devices/ps2/ps2_buttons.h"

void PS2_button_set_init_from_bytes(PS2_button_set *button_set, uint8_t *bytes, uint8_t size) {
    if (size != 2) {
        LOG_ERROR("Number of bytes to initialize button set NOT 4\n");
        return;
    }
    uint16_t temp = bytes[0] | bytes[1] << 8;

    // Technically the line is NORMALLY high, so setting a bit sets it LOW. As such, we need to 
    // negate this to get the bits that are set.
    *button_set = ~temp;
}

const char *PS2_button_to_label(PS2_button button) {
    const char *button_labels[BUTTONS_MAX] = {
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

    switch (button) {
        case SELECT:   return button_labels[0];
        case L3:       return button_labels[1];
        case R3:       return button_labels[2];
        case START:    return button_labels[3];
        case UP:       return button_labels[4];
        case RIGHT:    return button_labels[5];
        case DOWN:     return button_labels[6];
        case LEFT:     return button_labels[7];
        case L2:       return button_labels[8];
        case R2:       return button_labels[9];
        case L1:       return button_labels[10];
        case R1:       return button_labels[11];
        case TRIANGLE: return button_labels[12];
        case CIRCLE:   return button_labels[13];
        case X:        return button_labels[14];
        case SQUARE:   return button_labels[15];
        default:       return "UNKNOWN";
    }
}

void PS2_button_print_active(PS2_button_set *buttons) {
    if (*buttons == 0) {
        LOG_DEBUG("Active buttons: NONE\n");
        return;
    } 

    LOG_DEBUG("Active buttons: ");
    const char *separator = "";
    for (PS2_button btn = 0; btn < BUTTONS_MAX; ++btn) {
        if (*buttons & (1u << btn)) {
            LOG("%s%s", separator, PS2_button_to_label(btn));
            separator = ", ";
        }
    }
    LOG("\n");
}

bool PS2_button_includes(PS2_button_set *button_input, PS2_button query) {
    return (*button_input & (1u << query)) == (1u << query);
}