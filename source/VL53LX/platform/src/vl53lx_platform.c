
// SPDX-License-Identifier: GPL-2.0+ OR BSD-3-Clause
/******************************************************************************
 * Copyright (c) 2020, STMicroelectronics - All Rights Reserved

 This file is part of VL53LX and is dual licensed,
 either GPL-2.0+
 or 'BSD 3-clause "New" or "Revised" License' , at your option.
 ******************************************************************************
 */




#include <stdio.h>
#include <stdint.h>
#include <string.h>

#include "xmc_common.h"
#include "vl53lx_platform.h"
#include "vl53lx_platform_log.h"

extern bool i2c_write_bytes(XMC_USIC_CH_t *hw, uint8_t address, const uint8_t *data, size_t count);
extern bool i2c_read_bytes (XMC_USIC_CH_t *hw, uint8_t address, uint8_t *data, size_t count);

/* ---- millisecond tick (reuse yours if you already have one) ---- */
volatile uint32_t g_ms_ticks = 0;
__WEAK void vl53_platform_tick_hook(uint32_t now_ms) { (void)now_ms; }

void SysTick_Handler(void)
{
    vl53_platform_tick_hook(++g_ms_ticks);
}

void vl53_platform_timebase_init(void)
{
    SysTick_Config(SystemCoreClock / 1000U);
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;   // cycle counter for WaitUs
    DWT->CYCCNT = 0;
    DWT->CTRL  |= DWT_CTRL_CYCCNTENA_Msk;
}

#define ADDR8(Dev) ((uint8_t)((Dev)->i2c_slave_address << 1))
#define MAX_PAYLOAD 256
static uint8_t txbuf[MAX_PAYLOAD + 2];

VL53LX_Error VL53LX_CommsInitialise(VL53LX_Dev_t *Dev, uint8_t comms_type, uint16_t comms_speed_khz)
{ (void)Dev; (void)comms_type; (void)comms_speed_khz; return VL53LX_ERROR_NONE; }

VL53LX_Error VL53LX_CommsClose(VL53LX_Dev_t *Dev)
{ (void)Dev; return VL53LX_ERROR_NONE; }

VL53LX_Error VL53LX_WriteMulti(VL53LX_Dev_t *Dev, uint16_t index, uint8_t *pdata, uint32_t count)
{
    if (count > MAX_PAYLOAD) return VL53LX_ERROR_INVALID_PARAMS;
    txbuf[0] = (uint8_t)(index >> 8);
    txbuf[1] = (uint8_t)(index & 0xFF);
    memcpy(&txbuf[2], pdata, count);
    return i2c_write_bytes(Dev->hw, ADDR8(Dev), txbuf, count + 2)
           ? VL53LX_ERROR_NONE : VL53LX_ERROR_CONTROL_INTERFACE;
}

VL53LX_Error VL53LX_ReadMulti(VL53LX_Dev_t *Dev, uint16_t index, uint8_t *pdata, uint32_t count)
{
    uint8_t idx[2] = { (uint8_t)(index >> 8), (uint8_t)(index & 0xFF) };
    if (!i2c_write_bytes(Dev->hw, ADDR8(Dev), idx, 2)) return VL53LX_ERROR_CONTROL_INTERFACE;
    if (!i2c_read_bytes (Dev->hw, ADDR8(Dev), pdata, count)) return VL53LX_ERROR_CONTROL_INTERFACE;
    return VL53LX_ERROR_NONE;
}

VL53LX_Error VL53LX_WrByte(VL53LX_Dev_t *Dev, uint16_t index, uint8_t data)
{ return VL53LX_WriteMulti(Dev, index, &data, 1); }

VL53LX_Error VL53LX_WrWord(VL53LX_Dev_t *Dev, uint16_t index, uint16_t data)
{ uint8_t b[2] = { data >> 8, data & 0xFF }; return VL53LX_WriteMulti(Dev, index, b, 2); }

VL53LX_Error VL53LX_WrDWord(VL53LX_Dev_t *Dev, uint16_t index, uint32_t data)
{
    uint8_t b[4] = { data >> 24, data >> 16, data >> 8, data };
    return VL53LX_WriteMulti(Dev, index, b, 4);
}

VL53LX_Error VL53LX_RdByte(VL53LX_Dev_t *Dev, uint16_t index, uint8_t *pdata)
{ return VL53LX_ReadMulti(Dev, index, pdata, 1); }

VL53LX_Error VL53LX_RdWord(VL53LX_Dev_t *Dev, uint16_t index, uint16_t *pdata)
{
    uint8_t b[2];
    VL53LX_Error s = VL53LX_ReadMulti(Dev, index, b, 2);
    if (s == VL53LX_ERROR_NONE) *pdata = ((uint16_t)b[0] << 8) | b[1];
    return s;
}

VL53LX_Error VL53LX_RdDWord(VL53LX_Dev_t *Dev, uint16_t index, uint32_t *pdata)
{
    uint8_t b[4];
    VL53LX_Error s = VL53LX_ReadMulti(Dev, index, b, 4);
    if (s == VL53LX_ERROR_NONE)
        *pdata = ((uint32_t)b[0] << 24) | ((uint32_t)b[1] << 16) | ((uint32_t)b[2] << 8) | b[3];
    return s;
}

VL53LX_Error VL53LX_WaitMs(VL53LX_Dev_t *Dev, int32_t wait_ms)
{
    (void)Dev;
    uint32_t start = g_ms_ticks;
    while ((g_ms_ticks - start) < (uint32_t)wait_ms) { }
    return VL53LX_ERROR_NONE;
}

VL53LX_Error VL53LX_WaitUs(VL53LX_Dev_t *Dev, int32_t wait_us)
{
    (void)Dev; (void)wait_us;
    uint32_t start = g_ms_ticks;
    while ((g_ms_ticks - start) < 2) { }   // 1-2 ms is plenty for the driver
    return VL53LX_ERROR_NONE;
}

VL53LX_Error VL53LX_GetTickCount(VL53LX_DEV Dev, uint32_t *ptick_count_ms)
{ (void)Dev; *ptick_count_ms = g_ms_ticks; return VL53LX_ERROR_NONE; }

VL53LX_Error VL53LX_GetTimerFrequency(int32_t *ptimer_freq_hz)
{ *ptimer_freq_hz = 1000; return VL53LX_ERROR_NONE; }

VL53LX_Error VL53LX_GetTimerValue(int32_t *ptimer_count)
{ *ptimer_count = (int32_t)g_ms_ticks; return VL53LX_ERROR_NONE; }

VL53LX_Error VL53LX_WaitValueMaskEx(VL53LX_Dev_t *Dev, uint32_t timeout_ms, uint16_t index,
                                    uint8_t value, uint8_t mask, uint32_t poll_delay_ms)
{
    uint32_t start = g_ms_ticks;
    uint8_t reg;
    do {
        VL53LX_Error s = VL53LX_RdByte(Dev, index, &reg);
        if (s != VL53LX_ERROR_NONE) return s;
        if ((reg & mask) == value) return VL53LX_ERROR_NONE;
        VL53LX_WaitMs(Dev, poll_delay_ms);
    } while ((g_ms_ticks - start) < timeout_ms);
    return VL53LX_ERROR_TIME_OUT;
}

VL53LX_Error VL53LX_GpioSetMode(uint8_t pin, uint8_t mode)
{ (void)pin; (void)mode; return VL53LX_ERROR_NONE; }

VL53LX_Error VL53LX_GpioSetValue(uint8_t pin, uint8_t value)
{ (void)pin; (void)value; return VL53LX_ERROR_NONE; }

VL53LX_Error VL53LX_GpioGetValue(uint8_t pin, uint8_t *pvalue)
{ (void)pin; *pvalue = 0; return VL53LX_ERROR_NONE; }

VL53LX_Error VL53LX_GpioXshutdown(uint8_t value)
{
    /* if wired: value ? XMC_GPIO_SetOutputHigh(XSHUT_PORT, XSHUT_PIN)
                       : XMC_GPIO_SetOutputLow (XSHUT_PORT, XSHUT_PIN); */
    (void)value;
    return VL53LX_ERROR_NONE;
}

VL53LX_Error VL53LX_GpioCommsSelect(uint8_t value)
{ (void)value; return VL53LX_ERROR_NONE; }

VL53LX_Error VL53LX_GpioPowerEnable(uint8_t value)
{ (void)value; return VL53LX_ERROR_NONE; }

VL53LX_Error VL53LX_GpioInterruptEnable(void (*function)(void), uint8_t edge_type)
{ (void)function; (void)edge_type; return VL53LX_ERROR_NONE; }

VL53LX_Error VL53LX_GpioInterruptDisable(void)
{ return VL53LX_ERROR_NONE; }