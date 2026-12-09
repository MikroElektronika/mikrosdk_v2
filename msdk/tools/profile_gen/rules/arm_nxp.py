"""targets/arm/mikroe/nxp (NXP Kinetis): the CMakeLists.txt of each module."""

from .base import find_cortex, matches, set_module_support, tft_def

BASE = 'targets/arm/mikroe/nxp/src'


def start(dev, chips=False):
    """find_cortex() (replaces the list), ${MCU_NAME}, its first 4 characters,
    then the RCC variant. The CAN CMakeLists also adds __MKX_CHIPS__ for MK2/5/6/8."""
    mcu = dev.mcu
    defs = find_cortex(dev) + [mcu, mcu[:4]]
    if matches(mcu, '^MKV4[246]F(.+)$'):
        defs.append('__MKV4X_RCC__')
    elif matches(mcu, '^MKV5[68]F(.+)$'):
        defs.append('__MKV5X_RCC__')
    elif matches(mcu, '^MK[2568](.+)$'):
        defs.append('__MKX_RCC__')
        if chips:
            defs.append('__MKX_CHIPS__')
    return defs


def rcc_clock_output(dev):
    return ['HAL_LL_RCC_CLOCK_OUTPUT'] if matches(dev.mcu, '^MKV(.+)$') else []


def adc(dev, b):
    defs = start(dev) + ['MACRO_USAGE_ADC', 'HAL_LL_ADC_RESOLUTION_CMAKE=HAL_LL_ADC_RESOLUTION_12_BIT']
    if matches(dev.mcu, '^MKV5(.+)$'):
        defs.append('MKV5xHSADC')
        impl = 'implementation_2/hal_ll_adc.c'
    else:
        impl = 'implementation_1/hal_ll_adc.c'
    if matches(dev.mcu, '^MK22(.+)$'):
        defs.append('MK22')
    b.lib('lib_hal_ll_adc', f'{BASE}/adc', defs=defs, sources=[impl],
          incs=['../../include/adc/hal_ll_adc_pin_map'])


def can(dev, b):
    defs = start(dev, chips=True)
    impl = pin_map = ''
    if matches(dev.mcu, r'(^MK(V(4|5[68]F[15][1M][02]VL)|6(4F(N1M0V|X5)|0D(N[25][15][26]V[LM][DQ]|'
                        r'X256V[LM][QD])|6)).+$)'):
        impl, pin_map = 'implementation_1/hal_ll_can.c', 'hal_ll_can_pin_map'
    # This CMakeLists never adds MACRO_USAGE_CAN.
    b.lib('lib_hal_ll_can', f'{BASE}/can', defs=defs + rcc_clock_output(dev),
          sources=[impl], incs=[f'../../include/can/{pin_map}'])


def dma(dev, b):
    b.lib('lib_hal_ll_dma', f'{BASE}/dma', defs=start(dev) + ['MACRO_USAGE_DMA'],
          sources=['implementation_1/hal_ll_dma.c'])


def gpio(dev, b):
    b.lib('lib_hal_ll_gpio', f'{BASE}/gpio', defs=start(dev) + ['MACRO_USAGE_GPIO'],
          sources=['hal_ll_gpio.c', 'implementation_1/hal_ll_gpio_port.c'])


def i2c(dev, b):
    defs = start(dev) + ['MACRO_USAGE_I2C'] + rcc_clock_output(dev)
    if matches(dev.mcu, '^MK([V]|6[456])(.+)$'):
        defs.append('I2C_MASTER_CHIP_SELECT')
    if matches(dev.mcu, '^MK64(.+)$'):
        defs.append('I2C_MASTER_CHIP_SELECT_MK64')
    defs.append(tft_def(dev))
    b.lib('lib_hal_ll_i2c_master', f'{BASE}/i2c', defs=defs, sources=['implementation_1/hal_ll_i2c_master.c'],
          incs=['../../include/i2c/hal_ll_i2c_pin_map'])


def one_wire(dev, b):
    b.lib('lib_hal_ll_one_wire', f'{BASE}/one_wire', defs=['MACRO_USAGE_ONE_WIRE'], sources=['hal_ll_one_wire.c'])


def rtc(dev, b):
    # target_compile_definitions() gets the header name 'hal_ll_rtc.h' instead of
    # the definition list, so MACRO_USAGE_RTC is never defined.
    b.lib('lib_hal_ll_rtc', f'{BASE}/rtc', defs=['hal_ll_rtc.h'], sources=['implementation_1/hal_ll_rtc.c'])


def spi_master(dev, b):
    b.lib('lib_hal_ll_spi_master', f'{BASE}/spi_master',
          defs=start(dev) + ['MACRO_USAGE_SPI'] + rcc_clock_output(dev),
          sources=['implementation_1/hal_ll_spi_master.c'], incs=['../../include/spi_master/hal_ll_spi_master_pin_map'])


def tim(dev, b):
    defs = start(dev) + ['MACRO_USAGE_TIM']
    if matches(dev.mcu, '^MKV(.+)$'):
        defs += ['HAL_LL_RCC_CLOCK_OUTPUT', '__mkv__']
    elif matches(dev.mcu, '^MK[2456](.+)$'):
        defs.append('__mk__')
    b.lib('lib_hal_ll_tim', f'{BASE}/tim', defs=defs, sources=['implementation_1/hal_ll_tim.c'],
          incs=['../../include/tim/hal_ll_tim_pin_map'])


def uart(dev, b):
    defs = start(dev) + ['MACRO_USAGE_UART'] + rcc_clock_output(dev)
    if matches(dev.mcu, '^MK([V]|6[456])(.+)$'):
        defs.append('UART_STOP_BIT_NUMBER_SELECT')
    if matches(dev.mcu, '^MK8[02]FN256...15$'):
        defs.append('MK8xLPUART')
        impl = 'implementation_2/hal_ll_uart.c'
    else:
        impl = 'implementation_1/hal_ll_uart.c'
    b.lib('lib_hal_ll_uart', f'{BASE}/uart', defs=defs, sources=[impl],
          incs=['../../include/uart/hal_ll_uart_pin_map'])


MODULES = (('msdk_adc', adc), ('msdk_gpio_in', gpio), ('msdk_i2c_master', i2c), ('msdk_pwm', tim),
           ('msdk_spi_master', spi_master), ('msdk_uart', uart), ('msdk_onewire', one_wire),
           ('msdk_can', can), ('msdk_dma', dma), ('msdk_rtc', rtc))


def build(dev, b):
    b.lib('lib_hal_ll', BASE + '/hal_ll', kind='INTERFACE')
    mods = set_module_support(dev)
    for module, fn in MODULES:
        if module in mods:
            fn(dev, b)
