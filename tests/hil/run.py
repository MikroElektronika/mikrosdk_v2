#!/usr/bin/env python3
"""One click hardware test of mikroSDK on mikroBUS sockets.

Connect the board and the debug probe, then run without arguments:

    python3 tests/hil/run.py

The connected device is recognized, firmware is built and flashed, all tests are
run and the report is opened. Exit code: 0 passed, 1 failed, 2 passed but not
everything was covered, 3 the test could not be run.
"""
import argparse
import datetime
import json
import os
import re
import sys
import webbrowser
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE / "tools"))
import coverage  # noqa: E402
import result_page as page  # noqa: E402
import report  # noqa: E402
import session  # noqa: E402
import images  # noqa: E402
from builder import BuildError  # noqa: E402
from jtag_ram import JtagRamProbe  # noqa: E402
from probe import Probe, ProbeError  # noqa: E402


def find_tools():
    tools = {}
    for name, paths in json.loads((HERE / "tools.json").read_text()).items():
        if name.startswith("_"):
            continue
        override = os.environ.get("HIL_" + name.upper())
        paths = [override] if override else paths
        found = [p for p in ((HERE / Path(x).expanduser()).resolve() for x in paths) if p.exists()]
        tools[name] = str(found[0]) if found else None
    return tools


def number(text):
    return int(text, 0) if isinstance(text, str) else text


def connect(tools, device, work):
    work.mkdir(parents=True, exist_ok=True)
    if "jtag_ram" in device:
        probe = JtagRamProbe(device["jtag_ram"])
    else:
        tool = tools[device.get("openocd_tool", "openocd")]
        if not tool:
            raise ProbeError("OpenOCD not found, set its path in tools.json")
        probe = Probe(tool, device["openocd"], log=work / "openocd.log")
    try:
        chip = device["id"]
        if "flash_name" in chip:
            text = probe.command("flash probe 0; capture {flash info 0}") + probe.log.read_text()
            if not re.search(chip["flash_name"], text):
                raise ProbeError(f"connected device is not {device['mcu']}")
        else:
            value = probe.read_word(number(chip["address"]))
            if (value & number(chip["mask"])) != number(chip["value"]):
                raise ProbeError(f"connected device is not {device['mcu']} (id 0x{value:08X})")
    except ProbeError:
        probe.close()
        raise
    return probe


SWD = ["adapter driver cmsis-dap", "transport select swd", "adapter speed 1000", "swd newdap chip cpu -irlen 4",
       "dap create chip.dap -chain-position chip.cpu", "target create chip.cpu cortex_m -dap chip.dap -ap-num 0",
       "cortex_m reset_config sysresetreq"]


def detect(tools, devices, work):
    """Names of all devices which fit to the inserted card. Devices of one family often have the same ID."""
    work.mkdir(parents=True, exist_ok=True)
    found, problems = [], []
    try:
        probe = Probe(tools["openocd_xpack"], SWD, log=work / "detect.log", examine=False)
        try:
            known = {}
            for device in devices:
                chip = device["id"]
                if "jtag_ram" in device or "address" not in chip:
                    continue
                if chip["address"] not in known:
                    try:
                        known[chip["address"]] = probe.read_word(number(chip["address"]))
                    except ProbeError:
                        known[chip["address"]] = None
                value = known[chip["address"]]
                if value is not None and (value & number(chip["mask"])) == number(chip["value"]):
                    found.append(device)
        finally:
            probe.close()
        if found:
            return found
        # Kinetis and Tiva are recognized by the flash driver.
        for tried in {tuple(d["openocd"]): d for d in devices if "flash_name" in d["id"]}.values():
            for device in [d for d in devices if d.get("openocd") == tried["openocd"]]:
                try:
                    connect(tools, device, work).close()
                    found.append(device)
                except ProbeError as error:
                    problems.append(f"{device['mcu']}: {error}")
                    if "not found" in str(error):
                        break
            if found:
                return found
    except ProbeError as error:
        problems.append(f"SWD: {error}")
    for device in [d for d in devices if "jtag_ram" in d]:
        try:
            connect(tools, device, work).close()
            return [device]
        except ProbeError as error:
            problems.append(f"{device['mcu']}: {error}")
    raise ProbeError("no known device is connected\n" + "\n".join(p[:600] for p in problems))


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--device", help="name of a file in devices/, found automatically when omitted")
    parser.add_argument("--groups", default="all", help="comma separated: " + ", ".join(report.GROUPS))
    parser.add_argument("--compiler", choices=("mikroc", "gcc"), help="instead of the compiler in the device file")
    parser.add_argument("--hex", type=Path, help="use firmware which is already built, for example in NECTO Studio")
    parser.add_argument("--clean", action="store_true", help="build everything again")
    parser.add_argument("--detect", action="store_true", help="only show which device is connected")
    parser.add_argument("--work", type=Path, default=Path.home() / ".cache" / "mikrosdk_hil")
    parser.add_argument("--no-open", action="store_true", help="do not open the report")
    args = parser.parse_args()

    groups = list(report.GROUPS) if args.groups == "all" else args.groups.split(",")
    unknown = [g for g in groups if g not in report.GROUPS]
    if unknown:
        parser.error("unknown group: " + ", ".join(unknown))
    tools = find_tools()
    files = [HERE / "devices" / f"{args.device}.json"] if args.device else sorted((HERE / "devices").glob("*.json"))

    devices = [json.loads(f.read_text()) for f in files]
    if args.detect or not args.device:
        devices = detect(tools, devices, args.work)
        names = ", ".join(d["mcu"] for d in devices)
        print(f"Connected: {names}", flush=True)
        if args.detect:
            return 0
        if len(devices) > 1:
            raise ProbeError("these devices have the same ID, choose one with --device: " + names)
    device = devices[0]
    compiler = args.compiler or device["compiler"]
    work = images.folder(device, compiler, args.work)
    device["compiler"] = compiler
    print(f"{device['mcu']} on {device['board']}, compiler {compiler}", flush=True)
    profile = coverage.load_profile()
    if args.hex:
        firmware = [[groups, str(args.hex), None]]
    else:
        # Before connecting: a build takes longer than the probe should wait.
        firmware = images.make(device, compiler, tools, args.work, clean=args.clean, say=lambda text: print(text, flush=True))
    ram = [[number(a), size] for a, size in device["ram_blocks"]]

    probe = connect(tools, device, work)
    results, hangs = [], []
    first = None
    try:
        for part_groups, image, address in firmware:
            part_groups = [g for g in part_groups if g in groups]
            if not part_groups:
                continue
            print("Loading ...", flush=True)
            probe.load(image, [[number(a), number(b)] for a, b in device["program_memory"]])
            if first is None:
                address = session.start(probe, ram, address)
                error = session.measure_clock(probe, address)
                first = session.read_header(probe, address)
                results.append({"test": "clock", "socket": 0, "status": "pass" if abs(error) < 1.5 else "fail", "param": first["clock_khz"],
                                "expected": 0, "measured": round(error * 100), "why": f"Delay against PC clock {error:+.2f}%"})
            for group in part_groups:
                _, part, hang, address = session.run_group(probe, ram, group, address)
                while hang:
                    hangs.append(hang)
                    part.append(hang)
                    if not 0 < hang["socket"] < first["sockets"]:
                        break
                    _, more, hang, address = session.run_group(probe, ram, group, address, first_socket=hang["socket"] + 1)
                    part += [r for r in more if r["test"] != "delay"]
                results += [r for r in part if r["test"] != "delay" or group == groups[0]]
                print(f"  {group:9}" + ", ".join(f"{sum(r['status'] == s for r in part)} {t}" for s, t in
                                                (("pass", "passed"), ("fail", "FAILED"), ("skip", "not covered"))), flush=True)
    finally:
        probe.close()

    rows = coverage.coverage(profile, results, first["sockets"])
    sdk = re.search(r"\[v(\d+\.\d+\.\d+)\]", (HERE.parent.parent / "changelog.md").read_text())
    run = {"mcu": device["mcu"], "vendor": device.get("vendor", ""), "card": device.get("card", ""), "card_version": device.get("card_version", ""),
           "compiler": compiler, "board": device["board"], "date": datetime.datetime.now().strftime("%Y-%m-%d %H:%M"),
           "sdk": sdk.group(1) if sdk else "", "clock_khz": first["clock_khz"], "clock_error": error, "sockets": first["sockets"],
           "groups": groups, "verdict": coverage.verdict(results, rows, hangs), "coverage": rows, "results": results}
    folder = work / "reports" / datetime.datetime.now().strftime("%Y%m%d_%H%M%S")
    folder.mkdir(parents=True)
    (folder / "report.json").write_text(json.dumps(run, indent=1))
    (folder / "report.html").write_text(page.page(run))
    print(f"\n{run['verdict']}\nReport: {folder / 'report.html'}")
    if not args.no_open:
        webbrowser.open((folder / "report.html").as_uri())
    return {"PASSED": 0, "FAILED": 1}.get(run["verdict"], 2)


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (ProbeError, BuildError, session.SessionError) as error:
        print(f"ERROR: {error}", file=sys.stderr)
        sys.exit(3)
