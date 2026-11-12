#ifndef  __UTILITY_UART_H__
#define  __UTILITY_UART_H__

#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include "xmc_uart.h"

typedef struct Uart_t {
    XMC_USIC_CH_t *channel;    
    bool initialized;
} Uart;

typedef enum Uart_result_t {
    FAILURE = 0,
    TX_SUCCESS,
    RX_NO_DATA,
    RX_BUFFER_FULL,
    RX_SUCCESS,
} Uart_result;

void        Uart_init(Uart *uart, XMC_USIC_CH_t *channel);
Uart_result   Uart_tx(Uart *uart, const uint16_t *data, const size_t buf_len, const size_t num_to_send);
Uart_result   Uart_rx(Uart *uart,       uint16_t *data, const size_t buf_len, size_t *bytes_read);

void print_uart_status(XMC_UART_CH_STATUS_FLAG_t status) {
    if (status == 0U) {
        puts("No UART status flags set");
        return;
    }

    // #flag converts the enum name into a string.
    #define PRINT_FLAG(flag)            \
        do {                           \
            if ((status & (flag)) != 0U) { \
                puts(#flag);           \
            }                          \
        } while (0)

    PRINT_FLAG(XMC_UART_CH_STATUS_FLAG_TRANSMISSION_IDLE);
    PRINT_FLAG(XMC_UART_CH_STATUS_FLAG_RECEPTION_IDLE);
    PRINT_FLAG(XMC_UART_CH_STATUS_FLAG_SYNCHRONIZATION_BREAK_DETECTED);
    PRINT_FLAG(XMC_UART_CH_STATUS_FLAG_COLLISION_DETECTED);
    PRINT_FLAG(XMC_UART_CH_STATUS_FLAG_RECEIVER_NOISE_DETECTED);
    PRINT_FLAG(XMC_UART_CH_STATUS_FLAG_FORMAT_ERROR_IN_STOP_BIT_0);
    PRINT_FLAG(XMC_UART_CH_STATUS_FLAG_FORMAT_ERROR_IN_STOP_BIT_1);
    PRINT_FLAG(XMC_UART_CH_STATUS_FLAG_RECEIVE_FRAME_FINISHED);
    PRINT_FLAG(XMC_UART_CH_STATUS_FLAG_TRANSMITTER_FRAME_FINISHED);
    PRINT_FLAG(XMC_UART_CH_STATUS_FLAG_TRANSFER_STATUS_BUSY);
    PRINT_FLAG(XMC_UART_CH_STATUS_FLAG_RECEIVER_START_INDICATION);
    PRINT_FLAG(XMC_UART_CH_STATUS_FLAG_DATA_LOST_INDICATION);
    PRINT_FLAG(XMC_UART_CH_STATUS_FLAG_TRANSMIT_SHIFT_INDICATION);
    PRINT_FLAG(XMC_UART_CH_STATUS_FLAG_TRANSMIT_BUFFER_INDICATION);
    PRINT_FLAG(XMC_UART_CH_STATUS_FLAG_RECEIVE_INDICATION);
    PRINT_FLAG(XMC_UART_CH_STATUS_FLAG_ALTERNATIVE_RECEIVE_INDICATION);
    PRINT_FLAG(XMC_UART_CH_STATUS_FLAG_BAUD_RATE_GENERATOR_INDICATION);

    #undef PRINT_FLAG
}

#endif //__UTILITY_UART_H__