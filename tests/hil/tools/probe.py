"""Debug probe access through OpenOCD: flash, reset and read or write RAM while running."""
import socket
import subprocess
import tempfile
import time
from pathlib import Path


class ProbeError(RuntimeError):
    pass


def hex_data(path):
    """Continuous blocks of a hex file: [[address, data], ...]."""
    base, blocks = 0, []
    for line in Path(path).read_text().split():
        raw = bytes.fromhex(line[1:])
        if sum(raw) & 0xFF:
            raise ProbeError(f"{path}: checksum error")
        size, offset, kind = raw[0], int.from_bytes(raw[1:3], "big"), raw[3]
        if kind == 4:
            base = int.from_bytes(raw[4:6], "big") << 16
        elif kind == 2:
            base = int.from_bytes(raw[4:6], "big") << 4
        elif kind == 0 and size:
            start = base + offset
            if blocks and blocks[-1][0] + len(blocks[-1][1]) == start:
                blocks[-1][1] += raw[4:-1]
            else:
                blocks.append([start, bytearray(raw[4:-1])])
    return [[start, bytes(data)] for start, data in sorted(blocks)]


class Probe:
    """`config` is a list of OpenOCD commands which describe the probe and the target."""

    def __init__(self, openocd, config, port=16666, log=None, examine=True):
        self.log = Path(log or tempfile.mkstemp(suffix=".log")[1])
        script = self.log.with_suffix(".cfg")
        script.write_text("\n".join([*config, f"tcl_port {port}", "telnet_port disabled", "gdb_port disabled"]) + "\n")
        # The log goes to a file, only answers go through the socket.
        self.process = subprocess.Popen([str(openocd), "-f", str(script)],
                                        stdout=self.log.open("w"), stderr=subprocess.STDOUT)
        self.sock = None
        for _ in range(100):
            if self.process.poll() is not None:
                break
            try:
                self.sock = socket.create_connection(("127.0.0.1", port), timeout=120)
                break
            except OSError:
                time.sleep(0.1)
        if not self.sock:
            self.close()
            raise ProbeError("debug probe or target not found:\n" + self.log.read_text()[-1500:])
        if examine:
            self.examine()

    def examine(self):
        if "halted" not in self.command("reset halt; [target current] curstate") + self.command("[target current] curstate"):
            raise ProbeError("target does not halt:\n" + self.log.read_text()[-1500:])

    def command(self, text):
        try:
            self.sock.sendall(f"catch {{{text}}} answer; set answer".encode() + b"\x1a")
        except OSError:
            raise ProbeError("OpenOCD stopped:\n" + self.log.read_text()[-1500:])
        answer = b""
        while not answer.endswith(b"\x1a"):
            try:
                part = self.sock.recv(65536)
            except OSError:
                part = b""
            if not part:
                raise ProbeError("OpenOCD stopped:\n" + self.log.read_text()[-1500:])
            answer += part
        return answer[:-1].decode(errors="replace")

    def must(self, text):
        code = self.command(f"set code [catch {{{text}}} message]; set message \"$code $message\"")
        if not code.startswith("0"):
            raise ProbeError(f"{text}: {code}\n" + self.log.read_text()[-1500:])
        return code[2:]

    def load(self, image, allowed):
        """Writes and verifies a hex file. Refuses anything outside of the allowed ranges."""
        for start, data in hex_data(image):
            end = start + len(data)
            if not any(low <= start and end <= high for low, high in allowed):
                raise ProbeError(f"{image} writes 0x{start:08X}-0x{end:08X}, which is not program memory")
        self.must("reset halt")
        self.must(f"flash write_image erase {{{image}}}")
        self.must(f"verify_image {{{image}}}")

    def restart(self, blocks):
        """Clears blocks of RAM, [[start, size], ...], and starts the program from reset."""
        self.must("reset halt")
        for start, size in blocks:
            self.must(f"mww 0x{start:08X} 0 {size // 4}")
        self.must("reset run")

    def program_counter(self):
        self.must("halt")
        return int(self.must("capture {reg pc}").split("0x")[-1], 16)

    def read_word(self, address):
        return int(self.must(f"read_memory 0x{address:08X} 32 1"), 0)

    def read(self, address, size):
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "dump.bin"
            self.must(f"dump_image {{{path}}} 0x{address:08X} {size}")
            return path.read_bytes()

    def write_word(self, address, value):
        self.must(f"mww 0x{address:08X} 0x{value:08X}")

    def close(self):
        if self.sock:
            try:
                self.command("reset run")
                self.sock.sendall(b"shutdown\x1a")
            except (OSError, ProbeError):
                pass
            self.sock.close()
        try:
            self.process.wait(timeout=5)
        except subprocess.TimeoutExpired:
            self.process.kill()
