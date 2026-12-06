/*******************************************************************************
 * File Name: cycfg_peripherals.h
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

#if !defined(CYCFG_PERIPHERALS_H)
#define CYCFG_PERIPHERALS_H

#include "cycfg_notices.h"
#include "xmc_ccu4.h"
#include "xmc_vadc.h"
#include "xmc_eru.h"
#include "cycfg_routing.h"
#include "xmc_uart.h"
#include "xmc_spi.h"
#include "xmc_i2c.h"

#if defined(__cplusplus)
extern "C" {
#endif /* defined(__cplusplus) */

#define ccu4_0_ENABLED 1U
#define ccu4_0_NUM 0U
#define ccu4_0_HW CCU40
#define ccu4_1_ENABLED 1U
#define ccu4_1_NUM 1U
#define ccu4_1_HW CCU41
#define ccu4_2_ENABLED 1U
#define ccu4_2_NUM 2U
#define ccu4_2_HW CCU42
#define vadc_0_ENABLED 1U
#define vadc_0_HW VADC
#define vadc_0_SR0_INTERRUPT_HANDLER VADC0_C0_0_IRQHandler
#define vadc_0_SR1_INTERRUPT_HANDLER VADC0_C0_1_IRQHandler
#define vadc_0_SR2_INTERRUPT_HANDLER VADC0_C0_2_IRQHandler
#define vadc_0_SR3_INTERRUPT_HANDLER VADC0_C0_3_IRQHandler
#define vadc_0_SR0_IRQN VADC0_C0_0_IRQn
#define vadc_0_SR1_IRQN VADC0_C0_1_IRQn
#define vadc_0_SR2_IRQN VADC0_C0_2_IRQn
#define vadc_0_SR3_IRQN VADC0_C0_3_IRQn
#define ccu4_0_ch_0_ENABLED 1U
#define ccu4_0_ch_0_NUM 0U
#define ccu4_0_ch_0_HW CCU40_CC40
#define ccu4_0_ch_0_TICK_NS 111U
#define ccu4_0_ch_1_ENABLED 1U
#define ccu4_0_ch_1_NUM 1U
#define ccu4_0_ch_1_HW CCU40_CC41
#define ccu4_0_ch_1_TICK_NS 111U
#define ccu4_2_ch_2_ENABLED 1U
#define ccu4_2_ch_2_NUM 2U
#define ccu4_2_ch_2_HW CCU42_CC42
#define ccu4_2_ch_2_TICK_NS 444U
#define ccu4_2_ch_3_ENABLED 1U
#define ccu4_2_ch_3_NUM 3U
#define ccu4_2_ch_3_HW CCU42_CC43
#define ccu4_2_ch_3_TICK_NS 111U
#define eru_0_ers_0_ENABLED 1U
#define XMC_ERU0_ETL0 XMC_ERU_ETL_SOURCE_B
#define eru_0_ers_1_ENABLED 1U
#define XMC_ERU0_ETL1 XMC_ERU_ETL_SOURCE_A
#define eru_0_etl_0_ENABLED 1U
#define eru_0_etl_0_NUM 0U
#define eru_0_etl_0_HW ERU0_ETL0
#define eru_0_etl_1_ENABLED 1U
#define eru_0_etl_1_NUM 1U
#define eru_0_etl_1_HW ERU0_ETL1
#define CYBSP_DEBUG_UART_ENABLED 1U
#define CYBSP_DEBUG_UART_NUM 0U
#define CYBSP_DEBUG_UART_HW XMC_UART0_CH0
#define CYBSP_DEBUG_UART_DX0_INPUT USIC0_CH0_DX0CR_DSEL_VALUE
#define CYBSP_DEBUG_UART_RECEIVE_EVENT_HANDLER USIC0_0_IRQHandler
#define CYBSP_DEBUG_UART_RECEIVE_EVENT_IRQN USIC0_0_IRQn
#define usic_0_ch_1_ENABLED 1U
#define usic_0_ch_1_NUM 1U
#define usic_0_ch_1_HW XMC_SPI0_CH1
#define usic_0_ch_1_SS_0_CHANNEL XMC_SPI_CH_SLAVE_SELECT_0
#define usic_1_ch_0_ENABLED 1U
#define usic_1_ch_0_NUM 0U
#define usic_1_ch_0_HW XMC_I2C1_CH0
#define usic_1_ch_0_DX0_INPUT USIC1_CH0_DX0CR_DSEL_VALUE
#define usic_1_ch_0_DX1_INPUT USIC1_CH0_DX1CR_DSEL_VALUE
#define usic_1_ch_0_SLAVE_ADDRESS 0U
#define SPI0_ENABLED 1U
#define SPI0_NUM 1U
#define SPI0_HW XMC_SPI1_CH1
#define SPI0_SS_1_CHANNEL XMC_SPI_CH_SLAVE_SELECT_1
#define usic_2_ch_0_ENABLED 1U
#define usic_2_ch_0_NUM 0U
#define usic_2_ch_0_HW XMC_UART2_CH0
#define usic_2_ch_0_DX0_INPUT USIC2_CH0_DX0CR_DSEL_VALUE
#define usic_2_ch_0_RXFIFO_SIZE XMC_USIC_CH_FIFO_SIZE_32WORDS
#define usic_2_ch_0_RXFIFO_DPTR 0
#define usic_2_ch_0_RXFIFO_LIMIT 0
#define vadc_0_group_1_ENABLED 1U
#define vadc_0_group_1_HW VADC_G1
#define vadc_0_group_1_NUM 1U
#define vadc_0_group_1_SCAN_CHANNELS 3U
#define vadc_0_group_1_SR0_INTERRUPT_HANDLER VADC0_G1_0_IRQHandler
#define vadc_0_group_1_SR1_INTERRUPT_HANDLER VADC0_G1_1_IRQHandler
#define vadc_0_group_1_SR2_INTERRUPT_HANDLER VADC0_G1_2_IRQHandler
#define vadc_0_group_1_SR3_INTERRUPT_HANDLER VADC0_G1_3_IRQHandler
#define vadc_0_group_1_SR0_IRQN VADC0_G1_0_IRQn
#define vadc_0_group_1_SR1_IRQN VADC0_G1_1_IRQn
#define vadc_0_group_1_SR2_IRQN VADC0_G1_2_IRQn
#define vadc_0_group_1_SR3_IRQN VADC0_G1_3_IRQn
#define vadc_0_group_1_ch_0_ENABLED 1U
#define vadc_0_group_1_ch_1_ENABLED 1U

extern XMC_VADC_GROUP_CONFIG_t vadc_0_group1_init_config;
extern const XMC_VADC_GLOBAL_CONFIG_t vadc_0_config;
extern const XMC_VADC_BACKGROUND_CONFIG_t vadc_0_background_scan_config;
extern const XMC_CCU4_SLICE_COMPARE_CONFIG_t ccu4_0_ch_0_compare_config;
extern const XMC_CCU4_SLICE_EVENT_CONFIG_t ccu4_0_ch_0_event0_config;
extern const XMC_CCU4_SLICE_EVENT_CONFIG_t ccu4_0_ch_0_event1_config;
extern const XMC_CCU4_SLICE_EVENT_CONFIG_t ccu4_0_ch_0_event2_config;
extern const XMC_CCU4_SLICE_COMPARE_CONFIG_t ccu4_0_ch_1_compare_config;
extern const XMC_CCU4_SLICE_EVENT_CONFIG_t ccu4_0_ch_1_event0_config;
extern const XMC_CCU4_SLICE_EVENT_CONFIG_t ccu4_0_ch_1_event1_config;
extern const XMC_CCU4_SLICE_EVENT_CONFIG_t ccu4_0_ch_1_event2_config;
extern const XMC_CCU4_SLICE_COMPARE_CONFIG_t ccu4_2_ch_2_compare_config;
extern const XMC_CCU4_SLICE_EVENT_CONFIG_t ccu4_2_ch_2_event0_config;
extern const XMC_CCU4_SLICE_EVENT_CONFIG_t ccu4_2_ch_2_event1_config;
extern const XMC_CCU4_SLICE_EVENT_CONFIG_t ccu4_2_ch_2_event2_config;
extern const XMC_CCU4_SLICE_COMPARE_CONFIG_t ccu4_2_ch_3_compare_config;
extern const XMC_CCU4_SLICE_EVENT_CONFIG_t ccu4_2_ch_3_event0_config;
extern const XMC_CCU4_SLICE_EVENT_CONFIG_t ccu4_2_ch_3_event1_config;
extern const XMC_CCU4_SLICE_EVENT_CONFIG_t ccu4_2_ch_3_event2_config;
extern const XMC_ERU_ETL_CONFIG_t eru_0_etl_0_config;
extern const XMC_ERU_ETL_CONFIG_t eru_0_etl_1_config;
extern const XMC_UART_CH_CONFIG_t CYBSP_DEBUG_UART_config;
extern const XMC_SPI_CH_CONFIG_t usic_0_ch_1_config;
extern const XMC_I2C_CH_CONFIG_t usic_1_ch_0_config;
extern const XMC_SPI_CH_CONFIG_t SPI0_config;
extern const XMC_UART_CH_CONFIG_t usic_2_ch_0_config;
extern const XMC_VADC_RESULT_CONFIG_t vadc_0_group_1_result_0_config;
extern const XMC_VADC_RESULT_CONFIG_t vadc_0_group_1_result_1_config;
extern const XMC_VADC_SCAN_CONFIG_t vadc_0_group_1_scan_config;
extern const XMC_VADC_GROUP_CLASS_t vadc_0_1_iclass_0;
extern const XMC_VADC_GROUP_CLASS_t vadc_0_1_iclass_1;
extern const XMC_VADC_CHANNEL_CONFIG_t vadc_0_group_1_ch_0_config;
extern const XMC_VADC_CHANNEL_CONFIG_t vadc_0_group_1_ch_1_config;

void init_cycfg_peripherals(void);

#if defined(__cplusplus)
}
#endif /* defined(__cplusplus) */

#endif /* CYCFG_PERIPHERALS_H */
