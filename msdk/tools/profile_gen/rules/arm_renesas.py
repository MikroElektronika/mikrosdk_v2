"""targets/arm/mikroe/renesas (Renesas RA): the CMakeLists.txt of each module."""

from .base import find_cortex, matches, set_module_support, tft_def

BASE = 'targets/arm/mikroe/renesas/src'


def family_names(dev):
    """configure_family_name() in src/hal_ll/CMakeLists.txt."""
    mcu = dev.mcu
    return [mcu, 'R' + mcu[3:5], 'R' + mcu[3:7], mcu[:7]]


def module_defs(dev):
    """The definitions every peripheral CMakeLists starts with. The FPU test uses
    EQUAL (a numeric comparison), so it is never true."""
    return find_cortex(dev) + family_names(dev) + ['__cortex_not_supported__']



def adc(dev, b):
    if matches(dev.mcu, '^R7FA0.+'):
        impl, pin_map = 'implementation_2/hal_ll_adc.c', 'hal_ll_adc_pin_map/implementation_2'
    elif matches(dev.mcu, '^R7[KJ]A8.+'):
        impl, pin_map = 'implementation_3/hal_ll_adc.c', 'hal_ll_adc_pin_map/implementation_1'
    else:
        impl, pin_map = 'implementation_1/hal_ll_adc.c', 'hal_ll_adc_pin_map/implementation_1'
    b.lib('lib_hal_ll_adc', f'{BASE}/adc', sources=[impl],
          defs=module_defs(dev) + ['MACRO_USAGE_ADC', 'HAL_LL_ADC_RESOLUTION_CMAKE=HAL_LL_ADC_RESOLUTION_12_BIT'],
          incs=[f'../../include/adc/{pin_map}'])


def gpio(dev, b):
    impl = 'implementation_2/hal_ll_gpio_port.c' if matches(dev.mcu, 'R7FA0') else 'implementation_1/hal_ll_gpio_port.c'
    b.lib('lib_hal_ll_gpio', f'{BASE}/gpio', sources=['hal_ll_gpio.c', impl],
          defs=module_defs(dev) + ['MACRO_USAGE_GPIO'])


def i2c(dev, b):
    pin_map = 'hal_ll_i2c_pin_map/implementation_1'
    sci = sau = i3c = ''
    if matches(dev.mcu, '^R7[FJK]A(8|6T2).+'):
        impl = 'implementation_2/hal_ll_i2c_master.c'
        sci, i3c = '../sci/implementation_2/hal_ll_sci.c', '../i3c/implementation_1/hal_ll_i3c.c'
    elif matches(dev.mcu, '^R7FA0.+'):
        pin_map = 'hal_ll_i2c_pin_map/implementation_2'
        impl = 'implementation_3/hal_ll_i2c_master.c'
        sau = '../sau/implementation_1/hal_ll_sau.c'
    else:
        impl = 'implementation_1/hal_ll_i2c_master.c'
        i3c, sci = '../i3c/implementation_1/hal_ll_i3c.c', '../sci/implementation_1/hal_ll_sci.c'
    b.lib('lib_hal_ll_i2c_master', f'{BASE}/i2c', sources=[impl, sci, i3c, sau],
          defs=module_defs(dev) + ['MACRO_USAGE_I2C', tft_def(dev)],
          incs=[f'../../include/i2c/{pin_map}'])


def tim(dev, b):
    if matches(dev.mcu, '^R7FA0.+'):
        impl, pin_map = 'implementation_2/hal_ll_tim.c', 'hal_ll_tim_pin_map/implementation_2'
    else:
        impl, pin_map = 'implementation_1/hal_ll_tim.c', 'hal_ll_tim_pin_map/implementation_1'
    defs = module_defs(dev) + ['MACRO_USAGE_TIM']
    if matches(dev.mcu, '^R7FA(4M2|6M4|4L1|6M5|4E1|6E1|2A2).+'):
        defs.append('MCU_WITH_SIX_AGT_MODULES')
    if matches(dev.mcu, '^R7FA(4M1|6M3|2E3|2E1|2L1|2L2|2E2|2T1|6T1|2A1|2A2|4W1|6M1|6M2).+'):
        defs.append('HAL_LL_TIM_MODULE_ENABLE_MSTPCRD')
    b.lib('lib_hal_ll_tim', f'{BASE}/tim', sources=[impl], defs=defs, incs=[f'../../include/tim/{pin_map}'])


def spi_master(dev, b):
    sci = ''
    pin_map = 'hal_ll_spi_master_pin_map/implementation_1'
    if matches(dev.mcu, '^R7[FJK]A(8|6T2).+'):
        impl, sci = 'implementation_2/hal_ll_spi_master.c', '../sci/implementation_2/hal_ll_sci.c'
    elif matches(dev.mcu, '^R7FA0.+'):
        impl, pin_map = 'implementation_3/hal_ll_spi_master.c', 'hal_ll_spi_master_pin_map/implementation_2'
    else:
        impl, sci = 'implementation_1/hal_ll_spi_master.c', '../sci/implementation_1/hal_ll_sci.c'
    b.lib('lib_hal_ll_spi_master', f'{BASE}/spi_master', sources=[impl, sci],
          defs=module_defs(dev) + ['MACRO_USAGE_SPI'], incs=[f'../../include/spi_master/{pin_map}'])


def uart(dev, b):
    sci = sau = ''
    pin_map = 'hal_ll_uart_pin_map/implementation_1'
    if matches(dev.mcu, '^R7[FJK]A(8|6T2).+'):
        impl, sci = 'implementation_2/hal_ll_uart.c', '../sci/implementation_2/hal_ll_sci.c'
    elif matches(dev.mcu, '^R7FA0.+'):
        impl, pin_map = 'implementation_3/hal_ll_uart.c', 'hal_ll_uart_pin_map/implementation_2'
        sau = '../sau/implementation_1/hal_ll_sau.c'
    else:
        impl, sci = 'implementation_1/hal_ll_uart.c', '../sci/implementation_1/hal_ll_sci.c'
    b.lib('lib_hal_ll_uart', f'{BASE}/uart', sources=[impl, sci, sau],
          defs=module_defs(dev) + ['MACRO_USAGE_UART'], incs=[f'../../include/uart/{pin_map}'])


def one_wire(dev, b):
    b.lib('lib_hal_ll_one_wire', f'{BASE}/one_wire', sources=['hal_ll_one_wire.c'], defs=['MACRO_USAGE_ONE_WIRE'])


def build(dev, b):
    """targets/arm/mikroe/renesas/CMakeLists.txt (no CAN, DMA or RTC folders exist for RA)."""
    b.lib('lib_hal_ll', BASE + '/hal_ll', kind='INTERFACE')
    mods = set_module_support(dev)
    for module, fn in (('msdk_adc', adc), ('msdk_gpio_in', gpio), ('msdk_i2c_master', i2c), ('msdk_pwm', tim),
                       ('msdk_spi_master', spi_master), ('msdk_uart', uart), ('msdk_onewire', one_wire)):
        if module in mods:
            fn(dev, b)
    for module in ('msdk_can', 'msdk_dma', 'msdk_rtc'):
        if module in mods:
            raise NotImplementedError(f'renesas: {module} has no CMakeLists to port')
