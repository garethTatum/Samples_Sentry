#include "devices/pixycam/pixycam_version.h"

#include <stdio.h>

void Pixycam_version_print(Pixycam_version *pixy_ver) {
    printf("hardware ver: 0x%x firmware ver: %d.%d.%d %s\n", 
        pixy_ver->hardware, 
        pixy_ver->firmware_major, 
        pixy_ver->firmware_minor, 
        pixy_ver->firmware_build, 
        pixy_ver->firmware_type);
}