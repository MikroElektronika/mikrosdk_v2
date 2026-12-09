"""targets/pic_16bit/mikroe: common/, core/ (with the generated hal_ll_core_macros.h),
then dspic/ (modules, then pps). Covers dsPIC30, dsPIC33 and PIC24."""

from .base import core_implementation_select, dispatch, matches, tft_def

ROOT = 'targets/pic_16bit/mikroe'
BASE = f'{ROOT}/dspic/src'


def start(dev):
    return ['__dspic__' if matches(dev.mcu, '(ds)?PIC') else '__family_not_supported__', dev.mcu]


def _uart_irq(n, tx_bit, rx_bit, iec_tx, iec_rx, ifs_tx, ifs_rx):
    return [f'UART{n}_INTERRUPT_CONTROL_BIT_TX ({tx_bit})',
            f'UART{n}_INTERRUPT_CONTROL_BIT_RX ({rx_bit})',
            f'UART{n}_INTERRUPT_CONTROL_REG_IEC_TX (HAL_LL_IEC{iec_tx}_REG_ADDRESS)',
            f'UART{n}_INTERRUPT_CONTROL_REG_IEC_RX (HAL_LL_IEC{iec_rx}_REG_ADDRESS)',
            f'UART{n}_INTERRUPT_CONTROL_REG_IFS_TX (HAL_LL_IFS{ifs_tx}_REG_ADDRESS)',
            f'UART{n}_INTERRUPT_CONTROL_REG_IFS_RX (HAL_LL_IFS{ifs_rx}_REG_ADDRESS)']


def core_macros(dev):
    """dspic_core_set_macros() (cmake/dsPicUtils.cmake): the '#define NAME (VALUE)'
    lines written into core/include/hal_ll_core_macros.h."""
    mcu = dev.mcu
    if matches(mcu, '^dsPIC30F.+$'):
        return _uart_irq(1, 10, 9, 0, 0, 0, 0) + _uart_irq(2, 9, 8, 1, 1, 1, 1)
    if matches(mcu, '^(dsPIC33|PIC24).+$'):
        return (_uart_irq(1, 12, 11, 0, 0, 0, 0) + _uart_irq(2, 15, 14, 1, 1, 1, 1) +
                _uart_irq(3, 3, 2, 5, 5, 5, 5) + _uart_irq(4, 9, 8, 5, 5, 5, 5) +
                _uart_irq(5, 0, 15, 7, 6, 7, 6) + _uart_irq(6, 3, 2, 7, 7, 7, 7))
    raise ValueError(f'dsPIC core macros: {mcu} not supported (CMake FATAL_ERROR)')


def adc(dev, b):
    mcu = dev.mcu
    defs = start(dev) + ['HAL_LL_ADC_RESOLUTION_MEMAKE=HAL_LL_ADC_RESOLUTION_12_BIT']
    if matches(mcu, 'dsPIC30.+'):
        defs += ['OFFSET=15']
    elif matches(mcu, '(ds)?PIC(24|33)(E[PV]|[FH]J|F)[0-9][1-9][268]?([GM][BCMPU]|KA1|DA|GA[01]).+'):
        defs += ['OFFSET=15', 'MORE_REGS']
    elif matches(mcu, 'PIC24.+G[AB]6[01][06]$'):
        defs += ['GB610', 'OFFSET=25', 'MORE_REGS']
    else:
        defs += ['OFFSET=31', 'MORE_REGS']
    b.lib('lib_hal_ll_adc', f'{BASE}/adc', defs=defs + ['MACRO_USAGE_ADC'], sources=['implementation_1/hal_ll_adc.c'])


def can(dev, b):
    mcu = dev.mcu
    defs = start(dev)
    impl = ''
    if matches(mcu, r'(^(ds)?PIC(24|33)(FJ(64GP[57]|128GP[57]|256GP)|EP(256(GU|MU)|512(M[CU]8))).+$|'
                    r'PIC24HJ(64|128|256)GP[56][01][06]A?)|PIC24EP512G[PU]8.+'):
        impl = 'implementation_1/hal_ll_can.c'
    if matches(mcu, '(ds)?PIC(24|33)[FH].+'):
        defs.append('dsPIC33FJ_FAMILY')
    elif matches(mcu, '(ds)?PIC(24|33)E.+'):
        defs.append('dsPIC33EP_FAMILY')
    b.lib('lib_hal_ll_can', f'{BASE}/can', defs=defs + ['MACRO_USAGE_CAN'], sources=[impl])


def gpio(dev, b):
    mcu = dev.mcu
    ok = matches(mcu, '^(ds)?PIC(24|30|33).*')
    defs = ['__dspic__' if ok else '__family_not_supported__', mcu]
    impl = sub = ''
    if ok:
        impl, sub = 'implementation_1', 'subimplementation_1'
    else:
        defs.append('__hal_ll_gpio_not_supported__')
    b.lib('lib_hal_ll_gpio', f'{BASE}/gpio', defs=defs + ['MACRO_USAGE_GPIO'],
          sources=[f'{impl}/hal_ll_gpio.c', f'{impl}/{sub}/hal_ll_gpio_port.c'])


def i2c(dev, b):
    mcu = dev.mcu
    defs = start(dev)
    impl = 'implementation_1' if matches(mcu, '(ds)?PIC') else ''
    if matches(mcu, 'PIC24.+G[AB]6[01][06]$'):
        defs.append('GB610')
    b.lib('lib_hal_ll_i2c_master', f'{BASE}/i2c', defs=defs + ['MACRO_USAGE_I2C', tft_def(dev)],
          sources=[f'{impl}/hal_ll_i2c_master.c'])


def one_wire(dev, b):
    b.lib('lib_hal_ll_one_wire', f'{BASE}/one_wire', defs=['MACRO_USAGE_ONE_WIRE'], sources=['hal_ll_one_wire.c'])


def pps(dev, b):
    mcu = dev.mcu
    if matches(mcu, r'^(ds)?PIC((24|33)[FH]J?V?.+(K[ALM].+|[69][46]GA0[01][068]$|128GA0.+|'
                    r'[126][245][68]?GP([1367][10].+|[25][01][06]A?$)|MC.+A$|GS.+[068]$)|30F.+)'):
        conn = 'HAL_LL_PPS_DEFAULT'
    else:
        conn = mcu
    defs = start(dev) + ['MACRO_USAGE_PPS']
    if matches(mcu, r'(^PIC24FJ(.+)G[AB]6(.+))'):
        defs.append('__GB610_FAMILY__')
    b.lib('lib_hal_ll_pps', f'{BASE}/pps', defs=defs,
          sources=['hal_ll_pps.c', 'implementation_1/hal_ll_pps_port.c'],
          incs=['../../include/pps/hal_ll_pps_connection_defs',
                f'../../include/pps/hal_ll_pps_connection_defs/{conn}'])


def spi_master(dev, b):
    mcu = dev.mcu
    defs = start(dev)
    if matches(mcu, 'dsPIC30F.+'):
        defs.append('dsPIC30F')
    impl = 'implementation_2' if matches(mcu, '^PIC24F[01][68]K[LM][1234]0[012]$') else 'implementation_1'
    # __mcu_not_supported__ is appended unconditionally.
    b.lib('lib_hal_ll_spi_master', f'{BASE}/spi_master', defs=defs + ['__mcu_not_supported__', 'MACRO_USAGE_SPI'],
          sources=[f'{impl}/hal_ll_spi_master.c'])


def tim(dev, b):
    mcu = dev.mcu
    impl = 'implementation_2' if matches(mcu, '(ds)?PIC24F[01V][68104][68K][KML][M1234][012][0124]') else 'implementation_1'
    defs = start(dev) + ['MACRO_USAGE_TIM']
    defs.append('TIM_DIV_CONST=250UL' if matches(mcu, '^(ds)?PIC30') else 'TIM_DIV_CONST=500UL')
    if matches(mcu, r'^(ds)?PIC(24|33)(.+MU|EP.+MC[258]0[2346]$|.+GA[123467]|.+GU[8]|EP.+G[PS][2578]|.+G[BCM]|'
                    r'.+GA[123467]|.+K[A][3].[124]$|.+D[A][12][01][06]$)'):
        defs.append('HAL_LL_TIM_IMP_2')
    else:
        defs.append('HAL_LL_TIM_IMP_1')
    b.lib('lib_hal_ll_tim', f'{BASE}/tim', defs=defs, sources=[f'{impl}/hal_ll_tim.c'])


def uart(dev, b):
    defs = start(dev)
    defs.append('__INTERRUPT__=iv' if matches(dev.mcu, r'(^PIC24FJ(.+)G[AB]([467](.+)|20[24]$))') else '__INTERRUPT__=org')
    # MACRO_USAGE_UART is appended after target_compile_definitions() used the list.
    b.lib('lib_hal_ll_uart', f'{BASE}/uart', defs=defs, sources=['implementation_1/hal_ll_uart.c'])


MODULES = {'msdk_adc': adc, 'msdk_gpio_in': gpio, 'msdk_i2c_master': i2c, 'msdk_pwm': tim,
           'msdk_spi_master': spi_master, 'msdk_uart': uart, 'msdk_onewire': one_wire, 'msdk_can': can}


def build(dev, b):
    mcu = dev.mcu
    b.lib('lib_hal_ll_common', f'{ROOT}/common', kind='INTERFACE',
          incs=['include', f'include/mcu_definitions/{mcu}', f'include/mcu_reg_addresses/{mcu}'])
    b.core_macros.extend(f'#define {m}' for m in core_macros(dev))
    defs = ['__dspic__'] if matches(mcu, '^(ds)?PIC(24|30|33).*') else ['__family_not_supported__']
    b.lib('lib_hal_ll_core', f'{ROOT}/core', defs=defs, sources=[f'src/{core_implementation_select(dev)}'])
    dispatch(dev, b, BASE, MODULES)
    pps(dev, b)
