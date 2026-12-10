#!/bin/sh
# docs/measurements/tools/patch-cost.sh: a patch's cost by the method (q-window-costs.md), in minutes.
#   patch-cost.sh <base commit> <base patches (space-separated, applied first; "" for none)> <patch> <builds> [scenarios]
# Two scratch worktrees (base, base + patch) under $SCR (default /tmp/q-patch-cost), git am in each, their sim/
# copied out; qbench (built by tools/build.sh in the tree it runs from) A = base, B = patched, then swapped, 5 runs a
# side of 6 s. Prints the two tables; nothing is pushed or committed.
set -e
base="$1"; pre="$2"; patch="$3"; builds="$4"; scen="${5:-drive-car,free-revs}"
root=$(cd "$(dirname "$0")/../../.." && pwd); SCR="${SCR:-/tmp/q-patch-cost}"; rm -rf "$SCR"; mkdir -p "$SCR"
for w in a b; do
  git -C "$root" worktree add -f --detach "$SCR/w$w" "$base" >/dev/null 2>&1
  for p in $pre; do git -C "$SCR/w$w" -c user.name=Q -c user.email=q@local am -q "$p"; done
done
git -C "$SCR/wb" -c user.name=Q -c user.email=q@local am -q "$patch"
date -u
"$root/build-dev/q/qbench" --a "$SCR/wa/sim" --b "$SCR/wb/sim" --builds "$builds" --scenarios "$scen" --repeat ${REPEAT:-5} --seconds 6
date -u
"$root/build-dev/q/qbench" --a "$SCR/wb/sim" --b "$SCR/wa/sim" --builds "$builds" --scenarios "$scen" --repeat ${REPEAT:-5} --seconds 6
date -u
git -C "$root" worktree remove --force "$SCR/wa"; git -C "$root" worktree remove --force "$SCR/wb"
