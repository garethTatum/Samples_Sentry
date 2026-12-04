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
    ps2_enter_config_mode(ps2);
    ps2_enter_analog_mode(ps2);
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
        if (!ps2_byte(ps2, message[i], &response[i], 100000))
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
        ENTER_ANALOG_MODE_CODE, sizeof(ENTER_CONFIG_MODE_CODE) / sizeof(uint8_t), 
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

    PS2_result transmit_response = ps2_transmit_message(ps2, 
        EXIT_CONFIG_MODE_CODE, sizeof(EXIT_CONFIG_MODE_CODE) / sizeof(uint8_t), 
        &reply[0], 9, &bytes_returned, 
        100000, "Enter analog mode");

    if (transmit_response != PS2_SUCCESS) {
        return transmit_response;
    }
    
    if (reply[0] != 0xF9) {
        LOG_WARN("First byte=%02X, normally FF\r\n", (unsigned int)reply[0]);
    }

    if (    reply[2] != 0x5A 
        || (reply[1] != 0x41 && reply[1] != 0x73 && reply[1] != 0x79 && reply[1] != 0xF3)) {
            
        LOG_ERROR("  No recognized controller response; expected FF <ID> 5A\r\n");
        return PS2_FAILED;
    }

    printf("  Controller response detected (ID=%02X)\r\n", (unsigned int)reply[1]);
    
    PS2_sticks_init_from_bytes(&poll_result->sticks, &reply[5], 4);
    LOG_INFO("  Analog mode confirmed: Right X=%u Y=%u | Left X=%u Y=%u\r\n",
            poll_result->sticks.right_stick.x_direction,
            poll_result->sticks.right_stick.y_direction,
            poll_result->sticks.left_stick.x_direction,
            poll_result->sticks.left_stick.y_direction);

    // TODO: When does this happen?
    if (reply[1] != 0xF3) {
        return PS2_ANALOG;
    }

    // Get buttons
    PS2_button_set_init_from_bytes(&poll_result->buttons, &reply[3], 2);
    PS2_button_print_active(&poll_result->buttons);
    
    if (poll_result->sticks.left_stick.x_direction >= 0x80){
        printf("left\n");
    }
    if (poll_result->sticks.left_stick.x_direction  < 0x80){
        printf("right\n");
    }
    if (poll_result->sticks.right_stick.y_direction >= 0x80){
        printf("up\n");
    }
    if (poll_result->sticks.left_stick.y_direction < 0x80){
        printf("down\n");
    }

    return PS2_SUCCESS;
}


void print_packet(const char *label, const volatile uint8_t *bytes, uint8_t length)
{
    LOG_INFO("%s", label);
    for (uint8_t i = 0; i < length; ++i) 
        LOG_INFO(" %02X", (unsigned int)bytes[i]);

    LOG_INFO("\n");
}