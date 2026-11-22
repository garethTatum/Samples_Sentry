#include "vl53lx_api.h"
#include "vl53lx_platform.h"
#include "cybsp.h"

VL53LX_Error TOF_Init(VL53LX_Dev_t *Dev, uint8_t dev_id);
VL53LX_Error TOF_Reset(VL53LX_Dev_t *Dev);
VL53LX_Error TOF_TakeMeasurement(VL53LX_Dev_t *Dev, VL53LX_MultiRangingData_t *ranging);