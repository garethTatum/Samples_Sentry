
#include "cybsp.h"
#include "cy_utils.h"
#include <stdio.h>

#define PS2_SPI usic_1_ch_1_HW
#define PS2_CS usic_1_ch_1_SS_0_CHANNEL

const uint8_t data[8] = {0x84, 0x0F, 0x84};
int main(void)
{
    cy_rslt_t result;

    /* Initialize the device and board peripherals */
    result = cybsp_init();

    // set up spi for ps2
    if (result != CY_RSLT_SUCCESS)
    {
        CY_ASSERT(0);
    }

    for (;;)
    {
    }
}

void send_packet(uint8_t *packet, size_t length)
{
    // send the packet over SPI
    for (size_t i = 0; i < length; i++)
    {
        // send each byte of the packet
        cyhal_spi_write(&spi, &packet[i], 1, 0);
    }
}

static bool transfer_byte(uint8_t byte_to_send, uint8_t *received_byte)
{
    // send the byte over SPI and receive the response
    XMC_SPI_CH_ClearStatusFlag(PS2_SPI, XMC_SPI_CH_STATUS_FLAG_RECEIVE_INDICATION);
    XMC_SPI_CH_Transmit(PS2_SPI, byte_to_send);
    while(XMC_SPI_CH_GetStatusFlag(PS2_SPI) & XMC_SPI_CH_STATUS_FLAG_RECEIVE_INDICATION == 0);
    *received_byte = (uint8_t)XMC_SPI_CH_GetReceivedData(PS2_SPI);
    XMC_SPI_CH_ClearStatusFlag(PS2_SPI, XMC_SPI_CH_STATUS_FLAG_RECEIVE_INDICATION);
    return true;
}



void Systick_Handler(void)
{
    
    // send the data packet every 1ms

    // assert ATTENTION LOW
    XMC_SPI_CH_EnableSlaveSelect(PS2_SPI, PS2_CS);
}
/* [] END OF FILE */
