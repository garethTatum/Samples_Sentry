# SPI control

## General Pseudocode

```c
int main(void)
{
    cy_rslt_t result;

    result = cybsp_init();

    if (result != CY_RSLT_SUCCESS)
    {
        CY_ASSERT(0);
    }

    cy_retarget_io_init(CYBSP_DEBUG_UART_HW);
    setvbuf(stdout, NULL, _IONBF, 0);

    #if ENABLE_XMC_DEBUG_PRINT
    printf("\r\nPS2 debug: UART 115200 8N1\r\n");
    printf("DATA=P0.0 CMD=P0.1 ATT=P0.9 CLK=P0.10\r\n");
    #endif

    // start SPI
    XMC_SPI_CH_Start( SPI0_HW );
    XMC_SPI_CH_DisableSlaveSelect(SPI0_HW);
    const XMC_GPIO_CONFIG_t att_config = {
        .mode = XMC_GPIO_MODE_OUTPUT_PUSH_PULL,
        .output_level = XMC_GPIO_OUTPUT_LEVEL_HIGH
    };
    
    XMC_GPIO_Init(XMC_GPIO_PORT0, 9, &att_config);
    transmit_angle_request();

    while (1)
    {
        printf("Starting motor request %lu\r\n", (unsigned long)++probe_count);
        int requested_angle = 0;
        transmit_angle_request();
        // wait for response
        XMC_Delay(100);
        
        XMC_Delay(1000);
    }
}
```