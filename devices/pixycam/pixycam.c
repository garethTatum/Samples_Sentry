#include "devices/pixycam/pixycam.h"
#include "utility/log.h"
#include "devices/pixycam/pixycam_constants.h"
#include <stdlib.h>

////////////////////////////////////////////////////
// Initialization functions
////////////////////////////////////////////////////
void Pixy2_init(Pixy2 *pixy, Uart *uart) {
    pixy->uart          = uart;
    pixy->buf           = (uint8_t *)malloc(PIXY_BUFFERSIZE);
    pixy->payload       = pixy->buf + PIXY_SEND_HEADER_SIZE;
    pixy->type          = 0;
    pixy->payload_len   = 0;
    pixy->checksum_sync = false;
}

Pixy2_result Pixy2_is_live(Pixy2 *pixy) {
    Pixycam_version version;
    for (unsigned int i = 0; i < 10000; ++i) {
        Pixy2_result version_result = Pixy2_get_version(pixy, &version);
        if (version_result == PIXY_OK) {
            return PIXY_OK;
        }
        XMC_Delay(5);
    }
    return PIXY_TIMEDOUT;
}

void Pixy2_destroy(Pixy2 *pixy) {
    free(pixy->buf);
}

////////////////////////////////////////////////////
// IO functions
////////////////////////////////////////////////////
Pixy2_result Pixy2_send_packet(Pixy2 *pixy) {
    // Send the checksum
    pixy->buf[0] = PIXY_NO_CHECKSUM_SYNC & 0xff;
    pixy->buf[1] = PIXY_NO_CHECKSUM_SYNC >> 8;

    // Set the type
    pixy->buf[2] = pixy->type;

    // Set the length
    pixy->buf[3] = pixy->payload_len;

    // Send the packet
    Uart_result uart_res = Uart_tx_8bit(pixy->uart, &pixy->buf[0], PIXY_BUFFERSIZE, pixy->payload_len + PIXY_SEND_HEADER_SIZE); 
    switch (uart_res) {
        case TX_SUCCESS:     return PIXY_OK;
        case TX_BUFFER_FULL: return PIXY_BUFFER_FULL;
        case FAILURE:        return PIXY_SEND_ERROR;
        default:             return PIXY_ERROR;
    }
}

Pixy2_result Pixy2_sync_packet_start(Pixy2 *pixy) {
    uint8_t iters = 0, retries = 0, recv_char = 0, prev_recv_char = 0;
    size_t bytes_read;

    while (true) {
        Uart_result res = Uart_rx_8bit(pixy->uart, &recv_char, 1, &bytes_read);
        if (res == RX_BUFFER_FULL && bytes_read > 0) {
            // Because the byte stream is little endian, 
            // prev is LSB, and this is MSB
            uint16_t start = (recv_char << 8) | prev_recv_char;
            prev_recv_char = recv_char;
            switch (start) {
                case PIXY_CHECKSUM_SYNC: {
                    // Set the first 2 bytes as the checksum sync
                    pixy->buf[0] = prev_recv_char;
                    pixy->buf[1] = recv_char;

                    // Don't look for a checksum
                    pixy->checksum_sync = true;

                    return PIXY_OK;
                }
                case PIXY_NO_CHECKSUM_SYNC: {
                    // Set the first 2 bytes as the checksum sync
                    pixy->buf[0] = prev_recv_char;
                    pixy->buf[1] = recv_char;
                   
                    // Don't look for a checksum
                    pixy->checksum_sync = false;
                    return PIXY_OK;
                }
                // otherwise fall through
            }
           
            // Try receiving 4 characters
            if (iters >= 4) {
                // Try retrying up to 4 times
                if (retries >= 4) {
                    return PIXY_RECV_ERROR;
                }

                // Delay the next retry for a bit
                XMC_Delay(25);

                // Increase retry count
                retries++;

                // Reset iterations
                iters = 0;
            }
        }
    }
} 

Pixy2_result Pixy2_recv_packet(Pixy2 *pixy) {
    Pixy2_result sync_packet_start = Pixy2_sync_packet_start(pixy);
    if (sync_packet_start != PIXY_OK) return sync_packet_start;

    if (pixy->checksum_sync) {
        // Start receiving 2 bytes into the message because checksum_sync is there.
        size_t bytes_read;
        Uart_result uart_recv_result = Uart_rx_8bit(pixy->uart, &pixy->buf[2], 4, &bytes_read);

        // We want to read all 4 bytes. It would be an error if we read less than 4 bytes.
        if (uart_recv_result != RX_BUFFER_FULL || bytes_read != 4) {
            return PIXY_RECV_ERROR;
        }

        // Parse out the type and len
        pixy->type = pixy->buf[2];
        pixy->payload_len = pixy->buf[3];

        // Parse out the checksum
        uint16_t supposed_checksum = *(uint16_t *)&pixy->buf[4];

        // Receive the payload
        uint16_t actual_checksum;
        uart_recv_result = Uart_rx_8bit_with_checksum(pixy->uart, &pixy->buf[6], pixy->payload_len, &bytes_read, &actual_checksum);

        // We want to read all `payload_len` bytes. It would be an error if we read less than this.
        if (uart_recv_result != RX_BUFFER_FULL || bytes_read != pixy->payload_len) {
            return PIXY_RECV_ERROR;
        }

        if (supposed_checksum != actual_checksum) {
            return PIXY_RECV_CHECKSUM_DIFF;
        }
        
        // The payload with a checksum is located 6 bytes after the start
        pixy->payload = &pixy->buf[6];
    } else {
        // Start receiving 2 bytes into the message because checksum_sync is there.
        size_t bytes_read;
        Uart_result uart_recv_result = Uart_rx_8bit(pixy->uart, &pixy->buf[2], 2, &bytes_read);

        // We want to read all 2 bytes. It would be an error if we read less than 2 bytes.
        if (uart_recv_result != RX_BUFFER_FULL || bytes_read != 2) {
            return PIXY_RECV_ERROR;
        }

        // Parse out the type and len
        pixy->type = pixy->buf[2];
        pixy->payload_len = pixy->buf[3];

        // Receive payload
        uart_recv_result = Uart_rx_8bit(pixy->uart, &pixy->buf[4], pixy->payload_len, &bytes_read);

        // We want to read all `payload_len` bytes. It would be an error if we read less than this.
        if (uart_recv_result != RX_BUFFER_FULL || bytes_read != pixy->payload_len) {
            return PIXY_RECV_ERROR;
        }
        
        // The payload when there is no checksum is located 4 bytes after the start
        pixy->payload = &pixy->buf[4];
    }

    return PIXY_OK;
}

////////////////////////////////////////////////////
// Device Getters
////////////////////////////////////////////////////
Pixy2_result Pixy2_get_version(Pixy2 *pixy, Pixycam_version *pixy_ver) {
    pixy->type = PIXY_TYPE_REQUEST_VERSION;
    pixy->payload_len = 0;

    Pixy2_result send_res = Pixy2_send_packet(pixy);
    if (send_res != PIXY_OK) return send_res;

    XMC_Delay(5);

    Pixy2_result recv_res = Pixy2_recv_packet(pixy);
    if (recv_res == PIXY_OK) {
        *pixy_ver = *(Pixycam_version *) &pixy->payload[0];
    }
    return recv_res;
}

Pixy2_result Pixy2_get_resolution(Pixy2 *pixy, uint16_t *frame_width, uint16_t *frame_height) {
    pixy->type = PIXY_TYPE_REQUEST_RESOLUTION;
    pixy->payload_len = 1;

    // According to the documentation, we must set the first (and only) byte
    // of the payload for a get resolution to 0 because the argument is reserved
    // for future use.
    pixy->buf[PIXY_SEND_HEADER_SIZE] = 0; 

    Pixy2_result send_res = Pixy2_send_packet(pixy);
    if (send_res != PIXY_OK) return send_res;

    XMC_Delay(5);

    Pixy2_result recv_res = Pixy2_recv_packet(pixy);
    if (recv_res == PIXY_OK) {
        *frame_width = *(uint16_t *) (pixy->payload);
        *frame_height = *(uint16_t *) (pixy->payload + sizeof(uint16_t));
    }
    return recv_res;
}

Pixy2_result Pixy2_get_fps(Pixy2 *pixy, int8_t *fps) {
    pixy->type = PIXY_TYPE_REQUEST_FPS;
    pixy->payload_len = 0;

    Pixy2_result send_res = Pixy2_send_packet(pixy);
    if (send_res != PIXY_OK) return send_res;

    XMC_Delay(5);

    Pixy2_result recv_res = Pixy2_recv_packet(pixy);
    if (recv_res == PIXY_OK && pixy->payload_len == 4) {
        if (pixy->payload_len == 4) {
            uint32_t raw_result = *(uint32_t *)pixy->payload;
            *fps = (int8_t)raw_result;
            return PIXY_OK;
        } 
        return PIXY_RECV_ERROR;
    }

    return recv_res;
}

Pixy2_result Pixy2_get_blocks(Pixy2 *pixy, bool wait, uint8_t sigmap, uint8_t max_blocks, Pixycam_block *blocks, uint8_t *blocks_written) {
    while (true) {
        pixy->type = PIXY_CCC_REQUEST_BLOCKS;
        pixy->payload_len = 2;
        pixy->buf[PIXY_SEND_HEADER_SIZE] = sigmap;
        pixy->buf[PIXY_SEND_HEADER_SIZE+1] = max_blocks;

        // Try to send the request
        Pixy2_result send_res = Pixy2_send_packet(pixy);
        if (send_res != PIXY_OK) return send_res;

        // Need a little delay before recving
        XMC_Delay(5);

        // Try to get the response
        Pixy2_result recv_res = Pixy2_recv_packet(pixy);
        if (recv_res != PIXY_OK) {
            return PIXY_RECV_ERROR;
        }

        // If we get the response back, write it out
        if (pixy->type == PIXY_CCC_RESPONSE_BLOCKS) {
            *blocks_written = pixy->payload_len / sizeof(Pixycam_block);
            for (uint8_t i = 0; i < *blocks_written && i < max_blocks; ++i) {
                blocks[i] = *(Pixycam_block *) (pixy->payload + sizeof(Pixycam_block) * i);
            }
            return PIXY_OK;
        } 
       
        // If there is an error
        if (pixy->type == PIXY_TYPE_RESPONSE_ERROR) {
            if ((int8_t)pixy->payload[0] == PIXY_RESULT_BUSY) {
                // Maybe its because the pixy is busy
                if (!wait) {
                    return PIXY_BUSY; 
                }
            } else if ((int8_t)pixy->payload[0] == PIXY_RESULT_PROG_CHANGING) {
                // Otherwise something is wrong!
                return PIXY_ERROR;
            }
        }

        // Give a millisecond of latency to not thrash Pixy with requests.
        XMC_Delay(1);
    }
}

////////////////////////////////////////////////////
// Device Setters
////////////////////////////////////////////////////
Pixy2_result Pixy2_change_program(Pixy2 *pixy, const char *program) {
    pixy->payload_len = PIXY_MAX_PROGNAME;
    pixy->type = PIXY_TYPE_REQUEST_CHANGE_PROG;

    // Copy into payload
    strncpy((char *)&pixy->buf[PIXY_SEND_HEADER_SIZE], program, PIXY_MAX_PROGNAME);

    Pixy2_result send_res = Pixy2_send_packet(pixy);
    if (send_res != PIXY_OK) return send_res;

    XMC_Delay(5);

    Pixy2_result recv_res = Pixy2_recv_packet(pixy);
    if (recv_res == PIXY_OK) {
        if (pixy->payload_len == 4) {
        // What is received?
            // LOG_DEBUG("What is this??: %08X\n", *(uint32_t *)pixy->payload);
            return PIXY_OK;
        }
        return PIXY_RECV_ERROR;
    }
    
    return recv_res;
}

Pixy2_result Pixy2_set_lamp(Pixy2 *pixy, uint8_t upper, uint8_t lower) {
    pixy->payload_len = 2;
    pixy->type = PIXY_TYPE_REQUEST_LAMP;
    pixy->buf[PIXY_SEND_HEADER_SIZE] = upper;
    pixy->buf[PIXY_SEND_HEADER_SIZE+1] = upper;
    
    Pixy2_result send_res = Pixy2_send_packet(pixy);
    if (send_res != PIXY_OK) return send_res;

    XMC_Delay(5);

    Pixy2_result recv_res = Pixy2_recv_packet(pixy);
    if (recv_res == PIXY_OK) {
        if (pixy->payload_len == 4) {
        // What is received?
            // LOG_DEBUG("What is this??: %08X\n", *(uint32_t *)pixy->payload);
            return PIXY_OK;
        }
        return PIXY_RECV_ERROR;
    }

    return recv_res;
}

Pixy2_result Pixy2_set_led(Pixy2 *pixy, uint8_t r, uint8_t g, uint8_t b) {
    pixy->payload_len = 3;
    pixy->type = PIXY_TYPE_REQUEST_LED;
    pixy->buf[PIXY_SEND_HEADER_SIZE] = r;
    pixy->buf[PIXY_SEND_HEADER_SIZE+1] = g;
    pixy->buf[PIXY_SEND_HEADER_SIZE+2] = b;
    
    Pixy2_result send_res = Pixy2_send_packet(pixy);
    if (send_res != PIXY_OK) return send_res;

    XMC_Delay(5);

    Pixy2_result recv_res = Pixy2_recv_packet(pixy);
    if (recv_res == PIXY_OK) {
        if (pixy->payload_len == 4) {
        // What is received?
            // LOG_DEBUG("What is this??: %08X\n", *(uint32_t *)pixy->payload);
            return PIXY_OK;
        }
        return PIXY_RECV_ERROR;
    }

    return recv_res;
}

Pixy2_result Pixy2_set_camera_brightness(Pixy2 *pixy, uint8_t brightness) {
    pixy->payload_len = 1;
    pixy->type = PIXY_TYPE_REQUEST_BRIGHTNESS;
    pixy->buf[PIXY_SEND_HEADER_SIZE] = brightness;
    
    Pixy2_result send_res = Pixy2_send_packet(pixy);
    if (send_res != PIXY_OK) return send_res;

    XMC_Delay(5);

    Pixy2_result recv_res = Pixy2_recv_packet(pixy);
    if (recv_res == PIXY_OK) {
        if (pixy->payload_len == 4) {
        // What is received?
            // LOG_DEBUG("What is this??: %08X\n", *(uint32_t *)pixy->payload);
            return PIXY_OK;
        }
        return PIXY_RECV_ERROR;
    }

    return recv_res;
}

Pixy2_result Pixy2_set_servos(Pixy2 *pixy, int16_t servo_0, int16_t servo_1) {
    pixy->payload_len = 4;
    pixy->type = PIXY_TYPE_REQUEST_SERVO;
    *(int16_t *) (pixy->buf + PIXY_SEND_HEADER_SIZE)     = servo_0;
    *(int16_t *) (pixy->buf + PIXY_SEND_HEADER_SIZE + 2) = servo_1;
    
    Pixy2_result send_res = Pixy2_send_packet(pixy);
    if (send_res != PIXY_OK) return send_res;

    XMC_Delay(5);

    Pixy2_result recv_res = Pixy2_recv_packet(pixy);
    if (recv_res == PIXY_OK) {
        if (pixy->payload_len == 4) {
        // What is received?
            // LOG_DEBUG("What is this??: %08X\n", *(uint32_t *)pixy->payload);
            return PIXY_OK;
        }
        return PIXY_RECV_ERROR;
    }

    return recv_res;
}