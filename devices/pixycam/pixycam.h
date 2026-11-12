#ifndef  __PIXYCAM_PIXYCAM_H__
#define  __PIXYCAM_PIXYCAM_H__

#include <stdbool.h>
#include <stdint.h>
#include <xmc_uart.h>

#include "utility/uart.h"

typedef struct Pixy2_t {
    uint8_t *buf;
    uint8_t *buf_payload;
    uint8_t type;
    uint8_t length;
    bool cs;
} Pixy2;

void Pixy2_init(Pixy2 *pixy);
void Pixy2_destroy(Pixy2 *pixy);


#endif //__PIXYCAM_PIXYCAM_H__