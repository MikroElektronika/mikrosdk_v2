#!/usr/bin/env python3
"""Build the test programs of tests/ the way a project builds the SDK.

For every selected device and every program of programs.json the device can run,
this writes a config/ folder as NECTO does (MCU profile, board, display and the
program's modules, nothing else), then compiles the program and the SDK sources
whose guard is on, and links them. That proves, per program:
  - its sources and the SDK headers it includes compile with only its modules on;
  - the sources of those modules compile;
  - nothing is missing: every SDK function the program reaches is linked.

MikroC.Core is not part of this repository. Without --core, stub headers stand
in for it (mcu.h has no registers, so the USB programs are left out). With --core, a checkout of the
core packages (https://github.com/MikroElektronika/core_packages) gives the real
headers. The programs are linked without startup code: what MikroC.Core would
define (CORE_SYMBOLS below) may stay undefined, anything else is an error.
Nothing is run on hardware.

--catalogue compares programs.json with the CMake files of tests/ (no compiler
needed). TRANSITIONAL: remove it together with the CMake build.

Examples:
  python msdk/tests/programs/check_programs.py --catalogue
  python msdk/tests/programs/check_programs.py --cc arm-none-eabi-gcc -k STM32F407ZG
  python msdk/tests/programs/check_programs.py --cc xc32-gcc -k PIC32MX795F512L -p dma
"""

import argparse
import concurrent.futures
import hashlib
import json
import os
import pathlib
import re
import shutil
import subprocess
import sys
import tempfile

HERE = pathlib.Path(__file__).resolve().parent
SDK_ROOT = HERE.parents[2]
sys.path.insert(0, str(HERE.parent / 'targets'))
import check_targets as ct  # noqa: E402
import displays  # noqa: E402  (tools/profile_gen, on the path through check_targets)

CONTRACT = ct.CONTRACT
MODULES = {m['id']: m for m in CONTRACT['modules']}
PROGRAMS = json.loads((HERE / 'programs.json').read_text(encoding='utf-8'))['programs']
# Modules that need the registers in MikroC.Core's mcu.h.
NEEDS_CORE = ('USB',)
# CycloneTCP only compiles after the release step that renames its `code` fields (branch_notes/PHASE5_RESULTS.md, finding 31).
CYCLONE_RENAMED = not re.search(r'^\s*uint8_t\s+code\s*;', (SDK_ROOT / 'thirdparty/ethernet/cyclonetcp/lib/cyclone_tcp/ipv4/icmp.h')
                                .read_text(encoding='utf-8', errors='replace'), re.M)

# What the MikroC.Core package defines for a project.
CORE_DEFINES = [*ct.STUB_DEFINES, 'PREINIT_SUPPORTED', 'MikroCCoreVersion=1']
# Defined by MikroC.Core: delays, clock and interrupt functions, the output of the debugger, some string functions,
# and the RX vector table of its startup code.
CORE_SYMBOLS = re.compile(r'Delay_\w+|SystemCoreClock|systemCoreClock|system_rcu_get_clocks|debugStdOut|printf_me|vfprintf_me|'
                          r'\w+_GetClocksFrequency|strn?casecmp|'
                          r'interrupts_enable|interrupts_disable|interrupt_enable|interrupt_disable|preinit|str_cut_chr|'
                          r'rvectors_start')

DELAYS = ('1us', '5us', '6us', '9us', '10us', '22us', '50us', '55us', '60us', '64us', '70us', '80us', '410us', '480us',
          '500us', '5500us', '1ms', '5ms', '8ms', '10ms', '100ms', '1sec')
STUB_DELAYS = ('#ifndef STUB_DELAYS_H\n#define STUB_DELAYS_H\nvoid Delay_us( unsigned long us );\nvoid Delay_ms( unsigned long ms );\n'
               + ''.join(f'void Delay_{d}( void );\n' for d in DELAYS) + '#endif\n')
STUB_BUILT_IN = '''#ifndef STUB_BUILT_IN_H
#define STUB_BUILT_IN_H
#define Lo( x ) ( ( unsigned char )( x ) )
#define Hi( x ) ( ( unsigned char )( ( unsigned long )( x ) >> 8 ) )
#define Higher( x ) ( ( unsigned char )( ( unsigned long )( x ) >> 16 ) )
#define Highest( x ) ( ( unsigned char )( ( unsigned long )( x ) >> 24 ) )
#define LoWord( x ) ( ( unsigned short )( x ) )
#define HiWord( x ) ( ( unsigned short )( ( unsigned long )( x ) >> 16 ) )
#endif
'''

GNU = ['-std=gnu99', '-Os', '-ffunction-sections', '-fdata-sections', '-fno-common', '-w']
CPU_FLAGS = {
    'arm_': lambda cpu: [f'-mcpu={cpu}', '-mthumb', '-mfloat-abi=soft'],
    'riscv_': lambda cpu: [f'-march={cpu}', '-mabi=ilp32'],
    'rx_': lambda cpu: [f'-misa={cpu}'],
    'pic_32bit_': lambda cpu: [f'-mprocessor={cpu}', '-mlong-calls'],
    'pic_16bit_': lambda cpu: [f'-mcpu={cpu}', '-mconst-in-data'],
    'pic_8bit_': lambda cpu: [f'-mcpu={cpu}'],
}
# Folder of a core packages checkout, per manifest name prefix.
CORE_DIRS = {'arm_': 'ARM/gcc_clang', 'riscv_': 'RISCV/gcc_clang', 'pic_32bit_': 'PIC32/XC32', 'pic_16bit_': 'dsPIC/XC16',
             'pic_8bit_': 'PIC/XC8'}


def by_prefix(table, manifest):
    return next((v for k, v in table.items() if manifest.startswith(k)), None)


def cpu_flags(manifest, core, mcu, cc, sysroot, dfp):
    """Compiler flags for the device: the target, then the ones every source gets."""
    cpu = ct.toolchain_for(manifest)[1](core, mcu)
    flags = by_prefix(CPU_FLAGS, manifest)
    if not flags:
        raise SystemExit(f'{manifest}: no compiler flags (AVR is built with mikroC only)')
    extra = []
    if dfp:
        found = ct.device_pack(dfp, cpu)
        if not found:
            return None
        cpu, extra = found[0], [f'-mdfp={found[1].as_posix()}']
    out = flags(cpu) + extra
    name = pathlib.PurePath(cc).name
    if 'clang' in name:
        out += ['--target=' + {'arm_': 'arm-none-eabi', 'riscv_': 'riscv32-unknown-elf'}[
            next(p for p in ('arm_', 'riscv_') if manifest.startswith(p))],
                '-Wno-int-conversion', '-Wno-incompatible-function-pointer-types']
        if sysroot:
            out.append(f'--sysroot={sysroot}')
    elif not manifest.startswith('pic_'):
        # GCC 14 turned these into errors; NECTO passes the same flags.
        out += ['-Wno-int-conversion', '-Wno-incompatible-pointer-types', '-fms-extensions']
    return out + ([] if manifest.startswith('pic_8bit_') else GNU)


def core_includes(root, manifest, mcu):
    """Include folders of the real MikroC.Core for this MCU."""
    base = pathlib.Path(root) / (by_prefix(CORE_DIRS, manifest) or '')
    found = [*sorted((base / 'def').glob(f'*/{mcu}')), base / 'def' / mcu, base / 'common', base / 'common' / 'cmsis',
             base / 'interrupts' / 'include', base / 'interrupts' / 'include' / 'interrupts_mcu' / mcu.lower(), base / 'include',
             base / 'cstdio' / 'include']
    return [d for d in found if d.is_dir()]


def write_stubs(folder, manifest, real):
    """Stub headers for what the real core folders do not have."""
    folder.mkdir(parents=True, exist_ok=True)
    headers = dict(ct.STUB_HEADERS)
    headers['delays.h'] = STUB_DELAYS
    headers['delay_parameters.h'] = ''
    headers['preinit.h'] = 'void preinit( void );\n'
    headers['me_built_in.h'] = STUB_BUILT_IN
    if manifest.startswith('pic_32bit_'):
        headers['mcu.h'] = '#include <xc.h>\n'
    for h, body in headers.items():
        if not any((d / h).is_file() for d in real):
            (folder / h).write_text(body, encoding='utf-8')


def with_required(modules, options):
    """The modules with everything they need (contract.json), as a project must enable them."""
    on, todo = set(), list(modules)
    while todo:
        m = todo.pop()
        if m in on:
            continue
        on.add(m)
        spec = MODULES[m]
        todo += spec.get('requires', [])
        todo += [r['module'] for r in spec.get('requires_if', []) if options.get(r['option'], 0) == r['value']]
    return [m for m in MODULES if m in on]


def display_options(setup):
    """MSDK_CFG_* values of the display, and the ones modules depend on (requires_if)."""
    if not setup or not setup[1]:
        return {}, {}, None
    sdk_config = setup[1]['sdk_config']
    cfg = displays.necto_config(CONTRACT, sdk_config, setup[2])
    kind = next(b['kind'] for b in CONTRACT['display_boards'] if b['id'] == sdk_config['_MSDK_TFT_BOARD_'])
    return cfg, {**cfg, f'MSDK_DISPLAY_{kind}': 1}, kind


def has_pins(setup, program, prof, args, compiler, core, cache):
    """The board (with the MCU card) defines every pin the program names."""
    board = setup[0]['uid']
    if board not in cache:
        pins = sorted({p for q in PROGRAMS for p in q.get('pins', [])})
        with tempfile.TemporaryDirectory(prefix='msdk_pins_') as tmp:
            probe = pathlib.Path(tmp) / 'pins.c'
            probe.write_text('#include "board.h"\n' + ''.join(
                f'#ifdef {p}\nMSDK_PIN_{i}\n#endif\n' for i, p in enumerate(pins)), encoding='utf-8')
            (pathlib.Path(tmp) / 'msdk_user_config.h').write_text('', encoding='utf-8')
            (pathlib.Path(tmp) / 'msdk_necto_config.h').write_text(
                f'#define MSDK_CFG_MCU_PROFILE "{prof["profile"]}"\n#define MSDK_CFG_BOARD_HEADER "{args.board_headers[board]}"\n'
                '#define MSDK_CFG_USE_GPIO 1\n', encoding='utf-8')
            manifest = ct.load_manifest(args.manifest)
            cmd = [args.cc, *compiler, '-I', tmp, *(x for d in manifest['include_dirs'] for x in ('-I', d)), *(x for d in core for x in ('-I', str(d)))]
            lines, _ = ct.preprocess(cmd, str(probe), SDK_ROOT)
        cache[board] = {pins[int(m.group(1))] for ln in lines or [] for m in [re.fullmatch(r'MSDK_PIN_(\d+)', ln.strip())] if m}
    return set(program['pins']) <= cache[board]


def pick_setup(program, dev, setups, has):
    """(board, display or None, mikroBUS socket) to build the program with, or why there is none."""
    if program.get('displays'):
        kinds = {b['id']: b['kind'] for b in CONTRACT['display_boards']}
        real = [s for s in setups.real(dev) if kinds[s[1]['sdk_config']['_MSDK_TFT_BOARD_']] in program['displays']]
        for s in real:
            values = display_options(s)[0]
            if 'TOUCH_CONTROLLER' not in program['modules'] or values.get('MSDK_CFG_TP_TYPE'):
                return s, None
        return None, 'no display'
    usable = [b for b in setups.boards.get(dev['uid'], []) if displays.usable(b, dev)]
    want = program.get('board')
    info = setups.board_info
    if want == 'clicker':
        # UNI_CLICKER's board.h names GPIO_PG4 for a button whatever the MCU card: not every MCU has that pin.
        usable = [b for b in usable if 'CLICKER' in b['uid'] and (b['uid'] != 'UNI_CLICKER' or 'STM32' in dev['uid'])]
    # A board with mikroBUS names the pins the programs use. With a DIP socket the board has no fixed pins.
    sockets = [b for b in usable if info.get(b['uid'], {}).get('mikrobus')]
    if want == 'mikrobus' and dev['sdk_config'].get('_MSDK_DIP_SOCKET_TYPE_'):
        sockets = []
    if want == 'mikrobus':
        usable = sockets
    found = [(b, None, 1) for b in sockets + [b for b in usable if b not in sockets]]
    if 'pins' in program:
        found = [s for s in found if has(s)][:1]
        want = 'matching'
    return (found[0], None) if found else (None, f'no {want or "usable"} board')


def why_not(program, dev, has, arch, flags, args):
    """Why this device cannot run the program, or None."""
    if program.get('disabled'):
        return 'disabled'
    if arch not in program.get('archs', [arch]):
        return f'not for {arch}'
    if 'not_mcu' in program and re.search(program['not_mcu'], dev['sdk_config']['MCU_NAME']):
        return 'not for this MCU family'
    if dev['flash'] < program.get('min_flash', 0) or dev['ram'] < program.get('min_ram', 0):
        return 'memory'
    if 'ETH' in program['modules'] and not CYCLONE_RENAMED:
        return 'Ethernet: CycloneTCP before its release step'
    if set(program['modules']) & set(NEEDS_CORE) and not args.core:
        return 'USB without --core'
    for m in with_required(program['modules'], {}):
        spec = MODULES[m]
        memory = spec.get('min_memory_by_arch', {}).get(arch, spec)
        if not spec.get('platform') and m not in has:
            return f'no {m}'
        if spec.get('needs_profile') not in (None, *flags) or arch not in spec.get('archs', [arch]):
            return f'no {m}'
        if dev['flash'] < memory.get('min_flash', 0) or dev['ram'] < memory.get('min_ram', 0):
            return 'memory'
    return None


def run(cmd):
    r = subprocess.run(cmd, capture_output=True, cwd=SDK_ROOT)
    return r.returncode, (r.stdout + r.stderr).decode('utf-8', 'replace')


def errors(text, n=4):
    lines = [ln.strip() for ln in text.splitlines() if re.search(r'error|undefined|multiple', ln)]
    return ' | '.join(ln[:240] for ln in (lines or text.splitlines())[:n])


class Build:
    """One program for one device."""

    def __init__(self, program, dev, prof, setup, manifest, guards, flags, core, work, args):
        self.program, self.args, self.work, self.manifest, self.guards = program, args, work, manifest, guards
        cfg, options, _ = display_options(setup)
        self.modules = with_required(program['modules'], options)
        groups = [g for g in manifest['groups'] if g['module'] in self.modules]
        folders = list(dict.fromkeys(os.path.dirname(s) for s in program['sources'])) + program.get('include_dirs', [])
        folders += manifest['include_dirs'] + [d for g in groups for d in g['include_dirs']]
        self.sources = manifest['sources'] + [s for g in groups for s in g['sources']]
        config = work / 'config'
        config.mkdir(parents=True)
        (config / 'msdk_user_config.h').write_text('/* The project sets nothing itself. */\n', encoding='utf-8')
        values = {'MSDK_CFG_MCU_PROFILE': f'"{prof["profile"]}"',
                  'MSDK_CFG_BOARD_HEADER': f'"{args.board_headers[setup[0]["uid"]]}"',
                  'MSDK_CFG_MCU_CLOCK_MHZ': 48, **{f'MSDK_CFG_USE_{m}': 1 for m in self.modules}, **cfg}
        (config / 'msdk_necto_config.h').write_text(
            ''.join(f'#ifndef {k}\n#define {k} {v}\n#endif\n' for k, v in values.items()), encoding='utf-8')
        xc8 = args.manifest.startswith('pic_8bit_')
        system = '-I' if xc8 else '-isystem'
        self.cmd = [args.cc, *flags, *(f'-D{d}' for d in CORE_DEFINES), '-I', str(config)]
        self.cmd += [x for d in folders for x in ('-I', d)] + [x for d in core for x in (system, str(d))]

    def active(self):
        """The SDK sources whose guard is on."""
        probe = self.work / 'probe.c'
        probe.write_text('#include "msdk_config.h"\n' + ''.join(
            f'#if {self.guards[s]}\nMSDK_ACTIVE_SOURCE_{i}\n#endif\n' for i, s in enumerate(self.sources)), encoding='utf-8')
        lines, err = ct.preprocess(self.cmd, str(probe), SDK_ROOT)
        if lines is None:
            raise RuntimeError('configuration: ' + errors(err))
        on = {int(m.group(1)) for ln in lines for m in [re.fullmatch(r'MSDK_ACTIVE_SOURCE_(\d+)', ln.strip())] if m}
        return [s for i, s in enumerate(self.sources) if i in on]

    def check(self, pool):
        """Compile with pool, then link: (problems, linked)."""
        strict = [] if self.args.manifest.startswith('pic_8bit_') else ['-Werror=implicit-function-declaration']
        jobs = [(s, strict) for s in self.program['sources']] + [(s, []) for s in self.active()]

        def compile_one(n, source, extra):
            obj = self.work / f'{n}.o'
            code, out = run(self.cmd + extra + ['-c', source, '-o', str(obj)])
            return obj, None if code == 0 else f'{source}: {errors(out)}'

        results = [f.result() for f in [pool.submit(compile_one, n, *j) for n, j in enumerate(jobs)]]
        problems = [p for _, p in results if p]
        self.objects = [o for o, _ in results]
        self.program_objects = self.objects[:len(self.program['sources'])]
        if problems or not self.args.link:
            return problems, False
        unknown, twice, code, out = self.link_complete(self.objects, 'program')
        if unknown:
            problems.append(f'not linked: {", ".join(unknown[:8])}')
        if twice:
            problems.append(f'defined twice: {", ".join(twice[:8])}')
        if code and not unknown and not twice:
            problems.append(f'link: {errors(out)}')
        return problems, not problems

    def link_complete(self, inputs, name):
        """Link <name>.elf: (undefined functions that are not MikroC.Core's, functions
        defined twice, exit code, output). MikroC.Core's library is not linked, so a
        second link defines its functions at address 0: other errors, such as a full
        data memory, show only then."""
        code, out = self.link(inputs, name)
        found = set(re.findall(r"undefined reference to [`'\u2018]([^'\u2019]+)['\u2019]", out))
        plain = {s: s.lstrip('_') if self.args.manifest.startswith(('rx_', 'pic_16bit_')) else s for s in found}
        unknown = sorted(v for v in plain.values() if not CORE_SYMBOLS.fullmatch(v))
        twice = sorted(set(re.findall(r"multiple definition of [`'\u2018]([^'\u2019]+)['\u2019]", out)))
        if found and not unknown and not twice:
            # The RX linker prints names without the underscore the objects have.
            if self.args.manifest.startswith(('rx_', 'pic_16bit_')):
                found = {'_' + v for v in plain.values()}
            code, out = self.link(inputs, name, [f'-Wl,--defsym={s}=0' for s in sorted(found)])
        return unknown, twice, code, out

    def link(self, inputs, name, extra=()):
        """Link object files and libraries without startup code into <name>.elf: (exit code, output)."""
        listing = self.work / f'{name}.rsp'
        listing.write_text('\n'.join(pathlib.Path(o).as_posix() for o in inputs), encoding='utf-8')
        target = [f for f in self.cmd[1:] if f.startswith('-m')]
        specs = ['--specs=nosys.specs'] if self.args.manifest.startswith('arm_') else []
        if self.args.manifest.startswith('pic_16bit_'):
            # The device's linker script has the register addresses. It also names the startup code.
            cpu = next(f for f in target if f.startswith('-mcpu=')).removeprefix('-mcpu=')
            specs += [f'-Wl,--script=p{cpu}.gld', '-Wl,--defsym=__reset=0', '-Wl,--defsym=___reset=0']
        if self.args.manifest.startswith('pic_32bit_') and self.program.get('heap'):
            specs.append(f'-Wl,--defsym=_min_heap_size={self.program["heap"]}')
        # XC16 and RX put an underscore in front of C names.
        entry = '_main' if self.args.manifest.startswith(('pic_16bit_', 'rx_')) else 'main'
        return run([self.args.cc, *target, '-nostartfiles', *specs, '-Wl,--gc-sections', f'-Wl,-e,{entry}', f'-Wl,-u,{entry}',
                    *extra, f'@{listing.as_posix()}', '-lm', '-o', (self.work / f'{name}.elf').as_posix()])


def check_catalogue():
    """programs.json has the programs of the CMake files in tests/, with the same sources."""
    problems = []
    cmake = {}
    for f in sorted((SDK_ROOT / 'tests').rglob('CMakeLists.txt')):
        text = re.sub(r'#.*', '', f.read_text(encoding='utf-8', errors='replace'))
        for name, body in re.findall(r'add_executable\s*\(\s*(\S+)([^)]*)\)', text):
            for var, value in re.findall(r'list\s*\(\s*APPEND\s+(\w+)\s+"([^"]+)"\s*\)', text):
                body = body.replace(f'${{{var}}}', f'{value} ${{{var}}}')
            folder = f.parent.relative_to(SDK_ROOT).as_posix()
            cmake[name] = {os.path.normpath(f'{folder}/{s}').replace('\\', '/') for s in re.findall(r'[\w./-]+\.c\b', body)}
    known = {p['name']: p for p in PROGRAMS}
    problems += [f'{n}: in tests/ but not in programs.json' for n in sorted(set(cmake) - set(known))]
    problems += [f'{n}: in programs.json but not in tests/' for n in sorted(set(known) - set(cmake))]
    for n in sorted(set(known) & set(cmake)):
        if set(known[n]['sources']) != cmake[n]:
            problems.append(f'{n}: sources differ: {sorted(set(known[n]["sources"]) ^ cmake[n])}')
    for p in PROGRAMS:
        problems += [f'{p["name"]}: no module {m}' for m in p['modules'] if m not in MODULES]
        problems += [f'{p["name"]}: {f} does not exist' for f in p['sources'] + p.get('include_dirs', [])
                     if not (SDK_ROOT / f).exists()]
    for p in problems:
        print(f'FAIL  {p}')
    print(f'{len(PROGRAMS)} programs, {len(problems)} problems')
    return 1 if problems else 0


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument('--catalogue', action='store_true', help='only compare programs.json with tests/**/CMakeLists.txt')
    parser.add_argument('--cc', help='compiler: GCC or clang for ARM and RISC-V, xc32-gcc, xc16-gcc, xc8-cc, rx-elf-gcc')
    parser.add_argument('-k', dest='device', action='append', default=[],
                        help='device uid (exact, or with a * at the end); may be repeated')
    parser.add_argument('-p', dest='program', help='only programs whose name contains this text')
    parser.add_argument('--core', help='checkout of the core packages: compile with the real MikroC.Core headers')
    parser.add_argument('--sysroot', help='C library headers for the target, if clang does not find them')
    parser.add_argument('--dfp', help='folder with unpacked Microchip device packs (XC32 v5, XC8 v4 and newer)')
    parser.add_argument('-j', type=int, default=os.cpu_count() or 4)
    parser.add_argument('-v', dest='verbose', action='store_true', help='also print programs that pass or do not fit')
    parser.add_argument('--keep', help='keep the build folders here')
    args = parser.parse_args()
    if args.catalogue:
        return check_catalogue()
    if not args.cc or not args.device:
        parser.error('--cc and -k are needed')
    args.cc = shutil.which(args.cc) or args.cc
    # clang would need lld and a library for the target, XC8 the whole program at once: compile only.
    args.link = not any(x in pathlib.PurePath(args.cc).name for x in ('clang', 'xc8'))

    index = json.loads((ct.MSDK / 'profiles' / 'index.json').read_text(encoding='utf-8'))['profiles']
    profiles = {(p['uid'], p['package'], p.get('core')): p for p in index}
    devices = json.loads((ct.MSDK / 'tools' / 'profile_gen' / 'devices.json').read_text(encoding='utf-8'))['devices']
    args.board_headers = {b['uid']: b['header'] for b in
                          json.loads((ct.MSDK / 'boards' / 'index.json').read_text(encoding='utf-8'))['boards']}
    setups = displays.Setups()
    jobs = []
    for text in args.device:
        found = [d for d in devices if (d['uid'].startswith(text[:-1]) if text.endswith('*') else d['uid'] == text)
                 and (d['uid'], d['package'], d.get('core')) in profiles]
        if not found:
            raise SystemExit(f'no device {text}')
        jobs += found if text.endswith('*') else found[:1]

    failed = passed = 0
    built = set()
    with tempfile.TemporaryDirectory(prefix='msdk_programs_') as tmp, concurrent.futures.ThreadPoolExecutor(args.j) as pool:
        root = pathlib.Path(args.keep or tmp).resolve()
        for dev in jobs:
            prof = profiles[(dev['uid'], dev['package'], dev.get('core'))]
            args.manifest = prof['manifest']
            manifest = ct.load_manifest(args.manifest)
            guards = ct.source_guards(manifest)
            has, core, arch, flags = ct.profile_values(SDK_ROOT / prof['profile'])
            mcu = dev['sdk_config']['MCU_NAME']
            compiler = cpu_flags(args.manifest, core, mcu, args.cc, args.sysroot, args.dfp)
            if compiler is None:
                print(f'FAIL  {dev["uid"]}: no device pack under {args.dfp}')
                failed += 1
                continue
            real = core_includes(args.core, args.manifest, mcu) if args.core else []
            stub = root / dev['uid'] / 'stub_core'
            write_stubs(stub, args.manifest, real)
            skipped = {}
            pins = {}
            count = linked = 0
            for program in PROGRAMS:
                if args.program and args.program not in program['name']:
                    continue
                reason = why_not(program, dev, has, arch, flags, args)
                setup = None
                if not reason:
                    setup, reason = pick_setup(program, dev, setups, lambda s: has_pins(
                        s, program, prof, args, compiler, [*real, stub], pins))
                if reason:
                    skipped.setdefault(reason, []).append(program['name'])
                    continue
                work = root / dev['uid'] / program['name']
                shutil.rmtree(work, ignore_errors=True)
                name = f'{dev["uid"]}  {program["name"]}  ({setup[0]["uid"]}{", " + setup[1]["uid"] if setup[1] else ""})'
                try:
                    problems, ok = Build(program, dev, prof, setup, manifest, guards, compiler, [*real, stub], work, args).check(pool)
                except RuntimeError as e:
                    problems, ok = [str(e)], False
                count += 1
                linked += ok
                built.add(program['name'])
                if problems:
                    failed += 1
                    print(f'FAIL  {name}')
                    for p in problems[:6]:
                        print(f'      {p}')
                else:
                    passed += 1
                    if args.verbose:
                        print(f'ok    {name}{"" if ok else "  compiled only"}')
                sys.stdout.flush()
                if not args.keep:
                    shutil.rmtree(work, ignore_errors=True)
            print(f'{dev["uid"]}: {count} programs built, {linked} of them linked; not for this device: '
                  + (', '.join(f'{len(v)} {k}' for k, v in sorted(skipped.items())) or 'none'))
    print(f'{passed} builds pass, {failed} fail; {len(built)} of {len(PROGRAMS)} programs built for at least one device')
    return 1 if failed or not passed else 0


if __name__ == '__main__':
    sys.exit(main())
