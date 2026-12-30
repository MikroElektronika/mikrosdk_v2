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
 * @brief UART HAL LOW LEVEL PIN MAP.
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
    hal_ll_pin_name_t pin;
    uint8_t module_index;
    uint8_t af;
} hal_ll_uart_pin_map_t;

/*!< UART TX pins, af is the pin function (PID) number. */
static const hal_ll_uart_pin_map_t hal_ll_uart_tx_map[] = {
    #ifdef UART1_TX_P000_AF2
    {GPIO_P000, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P001_AF2
    {GPIO_P001, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P002_AF2
    {GPIO_P002, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P003_AF2
    {GPIO_P003, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P004_AF2
    {GPIO_P004, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P005_AF2
    {GPIO_P005, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P006_AF2
    {GPIO_P006, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P007_AF2
    {GPIO_P007, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P008_AF2
    {GPIO_P008, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P009_AF2
    {GPIO_P009, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P010_AF2
    {GPIO_P010, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P011_AF2
    {GPIO_P011, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P012_AF2
    {GPIO_P012, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P013_AF2
    {GPIO_P013, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P014_AF2
    {GPIO_P014, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P015_AF2
    {GPIO_P015, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P016_AF2
    {GPIO_P016, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P017_AF2
    {GPIO_P017, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P018_AF2
    {GPIO_P018, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P019_AF2
    {GPIO_P019, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P020_AF2
    {GPIO_P020, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P021_AF2
    {GPIO_P021, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P022_AF2
    {GPIO_P022, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P023_AF2
    {GPIO_P023, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P024_AF2
    {GPIO_P024, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P025_AF2
    {GPIO_P025, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P026_AF2
    {GPIO_P026, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P027_AF2
    {GPIO_P027, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P028_AF2
    {GPIO_P028, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P029_AF2
    {GPIO_P029, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P030_AF2
    {GPIO_P030, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P031_AF2
    {GPIO_P031, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P100_AF2
    {GPIO_P100, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P101_AF2
    {GPIO_P101, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P102_AF2
    {GPIO_P102, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P103_AF2
    {GPIO_P103, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P104_AF2
    {GPIO_P104, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P105_AF2
    {GPIO_P105, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P106_AF2
    {GPIO_P106, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P107_AF2
    {GPIO_P107, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P200_AF2
    {GPIO_P200, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P201_AF2
    {GPIO_P201, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P202_AF2
    {GPIO_P202, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P203_AF2
    {GPIO_P203, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P204_AF2
    {GPIO_P204, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P205_AF2
    {GPIO_P205, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART1_TX_P206_AF2
    {GPIO_P206, hal_ll_uart_module_num( UART_MODULE_1 ), 2U},
    #endif
    #ifdef UART2_TX_P000_AF4
    {GPIO_P000, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P001_AF4
    {GPIO_P001, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P002_AF4
    {GPIO_P002, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P003_AF4
    {GPIO_P003, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P004_AF4
    {GPIO_P004, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P005_AF4
    {GPIO_P005, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P006_AF4
    {GPIO_P006, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P007_AF4
    {GPIO_P007, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P008_AF4
    {GPIO_P008, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P009_AF4
    {GPIO_P009, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P010_AF4
    {GPIO_P010, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P011_AF4
    {GPIO_P011, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P012_AF4
    {GPIO_P012, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P013_AF4
    {GPIO_P013, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P014_AF4
    {GPIO_P014, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P015_AF4
    {GPIO_P015, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P016_AF4
    {GPIO_P016, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P017_AF4
    {GPIO_P017, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P018_AF4
    {GPIO_P018, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P019_AF4
    {GPIO_P019, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P020_AF4
    {GPIO_P020, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P021_AF4
    {GPIO_P021, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P022_AF4
    {GPIO_P022, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P023_AF4
    {GPIO_P023, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P024_AF4
    {GPIO_P024, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P025_AF4
    {GPIO_P025, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P026_AF4
    {GPIO_P026, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P027_AF4
    {GPIO_P027, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P028_AF4
    {GPIO_P028, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P029_AF4
    {GPIO_P029, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P030_AF4
    {GPIO_P030, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P031_AF4
    {GPIO_P031, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P100_AF4
    {GPIO_P100, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P101_AF4
    {GPIO_P101, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P102_AF4
    {GPIO_P102, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P103_AF4
    {GPIO_P103, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P104_AF4
    {GPIO_P104, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P105_AF4
    {GPIO_P105, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P106_AF4
    {GPIO_P106, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P107_AF4
    {GPIO_P107, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P200_AF4
    {GPIO_P200, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P201_AF4
    {GPIO_P201, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P202_AF4
    {GPIO_P202, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P203_AF4
    {GPIO_P203, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P204_AF4
    {GPIO_P204, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P205_AF4
    {GPIO_P205, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART2_TX_P206_AF4
    {GPIO_P206, hal_ll_uart_module_num( UART_MODULE_2 ), 4U},
    #endif
    #ifdef UART3_TX_P000_AF10
    {GPIO_P000, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P001_AF10
    {GPIO_P001, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P002_AF10
    {GPIO_P002, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P003_AF10
    {GPIO_P003, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P004_AF10
    {GPIO_P004, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P005_AF10
    {GPIO_P005, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P006_AF10
    {GPIO_P006, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P007_AF10
    {GPIO_P007, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P008_AF10
    {GPIO_P008, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P009_AF10
    {GPIO_P009, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P010_AF10
    {GPIO_P010, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P011_AF10
    {GPIO_P011, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P012_AF10
    {GPIO_P012, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P013_AF10
    {GPIO_P013, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P014_AF10
    {GPIO_P014, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P015_AF10
    {GPIO_P015, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P016_AF10
    {GPIO_P016, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P017_AF10
    {GPIO_P017, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P018_AF10
    {GPIO_P018, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P019_AF10
    {GPIO_P019, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P020_AF10
    {GPIO_P020, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P021_AF10
    {GPIO_P021, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P022_AF10
    {GPIO_P022, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P023_AF10
    {GPIO_P023, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P024_AF10
    {GPIO_P024, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P025_AF10
    {GPIO_P025, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P026_AF10
    {GPIO_P026, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P027_AF10
    {GPIO_P027, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P028_AF10
    {GPIO_P028, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P029_AF10
    {GPIO_P029, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P030_AF10
    {GPIO_P030, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P031_AF10
    {GPIO_P031, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P100_AF10
    {GPIO_P100, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P101_AF10
    {GPIO_P101, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P102_AF10
    {GPIO_P102, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P103_AF10
    {GPIO_P103, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P104_AF10
    {GPIO_P104, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P105_AF10
    {GPIO_P105, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P106_AF10
    {GPIO_P106, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P107_AF10
    {GPIO_P107, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P200_AF10
    {GPIO_P200, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P201_AF10
    {GPIO_P201, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P202_AF10
    {GPIO_P202, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P203_AF10
    {GPIO_P203, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P204_AF10
    {GPIO_P204, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P205_AF10
    {GPIO_P205, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART3_TX_P206_AF10
    {GPIO_P206, hal_ll_uart_module_num( UART_MODULE_3 ), 10U},
    #endif
    #ifdef UART4_TX_P000_AF14
    {GPIO_P000, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P001_AF14
    {GPIO_P001, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P002_AF14
    {GPIO_P002, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P003_AF14
    {GPIO_P003, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P004_AF14
    {GPIO_P004, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P005_AF14
    {GPIO_P005, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P006_AF14
    {GPIO_P006, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P007_AF14
    {GPIO_P007, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P008_AF14
    {GPIO_P008, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P009_AF14
    {GPIO_P009, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P010_AF14
    {GPIO_P010, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P011_AF14
    {GPIO_P011, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P012_AF14
    {GPIO_P012, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P013_AF14
    {GPIO_P013, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P014_AF14
    {GPIO_P014, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P015_AF14
    {GPIO_P015, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P016_AF14
    {GPIO_P016, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P017_AF14
    {GPIO_P017, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P018_AF14
    {GPIO_P018, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P019_AF14
    {GPIO_P019, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P020_AF14
    {GPIO_P020, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P021_AF14
    {GPIO_P021, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P022_AF14
    {GPIO_P022, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P023_AF14
    {GPIO_P023, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P024_AF14
    {GPIO_P024, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P025_AF14
    {GPIO_P025, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P026_AF14
    {GPIO_P026, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P027_AF14
    {GPIO_P027, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P028_AF14
    {GPIO_P028, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P029_AF14
    {GPIO_P029, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P030_AF14
    {GPIO_P030, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P031_AF14
    {GPIO_P031, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P100_AF14
    {GPIO_P100, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P101_AF14
    {GPIO_P101, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P102_AF14
    {GPIO_P102, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P103_AF14
    {GPIO_P103, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P104_AF14
    {GPIO_P104, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P105_AF14
    {GPIO_P105, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P106_AF14
    {GPIO_P106, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P107_AF14
    {GPIO_P107, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P200_AF14
    {GPIO_P200, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P201_AF14
    {GPIO_P201, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P202_AF14
    {GPIO_P202, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P203_AF14
    {GPIO_P203, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P204_AF14
    {GPIO_P204, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P205_AF14
    {GPIO_P205, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
    #ifdef UART4_TX_P206_AF14
    {GPIO_P206, hal_ll_uart_module_num( UART_MODULE_4 ), 14U},
    #endif
};

/*!< UART RX pins, af is the pin function (PID) number. */
static const hal_ll_uart_pin_map_t hal_ll_uart_rx_map[] = {
    #ifdef UART1_RX_P000_AF1
    {GPIO_P000, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P001_AF1
    {GPIO_P001, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P002_AF1
    {GPIO_P002, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P003_AF1
    {GPIO_P003, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P004_AF1
    {GPIO_P004, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P005_AF1
    {GPIO_P005, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P006_AF1
    {GPIO_P006, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P007_AF1
    {GPIO_P007, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P008_AF1
    {GPIO_P008, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P009_AF1
    {GPIO_P009, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P010_AF1
    {GPIO_P010, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P011_AF1
    {GPIO_P011, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P012_AF1
    {GPIO_P012, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P013_AF1
    {GPIO_P013, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P014_AF1
    {GPIO_P014, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P015_AF1
    {GPIO_P015, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P016_AF1
    {GPIO_P016, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P017_AF1
    {GPIO_P017, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P018_AF1
    {GPIO_P018, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P019_AF1
    {GPIO_P019, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P020_AF1
    {GPIO_P020, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P021_AF1
    {GPIO_P021, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P022_AF1
    {GPIO_P022, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P023_AF1
    {GPIO_P023, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P024_AF1
    {GPIO_P024, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P025_AF1
    {GPIO_P025, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P026_AF1
    {GPIO_P026, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P027_AF1
    {GPIO_P027, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P028_AF1
    {GPIO_P028, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P029_AF1
    {GPIO_P029, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P030_AF1
    {GPIO_P030, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P031_AF1
    {GPIO_P031, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P100_AF1
    {GPIO_P100, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P101_AF1
    {GPIO_P101, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P102_AF1
    {GPIO_P102, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P103_AF1
    {GPIO_P103, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P104_AF1
    {GPIO_P104, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P105_AF1
    {GPIO_P105, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P106_AF1
    {GPIO_P106, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P107_AF1
    {GPIO_P107, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P200_AF1
    {GPIO_P200, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P201_AF1
    {GPIO_P201, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P202_AF1
    {GPIO_P202, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P203_AF1
    {GPIO_P203, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P204_AF1
    {GPIO_P204, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P205_AF1
    {GPIO_P205, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART1_RX_P206_AF1
    {GPIO_P206, hal_ll_uart_module_num( UART_MODULE_1 ), 1U},
    #endif
    #ifdef UART2_RX_P000_AF3
    {GPIO_P000, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P001_AF3
    {GPIO_P001, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P002_AF3
    {GPIO_P002, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P003_AF3
    {GPIO_P003, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P004_AF3
    {GPIO_P004, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P005_AF3
    {GPIO_P005, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P006_AF3
    {GPIO_P006, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P007_AF3
    {GPIO_P007, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P008_AF3
    {GPIO_P008, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P009_AF3
    {GPIO_P009, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P010_AF3
    {GPIO_P010, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P011_AF3
    {GPIO_P011, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P012_AF3
    {GPIO_P012, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P013_AF3
    {GPIO_P013, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P014_AF3
    {GPIO_P014, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P015_AF3
    {GPIO_P015, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P016_AF3
    {GPIO_P016, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P017_AF3
    {GPIO_P017, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P018_AF3
    {GPIO_P018, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P019_AF3
    {GPIO_P019, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P020_AF3
    {GPIO_P020, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P021_AF3
    {GPIO_P021, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P022_AF3
    {GPIO_P022, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P023_AF3
    {GPIO_P023, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P024_AF3
    {GPIO_P024, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P025_AF3
    {GPIO_P025, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P026_AF3
    {GPIO_P026, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P027_AF3
    {GPIO_P027, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P028_AF3
    {GPIO_P028, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P029_AF3
    {GPIO_P029, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P030_AF3
    {GPIO_P030, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P031_AF3
    {GPIO_P031, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P100_AF3
    {GPIO_P100, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P101_AF3
    {GPIO_P101, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P102_AF3
    {GPIO_P102, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P103_AF3
    {GPIO_P103, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P104_AF3
    {GPIO_P104, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P105_AF3
    {GPIO_P105, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P106_AF3
    {GPIO_P106, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P107_AF3
    {GPIO_P107, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P200_AF3
    {GPIO_P200, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P201_AF3
    {GPIO_P201, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P202_AF3
    {GPIO_P202, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P203_AF3
    {GPIO_P203, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P204_AF3
    {GPIO_P204, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P205_AF3
    {GPIO_P205, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART2_RX_P206_AF3
    {GPIO_P206, hal_ll_uart_module_num( UART_MODULE_2 ), 3U},
    #endif
    #ifdef UART3_RX_P000_AF9
    {GPIO_P000, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P001_AF9
    {GPIO_P001, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P002_AF9
    {GPIO_P002, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P003_AF9
    {GPIO_P003, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P004_AF9
    {GPIO_P004, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P005_AF9
    {GPIO_P005, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P006_AF9
    {GPIO_P006, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P007_AF9
    {GPIO_P007, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P008_AF9
    {GPIO_P008, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P009_AF9
    {GPIO_P009, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P010_AF9
    {GPIO_P010, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P011_AF9
    {GPIO_P011, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P012_AF9
    {GPIO_P012, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P013_AF9
    {GPIO_P013, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P014_AF9
    {GPIO_P014, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P015_AF9
    {GPIO_P015, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P016_AF9
    {GPIO_P016, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P017_AF9
    {GPIO_P017, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P018_AF9
    {GPIO_P018, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P019_AF9
    {GPIO_P019, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P020_AF9
    {GPIO_P020, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P021_AF9
    {GPIO_P021, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P022_AF9
    {GPIO_P022, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P023_AF9
    {GPIO_P023, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P024_AF9
    {GPIO_P024, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P025_AF9
    {GPIO_P025, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P026_AF9
    {GPIO_P026, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P027_AF9
    {GPIO_P027, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P028_AF9
    {GPIO_P028, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P029_AF9
    {GPIO_P029, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P030_AF9
    {GPIO_P030, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P031_AF9
    {GPIO_P031, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P100_AF9
    {GPIO_P100, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P101_AF9
    {GPIO_P101, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P102_AF9
    {GPIO_P102, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P103_AF9
    {GPIO_P103, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P104_AF9
    {GPIO_P104, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P105_AF9
    {GPIO_P105, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P106_AF9
    {GPIO_P106, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P107_AF9
    {GPIO_P107, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P200_AF9
    {GPIO_P200, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P201_AF9
    {GPIO_P201, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P202_AF9
    {GPIO_P202, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P203_AF9
    {GPIO_P203, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P204_AF9
    {GPIO_P204, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P205_AF9
    {GPIO_P205, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART3_RX_P206_AF9
    {GPIO_P206, hal_ll_uart_module_num( UART_MODULE_3 ), 9U},
    #endif
    #ifdef UART4_RX_P000_AF13
    {GPIO_P000, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P001_AF13
    {GPIO_P001, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P002_AF13
    {GPIO_P002, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P003_AF13
    {GPIO_P003, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P004_AF13
    {GPIO_P004, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P005_AF13
    {GPIO_P005, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P006_AF13
    {GPIO_P006, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P007_AF13
    {GPIO_P007, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P008_AF13
    {GPIO_P008, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P009_AF13
    {GPIO_P009, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P010_AF13
    {GPIO_P010, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P011_AF13
    {GPIO_P011, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P012_AF13
    {GPIO_P012, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P013_AF13
    {GPIO_P013, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P014_AF13
    {GPIO_P014, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P015_AF13
    {GPIO_P015, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P016_AF13
    {GPIO_P016, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P017_AF13
    {GPIO_P017, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P018_AF13
    {GPIO_P018, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P019_AF13
    {GPIO_P019, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P020_AF13
    {GPIO_P020, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P021_AF13
    {GPIO_P021, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P022_AF13
    {GPIO_P022, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P023_AF13
    {GPIO_P023, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P024_AF13
    {GPIO_P024, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P025_AF13
    {GPIO_P025, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P026_AF13
    {GPIO_P026, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P027_AF13
    {GPIO_P027, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P028_AF13
    {GPIO_P028, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P029_AF13
    {GPIO_P029, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P030_AF13
    {GPIO_P030, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P031_AF13
    {GPIO_P031, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P100_AF13
    {GPIO_P100, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P101_AF13
    {GPIO_P101, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P102_AF13
    {GPIO_P102, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P103_AF13
    {GPIO_P103, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P104_AF13
    {GPIO_P104, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P105_AF13
    {GPIO_P105, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P106_AF13
    {GPIO_P106, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P107_AF13
    {GPIO_P107, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P200_AF13
    {GPIO_P200, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P201_AF13
    {GPIO_P201, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P202_AF13
    {GPIO_P202, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P203_AF13
    {GPIO_P203, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P204_AF13
    {GPIO_P204, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P205_AF13
    {GPIO_P205, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
    #ifdef UART4_RX_P206_AF13
    {GPIO_P206, hal_ll_uart_module_num( UART_MODULE_4 ), 13U},
    #endif
};

#ifdef __cplusplus
}
#endif

#endif // HAL_LL_UART_PIN_MAP_H_
// ------------------------------------------------------------------------- END
