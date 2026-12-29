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
 * @file  hal_ll_gpio_port.c
 * @brief GPIO port HAL LOW LEVEL layer implementation for the MSP432P4 family.
 */

#include "hal_ll_gpio_port.h"

/*!< @brief Array containing register base of every port. */
static const uint32_t hal_ll_gpio_port_base_arr[ PORT_COUNT ] =
{
    DIO_BASE_ADDRESS + 0x00UL,  // P1
    DIO_BASE_ADDRESS + 0x01UL,  // P2
    DIO_BASE_ADDRESS + 0x20UL,  // P3
    DIO_BASE_ADDRESS + 0x21UL,  // P4
    DIO_BASE_ADDRESS + 0x40UL,  // P5
    DIO_BASE_ADDRESS + 0x41UL,  // P6
    DIO_BASE_ADDRESS + 0x60UL,  // P7
    DIO_BASE_ADDRESS + 0x61UL,  // P8
    DIO_BASE_ADDRESS + 0x80UL,  // P9
    DIO_BASE_ADDRESS + 0x81UL,  // P10
    DIO_BASE_ADDRESS + 0x120UL  // PJ
};

static void hal_ll_gpio_config( uint32_t base, uint8_t pin_mask, uint8_t function, uint32_t config ) {
    hal_ll_gpio_base_handle_t *gpio_ptr = ( hal_ll_gpio_base_handle_t * )base;

    if ( config & GPIO_CFG_MODE_OUTPUT ) {
        gpio_ptr->ren &= ~pin_mask;
        gpio_ptr->dir |= pin_mask;
    } else {
        gpio_ptr->dir &= ~pin_mask;
        if ( config & ( GPIO_CFG_PULL_UP | GPIO_CFG_PULL_DOWN ) ) {
            if ( config & GPIO_CFG_PULL_UP ) {
                gpio_ptr->out |= pin_mask;
            } else {
                gpio_ptr->out &= ~pin_mask;
            }
            gpio_ptr->ren |= pin_mask;
        } else {
            gpio_ptr->ren &= ~pin_mask;
        }
    }

    if ( function & GPIO_AF_PRIMARY ) {
        gpio_ptr->sel0 |= pin_mask;
    } else {
        gpio_ptr->sel0 &= ~pin_mask;
    }
    if ( function & GPIO_AF_SECONDARY ) {
        gpio_ptr->sel1 |= pin_mask;
    } else {
        gpio_ptr->sel1 &= ~pin_mask;
    }
}

uint8_t hal_ll_gpio_port_index( hal_ll_pin_name_t name ) {
    return ( uint8_t )name / PORT_SIZE;
}

uint8_t hal_ll_gpio_pin_mask( hal_ll_pin_name_t name ) {
    return ( uint8_t )( 1U << ( ( uint8_t )name % PORT_SIZE ) );
}

uint32_t hal_ll_gpio_port_base( hal_ll_port_name_t name ) {
    return ( name < PORT_COUNT ) ? hal_ll_gpio_port_base_arr[ name ] : 0;
}

void hal_ll_gpio_analog_input( uint32_t *port, uint8_t pin_mask ) {
    if ( *port ) {
        hal_ll_gpio_config( *port, pin_mask, GPIO_AF_ANALOG, GPIO_CFG_MODE_INPUT );
    }
}

void hal_ll_gpio_digital_input( uint32_t *port, uint8_t pin_mask ) {
    if ( *port ) {
        hal_ll_gpio_config( *port, pin_mask, GPIO_AF_GPIO, GPIO_CFG_DIGITAL_INPUT );
    }
}

void hal_ll_gpio_digital_output( uint32_t *port, uint8_t pin_mask ) {
    if ( *port ) {
        hal_ll_gpio_config( *port, pin_mask, GPIO_AF_GPIO, GPIO_CFG_DIGITAL_OUTPUT );
    }
}

void hal_ll_gpio_module_struct_init( module_struct const *module, bool state ) {
    uint8_t index = 0;
    uint8_t name;
    uint8_t function;
    uint32_t base;

    while ( module->pins[ index ] != GPIO_MODULE_STRUCT_END ) {
        name = ( uint8_t )( module->pins[ index ] & GPIO_PIN_NAME_MASK );
        function = ( uint8_t )( ( module->pins[ index ] >> GPIO_AF_OFFSET ) & GPIO_AF_MASK );
        base = hal_ll_gpio_port_base( hal_ll_gpio_port_index( name ) );

        if ( base ) {
            if ( state ) {
                hal_ll_gpio_config( base, hal_ll_gpio_pin_mask( name ), function, module->configs[ index ] );
            } else {
                hal_ll_gpio_config( base, hal_ll_gpio_pin_mask( name ), GPIO_AF_GPIO, GPIO_CFG_DIGITAL_INPUT );
            }
        }
        index++;
    }
}
// ------------------------------------------------------------------------- END
