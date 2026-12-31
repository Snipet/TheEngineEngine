#!/bin/sh
# one.sh <point> <rowindex>
B=/tmp/claude-0/s/882565191540/scratchpad/bis; BIN=/tmp/claude-0/s/882565191540/scratchpad/win/build-dev/bin/tee-tests-combo
row=$(sed -n "$2p" $B/rows.txt)
TEE_SIM_DIR=$B/$1/sim TEE_CONTENT_DIR=$B/$1/content BOUNDPROOF="$row" $BIN "the nightly bound's proof: one case judged against its reference's lowest copy" > $B/out/$1-r$2.log 2>&1
