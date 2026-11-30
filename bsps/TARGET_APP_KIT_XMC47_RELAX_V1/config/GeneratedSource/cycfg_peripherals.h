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
#include "cycfg_routing.h"
#include "xmc_uart.h"
#include "xmc_spi.h"

#if defined(__cplusplus)
extern "C" {
#endif /* defined(__cplusplus) */

#define ccu4_1_ENABLED 1U
#define ccu4_1_NUM 1U
#define ccu4_1_HW CCU41
#define ccu4_1_ch_1_ENABLED 1U
#define ccu4_1_ch_1_NUM 1U
#define ccu4_1_ch_1_HW CCU41_CC41
#define ccu4_1_ch_1_TICK_NS 444U
#define CYBSP_DEBUG_UART_ENABLED 1U
#define CYBSP_DEBUG_UART_NUM 0U
#define CYBSP_DEBUG_UART_HW XMC_UART0_CH0
#define CYBSP_DEBUG_UART_DX0_INPUT USIC0_CH0_DX0CR_DSEL_VALUE
#define CYBSP_DEBUG_UART_RECEIVE_EVENT_HANDLER USIC0_0_IRQHandler
#define CYBSP_DEBUG_UART_RECEIVE_EVENT_IRQN USIC0_0_IRQn
#define SPI0_ENABLED 1U
#define SPI0_NUM 1U
#define SPI0_HW XMC_SPI1_CH1
#define SPI0_SS_0_CHANNEL XMC_SPI_CH_SLAVE_SELECT_0
#define usic_2_ch_1_ENABLED 1U
#define usic_2_ch_1_NUM 1U
#define usic_2_ch_1_HW XMC_SPI2_CH1
#define usic_2_ch_1_SS_0_CHANNEL XMC_SPI_CH_SLAVE_SELECT_0

extern const XMC_CCU4_SLICE_COMPARE_CONFIG_t ccu4_1_ch_1_compare_config;
extern const XMC_CCU4_SLICE_EVENT_CONFIG_t ccu4_1_ch_1_event0_config;
extern const XMC_CCU4_SLICE_EVENT_CONFIG_t ccu4_1_ch_1_event1_config;
extern const XMC_CCU4_SLICE_EVENT_CONFIG_t ccu4_1_ch_1_event2_config;
extern const XMC_UART_CH_CONFIG_t CYBSP_DEBUG_UART_config;
extern const XMC_SPI_CH_CONFIG_t SPI0_config;
extern const XMC_SPI_CH_CONFIG_t usic_2_ch_1_config;

void init_cycfg_peripherals(void);

#if defined(__cplusplus)
}
#endif /* defined(__cplusplus) */

#endif /* CYCFG_PERIPHERALS_H */
