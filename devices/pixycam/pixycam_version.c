#include "devices/pixycam/pixycam_version.h"

#include "utility/log.h"

void Pixycam_version_print(Pixycam_version *pixy_ver) {
    LOG_DEBUG("hardware ver: 0x%x firmware ver: %d.%d.%d %s\n", 
        pixy_ver->hardware, 
        pixy_ver->firmware_major, 
        pixy_ver->firmware_minor, 
        pixy_ver->firmware_build, 
        pixy_ver->firmware_type);
}