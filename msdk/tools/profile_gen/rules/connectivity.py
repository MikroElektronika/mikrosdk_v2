"""USB and Ethernet values of an MCU.

Ports of the MCU name tests in cmake/usbUtils.cmake and cmake/ethUtils.cmake
that decide what CMake writes into tusb_config.h, usb_isr_routines.c/.h and
eth_driver.h, and which usb_hw.h and TinyUSB device driver it uses, in the
same order. check_generated.py proves them against CMake.

The Ethernet part also has CMake's choice of hw_eth.h and of the vendor files
CycloneTCP's MAC drivers need; check_targets.py proves it.
"""

from .base import matches

STM32_WITH_USB = (r'^STM32((L0.[23]|F0[47][028]|F[24].[1235679]|F10[57]|F7.[235679]|L4[1-9A][2-9]|L4[PQRS][579]'
                  r'|F373|F10[23]|L1|G0[BC]1|G4|H7[45]).+|F30(2.[68BCDE]|3.[BCDE]))')
PIC32_WITH_USB = r'^PIC32M(Z.+EF[EFGKHM][01][046][04]|X([5-79].+|2[12357].+[0-9][BDHL]|4[2-7].+[HL]))$'
PIC24_WITH_USB = r'^PIC24FJ.+(DA.+|G(A[4].+|B([1246][01][068]|412)))$'
PIC32_WITH_ETH = (r'^PIC32M(Z(0512|1024|2048)EF(E|F|K|G|H|M)(064|100|124|144)'
                  r'|X(6|7)(64|75|95)F(064|128|256|512)(H|L))$')

# usb_generate_isr_source(), STM32 part: first match wins.
STM32_ISR = (
    (r'^STM32([FL]0|L4.[23]).+', 'USB_IRQHandler'),
    (r'^STM32F3[0259].+', 'USB_LP_CAN_RX0_IRQHandler'),
    (r'^STM32(F37|L1|G4).+', 'USB_LP_IRQHandler'),
    (r'^STM32G0[BC]1.+', 'USB_UCPD1_2_IRQHandler'),
    (r'^STM32F10[123].+', 'USB_LP_CAN1_RX0_IRQHandler'),
    (r'^STM32F(10[57].+|[24].+)', 'OTG_FS_IRQHandler'),
    (r'^STM32(F7|L4[789AR]|H7).+', 'OTG_FS_IRQHandler'),
    (r'^STM32L4[PQRS][579].+', 'OTG_FS_IRQHandler'),
)

USB_HW_DIR = 'middleware/hw/hw_usb/include'

# usb_set_init_sequence(), STM32 part: first match wins, the number is implementation_<N>.
STM32_USB_HW = (
    (r'^STM32L0.[23].+', 1), (r'^STM32F0[47][028].+', 2), (r'^STM32F[24].[1235679].+', 3), (r'^STM32F10[57].+', 4),
    (r'^STM32F7.[235679].+', 5), (r'^STM32(L4[1-9A][2-9]).+', 6), (r'^STM32L4[PQRS][579].+', 7),
    (r'^STM32F3(02.[68BCDE]|03.[BCDE]|7[23].+)', 8), (r'^STM32(F10[23]|L1).+', 9), (r'^STM32G4.+', 10),
    (r'^STM32G0[BC]1.+', 11), (r'^STM32H7[45].+', 12),
)

MAC_DRIVER_DIR = 'thirdparty/ethernet/cyclonetcp/lib/cyclone_tcp/drivers/mac'

# set_active_driver(): MCU -> CycloneTCP MAC driver, first match wins.
ETH_DRIVERS = (
    ('^STM32F4.+$', 'stm32f4xx'), ('^STM32F7.+$', 'stm32f7xx'), ('^STM32F1.+$', 'stm32f1xx'),
    ('^STM32F2.+$', 'stm32f2xx'), ('^TM4C129.+$', 'tm4c129'), ('^MKV58.+$', 'mkv5x'), ('^MK6.+$', 'mk6x'),
    ('^PIC32MX.+$', 'pic32mx'), ('^PIC32MZ.+$', 'pic32mz'),
)


HW_ETH_DIR = 'middleware/hw/hw_eth/include'
ETH_CONFIG_DIR = 'thirdparty/ethernet/cyclonetcp/config'


def has_usb(mcu):
    """check_usb_components()"""
    if matches(mcu, '^STM32.+'):
        return matches(mcu, STM32_WITH_USB)
    if matches(mcu, '^TM4C.+'):
        return matches(mcu, '^TM4C123[2-9|FG].+') or matches(mcu, '^TM4C129.+')
    return any(matches(mcu, p) for p in ('^MK[0-9].+', '^GD32VF103.+', PIC32_WITH_USB, PIC24_WITH_USB))


def tusb_mcu(mcu):
    """usb_get_mcu_opt()"""
    if matches(mcu, '^STM32.+$') or matches(mcu, '^TM4C12[39].+$'):
        return 'OPT_MCU_' + mcu[:7]
    for pattern, name in (('^MK.+$', 'KINETIS_KL'), ('^GD32VF103.+$', 'GD32VF103'), ('^PIC32MZ.+$', 'PIC32MZ'),
                          ('^PIC32MX.+$', 'PIC32MX'), ('^dsPIC33.+$', 'DSPIC33'), ('^PIC24.+$', 'PIC24')):
        if matches(mcu, pattern):
            return 'OPT_MCU_' + name
    raise ValueError(f'no TinyUSB MCU option for {mcu}')


def usb_device_macro(mcu):
    """usb_generate_config(): the STM32 device name TinyUSB's FSDEV driver tests, or None."""
    if matches(mcu, '^STM32F[13].+'):
        return f'{mcu[:9]}x{mcu[10:21]}'
    return f'{mcu[:9]}xx' if matches(mcu, '^STM32L4.+') else None


def usb_isr(mcu):
    """usb_generate_isr_source() and _header(): (handler, attribute of its definition)"""
    if matches(mcu, '^STM32.+'):
        return next((name for p, name in STM32_ISR if matches(mcu, p)), 'IRQHandlerUndefined'), ''
    if matches(mcu, '^TM4C12[39].+') or matches(mcu, '^MK.+'):
        return 'USB0_IRQHandler', ''
    if matches(mcu, '^GD32VF103.+$'):
        return 'USB_IRQn_handler', ''
    if matches(mcu, '^PIC32MZ.+$'):
        return 'USB_IRQn_handler', '__attribute__((interrupt(IPL2AUTO), vector(_USB_VECTOR)))'
    if matches(mcu, '^PIC32MX.+$'):
        return 'USB_IRQn_handler', '__attribute__((interrupt(IPL5AUTO), vector(_USB_1_VECTOR)))'
    if matches(mcu, '^(ds)?PIC(24|33).+$'):
        return '_USB1Interrupt', '__attribute__((interrupt, auto_psv))'
    return 'IRQHandlerUndefined', ''


def usb_hw_folder(mcu):
    """usb_set_init_sequence(): folder of usb_hw.h in USB_HW_DIR."""
    folder = 'unimplemented'
    if matches(mcu, '^STM32.+'):
        number = next((n for p, n in STM32_USB_HW if matches(mcu, p)), None)
        folder = f'arm/st/implementation_{number}' if number else folder
    elif matches(mcu, '^TM4C123.+'):
        # The brackets are CMake's: the alternatives are GH6ZRB, ZXR..., PGE... and 7H6PGE at the end.
        if matches(mcu, '^TM4C123(GH6(ZRB)|(ZXR)|(PGE))|(7H6PGE)$'):
            folder = 'arm/ti/implementation_3'
        elif matches(mcu, '^TM4C123[23].+[356]PM$|^TM4C123[67FG].+[56]PM$'):
            folder = 'arm/ti/implementation_4'
        else:
            folder = 'arm/ti/implementation_2'
    elif matches(mcu, '^TM4C129.+'):
        folder = 'arm/ti/implementation_1'
    elif matches(mcu, '^MK.+'):
        folder = 'arm/nxp/implementation_1'
    elif matches(mcu, '^GD32VF103.+$'):
        folder = 'riscv/gigadevice'
    elif matches(mcu, PIC24_WITH_USB):
        folder = 'microchip/pic16/implementation_1'
    elif matches(mcu, r'^PIC32MZ.+EF[EFGKHM][01][046][04]$'):
        folder = 'microchip/pic32/implementation_1'
    elif matches(mcu, r'^PIC32MX([5-79].+|2[12357].+[0-9][BDHL]|4[2-7].+[HL])$'):
        folder = 'microchip/pic32/implementation_2'
    return folder


def usb_pic32mx460_driver(mcu):
    """usb_get_device_lib_files(): TinyUSB has two drivers for PIC32MX."""
    return matches(mcu, '^PIC32MX4[246].+')


def usb_hxtal_hz(card):
    """hw_usb defines the MCU card's name, and GD32VF103's usb_hw.h tests it: this card has a 25 MHz crystal."""
    return 25000000 if card == 'MCU_CARD_FOR_RISC_V' else 0


def has_eth(mcu):
    """check_eth_components()"""
    if matches(mcu, '^STM32.+$'):
        return matches(mcu, '^STM32F(107|[247][0-367][79]|7[4-6][56]).+$')
    return any(matches(mcu, p) for p in ('^TM4C129.+', '^MK(6|V58).+$', PIC32_WITH_ETH))


def eth_driver(mcu):
    """set_active_driver(): the CycloneTCP MAC driver's name."""
    for pattern, name in ETH_DRIVERS:
        if matches(mcu, pattern):
            return name
    raise ValueError(f'no Ethernet MAC driver for {mcu}')


def eth_hw_folder(mcu):
    """eth_get_files(HW): folder of hw_eth.h in HW_ETH_DIR. The board can change it (board_eth_hw_folder())."""
    for pattern, folder in (('^STM32F107.+$', 'arm/st/implementation_3'), ('^STM32F2[01]7.+', 'arm/st/implementation_2'),
                            ('^STM32.+', 'arm/st/implementation_1'), ('^MKV58.+$', 'arm/nxp/implementation_3'),
                            ('^MK6(0|4).+$', 'arm/nxp/implementation_1'), ('^MK66.+$', 'arm/nxp/implementation_2'),
                            ('^TM4C129.+$', 'arm/ti/implementation_1'), ('^PIC32MX.+$', 'pic32/implementation_1'),
                            ('^PIC32MZ.+$', 'pic32/implementation_2')):
        if matches(mcu, pattern):
            return folder
    return 'unimplemented'


def board_eth_hw_folder(board):
    """The same function: these boards wire the PHY chip differently. They have STM32F4 and STM32F7 MCUs only."""
    return 'arm/st/implementation_4' if matches(board, '^MIKROMEDIA(7|PLUS)FORSTM32(F4|F7)?') else None


def eth_stm32_family(mcu):
    """ethernet_get_device_lib_files(): which of ST's HAL copies is used: 1, 2, 4 or 7; 0 = none."""
    return int(mcu[6]) if matches(mcu, '^STM32F[1247].+$') else 0


def eth_fsl_folder(mcu):
    """ethernet_get_device_lib_include_directories(): folder of NXP's fsl_device_registers.h, or None."""
    if not matches(mcu, '^MK.+$'):
        return None
    return next((f'{ETH_CONFIG_DIR}/arm/nxp/{f}' for f in ('mkv58', 'mk60', 'mk64', 'mk65', 'mk66')
                 if matches(mcu, f'^{f.upper()}.+$')), None)


def eth_device_macro(mcu):
    """get_plds(): the device name the vendor headers test, or None."""
    if matches(mcu, '^STM32.+'):
        return mcu[:9] + ('xC' if matches(mcu, '^STM32F107.+') else 'xx')
    if matches(mcu, '^MK.+$'):
        return f'CPU_{mcu}'
    return f'PART_{mcu}' if matches(mcu, '^TM4C129.+$') else None


def eth_phy(sdk_config):
    """_MSDK_ETH_PHY_CHIP_: CycloneTCP's PHY driver for the chip on the MCU card or the board, or None."""
    chip = sdk_config.get('_MSDK_ETH_PHY_CHIP_', 'NULL')
    return None if chip == 'NULL' else chip.removeprefix('&')
