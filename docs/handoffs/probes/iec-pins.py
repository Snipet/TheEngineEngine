#!/usr/bin/env python3
"""iec-pins.py TREE APP_BUILD RELEASE_BUILD: every count and list the workflow pins, held against the tree to be pushed
(IE-C, 1 Jan 2027, after run 53109028760: the day's window tests were pinned at 21 and a file brought the 22nd).

TREE: the checkout to be pushed; APP_BUILD: a build of it with the application; RELEASE_BUILD: its release tree. Both
built, for ctest lists the cases of built programs. Nothing is run. Exit 1: a pin differs; 2: a pin could not be read
(a form this script does not know is said, never passed over)."""
import os
import re
import subprocess
import sys

tree, app, rel = (os.path.abspath(a) for a in sys.argv[1:4])
yml = open(f"{tree}/.github/workflows/build.yml", encoding="utf-8").read().splitlines()
rc = 0


def names(build, *args):
    out = subprocess.run(["ctest", "--test-dir", build, "-N", *args], capture_output=True, text=True, cwd=tree).stdout
    return re.findall(r"^ *Test +#\d+: (.*)$", out, re.M)


def say(level, text):
    global rc
    rc = max(rc, level) if level != 1 else 1
    print(("ok: ", "DIFFERS: ", "NOT READ: ")[level] + text)


# 0. the builds are of this tree: nothing that says which tests there are is newer than what was generated from it
for build in (app, rel):
    made = min((os.path.getmtime(f"{build}/{f}") for f in ("build.ninja", "CTestTestfile.cmake") if os.path.exists(f"{build}/{f}")), default=0)
    home = re.search(r"^CMAKE_HOME_DIRECTORY:INTERNAL=(.*)$", open(f"{build}/CMakeCache.txt").read(), re.M)[1]
    lists = subprocess.run(["git", "-C", home, "ls-files", "*CMakeLists.txt", "*.cmake"], capture_output=True, text=True).stdout.split()
    late = [f for f in lists if os.path.exists(f"{home}/{f}") and os.path.getmtime(f"{home}/{f}") > made]
    at, its = (subprocess.run(["git", "-C", d, "rev-parse", "HEAD"], capture_output=True, text=True).stdout.strip() for d in (home, tree))
    apart = subprocess.run(["git", "-C", tree, "diff", "--name-only", its, at, "--", ".", ":!docs"], capture_output=True, text=True)
    if apart.returncode != 0 or apart.stdout:
        say(1, f"{build}: its checkout is at {at[:8]}, not TREE's {its[:8]} outside docs/: {' '.join(apart.stdout.split()[:4]) or apart.stderr.strip()[:80]}")
    elif late:
        say(1, f"{build}: older than {', '.join(late[:4])}: configure and build it again")

# 1. `[ "$ran" -eq N ] || … not N (names)`, each with the ctest line before it
pins = [i for i, l in enumerate(yml) if re.search(r'"\$ran" -(?:eq|ne) \d+', l)]
for i in pins:
    want = int(re.search(r'"\$ran" -(?:eq|ne) (\d+)', yml[i])[1])
    j = next((k for k in range(i, max(i - 25, 0), -1) if re.search(r"\bctest --test-dir build-app\b", yml[k])), None)
    if j is None:
        say(2, f"build.yml:{i + 1}: a count of {want} with no `ctest --test-dir build-app` above it")
        continue
    args = []
    for flag in ("-R", "-LE", "-L", "-E"):
        m = re.search(rf"(?<= ){flag} '([^']*)'", yml[j])
        if m:
            args += [flag, m[1]]
    got = names(app, *args)
    listed = re.search(r"not \d+ \(([^)]*)\)", yml[i])
    short = {re.sub(r"^shell\.(?:window\.)?", "", n) for n in got}
    said = set(re.split(r",\s*", listed[1])) if listed else set()
    where = f"build.yml:{i + 1}, ctest {' '.join(args)}"
    if len(got) != want:
        say(1, f"{where}: {want} pinned, {len(got)} in the tree")
    else:
        say(0, f"{where}: {want}")
    if said != short:
        say(1, f"{where}: names: only in the workflow {sorted(said - short)}; only in the tree {sorted(short - said)}")
if len(pins) != 2:   # (the day's and the night's; a count written another way would be a pin this does not read: VER3)
    say(2, f"build.yml holds {len(pins)} lines of the form `\"$ran\" -eq N`, where two are known: read it by hand")

# 2. any other number a step holds a result to, for a person's eye: this script does not judge it
for i, l in enumerate(yml):
    if i not in pins and re.search(r'-(?:eq|ne|lt|gt|le|ge) (?:[4-9]|\d\d+)\b', l):
        print(f"look: build.yml:{i + 1}: {l.strip()[:160]}")

# 3. the long run's lists: each night entry in exactly one part
night = names(rel, "-L", "^nightly$")
parts = {p: open(f"{tree}/tests/night-parts/{p}", encoding="utf-8").read().splitlines()
         for p in sorted(os.listdir(f"{tree}/tests/night-parts")) if re.fullmatch(r"part-\d+\.txt", p)}
run = set(re.findall(r"part: *(\d+)", "\n".join(yml)))
for p in parts:
    if re.search(r"\d+", p)[0] not in run:
        say(1, f"{p}: no job of build.yml has `part: {re.search(chr(92) + 'd+', p)[0]}`, so its entries would not run")
dealt = [n for l in parts.values() for n in l if n and not n.startswith("#")]
twice = sorted({n for n in dealt if dealt.count(n) > 1})
lost, gone = sorted(set(night) - set(dealt)), sorted(set(dealt) - set(night))
if twice or lost or gone:
    say(1, f"the night's parts: in none {lost}; not in the tree {gone}; twice {twice}")
else:
    say(0, f"the night's {len(night)} entries, each in one of {len(parts)} parts")

# 4. the skips written down: each is a night entry
skips = f"{tree}/scripts/soak-skips.txt"
if os.path.exists(skips):
    lines = [l.strip() for l in open(skips, encoding="utf-8") if l.strip() and not l.startswith("#")]
    off = [l for l in lines if l not in night]
    say(1 if off else 0, f"soak-skips.txt: {len(lines)} lines" + (f"; no night entry of that name: {off}" if off else ""))
else:
    say(2, "scripts/soak-skips.txt is not there")
sys.exit(rc)
