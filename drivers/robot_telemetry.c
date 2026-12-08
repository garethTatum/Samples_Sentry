#include "drivers/robot_telemetry.h"
#include "utility/serial_protocol.h"

#include <stdio.h>
#include <string.h>

void Robot_telemetry_update(const char *page, const char *selected, const Robot_arm *arm,
                            Pixy2_result camera_result, const Pixycam_block *block,
                            const double pan_terms[3], const double tilt_terms[3])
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
    char target[112] = "null";
    if (automatic && camera_result == PIXY_OK && block != NULL) {
        int length = snprintf(target, sizeof(target),
            "{\"s\":%u,\"x\":%u,\"y\":%u,\"w\":%u,\"h\":%u,\"p\":%ld}",
            (unsigned int)block->signature, (unsigned int)block->x, (unsigned int)block->y,
            (unsigned int)block->w, (unsigned int)block->h, (long)(pan_terms[0] * 1000));
        if (length < 0 || (size_t)length >= sizeof(target)) {
            return;
        }
    }

    char fields[256];
    int length = snprintf(fields, sizeof(fields),
        ",\"p\":\"%s\",\"s\":\"%s\",\"a\":%u,\"b\":%u,\"n\":%d,\"m\":%d,\"c\":\"%s\",\"t\":%s",
        page, selected,
        (unsigned int)arm->tp.raw_position, (unsigned int)arm->tt.raw_position,
        (int)arm->tp.position, (int)arm->tt.position, camera, target);
    if (length < 0 || (size_t)length >= sizeof(fields)) return;

    if (automatic && camera_result == PIXY_OK && block != NULL) {
        const size_t remaining = sizeof(fields) - (size_t)length;
        // Keep the base status intact if the optional PID fields cannot be encoded.
        int extra = snprintf(fields + length, remaining, ",\"q\":[%ld,%ld,%ld,%ld,%ld]",
            (long)(pan_terms[1] * 1000), (long)(pan_terms[2] * 1000),
            (long)(tilt_terms[0] * 1000), (long)(tilt_terms[1] * 1000), (long)(tilt_terms[2] * 1000));
        if (extra < 0 || (size_t)extra >= remaining) fields[length] = '\0';
    }

    if (Serial_protocol_send("s", sequence + 1, fields)) {
        ++sequence;
        previous_page = page;
        previous_selected = selected;
        polls_since_send = 0;
    }
}
