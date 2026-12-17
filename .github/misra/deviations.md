# MISRA C:2012 deviation record - mikroSDK v2

Follows the MISRA Compliance:2020 process: an Advisory rule may be disapplied and a Required rule
deviated only with a written reason, scope and approver. The matching suppression lines live in
[`suppressions.txt`](suppressions.txt), each tagged with its deviation id (`# DEV-nnn`). Single-line
deviations in the code use `// cppcheck-suppress <id>` with a comment naming the deviation id.

## Decision

On 2026-12-09 Strahinja Jaćimović, Esma Nikšić, Ivan Ruzavin agreed:

- **Every MISRA C:2012 Advisory rule is disapplied for the whole repository.** Each one is
  suppressed repository-wide in `suppressions.txt`, so it is not reported for existing or new code.
  New code should still follow them where it is easy (for example explicit parentheses, Rule 12.1).
- **Mandatory and Required rules are not suppressed.** Their findings are fixed. A Required rule
  can only be deviated with its own row below, approved in a reviewed PR. Mandatory rules can
  never be deviated.
- **A deviation never covers a real defect.** Anything cppcheck reports as a likely bug
  (uninitialised variables, missing `va_end`, out-of-bounds access, ...) is fixed.

## Scope and adopted code

| Path | Owner | In scope | Status |
| --- | --- | --- | --- |
| everything not listed below | MikroE | yes | analysed |
| `targets/avr_8bit/`, `targets/pic_8bit/`, `targets/pic_16bit/`, `targets/pic_32bit/`, `targets/riscv/` | MikroE | yes, phase 2 | excluded in phase 1 (GCC / ARM first) |
| `tests/` (except `tests/lvgl/`) | MikroE | test code | analysed; not part of a compliance claim |
| `thirdparty/`, `CMSIS/` (any depth) | vendors (LVGL, CycloneTCP, TinyUSB, ST, Arm, ...) | no, adopted code | not analysed; vendor MISRA statements apply where published |
| `middleware/filesystem/fat/FatFs/`, `tests/lvgl/` | ChaN, LVGL | no, adopted code | not analysed |

## Deviations

Findings: number of files / findings in the MISRA report of master @723aa05 (2026-11-17), in the
paths the CI checks. That scan reported only one rule per line, so the real numbers are higher.

| Id | Rule | Category | Scope | Reason | Findings | Approved by | Date |
| --- | --- | --- | --- | --- | --- | --- | --- |
| DEV-001 | 1.2: Language extensions should not be used | Advisory | whole repository | Compiler extensions (attributes, inline asm, interrupt and section keywords) are needed for startup code, interrupts and register access. | 0 / 0 | Strahinja Jaćimović, Esma Nikšić, Ivan Ruzavin | 2026-12-09 |
| DEV-002 | 2.3: A project should not contain unused type declarations | Advisory | whole repository | Public types are declared for application code, which the analysis does not see. | 274 / 461 | Strahinja Jaćimović, Esma Nikšić, Ivan Ruzavin | 2026-12-09 |
| DEV-003 | 2.4: A project should not contain unused tag declarations | Advisory | whole repository | Tags on public typedefs are part of the API and harmless; removing them is churn without a safety gain. | 176 / 276 | Strahinja Jaćimović, Esma Nikšić, Ivan Ruzavin | 2026-12-09 |
| DEV-004 | 2.5: A project should not contain unused macro definitions | Advisory | whole repository | Register, pin-name and public API headers define more than any one MCU or file uses; applications use the rest. Includes the public sentinels HAL_MODULE_ERROR, HAL_CHANNEL_ERROR, HAL_PIN_NC, HAL_PORT_NC. | 378 / 8594 | Strahinja Jaćimović, Esma Nikšić, Ivan Ruzavin | 2026-12-09 |
| DEV-005 | 2.6: A function should not contain unused label declarations | Advisory | whole repository | Advisory; unused labels have no runtime effect. | 0 / 0 | Strahinja Jaćimović, Esma Nikšić, Ivan Ruzavin | 2026-12-09 |
| DEV-006 | 2.7: There should be no unused parameters in functions | Advisory | whole repository | Functions implement common HAL/DRV signatures and callbacks; some targets do not need every parameter. | 47 / 75 | Strahinja Jaćimović, Esma Nikšić, Ivan Ruzavin | 2026-12-09 |
| DEV-007 | 4.2: Trigraphs should not be used | Advisory | whole repository | Advisory; GCC/Clang do not enable trigraphs by default. | 0 / 0 | Strahinja Jaćimović, Esma Nikšić, Ivan Ruzavin | 2026-12-09 |
| DEV-008 | 5.9: Identifiers that define objects or functions with internal linkage should be unique | Advisory | whole repository | Generated per-target implementations reuse the same static helper names in separate files by design. | 0 / 0 | Strahinja Jaćimović, Esma Nikšić, Ivan Ruzavin | 2026-12-09 |
| DEV-009 | 8.7: Functions and objects should not be defined with external linkage if they are referenced in only one translation unit | Advisory | whole repository | Public API functions are called by applications, not by the SDK itself; they must keep external linkage. | 315 / 2521 | Strahinja Jaćimović, Esma Nikšić, Ivan Ruzavin | 2026-12-09 |
| DEV-010 | 8.9: An object should be defined at block scope if its identifier only appears in a single function | Advisory | whole repository | File-scope lookup tables and state are kept at file scope for clarity and to avoid stack use on small MCUs. | 97 / 275 | Strahinja Jaćimović, Esma Nikšić, Ivan Ruzavin | 2026-12-09 |
| DEV-011 | 8.11: When an array with external linkage is declared, its size should be explicitly specified | Advisory | whole repository | Advisory; arrays sized by their initialiser in the defining file. | 0 / 0 | Strahinja Jaćimović, Esma Nikšić, Ivan Ruzavin | 2026-12-09 |
| DEV-012 | 8.13: A pointer should point to a const-qualified type whenever possible | Advisory | whole repository | Public signatures are fixed by the API and callback types; changing them breaks user code. | 0 / 0 | Strahinja Jaćimović, Esma Nikšić, Ivan Ruzavin | 2026-12-09 |
| DEV-013 | 10.5: The value of an expression should not be cast to an inappropriate essential type | Advisory | whole repository | Casts between bool/enum and integer types where the hardware or API requires it. | 0 / 0 | Strahinja Jaćimović, Esma Nikšić, Ivan Ruzavin | 2026-12-09 |
| DEV-014 | 11.4: A conversion should not be performed between a pointer to object and an integer type | Advisory | whole repository | Memory-mapped register access needs integer-to-pointer conversions. | 233 / 3257 | Strahinja Jaćimović, Esma Nikšić, Ivan Ruzavin | 2026-12-09 |
| DEV-015 | 11.5: A conversion should not be performed from pointer to void into pointer to object | Advisory | whole repository | void * buffers and handles are converted back to their real type at the API boundary; uint8_t * conversions cannot misalign. | 7 / 25 | Strahinja Jaćimović, Esma Nikšić, Ivan Ruzavin | 2026-12-09 |
| DEV-016 | 12.1: The precedence of operators within expressions should be made explicit | Advisory | whole repository | Advisory readability rule; existing expressions are correct C. New code should still add parentheses. | 140 / 505 | Strahinja Jaćimović, Esma Nikšić, Ivan Ruzavin | 2026-12-09 |
| DEV-017 | 12.3: The comma operator should not be used | Advisory | whole repository | Advisory readability rule; cppcheck also reports several declarators in one declaration. | 55 / 126 | Strahinja Jaćimović, Esma Nikšić, Ivan Ruzavin | 2026-12-09 |
| DEV-018 | 12.4: Evaluation of constant expressions should not lead to unsigned integer wrap-around | Advisory | whole repository | Register masks and sentinels such as ~0U rely on defined unsigned wrap-around. | 0 / 0 | Strahinja Jaćimović, Esma Nikšić, Ivan Ruzavin | 2026-12-09 |
| DEV-019 | 13.3: A full expression containing an increment (++) or decrement (--) operator should have no other potential side effects | Advisory | whole repository | Idioms like buf[i++] = x are well defined and common in buffer handling. | 32 / 180 | Strahinja Jaćimović, Esma Nikšić, Ivan Ruzavin | 2026-12-09 |
| DEV-020 | 13.4: The result of an assignment operator should not be used | Advisory | whole repository | Advisory readability rule; existing uses are deliberate. | 150 / 185 | Strahinja Jaćimović, Esma Nikšić, Ivan Ruzavin | 2026-12-09 |
| DEV-021 | 15.1: The goto statement should not be used | Advisory | whole repository | Advisory; the few uses are local error-exit or state-machine jumps. | 1 / 2 | Strahinja Jaćimović, Esma Nikšić, Ivan Ruzavin | 2026-12-09 |
| DEV-022 | 15.4: There should be no more than one break or goto statement used to terminate any iteration statement | Advisory | whole repository | Parsing loops exit on several conditions; flag variables would make them harder to read. | 2 / 2 | Strahinja Jaćimović, Esma Nikšić, Ivan Ruzavin | 2026-12-09 |
| DEV-023 | 15.5: A function should have a single point of exit at the end | Advisory | whole repository | Guard-clause style: functions return early on invalid parameters or errors. | 318 / 3714 | Strahinja Jaćimović, Esma Nikšić, Ivan Ruzavin | 2026-12-09 |
| DEV-024 | 17.5: The function argument corresponding to a parameter declared to have an array type shall have an appropriate number of elements | Advisory | whole repository | Advisory; array parameters are passed with an explicit length. | 0 / 0 | Strahinja Jaćimović, Esma Nikšić, Ivan Ruzavin | 2026-12-09 |
| DEV-025 | 17.8: A function parameter should not be modified | Advisory | whole repository | Parameters are used as local working copies (counters, pointers); this is well defined in C. | 30 / 165 | Strahinja Jaćimović, Esma Nikšić, Ivan Ruzavin | 2026-12-09 |
| DEV-026 | 18.4: The +, -, += and -= operators should not be applied to an expression of pointer type | Advisory | whole repository | Pointer arithmetic over buffers and register blocks is needed in drivers. | 21 / 197 | Strahinja Jaćimović, Esma Nikšić, Ivan Ruzavin | 2026-12-09 |
| DEV-027 | 18.5: Declarations should contain no more than two levels of pointer nesting | Advisory | whole repository | Advisory; the few cases are API out-parameters. | 0 / 0 | Strahinja Jaćimović, Esma Nikšić, Ivan Ruzavin | 2026-12-09 |
| DEV-028 | 19.2: The union keyword should not be used | Advisory | whole repository | Unions give register and float-bit views of the same storage; the layout is fixed by the target and compiler. | 11 / 29 | Strahinja Jaćimović, Esma Nikšić, Ivan Ruzavin | 2026-12-09 |
| DEV-029 | 20.1: #include directives should only be preceded by preprocessor directives or comments | Advisory | whole repository | Conditional and generated headers include after configuration code by design. | 0 / 0 | Strahinja Jaćimović, Esma Nikšić, Ivan Ruzavin | 2026-12-09 |
| DEV-030 | 20.5: #undef should not be used | Advisory | whole repository | Used to redefine configuration and register macros per target. | 3 / 3 | Strahinja Jaćimović, Esma Nikšić, Ivan Ruzavin | 2026-12-09 |
| DEV-031 | 20.10: The # and ## preprocessor operators should not be used | Advisory | whole repository | # and ## build prefixed API names and strings (for example DRV_TO_HAL_PREFIXED); one operator per macro. | 8 / 15 | Strahinja Jaćimović, Esma Nikšić, Ivan Ruzavin | 2026-12-09 |
| DEV-032 | 21.12: The exception handling features of <fenv.h> should not be used | Advisory | whole repository | Advisory; <fenv.h> is not used in the SDK. | 0 / 0 | Strahinja Jaćimović, Esma Nikšić, Ivan Ruzavin | 2026-12-09 |
