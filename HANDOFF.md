# Handoff: header-configured mikroSDK build (Phases 0–2)

State as of 2026-12-09. Read this first, then `sdk_restructure_analysis_report.md` (the plan) and `msdk/PHASE{0,1,2}_RESULTS.md` (what each phase did and found).

## Goal in one paragraph

Stop building mikroSDK with CMake at NECTO setup time. Instead, macros in headers configure the SDK, and the SDK is compiled together with the user project. NECTO writes `config/msdk_necto_config.h`, and the user can override values in `config/msdk_user_config.h`, which takes precedence. A generated per-MCU profile header and a per-board header replace the regex logic in `cmake/utils.cmake`, the per-module `CMakeLists.txt` files and the 831 `board.cmake` files. Everything must stay compatible with MISRA C:2012.

## Branches and PRs (stacked, all drafts)

| Phase | Branch | PR | Base | CI |
|---|---|---|---|---|
| Analysis report | (commit `6c42c9378`, part of the Phase 0 branch) | — | — | — |
| 0: spike (RA4M2, Clang) | `spike/phase0-header-config` | #882 | `feature/header-config` | passed |
| 1: infrastructure | `spike/phase1-infrastructure` | #883 | `spike/phase0-header-config` | passed |
| 2: profile + board generator | `spike/phase2-profile-generator` (commit `ba174056f`) | #884 | `spike/phase1-infrastructure` | `checks`, `misra`, `welcome` passed; **`equivalence` was still running at handoff** |

Each new phase gets its own branch off the previous one, and its PR targets the previous phase's branch.

## First things to do on the work PC

1. `git fetch && git checkout spike/phase2-profile-generator`
2. Check the result of the `equivalence` job on PR #884 (`gh pr checks 884`). It runs both CMake oracles on Ubuntu (90-minute timeout) and has never passed before. Locally it could not be run on Linux, so differences are possible there (path case, CMake version, line endings). If it fails, compare against `msdk/tools/profile_gen/check_rules.py` / `check_boards.py` output locally.
3. The gcc steps in the `checks` job passed, so `check_profiles` and `check_board_headers` also work with gcc.
4. Fix the machine-specific paths below for the work PC.

## Machine-specific paths (home PC values; adjust)

| What | Home PC path | Used by |
|---|---|---|
| NECTO database (open **read-only**) | `C:\Users\PC\Downloads\database_live\necto_db.db` | `export_devices.py --db`, `export_boards.py --db` (only when the database changes) |
| CMake (3.18+) | `C:/Users/PC/AppData/Local/MIKROE/NECTOStudio7/packages/CMake/bin/cmake.exe` | `oracle.py --cmake`, `board_oracle.py --cmake` |
| NECTO source (read only, never modify) | `c:\git\github\necto_studio\` | reference for how NECTO builds today |
| Python | use `python`, not `python3` (Windows) | all tools |

Only Clang was available on the home PC.

## How to run everything

```sh
python msdk/tools/profile_gen/export_devices.py --db <necto_db.db>           # only when the database changes
python msdk/tools/profile_gen/oracle.py --cmake <cmake> --out <scratch> -j 16
python msdk/tools/profile_gen/check_rules.py --oracle <scratch>/oracle.json --strict
python msdk/tools/profile_gen/generate_profiles.py [--check]
python msdk/tests/config/check_profiles.py --cc clang --cflags="-Wall -Wextra -Werror -Wundef"
python msdk/tools/profile_gen/export_boards.py --db <necto_db.db>            # only when the database changes
python msdk/tools/profile_gen/board_oracle.py --cmake <cmake> --out <scratch> -j 16
python msdk/tools/profile_gen/check_boards.py --oracle <scratch>/board_oracle.json
python msdk/tools/profile_gen/generate_boards.py [--check]
python msdk/tests/config/check_board_headers.py --cc clang --cflags="-Wall -Wextra -Werror -Wundef"
python msdk/tools/gen_contract.py [--check]                                  # after editing msdk/contract/contract.json
python msdk/tests/config/run_config_tests.py
```

## Where Phase 2 left things

- **Rules port** (`msdk/tools/profile_gen/rules/`): every in-scope architecture is ported (ARM vendors, RISC-V, AVR, PIC32, PIC18, dsPIC/PIC24, plus boards in `rules/board.py`). It matches CMake exactly for 4,743 device+package entries and 6,520 board+device inputs, including CMake quirks that were reproduced on purpose (literal `{n}` in regexes, `PIC18"xx"`, empty-argument errors). See findings 1–20 in `msdk/PHASE2_RESULTS.md` before "fixing" anything that looks odd in the rules.
- **Generated, committed output:** 4,742 profiles in `msdk/profiles/` and 860 board headers in `msdk/boards/`, each with an `index.json`. Do not edit them by hand; change the rules or generators and regenerate.
- **Verified:** port = CMake; all profiles pass the config chain; 9,043 board+device pairs resolve to existing files (2,247 that CMake cannot build stop with `#error`); config tests 28/28; Phase 0 RA4M2 still 12/12 preprocessed-identical.
- **Not converted yet:** SDK sources themselves. Only the Phase 0 slice (Renesas RA4M2: core, GPIO, UART, ring buffer) uses the new model.

## Next work: Phase 3 (targets/ layer), per the plan

Add `#if` guards to every `.c` file, dispatcher headers, and a `msdk/manifest/<arch>_<vendor>.json` per target (only `arm_renesas.json` exists). Order: ARM STM32 → other ARM vendors → PIC32 → dsPIC/PIC24 → PIC18 → AVR → RISC-V → RX. Estimate 8–11 engineer-weeks. Items already flagged for Phase 3:
- move sources to `MSDK_WEAK` (92 conflicting `#define __weak` lines under `targets/`, Phase 1 finding 2);
- fill the `"legacy": null` entries in the contract as each target is converted (Phase 1 finding 6);
- check whether `#pragma optimize` in PIC18 UART is for XC8 or mikroC (Phase 1 finding 4).

## Decisions waiting for you

None of these is decided yet. Where the code had to pick something to keep going, the current placeholder is noted.

### From the analysis report (section 7)

1. **Third-party libraries** (LVGL, TinyUSB, CycloneTCP, FatFs): optional groups in the file list that NECTO adds when `MSDK_CFG_USE_*` is on (recommended), or a guarded wrapper `.c` per library. *Placeholder: none yet; needed by Phase 5.*
2. **Module enable defaults:** every module off by default and NECTO enables them from the Library Manager (recommended, for code size), or everything supported on. *Placeholder: off (`MSDK_CFG_USE_* = 0` in `msdk_defaults.h`).*
3. **Repo size:** commit the generated headers, or generate them at SDK release time. Now measured: profiles 29.5 MB uncompressed (≈0.5 MB compressed), boards 2.8 MB. *Placeholder: committed.*
4. **File-list format:** JSON (recommended) or a static `.cmake` include. *Placeholder: JSON (`msdk/manifest/schema.json`).*
5. **FLATTEN_ME:** keep as `MSDK_CFG_FLATTEN_LEVEL`, or remove in this major release. *Placeholder: kept.*
6. **mikroC fallback:** if mikroC can't do computed `#include`, NECTO adds the single per-MCU folder to the include path instead. Acceptable for the mikroC iteration?

### From Phase 0

7. **`ring_buf8_pop()` assert:** it has never been compiled for any vendor (the `#if ( vendor != renesas )` compared undefined macros). Should it exist, and for which targets? *Placeholder: `MSDK_CFG_RING_ASSERT` default 0, i.e. today's behaviour.*
8. **`R7FA4M2AD3CFP` redefinition** (Phase 0 finding 4): MikroC.Core's `core_header.h` defines it empty, the legacy section defines it as 1. Fix in MikroC.Core (out of scope here, other team) or drop it from the profile's legacy section?

### From Phase 2

9. **Shields for 102 boards:** their `board.cmake` needs a shield but the database has no `_MSDK_SHIELD_`, so today's CMake fails for every device on them. The board headers take it from a new `MSDK_CFG_SHIELD_HEADER`. Where should NECTO get the shield value from?
10. **Generic board fallback:** CMake's fallback to `board_generic` never actually runs (empty values make CMake error out). Should a card or DIP board with no matching device fall back to the generic board, or keep stopping with `#error`? (Phase 2 finding 17; due by Phase 4.)
11. **TIVA `__cortex_m4__`:** the legacy map now defines it on TIVA, which CMake never did, so `platform/trace` behaves differently there. Accept, or exclude TIVA in the legacy map?
12. **SiBRAIN STM32L4R5ZI card, 100/TQFP package:** no STM32 package config exists, so it is skipped (listed in `msdk/profiles/index.json`). Fix the database entry, or leave it skipped?

### Other PRs

13. When to turn the drafts (#882, #883, #884) into ready-for-review, and whether to merge them into `feature/header-config` one by one or as a stack.

## Rules for working on this

- Never modify the NECTO repo; reading it is fine.
- Open the database read-only.
- Ask rather than assume on important decisions.
- MikroC.Core (mcu.h, delays.h, startup, linker scripts, compiler flags) and the mikroC compiler are out of scope.
- Commit, push or open PRs only when explicitly asked. Commits end with `Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>`; PR bodies end with `🤖 Generated with [Claude Code](https://claude.com/claude-code)`.
- Never commit `sdk_restructure_analysis_prompt.md` (it stays local, untracked).
- On Windows, heredoc-based Python edits broke on escapes and CRLF; use a proper editor/Edit tool for multi-line source changes.
