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
 * @brief GPIO HAL LOW LEVEL ported layer implementation.
 */

#include "hal_ll_gpio_port.h"

/*!< @brief Get pin number within the port, port has up to 32 pins. */
#define hal_ll_gpio_port_get_pin_index(_name) ( ( uint32_t )( _name ) % ( uint32_t )PORT_SIZE )
/*!< @brief Get port number. */
#define hal_ll_gpio_port_get_port_index(_name) ( ( uint32_t )( _name ) / ( uint32_t )PORT_SIZE )

/*!< @brief Px_yy_MODE_REG bits. */
#define HAL_LL_GPIO_MODE_PULL_UP        (0x00000100U) // PUPD = 1, input with pull-up.
#define HAL_LL_GPIO_MODE_OPEN_DRAIN     (0x00000400U) // PPOD = 1, open drain.
#define HAL_LL_GPIO_MODE_FUNCTION_MASK  (0x0000003FU) // PID, pin function.
#define HAL_LL_GPIO_FUNCTION_ADC        (45U)         // PID of the analog function.

/*!< @brief Port 1 pads have their own supplies, VDDIO for P1_00-P1_05 and VUSB for P1_06 and P1_07. */
#define HAL_LL_GPIO_PAD_PORT            (1U)          // Port with separately supplied pads.
#define HAL_LL_GPIO_PAD_FIRST_USB_PIN   (6U)          // First pin which is supplied from VUSB.
#define HAL_LL_GPIO_PAD_VDDIO_ENABLE    (0x00004000U) // POWER_CTRL_REG, EN_HSGND.
#define HAL_LL_GPIO_PAD_VUSB_ENABLE     (0x00008000U) // POWER_CTRL_REG, EN_HSGNDUSB.
#define HAL_LL_GPIO_PAD_VDDIO_OK        (0x00000080U) // ANA_STATUS_REG, HSGND_OK.
#define HAL_LL_GPIO_PAD_VUSB_OK         (0x00000100U) // ANA_STATUS_REG, HSGND_USB_OK.
#define HAL_LL_GPIO_PAD_TIMEOUT         (10000U)      // Status never comes if the supply isn't connected.

/*!< @brief GPIO PORT base addresses. */
static const uint32_t hal_ll_gpio_port_base_arr[] = {
    #ifdef __PORT_0_CN
    GPIO_PORT0_BASE,
    #else
    0,
    #endif
    #ifdef __PORT_1_CN
    GPIO_PORT1_BASE,
    #else
    0,
    #endif
    #ifdef __PORT_2_CN
    GPIO_PORT2_BASE
    #else
    0
    #endif
};

/*!< @brief Addresses of the first pin mode register of every port. */
static const uint32_t hal_ll_gpio_mode_base_arr[] = {
    GPIO_PORT0_MODE_BASE,
    GPIO_PORT1_MODE_BASE,
    GPIO_PORT2_MODE_BASE
};

/*!< @brief Number of pins of every port. */
static const uint8_t hal_ll_gpio_pin_count_arr[] = { 32U, 8U, 7U };

// ---------------------------------------------- PRIVATE FUNCTION DECLARATIONS

/**
  * @brief  Take port 1 pads out of reset, pins read 0 and can't be driven before it.
  * @param  name - Pin name, pins of other ports are ignored.
  * @return none
  */
static void hal_ll_gpio_enable_pad( hal_ll_pin_name_t name );

/**
  * @brief  Write pin mode register.
  * @param  name - Pin name.
  * @param  mode - Mode register value.
  * @return none
  */
static void hal_ll_gpio_write_mode( hal_ll_pin_name_t name, uint32_t mode );

/**
  * @brief  Configure all pins of a mask.
  * @param  port     - Pointer to the port base address.
  * @param  pin_mask - Pins which are configured.
  * @param  mode     - Mode register value.
  * @return none
  */
static void hal_ll_gpio_config( const uint32_t *port, hal_ll_gpio_mask_t pin_mask, uint32_t mode );

/**
  * @brief  Convert GPIO_CFG_* values into the mode register value.
  * @param  config - Pin settings.
  * @return uint32_t Mode register value without the pin function.
  */
static uint32_t hal_ll_gpio_config_to_mode( uint32_t config );

// ------------------------------------------------ PUBLIC FUNCTION DEFINITIONS
uint8_t hal_ll_gpio_port_index( hal_ll_pin_name_t name ) {
    return ( uint8_t )hal_ll_gpio_port_get_port_index( name );
}

hal_ll_gpio_mask_t hal_ll_gpio_pin_mask( hal_ll_pin_name_t name ) {
    return ( hal_ll_gpio_mask_t )1U << hal_ll_gpio_port_get_pin_index( name );
}

uint32_t hal_ll_gpio_port_base( hal_ll_port_name_t name ) {
    if ( name >= ( sizeof( hal_ll_gpio_port_base_arr ) / sizeof( hal_ll_gpio_port_base_arr[ 0 ] ) ) ) {
        return 0;
    }

    return hal_ll_gpio_port_base_arr[ name ];
}

uint32_t hal_ll_gpio_port_mode_address( hal_ll_pin_name_t name ) {
    uint32_t port_index = hal_ll_gpio_port_get_port_index( name );
    uint32_t pin_index = hal_ll_gpio_port_get_pin_index( name );

    if ( ( port_index >= sizeof( hal_ll_gpio_pin_count_arr ) ) || ( pin_index >= hal_ll_gpio_pin_count_arr[ port_index ] ) ) {
        return 0;
    }

    return hal_ll_gpio_mode_base_arr[ port_index ] + ( pin_index * sizeof( uint32_t ) );
}

void hal_ll_gpio_analog_input( const uint32_t *port, hal_ll_gpio_mask_t pin_mask ) {
    hal_ll_gpio_config( port, pin_mask, HAL_LL_GPIO_FUNCTION_ADC );
}

void hal_ll_gpio_digital_input( const uint32_t *port, hal_ll_gpio_mask_t pin_mask ) {
    hal_ll_gpio_config( port, pin_mask, GPIO_MODE_INPUT );
}

void hal_ll_gpio_digital_output( const uint32_t *port, hal_ll_gpio_mask_t pin_mask ) {
    hal_ll_gpio_config( port, pin_mask, GPIO_MODE_OUTPUT );
}

void hal_ll_gpio_module_struct_init( module_struct const *module, bool state ) {
    for ( uint8_t i = 0; ( uint32_t )GPIO_MODULE_STRUCT_END != module->pins[ i ]; i++ ) {
        hal_ll_pin_name_t pin = ( hal_ll_pin_name_t )( module->pins[ i ] & GPIO_PIN_NAME_MASK );
        uint32_t mode = GPIO_MODE_INPUT;

        // Pin of a closed module becomes a plain input.
        if ( state ) {
            mode = hal_ll_gpio_config_to_mode( module->configs[ i ] ) |
                   ( ( ( module->pins[ i ] & GPIO_AF_MASK ) >> GPIO_AF_OFFSET ) & HAL_LL_GPIO_MODE_FUNCTION_MASK );
        }

        hal_ll_gpio_write_mode( pin, mode );
    }
}

// ----------------------------------------------- PRIVATE FUNCTION DEFINITIONS
static void hal_ll_gpio_enable_pad( hal_ll_pin_name_t name ) {
    volatile uint32_t *power_ctrl = ( volatile uint32_t * )HAL_LL_PMU_POWER_CTRL_REG_ADDR;
    const volatile uint32_t *ana_status = ( const volatile uint32_t * )HAL_LL_PMU_ANA_STATUS_REG_ADDR;

    if ( HAL_LL_GPIO_PAD_PORT == hal_ll_gpio_port_get_port_index( name ) ) {
        bool is_usb_pad = hal_ll_gpio_port_get_pin_index( name ) >= HAL_LL_GPIO_PAD_FIRST_USB_PIN;
        uint32_t enable_mask = is_usb_pad ? HAL_LL_GPIO_PAD_VUSB_ENABLE : HAL_LL_GPIO_PAD_VDDIO_ENABLE;
        uint32_t status_mask = is_usb_pad ? HAL_LL_GPIO_PAD_VUSB_OK : HAL_LL_GPIO_PAD_VDDIO_OK;

        if ( 0U == ( *power_ctrl & enable_mask ) ) {
            uint32_t timeout = HAL_LL_GPIO_PAD_TIMEOUT;

            *power_ctrl |= enable_mask;
            while ( ( 0U == ( *ana_status & status_mask ) ) && ( 0U != timeout ) ) {
                timeout--;
            }
        }
    }
}

static void hal_ll_gpio_write_mode( hal_ll_pin_name_t name, uint32_t mode ) {
    uint32_t address = hal_ll_gpio_port_mode_address( name );

    if ( 0U != address ) {
        hal_ll_gpio_enable_pad( name );
        *( volatile uint32_t * )address = mode;
    }
}

static void hal_ll_gpio_config( const uint32_t *port, hal_ll_gpio_mask_t pin_mask, uint32_t mode ) {
    // Data registers of ports follow each other.
    uint32_t first_pin = ( ( *port - GPIO_PORT0_BASE ) / sizeof( uint32_t ) ) * PORT_SIZE;

    for ( uint8_t pin_index = 0; pin_index < ( uint8_t )PORT_SIZE; pin_index++ ) {
        if ( 0U != ( pin_mask & ( ( hal_ll_gpio_mask_t )1U << pin_index ) ) ) {
            hal_ll_gpio_write_mode( ( hal_ll_pin_name_t )( first_pin + pin_index ), mode );
        }
    }
}

static uint32_t hal_ll_gpio_config_to_mode( uint32_t config ) {
    uint32_t mode = GPIO_MODE_INPUT;

    if ( 0U != ( config & GPIO_CFG_PORT_DIRECTION_OUTPUT ) ) {
        mode = GPIO_MODE_OUTPUT;
    } else if ( 0U != ( config & GPIO_CFG_PORT_PULL_UP_ENABLE ) ) {
        mode = HAL_LL_GPIO_MODE_PULL_UP;
    } else {
        // Input without a resistor.
    }

    if ( 0U != ( config & GPIO_CFG_NMOS_OPEN_DRAIN_ENABLE ) ) {
        mode |= HAL_LL_GPIO_MODE_OPEN_DRAIN;
    }

    return mode;
}

// ------------------------------------------------------------------------- END
