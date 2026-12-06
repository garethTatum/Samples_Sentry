#include "devices/pixycam/pixycam_blocks.h"
#include "devices/pixycam/pixycam_constants.h"

#include <stdbool.h>
#include "utility/log.h"

void Pixycam_block_print(Pixycam_block *block) {
    if (block->signature > PIXY_CCC_MAX_SIGNATURE) {
        // This is a color code because it contains more than 1 signature
        bool found_char = false;
        int sig_index = 0;
        char sig[6];
        for (int i = 12; i >= 0; i -= 3) {
            char d = (block->signature >> i) & 0x07;

            if (d > 0 && !found_char) {
                found_char = true;
            }

            if (found_char) {
                sig[sig_index] = d + '0';
                sig_index += 1;
            }
        }
        sig[sig_index] = '\0';
        LOG_DEBUG("CC block sig: %s (%d decimal) x: %d y: %d width: %d height: %d angle: %d index: %d age: %d\n", 
            sig, block->signature, block->x, block->y, block->w, block->h, block->angle, block->index, block->age);
    } else {
        // Regular block has angle always 0 so no need to print.
        LOG_DEBUG("sig: %d x: %d y: %d width: %d height: %d index: %d age: %d\n", 
            block->signature, block->x, block->y, block->w, block->h, block->index, block->age);
    }
}