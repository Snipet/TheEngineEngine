#!/bin/sh
# one.sh <point> <rowindex>: one row of rows.txt judged by the nightly's judge at the point's sim/ and content/.
# B: the directory holding the points (B/<point>/sim, B/<point>/content) and out/; BIN: tee-tests-combo built at the window's head.
: "${B:?set B to the points' directory}"; : "${BIN:?set BIN to tee-tests-combo}"
here=$(dirname "$0"); mkdir -p "$B/out"
row=$(sed -n "$2p" "$here/rows.txt")
TEE_SIM_DIR=$B/$1/sim TEE_CONTENT_DIR=$B/$1/content BOUNDPROOF="$row" "$BIN" "the nightly bound's proof: one case judged against its reference's lowest copy" > "$B/out/$1-r$2.log" 2>&1
