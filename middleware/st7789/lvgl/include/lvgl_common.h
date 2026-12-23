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
 * @file  lvgl_common.h
 * @brief Common LVGL TFT interface APIs for all ST7789 displays.
 */

#ifdef __cplusplus
extern "C"{
#endif

#ifndef LVGL_COMMON_H_
#define LVGL_COMMON_H_

#include <stdint.h>
#include <stdbool.h>
#include "board.h"
#include "gl.h"
#include "st7789_gl.h"

/*!
 * @addtogroup middlewaregroup Middleware
 * @{
 */

/*!
 * @addtogroup st7789_lvgl_common Common LVGL routines for ST7789 displays.
 * @brief Common LVGL routines for ST7789 displays.
 * @details The project must define the display pins and the display size
 *          before including this header (see the checks below).
 * @{
 */

// The project must define these before including this header.
// SCK, MISO and MOSI must belong to the same SPI module.
#if !defined(TFT_RST_PIN) || !defined(TFT_CS_PIN) || !defined(TFT_DC_PIN) || \
    !defined(TFT_SCK_PIN) || !defined(TFT_MISO_PIN) || !defined(TFT_MOSI_PIN)
#error "Define the TFT pin macros (RST, CS, DC, SCK, MISO, MOSI) before including lvgl_common.h."
#endif

// Display size. Everything in LVGL scales from these two values.
// _TFT_WIDTH_ and _TFT_HEIGHT_ are accepted too.
#if !defined(TFT_WIDTH) && defined(_TFT_WIDTH_)
#define TFT_WIDTH _TFT_WIDTH_
#endif
#if !defined(TFT_HEIGHT) && defined(_TFT_HEIGHT_)
#define TFT_HEIGHT _TFT_HEIGHT_
#endif
#if !defined(TFT_WIDTH) || !defined(TFT_HEIGHT)
#error "Define TFT_WIDTH and TFT_HEIGHT before including lvgl_common.h."
#endif

// SPI clock speed in Hz. Can be overridden by the project.
#ifndef TFT_SPI_SPEED
#define TFT_SPI_SPEED 20000000
#endif

// Set to 1 if the display colors need to be inverted. Can be overridden by the project.
#ifndef TFT_INVERT_COLORS
#define TFT_INVERT_COLORS 0
#endif

// SPI mode (0 to 3). Can be overridden by the project.
#ifndef TFT_SPI_MODE
#define TFT_SPI_MODE 0
#endif

// Set to 1 to send the data with software SPI. Can be overridden by the project.
#ifndef TFT_SOFT_SPI
#define TFT_SOFT_SPI 0
#endif

// Optional extra init commands (see st7789_gl_cfg_t). Can be overridden by the project.
#ifndef TFT_INIT_SEQ
#define TFT_INIT_SEQ NULL
#endif

/*!< Set display column to write data to. */
#define set_column() uint16_t start_column = (uint16_t)act_x1; \
                     uint16_t end_column = (uint16_t)act_x2;

/*!< Set display page to write data to. */
#define set_page() uint16_t start_page = (uint16_t)act_y1; \
                   uint16_t end_page = (uint16_t)act_y2;

/*!< Deselect display. In case of ST7789 set CS pin high (end of frame). */
#define display_deselect() (display_driver.end_frame_f())

/*!< ST7789 displays have no touch panel, so touch is never detected. */
#define check_touchpad() return false

/*!< Display driver handle. */
static gl_driver_t display_driver;

/*!< Display configuration. */
static st7789_gl_cfg_t display_cfg;

/**
 * @brief Initializes control pins, SPI and display to default state.
 * @return Nothing.
 */
static inline void display_configure(void)
{
    display_cfg.rst      = TFT_RST_PIN;
    display_cfg.cs       = TFT_CS_PIN;
    display_cfg.d_c      = TFT_DC_PIN;
    display_cfg.sck      = TFT_SCK_PIN;
    display_cfg.miso     = TFT_MISO_PIN;
    display_cfg.mosi     = TFT_MOSI_PIN;
    display_cfg.speed    = TFT_SPI_SPEED;
    display_cfg.width    = TFT_WIDTH;
    display_cfg.height   = TFT_HEIGHT;
    display_cfg.invert   = TFT_INVERT_COLORS;
    display_cfg.spi_mode = TFT_SPI_MODE;
    display_cfg.soft_spi = TFT_SOFT_SPI;
    display_cfg.init_seq = TFT_INIT_SEQ;

    st7789_gl_init(&display_cfg, &display_driver);
}

/**
 * @brief Prepares display for data about to be sent.
 * @param[in] start_column Column start offset.
 * @param[in] end_column Column end offset.
 * @param[in] start_page Page start offset.
 * @param[in] end_page Page end offset.
 * @return Nothing.
 */
static inline void frame_start(uint32_t start_column, uint32_t end_column,
                               uint32_t start_page, uint32_t end_page)
{
    gl_rectangle_t area;

    area.top_left.x = (int16_t)start_column;
    area.top_left.y = (int16_t)start_page;
    area.width      = (uint16_t)(end_column - start_column + 1U);
    area.height     = (uint16_t)(end_page - start_page + 1U);

    display_driver.begin_frame_f(&area);
}

/**
 * @brief Writes @ref length number of pixels from
 *        @ref array to the display.
 * @details Pixels must already be in the order the display expects
 *          (RGB565, high byte first), so LVGL has to be set to a
 *          byte swapped RGB565 format.
 * @param[in] array Pointer to pixel data.
 * @param[in] length Number of pixels (16-bit values) to write.
 * @return Nothing.
 */
static inline void write_array_data(uint16_t *array, uint16_t length)
{
    st7789_gl_write_pixels((uint8_t *)array, (uint32_t)length * 2U);
}

/**
 * @brief Returns last touch coordinates.
 * @details ST7789 displays have no touch panel, so the values are always 0.
 * @param[out] x X axis value.
 * @param[out] y Y axis value.
 * @return Nothing.
 */
static inline void get_touch_coordinates(int16_t *x, int16_t *y)
{
    (*x) = 0;
    (*y) = 0;
}

/*! @} */ // st7789_lvgl_common
/*! @} */ // middlewaregroup

#ifdef __cplusplus
}
#endif

#endif // LVGL_COMMON_H_
// ------------------------------------------------------------------------- END
