#ifndef  __DEVICES_PS2_H__
#define  __DEVICES_PS2_H__

#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include "cybsp.h"
#include "cy_utils.h"

/* Initialize the board and debug UART before calling ps2_init(). */
void ps2_init(void);
void ps2_poll(void);

void print_packet(const char *label, const volatile uint8_t *bytes, uint8_t length);
bool ps2_byte(uint8_t tx, uint8_t *rx);
void enter_config_mode(void);
void analog(void);
void exit_config_mode(void);
void send_controller_poll(void);


/* Returns 'u', 'd', 'l', or 'r', or '\0' when no direction is detected. */
char ps2_udlrs(void);

#endif //__DEVICES_PS2_H__