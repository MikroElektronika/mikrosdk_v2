"""Runs the firmware group by group and collects results, also when a test hangs."""
import time

import report


class SessionError(RuntimeError):
    pass


def find_report(probe, ram_start, ram_size):
    raw = probe.read(ram_start, ram_size)
    position = raw.find(report.MAGIC)
    while position >= 0 and position % 4:
        position = raw.find(report.MAGIC, position + 1)
    if position < 0:
        raise SessionError("the firmware did not start: no report in RAM")
    return ram_start + position


def read_header(probe, address):
    return report.header(probe.read(address, report.HEADER.size))


def start(probe, ram):
    # Old report must not be mistaken for a new one.
    probe.must("reset halt")
    probe.must(f"mww 0x{ram[0]:08X} 0 {ram[1] // 4}")
    probe.run()
    time.sleep(0.7)
    return find_report(probe, *ram)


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


def run_group(probe, ram, group, timeout=120, quiet=20):
    """Returns (header, results, hang). `hang` names the test which never ended."""
    address = start(probe, ram)
    probe.write_word(address + 12, report.GO | report.GROUPS[group])
    begin = progress = time.monotonic()
    before = None
    hang = None
    while True:
        time.sleep(0.25)
        head = read_header(probe, address)
        if head["state"] == 3:
            break
        mark = (head["count"], head["running"], head["running_param"])
        now = time.monotonic()
        if mark != before:
            before, progress = mark, now
        if now - progress > quiet or now - begin > timeout:
            probe.must("halt")
            pc = probe.command("reg pc").strip()
            hang = {"test": report.NAMES.get(head["running"] >> 8, "?"), "socket": head["running"] & 0xFF,
                    "param": head["running_param"], "status": "fail", "expected": 0, "measured": 0,
                    "why": f"hangs, {pc}"}
            break
    if head["count"] >= report.MAX_RESULTS:
        raise SessionError(f"{group}: too many results, increase HIL_MAX_RESULTS")
    raw = probe.read(address, report.HEADER.size + head["count"] * report.RESULT.size)
    return head, report.results(raw, head["count"]), hang
