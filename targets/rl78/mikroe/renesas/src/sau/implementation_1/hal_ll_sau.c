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
 * @file  hal_ll_sau.c
 * @brief Parts of the serial array unit common to UART, SPI and I2C.
 */

#include "hal_ll_sau.h"
#include "hal_ll_gpio.h"
#include "mcu.h"

// ------------------------------------------------------------- PRIVATE MACROS
/*!< @brief Register addresses outside of the SAU unit block. */
#define HAL_LL_SAU_PER0_ADDR            ( 0xF00F0UL )
#define HAL_LL_SAU_PRR0_ADDR            ( 0xF00F1UL )

/*!< @brief Position of the CKm0/CKm1 field in SPSm. */
#define hal_ll_sau_cks_shift(_channel)  ( ( uint8_t )( hal_ll_sau_cks( _channel ) << 2U ) )

// ------------------------------------------------ PUBLIC FUNCTION DEFINITIONS
void hal_ll_sau_set_clock( hal_ll_base_addr_t unit_addr, bool hal_ll_state ) {
    const volatile hal_ll_sau_base_handle_t *hal_ll_hw_reg = hal_ll_sau_get_base_struct( unit_addr );
    uint8_t per0_bit = ( HAL_LL_SAU0_BASE_ADDR == unit_addr ) ? PER0_SAU0EN_POS : PER0_SAU1EN_POS;

    if ( hal_ll_state ) {
        // SAUmRES shares the PER0 bit position in PRR0.
        clear_reg_bit( hal_ll_sau_reg8( HAL_LL_SAU_PRR0_ADDR ), per0_bit );
        set_reg_bit( hal_ll_sau_reg8( HAL_LL_SAU_PER0_ADDR ), per0_bit );
    } else if ( !read_reg( &hal_ll_hw_reg->se ) ) {
        // The UART, SPI and I2C channels of the unit share the clock, keep it while any of them run.
        clear_reg_bit( hal_ll_sau_reg8( HAL_LL_SAU_PER0_ADDR ), per0_bit );
    } else {
        // Another channel of the unit is still running.
    }
}

uint8_t hal_ll_sau_get_prescaler( hal_ll_base_addr_t unit_addr, uint8_t channel ) {
    const volatile hal_ll_sau_base_handle_t *hal_ll_hw_reg = hal_ll_sau_get_base_struct( unit_addr );

    return ( uint8_t )( ( read_reg( &hal_ll_hw_reg->sps ) >> hal_ll_sau_cks_shift( channel ) ) & HAL_LL_SAU_PRS_MASK );
}

void hal_ll_sau_set_prescaler( hal_ll_base_addr_t unit_addr, uint8_t channel, uint8_t prs ) {
    volatile hal_ll_sau_base_handle_t *hal_ll_hw_reg = hal_ll_sau_get_base_struct( unit_addr );
    uint8_t cks_shift = hal_ll_sau_cks_shift( channel );

    if ( prs != hal_ll_sau_get_prescaler( unit_addr, channel ) ) {
        clear_reg_bits( &hal_ll_hw_reg->sps, ( uint16_t )( ( uint16_t )HAL_LL_SAU_PRS_MASK << cks_shift ) );
        set_reg_bits( &hal_ll_hw_reg->sps, ( uint16_t )( ( uint16_t )prs << cks_shift ) );
    }
}

bool hal_ll_sau_is_prescaler_locked( hal_ll_base_addr_t unit_addr, uint8_t channel ) {
    const volatile hal_ll_sau_base_handle_t *hal_ll_hw_reg = hal_ll_sau_get_base_struct( unit_addr );

    return ( 0U != ( read_reg( &hal_ll_hw_reg->se ) & ( ( uint16_t )1U << ( channel ^ 1U ) ) ) );
}

// ------------------------------------------------------------------------- END
