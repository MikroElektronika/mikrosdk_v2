"""Normalised per-MCU facts: what a profile must encode.

Both sides of the equivalence test produce this form:
  - oracle_facts(): from what today's CMake build chose (oracle.py output);
  - rules.py:       from the Python port of the CMake rules.

Facts (all lists sorted, so two fact sets compare with ==):
  arch        targets/<arch>/ folder, e.g. "arm"
  vendor      targets/<arch>/mikroe/<vendor>/ folder, e.g. "renesas"
  libs        HAL_LL libraries built, e.g. ["lib_hal_ll_adc", ...]
  sources     every source of those libraries, relative to the SDK root
  pin_maps    pin-map include folders chosen per module
  mcu_dirs    per-MCU include folders (mcu_definitions, mcu_reg_addresses, PPS connection defs, ...)
  defs        every -D definition of the HAL_LL libraries, "NAME" or "NAME=VALUE"
  gdefs       global definitions (add_compile_definitions, e.g. errata)
  generated   files CMake would generate into the SDK tree (configure_file)
  core_macros the '#define' lines of the generated dsPIC hal_ll_core_macros.h
"""

import re

TARGET_RE = re.compile(r'^targets/([^/]+)/mikroe/([^/]+)/')
PIN_MAP_RE = re.compile(r'_pin_map(/|$)')
NON_VENDOR = {'common', 'core', 'errata'}

# Definitions every CMake library got that say nothing about the MCU.
IGNORED_DEFS = {'PARENT_SCOPE'}


def oracle_facts(entry):
    """Facts from one oracle.json entry (which must have ok == True)."""
    arch = vendor = None
    sources, pin_maps, mcu_dirs, defs = set(), set(), set(), set()
    libs = []
    for name, lib in entry['libs'].items():
        if not name.startswith('lib_hal_ll'):
            continue
        libs.append(name)
        for s in lib['sources']:
            sources.add(s)
            m = TARGET_RE.match(s)
            if m and m.group(2) not in NON_VENDOR:
                arch, vendor = m.group(1), m.group(2)
        for inc in lib['incs']:
            if PIN_MAP_RE.search(inc):
                pin_maps.add(inc)
            elif '/mcu_definitions/' in inc or '/mcu_reg_addresses/' in inc or \
                    re.search(r'/(can|dma|rtc|errata)_definitions/|/hal_ll_pps_connection_defs/', inc):
                mcu_dirs.add(inc)
        defs.update(d for d in lib['defs'] if d not in IGNORED_DEFS)
    if arch is None:
        for name, lib in entry['libs'].items():
            for inc in lib['incs']:
                m = TARGET_RE.match(inc)
                if m and m.group(2) not in NON_VENDOR:
                    arch, vendor = m.group(1), m.group(2)
    return {
        'arch': arch,
        'vendor': vendor,
        'libs': sorted(libs),
        'sources': sorted(sources),
        'pin_maps': sorted(pin_maps),
        'mcu_dirs': sorted(mcu_dirs),
        'defs': sorted(defs),
        'gdefs': sorted(set(entry['gdefs'])),
        # Only files generated into the SDK tree; install-time stubs go to the build folder.
        'generated': sorted({g for g in entry['configured'] if not re.match(r'^([A-Za-z]:)?/', g)}),
        # Lines of the generated dsPIC core/include/hal_ll_core_macros.h, in order.
        'core_macros': list(entry.get('core_macros', [])),
    }
