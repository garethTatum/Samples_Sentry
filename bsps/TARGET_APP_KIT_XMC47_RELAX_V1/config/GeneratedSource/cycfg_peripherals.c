/*******************************************************************************
 * File Name: cycfg_peripherals.c
 *
 * Description:
 * Peripheral Hardware Block configuration
 * This file was automatically generated and should not be modified.
 * Configurator Backend 3.90.0
 * device-db 4.41.0.11271
 * mtb-xmclib-cat3 4.7.0.5494
 *
 *******************************************************************************
 * Copyright 2026, Infineon Technologies AG, or an affiliate of Infineon
 * Technologies AG. All rights reserved.
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 ******************************************************************************/

#include "cycfg_peripherals.h"

const XMC_CCU4_SLICE_COMPARE_CONFIG_t ccu4_2_ch_1_compare_config =
{
    .timer_mode = XMC_CCU4_SLICE_TIMER_COUNT_MODE_EA,
    .monoshot = XMC_CCU4_SLICE_TIMER_REPEAT_MODE_REPEAT,
    .shadow_xfer_clear = false,
    .dither_timer_period = false,
    .dither_duty_cycle = false,
    .prescaler_mode = XMC_CCU4_SLICE_PRESCALER_MODE_NORMAL,
    .mcm_enable = false,
    .prescaler_initval = XMC_CCU4_SLICE_PRESCALER_64,
    .float_limit = XMC_CCU4_SLICE_PRESCALER_32768,
    .dither_limit = 0U,
    .passive_level = XMC_CCU4_SLICE_OUTPUT_PASSIVE_LEVEL_HIGH,
    .timer_concatenation = false,
};
const XMC_CCU4_SLICE_EVENT_CONFIG_t ccu4_2_ch_1_event0_config =
{
    .edge = XMC_CCU4_SLICE_EVENT_EDGE_SENSITIVITY_NONE,
    .level = XMC_CCU4_SLICE_EVENT_LEVEL_SENSITIVITY_ACTIVE_HIGH,
    .duration = XMC_CCU4_SLICE_EVENT_FILTER_DISABLED,
};
const XMC_CCU4_SLICE_EVENT_CONFIG_t ccu4_2_ch_1_event1_config =
{
    .edge = XMC_CCU4_SLICE_EVENT_EDGE_SENSITIVITY_NONE,
    .level = XMC_CCU4_SLICE_EVENT_LEVEL_SENSITIVITY_ACTIVE_HIGH,
    .duration = XMC_CCU4_SLICE_EVENT_FILTER_DISABLED,
};
const XMC_CCU4_SLICE_EVENT_CONFIG_t ccu4_2_ch_1_event2_config =
{
    .edge = XMC_CCU4_SLICE_EVENT_EDGE_SENSITIVITY_NONE,
    .level = XMC_CCU4_SLICE_EVENT_LEVEL_SENSITIVITY_ACTIVE_HIGH,
    .duration = XMC_CCU4_SLICE_EVENT_FILTER_DISABLED,
};
const XMC_UART_CH_CONFIG_t CYBSP_DEBUG_UART_config =
{
    .baudrate = 115200UL,
    .normal_divider_mode = false,
    .data_bits = 8U,
    .frame_length = 8U,
    .stop_bits = 1U,
    .oversampling = 16U,
    .parity_mode = XMC_USIC_CH_PARITY_MODE_NONE,
};
const XMC_I2C_CH_CONFIG_t usic_1_ch_0_config =
{
    .baudrate = 400000U,
    .normal_divider_mode = false,
    .address = usic_1_ch_0_SLAVE_ADDRESS,
};

void init_cycfg_peripherals(void)
{
    XMC_CCU4_Init(ccu4_2_HW, XMC_CCU4_SLICE_MCMS_ACTION_TRANSFER_PR_CR);
    XMC_CCU4_StartPrescaler(ccu4_2_HW);
    XMC_CCU4_SLICE_CompareInit(ccu4_2_ch_1_HW, &ccu4_2_ch_1_compare_config);
    XMC_CCU4_SLICE_SetTimerCompareMatch(ccu4_2_ch_1_HW, 0U);
    XMC_CCU4_SLICE_SetTimerPeriodMatch(ccu4_2_ch_1_HW, 44999U);
    XMC_CCU4_SetMultiChannelShadowTransferMode(ccu4_2_HW, XMC_CCU4_MULTI_CHANNEL_SHADOW_TRANSFER_SW_SLICE1);
    XMC_CCU4_EnableShadowTransfer(ccu4_2_HW,
        XMC_CCU4_SHADOW_TRANSFER_SLICE_1 |
        XMC_CCU4_SHADOW_TRANSFER_DITHER_SLICE_1 |
        XMC_CCU4_SHADOW_TRANSFER_PRESCALER_SLICE_1 );
    XMC_CCU4_SLICE_ConfigureEvent(ccu4_2_ch_1_HW, XMC_CCU4_SLICE_EVENT_0, &ccu4_2_ch_1_event0_config);
    XMC_CCU4_SLICE_ConfigureEvent(ccu4_2_ch_1_HW, XMC_CCU4_SLICE_EVENT_1, &ccu4_2_ch_1_event1_config);
    XMC_CCU4_SLICE_ConfigureEvent(ccu4_2_ch_1_HW, XMC_CCU4_SLICE_EVENT_2, &ccu4_2_ch_1_event2_config);
    XMC_CCU4_EnableClock(ccu4_2_HW, ccu4_2_ch_1_NUM);
    XMC_CCU4_SLICE_SetTimerValue(ccu4_2_ch_1_HW, 0U);
    XMC_CCU4_SLICE_StartTimer(ccu4_2_ch_1_HW);
    XMC_UART_CH_InitEx(CYBSP_DEBUG_UART_HW, &CYBSP_DEBUG_UART_config, false);
    XMC_UART_CH_SetInputSource(CYBSP_DEBUG_UART_HW, (XMC_UART_CH_INPUT_t)XMC_USIC_CH_INPUT_DX0, CYBSP_DEBUG_UART_DX0_INPUT);
    XMC_UART_CH_SetSamplePoint(CYBSP_DEBUG_UART_HW, 8U);
    XMC_USIC_CH_SetFractionalDivider(CYBSP_DEBUG_UART_HW, XMC_USIC_CH_BRG_CLOCK_DIVIDER_MODE_FRACTIONAL, 851U);
    XMC_USIC_CH_SetBaudrateDivider(CYBSP_DEBUG_UART_HW, XMC_USIC_CH_BRG_CLOCK_SOURCE_DIVIDER, false, 64U, XMC_USIC_CH_BRG_CTQSEL_PDIV, 0U, 15U);
    XMC_USIC_CH_SetInterruptNodePointer(CYBSP_DEBUG_UART_HW, XMC_USIC_CH_INTERRUPT_NODE_POINTER_RECEIVE, 0U);
    XMC_UART_CH_EnableEvent(CYBSP_DEBUG_UART_HW, XMC_UART_CH_EVENT_STANDARD_RECEIVE);
    XMC_UART_CH_Start(CYBSP_DEBUG_UART_HW);
    XMC_I2C_CH_InitEx(usic_1_ch_0_HW, &usic_1_ch_0_config, true);
    XMC_I2C_CH_SetInputSource(usic_1_ch_0_HW, XMC_I2C_CH_INPUT_SDA, usic_1_ch_0_DX0_INPUT);
    XMC_I2C_CH_SetInputSource(usic_1_ch_0_HW, XMC_I2C_CH_INPUT_SCL, usic_1_ch_0_DX1_INPUT);
    XMC_USIC_CH_SetFractionalDivider(usic_1_ch_0_HW, XMC_USIC_CH_BRG_CLOCK_DIVIDER_MODE_FRACTIONAL, 639U);
    XMC_USIC_CH_SetBaudrateDivider(usic_1_ch_0_HW, XMC_USIC_CH_BRG_CLOCK_SOURCE_DIVIDER, false, 8U, XMC_USIC_CH_BRG_CTQSEL_PDIV, 0U, 24U);
    XMC_I2C_CH_Start(usic_1_ch_0_HW);
}
