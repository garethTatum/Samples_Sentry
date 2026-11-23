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

void Uart_print_status(XMC_UART_CH_STATUS_FLAG_t status);

#endif //__UTILITY_UART_H__