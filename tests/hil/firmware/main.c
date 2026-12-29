/*!
 * @file  main.c
 * @brief Hardware in the loop test of mikroBUS peripherals.
 *
 * Only public mikroSDK drivers are tested, in the way click drivers use them.
 * Pin levels are observed directly while a peripheral owns the pin, so the
 * waveforms are measured on the real mikroBUS pins. SysTick is the time base.
 */
#include <string.h>
#include "board.h"
#include "drv_digital_in.h"
#include "drv_digital_out.h"
#include "drv_analog_in.h"
#include "drv_pwm.h"
#include "drv_uart.h"
#include "drv_spi_master.h"
#include "drv_i2c_master.h"
#include "drv_one_wire.h"
#include "hal_ll_core.h"
#include "delays.h"
#include "hil.h"
#include "hil_port.h"

/* Devices with little flash have one firmware for each group. */
#ifndef HIL_BUILD_GROUPS
#define HIL_BUILD_GROUPS (0x7F)
#endif

/* ------------------------------------------------------------------ sockets */
typedef struct
{
    uint8_t number;
    pin_name_t an, rst, cs, sck, miso, mosi, pwm, intr, uart_in, uart_out, scl, sda;
} hil_socket_t;

#define HIL_SOCKET(_n) { _n, MIKROBUS_##_n##_AN, MIKROBUS_##_n##_RST, MIKROBUS_##_n##_CS, MIKROBUS_##_n##_SCK, \
    MIKROBUS_##_n##_MISO, MIKROBUS_##_n##_MOSI, MIKROBUS_##_n##_PWM, MIKROBUS_##_n##_INT, \
    MIKROBUS_##_n##_RX, MIKROBUS_##_n##_TX, MIKROBUS_##_n##_SCL, MIKROBUS_##_n##_SDA }

static const hil_socket_t sockets[] = {
    #ifdef MIKROBUS_1
    HIL_SOCKET( 1 ),
    #endif
    #ifdef MIKROBUS_2
    HIL_SOCKET( 2 ),
    #endif
    #ifdef MIKROBUS_3
    HIL_SOCKET( 3 ),
    #endif
    #ifdef MIKROBUS_4
    HIL_SOCKET( 4 ),
    #endif
    #ifdef MIKROBUS_5
    HIL_SOCKET( 5 ),
    #endif
};
#define SOCKET_COUNT ( sizeof( sockets ) / sizeof( hil_socket_t ) )

static const uint32_t pwm_freqs[] = { HIL_PWM_FREQS };
static const uint32_t uart_bauds[] = { HIL_UART_BAUDS };
static const uint32_t spi_speeds[] = { HIL_SPI_SPEEDS };
#define COUNT_OF(_array) ( sizeof( _array ) / sizeof( uint32_t ) )

volatile hil_report_t hil_report;

static const hil_socket_t *current;

/* ----------------------------------------------------------------- reporting */
static void begin( uint16_t test, uint32_t param )
{
    hil_report.running_param = param;
    hil_report.running = ( ( uint32_t )test << 8 ) | ( current ? current->number : 0 );
}

static void report( uint16_t test, uint32_t param, uint8_t status, int32_t expected, int32_t measured )
{
    uint32_t index = hil_report.count;

    /* Full: waits for the host. */
    while ( ( index - hil_report.taken ) >= HIL_MAX_RESULTS );
    index %= HIL_MAX_RESULTS;
    hil_report.results[ index ].test = test;
    hil_report.results[ index ].socket = current ? current->number : 0;
    hil_report.results[ index ].status = status;
    hil_report.results[ index ].param = param;
    hil_report.results[ index ].expected = expected;
    hil_report.results[ index ].measured = measured;
    hil_report.count++;
}

static void check_equal( uint16_t test, uint32_t param, int32_t expected, int32_t measured )
{
    report( test, param, ( expected == measured ) ? HIL_PASS : HIL_FAIL, expected, measured );
}

static void check_near( uint16_t test, uint32_t param, int32_t expected, int32_t measured, int32_t tolerance )
{
    int32_t difference = measured - expected;

    if ( difference < 0 )
    {
        difference = -difference;
    }
    report( test, param, ( difference <= tolerance ) ? HIL_PASS : HIL_FAIL, expected, measured );
}

/* ---------------------------------------------------------------- time base */
#define SYSTICK_CTRL   ( *( volatile uint32_t * )0xE000E010UL )
#define SYSTICK_RELOAD ( *( volatile uint32_t * )0xE000E014UL )
#define SYSTICK_VALUE  ( *( volatile uint32_t * )0xE000E018UL )
#define SYSTICK_MASK   ( 0x00FFFFFFUL )

static uint32_t clock_hz;

/* Delay has its own test. When it is too short, more of them are used, so that nothing else fails because of it. */
static uint8_t wait_loops;

static void wait_50us( void )
{
    uint8_t index;

    for ( index = 0; index < wait_loops; index++ )
    {
        Delay_50us();
    }
}

static void wait_100us( void )
{
    wait_50us();
    wait_50us();
}

static void time_init( void )
{
    SYSTICK_CTRL = 0;
    SYSTICK_RELOAD = SYSTICK_MASK;
    SYSTICK_VALUE = 0;
    SYSTICK_CTRL = 5;
}

#define TIME_NOW() SYSTICK_VALUE
#define ELAPSED(_from,_to) ( ( ( _from ) - ( _to ) ) & SYSTICK_MASK )

static void wait_init( void )
{
    uint32_t started;
    uint32_t wanted = clock_hz / 20000;

    time_init();
    started = TIME_NOW();
    Delay_50us();
    started = ELAPSED( started, TIME_NOW() );
    /* Two percent less is good enough. */
    wait_loops = ( uint8_t )( 1 + ( wanted - wanted / 50 ) / ( started + 1 ) );
}

/* ------------------------------------------------------------ pin observing */
static void observe( hil_pin_t *pin, pin_name_t name )
{
    pin->base = hal_ll_gpio_port_base( hal_ll_gpio_port_index( name ) );
    pin->mask = hal_ll_gpio_pin_mask( name );
}

/* Edges of one pin, time in clock cycles from the start of capture. */
#define MAX_EDGES   (32)
#ifndef HIL_LOG_SAMPLES
#define HIL_LOG_SAMPLES (6000)
#endif
#define LOG_SAMPLES HIL_LOG_SAMPLES
#if ( HIL_LOG_SAMPLES < 2000 )
#define RAW_SAMPLES HIL_LOG_SAMPLES
#else
#define RAW_SAMPLES (2000)
#endif
/* Rates which fit into the buffer, samples in a bit of 9600 and 4800. */
#if ( HIL_LOG_SAMPLES < 1200 )
#define STOP_RATE     (40000UL)
#else
#define STOP_RATE     (120000UL)
#endif
#if ( HIL_LOG_SAMPLES < 1200 )
#define POLLING_RATE  (10000UL)
#elif ( HIL_LOG_SAMPLES < 2000 )
#define POLLING_RATE  (25000UL)
#else
#define POLLING_RATE  (40000UL)
#endif
static uint32_t edge_time[ MAX_EDGES ];
static uint8_t edge_count;
static uint8_t edge_first_level;
/* Cycles for one sample of capture_raw. */
static uint32_t raw_sample_time;
static uint8_t sample_buffer[ LOG_SAMPLES ];
/* Data for transfers. */
#if ( HIL_BUILD_GROUPS & 0x78 )
static uint8_t payload[ 80 ];
static uint8_t received[ 80 ];
#endif

static void capture_edges( hil_pin_t *pin, uint32_t window )
{
    uint32_t moment;
    uint32_t before = TIME_NOW();
    uint32_t now = 0;
    uint8_t last = HIL_RAW( *pin ) ? 1 : 0;
    uint8_t level;

    edge_first_level = last;
    edge_count = 0;
    while ( ( now < window ) && ( edge_count < MAX_EDGES ) )
    {
        level = HIL_RAW( *pin ) ? 1 : 0;
        /* Added up, because the counter overflows in 42 ms at 400 MHz. */
        moment = TIME_NOW();
        now += ELAPSED( before, moment );
        before = moment;
        if ( level != last )
        {
            edge_time[ edge_count ] = now;
            edge_count++;
            last = level;
        }
    }
}

/* Sampling has to be short even when the build is not optimized. */
#if defined( __GNUC__ ) && !defined( __clang__ ) && !defined( __MIKROC__ )
#define FAST_CODE __attribute__(( optimize( "O2" ) ))
#else
#define FAST_CODE
#endif

/* For fast signals: samples first, looks for edges later. */
FAST_CODE static void capture_raw( hil_pin_t *pin, uint16_t samples )
{
    hil_pin_t local;
    uint8_t *store = sample_buffer;
    uint8_t *end = sample_buffer + samples;
    uint32_t start;
    uint32_t total;
    uint16_t index;
    uint8_t last;

    local.base = pin->base;
    local.mask = pin->mask;
    start = TIME_NOW();
    while ( store != end )
    {
        *store++ = HIL_RAW( local );
    }
    total = ELAPSED( start, TIME_NOW() );
    raw_sample_time = total / samples + 1;
    last = sample_buffer[ 0 ];
    edge_first_level = last ? 1 : 0;
    edge_count = 0;
    for ( index = 1; ( index < samples ) && ( edge_count < MAX_EDGES ); index++ )
    {
        if ( ( sample_buffer[ index ] != 0 ) != ( last != 0 ) )
        {
            edge_time[ edge_count ] = ( total * index ) / samples;
            edge_count++;
            last = sample_buffer[ index ];
        }
    }
}

static uint8_t level_at( uint32_t moment )
{
    uint8_t level = edge_first_level;
    uint8_t index;

    for ( index = 0; ( index < edge_count ) && ( edge_time[ index ] <= moment ); index++ )
    {
        level = !level;
    }

    return level;
}

/* --------------------------------------------- sampling while a driver blocks */
#define LOG_CLOCK (0x01)
#define LOG_DATA  (0x02)
static hil_pin_t log_clock;
static hil_pin_t log_data;
static hil_pin_t wire_to;
static volatile uint16_t log_count;
static volatile uint8_t log_enabled;
static volatile uint8_t wire_enabled;
static volatile uint8_t slave_enabled;
static volatile uint16_t slave_low;
static volatile uint16_t slave_answer;
static uint32_t log_period;
/* Samples as pairs: clock, data. Only this is short enough for I2C. */
static volatile uint8_t log_fast;
/* Only one sample, for a signal which is repeated. */
static volatile uint8_t log_once;
/* Data is the direction of the pin: high while the line is released. */
static volatile uint8_t log_drive;
static uint8_t *log_next;
static uint8_t *log_end;

#ifdef __MIKROC__
#define SYSTICK_HANDLER void SysTick_Handler( void ) iv 15
#else
#define SYSTICK_HANDLER void SysTick_Handler( void )
#endif

SYSTICK_HANDLER
{
    uint8_t levels = 0;
    /* Fast sampling is only used by SPI and I2C. */
    #if ( HIL_BUILD_GROUPS & 0x30 )
    uint8_t data_level;
    hil_pin_t clock_pin;
    hil_pin_t data_pin;

    if ( log_fast )
    {
        if ( log_once )
        {
            SYSTICK_CTRL = 0;
        }
        if ( log_next != log_end )
        {
            /* Both pins as close in time as possible, also without optimization. */
            clock_pin = log_clock;
            data_pin = log_data;
            levels = HIL_RAW( clock_pin );
            data_level = HIL_RAW( data_pin );
            *log_next++ = levels;
            *log_next++ = data_level;
        }
        return;
    }
    #endif

    if ( HIL_RAW( log_clock ) )
    {
        levels = LOG_CLOCK;
    }
    if ( log_drive ? !HIL_DRIVEN( log_data ) : HIL_RAW( log_data ) )
    {
        levels |= LOG_DATA;
    }
    if ( wire_enabled )
    {
        /* Wire made of software: the input follows the output through a weak pull. */
        if ( levels & LOG_DATA )
        {
            hil_port_pull( wire_to, 1 );
        }
        else
        {
            hil_port_pull( wire_to, 0 );
        }
    }
    #if ( HIL_BUILD_GROUPS & 0x40 )
    if ( slave_enabled )
    {
        /* One Wire device which answers on reset. The driver clears the output register,
           which also selects the pull, so the pull is renewed every time. */
        if ( HIL_DRIVEN( wire_to ) )
        {
            slave_low++;
        }
        else
        {
            if ( slave_low > 10 )
            {
                slave_answer = 12;
            }
            slave_low = 0;
            if ( slave_answer && ( slave_enabled == 1 ) )
            {
                hil_port_pull( wire_to, 0 );
                slave_answer--;
            }
            else
            {
                hil_port_pull( wire_to, 1 );
            }
        }
    }
    #endif
    if ( log_enabled && ( log_count < LOG_SAMPLES ) )
    {
        sample_buffer[ log_count ] = levels;
        log_count++;
    }
}

static void log_start( pin_name_t clock_pin, pin_name_t data_pin, uint32_t rate_hz )
{
    observe( &log_clock, clock_pin );
    observe( &log_data, data_pin );
    log_count = 0;
    log_enabled = 1;
    log_next = sample_buffer;
    log_end = sample_buffer + LOG_SAMPLES;
    log_period = clock_hz / rate_hz;
    SYSTICK_CTRL = 0;
    SYSTICK_RELOAD = log_period - 1;
    SYSTICK_VALUE = 0;
    hal_ll_core_enable_interrupts();
    SYSTICK_CTRL = 7;
}

static void log_stop( void )
{
    #if ( HIL_BUILD_GROUPS & 0x30 )
    uint16_t index;
    #endif

    SYSTICK_CTRL = 0;
    #if ( HIL_BUILD_GROUPS & 0x30 )
    if ( log_fast )
    {
        log_count = ( uint16_t )( log_next - sample_buffer ) / 2;
        for ( index = 0; index < log_count; index++ )
        {
            sample_buffer[ index ] = ( sample_buffer[ 2 * index ] ? LOG_CLOCK : 0 ) | ( sample_buffer[ 2 * index + 1 ] ? LOG_DATA : 0 );
        }
    }
    #endif
    log_enabled = 0;
    log_fast = 0;
    log_drive = 0;
    wire_enabled = 0;
    slave_enabled = 0;
    time_init();
}

/* Checks if one pin can be moved by a pull or by another pin. */
static uint8_t pull_moves_slowly( hil_pin_t *pin, uint8_t slow )
{
    #ifdef HIL_PORT_CAN_PULL
    uint8_t cycle;

    for ( cycle = 0; cycle < 2; cycle++ )
    {
        /* Low level first, otherwise the remaining charge looks like a working pull up. */
        hil_port_pull( *pin, 0 );
        wait_100us();
        if ( slow )
        {
            Delay_5ms();
        }
        if ( HIL_RAW( *pin ) )
        {
            return 0;
        }
        hil_port_pull( *pin, 1 );
        wait_100us();
        if ( slow )
        {
            Delay_5ms();
        }
        if ( !HIL_RAW( *pin ) )
        {
            return 0;
        }
    }

    return 1;
    #else
    return 0;
    #endif
}

#define pull_moves(_pin) pull_moves_slowly( _pin, 0 )

static uint8_t pins_are_wired( pin_name_t output, pin_name_t input )
{
    digital_out_t from;
    digital_in_t to;
    uint8_t index;
    uint8_t wired = 1;

    digital_out_init( &from, output );
    digital_in_init( &to, input );
    for ( index = 0; index < 8; index++ )
    {
        digital_out_write( &from, index & 1 );
        #ifdef HIL_PORT_CAN_PULL
        hil_port_pull( to.pin, !( index & 1 ) );
        #endif
        Delay_50us();
        if ( digital_in_read( &to ) != ( index & 1 ) )
        {
            wired = 0;
        }
    }
    digital_in_init( &to, output );
    digital_in_init( &to, input );

    return wired;
}

/* --------------------------------------------------------------------- GPIO */
#if ( HIL_BUILD_GROUPS & 0x01 )
static pin_name_t socket_pin( const hil_socket_t *socket, uint8_t index )
{
    switch ( index )
    {
        case 0: return socket->an;
        case 1: return socket->rst;
        case 2: return socket->cs;
        case 3: return socket->sck;
        case 4: return socket->miso;
        case 5: return socket->mosi;
        case 6: return socket->pwm;
        case 7: return socket->intr;
        case 8: return socket->uart_in;
        case 9: return socket->uart_out;
        case 10: return socket->scl;
        default: return socket->sda;
    }
}

static void test_gpio( void )
{
    digital_out_t output;
    digital_in_t input;
    hil_pin_t pin;
    hil_pin_t other;
    uint8_t index;
    uint8_t second;
    uint8_t level;
    uint8_t partner;
    int32_t shorted;

    for ( index = 0; index < 12; index++ )
    {
        begin( HIL_T_GPIO_OUT_HIGH, index );
        if ( HIL_IS_DEBUG( socket_pin( current, index ) ) )
        {
            report( HIL_T_GPIO_OUT_HIGH, index, HIL_SKIP, 1, HIL_WHY_DEBUG_PIN );
            continue;
        }
        if ( DIGITAL_OUT_SUCCESS != digital_out_init( &output, socket_pin( current, index ) ) )
        {
            report( HIL_T_GPIO_OUT_HIGH, index, HIL_FAIL, 0, -1 );
            continue;
        }
        observe( &pin, socket_pin( current, index ) );

        digital_out_high( &output );
        Delay_50us();
        check_equal( HIL_T_GPIO_OUT_HIGH, index, 1, HIL_RAW( pin ) ? 1 : 0 );
        digital_out_low( &output );
        Delay_50us();
        check_equal( HIL_T_GPIO_OUT_LOW, index, 0, HIL_RAW( pin ) ? 1 : 0 );
        digital_out_toggle( &output );
        Delay_50us();
        level = HIL_RAW( pin ) ? 1 : 0;
        digital_out_toggle( &output );
        Delay_50us();
        level |= HIL_RAW( pin ) ? 0 : 2;
        check_equal( HIL_T_GPIO_TOGGLE, index, 3, level );

        /* Input: last driven level stays on the pin capacitance, or the pull sets it. */
        for ( second = 0; second < 2; second++ )
        {
            level = second ? 0 : 1;
            digital_out_init( &output, socket_pin( current, index ) );
            digital_out_write( &output, level );
            Delay_10us();
            digital_in_init( &input, socket_pin( current, index ) );
            #ifdef HIL_PORT_CAN_PULL
            if ( !pull_moves_slowly( &pin, 1 ) )
            {
                #ifdef HIL_PORT_CAN_HOLD
                /* I2C line with a pull up resistor: it must return to high alone, and be read as low when held. */
                digital_in_init( &input, socket_pin( current, index ) );
                Delay_1ms();
                if ( ( index >= 10 ) && HIL_RAW( pin ) )
                {
                    hil_port_hold_low( pin );
                    wait_100us();
                    if ( level )
                    {
                        hil_port_release( pin );
                        wait_100us();
                    }
                    check_equal( second ? HIL_T_GPIO_IN_LOW : HIL_T_GPIO_IN_HIGH, index, level, digital_in_read( &input ) );
                    hil_port_release( pin );
                    continue;
                }
                #endif
                report( second ? HIL_T_GPIO_IN_LOW : HIL_T_GPIO_IN_HIGH, index, HIL_SKIP, level, HIL_WHY_LINE_DRIVEN );
                continue;
            }
            if ( level )
            {
                hil_port_pull( pin, 1 );
            }
            else
            {
                hil_port_pull( pin, 0 );
            }
            Delay_5ms();
            #endif
            check_equal( second ? HIL_T_GPIO_IN_LOW : HIL_T_GPIO_IN_HIGH, index, level, digital_in_read( &input ) );
        }

        #ifdef HIL_PORT_CAN_PULL
        /* No other pin of the socket may follow this one against its own pull,
           except through the test wires: MISO to MOSI and RX to TX. */
        shorted = 0;
        partner = ( ( index == 4 ) || ( index == 8 ) ) ? ( index + 1 ) : ( ( ( index == 5 ) || ( index == 9 ) ) ? ( index - 1 ) : index );
        digital_out_init( &output, socket_pin( current, index ) );
        for ( second = 0; second < 12; second++ )
        {
            if ( ( second == index ) || ( second == partner ) || HIL_IS_DEBUG( socket_pin( current, second ) ) ||
                 ( socket_pin( current, second ) == socket_pin( current, index ) ) )
            {
                continue;
            }
            digital_in_init( &input, socket_pin( current, second ) );
            observe( &other, socket_pin( current, second ) );
            digital_out_low( &output );
            hil_port_pull( other, 1 );
            wait_100us();
            level = HIL_RAW( other ) ? 1 : 0;
            digital_out_high( &output );
            hil_port_pull( other, 0 );
            wait_100us();
            if ( !level && HIL_RAW( other ) )
            {
                shorted |= 1L << second;
            }
            digital_in_init( &input, socket_pin( current, second ) );
        }
        /* Release the pin, otherwise it drives against the next one through a test wire. */
        digital_in_init( &input, socket_pin( current, index ) );
        check_equal( HIL_T_GPIO_SHORT, index, 0, shorted );
        #endif
    }
    for ( index = 0; index < 12; index++ )
    {
        if ( !HIL_IS_DEBUG( socket_pin( current, index ) ) )
        {
            digital_in_init( &input, socket_pin( current, index ) );
        }
    }
}

#endif

/* ---------------------------------------------------------------------- ADC */
#if ( HIL_BUILD_GROUPS & 0x02 )
static uint16_t adc_full_scale( analog_in_resolution_t resolution )
{
    switch ( resolution )
    {
        case ANALOG_IN_RESOLUTION_6_BIT: return 0x003F;
        case ANALOG_IN_RESOLUTION_8_BIT: return 0x00FF;
        case ANALOG_IN_RESOLUTION_10_BIT: return 0x03FF;
        case ANALOG_IN_RESOLUTION_14_BIT: return 0x3FFF;
        case ANALOG_IN_RESOLUTION_16_BIT: return 0xFFFF;
        default: return 0x0FFF;
    }
}

static void test_adc( void )
{
    static analog_in_t adc;
    static analog_in_t second_adc;
    analog_in_config_t config;
    digital_out_t output;
    uint16_t value;
    uint16_t other_value;
    uint16_t full;
    float voltage;
    uint8_t index;
    uint8_t pass;
    const hil_socket_t *neighbour;

    begin( HIL_T_ADC_OPEN, 0 );
    memset( &adc, 0, sizeof( adc ) );
    memset( &second_adc, 0, sizeof( second_adc ) );
    analog_in_configure_default( &config );
    config.input_pin = current->an;
    if ( ADC_ERROR == analog_in_open( &adc, &config ) )
    {
        report( HIL_T_ADC_OPEN, 0, HIL_FAIL, 0, -1 );
        return;
    }
    report( HIL_T_ADC_OPEN, 0, HIL_PASS, 0, 0 );
    analog_in_set_vref_input( &adc, ANALOG_IN_VREF_INTERNAL );
    analog_in_set_vref_value( &adc, 3.3 );
    full = adc_full_scale( ANALOG_IN_RESOLUTION_DEFAULT );

    /* Permille of the full scale. Sampling takes a part of the pin charge. */
    for ( index = 0; index < 2; index++ )
    {
        begin( index ? HIL_T_ADC_LOW : HIL_T_ADC_HIGH, 12 );
        /* The sampling capacitor brings charge of the previous conversion to the floating pin,
           so only the last conversion at the same level counts. */
        for ( pass = 0; pass < 4; pass++ )
        {
            analog_in_close( &adc );
            digital_out_init( &output, current->an );
            digital_out_write( &output, !index );
            Delay_1ms();
            analog_in_open( &adc, &config );
            value = 0;
            analog_in_read( &adc, &value );
        }
        value = ( uint16_t )( ( ( uint32_t )value * 1000 ) / full );
        if ( index )
        {
            report( HIL_T_ADC_LOW, 12, ( value < 100 ) ? HIL_PASS : HIL_FAIL, 0, value );
        }
        else
        {
            report( HIL_T_ADC_HIGH, 12, ( ( value > 400 ) && ( value <= 1000 ) ) ? HIL_PASS : HIL_FAIL, 1000, value );
        }
    }

    #ifdef HIL_ADC_14_BIT
    begin( HIL_T_ADC_RESOLUTION, 14 );
    if ( ADC_ERROR != analog_in_set_resolution( &adc, ANALOG_IN_RESOLUTION_14_BIT ) )
    {
        analog_in_close( &adc );
        config.resolution = ANALOG_IN_RESOLUTION_14_BIT;
        digital_out_init( &output, current->an );
        digital_out_high( &output );
        Delay_1ms();
        analog_in_open( &adc, &config );
        value = 0;
        analog_in_read( &adc, &value );
        report( HIL_T_ADC_RESOLUTION, 14, ( ( value > 6500 ) && ( value < 16384 ) ) ? HIL_PASS : HIL_FAIL, 16383, value );
        config.resolution = ANALOG_IN_RESOLUTION_DEFAULT;
        analog_in_close( &adc );
        analog_in_open( &adc, &config );
    }
    else
    {
        report( HIL_T_ADC_RESOLUTION, 14, HIL_INFO, 14, 0 );
        /* The driver keeps the refused resolution in the object, and the next
           change of the channel would fail because of it. */
        analog_in_set_resolution( &adc, ANALOG_IN_RESOLUTION_DEFAULT );
    }
    #endif

    begin( HIL_T_ADC_VOLTAGE, 0 );
    analog_in_set_vref_value( &adc, 3.3 );
    analog_in_read( &adc, &value );
    analog_in_read_voltage( &adc, &voltage );
    /* Two reads of a floating pin, so only the scale is checked. */
    report( HIL_T_ADC_VOLTAGE, 0, ( ( voltage >= 0 ) && ( voltage <= 3.31 ) ) ? HIL_PASS : HIL_FAIL, 3300, ( int32_t )( voltage * 1000 ) );

    /* Two clicks with analog output, one after another, one high and one low. */
    begin( HIL_T_ADC_SWITCH, 0 );
    neighbour = current;
    for ( index = 1; ( index < SOCKET_COUNT ) && ( neighbour->an == current->an ); index++ )
    {
        neighbour = &sockets[ ( current->number - 1 + index ) % SOCKET_COUNT ];
    }
    if ( neighbour->an == current->an )
    {
        report( HIL_T_ADC_SWITCH, 0, HIL_SKIP, 4, HIL_WHY_SHARED_PIN );
    }
    else
    {
        #ifdef HIL_PORT_CAN_CHARGE
        hil_pin_t pin;
        hil_pin_t neighbour_pin;
        digital_in_t input;
        #else
        digital_out_t neighbour_output;
        #endif
        uint8_t correct = 0;

        analog_in_configure_default( &config );
        config.input_pin = neighbour->an;
        analog_in_open( &second_adc, &config );
        for ( index = 0; index < 4; index++ )
        {
            #ifdef HIL_PORT_CAN_CHARGE
            /* First read selects the channel. Next ones remove the charge which the sampling
               capacitor has from the other pin. */
            observe( &pin, current->an );
            observe( &neighbour_pin, neighbour->an );
            for ( pass = 0; pass < 5; pass++ )
            {
                analog_in_read( &adc, &value );
                hil_port_charge( &pin, index & 1 );
            }
            analog_in_read( &adc, &value );
            for ( pass = 0; pass < 5; pass++ )
            {
                analog_in_read( &second_adc, &other_value );
                hil_port_charge( &neighbour_pin, !( index & 1 ) );
            }
            analog_in_read( &second_adc, &other_value );
            #else
            analog_in_read( &second_adc, &other_value );
            digital_out_init( &output, current->an );
            digital_out_write( &output, index & 1 );
            digital_out_init( &neighbour_output, neighbour->an );
            digital_out_write( &neighbour_output, !( index & 1 ) );
            Delay_1ms();
            analog_in_read( &adc, &value );
            analog_in_read( &second_adc, &other_value );
            #endif
            value = ( uint16_t )( ( ( uint32_t )value * 1000 ) / full );
            other_value = ( uint16_t )( ( ( uint32_t )other_value * 1000 ) / full );
            if ( ( index & 1 ) ? ( ( value > 400 ) && ( other_value < 100 ) ) : ( ( value < 100 ) && ( other_value > 400 ) ) )
            {
                correct++;
            }
        }
        #ifdef HIL_PORT_CAN_CHARGE
        digital_in_init( &input, current->an );
        digital_in_init( &input, neighbour->an );
        #endif
        check_equal( HIL_T_ADC_SWITCH, neighbour->number, 4, correct );
        analog_in_close( &second_adc );
    }
    analog_in_close( &adc );
}

#endif

/* ---------------------------------------------------------------------- PWM */
#if ( HIL_BUILD_GROUPS & 0x04 )
static uint32_t measured_freq;
static uint32_t measured_duty;

/* Frequency in Hz and duty in permille, 0 Hz if the pin does not change. */
static void measure_pwm( hil_pin_t *pin, uint32_t expected_freq )
{
    uint32_t period = clock_hz / expected_freq;
    uint32_t high = 0;
    uint8_t index;
    uint8_t last;

    if ( period < 1500 )
    {
        capture_raw( pin, RAW_SAMPLES );
    }
    else
    {
        /* More periods of a fast signal, because one sample takes up to 0.5 percent of them. */
        capture_edges( pin, period * ( ( period < 20000 ) ? 12 : 4 ) );
    }

    measured_freq = 0;
    measured_duty = edge_first_level ? 1000 : 0;
    if ( edge_count < 3 )
    {
        return;
    }
    /* Whole periods only: from the first edge to the last edge of the same direction. */
    last = ( edge_count - 1 ) & 0xFE;
    for ( index = 0; index < last; index++ )
    {
        /* After an even number of edges, the level is the inverted first level. */
        if ( ( ( index & 1 ) == 0 ) != ( edge_first_level != 0 ) )
        {
            high += edge_time[ index + 1 ] - edge_time[ index ];
        }
    }
    period = edge_time[ last ] - edge_time[ 0 ];
    measured_freq = ( uint32_t )( ( float )clock_hz * ( last / 2 ) / period + ( float )0.5 );
    measured_duty = ( uint32_t )( ( float )high * 1000 / period + ( float )0.5 );
}

static void test_pwm( void )
{
    static pwm_t pwm;
    static pwm_t second_pwm;
    pwm_config_t config;
    hil_pin_t pin;
    hil_pin_t second_pin;
    uint8_t index;
    uint32_t period;
    int32_t tolerance;
    const hil_socket_t *neighbour;
    static const uint16_t duties[] = { 0, 10, 100, 250, 500, 750, 900, 990, 1000 };

    begin( HIL_T_PWM_OPEN, 0 );
    memset( &pwm, 0, sizeof( pwm ) );
    memset( &second_pwm, 0, sizeof( second_pwm ) );
    pwm_configure_default( &config );
    config.pin = current->pwm;
    config.freq_hz = 5000;
    if ( PWM_ERROR == pwm_open( &pwm, &config ) )
    {
        report( HIL_T_PWM_OPEN, 0, HIL_FAIL, 0, -1 );
        return;
    }
    report( HIL_T_PWM_OPEN, 0, HIL_PASS, 0, 0 );
    observe( &pin, current->pwm );

    for ( index = 0; index < COUNT_OF( pwm_freqs ); index++ )
    {
        begin( HIL_T_PWM_FREQ, pwm_freqs[ index ] );
        if ( PWM_SUCCESS != pwm_set_freq( &pwm, pwm_freqs[ index ] ) )
        {
            report( HIL_T_PWM_FREQ, pwm_freqs[ index ], HIL_SKIP, pwm_freqs[ index ], HIL_WHY_NOT_SUPPORTED );
            continue;
        }
        pwm_set_duty( &pwm, 0.5 );
        pwm_start( &pwm );
        Delay_10ms();
        period = clock_hz / pwm_freqs[ index ];
        measure_pwm( &pin, pwm_freqs[ index ] );
        if ( ( period < 40 ) || ( ( period < 1500 ) && ( period < raw_sample_time * 4 ) ) )
        {
            /* A few samples per period at most, so only activity is checked.
               Second loop has another duration, if the first one matched the period. */
            if ( !edge_count )
            {
                capture_edges( &pin, clock_hz / 1000 );
            }
            report( HIL_T_PWM_TOGGLES, pwm_freqs[ index ], edge_count ? HIL_PASS : HIL_FAIL, 1, edge_count );
            report( HIL_T_PWM_FREQ, pwm_freqs[ index ], HIL_SKIP, pwm_freqs[ index ], HIL_WHY_TOO_FAST );
        }
        else
        {
            /* One percent, plus one timer clock and the time resolution. */
            tolerance = pwm_freqs[ index ] / 100 + ( pwm_freqs[ index ] / period ) + 1;
            check_near( HIL_T_PWM_FREQ, pwm_freqs[ index ], pwm_freqs[ index ], measured_freq, tolerance );
        }
    }

    /* A change of the frequency may stop the output, drv_pwm.h asks for a start after it. */
    pwm_set_freq( &pwm, 5000 );
    pwm_start( &pwm );
    for ( index = 0; index < ( sizeof( duties ) / sizeof( uint16_t ) ); index++ )
    {
        begin( HIL_T_PWM_DUTY, duties[ index ] );
        pwm_set_duty( &pwm, ( float )duties[ index ] / 1000 );
        Delay_1ms();
        measure_pwm( &pin, 5000 );
        check_near( HIL_T_PWM_DUTY, duties[ index ], duties[ index ], measured_duty,
                    ( ( 0 == duties[ index ] ) || ( 1000 == duties[ index ] ) ) ? 0 : ( ( ( 10 == duties[ index ] ) || ( 990 == duties[ index ] ) ) ? 5 : 10 ) );
    }

    begin( HIL_T_PWM_STOP, 0 );
    pwm_set_duty( &pwm, 0.5 );
    pwm_stop( &pwm );
    Delay_1ms();
    measure_pwm( &pin, 5000 );
    check_equal( HIL_T_PWM_STOP, 0, 0, edge_count );
    begin( HIL_T_PWM_RESTART, 0 );
    pwm_start( &pwm );
    Delay_1ms();
    measure_pwm( &pin, 5000 );
    check_near( HIL_T_PWM_RESTART, 0, 5000, measured_freq, 60 );

    /* Two clicks with PWM at the same time. Boards may share one PWM pin between sockets, so the next other pin is used. */
    neighbour = current;
    for ( index = 1; ( index < SOCKET_COUNT ) && ( neighbour->pwm == current->pwm ); index++ )
    {
        neighbour = &sockets[ ( current->number - 1 + index ) % SOCKET_COUNT ];
    }
    if ( neighbour->pwm == current->pwm )
    {
        report( HIL_T_PWM_PAIR, 0, HIL_SKIP, 250750, HIL_WHY_SHARED_PIN );
    }
    else
    {
        begin( HIL_T_PWM_PAIR, neighbour->number );
        config.pin = neighbour->pwm;
        if ( PWM_ERROR != pwm_open( &second_pwm, &config ) )
        {
            observe( &second_pin, neighbour->pwm );
            pwm_set_freq( &second_pwm, 5000 );
            pwm_set_duty( &second_pwm, 0.75 );
            pwm_start( &second_pwm );
            pwm_set_duty( &pwm, 0.25 );
            Delay_1ms();
            measure_pwm( &pin, 5000 );
            period = measured_duty;
            measure_pwm( &second_pin, 5000 );
            report( HIL_T_PWM_PAIR, neighbour->number,
                    ( ( period > 235 ) && ( period < 265 ) && ( measured_duty > 735 ) && ( measured_duty < 765 ) ) ? HIL_PASS : HIL_FAIL,
                    250750, period * 1000 + measured_duty );
            pwm_stop( &second_pwm );
            pwm_close( &second_pwm );
        }
    }
    pwm_stop( &pwm );
    pwm_close( &pwm );
}

#endif

/* --------------------------------------------------------------------- UART */
#if ( HIL_BUILD_GROUPS & 0x08 )
#define UART_RING (128)
static uint8_t uart_ring_in[ UART_RING ];
static uint8_t uart_ring_out[ UART_RING ];

static void uart_defaults( uart_config_t *config )
{
    uart_configure_default( config );
    config->tx_pin = current->uart_out;
    config->rx_pin = current->uart_in;
    config->tx_ring_size = UART_RING;
    config->rx_ring_size = UART_RING;
}

/* Sends one byte and records the waveform of the output pin. */
static uint32_t uart_capture_byte( uart_t *uart, hil_pin_t *pin, uint8_t value, uint32_t baud )
{
    uint32_t bit_time = clock_hz / baud;
    uint32_t samples;

    /* Fast byte is over before the capture starts, so three are sent. */
    payload[ 0 ] = value;
    payload[ 1 ] = value;
    payload[ 2 ] = value;
    Delay_5ms();
    uart_write( uart, payload, ( bit_time < 1500 ) ? 3 : 1 );
    if ( bit_time < 1500 )
    {
        /* From 4 to 10 cycles for one sample, two bytes are left. */
        samples = bit_time * 5;
        capture_raw( pin, ( samples > RAW_SAMPLES ) ? RAW_SAMPLES : ( ( samples < 200 ) ? 200 : samples ) );
    }
    else
    {
        capture_edges( pin, bit_time * 14 );
    }

    return bit_time;
}

/* Returns bits after the start bit, first bit is the lowest one. */
static uint16_t uart_decode( uint32_t bit_time, uint8_t bits )
{
    uint16_t frame = 0;
    uint32_t start = edge_first_level ? edge_time[ 0 ] : 0;
    uint8_t index;

    for ( index = 0; index < bits; index++ )
    {
        if ( level_at( start + bit_time * ( index + 1 ) + bit_time / 2 ) )
        {
            frame |= 1U << index;
        }
    }

    return frame;
}

/* Sends and receives 64 bytes, returns the number of correct ones. */
static int32_t uart_round_trip( uart_t *uart, uint32_t baud )
{
    uint8_t index;
    size_t got = 0;
    size_t part;
    uint32_t wait_ms = ( 64UL * 11UL * 1000UL ) / baud + 20;
    uint32_t started;
    int32_t correct = 0;

    for ( index = 0; index < 64; index++ )
    {
        payload[ index ] = ( uint8_t )( index * 37 + 11 );
        received[ index ] = 0;
    }
    uart_clear( uart );
    part = 0;
    /* First read enables reception. */
    if ( uart_read( uart, received, 1 ) > 0 )
    {
        uart_clear( uart );
    }
    uart_write( uart, payload, 64 );
    while ( wait_ms && ( got < 64 ) )
    {
        part = uart_read( uart, &received[ got ], 64 - got );
        if ( part <= 64 )
        {
            got += part;
        }
        /* Not Delay_1ms, which has its own test and may be too short. */
        started = TIME_NOW();
        while ( ELAPSED( started, TIME_NOW() ) < clock_hz / 1000 );
        wait_ms--;
    }
    for ( index = 0; index < 64; index++ )
    {
        if ( received[ index ] == payload[ index ] )
        {
            correct++;
        }
    }

    return correct;
}

static void test_uart( void )
{
    static uart_t uart;
    uart_config_t config;
    hil_pin_t pin_out;
    hil_pin_t pin_in;
    uint32_t bit_time;
    uint32_t measured;
    uint16_t sample;
    uint16_t first_start = 0;
    uint8_t starts;
    uint8_t index;
    uint8_t wired;
    int32_t correct;

    if ( HIL_IS_DEBUG( current->uart_out ) || HIL_IS_DEBUG( current->uart_in ) )
    {
        report( HIL_T_UART_OPEN, 0, HIL_SKIP, 0, HIL_WHY_DEBUG_PIN );
        return;
    }
    wired = pins_are_wired( current->uart_out, current->uart_in );
    observe( &pin_out, current->uart_out );
    observe( &pin_in, current->uart_in );

    /* Waveform of the output pin, without interrupts. */
    begin( HIL_T_UART_OPEN, 0 );
    memset( &uart, 0, sizeof( uart ) );
    uart_defaults( &config );
    config.is_interrupt = false;
    uart.tx_ring_buffer = uart_ring_out;
    uart.rx_ring_buffer = uart_ring_in;
    if ( UART_ERROR == uart_open( &uart, &config ) )
    {
        report( HIL_T_UART_OPEN, 0, HIL_FAIL, 0, -1 );
        return;
    }
    report( HIL_T_UART_OPEN, 0, HIL_PASS, 0, 0 );
    uart_set_parity( &uart, UART_PARITY_DEFAULT );
    uart_set_stop_bits( &uart, UART_STOP_BITS_DEFAULT );
    uart_set_data_bits( &uart, UART_DATA_BITS_DEFAULT );

    for ( index = 0; index < COUNT_OF( uart_bauds ); index++ )
    {
        begin( HIL_T_UART_TX_BAUD, uart_bauds[ index ] );
        if ( UART_SUCCESS != uart_set_baud( &uart, uart_bauds[ index ] ) )
        {
            report( HIL_T_UART_TX_BAUD, uart_bauds[ index ], HIL_SKIP, uart_bauds[ index ], HIL_WHY_NOT_SUPPORTED );
            continue;
        }
        bit_time = uart_capture_byte( &uart, &pin_out, 0x55, uart_bauds[ index ] );
        if ( bit_time < 40 )
        {
            report( HIL_T_UART_TX_BAUD, uart_bauds[ index ], HIL_SKIP, uart_bauds[ index ], HIL_WHY_TOO_FAST );
            continue;
        }
        /* Every bit of 0x55 has an edge. Capture may miss the first one. */
        measured = 0;
        if ( edge_count >= 9 )
        {
            measured = ( uint32_t )( ( float )clock_hz * 8 / ( edge_time[ edge_count - 1 ] - edge_time[ edge_count - 9 ] ) + ( float )0.5 );
        }
        check_near( HIL_T_UART_TX_BAUD, uart_bauds[ index ], uart_bauds[ index ], measured, uart_bauds[ index ] / 50 );
    }

    /* 0xA3 has odd bit order when reversed and even number of ones. */
    uart_set_baud( &uart, 9600 );
    begin( HIL_T_UART_TX_FRAME, 9600 );
    bit_time = uart_capture_byte( &uart, &pin_out, 0xA3, 9600 );
    check_equal( HIL_T_UART_TX_FRAME, 9600, 0x1A3, uart_decode( bit_time, 9 ) );
    for ( index = 1; index < 3; index++ )
    {
        begin( HIL_T_UART_TX_PARITY, index );
        uart_set_parity( &uart, ( index == 1 ) ? UART_PARITY_EVEN : UART_PARITY_ODD );
        bit_time = uart_capture_byte( &uart, &pin_out, 0xA3, 9600 );
        check_equal( HIL_T_UART_TX_PARITY, index, ( index == 1 ) ? 0x2A3 : 0x3A3, uart_decode( bit_time, 10 ) );
    }
    uart_set_parity( &uart, UART_PARITY_NONE );

    /* Distance of start bits in two bytes shows the number of stop bits. */
    for ( index = 1; index < 3; index++ )
    {
        begin( HIL_T_UART_TX_STOP, index );
        uart_set_stop_bits( &uart, ( index == 1 ) ? UART_STOP_BITS_ONE : UART_STOP_BITS_TWO );
        payload[ 0 ] = 0xFF;
        payload[ 1 ] = 0xFF;
        payload[ 2 ] = 0xFF;
        Delay_5ms();
        /* Sampled during the write. */
        log_start( current->uart_out, current->uart_out, STOP_RATE );
        uart_write( &uart, payload, 3 );
        Delay_5ms();
        log_stop();
        measured = 0;
        starts = 0;
        for ( sample = 1; sample < log_count; sample++ )
        {
            if ( ( sample_buffer[ sample - 1 ] & LOG_DATA ) && !( sample_buffer[ sample ] & LOG_DATA ) )
            {
                if ( !starts )
                {
                    first_start = sample;
                }
                starts++;
                measured = ( ( uint32_t )( sample - first_start ) * 48000UL + STOP_RATE / 2 ) / STOP_RATE;
            }
        }
        /* Start of the first byte to start of the third one, in tenths of a bit for one frame. */
        if ( starts != 3 )
        {
            measured = 0;
        }
        check_near( HIL_T_UART_TX_STOP, index, 90 + index * 10, measured, 3 );
    }
    uart_set_stop_bits( &uart, UART_STOP_BITS_ONE );

    /* Without interrupts at a low baud rate no byte may be lost: 16 bytes last 33 ms. */
    begin( HIL_T_UART_POLLING, 4800 );
    uart_set_baud( &uart, 4800 );
    for ( index = 0; index < 16; index++ )
    {
        payload[ index ] = 0xFF;
    }
    log_start( current->uart_out, current->uart_out, POLLING_RATE );
    wait_100us();
    uart_write( &uart, payload, 16 );
    Delay_10ms();
    log_stop();
    starts = 0;
    for ( sample = 1; sample < log_count; sample++ )
    {
        if ( ( sample_buffer[ sample - 1 ] & LOG_DATA ) && !( sample_buffer[ sample ] & LOG_DATA ) )
        {
            starts++;
        }
    }
    check_equal( HIL_T_UART_POLLING, 4800, 16, starts );
    uart_close( &uart );

    /* Reception, with interrupts and ring buffers, like in click drivers. */
    begin( HIL_T_UART_EMPTY, 0 );
    uart_defaults( &config );
    uart.tx_ring_buffer = uart_ring_out;
    uart.rx_ring_buffer = uart_ring_in;
    uart_open( &uart, &config );
    uart_set_parity( &uart, UART_PARITY_DEFAULT );
    uart_set_stop_bits( &uart, UART_STOP_BITS_DEFAULT );
    uart_set_data_bits( &uart, UART_DATA_BITS_DEFAULT );
    uart_set_blocking( &uart, false );
    uart_set_baud( &uart, 9600 );
    index = pull_moves( &pin_in );
    if ( index || wired )
    {
        uart_read( &uart, received, 1 );
        Delay_5ms();
        uart_clear( &uart );
        /* Non blocking read without data returns immediately. */
        check_equal( HIL_T_UART_EMPTY, 0, 0, uart_read( &uart, received, 4 ) );
    }
    /* With a wire, the pin is proven by the loop below. */
    if ( index && !wired )
    {
        #ifdef HIL_PORT_CAN_PULL
        begin( HIL_T_UART_RX_PIN, 9600 );
        observe( &wire_to, current->uart_in );
        log_start( current->uart_out, current->uart_out, 150000 );
        log_enabled = 0;
        wire_enabled = 1;
        Delay_5ms();
        correct = uart_round_trip( &uart, 9600 );
        log_stop();
        check_equal( HIL_T_UART_RX_PIN, 9600, 64, correct );
        #else
        report( HIL_T_UART_RX_PIN, 9600, HIL_SKIP, 64, HIL_WHY_NO_STIMULUS );
        #endif
    }
    else if ( !wired )
    {
        #ifdef HIL_PORT_CAN_PULL
        report( HIL_T_UART_RX_PIN, 9600, HIL_SKIP, 64, HIL_WHY_LINE_DRIVEN );
        #else
        report( HIL_T_UART_RX_PIN, 9600, HIL_SKIP, 64, HIL_WHY_NO_STIMULUS );
        #endif
    }

    for ( index = 0; index < COUNT_OF( uart_bauds ); index++ )
    {
        if ( UART_SUCCESS != uart_set_baud( &uart, uart_bauds[ index ] ) )
        {
            /* Already reported with the waveform. */
            continue;
        }
        if ( wired )
        {
            begin( HIL_T_UART_LOOP_WIRE, uart_bauds[ index ] );
            check_equal( HIL_T_UART_LOOP_WIRE, uart_bauds[ index ], 64, uart_round_trip( &uart, uart_bauds[ index ] ) );
        }
        #ifdef HIL_PORT_UART_LOOPBACK
        else
        {
            begin( HIL_T_UART_LOOP_INTERNAL, uart_bauds[ index ] );
            hil_port_loopback( 1 );
            check_equal( HIL_T_UART_LOOP_INTERNAL, uart_bauds[ index ], 64, uart_round_trip( &uart, uart_bauds[ index ] ) );
        }
        #endif
    }

    #ifndef HIL_PORT_UART_LOOPBACK
    if ( !wired )
    {
        uart_close( &uart );
        return;
    }
    #endif
    begin( HIL_T_UART_BLOCKING, 115200 );
    uart_set_baud( &uart, 115200 );
    if ( !wired )
    {
        hil_port_loopback( 1 );
    }
    uart_clear( &uart );
    uart_set_blocking( &uart, true );
    for ( index = 0; index < 32; index++ )
    {
        payload[ index ] = 0x80 + index;
        received[ index ] = 0;
    }
    uart_write( &uart, payload, 32 );
    /* A lost byte would make the blocking read endless, so the number of bytes is checked first. */
    for ( index = 0; ( index < 100 ) && ( uart_bytes_available( &uart ) < 32 ); index++ )
    {
        Delay_1ms();
    }
    if ( uart_bytes_available( &uart ) < 32 )
    {
        report( HIL_T_UART_BLOCKING, 115200, HIL_FAIL, 32, uart_bytes_available( &uart ) );
        if ( !wired )
        {
            hil_port_loopback( 0 );
        }
        uart_close( &uart );
        return;
    }
    /* Blocking read waits for at least one byte. */
    index = 0;
    while ( index < 32 )
    {
        index += uart_read( &uart, &received[ index ], 32 - index );
    }
    correct = 0;
    for ( index = 0; index < 32; index++ )
    {
        if ( received[ index ] == payload[ index ] )
        {
            correct++;
        }
    }
    check_equal( HIL_T_UART_BLOCKING, 115200, 32, correct );
    if ( !wired )
    {
        hil_port_loopback( 0 );
    }
    uart_close( &uart );
}

#endif

/* ---------------------------------------------------------------------- SPI */
#if ( HIL_BUILD_GROUPS & 0x10 )
static const uint8_t spi_pattern[ 4 ] = { 0xA5, 0x3C, 0x01, 0x80 };

static void spi_defaults( spi_master_config_t *config )
{
    spi_master_configure_default( config );
    config->sck = current->sck;
    config->miso = current->miso;
    config->mosi = current->mosi;
}

/* Decodes MOSI from the log, returns the number of correct bytes or an error. */
static int32_t spi_decode( uint8_t mode )
{
    uint16_t index;
    uint8_t clocks = 0;
    uint8_t decoded[ 4 ];
    uint8_t rising = ( ( mode == 0 ) || ( mode == 3 ) ) ? 1 : 0;
    uint8_t now;
    uint8_t before;

    decoded[ 0 ] = decoded[ 1 ] = decoded[ 2 ] = decoded[ 3 ] = 0;
    for ( index = 1; index < log_count; index++ )
    {
        before = sample_buffer[ index - 1 ];
        now = sample_buffer[ index ];
        if ( ( ( now ^ before ) & LOG_CLOCK ) && ( ( ( now & LOG_CLOCK ) != 0 ) == rising ) )
        {
            /* On the sampling edge, data has to be stable. */
            if ( ( now ^ before ) & LOG_DATA )
            {
                return -2;
            }
            if ( clocks < 32 )
            {
                decoded[ clocks >> 3 ] = ( decoded[ clocks >> 3 ] << 1 ) | ( ( now & LOG_DATA ) ? 1 : 0 );
            }
            clocks++;
        }
    }
    if ( clocks != 32 )
    {
        return -100 - clocks;
    }
    clocks = 0;
    for ( index = 0; index < 4; index++ )
    {
        if ( decoded[ index ] == spi_pattern[ index ] )
        {
            clocks++;
        }
    }

    return clocks;
}

/* Waveform which is too fast for sampling in one pass: every byte is sent many times and sampled once,
   each time a little later. The first run without a sample measures the time of one transfer.
   Returns zero when the clock is too fast even for this. */
static uint8_t spi_repeat_and_sample( spi_master_t *spi, uint8_t mode, uint32_t clock_time )
{
    uint32_t started;
    uint32_t window;
    uint32_t step = clock_time / 8;
    uint32_t moment;
    uint8_t index;

    spi_master_write( spi, &spi_pattern[ 0 ], 1 );
    started = TIME_NOW();
    Delay_1us();
    Delay_1us();
    spi_master_transfer( spi, &spi_pattern[ 0 ], &received[ 0 ], 1 );
    window = ELAPSED( started, TIME_NOW() ) + clock_time;
    if ( ( step < 12 ) || ( ( window / step + 1 ) * 8 > LOG_SAMPLES ) )
    {
        return 0;
    }

    observe( &log_clock, current->sck );
    observe( &log_data, current->mosi );
    log_next = sample_buffer;
    log_end = sample_buffer + LOG_SAMPLES;
    log_fast = 1;
    log_once = 1;
    hal_ll_core_enable_interrupts();
    for ( index = 0; index < 4; index++ )
    {
        received[ index ] = 0;
        for ( moment = 40; moment < window; moment += step )
        {
            /* The clock may still be active after the previous byte, which has its own test. */
            wait_50us();
            /* Restarts the clock divider, so that every byte starts at the same moment. */
            spi_master_set_mode( spi, ( spi_master_mode_t )mode );
            SYSTICK_CTRL = 0;
            SYSTICK_RELOAD = moment;
            SYSTICK_VALUE = 0;
            SYSTICK_CTRL = 7;
            /* An interrupt takes some time, and the first sample has to be older than the first clock. */
            Delay_1us();
            Delay_1us();
            spi_master_transfer( spi, &spi_pattern[ index ], &received[ index ], 1 );
            /* The last samples are after the transfer. */
            while ( SYSTICK_CTRL & 1 );
        }
    }
    log_stop();
    log_once = 0;

    return 1;
}

static int32_t spi_round_trip( spi_master_t *spi )
{
    uint8_t index;
    int32_t correct = 0;

    for ( index = 0; index < 64; index++ )
    {
        payload[ index ] = ( uint8_t )( index * 53 + 7 );
        received[ index ] = 0;
    }
    spi_master_transfer( spi, payload, received, 64 );
    for ( index = 0; index < 64; index++ )
    {
        if ( received[ index ] == payload[ index ] )
        {
            correct++;
        }
    }

    return correct;
}

static void test_spi( void )
{
    static spi_master_t spi;
    static spi_master_t second_spi;
    spi_master_config_t config;
    digital_out_t chip_select;
    hil_pin_t pin_clock;
    hil_pin_t pin_miso;
    hil_pin_t pin_cs;
    uint32_t started;
    uint32_t elapsed;
    uint32_t slow = 0;
    uint32_t slowest;
    uint32_t clock_time;
    uint8_t wired;
    uint8_t moves;
    uint8_t mode;
    uint8_t index;
    int32_t correct;

    wired = pins_are_wired( current->mosi, current->miso );
    observe( &pin_clock, current->sck );
    observe( &pin_miso, current->miso );

    begin( HIL_T_SPI_OPEN, 0 );
    memset( &spi, 0, sizeof( spi ) );
    memset( &second_spi, 0, sizeof( second_spi ) );
    spi_defaults( &config );
    if ( SPI_MASTER_ERROR == spi_master_open( &spi, &config ) )
    {
        report( HIL_T_SPI_OPEN, 0, HIL_FAIL, 0, -1 );
        return;
    }
    report( HIL_T_SPI_OPEN, 0, HIL_PASS, 0, 0 );

    /* CS is a plain output, handled by the driver. */
    begin( HIL_T_SPI_CS, 0 );
    if ( HIL_IS_DEBUG( current->cs ) )
    {
        report( HIL_T_SPI_CS, 0, HIL_SKIP, 3, HIL_WHY_DEBUG_PIN );
    }
    else
    {
        digital_out_init( &chip_select, current->cs );
        observe( &pin_cs, current->cs );
        spi_master_set_chip_select_polarity( SPI_MASTER_CHIP_SELECT_POLARITY_ACTIVE_LOW );
        spi_master_deselect_device( current->cs );
        Delay_10us();
        index = HIL_RAW( pin_cs ) ? 2 : 0;
        spi_master_select_device( current->cs );
        Delay_10us();
        index |= HIL_RAW( pin_cs ) ? 0 : 1;
        spi_master_deselect_device( current->cs );
        check_equal( HIL_T_SPI_CS, 0, 3, index );
    }

    /* Can the clock be slow enough for observing? */
    spi_master_set_speed( &spi, 8000 );
    spi_master_set_mode( &spi, SPI_MASTER_MODE_0 );
    spi_master_set_default_write_data( &spi, 0 );
    received[ 0 ] = 0;
    spi_master_write( &spi, received, 1 );
    started = TIME_NOW();
    spi_master_write( &spi, received, 1 );
    elapsed = ELAPSED( started, TIME_NOW() );
    slow = ( elapsed > ( clock_hz / 20000 ) * 8 ) ? 1 : 0;
    /* Many bytes, so that the time of one clock is known better. */
    started = TIME_NOW();
    spi_master_write( &spi, payload, slow ? 1 : 64 );
    clock_time = ELAPSED( started, TIME_NOW() ) / ( slow ? 8 : 512 );
    moves = pull_moves( &pin_miso );

    for ( mode = 0; mode < 4; mode++ )
    {
        begin( HIL_T_SPI_IDLE, mode );
        spi_master_set_mode( &spi, ( spi_master_mode_t )mode );
        /* The clock has to be idle when the driver returns, because CS changes after that. */
        spi_master_write( &spi, received, 1 );
        check_equal( HIL_T_SPI_IDLE, mode, ( mode > 1 ) ? 1 : 0, HIL_RAW( pin_clock ) ? 1 : 0 );

        begin( HIL_T_SPI_WAVE, mode );
        if ( slow )
        {
            for ( index = 0; index < 4; index++ )
            {
                payload[ index ] = spi_pattern[ index ];
                received[ index ] = 0;
            }
            observe( &wire_to, current->miso );
            #ifdef HIL_PORT_CAN_PULL
            wire_enabled = moves;
            #endif
            log_start( current->sck, current->mosi, 120000 );
            Delay_50us();
            spi_master_transfer( &spi, payload, received, 4 );
            Delay_50us();
            log_stop();
            check_equal( HIL_T_SPI_WAVE, mode, 4, spi_decode( mode ) );
            if ( moves || wired )
            {
                correct = 0;
                for ( index = 0; index < 4; index++ )
                {
                    if ( received[ index ] == spi_pattern[ index ] )
                    {
                        correct++;
                    }
                }
                check_equal( HIL_T_SPI_MISO_PIN, mode, 4, correct );
            }
            else
            {
                #ifdef HIL_PORT_CAN_PULL
                report( HIL_T_SPI_MISO_PIN, mode, HIL_SKIP, 4, HIL_WHY_LINE_DRIVEN );
                #else
                report( HIL_T_SPI_MISO_PIN, mode, HIL_SKIP, 4, HIL_WHY_NO_STIMULUS );
                #endif
            }
        }
        else if ( spi_repeat_and_sample( &spi, mode, clock_time ) )
        {
            check_equal( HIL_T_SPI_WAVE, mode, 4, spi_decode( mode ) );
            if ( wired )
            {
                correct = 0;
                for ( index = 0; index < 4; index++ )
                {
                    if ( received[ index ] == spi_pattern[ index ] )
                    {
                        correct++;
                    }
                }
                check_equal( HIL_T_SPI_MISO_PIN, mode, 4, correct );
            }
        }
        else
        {
            report( HIL_T_SPI_WAVE, mode, HIL_SKIP, 4, HIL_WHY_NO_SPEED );
        }

        for ( index = 0; index < COUNT_OF( spi_speeds ); index++ )
        {
            spi_master_set_speed( &spi, spi_speeds[ index ] );
            if ( wired )
            {
                begin( HIL_T_SPI_LOOP_WIRE, spi_speeds[ index ] * 10 + mode );
                check_equal( HIL_T_SPI_LOOP_WIRE, spi_speeds[ index ] * 10 + mode, 64, spi_round_trip( &spi ) );
            }
            #ifdef HIL_PORT_SPI_LOOPBACK
            else
            {
                begin( HIL_T_SPI_LOOP_INTERNAL, spi_speeds[ index ] * 10 + mode );
                spi_master_write( &spi, received, 1 );
                hil_port_loopback( 1 );
                check_equal( HIL_T_SPI_LOOP_INTERNAL, spi_speeds[ index ] * 10 + mode, 64, spi_round_trip( &spi ) );
                hil_port_loopback( 0 );
            }
            #endif
        }
        spi_master_set_speed( &spi, 8000 );
    }

    /* Bit rate, with pauses between bytes included. It must never be higher than selected. */
    spi_master_set_mode( &spi, SPI_MASTER_MODE_0 );
    begin( HIL_T_SPI_RATE, 0 );
    spi_master_set_speed( &spi, 1 );
    spi_master_write( &spi, payload, 1 );
    started = TIME_NOW();
    spi_master_write( &spi, payload, 64 );
    elapsed = ELAPSED( started, TIME_NOW() );
    slowest = ( uint32_t )( ( float )clock_hz * 512 / elapsed );
    for ( index = 0; index < COUNT_OF( spi_speeds ); index++ )
    {
        begin( HIL_T_SPI_RATE, spi_speeds[ index ] );
        if ( slowest > ( spi_speeds[ index ] + spi_speeds[ index ] / 50 ) )
        {
            /* The largest divider is still too fast. */
            report( HIL_T_SPI_RATE, spi_speeds[ index ], HIL_SKIP, spi_speeds[ index ], HIL_WHY_NO_SPEED );
            continue;
        }
        spi_master_set_speed( &spi, spi_speeds[ index ] );
        spi_master_write( &spi, payload, 1 );
        started = TIME_NOW();
        spi_master_write( &spi, payload, 64 );
        elapsed = ELAPSED( started, TIME_NOW() );
        elapsed = ( uint32_t )( ( float )clock_hz * 512 / elapsed );
        report( HIL_T_SPI_RATE, spi_speeds[ index ],
                ( ( elapsed <= ( spi_speeds[ index ] + spi_speeds[ index ] / 50 ) ) &&
                  ( ( spi_speeds[ index ] > 1000000UL ) || ( elapsed > ( spi_speeds[ index ] / 2 ) ) ) ) ? HIL_PASS : HIL_FAIL,
                spi_speeds[ index ], elapsed );
    }

    /* Data which is sent while reading. */
    #ifdef HIL_PORT_SPI_LOOPBACK
    index = 1;
    #else
    index = wired;
    #endif
    if ( index )
    {
        begin( HIL_T_SPI_DUMMY, 0x5A );
        spi_master_set_default_write_data( &spi, 0x5A );
        if ( !wired )
        {
            hil_port_loopback( 1 );
        }
        received[ 0 ] = 0;
        received[ 1 ] = 0;
        spi_master_read( &spi, received, 2 );
        check_equal( HIL_T_SPI_DUMMY, 0x5A, 0x5A5A, ( ( int32_t )received[ 0 ] << 8 ) | received[ 1 ] );
        if ( !wired )
        {
            hil_port_loopback( 0 );
        }
    }

    /* Two clicks on the same bus with different modes. */
    begin( HIL_T_SPI_SWITCH, 0 );
    spi_master_open( &second_spi, &config );
    spi_master_set_speed( &second_spi, 1000000 );
    spi_master_set_mode( &second_spi, SPI_MASTER_MODE_3 );
    for ( mode = 0; mode < 2; mode++ )
    {
        /* Driver keeps one mode for the bus, so a click has to select its own before a transfer.
           The second pass only shows if the driver would do that by itself. */
        correct = 0;
        for ( index = 0; index < 3; index++ )
        {
            if ( !mode )
            {
                spi_master_set_mode( &spi, SPI_MASTER_MODE_0 );
            }
            spi_master_write( &spi, payload, 1 );
            if ( !HIL_RAW( pin_clock ) )
            {
                correct++;
            }
            if ( !mode )
            {
                spi_master_set_mode( &second_spi, SPI_MASTER_MODE_3 );
            }
            spi_master_write( &second_spi, payload, 1 );
            if ( HIL_RAW( pin_clock ) )
            {
                correct++;
            }
        }
        if ( mode )
        {
            report( HIL_T_SPI_SWITCH_AUTO, 3, HIL_INFO, 6, correct );
        }
        else
        {
            check_equal( HIL_T_SPI_SWITCH, 3, 6, correct );
        }
    }
    spi_master_close( &second_spi );
    spi_master_close( &spi );
}

#endif

/* ---------------------------------------------------------------------- I2C */
#if ( HIL_BUILD_GROUPS & 0x20 )
static err_t i2c_probe( i2c_master_t *i2c, uint8_t address )
{
    uint8_t value = 0;

    i2c_master_set_slave_address( i2c, address );
    return i2c_master_write( i2c, &value, 1 );
}

static uint32_t i2c_scl_hz;

/* Decodes the address byte from the log: address, direction and acknowledge bit. */
static int32_t i2c_decode( void )
{
    uint16_t index;
    uint16_t first_clock = 0;
    uint16_t last_clock = 0;
    uint16_t value = 0;
    uint8_t clocks = 0;
    uint8_t started = 0;
    uint8_t now;
    uint8_t before;

    i2c_scl_hz = 0;
    for ( index = 1; index < log_count; index++ )
    {
        before = sample_buffer[ index - 1 ];
        now = sample_buffer[ index ];
        if ( !started )
        {
            if ( ( before & LOG_DATA ) && !( now & LOG_DATA ) && ( before & LOG_CLOCK ) )
            {
                started = 1;
            }
        }
        else if ( ( now & LOG_CLOCK ) && !( before & LOG_CLOCK ) )
        {
            if ( clocks < 9 )
            {
                value = ( value << 1 ) | ( ( now & LOG_DATA ) ? 1 : 0 );
                if ( !clocks )
                {
                    first_clock = index;
                }
                last_clock = index;
            }
            clocks++;
        }
    }
    if ( clocks < 9 )
    {
        return -1 - clocks;
    }
    i2c_scl_hz = ( uint32_t )( ( float )clock_hz * 8 / ( ( float )( last_clock - first_clock ) * log_period ) );

    return value;
}

#ifdef HIL_PORT_CAN_HOLD
/* One clock by software, returns the data line while the clock is high. */
static uint8_t i2c_soft_clock( hil_pin_t *scl, hil_pin_t *sda, uint8_t level )
{
    uint8_t value;

    if ( level )
    {
        hil_port_release( *sda );
    }
    else
    {
        hil_port_hold_low( *sda );
    }
    wait_100us();
    hil_port_release( *scl );
    wait_100us();
    value = HIL_RAW( *sda ) ? 1 : 0;
    hil_port_hold_low( *scl );
    wait_100us();

    return value;
}

/* Leaves a read unfinished while the device sends a zero, so the device holds the data line low.
   Returns 1 when the line is held. */
static uint8_t i2c_device_holds( hil_pin_t *scl, hil_pin_t *sda, uint8_t address )
{
    uint8_t value = ( uint8_t )( ( address << 1 ) | 1 );
    uint8_t index;

    hil_port_hold_low( *sda );
    wait_100us();
    hil_port_hold_low( *scl );
    wait_100us();
    for ( index = 0; index < 8; index++ )
    {
        i2c_soft_clock( scl, sda, ( value & 0x80 ) ? 1 : 0 );
        value <<= 1;
    }
    if ( !i2c_soft_clock( scl, sda, 1 ) )
    {
        for ( index = 0; index < 144; index++ )
        {
            hil_port_release( *sda );
            wait_100us();
            if ( ( ( index % 9 ) != 8 ) && !HIL_RAW( *sda ) )
            {
                hil_port_release( *scl );
                wait_100us();
                return HIL_RAW( *sda ) ? 0 : 1;
            }
            i2c_soft_clock( scl, sda, ( ( index % 9 ) == 8 ) ? 0 : 1 );
        }
    }
    hil_port_release( *scl );

    return 0;
}

/* The usual recovery: clocks until the device releases the data line, then a stop condition.
   Clicks with the same address answer together. When they are not in step, one of them holds the line while
   the other one waits for the ninth clock, so it is repeated until all of them are free. */
static uint8_t i2c_soft_recover( hil_pin_t *scl, hil_pin_t *sda )
{
    uint8_t index;
    uint8_t tries;

    for ( tries = 0; tries < 250; tries++ )
    {
        hil_port_release( *sda );
        hil_port_hold_low( *scl );
        for ( index = 0; index < 9; index++ )
        {
            i2c_soft_clock( scl, sda, 1 );
        }
        hil_port_hold_low( *sda );
        wait_100us();
        hil_port_release( *scl );
        wait_100us();
        hil_port_release( *sda );
        wait_100us();
        if ( HIL_RAW( *scl ) && HIL_RAW( *sda ) )
        {
            return 1;
        }
    }

    return 0;
}
#endif

static void test_i2c( void )
{
    static i2c_master_t i2c;
    i2c_master_config_t config;
    digital_out_t output;
    digital_in_t input;
    hil_pin_t pin_scl;
    hil_pin_t pin_sda;
    uint32_t started;
    uint32_t elapsed;
    uint32_t speed;
    uint8_t address;
    uint8_t devices = 0;
    uint8_t device = 0;
    uint8_t index;
    uint8_t first;
    uint8_t second;
    err_t status;

    begin( HIL_T_I2C_OPEN, 0 );
    memset( &i2c, 0, sizeof( i2c ) );
    i2c_master_configure_default( &config );
    config.scl = current->scl;
    config.sda = current->sda;
    observe( &pin_scl, current->scl );
    observe( &pin_sda, current->sda );
    if ( I2C_MASTER_ERROR == i2c_master_open( &i2c, &config ) )
    {
        report( HIL_T_I2C_OPEN, 0, HIL_FAIL, 0, -1 );
        return;
    }
    report( HIL_T_I2C_OPEN, 0, HIL_PASS, 0, 0 );
    i2c_master_set_speed( &i2c, I2C_MASTER_SPEED_STANDARD );

    begin( HIL_T_I2C_IDLE, 0 );
    Delay_1ms();
    index = ( HIL_RAW( pin_scl ) ? 2 : 0 ) | ( HIL_RAW( pin_sda ) ? 1 : 0 );
    #ifdef HIL_PORT_CAN_HOLD
    if ( index != 3 )
    {
        /* An interrupted run leaves a device in the middle of a read. */
        i2c_master_close( &i2c );
        digital_in_init( &input, current->scl );
        digital_in_init( &input, current->sda );
        i2c_soft_recover( &pin_scl, &pin_sda );
        i2c_master_open( &i2c, &config );
        Delay_1ms();
        index = ( HIL_RAW( pin_scl ) ? 2 : 0 ) | ( HIL_RAW( pin_sda ) ? 1 : 0 );
    }
    #endif
    if ( index == 3 )
    {
        report( HIL_T_I2C_IDLE, 0, HIL_PASS, 3, index );
    }
    else
    {
        report( HIL_T_I2C_IDLE, index, HIL_SKIP, 3, HIL_WHY_NO_PULL_UP );
        /* It is also a bus which is held low: the driver must give up. */
        begin( HIL_T_I2C_STUCK, 0 );
        status = i2c_probe( &i2c, 0x7B );
        report( HIL_T_I2C_STUCK, 0, ( I2C_MASTER_SUCCESS != status ) ? HIL_PASS : HIL_FAIL, -1, status );
        i2c_master_close( &i2c );
        return;
    }

    /* Reserved address 0x7B is never used by a device. */
    for ( index = 0; index < 2; index++ )
    {
        speed = index ? 400000 : 100000;
        i2c_master_set_speed( &i2c, index ? I2C_MASTER_SPEED_FULL : I2C_MASTER_SPEED_STANDARD );

        begin( HIL_T_I2C_NACK, speed );
        status = i2c_probe( &i2c, 0x7B );
        report( HIL_T_I2C_NACK, speed, ( I2C_MASTER_SUCCESS != status ) ? HIL_PASS : HIL_FAIL, -1, status );
        wait_100us();
        check_equal( HIL_T_I2C_RELEASE, speed, 3, ( HIL_RAW( pin_scl ) ? 2 : 0 ) | ( HIL_RAW( pin_sda ) ? 1 : 0 ) );

        begin( HIL_T_I2C_WAVE, speed );
        if ( ( speed <= 100000 ) && ( ( clock_hz / speed ) >= 400 ) )
        {
            log_fast = 1;
            log_start( current->scl, current->sda, 250000 );
            i2c_probe( &i2c, 0x7B );
            /* A driver may return before the ninth clock and the stop condition are over. */
            wait_100us();
            log_stop();
            /* Address, write bit and no acknowledge. */
            check_equal( HIL_T_I2C_WAVE, speed, ( 0x7B << 2 ) | 1, i2c_decode() );
            /* Slow edges prolong the period, but it can not be shorter. */
            report( HIL_T_I2C_RATE, speed, ( ( i2c_scl_hz > ( speed * 7 ) / 10 ) && ( i2c_scl_hz <= speed + speed / 10 ) ) ? HIL_PASS : HIL_FAIL, speed, i2c_scl_hz );
        }
        else
        {
            /* Not less than 10 clocks for the whole transfer. */
            started = TIME_NOW();
            i2c_probe( &i2c, 0x7B );
            elapsed = ELAPSED( started, TIME_NOW() );
            elapsed = ( uint32_t )( ( float )clock_hz * 10 / elapsed );
            report( HIL_T_I2C_RATE, speed, ( ( elapsed > 110000UL ) && ( elapsed <= speed + speed / 10 ) ) ? HIL_PASS : HIL_FAIL, speed, elapsed );
        }
    }

    /* Everything that answers, and data transfer with it. */
    begin( HIL_T_I2C_SCAN, 0 );
    i2c_master_set_speed( &i2c, I2C_MASTER_SPEED_STANDARD );
    for ( address = 0x08; address < 0x78; address++ )
    {
        hil_report.running_param = address;
        i2c_master_set_slave_address( &i2c, address );
        if ( I2C_MASTER_SUCCESS != i2c_master_read( &i2c, &first, 1 ) )
        {
            continue;
        }
        devices++;
        if ( !device )
        {
            device = address;
        }
        report( HIL_T_I2C_DEVICE, address, HIL_INFO, 0, first );
        for ( index = 0; index < 2; index++ )
        {
            i2c_master_set_speed( &i2c, index ? I2C_MASTER_SPEED_FULL : I2C_MASTER_SPEED_STANDARD );
            i2c_master_set_slave_address( &i2c, address );
            payload[ 0 ] = 0;
            status = i2c_master_write_then_read( &i2c, payload, 1, received, 4 );
            status |= i2c_master_write_then_read( &i2c, payload, 1, &second, 1 );
            report( HIL_T_I2C_READ, ( ( uint32_t )address << 24 ) | ( index ? 400000UL : 100000UL ),
                    ( ( I2C_MASTER_SUCCESS == status ) && ( second == received[ 0 ] ) ) ? HIL_PASS : HIL_FAIL, received[ 0 ], second );
        }
        i2c_master_set_speed( &i2c, I2C_MASTER_SPEED_STANDARD );
    }
    if ( !devices )
    {
        report( HIL_T_I2C_READ, 0, HIL_SKIP, 0, HIL_WHY_NO_DEVICE );
    }
    report( HIL_T_I2C_SCAN, 0, ( devices < 100 ) ? HIL_PASS : HIL_FAIL, 0, devices );

    /* Bus which is held low must end with an error, and work after it is released. */
    #ifdef HIL_PORT_CAN_PULL
    begin( HIL_T_I2C_STUCK, 0 );
    if ( pull_moves( &pin_sda ) )
    {
        hil_port_pull( pin_sda, 0 );
        wait_100us();
        status = i2c_probe( &i2c, 0x7B );
        hil_port_pull( pin_sda, 1 );
        report( HIL_T_I2C_STUCK, 0, ( I2C_MASTER_SUCCESS != status ) ? HIL_PASS : HIL_FAIL, -1, status );
        i2c_master_close( &i2c );
        i2c_master_open( &i2c, &config );
        log_fast = 1;
        log_start( current->scl, current->sda, 250000 );
        i2c_probe( &i2c, 0x7B );
        wait_100us();
        log_stop();
        check_equal( HIL_T_I2C_STUCK, 1, ( 0x7B << 2 ) | 1, ( ( clock_hz / 100000 ) >= 400 ) ? i2c_decode() : ( ( 0x7B << 2 ) | 1 ) );
    }
    #ifdef HIL_PORT_CAN_HOLD
    else if ( device )
    {
        /* Pull up resistors are too strong for the MCU pull, so the device holds the line. */
        i2c_master_set_slave_address( &i2c, device );
        payload[ 0 ] = 0;
        i2c_master_write_then_read( &i2c, payload, 1, &first, 1 );
        i2c_master_write( &i2c, payload, 1 );
        i2c_master_close( &i2c );
        digital_in_init( &input, current->scl );
        digital_in_init( &input, current->sda );
        index = i2c_device_holds( &pin_scl, &pin_sda, device );
        i2c_master_open( &i2c, &config );
        i2c_master_set_speed( &i2c, I2C_MASTER_SPEED_STANDARD );
        i2c_master_set_slave_address( &i2c, device );
        if ( index && !HIL_RAW( pin_sda ) )
        {
            status = i2c_master_write_then_read( &i2c, payload, 1, &second, 1 );
            /* Success is only possible when the driver has released the bus and read the right data. */
            report( HIL_T_I2C_STUCK, 0, ( ( I2C_MASTER_SUCCESS != status ) || ( second == first ) ) ? HIL_PASS : HIL_FAIL, -1, status );
            i2c_master_close( &i2c );
            digital_in_init( &input, current->scl );
            digital_in_init( &input, current->sda );
            wait_100us();
            /* Not every driver releases the bus by itself, then it is done here. */
            index = ( HIL_RAW( pin_scl ) && HIL_RAW( pin_sda ) ) ? 1 : 0;
            report( HIL_T_I2C_STUCK, 3, index ? HIL_PASS : HIL_INFO, 1, index );
            if ( !index )
            {
                check_equal( HIL_T_I2C_STUCK, 1, 1, i2c_soft_recover( &pin_scl, &pin_sda ) );
            }
            i2c_master_open( &i2c, &config );
            i2c_master_set_speed( &i2c, I2C_MASTER_SPEED_STANDARD );
            i2c_master_set_slave_address( &i2c, device );
            second = ( uint8_t )( first + 1 );
            status = i2c_master_write_then_read( &i2c, payload, 1, &second, 1 );
            report( HIL_T_I2C_STUCK, 2, ( ( I2C_MASTER_SUCCESS == status ) && ( second == first ) ) ? HIL_PASS : HIL_FAIL, first, second );
        }
        else
        {
            i2c_master_close( &i2c );
            digital_in_init( &input, current->scl );
            digital_in_init( &input, current->sda );
            i2c_soft_recover( &pin_scl, &pin_sda );
            report( HIL_T_I2C_STUCK, 0, HIL_SKIP, -1, HIL_WHY_LINE_DRIVEN );
        }
    }
    #endif
    else
    {
        report( HIL_T_I2C_STUCK, 0, HIL_SKIP, -1, HIL_WHY_LINE_DRIVEN );
    }
    #endif
    i2c_master_close( &i2c );
}

#endif

/* ----------------------------------------------------------------- One Wire */
#if ( HIL_BUILD_GROUPS & 0x40 )
static void test_one_wire( void )
{
    static one_wire_t bus;
    hil_pin_t pin;
    pin_name_t name;
    uint8_t which;
    uint8_t value;
    uint8_t slots;
    uint16_t index;
    uint16_t low;
    uint16_t first_half;
    uint16_t scale;
    uint16_t test;
    int32_t expected;
    int32_t part;
    digital_in_t input;

    /* Clicks have the data line on AN or PWM. */
    for ( which = 0; which < 2; which++ )
    {
        name = which ? current->pwm : current->an;
        begin( HIL_T_OW_OPEN, which );
        memset( &bus, 0, sizeof( bus ) );
        one_wire_configure_default( &bus );
        bus.data_pin = name;
        if ( ONE_WIRE_SUCCESS != one_wire_open( &bus ) )
        {
            report( HIL_T_OW_OPEN, which, HIL_FAIL, 0, -1 );
            continue;
        }
        report( HIL_T_OW_OPEN, which, HIL_PASS, 0, 0 );
        observe( &pin, name );
        observe( &wire_to, name );

        #ifdef HIL_PORT_CAN_SEE_DRIVE
        for ( index = 0; index < 2; index++ )
        {
            /* First with a device on the line, then without it. */
            test = HIL_T_OW_PRESENCE;
            expected = 1;
            if ( index )
            {
                test = HIL_T_OW_NO_DEVICE;
                expected = 0;
            }
            begin( test, which );
            digital_in_init( &input, name );
            if ( !pull_moves( &pin ) )
            {
                report( test, which, HIL_SKIP, expected, HIL_WHY_LINE_DRIVEN );
                continue;
            }
            slave_low = 0;
            slave_answer = 0;
            slave_enabled = index + 1;
            log_start( name, name, 50000 );
            value = 0;
            if ( ONE_WIRE_SUCCESS == one_wire_reset( &bus ) )
            {
                value = 1;
            }
            log_stop();
            check_equal( test, which, expected, value );
        }
        #else
        report( HIL_T_OW_PRESENCE, which, HIL_SKIP, 1, HIL_WHY_NO_STIMULUS );
        #endif

        /* Sampling takes processor time, which makes all delays longer. */
        log_start( name, name, 20000 );
        Delay_10ms();
        log_stop();
        scale = log_count;   /* Samples in 10 ms of delay. */

        begin( HIL_T_OW_RESET_TIME, which );
        #ifdef HIL_PORT_CAN_SEE_DRIVE
        log_drive = 1;
        #endif
        log_start( name, name, 20000 );
        for ( index = 0; index < 8; index++ )
        {
            one_wire_reset( &bus );
        }
        log_stop();
        low = 0;
        for ( index = 0; index < log_count; index++ )
        {
            if ( !( sample_buffer[ index ] & LOG_DATA ) )
            {
                low++;
            }
        }
        check_near( HIL_T_OW_RESET_TIME, which, 480, ( ( uint32_t )low * 10000 / 8 ) / scale, 40 );

        /* Low part of a bit slot in percents: 6 of 70 us for one and 60 of 70 us for zero.
           With 0x0F, only the second half of a byte is low if the lowest bit is sent first. */
        for ( slots = 0; slots < 3; slots++ )
        {
            value = ( slots == 0 ) ? 0x00 : ( ( slots == 1 ) ? 0xFF : 0x0F );
            begin( HIL_T_OW_WRITE, value );
            for ( index = 0; index < 32; index++ )
            {
                payload[ index ] = value;
            }
            #ifdef HIL_PORT_CAN_SEE_DRIVE
            log_drive = 1;
            #endif
            log_start( name, name, 20000 );
            one_wire_write_byte( &bus, payload, 32 );
            log_stop();
            low = 0;
            first_half = 0;
            for ( index = 0; index < log_count; index++ )
            {
                if ( !( sample_buffer[ index ] & LOG_DATA ) )
                {
                    low++;
                    if ( ( ( ( uint32_t )index * 64 ) / log_count ) & 1 )
                    {
                        continue;
                    }
                    first_half++;
                }
            }
            if ( slots < 2 )
            {
                part = ( ( uint32_t )low * 100 ) / log_count;
                expected = 86;
                if ( slots )
                {
                    expected = 9;
                }
                check_near( HIL_T_OW_WRITE, value, expected, part, 5 );
            }
            else
            {
                report( HIL_T_OW_WRITE, value, ( first_half * 3 < low ) ? HIL_PASS : HIL_FAIL, 0, ( ( uint32_t )first_half * 100 ) / ( low + 1 ) );
            }
        }
        digital_in_init( &input, name );
    }
}

#endif

/* --------------------------------------------------------------------- main */
int main( void )
{
    uint8_t index;
    uint32_t started;
    uint32_t groups;

    #ifdef PREINIT_SUPPORTED
    preinit();
    #endif

    hil_report.state = 0;
    hil_report.command = 0;
    hil_report.heartbeat = 0;
    hil_report.count = 0;
    hil_report.taken = 0;
    hil_report.capacity = HIL_MAX_RESULTS;
    hil_report.running = 0;
    hil_report.clock_khz = Get_Fosc_kHz();
    hil_report.sockets = SOCKET_COUNT;
    hil_report.capabilities = 0;
    #ifdef HIL_PORT_CAN_PULL
    hil_report.capabilities |= HIL_CAN_PULL;
    #endif
    #if defined( HIL_PORT_UART_LOOPBACK ) || defined( HIL_PORT_SPI_LOOPBACK )
    hil_report.capabilities |= HIL_CAN_LOOPBACK;
    #endif
    clock_hz = hil_report.clock_khz * 1000;
    current = 0;
    hil_report.magic_0 = HIL_MAGIC_0;
    hil_report.magic_1 = HIL_MAGIC_1;
    hil_report.state = HIL_STATE_WAIT;

    /* The host compares this with its own clock. */
    while ( !( hil_report.command & HIL_COMMAND_GO ) )
    {
        Delay_10ms();
        hil_report.heartbeat++;
    }
    groups = hil_report.command;
    hil_report.state = HIL_STATE_RUN;

    wait_init();
    started = TIME_NOW();
    Delay_10ms();
    check_near( HIL_T_DELAY, 10, clock_hz / 100, ELAPSED( started, TIME_NOW() ), clock_hz / 5000 );

    /* After a hang, the host continues with the next socket. */
    for ( index = ( uint8_t )( groups >> 8 ); index < SOCKET_COUNT; index++ )
    {
        current = &sockets[ index ];
        #if ( HIL_BUILD_GROUPS & 0x01 )
        if ( groups & HIL_GROUP_GPIO ) { test_gpio(); }
        #endif
        #if ( HIL_BUILD_GROUPS & 0x02 )
        if ( groups & HIL_GROUP_ADC ) { test_adc(); }
        #endif
        #if ( HIL_BUILD_GROUPS & 0x04 )
        if ( groups & HIL_GROUP_PWM ) { test_pwm(); }
        #endif
        #if ( HIL_BUILD_GROUPS & 0x08 )
        if ( groups & HIL_GROUP_UART ) { test_uart(); }
        #endif
        #if ( HIL_BUILD_GROUPS & 0x10 )
        if ( groups & HIL_GROUP_SPI ) { test_spi(); }
        #endif
        #if ( HIL_BUILD_GROUPS & 0x20 )
        if ( groups & HIL_GROUP_I2C ) { test_i2c(); }
        #endif
        #if ( HIL_BUILD_GROUPS & 0x40 )
        if ( groups & HIL_GROUP_OW ) { test_one_wire(); }
        #endif
    }

    hil_report.running = 0;
    hil_report.state = HIL_STATE_DONE;
    while ( 1 )
    {
        Delay_10ms();
        hil_report.heartbeat++;
    }

    return 0;
}
