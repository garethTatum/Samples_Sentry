#include "devices/tof/vl53l4cx.h"

extern void vl53_platform_timebase_init(void);


VL53LX_Error TOF_Reset(VL53LX_Dev_t *Dev) {
    // Reset by setting XSHUT low then high
    XMC_GPIO_SetOutputLow(ioss_0_port_0_pin_6_PORT, ioss_0_port_0_pin_6_PIN);
    VL53LX_WaitMs(Dev, 10);

    XMC_GPIO_SetOutputHigh(ioss_0_port_0_pin_6_PORT, ioss_0_port_0_pin_6_PIN);
    VL53LX_WaitMs(Dev, 10);

    VL53LX_Error st;
    st = VL53LX_WaitDeviceBooted(Dev);
    st = VL53LX_DataInit(Dev);
    st = VL53LX_StartMeasurement(Dev);
    return st;
}

VL53LX_Error TOF_Init(VL53LX_Dev_t *Dev, uint8_t dev_id) {
    vl53_platform_timebase_init();
    Dev->hw = XMC_I2C1_CH0;
    Dev->i2c_slave_address = dev_id; // 7-bit

    // Reset ToF 
    TOF_Reset(Dev);

    /* Sanity check: model ID, 16-bit index 0x010F */
    uint8_t id = 0;
    return VL53LX_RdByte(Dev, 0x010F, &id);

    // vl53_platform_timebase_init();
    // Dev->hw = XMC_I2C1_CH0;
    // Dev->i2c_slave_address = dev_id; // 7-bit

    // // Reset ToF via XSHUT
    // XMC_GPIO_SetOutputHigh(ioss_0_port_3_pin_4_PORT, ioss_0_port_3_pin_4_PIN);
    // VL53LX_WaitMs(Dev, 10); 

    // /* Sanity check: model ID, 16-bit index 0x010F */
    // uint8_t id = 0;
    // VL53LX_RdByte(Dev, 0x010F, &id);

    // VL53LX_Error st;
    // st = VL53LX_WaitDeviceBooted(Dev);
    // st = VL53LX_DataInit(Dev);
    // st = VL53LX_StartMeasurement(Dev);
    // return st;
}

VL53LX_Error TOF_TakeMeasurement(VL53LX_Dev_t *Dev, VL53LX_MultiRangingData_t * ranging) {
    uint8_t ready = 0;
    VL53LX_Error st = VL53LX_GetMeasurementDataReady(Dev, &ready);
    if (st == VL53LX_ERROR_NONE && ready) {
        st = VL53LX_GetMultiRangingData(Dev, ranging);
        if (st != VL53LX_ERROR_NONE) {
            return st;
        }
        st = VL53LX_ClearInterruptAndStartMeasurement(Dev);
    }
    return st;
}
