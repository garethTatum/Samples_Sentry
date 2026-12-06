#ifndef  __DEVICES_PS2_H__
#define  __DEVICES_PS2_H__

#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include "cybsp.h"
#include "cy_utils.h"
#include "utility/gpio_pin.h"

#include "devices/ps2/ps2_buttons.h"
#include "devices/ps2/ps2_sticks.h"

#define PS2_RX_FLAGS (XMC_SPI_CH_STATUS_FLAG_RECEIVE_INDICATION | \
                  XMC_SPI_CH_STATUS_FLAG_ALTERNATIVE_RECEIVE_INDICATION)

// Messages to communicate with PS2 chip
static const uint8_t ENTER_CONFIG_MODE_CODE[5] = {
    0x01, 0x43, 0x00, 0x01, 0x00
};
static const uint8_t EXIT_CONFIG_MODE_CODE[9] = {
        0x01, 0x43, 0x00, 0x00, 0x5A, 0x5A, 0x5A, 0x5A, 0x5A
};
static const uint8_t ENTER_ANALOG_MODE_CODE[9] = {
    0x01, 0x44, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00
};
    
static const uint8_t CONTROLLER_POLL_CODE[9] = {
    0x01, 0x42, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

typedef enum PS2_result_t {
    PS2_SUCCESS,
    PS2_TIMEOUT,
    PS2_STALE,
    PS2_FAILED,
    PS2_ANALOG
} PS2_result;

typedef struct PS2_t {
    uint16_t timeout_count;
    XMC_USIC_CH_t *spi_channel; // SPI0_HW
    Gpio_pin chip_select;           // XMC_GPIO_PORT0, PIN2
} PS2;

typedef struct PS2_poll_t {
    PS2_button_set buttons;
    PS2_sticks     sticks;
    bool sticks_valid;
} PS2_poll;

// Initialize struct
void ps2_init(PS2 *ps2, XMC_USIC_CH_t *spi_channel, Gpio_pin chip_select);

// Helper function to send/receive a byte over SPI
PS2_result ps2_byte(PS2 *ps2, uint8_t tx, uint8_t *rx, uint32_t timeout);

// Generic function to send bytes
PS2_result ps2_transmit_message(
    PS2 *ps2, 
    const uint8_t *message, uint8_t message_length,
    uint8_t *response, uint8_t max_response_length, uint8_t *bytes_returned, 
    uint32_t timeout, const char *debug_label
);

// Send messages to controller to control variuos modes
PS2_result ps2_enter_config_mode(PS2 *ps2);
PS2_result ps2_exit_config_mode(PS2 *ps2);
PS2_result ps2_enter_analog_mode(PS2 *ps2);

// Poll the controller for buttons/analog
PS2_result ps2_send_controller_poll(PS2 *ps2, PS2_poll *poll_result);

// Helper functions to print returned bytes.
void print_packet(const char *label, const volatile uint8_t *bytes, uint8_t length);

#endif //__DEVICES_PS2_H__