#!/usr/bin/env python3
"""Prove the fixed USB and Ethernet files against the ones CMake generates.

CMake writes tusb_config.h, usb_isr_routines.c/.h (TinyUSB) and eth_driver.h
(CycloneTCP) per MCU. The header-configured build has fixed files instead
(msdk/compat/, msdk/src/) that take the MCU's values from its profile. For
every MCU name, this runs today's CMake functions (cmake_generated.cmake) and
checks that

  - the profiles say the MCU has USB and Ethernet exactly where CMake does;
  - a program that includes the three headers gets the same macros and
    declarations, and usb_isr_routines.c preprocesses to the same text.

Every profile of an MCU (one per package) must give the same values, so one
of them is preprocessed. tusb.h and the MAC driver headers are stubs: only the
generated files are compared here.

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
from rules.connectivity import MAC_DRIVER_DIR

HERE = pathlib.Path(__file__).resolve().parent
VALUE_RE = re.compile(r'^#define (MSDK_(?:MCU_HAS_USB|MCU_HAS_ETH|USB_\w+|ETH_\w+)) (.*)$', re.M)
DIRECTIVE = re.compile(r'#\s*(define|undef)\s+(\w+)(.*)')
CLOCK = '#define MSDK_CFG_MCU_CLOCK_MHZ 48\n'  # OSC in cmake_generated.cmake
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


def check(mcu, profiles, args):
    gen = args.out / 'cmake' / mcu
    has = (gen / 'has.txt').read_text(encoding='utf-8').split()
    usb, eth = has[0] == 'true', has[1] == 'true'
    values = {tuple(VALUE_RE.findall((SDK_ROOT / p).read_text(encoding='utf-8'))) for p in profiles}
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
    (work / 'msdk_user_config.h').write_text(CLOCK, encoding='utf-8')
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
    problems = []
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
