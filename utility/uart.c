#include "utility/uart.h"
#include "utility/log.h"

void Uart_init(Uart *uart, XMC_USIC_CH_t *const channel) {
    uart->channel     = channel;
    uart->initialized = true;
}

Uart_result Uart_tx(Uart *uart, const uint16_t *data, const size_t buf_len, const size_t num_to_send) {
    // TODO: Since garbage data may be in uart->initialized, this may not be valid...
    if (!uart || !uart->initialized) {
        return FAILURE;
    }

    const uint16_t *b = data;
    for (; b < data + num_to_send && b < data + buf_len; ++b) {
        XMC_UART_CH_Transmit(uart->channel, *b);
    }

    if (num_to_send > buf_len && b == data + buf_len) {
        return TX_BUFFER_FULL;
    }

    return TX_SUCCESS;
}

Uart_result Uart_tx_8bit(Uart *uart, const uint8_t *data, const size_t buf_len, const size_t num_to_send) {
    if (!uart || !uart->initialized) {
        return FAILURE;
    }

    const uint8_t *b = data;
    for (; b < data + num_to_send && b < data + buf_len; ++b) {
        XMC_UART_CH_Transmit(uart->channel, (const uint16_t)*b);
    }

    if (num_to_send > buf_len && b == data + buf_len) {
        return TX_BUFFER_FULL;
    }

    return TX_SUCCESS;
}

Uart_result Uart_rx(Uart *uart, uint16_t *data, const size_t buf_len, size_t *bytes_read) {
    if (!uart || !uart->initialized) {
        return FAILURE;
    }
    
    *bytes_read = 0;
    while(!XMC_USIC_CH_RXFIFO_IsEmpty(uart->channel)) {
        if (*bytes_read == buf_len) {
            return RX_BUFFER_FULL;
        }
        
        data[*bytes_read] = XMC_USIC_CH_RXFIFO_GetData(uart->channel);
        (*bytes_read) = (*bytes_read)+1;
    }

    if (*bytes_read == buf_len) {
        return RX_BUFFER_FULL;
    }
    if (*bytes_read == 0) {
        return RX_NO_DATA;
    }

    return RX_SUCCESS;
}

Uart_result Uart_rx_with_checksum(Uart *uart, uint16_t *data, const size_t buf_len, size_t *bytes_read, uint16_t *checksum) {
    if (!uart || !uart->initialized) {
        return FAILURE;
    }
    
    *bytes_read = 0;
    *checksum = 0;
    while(!XMC_USIC_CH_RXFIFO_IsEmpty(uart->channel)) {
        if (*bytes_read == buf_len) {
            return RX_BUFFER_FULL;
        }

        data[*bytes_read] = XMC_USIC_CH_RXFIFO_GetData(uart->channel);
        (*checksum) += data[*bytes_read];
        (*bytes_read) = (*bytes_read) + 1;
    }
    
    if (*bytes_read == buf_len) {
        return RX_BUFFER_FULL;
    }
    if (*bytes_read == 0) {
        return RX_NO_DATA;
    }

    return RX_SUCCESS;
}


Uart_result Uart_rx_8bit(Uart *uart, uint8_t *data, const size_t buf_len, size_t *bytes_read) {
    if (!uart || !uart->initialized) {
        return FAILURE;
    }
    
    *bytes_read = 0;
    while(!XMC_USIC_CH_RXFIFO_IsEmpty(uart->channel)) {
        if (*bytes_read == buf_len) {
            return RX_BUFFER_FULL;
        }
        
        data[*bytes_read] = (uint8_t) (XMC_USIC_CH_RXFIFO_GetData(uart->channel) & 0xFF);
        (*bytes_read) = (*bytes_read)+1;
    }

    if (*bytes_read == buf_len) {
        return RX_BUFFER_FULL;
    }
    if (*bytes_read == 0) {
        return RX_NO_DATA;
    }

    return RX_SUCCESS;
}

Uart_result Uart_rx_8bit_with_checksum(Uart *uart, uint8_t *data, const size_t buf_len, size_t *bytes_read, uint16_t *checksum) {
    if (!uart || !uart->initialized) {
        return FAILURE;
    }
    
    *bytes_read = 0;
    *checksum = 0;
    while(!XMC_USIC_CH_RXFIFO_IsEmpty(uart->channel)) {
        if (*bytes_read == buf_len) {
            return RX_BUFFER_FULL;
        }
        
        data[*bytes_read] = XMC_USIC_CH_RXFIFO_GetData(uart->channel);
        (*checksum) += data[*bytes_read];
        (*bytes_read) = (*bytes_read) + 1;
    }

    if (*bytes_read == buf_len) {
        return RX_BUFFER_FULL;
    }
    if (*bytes_read == 0) {
        return RX_NO_DATA;
    }

    return RX_SUCCESS;
}

void Uart_print_status(XMC_UART_CH_STATUS_FLAG_t status) {
    if (status == 0U) {
        LOG_DEBUG("No UART status flags set\n");
        return;
    }

    // #flag converts the enum name into a string.
    #define PRINT_FLAG(flag)            \
        do {                           \
            if ((status & (flag)) != 0U) { \
                LOG_DEBUG(#flag "\n");           \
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