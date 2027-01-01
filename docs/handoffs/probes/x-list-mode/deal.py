#!/usr/bin/env python3
# docs/handoffs/probes/x-list-mode/deal.py: the list-mode night (x-known-ceiling) dealt into eight shards BY REFERENCE
# (the lead's ruling, 31 Dec 10:15: no reference drawn by two machines, where a shard's share allows).
#
#   deal.py <a v4 night's LastTest.log> [<more>] [--shards 8] [--candidates-scale 1.0] [--runs-a-candidate 25.1]
#
# A piece is a case of tee-tests-combo run with TEE_COMBO_REFERENCE=<build>/<scenario>: the rows of one entry judged
# against one reference (the triples, the pairs, the archetypes' cases and the corpus can be cut so: ComboTest's play()
# and corpusBuild()); every other entry is a piece whole. A reference's pieces go to one shard, so its steady reference
# is drawn once; a reference heavier than a shard's share is cut across shards (its steady reference drawn in each of
# them, said). A piece's weight is its list-mode runs, from the night's log: 4 more copies a row (every row takes 5),
# `--runs-a-candidate` more for an event any of whose first 5 copies is over 0.60 of its bound (25.1: the stops at 15
# and 40, measured), times `--candidates-scale` for the rows that night did not copy. Writes shard-1.txt ... beside
# itself ("<case name>\t<environment or ->" a line) and prints each shard's runs and hours at 4 lanes, 4.1 s a run.
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
CUTTABLE = ("nightly: every triple of switches", "switch ", "archetype ", "the archetype corpus")


EIGHTY = set()   # the references drawn at 80 copies (the combination references), from the log's own reference lines


def read(logs):
    ent = {}
    for log in logs:
        cur = None
        for ln in open(log, errors="replace"):
            m = re.match(r"^\d+/\d+ Test: combo\.(.*)$", ln.strip())
            if m:
                cur = m.group(1)
                ent[cur] = {}
                continue
            if cur is None:
                continue
            if ln.startswith("reference |"):
                p = [x.strip() for x in ln.split("|")]
                if re.search(r"over its 80 copies", ln):
                    EIGHTY.add(p[1] + "/" + p[2])
                continue
            if ln.startswith("X0 |"):
                # a row's copy-0 figure at each event (X's print, the window night on): an event over 0.60 there, in a
                # row that printed no copies line for it, is a candidate the copies lines do not show
                p = [x.strip() for x in ln.split("|")]
                ref = p[2] + "/" + p[3]
                r = ent[cur].setdefault(ref, {"rows": 0, "cand": 0, "x0": {}})
                for m in re.finditer(r" ([^=;]+)=([\d.]+)@[\d.]+;", "|" + (p[5] if len(p) > 5 else "")):
                    if float(m.group(2)) > 0.60:
                        r.setdefault("x0", {})[(p[1], m.group(1).strip())] = True
                continue
            if ln.startswith("combo |") or ln.startswith("copies |"):
                p = [x.strip() for x in ln.split("|")]
                ref = p[2] + "/" + p[3]
                r = ent[cur].setdefault(ref, {"rows": 0, "cand": 0, "x0": {}})
                if ln.startswith("combo |"):
                    r["rows"] += 1
                else:
                    b = float(p[5].split()[1])
                    v = [float(x) / b for x in p[6].split()]
                    r["cand"] += 1 if v and max(v[:5]) > 0.60 else 0
                    r.setdefault("copied", set()).add((p[1], p[4]))
    return ent


def steady_runs(ref):
    return 237 if ref in EIGHTY else 57   # the further copies its steady reference draws (317 - 80, or 77 - 20)


def main(argv):
    shards, scale, per, per_x0, logs = 8, 1.0, 25.1, 12.0, []
    i = 0
    while i < len(argv):
        if argv[i] == "--shards":
            shards = int(argv[i + 1]); i += 2
        elif argv[i] == "--candidates-scale":
            scale = float(argv[i + 1]); i += 2
        elif argv[i] == "--runs-a-candidate":
            per = float(argv[i + 1]); i += 2
        elif argv[i] == "--runs-an-x0-candidate":
            per_x0 = float(argv[i + 1]); i += 2
        else:
            logs.append(argv[i]); i += 1
    if not logs:
        sys.exit("deal.py <night's LastTest.log>... [--shards 8] [--candidates-scale 1.0] [--runs-a-candidate 25.1]")
    ent = read(logs)
    # an X0-only candidate (copy 0 over 0.60, no copies that night): most stop at 15 (10 more runs); counted at
    # `--runs-an-x0-candidate`, an estimate
    weight = lambda r: (4 * r["rows"] + per * scale * r["cand"] +
                        per_x0 * sum(1 for k in r.get("x0", {}) if k not in r.get("copied", set())))
    groups = {}   # reference -> [(case, env, weight)]
    for name, refs in ent.items():
        if name.startswith(CUTTABLE):
            for ref, r in refs.items():
                groups.setdefault(ref, []).append((name, "TEE_COMBO_REFERENCE=" + ref, weight(r)))
        elif refs:
            main_ref = max(refs, key=lambda x: weight(refs[x]))
            groups.setdefault(main_ref, []).append((name, "-", sum(weight(r) for r in refs.values())))
    total = sum(w for g in groups.values() for _, _, w in g) + sum(steady_runs(r) for r in groups)
    share = total / shards
    # a reference heavier than a share is cut into parts of its pieces, each dealt as a group of its own
    units = []
    for ref, pieces in groups.items():
        w = sum(p[2] for p in pieces)
        if w + steady_runs(ref) <= share:
            units.append((ref, pieces))
            continue
        k = int(-(-(w + steady_runs(ref)) // share))
        parts = [[] for _ in range(k)]
        for p in sorted(pieces, key=lambda x: -x[2]):
            min(parts, key=lambda x: sum(q[2] for q in x)).append(p)
        units.extend((ref, part) for part in parts if part)
    bins = [{"pieces": [], "w": 0.0, "refs": set()} for _ in range(shards)]
    for ref, pieces in sorted(units, key=lambda u: -sum(p[2] for p in u[1])):
        w = sum(p[2] for p in pieces)
        b = min(bins, key=lambda b: b["w"] + w + (0 if ref in b["refs"] else steady_runs(ref)))
        b["w"] += w + (0 if ref in b["refs"] else steady_runs(ref))
        b["refs"].add(ref)
        b["pieces"].extend(pieces)
    drawn = sum(len(b["refs"]) for b in bins)
    for k, b in enumerate(bins, 1):
        longest = max(p[2] for p in b["pieces"]) if b["pieces"] else 0.0
        hours = max(b["w"] * 4.1 / 4, longest * 4.1) / 3600
        with open(os.path.join(HERE, "shard-%d.txt" % k), "w") as f:
            f.write("# shard %d of %d (deal.py from %s; candidates x %.2f, %.1f runs a candidate): %d pieces, %d references, "
                    "about %d runs, %.1f h at 4 lanes\n" % (k, shards, ", ".join(os.path.basename(x) for x in logs), scale,
                                                            per, len(b["pieces"]), len(b["refs"]), b["w"], hours))
            for name, env, _ in sorted(b["pieces"]):
                f.write("%s\t%s\n" % (name, env))
        print("shard %d: %d pieces, %d references, %d runs, %.1f h at 4 lanes (its longest piece %.1f h)"
              % (k, len(b["pieces"]), len(b["refs"]), b["w"], hours, longest * 4.1 / 3600))
    print("references: %d, drawn %d times over the shards (each more than once is a steady reference drawn again)"
          % (len(groups), drawn))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
