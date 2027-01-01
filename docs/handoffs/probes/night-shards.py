#!/usr/bin/env python3
"""Split a night's entries into shards of like time, as files for ctest --tests-from-file.

Reads a ctest log of a whole night (the soak's Test step, ctest --preset nightly), one line
"  N/M Test  #id: <name> ....  Passed|***Failed|***Timeout  <s> sec" an entry, and deals the
entries, longest first, each to the shard with the least time so far (longest processing time
first). Each shard's file holds its entries' names, one a line, in that order: ctest then
starts the longest first in each shard.

  python3 -I docs/handoffs/probes/night-shards.py <ctest log> [shards, default 2] [out prefix]

writes <out prefix>-1.txt ... (default docs/handoffs/probes/night-shard) and prints each
shard's entries and seconds. A session runs its shard from the source tree, after the
release preset's build:

  ctest --preset nightly --parallel 4 --tests-from-file "$PWD/docs/handoffs/probes/night-shard-1.txt"

(the file's path in full: ctest reads a relative one from the build tree, not from where it was
started, and says "Problem reading test list file". --tests-from-file needs CMake 3.29 or later; the nightly preset's label filter still applies, so
a name in the file that is not labelled nightly does not run.) The window's nine are not in
these lists: they are the application's tree's (ctest --test-dir build-app -R
'^shell\\.(window|probe)\\.' -L '^nightly$'), run where the application is built.
"""
import re
import sys

log = sys.argv[1]
shards = int(sys.argv[2]) if len(sys.argv) > 2 else 2
prefix = sys.argv[3] if len(sys.argv) > 3 else "docs/handoffs/probes/night-shard"
line = re.compile(r"^\s*\d+/\s*(\d+) Test +#\d+: (.+?) \.{2,}.*?(?:Passed|\*\*\*Failed|\*\*\*Timeout|\*\*\*Skipped|\*\*\*Exception).*?([0-9.]+) sec\s*$")
runs = {}
with open(log, encoding="utf-8", errors="replace") as f:
    for raw in f:
        raw = re.sub(r"^\d{4}-\d\d-\d\dT[0-9:.]+Z ", "", raw.rstrip("\n"))
        m = line.match(raw)
        if m:
            runs.setdefault(m.group(1), {})[m.group(2)] = float(m.group(3))
# the night's own ctest run is the one with the most entries (the soak's log also holds the
# window's nine, a run of its own: "N/9")
times = max(runs.values(), key=len) if runs else {}
if not times:
    sys.exit("night-shards: no entry lines in " + log)
bins = [[0.0, []] for _ in range(shards)]
for name, s in sorted(times.items(), key=lambda kv: -kv[1]):
    b = min(bins, key=lambda b: b[0])
    b[0] += s
    b[1].append(name)
for i, (s, names) in enumerate(bins, 1):
    with open(f"{prefix}-{i}.txt", "w", encoding="utf-8") as f:
        f.write("\n".join(names) + "\n")
    print(f"shard {i}: {len(names)} entries, {s:.0f} s of entry time, {prefix}-{i}.txt")
print(f"{len(times)} entries, {sum(times.values()):.0f} s in all")
