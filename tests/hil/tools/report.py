"""Format of the report in RAM, keep in sync with firmware/hil.h."""
import re
import struct
from pathlib import Path

HEADER = struct.Struct("<11I")
RESULT = struct.Struct("<HBBIii")
MAGIC = b"MKROHIL1"
STATES = {1: "wait", 2: "run", 3: "done"}
STATUS = {1: "pass", 2: "fail", 3: "skip", 4: "info"}
WHY = {1: "needs a jumper wire", 2: "line is held by the board (port LED, pull switch) or a click", 3: "too fast to observe",
       4: "no device on the bus", 5: "the MCU has no speed which is low enough to observe",
       6: "the driver reports that it is not supported",
       7: "bus lines are low while idle: pull-ups are missing or switched off on the board"}
GROUPS = {"gpio": 0x01, "adc": 0x02, "pwm": 0x04, "uart": 0x08, "spi": 0x10, "i2c": 0x20, "one_wire": 0x40}
GO = 0x80000000


def test_names():
    text = (Path(__file__).parent.parent / "firmware" / "hil.h").read_text()
    names, value = {}, 0
    for name, start in re.findall(r"(HIL_T_\w+)(?:\s*=\s*(0x[0-9A-Fa-f]+))?", text):
        value = int(start, 16) if start else value + 1
        names[value] = name[6:].lower()
    return names


NAMES = test_names()
MAX_RESULTS = int(re.search(r"HIL_MAX_RESULTS\s+\((\d+)\)", (Path(__file__).parent.parent / "firmware" / "hil.h").read_text()).group(1))


def header(raw):
    keys = ("magic0", "magic1", "state", "command", "heartbeat", "clock_khz", "capabilities", "sockets",
            "running", "running_param", "count")
    return dict(zip(keys, HEADER.unpack_from(raw)))


def results(raw, count):
    out = []
    for i in range(count):
        test, socket, status, param, expected, measured = RESULT.unpack_from(raw, HEADER.size + i * RESULT.size)
        out.append({"test": NAMES.get(test, hex(test)), "socket": socket, "status": STATUS.get(status, "?"),
                    "param": param, "expected": expected, "measured": measured,
                    **({"why": WHY.get(measured, "?")} if status == 3 else {})})
    return out
