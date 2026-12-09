"""targets/avr_8bit/mikroe: common/, core/, then avr/ (Microchip AVR)."""

from .base import core_implementation_select, dispatch, matches, tft_def

ROOT = 'targets/avr_8bit/mikroe'
BASE = f'{ROOT}/avr/src'


def start(dev):
    """Every module starts with the core family check and ${MCU_NAME}."""
    fam = '__avr_8_bit__' if (matches(dev.core, 'GT64K') or matches(dev.core, 'LTE64K')) else '__family_not_supported__'
    return [fam, dev.mcu]


def adc(dev, b):
    defs = start(dev)
    mcu = dev.mcu
    if matches(mcu, '^ATXMEGA(.+)$'):
        impl = 'implementation_2/hal_ll_adc.c'
    elif matches(mcu, '^AT([^X])(.+)$'):
        impl = 'implementation_1/hal_ll_adc.c'
        if matches(mcu, '^ATMEGA(1280|2560|32U4|640)$'):
            defs.append('HAS_ADC_MUX5_BIT')
    else:
        raise ValueError('AVR ADC: MCU not supported (CMake FATAL_ERROR)')
    defs += ['HAL_LL_ADC_RESOLUTION_CMAKE=HAL_LL_ADC_RESOLUTION_10_BIT', 'MACRO_USAGE_ADC']
    b.lib('lib_hal_ll_adc', f'{BASE}/adc', defs=defs, sources=[impl])


def gpio(dev, b):
    defs = start(dev)
    impl = sub = ''
    if matches(dev.mcu, 'AT'):
        impl, sub = 'implementation_1', 'subimplementation_1'
    else:
        defs.append('__hal_ll_gpio_not_supported__')
    b.lib('lib_hal_ll_gpio', f'{BASE}/gpio', defs=defs + ['MACRO_USAGE_GPIO'],
          sources=[f'{impl}/hal_ll_gpio.c', f'{impl}/{sub}/hal_ll_gpio_port.c'])


def i2c(dev, b):
    mcu = dev.mcu
    if (matches(mcu, '^ATMEGA(32|64)9[AP]?0?[AP]?$') or matches(mcu, '^ATMEGA(32|64)[MU][12]$') or
            matches(mcu, '^ATMEGA(32|64)5[0]?(PA|A|P)?$')):
        impl = 'implementation_3/hal_ll_i2c_master.c'
    elif matches(mcu, '^ATXMEGA(.+)$'):
        impl = 'implementation_2/hal_ll_i2c_master.c'
    elif matches(mcu, '^AT([^X])(.+)$'):
        impl = 'implementation_1/hal_ll_i2c_master.c'
    else:
        raise ValueError('AVR I2C: MCU not supported (CMake FATAL_ERROR)')
    b.lib('lib_hal_ll_i2c_master', f'{BASE}/i2c', defs=start(dev) + ['MACRO_USAGE_I2C', tft_def(dev)], sources=[impl])


def one_wire(dev, b):
    b.lib('lib_hal_ll_one_wire', f'{BASE}/one_wire', defs=['MACRO_USAGE_ONE_WIRE'], sources=['hal_ll_one_wire.c'])


SPI_ATMEGA_REGS = ['HAL_LL_SPI0_CTRL_REG_ADDRESS=HAL_LL_SPI0_SPCR_REG_ADDRESS',
                   'HAL_LL_SPI0_STATUS_REG_ADDRESS=HAL_LL_SPI0_SPSR_REG_ADDRESS',
                   'HAL_LL_SPI0_DATA_REG_ADDRESS=HAL_LL_SPI0_SPDR_REG_ADDRESS',
                   'HAL_LL_SPI1_CTRL_REG_ADDRESS=HAL_LL_SPI1_SPCR_REG_ADDRESS',
                   'HAL_LL_SPI1_STATUS_REG_ADDRESS=HAL_LL_SPI1_SPSR_REG_ADDRESS',
                   'HAL_LL_SPI1_DATA_REG_ADDRESS=HAL_LL_SPI1_SPDR_REG_ADDRESS']


def spi_master(dev, b):
    defs = start(dev)
    impl = 'implementation_1'
    if matches(dev.mcu, 'ATX'):
        defs.append('__hal_ll_spi_master_subset_atxmega__')
    elif matches(dev.mcu, 'AT'):
        defs += ['__hal_ll_spi_master_subset_atmega__'] + SPI_ATMEGA_REGS
    else:
        impl = '__mcu_not_supported__'
        defs.append('__hal_ll_spi_master_subset_atmega__')
    b.lib('lib_hal_ll_spi_master', f'{BASE}/spi_master', defs=defs + ['MACRO_USAGE_SPI'],
          sources=[f'{impl}/hal_ll_spi_master.c'])


TIM_IMPL_2 = ('^ATMEGA(32|64|128)4(A|P|PA)?$', '^AT90USB(64|128)[67]$', '^ATMEGA(64|128|256)[01]$',
              '^ATMEGA(328)(A|P|PA)?$', '^ATMEGA(324|328)PB$', '^ATMEGA(32|64)M1$', '^ATMEGA(32)U[24]$',
              '^ATMEGA406$', '^ATTINY16(34|7)$')


def tim(dev, b):
    mcu = dev.mcu
    defs = start(dev)
    if matches(mcu, 'ATX'):
        impl = 'implementation_3'
    elif any(matches(mcu, p) for p in TIM_IMPL_2):
        impl = 'implementation_2'
    elif matches(mcu, 'AT'):
        impl = 'implementation_1'
    else:
        impl = '__mcu_not_supported__'
    if matches(mcu, '^ATXMEGA(16|32)E5$'):
        defs.append('__hal_ll_tim_subset_atxmega_e5_series__')
    b.lib('lib_hal_ll_tim', f'{BASE}/tim', defs=defs + ['MACRO_USAGE_TIM'], sources=[f'{impl}/hal_ll_tim.c'])


def uart(dev, b):
    defs = start(dev)
    if matches(dev.mcu, '^ATXMEGA(.+)$'):
        impl = 'implementation_2'
        defs.append('__ATXMEGA__')
    elif matches(dev.mcu, '^AT(.+)$'):
        impl = 'implementation_1'
        defs.append('__ATMEGA__')
    else:
        impl = '__mcu_not_supported__'
    # No MACRO_USAGE_UART in this CMakeLists.
    b.lib('lib_hal_ll_uart', f'{BASE}/uart', defs=defs, sources=[f'{impl}/hal_ll_uart.c'])


MODULES = {'msdk_adc': adc, 'msdk_gpio_in': gpio, 'msdk_i2c_master': i2c, 'msdk_pwm': tim,
           'msdk_spi_master': spi_master, 'msdk_uart': uart, 'msdk_onewire': one_wire}


def build(dev, b):
    mcu = dev.mcu
    b.lib('lib_hal_ll_common', f'{ROOT}/common', kind='INTERFACE',
          incs=['include', f'include/mcu_definitions/{mcu}', f'include/mcu_reg_addresses/{mcu}'])
    core_defs = ['__avr__'] if matches(mcu, 'AT') else ['__family_not_supported__']
    b.lib('lib_hal_ll_core', f'{ROOT}/core', defs=core_defs, sources=[f'src/{core_implementation_select(dev)}'])
    dispatch(dev, b, BASE, MODULES)
