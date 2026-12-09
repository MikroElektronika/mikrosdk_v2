#!/usr/bin/env python3
"""Equivalence test: the Python rules against the CMake oracle, for every MCU.

Compares facts.oracle_facts() of the oracle's record (what today's CMake
build chooses) with the same facts computed from rules.evaluate(), for each
devices.json entry, and prints every difference.

Usage:
    python msdk/tools/profile_gen/check_rules.py --oracle DIR/oracle.json [-k TEXT] [--max N]
Exit code 1 if any ported entry differs. Entries of vendors that are not
ported yet are counted, not failed, unless --strict is given.
"""

import argparse
import collections
import json
import pathlib
import sys

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import rules  # noqa: E402
from facts import oracle_facts  # noqa: E402
from oracle import key_of  # noqa: E402


def diff(a, b):
    out = []
    for k in a:
        if a[k] == b[k]:
            continue
        if isinstance(a[k], list):
            missing = sorted(set(a[k]) - set(b[k]))
            extra = sorted(set(b[k]) - set(a[k]))
            out.append(f'{k}: cmake-only {missing} rules-only {extra}')
        else:
            out.append(f'{k}: cmake {a[k]!r} rules {b[k]!r}')
    return out


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument('--oracle', required=True)
    parser.add_argument('-k', dest='only')
    parser.add_argument('--max', type=int, default=20, help='differences to print (default 20)')
    parser.add_argument('--strict', action='store_true', help='fail on vendors not ported yet')
    args = parser.parse_args()

    oracle = json.loads(pathlib.Path(args.oracle).read_text(encoding='utf-8'))
    devices = json.loads((HERE / 'devices.json').read_text(encoding='utf-8'))['devices']
    if args.only:
        devices = [d for d in devices if args.only in d['uid']]

    stats = collections.Counter()
    pending = collections.Counter()
    printed = 0
    for dev in devices:
        k = key_of(dev)
        ref = oracle.get(k)
        if ref is None or not ref['ok']:
            stats['no oracle result'] += 1
            continue
        try:
            mine = rules.evaluate(dev)
        except NotImplementedError as e:
            pending[str(e)] += 1
            continue
        d = diff(oracle_facts(ref), oracle_facts(mine))
        if d:
            stats['different'] += 1
            if printed < args.max:
                printed += 1
                print(f'DIFF {k}')
                for line in d:
                    print('    ' + line)
        else:
            stats['identical'] += 1

    print(f"identical {stats['identical']}, different {stats['different']}, "
          f"not ported {sum(pending.values())}, no oracle result {stats['no oracle result']}")
    for why, n in sorted(pending.items()):
        print(f'    {n:5d}  {why}')
    return 1 if stats['different'] or (args.strict and pending) else 0


if __name__ == '__main__':
    sys.exit(main())
