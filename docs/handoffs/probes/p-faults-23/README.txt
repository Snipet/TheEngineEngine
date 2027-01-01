Faulted points in the bake on the window's 23 (P, 30 Dec 19:22-19:39 UTC; for H2's E4, the idle valve's memory).
Tools: sim 42261eba, host 68a26e1a, tools b953fe4a. run.py = cams.py's chain (spark, cam, spark again from no table)
for the 31 archetypes, every tee-dyno printout kept, nothing written to content/. Its tables and keys: 84 of 84 equal
the 23's bake-maps.json 958ef458.
- Spark (42 knock bakes): one "(fault)": supercharged-v8-62, stage 1, 5900 rpm, pedal 1.00 (printout here). Order 0..7,
  3 shares: share 1 = 1700, 3800, 5900: the last point of its share; no point is cranked after it (Predict.cpp ~1076's
  re-start not reached). Lower pedals run 1000-3100 only, on fresh rigs. Its table row is 0.0* (extrapolated flat).
- Cam (14 bakes): no faults; every nan is an unmeasured half-step cell (finite cells in partial columns = the
  printout's half-step count on each build).
So no bake stage cranks an engine that has idled, on the 23.

CORRECTION (19:47 UTC, VER-S's measure): the supercharged-v8-62 5900 / 1.00 point is LIMITED, not faulted. tee-dyno's
"(fault)" prints for !cell.valid, and Bake.cpp:1145 sets cell.valid = p.valid && !p.limited. VER-S: valid 1, limited 1,
curve.faults 0, 710.3 N m. The build's Soft limiter (band 300 rpm below 6200) begins at 5900, the bake's top speed.
So the 23's bake has ZERO true faulted points (!p.valid), and one limited point. Predict.cpp ~1076's re-start runs
only on !p.valid and is never taken. The finding "the V8 faults at 5900" is withdrawn.
