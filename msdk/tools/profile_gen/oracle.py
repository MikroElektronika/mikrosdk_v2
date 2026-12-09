#!/usr/bin/env python3
"""Run the CMake oracle (cmake_oracle.cmake) for every device + package.

For each entry of devices.json this runs today's targets/ CMakeLists.txt files
in CMake script mode and records what they choose: libraries, sources,
-D definitions and include folders. The result is the reference that the
Python port of the rules (rules.py) is tested against.

Output: one JSON file, by default <out>/oracle.json:
    { "<uid>|<package>": { "ok": true, "libs": { "<lib>": {
          "sources": [...], "defs": [...], "incs": [...], "links": [...] } },
        "gdefs": [...], "configured": [...] }, ... }
Paths are relative to the SDK root. Failed runs have "ok": false and "error".

TRANSITIONAL: deleted together with the CMake build.

Usage:
    python msdk/tools/profile_gen/oracle.py --cmake PATH/cmake --out DIR [-j N] [-k TEXT]
"""

import argparse
import concurrent.futures
import json
import os
import pathlib
import subprocess
import sys

HERE = pathlib.Path(__file__).resolve().parent
SDK_ROOT = HERE.parents[2]
DRIVER = HERE / 'cmake_oracle.cmake'


def key_of(dev):
    """Unique key of a devices.json entry: uid|package, plus |core for dual-core devices."""
    k = f"{dev['uid']}|{dev['package']}"
    return f"{k}|{dev['core']}" if dev.get('core') else k


def rel(path):
    root = SDK_ROOT.as_posix() + '/'
    p = path.replace('\\', '/')
    if p.lower().startswith(root.lower()):
        return p[len(root):]
    return p


def parse(text):
    """Turn the driver's TAB-separated records into a structured dict."""
    libs = {}
    aliases = {}
    out = {'ok': False, 'libs': libs, 'gdefs': [], 'configured': [], 'vars': {}}

    def lib(name):
        name = aliases.get(name, name)
        return libs.setdefault(name, {'kind': '', 'sources': [], 'defs': [], 'incs': [], 'links': []})

    def add(lst, items):
        for i in items:
            if i and i not in lst:
                lst.append(i)

    for line in text.splitlines():
        f = line.split('\t')
        kind, args = f[0], f[1:]
        if kind == 'LIB':
            entry = lib(args[0])
            entry['kind'] = args[1]
            add(entry['sources'], [rel(a) for a in args[2:]])
        elif kind == 'ALIAS':
            aliases[args[0]] = args[1]
        elif kind == 'DEF':
            add(lib(args[0])['defs'], args[1:])
        elif kind == 'INC':
            add(lib(args[0])['incs'], [rel(a) for a in args[1:]])
        elif kind == 'LINK':
            add(lib(args[0])['links'], args[1:])
        elif kind == 'GDEF':
            add(out['gdefs'], args)
        elif kind == 'CFG':
            add(out['configured'], [rel(a) for a in args])
        elif kind == 'CFGLINES':
            out.setdefault('core_macros', []).extend(a for a in args if a)
        elif kind == 'VAR':
            out['vars'][args[0]] = args[1] if len(args) > 1 else ''
        elif kind == 'END':
            out['ok'] = True
    return out


def run_one(cmake, dev, workdir):
    k = key_of(dev)
    safe = ''.join(c if c.isalnum() else '_' for c in k)
    d = workdir / safe
    d.mkdir(parents=True, exist_ok=True)
    out_file = d / 'records.txt'
    cmd = [cmake, '-Wno-dev', f'-DSDK_ROOT={SDK_ROOT.as_posix()}', f'-DOUT_FILE={out_file.as_posix()}']
    for name, value in dev['sdk_config'].items():
        cmd.append(f'-D{name}={value}')
    cmd += ['-P', str(DRIVER)]
    r = subprocess.run(cmd, capture_output=True, text=True, cwd=d)
    text = out_file.read_text(encoding='utf-8', errors='replace') if out_file.exists() else ''
    result = parse(text)
    if r.returncode != 0 or not result['ok']:
        result['ok'] = False
        errors = [ln for ln in (r.stdout + r.stderr).splitlines() if 'Error' in ln or 'error' in ln]
        msg = (r.stdout + r.stderr).strip()
        result['error'] = (errors[0] if errors else msg[-400:]) if msg else f'exit code {r.returncode}'
        result['log'] = msg[-2000:]
    return k, result


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument('--cmake', default='cmake', help='cmake executable (3.18 or newer)')
    parser.add_argument('--out', required=True, help='output folder (scratch; not committed)')
    parser.add_argument('-j', type=int, default=os.cpu_count() or 4, help='parallel runs')
    parser.add_argument('-k', dest='only', help='only devices whose uid contains this text')
    args = parser.parse_args()

    devices = json.loads((HERE / 'devices.json').read_text(encoding='utf-8'))['devices']
    if args.only:
        devices = [d for d in devices if args.only in d['uid']]
    out = pathlib.Path(args.out).resolve()
    work = out / 'runs'
    work.mkdir(parents=True, exist_ok=True)

    results = {}
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.j) as pool:
        futures = [pool.submit(run_one, args.cmake, d, work) for d in devices]
        for i, f in enumerate(concurrent.futures.as_completed(futures), 1):
            k, r = f.result()
            results[k] = r
            if i % 250 == 0:
                print(f'{i}/{len(devices)}', flush=True)

    failed = sorted(k for k, r in results.items() if not r['ok'])
    (out / 'oracle.json').write_text(json.dumps(dict(sorted(results.items())), indent=1), encoding='utf-8')
    print(f'{len(results)} runs, {len(failed)} failed -> {out / "oracle.json"}')
    for k in failed[:20]:
        print(f'  FAILED {k}: {results[k]["error"]}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
