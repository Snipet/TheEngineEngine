# The probe behind item17-impact-83.csv (G, 21 Dec): how to run it again

Scratch code, filed as text (the .txt suffixes keep the build and lint off it). It is never committed under tests/.

- **g-impact-probe.cpp.txt**: copy it into tests/sim/core/ as ScratchImpact.cpp on the tree to measure, build
  tee-tests-core, copy the binary out, then remove the file. Run:
  `PROBE_LIST=<list> PROBE_SHARD=<0..3> PROBE_SOLVE=<0|1> tee-tests-core "[.scratchimpact]"`, four shards in
  parallel, each to out-<cfg>-<shard>.txt. TEE_CORE_SIM=<dir> points it at another sim/ tree (for the identity check).
  - PROBE_SOLVE sets exhaust.valveSolve through the build API (the curve) and the player's setSpec (the runs).
    For another switch, change the two lines that name exhaust.valveSolve.
  - A hidden field is NOT taken from a build file, so an A/B written into content does nothing. Set it through the
    API, or change the field's default in a scratch copy of sim/.
  - Per build: the predictor's curve at 12 points; a start and 4 s of idle (its last second); a 4 s dyno hold at full
    load at the build's peak-power speed (its last second); FLAG_FAULT counted throughout; an FNV hash of the left
    channel over the start, idle and hold.
  - About 24 s a build. The 83, three ways, take 18 minutes on four cores.
- **g-impact-analyse.py.txt**: run in the folder of the out-*.txt files (it reads s0, s1 and base). It prints the
  identity check, the medians, the five largest per measure and the changes of kind. The CSV's columns come from the
  same parse.
- **g-impact-list83.txt**: the 83 build files with exhaust.model on (paths under content/builds).
