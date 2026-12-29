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
 * @brief GPIO port HAL LOW LEVEL layer implementation.
 */

#include "hal_ll_gpio_port.h"

// Output registers of all pins, 32 pins in each of them.
#define HAL_LL_GPIO_OUTPUT_OFFSET        (0x280UL)
#define HAL_LL_GPIO_CONTROL_SIZE         (4)

#define HAL_LL_GPIO_INTERRUPT_DISABLED   (0x040UL)
// Output level is taken from the output register and not from the pin control register.
#define HAL_LL_GPIO_OUTPUT_GROUP         (0x400UL)
#define HAL_LL_GPIO_MUX_OFFSET           (12)

/*!< @brief Pins which exist in every port. GPIO131 is not included, because it is the reset pin of the MCU. */
static const uint8_t hal_ll_gpio_available_pins[ PORT_COUNT ] = {
    0xFF, 0xFF, 0xFF, 0x7F, 0xFF, 0xFF, 0xFF, 0x00, // GPIO00x - GPIO07x
    0xFF, 0xFF, 0xFF, 0x7D, 0xFF, 0xFF, 0x3F, 0x00, // GPIO10x - GPIO17x
    0x5F, 0x03                                      // GPIO20x - GPIO21x
};

static void hal_ll_gpio_config_pin( hal_ll_pin_name_t name, uint8_t function, uint32_t config ) {
    *( volatile uint32_t * )hal_ll_gpio_pin_control( name ) = HAL_LL_GPIO_INTERRUPT_DISABLED | HAL_LL_GPIO_OUTPUT_GROUP |
                                                              ( ( uint32_t )function << HAL_LL_GPIO_MUX_OFFSET ) |
                                                              ( config & GPIO_CFG_MASK );
}

static void hal_ll_gpio_config( uint32_t base, uint8_t pin_mask, uint8_t function, uint32_t config ) {
    uint8_t name = ( uint8_t )( ( base - GPIO_BASE_ADDRESS - HAL_LL_GPIO_OUTPUT_OFFSET ) * PORT_SIZE );

    pin_mask &= hal_ll_gpio_available_pins[ hal_ll_gpio_port_index( name ) ];
    while ( pin_mask ) {
        if ( pin_mask & 1 ) {
            hal_ll_gpio_config_pin( name, function, config );
        }
        pin_mask >>= 1;
        name++;
    }
}

uint8_t hal_ll_gpio_port_index( hal_ll_pin_name_t name ) {
    return ( uint8_t )name / PORT_SIZE;
}

uint8_t hal_ll_gpio_pin_mask( hal_ll_pin_name_t name ) {
    return ( uint8_t )( 1U << ( ( uint8_t )name % PORT_SIZE ) );
}

uint32_t hal_ll_gpio_port_base( hal_ll_port_name_t name ) {
    return ( name < PORT_COUNT ) ? ( GPIO_BASE_ADDRESS + HAL_LL_GPIO_OUTPUT_OFFSET + name ) : 0;
}

uint32_t hal_ll_gpio_pin_control( hal_ll_pin_name_t name ) {
    return GPIO_BASE_ADDRESS + ( uint32_t )name * HAL_LL_GPIO_CONTROL_SIZE;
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

    while ( module->pins[ index ] != GPIO_MODULE_STRUCT_END ) {
        name = ( uint8_t )( module->pins[ index ] & GPIO_PIN_NAME_MASK );
        function = ( uint8_t )( ( module->pins[ index ] >> GPIO_AF_OFFSET ) & GPIO_AF_MASK );

        if ( hal_ll_gpio_port_index( name ) < PORT_COUNT ) {
            if ( state ) {
                hal_ll_gpio_config_pin( name, function, module->configs[ index ] );
            } else {
                hal_ll_gpio_config_pin( name, GPIO_AF_GPIO, GPIO_CFG_DIGITAL_INPUT );
            }
        }
        index++;
    }
}
// ------------------------------------------------------------------------- END
