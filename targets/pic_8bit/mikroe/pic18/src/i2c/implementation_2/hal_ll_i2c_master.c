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
 * @file  hal_ll_i2c_master.c
 * @brief I2C master HAL LOW LEVEL layer implementation.
 */

#include "hal_ll_pps.h"
#include "hal_ll_gpio.h"
#include "hal_ll_odcon_map.h"
#include "hal_ll_i2c_master.h"
#include "hal_ll_i2c_pin_map.h"
#include "delays.h"

#ifdef __XC8__
#if FSR_APPROACH
#include "mcu.h"
#endif
#endif

/*!< @brief Local handle list */
static volatile hal_ll_i2c_master_handle_register_t hal_ll_module_state[I2C_MODULE_COUNT] =
                                                                        { (handle_t *)NULL, (handle_t *)NULL, false };

// ------------------------------------------------------------- PRIVATE MACROS
/*!< @brief Helper macro for getting hal_ll_module_state address */
#define hal_ll_i2c_get_module_state_address ((hal_ll_i2c_master_handle_register_t *)*handle)
/*!< @brief Helper macro for getting module specific control register structure base address // first register address */
#define hal_ll_i2c_get_handle (hal_ll_i2c_master_handle_register_t *)hal_ll_i2c_get_module_state_address->hal_ll_i2c_master_handle
/*!< @brief Helper macro for getting module specific control register structure */
#define hal_ll_i2c_get_base_struct(_handle) ((const hal_ll_i2c_base_handle_t *)_handle)
/*!< @brief Helper macro for getting module specific base address directly from HAL layer handle */
#define hal_ll_i2c_get_base_from_hal_handle ((hal_ll_i2c_hw_specifics_map_t *)((hal_ll_i2c_master_handle_register_t *)\
                                            (((hal_ll_i2c_master_handle_register_t *)(handle))->hal_ll_i2c_master_handle)) \
                                            ->hal_ll_i2c_master_handle)->base

/*!< @brief Macros used for pin/port manipulation */
#define hal_ll_pin(port_name) (port_name & HAL_LL_NIBBLE_LOW_8BIT)
#define hal_ll_port(port_name) ((port_name & HAL_LL_NIBBLE_HIGH_8BIT) >> 4)

/*!< @brief Default I2C bit-rate if no speed is set */
#define HAL_LL_I2C_MASTER_SPEED_100K 100000UL

/*!< @brief Other possible I2C bit-rate */
#define HAL_LL_I2C_MASTER_SPEED_400K 400000UL
#define HAL_LL_I2C_MASTER_SPEED_1M   1000000UL

/*!< @brief Macros defining register addresses and masks */
#define HAL_LL_I2C_MASTER_MFINTOSC_CLK_SOURCE (0x3)
#define HAL_LL_I2C_MASTER_CLKR_CLK_SOURCE (0x4)
#define HAL_LL_I2C_MASTER_CLEAR_CONDITION_BITS_MASK ((1U << HAL_LL_I2C_MASTER_PCIE_BIT) | \
                                                    (1U << HAL_LL_I2C_MASTER_RSCIE_BIT) | \
                                                    (1U << HAL_LL_I2C_MASTER_SCIE_BIT))
#define HAL_LL_I2C_MASTER_START_RESTART_BITS_MASK   ((1U << HAL_LL_I2C_MASTER_RSCIE_BIT) | \
                                                    (1U << HAL_LL_I2C_MASTER_SCIE_BIT))
#define HAL_LL_I2C_MASTER_ERROR_FLAGS_MASK          ((1U << HAL_LL_I2C_MASTER_BUS_TIMEOUT_BIT) | \
                                                    (1U << HAL_LL_I2C_MASTER_BUS_COLLISION_BIT) | \
                                                    (1U << HAL_LL_I2C_MASTER_NACK_DETECT_BIT))

/*!< @brief Macros defining register bit location */
#define HAL_LL_I2C1_MODULE_BIT (0)
#define HAL_LL_I2C2_MODULE_BIT (1)
#define HAL_LL_OSCEN_MFOEN_BIT (5)
#define HAL_LL_OSCSTAT_MFOR_BIT (5)
#define HAL_LL_I2C_MASTER_MODE_BIT (2)
#define HAL_LL_I2C_MASTER_ACKCNT_BIT (7)
#define HAL_LL_I2C_MASTER_PCIE_BIT (2)
#define HAL_LL_I2C_MASTER_RSCIE_BIT (1)
#define HAL_LL_I2C_MASTER_SCIE_BIT (0)
#define HAL_LL_I2C_MASTER_MODULE_ENABLE_BIT (7)
#define HAL_LL_I2C_MASTER_MDR_BIT (3)
#define HAL_LL_I2C_MASTER_START_BIT (5)
#define HAL_LL_I2C_MASTER_RSEN_BIT (6)
#define HAL_LL_I2C_MASTER_TXBE_BIT (5)
#define HAL_LL_I2C_MASTER_RXBF_BIT (0)
#define HAL_LL_I2C_MASTER_STOP_FLAG_BIT (2)
#define HAL_LL_I2C_MASTER_NACK_DETECT_BIT (4)
#define HAL_LL_I2C_MASTER_BUS_COLLISION_BIT (5)
#define HAL_LL_I2C_MASTER_BUS_TIMEOUT_BIT (6)
#define HAL_LL_I2C_MASTER_CLRBF_BIT (2)
#define HAL_LL_I2C_MASTER_NACK_ENABLE_DETECT_BIT (0)
#define HAL_LL_I2C_MASTER_BFRE_BIT (7)

#define HAL_LL_OSCFRQ_64MHZ (8)
#define HAL_LL_OSCFRQ_48MHZ (7)
#define HAL_LL_OSCFRQ_32MHZ (6)
#define HAL_LL_OSCFRQ_16MHZ (5)
#define HAL_LL_OSCFRQ_12MHZ (4)
#define HAL_LL_OSCFRQ_8MHZ (3)
#define HAL_LL_OSCFRQ_4MHZ (2)
#define HAL_LL_OSCFRQ_2MHZ (1)
#define HAL_LL_OSCFRQ_1MHZ (0)

#define HAL_LL_CLKRCON_DIV_BY_64 (0x6)
#define HAL_LL_CLKRCON_DIV_BY_32 (0x5)
#define HAL_LL_CLKRCON_DIV_BY_16 (0x4)
#define HAL_LL_CLKRCON_DIV_BY_8 (0x3)
#define HAL_LL_CLKRCON_DIV_BY_4 (0x2)
#define HAL_LL_CLKRCON_DIV_BY_2 (0x1)
#define HAL_LL_CLKRCON_DIV_BY_1 (0x0)

#define HAL_LL_CLKRCLK_HFINTOSC (1)
#define HAL_LL_CLKRCON_ENABLE_BIT (7)
#define HAL_LL_OSCFRQ_MASK (0xF)

#define HAL_LL_I2C_MASTER_CON2_FME (5)

/*!< @brief Default pass count value upon reset */
#define HAL_LL_I2C_DEFAULT_PASS_COUNT 10000

/*!< @brief Pass count used while waiting for the bus to be released after an error */
#define HAL_LL_I2C_RELEASE_BUS_PASS_COUNT 10000U

// -------------------------------------------------------------- PRIVATE TYPES
/*!< @brief I2C register structure */
typedef struct
{
    hal_ll_base_addr_t i2c_con0_reg_addr;
    hal_ll_base_addr_t i2c_con1_reg_addr;
    hal_ll_base_addr_t i2c_con2_reg_addr;
    hal_ll_base_addr_t i2c_err_reg_addr;
    hal_ll_base_addr_t i2c_clk_reg_addr;
    hal_ll_base_addr_t i2c_pie_reg_addr;
    hal_ll_base_addr_t i2c_pir_reg_addr;
    hal_ll_base_addr_t i2c_stat0_reg_addr;
    hal_ll_base_addr_t i2c_stat1_reg_addr;
    hal_ll_base_addr_t i2c_cnt_reg_addr;
    hal_ll_base_addr_t i2c_adb1_reg_addr;
    hal_ll_base_addr_t i2c_rxb_reg_addr;
    hal_ll_base_addr_t i2c_txb_reg_addr;
    hal_ll_base_addr_t i2c_baud_reg_addr;
} hal_ll_i2c_base_handle_t;

/*!< @brief I2C hw specific structure */
typedef struct
{
    const hal_ll_i2c_base_handle_t *base;
    hal_ll_pin_name_t module_index;
    hal_ll_i2c_pins_t pins;
    uint32_t speed;
    uint8_t address;
    uint16_t timeout;
} hal_ll_i2c_hw_specifics_map_t;

/*!< @brief I2C hw specific module values */
typedef struct
{
    uint16_t pin_scl;
    uint16_t pin_sda;
} hal_ll_i2c_pin_id;

/*!< @brief I2C hw specific error values */
typedef enum
{
    HAL_LL_I2C_MASTER_SUCCESS = 0,
    HAL_LL_I2C_MASTER_WRONG_PINS,
    HAL_LL_I2C_MASTER_MODULE_ERROR,

    HAL_LL_I2C_MASTER_ERROR = (-1)
} hal_ll_i2c_master_err_t;

/*!< @brief I2C end mode selection values */
typedef enum
{
    HAL_LL_I2C_MASTER_END_MODE_RESTART = 0,
    HAL_LL_I2C_MASTER_END_MODE_STOP,
    HAL_LL_I2C_MASTER_WRITE_THEN_READ
} hal_ll_i2c_master_end_mode_t;

/*!< @brief I2C timeout error values */
typedef enum
{
    HAL_LL_I2C_MASTER_TIMEOUT_START = 1300,
    HAL_LL_I2C_MASTER_TIMEOUT_STOP,
    HAL_LL_I2C_MASTER_TIMEOUT_WRITE,
    HAL_LL_I2C_MASTER_TIMEOUT_READ,
    HAL_LL_I2C_MASTER_ARBITRATION_LOST,
    HAL_LL_I2C_MASTER_TIMEOUT_INIT,
    HAL_LL_I2C_MASTER_TIMEOUT_WAIT_IDLE
} hal_ll_i2c_master_timeout_t;

/**
 * @brief Enum containing predefined module standard speed values.
 *
 * Enum values:
 * HAL_LL_I2C_MASTER_SPEED_STANDARD -- Speed set at 100K
 */
typedef enum
{
    // /* TODO - Add support for additional bit-rate values
    //  * Only 100K is implemented at the moment.
    //  */
    // HAL_LL_I2C_MASTER_SPEED_STANDARD = 0
    HAL_LL_I2C_MASTER_SPEED_STANDARD = 0,
    HAL_LL_I2C_MASTER_SPEED_FULL,
    HAL_LL_I2C_MASTER_SPEED_FAST
} hal_ll_i2c_master_speed_t;

// ------------------------------------------------------------------ CONSTANTS
/*!< @brief I2C registers array */
static const hal_ll_i2c_base_handle_t hal_ll_i2c_hw_regs[ I2C_MODULE_COUNT + 1 ] =
{
    #ifdef I2C_MODULE
    { HAL_LL_I2C1CON0_ADDRESS, HAL_LL_I2C1CON1_ADDRESS, HAL_LL_I2C1CON2_ADDRESS,
      HAL_LL_I2C1ERR_ADDRESS, HAL_LL_I2C1CLK_ADDRESS, HAL_LL_I2C1PIE_ADDRESS,
      HAL_LL_I2C1PIR_ADDRESS, HAL_LL_I2C1STAT0_ADDRESS, HAL_LL_I2C1STAT1_ADDRESS,
      HAL_LL_I2C1CNT_ADDRESS, HAL_LL_I2C1ADB1_ADDRESS, HAL_LL_I2C1RXB_ADDRESS,
      HAL_LL_I2C1TXB_ADDRESS },
    #endif
    #ifdef I2C_MODULE_1
    { HAL_LL_I2C1CON0_ADDRESS, HAL_LL_I2C1CON1_ADDRESS, HAL_LL_I2C1CON2_ADDRESS,
      HAL_LL_I2C1ERR_ADDRESS, HAL_LL_I2C1CLK_ADDRESS, HAL_LL_I2C1PIE_ADDRESS,
      HAL_LL_I2C1PIR_ADDRESS, HAL_LL_I2C1STAT0_ADDRESS, HAL_LL_I2C1STAT1_ADDRESS,
      HAL_LL_I2C1CNT_ADDRESS, HAL_LL_I2C1ADB1_ADDRESS, HAL_LL_I2C1RXB_ADDRESS,
      HAL_LL_I2C1TXB_ADDRESS },
    #endif
    #ifdef I2C_MODULE_2
    { HAL_LL_I2C2CON0_ADDRESS, HAL_LL_I2C2CON1_ADDRESS, HAL_LL_I2C2CON2_ADDRESS,
      HAL_LL_I2C2ERR_ADDRESS, HAL_LL_I2C2CLK_ADDRESS, HAL_LL_I2C2PIE_ADDRESS,
      HAL_LL_I2C2PIR_ADDRESS, HAL_LL_I2C2STAT0_ADDRESS, HAL_LL_I2C2STAT1_ADDRESS,
      HAL_LL_I2C2CNT_ADDRESS, HAL_LL_I2C2ADB1_ADDRESS, HAL_LL_I2C2RXB_ADDRESS,
      HAL_LL_I2C2TXB_ADDRESS },
    #endif

    { HAL_LL_MODULE_ERROR, HAL_LL_MODULE_ERROR, HAL_LL_MODULE_ERROR, HAL_LL_MODULE_ERROR,
      HAL_LL_MODULE_ERROR, HAL_LL_MODULE_ERROR, HAL_LL_MODULE_ERROR, HAL_LL_MODULE_ERROR,
      HAL_LL_MODULE_ERROR, HAL_LL_MODULE_ERROR, HAL_LL_MODULE_ERROR, HAL_LL_MODULE_ERROR,
      HAL_LL_MODULE_ERROR }
};

// ------------------------------------------------------------------ VARIABLES
/*!< @brief I2C hardware specific info */
static hal_ll_i2c_hw_specifics_map_t hal_ll_i2c_hw_specifics_map[ I2C_MODULE_COUNT + 1 ] =
{
    #ifdef I2C_MODULE
    {&hal_ll_i2c_hw_regs[hal_ll_i2c_module_num(I2C_MODULE)], hal_ll_i2c_module_num(I2C_MODULE),
     {HAL_LL_PIN_NC,0,HAL_LL_PIN_NC,0}, HAL_LL_I2C_MASTER_SPEED_100K, 0, HAL_LL_I2C_DEFAULT_PASS_COUNT},
    #endif
    #ifdef I2C_MODULE_1
    {&hal_ll_i2c_hw_regs[hal_ll_i2c_module_num(I2C_MODULE_1)], hal_ll_i2c_module_num(I2C_MODULE_1),
     {HAL_LL_PIN_NC,0,HAL_LL_PIN_NC,0}, HAL_LL_I2C_MASTER_SPEED_100K, 0, HAL_LL_I2C_DEFAULT_PASS_COUNT},
    #endif
    #ifdef I2C_MODULE_2
    {&hal_ll_i2c_hw_regs[hal_ll_i2c_module_num(I2C_MODULE_2)], hal_ll_i2c_module_num(I2C_MODULE_2),
     {HAL_LL_PIN_NC,0,HAL_LL_PIN_NC,0}, HAL_LL_I2C_MASTER_SPEED_100K, 0, HAL_LL_I2C_DEFAULT_PASS_COUNT},
    #endif

    {&hal_ll_i2c_hw_regs[I2C_MODULE_COUNT], HAL_LL_MODULE_ERROR, {HAL_LL_PIN_NC,0,HAL_LL_PIN_NC,0}, 0, 0, 0}
};

/*!< @brief Global handle variables used in functions */
static volatile hal_ll_i2c_master_handle_register_t *low_level_handle;
static volatile hal_ll_i2c_hw_specifics_map_t *hal_ll_i2c_hw_specifics_map_local;

// ---------------------------------------------- PRIVATE FUNCTION DECLARATIONS
/**
  * @brief  Check if pins are adequate.
  *
  * Checks scl and sda pins the user has passed with pre-defined
  * pins in scl and sda maps. Take into consideration that module
  * index numbers have to be the same for both pins.
  *
  * @param[in]  scl - SCL pre-defined pin name.
  * @param[in]  sda - SDA pre-defined pin name.
  * @param[in]  *index_list - Array with SCL and SDA map index values
  *                           and module number
  *
  * @return hal_ll_pin_name_t Module index based on pins.
  *
  * Returns pre-defined module index from pin maps, if pins
  * are adequate.
  */
static hal_ll_pin_name_t hal_ll_i2c_master_check_pins( hal_ll_pin_name_t scl, hal_ll_pin_name_t sda,
                                                       hal_ll_i2c_pin_id *index_list,
                                                       hal_ll_i2c_master_handle_register_t *handle_map );

/**
  * @brief  Get local hardware specific map.
  *
  * Checks handle value and returns address of adequate
  * hal_ll_i2c_hw_specifics_map array index.
  *
  * @param[in]  handle - Object specific context handler.
  *
  * @return hal_ll_i2c_hw_specifics_map_t Map address.
  *
  * Returns pre-defined map index address based on handle value,
  * if handle is adequate.
  */
static hal_ll_i2c_hw_specifics_map_t *hal_ll_i2c_get_specifics( handle_t handle );

/**
  * @brief  Get I2C busy bit value.
  *
  * Checks I2C busy bit value and returns true if device is in operation.
  * Else returns false.
  *
  * @param[in]  hal_ll_hw_reg - Object specific context handler.
  *
  * @return bool State of register busy bit.
  */
static bool hal_ll_i2c_master_is_idle( const hal_ll_i2c_base_handle_t *hal_ll_hw_reg );

/**
  * @brief  Get adequate I2C bit-rate value.
  *
  * Returns one of pre-defined bit-rate values,
  * or the closest bit-rate based on bit_rate
  * value passed to the function.
  *
  * @param[in]  bit_rate - I2C bit rate.
  *
  * @return uint32_t Adequate bit-rate value.
  *
  * Returns adequate value to be latter written into bare metal register address.
  * Take into consideration that this returns a predefined value.
  *
  * HAL_LL_I2C_MASTER_SPEED_100K -- 100Kbit/s
  */
static uint32_t hal_ll_i2c_get_speed( uint32_t bit_rate );

/**
  * @brief  Sets module power state.
  *
  * Enables/Disables I2C peripheral module on hardware level, based on beforehand
  * set configuration and module handler.
  *
  * @param[in]  map - Object specific context handler.
  * @param[in]  hal_ll_state - True(enable clock)/False(disable clock).
  *
  * @return None
  */
static void hal_ll_i2c_master_set_module_power( hal_ll_i2c_hw_specifics_map_t *map,
                                                bool hal_ll_state );

/**
 * @brief  Sets ODCONx state.
 *
 * Sets adequate ODCONx register state.
 * I2C pins open drain setting.
 *
 * @param[in]  map - Object specific context handler.
 *
 * @return  None.
 */
static void hal_ll_i2c_hw_odcon_set( hal_ll_i2c_hw_specifics_map_t *map );

/**
 * @brief  Maps new-found module specific values.
 *
 * Maps pin names and alternate function values for
 * I2C SCL and SDA pins.
 *
 * @param[in]  module_index I2C HW module index -- 0,1,2...
 * @param[in]  *index_list  Array with SCL and SDA map index values
 *                          and module number
 *
 * @return  None
 */
static void hal_ll_i2c_master_map_pins( uint8_t module_index, hal_ll_i2c_pin_id *index_list );

/**
  * @brief  Initialize I2C module on hardware level.
  *
  * Initializes I2C module on hardware level, based on beforehand
  * set configuration and module handler.
  *
  * @param[in]  map - Object specific context handler.
  *
  * @return hal_ll_err_t Module specific values.
  *
  * Returns one of pre-defined values.
  * Take into consideration that this is hardware specific.
  */
static hal_ll_err_t hal_ll_i2c_hw_init( hal_ll_i2c_hw_specifics_map_t *map );

/**
 * @brief  Set PPS state.
 *
 * Sets adequate RPINRx and RPORx register
 * values for adequate functionality.
 * Also, sets TRISx register bit appropriately.
 *
 * @param[in]  map - Object specific context handler.
 * @param[in]  hal_ll_state - init or deinit
 *
 * @return  hal_ll_pps_err_t PPS specific value.
 * HAL_LL_PPS_SUCCESS  -- OK
 * HAL_LL_PPS_DIRECTION_ERROR -- Direction not set
 * HAL_LL_PPS_PIN_ERROR -- Wrong pin
 * HAL_LL_PPS_MODULE_ERROR -- General error
 *
 * @note PIC specific.
 */
static hal_ll_pps_err_t hal_ll_pps_set_state( hal_ll_i2c_hw_specifics_map_t *map,
                                              bool hal_ll_state );

/**
  * @brief  Full I2C module initialization procedure.
  *
  * Initializes I2C module on hardware level, based on beforehand
  * set configuration and module handler. Sets adequate pin alternate functions.
  * Initializes module clock.
  *
  * @param[in]  map - Object specific context handler.
  *
  * @return hal_ll_err_t Module specific values.
  *
  * Returns one of pre-defined values.
  * Take into consideration that this is hardware specific.
  */
static hal_ll_err_t hal_ll_i2c_init( hal_ll_i2c_hw_specifics_map_t *map );

/**
  * @brief  Speed setting for I2C module.
  *
  * Calculates and writes the register necessary for setting the desired speed
  * for I2C operation.
  *
  * @param[in]  map - Object specific context handler.
  *
  * @return None.
  */
static void hal_ll_i2c_set_baud_rate( hal_ll_i2c_hw_specifics_map_t *map );

/**
  * @brief  Generates start signal on I2C bus.
  *
  * Generates a start signal on the I2C bus.
  *
  * @param[in]  map - Object specific context handler.
  *
  * @return hal_ll_err_t Module specific values.
  *
  * Returns one of pre-defined values.
  * Take into consideration that this is hardware specific.
  */
static hal_ll_err_t hal_ll_i2c_master_start( hal_ll_i2c_hw_specifics_map_t *map );

/**
  * @brief  Generates restart signal on I2C bus.
  *
  * Generates a restart signal on the I2C bus.
  *
  * @param[in]  map - Object specific context handler.
  *
  * @return hal_ll_err_t Module specific values.
  *
  * Returns one of pre-defined values.
  * Take into consideration that this is hardware specific.
  */
static void hal_ll_i2c_master_restart( const hal_ll_i2c_base_handle_t *hal_ll_hw_reg );

/**
  * @brief  Generates stop signal on I2C bus.
  *
  * Generates a stop signal on the I2C bus.
  *
  * @param[in]  map - Object specific context handler.
  *
  * @return hal_ll_err_t Module specific values.
  *
  * Returns one of pre-defined values.
  * Take into consideration that this is hardware specific.
  */
static void hal_ll_i2c_master_stop( const hal_ll_i2c_base_handle_t *hal_ll_hw_reg );

/**
  * @brief  Clears I2C error and condition flags.
  *
  * Clears NACK, bus collision and bus timeout flags, as well as
  * start, restart and stop condition flags, so that a previous
  * transfer does not affect the following one.
  *
  * @param[in]  hal_ll_hw_reg - I2C HW register structure.
  *
  * @return None
  */
static void hal_ll_i2c_master_clear_flags( const hal_ll_i2c_base_handle_t *hal_ll_hw_reg );

/**
  * @brief  Releases the I2C bus after an error.
  *
  * Requests STOP instead of a pending restart and waits for the bus
  * to become free. If the bus is not released, I2C module is reset
  * (disabled and re-enabled). Buffers and flags are cleared.
  *
  * @param[in]  hal_ll_hw_reg - I2C HW register structure.
  *
  * @return None
  */
static void hal_ll_i2c_master_release_bus( const hal_ll_i2c_base_handle_t *hal_ll_hw_reg );

/**
  * @brief  Perform a read on the I2C bus.
  *
  * Initializes I2C module on hardware level, if not initialized beforehand
  * and continues to perform a read operation on the bus.
  *
  * @param[in]  map - Object specific context handler.
  * @param[in]  read_data_buf - Pointer to data buffer.
  * @param[in]  len_read_data - Number of data to be read.
  *
  * @return hal_ll_err_t Module specific values.
  *
  * Returns one of pre-defined values.
  * Take into consideration that this is hardware specific.
  */
static hal_ll_err_t hal_ll_i2c_master_read_bare_metal( hal_ll_i2c_hw_specifics_map_t *map,
                                                       uint8_t *read_data_buf, size_t len_read_data,
                                                       hal_ll_i2c_master_end_mode_t mode );

/**
  * @brief  Perform a write on the I2C bus.
  *
  * Initializes I2C module on hardware level, if not initialized beforehand
  * and continues to perform a write operation on the bus.
  *
  * @param[in]  map - Object specific context handler.
  * @param[in]  write_data_buf - Pointer to data buffer.
  * @param[in]  len_write_data - Number of data to be written.
  *
  * @return hal_ll_err_t Module specific values.
  *
  * Returns one of pre-defined values.
  * Take into consideration that this is hardware specific.
  */
static hal_ll_err_t hal_ll_i2c_master_write_bare_metal( hal_ll_i2c_hw_specifics_map_t *map,
                                                        uint8_t *write_data_buf, size_t len_write_data,
                                                        hal_ll_i2c_master_end_mode_t mode );

// ------------------------------------------------ PUBLIC FUNCTION DEFINITIONS
hal_ll_err_t hal_ll_i2c_master_register_handle( hal_ll_pin_name_t scl, hal_ll_pin_name_t sda,
                                                hal_ll_i2c_master_handle_register_t *handle_map,
                                                uint8_t *hal_module_id ) {

    hal_ll_i2c_pin_id index_list[I2C_MODULE_COUNT] = {HAL_LL_PIN_NC,HAL_LL_PIN_NC};
    uint8_t pin_check_result;

    if ( HAL_LL_PIN_NC == (pin_check_result = hal_ll_i2c_master_check_pins( scl, sda, index_list, handle_map )) ) {
        return HAL_LL_I2C_MASTER_WRONG_PINS;
    };

    if ( (hal_ll_i2c_hw_specifics_map[pin_check_result].pins.pin_scl.pin_name != scl) ||
         (hal_ll_i2c_hw_specifics_map[pin_check_result].pins.pin_sda.pin_name != sda) )
    {
        // Used only for chips which have I2C PPS pins
        #if HAL_LL_I2C_PPS_ENABLED == true
        // Clear previous module pps
        if ( hal_ll_pps_set_state( &hal_ll_i2c_hw_specifics_map[ pin_check_result ], false ) !=
             HAL_LL_I2C_MASTER_SUCCESS )
            return HAL_LL_I2C_MASTER_WRONG_PINS;
        #endif

        // Map new pins
        hal_ll_i2c_master_map_pins( pin_check_result, index_list );

        // Used only for chips which have I2C PPS pins
        #if HAL_LL_I2C_PPS_ENABLED == true
        // Set mapped pps
        if ( hal_ll_pps_set_state( &hal_ll_i2c_hw_specifics_map[ pin_check_result ], true ) !=
             HAL_LL_I2C_MASTER_SUCCESS )
            return HAL_LL_I2C_MASTER_WRONG_PINS;
        #endif

        handle_map[pin_check_result].init_ll_state = false;
    }

    *hal_module_id = pin_check_result;

    hal_ll_module_state[pin_check_result].hal_ll_i2c_master_handle =
                        (handle_t *)&hal_ll_i2c_hw_specifics_map[pin_check_result].base;

    handle_map[pin_check_result].hal_ll_i2c_master_handle =
                        (handle_t *)&hal_ll_module_state[pin_check_result].hal_ll_i2c_master_handle;

    return HAL_LL_I2C_MASTER_SUCCESS;
}

hal_ll_err_t hal_ll_module_configure_i2c( handle_t *handle ) {
    hal_ll_i2c_hw_specifics_map_local =
                hal_ll_i2c_get_specifics(hal_ll_i2c_get_module_state_address);
    hal_ll_i2c_master_handle_register_t *hal_handle =
                (hal_ll_i2c_master_handle_register_t *)*handle;
    uint8_t pin_check_result = hal_ll_i2c_hw_specifics_map_local->module_index;

    hal_ll_i2c_init( hal_ll_i2c_hw_specifics_map_local );

    hal_ll_module_state[pin_check_result].hal_ll_i2c_master_handle =
                        (handle_t *)&hal_ll_i2c_hw_specifics_map[pin_check_result].base;
    hal_ll_module_state[pin_check_result].init_ll_state = true;
    hal_handle->init_ll_state = true;

    return HAL_LL_I2C_MASTER_SUCCESS;
}

hal_ll_err_t hal_ll_i2c_master_set_speed( handle_t *handle, uint32_t speed ) {
    low_level_handle = hal_ll_i2c_get_handle;
    hal_ll_i2c_hw_specifics_map_local = hal_ll_i2c_get_specifics(hal_ll_i2c_get_module_state_address);

    low_level_handle->init_ll_state = false;

    hal_ll_i2c_hw_specifics_map_local->speed = hal_ll_i2c_get_speed( speed );

    hal_ll_i2c_init( hal_ll_i2c_hw_specifics_map_local );

    low_level_handle->init_ll_state = true;

    return hal_ll_i2c_hw_specifics_map_local->speed;
}

void hal_ll_i2c_master_set_timeout( handle_t *handle, uint16_t timeout ) {
    low_level_handle = hal_ll_i2c_get_handle;
    hal_ll_i2c_hw_specifics_map_local = hal_ll_i2c_get_specifics(hal_ll_i2c_get_module_state_address);

    hal_ll_i2c_hw_specifics_map_local->timeout = timeout;
}

void hal_ll_i2c_master_set_slave_address( handle_t *handle, uint8_t addr ) {
    low_level_handle = hal_ll_i2c_get_handle;
    hal_ll_i2c_hw_specifics_map_local = hal_ll_i2c_get_specifics(hal_ll_i2c_get_module_state_address);

    hal_ll_i2c_hw_specifics_map_local->address = addr;
}

hal_ll_err_t hal_ll_i2c_master_read( handle_t *handle, uint8_t *read_data_buf, size_t len_read_data ) {
    low_level_handle = hal_ll_i2c_get_handle;
    hal_ll_i2c_hw_specifics_map_local = hal_ll_i2c_get_specifics(hal_ll_i2c_get_module_state_address);

    return hal_ll_i2c_master_read_bare_metal( hal_ll_i2c_hw_specifics_map_local,
                                              read_data_buf, len_read_data,
                                              HAL_LL_I2C_MASTER_END_MODE_STOP );
}

hal_ll_err_t hal_ll_i2c_master_write( handle_t *handle, uint8_t *write_data_buf,
                                      size_t len_write_data ) {
    low_level_handle = hal_ll_i2c_get_handle;
    hal_ll_i2c_hw_specifics_map_local =
                    hal_ll_i2c_get_specifics(hal_ll_i2c_get_module_state_address);

    return hal_ll_i2c_master_write_bare_metal( hal_ll_i2c_hw_specifics_map_local,
                                               write_data_buf, len_write_data,
                                               HAL_LL_I2C_MASTER_END_MODE_STOP );
}

hal_ll_err_t hal_ll_i2c_master_write_then_read( handle_t *handle, uint8_t *write_data_buf,
                                                size_t len_write_data, uint8_t *read_data_buf,
                                                size_t len_read_data ) {
    low_level_handle = hal_ll_i2c_get_handle;
    hal_ll_i2c_hw_specifics_map_local = hal_ll_i2c_get_specifics(hal_ll_i2c_get_module_state_address);

    if( hal_ll_i2c_master_write_bare_metal( hal_ll_i2c_hw_specifics_map_local,
                                            write_data_buf, len_write_data,
                                            HAL_LL_I2C_MASTER_WRITE_THEN_READ ) != HAL_LL_I2C_MASTER_SUCCESS ) {
        return HAL_LL_I2C_MASTER_TIMEOUT_WRITE;
    }

    /**
     * @note Wait for drivers to set-up
     * correctly.
     **/
    #ifdef __TFT_RESISTIVE_TSC2003__
    Delay_22us();
    #endif

    if( hal_ll_i2c_master_read_bare_metal( hal_ll_i2c_hw_specifics_map_local,
                                           read_data_buf, len_read_data,
                                           HAL_LL_I2C_MASTER_WRITE_THEN_READ ) != HAL_LL_I2C_MASTER_SUCCESS ) {
        return HAL_LL_I2C_MASTER_TIMEOUT_READ;
    }

    return HAL_LL_I2C_MASTER_SUCCESS;
}

void hal_ll_i2c_master_close( handle_t *handle ) {
    low_level_handle = hal_ll_i2c_get_handle;
    hal_ll_i2c_hw_specifics_map_local = hal_ll_i2c_get_specifics(hal_ll_i2c_get_module_state_address);

    if( low_level_handle->hal_ll_i2c_master_handle != NULL ) {
        // Used only for chips which have I2C PPS pins
        #if HAL_LL_I2C_PPS_ENABLED == true
        hal_ll_i2c_master_set_module_power(hal_ll_i2c_hw_specifics_map_local, true);
        hal_ll_pps_set_state(hal_ll_i2c_hw_specifics_map_local, false);
        #endif
        hal_ll_i2c_master_set_module_power(hal_ll_i2c_hw_specifics_map_local, false);

        low_level_handle->hal_ll_i2c_master_handle = NULL;
        low_level_handle->hal_drv_i2c_master_handle = NULL;
        low_level_handle->init_ll_state = false;

        hal_ll_i2c_hw_specifics_map_local->address = 0;
        hal_ll_i2c_hw_specifics_map_local->timeout = HAL_LL_I2C_DEFAULT_PASS_COUNT;
        hal_ll_i2c_hw_specifics_map_local->speed = HAL_LL_I2C_MASTER_SPEED_100K;

        hal_ll_i2c_hw_specifics_map_local->pins.pin_scl.pin_name = HAL_LL_PIN_NC;
        hal_ll_i2c_hw_specifics_map_local->pins.pin_sda.pin_name = HAL_LL_PIN_NC;
        hal_ll_i2c_hw_specifics_map_local->pins.pin_scl.pin_pps = HAL_LL_PPS_FUNCTIONALITY_NONE;
        hal_ll_i2c_hw_specifics_map_local->pins.pin_sda.pin_pps = HAL_LL_PPS_FUNCTIONALITY_NONE;
    }
}

// ----------------------------------------------- PRIVATE FUNCTION DEFINITIONS
static hal_ll_err_t hal_ll_i2c_master_read_bare_metal( hal_ll_i2c_hw_specifics_map_t *map,
                                                       uint8_t *read_data_buf, size_t len_read_data,
                                                       hal_ll_i2c_master_end_mode_t mode ) {
    const hal_ll_i2c_base_handle_t *hal_ll_hw_reg = hal_ll_i2c_get_base_struct(map->base);
    size_t transfer_counter = NULL;
    hal_ll_err_t status = NULL;
    uint16_t time_counter = map->timeout;

    if( !check_reg_bit( hal_ll_hw_reg->i2c_con0_reg_addr, HAL_LL_I2C_MASTER_MDR_BIT ) ) {
        while ( !hal_ll_i2c_master_is_idle( map->base ) ) {
            if ( map->timeout ) {
                if ( !time_counter-- )
                    return HAL_LL_I2C_MASTER_TIMEOUT_READ;
                }
        }
    }

    hal_ll_i2c_master_clear_flags( map->base );

    write_reg( hal_ll_hw_reg->i2c_cnt_reg_addr, len_read_data );
    write_reg( hal_ll_hw_reg->i2c_adb1_reg_addr, ( map->address << 1 ) + 1 );
    status = hal_ll_i2c_master_start( map );
    if ( status != HAL_LL_I2C_MASTER_SUCCESS ) {
        hal_ll_i2c_master_release_bus( map->base );
        return status;
    }

    time_counter = map->timeout;
    while ( !( hal_ll_hw_reg->i2c_pir_reg_addr, HAL_LL_I2C_MASTER_START_RESTART_BITS_MASK ) ) {
        if ( map->timeout ) {
            if ( !time_counter-- )
                return HAL_LL_I2C_MASTER_TIMEOUT_READ;
            }
    }

    clear_reg_bits( hal_ll_hw_reg->i2c_pir_reg_addr, HAL_LL_I2C_MASTER_START_RESTART_BITS_MASK );
    if( mode == HAL_LL_I2C_MASTER_WRITE_THEN_READ ) {
        /**
         * @note When R/W = 0, the input sample acquisition period starts
         * on the falling edge of SCL once the C0 bit of the command
         * byte has been latched, and ends when a Stop or
         * repeated Start condition has been issued.
         **/
        #ifdef __TFT_RESISTIVE_TSC2003__
        Delay_1ms();
        #endif
        hal_ll_i2c_master_restart( map->base );
    } else {
        hal_ll_i2c_master_stop( map->base );
    }

    for( transfer_counter = 0; transfer_counter < len_read_data; transfer_counter++) {
        time_counter = map->timeout;
        while ( !check_reg_bit( hal_ll_hw_reg->i2c_stat1_reg_addr, HAL_LL_I2C_MASTER_RXBF_BIT ) ) {
            // Slave did not acknowledge the address, or the bus failed. Byte received
            // in the meantime is not an error, as master NACKs the last byte itself.
            if ( read_reg_bits( hal_ll_hw_reg->i2c_err_reg_addr, HAL_LL_I2C_MASTER_ERROR_FLAGS_MASK ) &&
                 !check_reg_bit( hal_ll_hw_reg->i2c_stat1_reg_addr, HAL_LL_I2C_MASTER_RXBF_BIT ) ) {
                hal_ll_i2c_master_release_bus( map->base );
                return HAL_LL_I2C_MASTER_ERROR;
            }
            if ( map->timeout ) {
                if ( !time_counter-- ) {
                    hal_ll_i2c_master_release_bus( map->base );
                    return HAL_LL_I2C_MASTER_TIMEOUT_READ;
                }
            }
        }
        read_data_buf[ transfer_counter ] = read_reg(hal_ll_hw_reg->i2c_rxb_reg_addr);
    }

    hal_ll_i2c_master_stop( map->base );

    time_counter = map->timeout;
    clear_reg_bit( hal_ll_hw_reg->i2c_pir_reg_addr, HAL_LL_I2C_MASTER_STOP_FLAG_BIT );

    // Master NACKs the last received byte, after which STOP is generated.
    while ( !( check_reg_bit( hal_ll_hw_reg->i2c_err_reg_addr, HAL_LL_I2C_MASTER_NACK_DETECT_BIT ) ) &&
            !( check_reg_bit( hal_ll_hw_reg->i2c_pir_reg_addr, HAL_LL_I2C_MASTER_STOP_FLAG_BIT ) ) ) {
        if ( map->timeout ) {
            if ( !time_counter-- ) {
                hal_ll_i2c_master_release_bus( map->base );
                return HAL_LL_I2C_MASTER_TIMEOUT_READ;
            }
        }
    }

    return HAL_LL_I2C_MASTER_SUCCESS;
}

static hal_ll_err_t hal_ll_i2c_master_write_bare_metal( hal_ll_i2c_hw_specifics_map_t *map,
                                                        uint8_t *write_data_buf, size_t len_write_data,
                                                        hal_ll_i2c_master_end_mode_t mode ) {
    const hal_ll_i2c_base_handle_t *hal_ll_hw_reg = hal_ll_i2c_get_base_struct(map->base);
    uint16_t time_counter = map->timeout;
    hal_ll_err_t status = NULL;
    size_t transfer_counter = NULL;

    if( !check_reg_bit( hal_ll_hw_reg->i2c_con0_reg_addr, HAL_LL_I2C_MASTER_MDR_BIT ) ) {
        while ( !hal_ll_i2c_master_is_idle( map->base ) ) {
            if ( map->timeout ) {
                if ( !time_counter-- )
                    return HAL_LL_I2C_MASTER_TIMEOUT_WRITE;
                }
        }
    }

    hal_ll_i2c_master_clear_flags( map->base );

    write_reg( hal_ll_hw_reg->i2c_cnt_reg_addr, len_write_data );
    write_reg( hal_ll_hw_reg->i2c_adb1_reg_addr, ( map->address << 1 ) );
    status = hal_ll_i2c_master_start( map );
    if ( status != HAL_LL_I2C_MASTER_SUCCESS ) {
        hal_ll_i2c_master_release_bus( map->base );
        return status;
    }

    clear_reg_bits( hal_ll_hw_reg->i2c_pir_reg_addr, HAL_LL_I2C_MASTER_START_RESTART_BITS_MASK );

    if ( mode == HAL_LL_I2C_MASTER_WRITE_THEN_READ ) {
        hal_ll_i2c_master_restart( map->base );
    } else {
        hal_ll_i2c_master_stop( map->base );
    }

    for( transfer_counter = 0; transfer_counter < len_write_data; transfer_counter++){
        write_reg( hal_ll_hw_reg->i2c_txb_reg_addr, write_data_buf[ transfer_counter ] );

        time_counter = map->timeout;
        while ( !check_reg_bit( hal_ll_hw_reg->i2c_stat1_reg_addr, HAL_LL_I2C_MASTER_TXBE_BIT ) ) {
            // Slave did not acknowledge the address or a data byte, or the bus failed.
            if ( 0U != read_reg_bits( hal_ll_hw_reg->i2c_err_reg_addr, HAL_LL_I2C_MASTER_ERROR_FLAGS_MASK ) ) {
                hal_ll_i2c_master_release_bus( map->base );
                return HAL_LL_I2C_MASTER_ERROR;
            }
            if ( map->timeout ) {
                if ( !time_counter-- ) {
                    hal_ll_i2c_master_release_bus( map->base );
                    return HAL_LL_I2C_MASTER_TIMEOUT_WRITE;
                }
            }
        }
    }

    time_counter = map->timeout;
    if ( mode != HAL_LL_I2C_MASTER_WRITE_THEN_READ ) {
        while ( !( check_reg_bit( hal_ll_hw_reg->i2c_pir_reg_addr, HAL_LL_I2C_MASTER_STOP_FLAG_BIT ) ) ) {
            if ( 0U != read_reg_bits( hal_ll_hw_reg->i2c_err_reg_addr, HAL_LL_I2C_MASTER_ERROR_FLAGS_MASK ) ) {
                break;
            }
            if ( map->timeout ) {
                if ( !time_counter-- ) {
                    hal_ll_i2c_master_release_bus( map->base );
                    return HAL_LL_I2C_MASTER_TIMEOUT_WRITE;
                }
            }
        }
        clear_reg_bit( hal_ll_hw_reg->i2c_pir_reg_addr, HAL_LL_I2C_MASTER_STOP_FLAG_BIT );
    } else {
        while ( !check_reg_bit( hal_ll_hw_reg->i2c_con0_reg_addr, HAL_LL_I2C_MASTER_MDR_BIT ) ) {
            if ( 0U != read_reg_bits( hal_ll_hw_reg->i2c_err_reg_addr, HAL_LL_I2C_MASTER_ERROR_FLAGS_MASK ) ) {
                break;
            }
            if ( map->timeout ) {
                if ( !time_counter-- ) {
                    hal_ll_i2c_master_release_bus( map->base );
                    return HAL_LL_I2C_MASTER_TIMEOUT_WRITE;
                }
            }
        }
    }

    // Slave did not acknowledge the last data byte (or the address when nothing is written).
    if ( 0U != read_reg_bits( hal_ll_hw_reg->i2c_err_reg_addr, HAL_LL_I2C_MASTER_ERROR_FLAGS_MASK ) ) {
        hal_ll_i2c_master_release_bus( map->base );
        return HAL_LL_I2C_MASTER_ERROR;
    }

    return HAL_LL_I2C_MASTER_SUCCESS;
}

static hal_ll_err_t hal_ll_i2c_master_start( hal_ll_i2c_hw_specifics_map_t *map ) {
    const hal_ll_i2c_base_handle_t *hal_ll_hw_reg = hal_ll_i2c_get_base_struct(map->base);
    uint16_t time_counter = map->timeout;

    set_reg_bit( hal_ll_hw_reg->i2c_con0_reg_addr, HAL_LL_I2C_MASTER_START_BIT );

    while (!read_reg_bits( hal_ll_hw_reg->i2c_pir_reg_addr, HAL_LL_I2C_MASTER_START_RESTART_BITS_MASK)) {
        if ( map->timeout ) {
            if ( !time_counter-- )
                return HAL_LL_I2C_MASTER_TIMEOUT_WRITE;
        }
    }

    return HAL_LL_I2C_MASTER_SUCCESS;
}

static void hal_ll_i2c_master_restart( const hal_ll_i2c_base_handle_t *hal_ll_hw_reg ) {
    set_reg_bit( hal_ll_hw_reg->i2c_con0_reg_addr, HAL_LL_I2C_MASTER_RSEN_BIT );
}

static void hal_ll_i2c_master_stop( const hal_ll_i2c_base_handle_t *hal_ll_hw_reg ) {
    clear_reg_bit( hal_ll_hw_reg->i2c_con0_reg_addr, HAL_LL_I2C_MASTER_RSEN_BIT );
}

static bool hal_ll_i2c_master_is_idle( const hal_ll_i2c_base_handle_t *hal_ll_hw_reg ) {
    return check_reg_bit( hal_ll_hw_reg->i2c_stat0_reg_addr, HAL_LL_I2C_MASTER_BFRE_BIT );
}

static void hal_ll_i2c_master_clear_flags( const hal_ll_i2c_base_handle_t *hal_ll_hw_reg ) {
    clear_reg_bits( hal_ll_hw_reg->i2c_err_reg_addr, HAL_LL_I2C_MASTER_ERROR_FLAGS_MASK );
    clear_reg_bits( hal_ll_hw_reg->i2c_pir_reg_addr, HAL_LL_I2C_MASTER_CLEAR_CONDITION_BITS_MASK );
}

static void hal_ll_i2c_master_release_bus( const hal_ll_i2c_base_handle_t *hal_ll_hw_reg ) {
    uint16_t time_counter = HAL_LL_I2C_RELEASE_BUS_PASS_COUNT;

    // Generate STOP instead of a pending restart.
    hal_ll_i2c_master_stop( hal_ll_hw_reg );

    while ( !hal_ll_i2c_master_is_idle( hal_ll_hw_reg ) && time_counter ) {
        time_counter--;
    }

    // Master still holds the bus (e.g. waiting for restart after NACK), so reset the module.
    if ( !hal_ll_i2c_master_is_idle( hal_ll_hw_reg ) ) {
        clear_reg_bit( hal_ll_hw_reg->i2c_con0_reg_addr, HAL_LL_I2C_MASTER_MODULE_ENABLE_BIT );
        set_reg_bit( hal_ll_hw_reg->i2c_con0_reg_addr, HAL_LL_I2C_MASTER_MODULE_ENABLE_BIT );
    }

    // Drop any data byte left in the transmit/receive buffers.
    set_reg_bit( hal_ll_hw_reg->i2c_stat1_reg_addr, HAL_LL_I2C_MASTER_CLRBF_BIT );

    hal_ll_i2c_master_clear_flags( hal_ll_hw_reg );
}

static hal_ll_pin_name_t hal_ll_i2c_master_check_pins( hal_ll_pin_name_t scl, hal_ll_pin_name_t sda,
                                                       hal_ll_i2c_pin_id *index_list,
                                                       hal_ll_i2c_master_handle_register_t *handle_map ) {
    static const uint16_t scl_map_size = ( sizeof( hal_ll_i2c_scl_map ) / sizeof( hal_ll_i2c_pin_map_t ) );
    static const uint16_t sda_map_size = ( sizeof( hal_ll_i2c_sda_map ) / sizeof( hal_ll_i2c_pin_map_t ) );
    uint8_t hal_ll_module_id = 0;
    uint8_t index_counter = 0;
    uint16_t scl_index;
    uint16_t sda_index;

    if ( (HAL_LL_PIN_NC == scl) || (HAL_LL_PIN_NC == sda) ) {
        return HAL_LL_PIN_NC;
    }

    for ( scl_index = 0; scl_index < scl_map_size; scl_index++ ) {
        if ( hal_ll_i2c_scl_map[ scl_index ].pin == scl ) {
            for ( sda_index = 0; sda_index < sda_map_size; sda_index++ ) {
                if ( hal_ll_i2c_sda_map[ sda_index ].pin == sda ) {
                    if ( hal_ll_i2c_scl_map[ scl_index ].module_index ==
                                         hal_ll_i2c_sda_map[ sda_index ].module_index ) {
                        // Get module number
                        hal_ll_module_id = hal_ll_i2c_scl_map[ scl_index ].module_index;
                        // Map pin names
                        index_list[hal_ll_module_id].pin_scl = scl_index;
                        index_list[hal_ll_module_id].pin_sda = sda_index;

                        // Check if module is taken
                        if ( NULL == handle_map[hal_ll_module_id].hal_drv_i2c_master_handle ) {
                            return hal_ll_module_id;
                        } else if ( I2C_MODULE_COUNT == ++index_counter ) {
                            return --index_counter;
                        }
                    }
                }
            }
        }
    }

    if ( index_counter ) {
        return hal_ll_module_id;
    } else {
        return HAL_LL_PIN_NC;
    }
}

static hal_ll_i2c_hw_specifics_map_t *hal_ll_i2c_get_specifics( handle_t handle ) {
    uint8_t hal_ll_module_count =
            sizeof(hal_ll_module_state) / (sizeof(hal_ll_i2c_master_handle_register_t));
    static uint8_t hal_ll_module_error =
                   sizeof(hal_ll_module_state) / (sizeof(hal_ll_i2c_master_handle_register_t));

    #ifdef __XC8__
    #define REGISTER_HANDLE hal_ll_i2c_master_handle
    #define REGISTER_HANDLE_TYPE hal_ll_i2c_master_handle_register_t
    memory_width tmp_addr = 0;
    #if !(FSR_APPROACH)
    // On 8-bit PIC microcontrollers, pointers are often only 8 bits wide by default,
    // meaning they can only access addresses within a single memory page.
    // Circumvent this issue by concatenating the address to one 16-bit wide variable.
    memory_width *tmp_ptr, tmp_values[NUMBER_OF_BYTES] = {0};
    REGISTER_HANDLE_TYPE *handle_register = (REGISTER_HANDLE_TYPE *)handle;
    memory_width current_addr = &handle_register->REGISTER_HANDLE;

    for (uint8_t i = 0; i < NUMBER_OF_BYTES; i++) {
        current_addr += i;
        tmp_values[i] = read_reg(current_addr);
    }

    current_addr = 0;
    for (uint8_t i=0; i<NUMBER_OF_BYTES; i++) {
        current_addr = current_addr | (tmp_values[i] << (8*i));
    }
    #else
    /**
     * @brief Alternate approach with indirect register access.
     */
    memory_width *tmp_ptr, current_addr = 0;
    REGISTER_HANDLE_TYPE *handle_register = (REGISTER_HANDLE_TYPE *)handle;
    FSR0 = &handle_register->REGISTER_HANDLE;
    for (uint8_t i=0; i<NUMBER_OF_BYTES; i++) {
        current_addr = current_addr | (read_reg(FSR0++) << (8*i));
    }
    #endif
    tmp_ptr = current_addr;
    current_addr = *tmp_ptr;
    #endif

    while( hal_ll_module_count-- ) {
        #ifdef __XC8__
        tmp_addr = &hal_ll_i2c_hw_specifics_map[hal_ll_module_count];
        if (current_addr == tmp_addr) {
            return &hal_ll_i2c_hw_specifics_map[hal_ll_module_count];
        }
        #else
        if (hal_ll_i2c_get_base_from_hal_handle ==
            hal_ll_i2c_hw_specifics_map[hal_ll_module_count].base) {
            return &hal_ll_i2c_hw_specifics_map[hal_ll_module_count];
        }
        #endif
    }

    return &hal_ll_i2c_hw_specifics_map[hal_ll_module_error];
}

static void hal_ll_i2c_master_map_pins( uint8_t module_index, hal_ll_i2c_pin_id *index_list ) {
    // Map new pins
    hal_ll_i2c_hw_specifics_map[module_index].pins.pin_scl.pin_name =
                                hal_ll_i2c_scl_map[ index_list[module_index].pin_scl ].pin;
    hal_ll_i2c_hw_specifics_map[module_index].pins.pin_sda.pin_name =
                                hal_ll_i2c_sda_map[ index_list[module_index].pin_sda ].pin;
}

static hal_ll_pps_err_t hal_ll_pps_set_state( hal_ll_i2c_hw_specifics_map_t *map,
                                              bool hal_ll_state ) {
    hal_ll_pps_err_t hal_ll_status = HAL_LL_PPS_SUCCESS;

    if( (map->pins.pin_scl.pin_name != HAL_LL_PIN_NC) &&
        (map->pins.pin_sda.pin_name != HAL_LL_PIN_NC) ) {
        // Check status manually if needed
        hal_ll_status = hal_ll_pps_map( hal_ll_port( map->pins.pin_scl.pin_name ),
                                        hal_ll_pin( map->pins.pin_scl.pin_name ),
                                        HAL_LL_GPIO_DIGITAL_OUTPUT,
                                        HAL_LL_PPS_FUNCTIONALITY_I2C_SCL,
                                        map->module_index, hal_ll_state );

        if ( hal_ll_status != HAL_LL_PPS_SUCCESS )
            return hal_ll_status;

        hal_ll_status = hal_ll_pps_map( hal_ll_port( map->pins.pin_scl.pin_name ),
                                        hal_ll_pin( map->pins.pin_scl.pin_name ),
                                        HAL_LL_GPIO_DIGITAL_INPUT,
                                        HAL_LL_PPS_FUNCTIONALITY_I2C_SCL,
                                        map->module_index, hal_ll_state );

        if ( hal_ll_status != HAL_LL_PPS_SUCCESS )
            return hal_ll_status;

        // Check status manually if needed
        hal_ll_status = hal_ll_pps_map( hal_ll_port( map->pins.pin_sda.pin_name ),
                                        hal_ll_pin( map->pins.pin_sda.pin_name ),
                                        HAL_LL_GPIO_DIGITAL_INPUT,
                                        HAL_LL_PPS_FUNCTIONALITY_I2C_SDA,
                                        map->module_index, hal_ll_state );

        if ( hal_ll_status != HAL_LL_PPS_SUCCESS )
            return hal_ll_status;

        hal_ll_status = hal_ll_pps_map( hal_ll_port( map->pins.pin_sda.pin_name ),
                                        hal_ll_pin( map->pins.pin_sda.pin_name ),
                                        HAL_LL_GPIO_DIGITAL_OUTPUT,
                                        HAL_LL_PPS_FUNCTIONALITY_I2C_SDA,
                                        map->module_index, hal_ll_state );

        return hal_ll_status;
    } else {
        return HAL_LL_PPS_SUCCESS;
    }
}

static void hal_ll_i2c_master_set_module_power( hal_ll_i2c_hw_specifics_map_t *map,
                                                bool hal_ll_state ) {
    switch ( map->module_index )
    {
        #ifdef I2C_MODULE
        #ifdef HAL_LL_PMD_I2C_ADDRESS
        case ( hal_ll_i2c_module_num(I2C_MODULE) ):
            ( hal_ll_state )?( clear_reg_bit( HAL_LL_PMD_I2C_ADDRESS, HAL_LL_SSP_MODULE_BIT ) ):
                ( set_reg_bit( HAL_LL_PMD_I2C_ADDRESS, HAL_LL_SSP_MODULE_BIT ) );
            break;
        #endif
        #endif
        #ifdef I2C_MODULE_1
        #ifdef HAL_LL_PMD_I2C1_ADDRESS
        case ( hal_ll_i2c_module_num(I2C_MODULE_1) ):
            ( hal_ll_state )?( clear_reg_bit( HAL_LL_PMD_I2C1_ADDRESS, HAL_LL_SSP1_MODULE_BIT ) ):
                ( set_reg_bit( HAL_LL_PMD_I2C1_ADDRESS, HAL_LL_SSP1_MODULE_BIT ) );
            break;
        #endif
        #endif
        #ifdef I2C_MODULE_2
        #ifdef HAL_LL_PMD_I2C2_ADDRESS
        case ( hal_ll_i2c_module_num(I2C_MODULE_2) ):
            ( hal_ll_state )?( clear_reg_bit( HAL_LL_PMD_I2C2_ADDRESS, HAL_LL_SSP2_MODULE_BIT ) ):
                ( set_reg_bit( HAL_LL_PMD_I2C2_ADDRESS, HAL_LL_SSP2_MODULE_BIT ) );
            break;
        #endif
        #endif

        default:
            break;
    }
}

static uint32_t hal_ll_i2c_get_speed( uint32_t bit_rate ) {
        if ( bit_rate <= HAL_LL_I2C_MASTER_SPEED_FAST ) {
        if ( bit_rate <= HAL_LL_I2C_MASTER_SPEED_STANDARD ) {
            return HAL_LL_I2C_MASTER_SPEED_100K;
        } else if ( bit_rate <= HAL_LL_I2C_MASTER_SPEED_FULL ) {
            return HAL_LL_I2C_MASTER_SPEED_400K;
        } else if ( bit_rate <= HAL_LL_I2C_MASTER_SPEED_FAST ) {
            return HAL_LL_I2C_MASTER_SPEED_1M;
        } else {
            return HAL_LL_I2C_MASTER_SPEED_100K;
        }
    } else {
        if ( bit_rate <= HAL_LL_I2C_MASTER_SPEED_100K ) {
            return HAL_LL_I2C_MASTER_SPEED_100K;
        } else if ( bit_rate <= HAL_LL_I2C_MASTER_SPEED_400K ) {
            return HAL_LL_I2C_MASTER_SPEED_400K;
        } else if ( bit_rate <= HAL_LL_I2C_MASTER_SPEED_1M ) {
            return HAL_LL_I2C_MASTER_SPEED_1M;
        } else {
            return HAL_LL_I2C_MASTER_SPEED_1M;
        }
    }

    return HAL_LL_I2C_MASTER_SPEED_100K;
}

static void hal_ll_i2c_hw_ansel_set( hal_ll_i2c_hw_specifics_map_t *map ) {
    hal_ll_gpio_pin_t local_pin;

    hal_ll_gpio_configure_pin(&local_pin, map->pins.pin_scl.pin_name, HAL_LL_GPIO_DIGITAL_OUTPUT);
    hal_ll_gpio_configure_pin(&local_pin, map->pins.pin_sda.pin_name, HAL_LL_GPIO_DIGITAL_OUTPUT);
}

static void hal_ll_i2c_hw_odcon_set( hal_ll_i2c_hw_specifics_map_t *map ) {
    static uint8_t odcon_map_size = sizeof(odconx_map) / sizeof(hal_ll_odconx_t);
    uint8_t list_index;

    for( list_index = 0; list_index < odcon_map_size; list_index++ ) {
        if ( odconx_map[list_index].is_odconx_numeric == HAL_LL_HW_MODULES_DEFAULT ) {
            if ( (odconx_map[list_index].pin == map->pins.pin_scl.pin_name) ||
                 (odconx_map[list_index].pin == map->pins.pin_sda.pin_name) )
            {
                set_reg_bit( odconx_map[list_index].odcon_address,
                             odconx_map[list_index].odcon_address_bit );
            }
        }
    }
}

static void hal_ll_i2c_set_baud_rate( hal_ll_i2c_hw_specifics_map_t *map ) {
    const hal_ll_i2c_base_handle_t *hal_ll_hw_reg = hal_ll_i2c_get_base_struct(map->base);

    if( map->speed == HAL_LL_I2C_MASTER_SPEED_100K ) {
        // Reset CON2, FME=0 => FSCL = FCLK/5 (to get 100kHz)
        clear_reg( hal_ll_hw_reg->i2c_con2_reg_addr );
        // Fclk = MFINTOSC (500 kHz)
        write_reg( hal_ll_hw_reg->i2c_clk_reg_addr, HAL_LL_I2C_MASTER_MFINTOSC_CLK_SOURCE );
    } else if( map->speed == HAL_LL_I2C_MASTER_SPEED_400K ) {
        uint8_t oscfrq = (uint8_t)read_reg( OSCFRQ_REG_ADDRESS & HAL_LL_OSCFRQ_MASK );

        set_reg_bit(CLKRCON_REG_ADDRESS, HAL_LL_CLKRCON_ENABLE_BIT); // CLKR enable

        // Get 2MHz source clock
        if ( HAL_LL_OSCFRQ_64MHZ == oscfrq ) {
            set_reg_bits( CLKRCON_REG_ADDRESS, HAL_LL_CLKRCON_DIV_BY_32 ); // Div by 32
        } else if ( HAL_LL_OSCFRQ_32MHZ == oscfrq ) {
            set_reg_bits( CLKRCON_REG_ADDRESS, HAL_LL_CLKRCON_DIV_BY_16 ); // Div by 16
        } else if ( HAL_LL_OSCFRQ_16MHZ == oscfrq ) {
            set_reg_bits( CLKRCON_REG_ADDRESS, HAL_LL_CLKRCON_DIV_BY_8 ); // Div by 8
        } else if ( HAL_LL_OSCFRQ_8MHZ == oscfrq ) {
            set_reg_bits( CLKRCON_REG_ADDRESS, HAL_LL_CLKRCON_DIV_BY_4 ); // Div by 4
        } else if ( HAL_LL_OSCFRQ_4MHZ == oscfrq ) {
            set_reg_bits( CLKRCON_REG_ADDRESS, HAL_LL_CLKRCON_DIV_BY_2 ); // Div by 2
        } else if ( HAL_LL_OSCFRQ_2MHZ == oscfrq ) {
            set_reg_bits( CLKRCON_REG_ADDRESS, HAL_LL_CLKRCON_DIV_BY_1 ); // Div by 1
        } else {
            // Unsupported - set 100k
            // reset CON2, FME=0 => FSCL = FCLK/5 (100kHz)
            clear_reg( hal_ll_hw_reg->i2c_con2_reg_addr );
            // Fclk = MFINTOSC (500 kHz)
            write_reg( hal_ll_hw_reg->i2c_clk_reg_addr, HAL_LL_I2C_MASTER_MFINTOSC_CLK_SOURCE );
        }

        // HFINTOSC source
        set_reg_bits( CLKRCLK_REG_ADDRESS, HAL_LL_CLKRCLK_HFINTOSC );
        // Div by 5
        clear_reg( hal_ll_hw_reg->i2c_con2_reg_addr );
        // Clock Reference Output
        set_reg_bits( hal_ll_hw_reg->i2c_clk_reg_addr, HAL_LL_I2C_MASTER_CLKR_CLK_SOURCE );
    } else if ( map->speed == HAL_LL_I2C_MASTER_SPEED_1M ) {
        uint8_t oscfrq = (uint8_t)read_reg( OSCFRQ_REG_ADDRESS & HAL_LL_OSCFRQ_MASK );

        set_reg_bit( CLKRCON_REG_ADDRESS, HAL_LL_CLKRCON_ENABLE_BIT ); // CLKR enable

        // Get 4MHz source clock
        if ( HAL_LL_OSCFRQ_64MHZ == oscfrq ) {
            set_reg_bits( CLKRCON_REG_ADDRESS, HAL_LL_CLKRCON_DIV_BY_16 ); // Div by 16
        } else if ( HAL_LL_OSCFRQ_32MHZ == oscfrq ) {
            set_reg_bits( CLKRCON_REG_ADDRESS, HAL_LL_CLKRCON_DIV_BY_8 ); // Div by 8
        } else if ( HAL_LL_OSCFRQ_16MHZ == oscfrq ) {
            set_reg_bits( CLKRCON_REG_ADDRESS, HAL_LL_CLKRCON_DIV_BY_2 ); // Div by 2
        } else if ( HAL_LL_OSCFRQ_8MHZ == oscfrq ) {
            set_reg_bits( CLKRCON_REG_ADDRESS, HAL_LL_CLKRCON_DIV_BY_1 ); // Div by 1
        } else {
            // Unsupported - set 100k
            // reset CON2, FME=0 => FSCL = FCLK/5 (100kHz)
            clear_reg( hal_ll_hw_reg->i2c_con2_reg_addr );
            // Fclk = MFINTOSC (500 kHz)
            write_reg( hal_ll_hw_reg->i2c_clk_reg_addr, HAL_LL_I2C_MASTER_MFINTOSC_CLK_SOURCE );
        }

        // HFINTOSC source
        set_reg_bits( CLKRCLK_REG_ADDRESS, HAL_LL_CLKRCLK_HFINTOSC );
        // Div by 4
        set_reg_bit( hal_ll_hw_reg->i2c_con2_reg_addr, HAL_LL_I2C_MASTER_CON2_FME );
        // Clock Reference Output
        set_reg_bits( hal_ll_hw_reg->i2c_clk_reg_addr, HAL_LL_I2C_MASTER_CLKR_CLK_SOURCE );
    }
}

static hal_ll_err_t hal_ll_i2c_hw_init( hal_ll_i2c_hw_specifics_map_t *map ) {
    const hal_ll_i2c_base_handle_t *hal_ll_hw_reg = hal_ll_i2c_get_base_struct(map->base);
    uint16_t time_counter = map->timeout;

    // Disable the module first, so that re-initialization resets a stuck module.
    clear_reg_bit( hal_ll_hw_reg->i2c_con0_reg_addr, HAL_LL_I2C_MASTER_MODULE_ENABLE_BIT );

    // Enable NACK detect interrupts.
    set_reg_bit( hal_ll_hw_reg->i2c_err_reg_addr, HAL_LL_I2C_MASTER_NACK_ENABLE_DETECT_BIT );

    set_reg_bit( HAL_LL_OSCEN_ADDRESS, HAL_LL_OSCEN_MFOEN_BIT );
    while ( !check_reg_bit( HAL_LL_OSCSTAT_ADDRESS, HAL_LL_OSCSTAT_MFOR_BIT ) ) {
        if ( map->timeout ) {
            if ( !time_counter-- )
                return HAL_LL_I2C_MASTER_TIMEOUT_INIT;
        }
    }

    // MODE, master mode 7-bit address
    set_reg_bit( hal_ll_hw_reg->i2c_con0_reg_addr, HAL_LL_I2C_MASTER_MODE_BIT );
    // ACKCNT
    set_reg_bit( hal_ll_hw_reg->i2c_con1_reg_addr, HAL_LL_I2C_MASTER_ACKCNT_BIT );

    hal_ll_i2c_set_baud_rate( map );

    // Enable : Stop, Restart and Start Interrupt Flags
    write_reg( hal_ll_hw_reg->i2c_pie_reg_addr, HAL_LL_I2C_MASTER_CLEAR_CONDITION_BITS_MASK );

    // Enable module
    set_reg_bit( hal_ll_hw_reg->i2c_con0_reg_addr, HAL_LL_I2C_MASTER_MODULE_ENABLE_BIT );

    return HAL_LL_I2C_MASTER_SUCCESS;
}

static hal_ll_err_t hal_ll_i2c_init( hal_ll_i2c_hw_specifics_map_t *map ) {
    hal_ll_i2c_master_set_module_power( map, true );

    hal_ll_i2c_hw_ansel_set( map );

    hal_ll_i2c_hw_odcon_set( map );

    return hal_ll_i2c_hw_init( map );
}
// ------------------------------------------------------------------------- END
