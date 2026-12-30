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
 * @file  hal_ll_tkb.h
 * @brief API for timer KB sub-implementation of TIM module.
 */

#ifndef HAL_LL_TKB_H_
#define HAL_LL_TKB_H_

#include "hal_ll_tim_hw_specifics.h"

#ifdef __cplusplus
extern "C"{
#endif

/**
  * @brief  Enable timer KB clock.
  *
  * The clock is only stopped if no other timer KB output is in use.
  *
  * @param  map - Object specific context handler.
  * @param  hal_ll_state - True(enable clock)/False(disable clock).
  * @return None
  */
void hal_ll_tkb_set_clock( const hal_ll_tim_hw_specifics_map_t *map, bool hal_ll_state );

/**
  * @brief  Initialize one timer KB output in standalone PWM mode.
  *
  * Both outputs of one timer have the same period, so the
  * last selected frequency applies to both, and each keeps its duty.
  *
  * @param  map - Object specific context handler.
  * @return uint32_t - Counts per PWM period.
  */
uint32_t hal_ll_tkb_hw_init( hal_ll_tim_hw_specifics_map_t *map );

/**
  * @brief  Write the duty of one output.
  *
  * While the timer counts, the new value is used from the next period.
  *
  * @param  map - Object specific context handler.
  * @return none
  */
void hal_ll_tkb_write_duty( const hal_ll_tim_hw_specifics_map_t *map );

/**
  * @brief  Start one timer KB output.
  *
  * @param  map - Object specific context handler.
  * @return none
  */
void hal_ll_tkb_start( const hal_ll_tim_hw_specifics_map_t *map );

/**
  * @brief  Stop one timer KB output at low level.
  *
  * The timer itself is stopped if the other output is not active.
  *
  * @param  map - Object specific context handler.
  * @return none
  */
void hal_ll_tkb_stop( const hal_ll_tim_hw_specifics_map_t *map );

#ifdef __cplusplus
}
#endif

#endif // HAL_LL_TKB_H_
// ------------------------------------------------------------------------- END
