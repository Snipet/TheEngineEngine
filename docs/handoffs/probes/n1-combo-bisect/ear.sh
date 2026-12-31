#!/bin/sh
B=/tmp/claude-0/s/882565191540/scratchpad/bis; BIN=/tmp/claude-0/s/882565191540/scratchpad/win/build-dev/bin/tee-tests-combo
p=$1
TEE_SIM_DIR=$B/$p/sim TEE_CONTENT_DIR=$B/$p/content EAR_DT="0 -0.07 -0.05 -0.03 0.03 0.05 0.07" EAR_OUT=$B/ear/$p $BIN "n1 ear: one gear change\, its audio and its measures" > $B/ear/$p.log 2>&1
