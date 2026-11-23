#include "devices/pixycam/pixycam.h"
#include "devices/pixycam/pixycam_constants.h"
#include <stdlib.h>

void Pixy2_init(Pixy2 *pixy, Uart *uart) {
    pixy->uart = uart;
    pixy->buf  = (uint8_t *)malloc(PIXY_BUFFERSIZE);
    pixy->buf_payload = pixy->buf + PIXY_SEND_HEADER_SIZE;
    pixy->type = 0;
    pixy->length = 0;
    pixy->cs = false;
}

void Pixy2_destroy(Pixy2 *pixy) {
    free(pixy->buf);
}