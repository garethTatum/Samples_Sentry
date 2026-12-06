#include "drivers/robot_telemetry.h"
#include "utility/serial_protocol.h"

#include <stdio.h>
#include <string.h>

void Robot_telemetry_update(const char *page, const char *selected, const Robot_arm *arm,
                            Pixy2_result camera_result, const Pixycam_block *block)
{
    static uint32_t sequence;
    static const char *previous_page;
    static const char *previous_selected;
    static unsigned int polls_since_send;

    if (++polls_since_send < 2 && page == previous_page && selected == previous_selected) {
        return;
    }

    const bool automatic = strcmp(page, "auto") == 0;
    const char *camera = !automatic ? "inactive" : camera_result == PIXY_OK ? "ok" : "error";
    char target[80] = "null";
    if (automatic && camera_result == PIXY_OK && block != NULL) {
        int length = snprintf(target, sizeof(target),
            "{\"signature\":%u,\"x\":%u,\"y\":%u,\"w\":%u,\"h\":%u}",
            (unsigned int)block->signature, (unsigned int)block->x, (unsigned int)block->y,
            (unsigned int)block->w, (unsigned int)block->h);
        if (length < 0 || (size_t)length >= sizeof(target)) {
            return;
        }
    }

    char fields[256];
    int length = snprintf(fields, sizeof(fields),
        ",\"page\":\"%s\",\"selected\":\"%s\",\"pan_adc\":%u,\"tilt_adc\":%u,\"pan_position\":%d,\"tilt_position\":%d,\"camera\":\"%s\",\"target\":%s",
        page, selected,
        (unsigned int)arm->tp.raw_position, (unsigned int)arm->tt.raw_position,
        (int)arm->tp.position, (int)arm->tt.position, camera, target);
    if (length >= 0 && (size_t)length < sizeof(fields)
        && Serial_protocol_send("status", sequence + 1, fields)) {
        ++sequence;
        previous_page = page;
        previous_selected = selected;
        polls_since_send = 0;
    }
}
