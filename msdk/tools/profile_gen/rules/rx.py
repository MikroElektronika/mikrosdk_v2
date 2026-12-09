"""targets/rx/mikroe: common/, core/, then renesas/ (Renesas RX)."""

from .base import core_implementation_select, dispatch, matches, tft_def

ROOT = 'targets/rx/mikroe'
BASE = f'{ROOT}/renesas/src'


def family_names(dev):
    """configure_family_name() in renesas/src/hal_ll/CMakeLists.txt (same as Renesas RA)."""
    mcu = dev.mcu
    return [mcu, 'R' + mcu[3:5], 'R' + mcu[3:7], mcu[:7]]


def periph(folder, lib, source, usage, extra_sources=(), extra=()):
    def fn(dev, b):
        defs = family_names(dev) + ([usage] if usage else []) + [e(dev) if callable(e) else e for e in extra]
        b.lib(lib, f'{BASE}/{folder}', defs=defs, sources=[f'implementation_1/{source}', *extra_sources],
              incs=[f'../../include/{folder}/hal_ll_{folder}_pin_map/implementation_1'])
    return fn


def gpio(dev, b):
    b.lib('lib_hal_ll_gpio', f'{BASE}/gpio', defs=family_names(dev) + ['MACRO_USAGE_GPIO'],
          sources=['hal_ll_gpio.c', 'implementation_1/hal_ll_gpio_port.c'])


def one_wire(dev, b):
    b.lib('lib_hal_ll_one_wire', f'{BASE}/one_wire', defs=['MACRO_USAGE_ONE_WIRE'], sources=['hal_ll_one_wire.c'])


SCI = '../sci/implementation_1/hal_ll_sci.c'
MODULES = {
    'msdk_adc': periph('adc', 'lib_hal_ll_adc', 'hal_ll_adc.c', 'MACRO_USAGE_ADC',
                       extra=['HAL_LL_ADC_RESOLUTION_CMAKE=HAL_LL_ADC_RESOLUTION_12_BIT']),
    'msdk_gpio_in': gpio,
    # I2C and UART define no MACRO_USAGE_* here.
    'msdk_i2c_master': periph('i2c', 'lib_hal_ll_i2c_master', 'hal_ll_i2c_master.c', None,
                              extra_sources=[SCI, '../i3c/implementation_1/hal_ll_i3c.c'], extra=[tft_def]),
    'msdk_pwm': periph('tim', 'lib_hal_ll_tim', 'hal_ll_tim.c', 'MACRO_USAGE_TIM'),
    'msdk_spi_master': periph('spi_master', 'lib_hal_ll_spi_master', 'hal_ll_spi_master.c', 'MACRO_USAGE_SPI',
                              extra_sources=[SCI]),
    'msdk_uart': periph('uart', 'lib_hal_ll_uart', 'hal_ll_uart.c', None, extra_sources=[SCI]),
    'msdk_onewire': one_wire,
}


def build(dev, b):
    mcu = dev.mcu
    if not matches(mcu, '(^R5(.+)$)'):
        raise NotImplementedError('rx/__implementation_error__')
    arch_macro = vendor_macro = None
    if matches(mcu, '(^R5.+$)'):
        arch_macro, vendor_macro = 'RX', 'RENESAS'
    b.lib('lib_hal_ll_common', f'{ROOT}/common', kind='INTERFACE', defs=[arch_macro, vendor_macro],
          incs=['include', f'include/mcu_definitions/{vendor_macro}/{mcu}',
                f'include/mcu_reg_addresses/{vendor_macro}/{mcu}'])
    b.lib('lib_hal_ll_core', f'{ROOT}/core', defs=['renesas', mcu[:9], '__core_rx__'],
          sources=[f'src/{core_implementation_select(dev)}', 'src/renesas/rx/hal_ll_core_port.c'])
    dispatch(dev, b, BASE, MODULES)
