#!/bin/sh
# Double click or run without arguments. See README.md.
cd "$(dirname "$0")" && python3 run.py "$@"
status=$?
[ -t 0 ] && [ -z "$HIL_NO_WAIT" ] && { printf 'Press Enter to close. '; read -r _; }
exit $status
