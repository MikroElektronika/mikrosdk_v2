# Phase 1 results: infrastructure

Phase 1 turns the Phase 0 spike's hand-written headers into infrastructure that covers every target and is checked in CI. No SDK target beyond the Phase 0 slice (Renesas RA4M2: core, GPIO, UART, ring buffer) is converted yet; that is Phase 3.

## What was added

| Item | Where |
|---|---|
| Contract for all 7 architectures, 14 HAL_LL vendor targets, 19 cores, 11 modules, 3 options, with legacy names | `msdk/contract/contract.json` |
| Generator for `msdk_defaults.h`, `msdk_config_check.h`, `msdk_legacy_map.h`, `mikrosdk.h`; `--check` for CI | `msdk/tools/gen_contract.py` |
| New checks: vendor and core must belong to the architecture; exactly one vendor and one core | `msdk_config_check.h` (generated) |
| `MSDK_MCU_HAS_FPU`; all `MSDK_IMPL_*` variants | `msdk_defaults.h` (generated) |
| `MSDK_WEAK`, `MSDK_NOP()` | `msdk/include/msdk_compiler.h` |
| Compiler guard on the 11 mikroC-only pragmas in 8 files | `api/gl`, `targets/avr_8bit`, `targets/pic_8bit`, `targets/pic_32bit` |
| Manifest JSON Schema and validator | `msdk/manifest/schema.json`, `msdk/tools/check_manifests.py` |
| 28 host tests of the configuration chain | `msdk/tests/config/run_config_tests.py` |
| CI workflow | `.github/workflows/msdkChecks.yaml` |

## Verification

- **Phase 0 equivalence still holds** after regenerating the headers: all 12 shared translation units preprocess identically to the CMake reference build (declaration order only), and the `-Os` image is unchanged at 9446 / 375 / 1516 bytes (text / data / bss).
- **Config tests:** 28 of 28 pass with Clang (`--target=arm-none-eabi -Wall -Wextra -Werror -Wundef`). The runner was also checked to report a false expectation and a missing expected error as failures.
- **Manifest validator:** passes on `arm_renesas.json`. A deliberately broken copy (wrong include order, missing `"."`, wrong letter case in a path, unguarded source, unknown key) reports every problem, both in the validator and in the JSON Schema.
- **`MSDK_NOP()`** produces a real `nop` with Clang ARM, XC32, XC16 and XC8. **`MSDK_WEAK`** produces a weak symbol on Clang ARM, XC32 and XC16; a strong override links on XC16.

## Findings

1. **XC8 ignores the weak attribute.** It accepts `__attribute__((weak))` without a warning, but a second, strong definition fails with error 237 ("function redefined"). `MSDK_WEAK` is therefore empty on XC8, so the limitation is visible. Today's SDK has the same behaviour, because `__weak` is empty on every non-mikroC compiler.
2. **`__weak` has conflicting definitions: 92 `#define __weak` lines under `targets/`.** `common_macros.h` defines it as empty for every compiler except mikroC, while several pin-map headers define it as the weak attribute. Which definition wins depends on include order. This is a latent bug; it is resolved when sources move to `MSDK_WEAK` (Phase 3).
3. **`hal/lib/src/lib_hal_uart/hal_uart.c` contains `#define volatile`** (under `__XC8__`). This redefines a keyword, which MISRA C:2012 Rule 20.4 forbids. Recorded only; not changed.
4. **`#pragma optimize` in PIC18 UART** may be for XC8 rather than mikroC, so it was left unguarded. To be checked when PIC18 is converted.
5. **Interrupt decoration differs per architecture** (PIC32 `__ISR`, dsPIC `auto_psv`, PIC18 `__interrupt()`, ARM `interrupt("IRQ")`), not per compiler. It stays in each architecture's `hal_ll_core_defines.h`, and `msdk_compiler.h` does not abstract it.
6. **Legacy names not mapped yet** (`"legacy": null` in the contract): GIGADEVICE, PIC18, DSPIC, PIC32, AVR and RENESAS_RX vendors, and the non-ARM cores plus CM55. Each is filled in when its target is converted.
