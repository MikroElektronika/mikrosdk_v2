#!/usr/bin/env python3
"""Prove that the converted layers build the same code as today's CMake build.

For every device whose MCU profile names the given manifest (msdk/manifest/),
this compares two builds of the targets/, HAL, DRV, platform and LOG layers,
the display stack, the LCD, GLCD, SD card and SPI Ethernet drivers, the file
system with FatFs, USB with TinyUSB, Ethernet with CycloneTCP and LVGL (LAYERS below):

  reference  today's CMake files, configured with the device's NECTO inputs
             (msdk/tests/targets/reference/), which write compile_commands.json;
  new        the header-configured build: the manifest's include folders and
             sources, those of its groups whose module is on, a config/ folder selecting the device's profile, and
             every module the MCU supports switched on.

Each device gets one board and display (tools/profile_gen/displays.py): a
combination NECTO offers, a different one from device to device, or for
devices NECTO offers no display for, its generic board with a TFT board or
IPS display. The display modules that do not fit the display stay off.

Checks, per device:
  1. Selection: the manifest sources whose guard is on are exactly the
     sources of these layers that the reference compiles.
  2. Code: each of those sources preprocesses (-E -P) to the same text in
     both builds. Only the order of top-level lines may differ, because the
     new build includes <stdint.h> earlier (msdk_config.h). Where the text
     differs otherwise, both builds compile the source (-Os and -O0) and
     the object files must be byte-identical: today's per-library -D flags
     become global in the new build, so a translation unit may see extra
     declarations (e.g. a typedef it does not use) but its code must not
     change.
  3. User file: a source that includes mikrosdk.h with every supported
     module but USB on compiles (headers of different modules must not clash).

MikroC.Core is replaced by empty stub headers in both builds: the
comparison is about what the SDK selects, not about the core package.

The compiler depends on the architecture (TOOLCHAINS below): clang with the
ARM backend for arm_* manifests, Microchip XC32 for pic_32bit_*, Microchip
XC16 for pic_16bit_*, Microchip XC8 for pic_8bit_*, avr-gcc for avr_8bit_*
(NECTO builds AVR only with mikroC: --define also compares its #if branches),
GCC or clang for riscv_*, rx-elf-gcc for rx_* (clang can stand in for it).

Usage:
    python msdk/tests/targets/check_targets.py --manifest arm_stm32 \\
        --cc PATH/clang --cmake PATH/cmake --ninja PATH/ninja [--sysroot DIR] \\
        [-k TEXT] [--shard I/N] [-j N] [--out DIR [--keep]]
    python msdk/tests/targets/check_targets.py --manifest pic_32bit_pic32 --cc PATH/xc32-gcc [--dfp DIR] ...
    python msdk/tests/targets/check_targets.py --manifest pic_8bit_pic18 --cc PATH/xc8-cc [--dfp DIR] ...
    python msdk/tests/targets/check_targets.py --manifest avr_8bit_avr --cc PATH/avr-gcc [--define NAME ...] ...
    python msdk/tests/targets/check_targets.py --manifest riscv_gigadevice --cc PATH/riscv32-unknown-elf-gcc ...
    python msdk/tests/targets/check_targets.py --manifest rx_renesas --cc PATH/rx-elf-gcc ...
Exit code 1 if any device differs. With --out, differences are written there.

TRANSITIONAL: deleted together with the CMake build.
"""

import argparse
import concurrent.futures
import difflib
import hashlib
import json
import os
import pathlib
import re
import shlex
import shutil
import subprocess
import sys
import tempfile
import threading

HERE = pathlib.Path(__file__).resolve().parent
SDK_ROOT = HERE.parents[2]
MSDK = SDK_ROOT / 'msdk'
sys.path.insert(0, str(MSDK / 'tools' / 'profile_gen'))
import displays  # noqa: E402
REFERENCE = HERE / 'reference'
CONTRACT = json.loads((MSDK / 'contract' / 'contract.json').read_text(encoding='utf-8'))
# Converted layers: the sources that are compared.
LAYERS = ('targets/', 'hal/', 'drv/', 'platform/', 'api/', 'components/tft7/', 'components/tft8/', 'components/ips/',
          *(f'middleware/{d}/' for d in ('ssd1963', 'ili9341', 'st7789', 'ft5xx6', 'ft800', 'stmpe811', 'tsc2003',
                                         'tp_mikroe', 'touch_controller', 'lcd', 'glcd', 'physical_drive', 'filesystem',
                                         'ethernet')),
          'components/ethernet/', 'thirdparty/usb/', 'thirdparty/ethernet/', 'thirdparty/lvgl/', 'msdk/src/',
          'msdk/tests/targets/reference/')
LVGL_COMMON_USER = 'msdk/tests/targets/reference/lvgl_common_user.c'
LVGL_USER = 'msdk/tests/targets/reference/lvgl_user.c'
LVGL = 'thirdparty/lvgl/'
ETH_USER = 'msdk/tests/targets/reference/eth_user.c'
CYCLONE = 'thirdparty/ethernet/cyclonetcp'
NEEDS_SETUP = ('GL', 'TP', 'VTFT', 'LCD', 'GLCD', 'PHYSICAL_DRIVE', 'FILE_SYSTEM', 'LVGL')
# Fixed SDK sources -> what CMake builds in their place: a file it generates, or one of two drivers.
REPLACED = {
    'msdk/src/usb_isr_routines.c': ('usb_isr/usb_isr_routines.c',),
    'msdk/src/usb_dcd_pic.c': tuple(f'thirdparty/usb/tinyusb/lib/portable/microchip/{d}/dcd_{d}.c' for d in ('pic', 'pic32mx460')),
    'msdk/src/eth_mac_driver.c': tuple(f'{CYCLONE}/lib/cyclone_tcp/drivers/mac/{d}_eth_driver.c' for d in (
        'stm32f1xx', 'stm32f2xx', 'stm32f4xx', 'stm32f7xx', 'tm4c129', 'mk6x', 'mkv5x', 'pic32mx', 'pic32mz')),
    'msdk/src/eth_stm32_system.c': tuple(f'{CYCLONE}/config/arm/st/f{n}xx/system_stm32f{n}xx.c' for n in (1, 7)),
    **{f'msdk/src/eth_stm32_{part}.c': tuple(f'{CYCLONE}/config/arm/st/f{n}xx/stm32f{n}xx_{part}.c' for n in (1, 2, 4, 7))
       for part in ('hal', 'hal_gpio', 'hal_rcc', 'hal_rcc_ex')},
    **{f'msdk/src/eth_tiva_{part}.c': (f'{CYCLONE}/config/arm/ti/driverlib/{part}.c',)
       for part in ('gpio', 'interrupt', 'sysctl')},
}
KNOWN_DIR_CLASH = "redefinition of 'DIR' as different kind of symbol"
HW_MODULES = [m['id'] for m in CONTRACT['modules'] if not m.get('platform')]
PLATFORM_MODULES = [m for m in CONTRACT['modules'] if m.get('platform')]
GUARD_RE = re.compile(r'^#if \(MSDK_LEGACY_CMAKE_BUILD == 1\) \|\| \((.*)\) /\* MSDK_SOURCE_GUARD \*/\s*$', re.M)

# Profile core -> -mcpu. Both builds use the same flags; they only set the
# compiler's predefined macros.
CPU = {'CM0': 'cortex-m0', 'CM0PLUS': 'cortex-m0plus', 'CM3': 'cortex-m3', 'CM4': 'cortex-m4',
       'CM7': 'cortex-m7', 'CM23': 'cortex-m23', 'CM33': 'cortex-m33', 'CM55': 'cortex-m55',
       'CM85': 'cortex-m85'}

# Manifest name prefix -> reference toolchain file and the value it gets as
# MSDK_TEST_CPU, from the device's profile core and MCU name.
TOOLCHAINS = {
    'arm_': ('toolchain-clang-arm.cmake', lambda core, mcu: CPU[core]),
    'pic_32bit_': ('toolchain-xc32.cmake', lambda core, mcu: mcu[3:]),  # PIC32MX795F512L -> 32MX795F512L
    'pic_8bit_': ('toolchain-xc8.cmake', lambda core, mcu: mcu[3:]),  # PIC18F47K42 -> 18F47K42
    # NECTO builds AVR only with mikroC; avr-gcc stands in for it here.
    'avr_8bit_': ('toolchain-gcc-avr.cmake', lambda core, mcu: {'AVR_GT64K': 'avr51', 'AVR_LTE64K': 'avr5'}[core]),
    'riscv_': ('toolchain-riscv.cmake', lambda core, mcu: 'rv32imac'),  # GD32VF103 (Bumblebee)
    'rx_': ('toolchain-rx.cmake', lambda core, mcu: {'RXV3': 'v3'}[core]),
    # dsPIC33EP512MU810 -> 33EP512MU810, PIC24FJ256GB110 -> 24FJ256GB110
    'pic_16bit_': ('toolchain-xc16.cmake', lambda core, mcu: mcu[5:] if mcu.startswith('dsPIC') else mcu[3:]),
}


def toolchain_for(manifest_name):
    for prefix, tc in TOOLCHAINS.items():
        if manifest_name.startswith(prefix):
            return tc
    raise SystemExit(f'no reference toolchain for manifest {manifest_name} (see TOOLCHAINS)')


def uses_mikroc_macros(args):
    return any(d.split('=')[0] == '__MIKROC__' for d in args.define)


def toolchain_id(manifest_name, cc):
    """NECTO's TOOLCHAIN_ID for this compiler (Compilers.uid in its database)."""
    clang = 'clang' in pathlib.PurePath(cc).name
    for prefix, name in {'arm_': 'clang-llvm' if clang else 'gcc_arm_none_eabi',
                         'riscv_': 'clang-llvm-riscv' if clang else 'xpack-riscv-none-embed-gcc',
                         'pic_32bit_': 'mchp_xc32', 'pic_16bit_': 'mchp_xc16', 'pic_8bit_': 'mchp_xc8',
                         'avr_8bit_': 'mikrocavr', 'rx_': 'rx-elf-gcc'}.items():
        if manifest_name.startswith(prefix):
            return name
    raise SystemExit(f'no TOOLCHAIN_ID for manifest {manifest_name}')


def device_pack(dfp_root, cpu):
    """XC32 v5 and newer ship without PIC32MX/MZ device files, XC8 v4 without
    PIC18 ones: find the unpacked Microchip Device Family Pack under dfp_root
    that has the device. Returns (-mprocessor or -mcpu value, -mdfp folder).
    MCUs with a trailing B (bootloader variants, e.g. 32MX270F256DB) are not in
    the packs: they use the same device without it."""
    for name in [cpu] + ([cpu[:-1]] if re.search(r'[A-Z]B$', cpu) else []):
        for info in sorted(pathlib.Path(dfp_root).glob(f'*/xc32/device_files/{name}.info')):
            return name, info.parents[2]
        for ini in sorted(pathlib.Path(dfp_root).glob(f'*/xc8/pic/dat/ini/{name.lower()}.ini')):
            return name, ini.parents[3]
    return None


# Compile definitions the real MikroC.Core package exports to every user of it
# (e.g. OSC_KHZ, used by the PIC32 clock macros). Both builds get them.
STUB_DEFINES = ['OSC_KHZ=100000', 'FOSC_PER_CYC=4']
STUB_CONFIG = '''# Stub MikroC.Core: headers and exported definitions only (see check_targets.py).
if(NOT TARGET MikroC.Core)
    add_library(MikroC.Core INTERFACE IMPORTED)
    set_target_properties(MikroC.Core PROPERTIES
        INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_CURRENT_LIST_DIR}/../../../include"
        INTERFACE_COMPILE_DEFINITIONS "%s")
endif()
''' % ';'.join(STUB_DEFINES)
STUB_HEADERS = {
    'core_header.h': '#define FOSC_KHZ_VALUE (100000)\n',
    'delays.h': '',
    'me_built_in.h': '',
    'built_in.h': '',  # mikroC's own
    'cstdio.h': '#include <stdint.h>\n#include <stdarg.h>\n'
                'void debugStdOut( char ch );\n'
                'int printf_me( const char *f, ... );\n'
                'int vfprintf_me( void (*out)( char ch ), const char *f, va_list ap );\n',
    # STM32 FSDEV: TinyUSB stops without the addresses of the USB registers and memory.
    # __NOP: msdk/compat/usb_hw.h adds it for Kinetis and TIVA, whose real mcu.h has none (a fix CMake does not have).
    'mcu.h': '#define USB_BASE (0x40005C00UL)\n#define USB_PMAADDR (0x40006000UL)\n'
             '#ifndef __NOP\n#define __NOP() __asm volatile ("nop")\n#endif\n',
    'interrupts.h': '',
    # GD32VF: clock values.
    'rcu_typedef.h': '#include <stdint.h>\n'
                     'typedef struct { uint32_t rcu_clocks_ahb, rcu_clocks_apb1, rcu_clocks_apb2; } rcu_clocks_t;\n'
                     'void system_rcu_get_clocks(rcu_clocks_t *clocks);\n',
}


def norm(p):
    return os.path.normcase(os.path.abspath(p)).replace('\\', '/')


def rel(p):
    return pathlib.Path(p).resolve().relative_to(SDK_ROOT).as_posix()


def make_stub_core(root):
    (root / 'include').mkdir(parents=True, exist_ok=True)
    for h, body in STUB_HEADERS.items():
        (root / 'include' / h).write_text('/* stub MikroC.Core header */\n' + body, encoding='utf-8')
    cfg = root / 'lib' / 'cmake' / 'MikroC.Core'
    cfg.mkdir(parents=True, exist_ok=True)
    (cfg / 'MikroC.CoreConfig.cmake').write_text(STUB_CONFIG, encoding='utf-8')


def args_of(entry):
    if 'arguments' in entry:
        return list(entry['arguments'])
    return shlex.split(entry['command'].replace('\\', '/'), posix=True)


def strip_output(args):
    """Compile command without -c, -o FILE and the source file."""
    out, skip = [], False
    for a in args[:-1]:
        if skip:
            skip = False
            continue
        if a in ('-o', '-MF', '-MT', '-MQ'):
            skip = True
            continue
        if a in ('-c', '-MD', '-MMD'):
            continue
        out.append(a)
    return out


def machine_flags(args):
    """The reference command's compiler and target flags: no -D, -I or -isystem."""
    out, skip = [], False
    for a in strip_output(args):
        if skip:
            skip = False
            continue
        if a in ('-isystem', '-I', '-D'):
            skip = True
            continue
        if a.startswith(('-D', '-I', '-isystem')):
            continue
        out.append(a)
    return out


def is_xc8(args):
    """The XC8 driver has no -isystem and no -P."""
    return pathlib.PureWindowsPath(args[0]).name.startswith('xc8-cc')


def preprocess(args, src, cwd):
    no_markers = [] if is_xc8(args) else ['-P']
    r = subprocess.run(args + ['-E', *no_markers, '-w', src], cwd=cwd, capture_output=True,
                       encoding='utf-8', errors='surrogateescape')  # LVGL has UTF-8 text
    if r.returncode != 0:
        return None, r.stderr.strip()
    text = re.sub(r'[ \t]+', ' ', r.stdout)
    if not no_markers:
        text = re.sub(r'^# \d+ ".*$', '', text, flags=re.M)
    # Warning levels are no code, and the wrappers of msdk/src set them in the file instead of in CMake.
    text = re.sub(r'^ ?# ?pragma GCC diagnostic .*$', '', text, flags=re.M)
    return [ln.strip() for ln in text.splitlines() if ln.strip()], ''


def compile_object(args, src, cwd, obj, opt):
    if is_xc8(args):
        # XC8 writes intermediate code, always as .p1. It also records types and symbols,
        # so an unused declaration counts as a difference (stricter than other compilers).
        # The name must not start with "ref": XC8 cuts the current folder (.../ref)
        # off any path that starts with it.
        obj = obj.with_name(f'xc8_{obj.stem}.p1')
        # Errors in XC8 v4: the SDK assigns integers to pointers (hal_ll_bit_control.h),
        # and the stub delays.h declares nothing.
        args = args + ['-Wno-int-conversion', '-Wno-implicit-function-declaration']
        # PIC18 sources name device registers: the real mcu.h is XC8's device header with
        # the bit names that clash with the SDK's pin names (PA1, ...) renamed. Including
        # it first avoids the clash (XC8 has no -include option).
        wrapper = obj.with_suffix('.c')
        wrapper.write_text(f'#include <xc.h>\n#include "{pathlib.Path(src).as_posix()}"\n', encoding='utf-8')
        src = str(wrapper)
    obj.unlink(missing_ok=True)
    r = subprocess.run(args + [opt, '-c', src, '-o', str(obj)], cwd=cwd, capture_output=True, text=True)
    if r.returncode != 0 or not obj.exists():  # XC8 can fail and still return 0
        errors = [ln for ln in (r.stdout + r.stderr).splitlines() if 'error' in ln]
        return None, '\n'.join(errors) or r.stderr.strip()
    code = obj.read_bytes()
    if is_xc8(args):
        code = re.sub(rb'^"[^\n]*\n', b'', code, flags=re.M)  # source file and line markers
    return code, ''


OBJECT_RESULTS = {}
LVGL_RESULTS = {}
LVGL_LOCK = threading.Lock()


def lvgl_key(ref_args, new_flags, texts):
    """Devices with the same key compile LVGL the same way: same compiler flags and, in both builds,
    the same lvgl.h and lv_conf.h (the two preprocessed texts of lvgl_user.c). LVGL includes nothing
    else of the SDK. Its 459 sources are compared once per key, not once per device."""
    def flags(args):
        # XC32 gets the device's name; LVGL includes no device header, so the family is enough.
        return [re.sub(r'^(-mprocessor=32[A-Z]+).*', r'\1', a) for a in machine_flags(args + ['x.c'])]
    return hashlib.sha256(repr((flags(ref_args), flags(new_flags), texts)).encode('utf-8', 'surrogateescape')).hexdigest()


def same_objects(ref_args, new_args, src, ref_cwd, work, texts, ref_src):
    """Compile the source in both builds at -Os and -O0; None if identical, else why not.
    The HAL and DRV sources give the same two preprocessed texts on many devices:
    a pair of texts is compiled once per set of compiler flags."""
    key = hashlib.sha256(repr((src, machine_flags(ref_args + [src]), machine_flags(new_args + [src]), texts))
                         .encode('utf-8', 'surrogateescape')).hexdigest()
    if key not in OBJECT_RESULTS:
        OBJECT_RESULTS[key] = compare_objects(ref_args, new_args, src, ref_cwd, work, ref_src)
    return OBJECT_RESULTS[key]


def compare_objects(ref_args, new_args, src, ref_cwd, work, ref_src):
    for opt in ('-Os', '-O0'):
        a, err_a = compile_object(ref_args, ref_src, ref_cwd, work / 'ref.o', opt)
        b, err_b = compile_object(new_args, src, SDK_ROOT, work / 'new.o', opt)
        if a is None or b is None:
            return f'compile failed ({opt}): {(err_a or err_b)[:600]}'
        if a != b:
            return f'object code differs ({opt})'
    return None


def profile_values(path):
    text = path.read_text(encoding='utf-8')
    has = [m for m in HW_MODULES if re.search(rf'#define MSDK_MCU_HAS_{m} \(1\)', text)]
    core = re.search(r'#define MSDK_MCU_CORE_(\w+) \(1\)', text).group(1)
    arch = re.search(r'#define MSDK_MCU_ARCH_(\w+) \(1\)', text).group(1)
    return has, core, arch, re.findall(r'#define (MSDK_MCU_HAS_\w+) \(1\)', text)


def platform_modules(has, arch, kind, log, flash, ram, flags):
    """The platform, API and display modules this MCU and display can have.

    kind None: no board and no display, where CMake has no display stack, and no
    LCD, GLCD and SD card either (they link the board library).
    flags: the MSDK_MCU_HAS_* values of the profile that are 1."""
    on = set(has)
    options = {'MSDK_CFG_LOG_INTERFACE': int(log == 'stdout')}
    changed = True
    while changed:  # a module may need one that comes later in the contract
        changed = False
        for m in PLATFORM_MODULES:
            needs = m.get('requires', []) + [r['module'] for r in m.get('requires_if', [])
                                             if options.get(r['option']) == r['value']]
            memory = m.get('min_memory_by_arch', {}).get(arch, m)
            if (m['id'] not in on and m.get('needs_profile') in (None, *flags) and arch in m.get('archs', [arch]) and set(needs) <= on
                    and kind in m.get('displays', [kind])
                    and flash >= memory.get('min_flash', 0) and ram >= memory.get('min_ram', 0)
                    and not (kind is None and ('displays' in m or m['id'] in NEEDS_SETUP))):
                on.add(m['id'])
                changed = True
    return sorted(on)


def empty_tusb(work):
    """Sources with nothing but headers: what a TinyUSB driver for another MCU comes to.
    (dcd_khci.c includes usb_hw.h before its #if.)"""
    paths = []
    for n, headers in enumerate((['tusb_option.h'], ['tusb_option.h', 'usb_hw.h'])):
        paths.append(work / f'empty_tusb_{n}.c')
        paths[-1].write_text(''.join(f'#include "{h}"\n' for h in ['msdk_config.h', *headers]), encoding='utf-8')
    return [str(p) for p in paths]


def load_manifest(name):
    """The manifest, with its groups loaded in place of their names."""
    manifest = json.loads((MSDK / 'manifest' / f'{name}.json').read_text(encoding='utf-8'))
    manifest['groups'] = [json.loads((MSDK / 'manifest' / 'groups' / f'{g}.json').read_text(encoding='utf-8'))
                          for g in manifest.get('groups', [])]
    return manifest


def source_guards(manifest):
    """source -> guard condition. Third-party sources have none: they are always active."""
    guards = {}
    third_party = {s for g in manifest['groups'] for s in g['sources']
                   if s.startswith(tuple(d + '/' for d in g['third_party']))}
    for s in manifest['sources'] + [s for g in manifest['groups'] for s in g['sources']]:
        m = GUARD_RE.search((SDK_ROOT / s).read_text(encoding='utf-8', errors='replace'))
        if not m and s not in third_party:
            raise SystemExit(f'{s}: no MSDK source guard')
        guards[s] = m.group(1) if m else '1'
    return guards


def reference_command(args, dev, core, cmake_cfg, stub, build):
    """The CMake command that configures today's build (reference/) for the device, or None
    if no device pack has it. stub: the MikroC.Core package folder (make_stub_core())."""
    toolchain, cpu_of = toolchain_for(args.manifest)
    cpu, pack = cpu_of(core, dev['sdk_config']['MCU_NAME']), None
    if args.dfp:
        found = device_pack(args.dfp, cpu)
        if not found:
            return None
        cpu, pack = found
    cmd = [args.cmake, '-G', 'Ninja', f'-DCMAKE_MAKE_PROGRAM={args.ninja}',
           f'-DCMAKE_TOOLCHAIN_FILE={(REFERENCE / toolchain).as_posix()}',
           f'-DMSDK_TEST_CC={args.cc}', f'-DMSDK_TEST_CPU={cpu}',
           '-DCMAKE_EXPORT_COMPILE_COMMANDS=ON', f'-DCMAKE_PREFIX_PATH={stub.as_posix()}',
           f'-DMSDK_ROOT={SDK_ROOT.as_posix()}']
    cmd.append(f'-DTOOLCHAIN_ID={toolchain_id(args.manifest, args.cc)}')
    if args.log == 'stdout':
        cmd.append('-DLOG_INTERFACE=LOG_INTERFACE_STDOUT')
    if pack:
        cmd.append(f'-DMSDK_TEST_DFP={pack.as_posix()}')
    if args.sysroot:
        cmd.append(f'-DMSDK_TEST_SYSROOT={args.sysroot}')
    cmd.append('-DOSC=48')
    cmd += [f"-DMCU_FLASH={dev['flash']}", f"-DMCU_RAM={dev['ram']}"]
    cmd += [f'-D{k}={v}' for k, v in cmake_cfg.items()]
    cmd += ['-S', str(REFERENCE), '-B', str(build)]
    return cmd


def check_device(dev, prof, setup, manifest, guards, args, tmp, stub):
    key = '|'.join(x for x in (dev['uid'], dev['package'], dev.get('core')) if x)
    work = tmp / re.sub(r'[^A-Za-z0-9]', '_', key)
    work.mkdir(parents=True, exist_ok=True)
    problems = []
    has, core, arch, flags = profile_values(SDK_ROOT / prof['profile'])
    kind, display_cfg, cmake_cfg = None, {}, dict(dev['sdk_config'])
    if setup:
        board, display, mikrobus = setup
        tft_board = display['sdk_config']['_MSDK_TFT_BOARD_']
        key += f" on {board['uid']} with {display['uid']}"
        kind = next(b['kind'] for b in CONTRACT['display_boards'] if b['id'] == tft_board)
        display_cfg = displays.necto_config(CONTRACT, display['sdk_config'], mikrobus)
        cmake_cfg.update(board['sdk_config'])
        cmake_cfg.update(display['sdk_config'])
        if kind == 'IPS':
            cmake_cfg[displays.click_variable(tft_board)] = f'MIKROBUS_{mikrobus}'
    has = platform_modules(has, arch, kind, args.log, dev['flash'], dev['ram'], flags)

    # --- reference: today's CMake files -> compile_commands.json
    build = work / 'ref'
    cmd = reference_command(args, dev, core, cmake_cfg, stub, build)
    if cmd is None:
        return key, [f'no device pack under {args.dfp} has the device'], {}
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0:
        errs = [ln.strip() for ln in (r.stdout + r.stderr).splitlines() if 'error' in ln.lower()]
        return key, [f'reference configure failed: {errs[:3] or r.stderr[-400:]}'], {}
    ref = {}
    for e in json.loads((build / 'compile_commands.json').read_text(encoding='utf-8')):
        f = norm(os.path.join(e['directory'], e['file']))
        if f.startswith(tuple(norm(SDK_ROOT / layer) + '/' for layer in LAYERS)):
            ref[rel(f)] = e
        elif f.startswith(norm(build) + '/usb_isr/'):
            ref['usb_isr/' + os.path.basename(f)] = e

    # --- new: config/ folder for this device
    cfg = work / 'config'
    cfg.mkdir(exist_ok=True)
    (cfg / 'msdk_user_config.h').write_text(
        ''.join(f'#ifndef MSDK_CFG_USE_{m}\n#define MSDK_CFG_USE_{m} (1)\n#endif\n' for m in has)
        + '#define MSDK_CFG_MCU_CLOCK_MHZ 48\n'  # OSC below
        + f"#define MSDK_CFG_LOG_INTERFACE ({int(args.log == 'stdout')})\n"
        + ''.join(f'#define {k} {v}\n' for k, v in display_cfg.items()), encoding='utf-8')
    (cfg / 'msdk_necto_config.h').write_text(
        f'#ifndef MSDK_CFG_MCU_PROFILE\n#define MSDK_CFG_MCU_PROFILE "{prof["profile"]}"\n#endif\n'
        + (f'#ifndef MSDK_CFG_BOARD_HEADER\n#define MSDK_CFG_BOARD_HEADER "{args.board_headers[board["uid"]]}"\n'
           '#endif\n' if setup else ''),
        encoding='utf-8')
    # NECTO adds a group's folders and sources when its module is on.
    groups = [g for g in manifest['groups'] if g['module'] in has]
    include_dirs = manifest['include_dirs'] + [d for g in groups for d in g['include_dirs']]
    sources = manifest['sources'] + [s for g in groups for s in g['sources']]
    machine = machine_flags(args_of(next(iter(ref.values())))) if ref else [args.cc]
    new_flags = machine + ['-I', str(cfg)] + [x for d in include_dirs
                                              for x in ('-I', str(SDK_ROOT / d))]
    new_flags += ['-I' if is_xc8(machine) else '-isystem', str(stub / 'include')] + [f'-D{d}' for d in STUB_DEFINES + args.define]
    if uses_mikroc_macros(args):
        # The reference is configured for a GNU toolchain, so CMake passes -Dcode=.
        # A real mikroC build gets it in neither build: it is a keyword there.
        new_flags.append('-Dcode=')

    # 1. Selection: evaluate every guard of the manifest's sources at once.
    srcs = [s for s in sources if s.startswith(LAYERS)]
    probe = ['#include "msdk_config.h"']
    for i, s in enumerate(srcs):
        probe.append(f'#if {guards[s]}\nMSDK_ACTIVE_SOURCE_{i}\n#endif')
    (work / 'probe.c').write_text('\n'.join(probe) + '\n', encoding='utf-8')
    lines, err = preprocess(new_flags, str(work / 'probe.c'), SDK_ROOT)
    if lines is None:
        return key, [f'config chain failed: {err[:600]}'], {}
    active = {srcs[int(m.group(1))] for ln in lines for m in [re.fullmatch(r'MSDK_ACTIVE_SOURCE_(\d+)', ln)] if m}
    active |= {LVGL_COMMON_USER, LVGL_USER, ETH_USER} & set(ref)  # not SDK sources: only their preprocessed text is compared
    # Compare a fixed source with what CMake builds in its place.
    replaced = {}
    for s, originals in REPLACED.items():
        found = [o for o in originals if o in ref]
        if s in active and found:
            replaced[s] = ref[s] = ref.pop(found[0])
    # TinyUSB's drivers for other MCUs, and a fixed source that has nothing to add here, are empty.
    nothing = [preprocess(new_flags, f, SDK_ROOT)[0] for f in empty_tusb(work)] if 'USB' in has else []
    for s in sorted(active - set(ref)):
        if s.startswith(('thirdparty/usb/tinyusb/lib/portable/', 'msdk/src/')):
            text, _ = preprocess(new_flags, str(SDK_ROOT / s), SDK_ROOT)
            if text is not None and text in nothing:
                active.discard(s)
    for s in sorted(set(ref) - active):
        problems.append(f'reference compiles {s}, the new build does not')
    for s in sorted(active - set(ref)):
        problems.append(f'new build compiles {s}, the reference does not')

    # 2. Code: same preprocessed text, or else byte-identical objects.
    stats = {'identical': 0, 'reordered': 0, 'same object': 0}
    both = sorted(active & set(ref))
    if any(s.startswith(LVGL) for s in both):
        if LVGL_USER not in ref:
            return key, [f'the reference has no {LVGL_USER}'], {}
        e = ref[LVGL_USER]
        ref_args = strip_output(args_of(e)) + [f'-D{d}' for d in args.define]
        texts = (preprocess(ref_args, str(SDK_ROOT / LVGL_USER), e['directory'])[0],
                 preprocess(new_flags, str(SDK_ROOT / LVGL_USER), SDK_ROOT)[0])
        same = lvgl_key(ref_args, new_flags, texts)
        with LVGL_LOCK:
            known = same in LVGL_RESULTS
            LVGL_RESULTS.setdefault(same, key)
        if known:  # compared, and reported, with another device
            both = [s for s in both if not s.startswith(LVGL)]
            stats['devices with LVGL like another device'] = 1
    for s in both:
        e = ref[s]
        ref_args = strip_output(args_of(e)) + [f'-D{d}' for d in args.define]
        ref_src = os.path.join(e['directory'], e['file']) if s in replaced else str(SDK_ROOT / s)
        a, err_a = preprocess(ref_args, ref_src, e['directory'])
        b, err_b = preprocess(new_flags, str(SDK_ROOT / s), SDK_ROOT)
        if a is None or b is None:
            problems.append(f'{s}: preprocessing failed: {(err_a or err_b)[:600]}')
        elif a == b:
            stats['identical'] += 1
        elif sorted(a) == sorted(b):
            stats['reordered'] += 1
        else:
            why = same_objects(ref_args, new_flags, str(SDK_ROOT / s), e['directory'], work, (a, b), ref_src)
            if why is None:
                stats['same object'] += 1
                kind = 'same-object'
            else:
                kind = 'DIFF'
            # difflib is slow on whole translation units and holds the GIL:
            # only diff what is reported or written.
            if kind == 'DIFF' or (args.out and args.keep):
                d = list(difflib.unified_diff(a, b, 'reference', 'header-config', lineterm='', n=1))
                if kind == 'DIFF':
                    changed = sum(1 for ln in d if ln[:1] in '+-' and ln[:3] not in ('+++', '---'))
                    problems.append(f'{s}: {why}; preprocessed output differs ({changed} lines)')
                if args.out:
                    name = f'{kind}__' + re.sub(r'[^A-Za-z0-9]', '_', key) + '__' + s.replace('/', '__') + '.diff'
                    (pathlib.Path(args.out) / name).write_text('\n'.join(d) + '\n', encoding='utf-8', errors='surrogateescape')

    # 3. User file: the headers of all modules together. With mikroC's macros the
    # headers use mikroC-only keywords, which no other compiler accepts.
    if not uses_mikroc_macros(args):
        user = work / 'user.c'
        user.write_text('#include "mikrosdk.h"\nint main( void ) { return 0; }\n', encoding='utf-8')
        # Without USB: tusb.h sets registers up (usb_hw.h), which the stub mcu.h does not have.
        user_flags = new_flags + ['-DMSDK_CFG_USE_USB=0']
        code, err = compile_object(user_flags, str(user), SDK_ROOT, work / 'user.o', '-O0')
        if code is None and KNOWN_DIR_CLASH in err:
            # PIC18 with USB and XC8: mcu.h declares the USTAT bit DIR, which is also FatFs's
            # folder type. Today's build fails the same way (branch_notes/PHASE5_RESULTS.md, finding 24):
            # count the device and check the headers of the other modules.
            stats['known DIR clash (user file)'] = 1
            code, err = compile_object(user_flags + ['-DMSDK_CFG_USE_FILE_SYSTEM=0'], str(user), SDK_ROOT,
                                       work / 'user.o', '-O0')
        if code is None:
            problems.append(f'mikrosdk.h with every module on does not compile: {err[:600]}')

    if not args.keep:
        shutil.rmtree(work, ignore_errors=True)
    return key, problems, stats


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument('--manifest', required=True, help='manifest name, e.g. arm_stm32')
    parser.add_argument('--cc', required=True, help='compiler: clang with the ARM backend, xc32-gcc for PIC32, xc16-gcc for dsPIC/PIC24, xc8-cc for PIC18, avr-gcc for AVR, RISC-V GCC or clang for RISC-V, rx-elf-gcc or clang for RX')
    parser.add_argument('--cmake', default='cmake')
    parser.add_argument('--ninja', default='ninja')
    parser.add_argument('--sysroot', help='C library headers for the target (arm-none-eabi, RISC-V), if clang does not find them')
    parser.add_argument('--dfp', help='folder with unpacked Microchip device packs (XC32 v5, XC8 v4 and newer)')
    parser.add_argument('--define', action='append', default=[], metavar='NAME[=VALUE]',
                        help='define a macro in both builds, e.g. to compare code for a compiler this check cannot run')
    parser.add_argument('--log', choices=('uart', 'stdout'), default='uart', help='interface of the LOG module in both builds')
    parser.add_argument('--display', help='only displays whose uid contains this text (each device gets one of them if it can)')
    parser.add_argument('-k', dest='only', help='only devices whose uid contains this text')
    parser.add_argument('-j', type=int, default=os.cpu_count() or 4)
    parser.add_argument('--shard', help='I/N: check only every N-th device, starting at the I-th (CI)')
    parser.add_argument('--out', help='write .diff files for differing sources here')
    parser.add_argument('--keep', action='store_true', help='keep the per-device work folders')
    args = parser.parse_args()
    args.cc = shutil.which(args.cc) or args.cc
    args.cmake = shutil.which(args.cmake) or args.cmake
    args.ninja = shutil.which(args.ninja) or args.ninja
    if args.out:
        pathlib.Path(args.out).mkdir(parents=True, exist_ok=True)

    manifest = load_manifest(args.manifest)
    guards = source_guards(manifest)

    index = json.loads((MSDK / 'profiles' / 'index.json').read_text(encoding='utf-8'))
    profiles = {(p['uid'], p['package'], p.get('core')): p for p in index['profiles']
                if p['manifest'] == args.manifest}
    devices = json.loads((MSDK / 'tools' / 'profile_gen' / 'devices.json').read_text(encoding='utf-8'))['devices']
    args.board_headers = {b['uid']: b['header'] for b in
                          json.loads((MSDK / 'boards' / 'index.json').read_text(encoding='utf-8'))['boards']}
    setups = displays.Setups()
    if args.display:
        setups.only(args.display)
    jobs = [(d, profiles[(d['uid'], d['package'], d.get('core'))], *setups.pick(d, n)) for n, d in enumerate(devices)
            if (d['uid'], d['package'], d.get('core')) in profiles and (not args.only or args.only in d['uid'])]
    if args.shard:
        i, n = (int(x) for x in args.shard.split('/'))
        jobs = jobs[i - 1::n]
    if not jobs:
        raise SystemExit('no devices selected')

    failed = {}
    totals = {}
    with tempfile.TemporaryDirectory(prefix='msdk_targets_') as tmp:
        tmp = pathlib.Path(args.out) / 'work' if args.keep and args.out else pathlib.Path(tmp)
        stub = tmp / 'stub_core'
        make_stub_core(stub)

        def run(d, p, setup, _):
            return check_device(d, p, setup, manifest, guards, args, tmp, stub)

        # The first device alone: its configure writes the shared flatten_me.h
        # into the source tree (see reference/cmake/utils.cmake).
        def record(n, result):
            key, problems, stats = result
            for k, v in stats.items():
                totals[k] = totals.get(k, 0) + v
            if problems:
                failed[key] = problems
                print(f'FAIL  {key}: {problems[0][:300]}', flush=True)
            if n % 100 == 0:
                print(f'{n}/{len(jobs)}', flush=True)

        record(1, run(*jobs[0]))
        with concurrent.futures.ThreadPoolExecutor(args.j) as pool:
            futs = [pool.submit(run, *job) for job in jobs[1:]]
            for n, fut in enumerate(concurrent.futures.as_completed(futs), 2):
                record(n, fut.result())
    for key in sorted(failed)[:20]:
        print(f'FAIL  {key}')
        for p in failed[key][:8]:
            print(f'    {p}')
    real = sum(1 for job in jobs if job[3])
    print(f'displays: {real} devices with one NECTO offers, {sum(1 for j in jobs if j[2]) - real} with a stand-in')
    shared = totals.pop('devices with LVGL like another device', 0)
    clashes = totals.pop('known DIR clash (user file)', 0)
    print('sources compared: ' + ', '.join(f'{v} {k}' for k, v in totals.items()))
    if LVGL_RESULTS:
        print(f'LVGL: {len(LVGL_RESULTS)} configurations compared in full, {shared} devices have the same as one of them')
    if clashes:
        print(f'{clashes} devices: the file system headers clash with the DIR bit in mcu.h, as today (known)')
    print(f'{len(jobs) - len(failed)} of {len(jobs)} devices identical, {len(failed)} differ')
    return 1 if failed else 0


if __name__ == '__main__':
    sys.exit(main())
