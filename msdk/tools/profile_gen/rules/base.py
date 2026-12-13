"""Shared pieces of the Python port of the SDK's CMake target rules.

Each vendor module mirrors its CMakeLists.txt files: one function per
library, in the same order and with the same conditions, so a reviewer can
read the two side by side. They fill a Build in the same shape as the CMake
oracle's output, and facts.oracle_facts() normalises both the same way.

Only what the facts use is recorded: sources, definitions, and the include
folders that select something (pin maps, per-MCU folders).

Behaviour is ported as CMake actually behaves, bugs included (they are
listed in branch_notes/PHASE2_RESULTS.md); the equivalence test proves it.
"""

import re


def matches(text, pattern):
    """CMake if(<text> MATCHES <pattern>): an unanchored regex search.
    CMake regexes have no {n} quantifier: '{' and '}' are literal characters."""
    return re.search(cmake_regex(pattern), text or '') is not None


def cmake_regex(pattern):
    return pattern.replace('{', r'\{').replace('}', r'\}')


class Device:
    """The configuration NECTO passes to the CMake build (devices.json entry)."""

    def __init__(self, entry):
        cfg = entry['sdk_config']
        self.cfg = cfg
        self.mcu = cfg.get('MCU_NAME', '')
        self.core = cfg.get('CORE_NAME', '')
        self.package = cfg.get('_MSDK_PACKAGE_NAME_', '')

    def get(self, name, default=None):
        return self.cfg.get(name, default)


class Build:
    """Libraries in the oracle's format: {'libs': {...}, 'gdefs': [...], 'configured': [...]}."""

    def __init__(self):
        self.libs = {}
        self.gdefs = []
        self.configured = []
        self.core_macros = []

    def lib(self, name, base, sources=(), defs=(), incs=(), kind='STATIC'):
        """Add a library. base: its CMakeLists folder (relative to the SDK root);
        sources and incs are relative to base, as in the CMakeLists."""
        entry = self.libs.setdefault(name, {'kind': kind, 'sources': [], 'defs': [], 'incs': [], 'links': []})
        for s in sources:
            if s:
                p = norm(base + '/' + s)
                if p not in entry['sources']:
                    entry['sources'].append(p)
        for d in defs:
            if d and d not in entry['defs']:
                entry['defs'].append(d)
        for i in incs:
            if i:
                p = norm(base + '/' + i)
                if p not in entry['incs']:
                    entry['incs'].append(p)
        return entry

    def result(self):
        return {'ok': True, 'libs': self.libs, 'gdefs': self.gdefs, 'configured': self.configured,
                'core_macros': self.core_macros}


def norm(path):
    """Collapse '.' and '..' like get_filename_component(ABSOLUTE)."""
    out = []
    for part in path.replace('\\', '/').split('/'):
        if part in ('', '.'):
            continue
        if part == '..':
            if out:
                out.pop()
        else:
            out.append(part)
    return '/'.join(out)


# ------------------------------------------------------- cmake/utils.cmake

def find_cortex(dev):
    """find_cortex(): REPLACES the caller's list (it reads the list's name, not
    its contents) with this result. Only a '0' as 7th character is recognised. The other
    branches test CMAKE_MATCH_1 after a failed MATCHES has cleared it, so they
    never match. PARENT_SCOPE is appended too (ignored by the facts)."""
    if len(dev.mcu) >= 7 and dev.mcu[6] == '0':
        return ['__cortex_m0__', 'PARENT_SCOPE']
    if len(dev.mcu) >= 7:
        return ['__cortex_not_supported__', 'PARENT_SCOPE']
    return []


def find_mcu_header_path(dev):
    """find_mcu_header_path(): REPLACES the caller's list with these family
    names (like find_cortex), and returns the first 7 characters of the MCU name."""
    mcu = dev.mcu
    return [mcu[:-2] + 'xx', mcu[:8] + 'x', mcu[:7] + 'xx'], mcu[:7]


def tft_def(dev):
    """The TSC2003 touch controller check the I2C CMakeLists share."""
    tp = dev.get('_MSDK_TFT_TP_')
    if tp is not None and matches(tp, '__TP_TSC2003__'):
        return '__TFT_RESISTIVE_TSC2003__'
    return '__TFT_NON_TSC2003__'


def find_chip_architecture(dev):
    mcu, core = dev.mcu, dev.core
    if any(matches(core, c) for c in ('M0', 'M23', 'M3', 'M4', 'M7', 'M85')):
        if matches(mcu, r'^(STM|MK|TM4C|(AT)?SAM|R7|TMPM|M2354|MAX|AD)'):
            return 'arm'
        return 'UNSUPPORTED_CHIP_SELECTED_FOR_FOLLOWING_IMPLEMENTATION'
    if matches(core, 'P18'):
        if matches(mcu, PIC18_ARCH_1) or matches(mcu, PIC18_ARCH_2):
            return 'pic_8bit'
        return 'UNSUPPORTED_CHIP_SELECTED_FOR_FOLLOWING_IMPLEMENTATION'
    if matches(core, 'MIPS32') or matches(core, 'MICROAPTIV'):
        if matches(mcu, r'(^PIC32MX[1-7][1-79][045]F(512|256|128|064|032|016)[HLBCD]B?$|'
                        r'^PIC32MZ(0512|1024|2048)E[FC][FEHMGK](064|100|124|144)$)'):
            return 'pic_32bit'
        return 'UNSUPPORTED_CHIP_SELECTED_FOR_FOLLOWING_IMPLEMENTATION'
    if matches(core, 'RISCV'):
        return 'riscv'
    if matches(core, 'DSPIC'):
        return 'pic_16bit'
    if matches(core, 'GT64K') or matches(core, 'LTE64K'):
        return 'avr_8bit'
    if matches(mcu, '^R5F5'):
        return 'rx'
    return '__chip_error__'


PIC18_ARCH_1 = (r'^PIC18F[2-6][^4]K4.$|^PIC18LF[2-6][^4]K4.$|^PIC18.+K80$|^PIC18.+[24].+K50$|^PIC18.+J94$|'
                r'^PIC18.+2[^4]J[5][03]$|^PIC18.+4[4-7]J[5][03]$|^PIC18.+[68][5-7]J[59][03]$|'
                r'^PIC18F[568][567]J10$|^PIC18.+J1[356]$|^PIC18.+J[6][05]$|^PIC18F[68]6J55$|'
                r'^PIC18F.+J[57][25]$|^PIC18F[24]6K20$|^PIC18.+K90$|^PIC18.+[2468][6]K22$|'
                r'^PIC18.+[68][57]K22$|^PIC18.+[268][5-9]J11$|^PIC18.+[24][456]J11$|'
                r'^PIC18F[68][5-7]J11$|^PIC18.+[2][4][^1][58].+$|^PIC18.+25[5][03]$')
PIC18_ARCH_2 = (r'^PIC18.+25[128][5]$|^PIC18.+26[8][025]$|^PIC18.+26[12][0]$|^PIC18.+445[58]$|'
                r'^PIC18.+45.+[5]$|^PIC18.+455[03]$|^PIC18.+46[128][025]$|^PIC18.+65[28][057]$|'
                r'^PIC18.+66[28][01278]$|^PIC18.+67[2][023]$|^PIC18.+85[28][057]$|^PIC18.+8[67][28].+$|'
                r'^PIC18.+245[58]$|^PIC18.+45K22|^PIC18F[245][5-7]Q43$|^PIC18F[24][4-7]Q10$|'
                r'^PIC18F[245][5-7]Q8[34]$')

CAN_MCUS = (r'(^STM32(F(0([47](2|8G)|9[18])|10[357]|2[01]|3[023579][2-9]|4[0-467][2-9]|7[2-7])|L4[3-9A-Z]).+$)',
            r'(^GD32.+$)', r'(^TM4C.+$)', r'^PIC18L?F[2468][0-9]K?8[0-9]$',
            r'(^(ds)?PIC(24|33)(FJ(64GP[57]|128GP[57]|256GP)|EP(256(GU|MU)|512(M[CU]8))).+$|'
            r'PIC24HJ(64|128|256)GP[56][01][06]A?)|PIC24EP512G[PU]8.+',
            r'(^MK(V(4|5[68]F[15][1M][02]VL)|6(4F(N1M0V|X5)|0D(N[25][15][26]V[LM][DQ]|X256V[LM][QD])|6)).+$)',
            r'^PIC32M(Z[0-9]+EF[FKHM].+|X[75].+)$')
CAN_EXCLUDED = (r'STM32F048G6Ux|STM32F091RCIx|STM32F098RCIx|STM32F427AGIx|STM32F427AIIx|STM32F429AGIx|'
                r'STM32F429AIIx|STM32F437AIIx|STM32F439AIIx|STM32F469AEIx|STM32F469AEYx|STM32F469AGIx|'
                r'STM32F469AGYx|STM32F469AIIx|STM32F469AIYx|STM32F479AGIx|STM32F479AGYx|STM32F479AIIx|'
                r'STM32F479AIYx|STM32F722ICHx|STM32F722IEHx|STM32F723ICHx|STM32F723IEHx|STM32F723ZCJx|'
                r'STM32F723ZEJx|STM32F732IEHx|STM32F733IEHx|STM32F733ZEJx|STM32F745IEHx|STM32F745IGHx|'
                r'STM32F746IEHx|STM32F746IGHx|STM32F756IGHx|STM32F765IGHx|STM32F765IIHx|STM32F767IGHx|'
                r'STM32F767IIHx|STM32F777IIHx|STM32F777IIHx|STM32L431VCHx|STM32L433VCHx|STM32L443VCHx|'
                r'STM32L451VCHx|STM32L451VEHx|STM32L452VCHx|STM32L452VEHx|STM32L462VEHx')


def set_module_support(dev):
    """set_module_support(): the modules built for the MCU (msdk_* names)."""
    mcu, core = dev.mcu, dev.core
    can = dma = rtc = False
    if any(matches(mcu, p) for p in CAN_MCUS):
        if not matches(mcu + dev.package, CAN_EXCLUDED):
            can = True
    if (matches(mcu, '^MK.+') or matches(mcu, '^STM32.+$') or matches(core, 'RISCV') or
            matches(mcu, '^TM4C12.+$') or matches(mcu, '^PIC18.+K42$') or matches(mcu, '^PIC18.+7Q43$') or
            matches(mcu, '^PIC32.+')):
        if not matches(mcu, '^PIC32MX(3|4)20F.+'):
            dma = True
    if matches(mcu, r'^(STM32|PIC32|GD32|MK[0-9]|TM4C12(3[137BG]|9)).+'):
        rtc = True
    mods = ['msdk_adc', 'msdk_gpio_in', 'msdk_gpio_out', 'msdk_gpio_port', 'msdk_i2c_master',
            'msdk_pwm', 'msdk_spi_master', 'msdk_uart', 'msdk_onewire']
    if can:
        mods.append('msdk_can')
    if dma:
        mods.append('msdk_dma')
    if rtc:
        mods.append('msdk_rtc')
    return mods


def adc_resolution(dev):
    """set_resolution(): default ADC resolution of the HAL and DRV layers, in bits."""
    mcu, arch = dev.mcu, find_chip_architecture(dev)
    if arch == 'pic_32bit':
        return 10 if matches(mcu, '^PIC32M[XZ](.+)$') else 12
    if arch == 'avr_8bit':
        return 12 if matches(mcu, '^ATXMEGA.+') else 10
    if arch == 'pic_8bit':
        last3 = mcu[-3:]
        if last3 == 'J94':
            return 12
        if last3 == 'K50' or matches(mcu, '(^PIC18(((.+)4[56]K22$)|((.+)26K22$)))'):
            return 10
        if last3 in ('K22', 'K80', 'K90', 'K42', 'Q43', 'J55') or mcu[-5:] in ('66J16', '86J16'):
            return 12
        return 10
    if arch in ('arm', 'riscv', 'pic_16bit', 'rx'):
        return 12
    return 0  # RESOLUTION_NOT_SET


def core_implementation_select(dev):
    if find_chip_architecture(dev) == 'arm':
        if matches(dev.mcu, r'(^STM32.*)|(^MK.*)|(^TM4C.*)|(^(AT)?SAM.*)|(^R7.+)|(^TMPM.+)|(^M2354.+)|^(AD|MAX).+'):
            return 'core/implementation_1/hal_ll_core.c'
        return 'core/implementation_2/hal_ll_core.c'
    if matches(dev.mcu, r'(^AT.*)|(^PIC18.*)|(^PIC32.*)|(^(ds)?PIC(24|30|33).*)|(^GD32VF.*)|(^R5F5.*)'):
        return 'implementation_1/hal_ll_core.c'
    return 'implementation_2/hal_ll_core.c'


def errata_check(dev):
    return ['PIC32MZxEC_ERRATA'] if matches(dev.mcu, r'^PIC32.+EC.+$') else []


DISPATCH = ('msdk_adc', 'msdk_gpio_in', 'msdk_i2c_master', 'msdk_pwm', 'msdk_spi_master', 'msdk_uart',
            'msdk_onewire', 'msdk_can', 'msdk_dma', 'msdk_rtc')


def dispatch(dev, b, base, modules):
    """The <vendor>/CMakeLists.txt every target shares: src/hal_ll, then each
    module folder whose msdk_* name set_module_support() lists, in this order.
    modules maps msdk_* names to the functions that port the module folders."""
    b.lib('lib_hal_ll', base + '/hal_ll', kind='INTERFACE')
    supported = set_module_support(dev)
    for name in DISPATCH:
        if name in supported:
            if name not in modules:
                raise NotImplementedError(f'{base}: {name} is supported but has no ported folder')
            modules[name](dev, b)
