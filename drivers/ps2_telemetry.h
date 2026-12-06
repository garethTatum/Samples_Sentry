#ifndef DRIVERS_PS2_TELEMETRY_H
#define DRIVERS_PS2_TELEMETRY_H

#include "devices/ps2/ps2.h"

void PS2_telemetry_update(PS2_result status, const PS2_poll *poll);

#endif
