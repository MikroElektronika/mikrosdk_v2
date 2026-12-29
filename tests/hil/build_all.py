#!/usr/bin/env python3
"""Builds the test firmware of all devices without hardware, several at once.

    python3 tests/hil/build_all.py                      all devices, all compilers
    python3 tests/hil/build_all.py --card MCU_CARD_29_FOR_STM32 --compiler gcc

After that, run.py only has to load the firmware when a card is inserted.
"""
import argparse
import concurrent.futures
import json
import re
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE / "tools"))
import images  # noqa: E402
from run import find_tools  # noqa: E402


def one(device, compiler, tools, work, jobs, clean):
    begin = time.monotonic()
    row = {"mcu": device["mcu"], "card": device.get("card"), "compiler": compiler}
    try:
        found = images.make(device, compiler, tools, work, jobs, clean, keep=False, say=lambda text: None)
        row.update(result="ok", builds=len(found))
    except Exception as error:  # One device must not stop the others.
        lines = [x for x in str(error).splitlines() if re.search(r"error|overflow|undefined|not enough|will not fit", x, re.I)]
        row.update(result="failed", error=(lines or str(error).splitlines())[0][:300], log=str(error).splitlines()[0])
    row["seconds"] = round(time.monotonic() - begin)
    return row


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--device", action="append", help="names of files in devices/")
    parser.add_argument("--card")
    parser.add_argument("--compiler", choices=("mikroc", "gcc"), action="append")
    parser.add_argument("--parallel", type=int, default=5)
    parser.add_argument("--jobs", type=int, default=4, help="processes of one build")
    parser.add_argument("--clean", action="store_true")
    parser.add_argument("--work", type=Path, default=Path.home() / ".cache" / "mikrosdk_hil")
    args = parser.parse_args()
    tools = find_tools()
    devices = [json.loads(p.read_text()) for p in sorted((HERE / "devices").glob("*.json"))]
    devices = [d for d in devices if (not args.device or d["mcu"] in args.device) and (not args.card or d.get("card") == args.card)]
    work = [(d, c) for d in devices for c in args.compiler or ("mikroc", "gcc") if c in d.get("compilers", ("mikroc", "gcc"))]
    rows = []
    args.work.mkdir(parents=True, exist_ok=True)
    with concurrent.futures.ThreadPoolExecutor(args.parallel) as pool:
        for future in concurrent.futures.as_completed(
                [pool.submit(one, d, c, tools, args.work, args.jobs, args.clean) for d, c in work]):
            row = future.result()
            rows.append(row)
            print(f"{len(rows):3}/{len(work)} {row['mcu']:20}{row['compiler']:8}{row['result']:8}{row['seconds']:4} s  {row.get('error', '')}", flush=True)
            (args.work / "build_all.json").write_text(json.dumps(sorted(rows, key=lambda r: (r["mcu"], r["compiler"])), indent=1))
    failed = [r for r in rows if r["result"] != "ok"]
    print(f"{len(rows) - len(failed)} built, {len(failed)} failed")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
