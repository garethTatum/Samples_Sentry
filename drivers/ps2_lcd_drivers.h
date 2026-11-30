#ifndef  __DRIVERS_PS2_LCD_H__
#define  __DRIVERS_PS2_LCD_H__

#include "utility/printf.h"
#include <stdio.h>
#include <stdint.h>

#include "devices/lcd/lcd.h"
#include "devices/ps2/ps2.h"

void ps2_lcd_main(void) {
    ps2_init();

    printf("LCD: starting initialization\r\n");
    lcd_init();
    printf("LCD: initialization returned\r\n");
    lcd_fill(0xFF, 0x00, 0x00); 
    printf("LCD: fill returned\r\n");
    XMC_Delay(1000);
    lcd_fill(0, 16, 8);  
    XMC_Delay(1000);

    uint32_t probe_count = 0;

    // make a sort of test moving solo cup 
    int x = 100;
    int y = 100;
    while (1)
    {
        printf("Starting controller poll %lu\r\n", (unsigned long)++probe_count);
        ps2_poll();
        char a = ps2_udlrs();
        XMC_Delay(1000);
        fix_hole(x,y);
        if(a == 'l'){
            x-=20;
        } else if (a == 'r'){
            x+=20;
        } else if (a == 'u'){
            y+=20;
        } else if (a == 'd'){
            y-=20;
        }
        
        //XMC_Delay(200);
        solo_cup(x,y);
        
    }
}

#endif //__DRIVERS_PS2_LCD_H__