#!/usr/bin/env python3
"""iec-grew.py BEFORE.log AFTER.log: the two lists of every round's report (the lead's rule, 31 Dec 2026).

Each log is `ctest --preset dev`'s own output, both from the same machine, BEFORE from the last tier before the change.
1. What grew: each entry's time against its own in BEFORE, scaled by the median of that ratio over the entries of 5 s
   and more (the machine's hour); named: every entry over 20 s in AFTER that is new, or grew by more than 1.6 of the median.
2. The entries over 60 s in AFTER, plainly."""
import re
import statistics
import sys


def read(path):
    d = {}
    for l in open(path, errors="replace"):
        m = re.match(r"\s*\d+/\d+ Test\s+#\d+: (.*?)\s*\.*\s*(?:Passed|\*\*\*\D*?)\s+([\d.]+) sec", l)
        if m:
            d[m[1].rstrip(" .")] = float(m[2])
    return d


a, b = read(sys.argv[1]), read(sys.argv[2])
both = [b[n] / a[n] for n in a if n in b and a[n] >= 5]
if not both:
    sys.exit("no entry of 5 s or more is in both logs")
med = statistics.median(both)
print(f"{len(a)} and {len(b)} entries; the median entry took {med:.2f} of its time before ({len(both)} of 5 s and more)")
print("\nover 20 s, and new or grown by more than 1.6 of the median:")
for n in sorted((n for n in b if b[n] > 20), key=lambda n: -b[n]):
    if n not in a:
        print(f"  new        {b[n]:7.1f} s              {n}")
    elif a[n] > 0 and b[n] / a[n] > 1.6 * med:
        print(f"  {b[n] / a[n] / med:4.1f} times {b[n]:7.1f} s from {a[n]:6.1f}  {n}")
print("\nover 60 s:")
for n in sorted((n for n in b if b[n] > 60), key=lambda n: -b[n]):
    print(f"  {b[n]:7.1f} s  {n}")
for n in sorted(set(a) - set(b)):
    print(f"gone: {n}")
