#!/usr/bin/env bash
# scripts/combo-spread.sh: a soak's red rows judged on two sim trees by their 17-nudge spread (docs/testing.md, the lead's
# ruling of 28 Nov). For each row it runs X's spread ([.boundproof], or [.flipproof] for a flip row) at the 17 nudges
# 293.15 -0.15 to +0.15 K on the OLD tree and on the NEW tree (each a frozen copy of sim/, through TEE_SIM_DIR), and
# prints one table:
#
#   row | event | nominal old new | over of 17 old new | median old new | bound | d median/bound | Fisher p | word
#
# The word is "same rate" or "moved", by a stated test: "moved" where the median excess moved by at least 10 % of the
# bound, or the two counts differ at Fisher's exact p < 0.05 (two-sided); else "same rate". It decides nothing else: a
# sometimes row or a finding is the reader's call (docs/testing.md).
#
#   scripts/combo-spread.sh OLD_SIM NEW_SIM ROW...
#   scripts/combo-spread.sh OLD_SIM NEW_SIM --log LastTest.log   (the log's FAILED "combo |" rows)
#
# OLD_SIM and NEW_SIM: directories holding a sim tree's files (engine.fm at their top), e.g. from
#   mkdir -p /tmp/t-old && git archive <sha> sim | tar -x -C /tmp/t-old    -> /tmp/t-old/sim
# A ROW: "<switches>|<build>|<scenario>[|<event>]" as a soak's "combo |" line names it:
#   "valve.model+boost.model+sound.model|turbo-six|pull|shift 3-2"
#   "as built|rotary-twin-na-side-port|tour|limiter"      (a corpus build as built)
#   "flip exhaust.model|turbo-six|flip"                    (a switch flipped while running: [.flipproof])
# With an event, a copy's value is that event's worst window; without one, the copy's worst window (as the soak's line).
# The 17 nudges INCLUDE the nominal 293.15 K (dT 0): its value is printed as "nominal", the draw that nominated the row.
#
# Environment: TEE_COMBO_BIN (default build-dev/bin/tee-tests-combo of this checkout), SPREAD_JOBS (parallel runs,
# default 2), SPREAD_OUT (the scratch folder, default a new mktemp -d). The harness, the judge and the content (builds,
# scenarios) are this checkout's; only the sim tree changes between the two sides. Not run by ctest or CI.
set -euo pipefail

root=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)
usage() { sed -n '2,26p' "${BASH_SOURCE[0]}" | sed 's/^# \{0,1\}//'; exit 2; }
[ $# -ge 3 ] || usage
old=$(cd "$1" && pwd); new=$(cd "$2" && pwd); shift 2
for t in "$old" "$new"; do [ -f "$t/engine.fm" ] || { echo "combo-spread: $t has no engine.fm (give the sim/ folder)" >&2; exit 2; }; done
bin=${TEE_COMBO_BIN:-$root/build-dev/bin/tee-tests-combo}
[ -x "$bin" ] || { echo "combo-spread: no $bin (build tee-tests-combo, or set TEE_COMBO_BIN)" >&2; exit 2; }
out=${SPREAD_OUT:-$(mktemp -d "${TMPDIR:-/tmp}/combo-spread.XXXXXX")}
mkdir -p "$out"
jobs=${SPREAD_JOBS:-2}
dts="-0.15 -0.13 -0.11 -0.09 -0.07 -0.05 -0.03 -0.01 0 0.01 0.03 0.05 0.07 0.09 0.11 0.13 0.15"

rows=()
if [ "${1:-}" = --log ]; then
  [ -f "${2:-}" ] || usage
  while IFS= read -r r; do rows+=("$r"); done < <(python3 -I - "$2" <<'EOF'
import sys
seen = []
for line in open(sys.argv[1], errors="replace"):
    if not line.startswith("combo |") or "FAILED" not in line:
        continue
    f = [x.strip() for x in line.split("|")]
    row = f"{f[1]}|{f[2]}|{f[3]}"
    if row not in seen:
        seen.append(row)
print("\n".join(seen))
EOF
)
else
  rows=("$@")
fi
[ ${#rows[@]} -gt 0 ] || { echo "combo-spread: no rows"; exit 0; }

# the switches' order (a flip row's index), from the case that lists them
switches=$(cd "$out" && "$bin" "the switches the program has" 2>/dev/null | sed -n 's/^combo: [0-9]* switches: *//p' | head -1)

run_one() {   # side tree index row
  local side=$1 tree=$2 i=$3 row=$4 combo build scen spec=() file="$out/$i-$side.txt"
  IFS='|' read -r combo build scen _ <<<"$row"
  if [ "$scen" = flip ]; then
    local name=${combo#flip } k=0 idx=-1
    for s in $switches; do [ "$s" = "$name" ] && idx=$k; k=$((k + 1)); done
    [ $idx -ge 0 ] || { echo "error: no switch $name" >"$file"; return; }
    (cd "$out" && TEE_SIM_DIR=$tree FLIPPROOF="$idx $build" BOUNDPROOF_DT="$dts" "$bin" "[.flipproof]" >"$file" 2>&1) || true
  elif [ "$combo" = "as built" ]; then
    (cd "$out" && TEE_SIM_DIR=$tree BOUNDPROOF="corpus $build $scen" BOUNDPROOF_DT="$dts" "$bin" "[.boundproof]" >"$file" 2>&1) || true
  else
    (cd "$out" && TEE_SIM_DIR=$tree BOUNDPROOF="$build $scen $combo" BOUNDPROOF_DT="$dts" "$bin" "[.boundproof]" >"$file" 2>&1) || true
  fi
}

echo "combo-spread: ${#rows[@]} row(s); old $old; new $new; $jobs at a time; output in $out" >&2
i=0; pids=()
for row in "${rows[@]}"; do
  for side in old new; do
    tree=$old; [ $side = new ] && tree=$new
    run_one $side "$tree" $i "$row" &
    pids+=($!)
    if [ ${#pids[@]} -ge "$jobs" ]; then wait "${pids[0]}"; pids=("${pids[@]:1}"); fi
  done
  i=$((i + 1))
done
wait

printf '%s\n' "${rows[@]}" >"$out/rows.txt"
python3 -I - "$out" <<'EOF'
import math, statistics, sys
out = sys.argv[1]
rows = [r for r in open(f"{out}/rows.txt").read().split("\n") if r]

def fisher(a, b, n=17):
    # two-sided Fisher's exact test on a of n against b of n
    k = a + b
    def p(x):
        return math.comb(n, x) * math.comb(n, k - x) / math.comb(2 * n, k)
    obs = p(a)
    return min(1.0, sum(p(x) for x in range(max(0, k - n), min(k, n) + 1) if p(x) <= obs * (1 + 1e-9)))

def read(path, event):
    copies, bound, err = {}, None, None
    for line in open(path, errors="replace"):
        f = [x.strip() for x in line.split("|")]
        if f[0] == "reference" and "the bound twice the lowest" in line:
            bound = float(line.rsplit(",", 1)[1])
        elif f[0] == "window" and len(f) >= 6:
            if event and f[2] != event:
                continue
            dT, ex, over = float(f[1]), float(f[3]), f[5] == "over"
            v = copies.get(dT, (-1.0, False))
            copies[dT] = (max(v[0], ex), v[1] or over)
        elif line.startswith("error") or "FAILED" in line and "REQUIRE" in line:
            err = line.strip()
    return copies, bound, err

print("row | event | nominal old new | over of 17 old new | median old new | bound old new | d median/bound | Fisher p | word")
for i, row in enumerate(rows):
    parts = row.split("|")
    event = parts[3] if len(parts) > 3 else ""
    o, bo, eo = read(f"{out}/{i}-old.txt", event)
    n, bn, en = read(f"{out}/{i}-new.txt", event)
    if len(o) != 17 or len(n) != 17:
        print(f"{row} | {event or 'worst window'} | NOT READ: old {len(o)} copies, new {len(n)} ({eo or en or 'see ' + out})")
        continue
    ko, kn = sum(v[1] for v in o.values()), sum(v[1] for v in n.values())
    mo, mn = statistics.median(v[0] for v in o.values()), statistics.median(v[0] for v in n.values())
    bound = bn if bn is not None else bo
    dm = (mn - mo) / bound if bound else float("nan")
    p = fisher(ko, kn)
    word = "moved" if (abs(dm) >= 0.10 or p < 0.05) else "same rate"
    nom_o, nom_n = o.get(0.0, (float("nan"),))[0], n.get(0.0, (float("nan"),))[0]
    bstr = f"{bo:.2f} {bn:.2f}" if bo is not None and bn is not None else "?"
    print(f"{row} | {event or 'worst window'} | {nom_o:.2f} {nom_n:.2f} | {ko} {kn} | {mo:.2f} {mn:.2f} | {bstr} | {dm:+.2f} | {p:.3f} | {word}")
print("the word: \"moved\" where |median new - median old| >= 0.10 x the bound, or Fisher's exact p < 0.05 on the two counts; else \"same rate\"")
EOF
