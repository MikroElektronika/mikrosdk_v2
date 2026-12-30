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
 * @file  hal_ll_sau_i2c.c
 * @brief SAU sub-implementation of the I2C module (simplified I2C).
 */

#include "hal_ll_sau_i2c.h"
#include "hal_ll_gpio.h"
#include "hal_ll_core_port.h"
#include "delays.h"
#include "mcu.h"

// ------------------------------------------------------------- PRIVATE MACROS
/*!< @brief SMRmn and SCRmn values. */
#define HAL_LL_SAU_I2C_SMR_IIC          ( 0x0024U ) // Simplified I2C mode, transfer end interrupt.
#define HAL_LL_SAU_I2C_SCR_IIC          ( 0x0017U ) // MSB first, 8 bits and one bit for ACK.

/*!< @brief SSRmn bit of a byte which is not acknowledged. */
#define HAL_LL_SAU_I2C_SSR_NACK         ( 1U )

/*!< @brief SDRmn[15:9] transfer clock divider, simplified I2C allows 1..127. */
#define HAL_LL_SAU_I2C_DIV_MIN          ( 2U )
#define HAL_LL_SAU_I2C_DIV_MAX          ( 128U )

/*!< @brief Shortest low level of SCL in nanoseconds. Duty is always 50%, so it limits the bit rate. */
#define HAL_LL_SAU_I2C_LOW_NS_100K      ( 4700U )
#define HAL_LL_SAU_I2C_LOW_NS_400K      ( 1300U )
#define HAL_LL_SAU_I2C_LOW_NS_1M        ( 500U )

/*!< @brief PMn is this far from Pn. */
#define HAL_LL_SAU_I2C_PM_OFFSET        ( 0x20UL )

// ---------------------------------------------- PRIVATE FUNCTION DECLARATIONS
/**
  * @brief  Drive or release SCL and SDA.
  *
  * Pins are only outputs during a transfer, so the levels of
  * the bus can be read from them between transfers.
  *
  * @param[in]  *map  - Object specific context handler.
  * @param[in]  drive - true makes the pins outputs, false makes them inputs.
  * @return None
  */
static void hal_ll_sau_i2c_drive_pins( const hal_ll_i2c_hw_specifics_map_t *map, bool drive );

/**
  * @brief  Read the level of a pin.
  *
  * @param[in]  pin - Pin name, configured as an input.
  * @return bool true for a high level.
  */
static bool hal_ll_sau_i2c_pin_is_high( hal_ll_pin_name_t pin );

/**
  * @brief  Wait for the setup and hold times of start and stop conditions.
  *
  * @param[in]  *map - Object specific context handler.
  * @return None
  */
static void hal_ll_sau_i2c_delay( const hal_ll_i2c_hw_specifics_map_t *map );

/**
  * @brief  Calculate the transfer clock divider.
  *
  * Prescaler is shared by two channels, it is not changed while
  * the other one is running.
  *
  * @param[in]  *map - Object specific context handler.
  * @param[out] *prs - SPSm prescaler value.
  * @return uint16_t SDRmn[15:9] value.
  */
static uint16_t hal_ll_sau_i2c_get_divider( const hal_ll_i2c_hw_specifics_map_t *map, uint8_t *prs );

/**
  * @brief  Generate a start or a restart condition and send the address.
  *
  * @param[in]  *map      - Object specific context handler.
  * @param[in]  direction - HAL_LL_I2C_DIRECTION_WRITE or HAL_LL_I2C_DIRECTION_READ.
  * @param[in]  restart   - true if the bus is kept from the previous transfer.
  * @return hal_ll_err_t Module specific values.
  */
static hal_ll_err_t hal_ll_sau_i2c_start( hal_ll_i2c_hw_specifics_map_t *map, uint8_t direction, bool restart );

/**
  * @brief  Generate a stop condition and release the bus.
  *
  * @param[in]  *map - Object specific context handler.
  * @return None
  */
static void hal_ll_sau_i2c_stop( const hal_ll_i2c_hw_specifics_map_t *map );

/**
  * @brief  Transfer one byte.
  *
  * @param[in]  *map - Object specific context handler.
  * @param[in]  data - Byte to send, 0xFF for reception.
  * @return bool true if the transfer is completed, false on timeout.
  */
static bool hal_ll_sau_i2c_transfer( hal_ll_i2c_hw_specifics_map_t *map, uint8_t data );

// ------------------------------------------------ PUBLIC FUNCTION DEFINITIONS
void hal_ll_sau_i2c_init( hal_ll_i2c_hw_specifics_map_t *map ) {
    volatile hal_ll_sau_base_handle_t *hal_ll_hw_reg = hal_ll_sau_get_base_struct( map->ctrl_base );
    uint8_t channel = map->sau_channel;
    uint16_t divider;
    uint8_t prs;

    // Polled operation, only the request flag is used.
    hal_ll_core_port_write_bit( hal_ll_sau_reg8( map->mk_reg ), map->int_bit, true );

    // SPSm, SMRmn, SCRmn and SDRmn[15:9] may only be written while SEmn = 0.
    hal_ll_sau_i2c_clear_regs( map );
    clear_reg_bit( &hal_ll_hw_reg->sol, channel );

    divider = hal_ll_sau_i2c_get_divider( map, &prs );

    hal_ll_sau_set_prescaler( map->ctrl_base, channel, prs );

    write_reg( &hal_ll_hw_reg->smr[ channel ], ( ( uint16_t )hal_ll_sau_cks( channel ) << HAL_LL_SAU_SMR_CKS ) | HAL_LL_SAU_I2C_SMR_IIC );
    write_reg( &hal_ll_hw_reg->scr[ channel ], HAL_LL_SAU_SCR_TXE | HAL_LL_SAU_I2C_SCR_IIC );
    write_reg( hal_ll_sau_reg16( map->base ), ( uint16_t )( divider << HAL_LL_SAU_SDR_DIV_SHIFT ) );
}

void hal_ll_sau_i2c_clear_regs( const hal_ll_i2c_hw_specifics_map_t *map ) {
    volatile hal_ll_sau_base_handle_t *hal_ll_hw_reg = hal_ll_sau_get_base_struct( map->ctrl_base );
    uint8_t channel = map->sau_channel;

    write_reg( &hal_ll_hw_reg->st, ( uint16_t )1U << channel );
    clear_reg_bit( &hal_ll_hw_reg->soe, channel );

    // Both outputs idle high.
    set_reg_bits( &hal_ll_hw_reg->so, ( ( uint16_t )1U << channel ) | ( ( uint16_t )1U << hal_ll_sau_cko( channel ) ) );

    write_reg( &hal_ll_hw_reg->smr[ channel ], HAL_LL_SAU_SMR_RESET );
    write_reg( &hal_ll_hw_reg->scr[ channel ], HAL_LL_SAU_SCR_RESET );
    write_reg( hal_ll_sau_reg16( map->base ), 0U );
    write_reg( &hal_ll_hw_reg->sir[ channel ], HAL_LL_SAU_SSR_ERR_MASK );
}

hal_ll_err_t hal_ll_sau_i2c_write_bare_metal( hal_ll_i2c_hw_specifics_map_t *map, const uint8_t *write_data_buf,
                                              size_t len_write_data, hal_ll_i2c_master_end_mode_t mode ) {
    const volatile hal_ll_sau_base_handle_t *hal_ll_hw_reg = hal_ll_sau_get_base_struct( map->ctrl_base );
    uint8_t channel = map->sau_channel;
    hal_ll_err_t status = hal_ll_sau_i2c_start( map, HAL_LL_I2C_DIRECTION_WRITE, false );

    // The bus is not taken, there is nothing to stop.
    if ( ( hal_ll_err_t )HAL_LL_I2C_MASTER_TIMEOUT_WAIT_IDLE == status ) {
        return status;
    }

    for ( size_t i = 0; ( i < len_write_data ) && ( ( hal_ll_err_t )HAL_LL_I2C_MASTER_SUCCESS == status ); i++ ) {
        if ( !hal_ll_sau_i2c_transfer( map, write_data_buf[i] ) ) {
            status = HAL_LL_I2C_MASTER_TIMEOUT_WRITE;
        } else if ( 0U != check_reg_bit( &hal_ll_hw_reg->ssr[ channel ], HAL_LL_SAU_I2C_SSR_NACK ) ) {
            status = HAL_LL_I2C_MASTER_NACK;
        } else {
            // Byte is acknowledged.
        }
    }

    // SCL is kept low, hal_ll_sau_i2c_read_bare_metal() generates the restart.
    if ( ( HAL_LL_I2C_MASTER_WRITE_THEN_READ != mode ) || ( ( hal_ll_err_t )HAL_LL_I2C_MASTER_SUCCESS != status ) ) {
        hal_ll_sau_i2c_stop( map );
    }

    return status;
}

hal_ll_err_t hal_ll_sau_i2c_read_bare_metal( hal_ll_i2c_hw_specifics_map_t *map, uint8_t *read_data_buf,
                                             size_t len_read_data, hal_ll_i2c_master_end_mode_t mode ) {
    volatile hal_ll_sau_base_handle_t *hal_ll_hw_reg = hal_ll_sau_get_base_struct( map->ctrl_base );
    uint8_t channel = map->sau_channel;
    hal_ll_err_t status = hal_ll_sau_i2c_start( map, HAL_LL_I2C_DIRECTION_READ, ( HAL_LL_I2C_MASTER_WRITE_THEN_READ == mode ) );

    // The bus is not taken, there is nothing to stop.
    if ( ( hal_ll_err_t )HAL_LL_I2C_MASTER_TIMEOUT_WAIT_IDLE == status ) {
        return status;
    }

    // SCRmn may only be written while the channel is stopped.
    write_reg( &hal_ll_hw_reg->st, ( uint16_t )1U << channel );
    write_reg( &hal_ll_hw_reg->scr[ channel ], HAL_LL_SAU_SCR_RXE | HAL_LL_SAU_I2C_SCR_IIC );
    write_reg( &hal_ll_hw_reg->ss, ( uint16_t )1U << channel );

    for ( size_t i = 0; ( i < len_read_data ) && ( ( hal_ll_err_t )HAL_LL_I2C_MASTER_SUCCESS == status ); i++ ) {
        if ( i == ( len_read_data - 1U ) ) {
            // Without serial output the last byte is not acknowledged.
            clear_reg_bit( &hal_ll_hw_reg->soe, channel );
        }

        if ( hal_ll_sau_i2c_transfer( map, 0xFFU ) ) {
            read_data_buf[i] = read_reg( hal_ll_sau_reg8( map->base ) );
        } else {
            status = HAL_LL_I2C_MASTER_TIMEOUT_READ;
        }
    }

    hal_ll_sau_i2c_stop( map );

    return status;
}

// ----------------------------------------------- PRIVATE FUNCTION DEFINITIONS
static void hal_ll_sau_i2c_drive_pins( const hal_ll_i2c_hw_specifics_map_t *map, bool drive ) {
    hal_ll_pin_name_t pins[2];

    pins[0] = map->pins.pin_scl.pin_name;
    pins[1] = map->pins.pin_sda.pin_name;

    for ( uint8_t i = 0; i < 2U; i++ ) {
        hal_ll_base_addr_t port = hal_ll_gpio_port_base( hal_ll_gpio_port_index( pins[i] ) );
        uint8_t mask = ( uint8_t )hal_ll_gpio_pin_mask( pins[i] );

        if ( drive ) {
            // SCLr and SDAr are the port latch ANDed with the serial output, so the latch must be high.
            set_reg_bits( hal_ll_sau_reg8( port ), mask );
            clear_reg_bits( hal_ll_sau_reg8( port + HAL_LL_SAU_I2C_PM_OFFSET ), mask );
        } else {
            set_reg_bits( hal_ll_sau_reg8( port + HAL_LL_SAU_I2C_PM_OFFSET ), mask );
        }
    }
}

static bool hal_ll_sau_i2c_pin_is_high( hal_ll_pin_name_t pin ) {
    const volatile uint8_t *port = hal_ll_sau_reg8( hal_ll_gpio_port_base( hal_ll_gpio_port_index( pin ) ) );

    return ( 0U != read_reg_bits( port, ( uint8_t )hal_ll_gpio_pin_mask( pin ) ) );
}

static void hal_ll_sau_i2c_delay( const hal_ll_i2c_hw_specifics_map_t *map ) {
    if ( HAL_LL_I2C_MASTER_SPEED_100K >= map->speed ) {
        Delay_5us();
    } else {
        Delay_1us();
    }
}

static uint16_t hal_ll_sau_i2c_get_divider( const hal_ll_i2c_hw_specifics_map_t *map, uint8_t *prs ) {
    bool prs_locked = hal_ll_sau_is_prescaler_locked( map->ctrl_base, map->sau_channel );
    uint32_t low_ns = HAL_LL_SAU_I2C_LOW_NS_1M;
    uint32_t div;

    if ( HAL_LL_I2C_MASTER_SPEED_100K >= map->speed ) {
        low_ns = HAL_LL_SAU_I2C_LOW_NS_100K;
    } else if ( HAL_LL_I2C_MASTER_SPEED_400K >= map->speed ) {
        low_ns = HAL_LL_SAU_I2C_LOW_NS_400K;
    } else {
        // Fast mode plus.
    }

    *prs = prs_locked ? hal_ll_sau_get_prescaler( map->ctrl_base, map->sau_channel ) : 0U;

    // Clock is fMCK / (SDRmn[15:9] + 1) / 2. Both dividers are rounded up, so the bus is never faster than requested.
    do {
        uint32_t fmck = HAL_LL_SAU_FCLK_HZ >> *prs;
        uint32_t low_div = ( ( ( fmck / 1000U ) * low_ns ) + 999999U ) / 1000000U;

        div = ( fmck + ( 2U * map->speed ) - 1U ) / ( 2U * map->speed );
        if ( div < low_div ) {
            div = low_div;
        }

        if ( ( div <= HAL_LL_SAU_I2C_DIV_MAX ) || prs_locked ) {
            break;
        }
        ( *prs )++;
    } while ( *prs < HAL_LL_SAU_PRS_MAX );

    if ( div > HAL_LL_SAU_I2C_DIV_MAX ) {
        div = HAL_LL_SAU_I2C_DIV_MAX;
    } else if ( div < HAL_LL_SAU_I2C_DIV_MIN ) {
        div = HAL_LL_SAU_I2C_DIV_MIN;
    } else {
        // Divider is within the range.
    }

    return ( uint16_t )( div - 1U );
}

static bool hal_ll_sau_i2c_transfer( hal_ll_i2c_hw_specifics_map_t *map, uint8_t data ) {
    volatile uint8_t *if_reg = hal_ll_sau_reg8( map->if_reg );
    uint16_t time_counter = map->timeout;

    hal_ll_core_port_write_bit( if_reg, map->int_bit, false );
    write_reg( hal_ll_sau_reg8( map->base ), data );

    while ( 0U == check_reg_bit( if_reg, map->int_bit ) ) {
        if ( 0U != map->timeout ) {
            if ( !time_counter-- ) {
                return false;
            }
        }
    }

    hal_ll_core_port_write_bit( if_reg, map->int_bit, false );

    return true;
}

static hal_ll_err_t hal_ll_sau_i2c_start( hal_ll_i2c_hw_specifics_map_t *map, uint8_t direction, bool restart ) {
    volatile hal_ll_sau_base_handle_t *hal_ll_hw_reg = hal_ll_sau_get_base_struct( map->ctrl_base );
    uint8_t channel = map->sau_channel;
    uint8_t cko = hal_ll_sau_cko( channel );
    uint16_t time_counter = map->timeout;

    if ( restart ) {
        // SCL is low, release SDA and then SCL.
        write_reg( &hal_ll_hw_reg->st, ( uint16_t )1U << channel );
        clear_reg_bit( &hal_ll_hw_reg->soe, channel );
        set_reg_bit( &hal_ll_hw_reg->so, channel );
        hal_ll_sau_i2c_delay( map );
        set_reg_bit( &hal_ll_hw_reg->so, cko );
        hal_ll_sau_i2c_delay( map );
    } else {
        // Pins are inputs, wait until both lines are released.
        while ( !hal_ll_sau_i2c_pin_is_high( map->pins.pin_scl.pin_name ) || !hal_ll_sau_i2c_pin_is_high( map->pins.pin_sda.pin_name ) ) {
            if ( 0U != map->timeout ) {
                if ( !time_counter-- ) {
                    return HAL_LL_I2C_MASTER_TIMEOUT_WAIT_IDLE;
                }
            }
        }
        hal_ll_sau_i2c_drive_pins( map, true );
    }

    // SDA falls while SCL is high.
    clear_reg_bit( &hal_ll_hw_reg->so, channel );
    hal_ll_sau_i2c_delay( map );
    clear_reg_bit( &hal_ll_hw_reg->so, cko );

    write_reg( &hal_ll_hw_reg->scr[ channel ], HAL_LL_SAU_SCR_TXE | HAL_LL_SAU_I2C_SCR_IIC );
    write_reg( &hal_ll_hw_reg->sir[ channel ], HAL_LL_SAU_SSR_ERR_MASK );
    set_reg_bit( &hal_ll_hw_reg->soe, channel );
    write_reg( &hal_ll_hw_reg->ss, ( uint16_t )1U << channel );

    if ( !hal_ll_sau_i2c_transfer( map, ( uint8_t )( ( uint8_t )( map->address << 1U ) | direction ) ) ) {
        return HAL_LL_I2C_MASTER_TIMEOUT_START;
    }

    if ( 0U != check_reg_bit( &hal_ll_hw_reg->ssr[ channel ], HAL_LL_SAU_I2C_SSR_NACK ) ) {
        return HAL_LL_I2C_MASTER_NACK;
    }

    return HAL_LL_I2C_MASTER_SUCCESS;
}

static void hal_ll_sau_i2c_stop( const hal_ll_i2c_hw_specifics_map_t *map ) {
    volatile hal_ll_sau_base_handle_t *hal_ll_hw_reg = hal_ll_sau_get_base_struct( map->ctrl_base );
    uint8_t channel = map->sau_channel;

    // SDA rises while SCL is high.
    write_reg( &hal_ll_hw_reg->st, ( uint16_t )1U << channel );
    clear_reg_bit( &hal_ll_hw_reg->soe, channel );
    clear_reg_bit( &hal_ll_hw_reg->so, channel );
    hal_ll_sau_i2c_delay( map );
    set_reg_bit( &hal_ll_hw_reg->so, hal_ll_sau_cko( channel ) );
    hal_ll_sau_i2c_delay( map );
    set_reg_bit( &hal_ll_hw_reg->so, channel );

    // Bus has to be free for a while before the next start condition.
    hal_ll_sau_i2c_delay( map );
    hal_ll_sau_i2c_drive_pins( map, false );
}

// ------------------------------------------------------------------------- END
