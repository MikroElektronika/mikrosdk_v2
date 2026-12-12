#!/usr/bin/env python3
"""Prove that board.h gives a program the same pins in both builds, per device.

check_board_headers.py checks which files a board + device pair selects. This
check follows the includes: for every such pair it preprocesses a program that
includes mikrosdk.h, board.h and every other header the pair has (mcu_card.h,
dip_socket.h, pim_socket.h, shield.h; many board.h files leave shield.h to the
program)

  today  with the include folders today's bsp/board CMake files add
         (msdk/tools/profile_gen/rules/board.py), so the board's own headers
         are found by name, and
  new    with MSDK_CFG_BOARD_HEADER and the manifest's include folders;

and compares every macro (pins, mikroBUS sockets, board name, ...) and every
declaration. Macros named MSDK_* (the configuration itself) are left out.

Boards that take a shield the database does not name are compared with each of
the shields in bsp/board/include/shields in turn (one per pair), set as
_MSDK_SHIELD_ on one side and MSDK_CFG_SHIELD_HEADER on the other. Pairs today's
build fails for are left out: check_board_headers.py checks that they stop.

Only the preprocessor runs, with stub MikroC.Core headers, so any clang or gcc
does for every device.

Usage:
    python msdk/tests/config/check_board_contents.py [--cc clang] [--cflags="..."] [-k TEXT] [-j N]

TRANSITIONAL: deleted together with the CMake build.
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

from check_board_headers import DEVICE_KEYS, PG, SDK_ROOT, expected
from rules import board

sys.path.insert(0, str(SDK_ROOT / 'msdk' / 'tests' / 'targets'))
from check_targets import STUB_DEFINES, make_stub_core  # noqa: E402

DIRECTIVE = re.compile(r'#\s*(define|undef)\s+(\w+)(.*)')
SOURCE = '#include "mikrosdk.h"\n#include "board.h"\n'


def source(selected):
    """The test program: board.h first, then the pair's other headers by name."""
    names = {p.rsplit('/', 1)[1] for p in selected} - {'board.h'}
    if 'mcu_card.h' not in names:
        # Every pim_socket.h includes mcu_card.h, so no program can use it without a
        # card: Explorer 8 with a DIP device, in both builds.
        names.discard('pim_socket.h')
    return SOURCE + ''.join(f'#include "{n}"\n' for n in sorted(names))


def contents(cmd):
    """({macro: value}, declarations) of a program, or None and the compiler's message."""
    r = subprocess.run(cmd, capture_output=True, text=True, encoding='utf-8', errors='replace')
    if r.returncode != 0:
        return None, (r.stdout + r.stderr)[-600:]
    macros, text = {}, []
    for line in r.stdout.splitlines():
        m = DIRECTIVE.match(line)
        if m and m.group(1) == 'undef':
            macros.pop(m.group(2), None)
        elif m:
            macros[m.group(2)] = m.group(3)
        elif line.strip() and not line.startswith('#'):
            text.append(' '.join(line.split()))
    return {k: v for k, v in macros.items() if not k.startswith('MSDK_')}, sorted(text)


def run(job, cc, cflags, tmp, stub):
    key, profile, header, cfg, selected, shield, include_dirs, has_can = job
    d = tmp / re.sub(r'[^A-Za-z0-9_]', '_', key)
    common = f'#define MSDK_CFG_MCU_PROFILE "{profile}"\n'
    if has_can:
        common += '#define MSDK_CFG_USE_CAN (1)\n'  # some board.h files test MikroSDKDriverCAN
    new = common + f'#define MSDK_CFG_BOARD_HEADER "{header}"\n'
    if shield:
        new += f'#define MSDK_CFG_SHIELD_HEADER "bsp/board/include/shields/{shield}/shield.h"\n'
    incs = board.evaluate(cfg, setup_build=False)['incs']
    sides = []
    for name, config, first in (('today', common, incs), ('new', new, [])):
        (d / name).mkdir(parents=True, exist_ok=True)
        (d / name / 'msdk_user_config.h').write_text('', encoding='utf-8')
        (d / name / 'msdk_necto_config.h').write_text(config, encoding='utf-8')
        (d / 'main.c').write_text(source(selected), encoding='utf-8')
        cmd = [cc, *cflags, '-std=gnu99', '-E', '-dD', *(f'-D{x}' for x in STUB_DEFINES), '-I', str(d / name)]
        cmd += [x for i in [*first, *include_dirs] for x in ('-I', str(SDK_ROOT / i))]
        cmd += ['-I', str(stub / 'include'), str(d / 'main.c')]
        sides.append(contents(cmd))
    (old_macros, old_text), (new_macros, new_text) = sides
    if old_macros is None or new_macros is None:
        return key, 0, f"today: {old_text if old_macros is None else 'ok'}\n    new: {new_text if new_macros is None else 'ok'}"
    if 'BOARD_NAME' not in old_macros and '_BOARD_H_' not in old_macros:
        return key, 0, "today's include folders did not lead to a board.h"
    diff = [f'{k}: today{old_macros.get(k, " (none)")} | new{new_macros.get(k, " (none)")}'
            for k in sorted(old_macros.keys() | new_macros.keys()) if old_macros.get(k) != new_macros.get(k)]
    if old_text != new_text:
        diff.append('the declarations differ')
    pins = sum(1 for v in old_macros.values() if re.search(r'\b(GPIO_P|PIN_|P[A-Z]\d)', v))
    return key, pins, '\n    '.join(diff[:8])


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument('--cc', default='gcc')
    parser.add_argument('--cflags', default='')
    parser.add_argument('-k', dest='only', help='only keys containing this text')
    parser.add_argument('-j', type=int, default=os.cpu_count() or 4)
    args = parser.parse_args()

    def load(path):
        return json.loads(path.read_text(encoding='utf-8'))

    profiles = {(e['uid'], e['package'], e.get('core')): e for e in load(SDK_ROOT / 'msdk/profiles/index.json')['profiles']}
    headers = {e['uid']: e for e in load(SDK_ROOT / 'msdk/boards/index.json')['boards']}
    shields = sorted(p.parent.name for p in (SDK_ROOT / board.BOARD_DIR / 'include/shields').glob('*/shield.h'))
    include_dirs = {}
    devices = {}
    for d in load(PG / 'devices.json')['devices']:
        devices.setdefault(d['uid'], []).append(d)

    jobs, failing = [], 0
    for b in load(PG / 'boards.json')['boards']:
        for u in b['devices']:
            for d in devices[u]:
                prof = profiles.get((d['uid'], d['package'], d.get('core')))
                key = f"{b['uid']}|{d['uid']}|{d['package']}" + (f"|{d['core']}" if d.get('core') else '')
                if prof is None or (args.only and args.only not in key):
                    continue
                cfg = {k: d['sdk_config'].get(k, '') for k in DEVICE_KEYS}
                cfg.update(b['sdk_config'])
                shield = None
                if headers[b['uid']]['needs_shield']:
                    shield = shields[len(jobs) % len(shields)]
                    cfg['_MSDK_SHIELD_'] = shield
                selected = expected(cfg)
                if selected is None:
                    failing += 1
                    continue
                m = prof['manifest']
                if m not in include_dirs:
                    include_dirs[m] = load(SDK_ROOT / f'msdk/manifest/{m}.json')['include_dirs']
                has_can = '#define MSDK_MCU_HAS_CAN (1)' in (SDK_ROOT / prof['profile']).read_text(encoding='utf-8')
                jobs.append((key, prof['profile'], headers[b['uid']]['header'], cfg, selected.values(), shield,
                             include_dirs[m], has_can))

    failed, pins = [], 0
    with tempfile.TemporaryDirectory(prefix='msdk_board_') as tmp, \
            concurrent.futures.ThreadPoolExecutor(args.j) as pool:
        tmp = pathlib.Path(tmp)
        make_stub_core(tmp / 'stub')
        futs = [pool.submit(run, j, args.cc, shlex.split(args.cflags), tmp, tmp / 'stub') for j in jobs]
        for f in concurrent.futures.as_completed(futs):
            key, n, detail = f.result()
            pins += n
            if detail:
                failed.append((key, detail))
    for key, detail in sorted(failed)[:10]:
        print(f'FAIL  {key}\n    {detail}')
    with_shield = sum(1 for j in jobs if j[5])
    print(f'{len(jobs) - len(failed)} identical, {len(failed)} different ({with_shield} with a shield named for the '
          f'check, {pins} pin macros compared); {failing} pairs left out because today\'s build fails for them')
    return 1 if failed or not jobs else 0


if __name__ == '__main__':
    sys.exit(main())
