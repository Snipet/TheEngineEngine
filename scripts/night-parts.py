#!/usr/bin/env python3
"""scripts/night-parts.py: the long run's two parts (the soak in two jobs, k-soak-two-parts).

The nightly entries (ctest --preset nightly) are run in two jobs, each from a list of names in the tree,
tests/night-parts/part-1.txt and part-2.txt, read by ctest --tests-from-file. Two modes:

  scripts/night-parts.py check <names> <part-1> <part-2>
      <names>: the night's entries, one a line, or `ctest --preset nightly -N`'s own output. Exits 1, naming
      each, when an entry is in neither list, in both, or a list names an entry the night does not have: so
      a new nightly entry cannot fall out of both parts unseen, and none runs twice.

  scripts/night-parts.py deal <weights> <names> <part-1> <part-2>
      Deals the entries, longest first, each to the part with less time so far, by tests/night-parts/
      weights.tsv (name, seconds on the soak's runner, where the figure comes from); an entry with no weight
      is dealt at the weights' median and named. Each list is written longest first.

The lists are dealt by hand when the night changes much, and checked on every soak (build.yml)."""
import re
import statistics
import sys


def names_of(path):
    """ctest -N's output (its "Test #N: name" lines), or else a plain list, one name a line."""
    lines = [l.rstrip("\n") for l in open(path, encoding="utf-8", errors="replace")]
    tests = [m.group(1) for m in (re.match(r"^\s*Test\s+#\d+: (.+)$", l) for l in lines) if m]
    return tests if tests else [l for l in lines if l.strip() and not l.startswith("#")]


def listed(path):
    return [l.rstrip("\n") for l in open(path, encoding="utf-8") if l.strip() and not l.startswith("#")]


def check(names_path, p1, p2):
    night = names_of(names_path)
    a, b = listed(p1), listed(p2)
    bad = []
    for n in night:
        if n not in a and n not in b:
            bad.append(f"the night's entry {n} is in neither {p1} nor {p2}")
        elif n in a and n in b:
            bad.append(f"the night's entry {n} is in both {p1} and {p2}")
    for p, l in ((p1, a), (p2, b)):
        for n in l:
            if n not in night:
                bad.append(f"{p} names {n}, which is not a nightly entry")
        for n in sorted(set(x for x in l if l.count(x) > 1)):
            bad.append(f"{p} names {n} twice")
    for m in bad:
        print(f"::error::{m}")
    if bad:
        return 1
    print(f"night-parts: the night's {len(night)} entries are each in one part ({len(a)} and {len(b)})")
    return 0


def deal(weights_path, names_path, p1, p2):
    w = {}
    for line in open(weights_path, encoding="utf-8"):
        if line.startswith("#") or not line.strip():
            continue
        name, s = line.rstrip("\n").split("\t")[:2]
        w[name] = float(s)
    night = names_of(names_path)
    med = statistics.median(w.values())
    for n in night:
        if n not in w:
            print(f"night-parts: no weight for {n}: dealt at the median, {med:.0f} s")
    parts = [[0.0, []], [0.0, []]]
    for n in sorted(night, key=lambda n: -w.get(n, med)):
        p = min(parts, key=lambda p: p[0])
        p[0] += w.get(n, med)
        p[1].append(n)
    head = "# The long run's part {} (scripts/night-parts.py deal; tests/night-parts/weights.tsv): {} entries, {:.0f} s of entry time\n"
    for i, (s, l) in enumerate(parts, 1):
        with open((p1, p2)[i - 1], "w", encoding="utf-8") as f:
            f.write(head.format(i, len(l), s))
            f.write("\n".join(l) + "\n")
        print(f"part {i}: {len(l)} entries, {s:.0f} s")
    return 0


if __name__ == "__main__":
    if len(sys.argv) == 5 and sys.argv[1] == "check":
        sys.exit(check(*sys.argv[2:]))
    if len(sys.argv) == 6 and sys.argv[1] == "deal":
        sys.exit(deal(*sys.argv[2:]))
    sys.exit(__doc__)
