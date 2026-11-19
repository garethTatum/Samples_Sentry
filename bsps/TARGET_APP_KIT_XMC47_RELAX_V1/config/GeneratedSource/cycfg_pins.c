/*******************************************************************************
 * File Name: cycfg_pins.c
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

#include "cycfg_pins.h"

const XMC_GPIO_CONFIG_t ioss_0_port_0_pin_0_config =
{
    .mode = (XMC_GPIO_MODE_t)ioss_0_port_0_pin_0_MODE,
};
const XMC_GPIO_CONFIG_t ioss_0_port_0_pin_1_config =
{
    .mode = (XMC_GPIO_MODE_t)ioss_0_port_0_pin_1_MODE,
    .output_level = XMC_GPIO_OUTPUT_LEVEL_LOW,
    .output_strength = XMC_GPIO_OUTPUT_STRENGTH_STRONG_MEDIUM_EDGE,
};
const XMC_GPIO_CONFIG_t ioss_0_port_0_pin_9_config =
{
    .mode = (XMC_GPIO_MODE_t)ioss_0_port_0_pin_9_MODE,
    .output_level = XMC_GPIO_OUTPUT_LEVEL_HIGH,
};
const XMC_GPIO_CONFIG_t ioss_0_port_0_pin_10_config =
{
    .mode = (XMC_GPIO_MODE_t)ioss_0_port_0_pin_10_MODE,
    .output_level = XMC_GPIO_OUTPUT_LEVEL_LOW,
};
const XMC_GPIO_CONFIG_t DC_config =
{
    .mode = (XMC_GPIO_MODE_t)DC_MODE,
    .output_level = XMC_GPIO_OUTPUT_LEVEL_LOW,
};
const XMC_GPIO_CONFIG_t reset_config =
{
    .mode = (XMC_GPIO_MODE_t)reset_MODE,
    .output_level = XMC_GPIO_OUTPUT_LEVEL_HIGH,
};
const XMC_GPIO_CONFIG_t CYBSP_DEBUG_UART_RX_config =
{
    .mode = (XMC_GPIO_MODE_t)CYBSP_DEBUG_UART_RX_MODE,
    .output_level = XMC_GPIO_OUTPUT_LEVEL_LOW,
};
const XMC_GPIO_CONFIG_t CYBSP_DEBUG_UART_TX_config =
{
    .mode = (XMC_GPIO_MODE_t)CYBSP_DEBUG_UART_TX_MODE,
    .output_level = XMC_GPIO_OUTPUT_LEVEL_LOW,
};
const XMC_GPIO_CONFIG_t LCDCS_config =
{
    .mode = (XMC_GPIO_MODE_t)LCDCS_MODE,
    .output_level = XMC_GPIO_OUTPUT_LEVEL_LOW,
};
const XMC_GPIO_CONFIG_t ioss_0_port_3_pin_3_config =
{
    .mode = (XMC_GPIO_MODE_t)ioss_0_port_3_pin_3_MODE,
    .output_level = XMC_GPIO_OUTPUT_LEVEL_LOW,
};
const XMC_GPIO_CONFIG_t LCDDIN_config =
{
    .mode = (XMC_GPIO_MODE_t)LCDDIN_MODE,
    .output_level = XMC_GPIO_OUTPUT_LEVEL_LOW,
};
const XMC_GPIO_CONFIG_t LCDDOUT_config =
{
    .mode = (XMC_GPIO_MODE_t)LCDDOUT_MODE,
    .output_level = XMC_GPIO_OUTPUT_LEVEL_LOW,
    .output_strength = XMC_GPIO_OUTPUT_STRENGTH_STRONG_MEDIUM_EDGE,
};
const XMC_GPIO_CONFIG_t LCDSCLK_config =
{
    .mode = (XMC_GPIO_MODE_t)LCDSCLK_MODE,
    .output_level = XMC_GPIO_OUTPUT_LEVEL_LOW,
};
const XMC_GPIO_CONFIG_t CYBSP_USER_LED2_config =
{
    .mode = (XMC_GPIO_MODE_t)CYBSP_USER_LED2_MODE,
    .output_level = XMC_GPIO_OUTPUT_LEVEL_LOW,
};
const XMC_GPIO_CONFIG_t CYBSP_USER_LED_config =
{
    .mode = (XMC_GPIO_MODE_t)CYBSP_USER_LED_MODE,
    .output_level = XMC_GPIO_OUTPUT_LEVEL_LOW,
};
const XMC_GPIO_CONFIG_t CYBSP_USER_BTN2_config =
{
    .mode = (XMC_GPIO_MODE_t)CYBSP_USER_BTN2_MODE,
};
const XMC_GPIO_CONFIG_t CYBSP_USER_BTN_config =
{
    .mode = (XMC_GPIO_MODE_t)CYBSP_USER_BTN_MODE,
};

void init_cycfg_pins(void)
{
    XMC_GPIO_Init(ioss_0_port_0_pin_0_PORT, ioss_0_port_0_pin_0_PIN, &ioss_0_port_0_pin_0_config);
    XMC_GPIO_SetHardwareControl(ioss_0_port_0_pin_0_PORT, ioss_0_port_0_pin_0_PIN, ioss_0_port_0_pin_0_HWO);
    XMC_GPIO_Init(ioss_0_port_0_pin_1_PORT, ioss_0_port_0_pin_1_PIN, &ioss_0_port_0_pin_1_config);
    XMC_GPIO_SetHardwareControl(ioss_0_port_0_pin_1_PORT, ioss_0_port_0_pin_1_PIN, ioss_0_port_0_pin_1_HWO);
    XMC_GPIO_Init(ioss_0_port_0_pin_9_PORT, ioss_0_port_0_pin_9_PIN, &ioss_0_port_0_pin_9_config);
    XMC_GPIO_SetHardwareControl(ioss_0_port_0_pin_9_PORT, ioss_0_port_0_pin_9_PIN, ioss_0_port_0_pin_9_HWO);
    XMC_GPIO_Init(ioss_0_port_0_pin_10_PORT, ioss_0_port_0_pin_10_PIN, &ioss_0_port_0_pin_10_config);
    XMC_GPIO_SetHardwareControl(ioss_0_port_0_pin_10_PORT, ioss_0_port_0_pin_10_PIN, ioss_0_port_0_pin_10_HWO);
    XMC_GPIO_Init(DC_PORT, DC_PIN, &DC_config);
    XMC_GPIO_SetHardwareControl(DC_PORT, DC_PIN, DC_HWO);
    XMC_GPIO_Init(reset_PORT, reset_PIN, &reset_config);
    XMC_GPIO_SetHardwareControl(reset_PORT, reset_PIN, reset_HWO);
    XMC_GPIO_Init(CYBSP_DEBUG_UART_RX_PORT, CYBSP_DEBUG_UART_RX_PIN, &CYBSP_DEBUG_UART_RX_config);
    XMC_GPIO_SetHardwareControl(CYBSP_DEBUG_UART_RX_PORT, CYBSP_DEBUG_UART_RX_PIN, CYBSP_DEBUG_UART_RX_HWO);
    XMC_GPIO_Init(CYBSP_DEBUG_UART_TX_PORT, CYBSP_DEBUG_UART_TX_PIN, &CYBSP_DEBUG_UART_TX_config);
    XMC_GPIO_SetHardwareControl(CYBSP_DEBUG_UART_TX_PORT, CYBSP_DEBUG_UART_TX_PIN, CYBSP_DEBUG_UART_TX_HWO);
    XMC_GPIO_Init(LCDCS_PORT, LCDCS_PIN, &LCDCS_config);
    XMC_GPIO_SetHardwareControl(LCDCS_PORT, LCDCS_PIN, LCDCS_HWO);
    XMC_GPIO_Init(ioss_0_port_3_pin_3_PORT, ioss_0_port_3_pin_3_PIN, &ioss_0_port_3_pin_3_config);
    XMC_GPIO_SetHardwareControl(ioss_0_port_3_pin_3_PORT, ioss_0_port_3_pin_3_PIN, ioss_0_port_3_pin_3_HWO);
    XMC_GPIO_Init(LCDDIN_PORT, LCDDIN_PIN, &LCDDIN_config);
    XMC_GPIO_SetHardwareControl(LCDDIN_PORT, LCDDIN_PIN, LCDDIN_HWO);
    XMC_GPIO_Init(LCDDOUT_PORT, LCDDOUT_PIN, &LCDDOUT_config);
    XMC_GPIO_SetHardwareControl(LCDDOUT_PORT, LCDDOUT_PIN, LCDDOUT_HWO);
    XMC_GPIO_Init(LCDSCLK_PORT, LCDSCLK_PIN, &LCDSCLK_config);
    XMC_GPIO_SetHardwareControl(LCDSCLK_PORT, LCDSCLK_PIN, LCDSCLK_HWO);
    XMC_GPIO_Init(CYBSP_USER_LED2_PORT, CYBSP_USER_LED2_PIN, &CYBSP_USER_LED2_config);
    XMC_GPIO_SetHardwareControl(CYBSP_USER_LED2_PORT, CYBSP_USER_LED2_PIN, CYBSP_USER_LED2_HWO);
    XMC_GPIO_Init(CYBSP_USER_LED_PORT, CYBSP_USER_LED_PIN, &CYBSP_USER_LED_config);
    XMC_GPIO_SetHardwareControl(CYBSP_USER_LED_PORT, CYBSP_USER_LED_PIN, CYBSP_USER_LED_HWO);
    XMC_GPIO_Init(CYBSP_USER_BTN2_PORT, CYBSP_USER_BTN2_PIN, &CYBSP_USER_BTN2_config);
    XMC_GPIO_SetHardwareControl(CYBSP_USER_BTN2_PORT, CYBSP_USER_BTN2_PIN, CYBSP_USER_BTN2_HWO);
    XMC_GPIO_Init(CYBSP_USER_BTN_PORT, CYBSP_USER_BTN_PIN, &CYBSP_USER_BTN_config);
    XMC_GPIO_SetHardwareControl(CYBSP_USER_BTN_PORT, CYBSP_USER_BTN_PIN, CYBSP_USER_BTN_HWO);
}
