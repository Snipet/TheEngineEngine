#!/usr/bin/env python3
# tests/sim/combo/make-held.py: the held list (Held.h) made from a list-mode night (x-known-ceiling, the lead's rulings,
# 31 Dec 08:56 and 08:59), never typed. Reads the night's LIST lines (Report.cpp; TEE_COMBO_LIST=1), writes Held.h, and
# prints its difference against the Held.h in force: rows added, rows gone, intervals moved. A refreshed list moves a
# held row's interval only by the lead's word: this difference is what is reviewed. Its constants are Combo.h's own.
#
#   make-held.py <night's log> [<more logs>...] [--shards <dir of shard-k.txt>] [--tree <what it ran on>] [--write]
#
# Without --write it prints the difference and the file it would write, and writes nothing. A held row's card is its
# build and scenario ("turbo-six-mild / pull"); a card with no entry in Cards.h stops it (exit 2): its cause and owner
# are written there by hand first. Several logs (the eight shards' of run-shard.sh): it FAILS LOUDLY (exit 3) where a
# row-event's LIST line, or a row's "combo" line, differs between two logs or two pieces (the night is seeded: the same
# row is the same to the bit), and, with --shards, where a piece of the shard lists has no "=== end" in any log, ended
# with an exit other than 0, or ran other than one case. Otherwise one line per row-event is kept, of the most copies.
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))


def constant(name):
    text = open(os.path.join(HERE, "Combo.h")).read()
    m = re.search(r"inline constexpr (?:double|int) " + name + r" = ([0-9.]+)(?: / ([0-9.]+))?;", text)
    if not m:
        sys.exit("make-held.py: no " + name + " in Combo.h")
    return float(m.group(1)) / (float(m.group(2)) if m.group(2) else 1.0)


LIST_FROM = constant("kListFrom")
LIST_BY = int(constant("kListBy"))
LIST_COPIES = int(constant("kListCopies"))

LINE = re.compile(r"^LIST \| (.*?) \| (.*?) \| (.*?) \| (.*?) \| first 40: (\S+) (\S+) (\S+); median of (\d+) (\S+); of its "
                  r"steady bound (\S+) \(40\) (\S+) \(\d+\), the bound (\S+) \((\d+) copies\), width (\S+) \|")


def c_string(s):
    return '"' + s.replace("\\", "\\\\").replace('"', '\\"') + '"'


def read_cards():
    # each card's id and its owner, as Cards.h writes them: {"id", "cause", "owner"}
    text = open(os.path.join(HERE, "Cards.h")).read()
    s = r'"((?:[^"\\]|\\.)*)"'
    return {m.group(1): m.group(3) for m in re.finditer(r'^\s*\{' + s + r',\s*' + s + r',\s*' + s + r'\}', text, re.M)}


def read_held(path):
    # the list in force: each held row's (low, median, high)
    rows = {}
    if not os.path.exists(path):
        return rows
    s = r'"((?:[^"\\]|\\.)*)"'
    f = r'([0-9.e+-]+)'
    for m in re.finditer(r'^\s*\{"H-\d+", ' + s + r',\s*' + s + r', ' + s + r', ' + s + r', ' + s + r', ' + f + r', ' + f +
                         r', ' + f + r',', open(path).read(), re.M):
        rows[(m.group(2), m.group(3), m.group(4), m.group(5))] = (float(m.group(6)), float(m.group(7)), float(m.group(8)))
    return rows


def check(logs, shards):
    # the shards' pieces each ended, with exit 0 and one case run; no row-event or row read two ways
    faults = []
    seen_list, seen_row, ended = {}, {}, {}
    for log in logs:
        piece, cases = None, None
        for raw in open(log, errors="replace"):
            ln = raw.rstrip("\n")
            m = re.match(r"^=== piece: (.*) \| env (.+)$", ln)
            if m:
                piece, cases = (m.group(1), m.group(2)), None
                continue
            m = re.match(r"^=== end: (.*) \| env (.+) \| exit (\d+)$", ln)
            if m:
                key = (m.group(1), m.group(2))
                if key in ended:
                    faults.append("piece %s (%s) ended twice: in %s and %s" % (key[0], key[1], ended[key][0], log))
                ended[key] = (log, int(m.group(3)), cases)
                piece = None
                continue
            m = re.search(r"All tests passed \(\d+ assertions? in (\d+) test cases?\)|test cases: (\d+)", ln)
            if m and piece is not None:
                cases = int(m.group(1) or m.group(2))
            m = LINE.match(ln.strip())
            if m:
                key = tuple(x.strip() for x in m.group(1, 2, 3, 4))
                body = ln.strip()
                if key in seen_list and seen_list[key][0] != body:
                    faults.append("LIST %s differs between %s and %s" % (" / ".join(key), seen_list[key][1], log))
                seen_list.setdefault(key, (body, log))
            elif ln.startswith("combo |"):
                p = [x.strip() for x in ln.split("|")]
                key = tuple(p[1:4])
                if key in seen_row and seen_row[key][0] != ln:
                    faults.append("combo row %s differs between %s and %s" % (" / ".join(key), seen_row[key][1], log))
                seen_row.setdefault(key, (ln, log))
    if shards:
        for f in sorted(os.listdir(shards)):
            if not re.match(r"^shard-\d+\.txt$", f):
                continue
            for raw in open(os.path.join(shards, f)):
                if raw.startswith("#") or not raw.strip():
                    continue
                name, split = raw.rstrip("\n").split("\t")
                e = ended.get((name, split))
                if e is None:
                    faults.append("piece %s (%s) of %s: in no log" % (name, split, f))
                elif e[1] != 0:
                    faults.append("piece %s (%s): exit %d in %s" % (name, split, e[1], e[0]))
                elif e[2] != 1:
                    faults.append("piece %s (%s): ran %s cases, not 1, in %s" % (name, split, e[2], e[0]))
    return faults


def main(argv):
    logs, tree, write, shards = [], "(not named)", False, None
    i = 0
    while i < len(argv):
        if argv[i] == "--shards":
            shards = argv[i + 1]
            i += 2
        elif argv[i] == "--tree":
            tree = argv[i + 1]
            i += 2
        elif argv[i] == "--write":
            write = True
            i += 1
        else:
            logs.append(argv[i])
            i += 1
    if not logs:
        sys.exit(__doc__ if __doc__ else "make-held.py <log>... [--tree T] [--write]")
    faults = check(logs, shards)
    if faults:
        for f in faults:
            print("make-held.py: FAULT: " + f)
        print("make-held.py: %d faults: no list is made from these logs" % len(faults))
        return 3
    listed = {}
    for log in logs:
        for raw in open(log, errors="replace"):
            m = LINE.match(raw.strip())
            if not m:
                continue
            combo, build, scenario, event = (x.strip() for x in m.group(1, 2, 3, 4))
            low, med40, high = (float.fromhex(m.group(i)) for i in (5, 6, 7))
            copies, med_all = int(m.group(8)), float.fromhex(m.group(9))
            ratio40, ratio_all = float.fromhex(m.group(10)), float.fromhex(m.group(11))
            refcopies = int(m.group(13))
            key = (combo, build, scenario, event)
            if key not in listed or copies > listed[key]["copies"]:
                listed[key] = dict(low=low, median=med40, high=high, copies=copies, ratio40=ratio40, ratio_all=ratio_all,
                                   refcopies=refcopies, median_all=med_all)
    if not listed:
        sys.exit("make-held.py: no LIST lines in " + ", ".join(logs) + " (a list-mode night: TEE_COMBO_LIST=1)")
    # held from kListFrom of its steady bound, by the list night's median of kListBy copies (80: all; 40: the first 40)
    by = "ratio_all" if LIST_BY >= LIST_COPIES else "ratio40"
    held = sorted((k, v) for k, v in listed.items() if v[by] >= LIST_FROM and v["copies"] >= LIST_COPIES)
    cards = read_cards()
    missing = sorted({k[1] + " / " + k[2] for k, _ in held} - set(cards))

    out = ["// tests/sim/combo/Held.h: the held list (x-known-ceiling, the lead's rulings, 31 Dec 08:56 and 08:59). MADE BY",
           "// make-held.py FROM A LIST-MODE NIGHT (TEE_COMBO_LIST=1); NEVER TYPED. Each row is an event whose median over the list",
           "// night's kListBy copies stood at kListFrom of its steady bound or over: a finding, held by name, with that night's",
           "// 14th, median and 27th of its first 40 copies' excess. It is red when a night's 14th of 40 is over that 27th, and a",
           "// red is confirmed by kConfirmCopies fresh draws (Combo.h). Its card (Cards.h) names its cause. The listed interval",
           "// moves only by the lead's word: a list made again is read as make-held.py's difference. Included once, by Combo.cpp.",
           "//",
           "// Made from " + ", ".join(os.path.basename(x) for x in logs) + " on " + tree + ": " + str(len(held)) +
           " held of " + str(len(listed)) + " listed.",
           "",
           "const HeldRow kHeld[] = {",
           "    // id, card, combo, build, scenario, event, the first 40's 14th, median and 27th (excess), the median of its",
           "    // steady bound, copies"]
    for n, ((combo, build, scenario, event), v) in enumerate(held, 1):
        out.append("    {%s, %s,\n     %s, %s, %s, %s, %r, %r, %r, %r, %d},"
                   % (c_string("H-%d" % n), c_string(build + " / " + scenario), c_string(combo), c_string(build),
                      c_string(scenario), c_string(event), v["low"], v["median"], v["high"], v[by], v["copies"]))
    out.append("    {nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0.0, 0.0, 0.0, 0.0, 0},   // (the end)")
    out.append("};")
    text = "\n".join(out) + "\n"

    # the difference against the list in force: read as a difference, never typed
    path = os.path.join(HERE, "Held.h")
    was = read_held(path)
    now = {k: (v["low"], v["median"], v["high"]) for k, v in held}
    print("make-held.py: %d listed, %d held (the median of %d copies at %.2f of its steady bound or over); the list in force "
          "holds %d" % (len(listed), len(now), LIST_BY, LIST_FROM, len(was)))
    for k in sorted(set(now) - set(was)):
        print("  added:  " + " / ".join(k) + ": %.3f / %.3f / %.3f, %.3f of its bound" % (now[k] + (listed[k][by],)))
    for k in sorted(set(was) - set(now)):
        why = ("%.3f of its bound tonight" % listed[k][by]) if k in listed else "not listed tonight"
        print("  gone:   " + " / ".join(k) + ": " + why)
    for k in sorted(set(now) & set(was)):
        if now[k] != was[k]:
            print("  moved:  " + " / ".join(k) + ": %.3f / %.3f / %.3f, was %.3f / %.3f / %.3f (the lead's word)" % (now[k] + was[k]))
    if missing:
        print("make-held.py: cards with no cause in Cards.h (write them first): " + "; ".join(missing))
        return 2
    if write:
        open(path, "w").write(text)
        print("make-held.py: wrote " + path)
    else:
        sys.stdout.write(text)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
