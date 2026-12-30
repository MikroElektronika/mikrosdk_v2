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
 * @note  Refers to all RL78 chips.
 */

#include "hal_ll_core_defines.h"
#include "hal_ll_core_port.h"

/*!< @brief Compiled to a single SET1/CLR1 instruction, because the bit is a constant. */
#define hal_ll_core_port_change_bit(_reg,_mask,_state) \
    if ( _state ) { *( _reg ) |= ( uint8_t )( _mask ); } else { *( _reg ) &= ( uint8_t )~( uint8_t )( _mask ); }

void hal_ll_core_port_write_bit( volatile uint8_t *reg, uint8_t bit, bool state ) {
    switch ( bit ) {
        case 0U:
            hal_ll_core_port_change_bit( reg, 0x01U, state );
            break;
        case 1U:
            hal_ll_core_port_change_bit( reg, 0x02U, state );
            break;
        case 2U:
            hal_ll_core_port_change_bit( reg, 0x04U, state );
            break;
        case 3U:
            hal_ll_core_port_change_bit( reg, 0x08U, state );
            break;
        case 4U:
            hal_ll_core_port_change_bit( reg, 0x10U, state );
            break;
        case 5U:
            hal_ll_core_port_change_bit( reg, 0x20U, state );
            break;
        case 6U:
            hal_ll_core_port_change_bit( reg, 0x40U, state );
            break;
        default:
            hal_ll_core_port_change_bit( reg, 0x80U, state );
            break;
    }
}

void hal_ll_core_port_irq_mask( uint8_t IRQn, bool mask ) {
    if ( ( IRQn < HAL_LL_CORE_IRQ_VECTOR_FIRST ) || ( IRQn > HAL_LL_CORE_IRQ_VECTOR_LAST ) ) {
        return;
    }

    hal_ll_core_port_write_bit( hal_ll_core_irq_reg( IRQn, HAL_LL_CORE_IRQ_MK_OFFSET ),
                                hal_ll_core_irq_bit( IRQn ), mask );
}

void hal_ll_core_port_irq_flag( uint8_t IRQn, bool state ) {
    if ( ( IRQn < HAL_LL_CORE_IRQ_VECTOR_FIRST ) || ( IRQn > HAL_LL_CORE_IRQ_VECTOR_LAST ) ) {
        return;
    }

    hal_ll_core_port_write_bit( hal_ll_core_irq_reg( IRQn, 0U ),
                                hal_ll_core_irq_bit( IRQn ), state );
}

void hal_ll_core_port_irq_priority( uint8_t IRQn, uint8_t IRQn_priority ) {
    if ( ( IRQn < HAL_LL_CORE_IRQ_VECTOR_FIRST ) || ( IRQn > HAL_LL_CORE_IRQ_VECTOR_LAST ) ||
         ( IRQn_priority > ( uint8_t )HAL_LL_IVT_PRIORITY_LEVEL_3 ) ) {
        return;
    }

    // Level = PR1xx:PR0xx.
    hal_ll_core_port_write_bit( hal_ll_core_irq_reg( IRQn, HAL_LL_CORE_IRQ_PR0_OFFSET ),
                                hal_ll_core_irq_bit( IRQn ), ( 0U != ( IRQn_priority & 0x01U ) ) );
    hal_ll_core_port_write_bit( hal_ll_core_irq_reg( IRQn, HAL_LL_CORE_IRQ_PR1_OFFSET ),
                                hal_ll_core_irq_bit( IRQn ), ( 0U != ( IRQn_priority & 0x02U ) ) );
}

// ------------------------------------------------------------------------- END
