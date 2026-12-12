#!/usr/bin/env python3
"""Generate the MCU profile headers in msdk/profiles/ from devices.json.

One profile per device + package (+ core, for dual-core devices):
    msdk/profiles/<arch>/<vendor>/<uid>_<pins><package>[_<core>].h
and msdk/profiles/index.json, which maps each devices.json entry to its
profile (NECTO uses it to fill MSDK_CFG_MCU_PROFILE).

Every value comes from the Python port of the CMake rules (rules/), which
check_rules.py proves equal to what today's CMake build chooses, and from the
configuration contract (msdk/contract/contract.json):

  identity        MSDK_MCU_NAME, MSDK_MCU_ARCH_*, MSDK_MCU_VENDOR_*, MSDK_MCU_CORE_*,
                  MSDK_MCU_HAS_FPU, flash and RAM size
  headers         the per-MCU headers CMake reaches through include folders
                  (contract "profile_headers")
  availability    MSDK_MCU_HAS_<module>: the module library is built for the MCU
  variants        MSDK_IMPL_<x> / MSDK_SUBIMPL_<x>: the implementation_N and
                  subimplementation_M folders of the sources and pin maps CMake picks
  legacy section  every -D definition of the HAL_LL libraries, so today's sources
                  compile unchanged (minus the names msdk_legacy_map.h derives from
                  the values above); removed when the targets are converted

Usage:
    python msdk/tools/profile_gen/generate_profiles.py            # write
    python msdk/tools/profile_gen/generate_profiles.py --check    # fail if stale
"""

import argparse
import collections
import json
import pathlib
import re
import sys

HERE = pathlib.Path(__file__).resolve().parent
MSDK = HERE.parent.parent
SDK_ROOT = MSDK.parent
OUT_DIR = MSDK / 'profiles'
CONTRACT = MSDK / 'contract' / 'contract.json'
PROFILE_VERSION = 1

sys.path.insert(0, str(HERE))
from facts import oracle_facts  # noqa: E402
import rules  # noqa: E402
from rules import connectivity, display  # noqa: E402

LICENSE = (MSDK / 'include' / 'msdk_defaults.h').read_text(encoding='utf-8').split('/*!', 1)[0]

# Source and pin-map folder name -> contract variant id.
MODULE_DIRS = {
    'adc': 'ADC', 'gpio': 'GPIO', 'i2c': 'I2C', 'spi_master': 'SPI', 'tim': 'PWM', 'uart': 'UART',
    'one_wire': 'ONEWIRE', 'can': 'CAN', 'dma': 'DMA', 'rtc': 'RTC', 'sci': 'SCI', 'sau': 'SAU',
    'i3c': 'I3C', 'pps': 'PPS',
}
# HAL_LL library -> contract module id.
MODULE_LIBS = {
    'lib_hal_ll_gpio': 'GPIO', 'lib_hal_ll_uart': 'UART', 'lib_hal_ll_i2c_master': 'I2C',
    'lib_hal_ll_spi_master': 'SPI', 'lib_hal_ll_adc': 'ADC', 'lib_hal_ll_tim': 'PWM',
    'lib_hal_ll_one_wire': 'ONEWIRE', 'lib_hal_ll_can': 'CAN', 'lib_hal_ll_dma': 'DMA',
    'lib_hal_ll_rtc': 'RTC',
}
IDENT = re.compile(r'[A-Za-z_][A-Za-z0-9_]*')
SRC_RE = re.compile(r'^targets/[^/]+/mikroe/[^/]+/src/([^/]+)/(?:implementations/)?'
                    r'implementation_(\d+)/(?:subimplementation_(\d+)/)?[^/]+\.c$')
CORE_RE = re.compile(r'^targets/[^/]+/mikroe/core/src/(?:core/)?implementation_(\d+)/hal_ll_core\.c$')
PIN_MAP_RE = re.compile(r'/include/([^/]+)/hal_ll_[a-z_0-9]+_pin_map/(?:implementations/)?'
                        r'implementation_(\d+)(?:/subimplementation_(\d+))?$')


class ProfileError(Exception):
    pass


def key_of(dev):
    k = f"{dev['uid']}|{dev['package']}"
    return k + (f"|{dev['core']}" if dev.get('core') else '')


def file_stem(dev):
    pins, _, pkg = dev['package'].partition('/')
    stem = f"{dev['uid']}_{pins}{pkg}" + (f"_{dev['core']}" if dev.get('core') else '')
    return re.sub(r'[^A-Za-z0-9_]', '_', stem)


class Contract:
    def __init__(self, c):
        self.c = c
        self.arch_by_dir = {a['sdk_dir']: a['id'] for a in c['architectures']}
        self.vendor_by_dir = {(v['arch'], v['sdk_dir']): v for v in c['vendors']}
        self.core_by_db = {db: k for k in c['cores'] for db in k['db']}
        self.hw_modules = [m for m in c['modules'] if not m.get('platform')]
        # Names msdk_legacy_map.h defines from profile values or MSDK_CFG_* switches.
        self.usage = {m['legacy_usage'] for m in c['modules'] if m.get('legacy_usage')}
        self.option_legacy = {o['legacy'] for o in c['options'] if o.get('legacy')}
        # Names chosen by an option's value (e.g. the TSC2003 touch panel): set
        # by NECTO, not by the MCU, so they never go into a profile.
        self.option_legacy |= {n for o in c['options'] for names in o.get('legacy_values', {}).values()
                               for n in names}
        # The I2C modules' names for the display's touch panel (MSDK_CFG_TP_TYPE).
        self.option_legacy |= {'__TFT_NON_TSC2003__', '__TFT_RESISTIVE_TSC2003__'}

    def map_names(self, vendor, core):
        names = set(self.usage) | self.option_legacy | {'code'}
        names |= set(vendor.get('legacy') or [])
        names |= set(core.get('legacy') or [])
        return names


def derive(dev, con):
    """Profile values for one devices.json entry."""
    cfg = dev['sdk_config']
    result = rules.evaluate(dev)
    f = oracle_facts(result)
    arch = con.arch_by_dir.get(f['arch'])
    vendor = con.vendor_by_dir.get((arch, f['vendor']))
    core = con.core_by_db.get(cfg.get('CORE_NAME', ''))
    if arch is None or vendor is None or core is None:
        raise ProfileError(f"no contract id for arch {f['arch']}, vendor {f['vendor']} or core {cfg.get('CORE_NAME')}")
    if core['arch'] != arch:
        raise ProfileError(f"core {core['id']} is not an {arch} core")

    headers = {}
    for h in con.c['profile_headers']:
        if h.get('from') == 'mcu_card':
            # The MCU card the device sits on (bsp/board/CMakeLists.txt: include/mcu_cards/<card, lower case>).
            card = cfg.get('_MSDK_MCU_CARD_NAME_', '')
            if card:
                path = f"bsp/board/include/mcu_cards/{card.lower()}/{h['file']}"
                if not (SDK_ROOT / path).is_file():
                    raise ProfileError(f'MCU card header {path} not found')
                headers[h['name']] = path
            continue
        found = []
        for d in f['mcu_dirs']:
            p = SDK_ROOT / d / h['file']
            if p.is_file():
                found.append(f"{d}/{h['file']}")
        if len(found) > 1:
            raise ProfileError(f"{h['file']} found in more than one per-MCU folder: {found}")
        if found:
            headers[h['name']] = found[0]
        elif h['required']:
            raise ProfileError(f"{h['file']} not found in {f['mcu_dirs']} (the CMake build cannot compile either)")

    impl, subimpl = {}, {}

    def variant(var, n, sub):
        for table, value in ((impl, n), (subimpl, sub)):
            if value is None:
                continue
            if table.get(var, value) != value:
                raise ProfileError(f'two variants of {var}: {table[var]} and {value}')
            table[var] = value

    for s in f['sources']:
        m = CORE_RE.match(s)
        if m:
            variant('CORE', int(m.group(1)), None)
            continue
        m = SRC_RE.match(s)
        if m and m.group(1) in MODULE_DIRS:
            variant(MODULE_DIRS[m.group(1)], int(m.group(2)), int(m.group(3)) if m.group(3) else None)
    for p in f['pin_maps']:
        m = PIN_MAP_RE.search(p)
        if m and m.group(1) in MODULE_DIRS:
            variant(MODULE_DIRS[m.group(1)] + '_PIN_MAP', int(m.group(2)), int(m.group(3)) if m.group(3) else None)
    for d in f['mcu_dirs']:
        if d.endswith('/hal_ll_pps_connection_defs/HAL_LL_PPS_DEFAULT'):
            variant('PPS_CONNECTIONS', 1, None)
        elif '/hal_ll_pps_connection_defs/' in d:
            variant('PPS_CONNECTIONS', 2, None)
    for table, allowed, what in ((impl, con.c['impl_variants'], 'impl_variants'),
                                 (subimpl, con.c['subimpl_variants'], 'subimpl_variants')):
        extra = set(table) - set(allowed)
        if extra:
            raise ProfileError(f'variants missing from contract.json {what}: {sorted(extra)}')

    has = {m['id']: 0 for m in con.hw_modules}
    for lib in f['libs']:
        if lib in MODULE_LIBS:
            has[MODULE_LIBS[lib]] = 1

    # Legacy section: the union of the HAL_LL definitions (CMake passes them to
    # every library that links the module, so the HAL, DRV and API layers see
    # them too), plus global ones, minus what msdk_legacy_map.h provides.
    mapped = con.map_names(vendor, core)
    legacy, skipped = {}, []
    for d in f['defs'] + f['gdefs']:
        name, eq, value = d.partition('=')
        if not IDENT.fullmatch(name):
            skipped.append(d)
            continue
        if name in mapped:
            continue
        value = value if eq else '1'
        if legacy.get(name, value) != value:
            raise ProfileError(f'{name} has two values: {legacy[name]!r} and {value!r}')
        legacy[name] = value

    mcu = cfg['MCU_NAME']
    usb = connectivity.has_usb(mcu)
    device_macro = connectivity.usb_device_macro(mcu) if usb else None
    if device_macro:
        legacy.setdefault(device_macro, '1')  # CMake writes it into tusb_config.h

    eth = connectivity.has_eth(mcu)
    if eth and connectivity.eth_device_macro(mcu):
        legacy.setdefault(connectivity.eth_device_macro(mcu), '1')  # for the vendor headers CycloneTCP uses

    dip = re.fullmatch(r'DIP(\d+)', cfg.get('_MSDK_DIP_SOCKET_TYPE_', '').upper())

    card = cfg.get('_MSDK_MCU_CARD_NAME_', '')

    return {
        'dip': int(dip.group(1)) if dip else 0,
        'card_tft_bus': display.card_bus(card), 'card_no_tft': display.card_without_tft(card),
        'adc_resolution': rules.adc_resolution(rules.Device(dev)),
        'mcu': cfg['MCU_NAME'], 'arch': arch, 'vendor': vendor['id'], 'core': core['id'],
        'fpu': 1 if cfg.get('CORE_NAME') in con.c['fpu_db_cores'] else 0,
        'flash': dev.get('flash', 0), 'ram': dev.get('ram', 0),
        'headers': headers, 'has': has, 'impl': impl, 'subimpl': subimpl,
        'usb': (connectivity.tusb_mcu(mcu), *connectivity.usb_isr(mcu)) if usb else None,
        'usb_hw': f'{connectivity.USB_HW_DIR}/{connectivity.usb_hw_folder(mcu)}/usb_hw.h',
        'usb_pic32mx460': connectivity.usb_pic32mx460_driver(mcu),
        'usb_hxtal': connectivity.usb_hxtal_hz(card),
        'eth': connectivity.eth_driver(mcu) if eth else None,
        'eth_hw': f'{connectivity.HW_ETH_DIR}/{connectivity.eth_hw_folder(mcu)}/hw_eth.h',
        'eth_stm32': connectivity.eth_stm32_family(mcu), 'eth_fsl': connectivity.eth_fsl_folder(mcu),
        'eth_phy': connectivity.eth_phy(cfg),
        'legacy': legacy, 'skipped': skipped, 'core_macros': f['core_macros'],
        'sdk_dirs': (f['arch'], f['vendor']),
    }


def value(name, v):
    return f'#ifndef {name}\n#define {name} {v}\n#endif\n'


def num(v, suffix=''):
    return f'({v}{suffix})'


def render(dev, p, stem):
    o = []
    o.append(LICENSE.rstrip('\n') + '\n')
    pkg = dev['package'] + (f", core {dev['core']}" if dev.get('core') else '')
    o.append('/*!\n'
             f' * @file  {stem}.h\n'
             f" * @brief mikroSDK MCU profile: {dev['uid']} ({pkg}).\n"
             ' *\n'
             ' * GENERATED by msdk/tools/profile_gen/generate_profiles.py: do not edit.\n'
             ' * The values are what the CMake build derives for this device today\n'
             ' * (proven by msdk/tools/profile_gen/check_rules.py). Every value is\n'
             ' * wrapped in #ifndef, so the user section can override it.\n'
             ' */\n\n')
    guard = f'MSDK_PROFILE_{stem.upper()}_H'
    o.append(f'#ifndef {guard}\n#define {guard}\n\n')
    o.append(value('MSDK_PROFILE_VERSION', num(PROFILE_VERSION)))
    o.append('\n/* Identity */\n')
    o.append(value('MSDK_MCU_NAME', f'"{p["mcu"]}"'))
    o.append(value(f"MSDK_MCU_ARCH_{p['arch']}", num(1)))
    o.append(value(f"MSDK_MCU_VENDOR_{p['vendor']}", num(1)))
    o.append(value(f"MSDK_MCU_CORE_{p['core']}", num(1)))
    o.append(value('MSDK_MCU_HAS_FPU', num(p['fpu'])))
    o.append('\n/* Memory (bytes) */\n')
    o.append(value('MSDK_MCU_FLASH_SIZE', num(p['flash'], 'UL')))
    o.append(value('MSDK_MCU_RAM_SIZE', num(p['ram'], 'UL')))
    if p['dip']:
        o.append('\n/* DIP socket the device sits in on DIP-socket boards (pin count) */\n')
        o.append(value('MSDK_MCU_DIP_SOCKET', num(p['dip'])))
    if p['card_tft_bus'] != 16 or p['card_no_tft']:
        o.append('\n/* TFT connector of the MCU card */\n')
        if p['card_tft_bus'] != 16:
            o.append(value('MSDK_MCU_CARD_TFT_BUS', num(p['card_tft_bus'])))
        if p['card_no_tft']:
            o.append(value('MSDK_MCU_CARD_NO_TFT', num(1)))
    o.append('\n/* Per-MCU headers (replace the per-MCU include folders) */\n')
    for name, path in p['headers'].items():
        o.append(value(name, f'"{path}"'))
    o.append('\n/* Peripheral availability */\n')
    for mod, v in p['has'].items():
        o.append(value(f'MSDK_MCU_HAS_{mod}', num(v)))
    if p['usb']:
        tusb_mcu, isr, attribute = p['usb']
        o.append('\n/* USB device port (TinyUSB) */\n')
        o.append(value('MSDK_MCU_HAS_USB', num(1)))
        o.append(value('MSDK_USB_TUSB_MCU', tusb_mcu))
        o.append(value('MSDK_USB_ISR', isr))
        if attribute:
            o.append(value('MSDK_USB_ISR_ATTRIBUTE', attribute))
        o.append(value('MSDK_USB_HW_HEADER', f'"{p["usb_hw"]}"'))
        if p['usb_pic32mx460']:
            o.append(value('MSDK_USB_PIC32MX460_DRIVER', num(1)))
        if p['usb_hxtal']:
            o.append(value('MSDK_USB_HXTAL_HZ', num(p['usb_hxtal'], 'UL')))
    if p['eth']:
        o.append('\n/* Ethernet MAC (CycloneTCP) */\n')
        o.append(value('MSDK_MCU_HAS_ETH', num(1)))
        o.append(value('MSDK_ETH_DRIVER', f"{p['eth']}EthDriver"))
        o.append(value('MSDK_ETH_DRIVER_HEADER', f'"{connectivity.MAC_DRIVER_DIR}/{p["eth"]}_eth_driver.h"'))
        o.append(value('MSDK_ETH_DRIVER_SOURCE', f'"{connectivity.MAC_DRIVER_DIR}/{p["eth"]}_eth_driver.c"'))
        o.append(value('MSDK_ETH_HW_HEADER', f'"{p["eth_hw"]}"'))
        if p['eth_stm32']:
            o.append(value('MSDK_ETH_STM32_FAMILY', num(p['eth_stm32'])))
        if p['eth_fsl']:
            o.append(value('MSDK_ETH_FSL_HEADER', f'"{p["eth_fsl"]}/fsl_device_registers.h"'))
        if p['eth_phy']:
            o.append(value('MSDK_MCU_CARD_ETH_PHY', p['eth_phy']))
    o.append('\n/* Default ADC resolution of the HAL and DRV layers (bits) */\n')
    o.append(value('MSDK_MCU_ADC_RESOLUTION', num(p['adc_resolution'])))
    o.append('\n/* Implementation variants (folders implementation_N / subimplementation_M) */\n')
    for var, v in sorted(p['impl'].items()):
        o.append(value(f'MSDK_IMPL_{var}', num(v)))
    for var, v in sorted(p['subimpl'].items()):
        o.append(value(f'MSDK_SUBIMPL_{var}', num(v)))
    o.append('\n/* ------------------------------------------------------------------------ */\n'
             '/* TRANSITIONAL legacy section: the -D definitions of the CMake build, which */\n'
             '/* today\'s sources test. Names msdk_legacy_map.h derives from the values    */\n'
             '/* above are left out. Removed when the targets are converted.              */\n'
             '/* ------------------------------------------------------------------------ */\n')
    for name in sorted(p['legacy']):
        v = p['legacy'][name]
        o.append(f'#define {name} {v}'.rstrip() + '\n')
    for d in p['skipped']:
        o.append(f'/* Not a macro name, left out: CMake passes -D{d} */\n')
    if p['core_macros']:
        o.append('\n/* dsPIC core macros (generated into core/include/hal_ll_core_macros.h today) */\n')
        o += [m + '\n' for m in p['core_macros']]
    o.append(f'\n#endif /* {guard} */\n')
    o.append('// ------------------------------------------------------------------------- END\n')
    return ''.join(o)


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument('--check', action='store_true', help='fail if a profile is missing, stale or extra')
    parser.add_argument('-k', dest='only', help='only devices whose key contains this text (no index, no cleanup)')
    args = parser.parse_args()

    con = Contract(json.loads(CONTRACT.read_text(encoding='utf-8')))
    devices = json.loads((HERE / 'devices.json').read_text(encoding='utf-8'))['devices']
    if args.only:
        devices = [d for d in devices if args.only in key_of(d)]

    wanted, index, errors = {}, [], []
    stems = collections.Counter(file_stem(d) for d in devices)
    for dev in devices:
        k = key_of(dev)
        stem = file_stem(dev)
        if stems[stem] > 1:
            errors.append(f'{k}: profile name {stem} is not unique')
            continue
        try:
            p = derive(dev, con)
        except (ProfileError, ValueError, NotImplementedError) as e:
            errors.append(f'{k}: {e}')
            continue
        rel = pathlib.PurePosixPath('msdk/profiles', *p['sdk_dirs'], stem + '.h')
        wanted[SDK_ROOT / rel] = render(dev, p, stem)
        entry = {'uid': dev['uid'], 'package': dev['package']}
        if dev.get('core'):
            entry['core'] = dev['core']
        entry.update({'profile': str(rel), 'manifest': f"{p['sdk_dirs'][0]}_{p['sdk_dirs'][1]}"})
        index.append(entry)

    files = dict(wanted)
    if not args.only:
        doc = {'comment': 'Generated by msdk/tools/profile_gen/generate_profiles.py. Maps each device + package '
                          '(+ core) to its MCU profile (MSDK_CFG_MCU_PROFILE) and its file list (msdk/manifest/<manifest>.json).',
               'profile_version': PROFILE_VERSION,
               'skipped': errors,
               'profiles': index}
        files[OUT_DIR / 'index.json'] = json.dumps(doc, indent=1, ensure_ascii=False) + '\n'

    existing = set(OUT_DIR.rglob('*.h')) if not args.only else set()
    stale = [p for p, text in files.items() if not p.is_file() or p.read_text(encoding='utf-8') != text]
    extra = sorted(existing - set(files))

    if args.check:
        for p in stale[:20]:
            print(f'stale or missing: {p.relative_to(SDK_ROOT).as_posix()}')
        for p in extra[:20]:
            print(f'not generated:    {p.relative_to(SDK_ROOT).as_posix()}')
        print(f'{len(files)} files checked, {len(stale)} stale or missing, {len(extra)} not generated, '
              f'{len(errors)} devices skipped')
        return 1 if (stale or extra) else 0

    for p in stale:
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_text(files[p], encoding='utf-8', newline='\n')
    for p in extra:
        p.unlink()
    print(f'{len(wanted)} profiles ({len(stale)} written, {len(extra)} removed); {len(errors)} devices skipped')
    for e in errors:
        print(f'  skipped {e}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
