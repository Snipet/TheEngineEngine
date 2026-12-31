#!/usr/bin/env python3
"""scripts/soak-summary.py <ctest log>: the soak tier's failures by kind, each with the run that failed and the one
command that reproduces it, as Markdown for the job's summary (CI's soak tier writes it; the lead's ask, so that an
owner can start from the summary without the log).

A failed combo run prints `<switches> / <build> / <scenario>: <check>: <detail>` (Catch wraps it; its lines are joined
here). Kinds, in this order: crash or bounds (a bounds check, a crash); fault or restart (the guard put the engine at
rest, a restart, FLAG_FAULT, diverged); stall (start, idle, revs, moves, stop); telemetry range (tel-range,
tel-finite); cost over 3 R (cost); other (silent, dc, click, peak, ...). Reproduce: a fuzz seed `random N` with
`tee-fuzz --seed N`, `corners N` with `tee-fuzz --seed N --corners`; a combination with
`tee-fuzz --play <build> <scenario> <switches>` (tee-fuzz is in the build's bin/).

  scripts/soak-summary.py <ctest log> [--skips <file> [--part <list>]]

With --skips (CI's soak gives scripts/soak-skips.txt): the entries ctest reports Skipped are listed by name, and
when they are not exactly the file's names, the script says which, as ::error:: lines, and exits 3 after printing
the summary. A list that is missing, cannot be read or names no entry is exit 3 as well. A skip is then always one
somebody wrote down: ctest counts a Skipped entry among the passed, so one nobody lists is how a test that stopped
running would hide (the lead, 31 Dec). With --part, a part of the long run in two (tests/night-parts/part-N.txt):
only the written names that part's list holds are expected; that list unreadable is exit 3 too."""
import re, sys, collections

args = sys.argv[1:]
skips_file = None
part_file = None
if "--skips" in args:
    k = args.index("--skips")
    skips_file = args[k + 1]
    del args[k:k + 2]
if "--part" in args:
    # the long run in two parts (scripts/night-parts.py): only the written skips this part's list holds count
    k = args.index("--part")
    part_file = args[k + 1]
    del args[k:k + 2]
lines = open(args[0], errors="replace").read().splitlines()
start = re.compile(r"^\s{2}(.+?) / ([\w.-]+) / ([\w.-]+): ([\w:.-]+): (.*)$")
fails = []
i = 0
while i < len(lines):
    m = start.match(lines[i])
    if m:
        text = m.group(5)
        j = i + 1
        while j < len(lines) and lines[j].startswith("  ") and not start.match(lines[j]) and lines[j].strip():
            text += " " + lines[j].strip()
            j += 1
        fails.append((m.group(1).strip(), m.group(2), m.group(3), m.group(4), text))
        i = j
        continue
    i += 1

def kind(check, text):
    t = text.lower()
    if "bounds check" in t or "segfault" in t or "crash" in t:
        return "crash or bounds"
    if check == "guard" and ("restart" in t and not re.search(r"restarts 0\b", t) or "at rest" in t or "fault" in t
                             or "diverged" in t or re.search(r"(trips|stops) [1-9]", t)):
        return "fault or restart"
    if check in ("start", "idle", "revs", "moves", "stop"):
        return "stall"
    if check.startswith("tel-"):
        return "telemetry range"
    if check == "cost":
        return "cost over 3 R"
    return "other"

def repro(combo, build, scenario):
    m = re.fullmatch(r"(random|corners) (\d+)", combo)
    if m:
        return f"tee-fuzz --seed {m.group(2)}" + (" --corners" if m.group(1) == "corners" else "")
    return f"tee-fuzz --play {build} {scenario} {combo}"

order = ["crash or bounds", "fault or restart", "stall", "telemetry range", "cost over 3 R", "other"]
by = collections.OrderedDict((k, []) for k in order)
seen = set()
for combo, build, scenario, check, text in fails:
    k = kind(check, text)
    key = (k, combo, build, scenario, check)
    if key in seen:
        continue
    seen.add(key)
    by[k].append((combo, build, scenario, check, text))

total = sum(len(v) for v in by.values())
print(f"### The soak tier's failures by kind ({total})\n")
if total == 0:
    print("none")
for k, items in by.items():
    if not items:
        continue
    print(f"**{k}** ({len(items)})\n")
    print("| run | check | what | reproduce |\n|---|---|---|---|")
    for combo, build, scenario, check, text in items[:40]:
        what = text.replace("|", "/")[:160]
        print(f"| {combo} / {build} / {scenario} | {check} | {what} | `{repro(combo, build, scenario)}` |")
    if len(items) > 40:
        print(f"| ... {len(items) - 40} more | | | |")
    print()

# the Skipped entries by name, against the names written down (--skips)
skip_line = re.compile(r"^\s*\d+/\s*\d+ Test +#\d+: (.+?) \.{2,}\s*\*\*\*Skipped\b")
skipped = []
for line in lines:
    m = skip_line.match(re.sub(r"^\d{4}-\d\d-\d\dT[0-9:.]+Z ", "", line))
    if m and m.group(1) not in skipped:
        skipped.append(m.group(1))
print(f"### The soak tier's Skipped entries ({len(skipped)})\n")
print("\n".join(f"- `{n}`" for n in skipped) if skipped else "none")
print()
if skips_file is not None:
    # a list that is missing, unreadable or holds no name is red, never a warning: a guard that a renamed or
    # emptied file switches off without a word is the fault it was written against (VER3's low 1; the lead, 31 Dec)
    try:
        written = [l.rstrip("\n") for l in open(skips_file, encoding="utf-8") if l.strip() and not l.startswith("#")]
    except (OSError, UnicodeDecodeError) as e:
        print(f"**The skips' list {skips_file} could not be read: {e}**\n")
        print(f"::error::the skips' list {skips_file} could not be read ({e}): the soak's skips are unguarded", file=sys.stderr)
        sys.exit(3)
    if not written:
        print(f"**The skips' list {skips_file} names no entry.**\n")
        print(f"::error::the skips' list {skips_file} names no entry: the soak's skips are unguarded", file=sys.stderr)
        sys.exit(3)
    if part_file is not None:
        # (the whole list is checked for a name above: a part may hold none of the skips and still be right)
        try:
            mine = {l.rstrip("\n") for l in open(part_file, encoding="utf-8") if l.strip() and not l.startswith("#")}
        except (OSError, UnicodeDecodeError) as e:
            print(f"::error::the part's list {part_file} could not be read ({e}): the soak's skips are unguarded", file=sys.stderr)
            sys.exit(3)
        written = [n for n in written if n in mine]
    unwritten = [n for n in skipped if n not in written]
    ran = [n for n in written if n not in skipped]
    if unwritten or ran:
        print(f"**The skips are not the ones written down in {skips_file}:**\n")
        for n in unwritten:
            print(f"- skipped, and not written down: `{n}`")
        for n in ran:
            print(f"- written down, and not skipped: `{n}`")
        print()
        for n in unwritten:
            print(f"::error::the soak skipped {n}, which {skips_file} does not list", file=sys.stderr)
        for n in ran:
            print(f"::error::{skips_file} lists {n}, which the soak did not skip", file=sys.stderr)
        sys.exit(3)
    print(f"Each is written down in {skips_file} ({len(written)}).")
