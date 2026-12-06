/* ILI9488, 4-wire SPI, RGB666 pixels, 480x320 landscape.
 * Register settings reference:
 * https://github.com/Bodmer/TFT_eSPI/blob/master/TFT_Drivers/ILI9488_Init.h
 */
#include "devices/lcd/lcd.h"
#include "cybsp.h"
#include "utility/log.h"

#define LCD_RX_FLAGS (XMC_SPI_CH_STATUS_FLAG_RECEIVE_INDICATION | XMC_SPI_CH_STATUS_FLAG_ALTERNATIVE_RECEIVE_INDICATION)

static bool lcd_spi_failed;

static void lcd_send_byte(uint8_t value)
{
    XMC_SPI_CH_ClearStatusFlag(usic_0_ch_1_HW, LCD_RX_FLAGS);
    if (lcd_spi_failed) return;
    uint32_t ready_timeout = 1000000;
    while (XMC_USIC_CH_GetTransmitBufferStatus(usic_0_ch_1_HW) == XMC_USIC_CH_TBUF_STATUS_BUSY)
    {
        if (--ready_timeout == 0)
        {
            lcd_spi_failed = true;
            LOG_ERROR("LCD: transmit buffer timeout; LCD disabled\r\n");
            return;
        }
    }
    XMC_SPI_CH_Transmit(usic_0_ch_1_HW, value, XMC_SPI_CH_MODE_STANDARD);
    uint32_t timeout = 1000000;
    while ((XMC_SPI_CH_GetStatusFlag(usic_0_ch_1_HW) & LCD_RX_FLAGS) == 0)
    {
        if (--timeout == 0)
        {
            lcd_spi_failed = true; LOG_ERROR("LCD: receive timeout; LCD disabled\r\n"); return;
        }
    }
    (void)XMC_SPI_CH_GetReceivedData(usic_0_ch_1_HW);
    XMC_SPI_CH_ClearStatusFlag(usic_0_ch_1_HW, LCD_RX_FLAGS);
}

void lcd_write_command(uint8_t command)
{
    XMC_GPIO_SetOutputLow(XMC_GPIO_PORT0, 14);
    XMC_GPIO_SetOutputLow(XMC_GPIO_PORT3, 0);
    lcd_send_byte(command);
    XMC_GPIO_SetOutputHigh(XMC_GPIO_PORT3, 0);
}

void lcd_write_data(const uint8_t *data, uint32_t length)
{
    XMC_GPIO_SetOutputHigh(XMC_GPIO_PORT0, 14);
    XMC_GPIO_SetOutputLow(XMC_GPIO_PORT3, 0);
    for (uint32_t i = 0; i < length; ++i)
    {
        lcd_send_byte(data[i]);
    }
    XMC_GPIO_SetOutputHigh(XMC_GPIO_PORT3, 0);
}

static void lcd_write_register(uint8_t command, uint8_t value)
{
    lcd_write_command(command);
    lcd_write_data(&value, 1);
}


void lcd_init(void)
{
    LOG_DEBUG("LCD: configured SPI rate %lu bit/s\r\n",
           (unsigned long)XMC_USIC_CH_GetBaudrate(usic_0_ch_1_HW));
    /* Recalculate dividers after generated initialization. */
    if (XMC_SPI_CH_SetBaudrate(usic_0_ch_1_HW, 5000000U) != XMC_SPI_CH_STATUS_OK)
    {
        lcd_spi_failed = true;
        LOG_ERROR("LCD: cannot configure 5 MHz SPI\r\n");
        return;
    }
    LOG_DEBUG("LCD: corrected SPI rate %lu bit/s\r\n",
           (unsigned long)XMC_USIC_CH_GetBaudrate(usic_0_ch_1_HW));
    /* GPIO modes come from cybsp_init(). */
    XMC_Delay(10);
    XMC_GPIO_SetOutputLow(XMC_GPIO_PORT0, 15);
    XMC_Delay(20);
    XMC_GPIO_SetOutputHigh(XMC_GPIO_PORT0, 15);
    XMC_Delay(150);

    lcd_write_command(0x01);
    XMC_Delay(150);

    /* ILI9488 power, gamma and interface setup. */
    static const uint8_t positive_gamma[] = {
        0x00, 0x03, 0x09, 0x08, 0x16, 0x0A, 0x3F, 0x78,
        0x4C, 0x09, 0x0A, 0x08, 0x16, 0x1A, 0x0F
    };
    static const uint8_t negative_gamma[] = {
        0x00, 0x16, 0x19, 0x03, 0x0F, 0x05, 0x32, 0x45,
        0x46, 0x04, 0x0E, 0x0D, 0x35, 0x37, 0x0F
    };
    static const uint8_t power1[] = { 0x17, 0x15 };
    static const uint8_t vcom[] = { 0x00, 0x12, 0x80 };
    static const uint8_t display_function[] = { 0x02, 0x02, 0x3B };
    static const uint8_t adjust[] = { 0xA9, 0x51, 0x2C, 0x82 };
    lcd_write_command(0xE0);
    lcd_write_data(positive_gamma, sizeof(positive_gamma));
    lcd_write_command(0xE1);
    lcd_write_data(negative_gamma, sizeof(negative_gamma));
    lcd_write_command(0xC0);
    lcd_write_data(power1, sizeof(power1));
    lcd_write_register(0xC1, 0x41);
    lcd_write_command(0xC5);
    lcd_write_data(vcom, sizeof(vcom));
    lcd_write_register(0x36, 0x28); /* Landscape, BGR */
    lcd_write_register(0x3A, 0x66); /* SPI: three bytes per RGB666 pixel */
    lcd_write_register(0xB0, 0x00);
    lcd_write_register(0xB1, 0xA0);
    lcd_write_register(0xB4, 0x02);
    lcd_write_command(0xB6);
    lcd_write_data(display_function, sizeof(display_function));
    lcd_write_register(0xB7, 0xC6);
    lcd_write_command(0xF7);
    lcd_write_data(adjust, sizeof(adjust));
    lcd_write_command(0x11);
    XMC_Delay(150);
    lcd_write_command(0x13); 
    lcd_write_command(0x29); 
    XMC_Delay(100);
    if (lcd_spi_failed) {
        LOG_ERROR("LCD: ILI9488 initialization failed\r\n");
    } else {
        LOG_DEBUG("LCD: ILI9488 initialization complete\r\n");
    }
}

void lcd_set_window(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2)
{
    const uint8_t columns[] = { x1 >> 8, x1 & 0xFF, x2 >> 8, x2 & 0xFF };
    const uint8_t rows[] = { y1 >> 8, y1 & 0xFF, y2 >> 8, y2 & 0xFF };
    lcd_write_command(0x2A);
    lcd_write_data(columns, sizeof(columns));
    lcd_write_command(0x2B);
    lcd_write_data(rows, sizeof(rows));
}

void solo_cup(uint16_t x, uint16_t y)
{
    const uint8_t pixel[3] = {0xFC, 0x00, 0x00};
    lcd_set_window(x, y, x + 19, y + 19);
    lcd_write_command(0x2C);
    XMC_GPIO_SetOutputHigh(XMC_GPIO_PORT0, 14); 
    XMC_GPIO_SetOutputLow(XMC_GPIO_PORT3, 0);

    for (uint32_t i = 0; i < 400 && !lcd_spi_failed; ++i){
        lcd_send_byte(pixel[0]);
        lcd_send_byte(pixel[1]);
        lcd_send_byte(pixel[2]);
        if (!lcd_spi_failed && ((i + 1U) % 38400U) == 0U) LOG_DEBUG("LCD: fill %lu%%\r\n", (unsigned long)((i + 1U) / 1536U));
    }
    XMC_GPIO_SetOutputHigh(XMC_GPIO_PORT3, 0);

    if (lcd_spi_failed) {
        LOG_WARN("LCD: fill aborted\r\n");
    } else {
        LOG_DEBUG("LCD: fill complete\r\n");
    }
    
}
void fix_hole(uint16_t x, uint16_t y)
{
    const uint8_t pixel[3] = {0x00, 0xFC, 0x00};
    lcd_set_window(x, y, x + 19, y + 19);
    lcd_write_command(0x2C);
    XMC_GPIO_SetOutputHigh(XMC_GPIO_PORT0, 14); 
    XMC_GPIO_SetOutputLow(XMC_GPIO_PORT3, 0);

    for (uint32_t i = 0; i < 400 && !lcd_spi_failed; ++i){
        lcd_send_byte(pixel[0]);
        lcd_send_byte(pixel[1]);
        lcd_send_byte(pixel[2]);
        if (!lcd_spi_failed && ((i + 1U) % 38400U) == 0U) LOG_DEBUG("LCD: fill %lu%%\r\n", (unsigned long)((i + 1U) / 1536U));
    }
    XMC_GPIO_SetOutputHigh(XMC_GPIO_PORT3, 0);

    if (lcd_spi_failed) {
        LOG_WARN("LCD: fill aborted\r\n");
    } else {
        LOG_DEBUG("LCD: fill complete\r\n");
    }
    
}
void lcd_fill(uint8_t red, uint8_t green, uint8_t blue)
{
    if (lcd_spi_failed)
    {
        LOG_WARN("LCD: fill skipped after SPI timeout\r\n");
        return;
    }
    LOG_DEBUG("LCD: fill starting\r\n");
    const uint8_t pixel[3] = { red & 0xFC, green & 0xFC, blue & 0xFC };
    const uint8_t grid[3] = { 0x08, 0x48, 0x28 }; /* #084828 */
    const uint32_t grid_spacing = 40U; /* One-pixel lines, 40-pixel cells */
    lcd_set_window(0, 0, 479, 319);
    XMC_GPIO_SetOutputLow(XMC_GPIO_PORT0, 14);
    XMC_GPIO_SetOutputLow(XMC_GPIO_PORT3, 0);
    lcd_send_byte(0x2C);
    XMC_GPIO_SetOutputHigh(XMC_GPIO_PORT0, 14);
    for (uint32_t i = 0; i < 480UL * 320UL && !lcd_spi_failed; ++i)
    {
        const uint32_t x = i % 480U;
        const uint32_t y = i / 480U;
        const uint8_t *color = ((x % grid_spacing) == 0U ||
                                (y % grid_spacing) == 0U ||
                                x == 479U || y == 319U) ? grid : pixel;
        lcd_send_byte(color[0]);
        lcd_send_byte(color[1]);
        lcd_send_byte(color[2]);
        if (!lcd_spi_failed && ((i + 1U) % 38400U) == 0U) LOG_DEBUG("LCD: fill %lu%%\r\n", (unsigned long)((i + 1U) / 1536U));
    }
    XMC_GPIO_SetOutputHigh(XMC_GPIO_PORT3, 0);
    if (lcd_spi_failed) {
        LOG_WARN("LCD: fill aborted\r\n");
    } else {
        LOG_DEBUG("LCD: fill complete\r\n");
    }
}





