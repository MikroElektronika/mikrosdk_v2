"""USB and Ethernet values of an MCU.

Ports of the MCU name tests in cmake/usbUtils.cmake and cmake/ethUtils.cmake
that decide what CMake writes into tusb_config.h, usb_isr_routines.c/.h and
eth_driver.h, in the same order. check_generated.py proves them against CMake.

Which sources of TinyUSB and CycloneTCP are built is not here (Phase 5).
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

MAC_DRIVER_DIR = 'thirdparty/ethernet/cyclonetcp/lib/cyclone_tcp/drivers/mac'

# set_active_driver(): MCU -> CycloneTCP MAC driver, first match wins.
ETH_DRIVERS = (
    ('^STM32F4.+$', 'stm32f4xx'), ('^STM32F7.+$', 'stm32f7xx'), ('^STM32F1.+$', 'stm32f1xx'),
    ('^STM32F2.+$', 'stm32f2xx'), ('^TM4C129.+$', 'tm4c129'), ('^MKV58.+$', 'mkv5x'), ('^MK6.+$', 'mk6x'),
    ('^PIC32MX.+$', 'pic32mx'), ('^PIC32MZ.+$', 'pic32mz'),
)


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
