#ifndef  __PIXYCAM_VERSION_H__
#define  __PIXYCAM_VERSION_H__

#include <stdint.h>

typedef struct Pixycam_version_t {
    uint16_t hardware;
    uint8_t firmware_major;
    uint8_t firmware_minor;
    uint16_t firmware_build;
    char firmware_type[10];
} Pixycam_version;


void Pixycam_version_print(Pixycam_version *pixy_ver);

    #endif //__PIXYCAM_VERSION_H__