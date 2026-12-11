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
 * @file  hal_ll_core_port.c
 * @brief This file contains all low level function definitions for chip specific core functionality.
 * @note  Refers to all M4 cortex chips.
 */

#include "msdk_config.h"
#if (MSDK_LEGACY_CMAKE_BUILD == 1) || ((MSDK_MCU_VENDOR_ADI == 1) && (MSDK_MCU_CORE_CM4 == 1)) /* MSDK_SOURCE_GUARD */

#include "hal_ll_core_defines.h"
#include "hal_ll_bit_control.h"

void hal_ll_core_port_nvic_enable_irq( uint8_t IRQn )
{
    // General exceptions
    if ( IRQn >= 112 ) {
        set_reg_bit( HAL_LL_CORE_NVIC_ISER_3, hal_ll_core_irq( IRQn ) & HAL_LL_CORE_IRQ_MASK );
    }
    else if ( IRQn >= 80 ) {
        set_reg_bit( HAL_LL_CORE_NVIC_ISER_2, hal_ll_core_irq( IRQn ) & HAL_LL_CORE_IRQ_MASK );
    }
    else if ( IRQn >= 48 ) {
        set_reg_bit( HAL_LL_CORE_NVIC_ISER_1, hal_ll_core_irq( IRQn ) & HAL_LL_CORE_IRQ_MASK );
    }
    else if ( IRQn >= 16 ) {
        set_reg_bit( HAL_LL_CORE_NVIC_ISER_0, hal_ll_core_irq( IRQn ) & HAL_LL_CORE_IRQ_MASK );
    }
}

void hal_ll_core_port_nvic_disable_irq( uint8_t IRQn )
{
    // General exceptions
    if ( IRQn >= 112 ) {
        set_reg_bit( HAL_LL_CORE_NVIC_ICER_3, hal_ll_core_irq( IRQn ) & HAL_LL_CORE_IRQ_MASK );
    }
    else if ( IRQn >= 80 ) {
        set_reg_bit( HAL_LL_CORE_NVIC_ICER_2, hal_ll_core_irq( IRQn ) & HAL_LL_CORE_IRQ_MASK );
    }
    else if ( IRQn >= 48 ) {
        set_reg_bit( HAL_LL_CORE_NVIC_ICER_1, hal_ll_core_irq( IRQn ) & HAL_LL_CORE_IRQ_MASK );
    }
    else if ( IRQn >= 16 ) {
        set_reg_bit( HAL_LL_CORE_NVIC_ICER_0, hal_ll_core_irq( IRQn ) & HAL_LL_CORE_IRQ_MASK );
    }
}

void hal_ll_core_port_nvic_set_priority_irq( uint8_t IRQn,
                                             uint8_t IRQn_priority )
{
    volatile uint32_t *reg;
    uint8_t tmp_shift;

    IRQn_priority &= 0x07UL;

    if ( IRQn > 15 )
    {
        reg = HAL_LL_CORE_NVIC_IPR_0 + ( hal_ll_core_irq( IRQn ) >> 2 );

        tmp_shift = ( ( hal_ll_core_irq( IRQn ) % 4 ) << 3 ) + 5;
    }
    else if ( ( IRQn > 3 ) && ( IRQn <= 15 ) )
    {
        reg = HAL_LL_CORE_NVIC_SCB_SHPR1 + ( IRQn / 4 ) - 1;

        tmp_shift = ( ( IRQn % 4 ) << 3 ) + 5;
    }
    else
    {
        return;
    }

    *reg &= ~( 0x07UL << tmp_shift );
    *reg |= ( ( uint32_t )IRQn_priority << tmp_shift );
}

// ------------------------------------------------------------------------- END
#endif /* MSDK_SOURCE_GUARD */
