#include "display_lvgl.h"
#include "lvgl.h"

// ---------------------------------------------------- DISPLAY CONFIGURATION

#define TFT_RST_PIN  HAL_PIN_NC
#define TFT_CS_PIN   HAL_PIN_NC
#define TFT_DC_PIN   HAL_PIN_NC // RS (A0)
#define TFT_SCK_PIN  HAL_PIN_NC // D0 (SCL)
#define TFT_MISO_PIN HAL_PIN_NC // Not wired, but required by the SPI driver.
#define TFT_MOSI_PIN HAL_PIN_NC // D1 (SDA)

#define TFT_SPI_SPEED 4000000 // In Hz.

// Display size of the 192x64 module
#define TFT_WIDTH  192
#define TFT_HEIGHT 64

#include "lvgl_common.h"

#define TEST_LVGL_BUFFER_LINES 32 // Number of display lines in the draw buffer.

// Draw buffer: partial rendering, RGB565 (2 bytes per pixel), TFT_WIDTH x TEST_LVGL_BUFFER_LINES.
static uint16_t draw_buffer[ TFT_WIDTH * TEST_LVGL_BUFFER_LINES ] __attribute__( ( aligned( 4 ) ) );
static lv_display_t *display;

/* cppcheck-suppress constParameterCallback ; signature fixed by lv_display_flush_cb_t */
static void display_flush( lv_display_t *disp, const lv_area_t *area, uint8_t *px_map )
{
    int32_t width  = lv_display_get_horizontal_resolution( disp );
    int32_t height = lv_display_get_vertical_resolution( disp );

    int32_t act_x1 = area->x1 < 0 ? 0 :area->x1;
    int32_t act_y1 = area->y1 < 0 ? 0 :area->y1;
    int32_t act_x2 = area->x2 > width - 1 ? width -1 : area->x2;
    int32_t act_y2 = area->y2 > height - 1 ? height -1 : area->y2;

    int32_t full_w = area->x2 - area->x1 + 1;
    int32_t act_w  = act_x2 - act_x1 + 1;
    // px_map points into draw_buffer, which is aligned for 16 bit pixels.
    const uint16_t *row_p = ( const uint16_t * )( const void * )px_map;

    set_column();
    set_page();
    frame_start( start_column, end_column, start_page, end_page );

    for ( int32_t i = act_y1; i <= act_y2; i++ )
    {
        write_array_data( row_p, ( uint16_t )act_w );
        row_p = &row_p[ full_w ];
    }

    display_deselect();

    lv_display_flush_ready( disp );
}

void lv_port_disp_init( void )
{
    display_configure();

    display = lv_display_create( TFT_WIDTH, TFT_HEIGHT );
    lv_display_set_flush_cb( display, display_flush );
    lv_display_set_color_format( display, LV_COLOR_FORMAT_RGB565 );
    lv_display_set_buffers( display, draw_buffer, NULL, sizeof( draw_buffer ), LV_DISPLAY_RENDER_MODE_PARTIAL );
}

void lv_port_disp_rotate( uint8_t rotation )
{
    st7525i_rotate( rotation );
    lv_display_set_resolution( display, st7525i_get_display_width(), st7525i_get_display_height() );
    lv_obj_invalidate( lv_screen_active() );
}

void lv_port_disp_power( bool on )
{
    st7525i_display_power( on ? 1 : 0 );
}
