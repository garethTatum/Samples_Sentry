#ifndef  __PIXYCAM_BLOCKS_H__
#define  __PIXYCAM_BLOCKS_H__

#include <stdint.h>

typedef struct Pixycam_block_t {
    uint16_t signature;
    uint16_t x;
    uint16_t y;
    uint16_t w;
    uint16_t h;
    int16_t  angle;
    uint8_t  index;
    uint8_t  age;
} Pixycam_block;

void Pixycam_block_print(Pixycam_block *block);

#endif //__PIXYCAM_BLOCKS_H__