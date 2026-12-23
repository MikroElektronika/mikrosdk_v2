/****************************************************************************
**
** Copyright ( C ) ${COPYRIGHT_YEAR} MikroElektronika d.o.o.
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
 * @file net_driver_renesas.c
 * @brief Renesas RA Ethernet driver (ETHERC + EDMAC) for the mikroSDK network layer.
 * @details Written from the RA6M3 / RA6M5 / RA8M1 hardware manuals (chapters
 * "Ethernet MAC Controller" and "DMA Controller for the Ethernet Controller")
 * and Renesas' CMSIS device headers; the controller is the same in all
 * supported groups, only the addresses differ. The register map below is
 * checked against the device headers of Renesas FSP by scripts/net_host_test
 * (test_renesas_regmap, when FSP is given to it).
 *
 * The group comes from the build: NET_RENESAS_RA6M3 (RA6M2, RA6M3),
 * NET_RENESAS_RA6M5 (RA6E1, RA6M4, RA6M5) or NET_RENESAS_RA8 (RA8M1, RA8D1,
 * RA8E1, RA8T1); NET_RENESAS_BOARD_AIK_RA8D1 selects the AIK-RA8D1 pins.
 *
 * DMA and the Cortex-M85 data cache (RA8): descriptors are 32 bytes (one cache
 * line, EDMR.DL = 32 bytes), buffers 32-byte aligned whole cache lines; when
 * the application has the data cache on, they are cleaned before the DMA reads
 * them and invalidated before the CPU does. The buffers must be in SRAM, not
 * in a tightly coupled memory (the EDMAC cannot reach the TCM).
 */

#include <string.h>

#include "net_driver_renesas.h"
#include "delays.h"
#include "hal_ll_target_names.h"    /* before hal_ll_pin_names.h: its MCU definitions need the HAL types */
#include "hal_ll_pin_names.h"

#if !defined( NET_RENESAS_RA6M3 ) && !defined( NET_RENESAS_RA6M5 ) && !defined( NET_RENESAS_RA8 )
#error "net_driver_renesas: define the group (NET_RENESAS_RA6M3/RA6M5/RA8), set by middleware/net/CMakeLists.txt"
#endif

/* ----------------------------------------------------------- Peripherals --- */

/* ETHERC is at EDMAC + 0x100, PMISC at PFS + 0x500. */
#if defined( NET_RENESAS_RA6M3 )
#define DEFAULT_EDMAC_BASE      0x40064000UL
#define DEFAULT_ETHERC_BASE     0x40064100UL
#define DEFAULT_MSTPCRB         0x40047000UL
#define DEFAULT_PFS_BASE        0x40040800UL
#define DEFAULT_PMISC_BASE      0x40040D00UL
#define PWPR_OFFSET             0x03U           /* PWPR, as the mikroSDK GPIO layer */
#define PRCR_OFFSET             0x3FEU
#define VBTICTLR_OFFSET         0x4BBU
#elif defined( NET_RENESAS_RA6M5 )
#define DEFAULT_EDMAC_BASE      0x40114000UL
#define DEFAULT_ETHERC_BASE     0x40114100UL
#define DEFAULT_MSTPCRB         0x40084004UL
#define DEFAULT_PFS_BASE        0x40080800UL
#define DEFAULT_PMISC_BASE      0x40080D00UL
#define PWPR_OFFSET             0x03U
#define PRCR_OFFSET             0x3FEU
#define VBTICTLR_OFFSET         0x4BBU
#else
#define DEFAULT_EDMAC_BASE      0x40354000UL
#define DEFAULT_ETHERC_BASE     0x40354100UL
#define DEFAULT_MSTPCRB         0x40203004UL
#define DEFAULT_PFS_BASE        0x40400800UL
#define DEFAULT_PMISC_BASE      0x40400D00UL
#define PWPR_OFFSET             0x14U           /* PWPRS, as the mikroSDK GPIO layer */
#define PRCR_OFFSET             0x3FAU
#define VBTICTLR_OFFSET         0xC4CU
#endif

#ifndef NET_RENESAS_EDMAC_BASE
#define NET_RENESAS_EDMAC_BASE  DEFAULT_EDMAC_BASE
#endif
#ifndef NET_RENESAS_ETHERC_BASE
#define NET_RENESAS_ETHERC_BASE DEFAULT_ETHERC_BASE
#endif
#ifndef NET_RENESAS_MSTPCRB_ADDR
#define NET_RENESAS_MSTPCRB_ADDR DEFAULT_MSTPCRB
#endif
#ifndef NET_RENESAS_PFS_BASE
#define NET_RENESAS_PFS_BASE    DEFAULT_PFS_BASE
#endif
#ifndef NET_RENESAS_PMISC_BASE
#define NET_RENESAS_PMISC_BASE  DEFAULT_PMISC_BASE
#endif
#ifndef NET_RENESAS_SCB_BASE
#define NET_RENESAS_SCB_BASE    0xE000E000UL
#endif
#ifndef NET_RENESAS_SYSTEM_BASE
#define NET_RENESAS_SYSTEM_BASE 0x4001E000UL
#endif

#define REG( base, offset )     ( *( volatile uint32_t * )( ( uintptr_t )( base ) + ( uintptr_t )( offset ) ) )
#define REG8( base, offset )    ( *( volatile uint8_t * )( ( uintptr_t )( base ) + ( uintptr_t )( offset ) ) )
#define REG16( base, offset )   ( *( volatile uint16_t * )( ( uintptr_t )( base ) + ( uintptr_t )( offset ) ) )

#define SYSTEM_PRCR             REG16( NET_RENESAS_SYSTEM_BASE, PRCR_OFFSET )
#define SYSTEM_VBTICTLR         REG8( NET_RENESAS_SYSTEM_BASE, VBTICTLR_OFFSET )
#define PRCR_KEY                0xA500U
#define PRCR_PRC1               0x0002U
#define VBTICTLR_VCH0INEN        0x01U

#if defined( NET_RENESAS_RA6M5 )
#ifndef NET_RENESAS_PSCU_BASE
#define NET_RENESAS_PSCU_BASE    0x400E0000UL
#endif
#define PSCU_SSAMONA            REG( NET_RENESAS_PSCU_BASE, 0x24U )
#define SSAMONA_SS2_MASK         0x001FE000UL
#endif

/* EDMAC */
#define EDMAC_EDMR              REG( NET_RENESAS_EDMAC_BASE, 0x00 )
#define EDMAC_EDTRR             REG( NET_RENESAS_EDMAC_BASE, 0x08 )
#define EDMAC_EDRRR             REG( NET_RENESAS_EDMAC_BASE, 0x10 )
#define EDMAC_TDLAR             REG( NET_RENESAS_EDMAC_BASE, 0x18 )
#define EDMAC_RDLAR             REG( NET_RENESAS_EDMAC_BASE, 0x20 )
#define EDMAC_EESR              REG( NET_RENESAS_EDMAC_BASE, 0x28 )
#define EDMAC_EESIPR            REG( NET_RENESAS_EDMAC_BASE, 0x30 )
#define EDMAC_TRSCER            REG( NET_RENESAS_EDMAC_BASE, 0x38 )
#define EDMAC_TFTR              REG( NET_RENESAS_EDMAC_BASE, 0x48 )
#define EDMAC_FDR               REG( NET_RENESAS_EDMAC_BASE, 0x50 )
#define EDMAC_RMCR              REG( NET_RENESAS_EDMAC_BASE, 0x58 )
#define EDMAC_RPADIR            REG( NET_RENESAS_EDMAC_BASE, 0x78 )

#define EDMR_SWR                ( ( uint32_t )1U << 0 )    /* resets ETHERC and EDMAC */
#define EDMR_DL_32              ( ( uint32_t )1U << 4 )    /* 32-byte descriptors */
#define EDMR_DE                 ( ( uint32_t )1U << 6 )    /* little-endian descriptors */
#define EDTRR_TR                ( ( uint32_t )1U << 0 )
#define EDRRR_RR                ( ( uint32_t )1U << 0 )
#define EESR_RFOF               ( ( uint32_t )1U << 16 )   /* receive FIFO overflow */
#define EESR_RDE                ( ( uint32_t )1U << 17 )   /* no receive descriptor left: reception stopped */
#define EESR_ALL                0x47FF0F9FU    /* every flag (write 1 to clear) */
#define TRSCER_RMAFCE           ( ( uint32_t )1U << 7 )    /* multicast frames are not reported as errors */
#define FDR_FIFO_2K             0x0000070FU    /* transmit and receive FIFO size (the only valid value) */
#define RMCR_RNR                ( ( uint32_t )1U << 0 )    /* keep receiving after each frame */

/* ETHERC */
#define ETHERC_ECMR             REG( NET_RENESAS_ETHERC_BASE, 0x00 )
#define ETHERC_RFLR             REG( NET_RENESAS_ETHERC_BASE, 0x08 )
#define ETHERC_ECSR             REG( NET_RENESAS_ETHERC_BASE, 0x10 )
#define ETHERC_ECSIPR           REG( NET_RENESAS_ETHERC_BASE, 0x18 )
#define ETHERC_PIR              REG( NET_RENESAS_ETHERC_BASE, 0x20 )
#define ETHERC_IPGR             REG( NET_RENESAS_ETHERC_BASE, 0x50 )
#define ETHERC_MAHR             REG( NET_RENESAS_ETHERC_BASE, 0xC0 )
#define ETHERC_MALR             REG( NET_RENESAS_ETHERC_BASE, 0xC8 )

#define ECMR_DM                 ( ( uint32_t )1U << 1 )    /* full duplex */
#define ECMR_RTM                ( ( uint32_t )1U << 2 )    /* 100 Mbit/s */
#define ECMR_TE                 ( ( uint32_t )1U << 5 )
#define ECMR_RE                 ( ( uint32_t )1U << 6 )
#define ECSR_ALL                0x00000037U
#define RFLR_MAX                1518U          /* longest frame received, FCS included */
#define IPGR_96_BIT             0x00000014U    /* inter-packet gap: 96 bit times */
#define PIR_MDC                 ( ( uint32_t )1U << 0 )
#define PIR_MMD                 ( ( uint32_t )1U << 1 )    /* 1: MDIO driven by the MAC */
#define PIR_MDO                 ( ( uint32_t )1U << 2 )
#define PIR_MDI                 ( ( uint32_t )1U << 3 )

/* Module stop: MSTPCRB.MSTPB15 = ETHERC0 and EDMAC0 */
#define MSTPCRB                 REG( NET_RENESAS_MSTPCRB_ADDR, 0 )
#define MSTPB_ETHER0            ( ( uint32_t )1U << 15 )

/* Pins: PmnPFS of port m pin n at PFS + 0x40 * m + 4 * n (pfs_reg()); PMISC: PFENET, PWPR */
#define PFS_DSCR_HIGH           ( ( uint32_t )3U << 10 )   /* high drive */
#define PFS_PMR                 ( ( uint32_t )1U << 16 )   /* peripheral function */
#define PFS_PSEL_ETHER_RMII     ( ( uint32_t )0x17U << 24 )
#define PMISC_PFENET            REG8( NET_RENESAS_PMISC_BASE, 0x00 )
#define PMISC_PWPR              REG8( NET_RENESAS_PMISC_BASE, PWPR_OFFSET )
#define PFENET_PHYMODE0         ( ( uint32_t )1U << 4 )     /* 1: MII, 0: RMII */
#define PWPR_PFSWE              0x40U
#define PWPR_B0WI               0x80U

/* Cortex-M85 data cache (RA8) */
#define SCB_CCR                 REG( NET_RENESAS_SCB_BASE, 0xD14 )
#define SCB_CCR_DC              ( ( uint32_t )1U << 16 )
#define SCB_DCIMVAC             REG( NET_RENESAS_SCB_BASE, 0xF5C )   /* invalidate by address */
#define SCB_DCCMVAC             REG( NET_RENESAS_SCB_BASE, 0xF68 )   /* clean by address */

/* --------------------------------------------------------- Descriptors --- */

/* RD0 / TD0 */
#define D0_ACT                  ( ( uint32_t )1U << 31 )   /* owned by the EDMAC */
#define D0_DLE                  ( ( uint32_t )1U << 30 )   /* last descriptor of the ring */
#define D0_FP1                  ( ( uint32_t )1U << 29 )   /* frame position: FP1 + FP0 = the whole frame */
#define D0_FP0                  ( ( uint32_t )1U << 28 )
#define RD0_RFE                 ( ( uint32_t )1U << 27 )   /* receive error (one of the RFS bits) */

#define BUF_SIZE                1536u           /* full frame, multiple of 32 */
#define MIN_FRAME               60u             /* the controller does not pad short frames */

/* One descriptor per 32-byte cache line (EDMR.DL = 32 bytes). */
typedef struct
{
    volatile uint32_t d0;       /* status */
    volatile uint32_t d1;       /* buffer length << 16 | received length (RD1) */
    volatile uint32_t d2;       /* buffer */
    /* cppcheck-suppress unusedStructMember ; fills the descriptor to the 32 bytes EDMR.DL selects */
    uint32_t pad[ 5 ];
} dcpt_t;

/* EDMAC is a non-secure bus master on TrustZone devices. The linker fragment
 * reserves the last 32 KiB of SRAM for it; the device's IDAU partition must
 * also mark that region non-secure (see README.md). */
#if defined( NET_RENESAS_RA6M5 ) || defined( NET_RENESAS_RA8 )
#define DMA_STORAGE __attribute__(( aligned( 32 ), section( ".net_renesas_dma" ) ))
#else
#define DMA_STORAGE __attribute__(( aligned( 32 ) ))
#endif
static dcpt_t rx_dcpt[ NET_RENESAS_RX_BUFFERS ] DMA_STORAGE;
static dcpt_t tx_dcpt[ NET_RENESAS_TX_BUFFERS ] DMA_STORAGE;
static uint8_t rx_buf[ NET_RENESAS_RX_BUFFERS ][ BUF_SIZE ] DMA_STORAGE;
static uint8_t tx_buf[ NET_RENESAS_TX_BUFFERS ][ BUF_SIZE ] DMA_STORAGE;

#define ADDR( p )               ( ( uint32_t )( uintptr_t )( p ) )

/* Bounded waits on hardware flags. NET_RENESAS_POLL_HOOK() runs in every wait
 * and after every PIR write: empty here, the host unit test uses it to play
 * the hardware. */
#define WAIT_LOOPS              200000U
#ifndef NET_RENESAS_POLL_HOOK
#define NET_RENESAS_POLL_HOOK() ( ( void )0 )
#endif

/* -------------------------------------------------------------- Pin sets --- */

/* Port and pin of a mikroSDK pin name (GPIO_Pmn = m << 4 | n). */
#define PIN_PORT( name )        ( ( uint8_t )( ( uint32_t )( name ) >> 4 ) )
#define PIN_NUM( name )         ( ( uint8_t )( ( uint32_t )( name ) & 0xFU ) )

#if defined( GPIO_P700 ) && defined( GPIO_P701 ) && defined( GPIO_P702 ) && defined( GPIO_P703 ) && \
    defined( GPIO_P704 ) && defined( GPIO_P705 ) && defined( GPIO_P405 ) && \
    defined( GPIO_P401 ) && defined( GPIO_P402 ) && defined( GPIO_P406 )
#define HAS_PINS_EK             1
static const uint8_t pins_ek[] = {
    GPIO_P401, GPIO_P402,                       /* MDC, MDIO */
    GPIO_P405, GPIO_P406, GPIO_P700,            /* TXD_EN, TXD1, TXD0 */
    GPIO_P701, GPIO_P702, GPIO_P703,            /* REF50CK, RXD0, RXD1 */
    GPIO_P704, GPIO_P705                        /* RX_ER, CRS_DV */
};
#endif
/* AIK-RA8D1 (from Zephyr's board files, not yet run on hardware): given as port
 * and pin numbers, as mikroSDK's RA8D1 pin list has no P214. */
static const uint8_t pins_aik_ra8d1[] = {
    0x2EU, 0x2BU,                               /* P214 MDC, P211 MDIO */
    0x45U, 0x44U, 0x70U,                        /* P405 TXD_EN, P404 TXD1, P700 TXD0 */
    0x71U, 0x72U, 0x73U,                        /* P701 REF50CK, P702 RXD0, P703 RXD1 */
    0x74U, 0x75U                                /* P704 RX_ER, P705 CRS_DV */
};

/* ---------------------------------------------------------------- State --- */

static struct
{
    net_renesas_cfg_t cfg;
    net_phy_t phy;
    uint8_t rx_next;
    uint8_t tx_next;
    bool link;
} eth;

/* ---------------------------------------------------------------- Cache --- */

/* By address: buffers and descriptors are whole 32-byte lines. */
#if defined( NET_RENESAS_RA8 )
static bool dcache_on( void )
{
    return 0U != ( SCB_CCR & SCB_CCR_DC );
}

static void barrier( void )
{
#if defined( __arm__ )
    __asm__ volatile ( "dsb 0xF\n\tisb 0xF" ::: "memory" );
#endif
}

static void dcache_clean( uintptr_t addr, uint32_t len )
{
    if ( dcache_on() )
    {
        for ( uintptr_t a = addr & ~( uintptr_t )31U; a < ( addr + len ); a += 32U )
        {
            SCB_DCCMVAC = ( uint32_t )a;
        }
        barrier();
    }
}

static void dcache_invalidate( uintptr_t addr, uint32_t len )
{
    if ( dcache_on() )
    {
        for ( uintptr_t a = addr & ~( uintptr_t )31U; a < ( addr + len ); a += 32U )
        {
            SCB_DCIMVAC = ( uint32_t )a;
        }
        barrier();
    }
}
#else
/* No data cache (Cortex-M4 / M33). */
static void dcache_clean( uintptr_t addr, uint32_t len )
{
    ( void )addr;
    ( void )len;
}

static void dcache_invalidate( uintptr_t addr, uint32_t len )
{
    ( void )addr;
    ( void )len;
}
#endif

/* ----------------------------------------------------------------- MDIO --- */

/* MDIO by software through PIR (IEEE 802.3 clause 22 frames). Each level is
 * held for mdio_wait PIR writes; MDC has four of them per period. */
static void pir_out( uint32_t value )
{
    for ( uint8_t i = 0U; i < eth.cfg.mdio_wait; i++ )
    {
        ETHERC_PIR = value;
        NET_RENESAS_POLL_HOOK();
    }
}

static void mdio_bit_out( uint32_t bit )
{
    uint32_t mdo = ( 0U != bit ) ? PIR_MDO : 0U;
    pir_out( PIR_MMD | mdo );
    pir_out( PIR_MMD | mdo | PIR_MDC );
    pir_out( PIR_MMD | mdo | PIR_MDC );
    pir_out( PIR_MMD | mdo );
}

/* One MDC period with the bus released; returns MDI sampled before the rising edge. */
static uint32_t mdio_bit_in( void )
{
    pir_out( 0U );
    uint32_t bit = ( 0U != ( ETHERC_PIR & PIR_MDI ) ) ? 1U : 0U;
    pir_out( PIR_MDC );
    pir_out( PIR_MDC );
    pir_out( 0U );
    return bit;
}

static void mdio_bits_out( uint32_t value, uint8_t count )
{
    for ( uint8_t i = count; i > 0U; i-- )
    {
        uint32_t shift = ( uint32_t )i - 1U;
        mdio_bit_out( ( value >> shift ) & 1U );
    }
}

/* Preamble, start, operation (1 write, 2 read), PHY and register address. */
static void mdio_header( uint8_t addr, uint8_t reg, uint32_t op )
{
    mdio_bits_out( 0xFFFFFFFFU, 32U );
    mdio_bits_out( ( ( uint32_t )1U << 12 ) | ( op << 10 ) | ( ( ( uint32_t )addr & 0x1FU ) << 5 ) | ( ( uint32_t )reg & 0x1FU ), 14U );
}

static int32_t mdio_read( void *ctx, uint8_t addr, uint8_t reg, uint16_t *value )
{
    ( void )ctx;
    uint32_t data = 0U;
    mdio_header( addr, reg, 2U );
    ( void )mdio_bit_in();      /* turnaround: released, then driven low by the PHY */
    ( void )mdio_bit_in();
    for ( uint8_t i = 0U; i < 16U; i++ )
    {
        data = ( data << 1 ) | mdio_bit_in();
    }
    pir_out( 0U );              /* idle, bus released */
    *value = ( uint16_t )data;
    return 0;
}

static int32_t mdio_write( void *ctx, uint8_t addr, uint8_t reg, uint16_t value )
{
    ( void )ctx;
    mdio_header( addr, reg, 1U );
    mdio_bits_out( 2U, 2U );    /* turnaround: 1, 0 */
    mdio_bits_out( value, 16U );
    pir_out( 0U );
    return 0;
}

/* ------------------------------------------------------------- Driver --- */

#if defined( NET_RENESAS_RA6M5 )
/* SSAMONA reports the nonvolatile SRAM S/NS boundary. Unlike the CPU,
 * EDMAC cannot read secure or non-secure-callable SRAM. */
static bool dma_is_nonsecure( uintptr_t addr )
{
    uintptr_t ns_start = 0x20000000UL + ( PSCU_SSAMONA & SSAMONA_SS2_MASK );
    return addr >= ns_start;
}
#endif

/* PmnPFS of a mikroSDK pin name. */
static volatile uint32_t *pfs_reg( uint8_t name )
{
    uintptr_t addr = NET_RENESAS_PFS_BASE;
    addr += ( uintptr_t )PIN_PORT( name ) * 0x40U;
    addr += ( uintptr_t )PIN_NUM( name ) * 4U;
    return ( volatile uint32_t * )addr;
}

/* RMII and MDIO pins on their ETHERC function, high drive. */
static int32_t pins_init( void )
{
    const uint8_t *pins = NULL;
    uint32_t count = 0U;
    int32_t err = 0;

    switch ( eth.cfg.pins )
    {
        case NET_RENESAS_PINS_EK:
#if defined( HAS_PINS_EK )
            pins = pins_ek;
            count = sizeof( pins_ek );
#else
            err = -3;       /* the package does not have these pins */
#endif
            break;
        case NET_RENESAS_PINS_AIK_RA8D1:
            pins = pins_aik_ra8d1;
            count = sizeof( pins_aik_ra8d1 );
            break;
        default:
            if ( NULL != eth.cfg.pins_init )
            {
                eth.cfg.pins_init();
            }
            break;
    }

    if ( NULL != pins )
    {
        /* P402-P404 are also RTCIC0-RTCIC2 in the battery domain. PFS alone
         * cannot select Ethernet while the corresponding input is enabled:
         * P402 is EK MDIO; P404 is AIK TXD1. Touch only the pins we use. */
        uint8_t battery_inputs = 0U;
        for ( uint32_t i = 0U; i < count; i++ )
        {
            if ( ( pins[ i ] >= 0x42U ) && ( pins[ i ] <= 0x44U ) )
            {
                battery_inputs |= ( uint8_t )( VBTICTLR_VCH0INEN << ( pins[ i ] - 0x42U ) );
            }
        }
        uint16_t protection = SYSTEM_PRCR & 0x00FFU;
        SYSTEM_PRCR = PRCR_KEY | protection | PRCR_PRC1;
        SYSTEM_VBTICTLR &= ( uint8_t )~battery_inputs;
        NET_RENESAS_POLL_HOOK();
        SYSTEM_PRCR = PRCR_KEY | protection;

        PMISC_PWPR = 0U;                /* B0WI = 0, then PFSWE = 1: PmnPFS writable */
        PMISC_PWPR = PWPR_PFSWE;
        for ( uint32_t i = 0U; i < count; i++ )
        {
            uint32_t value = PFS_PSEL_ETHER_RMII | PFS_DSCR_HIGH;
            volatile uint32_t *pfs = pfs_reg( pins[ i ] );
            *pfs = value;               /* function first, */
            *pfs = value | PFS_PMR;     /* then switch to it */
        }
        PMISC_PWPR = 0U;
        PMISC_PWPR = PWPR_B0WI;
    }
    return err;
}

/* RMII (PFENET.PHYMODE0 = 0); set while the module is stopped. */
static void rmii_mode( void )
{
    PMISC_PWPR = 0U;
    PMISC_PWPR = PWPR_PFSWE;
    PMISC_PFENET = ( uint8_t )( PMISC_PFENET & ( uint8_t )~PFENET_PHYMODE0 );
    PMISC_PWPR = 0U;
    PMISC_PWPR = PWPR_B0WI;
}

static void descriptors_init( void )
{
    for ( uint8_t i = 0U; i < ( uint32_t )NET_RENESAS_RX_BUFFERS; i++ )
    {
        rx_dcpt[ i ].d1 = ( uint32_t )BUF_SIZE << 16;
        rx_dcpt[ i ].d2 = ADDR( rx_buf[ i ] );
        rx_dcpt[ i ].d0 = D0_ACT;
    }
    rx_dcpt[ NET_RENESAS_RX_BUFFERS - 1 ].d0 |= D0_DLE;
    for ( uint8_t i = 0U; i < ( uint32_t )NET_RENESAS_TX_BUFFERS; i++ )
    {
        tx_dcpt[ i ].d1 = 0U;
        tx_dcpt[ i ].d2 = ADDR( tx_buf[ i ] );
        tx_dcpt[ i ].d0 = 0U;
    }
    tx_dcpt[ NET_RENESAS_TX_BUFFERS - 1 ].d0 = D0_DLE;
    dcache_clean( ( uintptr_t )rx_dcpt, sizeof( rx_dcpt ) );
    dcache_clean( ( uintptr_t )tx_dcpt, sizeof( tx_dcpt ) );
    eth.rx_next = 0U;
    eth.tx_next = 0U;
}

/* Duplex and speed: changed with transmission and reception off. */
static void mac_set_mode( const net_phy_mode_t *mode )
{
    uint32_t ecmr = ETHERC_ECMR & ~( ECMR_DM | ECMR_RTM | ECMR_TE | ECMR_RE );
    ETHERC_ECMR = ecmr;
    if ( mode->full_duplex )
    {
        ecmr |= ECMR_DM;
    }
    if ( mode->speed_100 )
    {
        ecmr |= ECMR_RTM;
    }
    ETHERC_ECMR = ecmr;
    ETHERC_ECMR = ecmr | ECMR_TE | ECMR_RE;
}

static int32_t renesas_init( void *ctx, const uint8_t *mac )
{
    ( void )ctx;

#if defined( NET_RENESAS_RA6M5 )
    if ( !dma_is_nonsecure( ( uintptr_t )rx_dcpt ) || !dma_is_nonsecure( ( uintptr_t )tx_dcpt ) ||
         !dma_is_nonsecure( ( uintptr_t )rx_buf ) || !dma_is_nonsecure( ( uintptr_t )tx_buf ) )
    {
        return -4;      /* program the SRAM IDAU boundary; clocks cannot fix this */
    }
#endif

    /* 1. Pins, RMII mode, PHY reset, then the module clock and a software reset
     *    of ETHERC and EDMAC (done after 64 bus cycles: 1 ms is plenty). */
    int32_t err = pins_init();
    if ( 0 != err )
    {
        return err;
    }
    rmii_mode();
    if ( HAL_PIN_NC != eth.cfg.phy_reset )
    {
        digital_out_t rst;
        if ( DIGITAL_OUT_SUCCESS == digital_out_init( &rst, eth.cfg.phy_reset ) )
        {
            ( void )digital_out_low( &rst );
            Delay_ms( 1 );
            ( void )digital_out_high( &rst );
            Delay_ms( 10 );
        }
    }
    MSTPCRB &= ~MSTPB_ETHER0;
    ( void )MSTPCRB;
    /* Allow the peripheral clock to settle before accessing EDMAC. */
    Delay_ms( 1 );
    EDMAC_EDMR = EDMR_SWR;
    Delay_ms( 1 );

    /* 2. PHY over MDIO. */
    if ( 0U == eth.cfg.mdio_wait )
    {
        eth.cfg.mdio_wait = 1U;
    }
    ETHERC_PIR = 0U;
    eth.phy.ctx = NULL;
    eth.phy.addr = eth.cfg.phy_addr;
    eth.phy.read = mdio_read;
    eth.phy.write = mdio_write;
    if ( 0 != net_phy_init( &eth.phy ) )
    {
        return -1;
    }

    /* 3. MAC: address, frame length, gap, no interrupts, every status cleared. */
    ETHERC_ECMR = 0U;
    ETHERC_MAHR = ( ( uint32_t )mac[ 0 ] << 24 ) | ( ( uint32_t )mac[ 1 ] << 16 ) | ( ( uint32_t )mac[ 2 ] << 8 ) |
                  ( uint32_t )mac[ 3 ];
    ETHERC_MALR = ( ( uint32_t )mac[ 4 ] << 8 ) | ( uint32_t )mac[ 5 ];
    ETHERC_RFLR = RFLR_MAX;
    ETHERC_IPGR = IPGR_96_BIT;
    ETHERC_ECSIPR = 0U;
    ETHERC_ECSR = ECSR_ALL;

    /* 4. EDMAC: little-endian 32-byte descriptors, rings, store and forward,
     *    multicast accepted (mDNS), continuous reception, no padding. */
    descriptors_init();
    EDMAC_EDMR = EDMR_DE | EDMR_DL_32;
    EDMAC_RDLAR = ADDR( &rx_dcpt[ 0 ] );
    EDMAC_TDLAR = ADDR( &tx_dcpt[ 0 ] );
    EDMAC_TRSCER = TRSCER_RMAFCE;
    EDMAC_TFTR = 0U;
    EDMAC_FDR = FDR_FIFO_2K;
    EDMAC_RMCR = RMCR_RNR;
    EDMAC_RPADIR = 0U;
    EDMAC_EESIPR = 0U;
    EDMAC_EESR = EESR_ALL;

    /* 5. Start: 100 Mbit/s full duplex until the PHY reports the mode. */
    ETHERC_ECMR = ECMR_DM | ECMR_RTM | ECMR_TE | ECMR_RE;
    EDMAC_EDRRR = EDRRR_RR;
    eth.link = false;
    return 0;
}

/* cppcheck-suppress constParameterCallback ; signature fixed by net_driver_t */
static int32_t renesas_send( void *ctx, uint8_t *frame, uint16_t len )
{
    ( void )ctx;
    if ( ( len == 0U ) || ( len > BUF_SIZE ) )
    {
        return -1;
    }
    dcpt_t *d = &tx_dcpt[ eth.tx_next ];
    bool busy = true;
    for ( uint32_t i = 0U; ( i < WAIT_LOOPS ) && busy; i++ )
    {
        NET_RENESAS_POLL_HOOK();
        dcache_invalidate( ( uintptr_t )d, sizeof( *d ) );
        busy = ( 0U != ( d->d0 & D0_ACT ) );
    }
    if ( busy )
    {
        return -1;          /* the EDMAC still owns the descriptor: transmitter stuck */
    }
    uint32_t wire = len;
    ( void )memcpy( tx_buf[ eth.tx_next ], frame, len );
    if ( wire < MIN_FRAME )
    {
        ( void )memset( &tx_buf[ eth.tx_next ][ len ], 0, MIN_FRAME - wire );
        wire = MIN_FRAME;
    }
    dcache_clean( ( uintptr_t )tx_buf[ eth.tx_next ], wire );
    d->d1 = wire << 16;
    d->d0 = ( d->d0 & D0_DLE ) | D0_ACT | D0_FP1 | D0_FP0;
    dcache_clean( ( uintptr_t )d, sizeof( *d ) );

    /* Restart the transmit DMA if it stopped at a descriptor it did not own. */
    if ( 0U == ( EDMAC_EDTRR & EDTRR_TR ) )
    {
        EDMAC_EDTRR = EDTRR_TR;
    }
    eth.tx_next = ( uint8_t )( ( ( uint32_t )eth.tx_next + 1U ) % ( uint32_t )NET_RENESAS_TX_BUFFERS );
    return 0;
}

static int32_t renesas_receive( void *ctx, uint8_t *buf, uint16_t size )
{
    ( void )ctx;
    int32_t result = 0;

    /* At most one pass over the ring per call. */
    for ( uint8_t pass = 0U; ( pass < ( uint32_t )NET_RENESAS_RX_BUFFERS ) && ( result <= 0 ); pass++ )
    {
        dcpt_t *d = &rx_dcpt[ eth.rx_next ];
        dcache_invalidate( ( uintptr_t )d, sizeof( *d ) );
        uint32_t d0 = d->d0;
        if ( 0U != ( d0 & D0_ACT ) )
        {
            break;          /* nothing (more) received */
        }

        /* RD1 holds the frame length without the FCS. */
        uint32_t len = d->d1 & 0xFFFFU;
        bool whole = ( ( D0_FP1 | D0_FP0 ) == ( d0 & ( D0_FP1 | D0_FP0 ) ) ) && ( 0U == ( d0 & RD0_RFE ) );
        if ( whole && ( len >= 14U ) && ( len <= BUF_SIZE ) )
        {
            if ( len > size )
            {
                len = size;
            }
            dcache_invalidate( ( uintptr_t )rx_buf[ eth.rx_next ], len );
            ( void )memcpy( buf, rx_buf[ eth.rx_next ], len );
            result = ( int32_t )len;
        }
        /* Errored, runt or over several buffers (cannot happen with 1536-byte
         * buffers): dropped. Give the descriptor back. */
        d->d0 = ( d0 & D0_DLE ) | D0_ACT;
        dcache_clean( ( uintptr_t )d, sizeof( *d ) );
        eth.rx_next = ( uint8_t )( ( ( uint32_t )eth.rx_next + 1U ) % ( uint32_t )NET_RENESAS_RX_BUFFERS );
    }

    /* Restart reception if it stopped for want of descriptors. */
    if ( 0U == ( EDMAC_EDRRR & EDRRR_RR ) )
    {
        EDMAC_EESR = EESR_RDE | EESR_RFOF;
        EDMAC_EDRRR = EDRRR_RR;
    }
    return result;
}

static bool renesas_link_up( void *ctx )
{
    ( void )ctx;
    net_phy_mode_t mode;
    bool up = net_phy_link( &eth.phy, &mode );
    if ( up && !eth.link )
    {
        mac_set_mode( &mode );
    }
    eth.link = up;
    return up;
}

/* ---------------------------------------------------------------- API --- */

void net_renesas_cfg_setup( net_renesas_cfg_t *cfg )
{
#if defined( NET_RENESAS_BOARD_AIK_RA8D1 )
    cfg->pins = NET_RENESAS_PINS_AIK_RA8D1;
#elif defined( HAS_PINS_EK )
    cfg->pins = NET_RENESAS_PINS_EK;
#else
    cfg->pins = NET_RENESAS_PINS_APPLICATION;
#endif
    cfg->pins_init = NULL;
    cfg->phy_reset = HAL_PIN_NC;
    cfg->phy_addr = NET_PHY_ADDR_AUTO;
    cfg->mdio_wait = 8U;
}

void net_driver_renesas( net_driver_t *drv, const net_renesas_cfg_t *cfg )
{
    eth.cfg = *cfg;
    drv->ctx = NULL;
    drv->init = renesas_init;
    drv->send = renesas_send;
    drv->receive = renesas_receive;
    drv->link_up = renesas_link_up;
}

const net_phy_t *net_driver_renesas_phy( void )
{
    return &eth.phy;
}

// ------------------------------------------------------------------------- END
