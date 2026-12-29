#!/usr/bin/env python3
"""Creates devices/<MCU>.json for all Arm MCU cards which NECTO supports on UNI-DS v8.

Data comes from the NECTO database, linker scripts of the core packages and schematics.json.
Files with "manual": true are not changed.
"""
import json
import re
import sqlite3
import sys
from pathlib import Path

HIL = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(HIL))
from run import find_tools  # noqa: E402

BOARD = "UNI_DS_V8"
# Prefix of the name: OpenOCD target, address of the ID register, device ID.
STM32 = [
    ("STM32F03[01].C?6|STM32F031", "stm32f0x", 0x40015800, 0x444), ("STM32F030.C|STM32F091", "stm32f0x", 0x40015800, 0x442),
    ("STM32F042", "stm32f0x", 0x40015800, 0x445), ("STM32F071", "stm32f0x", 0x40015800, 0x448),
    ("STM32F100.E", "stm32f1x", 0xE0042000, 0x428), ("STM32F101.G", "stm32f1x", 0xE0042000, 0x430),
    ("STM32F103.C", "stm32f1x", 0xE0042000, 0x414), ("STM32F107", "stm32f1x", 0xE0042000, 0x418),
    ("STM32F2[01]", "stm32f2x", 0xE0042000, 0x411),
    ("STM32F30[23].C", "stm32f3x", 0xE0042000, 0x422), ("STM32F303.E", "stm32f3x", 0xE0042000, 0x446),
    ("STM32F334", "stm32f3x", 0xE0042000, 0x438), ("STM32F373", "stm32f3x", 0xE0042000, 0x432),
    ("STM32F401.B", "stm32f4x", 0xE0042000, 0x423), ("STM32F4[01][57]", "stm32f4x", 0xE0042000, 0x413),
    ("STM32F410", "stm32f4x", 0xE0042000, 0x458), ("STM32F411", "stm32f4x", 0xE0042000, 0x431),
    ("STM32F412", "stm32f4x", 0xE0042000, 0x441), ("STM32F4[12]3", "stm32f4x", 0xE0042000, 0x463),
    ("STM32F4[23][79]", "stm32f4x", 0xE0042000, 0x419), ("STM32F446", "stm32f4x", 0xE0042000, 0x421),
    ("STM32F469", "stm32f4x", 0xE0042000, 0x434),
    ("STM32F7[23][23]", "stm32f7x", 0xE0042000, 0x452), ("STM32F7[45][56]", "stm32f7x", 0xE0042000, 0x449),
    ("STM32F76[57]", "stm32f7x", 0xE0042000, 0x451), ("STM32H7[45]3", "stm32h7x", 0x5C001000, 0x450),
    ("STM32L021", "stm32l0", 0x40015800, 0x457), ("STM32L0[34]1", "stm32l0", 0x40015800, 0x425),
    ("STM32L073", "stm32l0_dual_bank", 0x40015800, 0x447),
    ("STM32L15[12].D", "stm32l1x_dual_bank", 0xE0042000, 0x436), ("STM32L1[56]2.E", "stm32l1x_dual_bank", 0xE0042000, 0x437),
    ("STM32L4[34]2", "stm32l4x", 0xE0042000, 0x435), ("STM32L4A6", "stm32l4x", 0xE0042000, 0x461),
    ("STM32L4[RS]5", "stm32l4x", 0xE0042000, 0x470)]
VENDORS = {"STMicroelectronics": "stm32", "NXP": "kinetis", "Texas Instruments": "tiva"}
SPEED = {"stm32l0": 1000, "stm32l0_dual_bank": 1000, "stm32l1x_dual_bank": 1000}


def memory(script):
    """Regions of a linker script: name, start, size."""
    size = lambda t: int(t[:-1]) * 1024 if t[-1] in "Kk" else int(t, 0)
    block = re.search(r"^MEMORY\s*\{(.*?)\}", script.read_text(errors="replace"), re.M | re.S).group(1)
    return [(n, int(a, 0), size(s)) for n, a, s in
            re.findall(r"(\w+)\s*(?:\([^)]*\))?\s*:\s*ORIGIN\s*=\s*(\w+)\s*,\s*LENGTH\s*=\s*(\w+)", block)]


def merge(blocks):
    """Continuous and overlapping blocks become one."""
    out = []
    for start, size in sorted(blocks):
        if out and start <= out[-1][0] + out[-1][1]:
            out[-1][1] = max(out[-1][1], start + size - out[-1][0])
        else:
            out.append([start, size])
    return out


def target(mcu, vendor):
    """OpenOCD configuration and the way to recognize the chip."""
    start = ["adapter driver cmsis-dap", "transport select swd"]
    if vendor == "stm32":
        found = [x for x in STM32 if re.match(x[0], mcu)]
        if len(found) != 1:
            raise ValueError(f"{mcu}: {len(found)} matches in STM32")
        _, name, address, value = found[0]
        return [*start, f"source [find target/{name}.cfg]", f"adapter speed {SPEED.get(name, 2000)}"], \
            {"address": f"0x{address:08X}", "value": f"0x{value:08X}", "mask": "0x00000FFF"}
    if vendor == "kinetis":
        # MK64FN1M0VDC12: the flash driver writes xxx instead of temperature and package.
        name = re.sub(r"V[A-Z]{2}(\d+)$", r"\\w{3}\1", mcu)
        return [*start, "source [find target/kx.cfg]", "adapter speed 1000"], {"flash_name": name}
    return [*start, "source [find target/stellaris.cfg]", "adapter speed 1000"], {"flash_name": mcu}


def main():
    tools = find_tools()
    core = {"mikroc": Path(tools["core_mikroc"]), "gcc": Path(tools["core_gcc"])}
    schematics = json.loads((HIL / "schematics.json").read_text())
    db = sqlite3.connect(f"file:{tools['necto_db']}?mode=ro", uri=True)
    rows = db.execute("""select d.uid, d.name, d.vendor, d.flash, d.ram, d.sdk_config from Devices d
                         join BoardToDevice b on b.device_uid = d.uid where b.board_uid = ?""", (BOARD,)).fetchall()
    written = 0
    for uid, name, vendor, flash, ram, config in rows:
        config = json.loads(config)
        mcu = config["MCU_NAME"]
        path = HIL / "devices" / f"{mcu}.json"
        if vendor not in VENDORS or (path.exists() and json.loads(path.read_text()).get("manual")):
            continue
        scripts = [p for p in (core["gcc"] / "linker_scripts").rglob("*.ld") if p.stem.lower() == mcu.lower()]
        definition = json.loads((core["mikroc"] / "def" / f"{mcu}.json").read_text())
        if not scripts:
            print(f"{mcu}: no linker script, skipped")
            continue
        regions = memory(scripts[0])
        program = [r for r in regions if re.search(r"FLASH|INTERRUPT", r[0])]
        # Tightly coupled instruction memory and SRAM of other domains is not accessible before the start.
        data = [[a, s] for n, a, s in regions if (n, a, s) not in program and not re.search(r"ITCM|RAM_D[23]", n) and s >= 0x400]
        column = "stm_sdk_config" if vendor == "STMicroelectronics" else "sdk_config"
        # The package with the most pins is on the card.
        pins, package = db.execute(f"""select p.pin_count, p.{column} from DeviceToPackage d join Packages p on p.uid = d.package_uid
                                       where d.device_uid = ? order by p.pin_count desc""", (uid,)).fetchone()
        package = json.loads(package)["_MSDK_PACKAGE_NAME_"]
        openocd, chip = target(mcu, VENDORS[vendor])
        version = schematics.get(mcu, {})
        # GCC puts all variables into this region.
        main_ram = next(s for name in ("RAM", "SRAM", "DTCMRAM") for n, _, s in regions if n == name)
        device = {
            "mcu": mcu, "vendor": vendor, "card": config["_MSDK_MCU_CARD_NAME_"], "card_version": version.get("schematic"),
            "board": f"UNI-DS v8 with {name}", "compiler": "mikroc",
            "clock_mhz": f"{float(definition['clock']):.6f}", "flash": int(flash), "ram": int(ram), "ram_main": main_ram,
            "ram_blocks": [[f"0x{a:08X}", s] for a, s in merge(data)],
            "program_memory": [[f"0x{a:08X}", f"0x{a + s:08X}"] for a, s in merge([[a, s] for _, a, s in program])],
            "port": VENDORS[vendor], "id": chip, "openocd_tool": "openocd_xpack", "openocd": openocd,
            "sdk_config": {**config, "_MSDK_ETH_PHY_CHIP_": config.get("_MSDK_ETH_PHY_CHIP_", "NULL"),
                           "_MSDK_BOARD_NAME_": "BOARD_UNI_DS_V8", "_MSDK_PACKAGE_NAME_": package,
                           "_MSDK_PACKAGE_PIN_COUNT_": str(pins), "_MSDK_DIP_SOCKET_TYPE_": "", "_MSDK_SHIELD_": "", "_MSDK_TFT_BOARD_": ""}}
        path.write_text(json.dumps(device, indent=1) + "\n")
        written += 1
    print(f"{written} device files")


if __name__ == "__main__":
    main()
