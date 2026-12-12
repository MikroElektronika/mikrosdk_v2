"""Python port of the SDK's CMake target rules (targets/ and cmake/utils.cmake).

evaluate(entry) returns, for one devices.json entry, the same structure the
CMake oracle records, built from the ported rules instead of CMake.
Vendors not ported yet raise NotImplementedError.
"""

from . import avr, dspic, pic18, pic32, riscv, rx
from . import arm, arm_nxp, arm_renesas, arm_sam, arm_simple, arm_stm32, arm_tiva, arm_toshiba
from .base import Build, Device, adc_resolution, errata_check, find_chip_architecture

ARCH_ROOT_GENERATED = {
    # Files targets/CMakeLists.txt (flatten_code_level_selection) and the
    # architecture folders generate with configure_file.
    'arm': ['targets/arm/mikroe/common/include/flatten_me.h'],
    'pic_16bit': ['targets/pic_16bit/mikroe/common/include/flatten_me.h',
                  'targets/pic_16bit/mikroe/core/include/hal_ll_core_macros.h'],
}

# Architectures whose targets/<arch>/mikroe/CMakeLists.txt is ported as a whole.
ARCHES = {
    'avr_8bit': avr.build,
    'pic_32bit': pic32.build,
    'pic_8bit': pic18.build,
    'pic_16bit': dspic.build,
    'riscv': riscv.build,
    'rx': rx.build,
}

VENDORS = {
    ('arm', 'renesas'): arm_renesas.build,
    ("arm", "stm32"): arm_stm32.build,
    ("arm", "nxp"): arm_nxp.build,
    ("arm", "tiva"): arm_tiva.build,
    ("arm", "sam"): arm_sam.build,
    ("arm", "toshiba"): arm_toshiba.build,
    ("arm", "nuvoton"): arm_simple.nuvoton,
    ("arm", "adi"): arm_simple.adi,
}


def evaluate(entry):
    dev = Device(entry)
    b = Build()
    b.gdefs.extend(errata_check(dev))
    arch = find_chip_architecture(dev)
    if arch == 'arm':
        vendor = arm.vendor_id(dev)
        arm.common(dev, b)
        arm.core(dev, b)
        fn = VENDORS.get((arch, vendor))
        if fn is None:
            raise NotImplementedError(f'{arch}/{vendor} is not ported yet')
        fn(dev, b)
    elif arch in ARCHES:
        ARCHES[arch](dev, b)
    else:
        raise NotImplementedError(f'{arch} is not ported yet')
    b.configured.extend(ARCH_ROOT_GENERATED.get(arch, [f'targets/{arch}/mikroe/common/include/flatten_me.h']))
    return b.result()
