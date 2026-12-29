"""Compares the results with parameters which click drivers use (click_profile.json)."""
import json
from pathlib import Path

ORDER = ["fail", "none", "partial", "pass"]


def load_profile():
    return json.loads((Path(__file__).parent.parent / "click_profile.json").read_text())


def limits(device):
    """Buffers of the firmware and groups of each build, for the memory of the device."""
    flash, ram = device["flash"], device.get("ram_main", device["ram"])
    # The complete test takes about 60 KB of flash and 20 KB of RAM.
    single = flash < 0x18000 or ram < 0x6000
    samples = 6000 if ram >= 0x6000 else 2000 if ram >= 0x1800 else 1000 if ram >= 0x1000 else 400
    results = 450 if ram >= 0x6000 else 64 if ram >= 0x1800 else 16 if ram >= 0x1000 else 8
    return {"samples": samples, "results": results, "single": single}


def write_header(profile, folder, device, groups=0x7F):
    """Test matrix of the firmware, generated from the click drivers, and settings of the device."""
    values = profile["values"]
    numbers = lambda key: ",".join(str(v) for v in sorted(int(x) for x in values[key]))
    lines = ["/* Generated from click_profile.json. */", "#ifndef HIL_PROFILE_H", "#define HIL_PROFILE_H",
             f"#define HIL_PWM_FREQS {numbers('pwm_freq')}", f"#define HIL_UART_BAUDS {numbers('uart_baud')}",
             f"#define HIL_SPI_SPEEDS {numbers('spi_speed')}"]
    size = limits(device)
    lines += [f"#define HIL_LOG_SAMPLES ({size['samples']})", f"#define HIL_MAX_RESULTS ({size['results']})",
              f"#define HIL_BUILD_GROUPS ({groups:#04x})"]
    if device.get("port"):
        lines.append(f"#define HIL_FAMILY_{device['port'].upper()}")
    if "14" in values["adc_resolution"]:
        lines.append("#define HIL_ADC_14_BIT")
    folder.mkdir(parents=True, exist_ok=True)
    (folder / "hil_profile.h").write_text("\n".join(lines + ["#endif", ""]))


def worst(states):
    return min(states, key=ORDER.index) if states else "none"


class Socket:
    """Results of one socket."""

    def __init__(self, results, number):
        self.items = [r for r in results if r["socket"] == number]

    def of(self, test, param=None):
        """pass, fail or none for a test. A skipped test proves nothing."""
        found = [r["status"] for r in self.items
                 if r["test"] == test and (param is None or r["param"] == param) and r["status"] != "info"]
        if "fail" in found:
            return "fail"
        return "pass" if found and all(s == "pass" for s in found) else "none"

    @staticmethod
    def need(must, extra=()):
        """`must` decides, `extra` only shows what is not proven yet."""
        state = worst(must)
        if state == "pass" and any(s != "pass" for s in extra):
            return "fail" if "fail" in extra else "partial"
        return state

    def uart_pin(self):
        return "pass" if "pass" in (self.of("uart_rx_pin"), self.of("uart_loop_wire")) else self.of("uart_rx_pin")

    def spi_pin(self):
        return "pass" if "pass" in (self.of("spi_miso_pin"), self.of("spi_loop_wire")) else self.of("spi_miso_pin")

    def loop(self, bus, param):
        states = [self.of(f"{bus}_loop_wire", param), self.of(f"{bus}_loop_internal", param)]
        return "fail" if "fail" in states else ("pass" if "pass" in states else "none")

    def state(self, kind, value):
        if kind == "i2c_speed":
            speed = int(value)
            data = worst([self.of("i2c_read", r["param"]) for r in self.items
                          if r["test"] == "i2c_read" and r["param"] & 0xFFFFFF == speed] or ["none"])
            return self.need([self.of("i2c_nack", speed), self.of("i2c_release", speed), self.of("i2c_rate", speed)], [data])
        if kind == "spi_speed":
            speed = int(value)
            return self.need([self.of("spi_rate", speed), *[self.loop("spi", speed * 10 + m) for m in range(4)]], [self.spi_pin()])
        if kind == "spi_mode":
            return self.need([self.of("spi_wave", int(value)), self.of("spi_idle", int(value))], [self.spi_pin()])
        if kind == "uart_baud":
            return self.need([self.of("uart_tx_baud", int(value)), self.loop("uart", int(value))], [self.uart_pin()])
        if kind == "uart_parity":
            return self.of("uart_tx_frame") if value == "none" else self.of("uart_tx_parity", 1 if value == "even" else 2)
        if kind == "uart_stop":
            return self.of("uart_tx_stop", int(value))
        if kind == "uart_data":
            return self.of("uart_tx_frame")
        if kind == "uart_blocking":
            return self.of("uart_blocking") if value == "True" else self.of("uart_empty") if self.uart_pin() == "pass" \
                else self.need([self.loop("uart", 115200)], ["none"])
        if kind == "pwm_freq":
            state = self.of("pwm_freq", int(value))
            return "partial" if state == "none" and self.of("pwm_toggles", int(value)) == "pass" else state
        if kind == "adc_resolution":
            if value == "default":
                return worst([self.of(t) for t in ("adc_open", "adc_high", "adc_low", "adc_switch")])
            return self.of("adc_resolution", int(value))
        if kind == "one_wire":
            return self.need([self.of("ow_reset_time"), self.of("ow_write")], [self.of("ow_presence"), self.of("ow_no_device")])
        if kind == "gpio_out":
            return worst([self.of(t) for t in ("gpio_out_high", "gpio_out_low", "gpio_toggle", "gpio_short")])
        if kind == "gpio_in":
            must = [r for r in self.items if r["test"] in ("gpio_in_high", "gpio_in_low")]
            if any(r["status"] == "fail" for r in must):
                return "fail"
            passed = sum(r["status"] == "pass" for r in must)
            return "pass" if must and passed == len(must) else "partial" if passed else "none"
        return "none"


def coverage(profile, results, sockets):
    """Rows: kind, value, number of clicks, state of every socket."""
    kinds = {k: dict(v) for k, v in profile["values"].items()}
    kinds.update({k: {"all": profile["drivers"][k]} for k in ("gpio_out", "gpio_in", "one_wire")})
    data = [Socket(results, n) for n in range(1, sockets + 1)]
    rows = []
    for kind, values in kinds.items():
        for value, clicks in sorted(values.items(), key=lambda x: -x[1]):
            rows.append({"kind": kind, "value": value, "clicks": clicks, "sockets": [s.state(kind, value) for s in data]})
    return rows


def verdict(results, rows, hangs):
    if hangs or any(r["status"] == "fail" for r in results):
        return "FAILED"
    if any(s != "pass" for row in rows for s in row["sockets"]):
        return "PASSED, NOT FULLY COVERED"
    return "PASSED"
