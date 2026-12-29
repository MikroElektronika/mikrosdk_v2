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
 * @file  hal_ll_rcc.h
 * @brief Clock definitions and clock control of the peripherals.
 */

#ifndef _HAL_LL_RCC_H_
#define _HAL_LL_RCC_H_

#ifdef __cplusplus
extern "C"{
#endif

#include <stdint.h>
#include "mcu_definitions.h"
#include "common_macros.h"

/*
 * Peripherals always work with the 48 MHz clock of the ring oscillator. The CPU
 * clock divider has no influence on them, so Get_Fosc_kHz is not used here.
 */
#define HAL_LL_RCC_PERIPHERAL_CLOCK_HZ   (48000000UL)
// Slow clock with its default divider ( 480 ).
#define HAL_LL_RCC_SLOW_CLOCK_HZ         (100000UL)

/*
 * Sleep enable registers of the power, clocks and resets block. A peripheral
 * has its clock while its bit is cleared.
 */
#define HAL_LL_RCC_EC_SLP_EN             ( PCR_BASE_ADDRESS + 0x08UL )
#define HAL_LL_RCC_HOST_SLP_EN           ( PCR_BASE_ADDRESS + 0x10UL )
#define HAL_LL_RCC_EC_SLP_EN2            ( PCR_BASE_ADDRESS + 0x24UL )

#define HAL_LL_RCC_SLP_PWM0              (4)
#define HAL_LL_RCC_SLP_SMB0              (10)
#define HAL_LL_RCC_SLP_PWM1              (20)
#define HAL_LL_RCC_SLP_PWM2              (21)
#define HAL_LL_RCC_SLP_PWM3              (22)
#define HAL_LL_RCC_SLP_UART0             (1)
#define HAL_LL_RCC_SLP2_ADC0             (3)
#define HAL_LL_RCC_SLP2_SPI0             (9)
#define HAL_LL_RCC_SLP2_SMB1             (13)
#define HAL_LL_RCC_SLP2_SMB2             (14)
#define HAL_LL_RCC_SLP2_SMB3             (15)
#define HAL_LL_RCC_SLP2_SPI1             (20)

#define hal_ll_rcc_enable_clock(_reg,_bit)  ( *( volatile uint32_t * )( _reg ) &= ~( 1UL << ( _bit ) ) )
#define hal_ll_rcc_disable_clock(_reg,_bit) ( *( volatile uint32_t * )( _reg ) |= ( 1UL << ( _bit ) ) )

#ifdef __cplusplus
}
#endif

#endif // _HAL_LL_RCC_H_
// ------------------------------------------------------------------------- END
