#!/usr/bin/env python3
"""Compile the configuration chain once per generated MCU profile.

For every profile in msdk/profiles/index.json, a throw-away project selects
the profile (MSDK_CFG_MCU_PROFILE), switches on every module the profile says
the MCU has, and syntax-checks a file that includes msdk_config.h and the
per-MCU headers the profile names. This catches:

  - profiles msdk_config_check.h rejects (arch/vendor/core, version, modules);
  - legacy-section names that clash with msdk_legacy_map.h (macro redefined);
  - per-MCU header paths that do not exist under the SDK root.

The per-MCU headers need the target's HAL_LL types, so they are only
compiled with --headers (useful once a target is converted).

Usage:
    python msdk/tests/config/check_profiles.py [--cc clang] [--cflags="..."] [-k TEXT] [-j N]
Exit code 1 if any profile fails.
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
CONTRACT = json.loads((SDK_ROOT / 'msdk' / 'contract' / 'contract.json').read_text(encoding='utf-8'))
HW_MODULES = [m['id'] for m in CONTRACT['modules'] if not m.get('platform')]
HEADERS = [h['name'] for h in CONTRACT['profile_headers']]


def check(entry, cc, cflags, tmp, include_headers):
    profile = SDK_ROOT / entry['profile']
    text = profile.read_text(encoding='utf-8')
    has = {m: re.search(rf'#define MSDK_MCU_HAS_{m} \(1\)', text) is not None for m in HW_MODULES}
    d = tmp / re.sub(r'[^A-Za-z0-9_]', '_', entry['profile'])
    (d / 'config').mkdir(parents=True, exist_ok=True)
    (d / 'config' / 'msdk_user_config.h').write_text(
        ''.join(f'#define MSDK_CFG_USE_{m} (1)\n' for m, on in has.items() if on), encoding='utf-8')
    (d / 'config' / 'msdk_necto_config.h').write_text(
        f'#ifndef MSDK_CFG_MCU_PROFILE\n#define MSDK_CFG_MCU_PROFILE "{entry["profile"]}"\n#endif\n', encoding='utf-8')
    missing = [m.group(2) for m in re.finditer(r'#define (\w+_HEADER) "([^"]+)"', text)
               if not (SDK_ROOT / m.group(2)).is_file()]
    if missing:
        return entry['profile'], False, f'header files not found: {missing}'
    src = ['#include "msdk_config.h"']
    if include_headers:
        for h in HEADERS:
            if f'#define {h} ' in text:
                src.append(f'#include {h}')
    src.append('int msdk_profile_test_tu;')
    (d / 'test.c').write_text('\n'.join(src) + '\n', encoding='utf-8')
    cmd = [cc, *cflags, '-std=c99', '-fsyntax-only', '-I', str(d / 'config'),
           '-I', str(SDK_ROOT / 'msdk' / 'include'), '-I', str(SDK_ROOT / 'msdk' / 'compat'),
           '-I', str(SDK_ROOT), str(d / 'test.c')]
    r = subprocess.run(cmd, capture_output=True, text=True)
    return entry['profile'], r.returncode == 0, (r.stdout + r.stderr).strip()


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument('--cc', default='gcc', help='C compiler (default: gcc)')
    parser.add_argument('--cflags', default='', help='extra compiler flags')
    parser.add_argument('-k', dest='only', help='only profiles whose path contains this text')
    parser.add_argument('-j', type=int, default=os.cpu_count() or 4, help='parallel compiler runs')
    parser.add_argument('--headers', action='store_true', help='also include the per-MCU headers')
    args = parser.parse_args()

    index = json.loads((SDK_ROOT / 'msdk' / 'profiles' / 'index.json').read_text(encoding='utf-8'))
    entries = [e for e in index['profiles'] if not args.only or args.only in e['profile']]
    cflags = shlex.split(args.cflags)
    failed = []
    with tempfile.TemporaryDirectory(prefix='msdk_prof_') as tmp, \
            concurrent.futures.ThreadPoolExecutor(args.j) as pool:
        jobs = [pool.submit(check, e, args.cc, cflags, pathlib.Path(tmp), args.headers) for e in entries]
        for job in concurrent.futures.as_completed(jobs):
            path, ok, out = job.result()
            if not ok:
                failed.append((path, out))
    for path, out in sorted(failed)[:10]:
        print(f'FAIL  {path}\n    ' + out.replace('\n', '\n    ')[:1500])
    print(f'{len(entries) - len(failed)} passed, {len(failed)} failed')
    return 1 if failed else 0


if __name__ == '__main__':
    sys.exit(main())
