#ifndef  __DEVICES_TOF_VL53L4CX_H__
#define  __DEVICES_TOF_VL53L4CX_H__

#include "source/VL53LX/core/inc/vl53lx_api.h"
#include "source/VL53LX/platform/inc/vl53lx_platform.h"
#include "cybsp.h"

VL53LX_Error TOF_Init(VL53LX_Dev_t *Dev, uint8_t dev_id);
VL53LX_Error TOF_Reset(VL53LX_Dev_t *Dev);
VL53LX_Error TOF_TakeMeasurement(VL53LX_Dev_t *Dev, VL53LX_MultiRangingData_t *ranging);

#endif //__DEVICES_TOF_VL53L4CX_H__
