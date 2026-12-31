#!/usr/bin/env bash
# scripts/xvfb-run.sh <command> [arguments...]: runs a command on a headless desktop, for what needs a window or a GPU
# in a container that has neither: an X display (Xvfb) with a window manager (openbox), and Vulkan drawn in software
# (Mesa's lavapipe). FunkGui's GPU path on Linux is Vulkan on X11, so this is how its real drawing runs in the cloud;
# pictures made this way are the software Vulkan driver's, not a GPU's: say so where they are shown.
#
#   scripts/xvfb-run.sh vulkaninfo --summary
#   TEE_XVFB_SCREEN=2560x1440x24 scripts/xvfb-run.sh build-dev/bin/<a tool that opens a window>
#
# The display is this run's own (the first free number from 99), and Xvfb and openbox stop when the command ends; its
# exit status is the command's. scripts/bootstrap-cloud.sh installs what it needs.
set -euo pipefail
[ $# -gt 0 ] || { echo "usage: scripts/xvfb-run.sh <command> [arguments...]" >&2; exit 2; }
for tool in Xvfb openbox; do
  command -v "$tool" >/dev/null || { echo "xvfb-run: no $tool: run scripts/bootstrap-cloud.sh" >&2; exit 1; }
done

screen=${TEE_XVFB_SCREEN:-1920x1080x24}
log=$(mktemp -d "${TMPDIR:-/tmp}/tee-xvfb.XXXXXX")
display=99
while [ -e "/tmp/.X11-unix/X$display" ] || [ -e "/tmp/.X$display-lock" ]; do display=$((display + 1)); done

Xvfb ":$display" -screen 0 "$screen" -nolisten tcp > "$log/xvfb.log" 2>&1 &
xvfb=$!
wm=
cleanup() {
  [ -z "$wm" ] || kill "$wm" 2>/dev/null || true
  kill "$xvfb" 2>/dev/null || true
  wait 2>/dev/null || true
  rm -rf "$log"
}
trap cleanup EXIT
for _ in $(seq 100); do
  [ -S "/tmp/.X11-unix/X$display" ] && break
  kill -0 "$xvfb" 2>/dev/null || { echo "xvfb-run: Xvfb did not start:" >&2; cat "$log/xvfb.log" >&2; exit 1; }
  sleep 0.1
done
[ -S "/tmp/.X11-unix/X$display" ] || { echo "xvfb-run: Xvfb did not open display :$display" >&2; exit 1; }
export DISPLAY=":$display"
# (a runtime directory of this run's own, where the session has none: Vulkan's loader and SDL ask for one)
[ -n "${XDG_RUNTIME_DIR:-}" ] || export XDG_RUNTIME_DIR="$log"
openbox > "$log/openbox.log" 2>&1 &
wm=$!
sleep 0.5

# Mesa's software Vulkan (lavapipe), unless the caller chose a driver.
if [ -z "${VK_ICD_FILENAMES:-}" ] && [ -z "${VK_DRIVER_FILES:-}" ]; then
  for icd in /usr/share/vulkan/icd.d/lvp_icd.json /usr/share/vulkan/icd.d/lvp_icd.x86_64.json; do
    if [ -f "$icd" ]; then export VK_ICD_FILENAMES="$icd"; break; fi
  done
fi

# The command line-buffered (coreutils' stdbuf, where there is one), so that what it has printed survives its death by
# a signal: on a pipe its standard output is otherwise fully buffered, and a crash loses every line not yet flushed
# (shell.window.fullscreen on 31 Dec: a segmentation fault and none of its output kept). TEE_XVFB_BUFFERED=1 runs it
# as it is. A core it leaves goes where the system's core_pattern says: the CI job points that at TEE_CORE_DIR.
run=("$@")
if [ "${TEE_XVFB_BUFFERED:-0}" != 1 ] && command -v stdbuf >/dev/null; then run=(stdbuf -oL -eL "$@"); fi
# (cores only where they are asked for: on a session's own machine a crash leaves none in the tree)
[ -z "${TEE_CORE_DIR:-}" ] || ulimit -c unlimited 2>/dev/null || true
touch -d "@$(( $(date +%s) - 1 ))" "$log/started"   # (a second back: a file system whose clock ticks coarsely)
rc=0
"${run[@]}" || rc=$?
# A death by a signal said by name; with a core in TEE_CORE_DIR and gdb, the stacks (the newest core made since it
# started, read against the program the core names; the falling thread first, then every thread; at most 400 lines).
# All before the exit status line, which stays the last.
if [ $rc -gt 128 ]; then
  sig=$(kill -l $((rc - 128)) 2>/dev/null || echo "?")
  echo "xvfb-run: $1 died by signal $((rc - 128)) (SIG$sig)"
  if [ -n "${TEE_CORE_DIR:-}" ]; then
    core=$(find "$TEE_CORE_DIR" -maxdepth 1 -name 'core*' -newer "$log/started" -printf '%T@ %p\n' 2>/dev/null \
           | sort -rn | head -1 | cut -d' ' -f2- || true)
    if [ -z "$core" ]; then echo "xvfb-run: no core of this run in $TEE_CORE_DIR"
    elif ! command -v gdb >/dev/null; then echo "xvfb-run: a core is kept ($core); no gdb to read it"
    else
      # the program as the core names it (a test may run a script that runs the application: the script is not the
      # binary), else the command; the falling thread first, then every thread
      exe=$(gdb -batch -nx -q -c "$core" -ex 'info auxv' 2>/dev/null | sed -nE 's/.*AT_EXECFN.*"(.*)"$/\1/p' | head -1)
      [ -n "$exe" ] && [ -f "$exe" ] || exe=$1
      echo "xvfb-run: the stacks, from $core ($exe):"
      gdb -batch -nx -q -ex 'set pagination off' -ex 'bt 60' -ex 'thread apply all bt 40' "$exe" "$core" 2>&1 \
        | grep -v '^\[New LWP' | head -400 || true
    fi
  fi
fi
# The command's exit status, said after it has ended (its windows, its device and its destructors are done): a test
# judged by a pattern of its output ends its pattern with this line saying 0, so that a crash at close is red by design
# and not only when the crash happens to lose the unflushed tail of the output (tests/shell/CMakeLists.txt).
echo "xvfb-run: exit status $rc"
exit $rc
