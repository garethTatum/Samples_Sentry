#include "drivers/ps2_telemetry.h"
#include "utility/serial_protocol.h"

#include <stdio.h>
#include <stdlib.h>

enum { AXIS_THRESHOLD = 3, HEARTBEAT_POLLS = 20 };

static bool stick_changed(PS2_stick current, PS2_stick previous)
{
    return abs((int)current.x_direction - previous.x_direction) >= AXIS_THRESHOLD
        || abs((int)current.y_direction - previous.y_direction) >= AXIS_THRESHOLD;
}

static void format_stick(char output[24], bool valid, PS2_stick stick)
{
    if (valid) {
        snprintf(output, 24, "{\"x\":%u,\"y\":%u}",
            (unsigned int)stick.x_direction, (unsigned int)stick.y_direction);
    } else {
        snprintf(output, 24, "null");
    }
}

void PS2_telemetry_update(PS2_result status, const PS2_poll *poll)
{
    static uint32_t sequence;
    static unsigned int polls_since_send;
    static PS2_result previous_status;
    static PS2_poll previous;
    PS2_poll current = {0};

    if (status == PS2_SUCCESS) {
        current.buttons = poll->buttons;
        current.sticks_valid = poll->sticks_valid;
        if (current.sticks_valid) {
            current.sticks = poll->sticks;
        }
    }

    ++polls_since_send;
    if (sequence != 0 && status == previous_status
        && current.buttons == previous.buttons
        && current.sticks_valid == previous.sticks_valid
        && !stick_changed(current.sticks.left_stick, previous.sticks.left_stick)
        && !stick_changed(current.sticks.right_stick, previous.sticks.right_stick)
        && polls_since_send < HEARTBEAT_POLLS) {
        return;
    }

    char buttons[128] = "";
    size_t used = 0;
    for (PS2_button button = 0; button < BUTTONS_MAX; ++button) {
        if (PS2_button_includes(&current.buttons, button)) {
            int added = snprintf(buttons + used, sizeof(buttons) - used, "%s\"%s\"",
                used ? "," : "", PS2_button_to_label(button));
            if (added < 0 || (size_t)added >= sizeof(buttons) - used) {
                return;
            }
            used += (size_t)added;
        }
    }

    char left[24];
    char right[24];
    char fields[220];
    format_stick(left, current.sticks_valid, current.sticks.left_stick);
    format_stick(right, current.sticks_valid, current.sticks.right_stick);
    int length = snprintf(fields, sizeof(fields),
        ",\"connected\":%s,\"buttons\":[%s],\"left\":%s,\"right\":%s",
        status == PS2_SUCCESS ? "true" : "false", buttons, left, right);
    if (length >= 0 && (size_t)length < sizeof(fields)
        && Serial_protocol_send("ps2", sequence + 1, fields)) {
        ++sequence;
        polls_since_send = 0;
        previous_status = status;
        previous = current;
    }
}
