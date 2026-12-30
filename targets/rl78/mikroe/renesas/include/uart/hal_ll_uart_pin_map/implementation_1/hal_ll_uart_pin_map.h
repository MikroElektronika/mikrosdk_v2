/****************************************************************************
**
** Copyright (C) ${COPYRIGHT_YEAR} MikroElektronika d.o.o.
** Contact: https://www.mikroe.com/contact
**
** This file is part of the mikroSDK package
**
** Commercial License Usage
**
** Licensees holding valid commercial NECTO compilers AI licenses may use this
** file in accordance with the commercial license agreement provided with the
** Software or, alternatively, in accordance with the terms contained in
** a written agreement between you and The MikroElektronika Company.
** For licensing terms and conditions see
** https://www.mikroe.com/legal/software-license-agreement.
** For further information use the contact form at
** https://www.mikroe.com/contact.
**
**
** GNU Lesser General Public License Usage
**
** Alternatively, this file may be used for
** non-commercial projects under the terms of the GNU Lesser
** General Public License version 3 as published by the Free Software
** Foundation: https://www.gnu.org/licenses/lgpl-3.0.html.
**
** The above copyright notice and this permission notice shall be
** included in all copies or substantial portions of the Software.
**
** THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
** EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES
** OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
** IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM,
** DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT
** OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE
** OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
**
****************************************************************************/
/*!
 * @file  hal_ll_uart_pin_map.h
 * @brief UART HAL LOW LEVEL PIN MAPS.
 */

#ifndef HAL_LL_UART_PIN_MAP_H_
#define HAL_LL_UART_PIN_MAP_H_

#ifdef __cplusplus
extern "C"{
#endif

#include "hal_ll_pin_names.h"

/*!< @brief Helper macro for getting adequate module index number */
#define hal_ll_uart_module_num(_module_num) ((_module_num) - 1)

/*!< @brief UART pin structure. */
typedef struct {
    uint8_t module_index;
    hal_ll_pin_name_t pin;
    hal_ll_base_addr_t base;
    uint8_t af; /*!< PIOR routing value, see hal_ll_pior_af_to_value(). */
} hal_ll_uart_pin_map_t;

/*!< UART TX Pins. */
static const hal_ll_uart_pin_map_t hal_ll_uart_tx_map[] = {
    #ifdef UART1_TX_P02_AF0
    {hal_ll_uart_module_num(UART_MODULE_1), GPIO_P02, HAL_LL_UART1_BASE_ADDR, 0},
    #endif
    #ifdef UART2_TX_P77_AF0
    {hal_ll_uart_module_num(UART_MODULE_2), GPIO_P77, HAL_LL_UART2_BASE_ADDR, 0},
    #endif
    #ifdef UART2_TX_P77_AF1
    {hal_ll_uart_module_num(UART_MODULE_2), GPIO_P77, HAL_LL_UART2_BASE_ADDR, 1},
    #endif
    #ifdef UART0_TX_P51_AF0
    {hal_ll_uart_module_num(UART_MODULE_0), GPIO_P51, HAL_LL_UART0_BASE_ADDR, 0},
    #endif
    #ifdef UART0_TX_P17_AF1
    {hal_ll_uart_module_num(UART_MODULE_0), GPIO_P17, HAL_LL_UART0_BASE_ADDR, 1},
    #endif
    #ifdef UART0_TX_P12_AF2
    {hal_ll_uart_module_num(UART_MODULE_0), GPIO_P12, HAL_LL_UART0_BASE_ADDR, 2},
    #endif
    #ifdef UART1_TX_P00_AF0
    {hal_ll_uart_module_num(UART_MODULE_1), GPIO_P00, HAL_LL_UART1_BASE_ADDR, 0},
    #endif
    #ifdef UART1_TX_P30_AF1
    {hal_ll_uart_module_num(UART_MODULE_1), GPIO_P30, HAL_LL_UART1_BASE_ADDR, 1},
    #endif
    #ifdef UART1_TX_P72_AF1
    {hal_ll_uart_module_num(UART_MODULE_1), GPIO_P72, HAL_LL_UART1_BASE_ADDR, 1},
    #endif
    #ifdef UART2_TX_P13_AF0
    {hal_ll_uart_module_num(UART_MODULE_2), GPIO_P13, HAL_LL_UART2_BASE_ADDR, 0},
    #endif
    #ifdef UART2_TX_P10_AF1
    {hal_ll_uart_module_num(UART_MODULE_2), GPIO_P10, HAL_LL_UART2_BASE_ADDR, 1},
    #endif
    #ifdef UART0_TX_P00_AF0
    {hal_ll_uart_module_num(UART_MODULE_0), GPIO_P00, HAL_LL_UART0_BASE_ADDR, 0},
    #endif
    #ifdef UART0_TX_P27_AF1
    {hal_ll_uart_module_num(UART_MODULE_0), GPIO_P27, HAL_LL_UART0_BASE_ADDR, 1},
    #endif
    #ifdef UART0_TX_P41_AF2
    {hal_ll_uart_module_num(UART_MODULE_0), GPIO_P41, HAL_LL_UART0_BASE_ADDR, 2},
    #endif
    #ifdef UART1_TX_P07_AF0
    {hal_ll_uart_module_num(UART_MODULE_1), GPIO_P07, HAL_LL_UART1_BASE_ADDR, 0},
    #endif
    #ifdef UART1_TX_P42_AF1
    {hal_ll_uart_module_num(UART_MODULE_1), GPIO_P42, HAL_LL_UART1_BASE_ADDR, 1},
    #endif
    #ifdef UART1_TX_P07_AF2
    {hal_ll_uart_module_num(UART_MODULE_1), GPIO_P07, HAL_LL_UART1_BASE_ADDR, 2},
    #endif
    #ifdef UART1_TX_P87_AF3
    {hal_ll_uart_module_num(UART_MODULE_1), GPIO_P87, HAL_LL_UART1_BASE_ADDR, 3},
    #endif
    #ifdef UART2_TX_P146_AF1
    {hal_ll_uart_module_num(UART_MODULE_2), GPIO_P146, HAL_LL_UART2_BASE_ADDR, 1},
    #endif
    #ifdef UART2_TX_P04_AF2
    {hal_ll_uart_module_num(UART_MODULE_2), GPIO_P04, HAL_LL_UART2_BASE_ADDR, 2},
    #endif
    #ifdef UART3_TX_P43_AF0
    {hal_ll_uart_module_num(UART_MODULE_3), GPIO_P43, HAL_LL_UART3_BASE_ADDR, 0},
    #endif
    #ifdef UART3_TX_P35_AF1
    {hal_ll_uart_module_num(UART_MODULE_3), GPIO_P35, HAL_LL_UART3_BASE_ADDR, 1},
    #endif
    #ifdef UART3_TX_P35_AF2
    {hal_ll_uart_module_num(UART_MODULE_3), GPIO_P35, HAL_LL_UART3_BASE_ADDR, 2},
    #endif
    #ifdef UART4_TX_P10_AF0
    {hal_ll_uart_module_num(UART_MODULE_4), GPIO_P10, HAL_LL_UART4_BASE_ADDR, 0},
    #endif
    #ifdef UART4_TX_P84_AF1
    {hal_ll_uart_module_num(UART_MODULE_4), GPIO_P84, HAL_LL_UART4_BASE_ADDR, 1},
    #endif
    #ifdef UART4_TX_P130_AF2
    {hal_ll_uart_module_num(UART_MODULE_4), GPIO_P130, HAL_LL_UART4_BASE_ADDR, 2},
    #endif
    #ifdef UART5_TX_P26_AF0
    {hal_ll_uart_module_num(UART_MODULE_5), GPIO_P26, HAL_LL_UART5_BASE_ADDR, 0},
    #endif
    #ifdef UART5_TX_P42_AF1
    {hal_ll_uart_module_num(UART_MODULE_5), GPIO_P42, HAL_LL_UART5_BASE_ADDR, 1},
    #endif
    #ifdef UART5_TX_P145_AF2
    {hal_ll_uart_module_num(UART_MODULE_5), GPIO_P145, HAL_LL_UART5_BASE_ADDR, 2},
    #endif
    #ifdef UART6_TX_P45_AF0
    {hal_ll_uart_module_num(UART_MODULE_6), GPIO_P45, HAL_LL_UART6_BASE_ADDR, 0},
    #endif
    #ifdef UART6_TX_P03_AF1
    {hal_ll_uart_module_num(UART_MODULE_6), GPIO_P03, HAL_LL_UART6_BASE_ADDR, 1},
    #endif
    #ifdef UART6_TX_P143_AF2
    {hal_ll_uart_module_num(UART_MODULE_6), GPIO_P143, HAL_LL_UART6_BASE_ADDR, 2},
    #endif
    #ifdef UART7_TX_P50_AF0
    {hal_ll_uart_module_num(UART_MODULE_7), GPIO_P50, HAL_LL_UART7_BASE_ADDR, 0},
    #endif
    #ifdef UART7_TX_P66_AF1
    {hal_ll_uart_module_num(UART_MODULE_7), GPIO_P66, HAL_LL_UART7_BASE_ADDR, 1},
    #endif
    #ifdef UART7_TX_P147_AF2
    {hal_ll_uart_module_num(UART_MODULE_7), GPIO_P147, HAL_LL_UART7_BASE_ADDR, 2},
    #endif
    #ifdef UART0_TX_P12_AF0
    {hal_ll_uart_module_num(UART_MODULE_0), GPIO_P12, HAL_LL_UART0_BASE_ADDR, 0},
    #endif
    #ifdef UART1_TX_P00_AF1
    {hal_ll_uart_module_num(UART_MODULE_1), GPIO_P00, HAL_LL_UART1_BASE_ADDR, 1},
    #endif
    #ifdef UART2_TX_P121_AF0
    {hal_ll_uart_module_num(UART_MODULE_2), GPIO_P121, HAL_LL_UART2_BASE_ADDR, 0},
    #endif
    #ifdef UART2_TX_P121_AF1
    {hal_ll_uart_module_num(UART_MODULE_2), GPIO_P121, HAL_LL_UART2_BASE_ADDR, 1},
    #endif
    #ifdef UART2_TX_P51_AF2
    {hal_ll_uart_module_num(UART_MODULE_2), GPIO_P51, HAL_LL_UART2_BASE_ADDR, 2},
    #endif
    #ifdef UART2_TX_P77_AF3
    {hal_ll_uart_module_num(UART_MODULE_2), GPIO_P77, HAL_LL_UART2_BASE_ADDR, 3},
    #endif
    #ifdef UART3_TX_P00_AF0
    {hal_ll_uart_module_num(UART_MODULE_3), GPIO_P00, HAL_LL_UART3_BASE_ADDR, 0},
    #endif
    #ifdef UART3_TX_P72_AF0
    {hal_ll_uart_module_num(UART_MODULE_3), GPIO_P72, HAL_LL_UART3_BASE_ADDR, 0},
    #endif
    #ifdef UART3_TX_P31_AF1
    {hal_ll_uart_module_num(UART_MODULE_3), GPIO_P31, HAL_LL_UART3_BASE_ADDR, 1},
    #endif
    #ifdef UART3_TX_P123_AF1
    {hal_ll_uart_module_num(UART_MODULE_3), GPIO_P123, HAL_LL_UART3_BASE_ADDR, 1},
    #endif
    #ifdef UART3_TX_P00_AF2
    {hal_ll_uart_module_num(UART_MODULE_3), GPIO_P00, HAL_LL_UART3_BASE_ADDR, 2},
    #endif
    #ifdef UART3_TX_P33_AF3
    {hal_ll_uart_module_num(UART_MODULE_3), GPIO_P33, HAL_LL_UART3_BASE_ADDR, 3},
    #endif

    {HAL_LL_MODULE_ERROR, HAL_LL_PIN_NC, HAL_LL_MODULE_ERROR, HAL_LL_PIN_NC}
};

/*!< UART RX Pins. */
static const hal_ll_uart_pin_map_t hal_ll_uart_rx_map[] = {
    #ifdef UART1_RX_P03_AF0
    {hal_ll_uart_module_num(UART_MODULE_1), GPIO_P03, HAL_LL_UART1_BASE_ADDR, 0},
    #endif
    #ifdef UART2_RX_P76_AF0
    {hal_ll_uart_module_num(UART_MODULE_2), GPIO_P76, HAL_LL_UART2_BASE_ADDR, 0},
    #endif
    #ifdef UART2_RX_P76_AF1
    {hal_ll_uart_module_num(UART_MODULE_2), GPIO_P76, HAL_LL_UART2_BASE_ADDR, 1},
    #endif
    #ifdef UART0_RX_P50_AF0
    {hal_ll_uart_module_num(UART_MODULE_0), GPIO_P50, HAL_LL_UART0_BASE_ADDR, 0},
    #endif
    #ifdef UART0_RX_P16_AF1
    {hal_ll_uart_module_num(UART_MODULE_0), GPIO_P16, HAL_LL_UART0_BASE_ADDR, 1},
    #endif
    #ifdef UART0_RX_P11_AF2
    {hal_ll_uart_module_num(UART_MODULE_0), GPIO_P11, HAL_LL_UART0_BASE_ADDR, 2},
    #endif
    #ifdef UART1_RX_P01_AF0
    {hal_ll_uart_module_num(UART_MODULE_1), GPIO_P01, HAL_LL_UART1_BASE_ADDR, 0},
    #endif
    #ifdef UART1_RX_P31_AF1
    {hal_ll_uart_module_num(UART_MODULE_1), GPIO_P31, HAL_LL_UART1_BASE_ADDR, 1},
    #endif
    #ifdef UART1_RX_P73_AF1
    {hal_ll_uart_module_num(UART_MODULE_1), GPIO_P73, HAL_LL_UART1_BASE_ADDR, 1},
    #endif
    #ifdef UART2_RX_P14_AF0
    {hal_ll_uart_module_num(UART_MODULE_2), GPIO_P14, HAL_LL_UART2_BASE_ADDR, 0},
    #endif
    #ifdef UART2_RX_P11_AF1
    {hal_ll_uart_module_num(UART_MODULE_2), GPIO_P11, HAL_LL_UART2_BASE_ADDR, 1},
    #endif
    #ifdef UART0_RX_P17_AF0
    {hal_ll_uart_module_num(UART_MODULE_0), GPIO_P17, HAL_LL_UART0_BASE_ADDR, 0},
    #endif
    #ifdef UART0_RX_P26_AF1
    {hal_ll_uart_module_num(UART_MODULE_0), GPIO_P26, HAL_LL_UART0_BASE_ADDR, 1},
    #endif
    #ifdef UART0_RX_P42_AF2
    {hal_ll_uart_module_num(UART_MODULE_0), GPIO_P42, HAL_LL_UART0_BASE_ADDR, 2},
    #endif
    #ifdef UART1_RX_P06_AF0
    {hal_ll_uart_module_num(UART_MODULE_1), GPIO_P06, HAL_LL_UART1_BASE_ADDR, 0},
    #endif
    #ifdef UART1_RX_P41_AF1
    {hal_ll_uart_module_num(UART_MODULE_1), GPIO_P41, HAL_LL_UART1_BASE_ADDR, 1},
    #endif
    #ifdef UART1_RX_P81_AF2
    {hal_ll_uart_module_num(UART_MODULE_1), GPIO_P81, HAL_LL_UART1_BASE_ADDR, 2},
    #endif
    #ifdef UART1_RX_P86_AF3
    {hal_ll_uart_module_num(UART_MODULE_1), GPIO_P86, HAL_LL_UART1_BASE_ADDR, 3},
    #endif
    #ifdef UART2_RX_P147_AF1
    {hal_ll_uart_module_num(UART_MODULE_2), GPIO_P147, HAL_LL_UART2_BASE_ADDR, 1},
    #endif
    #ifdef UART2_RX_P03_AF2
    {hal_ll_uart_module_num(UART_MODULE_2), GPIO_P03, HAL_LL_UART2_BASE_ADDR, 2},
    #endif
    #ifdef UART3_RX_P44_AF0
    {hal_ll_uart_module_num(UART_MODULE_3), GPIO_P44, HAL_LL_UART3_BASE_ADDR, 0},
    #endif
    #ifdef UART3_RX_P125_AF1
    {hal_ll_uart_module_num(UART_MODULE_3), GPIO_P125, HAL_LL_UART3_BASE_ADDR, 1},
    #endif
    #ifdef UART3_RX_P34_AF2
    {hal_ll_uart_module_num(UART_MODULE_3), GPIO_P34, HAL_LL_UART3_BASE_ADDR, 2},
    #endif
    #ifdef UART4_RX_P11_AF0
    {hal_ll_uart_module_num(UART_MODULE_4), GPIO_P11, HAL_LL_UART4_BASE_ADDR, 0},
    #endif
    #ifdef UART4_RX_P83_AF1
    {hal_ll_uart_module_num(UART_MODULE_4), GPIO_P83, HAL_LL_UART4_BASE_ADDR, 1},
    #endif
    #ifdef UART4_RX_P47_AF2
    {hal_ll_uart_module_num(UART_MODULE_4), GPIO_P47, HAL_LL_UART4_BASE_ADDR, 2},
    #endif
    #ifdef UART5_RX_P27_AF0
    {hal_ll_uart_module_num(UART_MODULE_5), GPIO_P27, HAL_LL_UART5_BASE_ADDR, 0},
    #endif
    #ifdef UART5_RX_P43_AF1
    {hal_ll_uart_module_num(UART_MODULE_5), GPIO_P43, HAL_LL_UART5_BASE_ADDR, 1},
    #endif
    #ifdef UART5_RX_P144_AF2
    {hal_ll_uart_module_num(UART_MODULE_5), GPIO_P144, HAL_LL_UART5_BASE_ADDR, 2},
    #endif
    #ifdef UART6_RX_P44_AF0
    {hal_ll_uart_module_num(UART_MODULE_6), GPIO_P44, HAL_LL_UART6_BASE_ADDR, 0},
    #endif
    #ifdef UART6_RX_P146_AF1
    {hal_ll_uart_module_num(UART_MODULE_6), GPIO_P146, HAL_LL_UART6_BASE_ADDR, 1},
    #endif
    #ifdef UART6_RX_P142_AF2
    {hal_ll_uart_module_num(UART_MODULE_6), GPIO_P142, HAL_LL_UART6_BASE_ADDR, 2},
    #endif
    #ifdef UART7_RX_P51_AF0
    {hal_ll_uart_module_num(UART_MODULE_7), GPIO_P51, HAL_LL_UART7_BASE_ADDR, 0},
    #endif
    #ifdef UART7_RX_P41_AF1
    {hal_ll_uart_module_num(UART_MODULE_7), GPIO_P41, HAL_LL_UART7_BASE_ADDR, 1},
    #endif
    #ifdef UART7_RX_P141_AF2
    {hal_ll_uart_module_num(UART_MODULE_7), GPIO_P141, HAL_LL_UART7_BASE_ADDR, 2},
    #endif
    #ifdef UART0_RX_P11_AF0
    {hal_ll_uart_module_num(UART_MODULE_0), GPIO_P11, HAL_LL_UART0_BASE_ADDR, 0},
    #endif
    #ifdef UART1_RX_P01_AF1
    {hal_ll_uart_module_num(UART_MODULE_1), GPIO_P01, HAL_LL_UART1_BASE_ADDR, 1},
    #endif
    #ifdef UART2_RX_P122_AF0
    {hal_ll_uart_module_num(UART_MODULE_2), GPIO_P122, HAL_LL_UART2_BASE_ADDR, 0},
    #endif
    #ifdef UART2_RX_P122_AF1
    {hal_ll_uart_module_num(UART_MODULE_2), GPIO_P122, HAL_LL_UART2_BASE_ADDR, 1},
    #endif
    #ifdef UART2_RX_P50_AF2
    {hal_ll_uart_module_num(UART_MODULE_2), GPIO_P50, HAL_LL_UART2_BASE_ADDR, 2},
    #endif
    #ifdef UART2_RX_P76_AF3
    {hal_ll_uart_module_num(UART_MODULE_2), GPIO_P76, HAL_LL_UART2_BASE_ADDR, 3},
    #endif
    #ifdef UART3_RX_P01_AF0
    {hal_ll_uart_module_num(UART_MODULE_3), GPIO_P01, HAL_LL_UART3_BASE_ADDR, 0},
    #endif
    #ifdef UART3_RX_P71_AF0
    {hal_ll_uart_module_num(UART_MODULE_3), GPIO_P71, HAL_LL_UART3_BASE_ADDR, 0},
    #endif
    #ifdef UART3_RX_P34_AF1
    {hal_ll_uart_module_num(UART_MODULE_3), GPIO_P34, HAL_LL_UART3_BASE_ADDR, 1},
    #endif
    #ifdef UART3_RX_P124_AF1
    {hal_ll_uart_module_num(UART_MODULE_3), GPIO_P124, HAL_LL_UART3_BASE_ADDR, 1},
    #endif
    #ifdef UART3_RX_P01_AF2
    {hal_ll_uart_module_num(UART_MODULE_3), GPIO_P01, HAL_LL_UART3_BASE_ADDR, 2},
    #endif
    #ifdef UART3_RX_P34_AF3
    {hal_ll_uart_module_num(UART_MODULE_3), GPIO_P34, HAL_LL_UART3_BASE_ADDR, 3},
    #endif

    {HAL_LL_MODULE_ERROR, HAL_LL_PIN_NC, HAL_LL_MODULE_ERROR, HAL_LL_PIN_NC}
};

#ifdef __cplusplus
}
#endif

#endif // HAL_LL_UART_PIN_MAP_H_
// ------------------------------------------------------------------------- END
