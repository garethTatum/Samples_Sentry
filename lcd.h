/* lcd.h */
#ifndef LCD_H
#define LCD_H

#include <stdint.h>

void lcd_init(void);
void lcd_write_command(uint8_t command);
void lcd_write_data(const uint8_t *data, uint32_t length);
void lcd_set_window(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2);
void lcd_fill(uint8_t red, uint8_t green, uint8_t blue);
void solo_cup(uint16_t x, uint16_t y);
void fix_hole(uint16_t x, uint16_t y);
#endif