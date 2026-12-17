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
#include "hal_ll_gpio.h"
#include "hal_ll_i2c_master.h"
#include "hal_ll_sci.h"
#include "hal_ll_i3c.h"
#include "hal_ll_i2c_pin_map.h"
#include "hal_ll_mstpcr.h"
#include "delays.h"
#include <stdbool.h>

/*!< @brief Local handle list */
static volatile hal_ll_i2c_master_handle_register_t hal_ll_module_state[I2C_MODULE_COUNT] = { (handle_t *)NULL, (handle_t *)NULL, false };

// ------------------------------------------------------------- PRIVATE MACROS
/*!< @brief Helper macro for getting hal_ll_module_state address */
#define hal_ll_i2c_get_module_state_address ((hal_ll_i2c_master_handle_register_t *)*handle)
/*!< @brief Helper macro for getting module specific control register structure base address // first register address */
#define hal_ll_i2c_get_handle (hal_ll_i2c_master_handle_register_t *)hal_ll_i2c_get_module_state_address->hal_ll_i2c_master_handle
/*!< @brief Helper macro for getting module specific control register structure */
#define hal_ll_i2c_get_base_struct(_handle) ((hal_ll_i2c_base_handle_t *)_handle)
/*!< @brief Helper macro for getting module specific base address directly from HAL layer handle */
#define hal_ll_i2c_get_base_from_hal_handle ((hal_ll_i2c_hw_specifics_map_t *)((hal_ll_i2c_master_handle_register_t *)\
                                            (((hal_ll_i2c_master_handle_register_t *)(handle))->hal_ll_i2c_master_handle))->hal_ll_i2c_master_handle)->base
/*!< @brief Helper macro for getting bit rate configuration values */
#define hal_ll_i2c_get_brh_brl(bus_speed, bitrate, constant) ((float)bus_speed / (float)bitrate - (2.0 * (float)constant))
#define hal_ll_i2c_get_real_bitrate(bus_speed, brhl, constant) ((float)bus_speed / (float)(brhl + 2 * constant))
#define hal_ll_i2c_get_bitrate_error(real_bitrate, bitrate) (((float)real_bitrate - (float)bitrate)/(float)bitrate)

#define HAL_LL_I2C_AF_CONFIG (GPIO_CFG_PORT_PULL_UP_ENABLE |\
                              GPIO_CFG_DIGITAL_OUTPUT |\
                              GPIO_CFG_NMOS_OPEN_DRAIN_ENABLE |\
                              GPIO_CFG_PERIPHERAL_PIN)

/*!< @brief ICBRL and ICBRH setting helper macros */
#define HAL_LL_I2C_BRL_BRH_MAX          (31)
#define HAL_LL_I2C_BRL_BRH_MASK         (0x1F)
#define HAL_LL_I2C_DIV_TIME_NS          (1000000UL)
#define HAL_LL_I2C_BITRATE_ERROR_MAX    (0.1)

/*!< @brief Bit positions and masks */
#define HAL_LL_I2C_ICCR1_IICRST         (6)
#define HAL_LL_I2C_ICCR1_ICE            (7)
#define HAL_LL_I2C_ICCR2_BBSY           (7)
#define HAL_LL_I2C_ICCR2_ST             (1)
#define HAL_LL_I2C_ICCR2_RS             (2)
#define HAL_LL_I2C_ICCR2_SP             (3)
#define HAL_LL_I2C_ICCR2_TRS            (5)
#define HAL_LL_I2C_ICSR2_TDRE           (7)
#define HAL_LL_I2C_ICSR2_NACKF          (4)
#define HAL_LL_I2C_ICSR2_TEND           (6)
#define HAL_LL_I2C_ICSR2_STOP           (3)
#define HAL_LL_I2C_ICSR2_RDRF           (5)
#define HAL_LL_I2C_ICSR2_TEND_NACKF_MASK ( ( 1UL << HAL_LL_I2C_ICSR2_TEND ) | ( 1UL << HAL_LL_I2C_ICSR2_NACKF ) )
#define HAL_LL_I2C_ICSR2_RDRF_NACKF_MASK ( ( 1UL << HAL_LL_I2C_ICSR2_RDRF ) | ( 1UL << HAL_LL_I2C_ICSR2_NACKF ) )
#define HAL_LL_I2C_ICMR3_WAIT           (6)
#define HAL_LL_I2C_ICMR3_ACKBT          (3)
#define HAL_LL_I2C_ICMR3_ACKWP          (4)
#define HAL_LL_I2C_ICMR3_NF_MASK        (3)
#define HAL_LL_I2C_ICFER_SCLE           (6)
#define HAL_LL_I2C_ICFER_NFE            (5)
#define HAL_LL_I2C_ICMR1_CKS            (4)
#define HAL_LL_I2C_ICMR1_CKS_DIV_1      (0)
#define HAL_LL_I2C_ICMR1_CKS_DIV_2      (1)
#define HAL_LL_I2C_ICMR1_CKS_DIV_4      (2)
#define HAL_LL_I2C_ICMR1_CKS_DIV_8      (3)
#define HAL_LL_I2C_ICMR1_CKS_DIV_16     (4)
#define HAL_LL_I2C_ICMR1_CKS_DIV_32     (5)
#define HAL_LL_I2C_ICMR1_CKS_DIV_64     (6)
#define HAL_LL_I2C_ICMR1_CKS_DIV_128    (7)

/*!< @brief Default I2C bit-rate if no speed is set */
#define HAL_LL_I2C_MASTER_SPEED_100K    (100000UL)
#define HAL_LL_I2C_MASTER_SPEED_400K    (400000UL)
#define HAL_LL_I2C_MASTER_SPEED_1M      (1000000UL)
#define HAL_LL_I2C_MASTER_SPEED_3M2     (3200000UL)

#define HAL_LL_I2C_DEFAULT_PASS_COUNT   (10000)

/*!< @brief I2C register structure */
typedef struct {
    uint8_t iccr1;
    uint8_t iccr2;
    uint8_t icmr1;
    uint8_t icmr2;
    uint8_t icmr3;
    uint8_t icfer;
    uint8_t icser;
    uint8_t icier;
    uint8_t icsr1;
    uint8_t icsr2;
    uint8_t sarl[3];
    uint8_t saru[3];
    uint8_t icbrl;
    uint8_t icbrh;
    uint8_t icdrt;
    uint8_t icdrr;
    uint8_t reserved[2];
    uint8_t icwur;
    uint8_t icwur2;
} hal_ll_i2c_base_handle_t;

/*!< @brief I2C type flag */
typedef enum {
    HAL_LL_I2C_MODULE_TYPE_I2C = 0,
    HAL_LL_I2C_MODULE_TYPE_SCI,
    HAL_LL_I2C_MODULE_TYPE_I3C,
} hal_ll_i2c_module_type_t;

/*!< @brief I2C hw specific structure */
typedef struct {
    hal_ll_base_addr_t base;
    hal_ll_pin_name_t module_index;
    hal_ll_i2c_pins_t pins;
    uint32_t speed;
    uint8_t address;
    uint16_t timeout;
    hal_ll_i2c_module_type_t i2c_module_type;
} hal_ll_i2c_hw_specifics_map_t;

/*!< @brief I2C hw specific module values */
typedef struct {
    uint32_t pin_scl;
    uint32_t pin_sda;
} hal_ll_i2c_pin_id;

/*!< @brief I2C end mode selection values */
typedef enum {
    HAL_LL_I2C_MASTER_END_MODE_RESTART = 0,
    HAL_LL_I2C_MASTER_END_MODE_STOP,
    HAL_LL_I2C_MASTER_WRITE_THEN_READ
} hal_ll_i2c_master_end_mode_t;

/*!< @brief I2C hw specific error values */
typedef enum {
    HAL_LL_I2C_MASTER_SUCCESS = 0,
    HAL_LL_I2C_MASTER_WRONG_PINS,
    HAL_LL_I2C_MASTER_MODULE_ERROR,

    HAL_LL_I2C_MASTER_ERROR = (-1)
} hal_ll_i2c_master_err_t;

/*!< @brief I2C timeout error values */
typedef enum {
    HAL_LL_I2C_MASTER_TIMEOUT_START = 1300,
    HAL_LL_I2C_MASTER_TIMEOUT_STOP,
    HAL_LL_I2C_MASTER_TIMEOUT_WRITE,
    HAL_LL_I2C_MASTER_TIMEOUT_READ,
    HAL_LL_I2C_MASTER_ARBITRATION_LOST,
    HAL_LL_I2C_MASTER_TIMEOUT_INIT,
    HAL_LL_I2C_MASTER_TIMEOUT_WAIT_IDLE
} hal_ll_i2c_master_timeout_t;

/*!< @brief Enum containing predefined module standard speed values */
typedef enum {
    HAL_LL_I2C_MASTER_SPEED_STANDARD = 0,
    HAL_LL_I2C_MASTER_SPEED_FULL,
    HAL_LL_I2C_MASTER_SPEED_FAST
} hal_ll_i2c_master_speed_t;

// ------------------------------------------------------------------ VARIABLES
static hal_ll_i2c_hw_specifics_map_t hal_ll_i2c_hw_specifics_map[ I2C_MODULE_COUNT + 1 ] = {
    #ifdef SCI_MODULE_0
    {HAL_LL_SCI0_BASE_ADDR, hal_ll_i2c_module_num( SCI_MODULE_0 ),
    {HAL_LL_PIN_NC, 0, HAL_LL_PIN_NC, 10000},
    HAL_LL_I2C_MASTER_SPEED_100K , 0, HAL_LL_I2C_DEFAULT_PASS_COUNT, 1},
    #endif
    #ifdef SCI_MODULE_1
    {HAL_LL_SCI1_BASE_ADDR, hal_ll_i2c_module_num( SCI_MODULE_1 ),
    {HAL_LL_PIN_NC, 0, HAL_LL_PIN_NC, 10000},
    HAL_LL_I2C_MASTER_SPEED_100K , 0, HAL_LL_I2C_DEFAULT_PASS_COUNT, HAL_LL_I2C_MODULE_TYPE_SCI},
    #endif
    #ifdef SCI_MODULE_2
    {HAL_LL_SCI2_BASE_ADDR, hal_ll_i2c_module_num( SCI_MODULE_2 ),
    {HAL_LL_PIN_NC, 0, HAL_LL_PIN_NC, 10000},
    HAL_LL_I2C_MASTER_SPEED_100K , 0, HAL_LL_I2C_DEFAULT_PASS_COUNT, HAL_LL_I2C_MODULE_TYPE_SCI},
    #endif
    #ifdef SCI_MODULE_3
    {HAL_LL_SCI3_BASE_ADDR, hal_ll_i2c_module_num( SCI_MODULE_3 ),
    {HAL_LL_PIN_NC, 0, HAL_LL_PIN_NC, 10000},
    HAL_LL_I2C_MASTER_SPEED_100K , 0, HAL_LL_I2C_DEFAULT_PASS_COUNT, HAL_LL_I2C_MODULE_TYPE_SCI},
    #endif
    #ifdef SCI_MODULE_4
    {HAL_LL_SCI4_BASE_ADDR, hal_ll_i2c_module_num( SCI_MODULE_4 ),
    {HAL_LL_PIN_NC, 0, HAL_LL_PIN_NC, 10000},
    HAL_LL_I2C_MASTER_SPEED_100K , 0, HAL_LL_I2C_DEFAULT_PASS_COUNT, HAL_LL_I2C_MODULE_TYPE_SCI},
    #endif
    #ifdef SCI_MODULE_5
    {HAL_LL_SCI5_BASE_ADDR, hal_ll_i2c_module_num( SCI_MODULE_5 ),
    {HAL_LL_PIN_NC, 0, HAL_LL_PIN_NC, 10000},
    HAL_LL_I2C_MASTER_SPEED_100K , 0, HAL_LL_I2C_DEFAULT_PASS_COUNT, HAL_LL_I2C_MODULE_TYPE_SCI},
    #endif
    #ifdef SCI_MODULE_6
    {HAL_LL_SCI6_BASE_ADDR, hal_ll_i2c_module_num( SCI_MODULE_6 ),
    {HAL_LL_PIN_NC, 0, HAL_LL_PIN_NC, 10000},
    HAL_LL_I2C_MASTER_SPEED_100K , 0, HAL_LL_I2C_DEFAULT_PASS_COUNT, HAL_LL_I2C_MODULE_TYPE_SCI},
    #endif
    #ifdef SCI_MODULE_7
    {HAL_LL_SCI7_BASE_ADDR, hal_ll_i2c_module_num( SCI_MODULE_7 ),
    {HAL_LL_PIN_NC, 0, HAL_LL_PIN_NC, 10000},
    HAL_LL_I2C_MASTER_SPEED_100K , 0, HAL_LL_I2C_DEFAULT_PASS_COUNT, HAL_LL_I2C_MODULE_TYPE_SCI},
    #endif
    #ifdef SCI_MODULE_8
    {HAL_LL_SCI8_BASE_ADDR, hal_ll_i2c_module_num( SCI_MODULE_8 ),
    {HAL_LL_PIN_NC, 0, HAL_LL_PIN_NC, 10000},
    HAL_LL_I2C_MASTER_SPEED_100K , 0, HAL_LL_I2C_DEFAULT_PASS_COUNT, HAL_LL_I2C_MODULE_TYPE_SCI},
    #endif
    #ifdef SCI_MODULE_9
    {HAL_LL_SCI9_BASE_ADDR, hal_ll_i2c_module_num( SCI_MODULE_9 ),
    {HAL_LL_PIN_NC, 0, HAL_LL_PIN_NC, 10000},
    HAL_LL_I2C_MASTER_SPEED_100K , 0, HAL_LL_I2C_DEFAULT_PASS_COUNT, HAL_LL_I2C_MODULE_TYPE_SCI},
    #endif
    #ifdef RA6T2
    /* The IIC modules in RA6T2 MCUs are officially referred to as IIC_B0 in the
     * Reference Manual, but they use I3C register names, offsets and base addresses.
     * Therefore, this implementation treats them as I3C modules for convenience.
     */
    #ifdef I2C_MODULE_0
    {HAL_LL_I3C0_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_0 ),
     {HAL_LL_PIN_NC, 0, HAL_LL_PIN_NC, 10000},
     HAL_LL_I2C_MASTER_SPEED_100K , 0, HAL_LL_I2C_DEFAULT_PASS_COUNT, HAL_LL_I2C_MODULE_TYPE_I3C},
    #endif
    #ifdef I2C_MODULE_1
    {HAL_LL_I3C1_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_1 ),
     {HAL_LL_PIN_NC, 0, HAL_LL_PIN_NC, 10000},
     HAL_LL_I2C_MASTER_SPEED_100K , 0, HAL_LL_I2C_DEFAULT_PASS_COUNT, HAL_LL_I2C_MODULE_TYPE_I3C},
    #endif
    #else
    #ifdef I2C_MODULE_0
    {HAL_LL_I2C0_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_0 ),
     {HAL_LL_PIN_NC, 0, HAL_LL_PIN_NC, 10000},
     HAL_LL_I2C_MASTER_SPEED_100K , 0, HAL_LL_I2C_DEFAULT_PASS_COUNT, HAL_LL_I2C_MODULE_TYPE_I2C},
    #endif
    #ifdef I2C_MODULE_1
    {HAL_LL_I2C1_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_1 ),
     {HAL_LL_PIN_NC, 0, HAL_LL_PIN_NC, 10000},
     HAL_LL_I2C_MASTER_SPEED_100K , 0, HAL_LL_I2C_DEFAULT_PASS_COUNT, HAL_LL_I2C_MODULE_TYPE_I2C},
    #endif
    #endif
    #ifdef I2C_MODULE_2
    {HAL_LL_I2C2_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_2 ),
    {HAL_LL_PIN_NC, 0, HAL_LL_PIN_NC, 10000},
    HAL_LL_I2C_MASTER_SPEED_100K , 0, HAL_LL_I2C_DEFAULT_PASS_COUNT, HAL_LL_I2C_MODULE_TYPE_I2C},
    #endif
    #ifdef I3C_MODULE_0
    {HAL_LL_I3C0_BASE_ADDR, hal_ll_i2c_module_num( I3C_MODULE_0 ),
     {HAL_LL_PIN_NC, 0, HAL_LL_PIN_NC, 10000},
     HAL_LL_I2C_MASTER_SPEED_100K , 0, HAL_LL_I2C_DEFAULT_PASS_COUNT, HAL_LL_I2C_MODULE_TYPE_I3C},
    #endif
    #ifdef I3C_MODULE_1
    {HAL_LL_I3C1_BASE_ADDR, hal_ll_i2c_module_num( I3C_MODULE_1 ),
     {HAL_LL_PIN_NC, 0, HAL_LL_PIN_NC, 10000},
     HAL_LL_I2C_MASTER_SPEED_100K , 0, HAL_LL_I2C_DEFAULT_PASS_COUNT, HAL_LL_I2C_MODULE_TYPE_I3C},
    #endif

    {HAL_LL_MODULE_ERROR, HAL_LL_MODULE_ERROR,
     {HAL_LL_PIN_NC, 0, HAL_LL_PIN_NC, 0}, 0, 0, 0}
};

/*!< @brief Global handle variables used in functions */
static volatile hal_ll_i2c_master_handle_register_t *low_level_handle;
static volatile hal_ll_i2c_hw_specifics_map_t *hal_ll_i2c_hw_specifics_map_local;

// ---------------------------------------------- PRIVATE FUNCTION DECLARATIONS
/**
  * @brief  Enable or disable the I2C hardware module.
  *
  * Controls the clock and power state of the specified I2C hardware module
  * by enabling or disabling it, depending on the provided state parameter.
  *
  * @param[in]  *map        - Object specific context handler.
  * @param[in]  hal_ll_state - Desired state of the module (true to enable, false to disable).
  * @return None
  */
static void hal_ll_i2c_master_module_enable( hal_ll_i2c_hw_specifics_map_t *map, bool hal_ll_state );

/**
  * @brief  Initialize I2C module on hardware level.
  *
  * Initializes I2C module on hardware level, based on beforehand
  * set configuration and module handler.
  *
  * @param[in]  *map - Object specific context handler.
  * @return None
  *
  * Returns one of pre-defined values.
  * Take into consideration that this is hardware specific.
  */
static void hal_ll_i2c_hw_init( hal_ll_i2c_hw_specifics_map_t *map );

/**
  * @brief  Full I2C module initialization procedure.
  *
  * Initializes I2C module on hardware level, based on beforehand
  * set configuration and module handler. Sets adequate pin alternate functions.
  * Initializes module clock.
  *
  * @param[in]  *map - Object specific context handler.
  * @return None
  */
static void hal_ll_i2c_init( hal_ll_i2c_hw_specifics_map_t *map );

/**
  * @brief  Sets I2C pin alternate function state.
  *
  * Sets adequate value for alternate function settings.
  * This function must be called if I2C is to work.
  * Based on value of hal_ll_state, alternate functions can be
  * set or cleared.
  *
  * @param[in]  *map - Object specific context handler.
  * @param[in]  hal_ll_state - Init/De-init
  *
  * @return  None
  */
static void hal_ll_i2c_master_alternate_functions_set_state( hal_ll_i2c_hw_specifics_map_t *map,
                                                             bool hal_ll_state );

/**
  * @brief  Get local hardware specific map.
  *
  * Checks handle value and returns address of adequate
  * hal_ll_i2c_hw_specifics_map array index.
  *
  * @param[in]  handle - Object specific context handler.
  * @return hal_ll_i2c_hw_specifics_map_t Map address.
  *
  * Returns pre-defined map index address based on handle value,
  * if handle is adequate.
  */
static hal_ll_i2c_hw_specifics_map_t *hal_ll_get_specifics( handle_t handle );

/**
  * @brief  Check if pins are adequate.
  *
  * Checks scl and sda pins the user has passed with pre-defined
  * pins in scl and sda maps. Take into consideration that module
  * index numbers have to be the same for both pins.
  *
  * @param[in]  scl - SCL pre-defined pin name.
  * @param[in]  sda - SDA pre-defined pin name.
  * @param[in]  *index_list - Index list address
  * @return hal_ll_pin_name_t Module index based on pins.
  *
  * Returns pre-defined module index from pin maps, if pins
  * are adequate.
  */
static hal_ll_pin_name_t hal_ll_i2c_master_check_pins( hal_ll_pin_name_t scl,
                                                       hal_ll_pin_name_t sda,
                                                       hal_ll_i2c_pin_id *index_list,
                                                       hal_ll_i2c_master_handle_register_t *handle_map );

/**
 * @brief  Maps new-found module specific values.
 *
 * Maps pin names and alternate function values for
 * I2C SCL and SDA pins.
 *
 * @param[in]  module_index I2C HW module index -- 0,1,2...
 * @param[in]  *index_list  Array with SCL and SDA map index values
 *
 * @return  None
 */
static void hal_ll_i2c_master_map_pins( uint8_t module_index, hal_ll_i2c_pin_id *index_list );

/**
  * @brief  Waits until device is free to operate.
  *
  * Polls I2C busy bit value and waits until device has finished any
  * on-going operation.
  *
  * @param[in]  *map - Object specific context handler.
  * @return hal_ll_err_t Module specific values.
  */
static hal_ll_err_t hal_ll_i2c_master_wait_for_idle( hal_ll_i2c_hw_specifics_map_t *map ) ;

/**
  * @brief  Ends a transfer the slave did not acknowledge.
  *
  * Issues a STOP condition, waits for it and clears the NACK and STOP
  * flags, so the bus is left idle and the next transfer starts clean.
  *
  * @param[in]  *map - Object specific context handler.
  * @return HAL_LL_I2C_MASTER_ERROR, or HAL_LL_I2C_MASTER_TIMEOUT_STOP
  *         if the STOP condition was not detected.
  */
static hal_ll_err_t hal_ll_i2c_master_nack_stop( hal_ll_i2c_hw_specifics_map_t *map );

/**
  * @brief  Count down one pass of a wait loop.
  *
  * Decrements the pass counter, unless the timeout is 0, which means wait forever.
  *
  * @param[in]  timeout - Timeout set for the module, 0 means no timeout.
  * @param[in,out]  *time_counter - Passes left before the timeout expires.
  * @return true if the timeout expired, false otherwise.
  */
static bool hal_ll_i2c_master_timeout_expired( uint16_t timeout, uint16_t *time_counter );

/**
  * @brief  Get adequate I2C bit-rate value.
  *
  * Returns one of pre-defined bit-rate values,
  * or the closest bit-rate based on bit_rate
  * value passed to the function.
  *
  * @param[in]  bit_rate - I2C bit rate.
  * @return uint32_t Adequate bit-rate value.
  *
  * Returns adequate value to be latter written into bare metal register address.
  * Take into consideration that this returns a predefined value.
  *
  * HAL_LL_I2C_MASTER_SPEED_100K -- 100Kbit/s
  * HAL_LL_I2C_MASTER_SPEED_400K -- 400Kbit/s
  * HAL_LL_I2C_MASTER_SPEED_1M -- 1Mbit/s
  * HAL_LL_I2C_MASTER_SPEED_3M2 -- 3.2Mbit/s
  */
static uint32_t hal_ll_i2c_get_speed( uint32_t bit_rate );

/**
  * @brief  Set I2C speed registers based on clock and bit rate.
  *
  * Sets ICMR1, ICBRL, and ICBRH values based on the PCLKB clock
  * and desired I2C speed (100kHz, 400kHz, or 1MHz).
  *
  * @param[in]  *map - I2C hardware context.
  *
  * @note Supports only 24MHz and 32MHz PCLKB.
  */
static void hal_ll_i2c_calculate_speed( hal_ll_i2c_hw_specifics_map_t *map );

/**
  * @brief  Perform a read on the I2C bus.
  *
  * Initializes I2C module on hardware level, if not initialized beforehand
  * and continues to perform a read operation on the bus.
  *
  * @param[in]  *map - Object specific context handler.
  * @param[in]  *readDatabuf - Pointer to data buffer.
  * @param[in]  lenReadData - Number of data to be read.
  * @return hal_ll_err_t Module specific values.
  *
  * Returns one of pre-defined values.
  * Take into consideration that this is hardware specific.
  */
static hal_ll_err_t hal_ll_i2c_master_read_bare_metal( hal_ll_i2c_hw_specifics_map_t *map,
                                                       uint8_t *read_data_buf,
                                                       size_t len_read_data,
                                                       hal_ll_i2c_master_end_mode_t mode );

/**
  * @brief  Perform a write on the I2C bus.
  *
  * Initializes I2C module on hardware level, if not initialized beforehand
  * and continues to perform a write operation on the bus.
  *
  * @param[in]  *map - Object specific context handler.
  * @param[in]  *writeDatabuf - Pointer to data buffer.
  * @param[in]  lenWriteData - Number of data to be written.
  * @return hal_ll_err_t Module specific values.
  *
  * Returns one of pre-defined values.
  * Take into consideration that this is hardware specific.
  */
static hal_ll_err_t hal_ll_i2c_master_write_bare_metal( hal_ll_i2c_hw_specifics_map_t *map,
                                                        uint8_t *write_data_buf,
                                                        size_t len_write_data,
                                                        hal_ll_i2c_master_end_mode_t mode );

// ------------------------------------------------ PUBLIC FUNCTION DEFINITIONS
hal_ll_err_t hal_ll_i2c_master_register_handle( hal_ll_pin_name_t scl,
                                                hal_ll_pin_name_t sda,
                                                hal_ll_i2c_master_handle_register_t *handle_map,
                                                uint8_t *hal_module_id ) {
    hal_ll_i2c_pin_id index_list[I2C_MODULE_COUNT] = {HAL_LL_PIN_NC,HAL_LL_PIN_NC};
    uint16_t pin_check_result;

    // Check if pins are valid
    if ( (pin_check_result = hal_ll_i2c_master_check_pins( scl, sda, &index_list, handle_map )) == HAL_LL_PIN_NC ) {
        return HAL_LL_I2C_MASTER_WRONG_PINS;
    };

    if ( (hal_ll_i2c_hw_specifics_map[pin_check_result].pins.pin_scl.pin_name != scl) ||
         (hal_ll_i2c_hw_specifics_map[pin_check_result].pins.pin_sda.pin_name != sda) )
    {
        hal_ll_i2c_master_alternate_functions_set_state( &hal_ll_i2c_hw_specifics_map[ pin_check_result ], false );

        hal_ll_i2c_master_map_pins( pin_check_result, &index_list );

        hal_ll_i2c_master_alternate_functions_set_state( &hal_ll_i2c_hw_specifics_map[ pin_check_result ], true );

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
    hal_ll_i2c_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_i2c_get_module_state_address );
    hal_ll_i2c_master_handle_register_t *hal_handle = (hal_ll_i2c_master_handle_register_t *)*handle;
    uint8_t pin_check_result = hal_ll_i2c_hw_specifics_map_local->module_index;

    if ( HAL_LL_I2C_MODULE_TYPE_I2C == hal_ll_i2c_hw_specifics_map_local->i2c_module_type ) {
        hal_ll_i2c_init( hal_ll_i2c_hw_specifics_map_local );
    } else if ( HAL_LL_I2C_MODULE_TYPE_SCI == hal_ll_i2c_hw_specifics_map_local->i2c_module_type ) {
        hal_ll_sci_i2c_init( hal_ll_i2c_hw_specifics_map_local );
    } else if ( HAL_LL_I2C_MODULE_TYPE_I3C == hal_ll_i2c_hw_specifics_map_local->i2c_module_type ) {
        hal_ll_i3c_i2c_init( hal_ll_i2c_hw_specifics_map_local );
    }

    hal_ll_module_state[ pin_check_result ].hal_ll_i2c_master_handle =
            ( handle_t * )&hal_ll_i2c_hw_specifics_map[ pin_check_result ].base;

    hal_ll_module_state[ pin_check_result ].init_ll_state = true;
    hal_handle->init_ll_state = true;

    return HAL_LL_I2C_MASTER_SUCCESS;
}

hal_ll_err_t hal_ll_i2c_master_set_speed( handle_t *handle, uint32_t speed ) {
    low_level_handle = hal_ll_i2c_get_handle;
    hal_ll_i2c_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_i2c_get_module_state_address );

    low_level_handle->init_ll_state = false;
    hal_ll_i2c_hw_specifics_map_local->speed = hal_ll_i2c_get_speed( speed );

    if ( HAL_LL_I2C_MODULE_TYPE_I2C == hal_ll_i2c_hw_specifics_map_local->i2c_module_type ) {
        hal_ll_i2c_init( hal_ll_i2c_hw_specifics_map_local );
    } else if ( HAL_LL_I2C_MODULE_TYPE_SCI == hal_ll_i2c_hw_specifics_map_local->i2c_module_type ) {
        hal_ll_sci_i2c_init( hal_ll_i2c_hw_specifics_map_local );
    } else if ( HAL_LL_I2C_MODULE_TYPE_I3C == hal_ll_i2c_hw_specifics_map_local->i2c_module_type ) {
        hal_ll_i3c_i2c_init( hal_ll_i2c_hw_specifics_map_local );
    }

    low_level_handle->init_ll_state = true;

    return hal_ll_i2c_hw_specifics_map_local->speed;
}

void hal_ll_i2c_master_set_timeout( handle_t *handle, uint16_t timeout ) {
    hal_ll_i2c_hw_specifics_map_local = hal_ll_get_specifics(hal_ll_i2c_get_module_state_address);

    if( HAL_LL_MODULE_ERROR != hal_ll_i2c_hw_specifics_map_local->base ) {
        hal_ll_i2c_hw_specifics_map_local->timeout = timeout;
    }
}

void hal_ll_i2c_master_set_slave_address( handle_t *handle, uint8_t addr ) {
    hal_ll_i2c_hw_specifics_map_local = hal_ll_get_specifics(hal_ll_i2c_get_module_state_address);

    if( HAL_LL_MODULE_ERROR != hal_ll_i2c_hw_specifics_map_local->base ) {
        hal_ll_i2c_hw_specifics_map_local->address = addr;
    }
}

hal_ll_err_t hal_ll_i2c_master_read( handle_t *handle, uint8_t *read_data_buf, size_t len_read_data ) {
    low_level_handle = hal_ll_i2c_get_handle;
    hal_ll_i2c_hw_specifics_map_t *map = hal_ll_get_specifics( hal_ll_i2c_get_module_state_address );
    hal_ll_err_t status = ( hal_ll_err_t )HAL_LL_I2C_MASTER_ERROR;

    hal_ll_i2c_hw_specifics_map_local = map;

    if ( HAL_LL_I2C_MODULE_TYPE_I2C == map->i2c_module_type ) {
        status = hal_ll_i2c_master_read_bare_metal( map,
                                                    read_data_buf,
                                                    len_read_data,
                                                    HAL_LL_I2C_MASTER_END_MODE_STOP );
        // Reset the module after a failed transfer so the bus is released.
        if ( ( hal_ll_err_t )HAL_LL_I2C_MASTER_SUCCESS != status ) {
            hal_ll_i2c_init( map );
        }
    } else if ( HAL_LL_I2C_MODULE_TYPE_SCI == map->i2c_module_type ) {
        status = hal_ll_sci_i2c_read_bare_metal( map,
                                                 read_data_buf,
                                                 len_read_data,
                                                 HAL_LL_I2C_MASTER_END_MODE_STOP );
    } else if ( HAL_LL_I2C_MODULE_TYPE_I3C == map->i2c_module_type ) {
        status = hal_ll_i3c_i2c_read_bare_metal( map,
                                                 read_data_buf,
                                                 len_read_data,
                                                 HAL_LL_I2C_MASTER_END_MODE_STOP );
    } else {
        // Unknown module type - status stays HAL_LL_I2C_MASTER_ERROR.
    }

    return status;
}

hal_ll_err_t hal_ll_i2c_master_write( handle_t *handle, uint8_t *write_data_buf, size_t len_write_data ) {
    low_level_handle = hal_ll_i2c_get_handle;
    hal_ll_i2c_hw_specifics_map_t *map = hal_ll_get_specifics( hal_ll_i2c_get_module_state_address );
    hal_ll_err_t status = ( hal_ll_err_t )HAL_LL_I2C_MASTER_ERROR;

    hal_ll_i2c_hw_specifics_map_local = map;

    if ( HAL_LL_I2C_MODULE_TYPE_I2C == map->i2c_module_type ) {
        status = hal_ll_i2c_master_write_bare_metal( map,
                                                     write_data_buf,
                                                     len_write_data,
                                                     HAL_LL_I2C_MASTER_END_MODE_STOP );
        // Reset the module after a failed transfer so the bus is released.
        if ( ( hal_ll_err_t )HAL_LL_I2C_MASTER_SUCCESS != status ) {
            hal_ll_i2c_init( map );
        }
    } else if ( HAL_LL_I2C_MODULE_TYPE_SCI == map->i2c_module_type ) {
        status = hal_ll_sci_i2c_write_bare_metal( map,
                                                  write_data_buf,
                                                  len_write_data,
                                                  HAL_LL_I2C_MASTER_END_MODE_STOP );
    } else if ( HAL_LL_I2C_MODULE_TYPE_I3C == map->i2c_module_type ) {
        status = hal_ll_i3c_i2c_write_bare_metal( map,
                                                  write_data_buf,
                                                  len_write_data,
                                                  HAL_LL_I2C_MASTER_END_MODE_STOP );
    } else {
        // Unknown module type - status stays HAL_LL_I2C_MASTER_ERROR.
    }

    return status;
}

hal_ll_err_t hal_ll_i2c_master_write_then_read( handle_t *handle,
                                                uint8_t *write_data_buf,
                                                size_t len_write_data,
                                                uint8_t *read_data_buf,
                                                size_t len_read_data ) {
    low_level_handle = hal_ll_i2c_get_handle;
    hal_ll_i2c_hw_specifics_map_t *map = hal_ll_get_specifics( hal_ll_i2c_get_module_state_address );

    hal_ll_i2c_hw_specifics_map_local = map;

    if ( HAL_LL_I2C_MODULE_TYPE_I2C == map->i2c_module_type ) {
        if ( ( hal_ll_err_t )HAL_LL_I2C_MASTER_SUCCESS != hal_ll_i2c_master_write_bare_metal( map,
                                                                                              write_data_buf,
                                                                                              len_write_data,
                                                                                              HAL_LL_I2C_MASTER_WRITE_THEN_READ ) ) {
            // Reset the module after a failed transfer so the bus is released.
            hal_ll_i2c_init( map );
            return HAL_LL_I2C_MASTER_TIMEOUT_WRITE;
        }
    } else if ( HAL_LL_I2C_MODULE_TYPE_SCI == map->i2c_module_type ) {
        if ( ( hal_ll_err_t )HAL_LL_I2C_MASTER_SUCCESS != hal_ll_sci_i2c_write_bare_metal( map,
                                                                                           write_data_buf,
                                                                                           len_write_data,
                                                                                           HAL_LL_I2C_MASTER_WRITE_THEN_READ ) ) {
            return HAL_LL_I2C_MASTER_TIMEOUT_WRITE;
        }
    } else if ( HAL_LL_I2C_MODULE_TYPE_I3C == map->i2c_module_type ) {
        if ( ( hal_ll_err_t )HAL_LL_I2C_MASTER_SUCCESS != hal_ll_i3c_i2c_write_bare_metal( map,
                                                                                           write_data_buf,
                                                                                           len_write_data,
                                                                                           HAL_LL_I2C_MASTER_WRITE_THEN_READ ) ) {
            return HAL_LL_I2C_MASTER_TIMEOUT_WRITE;
        }
    } else {
        return HAL_LL_I2C_MASTER_ERROR;
    }

    /**
     * @note Wait for drivers to set-up
     * correctly.
     **/
    #ifdef __TFT_RESISTIVE_TSC2003__
    Delay_22us();
    #endif

    if ( HAL_LL_I2C_MODULE_TYPE_I2C == map->i2c_module_type ) {
        if ( ( hal_ll_err_t )HAL_LL_I2C_MASTER_SUCCESS != hal_ll_i2c_master_read_bare_metal( map,
                                                                                             read_data_buf,
                                                                                             len_read_data,
                                                                                             HAL_LL_I2C_MASTER_WRITE_THEN_READ ) ) {
            // Reset the module after a failed transfer so the bus is released.
            hal_ll_i2c_init( map );
            return HAL_LL_I2C_MASTER_TIMEOUT_READ;
        }
    } else if ( HAL_LL_I2C_MODULE_TYPE_SCI == map->i2c_module_type ) {
        if ( ( hal_ll_err_t )HAL_LL_I2C_MASTER_SUCCESS != hal_ll_sci_i2c_read_bare_metal( map,
                                                                                          read_data_buf,
                                                                                          len_read_data,
                                                                                          HAL_LL_I2C_MASTER_WRITE_THEN_READ ) ) {
            return HAL_LL_I2C_MASTER_TIMEOUT_READ;
        }
    } else if ( HAL_LL_I2C_MODULE_TYPE_I3C == map->i2c_module_type ) {
        if ( ( hal_ll_err_t )HAL_LL_I2C_MASTER_SUCCESS != hal_ll_i3c_i2c_read_bare_metal( map,
                                                                                          read_data_buf,
                                                                                          len_read_data,
                                                                                          HAL_LL_I2C_MASTER_WRITE_THEN_READ ) ) {
            return HAL_LL_I2C_MASTER_TIMEOUT_READ;
        }
    } else {
        // Unknown module type - already rejected before the write phase.
    }

    return HAL_LL_I2C_MASTER_SUCCESS;
}

void hal_ll_i2c_master_close( handle_t *handle ) {
    hal_ll_i2c_hw_specifics_map_t *map = hal_ll_get_specifics( hal_ll_i2c_get_module_state_address );

    low_level_handle = hal_ll_i2c_get_handle;
    hal_ll_i2c_hw_specifics_map_local = map;

    if( NULL != low_level_handle->hal_ll_i2c_master_handle ) {
        low_level_handle->hal_ll_i2c_master_handle = NULL;
        low_level_handle->hal_drv_i2c_master_handle = NULL;

        low_level_handle->init_ll_state = false;

        map->address = 0U;
        map->timeout = HAL_LL_I2C_DEFAULT_PASS_COUNT;
        map->speed = HAL_LL_I2C_MASTER_SPEED_100K;

        hal_ll_i2c_master_alternate_functions_set_state( map, false );
        if ( HAL_LL_I2C_MODULE_TYPE_I2C == map->i2c_module_type ) {
            hal_ll_i2c_master_module_enable( map, false );
        } else if ( HAL_LL_I2C_MODULE_TYPE_SCI == map->i2c_module_type ) {
            hal_ll_sci_module_enable( map->module_index, false );
        } else if ( HAL_LL_I2C_MODULE_TYPE_I3C == map->i2c_module_type ) {
            hal_ll_i3c_module_enable( map, false );
        } else {
            // Unknown module type - there is no module to disable.
        }

        map->pins.pin_scl.pin_name = HAL_LL_PIN_NC;
        map->pins.pin_sda.pin_name = HAL_LL_PIN_NC;
        map->pins.pin_scl.pin_af = 0U;
        map->pins.pin_sda.pin_af = 0U;
    }
}
// ----------------------------------------------- PRIVATE FUNCTION DEFINITIONS
static bool hal_ll_i2c_master_timeout_expired( uint16_t timeout, uint16_t *time_counter ) {
    bool expired = false;

    // A timeout of 0 means wait forever.
    if ( 0U != timeout ) {
        if ( 0U == *time_counter ) {
            expired = true;
        } else {
            ( *time_counter )--;
        }
    }

    return expired;
}

static hal_ll_err_t hal_ll_i2c_master_nack_stop( hal_ll_i2c_hw_specifics_map_t *map ) {
    hal_ll_i2c_base_handle_t *hal_ll_hw_reg = hal_ll_i2c_get_base_struct( map->base );
    // Bounded even with timeout 0, the caller resets the module if the STOP is not seen.
    uint16_t time_counter = map->timeout;

    if ( 0U == time_counter ) {
        time_counter = HAL_LL_I2C_DEFAULT_PASS_COUNT;
    }

    clear_reg_bit( &hal_ll_hw_reg->icsr2, HAL_LL_I2C_ICSR2_STOP );
    set_reg_bit( &hal_ll_hw_reg->iccr2, HAL_LL_I2C_ICCR2_SP );

    while ( 0U == check_reg_bit( &hal_ll_hw_reg->icsr2, HAL_LL_I2C_ICSR2_STOP ) ) {
        if ( hal_ll_i2c_master_timeout_expired( HAL_LL_I2C_DEFAULT_PASS_COUNT, &time_counter ) ) {
            return HAL_LL_I2C_MASTER_TIMEOUT_STOP;
        }
    }

    clear_reg_bit( &hal_ll_hw_reg->icsr2, HAL_LL_I2C_ICSR2_NACKF );
    clear_reg_bit( &hal_ll_hw_reg->icsr2, HAL_LL_I2C_ICSR2_STOP );

    return HAL_LL_I2C_MASTER_ERROR;
}

static hal_ll_err_t hal_ll_i2c_master_write_bare_metal( hal_ll_i2c_hw_specifics_map_t *map,
                                                        uint8_t *write_data_buf,
                                                        size_t len_write_data,
                                                        hal_ll_i2c_master_end_mode_t mode ) {
    hal_ll_i2c_base_handle_t *hal_ll_hw_reg = hal_ll_i2c_get_base_struct( map->base );
    uint16_t time_counter = map->timeout;

    // Read the BBSY flag in ICCR2 to check that the bus is free.
    if ( ( hal_ll_err_t )HAL_LL_I2C_MASTER_TIMEOUT_WAIT_IDLE == hal_ll_i2c_master_wait_for_idle( map ) ) {
        return HAL_LL_I2C_MASTER_TIMEOUT_WAIT_IDLE;
    }

    //  Set the ST bit in ICCR2 to 1 (start condition request).
    set_reg_bit( &hal_ll_hw_reg->iccr2, HAL_LL_I2C_ICCR2_ST );

    // Wait for the end of transmission.
    while ( 0U == check_reg_bit( &hal_ll_hw_reg->icsr2, HAL_LL_I2C_ICSR2_TDRE ) ) {
        if ( hal_ll_i2c_master_timeout_expired( map->timeout, &time_counter ) ) {
            return HAL_LL_I2C_MASTER_TIMEOUT_WRITE;
        }
    }

    // Send slave address with write setup.
    write_reg( &hal_ll_hw_reg->icdrt, ( uint8_t )( map->address << 1U ) );

    // Wait for the end of transmission.
    time_counter = map->timeout;
    while ( 0U == check_reg_bit( &hal_ll_hw_reg->icsr2, HAL_LL_I2C_ICSR2_TDRE ) ) {
        // Stop waiting if the slave did not acknowledge the address.
        if ( 0U != check_reg_bit( &hal_ll_hw_reg->icsr2, HAL_LL_I2C_ICSR2_NACKF ) ) {
            return hal_ll_i2c_master_nack_stop( map );
        }
        if ( hal_ll_i2c_master_timeout_expired( map->timeout, &time_counter ) ) {
            return HAL_LL_I2C_MASTER_TIMEOUT_WRITE;
        }
    }

    // If no ACK was received - end the transfer by issuing STOP condition.
    if ( 0U != check_reg_bit( &hal_ll_hw_reg->icsr2, HAL_LL_I2C_ICSR2_NACKF ) ) {
        return hal_ll_i2c_master_nack_stop( map );
    }

    // Transmit data.
    time_counter = map->timeout;
    for ( size_t i = 0U; i < len_write_data; i++ ) {
        // Wait while the transmit buffer is empty.
        while ( 0U == check_reg_bit( &hal_ll_hw_reg->icsr2, HAL_LL_I2C_ICSR2_TDRE ) ) {
            // Address or previous data byte was not acknowledged.
            if ( 0U != check_reg_bit( &hal_ll_hw_reg->icsr2, HAL_LL_I2C_ICSR2_NACKF ) ) {
                return hal_ll_i2c_master_nack_stop( map );
            }
            if ( hal_ll_i2c_master_timeout_expired( map->timeout, &time_counter ) ) {
                return HAL_LL_I2C_MASTER_TIMEOUT_WRITE;
            }
        }

        // Write data to the transmit register.
        write_reg( &hal_ll_hw_reg->icdrt, write_data_buf[ i ] );
    }

    // Wait for the transmission to end, or for the slave to reject the last byte.
    // Both flags are in ICSR2, so one read checks them together.
    time_counter = map->timeout;
    while ( 0U == read_reg_bits( &hal_ll_hw_reg->icsr2, HAL_LL_I2C_ICSR2_TEND_NACKF_MASK ) ) {
        if ( hal_ll_i2c_master_timeout_expired( map->timeout, &time_counter ) ) {
            return HAL_LL_I2C_MASTER_TIMEOUT_WRITE;
        }
    }

    // The slave did not acknowledge the address or the last byte.
    if ( 0U != check_reg_bit( &hal_ll_hw_reg->icsr2, HAL_LL_I2C_ICSR2_NACKF ) ) {
        return hal_ll_i2c_master_nack_stop( map );
    }

    // If there is no need in RESTART condition - issue a STOP condition.
    if ( HAL_LL_I2C_MASTER_WRITE_THEN_READ != mode ) {
        // Issue the STOP condition.
        clear_reg_bit( &hal_ll_hw_reg->icsr2, HAL_LL_I2C_ICSR2_STOP );
        set_reg_bit( &hal_ll_hw_reg->iccr2, HAL_LL_I2C_ICCR2_SP );

        // Wait for the STOP condition to be issued.
        time_counter = map->timeout;
        while ( 0U == check_reg_bit( &hal_ll_hw_reg->icsr2, HAL_LL_I2C_ICSR2_STOP ) ) {
            if ( hal_ll_i2c_master_timeout_expired( map->timeout, &time_counter ) ) {
                return HAL_LL_I2C_MASTER_TIMEOUT_WRITE;
            }
        }

        // Return IIC to the default state.
        clear_reg_bit( &hal_ll_hw_reg->icsr2, HAL_LL_I2C_ICSR2_NACKF );
        clear_reg_bit( &hal_ll_hw_reg->icsr2, HAL_LL_I2C_ICSR2_STOP );
    } else {
        // Issue a RESTART condition.
        set_reg_bit( &hal_ll_hw_reg->iccr2, HAL_LL_I2C_ICCR2_RS );
    }

    return HAL_LL_I2C_MASTER_SUCCESS;
}

static hal_ll_err_t hal_ll_i2c_master_read_bare_metal( hal_ll_i2c_hw_specifics_map_t *map,
                                                       uint8_t *read_data_buf,
                                                       size_t len_read_data,
                                                       hal_ll_i2c_master_end_mode_t mode ) {
    hal_ll_i2c_base_handle_t *hal_ll_hw_reg = hal_ll_i2c_get_base_struct( map->base );
    uint16_t time_counter = map->timeout;
    bool slave_nack = false;

    // There is nothing to read, and the last-byte handling below needs at least one byte.
    if ( 0U == len_read_data ) {
        return HAL_LL_I2C_MASTER_ERROR;
    }

    if ( HAL_LL_I2C_MASTER_WRITE_THEN_READ != mode ) {
        // Read the BBSY flag in ICCR2 to check that the bus is free.
        if ( ( hal_ll_err_t )HAL_LL_I2C_MASTER_TIMEOUT_WAIT_IDLE == hal_ll_i2c_master_wait_for_idle( map ) ) {
            return HAL_LL_I2C_MASTER_TIMEOUT_WAIT_IDLE;
        }

        //  Set the ST bit in ICCR2 to 1 (start condition request).
        set_reg_bit( &hal_ll_hw_reg->iccr2, HAL_LL_I2C_ICCR2_ST );

        // Wait for the end of transmission.
        while ( 0U == check_reg_bit( &hal_ll_hw_reg->icsr2, HAL_LL_I2C_ICSR2_TDRE ) ) {
            if ( hal_ll_i2c_master_timeout_expired( map->timeout, &time_counter ) ) {
                return HAL_LL_I2C_MASTER_TIMEOUT_READ;
            }
        }
    } else {
        // Wait for the end of RESTART condition issuance.
        time_counter = map->timeout;
        while ( 0U != check_reg_bit( &hal_ll_hw_reg->iccr2, HAL_LL_I2C_ICCR2_RS ) ) {
            if ( hal_ll_i2c_master_timeout_expired( map->timeout, &time_counter ) ) {
                return HAL_LL_I2C_MASTER_TIMEOUT_WRITE;
            }
        }
    }

    // Send slave address with read setup.
    write_reg( &hal_ll_hw_reg->icdrt, ( uint8_t )( ( uint8_t )( map->address << 1U ) | 1U ) );

    // Ensure transition to the Receive mode; stop waiting if the address is not acknowledged.
    time_counter = map->timeout;
    while ( 0U != check_reg_bit( &hal_ll_hw_reg->iccr2, HAL_LL_I2C_ICCR2_TRS ) ) {
        if ( 0U != check_reg_bit( &hal_ll_hw_reg->icsr2, HAL_LL_I2C_ICSR2_NACKF ) ) {
            break;
        }
        if ( hal_ll_i2c_master_timeout_expired( map->timeout, &time_counter ) ) {
            return HAL_LL_I2C_MASTER_TIMEOUT_WRITE;
        }
    }

    // Wait for ACK/NACK bit from the slave.
    // Both flags are in ICSR2, so one read checks them together.
    time_counter = map->timeout;
    while ( 0U == read_reg_bits( &hal_ll_hw_reg->icsr2, HAL_LL_I2C_ICSR2_RDRF_NACKF_MASK ) ) {
        if ( hal_ll_i2c_master_timeout_expired( map->timeout, &time_counter ) ) {
            return HAL_LL_I2C_MASTER_TIMEOUT_READ;
        }
    }

    // If we expect only 1 byte of data - set SCL line to the low level before reading
    // dummy byte in order to successfully send a STOP condition after reading.
    if ( 1U == len_read_data ) {
        // Set the ICMR3.WAIT bit to 1 for wait insertion before reading ICDRR, containing
        // the dummy byte.
        set_reg_bit( &hal_ll_hw_reg->icmr3, HAL_LL_I2C_ICMR3_WAIT );

        // Set the ICMR3.ACKBT bit to 1 (NACK) as this fixes the SCLn line to the low level on the rising edge of
        // the ninth clock cycle in reception of the last byte, which enables the issuing of a stop condition.
        set_reg_bit( &hal_ll_hw_reg->icmr3, HAL_LL_I2C_ICMR3_ACKWP );
        set_reg_bit( &hal_ll_hw_reg->icmr3, HAL_LL_I2C_ICMR3_ACKBT );
        clear_reg_bit( &hal_ll_hw_reg->icmr3, HAL_LL_I2C_ICMR3_ACKWP );
    }

    // If no ACK was received - end reception by issuing STOP condition.
    if ( 0U != check_reg_bit( &hal_ll_hw_reg->icsr2, HAL_LL_I2C_ICSR2_NACKF ) ) {
        // Error - reported once the STOP condition has been issued.
        slave_nack = true;
        clear_reg_bit( &hal_ll_hw_reg->icsr2, HAL_LL_I2C_ICSR2_STOP );
        set_reg_bit( &hal_ll_hw_reg->iccr2, HAL_LL_I2C_ICCR2_SP );
        // Empty receive buffer.
        // The volatile access keeps the compiler from dropping this dummy read.
        ( void )read_reg( ( volatile uint8_t * )&hal_ll_hw_reg->icdrr );
    } else {
        // Dummy read ICDRR after confirming that the RDRF flag in ICSR2 is 1.
        // This makes the IIC start output of the SCL clock and start data reception.
        // The volatile access keeps the compiler from dropping this dummy read.
        ( void )read_reg( ( volatile uint8_t * )&hal_ll_hw_reg->icdrr );

        // In case we are expecting to receive more than 1 byte.
        if ( 1U != len_read_data ) {

            // Receive all bytes till the second-to-last.
            for ( size_t i = 0U; i < ( len_read_data - 2U ); i++ ) {
                // Wait while the first byte is not received.
                time_counter = map->timeout;
                while ( 0U == check_reg_bit( &hal_ll_hw_reg->icsr2, HAL_LL_I2C_ICSR2_RDRF ) ) {
                    if ( hal_ll_i2c_master_timeout_expired( map->timeout, &time_counter ) ) {
                        return HAL_LL_I2C_MASTER_TIMEOUT_READ;
                    }
                }

                // Read the received byte.
                read_data_buf[ i ] = read_reg( &hal_ll_hw_reg->icdrr );
            }

            // Wait while the second-to-last byte is not received.
            time_counter = map->timeout;
            while ( 0U == check_reg_bit( &hal_ll_hw_reg->icsr2, HAL_LL_I2C_ICSR2_RDRF ) ) {
                if ( hal_ll_i2c_master_timeout_expired( map->timeout, &time_counter ) ) {
                    return HAL_LL_I2C_MASTER_TIMEOUT_READ;
                }
            }

            // Set the ICMR3.WAIT bit to 1 for wait insertion before reading ICDRR, containing
            // the second-to-last byte.
            set_reg_bit( &hal_ll_hw_reg->icmr3, HAL_LL_I2C_ICMR3_WAIT );

            // Set the ICMR3.ACKBT bit to 1 (NACK) as this fixes the SCLn line to the low level on the rising edge of
            // the ninth clock cycle in reception of the last byte, which enables the issuing of a stop condition.
            set_reg_bit( &hal_ll_hw_reg->icmr3, HAL_LL_I2C_ICMR3_ACKWP );
            set_reg_bit( &hal_ll_hw_reg->icmr3, HAL_LL_I2C_ICMR3_ACKBT );
            clear_reg_bit( &hal_ll_hw_reg->icmr3, HAL_LL_I2C_ICMR3_ACKWP );

            // Read the second-to-last byte.
            read_data_buf[ len_read_data - 2U ] = read_reg( &hal_ll_hw_reg->icdrr );
        }

        // Wait for the end of reception of the last byte.
        time_counter = map->timeout;
        while ( 0U == check_reg_bit( &hal_ll_hw_reg->icsr2, HAL_LL_I2C_ICSR2_RDRF ) ) {
            if ( hal_ll_i2c_master_timeout_expired( map->timeout, &time_counter ) ) {
                return HAL_LL_I2C_MASTER_TIMEOUT_READ;
            }
        }

        // After reading the second-to-last byte from the ICDRR register, if the value
        // of the ICSR2.RDRF flag is 1, write 1 to the SP bit in ICCR2 (stop condition requested).
        clear_reg_bit( &hal_ll_hw_reg->icsr2, HAL_LL_I2C_ICSR2_STOP );
        set_reg_bit( &hal_ll_hw_reg->iccr2, HAL_LL_I2C_ICCR2_SP );

        // Then read the last byte from ICDRR.
        read_data_buf[ len_read_data - 1U ] = read_reg( &hal_ll_hw_reg->icdrr );
    }

    // When ICDRR is read, the IIC is released from the wait state and issues the stop condition
    // after low-level output in the ninth clock cycle is complete or the SCLn line is released
    // from the low-hold state.
    time_counter = map->timeout;
    while ( 0U == check_reg_bit( &hal_ll_hw_reg->icsr2, HAL_LL_I2C_ICSR2_STOP ) ) {
        if ( hal_ll_i2c_master_timeout_expired( map->timeout, &time_counter ) ) {
            return HAL_LL_I2C_MASTER_TIMEOUT_READ;
        }
    }

    // Return IIC to the default state.
    clear_reg_bit( &hal_ll_hw_reg->icmr3, HAL_LL_I2C_ICMR3_WAIT );
    // Restore ACK for the following reads, ACKBT stays at NACK after the last byte otherwise.
    set_reg_bit( &hal_ll_hw_reg->icmr3, HAL_LL_I2C_ICMR3_ACKWP );
    clear_reg_bit( &hal_ll_hw_reg->icmr3, HAL_LL_I2C_ICMR3_ACKBT );
    clear_reg_bit( &hal_ll_hw_reg->icmr3, HAL_LL_I2C_ICMR3_ACKWP );
    clear_reg_bit( &hal_ll_hw_reg->icsr2, HAL_LL_I2C_ICSR2_NACKF );
    clear_reg_bit( &hal_ll_hw_reg->icsr2, HAL_LL_I2C_ICSR2_STOP );

    return slave_nack ? HAL_LL_I2C_MASTER_ERROR : HAL_LL_I2C_MASTER_SUCCESS;
}

static void hal_ll_i2c_master_alternate_functions_set_state( hal_ll_i2c_hw_specifics_map_t *map,
                                                             bool hal_ll_state ) {
    module_struct module;

    if( (map->pins.pin_scl.pin_name != HAL_LL_PIN_NC) && (map->pins.pin_sda.pin_name != HAL_LL_PIN_NC) ) {
        module.pins[0] = VALUE( map->pins.pin_scl.pin_name, map->pins.pin_scl.pin_af );
        module.pins[1] = VALUE( map->pins.pin_sda.pin_name, map->pins.pin_sda.pin_af );
        module.pins[2] = GPIO_MODULE_STRUCT_END;

        module.configs[0] = HAL_LL_I2C_AF_CONFIG;
        module.configs[1] = HAL_LL_I2C_AF_CONFIG;
        module.configs[2] = GPIO_MODULE_STRUCT_END;

        hal_ll_gpio_module_struct_init( &module, hal_ll_state );
    }
}

static void hal_ll_i2c_master_map_pins( uint8_t module_index, hal_ll_i2c_pin_id *index_list ) {
    // Map new pins
    hal_ll_i2c_hw_specifics_map[module_index].pins.pin_scl.pin_name =
                        hal_ll_i2c_scl_map[ index_list[module_index].pin_scl ].pin;
    hal_ll_i2c_hw_specifics_map[module_index].pins.pin_sda.pin_name =
                        hal_ll_i2c_sda_map[ index_list[module_index].pin_sda ].pin;
    // SCL and SDA could have different alternate function settings,
    // hence save both AF values
    hal_ll_i2c_hw_specifics_map[module_index].pins.pin_scl.pin_af =
                        hal_ll_i2c_scl_map[ index_list[module_index].pin_scl ].af;
    hal_ll_i2c_hw_specifics_map[module_index].pins.pin_sda.pin_af =
                        hal_ll_i2c_sda_map[ index_list[module_index].pin_sda ].af;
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
}

static hal_ll_i2c_hw_specifics_map_t *hal_ll_get_specifics( handle_t handle ) {
    uint8_t hal_ll_module_count = sizeof( hal_ll_module_state ) /
                                        (sizeof( hal_ll_i2c_master_handle_register_t ));
    static uint8_t hal_ll_module_error = sizeof(hal_ll_module_state) /
                                        (sizeof( hal_ll_i2c_master_handle_register_t));

    while( hal_ll_module_count-- ) {
        if ( hal_ll_i2c_get_base_from_hal_handle ==
                 hal_ll_i2c_hw_specifics_map[ hal_ll_module_count ].base ) {
            return &hal_ll_i2c_hw_specifics_map[ hal_ll_module_count ];
        }
    }

    return &hal_ll_i2c_hw_specifics_map[ hal_ll_module_error ];
}

static hal_ll_pin_name_t hal_ll_i2c_master_check_pins( hal_ll_pin_name_t scl,
                                                       hal_ll_pin_name_t sda,
                                                       hal_ll_i2c_pin_id *index_list,
                                                       hal_ll_i2c_master_handle_register_t *handle_map ) {
    static const uint16_t scl_map_size =
            ( sizeof( hal_ll_i2c_scl_map ) / sizeof( hal_ll_i2c_pin_map_t ) );
    static const uint16_t sda_map_size =
            ( sizeof( hal_ll_i2c_sda_map ) / sizeof( hal_ll_i2c_pin_map_t ) );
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

                        // Map module number to map index
                        for ( uint8_t map_member = 0; map_member < I2C_MODULE_COUNT + 1; map_member++  ) {
                            if ( hal_ll_i2c_hw_specifics_map[map_member].module_index ==  hal_ll_module_id ) {
                                hal_ll_module_id = map_member;
                                break;
                            }
                        }

                        // Map pin names
                        index_list[hal_ll_module_id].pin_scl = scl_index;
                        index_list[hal_ll_module_id].pin_sda = sda_index;

                        // Check if module is taken
                        if ( NULL == handle_map[ hal_ll_module_id ].hal_drv_i2c_master_handle ) {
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

static hal_ll_err_t hal_ll_i2c_master_wait_for_idle( hal_ll_i2c_hw_specifics_map_t *map ) {
    hal_ll_i2c_base_handle_t *hal_ll_hw_reg = hal_ll_i2c_get_base_struct( map->base );
    uint16_t time_counter = map->timeout;

    while ( 0U != check_reg_bit( &hal_ll_hw_reg->iccr2, HAL_LL_I2C_ICCR2_BBSY ) ) {
        if ( hal_ll_i2c_master_timeout_expired( map->timeout, &time_counter ) ) {
            return HAL_LL_I2C_MASTER_TIMEOUT_WAIT_IDLE;
        }
    }

    return HAL_LL_I2C_MASTER_SUCCESS;
}

static void hal_ll_i2c_calculate_speed( hal_ll_i2c_hw_specifics_map_t *map ) {
    hal_ll_i2c_base_handle_t *hal_ll_hw_reg = hal_ll_i2c_get_base_struct( map->base );

    system_clocks_t system_clocks;
    SYSTEM_GetClocksFrequency( &system_clocks );

    // Enable SCL Synchronous Cicuit and Digital Noise Filtering.
    set_reg_bit( &hal_ll_hw_reg->icfer, HAL_LL_I2C_ICFER_SCLE );
    set_reg_bit( &hal_ll_hw_reg->icfer, HAL_LL_I2C_ICFER_NFE );

    // Always use 4-stage noise filtering.
    set_reg_bits( &hal_ll_hw_reg->icmr3, HAL_LL_I2C_ICMR3_NF_MASK );

    /**
    * Compute CKS, BRH and BRL for Renesas RA IIC based on:
    *  - SCLE = 1, NFE = 1
    *  - nf fixed to 4 (4 stages of filtering)
    *  - duty fixed to 50% - BRH = BRL
    *  - tr, tf - rise/fall signal timings depending on bit rate
    */
    uint8_t constant, nf = 4, cks = 0, brhl = 0;
    float iic_speed;

    // Ensure that minimum high-/low-level period value is more than Noise Filtering stage.
    uint8_t min_brhl = nf + 1;
    float real_bitrate;

    for ( cks = 0; cks <= 7; ++cks ) {
        #ifdef RA6T2
        iic_speed = ( system_clocks.iicclk / ( 1 << cks ) );
        #else
        iic_speed = ( system_clocks.pclkb / ( 1 << cks ) );
        #endif

        // For this equation there is always a constant, that depends on CKS value and bit rate.
        switch ( map->speed ) {
            case ( HAL_LL_I2C_MASTER_SPEED_100K ):
                constant = ( cks == 0u ) ? ( 3 + nf ) : ( 2 + nf );
                break;
            case ( HAL_LL_I2C_MASTER_SPEED_400K ):
                constant = ( cks == 0u ) ? ( 7 + nf ) : ( 6 + nf );
                break;
            case ( HAL_LL_I2C_MASTER_SPEED_1M ):
                constant = ( cks == 0u ) ? ( 12 + nf ) : ( 11 + nf );
                break;

            default:
                constant = ( cks == 0u ) ? ( 3 + nf ) : ( 2 + nf );
                break;
        }

        // From formula:
        // 1 / bitrate = ( ( BRH + constant ) + ( BRL + constant ) ) / ( IICphy + tr + tf )
        // => ( BRH + BRL ) = (( IICphy + tr + tf ) / bitrate ) - 2 * constant
        // => ( BRH + BRL ) = ( IICphy / bitrate ) - 2 * const
        brhl = ( uint8_t )hal_ll_i2c_get_brh_brl( iic_speed, map->speed, constant );

        // Must satisfy following conditions:
        // BRH + BRL in [2 * min_brhl .. 62] and BRH/BRL < 32
        if (( brhl < 2 * min_brhl ) || ( brhl > ( 2u * ( HAL_LL_I2C_BRL_BRH_MAX ))))
            continue;
        else {
            real_bitrate = hal_ll_i2c_get_real_bitrate( iic_speed, brhl, constant );
            if ( hal_ll_i2c_get_bitrate_error( real_bitrate, map->speed ) > HAL_LL_I2C_BITRATE_ERROR_MAX )
                continue;
            else {
                // Found a valid solution.
                // Handle the case with an odd number for BRH + BRL.
                uint8_t brl = brhl / 2;
                uint8_t brh = brhl - brl;
                write_reg( &hal_ll_hw_reg->icmr1, cks << HAL_LL_I2C_ICMR1_CKS );
                write_reg( &hal_ll_hw_reg->icbrl, brl );
                write_reg( &hal_ll_hw_reg->icbrh, brh );
                return;
            }
        }
    }

    // If no applicable configuration was found - set 0 value for the registers.
    write_reg( &hal_ll_hw_reg->icmr1, 0 );
    write_reg( &hal_ll_hw_reg->icbrl, 0 );
    write_reg( &hal_ll_hw_reg->icbrh, 0 );
}

static void hal_ll_i2c_hw_init( hal_ll_i2c_hw_specifics_map_t *map ) {
    hal_ll_i2c_base_handle_t *hal_ll_hw_reg = hal_ll_i2c_get_base_struct( map->base );

    // I2C initialization
    // Set the ICCR1.ICE bit set to 0 to set the SCLn and SDAn pins to the inactive state.
    clear_reg_bit( &hal_ll_hw_reg->iccr1, HAL_LL_I2C_ICCR1_ICE );
    // Set the ICCR1.IICRST bit to 1 to initiate IIC reset.
    set_reg_bit( &hal_ll_hw_reg->iccr1, HAL_LL_I2C_ICCR1_IICRST );
    // Set the ICCR1.ICE bit to 1 to initiate internal reset.
    set_reg_bit( &hal_ll_hw_reg->iccr1, HAL_LL_I2C_ICCR1_ICE );

    clear_reg( &hal_ll_hw_reg->icser );
}

static void hal_ll_i2c_master_module_enable( hal_ll_i2c_hw_specifics_map_t *map, bool hal_ll_state ) {
    #ifdef I2C_MODULE_0
    if ( hal_ll_i2c_module_num( I2C_MODULE_0 ) == map->module_index )
        clear_reg_bit( _MSTPCRB, MSTPCRB_MSTPB9_POS );
    #endif
    #ifdef I2C_MODULE_1
    if ( hal_ll_i2c_module_num( I2C_MODULE_1 ) == map->module_index )
        clear_reg_bit( _MSTPCRB, MSTPCRB_MSTPB8_POS );
    #endif
    #ifdef I2C_MODULE_2
    if ( hal_ll_i2c_module_num( I2C_MODULE_2 ) == map->module_index )
        clear_reg_bit( _MSTPCRB, MSTPCRB_MSTPB7_POS );
    #endif
}

static void hal_ll_i2c_init( hal_ll_i2c_hw_specifics_map_t *map ) {
    hal_ll_i2c_base_handle_t *hal_ll_hw_reg = hal_ll_i2c_get_base_struct( map->base );

    // Enable IIC peripheral
    hal_ll_i2c_master_module_enable( map, true );

    hal_ll_i2c_hw_init( map );

    hal_ll_i2c_calculate_speed( map );

    // When the required register settings are complete,
    // set the ICCR1.IICRST bit to 0 to release the IIC reset.
    clear_reg_bit( &hal_ll_hw_reg->iccr1, HAL_LL_I2C_ICCR1_IICRST );
}

// ------------------------------------------------------------------------- END
