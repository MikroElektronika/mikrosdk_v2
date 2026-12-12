#!/usr/bin/env python3
"""Prove the display values that depend on the board and the MCU card against CMake.

For every board + device pair with different inputs, this runs today's
components/tft7, components/tft8 and middleware/tp_mikroe CMake files in
script mode (cmake_oracle.cmake), and preprocesses msdk_config.h with the
device's profile and the board header, once with an EasyTFT and once with a
TFT board. Both must define the same:
  - bus width and pin-map macro of the display connector (tft7 and tft8);
  - ADC pins, rotation, reference and transistor logic of the touch panel.

TRANSITIONAL: deleted together with the CMake build.

Usage:
    python msdk/tools/profile_gen/check_displays.py --cmake PATH/cmake --cc gcc --out DIR [-j N] [-k TEXT]
"""

import argparse
import concurrent.futures
import json
import os
import pathlib
import re
import shlex
import subprocess
import sys

import displays
from oracle import DRIVER, SDK_ROOT, parse
from rules import board

SUBDIRS = 'components/tft7/lib;components/tft8/lib;middleware/tp_mikroe/lib'
NAMES = {'tft7': ('__8_bit_interface__', '__16_bit_interface__', 'TFT_MAP_PINOUTS'),
         'tft8': ('__8_bit_interface__', '__16_bit_interface__', 'TFT_MAP_PINOUTS'),
         'tp_mikroe': ('TP_READ_X_CMAKE', 'TP_READ_Y_CMAKE', 'TP_MIKROE_ROTATE_CASE_0', 'TP_MIKROE_ROTATE_CASE_1',
                       'TP_MIKROE_ROTATE_CASE_2', 'TP_MIKROE_ROTATE_CASE_3', 'ANALOG_IN_VREF_CMAKE',
                       'TP_MIKROE_TRANSISTOR_LOGIC')}


def pairs():
    """{key: (board, device, profile)}: one per distinct input of the CMake files."""
    profiles = {(p['uid'], p['package'], p.get('core')): p['profile'] for p in
                json.loads((SDK_ROOT / 'msdk/profiles/index.json').read_text(encoding='utf-8'))['profiles']}
    by_uid = {}
    for d in displays.load('devices')['devices']:
        by_uid.setdefault(d['uid'], []).append(d)
    out = {}
    for b in displays.load('boards')['boards']:
        for dev in (d for u in b['devices'] for d in by_uid.get(u, [])):
            profile = profiles.get((dev['uid'], dev['package'], dev.get('core')))
            if not profile:
                continue
            try:
                board.evaluate(displays.board_config(b, dev), setup_build=False)
            except board.CMakeError:
                continue  # the board header stops with #error (check_board_headers.py)
            mcu = dev['sdk_config']['MCU_NAME']
            family = profile.split('/')[2] + ('/STM' if mcu.startswith('STM') else '')
            key = '|'.join([b['uid'], dev['sdk_config'].get('_MSDK_MCU_CARD_NAME_', ''), family])
            out.setdefault(key, (b, dev, profile))
    return out


def definitions(defs, names):
    got = dict(d.partition('=')[::2] for d in defs)
    return {n: got[n] or '1' for n in names if n in got}


def run_cmake(cmake, cfg, work):
    out_file = work / 'records.txt'
    r = subprocess.run([cmake, '-Wno-dev', f'-DSDK_ROOT={SDK_ROOT.as_posix()}', f'-DOUT_FILE={out_file.as_posix()}',
                        f'-DORACLE_SUBDIR={SUBDIRS}', '-DTOOLCHAIN_LANGUAGE=GNU',
                        *(f'-D{n}={v}' for n, v in cfg.items()), '-P', str(DRIVER)],
                       capture_output=True, text=True, cwd=SDK_ROOT)
    p = parse(out_file.read_text(encoding='utf-8'))
    if r.returncode != 0 or not p['ok']:
        raise RuntimeError((r.stdout + r.stderr)[-500:])
    return {n: definitions(p['libs'][f'lib_{n}']['defs'], names) for n, names in NAMES.items()}


def run_headers(cc, cflags, profile, header, tft_board, module, work):
    cfg = work / f'config_{tft_board}'
    cfg.mkdir(exist_ok=True)
    (cfg / 'msdk_user_config.h').write_text(
        f'#define MSDK_CFG_TFT_BOARD {tft_board}\n#define MSDK_CFG_USE_{module} 1\n'
        # Only the macros of the display stack are compared: do not stop where the MCU lacks a module.
        '#define MSDK_CONFIG_CHECK_H\n', encoding='utf-8')
    (cfg / 'msdk_necto_config.h').write_text(
        f'#define MSDK_CFG_MCU_PROFILE "{profile}"\n#define MSDK_CFG_BOARD_HEADER "{header}"\n', encoding='utf-8')
    (cfg / 't.c').write_text('#include "msdk_config.h"\n', encoding='utf-8')
    r = subprocess.run([cc, *cflags, '-std=c99', '-E', '-dM', '-I', str(cfg), '-I', str(SDK_ROOT / 'msdk/include'),
                        '-I', str(SDK_ROOT), str(cfg / 't.c')], capture_output=True, text=True)
    if r.returncode != 0:
        raise RuntimeError(r.stderr[-500:])
    return [f'{n}={v}' for n, v in re.findall(r'^#define (\w+) ?(.*)$', r.stdout, re.M)]


def check(args, key, b, dev, profile, header):
    work = args.out / re.sub(r'[^A-Za-z0-9]', '_', key)
    work.mkdir(parents=True, exist_ok=True)
    try:
        cfg = dict(displays.board_config(b, dev), CORE_NAME=dev['sdk_config'].get('CORE_NAME', ''))
        want = run_cmake(args.cmake, cfg, work)
        easy = run_headers(args.cc, args.cflags, profile, header, 1, 'TFT7', work)
        board8 = run_headers(args.cc, args.cflags, profile, header, 2, 'TFT8', work)
    except RuntimeError as e:
        return key, [str(e)]
    got = {'tft7': definitions(easy, NAMES['tft7']), 'tft8': definitions(board8, NAMES['tft8']),
           'tp_mikroe': definitions(easy, NAMES['tp_mikroe'])}
    if '/riscv/' in profile or '/rx/' in profile:
        # CMake sets no touch panel pins here (the names are empty): no such board has an EasyTFT.
        for side in (want, got):
            for n in ('TP_READ_X_CMAKE', 'TP_READ_Y_CMAKE'):
                side['tp_mikroe'].pop(n, None)
    return key, [f'{n}: CMake {want[n]}, headers {got[n]}' for n in NAMES if want[n] != got[n]]


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument('--cmake', default='cmake')
    parser.add_argument('--cc', default='gcc')
    parser.add_argument('--cflags', default='')
    parser.add_argument('--out', required=True, type=pathlib.Path, help='scratch folder')
    parser.add_argument('-k', dest='only', help='only pairs whose key contains this text')
    parser.add_argument('-j', type=int, default=os.cpu_count() or 4)
    args = parser.parse_args()
    args.cflags = shlex.split(args.cflags)
    args.out = args.out.resolve()

    headers = {e['uid']: e['header'] for e in
               json.loads((SDK_ROOT / 'msdk/boards/index.json').read_text(encoding='utf-8'))['boards'] if e['ok']}
    todo = {k: v for k, v in pairs().items() if v[0]['uid'] in headers and (not args.only or args.only in k)}
    failed = {}
    with concurrent.futures.ThreadPoolExecutor(args.j) as pool:
        for f in concurrent.futures.as_completed(
                [pool.submit(check, args, k, *v, headers[v[0]['uid']]) for k, v in todo.items()]):
            key, problems = f.result()
            if problems:
                failed[key] = problems
    for key in sorted(failed)[:20]:
        print(f'FAIL  {key}')
        for p in failed[key]:
            print(f'    {p}')
    print(f'{len(todo) - len(failed)} of {len(todo)} board and MCU card pairs equal to CMake, {len(failed)} differ')
    return 1 if failed else 0


if __name__ == '__main__':
    sys.exit(main())
