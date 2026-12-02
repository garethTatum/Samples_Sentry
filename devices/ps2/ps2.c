#include "devices/ps2/ps2.h"

/*******************************************************************************
* Defines
*******************************************************************************/

/* Define macro to enable/disable printing of debug messages */
#define ENABLE_XMC_DEBUG_PRINT (1)

#define RX_FLAGS (XMC_SPI_CH_STATUS_FLAG_RECEIVE_INDICATION | \
                  XMC_SPI_CH_STATUS_FLAG_ALTERNATIVE_RECEIVE_INDICATION)

static volatile uint32_t ps2_timeout_count;


void print_packet(const char *label, const volatile uint8_t *bytes, uint8_t length)
{
    #if ENABLE_XMC_DEBUG_PRINT
        printf("%s", label);
        for (uint8_t i = 0; i < length; ++i)
            printf(" %02X", (unsigned int)bytes[i]);
        printf("\r\n");
        fflush(stdout);
    #else
        (void)label; (void)bytes; (void)length;
    #endif
}

bool ps2_byte(uint8_t tx, uint8_t *rx)
{
    uint32_t timeout = 100000;

    XMC_SPI_CH_ClearStatusFlag(SPI0_HW, RX_FLAGS);
    XMC_SPI_CH_Transmit(SPI0_HW, tx, XMC_SPI_CH_MODE_STANDARD);

    while ((XMC_SPI_CH_GetStatusFlag(SPI0_HW) & RX_FLAGS) == 0)
    {
        if (--timeout == 0)
        {
            ++ps2_timeout_count;
            return false;
        }
    }

    *rx = (uint8_t)XMC_SPI_CH_GetReceivedData(SPI0_HW);
    XMC_SPI_CH_ClearStatusFlag(SPI0_HW, RX_FLAGS);
    return true;
}

void enter_config_mode(void){
    static const uint8_t tx[5] = {
        0x01, 0x43, 0x00, 0x01, 0x00
    };
    uint8_t rx[5] = {0};
    bool transfer_ok = true;

    XMC_GPIO_SetOutputLow(XMC_GPIO_PORT0, 2);
    XMC_DelayUs(100);

    for (uint8_t i = 0; i < sizeof(tx); ++i)
    {
        if (!ps2_byte(tx[i], &rx[i]))
        {
            transfer_ok = false;
            break;
        }
        
        XMC_DelayUs(30);
    }
    XMC_GPIO_SetOutputHigh(XMC_GPIO_PORT0, 2);

    printf("CONFIG enter %s\r\n", transfer_ok ? "complete" : "SPI timeout");
    print_packet("  TX:", tx, sizeof(tx));
    print_packet("  RX:", rx, sizeof(rx));

}

void analog(void){
    static const uint8_t tx[9] = {
        0x01, 0x44, 0x00, 0x01, 0x03, 0x00, 0x00, 0x00, 0x00
    };
    uint8_t rx[9] = {0};
    bool transfer_ok = true;

    XMC_GPIO_SetOutputLow(XMC_GPIO_PORT0, 2);
    XMC_DelayUs(100);

    for (uint8_t i = 0; i < sizeof(tx); ++i){
        if (!ps2_byte(tx[i], &rx[i]))
        {
            transfer_ok = false;
            break;
        }
        
        XMC_DelayUs(30);
    }
    XMC_GPIO_SetOutputHigh(XMC_GPIO_PORT0, 2);
    printf("CONFIG analog %s\r\n", transfer_ok ? "complete" : "SPI timeout");
    print_packet("  TX:", tx, sizeof(tx));
    print_packet("  RX:", rx, sizeof(rx));
}

void exit_config_mode(void)
{
    static const uint8_t tx[9] = {
        0x01, 0x43, 0x00, 0x00, 0x5A, 0x5A, 0x5A, 0x5A, 0x5A
    };
    uint8_t rx[9] = {0};
    uint8_t received = 0;
    XMC_GPIO_SetOutputLow(XMC_GPIO_PORT0, 2);
    XMC_DelayUs(100);
    for (; received < sizeof(tx); ++received)
    {
        if (!ps2_byte(tx[received], &rx[received]))
            break;
        XMC_DelayUs(30);
    }
    XMC_GPIO_SetOutputHigh(XMC_GPIO_PORT0, 2);
    printf("CONFIG exit received=%u/9\r\n", (unsigned int)received);
    print_packet("  RX:", rx, received);
}

void send_controller_poll(void)
{
    static const uint8_t tx[9] = {
        0x01, 0x42, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    };
    uint8_t rx[9] = {0};
    uint8_t received = 0;
    bool transfer_ok = true;
    uint8_t stale[2] = {0};
    uint8_t stale_count = 0;
    while (stale_count < sizeof(stale) && XMC_USIC_CH_GetReceiveBufferStatus(SPI0_HW) != 0){
        stale[stale_count++] = (uint8_t)XMC_SPI_CH_GetReceivedData(SPI0_HW);
    }
    XMC_SPI_CH_ClearStatusFlag(SPI0_HW, RX_FLAGS);

    XMC_GPIO_SetOutputLow(XMC_GPIO_PORT0, 2);
    XMC_DelayUs(100);

    for (uint8_t i = 0; i < sizeof(tx); ++i)
    {
        if (!ps2_byte(tx[i], &rx[i]))
        {
            transfer_ok = false;
            break;
        }
        ++received;

        XMC_DelayUs(30);
    }
    XMC_GPIO_SetOutputHigh(XMC_GPIO_PORT0, 2);

    printf("CONTROLLER poll %s received=%u/9 timeouts=%lu\r\n",
           transfer_ok ? "complete" : "SPI timeout",
           (unsigned int)received, (unsigned long)ps2_timeout_count);
    print_packet("  TX:", tx, sizeof(tx));
    print_packet("  RX:", rx, received);
    if (stale_count != 0)
        print_packet("  Discarded before poll:", stale, stale_count);
    if (transfer_ok)
    {
        if (rx[0] != 0xF9) printf("  Warning: first byte=%02X, normally FF\r\n", (unsigned int)rx[0]);
        if (rx[2] == 0x5A && (rx[1] == 0x41 || rx[1] == 0x73 || rx[1] == 0x79 || rx[1] == 0xF3))
        {
            printf("  Controller response detected (ID=%02X)\r\n",
                   (unsigned int)rx[1]);
            if (rx[1] == 0xF3) {

                printf("  Buttons: %s\r\n",
                       (rx[3] == 0xFF && rx[4] == 0xFF) ?
                       "none pressed" : "one or more pressed");
                printf("  Analog mode confirmed: Right X=%u Y=%u | Left X=%u Y=%u\r\n",
                       (unsigned int)rx[5], (unsigned int)rx[6],
                       (unsigned int)rx[7], (unsigned int)rx[8]);
                if (rx[7] == 0x00){
                    printf("left\n");
                }
                if ((rx[7] == 0xFF) ){
                    printf("right\n");
                }
                if ((rx[6] == 0x00) ){
                    printf("up\n");
                }
                if ((rx[6] == 0xFF)){
                    printf("down\n");
                }
            } else {
                printf("  Analog mode confirmed: Right X=%u Y=%u | Left X=%u Y=%u\r\n",
                       (unsigned int)rx[5], (unsigned int)rx[6],
                       (unsigned int)rx[7], (unsigned int)rx[8]);
            }
        }
        else
        {
            printf("  No recognized controller response; expected FF <ID> 5A\r\n");
        }
    }
}
/* Public entry points for later integration into main.c.
 * Call cybsp_init() and initialize UART before ps2_init().
 * This module uses SPI0_HW and P0.9 (ATT), as configured in the existing main.
 * Poll timing belongs to the caller; ps2_poll() performs one blocking poll.
 */
void ps2_init(void)
{
    XMC_SPI_CH_Start(SPI0_HW);
    XMC_SPI_CH_DisableSlaveSelect(SPI0_HW);

    const XMC_GPIO_CONFIG_t att_config = {
        .mode = XMC_GPIO_MODE_OUTPUT_PUSH_PULL,
        .output_level = XMC_GPIO_OUTPUT_LEVEL_HIGH
    };
    XMC_GPIO_Init(XMC_GPIO_PORT0, 2, &att_config);
    ps2_timeout_count = 0;

    /* Preserve the existing controller configuration sequence for now. */
    XMC_Delay(500);
    enter_config_mode();
    XMC_Delay(10);
    analog();
    XMC_Delay(10);
    exit_config_mode();
    XMC_Delay(10);
    enter_config_mode();
    analog();
}

void ps2_poll(void)
{
    send_controller_poll();
}

char ps2_udlrs(void)
{
    char test = '\0';
    static const uint8_t tx[9] = {
        0x01, 0x42, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    };
    uint8_t rx[9] = {0};
    uint8_t received = 0;
    bool transfer_ok = true;
    uint8_t stale[2] = {0};
    uint8_t stale_count = 0;
    while (stale_count < sizeof(stale) && XMC_USIC_CH_GetReceiveBufferStatus(SPI0_HW) != 0){
        stale[stale_count++] = (uint8_t)XMC_SPI_CH_GetReceivedData(SPI0_HW);
    }
    XMC_SPI_CH_ClearStatusFlag(SPI0_HW, RX_FLAGS);

    XMC_GPIO_SetOutputLow(XMC_GPIO_PORT0, 2);
    XMC_DelayUs(100);

    for (uint8_t i = 0; i < sizeof(tx); ++i)
    {
        if (!ps2_byte(tx[i], &rx[i]))
        {
            transfer_ok = false;
            break;
        }
        ++received;

        XMC_DelayUs(30);
    }
    XMC_GPIO_SetOutputHigh(XMC_GPIO_PORT0, 2);

    printf("CONTROLLER poll %s received=%u/9 timeouts=%lu\r\n",
           transfer_ok ? "complete" : "SPI timeout",
           (unsigned int)received, (unsigned long)ps2_timeout_count);
    print_packet("  TX:", tx, sizeof(tx));
    print_packet("  RX:", rx, received);
    if (stale_count != 0)
        print_packet("  Discarded before poll:", stale, stale_count);
    if (transfer_ok)
    {
        if (rx[0] != 0xF9) printf("  Warning: first byte=%02X, normally FF\r\n", (unsigned int)rx[0]);
        if (rx[2] == 0x5A && (rx[1] == 0x41 || rx[1] == 0x73 || rx[1] == 0x79 || rx[1] == 0xF3))
        {
            printf("  Controller response detected (ID=%02X)\r\n",
                   (unsigned int)rx[1]);
            if (rx[1] == 0xF3) {

                printf("  Buttons: %s\r\n",
                       (rx[3] == 0xFF && rx[4] == 0xFF) ?
                       "none pressed" : "one or more pressed");
                printf("  Analog mode confirmed: Right X=%u Y=%u | Left X=%u Y=%u\r\n",
                       (unsigned int)rx[5], (unsigned int)rx[6],
                       (unsigned int)rx[7], (unsigned int)rx[8]);
                if (rx[7] == 0x00){
                    printf("left\n");
                    test = 'l';
                }
                if ((rx[7] == 0xFF) ){
                    printf("right\n");
                    test = 'r';
                }
                if ((rx[6] == 0x00) ){
                    printf("up\n");
                    test = 'u';
                }
                if ((rx[6] == 0xFF)){
                    printf("down\n");
                    test = 'd';
                }
                //right trigger press
                if ((rx[4] & 0x02) == 0){
                    printf("right trigger pressed\n");
                    test = 's';
                }
            } else {
                printf("  Analog mode confirmed: Right X=%u Y=%u | Left X=%u Y=%u\r\n",
                       (unsigned int)rx[5], (unsigned int)rx[6],
                       (unsigned int)rx[7], (unsigned int)rx[8]);
            }
        }
        else
        {
            printf("  No recognized controller response; expected FF <ID> 5A\r\n");
        }

    }
    return test;
}