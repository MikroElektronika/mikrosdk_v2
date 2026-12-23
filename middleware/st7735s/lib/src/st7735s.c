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
 * @file  st7735s.c
 * @brief ST7735S controller source file.
 */

#include "st7735s.h"
#include "st7735s_cmd.h"
#include "gl.h"

#ifdef __GNUC__
#include <me_built_in.h>
#endif
#ifdef __MIKROC__
#include "built_in.h"
#endif
#include "drv_digital_out.h"
#include "drv_spi_master.h"
#include "delays.h"

/**
 * @remark No context for display controller driver, because in most cases only
 * one TFT display on board. Performance concerns.
 */
static digital_out_t pin_rst;
static digital_out_t pin_cs;
static digital_out_t pin_dc;
static spi_master_t spi_master;

static uint16_t display_width;
static uint16_t display_height;

static uint16_t native_width;
static uint16_t native_height;

static gl_driver_t *current_gl_driver = NULL;
static uint16_t offset_x;
static uint16_t offset_y;

static uint16_t ram_width;
static uint16_t ram_height;
static uint16_t base_col_offset;
static uint16_t base_row_offset;
static uint8_t bgr_order;

#define DATA_SELECT() digital_out_high( &pin_dc )
#define COMMAND_SELECT() digital_out_low( &pin_dc )
#define CS_ACTIVE() digital_out_low( &pin_cs )
#define CS_DEACTIVE() digital_out_high( &pin_cs )
#define ST7735S_FILL_CHUNK 64U   // Number of pixels sent with one SPI write.

static void spi_send( uint8_t *data, uint32_t length )
{
    ( void )spi_master_write( &spi_master, data, length );
}

uint16_t st7735s_get_display_width( void )
{
    return display_width;
}

uint16_t st7735s_get_display_height( void )
{
    return display_height;
}

static void _st7735s_begin_frame( gl_rectangle_t *rect )
{
    uint16_t start_column = ( uint16_t )rect->top_left.x + offset_x;
    uint16_t end_column = ( uint16_t )rect->top_left.x + rect->width - 1U + offset_x;
    uint16_t start_page = ( uint16_t )rect->top_left.y + offset_y;
    uint16_t end_page = ( uint16_t )rect->top_left.y + rect->height - 1U + offset_y;

    st7735s_write_command( ST7735S_CMD_CASET );
    st7735s_write_param( Hi( start_column ) );
    st7735s_write_param( Lo( start_column ) );
    st7735s_write_param( Hi( end_column ) );
    st7735s_write_param( Lo( end_column ) );

    st7735s_write_command( ST7735S_CMD_RASET );
    st7735s_write_param( Hi( start_page ) );
    st7735s_write_param( Lo( start_page ) );
    st7735s_write_param( Hi( end_page ) );
    st7735s_write_param( Lo( end_page ) );

    st7735s_write_command( ST7735S_CMD_RAMWR );

    ( void )CS_ACTIVE();
    ( void )DATA_SELECT();
}

static void _st7735s_end_frame( void )
{
    ( void )CS_DEACTIVE();
}

static void _st7735s_frame_data( gl_color_t color )
{
    uint8_t pixel[ 2 ];

    pixel[ 0 ] = Hi( color );   /* High byte first. */
    pixel[ 1 ] = Lo( color );   /* Low byte second. */

    spi_send( pixel, 2 );
}

static void _st7735s_fill( gl_rectangle_t *rect, gl_color_t color )
{
    uint32_t length = ( uint32_t )rect->width * ( uint32_t )rect->height;
    uint8_t buffer[ ST7735S_FILL_CHUNK * 2U ];
    uint8_t high = Hi( color );
    uint8_t low = Lo( color );
    uint32_t chunk;
    uint32_t i;

    if ( !length )
    {
        return;
    }

    // Fill the buffer with the color (only as many pixels as needed).
    chunk = ( length < ST7735S_FILL_CHUNK ) ? length : ST7735S_FILL_CHUNK;

    for ( i = 0; i < chunk; i++ )
    {
        buffer[ i * 2U ] = high;
        buffer[ ( i * 2U ) + 1U ] = low;
    }

    _st7735s_begin_frame( rect );

    while ( length >= ST7735S_FILL_CHUNK )
    {
        spi_send( buffer, ST7735S_FILL_CHUNK * 2U );
        length -= ST7735S_FILL_CHUNK;
    }

    if ( 0U != length )
    {
        spi_send( buffer, length * 2U );
    }

    _st7735s_end_frame();
}

static void send_init_sequence( const uint8_t *sequence )
{
    while ( 0U != *sequence )
    {
        uint8_t command = *sequence++;
        uint8_t count = *sequence++;

        st7735s_write_command( command );

        while ( 0U != count-- )
        {
            st7735s_write_param( *sequence++ );
        }
    }
}

void st7735s_init( const st7735s_cfg_t * __generic_ptr cfg, gl_driver_t * __generic_ptr driver )
{
    spi_master_config_t spi_cfg;
    ( void )digital_out_init( &pin_cs, cfg->cs );
    ( void )digital_out_high( &pin_cs );

    ( void )digital_out_init( &pin_dc, cfg->d_c );
    ( void )digital_out_init( &pin_rst, cfg->rst );

    ( void )digital_out_high( &pin_dc );
    ( void )digital_out_low( &pin_rst );

    spi_master_configure_default( &spi_cfg );
    spi_cfg.sck = cfg->sck;
    spi_cfg.miso = cfg->miso;
    spi_cfg.mosi = cfg->mosi;
    spi_cfg.speed = cfg->speed;

    if ( ( err_t )SPI_MASTER_ERROR == spi_master_open( &spi_master, &spi_cfg ) )
    {
        return;
    }

    ( void )spi_master_set_speed( &spi_master, cfg->speed );

    driver->fill_f = _st7735s_fill;
    driver->begin_frame_f = _st7735s_begin_frame;
    driver->end_frame_f = _st7735s_end_frame;
    driver->frame_data_f = _st7735s_frame_data;

    current_gl_driver = driver;

    display_width = cfg->width;
    driver->display_width = cfg->width;
    display_height = cfg->height;
    driver->display_height = cfg->height;

    native_width = cfg->width;
    native_height = cfg->height;
    ram_width = cfg->ram_width;
    ram_height = cfg->ram_height;
    base_col_offset = cfg->col_offset;
    base_row_offset = cfg->row_offset;
    bgr_order = cfg->bgr;

    Delay_100ms();
    ( void )digital_out_high( &pin_rst );
    Delay_100ms();
    Delay_100ms();

    st7735s_write_command( ST7735S_CMD_SWRESET );
    Delay_ms( ST7735S_DELAY_SWRESET_MS );

    if ( NULL != cfg->init_seq )
    {
        send_init_sequence( cfg->init_seq );
    }

    st7735s_write_command( ST7735S_CMD_SLPOUT );
    Delay_ms( ST7735S_DELAY_SLPOUT_MS );

    st7735s_write_command( ST7735S_CMD_COLMOD );
    st7735s_write_param( ST7735S_COLMOD_16BIT );

    if ( 0U != cfg->invert )
    {
        st7735s_write_command( ST7735S_CMD_INVON );
    }
    st7735s_rotate( 0 );

    st7735s_write_command( ST7735S_CMD_DISPON );
}

void st7735s_write_command( uint8_t command )
{
    ( void )CS_ACTIVE();
    ( void )COMMAND_SELECT();

    spi_send( &command, 1 );

    ( void )CS_DEACTIVE();
}

void st7735s_write_param( uint8_t param )
{
    ( void )CS_ACTIVE();
    ( void )DATA_SELECT();

    spi_send( &param, 1 );

    ( void )CS_DEACTIVE();
}

void st7735s_write_pixels( uint8_t *data, uint32_t length )
{
    spi_send( data, length );
}

void st7735s_rotate( uint8_t rotation )
{
    uint8_t madctl;
    uint8_t landscape;
    uint16_t column_offset;
    uint16_t row_offset;

    switch ( rotation )
    {
        case 1:  madctl = ST7735S_MADCTL_MX | ST7735S_MADCTL_MV; landscape = 1; break;   // 90 degrees.
        case 2:  madctl = ( uint8_t )ST7735S_MADCTL_MY | ( uint8_t )ST7735S_MADCTL_MX; landscape = 0; break;   // 180 degrees.
        case 3:  madctl = ( uint8_t )ST7735S_MADCTL_MY | ( uint8_t )ST7735S_MADCTL_MV; landscape = 1; break;   // 270 degrees.
        default: madctl = 0x00; landscape = 0; break;                                    // 0 degrees.
    }
    // The tested modules show the image rotated by 180 degrees with MADCTL 0, so MX and MY are inverted.
    madctl ^= ( ( uint8_t )ST7735S_MADCTL_MX | ( uint8_t )ST7735S_MADCTL_MY );

    // The panel can sit anywhere inside the controller memory (base offsets).
    // When an axis is mirrored (MX / MY), the controller counts the addresses from
    // the opposite end of the memory, so the offset is measured from that end.
    column_offset = ( 0U != ( madctl & ( uint8_t )ST7735S_MADCTL_MX ) ) ? ( ram_width - base_col_offset - native_width ) : base_col_offset;
    row_offset = ( 0U != ( madctl & ( uint8_t )ST7735S_MADCTL_MY ) ) ? ( ram_height - base_row_offset - native_height ) : base_row_offset;

    // With row/column exchange (MV) the CASET and RASET commands swap their roles.
    if ( 0U != ( madctl & ( uint8_t )ST7735S_MADCTL_MV ) )
    {
        offset_x = row_offset;
        offset_y = column_offset;
    }
    else
    {
        offset_x = column_offset;
        offset_y = row_offset;
    }

    if ( 0U != bgr_order )
    {
        madctl |= ST7735S_MADCTL_RGB;
    }

    st7735s_write_command( ST7735S_CMD_MADCTL );
    st7735s_write_param( madctl );

    display_width  = landscape ? native_height : native_width;
    display_height = landscape ? native_width : native_height;

    if ( NULL != current_gl_driver )
    {
        current_gl_driver->display_width  = display_width;
        current_gl_driver->display_height = display_height;

        // Graphic library keeps its own copy of the driver, so update it.
        gl_set_driver( current_gl_driver );
    }
}

void st7735s_display_power( uint8_t state )
{
    if ( 0U != state )
    {
        st7735s_write_command( ST7735S_CMD_DISPON );
    }
    else
    {
        st7735s_write_command( ST7735S_CMD_DISPOFF );
    }
}
