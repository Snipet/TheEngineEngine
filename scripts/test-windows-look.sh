#!/usr/bin/env bash
# scripts/test-windows-look.sh: scripts/windows-look.py over a small tree of its own: what is red on Windows alone is
# named, and what cannot be read is never a pass. Each case prints ok or WRONG; exit 1 when any reads wrongly. Where
# clang++ or MinGW's headers are missing it says "not checked" and passes.
set -u
here=$(cd "$(dirname "$0")" && pwd)
work=$(mktemp -d "${TMPDIR:-/tmp}/windows-look.XXXXXX")
trap 'rm -rf -- "$work"' EXIT
cd "$work" || exit 1
git init -q . && git config user.name t && git config user.email t@t.invalid && git config commit.gpgsign false
mkdir build away
printf '#pragma once\ninline int twice(int x) { return 2 * x; }\n' > h.h
printf '#include "h.h"\nint plain() { return twice(2); }\n' > plain.cpp
cp plain.cpp lock.cpp
printf '#pragma once\ninline int far() { return 1; }\n' > away/far.h
printf '#include "far.h"\nint a() { return far(); }\n' > away/far.cpp
printf '#include "../h.h"\nint b() { return twice(1); }\n' > away/near.cpp
printf '1, 2\n' > t.inc
printf 'extern const int table[] = {\n#include "t.inc"\n};\n' > tab.cpp
printf 'build\n' > .gitignore
printf '[' > build/compile_commands.json
for f in plain lock tab; do
  [ $f = plain ] || printf ',' >> build/compile_commands.json
  printf '{"directory":"%s/build","command":"c++ -std=c++20 -O2 -o x.o -c %s/%s.cpp","file":"%s/%s.cpp"}' \
    "$work" "$work" $f "$work" $f >> build/compile_commands.json
done
printf ']' >> build/compile_commands.json
git add -A && git commit -qm base

rc=0
# case NAME WANTED-EXIT WANTED-LINE ARGS...
try() {
  local name=$1 want=$2 line=$3 out got; shift 3
  out=$("$here/windows-look.py" --build build "$@" 2>&1); got=$?
  if [ $got = "$want" ] && grep -qF -- "$line" <<< "$out"; then echo "test-windows-look: ok: $name: exit $got"
  else echo "test-windows-look: WRONG: $name: exit $got (wanted $want), wanted \"$line\", got:"; echo "$out"; rc=1; fi
}
if "$here/windows-look.py" --build build --all 2>&1 | grep -qE 'NOT READ: no (clang|MinGW)'; then
  echo "test-windows-look: not checked: no clang++ or no MinGW headers here"
  exit 0
fi
back() { git checkout -q HEAD -- . && git clean -qfd; }   # (build is ignored)
try "a source every build tree lacks is no pass" 2 "NOT READ: away/far.cpp" --all
git rm -q -r away && git commit -qm "without away"
try "a clean tree is a pass" 0 "3 read, 0 with something found, 0 passed over, 0 NOT READ" --all
git reset -q --hard HEAD~1
# the fault of run 52998804837: a function whose one reader is behind the #else of a _WIN32 branch
cat > lock.cpp <<'C'
namespace { int boot() { return 7; } }
int lock()
{
#if defined(_WIN32)
    return 0;
#else
    return boot();
#endif
}
C
try "a function only POSIX uses is named" 1 "lock.cpp:1:17: warning: unused function 'boot'" HEAD
sed -i 's/{ int boot/{ [[maybe_unused]] int boot/' lock.cpp
try "its mend is a pass, and the untouched sources are not read" 0 "1 read, 0 with something found, 0 passed over, 0 NOT READ" HEAD
printf '#include <sys/wait.h>\nint lock() { return 0; }\n' > lock.cpp
try "a header Windows has not is named" 1 "'sys/wait.h' file not found" HEAD
printf '#include <thread>\n#include <unistd.h>\nint lock() { return ::getpid(); }\n' > lock.cpp
try "a header MinGW has and Microsoft has not is named" 1 "lock.cpp: error: <unistd.h>: a header MinGW has" HEAD
printf '#include <thread>\n#include <pthread.h>\nint lock() { return 0; }\n' > lock.cpp
try "one that MinGW's <thread> had entered already, too" 1 "lock.cpp: error: <pthread.h>" HEAD
printf '#include <thread>\n#if !defined(_WIN32)\n#include <unistd.h>\n#endif\nint lock() { return 0; }\n' > lock.cpp
try "behind its guard it is a pass, whatever MinGW's own headers enter" 0 "1 read, 0 with something found" HEAD
printf '#pragma once\n#include <sys/time.h>\ninline int twice(int x) { return 2 * x; }\n' > h.h
try "and through a header of ours" 1 "h.h: error: <sys/time.h>" HEAD
back
printf '#if defined(_WIN32)\n#error "Linux only: not built there"\n#endif\n#include <unistd.h>\nint lock() { return 0; }\n' > lock.cpp
try "a source that says it is Linux's is passed over by name" 0 "lock.cpp: passed over: it says itself" HEAD
printf 'int more() { return nosuch; }\n' >> lock.cpp
try "and with a fault beside is named" 1 "undeclared identifier 'nosuch'" HEAD
back
printf '#pragma once\nstatic int twice(int x) { return 2 * x; }\nstatic int once() { return 1; }\n' > h.h
try "a changed header is read through the source that includes it" 1 "plain.cpp: h.h:3:12: warning: unused function 'once'" HEAD
printf '#pragma once\ninline int twice(int x) { return x + x; }\n' > h.h
try "an includer no build tree has is no pass" 2 "NOT READ: away/near.cpp: it includes h.h" HEAD
back
printf '#pragma once\ninline int far() { return 2; }\n' > away/far.h
try "a changed header nothing read includes is no pass" 2 "NOT READ: away/far.h: no source read here includes it" HEAD
back
printf '1, 2, foo\n' > t.inc
try "a changed .inc is read through its source" 1 "tab.cpp: t.inc:1:7: error" HEAD
back
printf 'int alone() { return 1; }\n' > alone.cpp
try "a new source, not yet git's, that no build tree has is no pass" 2 "NOT READ: alone.cpp" HEAD
back
if "$here/windows-look.py" --build build --libcxx --all 2>&1 | grep -q 'NOT READ: no libc++'; then
  echo "test-windows-look: --libcxx not checked: no libc++ here"
else
  # the fault of run 53013481408: a file's time printed, which LLVM's library counts in __int128
  printf '#include <filesystem>\n#include <iostream>\nint lock()\n{\n    std::cout << std::filesystem::file_time_type::clock::now().time_since_epoch().count();\n    return 0;\n}\n' > lock.cpp
  try "a file's time printed is red with LLVM's library" 1 "lock.cpp:5:15: error: use of overloaded operator '<<' is ambiguous" --libcxx HEAD
  try "and is no fault on Windows" 0 "1 read, 0 with something found" HEAD
  printf '#include <unistd.h>\nint lock() { return ::getpid(); }\n' > lock.cpp
  try "a POSIX header is none on the Mac" 0 "1 read, 0 with something found, 0 passed over, 0 NOT READ" --libcxx HEAD
  printf 'namespace { int boot() { return 7; } }\nint lock()\n{\n#if defined(__linux__)\n    return boot();\n#else\n    return 0;\n#endif\n}\n' > lock.cpp
  try "a function only Linux uses is named" 1 "lock.cpp:1:17: warning: unused function 'boot'" --libcxx HEAD
  printf '#include <sys/prctl.h>\nint lock() { return 0; }\n' > lock.cpp
  try "a header the Mac has not is named" 1 "lock.cpp: error: <sys/prctl.h>: a header Linux has" --libcxx HEAD
  printf '#if defined(__linux__)\n#include <sys/prctl.h>\n#endif\nint lock() { return 0; }\n' > lock.cpp
  try "behind its guard it is a pass" 0 "1 read, 0 with something found" --libcxx HEAD
  printf '#include <immintrin.h>\nint lock() { return 0; }\n' > lock.cpp
  try "x86's own header is named" 1 "lock.cpp: error: <immintrin.h>" --libcxx HEAD
  printf '#if defined(__x86_64__) || defined(_M_X64)\n#include <immintrin.h>\n#endif\nint lock() { return 0; }\n' > lock.cpp
  try "behind x86's name it is a pass" 0 "1 read, 0 with something found" --libcxx HEAD
  printf 'int lock()\n{\n#if defined(__APPLE__)\n    return nosuch;\n#else\n    return 0;\n#endif\n}\n' > lock.cpp
  try "a branch only the Mac takes is said, not read" 0 "lock.cpp: read but for its __APPLE__ branch" --libcxx HEAD
  try "and the last line says so" 0 "1 read (1 but for their __APPLE__ branch), 0 with something found" --libcxx HEAD
  cp lock.cpp alone.cpp
  try "of a source no build tree has it is not said" 2 "1 read (1 but" --libcxx HEAD
  back
  printf '#include "h.h"\nint m;\n' > w.mm
  try "Apple's own language cannot be read, and changed it is no pass" 2 "NOT READ: w.mm: cannot be read here (Apple's SDK)" --libcxx HEAD
  try "and is not Windows's" 0 "w.mm: macOS's own" HEAD
  git rm -q -r away && git add w.mm && git commit -qm "with w.mm"
  try "with --all it is named, and is no fault" 0 "w.mm: cannot be read here (Apple's SDK): Apple's own language" --libcxx --all
  printf '#pragma once\ninline int twice(int x) { return x + x; }\n' > h.h
  try "a changed header it includes is no pass" 2 "NOT READ: w.mm: it includes h.h, and cannot be read here" --libcxx HEAD
  git reset -q --hard HEAD~1
fi
back
mkdir scripts && cp "$here/windows-look.py" scripts/
try "a source the script names that has left the tree is said" 0 "app/WheelDump.cpp: named in this script and no longer in the tree" HEAD
exit $rc
