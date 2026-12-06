#ifndef UTILITY_SERIAL_PROTOCOL_H
#define UTILITY_SERIAL_PROTOCOL_H

#include <stdbool.h>
#include <stdint.h>

// Send one version 1 JSON frame. Use trusted JSON for fields and a
// fixed message type. The fields string starts with a comma or is empty.
bool Serial_protocol_send(const char *type, uint32_t sequence, const char *fields);

#endif
