#include "devices/ps2/ps2.h"
#include "devices/ps2/ps2_buttons.h"

/* Public entry points for later integration into main.c.
 * Call cybsp_init() and initialize UART before ps2_init().
 * This module uses SPI0_HW and P0.9 (ATT), as configured in the existing main.
 * Poll timing belongs to the caller; ps2_poll() performs one blocking poll.
 */
void ps2_init(PS2 *ps2, XMC_USIC_CH_t *spi_channel, Gpio_pin chip_select)
{
    // Initialize PS2 members.
    ps2->spi_channel = spi_channel;
    ps2->chip_select = chip_select;
    ps2->timeout_count = 0;

    XMC_SPI_CH_Start(ps2->spi_channel);
    XMC_SPI_CH_DisableSlaveSelect(ps2->spi_channel);

    const XMC_GPIO_CONFIG_t att_config = {
        .mode = XMC_GPIO_MODE_OUTPUT_PUSH_PULL,
        .output_level = XMC_GPIO_OUTPUT_LEVEL_HIGH
    };
    XMC_GPIO_Init(ps2->chip_select.port, ps2->chip_select.pin, &att_config);

    /* Preserve the existing controller configuration sequence for now. */
    XMC_Delay(500);
    ps2_enter_config_mode(ps2);
    XMC_Delay(10);
    ps2_enter_analog_mode(ps2);
    XMC_Delay(10);
    ps2_exit_config_mode(ps2);
    XMC_Delay(10);
    // ps2_enter_config_mode(ps2);
    // ps2_enter_analog_mode(ps2);
}

PS2_result ps2_byte(PS2 *ps2, uint8_t tx, uint8_t *rx, uint32_t timeout_iterations)
{
    // uint32_t timeout = 100000;
    // Clear the existing flags on the device
    XMC_SPI_CH_ClearStatusFlag(ps2->spi_channel, PS2_RX_FLAGS);
    XMC_SPI_CH_Transmit(ps2->spi_channel, tx, XMC_SPI_CH_MODE_STANDARD);

    while ((XMC_SPI_CH_GetStatusFlag(ps2->spi_channel) & PS2_RX_FLAGS) == 0)
    {
        if (--timeout_iterations == 0)
        {
            ++ps2->timeout_count;
            return PS2_TIMEOUT;
        }
    }

    *rx = (uint8_t)XMC_SPI_CH_GetReceivedData(ps2->spi_channel);
    XMC_SPI_CH_ClearStatusFlag(ps2->spi_channel, PS2_RX_FLAGS);
    return PS2_SUCCESS;
}

PS2_result ps2_transmit_message(
    PS2 *ps2, 
    const uint8_t *message, uint8_t message_length,
    uint8_t *response, uint8_t max_response_length,
    uint8_t *bytes_returned, uint32_t timeout, const char *debug_label
) {
    PS2_result flag = PS2_SUCCESS;

    // TODO: do we need this for all transactions? Will it error on some transactions?
    // Clear stale bytes out of buffers.
    uint8_t stale[2] = {0};
    uint8_t stale_count = 0;
    while (stale_count < sizeof(stale) && XMC_USIC_CH_GetReceiveBufferStatus(SPI0_HW) != 0){
        stale[stale_count++] = (uint8_t)XMC_SPI_CH_GetReceivedData(SPI0_HW);
    }
    
    // Trigger a transaction
    XMC_GPIO_SetOutputLow(ps2->chip_select.port, ps2->chip_select.pin);
    XMC_DelayUs(100);
  
    // Clear bytes_returned
    *bytes_returned = 0;    

    // Send the message bytes over
    for (uint8_t i = 0; i < message_length; ++i)
    {
        if (ps2_byte(ps2, message[i], &response[i], 100000) == PS2_TIMEOUT)
        {
            flag = PS2_TIMEOUT;
            break;
        }

        *bytes_returned = *bytes_returned + 1;
        
        XMC_DelayUs(30);
    }
    
    XMC_GPIO_SetOutputHigh(ps2->chip_select.port, ps2->chip_select.pin);

    if (stale_count != 0) {
        print_packet("Bytes discarded before transmission", stale, stale_count);
    }

    if (flag == PS2_SUCCESS) {
        LOG_INFO("%s COMPLETE\n", debug_label);
        print_packet("  TX:", message, message_length);
        print_packet("  RX:", response, max_response_length);
    } else {
        LOG_INFO("%s TIMED OUT\n", debug_label);
        print_packet("  TX:", message, message_length);
        print_packet("  RX:", response, *bytes_returned);
    }

    return flag;
}

PS2_result ps2_enter_config_mode(PS2 *ps2){
    uint8_t reply[5] = {0}; 
    uint8_t bytes_returned = 0;

    return ps2_transmit_message(ps2, 
        ENTER_CONFIG_MODE_CODE, sizeof(ENTER_CONFIG_MODE_CODE) / sizeof(uint8_t), 
        &reply[0], 5, &bytes_returned, 
        100000, "Enter config mode");
}

PS2_result ps2_enter_analog_mode(PS2 *ps2){
    uint8_t reply[9] = {0}; 
    uint8_t bytes_returned = 0;

    return ps2_transmit_message(ps2, 
        ENTER_ANALOG_MODE_CODE, sizeof(ENTER_ANALOG_MODE_CODE) / sizeof(uint8_t), 
        &reply[0], 9, &bytes_returned, 
        100000, "Enter analog mode");
}

PS2_result ps2_exit_config_mode(PS2 *ps2){
    uint8_t reply[9] = {0}; 
    uint8_t bytes_returned = 0;

    return ps2_transmit_message(ps2, 
        EXIT_CONFIG_MODE_CODE, sizeof(EXIT_CONFIG_MODE_CODE) / sizeof(uint8_t), 
        &reply[0], 9, &bytes_returned, 
        100000, "Enter analog mode");
}

PS2_result ps2_send_controller_poll(PS2 *ps2, PS2_poll *poll_result)
{
    uint8_t reply[9] = {0};
    uint8_t bytes_returned = 0;
    poll_result->sticks_valid = false;

    PS2_result result = ps2_transmit_message(
        ps2, CONTROLLER_POLL_CODE, sizeof(CONTROLLER_POLL_CODE),
        reply, sizeof(reply), &bytes_returned, 100000, "Controller poll"
    );

    if (result != PS2_SUCCESS) {
        return result;
    }

    if (bytes_returned < 5 || reply[2] != 0x5A) {
        return PS2_FAILED;
    }

    if (reply[0] != 0xFF) {
        LOG_WARN("First byte=%02X, normally FF\n", (unsigned int)reply[0]);
    }

    switch (reply[1]) {
    case 0x41:
        LOG_INFO("Digital mode\n");
        break;

    case 0x73:
    case 0x79:
        if (bytes_returned < 9) {
            return PS2_FAILED;
        }
        PS2_sticks_init_from_bytes(&poll_result->sticks, &reply[5], 4);
        poll_result->sticks_valid = true;
        break;

    case 0xF3:
        LOG_WARN("Controller is still in config mode\n");
        return PS2_FAILED;

    default:
        LOG_WARN("Unexpected controller ID %02X\n", (unsigned int)reply[1]);
        return PS2_FAILED;
    }

    PS2_button_set_init_from_bytes(&poll_result->buttons, &reply[3], 2);
    return PS2_SUCCESS;
}


void print_packet(const char *label, const volatile uint8_t *bytes, uint8_t length)
{
    LOG_INFO("%s", label);
    for (uint8_t i = 0; i < length; ++i) 
        LOG(" %02X", (unsigned int)bytes[i]);

    LOG("\n");
}