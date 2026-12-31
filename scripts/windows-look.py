#!/usr/bin/env python3
"""scripts/windows-look.py: our C++ as Windows would see it, as far as a Linux machine can.

Run 52998804837 (31 Dec 2026) was red on Windows alone, on a function nothing there uses: an error under -Werror that no
Linux build shows. This reads the same sources with clang set to Windows, on MinGW's headers, for their errors and
warnings only: nothing is compiled to a program.

  scripts/windows-look.py BASE [HEAD]     every C++ source HEAD changes over BASE, and every source that includes a
                                          header (.h .hpp .inl .inc) it changes. HEAD: the checked-out tree, which it
                                          must be, with what is not yet committed
  scripts/windows-look.py --all           every source of ours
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

WHAT IT CANNOT SAY, printed every time: Microsoft's own headers and library. These are MinGW's: one of NOT_MICROSOFTS
entered from a file of ours is red, but a name MinGW's <random> brings along, std::abs say, may be missing there; and
ssize_t, strcasecmp, S_ISDIR, clock_gettime and their like, from headers both have, are clean here and unknown to
Microsoft's (VER-S). Nor its compiler's own macros and extensions (_MSC_VER, _MT; none of our sources asks for them, 31
Dec 2026) and the application's WIN32_LEAN_AND_MEAN, the link, the programs' running; and macOS, whose headers Apple
does not let us have here. docs/ is not read: nothing builds it."""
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
    return [x for x in keep if x not in NOT_THERE]


def entered(lines, name):
    """The headers of NOT_MICROSOFTS a file of ours includes, by the preprocessor's own list (-H, a skipped one too): so
    a guarded #include is none, and MinGW's own headers may use them."""
    out, chain = [], [os.path.join(ROOT, name)]
    for l in lines:
        m = re.match(r"(\.+) (.+)$", l)
        if not m:
            continue
        depth, path = len(m[1]), m[2]
        chain[depth:] = [path]
        by = os.path.relpath(os.path.realpath(os.path.join(DIRECTORY[name], chain[depth - 1])), ROOT)
        got = next((h for h in NOT_MICROSOFTS if path.endswith("/include/" + h)), None)
        if got and by in KNOWN:
            out.append(f"{by}: error: <{got}>: a header MinGW has and Microsoft has not")
    return sorted(set(out))


def look(clang, entry, name):
    """One source: (the lines of its errors and warnings, why it is not Windows's to build or None)."""
    if name in NOT_BUILT:
        return [], f"Windows does not build it: {NOT_BUILT[name]}"
    DIRECTORY[name] = entry["directory"]
    base = [clang, "--target=x86_64-w64-mingw32", "-fsyntax-only", "-H", "-fshow-skipped-includes", *DEFINES, *WARNINGS]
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
        rest = [l for l in found if l not in said and not re.search(r"'[\w./]+\.h' file not found|Microsoft has not", l)]
        return (rest, None) if rest else ([], "it says itself that it is Linux's")
    return found, None


def includes(clang, entry, headers):
    """Which of these headers (absolute paths) this source includes, as the same clang finds them; None: not told."""
    r = subprocess.run([clang, "--target=x86_64-w64-mingw32", *DEFINES, "-MM", *flags_of(entry), entry["file"]],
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
    for h in headers:
        reached, front = set(), {h}
        while front:
            ends = {"/".join(x.split("/")[i:]) for x in front for i in range(len(x.split("/")))}
            front = {f for f, n in names.items() if f not in reached and n & ends}
            reached |= front
        for f in reached:
            if f.endswith(SOURCE):
                out.setdefault(f, h)
    return out


def main():
    p = argparse.ArgumentParser(add_help=True)
    p.add_argument("base", nargs="?")
    p.add_argument("head", nargs="?", default="HEAD")
    p.add_argument("--all", action="store_true")
    p.add_argument("--build", action="append")
    p.add_argument("--jobs", type=int, default=os.cpu_count() or 1)
    o = p.parse_args()
    if bool(o.base) == o.all:
        p.error("name a BASE, or --all")

    clang = os.environ.get("TEE_LOOK_CLANG") or shutil.which("clang++") or shutil.which("clang++-18")
    if not clang:
        fail("no clang++")
    probe = subprocess.run([clang, "--target=x86_64-w64-mingw32", "-std=c++20", "-fsyntax-only", "-x", "c++", "-"],
                           input="#include <windows.h>\n#include <string>\n", capture_output=True, text=True)
    if probe.returncode != 0:
        fail("no MinGW headers for clang: apt-get install g++-mingw-w64-x86-64-posix")

    global ROOT, KNOWN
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
    for f, other in BORROWED.items():
        if f in known and f not in ours and other in ours:
            ours[f] = ours[other]
            print(f"windows-look: {f}: read with the flags of {other}")

    if "scripts/windows-look.py" in known:   # (our own tree, not its test's)
        for f in [*NOT_BUILT, *BORROWED, *BORROWED.values()]:
            if f not in known:
                print(f"windows-look: {f}: named in this script and no longer in the tree: take it out")

    unread = {}
    with concurrent.futures.ThreadPoolExecutor(o.jobs) as pool:
        if o.all:
            want = sorted(set(ours) | (known & set(NOT_BUILT)))
            unread = {f: "no build tree given has its flags" for f in tree if f.endswith(SOURCE) and f not in ours and f not in NOT_BUILT}
        else:
            if git("rev-parse", o.head).strip() != git("rev-parse", "HEAD").strip():
                fail(f"{o.head} is not the checked-out tree: its sources are read from there")
            changed = sorted(set(ls("diff", "--name-only", "-z", "--diff-filter=d", o.base) + new))
            want = {f for f in changed if f in ours}
            unread = {f: "no build tree given has its flags" for f in changed if f.endswith(SOURCE) and f not in ours and f not in NOT_BUILT}
            headers = {f for f in changed if f.endswith(HEADER)}
            if headers:
                paths = {os.path.realpath(os.path.join(ROOT, f)): f for f in headers}
                reached = set()
                names = sorted(ours)
                for f, got in zip(names, pool.map(lambda f: includes(clang, ours[f], set(paths)), names)):
                    if got is None or got:
                        want.add(f)
                    reached |= {paths[h] for h in got or ()}
                for f, h in by_text([f for f in tree if f not in ours and f not in NOT_BUILT], headers).items():
                    unread.setdefault(f, f"it includes {h}, and no build tree given has its flags")
                for h in headers - reached:
                    unread[h] = "no source read here includes it"
            want = sorted(want | {f for f in changed if f in NOT_BUILT})
            for f in changed:
                if f.endswith(APPLE):
                    print(f"windows-look: {f}: macOS's own: not Windows's to build")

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
    print(CANNOT)
    print(f"windows-look: {len(want) - away} read, {red} with something found, {away} passed over, "
          f"{len(unread)} NOT READ")
    sys.exit(1 if red else 2 if unread else 0)


main()
