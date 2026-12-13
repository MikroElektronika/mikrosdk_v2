> **Temporary, to be deleted with `branch_notes/` before merging.** The request that started the work, kept for reference. `plan.md` is the answer.

# Task: Feasibility analysis and plan, no implementation

Analyze a proposed change to how NECTO Studio uses mikroSDK, then give me an
overview, the trade-offs and an implementation plan so I can decide whether
and how to go ahead.

**Do not modify any files in either repository.** This is analysis only.
Notes and scratch files go in the scratchpad directory.

## Context

**Repositories**
- mikroSDK: the current working directory (`c:\git\github\mikrosdk_v2`)
- NECTO Studio: `c:\git\github\necto_studio\` (read-only reference; another
  team owns changes there)

**Database**
- NECTO's MCU/board database (already downloaded and extracted):
  `C:\Users\PC\Downloads\database_live\necto_db.db`
- Open it read-only. Do not modify it. Query it to understand which values
  NECTO passes to CMake.
- It is a SQLite database. The `sqlite3` command-line tool is not installed.
  Query it with Python (`python`, 3.12) and its built-in `sqlite3` module,
  opened read-only:
  `sqlite3.connect("file:C:/Users/PC/Downloads/database_live/necto_db.db?mode=ro", uri=True)`.
  Use `python`, not `python3`; `python3` points to the Microsoft Store shortcut.

**Current flow**
1. When the user creates a setup/configuration, NECTO runs CMake on mikroSDK.
   It passes variables taken from the database and from NECTO itself (MCU,
   compiler, board, and so on).
2. CMake generates headers and other files from templates
   (`configure_file`, generated defines, and so on). The SDK is not plain
   source: some of it only exists after CMake runs.
3. mikroSDK is built into prebuilt libraries/archives, and the user's project
   links against them.

## Proposed approach

1. Remove the SDK build step from configuration creation. The NECTO team will
   make that change; we only change the SDK.
2. Add a single main header that every user project includes.
3. That header uses `#if`/`#ifdef` to select which SDK headers to include and
   which configuration macros to set. The selection comes from configuration
   macros (see "Where the configuration macros come from"), not from CMake
   `-D` flags or generated headers.
4. The SDK is then compiled together with the user's project instead of being
   linked as a prebuilt library.
5. MISRA C:2012 compliance is planned for later, so the design must not block
   it. Pay particular attention to preprocessor-heavy patterns (Rules 20.x,
   Dir 4.x, 21.1/21.2 reserved identifiers, 20.9 undefined macros in `#if`,
   20.5 `#undef`).

## Decisions already made

1. **Compiler scope:** every compiler the SDK supports except mikroC. mikroC
   will be added in a later iteration. The design must not rule it out: flag
   anything that would be hard to add for mikroC later, but don't design
   around it now.
2. **Where the configuration macros come from:**
   - NECTO generates the required macros automatically from the selected
     setup/configuration (MCU, board, compiler, and so on).
   - Users can write or edit macros in a separate custom section. Any macro
     defined there takes precedence over the NECTO-generated value.
   - The SDK side defines the contract: which macros exist, which are
     required or optional, their valid values, defaults, and how precedence
     is enforced. Propose that contract, including the file layout (for
     example, a generated config header plus a user config header) and the
     include order.
   - Make the precedence mechanism MISRA-friendly. For example, prefer
     `#ifndef` guards with user-first include order over `#undef`/redefine
     (Rule 20.5). Detect invalid or conflicting combinations at compile time
     with `#error`.
3. **Backward compatibility:** none. This is a major release. Existing
   projects, APIs and file layouts may break where that gives a cleaner
   design. List the breaking changes so they can be documented.

## What to investigate

1. **What CMake does today**: list everything CMake contributes: generated
   headers, generated defines, per-MCU/per-compiler source selection, linker
   scripts, startup files and assembly, compiler flags, and third-party or
   precompiled pieces. For each item, say whether a header plus macros can
   replace it, and how.
2. **Source files, not just headers**: including headers does not compile the
   SDK's `.c` files. Work out how those sources would get built with the user's
   project. Options include a unity build (`#include`-ing `.c` files), the
   project build system adding sources, or something else. Give the pros, cons
   and MISRA impact of each.
3. **Scale**: how many MCUs, compilers and boards are supported, and is a
   hand-written `#if` tree maintainable at that scale? Or should the header
   itself be generated offline from the database?
4. **Compilers and toolchains**: list every supported compiler in scope (all
   except mikroC) and any differences that affect this approach (preprocessor
   limits, linker behavior, dead-code elimination, handling of assembly and
   startup files).
5. **NECTO's side**: what NECTO passes in today, and what it would have to
   generate under the new configuration contract. Only describe this; do not
   edit NECTO.
6. **Side effects**: build time, code size, incremental builds, debugging,
   and CI/testing in this repo.

## Deliverable

A report with:
1. A short summary of the current architecture, with key file references.
2. A feasibility verdict and the main risks.
3. One to three concrete design options, each with a sketch: what the main
   header looks like, what the NECTO-generated and user-custom config sections
   look like, the precedence mechanism, and how sources are compiled. Give the
   trade-offs and a recommendation.
4. The proposed configuration-macro contract: names, required or optional,
   defaults, validation.
5. A list of breaking changes from the current SDK.
6. A phased implementation plan with rough effort per phase. Note anything
   deferred for the mikroC iteration.
7. A list of open decisions for me.

## Rules for uncertainty

If you hit a significant design decision or an ambiguity not covered by
"Decisions already made", do not assume. Stop and ask me with concrete
options. Examples: whether a unity build is acceptable, whether the main
header should be generated offline from the database or maintained by hand.
Clearly mark any inference you couldn't verify in the code.
