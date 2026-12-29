"""CMSIS-DAP JTAG access for MCUs which run from RAM, without OpenOCD.

Some MCUs have no flash of their own: a boot ROM copies a signed image from a serial
flash to the code RAM. The debugger can write that RAM, so a test runs without touching
the serial flash, and a power cycle brings the original program back.

OpenOCD can not be used with CODEGRIP here: it reads the probe pins (DAP_SWJ_Pins), and
after that command CODEGRIP does not drive JTAG until the next DAP_Connect.
"""
import glob
import os
import select
import struct
import time

from probe import ProbeError, hex_data

DP_CTRL, DP_SELECT = 4, 8
AP_CSW, AP_TAR, AP_DRW = 0, 4, 12
POWER_UP, CLEAR_ERRORS, STICKY_ERROR = 0x50000000, 0x32, 0x20
DHCSR, DCRSR, DCRDR, DEMCR, AIRCR, VTOR = 0xE000EDF0, 0xE000EDF4, 0xE000EDF8, 0xE000EDFC, 0xE000ED0C, 0xE000ED08
DEBUG_KEY = 0xA05F0000


class Hid:
    """CMSIS-DAP v1 packets."""

    def __init__(self, vid, pid):
        self.fd = None
        for path in glob.glob("/sys/class/hidraw/hidraw*"):
            with open(path + "/device/uevent") as text:
                if f"HID_ID=0003:{vid:08X}:{pid:08X}" in text.read().upper():
                    try:
                        self.fd = os.open("/dev/" + os.path.basename(path), os.O_RDWR)
                    except OSError as error:
                        raise ProbeError(f"debug probe can not be opened: {error}") from error
                    break
        if self.fd is None:
            raise ProbeError("debug probe not found")
        while select.select([self.fd], [], [], 0)[0]:
            os.read(self.fd, 2048)
        self.size = 64
        answer = self.command([0, 0xFF])
        self.size = answer[2] | answer[3] << 8

    def command(self, data):
        os.write(self.fd, b"\0" + bytes(data).ljust(self.size if len(data) > 64 else 64, b"\0"))
        if not select.select([self.fd], [], [], 3)[0]:
            raise ProbeError("debug probe does not answer")
        answer = os.read(self.fd, 2048)
        if answer[0] != data[0]:
            raise ProbeError(f"debug probe answered {answer[0]} to command {data[0]}")
        return answer

    def close(self):
        if self.fd is not None:
            os.close(self.fd)
            self.fd = None


class JtagRamProbe:
    """The same interface as probe.Probe."""

    def __init__(self, config):
        self.config, self.segments, self.csw = config, [], None
        number = lambda key: int(config[key], 0) if isinstance(config[key], str) else config[key]
        self.hid = Hid(number("vid"), number("pid"))
        try:
            self._check([2, 2], 2, "JTAG is not supported by the probe")
            self._check([0x11, *number("speed").to_bytes(4, "little")], 0, "clock")
            self.hid.command([4, 0, 100, 0, 0, 0])
            self.hid.command([0x15, 1, number("ir_length")])
            # Reset of the TAP, after the switch from SWD to JTAG.
            self.hid.command(bytes.fromhex("1288ffffffffffffff3ce7ffffffffffffff1f"))
            code = int.from_bytes(self.hid.command([0x16, 0])[2:6], "little")
            if code != number("idcode"):
                raise ProbeError(f"no answer on JTAG (IDCODE 0x{code:08X}). The program in the MCU has to keep JTAG "
                                 "enabled, so turn the power off and on if a test has been interrupted")
            self._transfer([(0, 0, DP_CTRL, POWER_UP | CLEAR_ERRORS), (0, 0, DP_SELECT, 0)])
        except ProbeError:
            self.hid.close()
            raise

    def _check(self, data, expected, what):
        if self.hid.command(data)[1] != expected:
            raise ProbeError(what)

    def _transfer(self, operations):
        """List of (access port, read, register, value). An error of the bus is found by the status read at the end."""
        packet, reads = bytearray([5, 0, len(operations) + 1]), 1
        for port, read, register, value in operations:
            packet.append(port | read << 1 | register)
            if read:
                reads += 1
            else:
                packet += struct.pack("<I", value & 0xFFFFFFFF)
        packet.append(2 | DP_CTRL)
        answer = self.hid.command(packet)
        values = struct.unpack(f"<{reads}I", answer[3:3 + 4 * reads])
        failed = answer[1] != len(operations) + 1 or answer[2] != 1
        if failed or values[-1] & STICKY_ERROR:
            self.csw = None
            self.hid.command([5, 0, 1, DP_CTRL, *struct.pack("<I", POWER_UP | CLEAR_ERRORS)])
            raise ProbeError(f"bus error, first operation {operations[0]}")
        return values[:-1]

    def _mode(self, size):
        csw = 0x23000050 | {1: 0, 2: 1, 4: 2}[size]
        if self.csw != csw:
            self._transfer([(1, 0, AP_CSW, csw)])
            self.csw = csw

    def read_word(self, address, size=4):
        self._mode(size)
        value = self._transfer([(1, 0, AP_TAR, address), (1, 1, AP_DRW, 0)])[0]
        return value >> 8 * (address & 3) & (1 << 8 * size) - 1

    def write_word(self, address, value, size=4):
        self._mode(size)
        self._transfer([(1, 0, AP_TAR, address), (1, 0, AP_DRW, value << 8 * (address & 3))])

    def _block(self, address, count, read, data=b""):
        # The address of the port is incremented only inside of 1 KB.
        self._mode(4)
        self._transfer([(1, 0, AP_TAR, address)])
        answer = self.hid.command(bytes([6, 0]) + struct.pack("<H", count) + bytes([1 | read << 1 | AP_DRW]) + data)
        if answer[1] | answer[2] << 8 != count or answer[3] != 1:
            self._transfer([(0, 0, DP_CTRL, POWER_UP | CLEAR_ERRORS)])
            raise ProbeError(f"bus error at 0x{address:08X}")
        return answer[4:4 + 4 * count]

    def _pieces(self, start, end):
        while start < end:
            size = min(end - start, (self.hid.size - 16) & ~3, 1024 - (start & 1023))
            yield start, size
            start += size

    def read(self, address, size):
        first, last = address & ~3, (address + size + 3) & ~3
        data = b"".join(self._block(a, n // 4, 1) for a, n in self._pieces(first, last))
        self._transfer([(0, 1, DP_CTRL, 0)])
        return data[address - first:][:size]

    def write(self, address, data):
        data = data.ljust((len(data) + 3) & ~3, b"\0")
        for start, size in self._pieces(address, address + len(data)):
            self._block(start, size // 4, 0, data[start - address:][:size])
        self._transfer([(0, 1, DP_CTRL, 0)])

    def register(self, number, value=None):
        if value is not None:
            self.write_word(DCRDR, value)
        self.write_word(DCRSR, number | (0 if value is None else 1 << 16))
        return self.read_word(DCRDR)

    def halt(self):
        self.write_word(DHCSR, DEBUG_KEY | 3)
        for _ in range(50):
            if self.read_word(DHCSR) & 1 << 17:
                return
        raise ProbeError("target does not halt")

    def program_counter(self):
        self.halt()
        return self.register(15)

    # ---------------------------------------------------------------- the interface
    def load(self, image, allowed):
        blocks = hex_data(image)
        for start, data in blocks:
            if not any(low <= start and start + len(data) <= high for low, high in allowed):
                raise ProbeError(f"{image} writes 0x{start:08X}-0x{start + len(data):08X}, which is not program memory")
        # Memory is written by words, so blocks are aligned and small gaps are filled.
        self.segments = []
        for start, data in blocks:
            if self.segments and start - self.segments[-1][0] - len(self.segments[-1][1]) < 64:
                self.segments[-1][1] = self.segments[-1][1].ljust(start - self.segments[-1][0], b"\xFF") + data
            else:
                self.segments.append([start & ~3, bytes(start & 3) + data])

    def restart(self, blocks):
        """Resets the core and peripherals, clears RAM, writes the program and starts it like the boot ROM does."""
        self.halt()
        # Reset of the core only. A reset of the MCU would start the boot ROM, which turns JTAG off.
        self.write_word(DEMCR, 0x01000001)
        self.write_word(AIRCR, 0x05FA0001)
        time.sleep(0.01)
        self.halt()
        self.write_word(DEMCR, 0x01000000)
        for address, value in self.config.get("reset", []):
            self.write_word(int(address, 0), int(value, 0))
        for start, size in blocks:
            self.write(start, bytes(size))
        for start, data in self.segments:
            self.write(start, data)
            if self.read(start, len(data)) != data:
                raise ProbeError(f"program is not written correctly at 0x{start:08X}")
        base = self.segments[0][0]
        stack, entry = struct.unpack("<II", self.segments[0][1][:8])
        self.write_word(VTOR, base)
        self.register(17, stack)
        self.register(13, stack)
        self.register(20, 0)
        self.register(16, 0x01000000)
        self.register(15, entry & ~1)
        self.write_word(DHCSR, DEBUG_KEY | 1)

    def close(self):
        if self.hid.fd is not None:
            try:
                self.hid.command([3])
            finally:
                self.hid.close()
