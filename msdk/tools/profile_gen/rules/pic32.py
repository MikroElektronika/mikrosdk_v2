"""targets/pic_32bit/mikroe: pic32/ (modules, then pps), common/, core/, errata/."""

from .base import core_implementation_select, dispatch, matches, tft_def

ROOT = 'targets/pic_32bit/mikroe'
BASE = f'{ROOT}/pic32/src'

ALL = r'(^PIC32MX[1-7][1-79][045]F(512|256|128|064|032|016)[HLBCD]B?$|^PIC32MZ(0512|1024|2048)E[FC][FEHMGK](064|100|124|144)$)'
PMD = (r'(^PIC32MX([12][0-9]{2}|330|350|370|430|450|470|530|550|570)F(512|256|128|064|032|016)[HLBCD]B?$|'
       r'^PIC32MZ(0512|1024|2048)E[FC][FEHMGK](064|100|124|144)$)')
PPS_MX = r'((^PIC32MX([12][0-9]{2}|330|350|370|430|450|470|530|550|570)F(512|256|128|064|032|016)[HLBCD]B?)$)'


def family(mcu):
    """The family names most module CMakeLists start with."""
    return [mcu, mcu[:5] + 'xx', mcu[:7] + 'xx', mcu[:8] + 'xx', mcu[:10] + 'xx']


def start(dev, extra=()):
    if matches(dev.mcu, 'PIC32'):
        return family(dev.mcu) + list(extra) + ['__pic32__']
    return ['__family_not_supported__']


def pmd(dev):
    return ['HAL_LL_PERIPHERAL_MODULE_DISABLE'] if matches(dev.mcu, PMD) else []


def adc(dev, b):
    mcu = dev.mcu
    defs = start(dev)
    if matches(mcu[:7], 'PIC32MX'):
        defs.append('HAL_LL_ADC_RESOLUTION_CMAKE=HAL_LL_ADC_RESOLUTION_10_BIT')
    elif matches(mcu[:7], 'PIC32MZ'):
        defs.append('HAL_LL_ADC_RESOLUTION_CMAKE=HAL_LL_ADC_RESOLUTION_12_BIT')
    impl = ''
    if matches(mcu, r'(^PIC32MX[1-7][1-79][045]F(512|256|128|064|032|016)[HLBCD]B?$)'):
        impl = 'implementation_1/hal_ll_adc.c'
    elif matches(mcu, r'(^PIC32MZ(0512|1024|2048)E[FC][FEHMGK](064|100|124|144)$)'):
        impl = 'implementation_2/hal_ll_adc.c'
    b.lib('lib_hal_ll_adc', f'{BASE}/adc', defs=defs + pmd(dev) + ['MACRO_USAGE_ADC'], sources=[impl])


def can(dev, b):
    defs = ['__pic32__'] if matches(dev.mcu, 'PIC32') else ['__family_not_supported__']
    # No MACRO_USAGE_CAN in this CMakeLists.
    b.lib('lib_hal_ll_can', f'{BASE}/can', defs=defs, sources=['implementation_1/hal_ll_can.c'],
          incs=['../../include/can'])


def dma(dev, b):
    extra = [] if matches(dev.mcu, '^PIC32MX(3|4)(2|4|6)0.+') else ['HAL_LL_DMA_DCHCON_CHBUSY_AVAILABLE']
    impl = 'implementation_1/hal_ll_dma.c' if matches(dev.mcu, r'(^PIC32.*$)') else ''
    # No MACRO_USAGE_DMA in this CMakeLists.
    b.lib('lib_hal_ll_dma', f'{BASE}/dma', defs=start(dev, extra), sources=[impl])


def gpio(dev, b):
    mcu = dev.mcu
    defs = family(mcu) + ['__pic32__'] if matches(mcu, 'PIC32') else ['__family_not_supported__']
    srcs = []
    if matches(mcu, 'PIC32') and matches(mcu, ALL):
        defs.append('__hal_ll_gpio_subset_1__')
        srcs = ['implementation_1/hal_ll_gpio.c', 'implementation_1/subimplementation_1/hal_ll_gpio_port.c']
        if matches(mcu, r'(^PIC32MX[34][246][0]F(032|064|128|256|512)[HL]$)|(^PIC32MX[567][3679][45]F(064|128|256|512)[HL]$)'):
            defs += ['MARK_AS_DIGITAL=set_reg_bit', 'MARK_AS_ANALOG=clear_reg_bit']
        elif matches(mcu, r'(^PIC32MX[12][12357][0]F(016|032|064|128|256)[BCD]B?$)|(^PIC32MX[34][357][0]F(064|128|256|512)[HL]B?$)|'
                          r'(^PIC32MX[125][2357][0]F(064|128|256|512)[HL]$)|(^PIC32MZ(0512|1024|2048)E[FC][E-HKM](064|100|124|144)$)'):
            defs += ['MARK_AS_DIGITAL=clear_reg_bit', 'MARK_AS_ANALOG=set_reg_bit']
    b.lib('lib_hal_ll_gpio', f'{BASE}/gpio', defs=defs + pmd(dev) + ['MACRO_USAGE_GPIO'], sources=srcs)


def i2c(dev, b):
    mcu = dev.mcu
    defs = start(dev)
    impl = 'implementation_1/hal_ll_i2c_master.c' if matches(mcu, ALL) else ''
    # list(APPEND "HAL_LL_PERIPHERAL_MODULE_DISABLE") names no list: a no-op.
    if matches(mcu, r'^PIC32.+EC.+$'):
        defs.append('PIC32MZEC')
    b.lib('lib_hal_ll_i2c_master', f'{BASE}/i2c', defs=defs + ['MACRO_USAGE_I2C', tft_def(dev)], sources=[impl],
          incs=['../../include/i2c'])


def one_wire(dev, b):
    b.lib('lib_hal_ll_one_wire', f'{BASE}/one_wire', defs=['MACRO_USAGE_ONE_WIRE'], sources=['hal_ll_one_wire.c'])


def pps(dev, b):
    mcu = dev.mcu
    extra = ['HAL_LL_PPS_MX_ENABLE'] if matches(mcu, PPS_MX) else []
    b.lib('lib_hal_ll_pps', f'{BASE}/pps', defs=start(dev) + extra + pmd(dev) + ['MACRO_USAGE_PPS'],
          sources=['hal_ll_pps.c', 'implementation_1/hal_ll_pps_port.c'],
          incs=['../../include/pps/hal_ll_pps_connection_defs',
                f'../../include/pps/hal_ll_pps_connection_defs/{mcu}'])


def rtc(dev, b):
    b.lib('lib_hal_ll_rtc', f'{BASE}/rtc', defs=['MACRO_USAGE_RTC'], sources=['implementation_1/hal_ll_rtc.c'])


def spi_master(dev, b):
    mcu = dev.mcu
    defs = start(dev)
    impl = 'implementation_1/hal_ll_spi_master.c' if matches(mcu, ALL) else ''
    if matches(mcu, r'(^PIC32MX[12][12357][0]F(016|032|064|128|256)[BCD]B?$)'):
        defs.append('SPI_BAUD_REG_13_BIT_RESOLUTION')
    elif matches(mcu, r'(^PIC32MX[34][357][0]F(064|128|256|512)[HL]B?$)|(^PIC32MX[34][246][0]F(032|064|128|256|512)[HL]$)|'
                      r'(^PIC32MX[567][3679][45]F(064|128|256|512)[HL]$)|(^PIC32MX[125][2357][0]F(064|128|256|512)[HL]$)'):
        defs.append('SPI_BAUD_REG_9_BIT_RESOLUTION')
    elif matches(mcu, r'(^PIC32MZ(0512|1024|2048)E[FC][FEHMGK](064|100|124|144)$)'):
        defs.append('SPI_BAUD_REG_9_AND_13_BIT_RESOLUTION_MZ')
    b.lib('lib_hal_ll_spi_master', f'{BASE}/spi_master', defs=defs + pmd(dev) + ['MACRO_USAGE_SPI'], sources=[impl])


def tim(dev, b):
    impl = 'implementation_1/hal_ll_tim.c' if matches(dev.mcu, ALL) else ''
    b.lib('lib_hal_ll_tim', f'{BASE}/tim', defs=start(dev) + pmd(dev) + ['MACRO_USAGE_TIM'], sources=[impl])


def uart(dev, b):
    mcu = dev.mcu
    defs = start(dev)
    impl = 'implementation_1/hal_ll_uart.c' if matches(mcu, ALL) else ''
    if matches(mcu, r'(^PIC32MX[34][246][0]F(032|064|128|256|512)[HL]$)'):
        defs.append('interrupt_case_1')
    elif matches(mcu, r'(^PIC32MX(.+)$)'):
        defs.append('interrupt_case_2')
    b.lib('lib_hal_ll_uart', f'{BASE}/uart', defs=defs + pmd(dev) + ['MACRO_USAGE_UART'], sources=[impl])


MODULES = {'msdk_adc': adc, 'msdk_gpio_in': gpio, 'msdk_i2c_master': i2c, 'msdk_pwm': tim,
           'msdk_spi_master': spi_master, 'msdk_uart': uart, 'msdk_onewire': one_wire,
           'msdk_can': can, 'msdk_dma': dma, 'msdk_rtc': rtc}


def build(dev, b):
    mcu = dev.mcu
    dispatch(dev, b, BASE, MODULES)
    pps(dev, b)
    b.lib('lib_hal_ll_common', f'{ROOT}/common', kind='INTERFACE',
          incs=['include', f'include/mcu_definitions/{mcu}', f'include/mcu_reg_addresses/{mcu}'])
    pic = matches(mcu, 'PIC32')
    core_defs = ['__pic32__', mcu[:7] + 'xx'] if pic else ['__family_not_supported__']
    b.lib('lib_hal_ll_core', f'{ROOT}/core', defs=core_defs, sources=[f'src/{core_implementation_select(dev)}'])
    b.lib('lib_hal_ll_errata', f'{ROOT}/errata', defs=core_defs, sources=['src/hal_ll_errata.c'])
