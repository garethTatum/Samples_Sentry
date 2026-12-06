#include "drivers/robot_telemetry.h"
#include "utility/serial_protocol.h"

#include <stdio.h>

void Robot_telemetry_update(char mode, const Robot_arm *arm,
                            Pixy2_result camera_result, const Pixycam_block *block)
{
    static uint32_t sequence;
    static char previous_mode;
    static unsigned int polls_since_send;

    if (++polls_since_send < 2 && mode == previous_mode) {
        return;
    }

    const bool automatic = mode == 'a';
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

    char fields[224];
    int length = snprintf(fields, sizeof(fields),
        ",\"mode\":\"%s\",\"pan_adc\":%u,\"tilt_adc\":%u,\"pan_position\":%d,\"tilt_position\":%d,\"camera\":\"%s\",\"target\":%s",
        automatic ? "auto" : "manual",
        (unsigned int)arm->tp.raw_position, (unsigned int)arm->tt.raw_position,
        (int)arm->tp.position, (int)arm->tt.position, camera, target);
    if (length >= 0 && (size_t)length < sizeof(fields)
        && Serial_protocol_send("status", sequence + 1, fields)) {
        ++sequence;
        previous_mode = mode;
        polls_since_send = 0;
    }
}
