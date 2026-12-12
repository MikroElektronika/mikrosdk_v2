#!/usr/bin/env python3
"""Prove the fixed USB and Ethernet files against the ones CMake generates.

CMake writes tusb_config.h, usb_isr_routines.c/.h (TinyUSB) and eth_driver.h
(CycloneTCP) per MCU. The header-configured build has fixed files instead
(msdk/compat/, msdk/src/) that take the MCU's values from its profile. For
every MCU name, this runs today's CMake functions (cmake_generated.cmake) and
checks that

  - the profiles say the MCU has USB and Ethernet exactly where CMake does;
  - a program that includes the three headers gets the same macros and
    declarations, and usb_isr_routines.c preprocesses to the same text;
  - the profile names the usb_hw.h CMake uses, and the TinyUSB device drivers
    whose own #if is true are the ones CMake builds.

Every profile of an MCU (one per package) must give the same values, so one
of them is preprocessed. tusb.h, mcu.h and the MAC driver headers are stubs:
only the generated files and the selection are compared here.

TRANSITIONAL: deleted together with the CMake build.

Usage:
    python msdk/tools/profile_gen/check_generated.py --cmake PATH/cmake --cc gcc --out DIR [-j N] [-k TEXT]
"""

import argparse
import concurrent.futures
import json
import os
import pathlib
import re
import shlex
import shutil
import subprocess
import sys

from oracle import SDK_ROOT
from rules.connectivity import MAC_DRIVER_DIR, USB_HW_DIR

HERE = pathlib.Path(__file__).resolve().parent
VALUE_RE = re.compile(r'^#define (MSDK_(?:MCU_HAS_USB|MCU_HAS_ETH|USB_\w+|ETH_\w+)) (.*)$', re.M)
DIRECTIVE = re.compile(r'#\s*(define|undef)\s+(\w+)(.*)')
CONFIG = '#define MSDK_CFG_MCU_CLOCK_MHZ 48\n'  # OSC in cmake_generated.cmake
USB_GROUP = json.loads((SDK_ROOT / 'msdk/manifest/groups/usb.json').read_text(encoding='utf-8'))
PORTABLE = 'thirdparty/usb/tinyusb/lib/portable/'
PIC_WRAPPER = 'msdk/src/usb_dcd_pic.c'
# Our configuration, and the include guard of CMake's eth_driver.h.
IGNORED = re.compile(r'^(MSDK_\w+|__ETH_DRIVER_H__)$')


def contents(cmd):
    """({macro: value}, text) of a source, or None and the compiler's message."""
    r = subprocess.run(cmd, capture_output=True, text=True, encoding='utf-8', errors='replace')
    if r.returncode != 0:
        return None, (r.stdout + r.stderr)[-500:]
    macros, text = {}, []
    for line in r.stdout.splitlines():
        m = DIRECTIVE.match(line)
        if m and m.group(1) == 'undef':
            macros.pop(m.group(2), None)
        elif m:
            macros[m.group(2)] = m.group(3).strip()
        elif line.strip() and not (line.startswith('# ') or line.startswith('#line')):
            text.append(line)
    return {k: v for k, v in macros.items() if not IGNORED.match(k)}, ' '.join(' '.join(text).split())


def driver_condition(path):
    """The #if around the whole driver: the first one after it includes tusb_option.h."""
    text = (SDK_ROOT / path).read_text(encoding='utf-8').replace('\\\n', ' ')
    text = text[text.index('#include "tusb_option.h"'):]
    return next(m.group(1) for m in re.finditer(r'^#if\s(.*)$', text, re.M))


def drivers_to_check():
    """[(TinyUSB driver, #if lines that are true when the new build compiles its body)]"""
    out = [(s[len(PORTABLE):], driver_condition(s)) for s in USB_GROUP['sources'] if s.startswith(PORTABLE)]
    for name, value in (('microchip/pic/dcd_pic.c', 0), ('microchip/pic32mx460/dcd_pic32mx460.c', 1)):
        assert PIC_WRAPPER in USB_GROUP['sources'] and name in (SDK_ROOT / PIC_WRAPPER).read_text(encoding='utf-8')
        out.append((name, f'(MSDK_USB_PIC32MX460_DRIVER == {value}) && ({driver_condition(PORTABLE + name)})'))
    return out


DRIVERS = drivers_to_check()


def check_usb_files(gen, values, work, new):
    """usb_hw.h and the TinyUSB device drivers: the same as CMake's. Host drivers (hcd_*) are empty in both."""
    folder, files = (gen / 'usb.txt').read_text(encoding='utf-8').split()
    problems = []
    if values.get('MSDK_USB_HW_HEADER') != f'"{USB_HW_DIR}/{folder}/usb_hw.h"':
        problems.append(f'usb_hw.h: CMake {folder}, profile {values.get("MSDK_USB_HW_HEADER")}')
    probe = work / 'drivers.c'
    probe.write_text('#include "tusb_option.h"\n' + ''.join(
        f'#if {condition}\nMSDK_ACTIVE_DRIVER_{i}\n#endif\n' for i, (_, condition) in enumerate(DRIVERS)),
        encoding='utf-8')
    lib = [x for d in USB_GROUP['include_dirs'] for x in ('-I', str(SDK_ROOT / d))]
    macros, text = contents([*new, *lib, str(probe)])
    if macros is None:
        return problems + [f'TinyUSB configuration: {text}']
    active = {DRIVERS[int(i)][0] for i in re.findall(r'MSDK_ACTIVE_DRIVER_(\d+)', text)}
    cmake = {f for f in files.split(';') if not pathlib.PurePosixPath(f).name.startswith('hcd_')}
    if active != cmake:
        problems.append(f'TinyUSB drivers: CMake {sorted(cmake)}, headers {sorted(active)}')
    return problems


def check(mcu, profiles, args):
    gen = args.out / 'cmake' / mcu
    has = (gen / 'has.txt').read_text(encoding='utf-8').split()
    usb, eth = has[0] == 'true', has[1] == 'true'
    # MSDK_USB_HXTAL_HZ depends on the MCU card, not on the MCU: check_targets.py compares it.
    values = {tuple(x for x in VALUE_RE.findall((SDK_ROOT / p).read_text(encoding='utf-8'))
                    if x[0] != 'MSDK_USB_HXTAL_HZ') for p in profiles}
    if len(values) != 1:
        return ['the profiles of its packages differ']
    v = dict(values.pop())
    got = (v.get('MSDK_MCU_HAS_USB') == '(1)', v.get('MSDK_MCU_HAS_ETH') == '(1)')
    if got != (usb, eth):
        return [f'USB, Ethernet: CMake {(usb, eth)}, profile {got}']
    if not (usb or eth):
        return []

    work = args.out / 'work' / mcu
    work.mkdir(parents=True, exist_ok=True)
    (work / 'msdk_user_config.h').write_text(CONFIG + '#define MSDK_CFG_USE_USB (1)\n' * usb, encoding='utf-8')
    (work / 'msdk_necto_config.h').write_text(f'#define MSDK_CFG_MCU_PROFILE "{profiles[0]}"\n', encoding='utf-8')
    headers = ['tusb_config.h', 'usb_isr_routines.h'] * usb + ['eth_driver.h'] * eth
    # msdk_config.h on both sides: what the profile defines is compared by check_rules.py.
    (work / 'main.c').write_text('#include "msdk_config.h"\n' + ''.join(f'#include "{h}"\n' for h in headers),
                                 encoding='utf-8')
    chain = ['-I', str(work), '-I', str(args.out / 'stubs'), '-I', str(SDK_ROOT / 'msdk/include')]
    flags = [args.cc, *args.cflags, '-std=gnu99', '-E', '-dD']
    old = [*flags, '-include', 'msdk_config.h', f'-I{gen}', *chain, '-I', str(SDK_ROOT)]
    if usb:
        old += [f'-D{d}=' for d in has[2].split(';')] + ['-D__PROJECT_MIKROSDK_MIKROE__=']
    new = [*flags, '-include', 'msdk_config.h', '-I', str(SDK_ROOT / 'msdk/compat'), *chain, '-I', str(SDK_ROOT)]
    problems = check_usb_files(gen, v, work, new) if usb else []
    sources = [('headers', work / 'main.c', work / 'main.c')]
    if usb:
        sources.append(('usb_isr_routines.c', gen / 'usb_isr_routines.c', SDK_ROOT / 'msdk/src/usb_isr_routines.c'))
    for name, old_src, new_src in sources:
        (om, ot), (nm, nt) = contents([*old, str(old_src)]), contents([*new, str(new_src)])
        if om is None or nm is None:
            problems.append(f'{name}: CMake {ot if om is None else "ok"} | headers {nt if nm is None else "ok"}')
            continue
        # CMake defines the STM32 device name with no value, after the profile did with 1: only #ifdef tests it.
        for k in [k for k in om if re.match(r'STM32\w+x\w+$', k) and om[k] == '' and k in nm]:
            om[k] = nm[k]
        for k in sorted(om.keys() | nm.keys()):
            # The values expand to the profile's macros: compare what they stand for.
            a, b = om.get(k), nm.get(k)
            if b in v:
                b = v[b]
            if a != b:
                problems.append(f'{name}: {k}: CMake {a!r}, headers {b!r}')
        if ot != nt:
            problems.append(f'{name}: text differs:\n      CMake   {ot[-400:]}\n      headers {nt[-400:]}')
    return problems


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument('--cmake', default='cmake')
    parser.add_argument('--cc', default='gcc')
    parser.add_argument('--cflags', default='')
    parser.add_argument('--out', required=True, type=pathlib.Path, help='scratch folder')
    parser.add_argument('-k', dest='only', help='only MCU names containing this text')
    parser.add_argument('-j', type=int, default=os.cpu_count() or 4)
    args = parser.parse_args()
    args.cflags = shlex.split(args.cflags)
    args.out = args.out.resolve()

    names = {(d['uid'], d['package'], d.get('core')): d['sdk_config'] for d in
             json.loads((HERE / 'devices.json').read_text(encoding='utf-8'))['devices']}
    by_mcu, cores = {}, {}
    for p in json.loads((SDK_ROOT / 'msdk/profiles/index.json').read_text(encoding='utf-8'))['profiles']:
        cfg = names[(p['uid'], p['package'], p.get('core'))]
        mcu = cfg['MCU_NAME']
        cores[mcu] = cfg['CORE_NAME']  # only its architecture matters: the same for every core of an MCU
        if not args.only or args.only in mcu:
            by_mcu.setdefault(mcu, []).append(p['profile'])

    for d in ('cmake', 'work'):
        shutil.rmtree(args.out / d, ignore_errors=True)
    # CMake's eth_driver.h finds the MAC driver in CycloneTCP's folder, the new one from the SDK root.
    macs = [args.out / 'stubs' / d for d in ('drivers/mac', MAC_DRIVER_DIR)]
    for d in macs:
        d.mkdir(parents=True, exist_ok=True)
    (args.out / 'stubs' / 'tusb.h').write_text('#include <stdint.h>\n#include "tusb_config.h"\n', encoding='utf-8')
    (args.out / 'stubs' / 'mcu.h').write_text('', encoding='utf-8')
    for f in (SDK_ROOT / MAC_DRIVER_DIR).glob('*_eth_driver.h'):
        for d in macs:
            (d / f.name).write_text(f'extern const int stub_{f.stem};\n', encoding='utf-8')
    if not any(macs[0].iterdir()):
        raise SystemExit('no CycloneTCP MAC drivers found')
    (args.out / 'mcus.txt').write_text(''.join(f'{m} {cores[m]}\n' for m in sorted(by_mcu)), encoding='utf-8')
    r = subprocess.run([args.cmake, f'-DSDK_ROOT={SDK_ROOT.as_posix()}', f'-DOUT={(args.out / "cmake").as_posix()}',
                        f'-DMCU_LIST={(args.out / "mcus.txt").as_posix()}', '-P', str(HERE / 'cmake_generated.cmake')],
                       capture_output=True, text=True)
    if r.returncode != 0:
        raise SystemExit(f'CMake failed:\n{r.stderr[-1500:]}')

    failed = {}
    with concurrent.futures.ThreadPoolExecutor(args.j) as pool:
        futs = {pool.submit(check, m, p, args): m for m, p in by_mcu.items()}
        for f in concurrent.futures.as_completed(futs):
            if f.result():
                failed[futs[f]] = f.result()
    for mcu in sorted(failed)[:20]:
        print(f'FAIL  {mcu}')
        for p in failed[mcu][:6]:
            print(f'    {p}')
    has = [(args.out / 'cmake' / m / 'has.txt').read_text(encoding='utf-8').split() for m in by_mcu]
    print(f'{len(by_mcu) - len(failed)} of {len(by_mcu)} MCUs equal to CMake, {len(failed)} differ '
          f'({sum(h[0] == "true" for h in has)} with USB, {sum(h[1] == "true" for h in has)} with Ethernet)')
    return 1 if failed or not by_mcu else 0


if __name__ == '__main__':
    sys.exit(main())
