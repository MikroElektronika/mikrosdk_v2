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
 * @file  hal_ll_tau.h
 * @brief API for TAU sub-implementation of TIM module.
 */

#ifndef HAL_LL_TAU_H_
#define HAL_LL_TAU_H_

#include "hal_ll_tim_hw_specifics.h"

#ifdef __cplusplus
extern "C"{
#endif

/**
  * @brief  Enable or disable the clock of TAU0.
  *
  * The clock is only stopped if no TAU0 channel is running.
  *
  * @param[in]  hal_ll_state - True(enable clock)/False(disable clock).
  * @return None
  */
void hal_ll_tau_set_clock( bool hal_ll_state );

/**
  * @brief  Initialize a TAU output on the hardware level.
  *
  * PWM function procedure. The master channel runs in interval timer mode
  * and sets the period, the output channel runs in one-count mode, is started
  * by the master and sets the duty. The master is an even channel which is not
  * used as an output. Outputs which got the same master have the same period,
  * the last selected frequency applies to all of them and each keeps its duty.
  * Outputs which are active stay active.
  *
  * @param[in]  map - Object specific context handler.
  * @return uint32_t Counts per PWM period.
  */
uint32_t hal_ll_tau_hw_init( hal_ll_tim_hw_specifics_map_t *map );

/**
  * @brief  Write the duty of an output.
  *
  * @param[in]  map - Object specific context handler.
  * @return None
  */
void hal_ll_tau_write_duty( const hal_ll_tim_hw_specifics_map_t *map );

/**
  * @brief  Start an output.
  *
  * @param[in]  map - Object specific context handler.
  * @return None
  */
void hal_ll_tau_start( const hal_ll_tim_hw_specifics_map_t *map );

/**
  * @brief  Stop an output at low level.
  *
  * The channels are stopped if no other output with the same master is active.
  *
  * @param[in]  map - Object specific context handler.
  * @return None
  */
void hal_ll_tau_stop( const hal_ll_tim_hw_specifics_map_t *map );

/**
  * @brief  Stop an output and its channel.
  *
  * @param[in]  map - Object specific context handler.
  * @return None
  */
void hal_ll_tau_release( const hal_ll_tim_hw_specifics_map_t *map );

#ifdef __cplusplus
}
#endif

#endif // HAL_LL_TAU_H_
// ------------------------------------------------------------------------- END
