#include "utility/uart.h"

void Uart_init(Uart *uart, XMC_USIC_CH_t *const channel) {
    uart->channel     = channel;
    uart->initialized = true;
}

Uart_result Uart_tx(Uart *uart, const uint16_t *data, const size_t buf_len, const size_t num_to_send) {
    // Lowkey, it might not be valid to do this...
    if (!uart || !uart->initialized) {
        return FAILURE;
    }

    for (const uint16_t *b = data; b < data + num_to_send; ++b) {
        XMC_UART_CH_Transmit(uart->channel, *b);
    }

    return TX_SUCCESS;
}

Uart_result Uart_rx(Uart *uart, uint16_t *data, const size_t buf_len, size_t *bytes_read) {
    // Lowkey, it might not be valid to do this...
    if (!uart || !uart->initialized) {
        return FAILURE;
    }
    
    *bytes_read = 0;
    while(!XMC_USIC_CH_RXFIFO_IsEmpty(uart->channel)) {
        if (*bytes_read == buf_len) {
            return RX_BUFFER_FULL;
        }
        
        data[*bytes_read++] = XMC_USIC_CH_RXFIFO_GetData(uart->channel);
    }

    if (*bytes_read == 0) {
        return RX_NO_DATA;
    }

    return RX_SUCCESS;
}