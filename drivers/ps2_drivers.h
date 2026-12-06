// #ifndef  __DRIVERS_PS2_H__
// #define  __DRIVERS_PS2_H__

// #include "cybsp.h"
// #include "cy_utils.h"
// #include "utility/printf.h"
// #include <stdio.h>
// #include "devices/ps2/ps2.h"

// // This was in workingmain.c file
// static void ps2_main_1(void) {
//     // start SPI
//     XMC_SPI_CH_Start( SPI0_HW );
//     XMC_SPI_CH_DisableSlaveSelect(SPI0_HW);
//     const XMC_GPIO_CONFIG_t att_config = {
//         .mode = XMC_GPIO_MODE_OUTPUT_PUSH_PULL,
//         .output_level = XMC_GPIO_OUTPUT_LEVEL_HIGH
//     };
//     XMC_GPIO_Init(XMC_GPIO_PORT0, 2, &att_config);
//     XMC_Delay(500);
//     uint32_t probe_count = 0;
//     while (1)
//     {
//         printf("Starting digital poll %lu\r\n", (unsigned long)++probe_count);
//         ps2_udlrs();
//         XMC_Delay(1000);
//     }
// }

// // This was in workingmain.txt file
// static void ps2_main_2(void) {
//     // start SPI
//     XMC_SPI_CH_Start( SPI0_HW );
//     XMC_SPI_CH_DisableSlaveSelect(SPI0_HW);
//     const XMC_GPIO_CONFIG_t att_config = {
//         .mode = XMC_GPIO_MODE_OUTPUT_PUSH_PULL,
//         .output_level = XMC_GPIO_OUTPUT_LEVEL_HIGH
//     };
    
//     XMC_GPIO_Init(XMC_GPIO_PORT0, 9, &att_config);
//     XMC_Delay(500);
//     enter_config_mode();
//     XMC_Delay(10);
//     analog();
//     XMC_Delay(10);
//     exit_config_mode();
//     XMC_Delay(10);

//     enter_config_mode();
//     analog();
    

//     uint32_t probe_count = 0;
//     while (1)
//     {
//         printf("Starting controller poll %lu\r\n", (unsigned long)++probe_count);
//         send_controller_poll();
//         XMC_Delay(1000);
//     }
// }

// #endif //__DRIVERS_PS2_H__