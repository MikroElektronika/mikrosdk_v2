#!/usr/bin/env python3
"""Compare the size of the test programs with today's prebuilt SDK.

For each selected device and program (programs.json), this links the program
three times, with the same compiler and flags (-Os):

  today    against the static libraries that today's CMake files build for the
           device, board and display (msdk/tests/targets/reference/);
  library  against one static library made of the objects of the
           header-configured build, as check_programs.py builds them;
  objects  against those objects directly.

A static library lets the linker leave out the objects nothing calls, as
today's libraries do. Loose objects are all loaded, and their calls into the
compiler's own library (libgcc) are kept even when --gc-sections drops the
calling function: an unused UART driver can bring in double-precision division.
The 2 % check uses the library link, and ignores a growth of up to SLACK bytes
(alignment padding); the objects link is reported beside it.

Every link uses MikroC.Core's headers but not its library, and no startup
code; the core's own functions (CORE_SYMBOLS in check_programs.py) are defined
at address 0, and any other undefined function fails the comparison. The program's own objects
are the same in every link: only the SDK part differs. It reports text, data
and bss, and the functions and variables that are in one link only or differ
in size. The plan's target is a difference of at most 2 %.

TRANSITIONAL: remove it together with the CMake build.

Example:
  python msdk/tests/programs/compare_size.py --cc arm-none-eabi-gcc --core <core_packages> -k MCU_CARD_FOR_STM32_STM32F407ZG -p uart
"""

import argparse
import concurrent.futures
import json
import os
import pathlib
import re
import shutil
import subprocess
import sys
import tempfile

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import check_programs as cp  # noqa: E402

ct = cp.ct
SDK_ROOT = cp.SDK_ROOT
LIMIT = 0.02
# Bytes a section may grow without counting against LIMIT: the default linker scripts align
# .data to 16 bytes, so a few bytes more or less code move it by up to 12 bytes of padding.
SLACK = 16
# Flags today's build needs with GCC 14 for ARM, which the reference toolchain file has only for clang.
GCC14 = ['-Wno-int-conversion', '-Wno-incompatible-pointer-types']


def tool(cc, name):
    """A binutils program next to the compiler: arm-none-eabi-gcc -> arm-none-eabi-size."""
    path = pathlib.Path(cc)
    for old in ('gcc', 'cc'):
        if old in path.name:
            found = path.with_name(path.name.replace(old, name, 1))
            if found.exists() or shutil.which(str(found)):
                return str(found)
    return name


def sizes(args, elf):
    """(text, data, bss) of an ELF file."""
    size = tool(args.cc, 'size')
    if size != 'size':
        out = subprocess.run([size, str(elf)], capture_output=True, text=True).stdout.splitlines()
        return tuple(int(x) for x in out[1].split()[:3])
    # XC16 has no size program: add up the sections that are loaded or reserved.
    out = subprocess.run([tool(args.cc, 'readelf'), '-S', '-W', str(elf)], capture_output=True, text=True).stdout
    found = [0, 0, 0]
    for kind, length, flags in re.findall(r'\]\s+\S+\s+(\w+)\s+[0-9a-f]+\s+[0-9a-f]+\s+([0-9a-f]+)\s+\S+\s+([A-Za-z]*)\s', out):
        if 'A' in flags:
            found[2 if kind == 'NOBITS' else 0 if 'X' in flags or 'W' not in flags else 1] += int(length, 16)
    return tuple(found)


def symbols(args, elf):
    """{name: sorted sizes} of the defined functions and variables. Static ones of
    different files can share a name."""
    out = subprocess.run([tool(args.cc, 'nm'), '-S', str(elf)], capture_output=True, text=True).stdout
    found = {}
    for line in out.splitlines():
        parts = line.split()
        if len(parts) == 4 and parts[2].lower() in 'tdbrv':
            found.setdefault(parts[3], []).append(int(parts[1], 16))
    return {k: sorted(v) for k, v in found.items()}


def growth(old, new, slack=0):
    """The larger relative growth of flash (text + data) and RAM (data + bss); a
    growth of at most <slack> bytes counts as none."""
    found = 0.0
    for before, after in ((old[0] + old[1], new[0] + new[1]), (old[1] + old[2], new[1] + new[2])):
        if after - before > slack:
            found = max(found, (after - before) / max(before, 1))
    return found


def core_package(folder, real, manifest):
    """A MikroC.Core package for today's build: the real headers, stub headers for the rest."""
    include = folder / 'include'
    cp.write_stubs(include, manifest, real)
    config = folder / 'lib' / 'cmake' / 'MikroC.Core'
    config.mkdir(parents=True, exist_ok=True)
    dirs = ';'.join(pathlib.Path(d).as_posix() for d in [*real, include])
    (config / 'MikroC.CoreConfig.cmake').write_text(
        'if(NOT TARGET MikroC.Core)\n    add_library(MikroC.Core INTERFACE IMPORTED)\n'
        f'    set_target_properties(MikroC.Core PROPERTIES\n        INTERFACE_INCLUDE_DIRECTORIES "{dirs}"\n'
        f'        INTERFACE_COMPILE_DEFINITIONS "{";".join(cp.CORE_DEFINES)}")\nendif()\n', encoding='utf-8')


def build_today(args, dev, core, setup, package, build):
    """Today's SDK as static libraries for the device and setup: [library] or an error text."""
    cmake_cfg = dict(dev['sdk_config'])
    cmake_cfg.update(setup[0]['sdk_config'])
    if setup[1]:
        tft_board = setup[1]['sdk_config']['_MSDK_TFT_BOARD_']
        cmake_cfg.update(setup[1]['sdk_config'])
        if tft_board.startswith('IPS'):
            cmake_cfg[cp.displays.click_variable(tft_board)] = f'MIKROBUS_{setup[2]}'
    cmd = ct.reference_command(args, dev, core, cmake_cfg, package, build)
    if cmd is None:
        return f'no device pack has {dev["uid"]}'
    flags = ['-Os'] + (GCC14 if args.manifest.startswith('arm_') and 'clang' not in pathlib.Path(args.cc).name else [])
    r = subprocess.run(cmd + [f'-DCMAKE_C_FLAGS={" ".join(flags)}'], capture_output=True, text=True)
    if r.returncode:
        return 'configure: ' + cp.errors(r.stdout + r.stderr)
    # A library that does not build (for example one with no module for this display) is left
    # out; a program that needs it reports the missing functions.
    subprocess.run([args.ninja, '-C', str(build), '-k', '0', f'-j{args.j}'], capture_output=True, text=True)
    return sorted(str(p) for p in build.rglob('*.a'))


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument('--cc', required=True, help='GCC for ARM or RISC-V, xc32-gcc, xc16-gcc (not clang or XC8: they do not link here)')
    parser.add_argument('--core', required=True, help='checkout of the core packages')
    parser.add_argument('-k', dest='device', action='append', required=True, help='device uid; may be repeated')
    parser.add_argument('-p', dest='program', help='only programs whose name contains this text')
    parser.add_argument('--cmake', default='cmake')
    parser.add_argument('--ninja', default='ninja')
    parser.add_argument('--dfp', help='folder with unpacked Microchip device packs')
    parser.add_argument('-j', type=int, default=os.cpu_count() or 4)
    parser.add_argument('--keep', help='keep the build folders here')
    args = parser.parse_args()
    args.cc = shutil.which(args.cc) or args.cc
    args.cmake = shutil.which(args.cmake) or args.cmake
    args.ninja = shutil.which(args.ninja) or args.ninja
    args.link, args.log, args.sysroot, args.define = True, 'uart', None, []

    index = json.loads((ct.MSDK / 'profiles' / 'index.json').read_text(encoding='utf-8'))['profiles']
    profiles = {(p['uid'], p['package'], p.get('core')): p for p in index}
    devices = json.loads((ct.MSDK / 'tools' / 'profile_gen' / 'devices.json').read_text(encoding='utf-8'))['devices']
    args.board_headers = {b['uid']: b['header'] for b in
                          json.loads((ct.MSDK / 'boards' / 'index.json').read_text(encoding='utf-8'))['boards']}
    setups = cp.displays.Setups()
    rows, over, failed = [], 0, 0
    with tempfile.TemporaryDirectory(prefix='msdk_size_') as tmp, concurrent.futures.ThreadPoolExecutor(args.j) as pool:
        root = pathlib.Path(args.keep or tmp).resolve()
        for uid in args.device:
            dev = next((d for d in devices if d['uid'] == uid and (d['uid'], d['package'], d.get('core')) in profiles), None)
            if not dev:
                raise SystemExit(f'no device {uid}')
            prof = profiles[(dev['uid'], dev['package'], dev.get('core'))]
            args.manifest = prof['manifest']
            manifest = ct.load_manifest(args.manifest)
            guards = ct.source_guards(manifest)
            has, core, arch, flags = ct.profile_values(SDK_ROOT / prof['profile'])
            mcu = dev['sdk_config']['MCU_NAME']
            compiler = cp.cpu_flags(args.manifest, core, mcu, args.cc, None, args.dfp)
            real = cp.core_includes(args.core, args.manifest, mcu)
            stub = root / uid / 'stub_core'
            cp.write_stubs(stub, args.manifest, real)
            package = root / uid / 'core_package'
            core_package(package, real, args.manifest)
            pins, today = {}, {}
            for program in cp.PROGRAMS:
                if args.program and args.program not in program['name']:
                    continue
                if cp.why_not(program, dev, has, arch, flags, args):
                    continue
                setup, reason = cp.pick_setup(program, dev, setups, lambda s: cp.has_pins(
                    s, program, prof, args, compiler, [*real, stub], pins))
                if reason:
                    continue
                key = (setup[0]['uid'], setup[1]['uid'] if setup[1] else '')
                if key not in today:
                    # A short folder: XC16 cannot open paths longer than 260 characters.
                    folder = root / 'today' / str(len(list((root / 'today').glob('*'))) if (root / 'today').exists() else 0)
                    print(f'{uid}: building today\'s SDK for {" with ".join(k for k in key if k)} in {folder}', flush=True)
                    today[key] = build_today(args, dev, core, setup, package, folder)
                libs = today[key]
                name = f'{uid}  {program["name"]}'
                if isinstance(libs, str):
                    print(f'FAIL  {name}: {libs}')
                    failed += 1
                    continue
                work = root / uid / program['name']
                shutil.rmtree(work, ignore_errors=True)
                build = cp.Build(program, dev, prof, setup, manifest, guards, compiler, [*real, stub], work, args)
                problems, _ = build.check(pool)
                if not build.objects:
                    print(f'FAIL  {name}: build: {"; ".join(problems[:3])}')
                    failed += 1
                    continue
                sdk = [o for o in build.objects if o not in build.program_objects]
                library = work / 'msdk.a'
                library.unlink(missing_ok=True)
                # Relative names in batches: XC16's ar takes no response file and no drive letters.
                for i in range(0, len(sdk), 200):
                    subprocess.run([tool(args.cc, 'ar'), 'qc', library.name,
                                    *(os.path.relpath(o, work) for o in sdk[i:i + 200])], cwd=work, capture_output=True)
                subprocess.run([tool(args.cc, 'ar'), 's', library.name], cwd=work, capture_output=True)
                inputs = {
                    'objects': build.objects,
                    'library': [*build.program_objects, str(library)],
                    'today': [*build.program_objects, '-Wl,--start-group', *libs, '-Wl,--end-group'],
                }
                outputs, missing = {}, {}
                for label, files in inputs.items():
                    unknown, twice, _, outputs[label] = build.link_complete(files, label)
                    missing[label] = unknown + [f'{t} (twice)' for t in twice]
                if any(missing.values()) or not all((work / f'{k}.elf').exists() for k in outputs):
                    why = '; '.join(f'{k} misses {", ".join(v[:6])}' for k, v in missing.items() if v)
                    print(f'FAIL  {name}: {why or "link: " + cp.errors("".join(outputs.values()))}')
                    failed += 1
                    continue
                old, new, loose = (sizes(args, work / f'{k}.elf') for k in ('today', 'library', 'objects'))
                a, b = symbols(args, work / 'today.elf'), symbols(args, work / 'library.elf')
                only_old = sorted(set(a) - set(b))
                only_new = sorted(set(b) - set(a))
                changed = sorted(s for s in set(a) & set(b) if a[s] != b[s])
                grow, grow_loose = growth(old, new), growth(old, loose)
                over += growth(old, new, SLACK) > LIMIT
                rows.append((uid, program['name'], old, new, growth(old, new, SLACK), growth(old, loose, SLACK)))
                mark = 'OVER' if rows[-1][4] > LIMIT else ('same' if old == new else 'ok  ')
                print(f'{mark}  {name}: text/data/bss today {"/".join(map(str, old))}, library {"/".join(map(str, new))}'
                      f' ({100 * grow:+.1f} %), objects {"/".join(map(str, loose))} ({100 * grow_loose:+.1f} %)', flush=True)
                for label, items in (('only today', only_old), ('only library', only_new),
                                     ('other size', [f'{s} {"/".join(map(str, a[s]))}->{"/".join(map(str, b[s]))}' for s in changed])):
                    if items:
                        print(f'      {label}: {", ".join(items[:8])}{" ..." if len(items) > 8 else ""}')
                if not args.keep:
                    shutil.rmtree(work, ignore_errors=True)
    print(f'{len(rows)} programs compared, {sum(1 for r in rows if r[2] == r[3])} the same size, '
          f'{over} more than {100 * LIMIT:.0f} % larger, {failed} failed; linked as loose objects, '
          f'{sum(1 for r in rows if r[5] > LIMIT)} more than {100 * LIMIT:.0f} % larger')
    return 1 if over or failed else 0


if __name__ == '__main__':
    sys.exit(main())
