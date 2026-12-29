"""Builds a core package, mikroSDK and an application outside of NECTO Studio.

It repeats what NECTO does for a setup: writes the toolchain and configuration
files, builds and installs the core, then mikroSDK (twice: the board library
needs the driver packages of the first pass), then the application.
"""
import json
import os
import re
import shutil
import subprocess
from pathlib import Path


class BuildError(RuntimeError):
    pass


def run(cmd, log, cwd=None):
    log.parent.mkdir(parents=True, exist_ok=True)
    with open(log, "a") as out:
        out.write("$ " + " ".join(map(str, cmd)) + "\n")
        out.flush()
        code = subprocess.run([str(c) for c in cmd], cwd=cwd, stdout=out,
                              stderr=subprocess.STDOUT).returncode
    text = log.read_text(errors="replace")
    # mikroC reports some errors with exit code 0.
    errors = re.findall(r"^error\[\d+\].*$", text, re.M)
    if code or errors:
        tail = "\n".join(text.splitlines()[-40:])
        raise BuildError(f"build failed, see {log}\n" + "\n".join(errors[:15]) + "\n" + tail)


def jcfg(definition, mcu, out):
    """Configuration registers (clock tree) of a mikroC target, NECTO default values."""
    registers = []
    for reg in json.loads(Path(definition).read_text())["config_registers"]:
        if not str(reg.get("address", "")).strip():
            continue
        value = 0
        for field in reg.get("fields", []):
            value |= int(field.get("init") or "0", 16)
        registers.append({"address": "$" + reg["address"].upper(), "value": f"${value:x}"})
    out.write_text(json.dumps({
        "back_door_key": "0", "config_registers": registers, "data_type_size": "0",
        "mcu_name": mcu, "stack_allocation": "0"}, indent=4))
    return out


class MikroCBuild:
    FLAGS = ["-C", "-SSA", "-MF", "-O11111114", "-DBG"]

    def __init__(self, target, tools, work, sdk):
        self.t, self.tools, self.work, self.sdk = target, tools, Path(work), Path(sdk)
        self.core = Path(tools["core_mikroc"])
        self.install = self.work / "install"
        self.log = self.work / "logs"
        self.work.mkdir(parents=True, exist_ok=True)

    def _cache(self):
        t = self.t
        values = dict(t["sdk_config"])
        values.update({
            "TOOLCHAIN_ID": "mikrocarm", "TOOLCHAIN_LANGUAGE": "MikroC",
            "OSC": t["clock_mhz"], "OSC_KHZ": int(float(t["clock_mhz"]) * 1000),
            "MIKROSDK_TYPE": "mikrosdk", "IS_BARE_METAL": "FALSE", "MCU_IS_DUALCORE": "FALSE",
            "LOG_INTERFACE": "LOG_INTERFACE_UART", "MSDK_BUILD_TFT_MODULES": "FALSE",
            "BUILD_LVGL_FROM_NECTO": "FALSE", "_HAS_MIKROBUS_": "TRUE",
            "MCU_FLASH": t["flash"], "MCU_RAM": t["ram"],
            "_MSDK_TOTAL_FLASH_SIZE_": t["flash"], "_MSDK_TOTAL_RAM_SIZE_": t["ram"],
        })
        path = self.work / "config.cmake"
        path.write_text("".join(f'set({k} "{v}" CACHE STRING "" FORCE)\n' for k, v in values.items()))
        return path

    def _toolchain(self, name, core_lib=""):
        flags = self.FLAGS
        modules = [self.tools["mikroc_cmake"], self.tools["mikroe_cmake"], self.core / "cmake",
                   self.install / "lib" / "cmake"]
        search = ["${CMAKE_BINARY_DIR}", self.core / "def", "${CMAKE_SOURCE_DIR}"]
        text = f"""set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_VERSION 1)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
set(CMAKE_MikroC_COMPILER "{self.tools['mikroc']}" CACHE FILEPATH "" FORCE)
set(COMPILER_FLAGS "{';'.join(flags)}" CACHE STRING "" FORCE)
set(LINKER_FLAGS "{';'.join(flags)}" CACHE STRING "" FORCE)
set(SEARCH_PATHS "{';'.join(map(str, search))}" CACHE STRING "" FORCE)
set(JCFG_FILE "{self.jcfg}" CACHE STRING "" FORCE)
set(CORE_LIB "{core_lib}" CACHE STRING "" FORCE)
set(CMAKE_MikroC_OUTPUT_EXTENSION ".emcl" CACHE STRING "" FORCE)
set(CMAKE_MikroC_OUTPUT_EXTENSION_REPLACE "1" CACHE STRING "" FORCE)
set(CMAKE_MikroC_FLAGS "{' '.join(flags)}" CACHE STRING "" FORCE)
set(CMAKE_EXE_LINKER_FLAGS "{' '.join(flags)}" CACHE STRING "" FORCE)
set(CMAKE_MODULE_PATH "{';'.join(map(str, modules))}" CACHE STRING "" FORCE)
set(CMAKE_PREFIX_PATH "{self.install}" CACHE STRING "" FORCE)
add_compile_definitions(PREINIT_SUPPORTED)
"""
        path = self.work / name
        path.write_text(text)
        return path

    jobs = 0  # Parallel compiler processes, 0 for all processors.

    def _cmake(self, name, source, build, toolchain, target=None, extra=(), clean=True):
        log = self.log / f"{name}.log"
        log.unlink(missing_ok=True)
        if clean:
            shutil.rmtree(build, ignore_errors=True)
        cmake = self.tools["cmake"]
        run([cmake, "-C", self.config, "-S", source, "-B", build, "-G", "Ninja",
             f"-DCMAKE_MAKE_PROGRAM={self.tools['ninja']}", f"-DCMAKE_TOOLCHAIN_FILE={toolchain}",
             "-DCMAKE_BUILD_TYPE=Debug", f"-DCMAKE_INSTALL_PREFIX={self.install}",
             f"-DTEST_LIB_PATH={self.tools['unit_test_lib']}",
             f"-DPREINIT_ROUTINE_PATH={self.preinit}", *extra], log)
        run([cmake, "--build", build] + (["--target", target] if target else []) + (["-j", str(self.jobs)] if self.jobs else []), log)

    def prepare(self):
        self.preinit = self.work / "preinit"
        if not self.preinit.exists():
            shutil.copytree(self.tools["preinit"], self.preinit)
        mcu = self.t["mcu"]
        self.jcfg = jcfg(self.core / "def" / f"{mcu}.json", mcu, self.work / f"{mcu}.jcfg")
        self.config = self._cache()
        self.core_lib = self.install / "lib" / "lib_core.a"
        self.tc_core = self._toolchain("toolchain_core.cmake")
        self.tc = self._toolchain("toolchain.cmake", self.core_lib)

    def build_core(self):
        self._cmake("core", self.core, self.work / "core", self.tc_core, "install")

    def build_sdk(self):
        for name in ("sdk_bootstrap", "sdk"):
            self._cmake(name, self.sdk, self.work / name, self.tc, "install")

    def build_app(self, source, name="app", defines=()):
        build = self.work / name
        self._cmake(name, source, build, self.tc, extra=[f"-D{d}" for d in defines])
        found = sorted(build.rglob("*.hex"))
        if not found:
            raise BuildError(f"no hex file in {build}")
        return found[0], self.report_address(build)

    @staticmethod
    def report_address(build):
        """Address of hil_report, from the listing."""
        for path in build.rglob("*.lst"):
            found = re.search(r"^(0x[0-9A-F]+)\s+\[\d+\]\s+_hil_report$", path.read_text(errors="replace"), re.M)
            if found:
                return int(found.group(1), 16)
        raise BuildError(f"no address of hil_report in {build}")


class GccBuild(MikroCBuild):
    """The same steps with GCC for Arm."""
    CPU = {"M0": ["-mcpu=cortex-m0"], "M3": ["-mcpu=cortex-m3"], "M4": ["-mcpu=cortex-m4"], "M4DSP": ["-mcpu=cortex-m4"],
           "M4EF": ["-mcpu=cortex-m4", "-mfloat-abi=hard", "-mfpu=fpv4-sp-d16"],
           "M7": ["-mcpu=cortex-m7", "-mfloat-abi=hard", "-mfpu=fpv5-sp-d16"]}
    COMPATIBLE = ["-Wno-incompatible-pointer-types", "-Wno-int-conversion", "-Wno-implicit-function-declaration"]

    def __init__(self, target, tools, work, sdk):
        super().__init__(target, {**tools, "mikroc_cmake": tools["gcc_cmake"], "mikroe_cmake": tools["gcc_cmake"]}, work, sdk)
        # The generated core_header.h belongs to the core sources, so a linked copy is used.
        # The core looks for preinit four levels up, in the work folder.
        self.core = self.work / "core_source" / "ARM" / "gcc" / "core"
        shutil.rmtree(self.work / "core_source", ignore_errors=True)
        (self.core / "include").mkdir(parents=True)
        for item in Path(tools["core_gcc"]).iterdir():
            if item.name not in ("include", ".git"):
                (self.core / item.name).symlink_to(item)
        for item in (Path(tools["core_gcc"]) / "include").iterdir():
            (self.core / "include" / item.name).symlink_to(item)

    def _cache(self):
        path = super()._cache()
        text = path.read_text().replace('"mikrocarm"', '"gcc_arm_none_eabi"').replace('"MikroC"', '"GNU"')
        path.write_text(text)
        lines = ["#ifndef _CORE_HEADER_H_", "#define _CORE_HEADER_H_", "", '#include "delay_parameters.h"', ""]
        for reg in json.loads((self.core / "def" / f"{self.t['mcu']}.json").read_text())["config_registers"]:
            value = 0
            for field in reg.get("fields", []):
                value |= int(field.get("init") or "0", 16)
            lines += [f"#define ADDRESS_{reg['key']} (0x{reg['address']})", f"#define VALUE_{reg['key']} (0x{value:x})"]
        lines += [f"#define FOSC_KHZ_VALUE {int(float(self.t['clock_mhz']) * 1000)}", "", "#endif", ""]
        (self.core / "include" / "core_header.h").unlink(missing_ok=True)
        (self.core / "include" / "core_header.h").write_text("\n".join(lines))
        return path

    def _toolchain(self, name, core_lib=""):
        gcc = Path(self.tools["gcc"])
        # NECTO builds without optimization, which is too big for the smallest devices.
        size = ["-Os"] if self.t["flash"] <= 0x4000 else []
        cpu = " ".join(f'"{f}"' for f in ["-mthumb", *self.CPU[self.t["sdk_config"]["CORE_NAME"]], *size])
        modules = [self.tools["mikroc_cmake"], self.tools["mikroe_cmake"], self.core / "cmake", self.install / "lib" / "cmake"]
        text = f"""set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_VERSION 1)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
set(CMAKE_C_COMPILER "{gcc}" CACHE FILEPATH "" FORCE)
set(CMAKE_CXX_COMPILER "{gcc.with_name(gcc.name.replace('gcc', 'g++'))}" CACHE FILEPATH "" FORCE)
set(CMAKE_ASM_COMPILER "{gcc}" CACHE FILEPATH "" FORCE)
set(CMAKE_MODULE_PATH "{';'.join(map(str, modules))}" CACHE STRING "" FORCE)
set(CMAKE_PREFIX_PATH "{self.install}" CACHE STRING "" FORCE)
add_compile_definitions(PREINIT_SUPPORTED)
add_compile_options({cpu} {' '.join(f'"{f}"' for f in self.COMPATIBLE)} "-fms-extensions" "-ffunction-sections" "-fdata-sections" "-fno-common")
add_link_options({cpu} {'"--specs=nano.specs" ' if size else ''}"--specs=nosys.specs" "-Wl,-gc-sections,--print-memory-usage")
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
"""
        path = self.work / name
        path.write_text(text)
        return path

    def build_core(self):
        # The core installs this file from its build folder.
        shutil.rmtree(self.work / "core", ignore_errors=True)
        (self.work / "core").mkdir()
        shutil.copy(self.core / "include" / "core_header.h", self.work / "core" / "core_header.h")
        self._cmake("core", self.core, self.work / "core", self.tc_core, "install", clean=False)

    def build_app(self, source, name="app", defines=()):
        startup = next((self.work / "FileStartup").glob("*.*"))
        linker = next((self.work / "FileLinker").glob("*.ld"))
        if self.t.get("ram_main", self.t["ram"]) <= 0x1000:
            # The default reserve for heap and stack is most of this RAM. The test does not use the heap.
            text = re.sub(r"(_Min_Heap_Size\s*=\s*)\w+", r"\g<1>0", linker.read_text())
            linker = self.work / "small.ld"
            linker.write_text(re.sub(r"(_Min_Stack_Size\s*=\s*)\w+", r"\g<1>0x200", text))
        build = self.work / name
        self._cmake(name, source, build, self.tc, extra=[*[f"-D{d}" for d in defines], f"-DHIL_STARTUP={startup}", f"-DHIL_LINKER={linker}"])
        image = next(p for p in (build / "hil_firmware.elf", build / "hil_firmware") if p.exists())
        output = build / "hil_firmware.hex"
        gcc = Path(self.tools["gcc"])
        run([gcc.with_name(gcc.name.replace("gcc", "objcopy")), "-O", "ihex", image, output], self.log / f"{name}.log")
        names = subprocess.run([str(gcc.with_name(gcc.name.replace("gcc", "nm"))), str(image)], capture_output=True, text=True).stdout
        found = re.search(r"^([0-9a-f]+) \w hil_report$", names, re.M)
        if not found:
            raise BuildError(f"no address of hil_report in {image}")
        return output, int(found.group(1), 16)
