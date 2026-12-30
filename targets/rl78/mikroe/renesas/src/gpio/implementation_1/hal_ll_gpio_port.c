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

#define hal_ll_gpio_port_get_pin_index(__index) ( ( uint8_t )( __index ) & 0x0FU )

#define hal_ll_gpio_port_get_port_index(__index) ( ( uint8_t )( ( __index ) & 0xF0U ) >> 4U )

#define GPIO_ALT_FUNC_MASK (0xFF00)

/* P/PM offsets, anchored at GPIO_PORTx_BASE (that port's P register addr). */
#define HAL_LL_GPIO_P_OFFSET       ( 0x00UL )
#define HAL_LL_GPIO_PM_OFFSET      ( 0x20UL )

/* PMCAn and PDIDISn are one byte per port index, HAL_LL_GPIO_PMCA_BASE,
 * HAL_LL_GPIO_PMCA_MASKS, HAL_LL_GPIO_PDIDIS_BASE and HAL_LL_GPIO_PDIDIS_PORTS
 * come from mcu_reg_addresses.h. Unimplemented PMCA bits must be kept at
 * their reset value (1), hence the masks. */
static const uint8_t hal_ll_gpio_pmca_masks[] = HAL_LL_GPIO_PMCA_MASKS;

#ifdef HAL_LL_GPIO_PFSEG0_ADDR
/* LCD port function registers. PFSEG0 bits 0-3 are
 * PFCOM0-3 (P90-P93), PFSEGz lives in PFSEG(1 + z / 8) bit (z % 8). Most of
 * these reset to 1, i.e. the pin is an LCD output with digital I/O disabled.
 * LCD input switch control register ISCLCD resets to 0, i.e.
 * P85-P87 and P125-P127 are LCD pins with digital input disabled. */
#define HAL_LL_ISCLCD_ISCCAP       ( 0x01U )
#define HAL_LL_ISCLCD_ISCVL1       ( 0x02U )
#define HAL_LL_ISCLCD_ISCVL2       ( 0x04U )
#define HAL_LL_ISCLCD_ISCVL3       ( 0x08U )
#define HAL_LL_ISCLCD_ISCVL4       ( 0x10U )
#endif

/* Port 13 has no PM register (P130 output only, P137 input only). */
#define HAL_LL_GPIO_PORT_13_INDEX  ( 13U )

#define HAL_LL_GPIO_PORT_INDEX_MAX ( sizeof( hal_ll_gpio_port_base_arr ) / sizeof( hal_ll_gpio_port_base_arr[ 0 ] ) )

#ifdef HAL_LL_GPIO_PFSEG0_ADDR
/*!< @brief Pins of a port that have a PFSEGz bit, PFSEGz = seg_offset + pin. */
typedef struct {
    uint8_t pin_mask;
    uint8_t seg_offset;
} hal_ll_gpio_seg_map_t;

/*!< @brief PFSEG mapping per port index. */
static const hal_ll_gpio_seg_map_t hal_ll_gpio_seg_map[] =
{
    { 0xFF, 43 }, /* P00-P07 -> SEG43-SEG50 */
    { 0xFF, 35 }, /* P10-P17 -> SEG35-SEG42 */
    { 0xFC, 27 }, /* P22-P27 -> SEG29-SEG34 */
    { 0x3F, 20 }, /* P30-P35 -> SEG20-SEG25 */
    { 0xC0, 20 }, /* P46-P47 -> SEG26-SEG27 */
    { 0xFF,  4 }, /* P50-P57 -> SEG4-SEG11 */
    { 0x00,  0 },
    { 0xFF, 12 }, /* P70-P77 -> SEG12-SEG19 */
    { 0x00,  0 },
    { 0xF0,  0 }, /* P94-P97 -> SEG0-SEG3 (P90-P93 use PFCOM0-3) */
    { 0x00,  0 },
    { 0x00,  0 },
    { 0x00,  0 },
    { 0x01, 28 }, /* P130 -> SEG28 */
    { 0x3E, 50 }  /* P141-P145 -> SEG51-SEG55 */
};
#endif

static inline hal_ll_base_addr_t hal_ll_gpio_analog_ctrl_base( uint8_t port_index, uint8_t *implemented ) {
    if ( ( sizeof( hal_ll_gpio_pmca_masks ) > port_index ) && ( 0U != hal_ll_gpio_pmca_masks[ port_index ] ) ) {
        *implemented = hal_ll_gpio_pmca_masks[ port_index ];
        return HAL_LL_GPIO_PMCA_BASE + port_index;
    }

    *implemented = 0;
    return 0;
}

static inline hal_ll_base_addr_t hal_ll_gpio_pdidis_reg( uint8_t port_index ) {
    if ( 0U != ( HAL_LL_GPIO_PDIDIS_PORTS & ( 1UL << port_index ) ) ) {
        return HAL_LL_GPIO_PDIDIS_BASE + port_index;
    }

    return 0;
}

/*!< @brief GPIO PORT array */
static const uint32_t hal_ll_gpio_port_base_arr[] =
{
    #ifdef GPIO_PORT_0
    GPIO_PORT0_BASE,
    #else
    0,
    #endif
    #ifdef GPIO_PORT_1
    GPIO_PORT1_BASE,
    #else
    0,
    #endif
    #ifdef GPIO_PORT_2
    GPIO_PORT2_BASE,
    #else
    0,
    #endif
    #ifdef GPIO_PORT_3
    GPIO_PORT3_BASE,
    #else
    0,
    #endif
    #ifdef GPIO_PORT_4
    GPIO_PORT4_BASE,
    #else
    0,
    #endif
    #ifdef GPIO_PORT_5
    GPIO_PORT5_BASE,
    #else
    0,
    #endif
    #ifdef GPIO_PORT_6
    GPIO_PORT6_BASE,
    #else
    0,
    #endif
    #ifdef GPIO_PORT_7
    GPIO_PORT7_BASE,
    #else
    0,
    #endif
    #ifdef GPIO_PORT_8
    GPIO_PORT8_BASE,
    #else
    0,
    #endif
    #ifdef GPIO_PORT_9
    GPIO_PORT9_BASE,
    #else
    0,
    #endif
    #ifdef GPIO_PORT_10
    GPIO_PORT10_BASE,
    #else
    0,
    #endif
    #ifdef GPIO_PORT_11
    GPIO_PORT11_BASE,
    #else
    0,
    #endif
    #ifdef GPIO_PORT_12
    GPIO_PORT12_BASE,
    #else
    0,
    #endif
    #ifdef GPIO_PORT_13
    GPIO_PORT13_BASE,
    #else
    0,
    #endif
    #ifdef GPIO_PORT_14
    GPIO_PORT14_BASE,
    #else
    0,
    #endif
};

// ---------------------------------------------- PRIVATE FUNCTION DECLARATIONS

/**
  * @brief  Configure port pins
  * @param  port     - port base address
  *         pin_mask - desired pin
  *         config   - pin settings
  * @return none
  */
static void hal_ll_gpio_config( uint32_t *port, uint16_t pin_mask, uint32_t config );

/**
  * @brief  Configure port pins alternate
  *         functions
  * @param  module_pin - desired pin
  *         config     - pin settings
  * @return none
  */
static void hal_ll_gpio_config_pin_alternate_enable( uint32_t module_pin, uint32_t module_config, bool state );

/**
  * @brief  Retrieve the index of the
  *         provided pin
  * @param  hal_ll_pin_name_t - pin
  * @return uint8_t - the index of the pin
  */
static uint8_t hal_ll_gpio_pin_index( hal_ll_pin_name_t name );

#ifdef HAL_LL_GPIO_PFSEG0_ADDR
/**
  * @brief  Enable or disable the digital buffers of pins shared with LCD functions.
  * @details PFSEGx/PFCOMy reset to 1 and ISCLCD to 0, leaving most pins in
  *          "digital input invalid" state.
  * @param  port_index - port index
  *         mask       - pins within the port
  *         digital    - true for digital I/O, false to restore the reset
  *                      state (required for analog input)
  * @return none
  */
static void hal_ll_gpio_set_digital_mode( uint8_t port_index, uint8_t mask, bool digital );
#else
/* No LCD port functions, every pin keeps its digital buffer. */
static inline void hal_ll_gpio_set_digital_mode( uint8_t port_index, uint8_t mask, bool digital ) {
    ( void )port_index;
    ( void )mask;
    ( void )digital;
}
#endif

// ------------------------------------------------ PUBLIC FUNCTION DEFINITIONS

uint8_t hal_ll_gpio_port_index( hal_ll_pin_name_t name ) {
    return hal_ll_gpio_port_get_port_index( name );
}

uint16_t hal_ll_gpio_pin_mask( hal_ll_pin_name_t name ) {
    uint16_t ret;
    ret = ( 1UL << hal_ll_gpio_pin_index( name ) );
    return ret;
}

uint32_t hal_ll_gpio_port_base( hal_ll_port_name_t name ) {
    if ( HAL_LL_GPIO_PORT_INDEX_MAX > name ) {
        return hal_ll_gpio_port_base_arr[ name ];
    }

    return 0;
}

void hal_ll_gpio_analog_input( uint32_t *port, uint16_t pin_mask ) {
    hal_ll_gpio_config( port, pin_mask, GPIO_CFG_ANALOG_INPUT );
}

void hal_ll_gpio_digital_input( uint32_t *port, uint16_t pin_mask ) {
    hal_ll_gpio_config( port, pin_mask, GPIO_CFG_DIGITAL_INPUT );
}

void hal_ll_gpio_digital_output( uint32_t *port, uint16_t pin_mask ) {
    hal_ll_gpio_config( port, pin_mask, GPIO_CFG_DIGITAL_OUTPUT );
}

void hal_ll_gpio_module_struct_init( module_struct const *module, bool state ) {
    int32_t index = 0;

    while ( module->pins[ index ] != GPIO_MODULE_STRUCT_END )
    {
        hal_ll_gpio_config_pin_alternate_enable( module->pins[ index ], module->configs[ index ], state );

        index++;
    }
}

// ------------------------------------------------ STATIC FUNCTION DEFINITIONS

static uint8_t hal_ll_gpio_pin_index( hal_ll_pin_name_t name ) {
    return hal_ll_gpio_port_get_pin_index( name );
}

static uint8_t hal_ll_gpio_get_port_number(uint32_t base_addr)
{
    for (uint8_t i = 0; i < HAL_LL_GPIO_PORT_INDEX_MAX; i++) {
        if (hal_ll_gpio_port_base_arr[i] == base_addr) {
            return i; // Port number.
        }
    }
    return 0xFF; // Not found.
}

#ifdef HAL_LL_GPIO_PFSEG0_ADDR
static void hal_ll_gpio_set_digital_mode( uint8_t port_index, uint8_t mask, bool digital ) {
    uint8_t iscl = 0;

    // P90-P93 -> PFCOM0-PFCOM3.
    if ( 9U == port_index ) {
        if ( !digital ) {
            set_reg_bits( ( uint8_t * ) HAL_LL_GPIO_PFSEG0_ADDR, mask & 0x0FU );
        } else {
            clear_reg_bits( ( uint8_t * ) HAL_LL_GPIO_PFSEG0_ADDR, mask & 0x0FU );
        }
    }

    if ( ( sizeof( hal_ll_gpio_seg_map ) / sizeof( hal_ll_gpio_seg_map[ 0 ] ) ) > port_index ) {
        for ( uint8_t pin = 0; pin < 8U; pin++ ) {
            if ( 0U == ( mask & hal_ll_gpio_seg_map[ port_index ].pin_mask & ( 1U << pin ) ) ) {
                continue;
            }

            hal_ll_base_addr_t seg = ( hal_ll_base_addr_t ) hal_ll_gpio_seg_map[ port_index ].seg_offset + pin;
            hal_ll_base_addr_t reg = ( hal_ll_base_addr_t ) HAL_LL_GPIO_PFSEG1_ADDR + ( seg >> 3U );

            if ( !digital ) {
                set_reg_bit( ( uint8_t * ) reg, seg & 0x07U );
            } else {
                clear_reg_bit( ( uint8_t * ) reg, seg & 0x07U );
            }
        }
    }

    // VL1-VL4, CAPL, CAPH pins: ISCLCD bit = 1 enables the digital input buffer.
    if ( 8U == port_index ) {
        if ( 0U != ( mask & 0x20U ) ) {
            iscl |= HAL_LL_ISCLCD_ISCVL4;
        }
        if ( 0U != ( mask & 0x40U ) ) {
            iscl |= HAL_LL_ISCLCD_ISCVL2;
        }
        if ( 0U != ( mask & 0x80U ) ) {
            iscl |= HAL_LL_ISCLCD_ISCVL1;
        }
    } else if ( 12U == port_index ) {
        if ( 0U != ( mask & 0x20U ) ) {
            iscl |= HAL_LL_ISCLCD_ISCVL3;
        }
        if ( 0U != ( mask & 0xC0U ) ) {
            iscl |= HAL_LL_ISCLCD_ISCCAP;
        }
    } else {
        // Other ports have no ISCLCD bits.
    }

    if ( 0U != iscl ) {
        if ( !digital ) {
            clear_reg_bits( ( uint8_t * ) HAL_LL_GPIO_ISCLCD_ADDR, iscl );
        } else {
            set_reg_bits( ( uint8_t * ) HAL_LL_GPIO_ISCLCD_ADDR, iscl );
        }
    }
}
#endif

static void hal_ll_gpio_config( uint32_t *port, uint16_t pin_mask, uint32_t config ) {
    hal_ll_base_addr_t port_addr = ( hal_ll_base_addr_t ) port;
    uint8_t mask = ( uint8_t ) pin_mask;
    uint8_t port_index;
    uint8_t analog_implemented;
    hal_ll_base_addr_t analog_reg;
    hal_ll_base_addr_t pdidis_reg;

    if ( NULL == port ) {
        return;
    }

    port_index = hal_ll_gpio_get_port_number( ( uint32_t ) port_addr );
    if ( HAL_LL_GPIO_PORT_INDEX_MAX <= port_index ) {
        return;
    }

    analog_reg = hal_ll_gpio_analog_ctrl_base( port_index, &analog_implemented );
    pdidis_reg = hal_ll_gpio_pdidis_reg( port_index );

    switch ( config ) {
        case GPIO_CFG_DIGITAL_INPUT:
            if ( 0U != analog_reg ) {
                clear_reg_bits( ( uint8_t * ) analog_reg, mask & analog_implemented );
            }
            hal_ll_gpio_set_digital_mode( port_index, mask, true );
            if ( HAL_LL_GPIO_PORT_13_INDEX != port_index ) {
                set_reg_bits( ( uint8_t * ) ( port_addr + HAL_LL_GPIO_PM_OFFSET ), mask );
            }
            if ( 0U != pdidis_reg ) {
                clear_reg_bits( ( uint8_t * ) pdidis_reg, mask );
            }
            break;

        case GPIO_CFG_DIGITAL_OUTPUT:
            if ( 0U != analog_reg ) {
                clear_reg_bits( ( uint8_t * ) analog_reg, mask & analog_implemented );
            }
            hal_ll_gpio_set_digital_mode( port_index, mask, true );
            /* Output latch has no defined reset value we can rely on across
             * every pin - force it low here so "configured as output"
             * always starts from a known, deterministic level instead of
             * whatever P happened to already contain. */
            clear_reg_bits( ( uint8_t * ) ( port_addr + HAL_LL_GPIO_P_OFFSET ), mask );
            if ( HAL_LL_GPIO_PORT_13_INDEX != port_index ) {
                clear_reg_bits( ( uint8_t * ) ( port_addr + HAL_LL_GPIO_PM_OFFSET ), mask );
            }
            if ( 0U != pdidis_reg ) {
                clear_reg_bits( ( uint8_t * ) pdidis_reg, mask );
            }
            break;

        case GPIO_CFG_ANALOG_INPUT:
            /* Only pins with a PMCAmn bit have an analog function. Analog
             * requires PMCAmn = 1, PFSEGz = 1 (where the pin has one) and
             * PMmn = 1. */
            if ( 0U == analog_reg ) {
                break;
            }
            mask &= analog_implemented;
            set_reg_bits( ( uint8_t * ) ( port_addr + HAL_LL_GPIO_PM_OFFSET ), mask );
            set_reg_bits( ( uint8_t * ) analog_reg, mask );
            hal_ll_gpio_set_digital_mode( port_index, mask, false );
            break;

        default:
            break;
    }
}

static void hal_ll_gpio_config_pin_alternate_enable( uint32_t module_pin, uint32_t module_config, bool state ) {
    uint8_t pin_index;
    hal_ll_pin_name_t pin_name;
    hal_ll_port_name_t port_name;
    hal_ll_base_addr_t port_addr;

    pin_name = ( hal_ll_pin_name_t ) module_pin;
    pin_index = hal_ll_gpio_pin_index( pin_name );
    port_name = hal_ll_gpio_port_index( pin_name );

    port_addr = ( hal_ll_base_addr_t ) hal_ll_gpio_port_base( port_name );

    if ( false == state ) {
        return;
    }

    hal_ll_gpio_config( ( uint32_t * ) port_addr, ( uint16_t ) ( ( uint16_t ) 1U << pin_index ), module_config );
}

// ------------------------------------------------------------------------- END
