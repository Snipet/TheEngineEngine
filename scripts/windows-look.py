#!/usr/bin/env python3
"""scripts/windows-look.py: our C++ as Windows would see it, as far as a Linux machine can.

Run 52998804837 (31 Dec 2026) was red on Windows alone, on a function nothing there uses: an error under -Werror that no
Linux build shows. This reads the same sources with clang set to Windows, on MinGW's headers, for their errors and
warnings only: nothing is compiled to a program.

  scripts/windows-look.py BASE [HEAD]     every C++ source HEAD changes over BASE, and every source that includes a
                                          header (.h .hpp .inl .inc) it changes. HEAD: the checked-out tree, which it
                                          must be, with what is not yet committed
  scripts/windows-look.py --all           every source of ours
      --libcxx        the Mac's cousin of the look: the same sources with LLVM's standard library, the one Apple's
                      comes from, and with Linux's names taken away, so that our __linux__ branches are not read (run
                      53013481408 was red on macOS alone: its file clock counts in __int128, which Catch cannot print).
                      Needs libc++: apt-get install libc++-18-dev libc++abi-18-dev (2 MB fetched, for clang 18)
      --build DIR     a build tree whose compile_commands.json says each source's flags (configured is enough); may be
                      given more than once, and is build-dev and build-app, those that are there, when it is not
      --jobs N        at once (default: the machine's cores)

FOR A PUSH, HAVE A TREE CONFIGURED WITH THE APPLICATION: a Windows fault is likeliest in its sources, and the dev tree
has none of them:
  cmake --preset dev -B build-app -DTEE_BUILD_APP=ON -DTEE_BUILD_TOOLS=ON -DTEE_BUILD_TESTS=ON

Needs clang++ (TEE_LOOK_CLANG names another) and MinGW's headers: apt-get install g++-mingw-w64-x86-64-posix (80 MB
fetched, 465 MB on disk, 31 Dec 2026).

Exit 0: everything asked for that Windows builds was read, and nothing found; 1: something found, named; 2: nothing found, but something
was not read, each named: a source no build tree has the flags of; one that includes a changed header and is in none; a
changed header no source read includes; or a tool missing. Never said as a pass.

With --libcxx a third class: what wants Apple's own SDK (APPLES, and every .mm) cannot be read here at all. Each is
named with its reason every time; it does not keep --all from 0, but it does a push that changes it or a header it
includes. A changed file with an __APPLE__ branch is named too: read, but not that branch.

WHAT IT CANNOT SAY, printed every time: Microsoft's own headers and library. These are MinGW's: one of NOT_MICROSOFTS
entered from a file of ours is red, but a name MinGW's <random> brings along, std::abs say, may be missing there; and
ssize_t, strcasecmp, S_ISDIR, clock_gettime and their like, from headers both have, are clean here and unknown to
Microsoft's (VER-S). Nor its compiler's own macros and extensions (_MSC_VER, _MT; none of our sources asks for them, 31
Dec 2026) and the application's WIN32_LEAN_AND_MEAN, the link, the programs' running; and macOS.
Nor can --libcxx say: an __APPLE__ branch, Apple's clang's own warnings, its SDK's headers (one of NOT_APPLES entered
from a file of ours is red; the same name with another shape, pthread_setname_np's two arguments say, is not), its arm64
(this reads x86), Objective-C++, the link, the programs' running. docs/ is not read: nothing builds it."""
import argparse
import concurrent.futures
import json
import os
import re
import shlex
import shutil
import subprocess
import sys

ROOT, KNOWN, DIRECTORY = "", set(), {}
# cmake/TeeFlags.cmake's own for Windows
DEFINES = ["-D_CRT_SECURE_NO_WARNINGS", "-DNOMINMAX", "-D_USE_MATH_DEFINES"]
# what CMake defines on Linux alone: zlib, optional (tests/ui/CMakeLists.txt); libcurl and libsecret
# (assistant/CMakeLists.txt)
NOT_THERE = ("-DTEE_PILOT_ZLIB=1", "-DTEE_HAS_CURL=1", "-DTEE_HAS_LIBSECRET=1")
# the sources Windows does not build and that do not say so themselves, each with its reason; one gone from the tree is said
NOT_BUILT = {
    "assistant/mcp/Main.cpp": "Linux and macOS alone (assistant/CMakeLists.txt)",
    "app/WheelDump.cpp": "macOS alone (app/Window.cmake)",
    "shell/input/g29/RacingWheelMac.cpp": "macOS alone (shell/CMakeLists.txt)",
    "shell/input/g29/RacingWheelNone.cpp": "for none of our three platforms (shell/CMakeLists.txt)",
    "shell/panel/PlaceholderMain.cpp": "for a build with no ui/ (app/CMakeLists.txt)",
}
# Headers MinGW ships and Microsoft does not: MinGW's folder (g++-mingw-w64 13.2) looked through on 31 Dec 2026 by VER-S
# (docs/handoffs/ver-s.md) and IE-C against what they know of Microsoft's; not read off a Windows machine
NOT_MICROSOFTS = {
    "unistd.h", "dirent.h", "dir.h", "strings.h", "getopt.h", "libgen.h", "semaphore.h", "sched.h", "utime.h", "ftw.h",
    "pthread.h", "pthread_time.h", "pthread_signal.h", "pthread_unistd.h", "pthread_compat.h",
    "sys/time.h", "sys/param.h", "sys/file.h", "sys/unistd.h", "sys/fcntl.h", "sys/cdefs.h",
}
# clang-cl's /W4 is clang's -Wall -Wextra (cmake/TeeFlags.cmake); as warnings here, so that every one is printed
WARNINGS = ["-Wall", "-Wextra", "-Wshadow", "-Wpedantic", "-ferror-limit=0"]
CANNOT = ("windows-look: not seen by this: Microsoft's own headers, clang-cl's flags, the link, the programs' running, "
          "macOS")
SOURCE = (".cpp", ".cc", ".cxx", ".c")
HEADER = (".h", ".hpp", ".inl", ".inc")
APPLE = (".mm", ".m")
# --libcxx: what cannot be read without Apple's SDK, and what the Mac does not build, each with its reason
CANNOT_MAC = ("windows-look --libcxx: not seen by this: __APPLE__ branches, Apple's clang's own warnings, its SDK's "
              "headers, arm64, Objective-C++, the link, the programs' running")
APPLES = {
    "app/WheelDump.cpp": "it wants IOKit",
    "shell/input/g29/RacingWheelMac.cpp": "it wants IOKit",
}
NOT_BUILT_MAC = {
    "shell/input/g29/RacingWheelLinux.cpp": "Linux alone (shell/CMakeLists.txt)",
    "shell/input/g29/RacingWheelWin.cpp": "Windows alone (shell/CMakeLists.txt)",
    "shell/input/g29/RacingWheelNone.cpp": NOT_BUILT["shell/input/g29/RacingWheelNone.cpp"],
    "shell/panel/PlaceholderMain.cpp": NOT_BUILT["shell/panel/PlaceholderMain.cpp"],
}
# Headers Linux has and the Mac has not (/usr/include's names against what IE-C knows of Apple's, 31 Dec 2026; not read
# off a Mac), and the x86 ones, which an arm64 Mac has not
NOT_APPLES = {
    "argp.h", "argz.h", "byteswap.h", "crypt.h", "elf.h", "endian.h", "envz.h", "error.h", "features.h", "link.h",
    "malloc.h", "mntent.h", "mqueue.h", "obstack.h", "pty.h", "shadow.h", "stdio_ext.h", "threads.h", "values.h",
    "sys/auxv.h", "sys/epoll.h", "sys/eventfd.h", "sys/fanotify.h", "sys/fsuid.h", "sys/inotify.h", "sys/klog.h",
    "sys/personality.h", "sys/pidfd.h", "sys/prctl.h", "sys/procfs.h", "sys/sendfile.h", "sys/signalfd.h",
    "sys/statfs.h", "sys/swap.h", "sys/sysinfo.h", "sys/sysmacros.h", "sys/timerfd.h", "sys/timex.h", "sys/vfs.h",
}
X86 = {"cpuid.h", "x86intrin.h", *(f"{x}mmintrin.h" for x in ("", "x", "e", "p", "t", "s", "n", "w", "i"))}
X86_NAMES = r"__x86_64__|_M_X64|__i386__|_M_IX86|__SSE|__AVX"
MAC = False   # --libcxx
# a source Windows alone builds (shell/CMakeLists.txt): read with the flags of the shell's other user of SDL
BORROWED = {"shell/input/g29/RacingWheelWin.cpp": "shell/input/SdlInput.cpp"}


def fail(text):
    print(f"windows-look: NOT READ: {text}")
    sys.exit(2)


def git(*args):
    r = subprocess.run(["git", *args], capture_output=True, text=True)
    if r.returncode != 0:
        fail(f"git {' '.join(args)}: {r.stderr.strip()}")
    return r.stdout


def flags_of(entry):
    """The entry's own -I, -isystem, -D and -std; the rest (its output, its optimising, its warnings) is not wanted."""
    a = shlex.split(entry["command"]) if "command" in entry else entry["arguments"]
    keep, i = [], 1
    while i < len(a):
        if a[i] in ("-I", "-isystem", "-D", "-include") and i + 1 < len(a):
            keep += [a[i], a[i + 1]]
            i += 1
        elif a[i].startswith(("-I", "-isystem", "-D", "-std=")):
            keep.append(a[i])
        i += 1
    return [x for x in keep if x not in (NOT_THERE[2:] if MAC else NOT_THERE)]   # (the Mac has zlib and libcurl)


# Linux's names away; and libc++ told its threads, which it reads off them
NOT_LINUX = ["-U__linux__", "-U__linux", "-Ulinux", "-U__gnu_linux__", "-D_LIBCPP_HAS_THREAD_API_PTHREAD"]


def target():
    """What makes clang see a source as the other platform's build would."""
    return ["-stdlib=libc++", *NOT_LINUX] if MAC else ["--target=x86_64-w64-mingw32", *DEFINES]


def behind_x86(name, header):
    """Whether every #include of this header in this file of ours stands behind x86's own names (by its text: this
    machine is x86, so its preprocessor cannot tell)."""
    stack, free = [], False
    for l in open(os.path.join(ROOT, name), encoding="utf-8", errors="replace"):
        m = re.match(r"\s*#\s*(if|ifdef|ifndef|elif|else|endif|include)\b(.*)", l)
        if not m:
            continue
        if m[1] in ("if", "ifdef", "ifndef"):
            stack.append(m[1] != "ifndef" and bool(re.search(X86_NAMES, m[2])))
        elif m[1] == "elif" and stack:
            stack[-1] = bool(re.search(X86_NAMES, m[2]))
        elif m[1] == "else" and stack:
            stack[-1] = False
        elif m[1] == "endif" and stack:
            stack.pop()
        elif m[1] == "include" and f"<{header}>" in m[2]:
            free |= not any(stack)
    return not free


def missing(path, by):
    """The name of a header this path is, when the platform has it not: and, on the Mac, x86's, unless it is guarded."""
    if not MAC:
        return next((h for h in NOT_MICROSOFTS if path.endswith("/include/" + h)), None)
    if not path.startswith("/usr/"):
        return None
    linux = re.search(r"/((?:linux|asm|asm-generic)/[\w./-]+\.h)$", path)
    got = linux[1] if linux else next((h for h in NOT_APPLES if path.endswith("/" + h)), None)
    if got and got.count("/") == 0 and re.search(r"/(?:sys|bits)/[\w.-]+$", path):
        return None   # (sys/elf.h is not elf.h)
    return got or next((h for h in X86 if path.endswith("/" + h) and not behind_x86(by, h)), None)


def entered(lines, name):
    """The headers the platform has not that a file of ours includes, by the preprocessor's own list (-H, a skipped one
    too): so a guarded #include is none, and the headers' own use of each other is let be."""
    out, chain = [], [os.path.join(ROOT, name)]
    for l in lines:
        m = re.match(r"(\.+) (.+)$", l)
        if not m:
            continue
        depth, path = len(m[1]), m[2]
        chain[depth:] = [path]
        by = os.path.relpath(os.path.realpath(os.path.join(DIRECTORY[name], chain[depth - 1])), ROOT)
        if by in KNOWN:
            got = missing(os.path.normpath(path), by)
            if got:
                out.append(f"{by}: error: <{got}>: " + ("a header Linux has and the Mac has not" if MAC else
                                                        "a header MinGW has and Microsoft has not"))
    return sorted(set(out))


def no_flags(name):
    return "no build tree given has its flags"


def apples(name):
    """--libcxx: why this file cannot be read without Apple's SDK, or None."""
    return (APPLES.get(name) or (name.endswith(APPLE) and "Apple's own language") or None) if MAC else None


def not_built():
    return NOT_BUILT_MAC if MAC else NOT_BUILT


def look(clang, entry, name):
    """One source: (the lines of its errors and warnings, why it is not Windows's to build or None)."""
    if name in not_built():
        return [], f"{'macOS' if MAC else 'Windows'} does not build it: {not_built()[name]}"
    DIRECTORY[name] = entry["directory"]
    base = [clang, *target(), "-fsyntax-only", "-H", "-fshow-skipped-includes", *WARNINGS]
    r = subprocess.run(base + flags_of(entry) + [os.path.join(ROOT, name)], capture_output=True, text=True,
                       cwd=entry["directory"])
    said = r.stderr.splitlines()
    found = [l for l in said if re.search(r"(?:^|: )(?:fatal )?(?:error|warning): ", l)]
    if r.returncode != 0 and not found:
        found = [f"clang ended {r.returncode} and named nothing: {r.stderr.strip()[-200:]}"]
    found += entered(said, name)
    # its own #error says it is Linux's: then that error, and the headers Windows or Microsoft has not, are no faults
    said = [l for l in found if 'error: "Linux only' in l]
    if said:
        rest = [l for l in found if l not in said and not re.search(r"'[\w./]+\.h' file not found|(?:Microsoft|the Mac) has not", l)]
        return (rest, None) if rest else ([], "it says itself that it is Linux's")
    return found, None


def includes(clang, entry, headers):
    """Which of these headers (absolute paths) this source includes, as the same clang finds them; None: not told."""
    r = subprocess.run([clang, *target(), "-MM", *flags_of(entry), entry["file"]],
                       capture_output=True, text=True, cwd=entry["directory"])
    if r.returncode != 0:
        return None
    names = r.stdout.replace("\\\n", " ").split()
    return headers & {os.path.realpath(os.path.join(entry["directory"], n)) for n in names}


def by_text(files, headers):
    """For sources no build tree has: {source: a changed header it names, itself or through headers of ours}. By the
    text of the #include lines and the end of the path, so it may name one too many, never one too few of ours."""
    names = {}
    for f in files:
        try:
            text = open(os.path.join(ROOT, f), encoding="utf-8", errors="replace").read()
        except OSError:
            continue
        names[f] = {re.sub(r"^(?:\.\.?/)+", "", n) for n in re.findall(r'^\s*#\s*include\s*[<"]([^>"]+)[>"]', text, re.M)}
    out = {}
    for h in sorted(headers):
        reached, front = set(), {h}
        while front:
            ends = {"/".join(x.split("/")[i:]) for x in front for i in range(len(x.split("/")))}
            front = {f for f, n in names.items() if f not in reached and n & ends}
            reached |= front
        for f in reached:
            if f.endswith(SOURCE + APPLE):
                out.setdefault(f, h)
    return out


def main():
    global ROOT, KNOWN, MAC
    p = argparse.ArgumentParser(add_help=True)
    p.add_argument("base", nargs="?")
    p.add_argument("head", nargs="?", default="HEAD")
    p.add_argument("--all", action="store_true")
    p.add_argument("--libcxx", action="store_true")
    p.add_argument("--build", action="append")
    p.add_argument("--jobs", type=int, default=os.cpu_count() or 1)
    o = p.parse_args()
    MAC = o.libcxx
    if bool(o.base) == o.all:
        p.error("name a BASE, or --all")

    clang = os.environ.get("TEE_LOOK_CLANG") or shutil.which("clang++") or shutil.which("clang++-18")
    if not clang:
        fail("no clang++")
    probe = subprocess.run([clang, *target(), "-std=c++20", "-fsyntax-only", "-x", "c++", "-"],
                           input="#include <string>\n" + ("" if MAC else "#include <windows.h>\n"), capture_output=True, text=True)
    if probe.returncode != 0:
        fail("no libc++ for clang: apt-get install libc++-18-dev libc++abi-18-dev (or your clang's number)" if MAC else
             "no MinGW headers for clang: apt-get install g++-mingw-w64-x86-64-posix")

    ROOT = os.path.realpath(git("rev-parse", "--show-toplevel").strip())
    builds = o.build or [b for b in ("build-dev", "build-app") if os.path.exists(f"{b}/compile_commands.json")]
    if not builds:
        fail("no build-dev or build-app with a compile_commands.json: configure one (the usage says how)")
    ls = lambda *a: [f for f in git("-C", ROOT, *a).split("\0") if f and not f.startswith("docs/")]
    new = ls("ls-files", "-z", "--others", "--exclude-standard")
    tree = sorted(f for f in set(ls("ls-files", "-z") + new) if os.path.exists(os.path.join(ROOT, f)))
    KNOWN = known = set(tree)
    ours = {}
    for build in builds:
        try:
            db = json.load(open(os.path.join(build, "compile_commands.json")))
        except (OSError, ValueError) as e:
            fail(f"{build}: {e}")
        for e in db:
            f = os.path.relpath(os.path.realpath(os.path.join(e["directory"], e["file"])), ROOT)
            if f in known and f.endswith(SOURCE):
                ours.setdefault(f, e)
    if not ours:
        fail(f"{', '.join(builds)}: no source of this tree in it")
    for f, other in ({} if MAC else BORROWED).items():
        if f in known and f not in ours and other in ours:
            ours[f] = ours[other]
            print(f"windows-look: {f}: read with the flags of {other}")

    if "scripts/windows-look.py" in known:   # (our own tree, not its test's)
        for f in sorted({*NOT_BUILT, *NOT_BUILT_MAC, *APPLES, *BORROWED, *BORROWED.values()}):
            if f not in known:
                print(f"windows-look: {f}: named in this script and no longer in the tree: take it out")

    unread = {}
    with concurrent.futures.ThreadPoolExecutor(o.jobs) as pool:
        if o.all:
            want = sorted(set(ours) | (known & set(not_built())))
            unread = {f: no_flags(f) for f in tree
                      if f.endswith(SOURCE) and f not in ours and f not in not_built() and not apples(f)}
            for f in tree:
                if apples(f):
                    print(f"windows-look: {f}: cannot be read here (Apple's SDK): {apples(f)}")
        else:
            if git("rev-parse", o.head).strip() != git("rev-parse", "HEAD").strip():
                fail(f"{o.head} is not the checked-out tree: its sources are read from there")
            changed = sorted(set(ls("diff", "--name-only", "-z", "--diff-filter=d", o.base) + new))
            want = {f for f in changed if f in ours}
            unread = {f: no_flags(f) for f in changed if f.endswith(SOURCE) and f not in ours and f not in not_built()}
            unread |= {f: f"cannot be read here (Apple's SDK): {apples(f)}" for f in changed if apples(f)}
            headers = {f for f in changed if f.endswith(HEADER)}
            if headers:
                paths = {os.path.realpath(os.path.join(ROOT, f)): f for f in headers}
                reached = set()
                names = sorted(ours)
                for f, got in zip(names, pool.map(lambda f: includes(clang, ours[f], set(paths)), names)):
                    if got is None or got:
                        want.add(f)
                    reached |= {paths[h] for h in got or ()}
                for f, h in by_text([f for f in tree if f not in ours and f not in not_built()], headers).items():
                    if apples(f):
                        unread.setdefault(f, f"it includes {h}, and cannot be read here (Apple's SDK): {apples(f)}")
                    elif not f.endswith(APPLE):
                        unread.setdefault(f, f"it includes {h}, and {no_flags(f)}")
                for h in headers - reached:
                    unread[h] = "no source read here includes it"
            want = sorted(want | {f for f in changed if f in not_built()})
            for f in changed:
                if f.endswith(APPLE) and not MAC:
                    print(f"windows-look: {f}: macOS's own: not Windows's to build")
        branches = [f for f in (tree if o.all else changed) if MAC and f.endswith(SOURCE + HEADER) and not apples(f)
                    and f not in unread and f not in not_built()
                    and "__APPLE__" in open(os.path.join(ROOT, f), encoding="utf-8", errors="replace").read()]
        for f in branches:
            print(f"windows-look: {f}: read but for its __APPLE__ branch")

        red, away = 0, 0
        for f, (found, why) in zip(want, pool.map(lambda f: look(clang, ours.get(f), f), want)):
            if why:
                away += 1
                print(f"windows-look: {f}: passed over: {why}")
            red += bool(found)
            for l in found:
                print(f"windows-look: {f}: {l.replace(ROOT + os.sep, '')}")
    for f, why in sorted(unread.items()):
        print(f"windows-look: NOT READ: {f}: {why}")
    if "app/Main.cpp" in known and "app/Main.cpp" not in ours:
        print("windows-look: no build tree here is configured with the application (the usage says how): "
              "do not take this for a push")
    print(CANNOT_MAC if MAC else CANNOT)
    but = f" ({len(branches)} but for their __APPLE__ branch)" if branches else ""
    print(f"windows-look: {len(want) - away} read{but}, {red} with something found, {away} passed over, "
          f"{len(unread)} NOT READ")
    sys.exit(1 if red else 2 if unread else 0)


main()
