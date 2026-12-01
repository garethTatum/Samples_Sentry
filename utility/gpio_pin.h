#ifndef  __UTILITY_GPIO_PIN_H__
#define  __UTILITY_GPIO_PIN_H__

#include <xmc_gpio.h>

// The PX_PIN# macros that the xmc_gpio.h library makes doesn't have
// a type. Instead it expands into essentially a tuple of (XMC_GPIO_PORT_t *port, uint8_t pin). We can capture that here.
typedef struct Gpio_pin_t {
    XMC_GPIO_PORT_t *port;
    uint8_t          pin;
} Gpio_pin;

#endif //__UTILITY_GPIO_PIN_H__