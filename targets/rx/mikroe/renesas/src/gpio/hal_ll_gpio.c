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
 * @file  hal_ll_gpio.c
 * @brief GPIO HAL LOW LEVEL layer implementation.
 */

#include "msdk_config.h"
#if (MSDK_LEGACY_CMAKE_BUILD == 1) || ((MSDK_MCU_VENDOR_RENESAS_RX == 1)) /* MSDK_SOURCE_GUARD */

#include "hal_ll_gpio_port.h"

/*******************************************************************************
 *
 */
void hal_ll_gpio_configure_pin(hal_ll_gpio_pin_t *pin, hal_ll_pin_name_t name, hal_ll_gpio_direction_t direction) {
    pin->base = ( hal_ll_gpio_base_t )hal_ll_gpio_port_base( ( hal_ll_port_name_t )hal_ll_gpio_port_index( name ) );
    pin->mask = ( hal_ll_gpio_mask_t )hal_ll_gpio_pin_mask( name );

    if ( HAL_LL_GPIO_DIGITAL_OUTPUT == direction ) {
        hal_ll_gpio_digital_output( ( uint32_t * )pin->base, ( uint16_t )pin->mask );
    } else {
        hal_ll_gpio_digital_input( ( uint32_t * )pin->base, ( uint16_t )pin->mask );
    }
}

/*******************************************************************************
 *
 */
#if !defined(FLATTEN_ME) || (FLATTEN_ME_LEVEL < FLATTEN_ME_LEVEL_LOW)
uint8_t hal_ll_gpio_read_pin_input(hal_ll_gpio_pin_t *pin) {
    hal_ll_gpio_base_handle_t *hal_ll_gpio_reg = ( hal_ll_gpio_base_handle_t * )pin->base;

    if ( NULL == hal_ll_gpio_reg ) {
        return 0;
    }

    return ( 0 != ( hal_ll_gpio_reg->pidr & pin->mask ) ) ? 1 : 0;
}
#endif

/*******************************************************************************
 *
 */
#if !defined(FLATTEN_ME) || (FLATTEN_ME_LEVEL < FLATTEN_ME_LEVEL_LOW)
uint8_t hal_ll_gpio_read_pin_output(hal_ll_gpio_pin_t *pin) {
    hal_ll_gpio_base_handle_t *hal_ll_gpio_reg = ( hal_ll_gpio_base_handle_t * )pin->base;

    if ( NULL == hal_ll_gpio_reg ) {
        return 0;
    }

    return ( 0 != ( hal_ll_gpio_reg->podr & pin->mask ) ) ? 1 : 0;
}
#endif

/*******************************************************************************
 *
 */
#if !defined(FLATTEN_ME) || (FLATTEN_ME_LEVEL < FLATTEN_ME_LEVEL_LOW)
void hal_ll_gpio_write_pin_output(hal_ll_gpio_pin_t *pin, uint8_t value) {
    hal_ll_gpio_base_handle_t *hal_ll_gpio_reg = ( hal_ll_gpio_base_handle_t * )pin->base;

    if ( NULL == hal_ll_gpio_reg ) {
        return;
    }

    if ( 0 != value ) {
        hal_ll_gpio_reg->podr |= ( uint8_t )pin->mask;
    } else {
        hal_ll_gpio_reg->podr &= ( uint8_t )~pin->mask;
    }
}
#endif

/*******************************************************************************
 *
 */
#if !defined(FLATTEN_ME) || (FLATTEN_ME_LEVEL < FLATTEN_ME_LEVEL_LOW)
void hal_ll_gpio_toggle_pin_output(hal_ll_gpio_pin_t *pin) {
    hal_ll_gpio_base_handle_t *hal_ll_gpio_reg = ( hal_ll_gpio_base_handle_t * )pin->base;

    if ( NULL == hal_ll_gpio_reg ) {
        return;
    }

    hal_ll_gpio_reg->podr ^= ( uint8_t )pin->mask;
}
#endif

/*******************************************************************************
 *
 */
#if !defined(FLATTEN_ME) || (FLATTEN_ME_LEVEL < FLATTEN_ME_LEVEL_LOW)
void hal_ll_gpio_set_pin_output(hal_ll_gpio_pin_t *pin) {
    hal_ll_gpio_write_pin_output( pin, 1 );
}
#endif

/*******************************************************************************
 *
 */
#if !defined(FLATTEN_ME) || (FLATTEN_ME_LEVEL < FLATTEN_ME_LEVEL_LOW)
void hal_ll_gpio_clear_pin_output(hal_ll_gpio_pin_t *pin) {
    hal_ll_gpio_write_pin_output( pin, 0 );
}
#endif

/*******************************************************************************
 *
 */
void hal_ll_gpio_configure_port(hal_ll_gpio_port_t *port, hal_ll_port_name_t name,
                                hal_ll_gpio_mask_t mask, hal_ll_gpio_direction_t direction) {
    port->base = ( hal_ll_gpio_base_t )hal_ll_gpio_port_base( name );
    port->mask = mask;

    if ( HAL_LL_GPIO_DIGITAL_OUTPUT == direction ) {
        hal_ll_gpio_digital_output( ( uint32_t * )port->base, ( uint16_t )mask );
    } else {
        hal_ll_gpio_digital_input( ( uint32_t * )port->base, ( uint16_t )mask );
    }
}

/*******************************************************************************
 *
 */
#if !defined(FLATTEN_ME) || (FLATTEN_ME_LEVEL < FLATTEN_ME_LEVEL_LOW)
hal_ll_port_size_t hal_ll_gpio_read_port_input(hal_ll_gpio_port_t *port) {
    hal_ll_gpio_base_handle_t *hal_ll_gpio_reg = ( hal_ll_gpio_base_handle_t * )port->base;

    if ( NULL == hal_ll_gpio_reg ) {
        return 0;
    }

    return ( hal_ll_port_size_t )( hal_ll_gpio_reg->pidr & port->mask );
}
#endif

/*******************************************************************************
 *
 */
#if !defined(FLATTEN_ME) || (FLATTEN_ME_LEVEL < FLATTEN_ME_LEVEL_LOW)
hal_ll_port_size_t hal_ll_gpio_read_port_output(hal_ll_gpio_port_t *port) {
    hal_ll_gpio_base_handle_t *hal_ll_gpio_reg = ( hal_ll_gpio_base_handle_t * )port->base;

    if ( NULL == hal_ll_gpio_reg ) {
        return 0;
    }

    return ( hal_ll_port_size_t )( hal_ll_gpio_reg->podr & port->mask );
}
#endif

/*******************************************************************************
 *
 */
#if !defined(FLATTEN_ME) || (FLATTEN_ME_LEVEL < FLATTEN_ME_LEVEL_LOW)
void hal_ll_gpio_write_port_output(hal_ll_gpio_port_t *port, hal_ll_port_size_t value) {
    hal_ll_gpio_base_handle_t *hal_ll_gpio_reg = ( hal_ll_gpio_base_handle_t * )port->base;

    if ( NULL == hal_ll_gpio_reg ) {
        return;
    }

    // Update only the masked pins; the rest of the port keeps its current output state.
    hal_ll_gpio_reg->podr = ( uint8_t )( ( hal_ll_gpio_reg->podr & ~port->mask ) | ( port->mask & value ) );
}
#endif

// ------------------------------------------------------------------------- END
#endif /* MSDK_SOURCE_GUARD */
