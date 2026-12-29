/*
 * Host unit test of middleware/net/drivers/renesas with fake registers and a
 * hardware model (NET_RENESAS_POLL_HOOK): an MDIO PHY that decodes the
 * software MDIO frames written to PIR clock edge by clock edge and answers on
 * MDI; the test plays the EDMAC, following the descriptor rings as the
 * hardware does (DLE closes the ring). Built once per MCU group
 * (NET_RENESAS_RA6M3 / RA6M5 / RA8); renesas_regmap checks the registers
 * against Renesas FSP's device headers.
 */

#include <stdio.h>
#include <string.h>
#include <stdint.h>

static uint32_t fake_ether[ 0x200 / 4 ];        /* EDMAC, then ETHERC at +0x100 */
static uint32_t fake_mstpcrb;
static uint32_t fake_pfs[ 0x400 / 4 ];
static uint32_t fake_pmisc[ 0x20 / 4 ];
static uint32_t fake_scb[ 0x1000 / 4 ];
static uint32_t fake_system[ 0xD00 / 4 ];
static uint32_t fake_pscu[ 0x30 / 4 ];
#define NET_RENESAS_PSCU_BASE       ( ( uintptr_t )fake_pscu )
#define NET_RENESAS_SYSTEM_BASE     ( ( uintptr_t )fake_system )
#define NET_RENESAS_EDMAC_BASE      ( ( uintptr_t )fake_ether )
#define NET_RENESAS_ETHERC_BASE     ( ( uintptr_t )fake_ether + 0x100U )
#define NET_RENESAS_MSTPCRB_ADDR    ( ( uintptr_t )&fake_mstpcrb )
#define NET_RENESAS_PFS_BASE        ( ( uintptr_t )fake_pfs )
#define NET_RENESAS_PMISC_BASE      ( ( uintptr_t )fake_pmisc )
#define NET_RENESAS_SCB_BASE        ( ( uintptr_t )fake_scb )
static void hardware_model( void );
#define NET_RENESAS_POLL_HOOK()     hardware_model()

#include "../../middleware/net/drivers/renesas/net_driver_renesas.c"

static int failures;
#define CHECK( name, cond ) do { if ( cond ) printf( "OK %s\n", name ); \
        else { failures++; printf( "FAIL %s (line %d)\n", name, __LINE__ ); } } while ( 0 )

/* ------------------------------------------------------- Core library --- */

static uint32_t delays, edmr_at_first_delay;
static uint32_t battery_unprotected_writes;
static uint8_t previous_vbtictlr;
static bool delayed;
void Delay_ms( uint32_t ms )
{
    ( void )ms;
    if ( !delayed )
    {
        delayed = true;
        edmr_at_first_delay = EDMAC_EDMR;
    }
    delays++;
}

static pin_name_t reset_pin = HAL_PIN_NC;
static uint32_t reset_pulses;
static bool reset_low;
err_t digital_out_init( digital_out_t *out, pin_name_t name ) { out->pin = name; reset_pin = name; return DIGITAL_OUT_SUCCESS; }
err_t digital_out_low( digital_out_t *out ) { ( void )out; reset_low = true; return DIGITAL_OUT_SUCCESS; }
err_t digital_out_high( digital_out_t *out ) { ( void )out; if ( reset_low ) { reset_pulses++; } reset_low = false; return DIGITAL_OUT_SUCCESS; }

/* ------------------------------------------------------------ MDIO PHY --- */

static uint8_t phy_addr = 0;            /* KSZ8091RNB on the EK-RA6 boards; ICS1894 at 5 on RA8 */
static uint16_t phy_reg[ 32 ];
static enum { MDIO_IDLE, MDIO_HEADER, MDIO_READ, MDIO_WRITE } mdio_state;
static uint32_t mdio_ones, mdio_shift, mdio_bits, mdio_count;
static uint8_t mdio_addr, mdio_regnum;
static uint16_t mdio_data;
static bool mdi = true;                 /* pulled up when nobody drives */
static uint32_t prev_pir, mdio_ops, mdio_errors;
static uint32_t level_writes, min_half_period = 0xFFFFFFFFu;
static bool counting_half;

static void mdio_reset_frame( void )
{
    mdio_state = MDIO_IDLE;
    mdio_ones = 0;
    mdi = true;
}

static void mdio_model( void )
{
    /* RTCIC0 overrides MDIO on P402 even with the correct PFS setting. */
    if ( NET_RENESAS_PINS_EK == eth.cfg.pins && ( SYSTEM_VBTICTLR & VBTICTLR_VCH0INEN ) )
    {
        ETHERC_PIR |= PIR_MDI;
        return;
    }
    uint32_t pir = ETHERC_PIR;
    bool edge = ( pir & PIR_MDC ) != ( prev_pir & PIR_MDC );
    bool rise = edge && ( pir & PIR_MDC );

    /* Shortest MDC half period in PIR writes (the first edge only starts counting). */
    level_writes++;
    if ( edge )
    {
        if ( counting_half && ( level_writes - 1 ) < min_half_period )
        {
            min_half_period = level_writes - 1;
        }
        counting_half = true;
        level_writes = 1;
    }
    prev_pir = pir;

    if ( rise )
    {
        bool drive = pir & PIR_MMD;
        uint32_t bit = ( pir & PIR_MDO ) ? 1u : 0u;
        switch ( mdio_state )
        {
            case MDIO_IDLE:
                if ( drive && bit )
                {
                    mdio_ones++;
                }
                else if ( drive && mdio_ones >= 32 )
                {
                    mdio_state = MDIO_HEADER;   /* the 0 of the start pattern 01 */
                    mdio_shift = 0;
                    mdio_bits = 0;
                }
                else
                {
                    mdio_ones = 0;
                }
                break;
            case MDIO_HEADER:
                if ( !drive )
                {
                    mdio_errors++;
                    mdio_reset_frame();
                    break;
                }
                mdio_shift = ( mdio_shift << 1 ) | bit;
                if ( ++mdio_bits == 13 )        /* 1, op (2), PHY address (5), register (5) */
                {
                    uint32_t op = ( mdio_shift >> 10 ) & 3u;
                    mdio_addr = ( uint8_t )( ( mdio_shift >> 5 ) & 0x1Fu );
                    mdio_regnum = ( uint8_t )( mdio_shift & 0x1Fu );
                    mdio_count = 0;
                    if ( !( mdio_shift & ( 1u << 12 ) ) || ( 2u != op && 1u != op ) )
                    {
                        mdio_errors++;
                        mdio_reset_frame();
                    }
                    else
                    {
                        mdio_state = ( 2u == op ) ? MDIO_READ : MDIO_WRITE;
                        mdio_data = phy_reg[ mdio_regnum ];
                    }
                }
                break;
            case MDIO_READ:
                /* The MAC releases the bus; the PHY drives the turnaround 0 after
                 * the first edge, then bit 15..0 after the edges 2..17. */
                if ( drive )
                {
                    mdio_errors++;
                }
                mdio_count++;
                if ( mdio_addr == phy_addr )
                {
                    if ( 1 == mdio_count )
                    {
                        mdi = false;
                    }
                    else if ( mdio_count <= 17 )
                    {
                        mdi = ( mdio_data >> ( 17 - mdio_count ) ) & 1u;
                    }
                }
                if ( 18 == mdio_count )
                {
                    mdio_ops++;
                    mdio_reset_frame();
                }
                break;
            case MDIO_WRITE:
                if ( !drive )
                {
                    mdio_errors++;
                }
                mdio_count++;
                if ( ( 1 == mdio_count && !bit ) || ( 2 == mdio_count && bit ) )
                {
                    mdio_errors++;              /* turnaround must be 1, 0 */
                }
                if ( mdio_count > 2 )
                {
                    mdio_data = ( uint16_t )( ( mdio_data << 1 ) | bit );
                }
                if ( 18 == mdio_count )
                {
                    if ( mdio_addr == phy_addr )
                    {
                        phy_reg[ mdio_regnum ] = mdio_data;
                        phy_reg[ 0 ] &= 0x7FFF;         /* reset finishes at once */
                    }
                    mdio_ops++;
                    mdio_reset_frame();
                }
                break;
        }
    }
    ETHERC_PIR = ( pir & ~PIR_MDI ) | ( mdi ? PIR_MDI : 0u );
}

static void hardware_model( void )
{
    if ( previous_vbtictlr != SYSTEM_VBTICTLR )
    {
        if ( !( SYSTEM_PRCR & PRCR_PRC1 ) )
        {
            battery_unprotected_writes++;
            SYSTEM_VBTICTLR = previous_vbtictlr;
        }
        previous_vbtictlr = SYSTEM_VBTICTLR;
    }
    mdio_model();
}

static void lan_phy( uint16_t id1, uint16_t id2 )
{
    memset( phy_reg, 0, sizeof( phy_reg ) );
    phy_reg[ 2 ] = id1;
    phy_reg[ 3 ] = id2;
    phy_reg[ 1 ] = 0x7809;
}

/* ---------------------------------------------------------------- EDMAC --- */

static uint8_t dma_rx_next;
static bool dma_receive( const uint8_t *frame, uint32_t len, uint32_t status )
{
    dcpt_t *d = &rx_dcpt[ dma_rx_next ];
    if ( !( d->d0 & D0_ACT ) || ( d->d1 >> 16 ) < len )
    {
        return false;
    }
    memcpy( rx_buf[ dma_rx_next ], frame, len );
    d->d1 = ( d->d1 & 0xFFFF0000u ) | len;
    d->d0 = ( d->d0 & D0_DLE ) | status;
    dma_rx_next = ( d->d0 & D0_DLE ) ? 0 : ( uint8_t )( dma_rx_next + 1 );
    return true;
}
#define WHOLE ( D0_FP1 | D0_FP0 )

static uint8_t dma_tx_next;
static uint8_t sent_frame[ BUF_SIZE ];
static uint32_t sent_len, sent_count, sent_bad_position;
static void dma_transmit( void )
{
    for ( ; ; )
    {
        dcpt_t *d = &tx_dcpt[ dma_tx_next ];
        if ( !( d->d0 & D0_ACT ) )
        {
            return;
        }
        if ( WHOLE != ( d->d0 & WHOLE ) )
        {
            sent_bad_position++;
        }
        sent_len = d->d1 >> 16;
        memcpy( sent_frame, tx_buf[ dma_tx_next ], sent_len );
        sent_count++;
        d->d0 &= ~D0_ACT;
        dma_tx_next = ( d->d0 & D0_DLE ) ? 0 : ( uint8_t )( dma_tx_next + 1 );
    }
}

/* ----------------------------------------------------------------- Test --- */

static void make_frame( uint8_t *f, uint32_t len, uint8_t tag )
{
    for ( uint32_t i = 0; i < len; i++ )
    {
        f[ i ] = ( uint8_t )( tag + i * 17 );
    }
}

static void clear_hardware( void )
{
    memset( fake_ether, 0, sizeof( fake_ether ) );
    memset( fake_pfs, 0, sizeof( fake_pfs ) );
    memset( fake_pmisc, 0, sizeof( fake_pmisc ) );
    memset( fake_scb, 0, sizeof( fake_scb ) );
    memset( fake_system, 0, sizeof( fake_system ) );
    memset( fake_pscu, 0, sizeof( fake_pscu ) );
    SYSTEM_PRCR = PRCR_KEY;
    SYSTEM_VBTICTLR = 7;                       /* battery-domain inputs enabled */
    previous_vbtictlr = SYSTEM_VBTICTLR;
    battery_unprotected_writes = 0;
    memset( rx_dcpt, 0xA5, sizeof( rx_dcpt ) );
    memset( tx_dcpt, 0xA5, sizeof( tx_dcpt ) );
    fake_mstpcrb = 0xFFFFFFFFu;                 /* every module stopped */
    PMISC_PFENET = PFENET_PHYMODE0;             /* MII, the reset value */
    PMISC_PWPR = PWPR_B0WI;
    fake_pfs[ 4 * 16 ] = 0x12345678u;                  /* P400, in use by something else */
    dma_rx_next = dma_tx_next = 0;
    phy_addr = 0;
    lan_phy( 0x0022, 0x1640 );                  /* KSZ8091RNB */
    mdio_reset_frame();
    prev_pir = 0;
    mdio_ops = mdio_errors = 0;
    counting_half = false;
    min_half_period = 0xFFFFFFFFu;
    delayed = false;
    delays = 0;
    reset_pin = HAL_PIN_NC;
    reset_pulses = 0;
}

static bool pins_set( const uint8_t *pins, size_t count )
{
    bool ok = true;
    for ( size_t i = 0; i < count; i++ )
    {
        ok = ok && ( PFS_PSEL_ETHER_RMII | PFS_PMR | PFS_DSCR_HIGH ) == fake_pfs[ ( ( pins[ i ] >> 4 ) * 16 ) + ( pins[ i ] & 0xF ) ];   /* 0x40 per port, 4 per pin */
    }
    return ok;
}

static uint32_t pfs_used( void )
{
    uint32_t n = 0;
    for ( size_t i = 0; i < sizeof( fake_pfs ) / 4; i++ )
    {
        n += ( 0 != fake_pfs[ i ] );
    }
    return n;
}

static uint32_t app_pins_calls;
static void app_pins( void )
{
    app_pins_calls++;
}

int main( void )
{
    static const uint8_t mac[ 6 ] = { 0x02, 0x11, 0x22, 0x33, 0x44, 0x55 };
    static const uint8_t ek[] = { 0x41, 0x42, 0x45, 0x46, 0x70, 0x71, 0x72, 0x73, 0x74, 0x75 };
    static const uint8_t aik[] = { 0x2E, 0x2B, 0x45, 0x44, 0x70, 0x71, 0x72, 0x73, 0x74, 0x75 };
    static uint8_t frame[ 2048 ], out[ 2048 ];
    net_driver_t drv;
    net_renesas_cfg_t cfg;

#if defined( NET_RENESAS_RA6M5 )
    PSCU_SSAMONA = 0x38000U;                    /* 224 KiB secure, 32 KiB non-secure */
    CHECK( "dma-rejects-secure-sram", !dma_is_nonsecure( 0x2000CE00UL ) &&
           !dma_is_nonsecure( 0x20037FFFUL ) && dma_is_nonsecure( 0x20038000UL ) );
    PSCU_SSAMONA = SSAMONA_SS2_MASK;           /* factory partition: all SRAM secure */
    CHECK( "dma-rejects-unpartitioned-sram", !dma_is_nonsecure( 0x20038000UL ) );
#endif

    clear_hardware();
    net_renesas_cfg_setup( &cfg );
    CHECK( "cfg-defaults", NET_RENESAS_PINS_EK == cfg.pins && NULL == cfg.pins_init && HAL_PIN_NC == cfg.phy_reset &&
           NET_PHY_ADDR_AUTO == cfg.phy_addr && 8 == cfg.mdio_wait );
    net_driver_renesas( &drv, &cfg );
    CHECK( "init", 0 == drv.init( drv.ctx, mac ) );
    CHECK( "init-phy-over-software-mdio", 0 == net_driver_renesas_phy()->addr &&
           0x00221640u == net_driver_renesas_phy()->id && mdio_ops > 0 && 0 == mdio_errors );
    CHECK( "phy-reset-and-autoneg", 0x1000 == ( phy_reg[ 0 ] & 0x1000 ) && 0x01E1 == phy_reg[ 4 ] );
    CHECK( "mdc-half-period", 2u * cfg.mdio_wait == min_half_period );
    CHECK( "module-started", ( 0xFFFFFFFFu & ~MSTPB_ETHER0 ) == fake_mstpcrb );
    CHECK( "clock-settles-before-software-reset", 0 == edmr_at_first_delay && delays >= 2 );
    CHECK( "mdio-battery-input-disabled-protection-restored", 6 == SYSTEM_VBTICTLR &&
           PRCR_KEY == SYSTEM_PRCR && 0 == battery_unprotected_writes );
    CHECK( "pins-ek-rmii-high-drive", pins_set( ek, sizeof( ek ) ) && ( sizeof( ek ) + 1 ) == pfs_used() &&
           0x12345678u == fake_pfs[ 4 * 16 ] );
    CHECK( "rmii-mode-pfs-locked", 0 == ( PMISC_PFENET & PFENET_PHYMODE0 ) && PWPR_B0WI == PMISC_PWPR );
    CHECK( "mac-address", 0x02112233u == ETHERC_MAHR && 0x4455u == ETHERC_MALR );
    CHECK( "mac-started", ( ECMR_DM | ECMR_RTM | ECMR_TE | ECMR_RE ) == ETHERC_ECMR && RFLR_MAX == ETHERC_RFLR &&
           IPGR_96_BIT == ETHERC_IPGR && 0 == ETHERC_ECSIPR );
    CHECK( "edmac-started", ( EDMR_DE | EDMR_DL_32 ) == EDMAC_EDMR && EDRRR_RR == EDMAC_EDRRR &&
           TRSCER_RMAFCE == EDMAC_TRSCER && FDR_FIFO_2K == EDMAC_FDR && RMCR_RNR == EDMAC_RMCR && 0 == EDMAC_TFTR &&
           0 == EDMAC_EESIPR && ADDR( &rx_dcpt[ 0 ] ) == EDMAC_RDLAR && ADDR( &tx_dcpt[ 0 ] ) == EDMAC_TDLAR );
    bool rings = 32 == sizeof( dcpt_t ) && 0 == ( ( uintptr_t )rx_dcpt & 31 ) && 0 == ( ( uintptr_t )tx_buf & 31 );
    for ( int i = 0; i < NET_RENESAS_RX_BUFFERS; i++ )
    {
        rings = rings && ( D0_ACT | ( i == NET_RENESAS_RX_BUFFERS - 1 ? D0_DLE : 0 ) ) == rx_dcpt[ i ].d0 &&
                ( BUF_SIZE << 16 ) == rx_dcpt[ i ].d1 && ADDR( rx_buf[ i ] ) == rx_dcpt[ i ].d2;
    }
    for ( int i = 0; i < NET_RENESAS_TX_BUFFERS; i++ )
    {
        rings = rings && ( i == NET_RENESAS_TX_BUFFERS - 1 ? D0_DLE : 0 ) == tx_dcpt[ i ].d0 &&
                ADDR( tx_buf[ i ] ) == tx_dcpt[ i ].d2;
    }
    CHECK( "descriptor-rings", rings );

    /* receive */
    CHECK( "rx-nothing", 0 == drv.receive( drv.ctx, out, sizeof( out ) ) );
    bool order = true;
    for ( int r = 0; r < 3 * NET_RENESAS_RX_BUFFERS; r++ )
    {
        uint32_t len = 60 + ( uint32_t )r * 61;
        make_frame( frame, len, ( uint8_t )r );
        order = order && dma_receive( frame, len, WHOLE );
        int32_t n = drv.receive( drv.ctx, out, sizeof( out ) );
        order = order && ( int32_t )len == n && 0 == memcmp( out, frame, len );
    }
    CHECK( "rx-frames-ring-wraps", order && 0 == dma_rx_next % NET_RENESAS_RX_BUFFERS );
    make_frame( frame, 80, 5 );
    dma_receive( frame, 80, WHOLE | RD0_RFE );          /* receive error */
    dma_receive( frame, 8, WHOLE );                     /* runt */
    dma_receive( frame, 90, D0_FP1 );                   /* first part of a frame only */
    make_frame( frame, 70, 6 );
    dma_receive( frame, 70, WHOLE );
    EDMAC_EDRRR = 0;                                    /* reception stopped: ring was full */
    EDMAC_EESR = 0;
    int32_t n = drv.receive( drv.ctx, out, 1000 );
    CHECK( "rx-drops-errors-runts-parts-restarts", 70 == n && 0 == memcmp( out, frame, 70 ) &&
           EDRRR_RR == EDMAC_EDRRR && ( EESR_RDE | EESR_RFOF ) == EDMAC_EESR );
    make_frame( frame, 300, 7 );
    dma_receive( frame, 300, WHOLE );
    n = drv.receive( drv.ctx, out, 100 );
    CHECK( "rx-truncates-to-buffer", 100 == n && 0 == memcmp( out, frame, 100 ) );
    bool returned = true;
    for ( int i = 0; i < NET_RENESAS_RX_BUFFERS; i++ )
    {
        returned = returned && ( rx_dcpt[ i ].d0 & D0_ACT ) && ( BUF_SIZE << 16 ) == ( rx_dcpt[ i ].d1 & 0xFFFF0000u );
    }
    CHECK( "rx-descriptors-given-back", returned && ( rx_dcpt[ NET_RENESAS_RX_BUFFERS - 1 ].d0 & D0_DLE ) );

    /* transmit */
    EDMAC_EDTRR = 0;
    make_frame( frame, 342, 7 );
    CHECK( "tx-send", 0 == drv.send( drv.ctx, frame, 342 ) && ( D0_ACT | D0_FP1 | D0_FP0 ) == tx_dcpt[ 0 ].d0 &&
           ( 342u << 16 ) == tx_dcpt[ 0 ].d1 && EDTRR_TR == EDMAC_EDTRR );
    dma_transmit();
    CHECK( "tx-frame-on-wire", 1 == sent_count && 342 == sent_len && 0 == memcmp( sent_frame, frame, 342 ) );
    memset( tx_buf, 0xEE, sizeof( tx_buf ) );
    make_frame( frame, 42, 8 );
    drv.send( drv.ctx, frame, 42 );
    dma_transmit();
    static const uint8_t zeros[ 18 ];
    CHECK( "tx-short-frame-padded", 60 == sent_len && 0 == memcmp( sent_frame, frame, 42 ) &&
           0 == memcmp( sent_frame + 42, zeros, 18 ) );
    for ( int i = 0; i < 2 * NET_RENESAS_TX_BUFFERS; i++ )
    {
        make_frame( frame, 100 + i, ( uint8_t )i );
        drv.send( drv.ctx, frame, ( uint16_t )( 100 + i ) );
        dma_transmit();
    }
    CHECK( "tx-ring-wraps", 2 + 2 * NET_RENESAS_TX_BUFFERS == ( int )sent_count && 0 == sent_bad_position &&
           ( tx_dcpt[ NET_RENESAS_TX_BUFFERS - 1 ].d0 & D0_DLE ) && 0 == memcmp( sent_frame, frame, sent_len ) );
    for ( int i = 0; i < NET_RENESAS_TX_BUFFERS; i++ )
    {
        drv.send( drv.ctx, frame, 60 );
    }
    CHECK( "tx-full-ring-times-out", -1 == drv.send( drv.ctx, frame, 60 ) && -1 == drv.send( drv.ctx, frame, 0 ) &&
           -1 == drv.send( drv.ctx, frame, BUF_SIZE + 1 ) );
    dma_transmit();

#if defined( NET_RENESAS_RA8 )
    /* Cortex-M85 data cache on: descriptor and buffer maintained by address. */
    SCB_CCR = SCB_CCR_DC;
    SCB_DCCMVAC = 0;
    drv.send( drv.ctx, frame, 64 );
    uint32_t cleaned = SCB_DCCMVAC;
    dma_transmit();
    dma_receive( frame, 64, WHOLE );
    SCB_DCIMVAC = 0;
    drv.receive( drv.ctx, out, sizeof( out ) );
    CHECK( "ra8-dcache-maintenance", 0 != cleaned && 0 == ( cleaned & 31 ) && 0 != SCB_DCIMVAC );
    SCB_CCR = 0;
#endif

    /* link */
    CHECK( "link-down", !drv.link_up( drv.ctx ) );
    phy_reg[ 1 ] = 0x782D;
    phy_reg[ 5 ] = 0x41E1;
    CHECK( "link-100-full", drv.link_up( drv.ctx ) &&
           ( ECMR_DM | ECMR_RTM | ECMR_TE | ECMR_RE ) == ETHERC_ECMR );
    phy_reg[ 1 ] = 0x7809;
    drv.link_up( drv.ctx );
    phy_reg[ 1 ] = 0x782D;
    phy_reg[ 5 ] = 0x0021;
    CHECK( "link-10-half", drv.link_up( drv.ctx ) && ( ECMR_TE | ECMR_RE ) == ETHERC_ECMR );
    phy_reg[ 5 ] = 0x0081;
    phy_reg[ 1 ] = 0x7809;
    drv.link_up( drv.ctx );
    phy_reg[ 1 ] = 0x782D;
    CHECK( "link-100-half", drv.link_up( drv.ctx ) && ( ECMR_RTM | ECMR_TE | ECMR_RE ) == ETHERC_ECMR );

    /* options and failures */
    clear_hardware();
    phy_addr = 5;                                   /* ICS1894 on the RA8 kits */
    lan_phy( 0x0015, 0xF450 );
    net_renesas_cfg_setup( &cfg );
    cfg.pins = NET_RENESAS_PINS_AIK_RA8D1;
    cfg.phy_reset = 0x47;
    net_driver_renesas( &drv, &cfg );
    CHECK( "aik-ra8d1-pins-phy-reset-at-5", 0 == drv.init( drv.ctx, mac ) && pins_set( aik, sizeof( aik ) ) &&
           ( sizeof( aik ) + 1 ) == pfs_used() && 5 == net_driver_renesas_phy()->addr && 0x47 == reset_pin &&
           1 == reset_pulses && 0 == mdio_errors );
    CHECK( "aik-txd1-battery-input-disabled", 3 == SYSTEM_VBTICTLR && PRCR_KEY == SYSTEM_PRCR &&
           0 == battery_unprotected_writes );

    clear_hardware();
    net_renesas_cfg_setup( &cfg );
    cfg.pins = NET_RENESAS_PINS_APPLICATION;
    cfg.pins_init = app_pins;
    cfg.phy_addr = 0;
    cfg.mdio_wait = 0;                              /* treated as 1 */
    net_driver_renesas( &drv, &cfg );
    CHECK( "application-pins-fixed-phy-fast-mdio", 0 == drv.init( drv.ctx, mac ) && 1 == app_pins_calls &&
           1 == pfs_used() && 0 == ( PMISC_PFENET & PFENET_PHYMODE0 ) && 2 == min_half_period && 0 == mdio_errors );
    CHECK( "application-preserves-battery-inputs", 7 == SYSTEM_VBTICTLR );

    clear_hardware();
    SYSTEM_PRCR = PRCR_KEY | 1;                 /* caller already unlocked clocks */
    net_renesas_cfg_setup( &cfg );
    net_driver_renesas( &drv, &cfg );
    CHECK( "preserves-existing-register-unlock", 0 == drv.init( drv.ctx, mac ) &&
           ( PRCR_KEY | 1 ) == SYSTEM_PRCR && 0 == battery_unprotected_writes );

    clear_hardware();
    phy_addr = 40;                                  /* nothing answers */
    net_renesas_cfg_setup( &cfg );
    net_driver_renesas( &drv, &cfg );
    CHECK( "init-without-phy-fails", -1 == drv.init( drv.ctx, mac ) );

    clear_hardware();
    phy_addr = 3;
    net_renesas_cfg_setup( &cfg );
    cfg.phy_addr = 2;                               /* wrong fixed address */
    net_driver_renesas( &drv, &cfg );
    CHECK( "init-wrong-phy-address-fails", -1 == drv.init( drv.ctx, mac ) );

    printf( "RESULT %s (%d failed)\n", failures ? "FAIL" : "PASS", failures );
    return failures ? 1 : 0;
}
