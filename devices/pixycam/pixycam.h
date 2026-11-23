#ifndef  __PIXYCAM_PIXYCAM_H__
#define  __PIXYCAM_PIXYCAM_H__

#include <stdbool.h>
#include <stdint.h>
#include <xmc_uart.h>

#include "utility/uart.h"

#include "devices/pixycam/pixycam_constants.h"
#include "devices/pixycam/pixycam_version.h"
#include "devices/pixycam/pixycam_blocks.h"

typedef struct Pixy2_t {
    Uart    *uart;         // A UART connection
    uint8_t *buf;          // A heap-allocated PIXY_BUFFERSIZE length buffer.
    uint8_t *payload;      // A view into the buf that starts after header (4 bytes in)
    uint8_t type;          // Type of packet being sent
    uint8_t payload_len;   // Length of the payload = packet - PIXY_BUFFERSIZE
    bool    checksum_sync; // Whether the packet has a checksum field?
} Pixy2;

typedef enum Pixy2_result_t {
    PIXY_OK,
    PIXY_TIMEDOUT,
    PIXY_ERROR,
    PIXY_BUSY,
    PIXY_RECV_ERROR,
    PIXY_RECV_CHECKSUM_DIFF,
    PIXY_SEND_ERROR,
    PIXY_BUFFER_FULL,
} Pixy2_result;

void Pixy2_init(Pixy2 *pixy, Uart *uart);
void Pixy2_destroy(Pixy2 *pixy);

/**
 * Send a packet over UART to the Pixy from the cached buffer
 */
Pixy2_result Pixy2_send_packet(Pixy2 *pixy);

/**
 * Consume bytes until we reach the PIXY_CHECKSUM_[NO_]SYNC sequences.
 */
Pixy2_result Pixy2_sync_packet_start(Pixy2 *pixy);

/**
 * Parse a packet into the cached buffer
 */
Pixy2_result Pixy2_recv_packet(Pixy2 *pixy);

/**
 * Check to see if the pixy is live.
 * 
 * @param pixy Pointer to initialized pixy object
 */
Pixy2_result Pixy2_is_live(Pixy2 *pixy);

/**
 * Get the version of from the pixycam
 * 
 * @param pixy Pointer to initialized pixy object
 * @param[out] pixy_ver Pointer to empty Pixycam_version struct to fill
 */
Pixy2_result Pixy2_get_version(Pixy2 *pixy, Pixycam_version *pixy_ver);

/**
 * Get the resolution of the pixycam
 * 
 * @param pixy Pointer to initialized pixy object
 * @param[out] frame_width Pointer to place returned frame width
 * @param[out] frame_height Pointer to place returned frame height
 */
Pixy2_result Pixy2_get_resolution(Pixy2 *pixy, uint16_t *frame_width, uint16_t *frame_height);

/**
 * Get the frames per second of the camera
 * 
 * @param pixy Pointer to initialized pixy object
 * @param[out] fps Pointer to place returned frames per second
 */
Pixy2_result Pixy2_get_fps(Pixy2 *pixy, int8_t *fps);


/**
 * Get blocks corresponding to a certain signature map
 * 
 * @param pixy Pointer to initialized pixy object
 * @param wait Whether to wait for data to come in.
 * @param sigmap The signatures to get blocks for
 * @param max_blocks Max number of blocks to get
 * @param[out] blocks Where to place received blocks
 * @param[out] blocks_written How many blocks were placed into the array
 */
Pixy2_result Pixy2_get_blocks(Pixy2 *pixy, bool wait, uint8_t sigmap, uint8_t max_blocks, Pixycam_block *blocks, uint8_t *blocks_written);

/**
 * Set the current program running on the Pixy
 * 
 * @param pixy Pointer to initialized pixy object
 * @param program Program string
 */
Pixy2_result Pixy2_change_program(Pixy2 *pixy, const char *program);

/**
 * Set the upper and lower lamp brightnesses
 * 
 * @param pixy Pointer to initialized pixy object
 * @param upper Upper lamp brightness
 * @param lower Lower lamp brightness
 */
Pixy2_result Pixy2_set_lamp(Pixy2 *pixy, uint8_t upper, uint8_t lower);

/**
 * Set the LED color on the Pixy
 * 
 * @param pixy Pointer to initialized pixy object
 * @param r Red component of color
 * @param g Green component of color
 * @param b Blue component of color
 */
Pixy2_result Pixy2_set_led(Pixy2 *pixy, uint8_t r, uint8_t g, uint8_t b);

/**
 * Set the camera brightness on the Pixy
 * 
 * @param pixy Pointer to initialized pixy object
 * @param brightness Brightness to set camera to
 */
Pixy2_result Pixy2_set_camera_brightness(Pixy2 *pixy, uint8_t brightness);

/**
 * Set the servo rotations on the Pixy
 * 
 * @param pixy Pointer to initialized pixy object
 * @param servo_0 Servo 0 Rotation
 * @param servo_1 Servo 1 Rotation
 */
Pixy2_result Pixy2_set_servos(Pixy2 *pixy, int16_t servo_0, int16_t servo_1);

#endif //__PIXYCAM_PIXYCAM_H__