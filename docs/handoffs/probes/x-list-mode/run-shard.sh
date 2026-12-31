#!/usr/bin/env bash
# docs/handoffs/probes/x-list-mode/run-shard.sh: one shard of the list-mode night (x-known-ceiling), for any session.
#
#   run-shard.sh <shard 1-8> <tree> [<out dir>]
#
# <tree> is a worktree of the final tree, built by the sums on IE-C's page (this script checks none: say yours in your
# message). It builds tee-tests-combo there (cmake --preset dev, as the night does), then runs this shard's pieces, each
# a case of tee-tests-combo (shard-<k>.txt: one "<case name>\t<its environment, NAME=value words, or ->" a line: a
# reference's cut, TEE_COMBO_REFERENCE=<build>/<scenario>), 4 at a time, with TEE_COMBO_LIST=1. The binary is run directly, not through ctest: each combo entry's TIMEOUT of 7200 s would stop a
# list-mode piece. It leaves ONE log, <out dir>/x-list-shard-<k>.log: a head (the tree, its sim, the binary's sha256,
# the clock), then each piece's whole output between "=== piece:" and "=== end:" lines with its exit code.
# make-held.py reads the eight logs. Running a shard is no authorship: the night is seeded, the same on any machine.
set -euo pipefail
K=${1:?shard 1-8}; T=${2:?tree}; O=${3:-$PWD}
HERE=$(cd "$(dirname "$0")" && pwd)
LIST=$HERE/shard-$K.txt
[ -f "$LIST" ] || { echo "run-shard.sh: no $LIST" >&2; exit 2; }
OUT=$(cd "$O" && pwd)/x-list-shard-$K.log
cd "$T"
[ -f build-dev/CMakeCache.txt ] || cmake --preset dev > "$OUT.cfg" 2>&1
cmake --build build-dev --target tee-tests-combo -j4 > "$OUT.build" 2>&1 || { echo "run-shard.sh: the build failed: $OUT.build" >&2; exit 1; }
BIN=$PWD/build-dev/bin/tee-tests-combo
PIECES=$(mktemp -d)
{
  echo "=== x-list-mode shard $K of 8"
  echo "=== tree $(git rev-parse HEAD), sim $(git rev-parse HEAD:sim), tests/sim/combo $(git rev-parse HEAD:tests/sim/combo)"
  echo "=== uncommitted changes: $(git status --porcelain --untracked-files=no | wc -l) files (0: the tree is its commit)"
  echo "=== binary sha256 $(sha256sum "$BIN" | cut -d' ' -f1)"
  echo "=== started $(date -u +%FT%TZ)"
} > "$OUT"
n=0
grep -v '^#' "$LIST" | grep -v '^$' | while IFS=$'\t' read -r name split; do
  n=$((n + 1))
  printf '%s\t%s\t%s\n' "$n" "$name" "$split"
done > "$PIECES/index"
run_piece() {
  local n=$1 name split rc=0
  name=$(awk -F'\t' -v n="$n" '$1 == n { print $2 }' "$PIECES/index")
  split=$(awk -F'\t' -v n="$n" '$1 == n { print $3 }' "$PIECES/index")
  local env=(TEE_COMBO_LIST=1)
  if [ "$split" != "-" ]; then
    local w
    for w in $split; do env+=("$w"); done
  fi
  # (Catch reads , [ ] * \ in a name as its spec's own: escaped)
  local spec
  spec=$(printf '%s' "$name" | sed 's/[][,*\\]/\\&/g')
  env "${env[@]}" "$BIN" "$spec" > "$PIECES/$n.out" 2>&1 || rc=$?
  echo "$rc" > "$PIECES/$n.rc"
}
export -f run_piece
export BIN PIECES
cut -f1 "$PIECES/index" | xargs -P 4 -n 1 bash -c 'run_piece "$0"'
while IFS=$'\t' read -r n name split; do
  {
    echo "=== piece: $name | env $split"
    cat "$PIECES/$n.out"
    echo "=== end: $name | env $split | exit $(cat "$PIECES/$n.rc")"
  } >> "$OUT"
done < "$PIECES/index"
echo "=== ended $(date -u +%FT%TZ)" >> "$OUT"
rm -rf "$PIECES"
echo "run-shard.sh: $OUT"
