"""targets/arm/mikroe/toshiba (Toshiba TXZ): the CMakeLists.txt of each module."""

from .base import dispatch, find_cortex, matches, tft_def

BASE = 'targets/arm/mikroe/toshiba/src'


def start(dev):
    """find_cortex(), ${MCU_NAME}, its first 6 characters, and the FPU test
    (EQUAL, numeric, so always __cortex_not_supported__)."""
    return find_cortex(dev) + [dev.mcu, dev.mcu[:6], '__cortex_not_supported__']


def simple(dev, b, lib, folder, usage, impl='implementation_1', pin_map=True, extra=()):
    incs = [f'../../include/{folder}/hal_ll_{folder}_pin_map/implementation_1'] if pin_map else []
    b.lib(lib, f'{BASE}/{folder}', defs=start(dev) + [usage] + list(extra),
          sources=[f'{impl}/hal_ll_{folder}.c'], incs=incs)


def adc(dev, b):
    simple(dev, b, 'lib_hal_ll_adc', 'adc', 'MACRO_USAGE_ADC',
           extra=['HAL_LL_ADC_RESOLUTION_CMAKE=HAL_LL_ADC_RESOLUTION_12_BIT'])


def gpio(dev, b):
    b.lib('lib_hal_ll_gpio', f'{BASE}/gpio', defs=start(dev) + ['MACRO_USAGE_GPIO'],
          sources=['hal_ll_gpio.c', 'implementation_1/hal_ll_gpio_port.c'])


def i2c(dev, b):
    impl = 'implementation_1' if matches(dev.mcu[:6], 'TMPM4K') else 'implementation_2'
    b.lib('lib_hal_ll_i2c_master', f'{BASE}/i2c', defs=start(dev) + ['MACRO_USAGE_I2C', tft_def(dev)],
          sources=[f'{impl}/hal_ll_i2c_master.c'], incs=['../../include/i2c/hal_ll_i2c_pin_map/implementation_1'])


def one_wire(dev, b):
    b.lib('lib_hal_ll_one_wire', f'{BASE}/one_wire', defs=['MACRO_USAGE_ONE_WIRE'], sources=['hal_ll_one_wire.c'])


def spi_master(dev, b):
    b.lib('lib_hal_ll_spi_master', f'{BASE}/spi_master', defs=start(dev) + ['MACRO_USAGE_SPI'],
          sources=['implementation_1/hal_ll_spi_master.c'],
          incs=['../../include/spi_master/hal_ll_spi_master_pin_map/implementation_1'])


def tim(dev, b):
    simple(dev, b, 'lib_hal_ll_tim', 'tim', 'MACRO_USAGE_TIM')


def uart(dev, b):
    simple(dev, b, 'lib_hal_ll_uart', 'uart', 'MACRO_USAGE_UART')


def build(dev, b):
    dispatch(dev, b, BASE, {'msdk_adc': adc, 'msdk_gpio_in': gpio, 'msdk_i2c_master': i2c, 'msdk_pwm': tim,
                            'msdk_spi_master': spi_master, 'msdk_uart': uart, 'msdk_onewire': one_wire})
