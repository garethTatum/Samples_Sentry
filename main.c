#include "cybsp.h"
#include "cy_utils.h"

// This includes an overloaded _write() call that uses the UART channel connected to USB for printf calls.
#include "utility/printf.h"
#include <stdio.h>
#include "drivers/manual_driver.h"
#include "drivers/automatic_driver.h"
// #include "drivers/pos_diagnostic.h"

#include "utility/uart.h"
#include "utility/math.h"
#include "devices/pixycam/pixycam.h"
#include "devices/robot_arm/robot_arm.h"
#include "devices/ps2/ps2.h"

int main(void)
{
    // Initialize board configuration
    cy_rslt_t result;
    result = cybsp_init();
    if (result != CY_RSLT_SUCCESS) CY_ASSERT(0);

    // Create mode
    char mode = 'm';

    // ====== Initialize components ======
    // PS2 Controller
    PS2 ps2;
    Gpio_pin chip_select;
    chip_select.port = XMC_GPIO_PORT0;
    chip_select.pin  = 2;
    ps2_init(&ps2, SPI0_HW, chip_select);

    // Robot_arm
    Robot_arm robot_arm;
    Robot_arm_init(&robot_arm);
    // PID (for auto mode)
    pid_constants tilt_pid, pan_pid;

    init_pid(&tilt_pid, 2.5, 0.01, 0, 1000, 700);
    init_pid(&pan_pid, 3, 0, 0, 1000, 600);
    
    // Pixycam
    Uart uart_ch2_0;
    Uart_init(&uart_ch2_0, XMC_USIC2_CH0);
    Pixy2 pixy2;
    Pixy2_init(&pixy2, &uart_ch2_0);
    if (Pixy2_is_live(&pixy2) == PIXY_TIMEDOUT) {
        puts("Pixycam timed out");
    }

    Pixycam_version pixy_ver;
    Pixy2_result ver_res = Pixy2_get_version(&pixy2, &pixy_ver);
    if (ver_res == PIXY_OK) {
        Pixycam_version_print(&pixy_ver);
    } else {
        puts("Couldn't fetch version");
    }

    // ====== Main Loop ======
    while (1)
    {
        // Clear screen
        printf("\033[2J\033[H");

        // Poll controller
        PS2_poll result;
        ps2_send_controller_poll(&ps2, &result);
        
        // Switch mode if needed
        if (PS2_button_includes(&(result.buttons), UP)) {
            mode = 'm';
            puts("Mode is MANUAL");
        }
        else if (PS2_button_includes(&(result.buttons), DOWN)) {
            mode = 'a';
            puts("Mode is AUTOMATIC");
        }

        if(mode == 'm'){
            manual(&result, &robot_arm);
        } else if(mode == 'a'){
            automatic(&result, &robot_arm, &pixy2, &tilt_pid, &pan_pid);
        }

        XMC_Delay(50);
    }
    
}

/* general fsm structure:
- init
- int main(void)
- while(1)
    - read inputs (joystick or like left trigger button triggered, then change based off that)
    - update state
    - write 

*/

/* [] END OF FILE */


