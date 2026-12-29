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
from builder import BuildError, GccBuild, MikroCBuild  # noqa: E402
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
    elif tools["openocd"]:
        probe = Probe(tools["openocd"], device["openocd"], log=work / "openocd.log")
    else:
        raise ProbeError("OpenOCD not found, set its path in tools.json")
    chip = device["id"]
    value = probe.read_word(number(chip["address"]))
    if (value & number(chip["mask"])) != number(chip["value"]):
        probe.close()
        raise ProbeError(f"connected device is not {device['mcu']} (id 0x{value:08X})")
    return probe


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--device", help="name of a file in devices/, found automatically when omitted")
    parser.add_argument("--groups", default="all", help="comma separated: " + ", ".join(report.GROUPS))
    parser.add_argument("--compiler", choices=("mikroc", "gcc"), help="instead of the compiler in the device file")
    parser.add_argument("--hex", type=Path, help="use firmware which is already built, for example in NECTO Studio")
    parser.add_argument("--quick", action="store_true", help="build only the firmware, mikroSDK is already built")
    parser.add_argument("--work", type=Path, default=Path.home() / ".cache" / "mikrosdk_hil")
    parser.add_argument("--no-open", action="store_true", help="do not open the report")
    args = parser.parse_args()

    groups = list(report.GROUPS) if args.groups == "all" else args.groups.split(",")
    unknown = [g for g in groups if g not in report.GROUPS]
    if unknown:
        parser.error("unknown group: " + ", ".join(unknown))
    tools = find_tools()
    files = [HERE / "devices" / f"{args.device}.json"] if args.device else sorted((HERE / "devices").glob("*.json"))

    probe = device = None
    problems = []
    for file in files:
        candidate = json.loads(file.read_text())
        try:
            probe = connect(tools, candidate, args.work / candidate["mcu"])
            device = candidate
            break
        except ProbeError as error:
            problems.append(f"{file.stem}: {error}")
    if not probe:
        raise ProbeError("no known device is connected\n" + "\n".join(problems))

    try:
        if args.compiler and args.compiler != device["compiler"]:
            device["compiler"] = args.compiler
            work = args.work / f"{device['mcu']}_{args.compiler}"
        else:
            work = args.work / device["mcu"]
        print(f"Found {device['mcu']} on {device['board']}, compiler {device['compiler']}", flush=True)
        profile = coverage.load_profile()
        image = args.hex
        if not image:
            builder = {"mikroc": MikroCBuild, "gcc": GccBuild}[device["compiler"]]
            other = {"mikroc": ("gcc", "core_gcc", "gcc_cmake"), "gcc": ("mikroc", "core_mikroc", "mikroc_cmake", "mikroe_cmake")}[device["compiler"]]
            missing = [k for k, v in tools.items() if not v and k not in other + ("openocd",)]
            if missing:
                raise BuildError("not found, set the path in tools.json: " + ", ".join(missing))
            coverage.write_header(profile, work / "profile")
            build = builder(device, tools, work, HERE.parent.parent)
            build.prepare()
            if not args.quick:
                print("Building core and mikroSDK, this takes about a minute ...", flush=True)
                build.build_core()
                build.build_sdk()
            print("Building test firmware ...", flush=True)
            image = build.build_app(HERE / "firmware", "app", [f"HIL_PROFILE_DIR={work / 'profile'}"])

        print("Loading ...", flush=True)
        probe.load(image, [[number(a), number(b)] for a, b in device["program_memory"]])
        ram = (number(device["ram_start"]), device["ram"])
        address = session.start(probe, ram)
        error = session.measure_clock(probe, address)
        first = session.read_header(probe, address)

        results = [{"test": "clock", "socket": 0, "status": "pass" if abs(error) < 1.5 else "fail", "param": first["clock_khz"],
                    "expected": 0, "measured": round(error * 100), "why": f"Delay against PC clock {error:+.2f}%"}]
        hangs = []
        for group in groups:
            _, part, hang = session.run_group(probe, ram, group)
            if hang:
                hangs.append(hang)
                part.append(hang)
            results += [r for r in part if r["test"] != "delay" or group == groups[0]]
            print(f"  {group:9}" + ", ".join(f"{sum(r['status'] == s for r in part)} {t}" for s, t in
                                            (("pass", "passed"), ("fail", "FAILED"), ("skip", "not covered"))), flush=True)
    finally:
        probe.close()

    rows = coverage.coverage(profile, results, first["sockets"])
    sdk = re.search(r"\[v(\d+\.\d+\.\d+)\]", (HERE.parent.parent / "changelog.md").read_text())
    run = {"mcu": device["mcu"], "board": device["board"], "date": datetime.datetime.now().strftime("%Y-%m-%d %H:%M"),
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
