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

XMC_VADC_GROUP_CONFIG_t vadc_0_group1_init_config =
{
    .emux_config.starting_external_channel = (uint32_t) 0,
    .emux_config.connected_channel = (uint32_t) 0,
    .emux_config.emux_mode = XMC_VADC_GROUP_EMUXMODE_SWCTRL,
    .emux_config.emux_coding = XMC_VADC_GROUP_EMUXCODE_BINARY,
    .emux_config.stce_usage = (uint32_t) 0,
    .boundary0 = (uint32_t) 0,
    .boundary1 = (uint32_t) 0,
    .arbitration_round_length = (uint32_t) 0,
    .arbiter_mode = (uint32_t) XMC_VADC_GROUP_ARBMODE_ALWAYS,
};
const XMC_VADC_GLOBAL_CONFIG_t vadc_0_config =
{
    .boundary0 = 0U,
    .boundary1 = 0U,
    .clock_config.analog_clock_divider = 1U,
    .clock_config.msb_conversion_clock = 0U,
    .clock_config.arbiter_clock_divider = 0U,
    .class0.sample_time_std_conv = (uint32_t) 0,
    .class0.conversion_mode_standard = XMC_VADC_CONVMODE_12BIT,
    .class0.sampling_phase_emux_channel = (uint32_t) 0,
    .class0.conversion_mode_emux = XMC_VADC_CONVMODE_12BIT,
    .class1.sample_time_std_conv = (uint32_t) 0,
    .class1.conversion_mode_standard = XMC_VADC_CONVMODE_12BIT,
    .class1.sampling_phase_emux_channel = (uint32_t) 0,
    .class1.conversion_mode_emux = XMC_VADC_CONVMODE_12BIT,
    .data_reduction_control = 0U,
    .wait_for_read_mode = 0U,
    .event_gen_enable = 0U,
    .disable_sleep_mode_control = 0U,
};
const XMC_VADC_BACKGROUND_CONFIG_t vadc_0_background_scan_config =
{
    .conv_start_mode = (uint32_t) XMC_VADC_STARTMODE_WFS,
    .req_src_priority = (uint32_t) XMC_VADC_GROUP_RS_PRIORITY_0,
    .src_specific_result_reg = (uint32_t) 0,
    .trigger_signal = (uint32_t) XMC_VADC_REQ_TR_A,
    .trigger_edge = (uint32_t) XMC_VADC_TRIGGER_EDGE_NONE,
    .gate_signal = (uint32_t) XMC_VADC_REQ_GT_A,
    .timer_mode = (uint32_t) false,
    .external_trigger = (uint32_t) false,
    .req_src_interrupt = (uint32_t) false,
    .enable_auto_scan = (uint32_t) false,
    .load_mode = (uint32_t) XMC_VADC_SCAN_LOAD_OVERWRITE,
};
const XMC_CCU4_SLICE_COMPARE_CONFIG_t ccu4_0_ch_0_compare_config =
{
    .timer_mode = XMC_CCU4_SLICE_TIMER_COUNT_MODE_EA,
    .monoshot = XMC_CCU4_SLICE_TIMER_REPEAT_MODE_REPEAT,
    .shadow_xfer_clear = false,
    .dither_timer_period = false,
    .dither_duty_cycle = false,
    .prescaler_mode = XMC_CCU4_SLICE_PRESCALER_MODE_NORMAL,
    .mcm_enable = false,
    .prescaler_initval = XMC_CCU4_SLICE_PRESCALER_16,
    .float_limit = XMC_CCU4_SLICE_PRESCALER_32768,
    .dither_limit = 0U,
    .passive_level = XMC_CCU4_SLICE_OUTPUT_PASSIVE_LEVEL_HIGH,
    .timer_concatenation = false,
};
const XMC_CCU4_SLICE_EVENT_CONFIG_t ccu4_0_ch_0_event0_config =
{
    .edge = XMC_CCU4_SLICE_EVENT_EDGE_SENSITIVITY_NONE,
    .level = XMC_CCU4_SLICE_EVENT_LEVEL_SENSITIVITY_ACTIVE_HIGH,
    .duration = XMC_CCU4_SLICE_EVENT_FILTER_DISABLED,
};
const XMC_CCU4_SLICE_EVENT_CONFIG_t ccu4_0_ch_0_event1_config =
{
    .edge = XMC_CCU4_SLICE_EVENT_EDGE_SENSITIVITY_NONE,
    .level = XMC_CCU4_SLICE_EVENT_LEVEL_SENSITIVITY_ACTIVE_HIGH,
    .duration = XMC_CCU4_SLICE_EVENT_FILTER_DISABLED,
};
const XMC_CCU4_SLICE_EVENT_CONFIG_t ccu4_0_ch_0_event2_config =
{
    .edge = XMC_CCU4_SLICE_EVENT_EDGE_SENSITIVITY_NONE,
    .level = XMC_CCU4_SLICE_EVENT_LEVEL_SENSITIVITY_ACTIVE_HIGH,
    .duration = XMC_CCU4_SLICE_EVENT_FILTER_DISABLED,
};
const XMC_CCU4_SLICE_COMPARE_CONFIG_t ccu4_0_ch_1_compare_config =
{
    .timer_mode = XMC_CCU4_SLICE_TIMER_COUNT_MODE_EA,
    .monoshot = XMC_CCU4_SLICE_TIMER_REPEAT_MODE_REPEAT,
    .shadow_xfer_clear = false,
    .dither_timer_period = false,
    .dither_duty_cycle = false,
    .prescaler_mode = XMC_CCU4_SLICE_PRESCALER_MODE_NORMAL,
    .mcm_enable = false,
    .prescaler_initval = XMC_CCU4_SLICE_PRESCALER_16,
    .float_limit = XMC_CCU4_SLICE_PRESCALER_32768,
    .dither_limit = 0U,
    .passive_level = XMC_CCU4_SLICE_OUTPUT_PASSIVE_LEVEL_HIGH,
    .timer_concatenation = false,
};
const XMC_CCU4_SLICE_EVENT_CONFIG_t ccu4_0_ch_1_event0_config =
{
    .edge = XMC_CCU4_SLICE_EVENT_EDGE_SENSITIVITY_NONE,
    .level = XMC_CCU4_SLICE_EVENT_LEVEL_SENSITIVITY_ACTIVE_HIGH,
    .duration = XMC_CCU4_SLICE_EVENT_FILTER_DISABLED,
};
const XMC_CCU4_SLICE_EVENT_CONFIG_t ccu4_0_ch_1_event1_config =
{
    .edge = XMC_CCU4_SLICE_EVENT_EDGE_SENSITIVITY_NONE,
    .level = XMC_CCU4_SLICE_EVENT_LEVEL_SENSITIVITY_ACTIVE_HIGH,
    .duration = XMC_CCU4_SLICE_EVENT_FILTER_DISABLED,
};
const XMC_CCU4_SLICE_EVENT_CONFIG_t ccu4_0_ch_1_event2_config =
{
    .edge = XMC_CCU4_SLICE_EVENT_EDGE_SENSITIVITY_NONE,
    .level = XMC_CCU4_SLICE_EVENT_LEVEL_SENSITIVITY_ACTIVE_HIGH,
    .duration = XMC_CCU4_SLICE_EVENT_FILTER_DISABLED,
};
const XMC_CCU4_SLICE_COMPARE_CONFIG_t ccu4_2_ch_2_compare_config =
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
const XMC_CCU4_SLICE_EVENT_CONFIG_t ccu4_2_ch_2_event0_config =
{
    .edge = XMC_CCU4_SLICE_EVENT_EDGE_SENSITIVITY_NONE,
    .level = XMC_CCU4_SLICE_EVENT_LEVEL_SENSITIVITY_ACTIVE_HIGH,
    .duration = XMC_CCU4_SLICE_EVENT_FILTER_DISABLED,
};
const XMC_CCU4_SLICE_EVENT_CONFIG_t ccu4_2_ch_2_event1_config =
{
    .edge = XMC_CCU4_SLICE_EVENT_EDGE_SENSITIVITY_NONE,
    .level = XMC_CCU4_SLICE_EVENT_LEVEL_SENSITIVITY_ACTIVE_HIGH,
    .duration = XMC_CCU4_SLICE_EVENT_FILTER_DISABLED,
};
const XMC_CCU4_SLICE_EVENT_CONFIG_t ccu4_2_ch_2_event2_config =
{
    .edge = XMC_CCU4_SLICE_EVENT_EDGE_SENSITIVITY_NONE,
    .level = XMC_CCU4_SLICE_EVENT_LEVEL_SENSITIVITY_ACTIVE_HIGH,
    .duration = XMC_CCU4_SLICE_EVENT_FILTER_DISABLED,
};
const XMC_CCU4_SLICE_COMPARE_CONFIG_t ccu4_2_ch_3_compare_config =
{
    .timer_mode = XMC_CCU4_SLICE_TIMER_COUNT_MODE_EA,
    .monoshot = XMC_CCU4_SLICE_TIMER_REPEAT_MODE_REPEAT,
    .shadow_xfer_clear = false,
    .dither_timer_period = false,
    .dither_duty_cycle = false,
    .prescaler_mode = XMC_CCU4_SLICE_PRESCALER_MODE_NORMAL,
    .mcm_enable = false,
    .prescaler_initval = XMC_CCU4_SLICE_PRESCALER_16,
    .float_limit = XMC_CCU4_SLICE_PRESCALER_32768,
    .dither_limit = 0U,
    .passive_level = XMC_CCU4_SLICE_OUTPUT_PASSIVE_LEVEL_HIGH,
    .timer_concatenation = false,
};
const XMC_CCU4_SLICE_EVENT_CONFIG_t ccu4_2_ch_3_event0_config =
{
    .edge = XMC_CCU4_SLICE_EVENT_EDGE_SENSITIVITY_NONE,
    .level = XMC_CCU4_SLICE_EVENT_LEVEL_SENSITIVITY_ACTIVE_HIGH,
    .duration = XMC_CCU4_SLICE_EVENT_FILTER_DISABLED,
};
const XMC_CCU4_SLICE_EVENT_CONFIG_t ccu4_2_ch_3_event1_config =
{
    .edge = XMC_CCU4_SLICE_EVENT_EDGE_SENSITIVITY_NONE,
    .level = XMC_CCU4_SLICE_EVENT_LEVEL_SENSITIVITY_ACTIVE_HIGH,
    .duration = XMC_CCU4_SLICE_EVENT_FILTER_DISABLED,
};
const XMC_CCU4_SLICE_EVENT_CONFIG_t ccu4_2_ch_3_event2_config =
{
    .edge = XMC_CCU4_SLICE_EVENT_EDGE_SENSITIVITY_NONE,
    .level = XMC_CCU4_SLICE_EVENT_LEVEL_SENSITIVITY_ACTIVE_HIGH,
    .duration = XMC_CCU4_SLICE_EVENT_FILTER_DISABLED,
};
const XMC_ERU_ETL_CONFIG_t eru_0_etl_0_config =
{
    .input_b = ERU0_EXS0B,
    .enable_output_trigger = 1,
    .status_flag_mode = XMC_ERU_ETL_STATUS_FLAG_MODE_SWCTRL,
    .source = XMC_ERU0_ETL0,
    .edge_detection = XMC_ERU_ETL_EDGE_DETECTION_DISABLED,
};
const XMC_ERU_ETL_CONFIG_t eru_0_etl_1_config =
{
    .input_a = ERU0_EXS1A,
    .enable_output_trigger = 1,
    .status_flag_mode = XMC_ERU_ETL_STATUS_FLAG_MODE_SWCTRL,
    .source = XMC_ERU0_ETL1,
    .edge_detection = XMC_ERU_ETL_EDGE_DETECTION_DISABLED,
};
const XMC_UART_CH_CONFIG_t CYBSP_DEBUG_UART_config =
{
    .baudrate = 230400UL,
    .normal_divider_mode = false,
    .data_bits = 8U,
    .frame_length = 8U,
    .stop_bits = 1U,
    .oversampling = 16U,
    .parity_mode = XMC_USIC_CH_PARITY_MODE_NONE,
};
const XMC_SPI_CH_CONFIG_t usic_0_ch_1_config =
{
    .baudrate = 19200U,
    .bus_mode = XMC_SPI_CH_BUS_MODE_MASTER,
    .selo_inversion = XMC_SPI_CH_SLAVE_SEL_SAME_AS_MSLS,
    .parity_mode = XMC_USIC_CH_PARITY_MODE_NONE,
};
const XMC_I2C_CH_CONFIG_t usic_1_ch_0_config =
{
    .baudrate = 100000U,
    .normal_divider_mode = false,
    .address = usic_1_ch_0_SLAVE_ADDRESS,
};
const XMC_SPI_CH_CONFIG_t SPI0_config =
{
    .baudrate = 250000U,
    .bus_mode = XMC_SPI_CH_BUS_MODE_MASTER,
    .selo_inversion = XMC_SPI_CH_SLAVE_SEL_SAME_AS_MSLS,
    .parity_mode = XMC_USIC_CH_PARITY_MODE_NONE,
};
const XMC_UART_CH_CONFIG_t usic_2_ch_0_config =
{
    .baudrate = 230400UL,
    .normal_divider_mode = false,
    .data_bits = 8U,
    .frame_length = 8U,
    .stop_bits = 1U,
    .oversampling = 16U,
    .parity_mode = XMC_USIC_CH_PARITY_MODE_NONE,
};
const XMC_VADC_RESULT_CONFIG_t vadc_0_group_1_result_0_config =
{
    .data_reduction_control = (uint32_t) 0,
    .post_processing_mode = (uint32_t) XMC_VADC_DMM_REDUCTION_MODE,
    .wait_for_read_mode = (uint32_t) false,
    .part_of_fifo = (uint32_t) false,
    .event_gen_enable = false,
};
const XMC_VADC_RESULT_CONFIG_t vadc_0_group_1_result_1_config =
{
    .data_reduction_control = (uint32_t) 0,
    .post_processing_mode = (uint32_t) XMC_VADC_DMM_REDUCTION_MODE,
    .wait_for_read_mode = (uint32_t) false,
    .part_of_fifo = (uint32_t) false,
    .event_gen_enable = false,
};
const XMC_VADC_SCAN_CONFIG_t vadc_0_group_1_scan_config =
{
    .conv_start_mode = (uint32_t) XMC_VADC_STARTMODE_WFS,
    .req_src_priority = (uint32_t) XMC_VADC_GROUP_RS_PRIORITY_0,
    .trigger_edge = (uint32_t) XMC_VADC_TRIGGER_EDGE_NONE,
    .timer_mode = (uint32_t) false,
    .external_trigger = (uint32_t) false,
    .req_src_interrupt = (uint32_t) false,
    .enable_auto_scan = (uint32_t) true,
    .load_mode = (uint32_t) XMC_VADC_SCAN_LOAD_OVERWRITE,
    .src_specific_result_reg = (uint32_t) 0,
};
const XMC_VADC_GROUP_CLASS_t vadc_0_1_iclass_0 =
{
    .sample_time_std_conv = (uint32_t) 0,
    .conversion_mode_standard = XMC_VADC_CONVMODE_12BIT,
    .sampling_phase_emux_channel = (uint32_t) 0,
    .conversion_mode_emux = XMC_VADC_CONVMODE_12BIT,
};
const XMC_VADC_GROUP_CLASS_t vadc_0_1_iclass_1 =
{
    .sample_time_std_conv = (uint32_t) 0,
    .conversion_mode_standard = XMC_VADC_CONVMODE_12BIT,
    .sampling_phase_emux_channel = (uint32_t) 0,
    .conversion_mode_emux = XMC_VADC_CONVMODE_12BIT,
};
const XMC_VADC_CHANNEL_CONFIG_t vadc_0_group_1_ch_0_config =
{
    .input_class = (uint32_t) XMC_VADC_CHANNEL_CONV_GROUP_CLASS0,
    .lower_boundary_select = (uint32_t) XMC_VADC_CHANNEL_BOUNDARY_GROUP_BOUND0,
    .upper_boundary_select = (uint32_t) XMC_VADC_CHANNEL_BOUNDARY_GROUP_BOUND0,
    .event_gen_criteria = (uint32_t) XMC_VADC_CHANNEL_EVGEN_NEVER,
    .sync_conversion = (uint32_t) false,
    .alternate_reference = (uint32_t) XMC_VADC_CHANNEL_REF_INTREF,
    .result_reg_number = (uint32_t) 0,
    .use_global_result = (uint32_t) 0,
    .result_alignment = (uint32_t) XMC_VADC_RESULT_ALIGN_LEFT,
    .broken_wire_detect_channel = (uint32_t) XMC_VADC_CHANNEL_BWDCH_VAGND,
    .broken_wire_detect = (uint32_t) false,
    .channel_priority = (bool) false,
    .alias_channel = (int8_t) XMC_VADC_CHANNEL_ALIAS_DISABLED,
};
const XMC_VADC_CHANNEL_CONFIG_t vadc_0_group_1_ch_1_config =
{
    .input_class = (uint32_t) XMC_VADC_CHANNEL_CONV_GROUP_CLASS0,
    .lower_boundary_select = (uint32_t) XMC_VADC_CHANNEL_BOUNDARY_GROUP_BOUND0,
    .upper_boundary_select = (uint32_t) XMC_VADC_CHANNEL_BOUNDARY_GROUP_BOUND0,
    .event_gen_criteria = (uint32_t) XMC_VADC_CHANNEL_EVGEN_NEVER,
    .sync_conversion = (uint32_t) false,
    .alternate_reference = (uint32_t) XMC_VADC_CHANNEL_REF_INTREF,
    .result_reg_number = (uint32_t) 1,
    .use_global_result = (uint32_t) 0,
    .result_alignment = (uint32_t) XMC_VADC_RESULT_ALIGN_LEFT,
    .broken_wire_detect_channel = (uint32_t) XMC_VADC_CHANNEL_BWDCH_VAGND,
    .broken_wire_detect = (uint32_t) false,
    .channel_priority = (bool) false,
    .alias_channel = (int8_t) XMC_VADC_CHANNEL_ALIAS_DISABLED,
};

void init_cycfg_peripherals(void)
{
    XMC_CCU4_Init(ccu4_0_HW, XMC_CCU4_SLICE_MCMS_ACTION_TRANSFER_PR_CR);
    XMC_CCU4_StartPrescaler(ccu4_0_HW);
    XMC_CCU4_Init(ccu4_1_HW, XMC_CCU4_SLICE_MCMS_ACTION_TRANSFER_PR_CR);
    XMC_CCU4_StartPrescaler(ccu4_1_HW);
    XMC_CCU4_Init(ccu4_2_HW, XMC_CCU4_SLICE_MCMS_ACTION_TRANSFER_PR_CR);
    XMC_CCU4_StartPrescaler(ccu4_2_HW);
    /* Update group input classes configuration. */
    vadc_0_group1_init_config.class0 = vadc_0_1_iclass_0;
    vadc_0_group1_init_config.class1 = vadc_0_1_iclass_1;
    /* Global configuration. */
    XMC_VADC_GLOBAL_Init(vadc_0_HW, &vadc_0_config);
    XMC_VADC_GROUP_Init(vadc_0_group_1_HW, &vadc_0_group1_init_config);
    XMC_VADC_GROUP_SetPowerMode(vadc_0_group_1_HW, (XMC_VADC_GROUP_POWERMODE_t) XMC_VADC_GROUP_POWERMODE_NORMAL);
    XMC_VADC_GLOBAL_DisablePostCalibration(vadc_0_HW, 1U);
    XMC_VADC_GLOBAL_StartupCalibration(vadc_0_HW);
    XMC_CCU4_SLICE_CompareInit(ccu4_0_ch_0_HW, &ccu4_0_ch_0_compare_config);
    XMC_CCU4_SLICE_SetTimerCompareMatch(ccu4_0_ch_0_HW, 0U);
    XMC_CCU4_SLICE_SetTimerPeriodMatch(ccu4_0_ch_0_HW, 1124U);
    XMC_CCU4_SetMultiChannelShadowTransferMode(ccu4_0_HW, XMC_CCU4_MULTI_CHANNEL_SHADOW_TRANSFER_SW_SLICE0);
    XMC_CCU4_EnableShadowTransfer(ccu4_0_HW,
        XMC_CCU4_SHADOW_TRANSFER_SLICE_0 |
        XMC_CCU4_SHADOW_TRANSFER_DITHER_SLICE_0 |
        XMC_CCU4_SHADOW_TRANSFER_PRESCALER_SLICE_0 );
    XMC_CCU4_SLICE_ConfigureEvent(ccu4_0_ch_0_HW, XMC_CCU4_SLICE_EVENT_0, &ccu4_0_ch_0_event0_config);
    XMC_CCU4_SLICE_ConfigureEvent(ccu4_0_ch_0_HW, XMC_CCU4_SLICE_EVENT_1, &ccu4_0_ch_0_event1_config);
    XMC_CCU4_SLICE_ConfigureEvent(ccu4_0_ch_0_HW, XMC_CCU4_SLICE_EVENT_2, &ccu4_0_ch_0_event2_config);
    XMC_CCU4_EnableClock(ccu4_0_HW, ccu4_0_ch_0_NUM);
    XMC_CCU4_SLICE_SetTimerValue(ccu4_0_ch_0_HW, 0U);
    XMC_CCU4_SLICE_StartTimer(ccu4_0_ch_0_HW);
    XMC_CCU4_SLICE_CompareInit(ccu4_0_ch_1_HW, &ccu4_0_ch_1_compare_config);
    XMC_CCU4_SLICE_SetTimerCompareMatch(ccu4_0_ch_1_HW, 0U);
    XMC_CCU4_SLICE_SetTimerPeriodMatch(ccu4_0_ch_1_HW, 1124U);
    XMC_CCU4_SetMultiChannelShadowTransferMode(ccu4_0_HW, XMC_CCU4_MULTI_CHANNEL_SHADOW_TRANSFER_SW_SLICE1);
    XMC_CCU4_EnableShadowTransfer(ccu4_0_HW,
        XMC_CCU4_SHADOW_TRANSFER_SLICE_1 |
        XMC_CCU4_SHADOW_TRANSFER_DITHER_SLICE_1 |
        XMC_CCU4_SHADOW_TRANSFER_PRESCALER_SLICE_1 );
    XMC_CCU4_SLICE_ConfigureEvent(ccu4_0_ch_1_HW, XMC_CCU4_SLICE_EVENT_0, &ccu4_0_ch_1_event0_config);
    XMC_CCU4_SLICE_ConfigureEvent(ccu4_0_ch_1_HW, XMC_CCU4_SLICE_EVENT_1, &ccu4_0_ch_1_event1_config);
    XMC_CCU4_SLICE_ConfigureEvent(ccu4_0_ch_1_HW, XMC_CCU4_SLICE_EVENT_2, &ccu4_0_ch_1_event2_config);
    XMC_CCU4_EnableClock(ccu4_0_HW, ccu4_0_ch_1_NUM);
    XMC_CCU4_SLICE_SetTimerValue(ccu4_0_ch_1_HW, 0U);
    XMC_CCU4_SLICE_StartTimer(ccu4_0_ch_1_HW);
    XMC_CCU4_SLICE_CompareInit(ccu4_2_ch_2_HW, &ccu4_2_ch_2_compare_config);
    XMC_CCU4_SLICE_SetTimerCompareMatch(ccu4_2_ch_2_HW, 0U);
    XMC_CCU4_SLICE_SetTimerPeriodMatch(ccu4_2_ch_2_HW, 44999U);
    XMC_CCU4_SetMultiChannelShadowTransferMode(ccu4_2_HW, XMC_CCU4_MULTI_CHANNEL_SHADOW_TRANSFER_SW_SLICE2);
    XMC_CCU4_EnableShadowTransfer(ccu4_2_HW,
        XMC_CCU4_SHADOW_TRANSFER_SLICE_2 |
        XMC_CCU4_SHADOW_TRANSFER_DITHER_SLICE_2 |
        XMC_CCU4_SHADOW_TRANSFER_PRESCALER_SLICE_2 );
    XMC_CCU4_SLICE_ConfigureEvent(ccu4_2_ch_2_HW, XMC_CCU4_SLICE_EVENT_0, &ccu4_2_ch_2_event0_config);
    XMC_CCU4_SLICE_ConfigureEvent(ccu4_2_ch_2_HW, XMC_CCU4_SLICE_EVENT_1, &ccu4_2_ch_2_event1_config);
    XMC_CCU4_SLICE_ConfigureEvent(ccu4_2_ch_2_HW, XMC_CCU4_SLICE_EVENT_2, &ccu4_2_ch_2_event2_config);
    XMC_CCU4_EnableClock(ccu4_2_HW, ccu4_2_ch_2_NUM);
    XMC_CCU4_SLICE_SetTimerValue(ccu4_2_ch_2_HW, 0U);
    XMC_CCU4_SLICE_StartTimer(ccu4_2_ch_2_HW);
    XMC_CCU4_SLICE_CompareInit(ccu4_2_ch_3_HW, &ccu4_2_ch_3_compare_config);
    XMC_CCU4_SLICE_SetTimerCompareMatch(ccu4_2_ch_3_HW, 0U);
    XMC_CCU4_SLICE_SetTimerPeriodMatch(ccu4_2_ch_3_HW, 1124U);
    XMC_CCU4_SetMultiChannelShadowTransferMode(ccu4_2_HW, XMC_CCU4_MULTI_CHANNEL_SHADOW_TRANSFER_SW_SLICE3);
    XMC_CCU4_EnableShadowTransfer(ccu4_2_HW,
        XMC_CCU4_SHADOW_TRANSFER_SLICE_3 |
        XMC_CCU4_SHADOW_TRANSFER_DITHER_SLICE_3 |
        XMC_CCU4_SHADOW_TRANSFER_PRESCALER_SLICE_3 );
    XMC_CCU4_SLICE_ConfigureEvent(ccu4_2_ch_3_HW, XMC_CCU4_SLICE_EVENT_0, &ccu4_2_ch_3_event0_config);
    XMC_CCU4_SLICE_ConfigureEvent(ccu4_2_ch_3_HW, XMC_CCU4_SLICE_EVENT_1, &ccu4_2_ch_3_event1_config);
    XMC_CCU4_SLICE_ConfigureEvent(ccu4_2_ch_3_HW, XMC_CCU4_SLICE_EVENT_2, &ccu4_2_ch_3_event2_config);
    XMC_CCU4_EnableClock(ccu4_2_HW, ccu4_2_ch_3_NUM);
    XMC_CCU4_SLICE_SetTimerValue(ccu4_2_ch_3_HW, 0U);
    XMC_CCU4_SLICE_StartTimer(ccu4_2_ch_3_HW);
    XMC_ERU_ETL_Init(eru_0_etl_0_HW, &eru_0_etl_0_config);
    XMC_ERU_ETL_Init(eru_0_etl_1_HW, &eru_0_etl_1_config);
    XMC_UART_CH_InitEx(CYBSP_DEBUG_UART_HW, &CYBSP_DEBUG_UART_config, false);
    XMC_UART_CH_SetInputSource(CYBSP_DEBUG_UART_HW, (XMC_UART_CH_INPUT_t)XMC_USIC_CH_INPUT_DX0, CYBSP_DEBUG_UART_DX0_INPUT);
    XMC_UART_CH_SetSamplePoint(CYBSP_DEBUG_UART_HW, 8U);
    XMC_USIC_CH_SetFractionalDivider(CYBSP_DEBUG_UART_HW, XMC_USIC_CH_BRG_CLOCK_DIVIDER_MODE_FRACTIONAL, 969U);
    XMC_USIC_CH_SetBaudrateDivider(CYBSP_DEBUG_UART_HW, XMC_USIC_CH_BRG_CLOCK_SOURCE_DIVIDER, false, 36U, XMC_USIC_CH_BRG_CTQSEL_PDIV, 0U, 15U);
    XMC_USIC_CH_SetInterruptNodePointer(CYBSP_DEBUG_UART_HW, XMC_USIC_CH_INTERRUPT_NODE_POINTER_RECEIVE, 0U);
    XMC_UART_CH_EnableEvent(CYBSP_DEBUG_UART_HW, XMC_UART_CH_EVENT_STANDARD_RECEIVE);
    XMC_UART_CH_Start(CYBSP_DEBUG_UART_HW);
    XMC_SPI_CH_InitEx(usic_0_ch_1_HW, &usic_0_ch_1_config, true);
    XMC_SPI_CH_SetBitOrderMsbFirst(usic_0_ch_1_HW);
    XMC_SPI_CH_SetWordLength(usic_0_ch_1_HW, 8U);
    XMC_SPI_CH_SetFrameLength(usic_0_ch_1_HW, 64U);
    XMC_SPI_CH_SetTransmitMode(usic_0_ch_1_HW, XMC_SPI_CH_MODE_STANDARD);
    XMC_SPI_CH_SetInputSource(usic_0_ch_1_HW, XMC_SPI_CH_INPUT_DIN0, USIC0_CH1_DX0CR_DSEL_VALUE);
    XMC_USIC_CH_SetFractionalDivider(usic_0_ch_1_HW, XMC_USIC_CH_BRG_CLOCK_DIVIDER_MODE_NORMAL, 218U);
    XMC_USIC_CH_SetBaudrateDivider(usic_0_ch_1_HW, XMC_USIC_CH_BRG_CLOCK_SOURCE_DIVIDER, false, 802U, XMC_USIC_CH_BRG_CTQSEL_PDIV, 0U, 1U);
    XMC_SPI_CH_DisableFEM(usic_0_ch_1_HW);
    XMC_SPI_CH_ConfigureShiftClockOutput(usic_0_ch_1_HW, XMC_SPI_CH_BRG_SHIFT_CLOCK_PASSIVE_LEVEL_0_DELAY_ENABLED, XMC_SPI_CH_BRG_SHIFT_CLOCK_OUTPUT_SCLK);
    XMC_SPI_CH_DisableSlaveSelect(usic_0_ch_1_HW);
    XMC_SPI_CH_SetSlaveSelectPolarity(usic_0_ch_1_HW, XMC_SPI_CH_SLAVE_SEL_SAME_AS_MSLS);
    XMC_SPI_CH_DisableSlaveSelectCodedMode(usic_0_ch_1_HW);
    XMC_SPI_CH_SetSlaveSelectDelay(usic_0_ch_1_HW, 2);
    XMC_USIC_CH_DisableDelayCompensation(usic_0_ch_1_HW);
    XMC_SPI_CH_Start(usic_0_ch_1_HW);
    XMC_I2C_CH_InitEx(usic_1_ch_0_HW, &usic_1_ch_0_config, true);
    XMC_I2C_CH_SetInputSource(usic_1_ch_0_HW, XMC_I2C_CH_INPUT_SDA, usic_1_ch_0_DX0_INPUT);
    XMC_I2C_CH_SetInputSource(usic_1_ch_0_HW, XMC_I2C_CH_INPUT_SCL, usic_1_ch_0_DX1_INPUT);
    XMC_USIC_CH_SetFractionalDivider(usic_1_ch_0_HW, XMC_USIC_CH_BRG_CLOCK_DIVIDER_MODE_FRACTIONAL, 1023U);
    XMC_USIC_CH_SetBaudrateDivider(usic_1_ch_0_HW, XMC_USIC_CH_BRG_CLOCK_SOURCE_DIVIDER, false, 143U, XMC_USIC_CH_BRG_CTQSEL_PDIV, 0U, 9U);
    XMC_I2C_CH_Start(usic_1_ch_0_HW);
    XMC_SPI_CH_InitEx(SPI0_HW, &SPI0_config, true);
    XMC_SPI_CH_SetBitOrderLsbFirst(SPI0_HW);
    XMC_SPI_CH_SetWordLength(SPI0_HW, 8U);
    XMC_SPI_CH_SetFrameLength(SPI0_HW, 8U);
    XMC_SPI_CH_SetTransmitMode(SPI0_HW, XMC_SPI_CH_MODE_STANDARD);
    XMC_SPI_CH_SetInputSource(SPI0_HW, XMC_SPI_CH_INPUT_DIN0, USIC1_CH1_DX0CR_DSEL_VALUE);
    XMC_USIC_CH_SetFractionalDivider(SPI0_HW, XMC_USIC_CH_BRG_CLOCK_DIVIDER_MODE_NORMAL, 1023U);
    XMC_USIC_CH_SetBaudrateDivider(SPI0_HW, XMC_USIC_CH_BRG_CLOCK_SOURCE_DIVIDER, false, 288U, XMC_USIC_CH_BRG_CTQSEL_PDIV, 0U, 1U);
    XMC_SPI_CH_DisableFEM(SPI0_HW);
    XMC_SPI_CH_ConfigureShiftClockOutput(SPI0_HW, XMC_SPI_CH_BRG_SHIFT_CLOCK_PASSIVE_LEVEL_1_DELAY_DISABLED, XMC_SPI_CH_BRG_SHIFT_CLOCK_OUTPUT_SCLK);
    XMC_SPI_CH_DisableSlaveSelect(SPI0_HW);
    XMC_SPI_CH_SetSlaveSelectPolarity(SPI0_HW, XMC_SPI_CH_SLAVE_SEL_SAME_AS_MSLS);
    XMC_SPI_CH_DisableSlaveSelectCodedMode(SPI0_HW);
    XMC_SPI_CH_SetSlaveSelectDelay(SPI0_HW, 2);
    XMC_USIC_CH_DisableDelayCompensation(SPI0_HW);
    XMC_SPI_CH_Start(SPI0_HW);
    XMC_UART_CH_InitEx(usic_2_ch_0_HW, &usic_2_ch_0_config, false);
    XMC_UART_CH_SetInputSource(usic_2_ch_0_HW, (XMC_UART_CH_INPUT_t)XMC_USIC_CH_INPUT_DX0, usic_2_ch_0_DX0_INPUT);
    XMC_UART_CH_SetSamplePoint(usic_2_ch_0_HW, 8U);
    XMC_USIC_CH_SetFractionalDivider(usic_2_ch_0_HW, XMC_USIC_CH_BRG_CLOCK_DIVIDER_MODE_FRACTIONAL, 969U);
    XMC_USIC_CH_SetBaudrateDivider(usic_2_ch_0_HW, XMC_USIC_CH_BRG_CLOCK_SOURCE_DIVIDER, false, 36U, XMC_USIC_CH_BRG_CTQSEL_PDIV, 0U, 15U);
    XMC_USIC_CH_RXFIFO_Configure(usic_2_ch_0_HW, usic_2_ch_0_RXFIFO_DPTR, usic_2_ch_0_RXFIFO_SIZE, usic_2_ch_0_RXFIFO_LIMIT);
    XMC_UART_CH_Start(usic_2_ch_0_HW);
    /* Request source initializations. */
    XMC_VADC_GROUP_ScanSetGatingMode(vadc_0_group_1_HW, (XMC_VADC_GATEMODE_t) XMC_VADC_GATEMODE_IGNORE );
    XMC_VADC_GROUP_ScanSetReqSrcEventInterruptNode(vadc_0_group_1_HW, (XMC_VADC_SR_t) XMC_VADC_SR_GROUP_SR0);
    XMC_VADC_GROUP_ScanSetReqSrcEventInterruptNode(vadc_0_group_1_HW, (XMC_VADC_SR_t) XMC_VADC_SR_GROUP_SR1);
    XMC_VADC_GROUP_ScanSetReqSrcEventInterruptNode(vadc_0_group_1_HW, (XMC_VADC_SR_t) XMC_VADC_SR_GROUP_SR2);
    XMC_VADC_GROUP_ScanSetReqSrcEventInterruptNode(vadc_0_group_1_HW, (XMC_VADC_SR_t) XMC_VADC_SR_GROUP_SR3);
    XMC_VADC_GROUP_ScanInit(vadc_0_group_1_HW, &vadc_0_group_1_scan_config);
    
    /* RESULT init. */
    XMC_VADC_GROUP_ResultInit(vadc_0_group_1_HW, (uint32_t)0, &vadc_0_group_1_result_0_config);
    XMC_VADC_GROUP_ResultInit(vadc_0_group_1_HW, (uint32_t)1, &vadc_0_group_1_result_1_config);
    
    /* Insert channels into the scan request sources. */
    XMC_VADC_GROUP_ScanAddMultipleChannels(vadc_0_group_1_HW, vadc_0_group_1_SCAN_CHANNELS);
    /* Channel init. */
    XMC_VADC_GROUP_ChannelInit(vadc_0_group_1_HW, (uint32_t)0, &vadc_0_group_1_ch_0_config);
    /* Channel init. */
    XMC_VADC_GROUP_ChannelInit(vadc_0_group_1_HW, (uint32_t)1, &vadc_0_group_1_ch_1_config);
}
