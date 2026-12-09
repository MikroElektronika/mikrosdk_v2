"""targets/arm/mikroe/nuvoton and targets/arm/mikroe/adi: vendors with one
implementation per module. Their CMakeLists differ only in which modules add
the first 7 characters of the MCU name, and in the core of the FPU test
(EQUAL, numeric, so it always adds __cortex_not_supported__)."""

from .base import dispatch, find_cortex, tft_def

# vendor: modules that append the first 7 characters of ${MCU_NAME}
FIRST7 = {
    'nuvoton': {'gpio', 'spi_master', 'tim'},
    'adi': {'adc', 'gpio', 'i2c', 'spi_master', 'tim', 'uart'},
}


def make(vendor):
    base = f'targets/arm/mikroe/{vendor}/src'

    def start(dev, folder):
        defs = find_cortex(dev) + [dev.mcu]
        if folder in FIRST7[vendor]:
            defs.append(dev.mcu[:7])
        return defs + ['__cortex_not_supported__']

    def periph(folder, lib, usage, source, extra=()):
        def fn(dev, b):
            defs = start(dev, folder) + [usage] + [e(dev) if callable(e) else e for e in extra]
            b.lib(lib, f'{base}/{folder}', defs=defs, sources=[f'implementation_1/{source}'],
                  incs=[f'../../include/{folder}/hal_ll_{folder}_pin_map/implementation_1'])
        return fn

    def gpio(dev, b):
        b.lib('lib_hal_ll_gpio', f'{base}/gpio', defs=start(dev, 'gpio') + ['MACRO_USAGE_GPIO'],
              sources=['hal_ll_gpio.c', 'implementation_1/hal_ll_gpio_port.c'])

    def one_wire(dev, b):
        b.lib('lib_hal_ll_one_wire', f'{base}/one_wire', defs=['MACRO_USAGE_ONE_WIRE'], sources=['hal_ll_one_wire.c'])

    modules = {
        'msdk_adc': periph('adc', 'lib_hal_ll_adc', 'MACRO_USAGE_ADC', 'hal_ll_adc.c',
                           ['HAL_LL_ADC_RESOLUTION_CMAKE=HAL_LL_ADC_RESOLUTION_12_BIT']),
        'msdk_gpio_in': gpio,
        'msdk_i2c_master': periph('i2c', 'lib_hal_ll_i2c_master', 'MACRO_USAGE_I2C', 'hal_ll_i2c_master.c',
                                  [tft_def]),
        'msdk_pwm': periph('tim', 'lib_hal_ll_tim', 'MACRO_USAGE_TIM', 'hal_ll_tim.c'),
        'msdk_spi_master': periph('spi_master', 'lib_hal_ll_spi_master', 'MACRO_USAGE_SPI', 'hal_ll_spi_master.c'),
        'msdk_uart': periph('uart', 'lib_hal_ll_uart', 'MACRO_USAGE_UART', 'hal_ll_uart.c'),
        'msdk_onewire': one_wire,
    }

    def build(dev, b):
        dispatch(dev, b, base, modules)
    return build


nuvoton = make('nuvoton')
adi = make('adi')
