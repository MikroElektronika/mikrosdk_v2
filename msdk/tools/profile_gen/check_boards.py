#!/usr/bin/env python3
"""Compare the Python port of bsp/board (rules/board.py) with the board oracle.

For every board + device combination of board_oracle.py, the port must give
the same include folders for lib_board, and must fail exactly where the CMake
run fails.

Usage:
    python msdk/tools/profile_gen/check_boards.py --oracle DIR/board_oracle.json [-k TEXT] [--max N]
"""

import argparse
import json
import sys

from board_oracle import combos
from rules import board
from rules.base import norm


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument('--oracle', required=True, help='board_oracle.json from board_oracle.py')
    parser.add_argument('-k', dest='only', help='only combinations whose key contains this text')
    parser.add_argument('--max', type=int, default=10, help='differences to print')
    args = parser.parse_args()

    oracle = json.load(open(args.oracle, encoding='utf-8'))
    same = diff = missing = 0
    shown = 0
    for key, (_, cfg) in sorted(combos().items()):
        if args.only and args.only not in key:
            continue
        if key not in oracle:
            missing += 1
            continue
        o = oracle[key]
        try:
            r = board.evaluate(cfg)
            port = {'ok': True, 'incs': r['incs']}
        except board.CMakeError as e:
            port = {'ok': False, 'incs': [], 'error': str(e)}
        ref = {'ok': o['ok'], 'incs': sorted({norm(i) for i in o['incs']}) if o['ok'] else []}
        if port['ok'] == ref['ok'] and port['incs'] == ref['incs']:
            same += 1
            continue
        diff += 1
        if shown < args.max:
            shown += 1
            print(f'DIFF {key}')
            if port['ok'] != ref['ok']:
                print(f"    cmake ok={ref['ok']} ({o.get('error', '')}); port ok={port['ok']} ({port.get('error', '')})")
            else:
                print(f"    cmake-only {sorted(set(ref['incs']) - set(port['incs']))}")
                print(f"    port-only  {sorted(set(port['incs']) - set(ref['incs']))}")
    print(f'identical {same}, different {diff}, no oracle result {missing}')
    return 1 if diff else 0


if __name__ == '__main__':
    sys.exit(main())
