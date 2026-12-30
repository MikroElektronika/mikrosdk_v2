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
 * @file  hal_ll_tim_hw_specifics.h
 * @brief TIM module data shared by the TIM driver and its TAU and timer KB parts.
 */

#ifndef HAL_LL_TIM_HW_SPECIFICS_H_
#define HAL_LL_TIM_HW_SPECIFICS_H_

#include "hal_ll_tim.h"
#include <stdbool.h>

#ifdef __cplusplus
extern "C"{
#endif

/*!< @brief Volatile register accessors, the bit control macros don't add volatile themselves. */
#define hal_ll_tim_reg8(_addr)          ( ( volatile uint8_t * )( _addr ) )
#define hal_ll_tim_reg16(_addr)         ( ( volatile uint16_t * )( _addr ) )

/*!< @brief CPU/peripheral clock (fCLK). */
#define HAL_LL_TIM_FCLK_HZ              ( ( uint32_t )Get_Fosc_kHz() * 1000U )

/*!< @brief Both peripherals have 16-bit counters. */
#define HAL_LL_TIM_PERIOD_MAX           ( 0x10000U )

/*!< @brief TIM pin structure */
typedef struct
{
    hal_ll_pin_name_t pin;
    uint8_t af;
} hal_ll_tim_t;

/*!< @brief TIM hw specific structure */
typedef struct
{
    hal_ll_base_addr_t       base;          /*!< TDR of the output channel or TKBCRnp, identifies the module. */
    hal_ll_tim_t             config;
    uint32_t                 max_period;    /*!< Counts per PWM period, up to HAL_LL_TIM_PERIOD_MAX. */
    uint32_t                 freq_hz;
    hal_ll_pin_name_t        module_index;
    uint8_t                  pior_reg;      /*!< PIORn routing TO0p. */
    uint8_t                  pior_mask;     /*!< PIORn bits routing TO0p. */
    float                    duty_ratio;
    uint8_t                  channel;       /*!< TAU output channel, or timer KB output (2 * timer + output). */
    bool                     is_tkb_module; /*!< True for a timer KB output, false for a TAU output. */
    uint8_t                  master;        /*!< TAU master channel, only valid while the module is in use. */
} hal_ll_tim_hw_specifics_map_t;

/*!< @brief TIM hardware specific info of all modules, some settings depend on the other modules in use. */
extern hal_ll_tim_hw_specifics_map_t hal_ll_tim_hw_specifics_map[ TIM_MODULE_COUNT + 1 ];

/**
  * @brief  Check if a module has a pin.
  *
  * @param[in]  map - Object specific context handler.
  * @return bool True if the module is in use.
  */
static inline bool hal_ll_tim_in_use( const hal_ll_tim_hw_specifics_map_t *map ) {
    return ( HAL_LL_PIN_NC != map->config.pin );
}

/**
  * @brief  Calculate the compare value for the selected duty.
  *
  * @param[in]  map - Object specific context handler.
  * @return uint16_t Counts of the active level.
  */
static inline uint16_t hal_ll_tim_duty_count( const hal_ll_tim_hw_specifics_map_t *map ) {
    // 0% output: no counts, 100% output: at least all counts of the period.
    float duty_counts = ( map->duty_ratio * ( float )map->max_period ) + 0.5f;
    uint32_t count = ( uint32_t )duty_counts;

    if ( count > 0xFFFFU ) {
        count = 0xFFFFU;
    }

    return ( uint16_t )count;
}

#ifdef __cplusplus
}
#endif

#endif // HAL_LL_TIM_HW_SPECIFICS_H_
// ------------------------------------------------------------------------- END
