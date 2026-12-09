"""targets/arm/mikroe/stm32: the CMakeLists.txt of each module."""

from .base import find_mcu_header_path, matches, set_module_support, tft_def

BASE = 'targets/arm/mikroe/stm32/src'


def start(dev):
    """find_cortex(), (${MCU_NAME},) then find_mcu_header_path(). Both helpers
    REPLACE the list instead of appending to it, so only the family names
    of find_mcu_header_path() survive; what came before is lost."""
    names, first7 = find_mcu_header_path(dev)
    return list(names), first7


def any_of(text, *patterns):
    return any(matches(text, p) for p in patterns)


def adc(dev, b):
    defs, f7 = start(dev)
    defs += ['MACRO_USAGE_ADC', 'HAL_LL_ADC_RESOLUTION_CMAKE=HAL_LL_ADC_RESOLUTION_12_BIT']
    f8 = dev.mcu[:8]
    impl = pin_map = ''
    if any_of(f7, 'STM32F2', 'STM32F4', 'STM32F7'):
        impl, pin_map = 'implementation_1/subimplementation_1', 'implementation_1/subimplementation_1'
    elif matches(f7, 'STM32L4'):
        impl, pin_map = 'implementation_1/subimplementation_2', 'implementation_1/subimplementation_2'
    elif matches(f7, 'STM32F1') or matches(f8, 'STM32F37'):
        impl, pin_map = 'implementation_4/subimplementation_1', 'implementation_4/subimplementation_1'
    elif matches(f7, 'STM32F3'):
        impl, pin_map = 'implementation_1/subimplementation_3', 'implementation_1/subimplementation_3'
    elif matches(f7, 'STM32H7'):
        impl, pin_map = 'implementation_2', 'implementation_2'
    elif any_of(f7, 'STM32F0', 'STM32L0'):
        impl, pin_map = 'implementation_3/subimplementation_1', 'implementation_3/subimplementation_1'
    elif matches(f7, 'STM32G0'):
        impl, pin_map = 'implementation_3/subimplementation_2', 'implementation_3/subimplementation_2'
    elif matches(f7, 'STM32L1'):
        impl, pin_map = 'implementation_4/subimplementation_2', 'implementation_4/subimplementation_2'
    b.lib('lib_hal_ll_adc', f'{BASE}/adc', defs=defs,
          sources=[f'{impl}/hal_ll_adc.c' if impl else ''],
          incs=[f'../../include/adc/hal_ll_adc_pin_map/{pin_map}' if pin_map else '../../include/adc/'])


def can(dev, b):
    defs, _ = start(dev)
    impl = pin_map = ''
    if matches(dev.mcu, r'(^STM32(F(0([47](2|8G)|9[18])|10[357]|2[01]|3[023579][2-9]|4[0-467][2-9]|7[2-7])|L4).+$)'):
        impl, pin_map = 'implementation_1/hal_ll_can.c', 'hal_ll_can_pin_map'
    b.lib('lib_hal_ll_can', f'{BASE}/can', defs=defs + ['MACRO_USAGE_CAN'], sources=[impl],
          incs=[f'../../include/can/{pin_map}'])


def dma(dev, b):
    defs, _ = start(dev)
    impl = 'implementation_1/hal_ll_dma.c' if matches(dev.mcu, '^STM32F[247].+') else 'implementation_2/hal_ll_dma.c'
    if matches(dev.mcu, '^STM32F0.0.+$') or matches(dev.mcu, '^STM32L0.+$'):
        defs.append('IMPL_2')
    elif matches(dev.mcu, '^STM32L4[RS].+$') or matches(dev.mcu, '^STM32[GH].+$'):
        defs.append('IMPL_3')
    b.lib('lib_hal_ll_dma', f'{BASE}/dma', defs=defs + ['MACRO_USAGE_DMA'], sources=[impl])


def gpio(dev, b):
    # find_cortex, ${MCU_NAME} and MACRO_USAGE_GPIO are appended first, then
    # find_mcu_header_path() replaces the list: none of the three survives.
    defs, f7 = start(dev)
    if matches(f7, 'STM32F1'):
        defs.append('__hal_ll_gpio_subset_2__')
        impl = 'implementation_2/hal_ll_gpio_port.c'
    else:
        defs.append('__hal_ll_gpio_subset_1__')
        impl = 'implementation_1/hal_ll_gpio_port.c'
    b.lib('lib_hal_ll_gpio', f'{BASE}/gpio', defs=defs, sources=['hal_ll_gpio.c', impl])


def i2c(dev, b):
    defs, f7 = start(dev)
    defs.append('MACRO_USAGE_I2C')
    if any_of(f7, 'STM32F1', 'STM32L1', 'STM32F2', 'STM32F4'):
        impl, pin_map = 'implementation_1', 'implementation_1'
    else:
        impl, pin_map = 'implementation_2', 'implementation_2'
    if matches(dev.mcu, '(^STM32F10[13](.+)$)'):
        defs.append('__STM32F101_103_ERRATA__')
    defs.append(tft_def(dev))
    b.lib('lib_hal_ll_i2c_master', f'{BASE}/i2c', defs=defs, sources=[f'{impl}/hal_ll_i2c_master.c'],
          incs=[f'../../include/i2c/hal_ll_i2c_pin_map/{pin_map}'])


def one_wire(dev, b):
    b.lib('lib_hal_ll_one_wire', f'{BASE}/one_wire', defs=['MACRO_USAGE_ONE_WIRE'], sources=['hal_ll_one_wire.c'])


def rtc(dev, b):
    # MACRO_USAGE_RTC is appended first, then find_mcu_header_path() replaces the list.
    defs, f7 = start(dev)
    mcu = dev.mcu
    impl = ''
    if matches(f7, 'STM32F7'):
        impl = 'implementation_1'
    elif matches(mcu, 'STM32F[02-4].+'):
        impl = 'implementation_2'
    elif matches(mcu, 'STM32F1.+'):
        impl = 'implementation_3'
    elif matches(mcu, 'STM32L4.+'):
        impl = 'implementation_4'
    elif matches(mcu, 'STM32L1.+'):
        impl = 'implementation_5'
    elif matches(mcu, 'STM32G0.+'):
        impl = 'implementation_6'
    elif matches(mcu, 'STM32H7.+'):
        impl = 'implementation_7'
    elif matches(mcu, 'STM32L0.[1-3]'):
        impl = 'implementation_8'
    b.lib('lib_hal_ll_rtc', f'{BASE}/rtc', defs=defs, sources=[f'{impl}/hal_ll_rtc.c' if impl else ''])


def spi_master(dev, b):
    defs, f7 = start(dev)
    impl = 'implementation_2' if matches(f7, 'STM32H7') else 'implementation_1'
    b.lib('lib_hal_ll_spi_master', f'{BASE}/spi_master', defs=defs + ['MACRO_USAGE_SPI'],
          sources=[f'{impl}/hal_ll_spi_master.c'], incs=[f'../../include/spi_master/hal_ll_spi_master_pin_map/{impl}'])


def tim(dev, b):
    defs, f7 = start(dev)
    impl = 'implementation_1' if any_of(f7, 'STM32L1', 'STM32F2', 'STM32F4', 'STM32F7', 'STM32H7') \
        else 'implementation_2'
    b.lib('lib_hal_ll_tim', f'{BASE}/tim', defs=defs + ['MACRO_USAGE_TIM'], sources=[f'{impl}/hal_ll_tim.c'],
          incs=[f'../../include/tim/hal_ll_tim_pin_map/{impl}'])


def uart(dev, b):
    defs, f7 = start(dev)
    impl = 'implementation_1' if any_of(f7, 'STM32F1', 'STM32L1', 'STM32F2', 'STM32F4') else 'implementation_2'
    b.lib('lib_hal_ll_uart', f'{BASE}/uart', defs=defs + ['MACRO_USAGE_UART'], sources=[f'{impl}/hal_ll_uart.c'],
          incs=[f'../../include/uart/hal_ll_uart_pin_map/{impl}'])


MODULES = (('msdk_adc', adc), ('msdk_gpio_in', gpio), ('msdk_i2c_master', i2c), ('msdk_pwm', tim),
           ('msdk_spi_master', spi_master), ('msdk_uart', uart), ('msdk_onewire', one_wire),
           ('msdk_can', can), ('msdk_dma', dma), ('msdk_rtc', rtc))


def build(dev, b):
    b.lib('lib_hal_ll', BASE + '/hal_ll', kind='INTERFACE')
    mods = set_module_support(dev)
    for module, fn in MODULES:
        if module in mods:
            fn(dev, b)
