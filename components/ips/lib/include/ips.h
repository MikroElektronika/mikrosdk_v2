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
 * \file
 *
 * \brief The API for interfacing with IPS SPI display Click Boards.
 */
#ifndef _IPS_H_
#define _IPS_H_

#include "drv_digital_out.h"
#include "drv_spi_master.h"
#include "gl_types.h"

#include "ips_lvgl_mikrobus.h"

/*!
 * \addtogroup compgroup Components
 * \brief Libraries for extension boards.
 * @{
 */

/*!
 * \addtogroup ipsgroup IPS SPI Display
 * \brief IPS SPI Display  driver.
 *
 * Driver for configuring GPIO as digital input pin and getting logical value.
 * @{
 */

/*!
 * \brief Constant for setting minimum backlight.
 * \see ips_set_backlight
 */
#define IPS_MIN_BACKLIGHT ( 0x00 )
#define TFT_MIN_BACKLIGHT IPS_MIN_BACKLIGHT
/*!
 * \brief Constant for setting maximum backlight.
 * \see ips_set_backlight
 */
#define IPS_MAX_BACKLIGHT ( 0xFF )
#define TFT_MAX_BACKLIGHT IPS_MAX_BACKLIGHT

#ifndef DISPLAY_SPI_MIKROBUS
#define DISPLAY_SPI_MIKROBUS MIKROBUS_1
#endif

/*!
 * \brief IPS mikroBUS pin, or HAL_PIN_NC if the pin doesn't exist.
 * \details Existing pins expand to a parenthesized value, e.g. GPIO_PC3 -> (0x23).
 * A pin the MCU doesn't have stays an undeclared name (GPIO_PC3), and an unrouted
 * one expands to nothing. IPS_PIN_PROBE is only invoked when followed by '(',
 * which pushes the real pin into the second position; otherwise HAL_PIN_NC is second.
 */
#define IPS_PIN_PROBE( ... ) ~, ( __VA_ARGS__ )
#define IPS_PIN_SECOND( first, second, ... ) second
#define IPS_PIN_SELECT( ... ) IPS_PIN_SECOND( __VA_ARGS__ )
#define IPS_PIN_OR_NC( pin ) IPS_PIN_SELECT( IPS_PIN_PROBE pin, HAL_PIN_NC, ~ )

#define IPS_MIKROBUS_PIN( pinout ) IPS_PIN_OR_NC( MIKROBUS( DISPLAY_SPI_MIKROBUS, pinout ) )

/*!
 * \brief Pins the IPS display is wired to.
 * \details A pin given through CMake (IPS_<SIGNAL>_PIN, written into
 * ips_lvgl_mikrobus.h) is used as is. Any pin not given that way comes from
 * the DISPLAY_SPI_MIKROBUS socket. IPS_BCK_PIN is the backlight pin of every
 * IPS Click, whichever mikroBUS pin the Click uses for it.
 */
#ifdef IPS_CS_PIN
#define IPS_MAP_CS IPS_CS_PIN
#else
#define IPS_MAP_CS IPS_MIKROBUS_PIN( MIKROBUS_CS )
#endif

#ifdef IPS_RST_PIN
#define IPS_MAP_RST IPS_RST_PIN
#else
#define IPS_MAP_RST IPS_MIKROBUS_PIN( MIKROBUS_RST )
#endif

#ifdef IPS_DC_PIN
#define IPS_MAP_DC IPS_DC_PIN
#else
#define IPS_MAP_DC IPS_MIKROBUS_PIN( MIKROBUS_INT )
#endif

#ifdef IPS_SCK_PIN
#define IPS_MAP_SCK IPS_SCK_PIN
#else
#define IPS_MAP_SCK IPS_MIKROBUS_PIN( MIKROBUS_SCK )
#endif

#ifdef IPS_MISO_PIN
#define IPS_MAP_MISO IPS_MISO_PIN
#else
#define IPS_MAP_MISO IPS_MIKROBUS_PIN( MIKROBUS_MISO )
#endif

#ifdef IPS_MOSI_PIN
#define IPS_MAP_MOSI IPS_MOSI_PIN
#else
#define IPS_MAP_MOSI IPS_MIKROBUS_PIN( MIKROBUS_MOSI )
#endif

// IPS Display 1 and 2 Click drive the backlight from AN, IPS Display 3 Click from PWM.
#ifdef IPS_BCK_PIN
#define IPS_MAP_BCK IPS_BCK_PIN
#define IPS_MAP_PWM IPS_BCK_PIN
#else
#define IPS_MAP_BCK IPS_MIKROBUS_PIN( MIKROBUS_AN )
#define IPS_MAP_PWM IPS_MIKROBUS_PIN( MIKROBUS_PWM )
#endif

#define IPS_MAP_PINOUTS( ips_cfg )      \
    (ips_cfg).ips_bck = IPS_MAP_BCK;  \
    (ips_cfg).ips_pwm = IPS_MAP_PWM;  \
    (ips_cfg).ips_rst = IPS_MAP_RST;  \
    (ips_cfg).ips_cs = IPS_MAP_CS;    \
    (ips_cfg).ips_sck = IPS_MAP_SCK;  \
    (ips_cfg).ips_sdi = IPS_MAP_MOSI; \
    (ips_cfg).ips_sdo = IPS_MAP_MISO; \
    (ips_cfg).ips_dc = IPS_MAP_DC

/*!
 * \brief Display controller used by the IPS Click Board.
 */
typedef enum
{
    IPS_CONTROLLER_ST7789 = 0, /*!< ST7789 controller (IPS Display Click and IPS Display 2 Click). */
    IPS_CONTROLLER_GC9107      /*!< GC9107 controller (IPS Display 3 Click). */
} ips_controller_t;

/*!
 * \brief IPS SPI Display definition structure.
 */
typedef struct ips_display_s
{
    uint16_t display_width;  /*!< Display width resolution in pixels. */
    uint16_t display_height; /*!< Display height resolution in pixels. */

    void ( *reset_procedure )( void );

    ips_controller_t controller; /*!< Display controller. */
} ips_display_t;

/// Definition constant for IPS_DISPLAY_CLICK display Click Board.
extern const ips_display_t IPS_DISPLAY_1_CLICK;

/// Definition constant for IPS_DISPLAY_2_CLICK display Click Board.
extern const ips_display_t IPS_DISPLAY_2_CLICK;

/// Definition constant for IPS_DISPLAY_3_CLICK display Click Board.
extern const ips_display_t IPS_DISPLAY_3_CLICK;

/*!
 * \brief IPS SPI Display library configuration structure.
 */
typedef struct
{
    const ips_display_t *board; /*!< Board definition constant. */

    hal_pin_name_t ips_bck;     /*!< BCK pin name. */
    hal_pin_name_t ips_pwm;     /*!< PWM pin name (BCK pin of IPS Display 3 Click). */
    hal_pin_name_t ips_rst;     /*!< RST pin name. */
    hal_pin_name_t ips_cs;      /*!< CS pin name. */
    hal_pin_name_t ips_sck;     /*!< SCK pin name. */
    hal_pin_name_t ips_sdi;     /*!< SDI pin name. */
    hal_pin_name_t ips_sdo;     /*!< SDO pin name. */
    hal_pin_name_t ips_dc;      /*!< D/C pin name. */
} ips_cfg_t;

#ifdef __cplusplus
extern "C"
{
#endif

/*!
 * \brief Initializes IPS Click Board module driver with given
 * configuration.
 * \param driver TFT driver object structure used to store driver context data.
 * \param cfg Configuration structure.
 * \return Returns TFT driver instance handle.
 */
void ips_init( ips_cfg_t *cfg, gl_driver_t *driver );

/*!
 * \brief Returns displays width in pixels.
 */
uint16_t ips_display_width();

/*!
 * \brief Returns displays height in pixels.
 */
uint16_t ips_display_height();

/*!
 * \brief Sets display's backlight intensity.
 *
 * \param intensity Backlight intensity.
 *
 * \see ips_MIN_BACKLIGHT, ips_MAX_BACKLIGHT
 */
void ips_set_backlight( uint8_t intensity );

/*! @} */ // ipsgroup
/*! @} */ // compgroup

#ifdef __cplusplus
}
#endif
#endif    // _IPS_H_
/*! @} */
