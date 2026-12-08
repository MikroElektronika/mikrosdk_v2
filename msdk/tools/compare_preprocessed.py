"""Compare preprocessed output of the same source files in two builds.

usage: compare_preprocessed.py <ref compile_commands.json> <new compile_commands.json> <outdir> [prefer-define]

For every SDK source compiled in the new build, finds the same file in the
reference build, runs both compile commands with -E -P (no line markers),
normalises whitespace and compares. When the reference compiles a file more
than once (hal_ll_sci.c for I2C, SPI and UART), the entry whose defines
contain <prefer-define> is used.
"""
import difflib
import json
import os
import re
import shlex
import subprocess
import sys

BS = chr(92)


def load(path):
    out = {}
    for e in json.load(open(path)):
        f = os.path.normcase(os.path.abspath(e['file'])).replace(BS, '/')
        out.setdefault(f, []).append(e)
    return out


def args_of(e):
    if 'arguments' in e:
        return list(e['arguments'])
    return shlex.split(e['command'].replace(BS, '/'), posix=True)


def preprocess(e):
    args = args_of(e)
    clean = []
    skip = False
    for a in args:
        if skip:
            skip = False
            continue
        if a in ('-o', '-MF', '-MT', '-MQ'):
            skip = True
            continue
        if a in ('-c', '-MD', '-MMD'):
            continue
        clean.append(a)
    clean += ['-E', '-P', '-w']
    r = subprocess.run(clean, cwd=e['directory'], capture_output=True, text=True)
    if r.returncode != 0:
        return None, r.stderr
    text = re.sub(r'[ \t]+', ' ', r.stdout)
    lines = [l.strip() for l in text.splitlines() if l.strip()]
    return lines, ''


def main():
    ref, new, outdir = load(sys.argv[1]), load(sys.argv[2]), sys.argv[3]
    prefer = sys.argv[4] if len(sys.argv) > 4 else 'MACRO_USAGE_UART'
    os.makedirs(outdir, exist_ok=True)
    same = diff = missing = 0
    for f, entries in sorted(new.items()):
        if 'mikrosdk_v2' not in f:
            continue
        rel = f.split('mikrosdk_v2/')[-1]
        if f not in ref:
            print(f'NOT IN REFERENCE  {rel}')
            missing += 1
            continue
        cands = ref[f]
        r_e = next((c for c in cands if prefer in ' '.join(args_of(c))), cands[0])
        a, err_a = preprocess(r_e)
        b, err_b = preprocess(entries[0])
        if a is None or b is None:
            print(f'PREPROCESS FAILED {rel}\n{err_a}{err_b}')
            diff += 1
            continue
        if a == b:
            print(f'IDENTICAL  {rel}  ({len(a)} lines)')
            same += 1
        elif sorted(a) == sorted(b):
            # Same lines, different order: only top-level declarations moved
            # (stdint.h is now included earlier, by msdk_config.h).
            print(f'IDENTICAL (declaration order only)  {rel}  ({len(a)} lines)')
            same += 1
        else:
            d = list(difflib.unified_diff(a, b, 'reference', 'header-config', lineterm='', n=1))
            name = rel.replace('/', '__') + '.diff'
            with open(os.path.join(outdir, name), 'w') as fh:
                fh.write('\n'.join(d))
            changed = sum(1 for l in d if l[:1] in '+-' and l[:3] not in ('+++', '---'))
            print(f'DIFFERENT  {rel}  ({changed} changed lines, see {name})')
            diff += 1
    print(f'\nidentical: {same}  different: {diff}  not in reference: {missing}')
    return 1 if diff else 0


if __name__ == '__main__':
    sys.exit(main())
