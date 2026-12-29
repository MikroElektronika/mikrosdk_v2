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
 * @brief Clock helpers for the MSP432P4 family.
 */

#ifndef _HAL_LL_RCC_H_
#define _HAL_LL_RCC_H_

#ifdef __cplusplus
extern "C"{
#endif

#include <stdint.h>
#include "mcu_definitions.h"
#include "common_macros.h"

#define HAL_LL_RCC_CTL1            ( *( volatile uint32_t * )CS_CTL1_REG_ADDRESS )
#define HAL_LL_RCC_CTL0            ( *( volatile uint32_t * )CS_CTL0_REG_ADDRESS )
#define HAL_LL_RCC_SELM_OFFSET     (0)
#define HAL_LL_RCC_SELS_OFFSET     (4)
#define HAL_LL_RCC_DIVM_OFFSET     (16)
#define HAL_LL_RCC_DIVS_OFFSET     (28)
#define HAL_LL_RCC_DCORSEL_OFFSET  (16)
#define HAL_LL_RCC_FIELD_MASK      (0x7UL)
#define HAL_LL_RCC_SOURCE_LFXT     (0UL)
#define HAL_LL_RCC_SOURCE_VLO      (1UL)
#define HAL_LL_RCC_SOURCE_REFO     (2UL)
#define HAL_LL_RCC_SOURCE_DCO      (3UL)
#define HAL_LL_RCC_SOURCE_MODOSC   (4UL)
#define HAL_LL_RCC_LFXT_HZ         (32768UL)
#define HAL_LL_RCC_VLO_HZ          (9400UL)
#define HAL_LL_RCC_MODOSC_HZ       (25000000UL)
#define HAL_LL_RCC_DCO_BASE_HZ     (1500000UL)

/**
 * @brief Get SMCLK frequency.
 *
 * SMCLK clocks all serial interfaces and timers. It is derived from the clock
 * system registers, because it may have a source or a divider which is
 * different from the ones used for the CPU clock ( MCLK ).
 *
 * @return uint32_t SMCLK frequency in Hz.
 */
static uint32_t hal_ll_rcc_get_smclk( void ) {
    uint32_t ctl1 = HAL_LL_RCC_CTL1;
    uint32_t select_mclk = ( ctl1 >> HAL_LL_RCC_SELM_OFFSET ) & HAL_LL_RCC_FIELD_MASK;
    uint32_t select_smclk = ( ctl1 >> HAL_LL_RCC_SELS_OFFSET ) & HAL_LL_RCC_FIELD_MASK;
    uint32_t source_hz;

    if ( select_mclk == select_smclk ) {
        source_hz = ( Get_Fosc_kHz() * 1000UL ) << ( ( ctl1 >> HAL_LL_RCC_DIVM_OFFSET ) & HAL_LL_RCC_FIELD_MASK );
    } else {
        switch ( select_smclk ) {
            case HAL_LL_RCC_SOURCE_LFXT:
            case HAL_LL_RCC_SOURCE_REFO:
                source_hz = HAL_LL_RCC_LFXT_HZ;
                break;
            case HAL_LL_RCC_SOURCE_VLO:
                source_hz = HAL_LL_RCC_VLO_HZ;
                break;
            case HAL_LL_RCC_SOURCE_DCO:
                source_hz = HAL_LL_RCC_DCO_BASE_HZ << ( ( HAL_LL_RCC_CTL0 >> HAL_LL_RCC_DCORSEL_OFFSET ) & HAL_LL_RCC_FIELD_MASK );
                break;
            case HAL_LL_RCC_SOURCE_MODOSC:
                source_hz = HAL_LL_RCC_MODOSC_HZ;
                break;
            default:
                // The crystal frequency can not be read from the hardware.
                source_hz = Get_Fosc_kHz() * 1000UL;
                break;
        }
    }

    return source_hz >> ( ( ctl1 >> HAL_LL_RCC_DIVS_OFFSET ) & HAL_LL_RCC_FIELD_MASK );
}

#ifdef __cplusplus
}
#endif

#endif // _HAL_LL_RCC_H_
// ------------------------------------------------------------------------- END
