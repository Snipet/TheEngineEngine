#!/usr/bin/env bash
# tests/shell/hold-wm.sh SECONDS <command> [arguments...]: runs a command, inside scripts/xvfb-run.sh, with the display's
# window manager (openbox) held: stopped for SECONDS, let run a moment, and again, until the command ends. Whatever the
# command asks of its window (a size, a place) is then answered late, every time and not once in some hundreds of runs, as
# a busy machine answers it. Exits as the command does.
set -euo pipefail
[ $# -ge 2 ] || { echo "usage: tests/shell/hold-wm.sh SECONDS <command> [arguments...]" >&2; exit 2; }
seconds=$1
shift
wm=$(pgrep -P "$PPID" -x openbox | head -n 1 || true)     # xvfb-run.sh's own: its child, as this is
[ -n "$wm" ] || { echo "hold-wm: no openbox beside this command: run it under scripts/xvfb-run.sh" >&2; exit 2; }
( while kill -STOP "$wm" 2>/dev/null; do sleep "$seconds"; kill -CONT "$wm" 2>/dev/null || break; sleep 0.02; done ) &
holder=$!
trap 'kill "$holder" 2>/dev/null || true; kill -CONT "$wm" 2>/dev/null || true' EXIT
echo "hold-wm: the window manager held $seconds s at a time"
rc=0
"$@" || rc=$?
exit $rc
