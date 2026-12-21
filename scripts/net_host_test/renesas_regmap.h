/*
 * Register map of the Renesas RA Ethernet driver against the CMSIS device
 * headers of Renesas FSP (R7FA6M3AH.h, R7FA6M5BH.h, R7FA8M1AH.h ...), same
 * scheme as stm32_regmap.h: X( name, driver's value, Renesas' value ).
 * Descriptor bits and the module stop bit (MSTPCRB.MSTPB15, FSP
 * bsp_module_stop.h) are not in the device headers.
 */
#ifndef RENESAS_REGMAP_H
#define RENESAS_REGMAP_H

#define OFF( reg, base ) ( ( uintptr_t )&( reg ) - ( uintptr_t )( base ) )
#define ABS( reg ) ( ( uintptr_t )&( reg ) )
/* pfs_reg() as a constant expression (test_renesas checks the pins land there). */
#define PFS_ADDR( name ) ( NET_RENESAS_PFS_BASE + ( PIN_PORT( name ) * 0x40U ) + ( PIN_NUM( name ) * 4U ) )

/* The write protect register the mikroSDK GPIO layer uses: PWPRS on RA8. */
#if defined( NET_RENESAS_RA8 )
#define FSP_PWPR_OFFSET     offsetof( R_PMISC_Type, PWPRS )
#define FSP_PWPR_PFSWE      R_PMISC_PWPRS_PFSWE_Msk
#define FSP_PWPR_B0WI       R_PMISC_PWPRS_B0WI_Msk
#else
#define FSP_PWPR_OFFSET     offsetof( R_PMISC_Type, PWPR )
#define FSP_PWPR_PFSWE      R_PMISC_PWPR_PFSWE_Msk
#define FSP_PWPR_B0WI       R_PMISC_PWPR_B0WI_Msk
#endif

#if defined( NET_RENESAS_RA6M5 )
#define REGMAP_PSCU( X ) \
    X( PSCU_BASE,           NET_RENESAS_PSCU_BASE,                           R_PSCU_BASE ) \
    X( off_SSAMONA,         OFF( PSCU_SSAMONA, NET_RENESAS_PSCU_BASE ),      offsetof( R_PSCU_Type, SSAMONA ) ) \
    X( SSAMONA_SS2_MASK,    SSAMONA_SS2_MASK,                                R_PSCU_SSAMONA_SS2_Msk )
#else
#define REGMAP_PSCU( X )
#endif

#define REGMAP( X ) \
    REGMAP_PSCU( X ) \
    X( SYSTEM_BASE,         NET_RENESAS_SYSTEM_BASE,                        R_SYSTEM_BASE ) \
    X( off_PRCR,            OFF( SYSTEM_PRCR, NET_RENESAS_SYSTEM_BASE ),     offsetof( R_SYSTEM_Type, PRCR ) ) \
    X( off_VBTICTLR,        OFF( SYSTEM_VBTICTLR, NET_RENESAS_SYSTEM_BASE ),  offsetof( R_SYSTEM_Type, VBTICTLR ) ) \
    X( PRCR_PRC1,           PRCR_PRC1,                                       R_SYSTEM_PRCR_PRC1_Msk ) \
    X( VBTICTLR_VCH0INEN,   VBTICTLR_VCH0INEN,                               R_SYSTEM_VBTICTLR_VCH0INEN_Msk ) \
    X( EDMAC_BASE,          NET_RENESAS_EDMAC_BASE,                         R_ETHERC_EDMAC_BASE ) \
    X( ETHERC_BASE,         NET_RENESAS_ETHERC_BASE,                        R_ETHERC0_BASE ) \
    X( off_EDMR,            OFF( EDMAC_EDMR, NET_RENESAS_EDMAC_BASE ),      offsetof( R_ETHERC_EDMAC_Type, EDMR ) ) \
    X( off_EDTRR,           OFF( EDMAC_EDTRR, NET_RENESAS_EDMAC_BASE ),     offsetof( R_ETHERC_EDMAC_Type, EDTRR ) ) \
    X( off_EDRRR,           OFF( EDMAC_EDRRR, NET_RENESAS_EDMAC_BASE ),     offsetof( R_ETHERC_EDMAC_Type, EDRRR ) ) \
    X( off_TDLAR,           OFF( EDMAC_TDLAR, NET_RENESAS_EDMAC_BASE ),     offsetof( R_ETHERC_EDMAC_Type, TDLAR ) ) \
    X( off_RDLAR,           OFF( EDMAC_RDLAR, NET_RENESAS_EDMAC_BASE ),     offsetof( R_ETHERC_EDMAC_Type, RDLAR ) ) \
    X( off_EESR,            OFF( EDMAC_EESR, NET_RENESAS_EDMAC_BASE ),      offsetof( R_ETHERC_EDMAC_Type, EESR ) ) \
    X( off_EESIPR,          OFF( EDMAC_EESIPR, NET_RENESAS_EDMAC_BASE ),    offsetof( R_ETHERC_EDMAC_Type, EESIPR ) ) \
    X( off_TRSCER,          OFF( EDMAC_TRSCER, NET_RENESAS_EDMAC_BASE ),    offsetof( R_ETHERC_EDMAC_Type, TRSCER ) ) \
    X( off_TFTR,            OFF( EDMAC_TFTR, NET_RENESAS_EDMAC_BASE ),      offsetof( R_ETHERC_EDMAC_Type, TFTR ) ) \
    X( off_FDR,             OFF( EDMAC_FDR, NET_RENESAS_EDMAC_BASE ),       offsetof( R_ETHERC_EDMAC_Type, FDR ) ) \
    X( off_RMCR,            OFF( EDMAC_RMCR, NET_RENESAS_EDMAC_BASE ),      offsetof( R_ETHERC_EDMAC_Type, RMCR ) ) \
    X( off_RPADIR,          OFF( EDMAC_RPADIR, NET_RENESAS_EDMAC_BASE ),    offsetof( R_ETHERC_EDMAC_Type, RPADIR ) ) \
    X( off_ECMR,            OFF( ETHERC_ECMR, NET_RENESAS_ETHERC_BASE ),    offsetof( R_ETHERC0_Type, ECMR ) ) \
    X( off_RFLR,            OFF( ETHERC_RFLR, NET_RENESAS_ETHERC_BASE ),    offsetof( R_ETHERC0_Type, RFLR ) ) \
    X( off_ECSR,            OFF( ETHERC_ECSR, NET_RENESAS_ETHERC_BASE ),    offsetof( R_ETHERC0_Type, ECSR ) ) \
    X( off_ECSIPR,          OFF( ETHERC_ECSIPR, NET_RENESAS_ETHERC_BASE ),  offsetof( R_ETHERC0_Type, ECSIPR ) ) \
    X( off_PIR,             OFF( ETHERC_PIR, NET_RENESAS_ETHERC_BASE ),     offsetof( R_ETHERC0_Type, PIR ) ) \
    X( off_IPGR,            OFF( ETHERC_IPGR, NET_RENESAS_ETHERC_BASE ),    offsetof( R_ETHERC0_Type, IPGR ) ) \
    X( off_MAHR,            OFF( ETHERC_MAHR, NET_RENESAS_ETHERC_BASE ),    offsetof( R_ETHERC0_Type, MAHR ) ) \
    X( off_MALR,            OFF( ETHERC_MALR, NET_RENESAS_ETHERC_BASE ),    offsetof( R_ETHERC0_Type, MALR ) ) \
    X( EDMR_SWR,            EDMR_SWR,                                       R_ETHERC_EDMAC_EDMR_SWR_Msk ) \
    X( EDMR_DL_32,          EDMR_DL_32,                                     1UL << R_ETHERC_EDMAC_EDMR_DL_Pos ) \
    X( EDMR_DE,             EDMR_DE,                                        R_ETHERC_EDMAC_EDMR_DE_Msk ) \
    X( EDTRR_TR,            EDTRR_TR,                                       R_ETHERC_EDMAC_EDTRR_TR_Msk ) \
    X( EDRRR_RR,            EDRRR_RR,                                       R_ETHERC_EDMAC_EDRRR_RR_Msk ) \
    X( EESR_RFOF,           EESR_RFOF,                                      R_ETHERC_EDMAC_EESR_RFOF_Msk ) \
    X( EESR_RDE,            EESR_RDE,                                       R_ETHERC_EDMAC_EESR_RDE_Msk ) \
    X( TRSCER_RMAFCE,       TRSCER_RMAFCE,                                  R_ETHERC_EDMAC_TRSCER_RMAFCE_Msk ) \
    X( RMCR_RNR,            RMCR_RNR,                                       R_ETHERC_EDMAC_RMCR_RNR_Msk ) \
    X( ECMR_DM,             ECMR_DM,                                        R_ETHERC0_ECMR_DM_Msk ) \
    X( ECMR_RTM,            ECMR_RTM,                                       R_ETHERC0_ECMR_RTM_Msk ) \
    X( ECMR_TE,             ECMR_TE,                                        R_ETHERC0_ECMR_TE_Msk ) \
    X( ECMR_RE,             ECMR_RE,                                        R_ETHERC0_ECMR_RE_Msk ) \
    X( PIR_MDC,             PIR_MDC,                                        R_ETHERC0_PIR_MDC_Msk ) \
    X( PIR_MMD,             PIR_MMD,                                        R_ETHERC0_PIR_MMD_Msk ) \
    X( PIR_MDO,             PIR_MDO,                                        R_ETHERC0_PIR_MDO_Msk ) \
    X( PIR_MDI,             PIR_MDI,                                        R_ETHERC0_PIR_MDI_Msk ) \
    X( MSTPCRB,             ABS( MSTPCRB ),                                 R_MSTP_BASE + offsetof( R_MSTP_Type, MSTPCRB ) ) \
    X( PFS_BASE,            NET_RENESAS_PFS_BASE,                           R_PFS_BASE ) \
    X( PFS_P705,            PFS_ADDR( 0x75U ),                              R_PFS_BASE + offsetof( R_PFS_Type, PORT[ 7 ].PIN[ 5 ] ) ) \
    X( PFS_P214,            PFS_ADDR( 0x2EU ),                              R_PFS_BASE + offsetof( R_PFS_Type, PORT[ 2 ].PIN[ 14 ] ) ) \
    X( PFS_PMR,             PFS_PMR,                                        R_PFS_PORT_PIN_PmnPFS_PMR_Msk ) \
    X( PFS_DSCR_HIGH,       PFS_DSCR_HIGH,                                  R_PFS_PORT_PIN_PmnPFS_DSCR_Msk ) \
    X( PFS_PSEL_ETHER_RMII, PFS_PSEL_ETHER_RMII,                            0x17UL << R_PFS_PORT_PIN_PmnPFS_PSEL_Pos ) \
    X( PMISC_BASE,          NET_RENESAS_PMISC_BASE,                         R_PMISC_BASE ) \
    X( off_PFENET,          OFF( PMISC_PFENET, NET_RENESAS_PMISC_BASE ),    offsetof( R_PMISC_Type, PFENET ) ) \
    X( off_PWPR,            OFF( PMISC_PWPR, NET_RENESAS_PMISC_BASE ),      FSP_PWPR_OFFSET ) \
    X( PFENET_PHYMODE0,     PFENET_PHYMODE0,                                R_PMISC_PFENET_PHYMODE0_Msk ) \
    X( PWPR_PFSWE,          PWPR_PFSWE,                                     FSP_PWPR_PFSWE ) \
    X( PWPR_B0WI,           PWPR_B0WI,                                      FSP_PWPR_B0WI )

#endif
