"""targets/arm/mikroe/tiva (TI Tiva C): the CMakeLists.txt of each module."""

from .base import dispatch, find_cortex, matches, tft_def

BASE = 'targets/arm/mikroe/tiva/src'


def start(dev, first7=False):
    """find_cortex(), ${MCU_NAME}, optionally its first 7 characters, then the
    FPU test, which uses EQUAL (numeric) and so always adds __cortex_not_supported__."""
    defs = find_cortex(dev) + [dev.mcu]
    if first7:
        defs.append(dev.mcu[:7])
    return defs + ['__cortex_not_supported__']


def adc(dev, b):
    b.lib('lib_hal_ll_adc', f'{BASE}/adc',
          defs=start(dev) + ['MACRO_USAGE_ADC', 'HAL_LL_ADC_RESOLUTION_CMAKE=HAL_LL_ADC_RESOLUTION_12_BIT'],
          sources=['implementation_1/hal_ll_adc.c'], incs=['../../include/adc/hal_ll_adc_pin_map/implementation_1'])


def can(dev, b):
    # No FPU test and no MACRO_USAGE_CAN in this CMakeLists.
    b.lib('lib_hal_ll_can', f'{BASE}/can', defs=find_cortex(dev) + [dev.mcu],
          sources=['implementation_1/hal_ll_can.c'], incs=['../../include/can/hal_ll_can_pin_map'])


def dma(dev, b):
    b.lib('lib_hal_ll_dma', f'{BASE}/dma', defs=start(dev) + ['MACRO_USAGE_DMA'],
          sources=['implementation_1/hal_ll_dma.c'])


def gpio(dev, b):
    b.lib('lib_hal_ll_gpio', f'{BASE}/gpio', defs=start(dev, first7=True) + ['MACRO_USAGE_GPIO'],
          sources=['hal_ll_gpio.c', 'implementation_1/hal_ll_gpio_port.c'])


def i2c(dev, b):
    b.lib('lib_hal_ll_i2c_master', f'{BASE}/i2c', defs=start(dev) + ['MACRO_USAGE_I2C', tft_def(dev)],
          sources=['implementation_1/hal_ll_i2c_master.c'],
          incs=['../../include/i2c/hal_ll_i2c_pin_map/implementation_1'])


def one_wire(dev, b):
    b.lib('lib_hal_ll_one_wire', f'{BASE}/one_wire', defs=['MACRO_USAGE_ONE_WIRE'], sources=['hal_ll_one_wire.c'])


def rtc(dev, b):
    impl = ''
    if matches(dev.mcu, 'TM4C129.+'):
        impl = 'implementation_1/hal_ll_rtc.c'
    elif matches(dev.mcu, 'TM4C123[137BG].+'):
        impl = 'implementation_2/hal_ll_rtc.c'
    b.lib('lib_hal_ll_rtc', f'{BASE}/rtc', defs=['MACRO_USAGE_RTC'], sources=[impl])


def spi_master(dev, b):
    b.lib('lib_hal_ll_spi_master', f'{BASE}/spi_master', defs=start(dev, first7=True) + ['MACRO_USAGE_SPI'],
          sources=['implementation_1/hal_ll_spi_master.c'],
          incs=['../../include/spi_master/hal_ll_spi_master_pin_map/implementation_1'])


def tim(dev, b):
    b.lib('lib_hal_ll_tim', f'{BASE}/tim', defs=start(dev, first7=True) + ['MACRO_USAGE_TIM'],
          sources=['implementation_1/hal_ll_tim.c'], incs=['../../include/tim/hal_ll_tim_pin_map/implementation_1'])


def uart(dev, b):
    b.lib('lib_hal_ll_uart', f'{BASE}/uart', defs=start(dev) + ['MACRO_USAGE_UART'],
          sources=['implementation_1/hal_ll_uart.c'], incs=['../../include/uart/hal_ll_uart_pin_map/implementation_1'])


def build(dev, b):
    dispatch(dev, b, BASE, {'msdk_adc': adc, 'msdk_gpio_in': gpio, 'msdk_i2c_master': i2c, 'msdk_pwm': tim,
                            'msdk_spi_master': spi_master, 'msdk_uart': uart, 'msdk_onewire': one_wire,
                            'msdk_can': can, 'msdk_dma': dma, 'msdk_rtc': rtc})
