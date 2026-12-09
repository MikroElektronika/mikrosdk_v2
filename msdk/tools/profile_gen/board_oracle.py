#!/usr/bin/env python3
"""Run the CMake oracle on bsp/ for every board + device combination.

For each board in boards.json and each devices.json entry the board supports
(or no device, for boards without one), this runs today's bsp/ CMakeLists.txt
files in CMake script mode, the way NECTO's setup build does
(SDK_SETUP_BUILD=TRUE), and records the include folders and definitions of
lib_board. Combinations that differ only in what bsp/ does not read are run once.

Output: <out>/board_oracle.json: { "<combo key>": { "ok": ..., "incs": [...], "defs": [...] } }

TRANSITIONAL: deleted together with the CMake build.

Usage:
    python msdk/tools/profile_gen/board_oracle.py --cmake PATH/cmake --out DIR [-j N] [-k TEXT]
"""

import argparse
import concurrent.futures
import json
import os
import pathlib
import subprocess
import sys

from oracle import DRIVER, HERE, SDK_ROOT, parse

# Device keys bsp/ reads.
DEVICE_KEYS = ('MCU_NAME', '_MSDK_MCU_CARD_NAME_', '_MSDK_DIP_SOCKET_TYPE_')


def combos():
    """{key: (board entry, config)}: every distinct board + device input of bsp/."""
    boards = json.loads((HERE / 'boards.json').read_text(encoding='utf-8'))['boards']
    by_uid = {}
    for d in json.loads((HERE / 'devices.json').read_text(encoding='utf-8'))['devices']:
        by_uid.setdefault(d['uid'], []).append(d)
    out = {}
    for b in boards:
        devs = [d for u in b['devices'] for d in by_uid.get(u, [])] or [None]
        for d in devs:
            cfg = {k: (d['sdk_config'].get(k, '') if d else '') for k in DEVICE_KEYS}
            cfg.update(b['sdk_config'])
            key = '|'.join([b['uid']] + [cfg[k] for k in DEVICE_KEYS])
            out.setdefault(key, (b, cfg))
    return out


def run_one(cmake, key, cfg, work):
    safe = ''.join(c if c.isalnum() else '_' for c in key)
    d = work / safe
    d.mkdir(parents=True, exist_ok=True)
    out_file = d / 'records.txt'
    cmd = [cmake, '-Wno-dev', f'-DSDK_ROOT={SDK_ROOT.as_posix()}', f'-DOUT_FILE={out_file.as_posix()}',
           '-DORACLE_SUBDIR=bsp', '-DSDK_SETUP_BUILD=TRUE']
    cmd += [f'-D{n}={v}' for n, v in cfg.items()]
    cmd += ['-P', str(DRIVER)]
    # bsp/board globs "*.cmake" relative to its own folder; in script mode
    # that is the working directory.
    r = subprocess.run(cmd, capture_output=True, text=True, cwd=SDK_ROOT / 'bsp' / 'board')
    text = out_file.read_text(encoding='utf-8', errors='replace') if out_file.exists() else ''
    p = parse(text)
    board = p['libs'].get('lib_board', {})
    result = {'ok': r.returncode == 0 and p['ok'], 'incs': board.get('incs', []),
              'defs': [x for x in board.get('defs', []) if x != 'code=']}
    if not result['ok']:
        msg = (r.stdout + r.stderr).strip()
        errors = [ln for ln in msg.splitlines() if 'Error' in ln]
        result['error'] = errors[0] if errors else msg[-400:]
    return key, result


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument('--cmake', default='cmake', help='cmake executable (3.18 or newer)')
    parser.add_argument('--out', required=True, help='output folder (scratch; not committed)')
    parser.add_argument('-j', type=int, default=os.cpu_count() or 4, help='parallel runs')
    parser.add_argument('-k', dest='only', help='only combinations whose key contains this text')
    args = parser.parse_args()

    todo = {k: v for k, v in combos().items() if not args.only or args.only in k}
    out = pathlib.Path(args.out).resolve()
    work = out / 'board_runs'
    work.mkdir(parents=True, exist_ok=True)
    results = {}
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.j) as pool:
        futures = [pool.submit(run_one, args.cmake, k, cfg, work) for k, (_, cfg) in todo.items()]
        for i, f in enumerate(concurrent.futures.as_completed(futures), 1):
            k, r = f.result()
            results[k] = r
            if i % 500 == 0:
                print(f'{i}/{len(todo)}', flush=True)
    failed = sorted(k for k, r in results.items() if not r['ok'])
    (out / 'board_oracle.json').write_text(json.dumps(dict(sorted(results.items())), indent=1), encoding='utf-8')
    print(f'{len(results)} runs, {len(failed)} failed -> {out / "board_oracle.json"}')
    for k in failed[:20]:
        print(f'  FAILED {k}: {results[k]["error"]}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
