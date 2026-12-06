#include "utility/serial_protocol.h"

#include "cybsp.h"
#include <stdio.h>

bool Serial_protocol_send(const char *type, uint32_t sequence, const char *fields)
{
    char frame[320];
    int length = snprintf(frame, sizeof(frame),
        "{\"v\":1,\"type\":\"%s\",\"seq\":%lu%s}\n",
        type, (unsigned long)sequence, fields);
    if (length < 0 || (size_t)length >= sizeof(frame)) {
        return false;
    }

    for (int i = 0; i < length; ++i) {
        XMC_UART_CH_Transmit(CYBSP_DEBUG_UART_HW, (uint8_t)frame[i]);
    }
    return true;
}
