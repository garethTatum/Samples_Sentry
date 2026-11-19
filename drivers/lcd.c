
#include "cybsp.h"
#include "cy_utils.h"


int main(void)
{
    cy_rslt_t result;

    /* Initialize the device and board peripherals */

    // configure the spi
    result = cybsp_init();

    // should be configured at USIC 1 CH 1
    if (result != CY_RSLT_SUCCESS)
    {
        CY_ASSERT(0);
    }



    for (;;)
    {

    }
}


void 

/* [] END OF FILE */
