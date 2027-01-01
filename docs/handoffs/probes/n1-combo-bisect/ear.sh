#!/bin/sh
# ear.sh <point>: the ear probe (ear-probe.cpp.txt, built into a scratch tee-tests-combo) at the point's sim/ and content/,
# seven start nudges; writes B/ear/<point>.log (EAR, SPARK and PRE lines) and B/ear/<point>_<dT>.raw (float32 stereo 48 kHz,
# change - 0.5 s to + 1.0 s). EAR_STEM, EAR_KIND, EAR_FROM, EAR_TO as in the probe's head.
: "${B:?set B to the points' directory}"; : "${BIN:?set BIN to the scratch tee-tests-combo with the ear probe}"
mkdir -p "$B/ear"
TEE_SIM_DIR=$B/$1/sim TEE_CONTENT_DIR=$B/$1/content EAR_DT="${EAR_DT:-0 -0.07 -0.05 -0.03 0.03 0.05 0.07}" EAR_OUT=$B/ear/$1 "$BIN" "n1 ear: one gear change\, its audio and its measures" > "$B/ear/$1.log" 2>&1
