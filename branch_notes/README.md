# Branch notes: delete this folder before merging

**Temporary.** This folder holds the working notes of the header-configuration
work on `feature/header-config-2.21.2`. Delete it before merging this branch
into any other branch. The `checks` job of `msdkChecks.yaml` fails a pull
request into `master` while the folder exists.

| File | What it is |
|---|---|
| `analysis_prompt.md` | The request that started the work: a feasibility analysis and a plan |
| `plan.md` | The plan that answered it, as approved at the start. Not kept up to date; `HANDOFF.md` has the current state |
| `HANDOFF.md` | Where the work is, the decisions made and still open, and how to run the full checks. Read it first |
| `PHASE0_RESULTS.md` … `PHASE6_RESULTS.md` | What each phase did, how it was verified, and what it found (findings are numbered across phases) |

## Before deleting

1. Move what should stay into documentation that stays, for example
   `msdk/README.md`, `msdk/MIGRATION.md` or the release notes: the breaking
   changes, the findings that are not fixed, and what NECTO must do.
2. Find the files that still point here, and fix or remove those references:

   ```sh
   git grep -n "branch_notes\|PHASE[0-9]_RESULTS\|HANDOFF" -- ':!branch_notes'
   ```

3. Remove the folder and the CI step that guards it ("Branch notes are removed"
   in `.github/workflows/msdkChecks.yaml`):

   ```sh
   git rm -r branch_notes
   ```

Some tools are marked TRANSITIONAL in their docstrings (they compare with
today's CMake build). They go when the CMake build goes, not with this folder.
