"""targets/arm/mikroe: common/, core/ and the vendor dispatch (CMakeLists.txt)."""

from .base import core_implementation_select, matches

ROOT = 'targets/arm/mikroe'


def vendor_id(dev):
    """targets/arm/mikroe/CMakeLists.txt"""
    for pattern, vendor in (('(^STM32(.+)$)', 'stm32'), ('(^MK(.+)$)', 'nxp'), ('(^TM4C1(.+)$)', 'tiva'),
                            ('(^R7(.+)$)', 'renesas'), ('(^TMPM(.+)$)', 'toshiba'), ('(^M2354(.+)$)', 'nuvoton'),
                            ('(^(AT)?SAM(.+)$)', 'sam'), ('(^MAX(.+)$)', 'adi')):
        if matches(dev.mcu, pattern):
            return vendor
    return '__implementation_error__'


def common(dev, build):
    """targets/arm/mikroe/common/CMakeLists.txt"""
    mcu, pkg = dev.mcu, dev.package
    regs = header = mcu
    arch = macro = None
    if matches(mcu, '(^STM32(.+)$)'):
        macro, arch = 'STM32', 'STM32'
        header = mcu + pkg
        regs = regs[:11]
        if matches(mcu, '(^STM32(.+)_[AX]$)'):
            header = header[:13] + pkg
        else:
            header = header[:11] + pkg
    elif matches(mcu, '(^MK(.+)$)'):
        macro, arch = 'NXP', 'NXP'
    elif matches(mcu, '(^ATSAM(.+)$)'):
        macro, arch = 'SAM', 'SAM'
        pin_count = dev.get('_MSDK_PACKAGE_PIN_COUNT_', '')
        header = regs = f'{mcu}/{pkg}{pin_count}'
    elif matches(mcu, '(^TM4C1(.+)$)'):
        macro, arch = 'TIVA', 'TIVA'
    elif matches(mcu, '(^R7(.+)$)'):
        macro, arch = 'RENESAS', 'RENESAS'
    elif matches(mcu, '(^TMPM(.+)$)'):
        macro, arch = 'TOSHIBA', 'TOSHIBA'
    elif matches(mcu, '(^M2354(.+)$)'):
        macro, arch = 'NUVOTON', 'NUVOTON'
    elif matches(mcu, '(^MAX(.+)$)'):
        macro, arch = 'ADI', 'ADI'
        pin_count = dev.get('_MSDK_PACKAGE_PIN_COUNT_', '')
        header = f'{mcu}/{pkg}{pin_count}'
        regs = mcu
    base = f'{ROOT}/common'
    build.lib('lib_hal_ll_common', base, kind='INTERFACE', defs=[macro],
              incs=['include', f'include/mcu_definitions/{arch or ""}/{header}',
                    f'include/mcu_reg_addresses/{arch or ""}/{regs}'])


CORE_BY_NAME = {
    # vendor: [(CORE_NAME patterns, core source folder, cortex define)]
    'nxp': [(('M4EF', 'M4DSP'), 'm4', '__cortex_m4__'), (('M7',), 'm7', '__cortex_m7__')],
    'renesas': [(('M4EF', 'M4DSP'), 'm4', '__cortex_m4__'), (('M33EF',), 'm33', '__cortex_m33__'),
                (('M23',), 'm23', '__cortex_m23__'), (('M85',), 'm85', '__cortex_m85__')],
    'toshiba': [(('M4EF', 'M4DSP'), 'm4', '__cortex_m4__')],
    'nuvoton': [(('M23',), 'm23', '__cortex_m23__')],
    'sam': [(('M7',), 'm7', '__cortex_m7__')],
    'adi': [(('M4EF',), 'm4', '__cortex_m4__')],
}
NOT_SUPPORTED_IF_NO_MATCH = {'nxp'}


def core(dev, build):
    """targets/arm/mikroe/core/CMakeLists.txt"""
    mcu = dev.mcu
    defs = []
    source = ''
    vendor = ''
    if matches(mcu, '^STM32.*'):
        vendor = 'stm32'
        defs += [vendor, mcu[:7] + 'xx']
        c6 = mcu[6:7]
        if matches(c6, '0'):
            source, cortex = 'm0', '__cortex_m0__'
        elif matches(c6, '1') or matches(c6, '2'):
            source, cortex = 'm3', '__cortex_m3__'
        elif matches(c6, '3') or matches(c6, '4'):
            source, cortex = 'm4', '__cortex_m4__'
        elif matches(c6, '7'):
            source, cortex = 'm7', '__cortex_m7__'
        else:
            cortex = '__cortex_not_supported__'
        defs.append(cortex)
    else:
        for pattern, name in (('^MK.*', 'nxp'), ('^TM4C.*', 'tiva'), ('^R7.*', 'renesas'), ('^TMPM.*', 'toshiba'),
                              ('^M2354.*', 'nuvoton'), ('^(AT)?SAM.*', 'sam'), ('^MAX.*', 'adi')):
            if matches(mcu, pattern):
                vendor = name
                break
        if vendor:
            defs.append(vendor)
            if vendor == 'tiva':
                source = 'm4'
            for cores, src, cortex in CORE_BY_NAME.get(vendor, []):
                if any(matches(dev.core, c) for c in cores):
                    source = src
                    defs.append(cortex)
                    break
            else:
                if vendor in NOT_SUPPORTED_IF_NO_MATCH:
                    defs.append('__cortex_not_supported__')
    build.lib('lib_hal_ll_core', f'{ROOT}/core', defs=defs,
              sources=[f'src/{core_implementation_select(dev)}', f'src/{vendor}/{source}/hal_ll_core_port.c'])
