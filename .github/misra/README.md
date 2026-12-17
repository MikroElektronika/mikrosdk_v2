# MISRA C:2012 check

Pull requests that change C code are checked against MISRA C:2012 (cppcheck 2.16 with its free MISRA
add-on, Amendments 1 and 2). The bot posts one comment with a checkbox per finding on the lines the PR
changed. To have findings fixed, tick them and comment `/apply-misra`. Our local PC fixes them, builds
the result and opens a separate PR (`misra-fix/<your-branch>`) into your branch. Review it and merge it
like any other PR. Merging re-runs the check.

| Comment | Effect |
| --- | --- |
| `/apply-misra` | fix the ticked findings |
| `/apply-misra F-002 F-007` | fix these findings (plus any ticked ones) |
| `/apply-misra all` | fix every finding of the checklist |

Only people with write access can use the command, and only on branches of this repository (not forks).
If you push while a checklist is open, wait for the new check before ticking again. A fix for an
outdated commit is refused.

## Files

| File | Used for |
| --- | --- |
| [misraCheck.yaml](../workflows/misraCheck.yaml) | the check on every PR (and a manual full scan from the Actions tab) |
| [misraApply.yaml](../workflows/misraApply.yaml) | `/apply-misra`: hands the ticked findings to the PC |
| `exclude.txt` | paths that are not checked (third-party code, targets not in phase 1) |
| `defines.txt` | defines a real build would provide |
| `prefer.txt` | which MCU family's header copy to use when several exist |
| `suppressions.txt` | approved deviations only: every Advisory rule, repository-wide, each tagged `# DEV-nnn` |
| [deviations.md](deviations.md) | deviation record: id, rule, scope, reason, approver, date for every `DEV-nnn` |
