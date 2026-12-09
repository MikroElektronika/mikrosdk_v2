"""bsp/board/CMakeLists.txt and the 831 bsp/board/include/boards/**/board.cmake files.

evaluate(cfg) returns what lib_board gets for one board + device input: the
board folder and flags the board.cmake files set, and the include folders.
CMake behaviour is ported as measured, including the errors:
  - string(TOLOWER ${X} ...) and if(${X} STREQUAL "") fail when X is empty
    (the argument disappears), so the "generic board" fallbacks never run;
  - if(${X} MATCHES ...) with an empty X is just false.
"""

import functools
import pathlib
import re

from .base import matches, norm

SDK_ROOT = pathlib.Path(__file__).resolve().parents[4]
BOARD_DIR = 'bsp/board'
B_VARIANT_BOARDS = ('BOARD_EASYAVR_V7', 'BOARD_EASYAVR_V8', 'BOARD_EASYPIC_V8_FOR_DSPIC30',
                    'BOARD_EASYPIC_V7_FOR_DSPIC30', 'BOARD_EASYPIC_V8_FOR_DSPIC24_33')

IF_RE = re.compile(r'^\s*if\s*\(\s*\$\{_MSDK_BOARD_NAME_\}\s+(STREQUAL|MATCHES)\s+"([^"]*)"\s*\)\s*$')
SET_RE = re.compile(r'^\s*set\s*\(\s*(\w+)\s+("([^"]*)"|(\S+))\s*\)\s*$')


class CMakeError(Exception):
    """The CMake run would stop with an error for this input."""


@functools.lru_cache(maxsize=None)
def board_cmake_files():
    """[(op, operand, {var: value})] in the order CMake includes them
    (file(GLOB_RECURSE) returns sorted paths)."""
    root = SDK_ROOT / BOARD_DIR / 'include' / 'boards'
    out = []
    for path in sorted(root.rglob('*.cmake'), key=lambda p: p.as_posix()):
        cond, sets = None, {}
        for line in path.read_text(encoding='utf-8').splitlines():
            line = line.split('#', 1)[0]
            if not line.strip():
                continue
            m = IF_RE.match(line)
            if m:
                cond = (m.group(1), m.group(2))
                continue
            m = SET_RE.match(line)
            if m and cond:
                sets[m.group(1)] = m.group(3) if m.group(3) is not None else m.group(4)
                continue
            if re.match(r'^\s*endif\s*\(\s*\)\s*$', line):
                continue
            raise ValueError(f'{path}: line not understood by the port: {line!r}')
        if cond is None:
            raise ValueError(f'{path}: no if(${{_MSDK_BOARD_NAME_}} ...) found')
        out.append((cond[0], cond[1], sets))
    return tuple(out)


def truthy(v):
    return str(v).upper() in ('TRUE', 'ON', 'YES', 'Y', '1')


def tolower_arg(value, what):
    if not value:
        raise CMakeError(f'string(TOLOWER ${{{what}}} ...) with an empty {what}')
    return value.lower()


def evaluate(cfg, setup_build=True):
    """cfg: _MSDK_BOARD_NAME_, _MSDK_SHIELD_, MCU_NAME, _MSDK_MCU_CARD_NAME_, _MSDK_DIP_SOCKET_TYPE_."""
    board = cfg.get('_MSDK_BOARD_NAME_', '')
    v = {'MCU_CARD': True, 'DIP_SOCKET': False, 'MIKROBUS': True, 'SHIELD': False,
         'IS_CUSTOM_BOARD': False, 'PIM_SOCKET': False, 'BOARD_PATH': None}
    for op, operand, sets in board_cmake_files():
        hit = board == operand if op == 'STREQUAL' else matches(board, operand)
        if hit:
            for name, value in sets.items():
                v[name] = value if name == 'BOARD_PATH' else truthy(value)

    card = cfg.get('_MSDK_MCU_CARD_NAME_', '')
    dip = cfg.get('_MSDK_DIP_SOCKET_TYPE_', '')
    filtered_card = filtered_dip = ''
    if v['MCU_CARD']:
        filtered_card = tolower_arg(card, '_MSDK_MCU_CARD_NAME_')
        # if(${_MSDK_MCU_CARD_NAME_} STREQUAL "") can only be reached with a non-empty name: never true.
    elif v['DIP_SOCKET']:
        filtered_dip = tolower_arg(dip, '_MSDK_DIP_SOCKET_TYPE_')

    shield_path = tolower_arg(cfg.get('_MSDK_SHIELD_', ''), '_MSDK_SHIELD_') if v['SHIELD'] else 'SHIELD_WRONG_PATH'
    card_path = 'MCU_CARD_WRONG_PATH'
    if v['MCU_CARD']:
        card_path = f"{filtered_card}/{cfg.get('MCU_NAME', '')}" if setup_build else filtered_card

    dip_check = matches(filtered_dip, r'(^dip((14$)|(18$)|(20$)|(28$)|(40$)))')
    dip_path = ''
    if v['DIP_SOCKET'] and dip_check:
        dip_path = filtered_dip
    elif v['DIP_SOCKET'] and matches(filtered_dip, '^dip.*'):
        dip_path = 'WRONG_DIP_SELECTED'
    elif v['DIP_SOCKET'] and not matches(filtered_dip, '^dip.*'):
        dip_path = 'NO_DIP_SELECTED'
    if v['DIP_SOCKET'] and matches(filtered_dip, '^dip[24][08]$') and board in B_VARIANT_BOARDS:
        if filtered_dip == 'dip20':
            dip_path = 'dip20b'
        if board != 'BOARD_EASYAVR_V7' and filtered_dip == 'dip28':
            dip_path = 'dip28b'
        if filtered_dip == 'dip40':
            dip_path = 'dip40b'

    board_path = v['BOARD_PATH'] or ''
    prefix = '' if v['IS_CUSTOM_BOARD'] else BOARD_DIR + '/'
    incs = [f'{BOARD_DIR}/include', prefix + board_path, f'{BOARD_DIR}/include/shields/{shield_path}',
            f'{BOARD_DIR}/include/mcu_cards/{card_path}', f'{BOARD_DIR}/{board_path}/dip_sockets/{dip_path}',
            f'{BOARD_DIR}/{board_path}/pim_socket']
    return {
        'board_path': board_path, 'mcu_card': v['MCU_CARD'], 'dip_socket': v['DIP_SOCKET'],
        'mikrobus': v['MIKROBUS'], 'shield': v['SHIELD'], 'pim_socket': v['PIM_SOCKET'],
        'custom': v['IS_CUSTOM_BOARD'], 'shield_path': shield_path, 'card_path': card_path,
        'filtered_card': filtered_card, 'dip_path': dip_path,
        'incs': sorted({norm(i) for i in incs}),
    }
