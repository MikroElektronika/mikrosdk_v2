"""targets/arm/mikroe/sam (Microchip SAM): the CMakeLists.txt of each module."""

from .base import dispatch, find_cortex, matches, tft_def

BASE = 'targets/arm/mikroe/sam/src'
SAM7 = '^ATSAM[ESV]7.+'


def variant(dev):
    """Every SAM module folder picks implementations/implementation_1 for SAM E7/S7/V7
    (all supported parts); otherwise the variant folder is empty."""
    return 'implementations/implementation_1' if matches(dev.mcu, SAM7) else ''


def module(dev, b, lib, folder, source, pin_map_dir, defs):
    v = variant(dev)
    incs = [f'../../include/{pin_map_dir}/{v}'] if pin_map_dir else []
    b.lib(lib, f'{BASE}/{folder}', defs=defs, sources=[f'{v}/{source}'], incs=incs)


def adc(dev, b):
    module(dev, b, 'lib_hal_ll_adc', 'adc', 'hal_ll_adc.c', 'adc/hal_ll_adc_pin_map',
           find_cortex(dev) + [dev.mcu, 'MACRO_USAGE_ADC', 'HAL_LL_ADC_RESOLUTION_CMAKE=HAL_LL_ADC_RESOLUTION_12_BIT'])


def gpio(dev, b):
    v = variant(dev)
    b.lib('lib_hal_ll_gpio', f'{BASE}/gpio', defs=find_cortex(dev) + [dev.mcu, 'MACRO_USAGE_GPIO'],
          sources=['hal_ll_gpio.c', f'{v}/hal_ll_gpio_port.c'])


def i2c(dev, b):
    module(dev, b, 'lib_hal_ll_i2c_master', 'i2c', 'hal_ll_i2c_master.c', 'i2c/hal_ll_i2c_pin_map',
           find_cortex(dev) + [dev.mcu, 'MACRO_USAGE_I2C', tft_def(dev)])


def one_wire(dev, b):
    module(dev, b, 'lib_hal_ll_one_wire', 'one_wire', 'hal_ll_one_wire.c', None, [dev.mcu, 'MACRO_USAGE_ONE_WIRE'])


def spi_master(dev, b):
    defs = find_cortex(dev) + [dev.mcu, 'MACRO_USAGE_SPI']
    # string(SUBSTRING ${MCU_NAME} 8 10 ...) and the regex "J[19|2[01]" exactly as written.
    if matches(dev.mcu, SAM7) and matches(dev.mcu[8:18], r'J[19|2\[01]'):
        defs.append('QSPI_SPI')
    module(dev, b, 'lib_hal_ll_spi_master', 'spi_master', 'hal_ll_spi_master.c',
           'spi_master/hal_ll_spi_master_pin_map', defs)


def tim(dev, b):
    module(dev, b, 'lib_hal_ll_tim', 'tim', 'hal_ll_tim.c', 'tim/hal_ll_tim_pin_map',
           find_cortex(dev) + [dev.mcu, 'MACRO_USAGE_TIM'])


def uart(dev, b):
    module(dev, b, 'lib_hal_ll_uart', 'uart', 'hal_ll_uart.c', 'uart/hal_ll_uart_pin_map',
           find_cortex(dev) + [dev.mcu, 'MACRO_USAGE_UART'])


def build(dev, b):
    dispatch(dev, b, BASE, {'msdk_adc': adc, 'msdk_gpio_in': gpio, 'msdk_i2c_master': i2c, 'msdk_pwm': tim,
                            'msdk_spi_master': spi_master, 'msdk_uart': uart, 'msdk_onewire': one_wire})
