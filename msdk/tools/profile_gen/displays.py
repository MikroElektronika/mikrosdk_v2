"""Displays for the checks: which board, device and display NECTO can combine,
and the MSDK_CFG_* values it writes for a display (contract.json gives the
mapping from the display's sdk_config)."""

import json
import pathlib

from rules import board, display

HERE = pathlib.Path(__file__).resolve().parent
SDK_ROOT = HERE.parents[2]
DEVICE_KEYS = ('MCU_NAME', '_MSDK_MCU_CARD_NAME_', '_MSDK_DIP_SOCKET_TYPE_')
EASY = 'TFT_BOARD_EASY'


def load(name):
    return json.loads((HERE / f'{name}.json').read_text(encoding='utf-8'))


def necto_config(contract, sdk_config, mikrobus=1):
    """{MSDK_CFG_* name: value} for a display's sdk_config, as NECTO writes it."""
    by_db = {o['db']: o['name'] for o in contract['options'] if o.get('db')}
    maps = {
        '_MSDK_TFT_BOARD_': {b['id']: b['value'] for b in contract['display_boards']},
        '_MSDK_TFT_TP_': {t['db']: t['value'] for t in contract['touch_panels']},
        '_MSDK_TFT_TP_ROTATE_': {f'TP_ROTATE_{d}': d for d in (0, 90, 180, 270)},
    }
    controllers = {t['id']: t['value'] for t in contract['touch_controllers']}
    out = {'MSDK_CFG_TFT_MIKROBUS': mikrobus}
    for key, name in by_db.items():
        if key not in sdk_config:
            continue
        v = sdk_config[key]
        if key == '_MSDK_TFT_TP_CONTROLLER_':
            out[name] = controllers.get(v, 0)  # _DEFAULT_ and the other touch panels: 0
        else:
            out[name] = maps[key][v] if key in maps else v
    return out


def click_variable(tft_board):
    """The CMake variable components/ips/lib/CMakeLists.txt takes the mikroBUS socket from."""
    name = 'MIKROBUS_POSITION_' + tft_board.removesuffix('_CLICK').replace('_', '')
    return name.removesuffix('1')


def board_config(b, dev):
    cfg = {k: dev['sdk_config'].get(k, '') for k in DEVICE_KEYS}
    cfg.update(b['sdk_config'])
    return cfg


def usable(b, dev):
    """CMake can build this board with this device, and every board header exists."""
    try:
        r = board.evaluate(board_config(b, dev), setup_build=False)
    except board.CMakeError:
        return False
    bd = f'{board.BOARD_DIR}'
    files = [f"{bd}/{r['board_path']}/board.h"]
    if r['mcu_card']:
        files.append(f"{bd}/include/mcu_cards/{r['card_path']}/mcu_card.h")
    elif r['dip_socket']:
        files.append(f"{bd}/{r['board_path']}/dip_sockets/{r['dip_path']}/dip_socket.h")
    if r['shield']:
        files.append(f"{bd}/include/shields/{r['shield_path']}/shield.h")
    return all((SDK_ROOT / f).is_file() for f in files)


def tft_modules_off(dev):
    """CMakeLists.txt leaves the TFT modules out: no pins on the EasyTFT connector."""
    card = dev['sdk_config'].get('_MSDK_MCU_CARD_NAME_', '')
    dip = dev['sdk_config'].get('_MSDK_DIP_SOCKET_TYPE_', '')
    return bool(display.card_without_tft(card)) if card else bool(dip) and dip != 'DIP40'


class Setups:
    def __init__(self):
        data = load('displays')
        self.displays = {d['uid']: d for d in data['displays']}
        self.sockets = {}
        for d in data['displays']:
            self.sockets.setdefault(d['socket'], []).append(d)
        self.board_info = data['boards']
        self.boards = {}
        for b in load('boards')['boards']:
            for u in b['devices']:
                self.boards.setdefault(u, []).append(b)

    def only(self, text):
        """Leave out the displays whose uid does not contain text."""
        self.sockets = {s: [d for d in found if text in d['uid']] for s, found in self.sockets.items()}
        self.displays = {u: d for u, d in self.displays.items() if text in u}

    def real(self, dev):
        """[(board, display, mikroBUS socket)] NECTO offers for this device."""
        out = []
        for b in self.boards.get(dev['uid'], []):
            info = self.board_info.get(b['uid'])
            if not info or not usable(b, dev):
                continue
            if info['display']:
                found = [d for d in [self.displays.get(info['display'])] if d]
            elif info['socket'] in ('TFT_SOCKET', 'GLCD_TFT_SOCKET'):
                found = self.sockets[info['socket']]
            else:
                found = []
            out += [(b, d, 1) for d in found
                    if d['sdk_config']['_MSDK_TFT_BOARD_'] != EASY or not tft_modules_off(dev)]
            if info['mikrobus']:
                out += [(b, d, info['mikrobus']) for d in self.sockets['MIKROBUS_SOCKET']]
        return out

    def stand_in(self, dev, n):
        """A generic board with the n-th TFT socket display, for devices NECTO offers no display for."""
        for b in self.boards.get(dev['uid'], []):
            if b['sdk_config']['_MSDK_BOARD_NAME_'].startswith('GENERIC') and usable(b, dev):
                found = self.sockets['TFT_SOCKET'] + self.sockets['MIKROBUS_SOCKET']
                return (b, found[n % len(found)], 1) if found else None
        return None

    def pick(self, dev, n):
        """One (board, display, mikroBUS socket) for the n-th device, and whether NECTO offers it."""
        groups = {}
        for setup in self.real(dev):
            groups.setdefault(setup[1]['sdk_config']['_MSDK_TFT_BOARD_'], []).append(setup)
        if groups:
            # Every kind of display the same share: the IPS displays go with every mikroBUS board.
            group = groups[sorted(groups)[n % len(groups)]]
            return group[(n // len(groups)) % len(group)], True
        return self.stand_in(dev, n), False
