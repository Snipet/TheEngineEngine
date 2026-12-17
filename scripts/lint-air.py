#!/usr/bin/env python3
"""scripts/lint-air.py: rule 12 of scripts/lint.sh (item 15). The literal 101325 (the reference's outside air, Pa)
under sim/ outside sim/ref/ only where scripts/lint-air.allow names it: a file and the line's own text (trimmed),
each under its reason. Since item 15 every reader of the outside's pressure takes it from the Spec
(spec.env.pressure, handed by Engine::airToParts into each part's outside()); a 101325 pasted back makes that part
read a fixed air again, and nothing at the default can see it. A line not in the list fails, by file and line. The
list is also stage 2's worklist (the sites marked "stage 2")."""
import collections, subprocess, sys

def allowed(path):
    out = collections.Counter()
    for raw in open(path, encoding="utf-8"):
        if raw.startswith("#") or not raw.strip():
            continue
        f, sep, text = raw.rstrip("\n").partition("\t")
        if not sep:
            sys.exit("lint-air: a line of %s without a tab: %r" % (path, raw))
        out[(f, text.strip())] += 1
    return out

def found():
    r = subprocess.run(["git", "grep", "-n", "101325", "--", "sim/*", ":!sim/ref/*"], capture_output=True, text=True)
    out = []
    for line in r.stdout.splitlines():
        f, _, rest = line.partition(":")
        n, _, text = rest.partition(":")
        out.append((f, int(n), text.strip()))
    return out

def main():
    allow = allowed(sys.argv[1] if len(sys.argv) > 1 else "scripts/lint-air.allow")
    seen = collections.Counter()
    bad = 0
    for f, n, text in found():
        seen[(f, text)] += 1
        if seen[(f, text)] > allow[(f, text)]:
            print("%s:%d: the literal 101325 where the outside's pressure is meant: outside() (or spec.env.pressure in "
                  "Engine), or name it in scripts/lint-air.allow with its reason" % (f, n))
            bad += 1
    return 1 if bad else 0

if __name__ == "__main__":
    sys.exit(main())
