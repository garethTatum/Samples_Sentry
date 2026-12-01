# How to add Printf support to project

[EECS373 Source Document](https://docs.google.com/document/d/1wHqY2mj5vSRLN-8riEKG_4z_IsbV6kCAaLI3gJkkE8w/edit?tab=t.0#heading=h.bj8bktx9tusz)

## Setting up the UART within the Device Configurator

Ensure that USIC0_CH0 is enabled. Set the Baud rate (115200 is fine).

## Adding Printf to your application

Include printf.h into the main function with

```c
#include "utility/printf.h"
```

This includes the `_write` call necessary to use printf from `stdio.h`.

Now you can include the C library to your project.

```c
#include <stdio.h>
```

## Adding floating point support

Add `-u_printf_float` flag to `LDFLAGS=` in `Makefile`.