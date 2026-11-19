#ifndef PS2_H
#define PS2_H

/* Initialize the board and debug UART before calling ps2_init(). */
void ps2_init(void);
void ps2_poll(void);

/* Returns 'u', 'd', 'l', or 'r', or '\0' when no direction is detected. */
char ps2_udlrs(void);

#endif
