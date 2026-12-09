"""targets/riscv/mikroe: vendor dispatch, common/, core/ and gigadevice/ (GD32VF)."""

from .base import core_implementation_select, find_cortex, matches

ROOT = 'targets/riscv/mikroe'
BASE = f'{ROOT}/gigadevice/src'


def gigadevice(dev, b):
    """gigadevice/CMakeLists.txt adds every module folder, without set_module_support().
    Only CAN, DMA, RTC and one-wire define MACRO_USAGE_*."""
    mcu = dev.mcu
    b.lib('lib_hal_ll', f'{BASE}/hal_ll', kind='INTERFACE')

    def periph(folder, lib, source, defs, pin_map=True):
        incs = [f'../../include/{folder}/hal_ll_{folder}_pin_map/implementation_1'] if pin_map else []
        b.lib(lib, f'{BASE}/{folder}', defs=defs, sources=[f'implementation_1/{source}'], incs=incs)

    periph('adc', 'lib_hal_ll_adc', 'hal_ll_adc.c', [mcu, 'HAL_LL_ADC_RESOLUTION_CMAKE=HAL_LL_ADC_RESOLUTION_12_BIT'])
    b.lib('lib_hal_ll_gpio', f'{BASE}/gpio', defs=[mcu], sources=['hal_ll_gpio.c', 'implementation_1/hal_ll_gpio_port.c'])
    periph('i2c', 'lib_hal_ll_i2c_master', 'hal_ll_i2c_master.c', [mcu])
    periph('tim', 'lib_hal_ll_tim', 'hal_ll_tim.c', [mcu])
    periph('spi_master', 'lib_hal_ll_spi_master', 'hal_ll_spi_master.c', [mcu])
    periph('uart', 'lib_hal_ll_uart', 'hal_ll_uart.c', [mcu])
    b.lib('lib_hal_ll_one_wire', f'{BASE}/one_wire', defs=['MACRO_USAGE_ONE_WIRE'], sources=['hal_ll_one_wire.c'])
    periph('can', 'lib_hal_ll_can', 'hal_ll_can.c', find_cortex(dev) + ['MACRO_USAGE_CAN'])
    periph('dma', 'lib_hal_ll_dma', 'hal_ll_dma.c', [mcu, 'MACRO_USAGE_DMA'], pin_map=False)
    periph('rtc', 'lib_hal_ll_rtc', 'hal_ll_rtc.c', ['MACRO_USAGE_RTC'], pin_map=False)


def build(dev, b):
    """targets/riscv/mikroe/CMakeLists.txt: the vendor folder, then common/, then core/."""
    mcu = dev.mcu
    vendor = 'gigadevice' if matches(mcu, '(^GD32VF(.+)$)') else '__implementation_error__'
    if vendor != 'gigadevice':
        raise NotImplementedError(f'riscv/{vendor}')
    gigadevice(dev, b)

    arch_macro = vendor_macro = None
    if matches(mcu, '(^GD32VF103[CRTV](.+)6$)'):
        arch_macro, vendor_macro = 'RISCV', 'GIGADEVICE'
    b.lib('lib_hal_ll_common', f'{ROOT}/common', kind='INTERFACE', defs=[arch_macro, vendor_macro],
          incs=['include', f'include/mcu_definitions/{vendor_macro or ""}/{mcu}',
                f'include/mcu_reg_addresses/{vendor_macro or ""}/{mcu}'])

    defs = ['gigadevice', mcu[:9], '__core_bumblebee__']
    b.lib('lib_hal_ll_core', f'{ROOT}/core', defs=defs,
          sources=[f'src/{core_implementation_select(dev)}', 'src/gigadevice/bumblebee/hal_ll_core_port.c'])
