/*******************************************************************************
 * File Name: cycfg_pins.h
 *
 * Description:
 * Pin configuration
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

#if !defined(CYCFG_PINS_H)
#define CYCFG_PINS_H

#include "cycfg_notices.h"
#include "xmc_gpio.h"
#include "cycfg_routing.h"

#if defined(__cplusplus)
extern "C" {
#endif /* defined(__cplusplus) */

#define ioss_0_port_0_pin_0_ENABLED 1U
#define ioss_0_port_0_pin_0_PORT XMC_GPIO_PORT0
#define ioss_0_port_0_pin_0_PORT_NUM 0U
#define ioss_0_port_0_pin_0_PIN 0U
#ifndef ioss_0_port_0_pin_0_INPUT
    #define ioss_0_port_0_pin_0_INPUT 0U
#endif
#define ioss_0_port_0_pin_0_MODE (XMC_GPIO_MODE_INPUT_TRISTATE | ioss_0_port_0_pin_0_INPUT)
#ifndef ioss_0_port_0_pin_0_HWO
    #define ioss_0_port_0_pin_0_HWO XMC_GPIO_HWCTRL_DISABLED
#endif
#define ioss_0_port_0_pin_2_ENABLED 1U
#define ioss_0_port_0_pin_2_PORT XMC_GPIO_PORT0
#define ioss_0_port_0_pin_2_PORT_NUM 0U
#define ioss_0_port_0_pin_2_PIN 2U
#ifndef ioss_0_port_0_pin_2_ALT
    #define ioss_0_port_0_pin_2_ALT 0U
#endif
#define ioss_0_port_0_pin_2_MODE (XMC_GPIO_MODE_OUTPUT_PUSH_PULL | ioss_0_port_0_pin_2_ALT)
#ifndef ioss_0_port_0_pin_2_HWO
    #define ioss_0_port_0_pin_2_HWO XMC_GPIO_HWCTRL_DISABLED
#endif
#define ioss_0_port_0_pin_5_ENABLED 1U
#define ioss_0_port_0_pin_5_PORT XMC_GPIO_PORT0
#define ioss_0_port_0_pin_5_PORT_NUM 0U
#define ioss_0_port_0_pin_5_PIN 5U
#ifndef ioss_0_port_0_pin_5_ALT
    #define ioss_0_port_0_pin_5_ALT 0U
#endif
#define ioss_0_port_0_pin_5_MODE (XMC_GPIO_MODE_OUTPUT_OPEN_DRAIN | ioss_0_port_0_pin_5_ALT)
#ifndef ioss_0_port_0_pin_5_HWO
    #define ioss_0_port_0_pin_5_HWO XMC_GPIO_HWCTRL_DISABLED
#endif
#define ioss_0_port_0_pin_6_ENABLED 1U
#define ioss_0_port_0_pin_6_PORT XMC_GPIO_PORT0
#define ioss_0_port_0_pin_6_PORT_NUM 0U
#define ioss_0_port_0_pin_6_PIN 6U
#ifndef ioss_0_port_0_pin_6_ALT
    #define ioss_0_port_0_pin_6_ALT 0U
#endif
#define ioss_0_port_0_pin_6_MODE (XMC_GPIO_MODE_OUTPUT_PUSH_PULL | ioss_0_port_0_pin_6_ALT)
#ifndef ioss_0_port_0_pin_6_HWO
    #define ioss_0_port_0_pin_6_HWO XMC_GPIO_HWCTRL_DISABLED
#endif
#define ioss_0_port_0_pin_10_ENABLED 1U
#define ioss_0_port_0_pin_10_PORT XMC_GPIO_PORT0
#define ioss_0_port_0_pin_10_PORT_NUM 0U
#define ioss_0_port_0_pin_10_PIN 10U
#ifndef ioss_0_port_0_pin_10_INPUT
    #define ioss_0_port_0_pin_10_INPUT 0U
#endif
#define ioss_0_port_0_pin_10_MODE (XMC_GPIO_MODE_INPUT_TRISTATE | ioss_0_port_0_pin_10_INPUT)
#ifndef ioss_0_port_0_pin_10_HWO
    #define ioss_0_port_0_pin_10_HWO XMC_GPIO_HWCTRL_DISABLED
#endif
#define ioss_0_port_0_pin_11_ENABLED 1U
#define ioss_0_port_0_pin_11_PORT XMC_GPIO_PORT0
#define ioss_0_port_0_pin_11_PORT_NUM 0U
#define ioss_0_port_0_pin_11_PIN 11U
#ifndef ioss_0_port_0_pin_11_ALT
    #define ioss_0_port_0_pin_11_ALT 0U
#endif
#define ioss_0_port_0_pin_11_MODE (XMC_GPIO_MODE_OUTPUT_OPEN_DRAIN | ioss_0_port_0_pin_11_ALT)
#ifndef ioss_0_port_0_pin_11_HWO
    #define ioss_0_port_0_pin_11_HWO XMC_GPIO_HWCTRL_DISABLED
#endif
#define ioss_0_port_0_pin_12_ENABLED 1U
#define ioss_0_port_0_pin_12_PORT XMC_GPIO_PORT0
#define ioss_0_port_0_pin_12_PORT_NUM 0U
#define ioss_0_port_0_pin_12_PIN 12U
#ifndef ioss_0_port_0_pin_12_ALT
    #define ioss_0_port_0_pin_12_ALT 0U
#endif
#define ioss_0_port_0_pin_12_MODE (XMC_GPIO_MODE_OUTPUT_PUSH_PULL | ioss_0_port_0_pin_12_ALT)
#ifndef ioss_0_port_0_pin_12_HWO
    #define ioss_0_port_0_pin_12_HWO XMC_GPIO_HWCTRL_DISABLED
#endif
#define DC_ENABLED 1U
#define DC_PORT XMC_GPIO_PORT0
#define DC_PORT_NUM 0U
#define DC_PIN 14U
#ifndef ioss_0_port_0_pin_14_ALT
    #define ioss_0_port_0_pin_14_ALT 0U
#endif
#define DC_MODE (XMC_GPIO_MODE_OUTPUT_PUSH_PULL | ioss_0_port_0_pin_14_ALT)
#ifndef ioss_0_port_0_pin_14_HWO
    #define ioss_0_port_0_pin_14_HWO XMC_GPIO_HWCTRL_DISABLED
#endif
#define DC_HWO ioss_0_port_0_pin_14_HWO
#define reset_ENABLED 1U
#define reset_PORT XMC_GPIO_PORT0
#define reset_PORT_NUM 0U
#define reset_PIN 15U
#ifndef ioss_0_port_0_pin_15_ALT
    #define ioss_0_port_0_pin_15_ALT 0U
#endif
#define reset_MODE (XMC_GPIO_MODE_OUTPUT_PUSH_PULL | ioss_0_port_0_pin_15_ALT)
#ifndef ioss_0_port_0_pin_15_HWO
    #define ioss_0_port_0_pin_15_HWO XMC_GPIO_HWCTRL_DISABLED
#endif
#define reset_HWO ioss_0_port_0_pin_15_HWO
#define CYBSP_DEBUG_UART_RX_ENABLED 1U
#define CYBSP_DEBUG_UART_RX_PORT XMC_GPIO_PORT1
#define CYBSP_DEBUG_UART_RX_PORT_NUM 1U
#define CYBSP_DEBUG_UART_RX_PIN 4U
#ifndef ioss_0_port_1_pin_4_ALT
    #define ioss_0_port_1_pin_4_ALT 0U
#endif
#define CYBSP_DEBUG_UART_RX_MODE (XMC_GPIO_MODE_OUTPUT_PUSH_PULL | ioss_0_port_1_pin_4_ALT)
#ifndef ioss_0_port_1_pin_4_HWO
    #define ioss_0_port_1_pin_4_HWO XMC_GPIO_HWCTRL_DISABLED
#endif
#define CYBSP_DEBUG_UART_RX_HWO ioss_0_port_1_pin_4_HWO
#define CYBSP_DEBUG_UART_TX_ENABLED 1U
#define CYBSP_DEBUG_UART_TX_PORT XMC_GPIO_PORT1
#define CYBSP_DEBUG_UART_TX_PORT_NUM 1U
#define CYBSP_DEBUG_UART_TX_PIN 5U
#ifndef ioss_0_port_1_pin_5_ALT
    #define ioss_0_port_1_pin_5_ALT 0U
#endif
#define CYBSP_DEBUG_UART_TX_MODE (XMC_GPIO_MODE_OUTPUT_PUSH_PULL | ioss_0_port_1_pin_5_ALT)
#ifndef ioss_0_port_1_pin_5_HWO
    #define ioss_0_port_1_pin_5_HWO XMC_GPIO_HWCTRL_DISABLED
#endif
#define CYBSP_DEBUG_UART_TX_HWO ioss_0_port_1_pin_5_HWO
#define CYBSP_MMC_DAT1_PORT XMC_GPIO_PORT1
#define CYBSP_MMC_DAT1_PORT_NUM 1U
#define CYBSP_MMC_DAT1_PIN 6U
#define CYBSP_MMC_DAT2_PORT XMC_GPIO_PORT1
#define CYBSP_MMC_DAT2_PORT_NUM 1U
#define CYBSP_MMC_DAT2_PIN 7U
#define ioss_0_port_1_pin_8_ENABLED 1U
#define ioss_0_port_1_pin_8_PORT XMC_GPIO_PORT1
#define ioss_0_port_1_pin_8_PORT_NUM 1U
#define ioss_0_port_1_pin_8_PIN 8U
#ifndef ioss_0_port_1_pin_8_ALT
    #define ioss_0_port_1_pin_8_ALT 0U
#endif
#define ioss_0_port_1_pin_8_MODE (XMC_GPIO_MODE_OUTPUT_PUSH_PULL | ioss_0_port_1_pin_8_ALT)
#ifndef ioss_0_port_1_pin_8_HWO
    #define ioss_0_port_1_pin_8_HWO XMC_GPIO_HWCTRL_DISABLED
#endif
#define ioss_0_port_1_pin_9_ENABLED 1U
#define ioss_0_port_1_pin_9_PORT XMC_GPIO_PORT1
#define ioss_0_port_1_pin_9_PORT_NUM 1U
#define ioss_0_port_1_pin_9_PIN 9U
#ifndef ioss_0_port_1_pin_9_ALT
    #define ioss_0_port_1_pin_9_ALT 0U
#endif
#define ioss_0_port_1_pin_9_MODE (XMC_GPIO_MODE_OUTPUT_PUSH_PULL | ioss_0_port_1_pin_9_ALT)
#ifndef ioss_0_port_1_pin_9_HWO
    #define ioss_0_port_1_pin_9_HWO XMC_GPIO_HWCTRL_DISABLED
#endif
#define CYBSP_CAN_TX_PORT XMC_GPIO_PORT1
#define CYBSP_CAN_TX_PORT_NUM 1U
#define CYBSP_CAN_TX_PIN 12U
#define CYBSP_CAN_RX_PORT XMC_GPIO_PORT1
#define CYBSP_CAN_RX_PORT_NUM 1U
#define CYBSP_CAN_RX_PIN 13U
#define CYBSP_ETH_MDIO_PORT XMC_GPIO_PORT2
#define CYBSP_ETH_MDIO_PORT_NUM 2U
#define CYBSP_ETH_MDIO_PIN 0U
#define CYBSP_SWO_PORT XMC_GPIO_PORT2
#define CYBSP_SWO_PORT_NUM 2U
#define CYBSP_SWO_PIN 1U
#define CYBSP_ETH_RXD0_PORT XMC_GPIO_PORT2
#define CYBSP_ETH_RXD0_PORT_NUM 2U
#define CYBSP_ETH_RXD0_PIN 2U
#define CYBSP_ETH_RXD1_PORT XMC_GPIO_PORT2
#define CYBSP_ETH_RXD1_PORT_NUM 2U
#define CYBSP_ETH_RXD1_PIN 3U
#define CYBSP_ETH_RXER_PORT XMC_GPIO_PORT2
#define CYBSP_ETH_RXER_PORT_NUM 2U
#define CYBSP_ETH_RXER_PIN 4U
#define CYBSP_ETH_TXEN_PORT XMC_GPIO_PORT2
#define CYBSP_ETH_TXEN_PORT_NUM 2U
#define CYBSP_ETH_TXEN_PIN 5U
#define CYBSP_ETH_MDC_PORT XMC_GPIO_PORT2
#define CYBSP_ETH_MDC_PORT_NUM 2U
#define CYBSP_ETH_MDC_PIN 7U
#define CYBSP_ETH_TXD0_PORT XMC_GPIO_PORT2
#define CYBSP_ETH_TXD0_PORT_NUM 2U
#define CYBSP_ETH_TXD0_PIN 8U
#define CYBSP_ETH_TXD1_PORT XMC_GPIO_PORT2
#define CYBSP_ETH_TXD1_PORT_NUM 2U
#define CYBSP_ETH_TXD1_PIN 9U
#define ioss_0_port_3_pin_4_ENABLED 1U
#define ioss_0_port_3_pin_4_PORT XMC_GPIO_PORT3
#define ioss_0_port_3_pin_4_PORT_NUM 3U
#define ioss_0_port_3_pin_4_PIN 4U
#ifndef ioss_0_port_3_pin_4_ALT
    #define ioss_0_port_3_pin_4_ALT 0U
#endif
#define ioss_0_port_3_pin_4_MODE (XMC_GPIO_MODE_OUTPUT_PUSH_PULL | ioss_0_port_3_pin_4_ALT)
#ifndef ioss_0_port_3_pin_4_HWO
    #define ioss_0_port_3_pin_4_HWO XMC_GPIO_HWCTRL_DISABLED
#endif
#define CYBSP_MMC_CMD_ENABLED 1U
#define CYBSP_MMC_CMD_PORT XMC_GPIO_PORT3
#define CYBSP_MMC_CMD_PORT_NUM 3U
#define CYBSP_MMC_CMD_PIN 5U
#ifndef ioss_0_port_3_pin_5_ALT
    #define ioss_0_port_3_pin_5_ALT 0U
#endif
#define CYBSP_MMC_CMD_MODE (XMC_GPIO_MODE_OUTPUT_PUSH_PULL | ioss_0_port_3_pin_5_ALT)
#ifndef ioss_0_port_3_pin_5_HWO
    #define ioss_0_port_3_pin_5_HWO XMC_GPIO_HWCTRL_DISABLED
#endif
#define CYBSP_MMC_CMD_HWO ioss_0_port_3_pin_5_HWO
#define LCDSCLK2_PORT XMC_GPIO_PORT3
#define LCDSCLK2_PORT_NUM 3U
#define LCDSCLK2_PIN 6U
#define ioss_0_port_3_pin_11_ENABLED 1U
#define ioss_0_port_3_pin_11_PORT XMC_GPIO_PORT3
#define ioss_0_port_3_pin_11_PORT_NUM 3U
#define ioss_0_port_3_pin_11_PIN 11U
#ifndef ioss_0_port_3_pin_11_ALT
    #define ioss_0_port_3_pin_11_ALT 0U
#endif
#define ioss_0_port_3_pin_11_MODE (XMC_GPIO_MODE_OUTPUT_PUSH_PULL | ioss_0_port_3_pin_11_ALT)
#ifndef ioss_0_port_3_pin_11_HWO
    #define ioss_0_port_3_pin_11_HWO XMC_GPIO_HWCTRL_DISABLED
#endif
#define ioss_0_port_3_pin_12_ENABLED 1U
#define ioss_0_port_3_pin_12_PORT XMC_GPIO_PORT3
#define ioss_0_port_3_pin_12_PORT_NUM 3U
#define ioss_0_port_3_pin_12_PIN 12U
#ifndef ioss_0_port_3_pin_12_ALT
    #define ioss_0_port_3_pin_12_ALT 0U
#endif
#define ioss_0_port_3_pin_12_MODE (XMC_GPIO_MODE_OUTPUT_PUSH_PULL | ioss_0_port_3_pin_12_ALT)
#ifndef ioss_0_port_3_pin_12_HWO
    #define ioss_0_port_3_pin_12_HWO XMC_GPIO_HWCTRL_DISABLED
#endif
#define ioss_0_port_3_pin_13_ENABLED 1U
#define ioss_0_port_3_pin_13_PORT XMC_GPIO_PORT3
#define ioss_0_port_3_pin_13_PORT_NUM 3U
#define ioss_0_port_3_pin_13_PIN 13U
#ifndef ioss_0_port_3_pin_13_ALT
    #define ioss_0_port_3_pin_13_ALT 0U
#endif
#define ioss_0_port_3_pin_13_MODE (XMC_GPIO_MODE_OUTPUT_PUSH_PULL | ioss_0_port_3_pin_13_ALT)
#ifndef ioss_0_port_3_pin_13_HWO
    #define ioss_0_port_3_pin_13_HWO XMC_GPIO_HWCTRL_DISABLED
#endif
#define ioss_0_port_3_pin_14_ENABLED 1U
#define ioss_0_port_3_pin_14_PORT XMC_GPIO_PORT3
#define ioss_0_port_3_pin_14_PORT_NUM 3U
#define ioss_0_port_3_pin_14_PIN 14U
#ifndef ioss_0_port_3_pin_14_INPUT
    #define ioss_0_port_3_pin_14_INPUT 0U
#endif
#define ioss_0_port_3_pin_14_MODE (XMC_GPIO_MODE_INPUT_PULL_UP | ioss_0_port_3_pin_14_INPUT)
#ifndef ioss_0_port_3_pin_14_HWO
    #define ioss_0_port_3_pin_14_HWO XMC_GPIO_HWCTRL_DISABLED
#endif
#define ioss_0_port_3_pin_15_ENABLED 1U
#define ioss_0_port_3_pin_15_PORT XMC_GPIO_PORT3
#define ioss_0_port_3_pin_15_PORT_NUM 3U
#define ioss_0_port_3_pin_15_PIN 15U
#ifndef ioss_0_port_3_pin_15_ALT
    #define ioss_0_port_3_pin_15_ALT 0U
#endif
#define ioss_0_port_3_pin_15_MODE (XMC_GPIO_MODE_OUTPUT_PUSH_PULL | ioss_0_port_3_pin_15_ALT)
#ifndef ioss_0_port_3_pin_15_HWO
    #define ioss_0_port_3_pin_15_HWO XMC_GPIO_HWCTRL_DISABLED
#endif
#define CYBSP_MMC_DAT3_PORT XMC_GPIO_PORT4
#define CYBSP_MMC_DAT3_PORT_NUM 4U
#define CYBSP_MMC_DAT3_PIN 0U
#define CYBSP_MMC_DAT0_PORT XMC_GPIO_PORT4
#define CYBSP_MMC_DAT0_PORT_NUM 4U
#define CYBSP_MMC_DAT0_PIN 1U
#define CYBSP_QSPI_SCK_PORT XMC_GPIO_PORT4
#define CYBSP_QSPI_SCK_PORT_NUM 4U
#define CYBSP_QSPI_SCK_PIN 2U
#define CYBSP_SS_PORT XMC_GPIO_PORT4
#define CYBSP_SS_PORT_NUM 4U
#define CYBSP_SS_PIN 3U
#define CYBSP_QSPI_D3_PORT XMC_GPIO_PORT4
#define CYBSP_QSPI_D3_PORT_NUM 4U
#define CYBSP_QSPI_D3_PIN 4U
#define CYBSP_QSPI_D2_PORT XMC_GPIO_PORT4
#define CYBSP_QSPI_D2_PORT_NUM 4U
#define CYBSP_QSPI_D2_PIN 5U
#define CYBSP_QSPI_D1_PORT XMC_GPIO_PORT4
#define CYBSP_QSPI_D1_PORT_NUM 4U
#define CYBSP_QSPI_D1_PIN 6U
#define CYBSP_QSPI_D0_PORT XMC_GPIO_PORT4
#define CYBSP_QSPI_D0_PORT_NUM 4U
#define CYBSP_QSPI_D0_PIN 7U
#define ioss_0_port_5_pin_0_ENABLED 1U
#define ioss_0_port_5_pin_0_PORT XMC_GPIO_PORT5
#define ioss_0_port_5_pin_0_PORT_NUM 5U
#define ioss_0_port_5_pin_0_PIN 0U
#ifndef ioss_0_port_5_pin_0_ALT
    #define ioss_0_port_5_pin_0_ALT 0U
#endif
#define ioss_0_port_5_pin_0_MODE (XMC_GPIO_MODE_OUTPUT_PUSH_PULL | ioss_0_port_5_pin_0_ALT)
#ifndef ioss_0_port_5_pin_0_HWO
    #define ioss_0_port_5_pin_0_HWO XMC_GPIO_HWCTRL_DISABLED
#endif
#define ioss_0_port_5_pin_1_ENABLED 1U
#define ioss_0_port_5_pin_1_PORT XMC_GPIO_PORT5
#define ioss_0_port_5_pin_1_PORT_NUM 5U
#define ioss_0_port_5_pin_1_PIN 1U
#ifndef ioss_0_port_5_pin_1_INPUT
    #define ioss_0_port_5_pin_1_INPUT 0U
#endif
#define ioss_0_port_5_pin_1_MODE (XMC_GPIO_MODE_INPUT_TRISTATE | ioss_0_port_5_pin_1_INPUT)
#ifndef ioss_0_port_5_pin_1_HWO
    #define ioss_0_port_5_pin_1_HWO XMC_GPIO_HWCTRL_DISABLED
#endif
#define CYBSP_USER_LED2_ENABLED 1U
#define CYBSP_USER_LED2_PORT XMC_GPIO_PORT5
#define CYBSP_USER_LED2_PORT_NUM 5U
#define CYBSP_USER_LED2_PIN 8U
#ifndef ioss_0_port_5_pin_8_ALT
    #define ioss_0_port_5_pin_8_ALT 0U
#endif
#define CYBSP_USER_LED2_MODE (XMC_GPIO_MODE_OUTPUT_PUSH_PULL | ioss_0_port_5_pin_8_ALT)
#ifndef ioss_0_port_5_pin_8_HWO
    #define ioss_0_port_5_pin_8_HWO XMC_GPIO_HWCTRL_DISABLED
#endif
#define CYBSP_USER_LED2_HWO ioss_0_port_5_pin_8_HWO
#define CYBSP_USER_LED_ENABLED 1U
#define CYBSP_USER_LED1_ENABLED CYBSP_USER_LED_ENABLED
#define CYBSP_USER_LED_PORT XMC_GPIO_PORT5
#define CYBSP_USER_LED1_PORT CYBSP_USER_LED_PORT
#define CYBSP_USER_LED_PORT_NUM 5U
#define CYBSP_USER_LED1_PORT_NUM CYBSP_USER_LED_PORT_NUM
#define CYBSP_USER_LED_PIN 9U
#define CYBSP_USER_LED1_PIN CYBSP_USER_LED_PIN
#ifndef ioss_0_port_5_pin_9_ALT
    #define ioss_0_port_5_pin_9_ALT 0U
#endif
#define CYBSP_USER_LED_MODE (XMC_GPIO_MODE_OUTPUT_PUSH_PULL | ioss_0_port_5_pin_9_ALT)
#define CYBSP_USER_LED1_MODE CYBSP_USER_LED_MODE
#ifndef ioss_0_port_5_pin_9_HWO
    #define ioss_0_port_5_pin_9_HWO XMC_GPIO_HWCTRL_DISABLED
#endif
#define CYBSP_USER_LED_HWO ioss_0_port_5_pin_9_HWO
#define CYBSP_USER_LED1_HWO CYBSP_USER_LED_HWO
#define ioss_0_port_6_pin_1_ENABLED 1U
#define ioss_0_port_6_pin_1_PORT XMC_GPIO_PORT6
#define ioss_0_port_6_pin_1_PORT_NUM 6U
#define ioss_0_port_6_pin_1_PIN 1U
#ifndef ioss_0_port_6_pin_1_ALT
    #define ioss_0_port_6_pin_1_ALT 0U
#endif
#define ioss_0_port_6_pin_1_MODE (XMC_GPIO_MODE_OUTPUT_PUSH_PULL | ioss_0_port_6_pin_1_ALT)
#ifndef ioss_0_port_6_pin_1_HWO
    #define ioss_0_port_6_pin_1_HWO XMC_GPIO_HWCTRL_DISABLED
#endif
#define ioss_0_port_6_pin_2_ENABLED 1U
#define ioss_0_port_6_pin_2_PORT XMC_GPIO_PORT6
#define ioss_0_port_6_pin_2_PORT_NUM 6U
#define ioss_0_port_6_pin_2_PIN 2U
#ifndef ioss_0_port_6_pin_2_ALT
    #define ioss_0_port_6_pin_2_ALT 0U
#endif
#define ioss_0_port_6_pin_2_MODE (XMC_GPIO_MODE_OUTPUT_PUSH_PULL | ioss_0_port_6_pin_2_ALT)
#ifndef ioss_0_port_6_pin_2_HWO
    #define ioss_0_port_6_pin_2_HWO XMC_GPIO_HWCTRL_DISABLED
#endif
#define ioss_0_port_6_pin_3_ENABLED 1U
#define ioss_0_port_6_pin_3_PORT XMC_GPIO_PORT6
#define ioss_0_port_6_pin_3_PORT_NUM 6U
#define ioss_0_port_6_pin_3_PIN 3U
#ifndef ioss_0_port_6_pin_3_ALT
    #define ioss_0_port_6_pin_3_ALT 0U
#endif
#define ioss_0_port_6_pin_3_MODE (XMC_GPIO_MODE_OUTPUT_PUSH_PULL | ioss_0_port_6_pin_3_ALT)
#ifndef ioss_0_port_6_pin_3_HWO
    #define ioss_0_port_6_pin_3_HWO XMC_GPIO_HWCTRL_DISABLED
#endif
#define ioss_0_port_6_pin_4_ENABLED 1U
#define ioss_0_port_6_pin_4_PORT XMC_GPIO_PORT6
#define ioss_0_port_6_pin_4_PORT_NUM 6U
#define ioss_0_port_6_pin_4_PIN 4U
#ifndef ioss_0_port_6_pin_4_ALT
    #define ioss_0_port_6_pin_4_ALT 0U
#endif
#define ioss_0_port_6_pin_4_MODE (XMC_GPIO_MODE_OUTPUT_PUSH_PULL | ioss_0_port_6_pin_4_ALT)
#ifndef ioss_0_port_6_pin_4_HWO
    #define ioss_0_port_6_pin_4_HWO XMC_GPIO_HWCTRL_DISABLED
#endif
#define ioss_0_port_6_pin_5_ENABLED 1U
#define ioss_0_port_6_pin_5_PORT XMC_GPIO_PORT6
#define ioss_0_port_6_pin_5_PORT_NUM 6U
#define ioss_0_port_6_pin_5_PIN 5U
#ifndef ioss_0_port_6_pin_5_ALT
    #define ioss_0_port_6_pin_5_ALT 0U
#endif
#define ioss_0_port_6_pin_5_MODE (XMC_GPIO_MODE_OUTPUT_PUSH_PULL | ioss_0_port_6_pin_5_ALT)
#ifndef ioss_0_port_6_pin_5_HWO
    #define ioss_0_port_6_pin_5_HWO XMC_GPIO_HWCTRL_DISABLED
#endif
#define ioss_0_port_6_pin_6_ENABLED 1U
#define ioss_0_port_6_pin_6_PORT XMC_GPIO_PORT6
#define ioss_0_port_6_pin_6_PORT_NUM 6U
#define ioss_0_port_6_pin_6_PIN 6U
#ifndef ioss_0_port_6_pin_6_ALT
    #define ioss_0_port_6_pin_6_ALT 0U
#endif
#define ioss_0_port_6_pin_6_MODE (XMC_GPIO_MODE_OUTPUT_PUSH_PULL | ioss_0_port_6_pin_6_ALT)
#ifndef ioss_0_port_6_pin_6_HWO
    #define ioss_0_port_6_pin_6_HWO XMC_GPIO_HWCTRL_DISABLED
#endif
#define ioss_0_port_14_pin_8_ENABLED 1U
#define ioss_0_port_14_pin_8_PORT XMC_GPIO_PORT14
#define ioss_0_port_14_pin_8_PORT_NUM 14U
#define ioss_0_port_14_pin_8_PIN 8U
#ifndef ioss_0_port_14_pin_8_ALT
    #define ioss_0_port_14_pin_8_ALT 0U
#endif
#define ioss_0_port_14_pin_8_MODE (XMC_GPIO_MODE_OUTPUT_PUSH_PULL | ioss_0_port_14_pin_8_ALT)
#ifndef ioss_0_port_14_pin_8_HWO
    #define ioss_0_port_14_pin_8_HWO XMC_GPIO_HWCTRL_DISABLED
#endif
#define ioss_0_port_14_pin_9_ENABLED 1U
#define ioss_0_port_14_pin_9_PORT XMC_GPIO_PORT14
#define ioss_0_port_14_pin_9_PORT_NUM 14U
#define ioss_0_port_14_pin_9_PIN 9U
#ifndef ioss_0_port_14_pin_9_ALT
    #define ioss_0_port_14_pin_9_ALT 0U
#endif
#define ioss_0_port_14_pin_9_MODE (XMC_GPIO_MODE_OUTPUT_PUSH_PULL | ioss_0_port_14_pin_9_ALT)
#ifndef ioss_0_port_14_pin_9_HWO
    #define ioss_0_port_14_pin_9_HWO XMC_GPIO_HWCTRL_DISABLED
#endif
#define CYBSP_ETH_CLK_PORT XMC_GPIO_PORT15
#define CYBSP_ETH_CLK_PORT_NUM 15U
#define CYBSP_ETH_CLK_PIN 8U
#define CYBSP_ETH_CRS_PORT XMC_GPIO_PORT15
#define CYBSP_ETH_CRS_PORT_NUM 15U
#define CYBSP_ETH_CRS_PIN 9U
#define CYBSP_USER_BTN2_ENABLED 1U
#define CYBSP_USER_BTN2_PORT XMC_GPIO_PORT15
#define CYBSP_USER_BTN2_PORT_NUM 15U
#define CYBSP_USER_BTN2_PIN 12U
#ifndef ioss_0_port_15_pin_12_INPUT
    #define ioss_0_port_15_pin_12_INPUT 0U
#endif
#define CYBSP_USER_BTN2_MODE (XMC_GPIO_MODE_INPUT_TRISTATE | ioss_0_port_15_pin_12_INPUT)
#ifndef ioss_0_port_15_pin_12_HWO
    #define ioss_0_port_15_pin_12_HWO XMC_GPIO_HWCTRL_DISABLED
#endif
#define CYBSP_USER_BTN2_HWO ioss_0_port_15_pin_12_HWO
#define CYBSP_USER_BTN_ENABLED 1U
#define CYBSP_USER_BTN1_ENABLED CYBSP_USER_BTN_ENABLED
#define CYBSP_USER_BTN_PORT XMC_GPIO_PORT15
#define CYBSP_USER_BTN1_PORT CYBSP_USER_BTN_PORT
#define CYBSP_USER_BTN_PORT_NUM 15U
#define CYBSP_USER_BTN1_PORT_NUM CYBSP_USER_BTN_PORT_NUM
#define CYBSP_USER_BTN_PIN 13U
#define CYBSP_USER_BTN1_PIN CYBSP_USER_BTN_PIN
#ifndef ioss_0_port_15_pin_13_INPUT
    #define ioss_0_port_15_pin_13_INPUT 0U
#endif
#define CYBSP_USER_BTN_MODE (XMC_GPIO_MODE_INPUT_TRISTATE | ioss_0_port_15_pin_13_INPUT)
#define CYBSP_USER_BTN1_MODE CYBSP_USER_BTN_MODE
#ifndef ioss_0_port_15_pin_13_HWO
    #define ioss_0_port_15_pin_13_HWO XMC_GPIO_HWCTRL_DISABLED
#endif
#define CYBSP_USER_BTN_HWO ioss_0_port_15_pin_13_HWO
#define CYBSP_USER_BTN1_HWO CYBSP_USER_BTN_HWO

extern const XMC_GPIO_CONFIG_t ioss_0_port_0_pin_0_config;
extern const XMC_GPIO_CONFIG_t ioss_0_port_0_pin_2_config;
extern const XMC_GPIO_CONFIG_t ioss_0_port_0_pin_5_config;
extern const XMC_GPIO_CONFIG_t ioss_0_port_0_pin_6_config;
extern const XMC_GPIO_CONFIG_t ioss_0_port_0_pin_10_config;
extern const XMC_GPIO_CONFIG_t ioss_0_port_0_pin_11_config;
extern const XMC_GPIO_CONFIG_t ioss_0_port_0_pin_12_config;
extern const XMC_GPIO_CONFIG_t DC_config;
extern const XMC_GPIO_CONFIG_t reset_config;
extern const XMC_GPIO_CONFIG_t CYBSP_DEBUG_UART_RX_config;
extern const XMC_GPIO_CONFIG_t CYBSP_DEBUG_UART_TX_config;
extern const XMC_GPIO_CONFIG_t ioss_0_port_1_pin_8_config;
extern const XMC_GPIO_CONFIG_t ioss_0_port_1_pin_9_config;
extern const XMC_GPIO_CONFIG_t ioss_0_port_3_pin_4_config;
extern const XMC_GPIO_CONFIG_t CYBSP_MMC_CMD_config;
extern const XMC_GPIO_CONFIG_t ioss_0_port_3_pin_11_config;
extern const XMC_GPIO_CONFIG_t ioss_0_port_3_pin_12_config;
extern const XMC_GPIO_CONFIG_t ioss_0_port_3_pin_13_config;
extern const XMC_GPIO_CONFIG_t ioss_0_port_3_pin_14_config;
extern const XMC_GPIO_CONFIG_t ioss_0_port_3_pin_15_config;
extern const XMC_GPIO_CONFIG_t CYBSP_USER_LED2_config;
extern const XMC_GPIO_CONFIG_t CYBSP_USER_LED_config;

#define CYBSP_USER_LED1_config CYBSP_USER_LED_config

extern const XMC_GPIO_CONFIG_t ioss_0_port_6_pin_1_config;
extern const XMC_GPIO_CONFIG_t ioss_0_port_6_pin_2_config;
extern const XMC_GPIO_CONFIG_t ioss_0_port_6_pin_3_config;
extern const XMC_GPIO_CONFIG_t ioss_0_port_6_pin_4_config;
extern const XMC_GPIO_CONFIG_t ioss_0_port_6_pin_5_config;
extern const XMC_GPIO_CONFIG_t ioss_0_port_6_pin_6_config;
extern const XMC_GPIO_CONFIG_t ioss_0_port_14_pin_8_config;
extern const XMC_GPIO_CONFIG_t ioss_0_port_14_pin_9_config;
extern const XMC_GPIO_CONFIG_t CYBSP_USER_BTN2_config;
extern const XMC_GPIO_CONFIG_t CYBSP_USER_BTN_config;

#define CYBSP_USER_BTN1_config CYBSP_USER_BTN_config

void init_cycfg_pins(void);

#if defined(__cplusplus)
}
#endif /* defined(__cplusplus) */

#endif /* CYCFG_PINS_H */
