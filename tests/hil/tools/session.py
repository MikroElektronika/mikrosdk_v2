"""Runs the firmware group by group and collects results, also when a test hangs."""
import time

import report


class SessionError(RuntimeError):
    pass


def find_report(probe, ram):
    """`ram` is a list of [start, size]."""
    for start, size in ram:
        step = 0x4000
        for offset in range(0, size, step):
            raw = probe.read(start + offset, min(step + 8, size - offset))
            position = raw.find(report.MAGIC)
            while position >= 0 and position % 4:
                position = raw.find(report.MAGIC, position + 1)
            if position >= 0:
                return start + offset + position
    raise SessionError("the firmware did not start: no report in RAM")


def read_header(probe, address):
    return report.header(probe.read(address, report.HEADER.size))


def start(probe, ram, address=None):
    """Returns the address of the report. It is the same after every reset of one firmware."""
    # Old report must not be mistaken for a new one.
    probe.restart([[address, 8]] if address else ram)
    if address:
        for _ in range(40):
            time.sleep(0.05)
            if probe.read(address, 8) == report.MAGIC:
                return address
        raise SessionError("the firmware did not start after a reset")
    time.sleep(0.7)
    return find_report(probe, ram)


def measure_clock(probe, address, seconds=3.0):
    """Real time of Delay_ms against the PC clock, in percent of error."""
    first = read_header(probe, address)["heartbeat"]
    begin = time.monotonic()
    time.sleep(seconds)
    last = read_header(probe, address)["heartbeat"]
    elapsed = time.monotonic() - begin
    if last == first:
        raise SessionError("the firmware is not running")
    return ((last - first) * 0.010 / elapsed - 1) * 100


def take(probe, address, head, taken):
    """Reads new results from the ring and makes place for the next ones."""
    first, size = address + report.HEADER.size, report.RESULT.size
    raw = b""
    while taken < head["count"]:
        index = taken % head["capacity"]
        part = min(head["count"] - taken, head["capacity"] - index)
        raw += probe.read(first + index * size, part * size)
        taken += part
    probe.write_word(address + 44, taken)
    return report.results(raw), taken


def run_group(probe, ram, group, address=None, timeout=240, quiet=20, first_socket=1):
    """Returns (header, results, hang, address). `hang` names the test which never ended."""
    address = start(probe, ram, address)
    probe.write_word(address + 12, report.GO | report.GROUPS[group] | (first_socket - 1) << 8)
    begin = progress = time.monotonic()
    before = None
    hang = None
    taken = 0
    found = []
    while True:
        time.sleep(0.1)
        head = read_header(probe, address)
        if head["count"] > taken:
            part, taken = take(probe, address, head, taken)
            found += part
        if head["state"] == 3:
            break
        mark = (head["count"], head["running"], head["running_param"])
        now = time.monotonic()
        if mark != before:
            before, progress = mark, now
        if now - progress > quiet or now - begin > timeout:
            pc = probe.program_counter()
            hang = {"test": report.NAMES.get(head["running"] >> 8, "?"), "socket": head["running"] & 0xFF,
                    "param": head["running_param"], "status": "fail", "expected": 0, "measured": 0,
                    "why": f"hangs, pc 0x{pc:08X}"}
            break
    return head, found, hang, address
