#ifndef DRIVERS_ROBOT_TELEMETRY_H
#define DRIVERS_ROBOT_TELEMETRY_H

#include "devices/pixycam/pixycam.h"
#include "devices/robot_arm/robot_arm.h"

// A null block means the camera returned no detection or is inactive.
void Robot_telemetry_update(const char *page, const char *selected, const Robot_arm *arm,
                            Pixy2_result camera_result, const Pixycam_block *block,
                            const double pan_terms[3], const double tilt_terms[3]);

#endif
