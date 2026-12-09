#!/usr/bin/env python3
"""Check the generated board headers against the ported board rules, per device.

For every board in msdk/tools/profile_gen/boards.json and every device + package
(+ core) it supports, a throw-away project selects the device's MCU profile
and the board header (with MSDK_BOARD_SELECT_ONLY, so the board's own headers,
which need the HAL, are not compiled) and dumps the macros. The header must:

  - choose the board, MCU card, DIP socket, PIM socket and shield headers that
    bsp/board's CMake logic (msdk/tools/profile_gen/rules/board.py, proven equal
    to CMake by check_boards.py) chooses, with every file present; the MCU card
    is the card's own folder (see PHASE2_RESULTS.md: CMake's setup build names
    a <card>/<MCU> folder that does not exist);
  - stop with #error exactly where the CMake build stops with an error.

Usage:
    python msdk/tests/config/check_board_headers.py [--cc clang] [--cflags="..."] [-k TEXT] [-j N]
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
import tempfile

SDK_ROOT = pathlib.Path(__file__).resolve().parents[3]
PG = SDK_ROOT / 'msdk' / 'tools' / 'profile_gen'
sys.path.insert(0, str(PG))
from rules import board  # noqa: E402

DEVICE_KEYS = ('MCU_NAME', '_MSDK_MCU_CARD_NAME_', '_MSDK_DIP_SOCKET_TYPE_')


def expected(cfg):
    """Header paths the board logic picks, or None where CMake fails."""
    try:
        r = board.evaluate(cfg, setup_build=False)
    except board.CMakeError:
        return None
    bd = board.BOARD_DIR
    exp = {'MSDK_BOARD_HEADER': f"{bd}/{r['board_path']}/board.h"}
    if r['shield']:
        exp['MSDK_BOARD_SHIELD_HEADER'] = f"{bd}/include/shields/{r['shield_path']}/shield.h"
    if r['pim_socket']:
        exp['MSDK_BOARD_PIM_SOCKET_HEADER'] = f"{bd}/{r['board_path']}/pim_socket/pim_socket.h"
    if r['mcu_card']:
        exp['MSDK_BOARD_MCU_CARD_HEADER'] = f"{bd}/include/mcu_cards/{r['card_path']}/mcu_card.h"
    elif r['dip_socket']:
        exp['MSDK_BOARD_DIP_SOCKET_HEADER'] = f"{bd}/{r['board_path']}/dip_sockets/{r['dip_path']}/dip_socket.h"
    if not all((SDK_ROOT / p).is_file() for p in exp.values()):
        return None  # CMake would point at a missing file: the build fails on #include
    return exp


def run(job, cc, cflags, tmp):
    key, profile, header, exp = job
    d = tmp / re.sub(r'[^A-Za-z0-9_]', '_', key)
    (d / 'config').mkdir(parents=True, exist_ok=True)
    (d / 'config' / 'msdk_user_config.h').write_text('#define MSDK_BOARD_SELECT_ONLY 1\n', encoding='utf-8')
    (d / 'config' / 'msdk_necto_config.h').write_text(
        f'#define MSDK_CFG_MCU_PROFILE "{profile}"\n#define MSDK_CFG_BOARD_HEADER "{header}"\n', encoding='utf-8')
    (d / 't.c').write_text('#include "msdk_config.h"\n#include MSDK_CFG_BOARD_HEADER\n', encoding='utf-8')
    cmd = [cc, *cflags, '-std=c99', '-E', '-dM', '-I', str(d / 'config'), '-I', str(SDK_ROOT / 'msdk' / 'include'),
           '-I', str(SDK_ROOT / 'msdk' / 'compat'), '-I', str(SDK_ROOT), str(d / 't.c')]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if exp is None:
        return key, r.returncode != 0, 'expected #error, but it preprocessed'
    if r.returncode != 0:
        return key, False, (r.stdout + r.stderr)[-600:]
    got = dict(re.findall(r'#define (MSDK_BOARD_(?:\w+_)?HEADER) "([^"]*)"', r.stdout))
    if 'MSDK_MCU_CARD_HEADER' in r.stdout and 'MSDK_BOARD_MCU_CARD_HEADER' in exp:
        m = re.search(r'#define MSDK_MCU_CARD_HEADER "([^"]*)"', r.stdout)
        got['MSDK_BOARD_MCU_CARD_HEADER'] = m.group(1) if m else None
    return key, got == exp, f'expected {exp}\n    got      {got}'


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument('--cc', default='gcc')
    parser.add_argument('--cflags', default='')
    parser.add_argument('-k', dest='only', help='only keys containing this text')
    parser.add_argument('-j', type=int, default=os.cpu_count() or 4)
    args = parser.parse_args()

    profiles = {(e['uid'], e['package'], e.get('core')): e['profile']
                for e in json.loads((SDK_ROOT / 'msdk/profiles/index.json').read_text(encoding='utf-8'))['profiles']}
    headers = {e['uid']: e['header']
               for e in json.loads((SDK_ROOT / 'msdk/boards/index.json').read_text(encoding='utf-8'))['boards']}
    devices = {}
    for d in json.loads((PG / 'devices.json').read_text(encoding='utf-8'))['devices']:
        devices.setdefault(d['uid'], []).append(d)
    jobs = []
    for b in json.loads((PG / 'boards.json').read_text(encoding='utf-8'))['boards']:
        for u in b['devices']:
            for d in devices[u]:
                profile = profiles.get((d['uid'], d['package'], d.get('core')))
                key = f"{b['uid']}|{d['uid']}|{d['package']}" + (f"|{d['core']}" if d.get('core') else '')
                if profile is None or (args.only and args.only not in key):
                    continue
                cfg = {k: d['sdk_config'].get(k, '') for k in DEVICE_KEYS}
                cfg.update(b['sdk_config'])
                jobs.append((key, profile, headers[b['uid']], expected(cfg)))
    failed = []
    with tempfile.TemporaryDirectory(prefix='msdk_board_') as tmp, \
            concurrent.futures.ThreadPoolExecutor(args.j) as pool:
        futs = [pool.submit(run, j, args.cc, shlex.split(args.cflags), pathlib.Path(tmp)) for j in jobs]
        for f in concurrent.futures.as_completed(futs):
            key, ok, detail = f.result()
            if not ok:
                failed.append((key, detail))
    for key, detail in sorted(failed)[:10]:
        print(f'FAIL  {key}\n    {detail}')
    n_err = sum(1 for j in jobs if j[3] is None)
    print(f'{len(jobs) - len(failed)} passed, {len(failed)} failed ({n_err} combinations expected to stop with #error)')
    return 1 if failed else 0


if __name__ == '__main__':
    sys.exit(main())
