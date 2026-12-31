#!/usr/bin/env bash
# scripts/test-xvfb-run.sh: scripts/xvfb-run.sh's care of a command that dies by a signal, on a program of its own
# (four threads waiting beside it, eight lines printed to a pipe, then a fault in a named function): every line kept, the signal named, the exit status
# line last and 139; with TEE_CORE_DIR and gdb, the falling thread's stack first, down to the function; with
# TEE_CORE_DIR unset, no core left anywhere. Needs Xvfb, openbox and a C compiler; says so and passes where one is
# missing (scripts/lint.sh runs it). Exit 1 on any case read wrongly.
set -uo pipefail
here=$(cd "$(dirname "$0")" && pwd)
for tool in Xvfb openbox; do
  command -v "$tool" >/dev/null || { echo "test-xvfb-run: no $tool here: not checked"; exit 0; }
done
cc=${CC:-}; [ -n "$cc" ] || for c in cc clang gcc; do command -v "$c" >/dev/null && { cc=$c; break; }; done
[ -n "$cc" ] || { echo "test-xvfb-run: no C compiler here: not checked"; exit 0; }
work=$(mktemp -d "${TMPDIR:-/tmp}/tee-xvfb-test.XXXXXX")
trap 'rm -rf "$work"' EXIT
cat > "$work/fall.c" <<'C'
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
static void fall_here(volatile int *p) { *p = 1; }
static void *wait_here(void *arg) { (void)arg; sleep(60); return NULL; }
int main(int argc, char **argv) {
  pthread_t t[4];   /* threads beside it: gdb's "thread apply all" says the first thread, the falling one, last */
  for (int i = 0; i < 4; i++) pthread_create(&t[i], NULL, wait_here, NULL);
  for (int i = 1; i <= 8; i++) printf("fall: line %d\n", i);
  if (argc > 1) fall_here(NULL);
  printf("fall: ok\n");
  return 0;
}
C
"$cc" -g -O0 -pthread -o "$work/fall" "$work/fall.c" || { echo "test-xvfb-run: the program did not compile"; exit 1; }
fails=0
check() { if eval "$2"; then echo "test-xvfb-run: ok: $1"; else echo "test-xvfb-run: WRONG: $1"; fails=$((fails + 1)); fi; }

# a pass: as before
out=$("$here/xvfb-run.sh" "$work/fall" 2>&1 | cat)
check "a pass keeps its lines and ends on exit status 0" '[ "$(tail -1 <<< "$out")" = "xvfb-run: exit status 0" ] && grep -q "^fall: ok$" <<< "$out"'

# a fall with no core asked for: lines kept, signal named, last line 139, no core made anywhere near
mkdir -p "$work/cwd"
out=$(cd "$work/cwd" && "$here/xvfb-run.sh" "$work/fall" x 2>&1 | cat)
check "a fall keeps all eight lines" '[ "$(grep -c "^fall: line" <<< "$out")" -eq 8 ]'
check "a fall names its signal" 'grep -q "died by signal 11 (SIGSEGV)" <<< "$out"'
check "a fall ends on exit status 139" '[ "$(tail -1 <<< "$out")" = "xvfb-run: exit status 139" ]'
check "no TEE_CORE_DIR: no core left" '[ -z "$(find "$work/cwd" "$work" -maxdepth 1 -name "core*" 2>/dev/null)" ]'

# a fall with TEE_CORE_DIR, where the system's core_pattern lets a core be written there (a CI runner: the window step
# sets it): the falling thread's stack first
pattern=$(cat /proc/sys/kernel/core_pattern 2>/dev/null || true)
if command -v gdb >/dev/null && [ "${pattern:0:1}" != "|" ]; then
  mkdir -p "$work/cores"
  out=$(cd "$work/cores" && TEE_CORE_DIR="$work/cores" "$here/xvfb-run.sh" "$work/fall" x 2>&1 | cat)
  if grep -q "no core of this run" <<< "$out"; then
    echo "test-xvfb-run: note: no core was written here (core_pattern '$pattern'): the stacks are not checked"
  else
    # (gdb names the frame it fell in when it loads a core: the falling thread's whole stack, down to main, must come
    # before the first "Thread" of every thread's, where the falling one is said last)
    first=$(sed -n '/^xvfb-run: the stacks/,/^Thread /p' <<< "$out")
    check "the falling thread's whole stack comes first" 'grep -q "fall_here" <<< "$first" && grep -qE "^#1 .* main " <<< "$first"'
    check "the stacks come before the exit status line" '[ "$(tail -1 <<< "$out")" = "xvfb-run: exit status 139" ]'
    # through a script, as hold-wm.sh and run-wake.sh run the application: the stacks read against the program the
    # core names, not the script
    printf '#!/usr/bin/env bash\n"$@"\n' > "$work/through.sh"; chmod +x "$work/through.sh"
    out=$(cd "$work/cores" && TEE_CORE_DIR="$work/cores" "$here/xvfb-run.sh" "$work/through.sh" "$work/fall" x 2>&1 | cat)
    check "through a script, the stacks are the program's" 'grep -qE "^#0 .* fall_here " <<< "$out" && grep -q "the stacks, from .*($work/fall)" <<< "$out"'
  fi
else
  echo "test-xvfb-run: note: no gdb, or cores go to a program ('$pattern'): the stacks are not checked"
fi
[ "$fails" -eq 0 ] || { echo "test-xvfb-run: $fails case(s) read wrongly" >&2; exit 1; }
