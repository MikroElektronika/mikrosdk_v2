"""targets/pic_8bit/mikroe: common/, core/, then pic18/ (modules, then pps)."""

from .base import core_implementation_select, dispatch, matches, tft_def

ROOT = 'targets/pic_8bit/mikroe'
BASE = f'{ROOT}/pic18/src'
SHARED_SFRS = r'(^PIC18F[68][5-7]J5[05]$)'


def start(dev):
    """Every module starts with the family check and ${MCU_NAME}."""
    return ['__pic18__' if matches(dev.mcu, 'PIC18') else '__family_not_supported__', dev.mcu]


def k42_q4x(last3):
    return matches(last3, 'K42') or matches(last3, 'Q(43|8[34])')


def j_port_subset(mcu):
    """The J50/J55/J11/J16 test the ADC and GPIO CMakeLists share."""
    last3, last5 = mcu[-3:], mcu[-5:]
    return (matches(last3, 'J50') or matches(last3, 'J55') or
            (matches(last3, 'J11') and matches(mcu[-5], '8') and (matches(mcu[-4], '6') or matches(mcu[-4], '7'))) or
            matches(last5, '66J16') or matches(last5, '86J16'))


def adc(dev, b):
    mcu = dev.mcu
    last3 = mcu[-3:]
    if matches(last3, 'J94'):
        impl = 'implementation_1'
    elif matches(last3, 'K50') or matches(mcu, r'(^PIC18(((.+)4[56]K22$)|((.+)26K22$)))'):
        impl = 'implementation_2/subimplementation_2'
    elif matches(last3, 'K22') or matches(last3, 'K80') or matches(last3, 'K90'):
        impl = 'implementation_2/subimplementation_1'
    elif matches(last3, 'K40') or matches(last3, 'Q10'):
        impl = 'implementation_3/subimplementation_1'
    elif k42_q4x(last3):
        impl = 'implementation_3/subimplementation_2'
    elif j_port_subset(mcu):
        impl = 'implementation_4'
    elif (matches(last3, 'J13') or matches(last3, 'J53')) and (matches(mcu[-5], '2') or matches(mcu[-5], '4')):
        impl = 'implementation_5/subimplementation_1'
    elif matches(last3, 'J11'):
        impl = 'implementation_5/subimplementation_2'
    else:
        impl = 'implementation_2/subimplementation_3'
    defs = start(dev) + ['HAL_LL_ADC_RESOLUTION_CMAKE=HAL_LL_ADC_RESOLUTION_12_BIT', 'MACRO_USAGE_ADC']
    b.lib('lib_hal_ll_adc', f'{BASE}/adc', defs=defs, sources=[f'{impl}/hal_ll_adc.c'])


def can(dev, b):
    defs = start(dev)
    impl = 'implementation_1/hal_ll_can.c' if matches(dev.mcu, 'PIC18L?F[2468][0-9]K?8[0-9]') else ''
    if matches(dev.mcu[-3:], 'K..'):
        defs.append('PIC18Kxx')
    # No MACRO_USAGE_CAN in this CMakeLists.
    b.lib('lib_hal_ll_can', f'{BASE}/can', defs=defs, sources=[impl])


def dma(dev, b):
    mcu = dev.mcu
    impl = gpr = sfr = ''
    if matches(mcu, 'K42') or matches(mcu, '.*Q(43|8[34])$'):
        impl = 'implementation_1' if matches(mcu, 'K42') else 'implementation_2'
        # Only K42 names set the GPR end address: Q43/Q8x get an empty value.
        for pattern, value in (('.*5K42$', '0x07FF'), ('.*6K42$', '0x0FFF'), ('.*7K42$', '0x1FFF')):
            if matches(mcu, pattern):
                gpr = value
                break
        sfr = '0x3800'
    defs = start(dev)
    if matches(mcu, '^PIC18.*K42$'):
        defs.append('HAL_LL_DMA_IMPLEMENTATION_1')
    elif matches(mcu, '^PIC18.*Q(43|8[34])$'):
        defs.append('HAL_LL_DMA_IMPLEMENTATION_2')
    else:
        defs.append('__mcu_not_supported__')
    defs += ['MACRO_USAGE_DMA', f'HAL_LL_DMA_GPR_END_ADDRESS={gpr}', f'HAL_LL_DMA_SFR_START_ADDRESS={sfr}']
    b.lib('lib_hal_ll_dma', f'{BASE}/dma', defs=defs, sources=[f'{impl}/hal_ll_dma.c'])


def gpio(dev, b):
    mcu = dev.mcu
    defs = start(dev)
    impl = sub = ''
    if j_port_subset(mcu):
        defs.append('__hal_ll_gpio_subset_1__')
        impl, sub = 'implementation_1', 'subimplementation_2'
    elif matches(mcu, 'PIC18'):
        defs.append('__hal_ll_gpio_subset_1__')
        impl, sub = 'implementation_1', 'subimplementation_1'
    else:
        defs.append('__hal_ll_gpio_not_supported__')
    if matches(mcu, SHARED_SFRS):
        defs.append('__hal_ll_shared_sfrs__')
    b.lib('lib_hal_ll_gpio', f'{BASE}/gpio', defs=defs + ['MACRO_USAGE_GPIO'],
          sources=[f'{impl}/hal_ll_gpio.c', f'{impl}/{sub}/hal_ll_gpio_port.c'])


def i2c(dev, b):
    mcu = dev.mcu
    defs = start(dev)
    impl = 'implementation_2' if k42_q4x(mcu[-3:]) else 'implementation_1'
    if matches(mcu, '^PIC18F[24][4567]Q10$'):
        defs.append('_I2C_BRG_FORMULA_ALTERNATE_')
    if matches(mcu, SHARED_SFRS):
        defs.append('__hal_ll_shared_sfrs__')
    b.lib('lib_hal_ll_i2c_master', f'{BASE}/i2c', defs=defs + ['MACRO_USAGE_I2C', tft_def(dev)],
          sources=[f'{impl}/hal_ll_i2c_master.c'])


def one_wire(dev, b):
    b.lib('lib_hal_ll_one_wire', f'{BASE}/one_wire', defs=['MACRO_USAGE_ONE_WIRE'], sources=['hal_ll_one_wire.c'])


def pps(dev, b):
    mcu = dev.mcu
    last3 = mcu[-3:]
    defs = start(dev)
    if matches(mcu, r'(^PIC18.+[24].+J1[13]$)|(^PIC18.+[24].+J5[03]$)|(^PIC18.+J94$)|(^PIC18.+K4[02]$)|'
                    r'(^PIC18.+Q(43|8[34])$)|(^PIC18.+Q10$)'):
        if matches(last3, 'J94'):
            defs.append('__hal_ll_pps_lock_unlock_case_1__')
        elif matches(last3, 'K40') or matches(last3, 'K42') or matches(last3, 'Q(43|8[34])') or matches(last3, 'Q10'):
            defs.append('__hal_ll_pps_lock_unlock_case_2__')
        else:
            defs.append('__hal_ll_pps_lock_unlock_case_3__')
        conn = mcu
    else:
        defs.append('__hal_ll_pps_lock_unlock_case_4__')
        conn = 'HAL_LL_PPS_DEFAULT'
    if matches(mcu, r'(^PIC18(.+)K4[0]$)|(^PIC18(.+)Q10$)'):
        if matches(last3, 'Q10'):
            defs += ['__hal_ll_pps_i2c_in_out__', '__hal_ll_pps_spi_in_out__']
        elif matches(last3, 'K40'):
            defs.append('__hal_ll_pps_i2c_in_out__')
    b.lib('lib_hal_ll_pps', f'{BASE}/pps', defs=defs + ['MACRO_USAGE_PPS'],
          sources=['hal_ll_pps.c', 'implementation_1/hal_ll_pps_port.c'],
          incs=['../../include/pps/hal_ll_pps_connection_defs',
                f'../../include/pps/hal_ll_pps_connection_defs/{conn}'])


SPI_SPEED = (
    (r'(^PIC18L?F(([24]455)|([24]550))$)', 1),
    (r'(^PIC18L?F(([24]458)|([24]553))$)', 1),
    (r'(^PIC18L?F[24]((4|5|6))J11$)', 1),
    (r'(^PIC18L?F(24|25|26|44|45|46)J50$)', 1),
    (r'(^PIC18L?F(([24]515)|([24]610))$)', 1),
    (r'(^PIC18L?F(([24]525)|([24]620))$)', 1),
    (r'(^PIC18L?F(((2|4)585)|(2|4)680)$)', 1),
    (r'(^PIC18L?F[246](5|6)K80$)', 1),
    (r'(^PIC18L?L?F(([24]682)|([24]685))$)', 1),
    (r'(^PIC18F[24]6K20$)', 1),
    (r'(^PIC18((F[68](520|620|720))|(LF[68](520))|(LF[8](720)))$)', 1),
    (r'(^PIC18F(([68]525)|([68]621))$)', 1),
    (r'(^PIC18L?F(([68][56]27)|([68][67]22))$)', 1),
    (r'(^PIC18F(([68]585)|([68]680))$)', 1),
    (r'(^PIC18F((6(5|6)J15)|(8(5|6)J15)|((6|8)(5|6|7)J10))$)', 1),
    (r'(^PIC18L?F[68](3|4|5|6|7)J11$)', 1),
    (r'(^PIC18F[68](((6)J55)|((5|6|7)J50))$)', 1),
    (r'(^PIC18L?F(([68]628)|(([68])723))$)', 1),
    (r'(^PIC18L?F[68]6J16$)', 1),
    (r'(^PIC18F[689](6|7)J(60|65)$)', 1),
    (r'(^PIC18F[6,8]((5|6|7))J90$)', 1),
    (r'(^PIC18F[68]((6|7))J93$)', 1),
    (r'(^PIC18F8[67]J72$)', 1),
    (r'(^PIC18L?F[42][67]J[15][3]$)|(^PIC18F[68][567]K(22|90)$)', 2),
    (r'PIC18L?F2(4K(22|40|50)|5K(22|40|50)|6K(22|40)|7K(40))', 3),
    (r'PIC18L?F4(5K(22|40|50)|6K(22|40)|7K(40))', 3),
    (r'PIC18L?F6(5K(40)|6K(40)|7K(40))', 3),
    (r'PIC18F[24][4567]Q10', 3),
    (r'PIC18F[689][567]J94', 3),
    (r'PIC18L?F[246][567]K40$', 3),
    (r'(^PIC18L?F[245][567]K42$)|(^PIC18.+Q(43|8[34])$)', 4),
)


def spi_master(dev, b):
    mcu = dev.mcu
    defs = start(dev)
    impl = 'implementation_2' if k42_q4x(mcu[-3:]) else 'implementation_1'
    for pattern, n in SPI_SPEED:
        if matches(mcu, pattern):
            defs.append(f'HAL_LL_SPI_MASTER_SPEED_IMPLEMENTATION_{n}')
            break
    else:
        defs.append('__mcu_not_supported__')
    b.lib('lib_hal_ll_spi_master', f'{BASE}/spi_master', defs=defs + ['MACRO_USAGE_SPI'],
          sources=[f'{impl}/hal_ll_spi_master.c'])


def tim(dev, b):
    last3 = dev.mcu[-3:]
    impl = 'implementation_2' if (k42_q4x(last3) or matches(last3, 'K40') or matches(last3, 'Q10')) else 'implementation_1'
    b.lib('lib_hal_ll_tim', f'{BASE}/tim', defs=start(dev) + ['MACRO_USAGE_TIM'], sources=[f'{impl}/hal_ll_tim.c'])


def uart(dev, b):
    mcu = dev.mcu
    defs = start(dev)
    impl = 'implementation_2' if k42_q4x(mcu[-3:]) else 'implementation_1'
    if matches(mcu, r'(^PIC18F(([68]5J11$)|([68]5J90$)|([68]6J[79][023]$)|([68]7J[9][03]$)|(87J72$)))'):
        defs.append('__hal_ll_uart_baud_specific__')
    if matches(mcu, r'(^PIC18(.+)[68][567]20$)'):
        defs.append('__hal_ll_uart_no_16bit_timer__')
    # MACRO_USAGE_UART is appended after target_compile_definitions() used the list.
    b.lib('lib_hal_ll_uart', f'{BASE}/uart', defs=defs, sources=[f'{impl}/hal_ll_uart.c'])


MODULES = {'msdk_adc': adc, 'msdk_gpio_in': gpio, 'msdk_i2c_master': i2c, 'msdk_pwm': tim,
           'msdk_spi_master': spi_master, 'msdk_uart': uart, 'msdk_onewire': one_wire,
           'msdk_can': can, 'msdk_dma': dma}


def core(dev, b):
    mcu = dev.mcu
    src = core_implementation_select(dev)
    if matches(mcu, 'PIC18'):
        # ${FIRST_N}"xx" is one unquoted argument: CMake keeps the quotes in the value.
        defs = ['__pic18__', (mcu[:6] if matches(mcu, 'PIC18LF') else mcu[:5]) + '"xx"']
    else:
        src = 'pic_not_supported.c'
        defs = ['__family_not_supported__']
    defs.append('INTCON_REG=INTCON0' if matches(mcu, '^PIC18L?F[245][4-7]((K(42|83))|Q(43|8[34]))$')
                else 'INTCON_REG=INTCON')
    last3 = mcu[-3:]
    defs.append('__hal_ll_core_subimplementation_1__' if (matches(last3, 'K42') or matches(last3, 'Q(43|8[34])'))
                else '__hal_ll_core_subimplementation_2__')
    b.lib('lib_hal_ll_core', f'{ROOT}/core', defs=defs, sources=[f'src/{src}'])


def build(dev, b):
    mcu = dev.mcu
    b.lib('lib_hal_ll_common', f'{ROOT}/common', kind='INTERFACE',
          incs=['include', f'include/mcu_definitions/{mcu}', f'include/mcu_reg_addresses/{mcu}'])
    core(dev, b)
    dispatch(dev, b, BASE, MODULES)
    pps(dev, b)
