"""Test firmware of a device: builds it, or takes it from the cache when nothing has changed."""
import hashlib
import json
import shutil
import subprocess
from pathlib import Path

import coverage
import report
from builder import BuildError, GccBuild, MikroCBuild

HIL = Path(__file__).resolve().parent.parent
SDK = HIL.parent.parent
BUILDERS = {"mikroc": MikroCBuild, "gcc": GccBuild}
NEEDS = {"mikroc": ("core_mikroc", "mikroc", "mikroc_cmake", "mikroe_cmake", "preinit", "unit_test_lib", "cmake", "ninja"),
         "gcc": ("core_gcc", "gcc", "gcc_cmake", "preinit", "unit_test_lib", "cmake", "ninja")}


def state(folder, *paths):
    """Commit and local changes of a repository."""
    git = lambda *a: subprocess.run(["git", "-C", str(folder), *a], capture_output=True).stdout
    # New files are listed only, except here, where their content is included.
    new = git("ls-files", "-o", "--exclude-standard", "-z", "--", *paths).split(b"\0")
    data = git("rev-parse", "HEAD") + git("diff", "HEAD", "--", *paths)
    for name in new:
        if name:
            path = Path(folder) / name.decode()
            data += name + (path.read_bytes() if path.is_file() and path.stat().st_size < 1 << 20 else b"")
    return data


_sdk_state = {}


def fingerprint(device, compiler, tools):
    if compiler not in _sdk_state:
        core = Path(tools["core_" + compiler])
        firmware = b"".join(p.read_bytes() for p in sorted((HIL / "firmware").rglob("*.*")) + [HIL / "click_profile.json", HIL / "tools" / "builder.py",
                                                                                                HIL / "tools" / "coverage.py"])
        parts = state(SDK, ".", ":!tests"), state(core, "."), firmware
        _sdk_state[compiler] = [hashlib.sha256(p).hexdigest() for p in parts]
    sdk, core, firmware = _sdk_state[compiler]
    keep = {k: device[k] for k in ("mcu", "clock_mhz", "flash", "ram", "sdk_config")}
    target = hashlib.sha256(json.dumps(keep, sort_keys=True).encode()).hexdigest()
    return {"library": f"{sdk} {core} {target}", "firmware": f"{firmware} {json.dumps(coverage.limits(device))} {device.get('port')}"}


def folder(device, compiler, work):
    return Path(work) / f"{device['mcu']}_{compiler}"


def make(device, compiler, tools, work, jobs=0, clean=False, keep=True, say=print):
    """Returns [[groups, image, address of the report], ...]."""
    missing = [k for k in NEEDS[compiler] if not tools.get(k)]
    if missing:
        raise BuildError("not found, set the path in tools.json: " + ", ".join(missing))
    base = folder(device, compiler, work)
    marks = fingerprint(device, compiler, tools)
    record = base / "images.json"
    old = json.loads(record.read_text()) if record.exists() and not clean else {}
    if old.get("marks") == marks and all(Path(i[1]).exists() for i in old["images"]):
        return old["images"]
    record.unlink(missing_ok=True)
    library = base / "library.json"
    build = BUILDERS[compiler](device, tools, base, SDK)
    build.jobs = jobs
    build.prepare()
    if clean or not library.exists() or json.loads(library.read_text()) != marks["library"]:
        library.unlink(missing_ok=True)
        say("Building core and mikroSDK ...")
        build.build_core()
        build.build_sdk()
        library.write_text(json.dumps(marks["library"]))
    say("Building test firmware ...")
    profile = coverage.load_profile()
    single = coverage.limits(device)["single"]
    images = []
    for groups in [[g] for g in report.GROUPS] if single else [list(report.GROUPS)]:
        name = groups[0] if single else "all"
        coverage.write_header(profile, base / "profile" / name, device, sum(report.GROUPS[g] for g in groups))
        image, address = build.build_app(HIL / "firmware", f"app_{name}", [f"HIL_PROFILE_DIR={base / 'profile' / name}"])
        target = base / f"{name}.hex"
        shutil.copy(image, target)
        images.append([groups, str(target), address])
    record.write_text(json.dumps({"marks": marks, "images": images}, indent=1))
    if not keep:
        for name in ("core", "sdk", "sdk_bootstrap"):
            shutil.rmtree(base / name, ignore_errors=True)
    return images
