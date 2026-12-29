#!/usr/bin/env python3
"""Collects bus parameters which click drivers use, from a click_repository checkout.

The result (click_profile.json) defines the test matrix: every value that is
used by at least one click has to be verified on hardware.

Usage: click_profile.py <click_repository> <output.json>
"""
import collections
import json
import re
import sys
from pathlib import Path

ALIASES = {
    "I2C_MASTER_SPEED_STANDARD": 100000, "I2C_MASTER_SPEED_FULL": 400000, "I2C_MASTER_SPEED_FAST": 1000000,
    "SPI_MASTER_MODE_0": 0, "SPI_MASTER_MODE_1": 1, "SPI_MASTER_MODE_2": 2, "SPI_MASTER_MODE_3": 3,
    "SPI_MASTER_MODE_DEFAULT": 0,
    "UART_PARITY_NONE": "none", "UART_PARITY_EVEN": "even", "UART_PARITY_ODD": "odd", "UART_PARITY_DEFAULT": "none",
    "UART_STOP_BITS_HALF": 0.5, "UART_STOP_BITS_ONE": 1, "UART_STOP_BITS_ONE_AND_A_HALF": 1.5,
    "UART_STOP_BITS_TWO": 2, "UART_STOP_BITS_DEFAULT": 1,
    "UART_DATA_BITS_7": 7, "UART_DATA_BITS_8": 8, "UART_DATA_BITS_9": 9, "UART_DATA_BITS_DEFAULT": 8,
    "ANALOG_IN_RESOLUTION_DEFAULT": "default",
    **{f"ANALOG_IN_RESOLUTION_{b}_BIT": b for b in (6, 8, 10, 12, 14, 16)},
}
FIELDS = {
    "i2c_speed": r"cfg->i2c_speed\s*=(?!=)\s*([^;]+);",
    "spi_speed": r"cfg->spi_speed\s*=(?!=)\s*([^;]+);",
    "spi_mode": r"cfg->spi_mode\s*=(?!=)\s*([^;]+);",
    "uart_baud": r"cfg->(?:baud_rate|uart_speed|baud)\s*=(?!=)\s*([^;]+);",
    "uart_parity": r"cfg->parity(?:_bit)?\s*=(?!=)\s*([^;]+);",
    "uart_stop": r"cfg->stop_bits?\s*=(?!=)\s*([^;]+);",
    "uart_data": r"cfg->data_bits?\s*=(?!=)\s*([^;]+);",
    "uart_blocking": r"cfg->uart_blocking\s*=(?!=)\s*([^;]+);",
    "pwm_freq": r"cfg->(?:dev_pwm_freq|pwm_freq|freq_hz)\s*=(?!=)\s*([^;]+);",
    "adc_resolution": r"cfg->resolution\s*=(?!=)\s*([^;]+);",
}
DRIVERS = {"i2c": "drv_i2c_master.h", "spi": "drv_spi_master.h", "uart": "drv_uart.h", "pwm": "drv_pwm.h",
           "adc": "drv_analog_in.h", "one_wire": "drv_one_wire.h", "gpio_in": "drv_digital_in.h",
           "gpio_out": "drv_digital_out.h"}


def resolve(text, defines, depth=0):
    text = re.sub(r"\(\s*(?:u?int\d+_t|float)\s*\)", "", text).strip()
    while text.startswith("(") and text.endswith(")"):
        text = text[1:-1].strip()
    if text in ALIASES:
        return ALIASES[text]
    if text in defines and depth < 5:
        return resolve(defines[text], defines, depth + 1)
    number = re.fullmatch(r"(0x[0-9a-fA-F]+|\d+(?:\.\d+)?)[uUlLfF]*", text)
    if number:
        return int(number[1], 16) if number[1].startswith("0x") else int(float(number[1]))
    return {"true": True, "false": False}.get(text, text)


def main():
    root, out = Path(sys.argv[1]), Path(sys.argv[2])
    values = {k: collections.Counter() for k in FIELDS}
    drivers, examples, clicks = collections.Counter(), collections.defaultdict(dict), 0
    for lib in sorted(root.glob("clicks/*/lib*")):
        sources = [*lib.rglob("*.c"), *lib.rglob("*.h")]
        text = "\n".join(p.read_text(errors="replace") for p in sources)
        if not text:
            continue
        clicks += 1
        text = re.sub(r"/\*.*?\*/|//[^\n]*", "", text, flags=re.S)
        defines = dict(re.findall(r"^\s*#define\s+(\w+)[ \t]+(.+?)\s*$", text, re.M))
        for name, header in DRIVERS.items():
            drivers[name] += header in text
        for field, pattern in FIELDS.items():
            found = {str(resolve(m, defines)) for m in re.findall(pattern, text)}
            # Unknown names and expressions can not be tested, so they are left out.
            for value in {v for v in found if re.fullmatch(r"[\d.]+|none|even|odd|default|True|False", v)}:
                values[field][value] += 1
                examples[field].setdefault(value, lib.parent.name)
    out.write_text(json.dumps({
        "clicks": clicks, "drivers": dict(drivers),
        "values": {k: dict(v.most_common()) for k, v in values.items()},
        "example": examples}, indent=1) + "\n")


if __name__ == "__main__":
    main()
