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
 * @file  hal_ll_tim.c
 * @brief TIM HAL LOW LEVEL layer implementation.
 */

#include "hal_ll_gpio.h"
#include "hal_ll_tim.h"
#include "hal_ll_tim_pin_map.h"
#include "hal_ll_per.h"
#include "hal_ll_pior_defines.h"

/*!< @brief Local handle list */
static volatile hal_ll_tim_handle_register_t hal_ll_module_state[ TIM_MODULE_COUNT ];

// ------------------------------------------------------------- PRIVATE MACROS

/*!< @brief Helper macro for getting module specific control register structure */
#define hal_ll_tim_get_base_struct(_handle) ((volatile hal_ll_tau_base_handle_t *)(_handle))

/*!< @brief Helper macro for getting hal_ll_module_state address */
#define hal_ll_tim_get_module_state_address ((hal_ll_tim_handle_register_t *)*handle)

/*!< @brief Helper macro for getting module specific control register structure base address, first register address */
#define hal_ll_tim_get_handle ( hal_ll_tim_handle_register_t * )( void * )hal_ll_tim_get_module_state_address->hal_ll_tim_handle

/*!< @brief Helper macro for getting module specific base address directly from HAL layer handle */
#define hal_ll_tim_get_base_from_hal_handle ((hal_ll_tim_hw_specifics_map_t *)(void *)((hal_ll_tim_handle_register_t *)(void *)\
                                            (((hal_ll_tim_handle_register_t *)(handle))->hal_ll_tim_handle))->hal_ll_tim_handle)->base

/*!< @brief Volatile register accessors, the bit control macros don't add volatile themselves. */
#define hal_ll_tim_reg8(_addr)          ( ( volatile uint8_t * )( _addr ) )
#define hal_ll_tim_reg16(_addr)         ( ( volatile uint16_t * )( _addr ) )

/*!< @brief CPU/peripheral clock (fCLK) feeding the TAU prescaler. */
#define HAL_LL_TIM_FCLK_HZ              ( ( uint32_t )Get_Fosc_kHz() * 1000U )

/*!< @brief Register addresses outside of the TAU register block. */
#define HAL_LL_TIM_PER0_ADDR            ( 0xF00F0UL )
#define HAL_LL_TIM_PRR0_ADDR            ( 0xF00F1UL )

#ifdef HAL_LL_TIM_EVEN_FIRST_MODULE
/*!< @brief Number of TAU channels. */
#define HAL_LL_TIM_CHANNEL_COUNT        ( 8U )
/*!< @brief Modules up to HAL_LL_TIM_EVEN_FIRST_MODULE are outputs TO01/03/05/07, the others are TO02/04/06. */
#define hal_ll_tim_slave_channel(_index)    ( ( uint8_t )( ( HAL_LL_TIM_EVEN_FIRST_MODULE > ( _index ) ) ? \
                                            ( ( ( uint8_t )( _index ) * 2U ) + 1U ) : \
                                            ( ( ( ( uint8_t )( _index ) - HAL_LL_TIM_EVEN_FIRST_MODULE ) * 2U ) + 2U ) ) )
/*!< @brief An even channel can't be a master while its own output is in use, so masters are selected at run time. */
#define hal_ll_tim_master_channel(_index)   ( hal_ll_tim_master[ ( _index ) ] )
#define hal_ll_tim_channels(_index)         ( hal_ll_tim_group_channels( hal_ll_tim_master_channel( _index ) ) )
/*!< @brief Masters 0 and 4 use CK00, masters 2 and 6 use CK01, slaves always use the clock of their master. */
#define hal_ll_tim_cks(_index)              ( ( uint8_t )( ( hal_ll_tim_master_channel( _index ) >> 1U ) & 1U ) )
#define hal_ll_tim_cks_channels(_index)     ( hal_ll_tim_clock_channels( hal_ll_tim_cks( _index ) ) )
/*!< @brief TDR00 is not next to TDR02-TDR07. */
#define HAL_LL_TIM_TDR00_ADDR           ( 0xFFF18UL )
#define HAL_LL_TIM_TDR02_ADDR           ( 0xFFF64UL )
#define hal_ll_tim_even_tdr(_channel)   ( ( 0U == ( _channel ) ) ? HAL_LL_TIM_TDR00_ADDR : \
                                          ( HAL_LL_TIM_TDR02_ADDR + ( ( ( hal_ll_base_addr_t )( _channel ) - 2U ) * 2U ) ) )
#else
/*!< @brief TIMx uses master channel 2x and slave channel 2x + 1, output TO0(2x+1). */
#define hal_ll_tim_master_channel(_index)   ( ( uint8_t )( ( _index ) << 1U ) )
#define hal_ll_tim_slave_channel(_index)    ( ( uint8_t )( hal_ll_tim_master_channel( _index ) + 1U ) )
#define hal_ll_tim_channels(_index)         ( ( uint16_t )3U << hal_ll_tim_master_channel( _index ) )
/*!< @brief Master TDR (TDR00/02/04/06) sits right below the slave TDR. */
#define hal_ll_tim_master_tdr(_base)        ( ( _base ) - 2U )
/*!< @brief TIM0/TIM2 use CK00, TIM1/TIM3 use CK01. */
#define hal_ll_tim_cks(_index)              ( ( _index ) & 1U )
/*!< @brief Channels of all modules sharing the prescaler of the given module. */
#define hal_ll_tim_cks_channels(_index)     ( ( 0U != hal_ll_tim_cks( _index ) ) ? 0xCCU : 0x33U )
#endif

/*!< @brief TMRmn bits. */
#define HAL_LL_TIM_TMR_CKS_CK1          ( 0x8000U ) // CKSmn1:0 = 10, CKm1. 00 selects CKm0.
#define HAL_LL_TIM_TMR_CKS_MASK         ( 0xC000U )
#define HAL_LL_TIM_TMR_MASTER           ( 0x0800U ) // Only on channels 2, 4 and 6, channel 0 is always a master.
#define HAL_LL_TIM_TMR_STS_MASTER_INT   ( 0x0400U ) // Start on INTTMmn of the master channel.
#define HAL_LL_TIM_TMR_MD_INTERVAL_INT  ( 0x0001U ) // Interval timer, INTTMmn generated at count start.
#define HAL_LL_TIM_TMR_MD_ONE_COUNT_RT  ( 0x0009U ) // One-count, start trigger valid during counting.

/*!< @brief TPSm prescaler fields. */
#define HAL_LL_TIM_PRS_MAX              ( 15U )
#define HAL_LL_TIM_PRS_MASK             ( 0x0FU )
#define HAL_LL_TIM_PERIOD_MAX           ( 0x10000U )

#ifdef HAL_LL_TIM_KB_FIRST_MODULE
/*!< @brief Modules from this one on are outputs of timer KB, two outputs with a common period per timer. */
#define hal_ll_tim_is_kb(_index)        ( HAL_LL_TIM_KB_FIRST_MODULE <= ( _index ) )

/*!< @brief TKBCRn1 identifies output TKBOn0 and TKBCRn3 identifies output TKBOn1. */
#define hal_ll_tim_kb_get_base_struct(_base) ( ( volatile hal_ll_tkb_base_handle_t * )( ( _base ) & 0xFFFE0UL ) )
#define hal_ll_tim_kb_output(_base)     ( ( uint8_t )( ( ( _base ) >> 2U ) & 1U ) )

/*!< @brief The first and the third timer use CK20, the second one uses CK21. */
#define hal_ll_tim_kb_cks(_index)       ( ( uint8_t )( ( ( ( _index ) - HAL_LL_TIM_KB_FIRST_MODULE ) >> 1U ) & 1U ) )

/*!< @brief Register addresses outside of the timer KB register blocks. */
#define HAL_LL_TIM_PER2_ADDR            ( 0xF00FCUL )
#define HAL_LL_TIM_PRR2_ADDR            ( 0xF00FDUL )
#ifdef HAL_LL_TIM_KB_FRQSEL4
#define HAL_LL_TIM_OPTION_ADDR          ( 0x000C2UL )
#define HAL_LL_TIM_TPS2_ADDR            ( 0xF037FUL )
#else
#define HAL_LL_TIM_HSCLKSEL_ADDR        ( 0xF0219UL )
#define HAL_LL_TIM_MCKC_ADDR            ( 0xF02E6UL )
#define HAL_LL_TIM_TPS2_ADDR            ( 0xF0373UL )
#endif

#define HAL_LL_TIM_PER2_TKBEN_BIT       ( 5U )
#ifdef HAL_LL_TIM_KB_FRQSEL4
#define HAL_LL_TIM_OPTION_FRQSEL4_BIT   ( 4U ) // fIH is a half of fHOCO.
#else
#define HAL_LL_TIM_HSCLKSEL_FIHST_BIT   ( 1U ) // fIH is a half of fHOCO.
#define HAL_LL_TIM_MCKC_CKSELR_BIT      ( 0U ) // PLL is the main system clock.
#define HAL_LL_TIM_MCKC_RDIV0_BIT       ( 1U ) // fPLL is divided by 4 instead of 2.
#endif
#define HAL_LL_TIM_KB_CTL1_CE_BIT       ( 7U )
#define HAL_LL_TIM_KB_CTL1_CKS_BIT      ( 4U )
#define HAL_LL_TIM_KB_FLG_RSF_BIT       ( 0U )
#define HAL_LL_TIM_KB_TRG_RDT           ( 0x01U )
#define HAL_LL_TIM_KB_PRS_MAX           ( 5U )
#define HAL_LL_TIM_KB_PRS_MASK          ( 0x07U )
#endif

// -------------------------------------------------------------- PRIVATE TYPES
/*!< @brief TIM pin structure */
typedef struct
{
    hal_ll_pin_name_t pin;
    uint8_t af;
} hal_ll_tim_t;

/*!< @brief TIM hw specific structure */
typedef struct
{
    hal_ll_base_addr_t       base;          /*!< TDR of the slave channel, identifies the module. */
    hal_ll_tim_t             config;
    uint32_t                 max_period;    /*!< Counts per PWM period, TDR of the master channel + 1. */
    uint32_t                 freq_hz;
    hal_ll_pin_name_t        module_index;
    uint8_t                  pior_reg;      /*!< PIORn routing TO0p. */
    uint8_t                  pior_mask;     /*!< PIORn bits routing TO0p. */
    float                    duty_ratio;
} hal_ll_tim_hw_specifics_map_t;

/*!< @brief TIM hw specific error values */
typedef enum
{
    HAL_LL_TIM_SUCCESS = 0,
    HAL_LL_TIM_MODULE_ERROR,
    HAL_LL_TIM_WRONG_PIN,

    HAL_LL_TIM_ERROR = (-1)
} hal_ll_tim_err_t;

// ------------------------------------------------------------------ VARIABLES
/*!< @brief TIM hardware specific info, PIOR fields. */
static hal_ll_tim_hw_specifics_map_t hal_ll_tim_hw_specifics_map[] =
{
    #ifdef TIM_MODULE_0
    {HAL_LL_TIM0_BASE_ADDR, {HAL_LL_PIN_NC, 0}, 0, 0, hal_ll_tim_module_num(TIM_MODULE_0),
     HAL_LL_TIM0_PIOR_REG, HAL_LL_TIM0_PIOR_MASK, 0},
    #endif
    #ifdef TIM_MODULE_1
    {HAL_LL_TIM1_BASE_ADDR, {HAL_LL_PIN_NC, 0}, 0, 0, hal_ll_tim_module_num(TIM_MODULE_1),
     HAL_LL_TIM1_PIOR_REG, HAL_LL_TIM1_PIOR_MASK, 0},
    #endif
    #ifdef TIM_MODULE_2
    {HAL_LL_TIM2_BASE_ADDR, {HAL_LL_PIN_NC, 0}, 0, 0, hal_ll_tim_module_num(TIM_MODULE_2),
     HAL_LL_TIM2_PIOR_REG, HAL_LL_TIM2_PIOR_MASK, 0},
    #endif
    #ifdef TIM_MODULE_3
    {HAL_LL_TIM3_BASE_ADDR, {HAL_LL_PIN_NC, 0}, 0, 0, hal_ll_tim_module_num(TIM_MODULE_3),
     HAL_LL_TIM3_PIOR_REG, HAL_LL_TIM3_PIOR_MASK, 0},
    #endif
    #ifdef TIM_MODULE_4
    {HAL_LL_TIM4_BASE_ADDR, {HAL_LL_PIN_NC, 0}, 0, 0, hal_ll_tim_module_num(TIM_MODULE_4),
     HAL_LL_TIM4_PIOR_REG, HAL_LL_TIM4_PIOR_MASK, 0},
    #endif
    #ifdef TIM_MODULE_5
    {HAL_LL_TIM5_BASE_ADDR, {HAL_LL_PIN_NC, 0}, 0, 0, hal_ll_tim_module_num(TIM_MODULE_5),
     HAL_LL_TIM5_PIOR_REG, HAL_LL_TIM5_PIOR_MASK, 0},
    #endif
    #ifdef TIM_MODULE_6
    {HAL_LL_TIM6_BASE_ADDR, {HAL_LL_PIN_NC, 0}, 0, 0, hal_ll_tim_module_num(TIM_MODULE_6),
     HAL_LL_TIM6_PIOR_REG, HAL_LL_TIM6_PIOR_MASK, 0},
    #endif
    #ifdef TIM_MODULE_7
    {HAL_LL_TIM7_BASE_ADDR, {HAL_LL_PIN_NC, 0}, 0, 0, hal_ll_tim_module_num(TIM_MODULE_7),
     HAL_LL_TIM7_PIOR_REG, HAL_LL_TIM7_PIOR_MASK, 0},
    #endif
    #ifdef TIM_MODULE_8
    {HAL_LL_TIM8_BASE_ADDR, {HAL_LL_PIN_NC, 0}, 0, 0, hal_ll_tim_module_num(TIM_MODULE_8),
     HAL_LL_TIM8_PIOR_REG, HAL_LL_TIM8_PIOR_MASK, 0},
    #endif
    #ifdef TIM_MODULE_9
    {HAL_LL_TIM9_BASE_ADDR, {HAL_LL_PIN_NC, 0}, 0, 0, hal_ll_tim_module_num(TIM_MODULE_9),
     HAL_LL_TIM9_PIOR_REG, HAL_LL_TIM9_PIOR_MASK, 0},
    #endif

    {HAL_LL_MODULE_ERROR, {HAL_LL_PIN_NC, 0}, 0, 0, HAL_LL_PIN_NC, 0, 0, 0}
};

/*!< @brief Global handle variables used in functions */
static volatile hal_ll_tim_handle_register_t  *low_level_handle;
static volatile hal_ll_tim_hw_specifics_map_t *hal_ll_tim_hw_specifics_map_local;

#ifdef HAL_LL_TIM_EVEN_FIRST_MODULE
/*!< @brief Master channel of each module, only valid while the module is in use. */
static uint8_t hal_ll_tim_master[ TIM_MODULE_COUNT ];
#endif

// ---------------------------------------------- PRIVATE FUNCTION DECLARATIONS
/**
  * @brief  Initializes a TIM module at the hardware level.
  *
  * Configures the selected module according to its previously set configuration.
  * Enables the module in the MCU, sets appropriate pin alternate functions,
  * and initializes the module clock and period.
  *
  * @param  map: Pointer to the hardware-specific module configuration structure.
  * @return uint32_t: Counts per PWM period.
  */
static uint32_t hal_ll_tim_init( hal_ll_tim_hw_specifics_map_t *map );

/**
  * @brief  Enable TAU0 clock.
  *
  * The clock is only stopped if no TAU0 channel is running,
  * since all TIM modules share the unit.
  *
  * @param  map - Object specific context handler.
  * @param  hal_ll_state - True(enable clock)/False(disable clock).
  * @return None
  */
static void hal_ll_tim_module_enable( const hal_ll_tim_hw_specifics_map_t *map, bool hal_ll_state );

/**
  * @brief  Get local hardware specific map.
  *
  * Checks handle value and returns address of adequate
  * hal_ll_tim_hw_specifics_map array index.
  *
  * @param  handle - Object specific context handler.
  * @return hal_ll_tim_hw_specifics_map_t Map address.
  *
  * Returns pre-defined map index address based on handle value,
  * if handle is adequate.
  */
static hal_ll_tim_hw_specifics_map_t *hal_ll_get_specifics( handle_t handle );

/**
  * @brief  Check if pin is adequate.
  *
  * Checks tim pin the user has passed with pre-defined
  * pin in tim map.
  *
  * @param  pin - TIM pre-defined pin name.
  * @return hal_ll_pin_name_t Module index based on pin.
  *
  * Returns pre-defined module index from pin maps, if pin
  * is adequate.
  */
static hal_ll_pin_name_t hal_ll_tim_check_pin( hal_ll_pin_name_t pin, uint8_t *index,
                                               const hal_ll_tim_handle_register_t *handle_map );

/**
 * @brief  Maps new-found module specific values.
 *
 * Maps pin name and PIOR value for
 * TIM pin.
 *
 * @param[in]  module_index TIM HW module index -- 0,1,2...
 * @param[in]  index  TIM map index value
 *
 * @return  None
 */
static void hal_ll_tim_map_pin( uint8_t module_index, uint8_t index );

/**
  * @brief  Sets TIM pin alternate function state.
  *
  * Routes TO0p through the module's PIOR bits and sets the pin
  * as an output with a low latch, since the pin outputs
  * the latch ORed with the timer output.
  *
  * @param  map - Object specific context handler.
  * @param  hal_ll_state - Init/De-init
  * @return none
  */
static void hal_ll_tim_alternate_functions_set_state( hal_ll_tim_hw_specifics_map_t *map,
                                                      bool hal_ll_state );

/**
  * @brief  Calculate TIM period.
  *
  * Calculates the TPS0 prescaler and the number of counts per
  * PWM period. If another module sharing the prescaler is running,
  * its prescaler is kept and only the period is calculated.
  *
  * @param[in]  map - Object specific context handler.
  * @param[out] prs - Prescaler value for TPS0.
  * @return uint32_t - Counts per PWM period.
  */
static uint32_t hal_ll_tim_set_freq_bare_metal( hal_ll_tim_hw_specifics_map_t *map, uint8_t *prs );

/**
  * @brief  Calculate slave channel compare value.
  *
  * @param[in] map - Object specific context handler.
  * @return uint16_t - TDR value of the slave channel.
  */
static uint16_t hal_ll_tim_duty_count( const hal_ll_tim_hw_specifics_map_t *map );

/**
  * @brief  Initialize TIM module on hardware level.
  *
  * PWM function procedure.
  * The master channel runs in interval timer mode and sets the
  * period, the slave channel runs in one-count mode, is started
  * by the master and sets the duty.
  *
  * @param  map - Object specific context handler.
  * @return uint32_t - Counts per PWM period.
  */
static uint32_t hal_ll_tim_hw_init( hal_ll_tim_hw_specifics_map_t *map );

/**
  * @brief  Stop both channels of the module.
  *
  * Leaves the TO0p output at the inactive (low) level.
  *
  * @param  map - Object specific context handler.
  * @return none
  */
static void hal_ll_tim_stop_channels( const hal_ll_tim_hw_specifics_map_t *map );

#ifdef HAL_LL_TIM_EVEN_FIRST_MODULE
/**
  * @brief  Check if a module has a pin.
  *
  * @param  index - Module index.
  * @return bool - True if the module is in use.
  */
static bool hal_ll_tim_in_use( uint8_t index );

/**
  * @brief  Check if the pin routing of a module suits the other modules.
  *
  * One PIOR bit routes most of the outputs, so their pins
  * can only be used together if they need the same value.
  *
  * @param  index - Module index.
  * @param  af - Routing value.
  * @return bool - False if another module in use needs a different value.
  */
static bool hal_ll_tim_check_routing( uint8_t index, uint8_t af );

/**
  * @brief  Select the master channel for an output.
  *
  * It is the nearest even channel before the output which is not used
  * as an output itself. That way there is never another
  * master between an output and its master, which is not allowed.
  *
  * @param  channel - Output channel.
  * @return uint8_t - Master channel.
  */
static uint8_t hal_ll_tim_find_master( uint8_t channel );

/**
  * @brief  Get a master channel and all outputs which use it.
  *
  * @param  master - Master channel.
  * @return uint16_t - Channel mask.
  */
static uint16_t hal_ll_tim_group_channels( uint8_t master );

/**
  * @brief  Get all channels which use the given prescaler.
  *
  * @param  cks - 0 for CK00, 1 for CK01.
  * @return uint16_t - Channel mask.
  */
static uint16_t hal_ll_tim_clock_channels( uint8_t cks );

/**
  * @brief  Set the registers of a master channel and all outputs which use it.
  *
  * Outputs which are active stay active, but they start a new period.
  *
  * @param  map - Any of the modules, its frequency is used for all of them.
  * @return none
  */
static void hal_ll_tim_group_hw_init( const hal_ll_tim_hw_specifics_map_t *map );
#endif

#ifdef HAL_LL_TIM_KB_FIRST_MODULE
/**
  * @brief  Enable timer KB clock.
  *
  * The clock is only stopped if no other timer KB output is in use.
  *
  * @param  map - Object specific context handler.
  * @param  hal_ll_state - True(enable clock)/False(disable clock).
  * @return None
  */
static void hal_ll_tim_kb_module_enable( const hal_ll_tim_hw_specifics_map_t *map, bool hal_ll_state );

/**
  * @brief  Get the module which uses the other output of the same timer.
  *
  * @param  map - Object specific context handler.
  * @return hal_ll_tim_hw_specifics_map_t Map address, NULL if the other output is not in use.
  */
static hal_ll_tim_hw_specifics_map_t *hal_ll_tim_kb_get_partner( const hal_ll_tim_hw_specifics_map_t *map );

#ifdef HAL_LL_TIM_KB_SHARED_PIOR
/**
  * @brief  Find a routing value which suits both outputs of a timer.
  *
  * One PIOR field routes both outputs, so a pin of one output
  * can only be used with some of the pins of the other one.
  *
  * @param  map - Object specific context handler.
  * @param  pin - Pin for this output.
  * @param  af - Routing value, only written if there is one.
  * @return bool - False if the pin can't be used with the pin of the other output.
  */
static bool hal_ll_tim_kb_find_routing( const hal_ll_tim_hw_specifics_map_t *map, hal_ll_pin_name_t pin, uint8_t *af );
#endif

/**
  * @brief  Get timer KB source clock.
  *
  * @param[out] prs_max - Highest prescaler allowed with this clock.
  * @return uint32_t - Clock in Hz.
  */
static uint32_t hal_ll_tim_kb_clock( uint8_t *prs_max );

/**
  * @brief  Calculate timer KB period.
  *
  * The prescaler is kept if another timer which uses it is running.
  *
  * @param[in]  map - Object specific context handler.
  * @param[out] prs - Prescaler value for TPS2.
  * @return uint32_t - Counts per PWM period.
  */
static uint32_t hal_ll_tim_kb_set_freq_bare_metal( const hal_ll_tim_hw_specifics_map_t *map, uint8_t *prs );

/**
  * @brief  Write the duty of one output.
  *
  * While the timer counts, the new value is used from the next period.
  *
  * @param  map - Object specific context handler.
  * @return none
  */
static void hal_ll_tim_kb_write_duty( const hal_ll_tim_hw_specifics_map_t *map );

/**
  * @brief  Initialize one timer KB output in standalone PWM mode.
  *
  * Both outputs of one timer have the same period, so the
  * last selected frequency applies to both, and each keeps its duty.
  *
  * @param  map - Object specific context handler.
  * @return uint32_t - Counts per PWM period.
  */
static uint32_t hal_ll_tim_kb_hw_init( hal_ll_tim_hw_specifics_map_t *map );

/**
  * @brief  Start one timer KB output.
  *
  * @param  map - Object specific context handler.
  * @return none
  */
static void hal_ll_tim_kb_start( const hal_ll_tim_hw_specifics_map_t *map );

/**
  * @brief  Stop one timer KB output at low level.
  *
  * The timer itself is stopped if the other output is not active.
  *
  * @param  map - Object specific context handler.
  * @return none
  */
static void hal_ll_tim_kb_stop( const hal_ll_tim_hw_specifics_map_t *map );
#endif

// ------------------------------------------------ PUBLIC FUNCTION DEFINITIONS
hal_ll_err_t hal_ll_tim_register_handle( hal_ll_pin_name_t pin, hal_ll_tim_handle_register_t *handle_map,
                                                                uint8_t *hal_module_id ) {

    uint8_t index;
    uint16_t pin_check_result;

    if ( ( pin_check_result = hal_ll_tim_check_pin( pin, &index, handle_map ) ) == HAL_LL_PIN_NC ) {
        return HAL_LL_TIM_WRONG_PIN;
    }

    #ifdef HAL_LL_TIM_KB_SHARED_PIOR
    if ( hal_ll_tim_is_kb( hal_ll_tim_hw_specifics_map[ pin_check_result ].module_index ) ) {
        uint8_t af;

        if ( !hal_ll_tim_kb_find_routing( &hal_ll_tim_hw_specifics_map[ pin_check_result ], pin, &af ) ) {
            return HAL_LL_TIM_WRONG_PIN;
        }
    }
    #endif

    #ifdef HAL_LL_TIM_EVEN_FIRST_MODULE
    if ( !hal_ll_tim_check_routing( ( uint8_t )pin_check_result, hal_ll_tim_pin_map[ index ].af ) ) {
        return HAL_LL_TIM_WRONG_PIN;
    }
    #endif

    if ( hal_ll_tim_hw_specifics_map[ pin_check_result].config.pin != pin ) {
        hal_ll_tim_alternate_functions_set_state( &hal_ll_tim_hw_specifics_map[ pin_check_result ], false );

        hal_ll_tim_map_pin( pin_check_result, index );

        hal_ll_tim_alternate_functions_set_state( &hal_ll_tim_hw_specifics_map[ pin_check_result ], true );

        handle_map[ pin_check_result ].init_ll_state = false;

        hal_ll_module_state[ pin_check_result ].init_ll_state = false;
    }

    *hal_module_id = pin_check_result;

    hal_ll_module_state[ pin_check_result ].hal_ll_tim_handle =
                        ( handle_t * )( void * )&hal_ll_tim_hw_specifics_map[ pin_check_result ].base;

    handle_map[ pin_check_result ].hal_ll_tim_handle =
                        ( handle_t * )( void * )&hal_ll_module_state[ pin_check_result ].hal_ll_tim_handle;

    return HAL_LL_TIM_SUCCESS;
}

hal_ll_err_t hal_ll_module_configure_tim( handle_t *handle ) {
    hal_ll_tim_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_tim_get_module_state_address );
    hal_ll_tim_handle_register_t *hal_handle = (hal_ll_tim_handle_register_t *)*handle;
    uint8_t pin_check_result = hal_ll_tim_hw_specifics_map_local->module_index;

    ( void )hal_ll_tim_init( hal_ll_tim_hw_specifics_map_local );

    hal_ll_module_state[ pin_check_result ].hal_ll_tim_handle =
                         (handle_t *)(void *)&hal_ll_tim_hw_specifics_map[ pin_check_result ].base;
    hal_ll_module_state[ pin_check_result ].init_ll_state = true;
    hal_handle->init_ll_state = true;

    return HAL_LL_TIM_SUCCESS;
}

uint32_t hal_ll_tim_set_freq( handle_t *handle, uint32_t freq_hz ) {
    low_level_handle = hal_ll_tim_get_handle;
    hal_ll_tim_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_tim_get_module_state_address );
    volatile hal_ll_tau_base_handle_t *hal_ll_hw_reg = hal_ll_tim_get_base_struct( HAL_LL_TAU0_BASE_ADDR );
    uint8_t module_index = hal_ll_tim_hw_specifics_map_local->module_index;
    bool running;

    low_level_handle->init_ll_state = false;

    hal_ll_tim_hw_specifics_map_local->freq_hz = freq_hz;

    #ifdef HAL_LL_TIM_KB_FIRST_MODULE
    if ( hal_ll_tim_is_kb( module_index ) ) {
        // Outputs which are active stay active.
        ( void )hal_ll_tim_init( hal_ll_tim_hw_specifics_map_local );
        low_level_handle->init_ll_state = true;

        return hal_ll_tim_hw_specifics_map_local->max_period;
    }
    #endif

    #ifdef HAL_LL_TIM_EVEN_FIRST_MODULE
    // Outputs which are active stay active.
    running = false;
    #else
    // TMR0n can't be rewritten while counting, so the channels are stopped and restarted.
    running = ( 0U != ( read_reg( &hal_ll_hw_reg->te ) & hal_ll_tim_channels( module_index ) ) );
    #endif

    ( void )hal_ll_tim_init( hal_ll_tim_hw_specifics_map_local );

    if ( running ) {
        write_reg( &hal_ll_hw_reg->ts, hal_ll_tim_channels( module_index ) );
    }

    low_level_handle->init_ll_state = true;

    return hal_ll_tim_hw_specifics_map_local->max_period;
}

hal_ll_err_t hal_ll_tim_set_duty( handle_t *handle, float duty_ratio ) {
    low_level_handle = hal_ll_tim_get_handle;
    hal_ll_tim_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_tim_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR == hal_ll_tim_hw_specifics_map_local->base ) {
        return HAL_LL_TIM_MODULE_ERROR;
    }

    hal_ll_tim_hw_specifics_map_local->duty_ratio = duty_ratio;

    #ifdef HAL_LL_TIM_KB_FIRST_MODULE
    if ( hal_ll_tim_is_kb( hal_ll_tim_hw_specifics_map_local->module_index ) ) {
        hal_ll_tim_kb_write_duty( hal_ll_tim_hw_specifics_map_local );

        return HAL_LL_TIM_SUCCESS;
    }
    #endif

    // TDR0p may be changed at any time, it is loaded on the next INTTM0n of the master channel.
    write_reg( hal_ll_tim_reg16( hal_ll_tim_hw_specifics_map_local->base ),
               hal_ll_tim_duty_count( hal_ll_tim_hw_specifics_map_local ) );

    return HAL_LL_TIM_SUCCESS;
}

hal_ll_err_t hal_ll_tim_start( handle_t *handle ) {
    low_level_handle = hal_ll_tim_get_handle;
    hal_ll_tim_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_tim_get_module_state_address );
    volatile hal_ll_tau_base_handle_t *hal_ll_hw_reg = hal_ll_tim_get_base_struct( HAL_LL_TAU0_BASE_ADDR );
    uint8_t module_index = hal_ll_tim_hw_specifics_map_local->module_index;

    if ( HAL_LL_MODULE_ERROR == hal_ll_tim_hw_specifics_map_local->base ) {
        return HAL_LL_TIM_MODULE_ERROR;
    }

    #ifdef HAL_LL_TIM_KB_FIRST_MODULE
    if ( hal_ll_tim_is_kb( module_index ) ) {
        hal_ll_tim_kb_start( hal_ll_tim_hw_specifics_map_local );

        return HAL_LL_TIM_SUCCESS;
    }
    #endif

    set_reg_bit( &hal_ll_hw_reg->toe, hal_ll_tim_slave_channel( module_index ) );

    #ifdef HAL_LL_TIM_EVEN_FIRST_MODULE
    // The channels already count if another output with the same master is active.
    if ( hal_ll_tim_channels( module_index ) == ( read_reg( &hal_ll_hw_reg->te ) & hal_ll_tim_channels( module_index ) ) ) {
        return HAL_LL_TIM_SUCCESS;
    }
    #endif

    // Master and slave must be started at the same time.
    write_reg( &hal_ll_hw_reg->ts, hal_ll_tim_channels( module_index ) );

    return HAL_LL_TIM_SUCCESS;
}

hal_ll_err_t hal_ll_tim_stop( handle_t *handle ) {
    low_level_handle = hal_ll_tim_get_handle;
    hal_ll_tim_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_tim_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR == hal_ll_tim_hw_specifics_map_local->base ) {
        return HAL_LL_TIM_MODULE_ERROR;
    }

    hal_ll_tim_stop_channels( hal_ll_tim_hw_specifics_map_local );

    return HAL_LL_TIM_SUCCESS;
}

void hal_ll_tim_close( handle_t *handle ) {

    low_level_handle = hal_ll_tim_get_handle;
    hal_ll_tim_hw_specifics_map_local = hal_ll_get_specifics(hal_ll_tim_get_module_state_address);

    if( low_level_handle->hal_ll_tim_handle != NULL ) {
        low_level_handle->hal_ll_tim_handle = NULL;
        low_level_handle->hal_drv_tim_handle = NULL;

        low_level_handle->init_ll_state = false;

        hal_ll_tim_hw_specifics_map_local->max_period = 0;
        hal_ll_tim_hw_specifics_map_local->freq_hz = 0;
        hal_ll_tim_hw_specifics_map_local->duty_ratio = 0;

        hal_ll_tim_module_enable( hal_ll_tim_hw_specifics_map_local, true );
        hal_ll_tim_stop_channels( hal_ll_tim_hw_specifics_map_local );
        #ifdef HAL_LL_TIM_EVEN_FIRST_MODULE
        // The channel still counts if another output with the same master is active.
        write_reg( &hal_ll_tim_get_base_struct( HAL_LL_TAU0_BASE_ADDR )->tt,
                   ( uint16_t )1U << hal_ll_tim_slave_channel( hal_ll_tim_hw_specifics_map_local->module_index ) );
        #endif
        hal_ll_tim_alternate_functions_set_state( hal_ll_tim_hw_specifics_map_local, false );
        hal_ll_tim_module_enable( hal_ll_tim_hw_specifics_map_local, false );

        hal_ll_tim_hw_specifics_map_local->config.pin = HAL_LL_PIN_NC;
        hal_ll_tim_hw_specifics_map_local->config.af = 0;
    }
}

// ----------------------------------------------- PRIVATE FUNCTION DEFINITIONS
static hal_ll_pin_name_t hal_ll_tim_check_pin( hal_ll_pin_name_t pin, uint8_t *index,
                                                const hal_ll_tim_handle_register_t *handle_map ) {
    hal_ll_pin_name_t pin_num;
    uint8_t index_counter = 0;
    uint8_t hal_ll_module_id = 0;
    uint16_t map_size = ( sizeof( hal_ll_tim_pin_map ) / sizeof( hal_ll_tim_pin_map_t ) );

    if ( HAL_LL_PIN_NC == pin ) {
        return HAL_LL_PIN_NC;
    }

    for ( pin_num = 0; pin_num < map_size; pin_num++ ) {
        if ( hal_ll_tim_pin_map[ pin_num ].pin == pin ) {
            hal_ll_module_id = hal_ll_tim_pin_map[ pin_num ].module_index;

            for ( uint8_t map_member = 0; map_member <= ( uint8_t )TIM_MODULE_COUNT; map_member++ ) {
                if ( hal_ll_tim_hw_specifics_map[map_member].module_index ==  hal_ll_module_id ) {
                    hal_ll_module_id = map_member;
                    break;
                }
            }

            *index = pin_num;

            // A pin which is opened again keeps its module, some pins are outputs of two modules.
            if ( ( NULL == handle_map[hal_ll_module_id].hal_drv_tim_handle ) ||
                 ( pin == hal_ll_tim_hw_specifics_map[hal_ll_module_id].config.pin ) ) {
                return hal_ll_module_id;
            } else if ( TIM_MODULE_COUNT == ++index_counter ) {
                return --index_counter;
            } else {
                // Module is taken, keep looking for another one with these pins.
            }
        }
    }
    if ( 0U != index_counter ) {
        return hal_ll_module_id;
    } else {
        return HAL_LL_PIN_NC;
    }
}

static hal_ll_tim_hw_specifics_map_t *hal_ll_get_specifics( handle_t handle ) {

    uint8_t hal_ll_module_count = sizeof( hal_ll_module_state ) / ( sizeof( hal_ll_tim_handle_register_t ) );
    static uint8_t hal_ll_module_error = sizeof( hal_ll_module_state ) / ( sizeof( hal_ll_tim_handle_register_t ) );
    // Read once, the handle is reached through several pointers.
    const hal_ll_base_addr_t base = hal_ll_tim_get_base_from_hal_handle;

    while( 0U != hal_ll_module_count-- ) {
        if ( base == hal_ll_tim_hw_specifics_map [ hal_ll_module_count ].base ) {
            return &hal_ll_tim_hw_specifics_map[ hal_ll_module_count ];
        }
    }

    return &hal_ll_tim_hw_specifics_map[ hal_ll_module_error ];
}

static void hal_ll_tim_module_enable ( const hal_ll_tim_hw_specifics_map_t *map, bool hal_ll_state ) {
    const volatile hal_ll_tau_base_handle_t *hal_ll_hw_reg = hal_ll_tim_get_base_struct( HAL_LL_TAU0_BASE_ADDR );

    #ifdef HAL_LL_TIM_KB_FIRST_MODULE
    if ( hal_ll_tim_is_kb( map->module_index ) ) {
        hal_ll_tim_kb_module_enable( map, hal_ll_state );

        return;
    }
    #endif

    if ( hal_ll_state ) {
        // TAU0RES shares the PER0 bit position in PRR0.
        clear_reg_bit( hal_ll_tim_reg8( HAL_LL_TIM_PRR0_ADDR ), PER0_TAU0EN_POS );
        set_reg_bit( hal_ll_tim_reg8( HAL_LL_TIM_PER0_ADDR ), PER0_TAU0EN_POS );
    } else if ( !read_reg( &hal_ll_hw_reg->te ) ) {
        // All TIM modules share TAU0, keep the clock while any channel runs.
        clear_reg_bit( hal_ll_tim_reg8( HAL_LL_TIM_PER0_ADDR ), PER0_TAU0EN_POS );
    } else {
        // Another channel is still running.
    }
}

static void hal_ll_tim_map_pin( uint8_t module_index, uint8_t index ) {
    // Map new pin.
    hal_ll_tim_hw_specifics_map[ module_index ].config.pin = hal_ll_tim_pin_map[ index ].pin;
    hal_ll_tim_hw_specifics_map[ module_index ].config.af = hal_ll_tim_pin_map[ index ].af;
}

static void hal_ll_tim_alternate_functions_set_state( hal_ll_tim_hw_specifics_map_t *map, bool hal_ll_state ) {
    module_struct module;

    if ( map->config.pin != HAL_LL_PIN_NC ) {
        if ( hal_ll_state ) {
            #ifdef HAL_LL_TIM_KB_SHARED_PIOR
            if ( hal_ll_tim_is_kb( map->module_index ) ) {
                ( void )hal_ll_tim_kb_find_routing( map, map->config.pin, &map->config.af );
            }
            #endif
            hal_ll_pior_route( map->pior_reg, map->pior_mask, map->config.af );
        }

        module.pins[0] = map->config.pin;
        module.pins[1] = GPIO_MODULE_STRUCT_END;

        // Digital output configuration clears the port latch, TO0p needs it low.
        module.configs[0] = GPIO_CFG_DIGITAL_OUTPUT;
        module.configs[1] = GPIO_MODULE_STRUCT_END;

        hal_ll_gpio_module_struct_init( &module, hal_ll_state );
    }
}

static uint32_t hal_ll_tim_set_freq_bare_metal( hal_ll_tim_hw_specifics_map_t *map, uint8_t *prs ) {
    volatile hal_ll_tau_base_handle_t *hal_ll_hw_reg = hal_ll_tim_get_base_struct( HAL_LL_TAU0_BASE_ADDR );
    uint8_t cks_shift = hal_ll_tim_cks( map->module_index ) << 2U;
    uint32_t freq_hz = ( 0U != map->freq_hz ) ? map->freq_hz : 1U;
    uint32_t period = 1;
    uint16_t other_channels;
    bool prs_locked;

    // TPS0 CK0k bits must not change while a channel using CK0k runs, use its setting then.
    other_channels = hal_ll_tim_cks_channels( map->module_index );
    other_channels &= ( uint16_t )~hal_ll_tim_channels( map->module_index );
    prs_locked = ( 0U != ( read_reg( &hal_ll_hw_reg->te ) & other_channels ) );
    *prs = prs_locked ? ( ( read_reg( &hal_ll_hw_reg->tps ) >> cks_shift ) & HAL_LL_TIM_PRS_MASK ) : 0U;

    // The lowest prescaler that fits keeps the most duty resolution.
    while ( *prs <= HAL_LL_TIM_PRS_MAX ) {
        period = ( ( HAL_LL_TIM_FCLK_HZ >> *prs ) + ( freq_hz / 2U ) ) / freq_hz;

        if ( ( period <= HAL_LL_TIM_PERIOD_MAX ) || prs_locked ) {
            break;
        }
        ( *prs )++;
    }

    // Requested frequency is below the slowest setting, use the slowest one.
    if ( *prs > HAL_LL_TIM_PRS_MAX ) {
        *prs = HAL_LL_TIM_PRS_MAX;
    }
    if ( period > HAL_LL_TIM_PERIOD_MAX ) {
        period = HAL_LL_TIM_PERIOD_MAX;
    } else if ( 0U == period ) {
        period = 1;
    } else {
        // Period is within the counter range.
    }

    return period;
}

static uint16_t hal_ll_tim_duty_count( const hal_ll_tim_hw_specifics_map_t *map ) {
    // 0% output: TDR0p = 0, 100% output: TDR0p >= TDR0n + 1.
    float duty_counts = ( map->duty_ratio * ( float )map->max_period ) + 0.5f;
    uint32_t count = ( uint32_t )duty_counts;

    if ( count > 0xFFFFU ) {
        count = 0xFFFFU;
    }

    return ( uint16_t )count;
}

static void hal_ll_tim_stop_channels( const hal_ll_tim_hw_specifics_map_t *map ) {
    volatile hal_ll_tau_base_handle_t *hal_ll_hw_reg = hal_ll_tim_get_base_struct( HAL_LL_TAU0_BASE_ADDR );
    uint8_t slave = hal_ll_tim_slave_channel( map->module_index );

    #ifdef HAL_LL_TIM_KB_FIRST_MODULE
    if ( hal_ll_tim_is_kb( map->module_index ) ) {
        hal_ll_tim_kb_stop( map );

        return;
    }
    #endif

    #ifdef HAL_LL_TIM_EVEN_FIRST_MODULE
    clear_reg_bit( &hal_ll_hw_reg->toe, slave );
    clear_reg_bit( &hal_ll_hw_reg->to, slave );

    // The channels keep counting for other active outputs with the same master.
    if ( 0U != ( read_reg( &hal_ll_hw_reg->toe ) & hal_ll_tim_channels( map->module_index ) ) ) {
        return;
    }
    #endif

    // Master and slave must be stopped at the same time, TT0 is a trigger register.
    write_reg( &hal_ll_hw_reg->tt, hal_ll_tim_channels( map->module_index ) );

    // TO0p keeps its last level after stopping, force it inactive.
    clear_reg_bit( &hal_ll_hw_reg->toe, slave );
    clear_reg_bit( &hal_ll_hw_reg->to, slave );
}

#ifdef HAL_LL_TIM_EVEN_FIRST_MODULE
static bool hal_ll_tim_in_use( uint8_t index ) {
    return ( HAL_LL_PIN_NC != hal_ll_tim_hw_specifics_map[ index ].config.pin );
}

static bool hal_ll_tim_check_routing( uint8_t index, uint8_t af ) {
    const hal_ll_tim_hw_specifics_map_t *map = &hal_ll_tim_hw_specifics_map[ index ];

    for ( uint8_t i = 0; i < ( uint8_t )TIM_MODULE_COUNT; i++ ) {
        const hal_ll_tim_hw_specifics_map_t *other = &hal_ll_tim_hw_specifics_map[ i ];

        if ( ( i != index ) && hal_ll_tim_in_use( i ) && ( other->pior_reg == map->pior_reg ) &&
             ( 0U != ( other->pior_mask & map->pior_mask ) ) && ( other->config.af != af ) ) {
            return false;
        }
    }

    return true;
}

static uint8_t hal_ll_tim_find_master( uint8_t channel ) {
    uint8_t master = ( uint8_t )( ( channel - 1U ) & 0xFEU );
    uint8_t i = 0;

    // Channel 0 is never an output of a module, so there always is a master.
    while ( ( i < ( uint8_t )TIM_MODULE_COUNT ) && ( 0U != master ) ) {
        if ( hal_ll_tim_in_use( i ) && ( master == hal_ll_tim_slave_channel( i ) ) ) {
            master -= 2U;
            i = 0;
        } else {
            i++;
        }
    }

    return master;
}

static uint16_t hal_ll_tim_group_channels( uint8_t master ) {
    uint16_t channels = ( uint16_t )1U << master;

    for ( uint8_t i = 0; i < ( uint8_t )TIM_MODULE_COUNT; i++ ) {
        if ( hal_ll_tim_in_use( i ) && ( master == hal_ll_tim_master[ i ] ) ) {
            channels |= ( uint16_t )1U << hal_ll_tim_slave_channel( i );
        }
    }

    return channels;
}

static uint16_t hal_ll_tim_clock_channels( uint8_t cks ) {
    const volatile hal_ll_tau_base_handle_t *hal_ll_hw_reg = hal_ll_tim_get_base_struct( HAL_LL_TAU0_BASE_ADDR );
    uint16_t selection = ( 0U != cks ) ? HAL_LL_TIM_TMR_CKS_CK1 : 0U;
    uint16_t channels = 0;

    // Channels 1 and 3 can also use CK02 and CK03, which have their own prescalers.
    for ( uint8_t i = 0; i < HAL_LL_TIM_CHANNEL_COUNT; i++ ) {
        if ( selection == ( read_reg( &hal_ll_hw_reg->tmr[ i ] ) & HAL_LL_TIM_TMR_CKS_MASK ) ) {
            channels |= ( uint16_t )1U << i;
        }
    }

    return channels;
}

static void hal_ll_tim_group_hw_init( const hal_ll_tim_hw_specifics_map_t *map ) {
    volatile hal_ll_tau_base_handle_t *hal_ll_hw_reg = hal_ll_tim_get_base_struct( HAL_LL_TAU0_BASE_ADDR );
    uint8_t master = hal_ll_tim_master_channel( map->module_index );
    uint8_t cks_shift = hal_ll_tim_cks( map->module_index ) << 2U;
    uint16_t cks = ( 0U != cks_shift ) ? HAL_LL_TIM_TMR_CKS_CK1 : 0U;
    uint16_t channels = hal_ll_tim_channels( map->module_index );
    uint16_t active = read_reg( &hal_ll_hw_reg->toe ) & channels;
    uint32_t freq_hz = map->freq_hz;
    uint32_t period;
    uint8_t prs;

    // TMR0n may only be written while TE0n = 0. Outputs are low while the channels are stopped.
    write_reg( &hal_ll_hw_reg->tt, channels );
    clear_reg_bits( &hal_ll_hw_reg->toe, channels );
    clear_reg_bits( &hal_ll_hw_reg->to, channels );

    period = hal_ll_tim_set_freq_bare_metal( &hal_ll_tim_hw_specifics_map[ map->module_index ], &prs );

    // Only the CK00/CK01 nibble of this master, left alone if it is already set.
    if ( ( ( read_reg( &hal_ll_hw_reg->tps ) >> cks_shift ) & HAL_LL_TIM_PRS_MASK ) != prs ) {
        clear_reg_bits( &hal_ll_hw_reg->tps, ( uint16_t )( ( uint16_t )HAL_LL_TIM_PRS_MASK << cks_shift ) );
        set_reg_bits( &hal_ll_hw_reg->tps, ( uint16_t )( ( uint16_t )prs << cks_shift ) );
    }

    // Channel 0 has no MASTER bit, it is always a master. Period = (TDR0n + 1) counts.
    write_reg( &hal_ll_hw_reg->tmr[ master ],
               cks | HAL_LL_TIM_TMR_MD_INTERVAL_INT | ( ( 0U != master ) ? HAL_LL_TIM_TMR_MASTER : 0U ) );
    write_reg( hal_ll_tim_reg16( hal_ll_tim_even_tdr( master ) ), ( uint16_t )( period - 1U ) );

    // Master output unused, slaves in slave channel output mode, active high.
    clear_reg_bits( &hal_ll_hw_reg->tol, channels );
    set_reg_bits( &hal_ll_hw_reg->tom, channels );
    clear_reg_bit( &hal_ll_hw_reg->tom, master );

    for ( uint8_t i = 0; i < ( uint8_t )TIM_MODULE_COUNT; i++ ) {
        hal_ll_tim_hw_specifics_map_t *slave = &hal_ll_tim_hw_specifics_map[ i ];

        if ( hal_ll_tim_in_use( i ) && ( master == hal_ll_tim_master[ i ] ) ) {
            slave->freq_hz = freq_hz;
            slave->max_period = period;

            // The same clock as the master, started by its interrupt, duty = TDR0p counts.
            write_reg( &hal_ll_hw_reg->tmr[ hal_ll_tim_slave_channel( i ) ],
                       cks | HAL_LL_TIM_TMR_STS_MASTER_INT | HAL_LL_TIM_TMR_MD_ONE_COUNT_RT );
            write_reg( hal_ll_tim_reg16( slave->base ), hal_ll_tim_duty_count( slave ) );
        }
    }

    if ( 0U != active ) {
        set_reg_bits( &hal_ll_hw_reg->toe, active );
        write_reg( &hal_ll_hw_reg->ts, channels );
    }
}

static uint32_t hal_ll_tim_hw_init( hal_ll_tim_hw_specifics_map_t *map ) {
    const volatile hal_ll_tau_base_handle_t *hal_ll_hw_reg = hal_ll_tim_get_base_struct( HAL_LL_TAU0_BASE_ADDR );
    uint8_t own = ( uint8_t )map->module_index;
    const hal_ll_tim_hw_specifics_map_t *partner = NULL;
    uint16_t changed = 0;

    // This output may be a master for other outputs so far, or a closed one may be a better master now.
    for ( uint8_t i = 0; i < ( uint8_t )TIM_MODULE_COUNT; i++ ) {
        if ( hal_ll_tim_in_use( i ) ) {
            uint8_t master = hal_ll_tim_find_master( hal_ll_tim_slave_channel( i ) );

            if ( master != hal_ll_tim_master[ i ] ) {
                hal_ll_tim_master[ i ] = master;
                changed |= ( uint16_t )1U << master;
            }
        }
    }

    for ( uint8_t i = 0; i < ( uint8_t )TIM_MODULE_COUNT; i++ ) {
        if ( ( i != own ) && hal_ll_tim_in_use( i ) && ( hal_ll_tim_master[ i ] == hal_ll_tim_master[ own ] ) ) {
            partner = &hal_ll_tim_hw_specifics_map[ i ];
        }
    }

    // Without a selected frequency, the period of the other outputs is not touched.
    if ( ( NULL != partner ) && ( 0U == map->freq_hz ) ) {
        map->freq_hz = partner->freq_hz;
    }

    // Other outputs run undisturbed if nothing changes for them.
    if ( ( NULL != partner ) && ( 0U == ( changed & ( ( uint16_t )1U << hal_ll_tim_master[ own ] ) ) ) &&
         ( map->freq_hz == partner->freq_hz ) &&
         ( hal_ll_tim_channels( own ) == ( read_reg( &hal_ll_hw_reg->te ) & hal_ll_tim_channels( own ) ) ) ) {
        map->max_period = partner->max_period;
        write_reg( hal_ll_tim_reg16( map->base ), hal_ll_tim_duty_count( map ) );
    } else {
        hal_ll_tim_group_hw_init( map );
    }

    // Outputs which got another master and don't share it with this one.
    changed &= ( uint16_t )~( ( uint16_t )1U << hal_ll_tim_master[ own ] );
    for ( uint8_t i = 0; i < ( uint8_t )TIM_MODULE_COUNT; i++ ) {
        if ( hal_ll_tim_in_use( i ) && ( 0U != ( changed & ( ( uint16_t )1U << hal_ll_tim_master[ i ] ) ) ) ) {
            hal_ll_tim_group_hw_init( &hal_ll_tim_hw_specifics_map[ i ] );
            changed &= ( uint16_t )~( ( uint16_t )1U << hal_ll_tim_master[ i ] );
        }
    }

    return map->max_period;
}
#else
static uint32_t hal_ll_tim_hw_init( hal_ll_tim_hw_specifics_map_t *map ) {
    volatile hal_ll_tau_base_handle_t *hal_ll_hw_reg = hal_ll_tim_get_base_struct( HAL_LL_TAU0_BASE_ADDR );
    uint8_t master = hal_ll_tim_master_channel( map->module_index );
    uint8_t slave = hal_ll_tim_slave_channel( map->module_index );
    uint8_t cks_shift = hal_ll_tim_cks( map->module_index ) << 2U;
    uint16_t cks = ( 0U != hal_ll_tim_cks( map->module_index ) ) ? HAL_LL_TIM_TMR_CKS_CK1 : 0U;
    uint16_t master_mode = cks | HAL_LL_TIM_TMR_MD_INTERVAL_INT;
    uint8_t prs;

    // TMR0n may only be written while TE0n = 0.
    hal_ll_tim_stop_channels( map );

    map->max_period = hal_ll_tim_set_freq_bare_metal( map, &prs );

    // Only this module's own CK00/CK01 nibble, left alone if another module already set it.
    if ( ( ( read_reg( &hal_ll_hw_reg->tps ) >> cks_shift ) & HAL_LL_TIM_PRS_MASK ) != prs ) {
        clear_reg_bits( &hal_ll_hw_reg->tps, ( uint16_t )( ( uint16_t )HAL_LL_TIM_PRS_MASK << cks_shift ) );
        set_reg_bits( &hal_ll_hw_reg->tps, ( uint16_t )( ( uint16_t )prs << cks_shift ) );
    }

    // Channel 0 has no MASTER bit, it is always a master.
    if ( 0U != master ) {
        master_mode |= HAL_LL_TIM_TMR_MASTER;
    }
    write_reg( &hal_ll_hw_reg->tmr[ master ], master_mode );
    // Slave uses the same clock as the master, 16-bit mode (SPLIT = 0 on channels 1 and 3).
    write_reg( &hal_ll_hw_reg->tmr[ slave ], cks | HAL_LL_TIM_TMR_STS_MASTER_INT | HAL_LL_TIM_TMR_MD_ONE_COUNT_RT );

    // Period = (TDR0n + 1) counts, duty = TDR0p counts.
    write_reg( hal_ll_tim_reg16( hal_ll_tim_master_tdr( map->base ) ), ( uint16_t )( map->max_period - 1U ) );
    write_reg( hal_ll_tim_reg16( map->base ), hal_ll_tim_duty_count( map ) );

    // Master output unused, slave in slave channel output mode, active high, starting low.
    clear_reg_bit( &hal_ll_hw_reg->tom, master );
    clear_reg_bit( &hal_ll_hw_reg->tol, master );
    clear_reg_bit( &hal_ll_hw_reg->toe, master );
    set_reg_bit( &hal_ll_hw_reg->tom, slave );
    clear_reg_bit( &hal_ll_hw_reg->tol, slave );
    clear_reg_bit( &hal_ll_hw_reg->to, slave );
    set_reg_bit( &hal_ll_hw_reg->toe, slave );

    return map->max_period;
}
#endif

static uint32_t hal_ll_tim_init( hal_ll_tim_hw_specifics_map_t *map ) {

    hal_ll_tim_module_enable( map, true );
    hal_ll_tim_alternate_functions_set_state( map, true );

    #ifdef HAL_LL_TIM_KB_FIRST_MODULE
    if ( hal_ll_tim_is_kb( map->module_index ) ) {
        return hal_ll_tim_kb_hw_init( map );
    }
    #endif

    return hal_ll_tim_hw_init( map );
}

#ifdef HAL_LL_TIM_KB_FIRST_MODULE
static void hal_ll_tim_kb_module_enable( const hal_ll_tim_hw_specifics_map_t *map, bool hal_ll_state ) {
    bool in_use = false;

    if ( hal_ll_state ) {
        // TKBRES shares the PER2 bit position in PRR2.
        clear_reg_bit( hal_ll_tim_reg8( HAL_LL_TIM_PRR2_ADDR ), HAL_LL_TIM_PER2_TKBEN_BIT );
        set_reg_bit( hal_ll_tim_reg8( HAL_LL_TIM_PER2_ADDR ), HAL_LL_TIM_PER2_TKBEN_BIT );

        return;
    }

    for ( uint8_t i = HAL_LL_TIM_KB_FIRST_MODULE; i < ( uint8_t )TIM_MODULE_COUNT; i++ ) {
        if ( ( i != map->module_index ) && ( HAL_LL_PIN_NC != hal_ll_tim_hw_specifics_map[ i ].config.pin ) ) {
            in_use = true;
        }
    }

    if ( !in_use ) {
        clear_reg_bit( hal_ll_tim_reg8( HAL_LL_TIM_PER2_ADDR ), HAL_LL_TIM_PER2_TKBEN_BIT );
    }
}

static hal_ll_tim_hw_specifics_map_t *hal_ll_tim_kb_get_partner( const hal_ll_tim_hw_specifics_map_t *map ) {
    // Outputs of one timer are neighbours in the map.
    uint8_t offset = ( uint8_t )( ( map->module_index - HAL_LL_TIM_KB_FIRST_MODULE ) ^ 1U );
    hal_ll_tim_hw_specifics_map_t *partner = &hal_ll_tim_hw_specifics_map[ HAL_LL_TIM_KB_FIRST_MODULE + offset ];

    return ( HAL_LL_PIN_NC != partner->config.pin ) ? partner : NULL;
}

#ifdef HAL_LL_TIM_KB_SHARED_PIOR
static bool hal_ll_tim_kb_find_routing( const hal_ll_tim_hw_specifics_map_t *map, hal_ll_pin_name_t pin, uint8_t *af ) {
    const hal_ll_tim_hw_specifics_map_t *partner = hal_ll_tim_kb_get_partner( map );
    uint16_t map_size = ( sizeof( hal_ll_tim_pin_map ) / sizeof( hal_ll_tim_pin_map_t ) );

    // A single output has nothing to match.
    if ( NULL == partner ) {
        return true;
    }

    for ( uint16_t i = 0; i < map_size; i++ ) {
        if ( ( hal_ll_tim_pin_map[ i ].module_index == map->module_index ) && ( hal_ll_tim_pin_map[ i ].pin == pin ) ) {
            for ( uint16_t j = 0; j < map_size; j++ ) {
                if ( ( hal_ll_tim_pin_map[ j ].module_index == partner->module_index ) &&
                     ( hal_ll_tim_pin_map[ j ].pin == partner->config.pin ) &&
                     ( hal_ll_tim_pin_map[ j ].af == hal_ll_tim_pin_map[ i ].af ) ) {
                    *af = hal_ll_tim_pin_map[ i ].af;

                    return true;
                }
            }
        }
    }

    return false;
}
#endif

static uint32_t hal_ll_tim_kb_clock( uint8_t *prs_max ) {
    uint32_t clock_hz = HAL_LL_TIM_FCLK_HZ;

    *prs_max = HAL_LL_TIM_KB_PRS_MAX;

    #ifdef HAL_LL_TIM_KB_FRQSEL4
    if ( 0U != check_reg_bit( hal_ll_tim_reg8( HAL_LL_TIM_OPTION_ADDR ), HAL_LL_TIM_OPTION_FRQSEL4_BIT ) ) {
        // Timer KB gets fHOCO, which can't be divided when it is faster than the CPU clock.
        clock_hz *= 2U;
        *prs_max = 0U;
    }
    #else
    if ( 0U != check_reg_bit( hal_ll_tim_reg8( HAL_LL_TIM_MCKC_ADDR ), HAL_LL_TIM_MCKC_CKSELR_BIT ) ) {
        // Timer KB gets fPLL, before it is divided for the CPU.
        clock_hz *= ( 0U != check_reg_bit( hal_ll_tim_reg8( HAL_LL_TIM_MCKC_ADDR ), HAL_LL_TIM_MCKC_RDIV0_BIT ) ) ? 4U : 2U;
    } else if ( 0U != check_reg_bit( hal_ll_tim_reg8( HAL_LL_TIM_HSCLKSEL_ADDR ), HAL_LL_TIM_HSCLKSEL_FIHST_BIT ) ) {
        // Timer KB gets fHOCO, which can't be divided when it is faster than the CPU clock.
        clock_hz *= 2U;
        *prs_max = 0U;
    } else {
        // Timer KB gets the same clock as the CPU.
    }
    #endif

    return clock_hz;
}

static uint32_t hal_ll_tim_kb_set_freq_bare_metal( const hal_ll_tim_hw_specifics_map_t *map, uint8_t *prs ) {
    uint8_t cks = hal_ll_tim_kb_cks( map->module_index );
    uint32_t freq_hz = ( 0U != map->freq_hz ) ? map->freq_hz : 1U;
    uint32_t period = 1;
    uint32_t clock_hz;
    uint8_t prs_max;
    bool prs_locked = false;

    clock_hz = hal_ll_tim_kb_clock( &prs_max );

    // TPS2 bits must not change while another timer which uses them runs, use their setting then.
    for ( uint8_t i = HAL_LL_TIM_KB_FIRST_MODULE; i < ( uint8_t )TIM_MODULE_COUNT; i++ ) {
        const volatile hal_ll_tkb_base_handle_t *other = hal_ll_tim_kb_get_base_struct( hal_ll_tim_hw_specifics_map[ i ].base );

        if ( ( cks == hal_ll_tim_kb_cks( i ) ) && ( other != hal_ll_tim_kb_get_base_struct( map->base ) ) &&
             ( 0U != check_reg_bit( &other->ctl1, HAL_LL_TIM_KB_CTL1_CE_BIT ) ) ) {
            prs_locked = true;
        }
    }
    *prs = prs_locked ? ( ( read_reg( hal_ll_tim_reg8( HAL_LL_TIM_TPS2_ADDR ) ) >> ( cks << 2U ) ) & HAL_LL_TIM_KB_PRS_MASK ) : 0U;

    // The lowest prescaler that fits keeps the most duty resolution.
    period = ( ( clock_hz >> *prs ) + ( freq_hz / 2U ) ) / freq_hz;
    while ( ( period > HAL_LL_TIM_PERIOD_MAX ) && !prs_locked && ( *prs < prs_max ) ) {
        ( *prs )++;
        period = ( ( clock_hz >> *prs ) + ( freq_hz / 2U ) ) / freq_hz;
    }

    // Requested frequency is outside of the range, use the nearest setting.
    if ( period > HAL_LL_TIM_PERIOD_MAX ) {
        period = HAL_LL_TIM_PERIOD_MAX;
    } else if ( 0U == period ) {
        period = 1;
    } else {
        // Period is within the counter range.
    }

    return period;
}

static void hal_ll_tim_kb_write_duty( const hal_ll_tim_hw_specifics_map_t *map ) {
    volatile hal_ll_tkb_base_handle_t *hal_ll_hw_reg = hal_ll_tim_kb_get_base_struct( map->base );

    // Values of the previous change are taken over at the end of the period.
    while ( ( 0U != check_reg_bit( &hal_ll_hw_reg->ctl1, HAL_LL_TIM_KB_CTL1_CE_BIT ) ) &&
            ( 0U != check_reg_bit( &hal_ll_hw_reg->flg, HAL_LL_TIM_KB_FLG_RSF_BIT ) ) ) {
        // Wait for the end of the period.
    }

    // TKBOn0 is active from 0 to TKBCRn1, TKBOn1 from TKBCRn2 = 0 to TKBCRn3.
    write_reg( hal_ll_tim_reg16( map->base ), hal_ll_tim_duty_count( map ) );

    if ( 0U != check_reg_bit( &hal_ll_hw_reg->ctl1, HAL_LL_TIM_KB_CTL1_CE_BIT ) ) {
        write_reg( &hal_ll_hw_reg->trg, HAL_LL_TIM_KB_TRG_RDT );
    }
}

static uint32_t hal_ll_tim_kb_hw_init( hal_ll_tim_hw_specifics_map_t *map ) {
    volatile hal_ll_tkb_base_handle_t *hal_ll_hw_reg = hal_ll_tim_kb_get_base_struct( map->base );
    hal_ll_tim_hw_specifics_map_t *partner = hal_ll_tim_kb_get_partner( map );
    uint8_t cks = hal_ll_tim_kb_cks( map->module_index );
    uint8_t cks_shift = cks << 2U;
    bool running = ( 0U != check_reg_bit( &hal_ll_hw_reg->ctl1, HAL_LL_TIM_KB_CTL1_CE_BIT ) );
    uint8_t prs;

    // Without a selected frequency, the period of the other output is not touched.
    if ( ( NULL != partner ) && ( 0U == map->freq_hz ) ) {
        map->freq_hz = partner->freq_hz;
    }

    if ( running && ( NULL != partner ) && ( map->freq_hz == partner->freq_hz ) ) {
        map->max_period = partner->max_period;
        hal_ll_tim_kb_write_duty( map );

        return map->max_period;
    }

    // TKBCTLn0, TKBCTLn1, TKBIOCn0 and TPS2 may only be written while the timer is stopped.
    clear_reg_bit( &hal_ll_hw_reg->ctl1, HAL_LL_TIM_KB_CTL1_CE_BIT );

    map->max_period = hal_ll_tim_kb_set_freq_bare_metal( map, &prs );

    // Only this timer's own CK20/CK21 field, left alone if it is already set.
    if ( ( ( read_reg( hal_ll_tim_reg8( HAL_LL_TIM_TPS2_ADDR ) ) >> cks_shift ) & HAL_LL_TIM_KB_PRS_MASK ) != prs ) {
        write_reg( hal_ll_tim_reg8( HAL_LL_TIM_TPS2_ADDR ),
                   ( uint8_t )( ( read_reg( hal_ll_tim_reg8( HAL_LL_TIM_TPS2_ADDR ) ) & ( HAL_LL_TIM_KB_PRS_MASK << ( 4U - cks_shift ) ) ) |
                                ( ( uint8_t )( prs << cks_shift ) ) ) );
    }

    // Standalone mode without additional functions, active high, low while stopped.
    write_reg( &hal_ll_hw_reg->ctl0, 0U );
    write_reg( &hal_ll_hw_reg->ctl1, ( uint8_t )( cks << HAL_LL_TIM_KB_CTL1_CKS_BIT ) );
    write_reg( &hal_ll_hw_reg->ioc0, 0U );

    write_reg( &hal_ll_hw_reg->cr[ 0 ], ( uint16_t )( map->max_period - 1U ) );
    write_reg( &hal_ll_hw_reg->cr[ 2 ], 0U );
    hal_ll_tim_kb_write_duty( map );

    if ( NULL != partner ) {
        partner->freq_hz = map->freq_hz;
        partner->max_period = map->max_period;
        hal_ll_tim_kb_write_duty( partner );
    }

    if ( running ) {
        set_reg_bit( &hal_ll_hw_reg->ctl1, HAL_LL_TIM_KB_CTL1_CE_BIT );
    }

    return map->max_period;
}

static void hal_ll_tim_kb_start( const hal_ll_tim_hw_specifics_map_t *map ) {
    volatile hal_ll_tkb_base_handle_t *hal_ll_hw_reg = hal_ll_tim_kb_get_base_struct( map->base );

    set_reg_bit( &hal_ll_hw_reg->ioc1, hal_ll_tim_kb_output( map->base ) );
    set_reg_bit( &hal_ll_hw_reg->ctl1, HAL_LL_TIM_KB_CTL1_CE_BIT );
}

static void hal_ll_tim_kb_stop( const hal_ll_tim_hw_specifics_map_t *map ) {
    volatile hal_ll_tkb_base_handle_t *hal_ll_hw_reg = hal_ll_tim_kb_get_base_struct( map->base );

    clear_reg_bit( &hal_ll_hw_reg->ioc1, hal_ll_tim_kb_output( map->base ) );

    if ( 0U == read_reg( &hal_ll_hw_reg->ioc1 ) ) {
        clear_reg_bit( &hal_ll_hw_reg->ctl1, HAL_LL_TIM_KB_CTL1_CE_BIT );
    }
}
#endif
// ------------------------------------------------------------------------- END
