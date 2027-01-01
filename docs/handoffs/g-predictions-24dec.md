# G: the predictions log of 24 Dec, 07:20Z to 12:09Z (rebuilt after a container restart)

Card G. Every prediction below was written to G's scratch log (`duct/predictions.md`) BEFORE its run, and every
result after it. The container restarted about 12:10Z and the scratch log was lost. This page is rebuilt from the
session's own record of each command that wrote to it: the text is the text written, and the time on each entry is
the moment that command was issued (the stamp inside an entry was read from the clock in that same command, so where
an entry says `${T}` the time in its heading is that stamp). The run logs it names (`duct/...`) were lost with it;
their figures are those quoted here and on the pages (`g-junction-step.md`, `g-leave-layout.md`,
`g-rebuild-corner.md`). Entries written before 07:20Z are on those pages already.

## Written 07:20:50Z

```
### The cases (written into wtK's TailJunctionTest.cpp at the ruled bounds), read 2026-12-24 07:2xZ
 the default case (first, five moments, 2.51): the mend 1.43 to 1.59, green; the tip 3.32 (5 of 5 over), the end's
 part out 2.75 (4 of 5), the junction's part out 2.82 (5 of 5): each red.
```

## Written 07:44:46Z

```
## The six nightly fuzz entries and [guard] on (1)+(2) under s1-guard-bounds 04e6dd49 (written 2026-12-24 07:44Z, before the runs)
Tree: 9c15a372 + the mend (52a2622d) + git am 04e6dd49 (78004803), wtGd, dev build. Predicted: ctest -R "nightly fuzz"
6 of 6 pass; every [guard] case in tee-tests-core, tee-tests-host and the host's SimHost passes. The mend's new
stores (zJ, the ramps) are not among carried()'s watched stores and stay inside the bounds of the ones they feed.
```

## Written 08:03:38Z

```
### Results, read 2026-12-24 08:03Z
 Fuzz: 6 of 6 pass (705 s, four cores; #220 241 s, #221 171 s, #223 590 s). [guard]: tee-tests-core 11 cases, 1661
 assertions, pass; tee-host-tests 4 cases, 1181 assertions, pass. Held.
 Counts (I refs, R1 = R1b to 30 to 540 instructions in 4e10): per sample of sound, tip / mend / difference:
   first   at rest 37499 / 37611 / +112 (+0.30 %); moving 36828 / 36988 / +160 (+0.43 %)
   hot vee at rest 63283 / 63521 / +238 (+0.38 %); moving 62066 / 62399 / +333 (+0.54 %)
 Under 1 % at rest and under 5 % moving: held. Not "none at rest": the checks of the ramps' counters run every sample.
```

## Written 08:04:05Z

```
## The final tree's census and ref.* (written 2026-12-24 08:04Z, before the runs)
Tree: 52a2622d (the mend and TailJunctionTest on 9c15a372; sim/ and content/ the same at the tip 03dd97ad), wtGd.
Census [.simhash] with the parts against the tip's sim: 302 of 306 identical; the same four move (h-pipe-dual,
long-tube-x-pipe, stock-quiet, truck-stack); a lower bound only (the hash's 3 s). ref.* (ctest -R '^ref\.' -LE
nightly): 43 of 43.
```

## Written 08:15:47Z

```
### Results (the final tree), read 2026-12-24 08:15Z
 Census: 306 rows each; 302 identical; the four move: h-pipe-dual, long-tube-x-pipe, stock-quiet, truck-stack. Held.
 ref.*: my written command (-LE nightly) holds 41 entries, not 43: a slip in the line above, not in the tree. 41 of 41
 pass; the two nightly ref entries (#35 block size, #38 the three rates) run after: 2 of 2. 43 of 43.
```

## Written 08:26:28Z

```
## VER-G's bang: a size leaving 0 (the layout's) while it runs (written 2026-12-24 08:26Z, before any run or code)
Probe (scratch, wtGd, not for commit): first idling, one start; at 4 s one size, at 0 in the build, written to a value
of its own (and, the other way, a size stated in the build written back to 0). Read 4-9 s: the loudest sample over the
loudest of 1-4 s of the same run (VER-G's), and the sharpest corner over the same start left alone. The 15 sizes sig
reads: primLen primD primStepAt colLen colD colVol mainLen mainD crossD resD mufSize mufLen bypassD tailLen tailD.
Predicted on the tree as it is: mainD leaving 0 over 10 times the loudest (VER-G 14.4), tailLen 3 to 8 (5.1); the
loudness the same within 5 % whatever value is written; going back to 0, mainD over 5 too (the bore glides down to
the floor before the fade). The others I cannot rank: most under 2 on first (sizes without a pipe of theirs, e.g.
crossD on one side, near 1).
The mend (XBuild::glide holds a size whose own-or-layout test differs from the owner's until build() snaps it): every
size both ways under 1.5 times the loudest; mainD's corner within 3 times its own. If a size stays over, said.
```

## Written 08:31:50Z

```
### Results, read 2026-12-24 08:31Z (duct/lz-tip.txt, duct/lz-hold.txt; the hold in duct/simLZ/sim)
 As it is: mainD leaving 0 15.15 times the loudest (both values 15.15: held, >10, the same to the digit); tailLen 4.10
 (held, 3 to 8); NEW: mufLen 3.03 (2.88 the other value); tailD 0.82 but its corner 180 times; every other size 0.75
 to 0.99. Back to 0: mainD 1.05: MISS (predicted over 5); every size 0.79 to 1.16 going back.
 With the hold: every size both ways 0.68 to 1.16 times the loudest: held (under 1.5). mainD's corner 31.40 times its
 own: MISS of "within 3". It is the rebuild's own: crossD, resD and bypassD, which build no pipe of theirs on first,
 read 31.84 on both trees, and every size leaving 0 under the hold reads 17 to 32. The corners as they are: mainD
 3523, tailLen 1796, mufLen 870, tailD 180, the rest 19 to 39.
```

## Written 08:33:40Z

```
## The leaving-0 mend, the lead's (1) to (4) (written 2026-12-24 08:33Z, before the runs; the lead's go 08:25Z)
THE LIST (spec/exhaust.fm, every field whose 0, -1 or -2 is "the layout's" or "none"): the 15 sizes sig reads by
own-or-layout (primLen primD primStepAt colLen colD colVol mainLen mainD crossD resD mufSize mufLen bypassD tailLen
tailD) and the 4 tables (primaryTo -2, collectorTo -1, sides 0, exitAt -1). No other field has such a 0 (the rest are
dials, kinds or ranges that start above 0). Element 0 written, as setSpec(path) writes it.
Probe as before, all three builds (first, archetypes/twin-cam-roadster-18, archetypes/economy-four-15), each field
leaving its layout value at 4 s and, from a build stating it, going back at 4 s.
Predicted as it is: mainD over 10 on all three (VER-G 14.4, 18.3, 20.3); tailLen 3 to 8 on all three; mufLen 2 to 5;
every other size and every table under 1.5 (the tables do not glide: a kind's rebuild); back to 0 every field under
1.5. With the hold: every field both ways under 1.5 on all three.
The case's bound, stated now: the loudest sample 4 to 9 s under 1.5 times the loudest of 1 to 4 s of the same run.
(The fade's own: crossD, resD, bypassD on first, a rebuild that builds no pipe, read 0.96.)
(3) The older exhaust: model 0 reads none of these fields (it takes its sizes from the Layout, lay->tailD etc.;
checkSpec rebuilds only for m != 0), so on a model-0 build (v8) every write leaves the sound identical to the bit to
the run left alone. The reference has no such fields: nothing to compare.
```

## Written 08:41:44Z

```
### Results (the list on three builds and v8), read 2026-12-24 08:41Z: duct/lz2-*.txt (tip = sim ac77ec9b; hold = simLZ)
 AS IT IS, leaving the layout (first / roadster / economy four): mainD 15.15 / 21.17 / 17.70 (held, over 10);
 tailLen 4.10 / 7.93 / 11.21 (MISS on the economy four, over 8); mufLen 3.03 / 6.30 / 6.93 (MISS on two, over 5);
 primD 0.96 / 1.01 / 3.37 (MISS: the economy four over 1.5); colD 0.88 / 0.99 / 1.32; every other field 0.75 to 1.11.
 Back to the layout: 0.68 to 1.44, none over 1.5 (held).
 WITH THE HOLD: every field both ways 0.68 to 1.44, except mufSize's second value (0.4): 1.07 / 1.36 / 1.50, THE SAME
 ON BOTH TREES. Read: the window 4 to 9 s holds the new steady sound, and a smaller muffler is louder; not a bang.
 My stated bound (the loudest 4 to 9 s under 1.5 x the loudest 1 to 4 s) cannot tell a bang from a louder system:
 a flaw of the bound, said. The case's bound restated below, before the case is run.
 sides: every build states sides 1, so "leaving 0" wrote what was there (exact to the bit): not tested leaving 0 on
 these three; back to 0: 0.96 / 1.03 / 1.07.
 THE OLDER EXHAUST (v8, model 0): every field, every write: the sound identical to the bit to the run left alone, on
 both trees (held). Model 0 reads none of them.
 The rebuild's own corner differs by build: first 31.8, the economy four 4.6, the roadster 0.99.

## The case's bound, restated (written 08:41Z, before the case runs): the loudest sample in the 0.5 s after the write
under 1.5 times the larger of the loudest before it (1 s to the write) and the loudest once settled (1 s after the
write to the end). A bang is in the first; a louder system is in the last. Predicted: the tip red on mainD, tailLen,
mufLen on all three and primD on the economy four; the hold green on every field both ways on all three.
```

## Written 08:56:57Z

```
### The case's first run on the hold (read 08:56Z): first and the economy four green both ways (worst 0.93 / 1.02,
 0.93 / 1.05); the roadster RED on 31 of 38 (1.51 to 1.70). Found (duct/LLScratch): on the roadster, with the write
 at 3 s, ANY rebuild reads 1.51: crossD given its own (one side: no crossover to build; the rebuild alone) 1.511, mainD
 1.521; no write 0.980; at 4 s and 5 s crossD 1.03 and 0.94. So the 1.5 is the fade's own rebuild at that moment on
 that engine, not the fault. My bound was not the lead's "no sample over the fade's own": said.
## The case's bound, restated a second time (written 08:56Z, before it runs again): for each build, the fade's own is
the same figure for crossD given its own (the builds are one-sided: the rebuild with nothing new built). Each field,
both ways: its figure under 1.5 times the larger of 1 and the fade's own. Predicted: the hold green on all three both
ways (the roadster's primD back 1.59 against 1.5 x 1.511 = 2.27); the tip red on mainD, tailLen, mufLen on all three
and primD on the economy four (tip figures in this case's windows not yet read: predicted the same fields red).
```

## Written 09:02:41Z

```
### Results (the case at the restated bound), read 2026-12-24 09:02Z: duct/LL2-*.txt
 The hold: green, 114 of 114 rows (the nightly) and 19 of 19 (the default, 38 s). Worst given its own / given back:
 first 0.93 / 1.02 (the fade's own 0.72), the roadster 1.52 / 1.70 (its fade's own 1.51, the bound 2.27), the
 economy four 0.93 / 1.05 (0.86). The tip: red on 9 rows: mainD 13.8 / 19.8 / 18.5, tailLen 5.7 / 12.7 / 11.4,
 mufLen 5.0 / 8.7 / 7.9 (first / roadster / economy four), all given their own; nothing given back. The default case
 red on the tip (13.8). primD on the economy four 0.83 at this moment (3 s): MISS of "red" (it read 3.37 written at 4
 s in the probe: the moment matters for it; not in the case's three). The roadster's tailD 1.79 on the tip, under its
 bound.

## The census for the hold (written 09:02Z, before its run): 306 of 306 identical to the tip in the hash's 3 s. A build
snaps gv to the owner's; nothing in the drive writes a size from or to the layout's; the dials do not touch gv.
```

## Written 09:19:31Z

```
### Results (census, ref), read 2026-12-24 09:19Z: census 306 of 306 identical (held); ref.* 43 of 43 (all, nightly in).
## The fuzz and [guard] over the hold (written 09:19Z, before the runs): 71cbef90 + git am 04e6dd49 in wtLZ:
 "nightly fuzz" 6 of 6; [guard] green in tee-tests-core and tee-host-tests. (The fuzz writes no size while running.)
```

## Written 09:33:09Z

```
### Result (fuzz over the hold, first run), read 09:33Z: 5 of 6; #223 (seeds 150 to 199) FAILED in 265 s. MISS of 6 of 6.
 Its output was lost (my ctest -N overwrote LastTest.log). Run alone after: passed (205 s). The seeds are fixed; the
 one check that reads the clock is the cost (Combo.cpp: share of a core over costOfR, failed over 4 R); the first run
 shared 4 cores with the exhaust cases and a build (five or six heavy processes). Likely the cost under my load, NOT
 SHOWN. Rerun: all six, nothing else running, the output kept.
```

## Written 09:39:32Z

```
### Result (the rerun), read 09:39Z: 6 of 6 (load before 0.8; #223 244 s); [guard] core 11 cases, host 4: green.
 Both patches together (wtGd: junction + leave): the leave default case 0.928 (green), the junction default 1.5911
 (as alone).
```

## Written 09:42:41Z

```
## The rebuild's own corner (about 32 on first) and N1's n1-remake-carry (2056b02e) (written 2026-12-24 09:42Z, before)
Probe: first idling, crossD written 0.05 at 4 s (a rebuild with nothing new built), the sharpest corner 4 to 9 s over
the same start left alone, and the moment of it after the write; on wtGd's sim (junction + leave) and the same with
n1-remake-carry applied. Predicted: the same with and without the carry within 5 % (N1's patch is the ENGINE's
remake, engine.fm and intake.fm; the exhaust's rebuild is its own, Exhaust::fade/apply under its 6 ms + 12 ms fade,
which N1's patch does not touch). The moment: inside the fade's 18 ms, by my reading at the fade's turn (the quiet,
where the rebuilt system starts from rest) or the start of the fade up.
```

## Written 09:43:50Z

```
### Result (the carry), read 09:43Z: duct/rc-wtGd.txt, rc-N1.txt: identical to the bit (31.97 both, the same moment):
 held. N1's carry does not reach the exhaust's rebuild.

## #223 under load, ten on the patch and ten on the tip + 04e6dd49 (the lead 09:41Z; written 09:43Z, before the runs)
Each round: #223's own command (tee-tests-combo "nightly fuzz: seeds 150 to 199 ...", --order decl, from its ctest
working directory) on wtLZ (the patch + 04e6dd49) and on wtTG (dc132538 + 04e6dd49) at once, with three loaders
(the leave case's nightly from wtGd, over and over): five heavy processes on four cores, as in the failed run. Output
kept: duct/f223/{patch,tip}-N.log, the load average each round.
Predicted: if the cost check (a clock) is the cause, both trees fail now and then, about alike; if a FLAG_FAULT or a
guard, it fails on the same seed every time on one tree. I cannot say how often: the first run failed 1 of 1 under
this load, two quiet runs passed.
```

## Written 09:44:24Z

```
## Where the rebuild's corner comes from (written 09:44Z, before the run)
Read from rc-wtGd.txt: the runs part 182 samples after the write; the fade is down by ~10 ms; near silence to 18.8 ms;
then a step 0.0006 -> 0.0096 in two samples (the fade's gain then ~0.75, by its rates). Reading: the system rebuilt
at rest radiates nothing until the first wave from the ports reaches the open end; it arrives as a front. Test: the
same crossD rebuild with the main pipe stated 2 m and 4 m in the build: the corner's moment moves by about 2 m over
the hot gas's speed (400 to 600 m/s): 3.3 to 5 ms (160 to 240 samples) later for 4 m. If it does not move, the
reading is wrong.
```

## Written 09:45:03Z

```
### Result, read 09:45Z: mainLen 2 m: the corner 33.67 at 879 samples after the write; 4 m: 9.39 at 1140. It moves
 261 samples (5.4 ms) for 2 m, 370 m/s: the band (3.3 to 5 ms) MISSED by 0.4 ms, the reading held: the corner is the
 first wave of a system rebuilt at rest reaching the open end as a front (at 4 m after the fade is fully up: the
 fade up ends ~1050 samples after the write). The front is softer through the longer pipe (9.4 against 33.7).
```

## Written 10:42:01Z

```
### Result (#223 x 20 under load), read 2026-12-24 10:41Z: duct/f223/ (rounds.txt, patch-N.log, tip-N.log)
 20 of 20 pass: the patch 10 of 10, the tip + 04e6dd49 10 of 10; load average 4.8 to 5.1 on four cores each round,
 302 to 359 s a run (the failed run took 265 s). No row anywhere not "ok" (no FLAG_FAULT, no guard, no cost). The
 heaviest build of the entry, random 158: 2.03 to 3.09 R on the patch, 2.07 to 3.95 R on the tip, against the cost
 check's 4 R (quiet: 2.28 R). Not reproduced; cause not shown. The cost of seed 158 under load comes within 1 % of the
 bound on the tip: the clock check is the one near its edge.
```

## Written 10:55:06Z

```
## VER-G's LOW on g-junction-step: the losses' part held by no case (written 2026-12-24 10:55Z, before the run)
Probe (wtGd LossProbe, scratch): six sizes stated in the build and typed to 4/3 at 4 s at idle, five starts, the
sharpest corner over the same start left alone; the mend (with the landing's clearing) against the losses set at once
(duct/simLB: areaLoss's ramp off). first and the hot vee. Predicted: at least one size reads 1.3 times or more higher
with the break on one engine (a primary's or the collector's bore: the junctions with an area change of their own);
I cannot rank them. If none does, the losses' part may not be worth its code, and that is said.
```

## Written 11:01:03Z

```
### Result (the losses at idle), read 11:01Z: duct/loss-*.txt: the break reads THE SAME AS THE MEND to four places on
 every size on both engines (first tailD 1.4713 both; the hot vee colD 1.0966 both). MISS. At idle the junctions'
 area losses (with the flow squared) are too small for their step to show.
## The losses under load (written 11:01Z, before the run): the same probe with the throttle at 1 on the bench (the
engine near its top), first and the hot vee. Predicted: the break reads at least 1.1 times the mend on colD or tailD
on one engine. If not, the losses' part holds nothing this measure sees anywhere, and I put to the lead whether it
stays (VER-G's "a case, or a line that no case can hold it").
```

## Written 11:12:09Z

```
### Results, read 11:12Z: the losses under full throttle: the break the same as the mend on every size (MISS of 1.1).
 first, mainD typed: the mend's and the break's sound identical to the bit (431616 samples); with EVERY area loss set
 to 0 (duct/simL0) the sound is ALSO identical to the bit: on first the junctions' area losses do not reach the sound.
 The geometry-in-place cases with the landing's clearing and moveJ in readRaw: 25 of 25 (11627 assertions); with the
 clearing only, 4 fields left (exh.prim[].zJN: the older pipes, readRaw); before, 105 assertions red.
## The WHOLE default tier (my miss: not run before; written 11:12Z, before the runs)
(a) g-junction-step v2: 9c15a372 + 39724379 + f88523e6 + 7ad282e4 (wtJS), ctest -LE nightly: every entry passes but
the known reds of the tree as it is (host.sim.bakes, as S1 found on its tree, if still red on the tip). (b)
g-leave-layout: dc132538 + 86f340e9 + 71cbef90 (wtLZ reset to it): the same. Each tier's known reds read off the tip's
own (main repo) if any show.
```

## Written 11:42:37Z

```
### Result (tier a), read 11:42Z: g-junction-step v2 (wtJS 7ad282e4): 1046 of 1047; the red: host.sim.bakes (the shipped
 V12's knock table keyed to the program: any simulator change makes it stale until the keys' bake; S1's had it too).
 Held. v2 patch: duct/jpatch/g-junction-step-v2.patch sha256 99666ab2...d6fc, git am on 9c15a372: tree 26535f2c,
 sim 49c80400; applies on the tip 32e30114 and over g-leave-layout, and leave over it.
## v2's census (written 11:42Z, before): 302 of 306 identical to the tip, the same four (the clearing touches no sound).
```

## Written 12:09:38Z

```
### Results, read 12:09Z: tier (b) g-leave-layout: 1047 of 1048, host.sim.bakes red, the same 5 REQUIREs
 (knockLimitCurrent): held. v2's census: 302 of 306, the same four: held. ref.* nightly two on v2: 2 of 2 (43 of 43).
## v2's fuzz and [guard] over 04e6dd49 (written 12:09Z, before): 6 of 6 and green, on a quiet machine.
```

## Written 12:30:40Z (after the rebuild of this page: written here directly)

```
## g-junction-step v3 (d03f33a, tree 5a27d6b): its checks (written 2026-12-24 12:30Z, before the runs)
v3 is v2 with the area-loss ramp out; on first that ramp's sound was identical to the bit, so: the whole default
tier 1046 of 1047 (host.sim.bakes only); the census 302 of 306, the same four (h-pipe-dual, long-tube-x-pipe,
stock-quiet, truck-stack; whether all four still move without the losses' part is the one thing I cannot say:
their move came from part 1, which held both the impedance and the losses); ref.* 43 of 43; the junction cases:
the default first worst 1.5911 as before (to four places), the nightly green at 2.51 / 2.12 / 2.06; over 04e6dd49 the
six fuzz entries 6 of 6 and [guard] green.
```

## Written 13:08:44Z: v3's results so far

```
v3 (d03f33a): the whole default tier 1052 of 1053, the red host.sim.bakes (the 5 knockLimitCurrent REQUIREs):
held. (1053 entries here against 1047 on v2's tree, the same base: this container's rebuilt toolchain lists 6
more; not looked into.) The census: 302 of 306, the same four: held (the four still move without the losses' part).
ref.* nightly two: 2 of 2 (with the tier's 41: 43 of 43). Running: the junction cases, then fuzz and [guard].
```

## Written 13:38:41Z: v3's last results, and the breaks' table predicted

```
v3: the junction cases: default first worst 1.5911 (as v2, to four places: held); nightly worst first 1.6759,
roadster 1.4164, hot vee 1.4407, all under 2.51 / 2.12 / 2.06 (held). Over 04e6dd49: the six fuzz entries 6 of 6
(quiet), [guard] core 11 cases and host 4 green (held).
The hot vee's worst, 1.44, is over the first filing's highest (1.37). v3 differs from v1 by the losses' ramp out and
the landing's clearing (no sound by construction): so the breaks' table also runs v2 (the losses' ramp in) beside v3.
THE BREAKS (each a sim copy of v3, run through TailJunctionTest's default and nightly cases, the largest difference
from v3's own figure, any row): (a) a node solving with zJ and sending with z; (b) the end's kOut/kIn out of the
move; (c) zJInc halved; (d) dLast kept at a new end; and v2. Predicted: (b), (c) and (d) to the bit or nearly
(VER-G: they pass); (a) small and not zero; v2 against v3: the same to four places on first (shown before), on the
hot vee within 0.1 of v3's worst. If v2 reads the hot vee's 1.37 where v3 reads 1.44, the losses' ramp did something
the probe did not see, and that is said.
```

## Written 13:40:00Z: g-leave-layout's per-field bounds (VER-G's LOW): predicted before the probe

```
Probe (scratch, wtLZ LZFieldScratch, the case's own figure): tailD and primD given their own at 0.4, 0.7 and 1.0 of
their range, ten write moments 80 samples apart, first / the roadster / the economy four; on the tip's sim, the mend,
and the mend with that one field back on the old glide (the break). The bound drawn per field from the mend's own ten
by the week's rule, max(mean + 6 sd, 1.5 x highest).
Predicted: the mend at every value near its build's fade's own (first 0.7, the roadster 1.5, the economy four 0.9),
its rule bound so near 1.5 x the fade's own; the tip, and each break, rising with the value: at 0.4 of the range
already over the mend's rule on the roadster for tailD (VER-G read 2.5 by its own measure) and for primD (4.4); at
1.0 of the range over it on all three for both. If a break stays under its field's bound at every value on a build,
no value of that size can hold it there, and that is said.
```

## Written 14:20:29Z: the per-field probe, read (tip / mend)

```
tip | first | exhaust.tailD 0.40 of range | mean 0.819 sd 0.073 worst 0.974 | rule 1.461
tip | first | exhaust.tailD 0.70 of range | mean 0.959 sd 0.180 worst 1.344 | rule 2.040
tip | first | exhaust.tailD 1.00 of range | mean 1.043 sd 0.152 worst 1.292 | rule 1.958
tip | first | exhaust.primD 0.40 of range | mean 1.293 sd 0.388 worst 1.778 | rule 3.621
tip | first | exhaust.primD 0.70 of range | mean 1.153 sd 0.393 worst 1.625 | rule 3.511
tip | first | exhaust.primD 1.00 of range | mean 0.887 sd 0.324 worst 1.274 | rule 2.832
tip | archetypes/twin-cam-roadster-18 | exhaust.tailD 0.40 of range | mean 1.144 sd 0.221 worst 1.756 | rule 2.634
tip | archetypes/twin-cam-roadster-18 | exhaust.tailD 0.70 of range | mean 1.370 sd 0.364 worst 1.989 | rule 3.554
tip | archetypes/twin-cam-roadster-18 | exhaust.tailD 1.00 of range | mean 1.429 sd 0.471 worst 2.224 | rule 4.255
tip | archetypes/twin-cam-roadster-18 | exhaust.primD 0.40 of range | mean 1.023 sd 0.185 worst 1.523 | rule 2.284
tip | archetypes/twin-cam-roadster-18 | exhaust.primD 0.70 of range | mean 0.834 sd 0.179 worst 1.271 | rule 1.911
tip | archetypes/twin-cam-roadster-18 | exhaust.primD 1.00 of range | mean 0.693 sd 0.182 worst 0.937 | rule 1.784
tip | archetypes/economy-four-15 | exhaust.tailD 0.40 of range | mean 1.530 sd 0.370 worst 2.077 | rule 3.748
tip | archetypes/economy-four-15 | exhaust.tailD 0.70 of range | mean 1.611 sd 0.278 worst 1.939 | rule 3.279
tip | archetypes/economy-four-15 | exhaust.tailD 1.00 of range | mean 1.790 sd 0.429 worst 2.318 | rule 4.364
tip | archetypes/economy-four-15 | exhaust.primD 0.40 of range | mean 0.943 sd 0.146 worst 1.150 | rule 1.821
tip | archetypes/economy-four-15 | exhaust.primD 0.70 of range | mean 0.769 sd 0.096 worst 0.897 | rule 1.345
tip | archetypes/economy-four-15 | exhaust.primD 1.00 of range | mean 0.734 sd 0.099 worst 0.844 | rule 1.326
mend | first | exhaust.tailD 0.40 of range | mean 0.812 sd 0.066 worst 0.973 | rule 1.460
mend | first | exhaust.tailD 0.70 of range | mean 0.992 sd 0.111 worst 1.092 | rule 1.655
mend | first | exhaust.tailD 1.00 of range | mean 1.135 sd 0.216 worst 1.512 | rule 2.434
mend | first | exhaust.primD 0.40 of range | mean 0.770 sd 0.065 worst 0.878 | rule 1.317
mend | first | exhaust.primD 0.70 of range | mean 0.643 sd 0.042 worst 0.694 | rule 1.040
mend | first | exhaust.primD 1.00 of range | mean 0.564 sd 0.098 worst 0.688 | rule 1.154
mend | archetypes/twin-cam-roadster-18 | exhaust.tailD 0.40 of range | mean 1.125 sd 0.170 worst 1.568 | rule 2.352
mend | archetypes/twin-cam-roadster-18 | exhaust.tailD 0.70 of range | mean 1.369 sd 0.364 worst 1.995 | rule 3.553
mend | archetypes/twin-cam-roadster-18 | exhaust.tailD 1.00 of range | mean 1.422 sd 0.491 worst 2.275 | rule 4.369
mend | archetypes/twin-cam-roadster-18 | exhaust.primD 0.40 of range | mean 1.014 sd 0.170 worst 1.478 | rule 2.218
mend | archetypes/twin-cam-roadster-18 | exhaust.primD 0.70 of range | mean 0.829 sd 0.164 worst 1.228 | rule 1.841
mend | archetypes/twin-cam-roadster-18 | exhaust.primD 1.00 of range | mean 0.691 sd 0.183 worst 0.935 | rule 1.787
mend | archetypes/economy-four-15 | exhaust.tailD 0.40 of range | mean 1.040 sd 0.134 worst 1.236 | rule 1.854
mend | archetypes/economy-four-15 | exhaust.tailD 0.70 of range | mean 1.487 sd 0.355 worst 1.930 | rule 3.618
mend | archetypes/economy-four-15 | exhaust.tailD 1.00 of range | mean 1.745 sd 0.460 worst 2.287 | rule 4.507
mend | archetypes/economy-four-15 | exhaust.primD 0.40 of range | mean 0.931 sd 0.138 worst 1.126 | rule 1.758
mend | archetypes/economy-four-15 | exhaust.primD 0.70 of range | mean 0.759 sd 0.093 worst 0.878 | rule 1.317
mend | archetypes/economy-four-15 | exhaust.primD 1.00 of range | mean 0.733 sd 0.101 worst 0.844 | rule 1.337

MISS of the prediction: the tip does not rise with the value; at the case's moment the tip and the mend are
near on most rows. Two rows tell them apart by the mend's own rule: primD 0.4 of range on first (rule 1.317, the
tip's worst 1.778) and tailD 0.4 on the economy four (rule 1.854, the tip's worst 2.077). Next: the two breaks there.
```

## Written 14:25:31Z: the breaks' table as read, and two checks predicted

```
Against v3 over 230 rows of its own cases (default 5 + nightly 225), the largest difference (four places):
v2 (the losses' ramp in) 0 on all 230: so the hot vee's 1.44 is not the losses' ramp; (a) node sends with z: 0 on
all 230; (b) the end's kOut/kIn out of the move: 0.378 (the hot vee, 1.0627 against 1.4407), none identical;
(c) zJInc halved: 0.560 (the hot vee), none identical; (d) dLast kept at a new end: 0 on all 230.
Predicted, two checks: (a) the census with (a)'s sim against v3's: the four parts files that move their sizes in the
hash's drive differ (zJ is not z while an area moves): small, not zero. (d) a rebuild (crossD 0.05 written at idle on
first, the rebuild probe): (d) differs from v3 (a new end's first design ramps from the last build's coefficients
when dLast is kept): small, not zero. If either is identical to the bit, its code goes out, by the lead's rule.
```

## Written 14:32:53Z: the two checks as read; one more predicted

```
(a) node sends with z: the census against v3: 1 of 306 moves (parts/exhausts/h-pipe-dual): small, not zero (held).
(d) dLast kept: the crossD rebuild on first, the roadster, the economy four: IDENTICAL TO THE BIT to v3 (MISS). But
crossD's rebuild keeps the tail's bore, so no end is redesigned at another bore. Predicted: a rebuild that gives the
tail's bore its own (tailD 0.05 written at idle, the same probe) differs from v3 with dLast kept. If it is identical
too, (d)'s code goes out.
```

## Written 14:33:36Z: (d) as read

```
(d) dLast kept: a rebuild giving the tail's bore its own (tailD 0.05 at idle): IDENTICAL TO THE BIT to v3 on all
three builds (MISS). Why, by reading: a rebuilt end's design ramps 16 samples from the last build's coefficients, but
the new system is built with every pipe at rest, and its first wave reaches the open end milliseconds after (the
rebuild's front, 9 ms on first): the ramp is over before anything reaches it. So (d)'s two lines in XNet::open go out
(the lead's rule: to the bit). (a) stays (the consistent form; 1 census file to the bit), with a line in the code.
That is v4: v3 less those two lines, plus (a)'s comment; its checks again.
```

## Written 14:38:46Z: g-junction-step v4 and g-leave-layout v2, their checks predicted

```
v4 (136fb48, tree 89e9370) is v3 less two lines shown to the bit on a rebuild: every figure as v3's to the bit: the
whole tier every entry but host.sim.bakes; the census 302 of 306, the same four; ref.* 43 of 43; the cases' rows
equal to v3's on all 230; over 04e6dd49 the six fuzz entries 6 of 6, [guard] green.
g-leave-layout v2 (9c32404, tree ebe27bf, its sim as filed): the whole tier every entry but host.sim.bakes; the
nightly leavezero cases green (the three builds both ways, and the two rows of their own bounds).
```

## Written 14:59:37Z: v4 read so far

```
v4 (136fb48): the whole default tier 1052 of 1053, the red host.sim.bakes (held). The census, the cases, the fuzz
and [guard] running. The area loss: areaLoss came in with the builder itself, 0a630f03 (24 Nov).
```

## Written 15:30:55Z: the area loss inert? (the lead 11:22Z (3)), predicted

```
The census ([.simhash], the parts, 306 files) with every builder area loss at 0 (areaLoss kf and kr times 0, on the
tip's sim) against the tip's: I cannot predict a count. first is identical to the bit; the 192 older-exhaust files
are identical by construction (model 0 does not call areaLoss). Predicted: most builder files identical; a few move
(those whose branch has a smoothed drive and a flow through an area change at idle). If none of 114 moves: inert
everywhere in the census's 3 s drive.
```

## Written 15:53:33Z: the area loss's census, as read (two invalid runs first, said)

```
Two first runs were INVALID: my edit's anchor did not match the tip's areaLoss (it was the patched form's), then
matched three lines (bKf is also set directly with fixed coefficients elsewhere); each time the "zero" sim was the
tip's own and "0 moved" meant nothing. With areaLoss's own two lines times 0: 7 OF 306 MOVE:
archetypes/inline-five-turbo-rally, archetypes/rotary-twin-na-side-port, archetypes/two-stage-cam-20, their three
parts/engines copies, parts/exhausts/stock-quiet. So the area loss is NOT a dead term: it reaches the sound where it
acts, and on first (and the other 299 in this drive) it does not. My reading, not shown: on first every junction
areaLoss is called at joins pipes of one area (e = 0, so both losses are 0). AND: the losses' ramp was judged out on
first and the hot vee only; on these 7 it may act. Not measured.
```

## Written 15:57:11Z: leave v2's tier as read; the rebuild's cost by count, predicted

```
g-leave-layout v2 (9c324046): the whole default tier 1053 of 1054, the red host.sim.bakes (held). Its nightly running.
THE COST OF A SECOND SYSTEM, by count (valgrind cachegrind, a start then 1 s and 2 s of idle, differenced: per sample
= (R2 - R1) / 48000): the sim as v4 against the same with the builder's per-sample work (b.read, b.step) run twice:
the difference is one more system's instructions a sample. Builds: exhausts/dual-x-resonated-valved (the heaviest
exhaust I know of), first, the hot vee. Predicted: one more system adds 30 to 60 % of the whole sample's instructions
(the exhaust is most of the engine's sample on a builder build), most on the dual X.
```

## Written 16:09:09Z: (d) where its reason is weakest (the lead, 14:39Z), predicted

```
The rebuild probe (a write that rebuilds, at idle; the output's hash and its sharpest corner), v3's sim (the two lines
in) against v4's (out), with the tail stated 0.02 m and 0.05 m long (some 0.04 and 0.1 ms of travel: 2 and 5 samples
at 48 kHz, 4 and 10 at 96: under the end's 16-sample ramp), at 48 and 96 kHz, the rebuild by tailD 0.05 (the end
redesigned at another bore) and by crossD 0.05, on first, the roadster and the economy four. Predicted: identical to
the bit everywhere: the new system starts at rest, and a first wave still has the whole system from the ports to
cross before it reaches the end, however short the tail. Form 3 (not built) is said on the page by reading only.
```

## Written 16:11:14Z: (d) where its reason is weakest, as read

```
48 runs (48 and 96 kHz; tails 0.02 and 0.05 m; the rebuild by tailD 0.05 and by crossD 0.05; first, the roadster, the
economy four; v3 and v4): in all 24 pairs v3's and v4's output hashes are identical (held). So (d) out stands. With
VER-G's 54 rebuilds against it (another muffler, exits, sides, a bypass, two rebuilds 5 ms apart, rebuilds 20 and 60 ms
into a glide: 138 of 138 the same bits). Form 3 is not built: by reading, a new system there runs ahead silently for
30 to 60 ms before it is heard, so a stale end design would have ramped out long before; its own check comes with it.
```

## Written 16:11:51Z: the three-pass muffler case (the lead 13:39Z and 15:53Z; VER-G's drive), predicted

```
Rows: (1) first with exhaust.mufKind 3, mainD stated 0.055, typed to 4/3 (0.0733) at 4 s, idle on the bench; (2) the
same held at 3000 rpm (engine dyno), half throttle; (3) archetypes/inline-five-turbo-rally (one of the seven where the
losses act), its main pipe's bore stated 0.055 and typed 4/3 at 4 s, idle. The sharpest corner 4 to 9 s over the same
start left alone, ten starts 80 samples apart, on v4 (the bound drawn per row from these ten by the week's rule), on v2
(the losses' ramp back) and on the tip. Predicted: v4 near the tip (VER-G: 1.15 and 0.90 against 1.26 and 0.89); v2
red on rows 1 and 2 by more than twice the drawn bound (VER-G: 4.70, 5.48); row 3 I cannot say: v2 red there too if
the rally five's muffler is one whose turn adds its loss after areaLoss.
```

## Written 16:13:49Z: the four fields a rebuild in a glide leaves (VER-G's LOW, the lead's 13:39Z (4)), predicted

```
VER-G's drive on first: exhaust.tailD 0.05 at 4 s, 0.065 at 5 s, exhaust.mufLen 0.5 at 5.02 s (a rebuild while the
tail glides); then at 6 s every builder duct's zJTo and zJInc and every end's rTo and rInc read from the instance.
On v4: some not 0 (VER-G). The mend: Duct::clear also clears zJTo and zJInc (zJ = z already lands it); XEnd::clear
first lands a ramp under way (its last step, then the clearing v4 already does on landing). Predicted with it: all 0;
the output of that drive identical to the bit to v4's (VER-G: "the sound the same to the bit"); the census 306 of 306
identical to v4's.
```

## Written 16:14:52Z: the four fields, as read

```
VER-G's drive on first (tailD 0.05 at 4 s, 0.065 at 5 s, mufLen 0.5 at 5.02 s), 588 fields read at 6 s: v4 leaves 2
not 0 (exh.b.net.d[59].zJTo 184869, .zJInc -5.24; no end's rTo or rInc in this drive); with the mend, 0 (held); the
output's hash the same on both, 861c81e6c2a94c94 (held: the sound unchanged by the mend). The census is next.
```

## Written 16:33:56Z: v5's and g-rebuild-glide's checks, predicted

```
v5 (4e4aa537, sim v4's): the whole tier every entry but host.sim.bakes (one entry more: the three-pass default case);
the junction nightly green (the tail rows as v4's to the bit; the three-pass rows as the probe's, 1.20 and 1.75).
g-rebuild-glide (d84625a5): the whole tier every entry but host.sim.bakes (one more: its own case); the census 306 of
306 identical to v4's sim (the mend acts only at a rebuild in a glide; the census's drive has none) and so 302 of 306
against the tip, the same four; ref.* 43 of 43; the junction cases as v5's to the bit; over 04e6dd49 the six fuzz
entries 6 of 6 and [guard] green.
```

## Written 16:55:29Z: v5's tier, as read

```
v5 (4e4aa537): the whole default tier 1052 of 1053, the red host.sim.bakes (held). MISS of "one entry more": the new
default case runs inside exhaust.engine-2, no entry of its own. Its nightly running.
```

## Written 17:47:15Z: g-rebuild-glide's tier, as read: A RED

```
g-rebuild-glide (d84625a5): the whole tier 1051 of 1053: host.sim.bakes, and "core: geometry in place: a listed
engine's displacement lands on the fresh start's engine to the bit" (MISS). The fields: exh.b.net.ends[0]'s design
(r.b0 to a2, kOut, kIn) and its move (rN in place 0, the fresh start 16; rTo, rInc): the fresh start is mid-move at
the snapshot, the engine in place has had its move landed by the mend's XEnd::clear. So landing a move in clear changes
state the geometry cases hold to the bit; and the end's rTo/rInc mid-move are in use, not left behind (VER-G's drive
left none of them; only one pipe's zJTo and zJInc). Census done before the stop (not read: the patch changes). The
run stopped. Next: the mend reduced to Duct::clear's two lines, which clear only fields dead once zJ = z, zJN = 0.
```

## Written 17:48:08Z: g-rebuild-glide remade (Duct::clear's two lines only), its checks predicted

```
38e50744 (cd223d26 the sim, the case as before): the geometry case that was red now green (9 assertions); the case
0 of 588. Predicted: the whole tier every entry but host.sim.bakes; the census 306 of 306 identical to v4's sim (the
two lines clear fields nothing reads); 302 of 306 against the tip, the same four; ref.* 43 of 43; the junction cases as
v5's to the bit; the fuzz 6 of 6 and [guard] green over 04e6dd49.
```

## Written 17:50:17Z: v6 and g-rebuild-glide over it, their checks predicted

```
v6 (a7911196; sim v3's, c4a2bd17): the three-pass case's rows as on v4 (first is no open stack: v3 and v4 the same
bits there): 1.20 and 1.75, green; the exhaust's default entries (ctest -R ^exhaust. -LE nightly) all pass.
g-rebuild-glide over v6 (e407db1e): the whole tier every entry but host.sim.bakes; the census 306 of 306 identical to
v3's sim and 302 of 306 against the tip, the same four; ref.* 43 of 43; the junction cases as v6's; its own case 0 of
588; over 04e6dd49 the six fuzz entries 6 of 6 and [guard] green.
```

## Written 18:15:04Z: g-rebuild-glide over v6 (e407db1e): its tier, as read: A RED (the case's own)

```
The whole tier 1051 of 1053: host.sim.bakes, and exhaust.engine-2: MISS. The red is the glide patch's own case: on
v6's tree, at 6 s, ends[0] is still in a design move (its rTo and rInc in use: 14 fields), and the case counted
fields in use as left behind. What is "left behind" is a move's target and step once its count says it has ended
(zJN 0, rN 0). The case is mended to that (tests only); the run stopped; the patch's checks run again on it.
```

## Written 18:18:55Z: g-rebuild-glide remade (both halves, fd0da2f7), its checks predicted

```
On a7911196 with Duct::clear's half and XNet::open's: the whole tier every entry but host.sim.bakes (exhaust.engine-2
green); the census 306 of 306 identical to v6's sim (v3's: nothing reads a move's target or step once its count is 0),
302 of 306 against the tip, the same four; ref.* 43 of 43; the junction cases as v6's; over 04e6dd49 the six fuzz
entries 6 of 6 and [guard] green.
```

## Written 18:22:40Z: form 3's code (the new system run ahead, then crossed over), predicted before any code

```
Drive: X's (first at a warm idle on the bench, exhaust.crossD 0.05 written at 4 s; a one-sided build: the signature
changes, nothing new is built). Run-ahead 50 ms, crossover 12 ms. Predicted against today's rebuild:
- the front: the sharpest corner from the write to 0.5 s after, over the same start left alone: today 32; form 3
  under 3 (the front passes while the new system is silent);
- the hole: the least rms over 5 ms windows in the 0.1 s after the write, over the same windows left alone: today
  about 0.04; form 3 at least 0.7 (the old system heard throughout);
- X's window (the excess over its firing periods at the tailpipe, over copies): today 8.32 against 1.95; form 3
  under 1.95 (X to read it: I cannot run X's judge);
- the books: over the crossover the mass into each system from the ports equal to 1e-6 of it (the same qe into both);
- finish then next: edits 30 ms apart, five of them: never more than two systems; the heard switches each after a
  full run-ahead; the last edit's description heard at the end;
- the peek: during the run-ahead no rotor state and no houseSeen moved by the shadow (a turbo build: the rotor's
  speed the same to the bit with the shadow's calls on as off).
At rest and in every drive without such an edit: the same to the bit (the census 306 of 306 against the tree under).
```

## Written 18:28:34Z: form 3's first read (scratch, wtF3 on g-rebuild-glide)

```
first, crossD 0.05 written at idle, three starts (0, 400, 800 samples):
  the tree under (today's fade): the corner 34.58 / 45.41 / 8.73 times the same start alone (at 904 samples); the
  hole's least (rms over 5 ms, 0.1 s after the write) 0.028 / 0.031 / 0.077 of alone;
  form 3: the corner 1.09 / 0.95 / 1.86; the hole's least 0.792 / 0.834 / 0.821. HELD (under 3; at least 0.7).
On the way, a bang of my own: the first form 3 copied the builder whole (b2 = b), and a pipe's wave stores are
pointers made at setup (Duct::configure's calloc), so the two systems wrote the same waves: 3586 to 5896 times, 207
samples after the write. Mended: b2 keeps its own stores (held in a small module across the copy) and takes the waves
of the pipes in use into them.
```

## 18:42Z form 3, the corner on a graph-changing edit (mufKind 3 on first): what it is

No prediction was written before this run; it is a reading, not a test.
The probe now also reads the given build's own corner (the build made with
mufKind 3, no write) against alone: **20.79**. So the 41× "corner" was measured
against the wrong floor: a three-pass muffler's own sound has 21× the second
difference of the chambered one. Against the larger of alone and given the
written run reads **1.97, 0.52, 1.93** (pre 0, 400, 800). So the crossover's end
is about twice the new sound's own sharpest step, not 41×. The corner metric for
an edit that changes the sound is from here max(alone, given), and it will be
stated so on the page. Whether 2× is a tick is still open: the bound will be set
from the rows of edits that do not change the graph before it is read.

## 18:45Z correction to 18:42Z: the given build is NOT the floor

Read by eighths of a second after the write (first, mufKind 3), the written run settles
at 2.5–3.2 times alone's corner, the given build (mufKind 3 from the start) at 17–25.
Their rms agree (1.00–1.05) but they differ by 19–23 % of the given's rms. The tree
under (no form 3) settles at the same 2.3–2.8 and differs from the given by the same
23 %. So a three-pass muffler made by a rebuild is not the one made from the start:
that is today's sim, not form 3, and it is reported apart. The given build cannot be
the floor for this edit. Against the written run's own settled corner (about 2.8),
form 3's 41 at the crossover's end is a real step, about 15 times; the tree under
reads 107 at 927 samples. The 18:42Z "1.97 against the larger" is withdrawn.

## prediction, before the run: does form 3's 41 follow the crossover's end?

Sim copy with xfCross 0.024 s (1152 samples) in place of 0.012. If the step is made at
the crossover's end, it moves from about 3040 to about 3616 samples (±60) and stays
over 10 times alone. If it stays near 3040, it is the new system's own, not the end's.

Read (18:46Z–18:47Z): the step stays at 3040 (3035–3041) and halves: 20.81, 5.41, 20.65 (were
41.00, 10.79, 40.13). So it is not the crossover's end. Doubled, the crossover runs
2416–3568 and g at 3040 is 0.54, and 0.54 × 41 ≈ 22. So it is the new system's own
step at a fixed time after the write, heard by the share g gives it.

Prediction, before the run: with xfAhead 0.10 s (4800) in place of 0.05, the new
system's step at 3040 falls in the run-ahead, unheard: the first eighth's corner falls
under 4 times alone (the settled 2.5–3.2), unless it has a twin later.

Read (18:47Z–18:48Z): with xfAhead 0.10 s the step moves to 5436–5442 (29.40, 40.21, 18.77).
With the run-ahead doubled it moved, and with the crossover doubled it did not. So it
comes a fixed 624 samples (13 ms) after the crossover BEGINS, in the new system's
share. (The 18:5x read "a fixed time after the write" is wrong: it was a fixed time
after the crossover's start.)

Prediction, before the run, two sim copies:
(i) "nearz": the ports keep hearing the old system's near and z through the whole
    crossover (no blend of the coupling). If the step is the coupling's, the first
    eighth falls under 4 times alone.
(ii) "engview": the engine's other views of the system (tUse, faceP, gasTemperature,
    exhaustSides) stay the old system's until the crossover ends. If the step is
    one of those, (ii) falls under 4.
I expect (i): the coupling is the only thing that changes what the engine's ports see
at the crossover's start by the share g.

Read (18:48Z–18:49Z): both (i) nearz and (ii) engview read the same bits, 41.00, 10.79 and
40.13. Neither is it; my expectation (i) missed.

The reading since: first.json is turbocharged. In turbinesTwo the shadow takes the
downpipes' and gates' ANSWERS the heard system was given (from the heard system's
waves), not answers to its own waves. That's right only while the two are the same
downstream; a muffler's kind is downstream. At the crossover's start the new system
becomes the heard one and gets its own answers at once: a step at its downpipe's end,
and it reaches the tail some 13 ms later.

Prediction, before the run: give the shadow a peek of its own (Boost::downpipePeek and
gatePipePeek: the same solve, no state moved, BoostEnd's ratio put back: lent, N2's
files, for N2 to read) and the first eighth falls under 4 times alone on first's
three. A non-turbo build's mufKind edit (the economy four) read 2.64–2.81 already,
which is consistent.

(Stamps: four headings above were first written as guesses, "18:5xZ", "19:0xZ",
"19:1xZ" and "19:0xZ correction". The clock read 18:46Z to 18:49Z for them; they
are put right in place.)

Read (18:49Z), the downpipe and gate peeks alone: 21.50, 4.13, 10.65 at 3036–3042.
Half the step, not under 4: the prediction missed in part. What was left: the
turbines' one state (housings, rotor, downpipes' sources) moved on the old system's
waves all through the run-ahead and on the new one's from the crossover's first
sample.

Read (18:50Z), with the peeks AND the state moved on the two systems' waves crossed
over by g (each system given the answer to its own waves; at g 0 this is the
run-ahead's own call, bit for bit by reading: answer() is solve()'s return):
first eighth 3.40, 2.60, 2.56, the settled 2.5–3.2. Under 4 on first's three.

## 18:54Z my probe's fault: the write was not the given build's edit

Rows read at 18:51Z–18:53Z, the turbines handed over by g (5 ms windows; first eighth
over alone): crossD on first 1.03, 0.96, 0.90; the roadster 0.98, 0.99, 0.98; the
economy four 1.02 (×3); the hot vee 0.80, 0.90, 0.97 (was 1.52–2.37), its hole
0.54–0.63. mufKind: first 3.40, 2.69, 2.68; the economy four 2.64, 2.66, 2.81; the
roadster 2.68, 2.43, 2.61; the hot vee 1.61, 12.19, 6.42 (two lone 32-sample spikes,
at 3298 and 2904).

Then a fault of my own: EnginePlayer::setSpec(path, v) writes element 0 only, and
the probe's given build sets both of mufKind's two. So "written" and "given" are not
the same edit, and the 18:45Z "a rebuilt three-pass is not the given one: today's
sim" is UNFOUNDED: withdrawn until measured with the same edit.

Prediction, before the run: written with both elements, the written run settles where
the given does (eighths within 25 % of the given's, late difference under 5 % of the
given's rms), on first and on the hot vee.

Read (18:54Z), both elements written: first's bits unchanged (3.40, 2.60, 2.56: its
element 1 is not used), so on first the write IS the given's edit, and the written run
still settles at 2.5–3.2 against the given's 17–25. The 18:45Z finding stands for
first, measured with the same edit. The hot vee, both written: settles at 2.0–2.95
against the given's 19–30. The prediction MISSED on both: a rebuilt three-pass is not
the one built from the start. That is today's sim (the tree under reads the same on
first) and mine to find, apart from form 3. The hot vee's two spikes stand: 8.80 at
3298, 6.37 at 2904 (pre 400, 800).

Prediction, before the run: with ecu.pops 0 in all three runs, the hot vee's two spikes
go (under 4), if they are bangs heard through the new muffler.

Read (18:55Z): ecu.pops 0 gives the same bits (8.80, 6.37): the hot vee does not pop
at idle; not bangs. The prediction missed.

Prediction, before the run (two copies of the tree as it is now): with xfCross doubled
the hot vee's spikes stay where they are in samples if they are the new system's own
events (they fall in the crossover then and scale by g); with xfAhead doubled they
move 2400 later if they follow the crossover. I expect them to follow the crossover.

Read (18:56Z), the hot vee mufKind (both elements), corner over alone (pre 0, 400, 800):
- now (xfAhead 0.05, xfCross 0.012): 2.46, 8.80 (3298), 6.37 (2904)
- xfCross 0.024: 2.58, 2.44, 3.25 (2904)
- xfAhead 0.10: 3.54, 19.64 (5479), 2.60
Neither clean: the prediction (they follow the crossover) is not borne out as stated.
The pre-800 spike stays at 2904 and halves with the crossover doubled, like first's
did before the turbines' handover. The pre-400 one moves 2181 later with the run-ahead
2400 longer, and grows. OPEN: I keep it as a row of the page, not mended. The tree
under on the same edit is read next for the comparison.

Read (18:57Z), the tree under, the hot vee mufKind (both elements): 136.57 (1145),
48.25 (1145), 185.22 (1065); the hole 0.168, 0.076, 0.021. Form 3 as it is: 2.46,
8.80, 6.37; the hole 0.974, 0.405, 0.733.

## form 3's cases: bounds and predictions before the first run (RebuildAheadTest.cpp)

(a)+(c) "through the run-ahead the engine hears the old system alone, to the bit":
first.json (turbo), mufKind 3 (both elements) at 4 s, 16-sample blocks: every sample
from the write to the crossover's start (the write's block + 2400) equal to the bit to
the run without the write, and boost.pressure each block equal to the bit.
Prediction: equal, unless a pointer inside the copied XBuild still points into b (then
it fails at the first block, and that is a find).
(b) "finish, then next": mufKind 3 at 4 s, mufLen 0.5 at 4.02 s (in the run-ahead):
the second waits (xfPend), exh.xf goes 1, 2, 0, 1, 2, 0 (two crossovers, never a
third system), and at 4.3 s the built description has both (mufKind 3, mufLen 0.5).
Prediction: as stated.
(d) "the load rule": ctl.hostLoad 0.7 (0.7 × 1.51 > 0.9) → tel.exhaust.rebuildForm 0
(faded); 0.5 → 2. Prediction: as stated.
Rows (nightly), first at idle, three moments (pre 0, 400, 800 samples): crossD 0.05,
the corner under 1.55 times alone's (1.5 × the highest read, 1.03) and the hole's
least window over 0.9 of alone; mufKind 3 (both), the corner under 5.1 (1.5 × 3.40).

Read (19:00Z), the first run of the cases:
- (d) the load rule: 0.5 → form 2, 0.7 → form 0. As predicted.
- (b) finish then next: the phases read 1, 2, 1, 2, 0 (not 1, 2, 0, 1, 2, 0), the second
  edit built after the first (mufKind 3, mufLen 0.500), form 2. My prediction's wording
  missed: the first crossover's end and the waiting edit's rebuild fall in the same
  sample (by design: at 2 → 0, xfPend rebuilds at once), so a read per block never sees
  the 0 between. Two crossovers, never a third system: the check becomes "12120", the
  reason written in the case. (Not loosened: the same thing stated at the grain read.)
- (a)+(c) to the bit: MISSED. The sound differed from sample 267 of the run-ahead, boost
  from block 130. Found: fillEngine fills b.eng alone, so the old system, heard, ran on
  the engine's rpm, load, port gas, mass flow, air as they were at the rebuild, frozen.
  Mended (b2.eng's running fields filled too while xf ≠ 0). Then (19:01Z): equal to the
  bit, sound through the 2400 samples and boost through the 150 blocks.
  Every row read before 19:01Z was on that leak; they are read again.

## form 3 (wtF3 9b564d98): its whole checks, predicted before the run

- The whole default tier: all but host.sim.bakes (the program-keyed table), as on v3
  and glide v4. The four [rebuild] cases green.
- The census, at rest (nothing typed): 306 of 306 the same bits as glide v4's sim
  (fd0da2f7's tree 0cbdbb3b). Form 3 acts only on a write that rebuilds a running
  exhaust, and ctl.hostLoad and tel.exhaust.rebuildForm move no sound.
- ref.* nightly 2/2; the junction nightly green; fuzz and [guard] green on
  s1-guard-bounds.
(Run alongside glide v4's own fuzz; a timing case red under that load is run alone again
and said so.)

Read (19:04Z–19:05Z), the hot vee after the frozen-view mend: crossD 0.86, 0.90, 0.97
(hole 0.55, 0.54, 0.63: 5 ms windows over the lesser of alone and given); mufKind 2.51,
9.67 (3298), 6.48 (2904). Its run-ahead is equal to alone to the bit too (the first
sample unlike at 2583, inside the crossover). So its spikes are made in the crossover.

Prediction, before the run: three of the engine's views of the system still switch from
the old to the new at the crossover's start, not by g: tUse[0] (the backflow's gas),
the backflow's face law (vLaw.faceP) and gasTemperature (where a bank's bangs light).
Crossed by g like the sound, the hot vee's mufKind spikes fall under 4, and first's rows
stay (3.40, 2.71, 2.74; crossD 1.02, 0.98, 0.90) within 0.1.

Read (19:06Z): with the three views crossed by g, the hot vee reads the same bits (2.51,
9.67, 6.48; first unlike at 2583). MISSED: they are not it (mufKind is downstream of
all three). Taken out again; the patch keeps only what a measure moved. The hot vee's
two spikes stay OPEN, a row of the page.

## 19:09Z the rebuilt three-pass found: the chambered's packing left on

Read (19:07Z–19:09Z), first at 5 s, the written build (mufKind 3 both, typed at 4 s)
against the given (3 from the start), 1346 fields of the pipes: the same graph, delays,
lengths and bores. The temperatures differ a little, and one flag differs: packOn on
pipes 53 and 55 (the muffler's slots +0 and +2) is 0 given and 1 written. The three-pass
is "unpacked" (slots.fm) and never calls pack(); packOn is put to 0 only at configure.
So a rebuild from the chambered (which packs +0 and +2) or the straight-through (+0)
keeps the old kind's packing. The rebuilt one is wrong; the given is the design.

Patch apart (g-rebuild-pack, on glide v4 fda90b36): the three-pass's four pipes given
pack(700, 0, 4000, 0): packOn 0, one steady key (pack's cache holds).
Predictions, before the run:
- its case: first, mufKind 3 typed at 4 s: at 5 s packOn on the muffler's four slots
  equal to the given's (0); red on fda90b36 (1 on +0 and +2).
- the settled corner of the written run then within 25 % of the given's (17–25 times the
  chambered's), not 2.5–3.2.
- the census 306 of 306 the same bits (configure already puts packOn to 0).

Read (19:10Z–19:11Z), g-rebuild-pack (223e7db5): its case 0 of 252 flags differ on the
mend, 2 (53, 55) on fda90b36. The written run settles at 16.7–24 times (the given's
16.8–24.8). Both predictions held. Form 3 on it, mufKind on first, over the larger of
alone's and the given's corner: 1.08, 1.07, 1.07. The hot vee: 0.93, 0.99, 2.34 (pre
800: 58 times alone at 2905, still open). Form 3's nightly mufKind row (5.1 over alone)
was set against the packed sound; it is restated over the larger of the two before
form 3 is run on the pack patch: bound 1.62 (1.5 × 1.08).

Read (19:14Z), form 3 rebased on g-rebuild-pack (wtF3), the [rebuild] cases: all 5
green. The pack case 0 of 252; (a)+(c) to the bit (-1, -1); (b) 12120; (d) 2 and 0;
nightly first: crossD 1.02, 0.98, 0.90 (hole 1.000, 0.999, 0.985); mufKind 22.46,
22.32, 22.34 times alone's = 1.08, 1.07, 1.07 times the larger (bound 1.62).

## g-rebuild-pack widened (the lead, 19:15Z): every switch a rebuild makes, rebuilt against built from the start

The case: first.json (the hot vee for the crossover's kind), the part set from the start
to A, typed to B at 4 s, against the build with B from the start; read at 5 s.
- Flags, exactly: dUse, packOn, backOn, wallOn of every pipe used by either.
- Sound, 4.5–5 s (settled): rms within 10 % of the given's, the sharpest second difference
  within 30 % (stated now; the heat's history alone moves the gas's speed some 0.2 %, so
  not to the bit).
The switches: mufKind, all 12 ordered pairs of 0–3; resonator 0→1, 0→2, 0→3 and back;
converter 0→1, 1→2, 2→0 and back; bypass 0→1, 1→0; primStepAt 0→0.5, 0.5→0; crossKind
(hot vee) 0→1, 1→2, 2→0 and back.
Predictions, on the pack mend: mufKind's 12 flags all equal. By reading, the chambered
→ straight-through leaves +2 packed only if +2 stays in use; I expect it is not in use,
so it reads equal. The rest: I don't know; that is what the case is for. Sound within
its bounds wherever the flags are equal.

Read (19:21Z), the widened case, 34 switches, on three sims (NOT the build's: a flag
differs, or the settled sound outside 10 % rms / 30 % sharpest):
- glide v4: 8 of 34. mufKind 1→3 (53 packed) and 2→3 (53, 55): the pack fault, sharpest
  0.216 and 0.114. Resonator 0→1, 0→2, 0→3: d[48].backOn 0 given, 1 typed. mufKind 0→2:
  rms 0.894. crossKind 0→2 (the hot vee): rms 0.818. bypass 0→1: sharpest 0.467.
- the pack mend: 6 of 34. All 12 muffler pairs' flags equal (the prediction held); the
  three-pass pairs' sound within (0.905, 0.821). The rest as on glide v4.
- form 3 on the pack mend: 5 of 34. The resonator's three, mufKind 0→2 (rms 0.876,
  sharpest 0.765) and bypass 0→1 (sharpest 0.504). crossKind 0→2 reads 1.047 here,
  against 0.818 on the other two: the hot vee's settled statistic moves some 20 % from
  run to run, so my 10 % rms bound has no measured floor under it. A floor is read next:
  the given against itself started 400 samples later.
Found: a second flag put right only at configure (backOn on the pipe before the muffler
when a resonator is added). Not explained: bypass 0→1's sharpest at half the given's,
flags equal.

Prediction, before the run (19:22Z): (1) with the main pipe given back(500, 0) where it
is set, the resonator's three read flags equal; nothing else moves in the flags. (2) A
floor for the sound: each switch's given against itself started 400 samples later; a
switch's bound becomes the larger of 10 % / 30 % and 1.5 times its floor (stated now,
before the floor is read). I expect the hot vee's crossKind 0→2 and first's mufKind 0→2
within it, and bypass 0→1 (sharpest 0.47) still out: a real one.

Read (19:25Z), the widened case with the main pipe's mend and the floor: 4 of 34.
(1) held: the resonator's three now read flags equal. (2) the floor is tiny: the given
against itself 400 samples later moves 0.3 % at most (rms 0.997–1.008, sharpest 1.000),
so nothing is explained by a spread. My expectation (crossKind and mufKind 0→2 within
the floor) MISSED. Four switches are not the build's, flags equal:
- mufKind 0→2: rms 0.894, sharpest 0.830
- crossKind 1→2 (the hot vee): rms 1.137; 0→2: rms 0.876
- bypass 0→1: sharpest 0.467
So something besides these flags is put right only at configure. Next: every field of
the network, not only the pipes', rebuilt against built from the start, on these four.
The hot vee's crossKind figures moved with the main pipe's mend (0.818 → 0.876,
0.956 → 1.137): the census will say whether a build at rest moved too (predicted not).

Read (19:26Z–19:27Z), the network's description rebuilt against built from the start
(the pack mend with the main pipe's, scratch probe [.f3net]: every used junction's kind,
count and branch coefficients, every used pipe's delay, length, bore, area, gains,
shelves, gas and wall), on three of the four:
- mufKind 0→2: equal within 1 % but the walls of the muffler's pipes, 0.4 % warmer
  rebuilt (380.6 against 379.2 K), and one pipe's density 0.5 %.
- bypass 0→1: equal within 1 %. Only bS differs, a junction's running state, not its
  description. The valve is shut in both (bypass 1: want 0, vT 0). NOT explained.
- crossKind 0→2 (the hot vee): equal but walls 0.3–0.4 % (warmer or cooler by pipe).
So no third flag is found. Open: whether a 0.4 % warmer wall can move the settled rms
10 %, and what bypass 0→1's sharpest step is (0.467 of the given's, its floor 1.000).

## 19:29Z the four, one at a time (the lead, 19:28Z): first, the walls

Probe [.f3heat]: the typed run's heat state (exh.b.heat tGas, tWall, tUse, seven
sections) put equal to the given's at the write's block, then 4.5–5 s read as the case
reads it. Prediction, before the run: if the walls' history is the reason, the four read
within the case's bounds (rms 10 %, sharpest 30 %). I expect mufKind 0→2 and the two
crossKind ones to come in (a muffler that was not there has no heat of its own), and
bypass 0→1 NOT (its walls already agree within 0.4 % and its oddity is the sharpest step).

Read (19:29Z), the heat put equal at the write (all three arrays, seven sections):
- crossKind 0→2 (hot vee): rms 0.876 → 0.963, sharpest 0.944 → 0.982: within.
- crossKind 1→2 (hot vee): rms 1.137 → 1.043, sharpest 0.952 → 0.871: within.
- mufKind 0→2: rms 0.894 → 0.899: NOT moved. My expectation missed.
- bypass 0→1: sharpest 0.467 → 0.560: not it. As expected.
On the hot vee no section's heat differed by 0.5 K or more at the write, yet putting it
equal moved the settled rms 9 %. That is a sensitivity worth its line. Next, the control:
the given itself with every wall 0.3 K warmer at 4 s, against the given.

Read (19:31Z), the control: the given itself with every wall nudged at 4 s:
- the hot vee crossKind 0→2's given: +0.3 K → rms 0.906, sharpest 0.882; −0.3 K → rms
  1.062, sharpest 1.138. The hot vee's settled sound moves 6–9 % for 0.3 K. So its two
  crossKind rows are what a rebuild rightly carries (the walls' heat), shown both ways:
  the heat put equal brings them in, and the given moves as far for the same 0.3 K.
- first mufKind 0→2's given: ±0.3 K → rms 0.997–0.998, sharpest 0.981–1.006. first is not
  sensitive, so its 0.894 is NOT the heat: a third thing, as is bypass 0→1's 0.467.
Next: every field of the build outside the network (XBuild's own), on those two.

Read (19:32Z–19:33Z), every field of XBuild (429) and of the ends and the Exhaust
(329), on mufKind 0→2 and bypass 0→1: only running quantities differ (Mach numbers and
pressures 1–3 %, the first end's state), and one adaptive one: the books' ratio
(bookRatio 0.904 / 0.868; 0.773 / 0.890). Behind it is tLet, stepLet's gain on the
let-out flow with the turbines fed, moved every 50 ms by a fifth of the books' error
and carried through a rebuild.
Prediction, before the run: tLet put equal to the given's at the write brings both in
(rms within 10 %, sharpest within 30 %). If not, tLet's loop is not where history lives.

Read (19:34Z): tLet put equal (it was 0.5293 / 0.5222 and 0.5135 / 0.5293): bypass
sharpest 0.467 → 0.627, mufKind rms 0.894 → 0.898. Not it: MISSED.
Prediction, before the run: everything of the exhaust now agrees but running state, so
the history is the engine's, its idle held by the ECU's integrator over seconds against
a back pressure the rebuild changed. (a) engine.speed at 5 s differs between typed and
given by more than the given against itself 400 samples later; (b) read 3 s after the
write (6.5–7 s) in place of 0.5, the two come within the case's bounds.

Read (19:35Z), 0.5 s and 2.5 s after the write (first):
- bypass 0→1: 0.5 s on, sharpest 0.467; 2.5 s on, rms 0.997, sharpest 0.987.
- mufKind 0→2: 0.5 s on, rms 0.894; 2.5 s on, rms 1.004, sharpest 1.099.
- engine.speed agrees within the given's own spread (it moves ~1 rad/s against itself).
(b) held: both come in by 2.5 s. (a) MISSED: the idle speed is not it. So both are a
transient of something carried that decays within 2.5 s: not a lasting difference.
first is turbocharged, and its rotor carries the old system's back pressure for seconds.
Prediction, before the run: boost.shaftSpeed at 4.5–5 s differs typed against given by
more than the given against itself, and agrees by 6.5–7 s.

Read (19:37Z–19:39Z), boost.shaftSpeed[0] (first is a turbo):
- mufKind 0→2: 0.5 s on, typed 416.2 rad/s against the given's 447.2 (the given
  400 samples later: 445.3); 2.5 s on, 439.9 against 443.6 (again 446.8). Held.
- bypass 0→1: 0.5 s on, 432.4 against 425.8 (again 425.5); 2.5 s on, 426.2 against
  424.9 (again 428.9). A smaller step.
Prediction, before the run: the rotor (boost.mach.shaft[0].omega) put equal to the
given's at the write brings both in at 0.5 s on (rms 10 %, sharpest 30 %). Then both are
what a rebuild rightly carries: a turbo's rotor spinning at the old back pressure's
speed, settling in some 2 s.

Read (19:40Z), the rotor put equal at the write (typed 330.4 → the given's 442.3 for
mufKind 0→2; 442.8 → 419.6 for bypass 0→1): mufKind rms 0.894 → 0.910, sharpest 0.830 →
0.797; bypass sharpest 0.467 → 0.479. NOT it: MISSED.
Where the two stand (first, mufKind 0→2 and bypass 0→1):
- Every field of the exhaust's description (network, build, ends, Exhaust) is equal to
  the given within 1 %.
- Put equal at the write, each leaves them out: the heat, tLet, the rotor.
- engine.speed agrees within the given's own spread.
- Both come in by 2.5 s after the write (1.004 / 1.099; 0.997 / 0.987).
So it is a transient of something carried, outside the exhaust's own slow state, gone
within 2.5 s. OPEN, named so in the case. Next candidates: the charge side's slow state
(the intake plenum, the intercooler and charge pipe's gas), and the engine's own
loops (the ECU's).

## 19:42Z the lead's reading (the engine's operating point), two looks, time-boxed

Prediction, before the run, first's two (mufKind 0→2, bypass 0→1), each put equal to the
given's at the write, read 0.5–1 s after it:
(1) the charge side (boost.mach.v1 and v2: the charge pipe and intercooler-to-throttle
    gas, m, u, t, p) brings them in;
(2) the ECU's loops (ecu.one.idle: integral, slow, bypass, trim, trimInt; ecu: idleInt,
    trimInt, gI, gTrim) brings them in;
I expect (2), the idle's integral being the slowest loop held against a back pressure.
Either way, then g-rebuild-pack is filed as the lead set it (19:40Z).

Read (19:42Z), the two looks: (1) the charge side put equal: mufKind rms 0.910,
sharpest 0.863; bypass 1.002 / 0.468. (2) The ECU's loops put equal: mufKind 0.888 /
0.910; bypass 0.999 / 0.565. Both MISSED. At the write they already agreed within 0.3 %
(v2.p 101340 / 101380 Pa; idle integral 0.11969 / 0.11998; the idle valve 0.11688 /
0.1171; ecu.idleInt 0.42174 / 0.42135). So the engine's operating point, by these
fields, is not the carrier. The time-box ends here. The two stay OPEN as transients,
ruled out: the exhaust's every field (1 %), the heat, tLet, the rotor, the charge side,
the ECU's loops, the idle speed. Both gone by 2.5 s.

## 19:43Z g-rebuild-pack's case as filed (the lead, 19:40Z): bounds before its run

- Flags: every used pipe's dUse, packOn, backOn, wallOn over the 34, exactly.
- The floor (the lead's (a)): the given itself with every wall 0.3 K warmer at 4 s, its
  settled statistic against the given's. A switch's bounds: rms within the larger of
  10 % and 1.5 × the floor's, sharpest within the larger of 30 % and 1.5 × the floor's.
- Window 2 (THE PROPERTY), 2.5–3 s after the write (6.5–7 s): every switch within its
  bounds. Predicted: all 34.
- Window 1, 0.5–1 s after the write, its bounds as the log put them (19:16Z) with the
  floor above: every switch within, but two named as transients and printed, not held:
  first mufKind 0→2 and first bypass 0→1. Predicted: the other 32 within.

Read (19:49Z), g-rebuild-pack's case as filed: on the mend (4d60614d's sim), of 34 flags
0, settled 0, half a second on 0 (first mufKind 0→2 printed as a named transient; the
bypass 0→1 within its floor this time). On glide v4: flags 5 (the pack's two, the
resonator's three), settled 3 (the two three-pass, and the hot vee crossKind 0→2 at
1.236 against a floor of 1.031). Held as predicted. Filed head 4d60614d (two commits on
fda90b36), sha256 56bd6664…fcab194.

Form 3's tier (9b564d98): 1049 of 1053. Red besides host.sim.bakes:
- host.sim.cases: EngineTest.cpp:193, SimControls lacks the new ctl field (C's half).
- the core's engine cases: AirTest.cpp:107, form 3's kept system b2 did not hear the air
  (airToParts reached exh.b only). Mended: b2's three lines beside mine (lent, engine.fm).
- exhaust.engine-2: EngineTest.cpp:700, my glide case read a kind change as a fade;
  form 3 makes it two systems by design. Now read under a host's load of 0.7 (the fade),
  put back to 0 after. Both green (19:52Z).

Prediction, before the run, g-rebuild-pack at 4d60614d: the whole default tier all but
host.sim.bakes; the census 306 of 306 against glide v4's (configure already puts both
flags to 0); ref.* 2/2; fuzz, [guard] green.

Read (20:30Z), form 3's whole checks on 9b564d98 (before the hidden field, the air's
three lines and the glide case's change): tier 1049 of 1053 (reds read at 19:50Z);
census 306 of 306 the same bits as glide v4 (as predicted); ref.* nightly 2/2;
[rebuild] 4/4; junction nightly 2/2; fuzz 6/6; [guard] core 11/11, host 4/4. Its next
run is on the pack-rebased head with the three mends.

## 20:31Z the hot vee's fork (the lead's (b)), ten minutes, no prediction worth writing
The given hot vee (crossKind 0) idling, walls nudged ±0.3 K at 4 s, against itself:
engine.speed, the idle valve (ecu.one.idle.bypass), the gates' lift and the rotors'
speed, every 0.1 s for 1 s. Read which moves first and whether two runs part in
opposite directions.

Read (20:31Z), the fork look (the hot vee, crossKind 2, given, walls ±0.3 K at 4 s,
every 0.1 s for 0.9 s):
- The wastegates: shut in all three (lift 0).
- engine.speed (94.3–95.0 rad/s): the nudged runs part from the given by 0.001 rad/s at
  0.1 s, 0.05 at 0.3 s, up to 0.2–0.3 at 0.5–0.6 s, then stay that size (0.3 %).
- The idle valve (0.145): ±0.0014 at most. The idle's spark trim: ±0.006.
- The rotors (~480 rad/s): ±3 (0.6 %). The +0.3 K and −0.3 K runs drift the SAME way.
No signal takes one of two states, and the two nudges don't part in opposite directions.
So it is not a fork: a small difference grows some e-fold each 0.05 s and saturates at
the idle's own cycle-to-cycle scatter. The settled 0.5 s rms is then a statistic of that
scatter. The 400-sample start shift (0.3 %) understated it because a time shift of the
same trajectory is not a perturbation of it. For P and X: the hot vee's idle is
sensitive (chaotic-looking) at the 0.3 % level in speed, not two-state.

Read (20:57Z), g-rebuild-pack's whole checks on 4d60614d:
- the whole default tier: 1052 of 1053 on 4d60614d (only host.sim.bakes, the keyed table);
- ref.* 2/2; [rebuild] green; the 34-switch case green; junction nightly 2/2; fuzz 6/6;
  [guard] 11/11 and 4/4.
- THE CENSUS MOVED: 28 of 306 differ from glide v4's bits. MY PREDICTION (306 of 306)
  MISSED. They are twin-turbo and two-sided builds and their parts copies, the boost
  parts, exhausts/dual-x-resonated-valved, exhausts/glasspack-straight-through,
  parts/exhausts/h-pipe-dual and stock-quiet, and combo x024 and turbo-v8-dual-all.
NOT FOR READING. Next: which commit (commit 1's sim hashed alone), then why.

Read (21:03Z): commit 1's sim alone against glide v4 moves 1 (parts/exhausts/stock-quiet).
Commit 2 moves the other 27.
By reading: shape() runs each control step and builds side by side. On two-sided and
crossover builds one side's main pipe can be the other side's muffler inlet. Commit 2's
back(500, 0) at each side's main pipe then zeroes, in the later side's pass, the
scattering the earlier side's inlet call set. Commit 2 as filed is WRONG for those
builds. Withdrawn as filed.
The mend, before the run: each side's main pipe given back(500, 0) BEFORE the side loop,
once a pass (two pipes); the inlets' calls after it set theirs. Predictions:
(1) the census: the same bits as commit 1 alone (305 of 306 against glide v4, only
    stock-quiet moved);
(2) the 34-switch case green, the resonator's three flags equal.

Read (21:10Z): with the reset moved before the side loop, the census moves the SAME 28
(the 27 again, and stock-quiet again against commit 1). MISSED: my reading (the other
side's inlet) was wrong. Any back() on the main pipe moves them. back() ends in
setDelay(dNom), which snaps the delay; the returning waves are read at bdi whether
scattering is on or not (duct.fm:492, 578).
The mend, before the run: the flag put right without back(): backOn = 0, bComp = 0 on
each side's main pipe before the side loop. At rest the main pipe is then as configure
leaves it. Predictions: the census the same bits as commit 1 (306 of 306); the 34 green.

Read (21:17Z–21:23Z): the flag set without back() moves the same 28 (hashes equal to
4d60614d's). MISSED again. Dumped at rest (1 s), commit 1 against the mend:
- straight-six-twin-turbo-30 and parts/turbos/turbo-four-20-gdi: pipe 48 (side 0's main)
  scatters in commit 1 (backOn 1, bComp 39.88) while side 0's muffler inlet is pipe 49
  (prevMuf[0] 49; side 1's is its main, 64). A main pipe that isn't an inlet scattering
  at rest: a stale flag from an earlier pass, the same fault's shape, in a build made
  from the start. The mend clears it: that move is a reason, not a fault.
- exhausts/glasspack-straight-through and parts/exhausts/h-pipe-dual: every used pipe's
  flags equal at rest, only the delays (the gas's heat) apart. They moved by the reset
  touching pipes it needn't, through some path the dump doesn't show.
The mend, before the run: a side's main pipe is reset only if it is no side's muffler
inlet (prevMuf of a side on, without a bypass). Predictions: against commit 1, only
builds whose non-inlet main pipe scattered move (the twin-turbo kind). glasspack and
h-pipe-dual go back to commit 1's bits. The 34 stay green.

Read (21:27Z–21:33Z): the inlet-aware reset moves the SAME 28 (equal to the reset-all's
bits). MISSED. Commit 1's sim hashed again gives its own bits exactly (deterministic).
Prediction, before the run: the 28 move with any edit to that region of slots.fm, a
comment alone included: through something keyed on the sim's source, not the reset's
effect (the bakes' keys mix in the sim's source hash). If a comment alone moves them, the
census here measures source, not sound, for those builds.

Read (21:40Z): a comment alone (in another loop of slots.fm) moves none. MISSED: not the
source hash. Prediction, before the run: a statement that never runs, placed where the
reset is (before shape()'s side loop: `if (nSides < 0) net.d[0].backOn = 0;`), moves
the same 28. If so, the 28 are the JIT's code for shape() (its contraction or ordering
of floating-point work changed by any code there), not the reset's values.

Read (21:46Z): a statement that never runs, there, moves none. MISSED: not the JIT's code.
So the reset's running changes those 28. Prediction, before the run: on commit 1's sim,
every build run 3 s from the key (480-sample blocks), counting the blocks in which a
side's main pipe that is no side's muffler inlet scatters (backOn 1): the 28 are exactly
the builds with any such block, and the other 278 have none. If so, the 28 carried the
fault itself (a stale scattering from an earlier pass) and their move is its mend.

Read (21:49Z), all 306 under commit 1, 3 s from the key at idle (throttle 0), the blocks
in which a side's main pipe that is no side's muffler inlet scatters:
- 24 builds have any such block, and all 24 are among the 28 moved.
- 0 builds have such a block and did not move.
- 4 moved WITHOUT such a block in this probe: exhausts/dual-x-resonated-valved,
  exhausts/glasspack-straight-through, parts/exhausts/h-pipe-dual,
  parts/exhausts/stock-quiet.
So the prediction ("exactly the 28") MISSED by four. Stopped here, as ruled (the lead
21:47Z): the 24 are explained (their at-rest sound carried the fault, the move is its
mend); the four are NOT explained. (This probe's run is 3 s at idle; the census's run may
reach passes this one did not; not checked.)
The 24: archetypes/flat-plane-v8-39-twin-turbo archetypes/straight-six-twin-turbo-30 archetypes/twin-turbo-hot-vee-v8-40 archetypes/v6-35-twin-turbo-pickup boost/twin-turbo-v8 combo/findings/x024-tiny-engine-huge-inducer combo/pack/turbo-v8-dual-all parts/engines/flat-plane-v8-39-twin-turbo parts/engines/straight-six-twin-turbo-30 parts/engines/twin-turbo-hot-vee-v8-40 parts/engines/v6-35-twin-turbo-pickup parts/turbos/boxer-four-turbo-unequal parts/turbos/diesel-20-common-rail parts/turbos/flat-plane-v8-39-twin-turbo parts/turbos/inline-five-turbo-rally parts/turbos/kei-660-triple-turbo parts/turbos/pickup-diesel-67-inline-six parts/turbos/rotary-twin-13 parts/turbos/straight-six-twin-turbo-30 parts/turbos/three-cylinder-10-turbo parts/turbos/tractor-15-inline-six parts/turbos/turbo-four-20-gdi parts/turbos/twin-turbo-hot-vee-v8-40 parts/turbos/v6-35-twin-turbo-pickup 
The 34-switch case's references were built from the start on the same sim as the
rebuilt run each time; green on the mend (both sides mended), so none was agreeing with
a wrong reference there. On glide v4 (red) the references of first's switches were
already right: first is one-sided, so no main pipe was outside an inlet. The hot vee's
crossKind rows are the only switches on a build in the 24's kind; there both sides carry
the same mend.
Put right (21:50Z): the hot vee IS one of the 24 (a non-inlet main pipe scatters in
300 of 300 blocks from the key). So on glide v4 the six crossKind switches' references
held the wrong scattering, and so did the typed runs. On the mend both are right, and
the six agree with the right reference (green there). first's switches had no such pipe.

## 21:55Z the four explained (the lead, 21:50Z: tree against tree, then which side is right)

Each of the four played on the census's own drive and in its own load order (Bench:
reset at the rate with the Spec at its defaults, then the build applied, so the default
build is configured first and the build after it), before and after, every used pipe's
flags each block:
- parts/exhausts/stock-quiet, glide v4 → commit 1: at block 0, packOn 1 on the three-pass's
  slots 53, 55, 68, 70 (glide) → 0 (commit 1). The three-pass is unpacked by design:
  COMMIT 1 IS RIGHT (reading (i)).
- exhausts/dual-x-resonated-valved, exhausts/glasspack-straight-through,
  parts/exhausts/h-pipe-dual, commit 1 → commit 2: at block 0, pipes 48 and 63 (side 0's and
  side 1's main pipes in these layouts) backOn 1, bComp 39.88 → 0. Their muffler inlets:
  52/67 (dual-x, its bypass on; glasspack) and 49/64 (h-pipe-dual). So neither 48 nor 63
  is any side's inlet. COMMIT 2 IS RIGHT (reading (i)), on none is it (ii).
- Why my probes missed them: they reset with the Spec kept (one configure), and the
  census configures the default first. The stale flags here come from that first
  configure, the same fault's shape. My 306-count also assumed side 1's main pipe is 64;
  in these layouts it is 63. Both are faults of the probe, said.
All 28 now have a reason: the stale flag on 24 seen in a single configure, on these 4
in the census's order. Each is cleared by the mend, and the mend is right by the model's
rule each time.

## 21:56Z g-rebuild-pack's two more cases (the lead, 21:55Z), before their run

(1) The rule itself, nightly: every shipped build (content/builds, as the census finds
    them, sorted), loaded as the census loads it (reset at the rate, the build applied),
    on the census's drive (1 s key, 1.5 s idle, 1 s idle, 1 s full, 1 s off), read every
    10 blocks:
    - no side's main pipe (XD_SIDE + 15 s) scatters unless it is some side's muffler
      inlet (prevMuf of a side on, without a bypass);
    - no three-pass slot (XO_MUF + 0..3 of a side with muf 3) packed.
    Predicted: green on the mend; red on glide v4 (the 28's main pipes and stock-quiet's
    slots).
(2) The load's history, nightly: every used pipe's flags (dUse, packOn, backOn, wallOn)
    of a build loaded after another equal to the same build loaded alone (one configure:
    reset with its Spec kept), read 1 s after the key:
    - all 306 after the default (the census's and the application's order);
    - a dozen pairs chosen to differ most: a three-pass after a chambered; a chambered
      after a three-pass; a straight-through after a chambered; a plain after each
      resonator; a single side after a dual with an X; a dual-X after a single; a stepped
      primary after a plain; a bypass after none; model 0 after model 1 and back.
    Flags exactly. Predicted: green on the mend; red on glide v4 for the four (and the
    pairs whose kinds the two mends touch).

Read (22:01Z), no prediction written before (measurements asked for): three builds,
glide v4 (before) against the mend (after), loaded as the census loads them, on its
drive. IDLE: the 1 s of idle after the start's; PULL: the 1 s at full pedal. 32768
samples each, Hann, third octaves 50 Hz–20 kHz.
- archetypes/twin-turbo-hot-vee-v8-40: IDLE level −0.64 dB, sharpest ×0.981, bands 250–794
  Hz −1.7 to −3.1 dB, 198 Hz +1.5. PULL +0.02 dB, sharpest ×1.091, 1260 Hz +1.1.
  (Its idle moves 6–9 % rms for 0.3 K of wall, so part of this may be its own scatter.)
- parts/exhausts/stock-quiet: IDLE −0.22 dB, sharpest ×10.32; above 1 kHz every band
  rises, +7.6 dB at 1 kHz, +13.6 at 4 kHz, +18.8 at 8 kHz, +24.0 at 20 kHz. PULL −1.53
  dB, sharpest ×4.82; 50–630 Hz down 1–6 dB, above 2 kHz up 5–19 dB. The three-pass
  with the chambered's packing gone: a much brighter, sharper exhaust.
- exhausts/dual-x-resonated-valved: IDLE −0.12 dB, sharpest ×1.118, 198 Hz +1.3, 794 Hz
  +1.5; PULL +0.02 dB, sharpest ×1.129, no band over 1.25 dB.

Read (22:03Z), for the owner's choice (the lead, 22:01Z). No prediction written: a search.
- Facts: of the 306, parts/exhausts/stock-quiet is the ONLY build with a three-pass
  (mufKind [3, 3]). No whole build copies it (archetypes/generate.py writes the part
  itself).
- The nearest the model comes to its OLD sound (glide v4: the packed three-pass), on the
  mend, the part with other figures. Third octaves 50 Hz–20 kHz; rms of the band
  differences, the worst band:

| the part as | idle: level, sharpest, bands rms, worst | pull: level, sharpest, bands rms, worst |
|---|---|---|
| its file (three-pass) | −0.22, ×10.3, 11.5, +24.0 @20 k | −1.53, ×4.8, 9.0, +18.9 @20 k |
| chambered, muffler 0.85 | −5.51, ×0.11, 14.7, −19.9 @20 k | −1.20, ×0.56, 3.1, +8.7 @315 |
| chambered 0.3 | −0.72, ×2.58, 5.0, +12.4 @315 | −0.67, ×1.59, 3.8, +9.6 @315 |
| **chambered 0.4** | **−1.32, ×1.29, 2.8, +9.0 @315** | **−0.55, ×1.23, 2.8, +9.1 @315** |
| chambered 0.5 | −2.14, ×0.83, 4.6, −9.1 @125 | −0.44, ×0.88, 2.4, +9.3 @315 |
| chambered 0.6 | −3.07, ×0.40, 7.4, −13.2 @125 | −0.45, ×1.02, 2.4, +8.9 @315 |
| chambered 1.0 | −7.09, ×0.07, 17.9, −24.7 @16 k | −2.32, ×0.37, 3.8, −8.7 @125 |
| chambered 0.4, chamber 0.3 m | −1.29, ×2.85, 5.1, +10.4 @20 k | −0.98, ×1.38, 4.4, +9.7 @20 k |
| straight-through 0.85 | −0.40, ×4.22, 13.5, +26.2 @198 | −1.10, ×1.40, 5.5, +12.9 @315 |

Nearest: a chambered at muffler 0.4. Bands within 2.8 dB rms at idle and on the pull,
but every chambered setting keeps one band at 315 Hz some 9 dB over the old. That 315 Hz
difference is the three-pass's own, and no chambered figure tried removes it. So it's
"within about 3 dB rms, one band 9 dB off".

Read (22:05Z), the short measurement the lead asked (no prediction written beyond the
by-reading claim of 22:04Z): glide v4, the census's order.
- The default build's own slots 53, 55, 68, 70 (its chambered's ch1 and ch2 on both
  sides), block 0: packOn 1; pb0 0.610349059 / 0.336077392, pb1 −0.556094766 /
  −0.175850481, pa1 −0.945745707 / −0.839773118 (53, 68); and 0.743563116 / 0.51833719,
  −0.683637738 / −0.316119432, −0.940074623 / −0.797782242 (55, 70).
- stock-quiet loaded after it: the same 4 slots, the same 7 values each, to the last
  digit a float holds (%.9g), at block 0 and at block 516.
So what stood there IS the default's pack() result, to the bit. Claim held. (My probe's
throttle line works out to 0 throughout, so this run did not pull. The coefficients
stood unmoved anyway: nothing writes them but pack().)

Read (22:06Z), the two cases (bounds at 21:56Z):
- The rule over the 306 in the census's order: 0 of 306 break it on the mend; 28 of 306
  on glide v4, the SAME 28 the census moved (set equal, none extra, none missing). Held.
- The load's history: on the mend 0 loads unlike loaded alone. On glide v4 6: the four
  after the default (dual-x, glasspack, h-pipe-dual: d[48] and d[63] backOn; stock-quiet:
  those and d[53], d[55] packOn), "a three-pass after a chambered" (d[53], d[55] packOn)
  and "a dual with an X after a single side" (d[48] backOn). Held as predicted.

Filed head g-rebuild-pack 4b3a7240 (two commits on fda90b36). Prediction for its whole
checks, before the run: the tier all but host.sim.bakes; the census against glide v4
moves exactly the 28 (the hash of c5's sim, which is this head's); ref.* 2/2; [rebuild]
default green; the three nightly cases green; junction nightly 2/2; fuzz 6/6; [guard]
green.

Read (23:28Z), g-rebuild-pack's whole checks on 4b3a7240: tier 1052 of 1053 (only
host.sim.bakes); census 28 of 306 moved against glide v4, the 28 exactly (the same bits
as c5's sim); ref.* 2/2; [rebuild] default 4/4; the three nightly cases 3/3; junction
nightly 2/2; fuzz 6/6; [guard] 11/11 and 4/4. All as predicted.

## 25 Dec 00:00Z VER-G's GO with two more flags (00:00Z), before the run

VER-G measured on 4b3a7240: (1) the resonator's link pipe (XO_LINK, d[52], d[67]) keeps a
packed bottle's packing when resonator 3 is typed to 1 or 2 (no pack() in their branch);
(2) the pipe after a crossover (XO_POST, d[49], d[64]), the muffler's inlet with crossAt 1,
keeps backOn/bComp when a resonator is added after it (my reset looks at XO_MAIN alone).
The mend (VER-G's scratch form): lk->pack(700, 0, 4000, 0) after lk->extra in the
branches for 1 and 2, and the inlet-aware reset done for slot(s, XO_POST) as for XO_MAIN.
Case rows: resonator 3↔1, 3↔2, 1↔2, and crossAt 1 with a resonator added, on first and
on the four-cam V8 (VER-G's).
Predictions: the new rows red on 4b3a7240, green mended; the 34 + the new rows green; the
rule and load cases green; the census the same bits as 4b3a7240 (no shipped build has
packed-bottle history on a link or a stale post pipe at rest) — said with less
confidence, since the 28 surprised me once.

## 00:02Z the refile's random walk (the lead, 00:00Z), bounds before its run

The case (nightly): on each of first, the four-cam V8 and the economy four, a running
engine walked 100 steps (seeded std::mt19937, 2412). Each step sets one field, both
sides, to a value drawn from its list:
- mufKind 0–3; resonator 0–3; converter 0–2; crossKind 0–2; crossAt 0–1; bypass 0–3;
- primStepAt {0, 0.3, 0.5}; flapKind 0–1; mufSize {−1, 0.3, 0.8};
- crossD {0, 0.05}; mainD {0, 0.06}; tailD {0, 0.055}.
Each step plays 0.25 s; a second player then builds the same values from the start
(key, 1 s).
Held exactly: every used pipe's dUse, packOn, backOn. wallOn printed, NOT held: it is
worked out anew each pass from a threshold on the gas's temperature (VER-G's reading), so
two histories may sit either side of it with no leftover.
Predicted on the mend (pk6): 0 steps with a held flag unlike the built one. On 4b3a7240:
some (VER-G found 10 in 140 on its walk).

## 00:05Z the three-pass's model (the lead, 00:00Z): the source, and where stock-quiet lands

The source: Y. Fan and Z. Ji, "Three-pass perforated tube muffler with perforated
bulkheads", Advances in Mechanical Engineering 8 (2016), DOI 10.1177/1687814016676767,
read at its abstract only (as listed by DOAJ; its page refused a fetch, and the full text
is not opened). It says a three-pass reactive muffler's attenuation is set by its
resonances, and that sound-absorbing material in the middle chamber "may improve the
acoustic attenuation at middle to high frequencies", while lowering it around the
resonances. A later paper in the same journal (Huang, Ji and Li, 2018) reports the same
trend for hybrid mufflers: broadband attenuation with the middle chamber filled. The
abstract gives no dB to size the absorption from.
Measured in a scratch tree only (nothing on the branch), stock-quiet on the mend with the
three-pass's chambers packed by the chambered's own law at the part's dial (0.85),
against its old sound (third-octave rms, worst band):
- second chamber only: idle 6.8 dB rms (+14.2 at 20 kHz), sharpest ×3.72; pull 5.5 dB.
- both chambers: idle 2.0 dB rms (+3.8 at 12.7 kHz), level −0.01 dB, sharpest ×1.46;
  pull 1.8 dB rms (+4.0 at 20 kHz), level −0.39, ×1.21. Nearer than the chambered at 0.4
  (2.8 dB rms, 315 Hz +9), with no band 9 dB off.

## 00:06Z the packed three-pass's loudness (the lead, 00:05Z), before the run

dB(A) at idle (the census's load and drive, its second 1 s of idle; A-weighting applied to
the third-octave bands 50 Hz–20 kHz), the three-pass over the chambered at the same size
(exhaust.mufSize 0.4 and 0.85, both sides), on first and the four-cam V8:
- unpacked three-pass (the mend, pk6), as a check of VER-G's +9.3, +12.6, +14.2, +19.3
  (read on its head; mine may differ in drive and window);
- packed three-pass (the scratch: both chambers by the chambered's law, tp12).
Prediction: the packed one stands within +3 dB(A) of the chambered at each of the four.
If over +3, the label "(quiet)" is not true of it either, said so.

Read (00:08Z), dB(A) at idle over the chambered at the same mufSize:
| build, size | unpacked three-pass | packed three-pass (both chambers) |
|---|---|---|
| first 0.4 | +11.3 | +10.2 |
| first 0.85 | +15.2 | +14.3 |
| four-cam V8 0.4 | +14.3 | +9.3 |
| four-cam V8 0.85 | +19.3 | +12.6 |
(VER-G's unpacked: +9.3, +12.6, +14.2, +19.3; mine on the V8 agree, on first within 2–3
dB, the drive and window not the same.)
My prediction (within +3 dB(A)) MISSED: packed, the three-pass is still 9 to 14 dB(A)
louder than the chambered. The packing takes the highs; dB(A) at idle is carried lower,
where the three-pass's geometry rules. By reading: its chambers expand by 1 + 6 mu,
against the chambered's 1 + 15 mu and 1 + 9 mu, and its turns lose little. So the label
"(quiet)" is not true of the packed one either.

Read (00:09Z), the random walk (bounds 00:02Z): on the mend (pk6), of 300 steps 0 with a
held flag unlike the build's; 57 with wallOn alone apart (printed, not held). On
4b3a7240, 4 with a held flag unlike (53 wallOn alone). Held as predicted.

Read (00:15Z), the refile's runs on the mend (pk6), predictions at 00:00Z:
- the census against 4b3a7240: 0 of 306 differ (held);
- the 43 switches (the 34 and VER-G's rows) green; on 4b3a7240 the new rows red: resonator
  3→1 and 3→2 on first, 3→2 on the V8 (d[52], d[67] packOn), settled sharpest 0.31–0.62
  (held);
- the rule 0 of 306; the load's history 0 (held).

g-rebuild-pack refiled: head ae6fbb0c (three commits on fda90b36), sha256 e5238d99…df92324.
Prediction for its whole checks, before the run: the tier all but host.sim.bakes; the
census the same bits as 4b3a7240 (so the 28 against glide v4); ref.* 2/2; [rebuild] all
green (default and nightly, the walk among them); junction nightly 2/2; fuzz 6/6;
[guard] green.

## 00:16Z the packed three-pass, written (the owner's "make it quiet", the lead 00:08Z)

On the pack's refile (ae6fbb0c), the three-pass's two chambers packed by the chambered's
own law, the scratch form measured at 00:05Z. Before the runs:
- stock-quiet against its old sound: 2.0 dB rms at idle and 1.8 on a pull, as the
  scratch (the same arithmetic).
- The four kinds' loudness at idle, dB(A), mufSize 0.4 and 0.85, on first and the
  four-cam V8. Predicted, loudest first: none, straight-through, three-pass, chambered at
  every one of the four points.
- The census against ae6fbb0c: stock-quiet alone moves.

Read (00:40Z), the runs under way at the pause, on the NOT-FILED three-pass
(g-three-pass-packed-NOT-FILED.patch), predictions at 00:16Z:
- census against the refile: only parts/exhausts/stock-quiet moves (held);
- the 43 switches green; the rule (its chambers by their own law) 0 of 306, and on the
  refile 1 of 306, stock-quiet with its four chambers unpacked; the load's history 0 (and
  0 breaking the rule); the walk 0 of 300 (wallOn alone 57, printed).
Paused: nothing further on it until the owner's question is answered.

Read (02:07Z), the refile's whole checks on ae6fbb0c, under way at the pause (no new
prediction; the pre-filing claim was "census = 4b3a7240's bits, all else green"):
- the whole default tier: 1052 of 1053 on ae6fbb0c, only host.sim.bakes red (held);
- census 306 bit for bit with 4b3a7240 (held); ref 2/2; rebuild, wide, nightly rebuild and
  junction cases, fuzz 6/6, core and host guards green (held).

## 30 Dec: the pause lifted (the lead, 09:29Z)

Predictions (09:32Z, before any run), form 3 rebased on ae6fbb0c (its five commits cherry-picked
clean; the two scratch-probe commits left out):
- the whole default tier: 1051 of 1053, red host.sim.bakes (as every head) and
  host.sim.cases (SimControls lacks ctl.hostLoad: C's half, not in); AirTest and
  exhaust.engine-2 green (both mended on 65ce86aa, neither yet read on a whole tier);
- census: all 306 bit for bit with ae6fbb0c (a load is not a rebuild);
- ref 2/2, fuzz 6/6, [guard] core and host green;
- [rebuild] (RebuildAheadTest with it), the 43 switches, the nightly rebuild and junction
  cases green. Least sure: the 43 switches' settled windows and the walk under two
  systems, which on 9b564d98 ran on the tree before the pack's mends.

## 30 Dec: the owner chose road (i) with the packing (the lead, 09:39Z): g-three-pass-packed

A read I did not log (my fault, found 09:41Z): at 00:16Z-00:18Z, after its prediction above and
before the pause's message reached me, the written tree's sound (a copy of the patch's
sim/; its help string the only difference) measured:
- dB(A) at idle over the chambered, loudest first at every point: first 0.4: none +17.6,
  straight-through +14.5, three-pass +10.2; first 0.85: +26.8, +23.2, +14.3; four-cam V8
  0.4: +19.7, +13.4, +9.3; four-cam V8 0.85: +30.6, +22.5, +12.6 (the order held);
- stock-quiet against its old sound (glide v4): idle level -0.01 dB, bands rms 2.0 dB,
  worst +3.8 dB at 12.7 kHz; pull level -0.39 dB, rms 1.8 dB, worst +4.0 dB at 20.2 kHz
  (held).

Predictions (09:41Z, before the runs), on the head to file (3f92df1b, one commit over
ae6fbb0c; its sim the 25 Dec commit's, the case renamed, the model page's words):
- the same figures as 00:16Z, to the decimal, read on its own sim/;
- the whole default tier: 1052 of 1053 (host.sim.bakes);
- census against ae6fbb0c: parts/exhausts/stock-quiet alone moves;
- ref 2/2; [rebuild] and its nightly cases (the rule 0 of 306, the load 0, the walk 0 of
  300), fuzz 6/6, [guard] core and host green.

Read (09:45Z), on 3f92df1b's own sim/ (the [.f3listen] probe, SCRATCH_SIM): every figure
as 00:16Z to the decimal (held): the four kinds' order and dB(A) at all four points;
stock-quiet idle rms 2.0 dB (worst +3.8 at 12.7 kHz, +3.6 at 16 and 20.2 kHz), pull rms
1.8 dB (worst +4.0 at 20.2 kHz, +3.6 at 8 and 12.7 kHz). The tier, census and cases:
running.

## 30 Dec: HEAT's walls (heat-exhaust-walls.patch, sha256 549c3913, passed on by the lead 10:04Z)

Read (10:06Z): both exhaust hunks (sim/exhaust/exhaust.fm's tWall[5], heat2.fm's XHeat
tWall) and refexhaust.fm's head. By reading:
- The step is still float arithmetic, added to a double, so the small increments that a
  float at 380 K drops now accumulate. Every reader casts to float. The rests and
  engine.fm's settle write a double.
- refexhaust.fm's head reads "nothing in the arithmetic but the walls' sum", with the
  stated departure. That is what I asked for. One nit: heat2.fm's comment says "up to
  33 K short, minutes in", refexhaust.fm's says "up to 28 K short after 25 minutes".
- The port's wall (exhaust.fm tWallPort) is NOT one of the doubled walls: a float set
  each step as tC + q/g, not a running sum.

Predictions (10:06Z, before the runs; 3f92df1b, then with s1-guard-bounds, heat-slow-states,
d-car-speed and the walls applied over it):
- the port's books ("the exhaust port's walls cool the gas, in full"): unchanged to the
  printed decimal. The patch does not touch the port's wall, so they close no better;
- the cases of my stack that read a wall's value: the 43 switches (they write the walls
  +0.3 K, the floor) and the settle in full (EngineTest:415: the wall's move, under 3 %
  settled; over 3 times that not settled): all green. The settle's unsettled move grows
  (the walls no longer stand still);
- [rebuild] with its nightly cases, [junction][nightly], the glide's cases: green.

## 10:30Z: VER-G's open point on g-three-pass-packed (the lead 10:28Z): the choking taken out

The refile's head is 3ac12a32: words only over 3f92df1b. The help gains "at idle and the same
size (from 0.2 up)", the size cited from VER-G; exhaust.md gains VER-G's full-pedal
figures; slots.fm's comment gives the owner's later word.

A mutant, its chambers' law without the choking (lkc = len / 0.45, no "/ (1 + 1.5 mach)"),
on 3ac12a32. Prediction: the shipped builds' rule case catches it. Its one three-pass,
stock-quiet, is read every block through the census's 1 s of full throttle. There the
grazing mach takes the depth more than 0.01 from the law. The walk (it idles) and
[part-2] (flags only) do not catch it.

Read (10:44Z), the mutant (3ac12a32 with lkc1, lkc2 = len / 0.45, no choking):
- the shipped builds' rule case is RED, as predicted. parts/exhausts/stock-quiet fails at
  block 350, in the census's second of full throttle (blocks 328 to 421): chambers 53, 55,
  68 and 70, pb0[1] not their own law's;
- [part-2] (flags only) is green on it, as predicted;
- the walk: running.
So a case with a pull catches it already, and no assertion is added.

Read (10:44Z), form 3 on ae6fbb0c (bcc2fb23), the whole default tier: 1050 passed, 3 failed,
0 skipped of 1053. MISSED: I predicted 1051. The three reds:
- host.sim.bakes, as every head;
- host.sim.cases (SimControls lacks hostLoad), as predicted;
- NOT predicted: "core: the engine's cases, one process", tests/sim/core/EngineTest.cpp:861,
  first.json's two routes after the key: exh.revHeard, written after init 426,
  initialised over it 479. revHeard is form 3's own field, the Spec's revision copied
  where heatUp last caught it. That is the kind FieldDiff.h already names inert for
  exh.seenRev and the .rev fields ("each route writes the Spec ... a different number of
  times"). The two routes' writes differ in count and the field is a copy of that count.
  Naming it needs tests/sim/core/FieldDiff.h, which is not mine: asked of the lead. On
  9b564d98 the case was green (that tier's reds were host.sim.bakes, host.sim.cases,
  AirTest and exhaust.engine-2). revHeard is in form 3 from its first commit, so the
  difference lies between the two bases (4d60614d's line against ae6fbb0c's): to be found.
  (Corrected in place: I had first written "revHeard came in with 8ecb0af5", unchecked and
  wrong.)

Read (11:33Z), form 3 on ae6fbb0c (bcc2fb23), the rest of its pipeline.
The pipeline was STOPPED at the two-hour background limit (three pipelines shared the
machine). It ended inside [junction][nightly]: its one failure is the SIGTERM, not a
result.
- Census: all 306 bit for bit with ae6fbb0c (held); ref 2/2 (held).
- [rebuild] and the 43 switches: RED. That is a miss, on the rows I was least sure of.
  Flags are not the build's in 0 rows. Two of VER-G's resonator rows (new in ae6fbb0c,
  green there under the fade) are red under two systems:
  - first resonator 1 -> 3, half a second on: sharpest 1.752 (floor 1.005);
  - first resonator 1 -> 2, settled: sharpest 1.388 (floor 1.257).
  The sound is not the build's while the flags are. Form 3's to find.
- Not run: the nightly rebuild cases, the whole exhaust binary, the fuzz, [guard].
Also from 10:44Z: the walk on the mutant was stopped, not read (VER-G's measure made it
needless).

Read (11:47Z), g-three-pass-packed 3ac12a32, the whole default tier: 1051 passed, 2 failed,
0 skipped of 1053. MISSED: I predicted 1052. The reds:
- host.sim.bakes, as every head;
- ui.build, NOT predicted: ui.build.bake.stale. A bake is held to 600 s, and it read
  "baking spark map again 17 of 18" at the limit (601 s), with three pipelines on the
  machine. On ae6fbb0c's tier ui.build passed in 270 s. By reading, it is the load and
  not the patch (no archetype has a three-pass; the bake's keys hold only Spec values).
  NOT SHOWN: ui.build is to be run again alone on a quiet machine before the tier's line
  is filed.
Also found: my walls script's two "in full" cases have commas in their names, which
Catch splits. So port-base.txt and settle-base.txt are the short cases. Both are run
again by tag ([port][nightly], [settle][nightly]), on the base binary kept aside and on
the walls'.

Read (12:20Z), g-three-pass-packed 3ac12a32: the census against ae6fbb0c moves stock-quiet
alone (held); ref 2/2 (held). ui.build's red is shown to be the load: VER-G's whole tier
on a quiet machine (9c15a372, the four of my stack), 1052 of 1053, ui.build passed in
177 s.

Read (12:20Z), HEAT's walls, before (3f92df1b) and after (3f92df1b with s1-guard-bounds,
heat-slow-states, d-car-speed and heat-exhaust-walls; head 663d0269). The "in full" cases
were run by tag. Their names have commas, so the first base run had taken the short
cases, which also passed.
- The port's books, "% apart", before -> after: v8 1500: 0.0 -> 0.0; v8 3000: 0.0 -> 0.0
  (walls 2.4 -> 2.5 kJ); v8 5000: -0.0 -> 0.0; large diesel 1200: 0.1 -> 0.2; large
  diesel 1800: 0.0 -> 0.0. 26 of 26 green both ways. They do NOT close better: the port's
  wall is a float set each step (tC + q/g), not one of the walls made double. My
  prediction said "unchanged to the printed decimal". That MISSED by a tenth in two
  places: the header's walls move the engine's brake power by up to 1.2 kW, and the
  port's figures with it.
- The settle in full: settled 0.2 % and 0.3 % (under 3 %) both ways; not settled 15.6 ->
  15.9 % and 14.2 -> 14.5 % (grew, as predicted). 10 of 10 green.
- My stack's cases on the walls ([rebuild] with the 43 switches' +0.3 K, [junction]
  part-2 and nightly, the nightly rebuild): running. On the base, all green (957, 17,
  490, 954 assertions).

Read (12:46Z), HEAT's walls, my stack's cases on the walls tree (663d0269): [rebuild] RED,
3 of 957 assertions. My prediction (all green) MISSED. The base (3f92df1b) is all green.
- (a) The load's history: archetypes/v6-35-na after the default, d[4].wallOn 0 against 1
  loaded alone.
- (b) The 43 switches, settled: the hot vee's crossKind 1 -> 2 and 0 -> 2, rms 0.733 and
  0.825 of the build's (floor 1.094).
- (c) The 43 switches, half a second on: first mufKind 1 -> 0, sharpest 1.344 (floor
  1.078).
[junction] part-2 is green on the walls (17 of 17). My 12:21Z GO to the lead is
withdrawn at 12:24Z: not GO until these are read. Nothing is loosened.

Prediction (12:47Z, before the probe; [.wallscratch], scratch only), on (a): d[4] on
archetypes/v6-35-na is a pipe whose wall loss sits at Duct::wall()'s threshold (wallOn =
kap * 100 > 0.5, kap from the gas's sound speed, so from its temperature). On both trees
its kap * 100 reads within 1 % of 0.5. On the walls tree the two routes (alone, after the
default) lie on either side of it, from a difference in the heat a load carries over that
the floats' walls dropped. If kap * 100 is not near 0.5, this reading is wrong.

Read (12:47Z), the probe on (a). Prediction HELD: d[4] on v6-35-na sits at the wall's
threshold. kap * 100 at the case's read (block 199, 2 s after the key):
- base: alone 0.500758 (on), after the default 0.500747 (on);
- walls: alone 0.499702 (off), after the default 0.500778 (on).
Refined: kap is computed on the CACHED sound speed (cWall), refreshed by Duct::wall() only
when c moves past its tolerance. The live c differs by 0.03 % between the walls' routes
(466.69 against 466.85); the caches by 0.3 % (465.23 against 466.73), refreshed at
different moments. The pipe is warming through the read (c 334 at the key, 402 at 1 s,
466 at 2 s), so the case reads it at its crossing. The walls bring the routes' gas
0.03 % apart where the floats had 0.004 %: enough to move the cache's refresh across the
threshold's moment. Not a fault in the walls. It is a flag decided by a cache at a warming
instant, which the walk already prints and does not hold ("wallOn alone").
(b) and (c) are not yet read.

Prediction (12:48Z, before the probe [.wallscratch2], scratch only), on (b). The hot vee
crossKind 1 -> 2 typed at block 400, against 2 from the start, the heat's seven sections
at blocks 399, 499 and 699:
- on the walls tree, a section's wall in the typed run stands more than 0.3 K (the
  floor's nudge) from the one built from the start at 699. The rebuilt system's walls
  carry their history, where the floats' stood at rest;
- on the base, every section is within 0.3 K.
If the walls agree within 0.3 K on the walls tree too, (b) lies elsewhere.

Read (12:49Z), the probe on (b). Prediction MISSED: the walls do NOT carry the history. The
hot vee crossKind 1 -> 2 typed against 2 from the start: every section's tWall agrees
within 0.003 K at blocks 399, 499 and 699, on both trees (walls tree, 699: 291.0479 /
291.0457, 291.8638 / 291.8619, ..., 288.6546 / 288.6551). tUse agrees within 0.3 K.
Seen beside it: on the base, sections 2, 4, 5 and 6 stand at 288.1500 K from the key to
block 699 (the floats' stall HEAT found). On the walls tree they move (288.39 -> 288.63
etc.). So (b) is not walls carried across a rebuild. Next: the settled sound's spread on
the walls tree under several small nudges (+-0.1, +-0.3, +1 K), against 0.733.

Prediction (12:50Z, before the probe [.wallscratch3], scratch only), on (b) and (c). The
from-start runs nudged ±0.01, ±0.1, ±0.3 and ±1 K at block 400, against nudge 0. On the
walls tree the hot vee's settled rms spreads below 0.83 for some nudge, and the typed rows
(0.733, 0.825) lie within that spread: a sound sensitive to its walls by more than one
nudge's floor shows, with no history in it. On the base the spread stays within 10 %. For
first mufKind 0 (c), half a second on: the sharpest step spreads past 1.3 for some nudge
on the walls tree. If the spreads stay inside the floors, (b) and (c) are findings about
the walls and not a test's bound.

Read (12:54Z), the spread probe [.wallscratch3]. Each row is against nudge 0 from the start.
(b) The hot vee crossKind 2, settled rms (2.5 s on), from the start nudged +0.01, ±0.1,
±0.3, ±1 K:
- walls tree: 0.961, 0.820, 0.946, 1.094, 0.821, 0.875, 0.686. The typed rows 0.733
  (1 -> 2) and 0.825 (0 -> 2) lie INSIDE it. HELD.
- base: 0.980, 0.933, 1.109, 0.835, 0.999, 1.011, 0.983 (typed 0.895, 0.878). HELD (within
  ±17 %).
So the hot vee's settled sound is not the history's. It is a sound that moves by up to
31 % for a nudge of its walls, with no history in it. The case's floor took one nudge
(+0.3 K), which on the walls tree reads 1.094 and so understates the spread. (b) is a
bound that held only while the floats stood still. Its mend is under tests/ alone: the
floor taken over several nudges.
(c) first mufKind 0, half a second on, sharpest step:
- from the start, nudged: walls 0.948 to 1.097; base 0.831 to 1.257;
- typed 1 -> 0: walls 1.344; base 0.924.
The typed row lies OUTSIDE the walls tree's spread. My prediction (the from-start spread
past 1.3) MISSED. Next: the typed row nudged the same ways, to see whether the typed
runs spread to 1.344 themselves.

Predictions (12:55Z, before the probes [.wallscratch5] and [.wallscratch4], scratch only):
- (c): the typed row 1 -> 0, nudged as the from-start runs are, spreads in its sharpest
  half a second on to cover both 1.344 and the from-start range (0.95 to 1.10). If so, it
  is the transient's own spread and the mend is tests/. Its neighbour 2 -> 0, run the same
  way, is printed beside it.
- (a), the edge's census (306 builds alone): fewer than 10 ducts lie within 1 % of the
  threshold at the case's read, d[4] of v6-35-na among them. Settled, d[4]'s kap * 100
  lies more than 1 % above 0.5 on both routes and both trees, the pipe warmer still.

Read (13:02Z), HEAT's traces (13:00Z, measured by HEAT on my stack with and without its walls;
cited as HEAT's). All three reds are tests/ alone; none is the walls' history.
- (a) The walls stand at 288.1500 K on both routes and both trees. My base also flips, by
  a +0.03 K nudge, in 2 runs of 7.
- (b) With seeds (noise.rs written alike in a pair): the hot vee's idle fails the 10 %
  bound against itself, built against built, in 45 to 58 % of pairs, on both trees.
  Typed over built, means of 12: 1.05 and 1.01 on the base, 1.01 and 1.00 with the walls.
- (c) 60 seeds: 0.982 of the built with the walls, 1.011 on the base, 0 of 60 outside.
A FAULT IN MY METHOD (HEAT's catch): nudged runs share one random stream and are not
independent. My 12:54Z nudge spreads are weaker evidence than I stated, and so is the
case's floor (one run, walls +0.3 K). The cases' mend: means over seeds, under tests/ only.
I will confirm (c) with my own seeds.

Read (13:04Z), the edge's census [.wallscratch4], 306 builds loaded alone, kap * 100 within 1 %
of 0.5. My prediction (fewer than 10) MISSED:
- base: 27 ducts in 26 builds at the read, 28 in 25 settled;
- walls: 26 in 25 at the read, 27 in 24 settled.
- d[4] of v6-35-na settled: 0.534089 and 0.534261 (base), 0.534447 and 0.534147 (walls),
  6.8 % above the threshold, so the lead's condition (1) holds for it.
- Many of the near ducts read the same at the read and settled (cold pipes, which cannot
  cross: d[48] 0.498746 in three combo findings, diesel-v8-truck d[0] and d[5] 0.495159).
- Others settle near it (v6-35-na d[3] 0.503, pushrod-v6-38 d[3] 0.502): those can be the
  next coins. The card's cure (a shelf over a width) is the cure for them.
The nudged typed runs [.wallscratch5] are not independent (HEAT's catch) and settle
nothing; not read further.
Prediction (before [.wallscratch7], base only): the seeds' spread of typed over built
(12 seeds, two rows a family), sd of the settled rms: first and four-cam under 5 %; the
hot vee at idle 10 to 25 %; the hot vee at a held dyno speed (1500 rpm) under 5 %.

Read (13:12Z), the seeds' spread on the base [.wallscratch7]. 12 seeds a row, noise.rs and
ex.noise.rs written alike in a pair at block 5; typed over built, mean (sd):
- first mufKind 1 -> 0: 0.5 s rms 0.999 (0.032), sharpest 1.034 (0.070); 2.5 s rms
  1.013 (0.030), sharpest 0.999 (0.075).
- first resonator 1 -> 2: 0.997 (0.014), 1.012 (0.107); 1.000 (0.013), 1.023 (0.083).
- four-cam resonator 3 -> 2: 1.000 (0.003), 1.009 (0.075); 1.001 (0.003), 0.995 (0.117).
- four-cam resonator 0 -> 1 (crossover 2 at 1.0): 0.995 (0.004), 0.968 (0.093); 1.000
  (0.001), 0.978 (0.080).
- hot vee at idle, crossKind 1 -> 2: 1.017 (0.147), 0.950 (0.116); 0.956 (0.070), 1.052
  (0.171).
- hot vee at idle, 2 -> 0: 0.983 (0.044), 1.007 (0.110); 1.016 (0.048), 1.017 (0.056).
- hot vee held at 1500 rpm, 1 -> 2: 0.900 (0.022), 0.940 (0.117); 0.997 (0.030), 0.959
  (0.119).
- hot vee held, 2 -> 0: 1.013 (0.021), 1.019 (0.142); 0.990 (0.034), 1.019 (0.114).
Cost: 5.4 s a run (first) to 8.4 s (the V8s), four processes on the machine.
Predictions: first and four-cam rms under 5 % HELD; the hot vee held under 5 % HELD; the
hot vee at idle 10 to 25 % held for 1 -> 2 at 0.5 s (14.7 %) and MISSED for the others
(4.4 to 7 %).
A FINDING: the hot vee held, crossKind 1 -> 2, half a second on, typed rms is 0.900 of
built (sd 0.022, 4.5 sigma), on the base. It is a transient of the rebuild under the
fade (HEAT saw 0.88 at 4 sigma). Asked of the lead: named, or the hot vee left at idle.

## 13:14Z: the window's 21st (tests only, RebuildKindTest.cpp over g-three-pass-packed), written

- (a) The load case reads its flags settled: heat settled on request and 0.2 s on.
- (b) and (c), the 43 switches: 4 seeds a switch, typed and built on the same seed. The
  mean of typed over built is held within max(10 %, 4 sd / 2) on rms and max(30 %, 4 sd /
  2) on sharpest, the sd stated from 13:12Z. The one-run floor is gone. The hot vee is held
  at 1500 rpm. The hot vee's crossKind 1 -> 2 half a second on is named a transient,
  awaiting the lead's ruling between (i) named and (ii) at idle.
Predictions, on the walls tree (663d0269 with it):
- the 43 switches: flags 0, settled 0, half a second on 0 (three named aside);
- the load case: 0 of 306 after the default and 0 of 12 pairs; 0 breaking the rule;
- the walk and the rule case unchanged (they are not edited): green.
Cost predicted: the switch case 344 runs, about 30 min alone on this machine.

Predictions (13:17Z, before the breaks). Each break takes one mend out of the walls tree's
sim/ copy, run by SCRATCH_SIM (scratch Twin.h). The binary is the 21st's cases. Case
keys: sw = the 43 switches, load = the load case, walk, p2 = [part-2], rule = the
shipped builds' rule.
- b1, the three-pass's tubes not unpacked: caught by NONE. No kind packs slots +1 or +3,
  so it is no break today, said so.
- b2, the three-pass's chambers not packed by their law: rule (stock-quiet), p2 (typed
  from the chambered keeps the chambered's packing), sw (mufKind -> 3 flags), load (its
  rule check).
- b3, the main pipe's reset taken out: load (the census's 28), sw (resonator rows'
  flags), walk.
- b4, the post pipe's reset taken out: sw (the four-cam's crossover rows), walk.
- b5, the resonator link's unpack taken out: sw (resonator 3 -> 1, 3 -> 2 flags), walk.

## 13:22Z: the lead's 13:12Z: N = 4 accepted; the seeds by HEAT's recipe; the named transients held one-sided

A FAULT OF MINE, found by HEAT's page (docs/handoffs/heat-seeds.md) after my 13:12Z read.
My seeds were 1000 + 37k, close together (the generator's first number is nearly the
seed), and written at block 5, so they reseeded the draws but not the cylinders' bias. So
the 13:12Z spreads may be too narrow. They are measured again by the recipe (noise.rs after
reset and before the first block; seeds 1 + 1000003k), and the case's sds come from the
new read. The runs on the old seeding (the 21st's on the walls tree, the breaks) were
stopped unread; only b2's [part-2] red is noted (2 of 252 flags, held to its flags).
Prediction (before [.wallscratch7] by the recipe, base, 12 seeds a row): every sd at or
above its 13:12Z figure, within a factor of 2. first's mufKind 0 -> 2 half a second on,
rms mean under 0.90; its bypass 0 -> 1, sharpest mean under 0.70; the hot vee held 1 -> 2,
rms mean 0.88 to 0.92.

Read (13:34Z), the seeds' spread on the base by HEAT's recipe [.wallscratch7], 12 seeds a row,
typed over built, mean (sd), 0.5 s on rms, sharpest; settled rms, sharpest:
- first mufKind 1 -> 0: 0.998 (0.033), 1.000 (0.038); 0.991 (0.040), 1.052 (0.100).
- first resonator 1 -> 2: 0.994 (0.011), 1.034 (0.120); 1.001 (0.009), 0.988 (0.080).
- four-cam resonator 3 -> 2: 0.998 (0.003), 0.980 (0.108); 1.001 (0.004), 1.038 (0.132).
- four-cam resonator 0 -> 1: 0.997 (0.003), 0.994 (0.097); 1.002 (0.003), 1.033 (0.066).
- hot vee held 1 -> 2: 0.924 (0.021), 0.956 (0.099); 0.997 (0.030), 1.054 (0.120).
- hot vee held 2 -> 0: 1.005 (0.032), 0.963 (0.092); 0.987 (0.037), 0.978 (0.139).
- first mufKind 0 -> 2 (named): 0.899 (0.019), 0.962 (0.117); 0.998 (0.011), 0.961 (0.057).
- first bypass 0 -> 1 (named): 1.004 (0.007), 0.715 (0.260); 0.998 (0.010), 1.000 (0.168).
Cost: 10 to 13 s a run (the machine shared by six jobs).
Prediction (every sd at or above 13:12Z's, within a factor 2) MISSED in part: first's
sharpest half a second on read 0.038 against 0.070 on mufKind 1 -> 0. The others hold or
are within a factor 2 either way. The named: first mufKind 0 -> 2 rms 0.899, under 0.90
(HELD); bypass 0 -> 1 sharpest 0.715, not under 0.70 (MISSED by a hair); the hot vee held
1 -> 2 rms 0.924, outside 0.88 to 0.92 (MISSED by a hair).
The case's sds (the largest of a family's regular rows): first {0.033, 0.120}, {0.040,
0.100}; four-cam {0.003, 0.108}, {0.004, 0.132}; hot vee held {0.032, 0.099}, {0.037,
0.139}. With N = 4 every bound is 10 % and 30 %.
The named, held below at mean - 4 sd / 2: the hot vee 1 -> 2 rms 0.882; first mufKind
0 -> 2 rms 0.861; bypass 0 -> 1 sharpest 0.195. That last holds little; it is the
bypass's own spread (sd 0.26), said so.

## 13:34Z: the 21st committed (2143a821 on 3ac12a32; patch sha256 c9387989…), predictions before its runs

On the walls tree (663d0269 with it):
- the 43 switches: flags 0, settled 0, half a second on 0 (three named held at their own
  figures);
- the load case: 0 of 306 and 0 of 12 pairs; the rule 0;
- the walk, [part-2] and the rule case unedited: green.
The breaks (each one mend out of the walls tree's sim/), by case:
- b1, the tubes not unpacked: caught by none (no kind packs +1, +3);
- b2, the chambers not packed by their law: rule, p2, sw (flags), load (its rule);
- b3, the main pipe's reset out: load, sw (flags), walk;
- b4, the post pipe's reset out: sw (the four-cam crossover rows' flags), walk;
- b5, the link's unpack out: sw (the resonator rows' flags), walk.
On the window's tree (2ad8e81 with P's twenty, sim e09e5bbe, with the 21st): the whole
default tier: 1052 passed, 1 failed (host.sim.bakes, the keys), 0 skipped of 1053. The
21st's cases there as on the walls tree.
Cost: the switch case 344 runs; on a quiet machine about 30 min.

Read (14:19Z), g-three-pass-packed 3ac12a32's last checks: [rebuild] 957, the 43 switches
648, [junction][nightly] 490, [rebuild][nightly] 954, fuzz 6/6, [guard] core 1661 and host
1181, all green (held). On the walls tree before the 21st: [junction][part-2] 17 and
[junction][nightly] 490 green; [rebuild][nightly] has the same three reds (the 21st's).

Read (14:54Z), the window's whole default tier with the 21st: 2ad8e81 with P's twenty (sim
e09e5bbe, content f5b5c6ac, tests 7b308591, all sums checked), then the 21st by plain git
am (applied, head e8332c28). Run 14:18Z to 14:53Z with my other jobs stopped.
1097 passed, 2 failed, 0 skipped of 1099. My prediction (1 failed of 1053) MISSED: the
window's tree has 1099 tests, and a second red.
- host.sim.bakes: the keys, stale until P's bake commit (the lead's word).
- ui.build: BakeTablesTests.cpp:90 and :156, a shipped build "waiting to bake" where it
  must read "baked". Its bake itself finished in 315 s, so this is not the load's 600 s
  limit. SHOWN not the 21st's: applying the 21st rebuilt RebuildKindTest.cpp alone and
  relinked tee-tests-exhaust alone, so ui.build ran the twenty's own binary. That it is
  the keys is my reading of its message, NOT SHOWN: P's tier on the twenty would show it.

Read (14:54Z), the 21st on the walls tree, the unbroken sim (SCRATCH_SIM = the tree's own):
[part-2] green (47 s); walk green, 301 assertions (886 s); load case green, 0 of 306 and
0 of 12 (1427 s); rule green (1588 s). The 43 switches RED, 1 assertion (2580 s): flags
0, settled 0, half a second on 1. My prediction MISSED.
- The red: the hot vee crossKind 0 -> 2 held, half a second on, rms 0.884 against the
  0.90 bound (4 seeds).
- The named 1 -> 2: 0.896, inside its floor 0.88. first's two named are inside theirs.
- So the shortfall goes with switching INTO crossKind 2, and I measured only 1 -> 2 and
  2 -> 0 on the base.
Prediction (before [.wallscratch7] hv2, base, 12 seeds): the hot vee held, crossKind
0 -> 2, half a second on, rms 0.88 to 0.93 (the same transient as 1 -> 2); 2 -> 1 within
0.97 to 1.03.

## 14:56Z: the lead's 14:54Z: one named transient "into crossKind 2", on five conditions

The base's 12-seed run of 14:56Z was stopped unread, to add the least and largest of the
seeds (condition (b)). Run again with them, on the base (3f92df1b, no walls) and the walls
tree (663d0269), the same seeds 1 + 1000003k, k 0 to 11, the dyno held at 1500 rpm:
crossKind 1 -> 2, 0 -> 2, 2 -> 0, 2 -> 1.
Prediction: on BOTH trees, half a second on, the two senses into 2 have rms means of 0.88
to 0.93, and their least of 12 above 0.83; 2 -> 0 and 2 -> 1 within 0.97 to 1.03. If the
base holds 0 -> 2 at 0.90 or above and the walls tree does not, it is the walls' (to HEAT
and VER2, not named).

Read (15:06Z), the hot vee held at 1500 rpm, 12 seeds a row (1 + 1000003k), typed over built,
half a second on, rms mean (sd) [least, largest]:
| switch | base 3f92df1b (no walls) | walls 663d0269 |
|---|---|---|
| 1 -> 2 | 0.924 (0.021) [0.893, 0.958] | 0.898 (0.022) [0.873, 0.941] |
| 0 -> 2 | 0.904 (0.028) [0.836, 0.939] | 0.909 (0.038) [0.848, 0.970] |
| 2 -> 0 | 1.005 (0.032) [0.958, 1.061] | 1.006 (0.039) [0.956, 1.072] |
| 2 -> 1 | 1.000 (0.024) [0.958, 1.039] | 0.999 (0.022) [0.965, 1.046] |
Sharpest half a second on, the senses into 2: 0.923 to 0.962 (sd 0.100 to 0.135) on both
trees; settled, every sense 0.97 to 1.02 in rms.
Prediction HELD: both senses into 2 have rms means of 0.88 to 0.93 on both trees, least
above 0.83; the senses out of 2 are within 0.97 to 1.03.
- (a) The BASE shows it (0 -> 2 at 0.904 without the walls): a known transient of the
  rebuild, not the walls'.
- (b) The floor: the lowest sense mean (0.898) less 4 x the largest sd (0.038) / sqrt 4
  = 0.822, taken as 0.82. It sits 4 sd of a four-seed mean under the transient, and under
  every single seed of the 24 (least 0.836).
- (e) 2 -> 0 and 2 -> 1 stay at 0.90.
The sharpest step into 2 is not short, so it stays at the others' 0.70.

Read (15:07Z), condition (c), which builds can switch into crossKind 2 [.wallscratch8], base,
each of the 306 loaded alone: 214 have two exhaust sides and can be typed into an X; 66 of
them are on exhaust.model 1. crossKind as shipped: H 212, X 2, none 0. The switch case types
an X on the hot vee alone. The 21st is amended locally (0b8c30bf, patch ea748803…): the
switches into crossKind 2 named as one transient, floor 0.82; not yet filed.

## 15:09Z: the lead's 15:08Z: (a) (b) (d) (e) agreed; (c) the four-cam V8 as a second build

Seen in my own table and not said, the lead's catch: the hot vee 1 -> 2 moves from 0.924
(0.021) on the base to 0.898 (0.022) on the walls tree, 0.026 on 12 seeds a side, about 3
standard errors. The walls move that switch by about a quarter of a decibel for half a
second, where 0 -> 2 does not move (0.904 against 0.909). Not a blocker. To HEAT with the
figures. My reading, not shown: with crossKind 1 (an H) before the switch, the X's mouth
sits on pipes whose walls the H had warmed, and in double those walls now carry it.
Prediction (before [.wallscratch7] fc2: four-cam V8 NA at idle, as the case runs it; 12
seeds; both trees): crossKind 0 -> 2 and 1 -> 2 half a second on read 0.97 to 1.03 in rms,
like 2 -> 0. The shortfall is the hot vee's: it has turbines between the banks and the X.

Predictions (15:10Z), the lead's condition (ii): a break against the named floor. The
fade's rise is 12 ms, so the shortfall half a second on is not the fade's tail. By
reading (HEAT, 13:00Z): a rebuild keeps the heat, and a part that was not there starts at
the last rest's temperature; an X typed in is such a part. Two breaks, each against the
final case (0b8c30bf's file) on the walls tree:
- b6, the fade's rise slowed from 12 ms to 0.6 s: every row's rms half a second on falls
  under 0.90, so the switch case is red on many rows. The into-2 rows read under 0.82 by
  0.03 or more.
- b7, the rebuilt system built at warm 0 (b.build(0, 0, 1)): the into-2 rows half a second
  on read under 0.82. If they read over 0.82 the floor holds little: told to the lead
  before filing.
- ok, the final case on the unbroken walls tree: green (the into-2 rows inside 0.82).

Read (15:15Z), the four-cam V8 NA at idle, 12 seeds by the recipe, both trees, half a second on,
rms mean (sd) [least, largest]:
| switch | base 3f92df1b | walls 663d0269 |
|---|---|---|
| 0 -> 2 | 0.909 (0.006) [0.897, 0.920] | 0.907 (0.006) [0.895, 0.916] |
| 1 -> 2 | 0.908 (0.008) [0.894, 0.918] | 0.908 (0.006) [0.894, 0.915] |
| 2 -> 0 | 1.003 (0.005) | 1.002 (0.006) |
Sharpest half a second on into 2: 0.897 to 0.964. Settled: every sense 0.996 to 1.000.
My prediction (0.97 to 1.03, the hot vee's alone) MISSED. The four-cam shows the same
shortfall into an X, tighter. So it is not the turbines; it goes with switching into an X.
This fits HEAT's reading: a part not there before starts at the last rest's temperature.
The walls do not move the four-cam's switches.
Its floor: the lowest of its four means (0.907) less 4 x the largest sd (0.008) / sqrt 4 =
0.891, under every one of its 24 seeds (least 0.894). The final switch runs (ok, b6, b7)
were stopped unread to add the four-cam's two rows.

Predictions (15:16Z), the final case (2bcc8b47's file, patch 68a26834…: 45 switches, the
four-cam's two into an X named at their floor 0.891), on the walls tree:
- ok: green; the four into-2 rows inside their floors (0.82, 0.891).
- b6 (the fade's rise 0.6 s): the into-2 rows under their floors, by 0.03 or more.
- b7 (built at warm 0): the into-2 rows under their floors. If over, told to the lead
  before filing.

HEAT's test of the hot vee's 1 -> 2 move (15:21Z, measured by HEAT, cited as HEAT's;
docs/handoffs/heat-float-steps.md). The walls are NOT found in it. Paired difference of
typed over built, walls tree less base, 0.5 to 1 s on, at 1500 rpm:
- pedal closed, 36 fresh seeds: -0.006 (se 0.007); my twelve seeds: -0.002 (0.009);
- pedal 0.4: -0.005 (0.007); full pedal: +0.005 (0.004).
- The carrier I proposed is too small: typed and built walls stand 0.005 K apart at the
  switch (0.08 K at the most).
So my 15:08Z line ("the walls move 1 -> 2 by 0.026, three standard errors") is withdrawn.
It compared two unpaired sets of twelve; HEAT's paired 36 do not show it.
A correction to HEAT's reading of my base: my 13:12Z 0.900 and 15:06Z 0.924 are two
SEEDINGS (mine at block 5, too close; then HEAT's recipe), not the base drifting.
An open gap: HEAT reads 0.97 to 0.99 at every hold it tried, where I read 0.92. The
harnesses differ (mine cranks 1 s on Start, then holds 1500 from the key's end, pedal
closed). Sent to HEAT to run on mine.

HEAT on my harness (15:24 to 15:27Z, measured by HEAT, cited as HEAT's): the hot vee 1 -> 2
held at 1500 from k 100, seeds by the recipe, the same seeds on both trees. 36 fresh seeds:
base 0.913 (0.025), walls 0.911 (0.036), paired -0.002 (se 0.007); eleven of my seeds:
0.906 and 0.899, -0.007 (0.012); settled 0.999 and 1.003. The dip is real and reproduced
on both trees; the walls are not in it. HEAT's harness gap was the hold: on the dyno with
the pedal shut, 0.99, and 0.977 at 0.4 and at full pedal; held by its own pedal (mine),
0.91. HEAT's lead (card (C)): most of it goes where the pedal and the idle's controls are
at work, the engine finding its way to the new exhaust. Not shown.

Read (15:33Z), the final case (86acdf4c's code, 45 switches, 4 seeds) on the walls tree, 928 s
alone on a quieter machine:
- ok: GREEN. Flags 0, settled 0, half a second on 0. The into-X rows: the hot vee 1 -> 2
  0.896 and 0 -> 2 0.884 (floor 0.82); the four-cam 0 -> 2 and 1 -> 2 0.908 (floor
  0.891). HELD.
- b6 (the fade's rise 0.6 s): NOT RED. The into-X rows 0.893, 0.881, 0.915, 0.916. My
  prediction (under the floors by 0.03) MISSED. My design was wrong: a 0.6 s rise from the
  write is mostly over by the window (0.5 to 1 s), so it costs about 2 % rms at the most.
- b7 (the rebuilt system built at warm 0): NOT RED, and the same to three places as ok.
  The build's warm does not reach the kept heat. My prediction MISSED.
So neither break shows the floor can be crossed. Told to the lead before filing.
Prediction (before b8, the fade's rise 1.5 s, so the gain is a third at 0.5 s and two
thirds at 1 s): every row's rms half a second on about 0.5 of the built; the into-X rows
under their floors by more than 0.3.

## 15:34Z: the lead's 15:33Z: the closer break (b9) is the one filed

b9: the rebuilt system's output held at 0.85 for the first second after the change (the
fade's gain capped at 0.85 for 48000 samples after apply()), on the walls tree's sim/.
Prediction (the lead's figures): RED ON EVERY ROW half a second on. The hot vee's into-X
rows near 0.75 (floor 0.82), the four-cam's near 0.77 (floor 0.891), the others near 0.85
(bound 0.90). If a row is not red, the fade's gain is not on that row's heard path, said.

Read (15:35Z), the first break run (the 21st's first form, 2143a821, old seeding: valid for
its flags, not for its sound bounds). It was STOPPED at the two-hour limit.
- b2 (the three-pass's chambers not packed by their law), caught as predicted:
  - p2 red: 2 of 252 flags;
  - the load case red: 2 loads not as alone, 4 breaking the rule;
  - the switches red: flags not the build's in 2 rows;
  - the walk red: 76 of 300 steps with a held flag not the build's.
  - Its rule case was not finished.
- b3 [part-2] green (as predicted: its flags are not the main pipe's); b3's others, b4, b5
  and b1 were not run.
The rest are run again on the final binary (86acdf4c's code), each break on the cases
predicted to catch it, and b1 on all five.

Read (15:49Z), b8 (the fade's rise 1.5 s) on the final case, walls tree, 947 s: RED ON ALL 45
half a second on (flags 0, settled 0). Every row's rms 0.488 to 0.714 of the built; the
into-X rows: hot vee 0.502 and 0.490 (floor 0.82), four-cam 0.505 and 0.505 (floor
0.891). HELD (about 0.5; the into-X rows under their floors by more than 0.3). It shows a
dip under the floor is read at all; it is a gross break of the whole rebuild.

Read (15:52Z), b9 on the final case: NOT RED on any row (the into-X rows 0.898, 0.886, 0.916,
0.917). My prediction MISSED, and the fault was my break's. A probe of exh.fadeG and its
counter, block by block: fade() runs TWICE A SAMPLE (the counter falls 960 a 480-sample
block). So my 48000 lasted half a second and ended at block 450, where the window opens.
The same factor halves my readings of the fade's times: the rise is some 6 ms as shipped,
not 12; b6's 0.6 s was some 0.3 s; b8's 1.5 s some 0.75 s.
b9 is set again to 96000 calls, one second (the probe: fadeG 0.85 through block 499).
Prediction unchanged: red on every row half a second on, the into-X rows near 0.75 and 0.77,
the others near 0.85.

Read (16:13Z), b9 held a real second (96000 calls) on the final case, walls tree, 1172 s: red
on 15 of 45 half a second on (flags 0, settled 0). My prediction (red on every row) MISSED.
- Red: all four into-X rows (the hot vee 0.778 and 0.766 for 0.82; the four-cam 0.791 and
  0.791 for 0.891), and eleven others.
- Green: 30 rows on first and the four-cam at 0.900 to 0.921, inside 0.90.
- By reading, not shown: fadeG scales the exhaust's output alone, and the heard sound holds
  the engine's other voices too. So a 15 % loss of the exhaust is some 8 to 10 % heard.
As ruled, the case does not catch a rebuild that loses 15 % of its exhaust's level, but on
the into-X rows. Asked of the lead: the rms bound max(5 %, 4 sd / sqrt N) (a tightening),
or the exhaust's own output, or to file as ruled with that said.
Measured against both runs, with max(5 %, 4 sd / 2):
- first, 32 rows: unbroken worst 3.6 % early and 3.4 % settled, against 6.6 % and 8 %; b9
  least departure 7.9 % (caught, 32 of 32);
- four-cam, 3 rows: unbroken 0.7 % and 0.5 %, against 5 %; b9 least 9.4 % (3 of 3);
- hot vee, 4 rows: unbroken 1.7 % and 1.5 %, against 6.4 % and 7.4 %; b9 least 10.2 % (4
  of 4).

## 16:14Z: the lead's 16:13Z: the bounds stay as ruled; the filed break sized to the claim

b10: the exhaust's output held at 0.75 for a real second after the change (as b9, 0.75 for
0.85). Prediction: red on 45 of 45 half a second on. The rows that b9 left at 0.900 to 0.921
fall to some 0.81 to 0.85; the into-X rows to some 0.66 to 0.70. If a row still passes, the
next is 0.70.

(16:17Z) The window's final tree, by the lead's list (16:16Z): 2ad8e81 with the 23 by plain git
am, sums checked, h2-idle-let-go-held after h2-idle-let-go. It gives sim 42261eba, content
f5b5c6ac, tests 4d2df582, host 68a26e1a, tools b953fe4a: equal to P's on all five. My
first try had left the held mend out (my 22 were P's 22, right as far as they went), then
tried it in let-go's place (it did not apply). Building.

## 16:24Z: the lead's 16:22Z correction to the seeds' rule (N4's, on heat-seeds.md)

WHICH KIND MY TWELVE SEEDS WERE: written after reset(rate, true) and before the first
block, by HEAT's recipe: the third kind, ANOTHER ENGINE OFF THE LINE each (each cylinder's
bias redrawn). The floors 0.82 and 0.891 and every sd in the case were set on those.
The case now takes the default engine (no seed written) as the first of its four, and three
other engines.
Prediction (before [.wallscratch10], the default engine by itself, walls tree): the
into-X rows half a second on read 0.86 to 0.93 (inside the seeded engines' spread, above
the floors 0.82 and 0.891); the senses out of an X and first's other rows 0.95 to 1.05;
under b10 (0.75) every row about 0.80 or under, so red.

Read (16:27Z), the DEFAULT ENGINE by itself (no seed written), walls tree, half a second on, rms
(sharpest) typed over built; unbroken | under b10 (0.75 for a second):
- hot vee held, crossKind 1 -> 2: 0.903 (1.091) | 0.704 (0.873)
- hot vee held, 0 -> 2: 0.880 (0.868) | 0.679 (0.689)
- four-cam, 0 -> 2: 0.914 (0.960) | 0.712 (0.751)
- four-cam, 1 -> 2: 0.906 (0.862) | 0.706 (0.666)
- first mufKind 0 -> 2: 0.923 (1.013) | 0.713 (0.776)
- first mufKind 1 -> 0: 0.946 (1.344) | 0.795 (1.129)
- first resonator 1 -> 2: 0.990 (0.995) | 0.831 (1.050)
- hot vee held, 2 -> 0: 0.980 (1.114) | 0.824 (0.934)
Settled, every row 0.986 to 1.027 on both.
The default engine sits INSIDE every floor: into-X 0.880 to 0.914 against 0.82 and 0.891;
first's mufKind 0 -> 2 0.923 against 0.861. The prediction held for the into-X rows (0.86
to 0.93), and MISSED by a hair for first mufKind 1 -> 0 (0.946 against 0.95 to 1.05). Under
b10 every row reads 0.831 or under. first mufKind 1 -> 0's sharpest step 1.344 is the
default engine's own draw: the one draw I read as a red at 12:24Z, which HEAT's sixty
seeds put at 0.982 in the mean.

## 16:29Z: the lead's 16:27Z: first mufKind 1 -> 0 on the default engine, at twelve other moments

My 16:27 note weighed the played engine's 1.344 by sixty OTHER engines: the wrong way round
(the lead). Measured now: first mufKind 1 -> 0 on the default engine at twelve other moments
(noise.rs written AFTER the first block, the bias kept), typed and built on the same
moment, walls tree [.wallscratch11].
Prediction: the sharpest step half a second on, mean 1.00 to 1.10 over the twelve, sd
0.08 to 0.15, at most 2 of 12 over 1.30: that moment's chance (the lead's case (a)). If 3
or more are over, it is the played engine's own step (case (b)).

(16:31Z) The lead's 16:29Z, from HEAT's head of heat-seeds.md: the "default engine" of my
harness is NOT the application's. My case's order (reset(), applyBuild, reset(rate, true))
draws other biases. reset(rate) then applyBuild is the application's (a fresh open, the
census). So my 16:27 "default engine" figures were one more engine off the line, and are
read once more. The case's first run takes the application's order now; its three seeded
runs keep their route (they redraw the biases, kind 3). The twelve-moment run of 16:29
was stopped unread (the same wrong engine).
Prediction (the application's engine, walls tree): the into-X rows 0.86 to 0.93, inside
their floors; first mufKind 1 -> 0 at twelve moments (seed after the first block), the
sharpest step half a second on, mean 1.00 to 1.10, at most 2 of 12 over 1.30; under b10
every row 0.85 or under.

Read (16:35Z), on the APPLICATION's engine (reset(rate), then applyBuild), walls tree:
- first mufKind 1 -> 0 at twelve moments (seed after the first block): the sharpest step
  half a second on, mean 1.022, sd 0.083, 0 of 12 over 1.30 (least 0.875, most 1.149);
  rms mean 1.004. The application's own draw: 0.930 (rms 1.000). HELD: it is chance and
  not the played engine's step (the lead's case (a)). The 1.344 of 16:27 was my harness's
  other engine.
- The rows of 16:27, on the application's engine, unbroken | b10: hot vee 1 -> 2 0.903 |
  0.704; 0 -> 2 0.880 | 0.679; four-cam 0 -> 2 0.914 | 0.712; 1 -> 2 0.906 | 0.706; first
  mufKind 0 -> 2 0.909 | 0.700; 1 -> 0 1.000 | 0.840; resonator 1 -> 2 0.982 | 0.823; hot
  vee 2 -> 0 0.980 | 0.824. Inside every floor unbroken; 0.840 or under under b10. HELD.
- The hot vee's and four-cam's rows read the same to three places on both orders of calls;
  first's moved. Not looked into.
The stale b10 45-row run (the case's earlier form) was stopped unread. The final form
(the application's engine first of four, the comment's words, b10's 25 %) runs now:
unbroken and b10 on the walls tree, predicted green and red on 45 of 45.

Read (16:47Z), the breaks on the final binary (86acdf4c's code), walls tree:
- b1 (the tubes not unpacked): p2, load and rule GREEN (held: no kind packs +1, +3). Its
  sw and walk were KILLED by my own pkill at 16:34, which matched their binary's path when
  I meant the stale b10 run. My fault; no result. Run again.
- b2: the rule RED, 1 of 306 (stock-quiet) (held). Earlier: p2, load, sw, walk red.
- b3 (the main pipe's reset out): load RED (5 loads not as alone, 53 breaking the rule);
  walk RED (36 of 300) (held).
- b4 (the post pipe's reset out): sw RED (flags not the build's in 2 rows) (held); walk
  GREEN, 0 of 300. My prediction (the walk) MISSED: the walk's random fields never set
  crossAt 1 with a resonator, so it does not reach the post pipe as an inlet. Not shown.
- b5 (the link's unpack out): sw RED (flags 3, settled 2, early 2); walk RED (4 of 300)
  (held).
So every break of the pack's is caught by at least one case; b1 is no break.

Read (17:02Z), the final form (fb16e2b2, patch 2c8964b0…) on the walls tree: unbroken GREEN on
45 of 45 (half a second on rms 0.890 to 1.023; 1341 s); b10 (0.75 for a second) RED on 45
of 45 (0.687 to 0.858; 1419 s). Both HELD. b1's walk green, 0 of 300 (held: no break).
FILED as the window's 24th, on the 23. It applies plainly (head 3f6dc183; sim 42261eba;
tests 07a1898a with it). The last run there is going.

Read (18:02Z), the LAST RUN: the window's 23 with g-rebuild-seeds (head 3f6dc183; sim 42261eba,
tests 07a1898a). The day's tier: 1098 passed, 2 failed, 0 skipped of 1100; the two are the
keys (host.sim.bakes; ui.build's BakeTablesTests.cpp:90 and :156, "waiting to bake"), as
every sim/ patch before its bake. [part-2] 57028 assertions in 14 cases green; the walk 0 of
300 green; the 45 switches green (flags 0, settled 0, early 0), 1102 s. HELD.

Read (18:08Z), b1 (the three-pass's tubes not unpacked) on the 45 switches: green (flags 0,
settled 0, early 0). HELD: b1 is no break. Every break of the pack's is read.

## 18:42Z: the lead's 18:37Z: the five moments by day are too slow (VER3: 34.4 s alone; the entry 169 s)

Read (18:42Z), exhaust.engine-2 alone on the window's 23 with g-rebuild-seeds, --durations: the
entry 169 s. Mine in it, 70.4 s: the five moments 35.1, a three-pass at idle 13.5, the
pack's [part-2] 11.6, the glide's 10.2. The others: an engine bore dragged on the older
exhaust 21.2, a tail bore typed while idling (the older case) 14.3, the kinds' glide 14.7,
the older exhaust at 8 times the ramp 13.8, the bangs' books 10.8, and five more, 21.1.
b11: bc07e8f6's spreading cut back to one sample (Duct::zJ and XEnd's design jump once a
control step again: the stair), on the 23's sim/.
Prediction (before [.tailscratch]): first, the five moments, typed over alone,
- unbroken: under 2.51 at all five, on both engines (the case's and the application's);
- b11: over 2.51 at all five, on both: one moment by day is enough. The figures of 24 Dec
  (the junction's part out alone: 75 of 75 over; the end's out alone: 60 of 75) say the
  whole stair is caught at nearly every moment.

Read (18:44Z), [.tailscratch], first's tail bore typed 4/3, typed over alone at the five moments:
- the case's engine: unbroken 1.368 to 1.433; b11 2.822 to 3.092;
- the application's engine: unbroken 1.422 to 1.546; b11 3.127 to 3.387.
HELD: every moment under 2.51 unbroken and over it with the stair back, on both engines.
Prediction (before b12, the end's spread alone out, and b13, the junction's alone out; the
application's engine): b13 over 2.51 at all five (24 Dec: 75 of 75); b12 over 2.51 at three
or four of five (24 Dec: 60 of 75).

Read (18:46Z), the partial breaks, typed over alone at the five moments:
- b12 (the end's spread alone out): the case's engine 2.313 to 2.576 (2 of 5 over 2.51); the
  application's engine 2.608 to 2.870 (5 of 5).
- b13 (the junction's alone out): the case's engine 2.402 to 2.587 (3 of 5); the
  application's 2.718 to 2.973 (5 of 5).
My prediction (b13 5 of 5; b12 3 or 4) held for b13 on the application's engine and MISSED
for b12 there (5 of 5). On the case's engine both parts are caught at only 2 and 3 of 5.
So by day ONE MOMENT on the application's engine: 3600 samples into the beat, where the
weaker of the two parts reads highest (b12 2.837, b13 2.973; b11 3.372); unbroken 1.490.
The margin over 2.51 there is 0.33 for the weaker part.

Read (18:52Z), g-tail-one-moment (5fb00689 over 3f6dc183, patch 8249916b…), the window's 23 with
g-rebuild-seeds: the day case at one moment (3600) on the application's engine, alone 14.0 s
(was 35.1 s at five); 1.490 green; red under b11 3.372, b12 2.837, b13 2.973. The entry
exhaust.engine-2 alone 148 s (was 169). Its cases sum to 148.0 s: the six largest 92.7
(N1 17.7 and 14.8; mine 16.5, 15.9, 13.7; g-solve-open 14.1), eight others 55.3.

(00:15Z, 31 Dec) g-night-costs filed (b739cecb, patch 6837602c…): CMake alone, the night's two longest
in entries of their own (the whole cycle TIMEOUT 5400 COST 2000; the switches TIMEOUT 3600 COST
1500). Checked by ctest -N and --show-only: 18 exhaust nightly entries before and after; each
named once; properties as written; each command selects its one case. The two cases not run.

## 03:52Z, 31 Dec: HEAT's finding (heat-headers.md section 13): a stated pipe length runs a hair apart by how it was loaded

The lead's ask: reproduce on 1d41b0ad with one build stating primLen, find what carries over, the
smallest mend, its census, and a case. Scratch first: first.json given exhaust.primLen in a
scratch worktree (wtTW), the core cases "first.json's two routes after the key" (every field)
and "the application's first build ... runs as an init with it would" (the torque, to the bit).
Prediction, before the run: the field case lists the builder's pipes' running means (mInF and
its kin) apart in the first block, and no wall temperature (HEAT's walls are set at the rest,
the same on both routes). The carrier is in Duct (sim/exhaust/duct.fm, mine): a state that
clear() empties but a resize with a new length leaves, so a route that sized the pipes for the
default's lengths first keeps a trace.

Read (04:08Z), wtTW on 1d41b0ad, first.json given primLen [0.5 x4] (scratch). The field case red
on 333 fields, not one of them the builder's pipes: boost.mach 325, ecu.one 3, listen 3, ex.stPh
1. These are fields that hold still 2.5 s on. The torque case red (231.033...). With the file as
shipped both are green (511 of 511). So my prediction's "the field case lists mInF" MISSED: the
field case cannot see it, because the pipes' state moves on both runs.
A scratch probe ([.groutes], scratch only, never filed): route 0's whole state taken from route
1's for chosen fields, right after the load and before the first block, then the torque case's
run (noise and biases paired; biases 0.01 k). Torque at 1500 floored, 5 to 6 s:
  nothing taken: 234.813624605 against 235.221095471;
  exh.b.net.d (every duct field): equal, 235.221095471;
  mInF; fd's kin (rF ageF dPrevF; fd itself is no field); both: apart, as nothing;
  halving the names: dNom ALONE makes them equal.
So my carrier MISSED as named: it is not mInF but the delay itself. Duct::clear() times the
steepening line (fd, rF, ageF, dPrevF) from dNom, and the builder clears BEFORE it sizes
(slots.fm build, settleIt 0 on the engine's configure, as the reference does). dNom is then the
last engine's: 4 samples after an init, the default V8's after it. It lives in sim/exhaust:
mine, not HEAT's walls. HEAT's 04:00 narrowing (settle after pipes) agrees.
Trial mend (wtTW): Duct::clear times the line for 4 samples, a new pipe's delay, always. First
with primLen: 235.221095471 on both routes, route 1 unmoved; the core [models] cases 511 of 511.

Prediction for the census (04:08Z, before it is read), [.simhash] with parts, sim at 1d41b0ad against
sim with the mend, the same binary, on the shipped content: the census plays every build through
the shared player (reset(rate), then the build), so each start was timed for the default V8's
delays and now for 4 samples. I predict it MOVES builds: every build of exhaust model 1 whose
steepening pipes' delays differ from 4 samples, which is near all of them, so 200 or more of
306. Model 0 builds move too (the reference's pipes clear the same way in Exhaust::clear before
refPipes). The risk I name before running it: the reference (sim/ref, never edited) clears by its
own dNom, so a null that plays sim and sim/ref through a player with history may go red.

Read (04:13Z), the census, [.simhash] with TEE_SIMHASH_PARTS=1 (it lists 305), sim 1d41b0ad against
the mend, one binary: 105 of 305 move. Speed at the end, moved builds: median 0.97 rad/s, the
largest 7.54 (engines/bike-i4-screamer), 6.70 (bike-i4-600), 6.12 (ref-04-inline-3). 200 do not
move, among them the V8s near the default (big-bore, flat-plane 4.5, four-cam, supercharged,
cams/*, boost/roots-v8). My "200 or more of 306" MISSED: 105. Why those 200 hold, not yet read.

Prediction (04:13Z), before the run: a probe per build, its two routes paired as the core torque case
pairs them (noise.rs and ex.noise.rs before the key and in its first block, the biases written
there), then the census's 3 s (idle, floored, off), hashed. Route 0 the shared player as the
census loads; route 1 the same then reset(rate, true). On 1d41b0ad's sim: the routes apart on
the 105 that moved and equal on the 200 that did not. On the mend: equal on all 305, unless a
route slip that is not the pipes' stands somewhere (then named, not mine to mend).

Read (04:24Z): the trial mend in Duct::clear is WRONG. ref.null red in all ten entries (#10 to #19;
quick: large-diesel truck 2.3 dB, v8 bench 3.2 dB deep, wanted 100). Duct::clear is the model-0
pipes' clear too, and those must be the reference's (sim/ref clears by its own old delay, history
and all). The census's 105 were that trial's, model 0 included: void as a figure for a mend.
Why it moves at all, read from delays dumped at load and after the first block (base sim): a
cleared line holds zeros, so a line timed SHORTER than its new delay only catches up and the sound
is the same; timed LONGER, the first pulse leaks out as a ramp (network.fm's settle note). Route 1
(initialised over the build) clears timed for the build's own cold sizes: first.json's 198.5 to
223.9, its stated-length copy's 132.3 to 149.2. Route 0 clears timed for the default V8's 198.5 to
223.9. The stated copy sizes to 135.0 to 152.3: shorter than route 0's, longer than route 1's.
Mend B, the builder alone (network.fm XNet::clear: each used pipe cleared, then its line timed
for 4 samples, a new pipe's; settle's timing put in the same helper): on first with primLen
235.221095471 both routes; the core [models] cases 511 of 511 with and without it; ref.null quick
green.
Prediction (04:24Z), before they run: the census on mend B moves only exhaust model 1 builds, fewer
than 105, perhaps 40 to 90 (those whose cold or previous timing ran longer than the sized pipe).
The route probe on mend B: every build the same on both routes but bike-cruiser (apart on base too,
so not the pipes); the full ref.null green.

Prediction (04:26Z), before the new case runs ("every stated exhaust length is heard the same loaded alone
and loaded after another build", RebuildKindTest.cpp, wtTW): ten lengths, each short, three routes
(initialised over it; after the default; after the same build with that pipe long, configured by a
block), the sound's bits from the key 1.3 s, paired. On 1d41b0ad's sim: apart for the steepening
pipes' lengths (primLen, colLen, mainLen at least; the post pipe and the crossover's maybe), the same
for the rest (mufLen, tailLen, resLen, linkLen, gateLen: no steepening there). On mend B: all ten
the same. Heard: all but gateLen perhaps (first.json may have no external gate).

Reads (04:39Z), on the predictions above:
- The case on the 1d41b0ad sim: red, primLen, colLen and mainLen apart, the seven others the same.
  Held, except crossLen and postLen, which I gave as "maybe": the same. On mend B: all ten the
  same, 162 of 162 (after two corrections to the case: resLen needs the packed bottle; the gate's
  pipe is heard only floored 1.5 s; and the "after another" route of a block on a running engine
  tested another thing, apart for every length on both sims).
- Census on mend B: 54 of 305 move (predicted 40 to 90: held). Speeds -3.6 to +4.4 rad/s.
- The route probe: 44 of 305 apart on 1d41b0ad, 42 on mend B. My prediction ("equal on all but
  bike-cruiser") MISSED: a wider slip, partly mine (the application's route takes the exhaust's
  fade and apply(), a build initialised over itself configures). Not mended: the page's section 4.

## 04:49Z, 31 Dec: the lead's 04:40 question: the roadster, the muffler's length out typed, the first write's thump

IE-C: 0.4523 of the idle's own at 1760 samples on (bound 0.5); the case's 2160 reads 0.26 now, 0.41 on
"the simulator of 23 Dec". The bisect: the listener's one row (scratch filters in wtTW), the roadster at
1760 and 2160, sim/ set to each of the window's 20 sim commits from its base 45adf5c7 (51c3ec2c) to
4426ef63 (1d41b0ad), content at 1d41b0ad; then content toggled at the end. The listener's absolute
thump and the idle's own printed beside the share.
Prediction, before it runs: the move at 1760 comes from 9e0f23d8 (g-rebuild-glide's first, what a
junction and the open end see a sample at a time), since a typed muffler length is a size that glides
and that patch changed what its first 20 ms are. The thump itself grows; the idle's own moves little
(under 5 %). 2160 falls from 0.41 to 0.26 at the same patch (the moment moved, the hill shifted). The
walls in double (82d6b6de) and the idle's patches move it by under 0.01.

Read (04:57Z): MY PREDICTION MISSED. None of my patches moves the row: 9e0f23d8 to 7df9873c read the same
to six digits as the tree before them at all three moments (1760, 2160, 960). It moves at two patches
not mine, and with the content's bake (1760 thump / the idle's own, then 2160 and 960):
  base 45adf5c7 (51c3ec2c):             0.12 (0.00159146 / 0.0128823); 0.35; 0.38
  1332a0d4 heat, the coolant's own heat: 0.40 (0.00504422 / 0.0127269); 0.25; 0.19
  82d6b6de the exhaust walls in double:  0.45 (0.00573716 / 0.0126856); 0.26; 0.24, to 4426ef63
  content before 1d41b0ad's bake, sim 4426ef63: 0.42 (0.00534867 / 0.0126222); 0.27; 0.23
The thump grows, x3.6 at 1760 over the window; the idle's own falls 1.5 %. 2160 and 960 fall as 1760
rises. Full page: g-roadster-thump.md.

Read (05:17Z), the tier on g-stated-lengths 69a72980 (clean tree, 335cad4f over 1d41b0ad): 1100 passed, 4
failed, 0 skipped of 1104. Red: exhaust.engine-1 and exhaust.engine-all ("model 1 at its defaults is
model 0 in the engine", depths 2.41, -0.74 and 0.69 dB on layouts 5, 10 and 12, wanted 60; identical to
the bit on 1d41b0ad); host.sim.bakes (knockLimitCurrent; firstAlone against parked); ui.build (bake
state). THE FILING IS WITHDRAWN: it broke a ruled property. Model 1 laid out as the reference must
carry the reference's history, line timing and all.
Mend C (wtTW): XNet::clear times the lines for 4 samples only when the build states one of the
implied lengths (primLen, colLen, mainLen, mufLen, tailLen, any element); a build that states none
keeps the reference's timing. On it: first with primLen 235.221095471 both routes; core [models] 511
of 511 with and without; identity "identical to the bit"; the new case 162 of 162.
Prediction (05:17Z), before they run: the census on mend C moves 0 of 305 (no shipped build states one of
those lengths, HEAT's section 13); ref.null green; the tier 1104 of 1104 (the bakes and ui.build were
red from the moved builds).

Read (05:23Z): the census on v2 (9f005f6c over 1d41b0ad, clean tree, [.simhash] with parts): 0 of 305 move.
Held. The tier is running on it.

Read (05:43Z), v2's first tier (9f005f6c): 1101 passed, 3 failed, 0 skipped of 1104. My "1104 of 1104"
MISSED, twice over:
- host.sim.bakes and ui.build: the tables' key holds sim->sourceHash(), so any sim change makes them
  stale, sound moved or not. They are every sim step's until the window's bake. (I had put v1's down
  to its moved builds: wrong, corrected on the page.)
- exhaust.engine-all: the new case carried [engine] but no part, which that entry refuses. Now
  [part-1] (f446e2da, amended): engine-1 59.6 s, engine-all green, the case 18.5 s alone. The tier
  runs again on f446e2da.

## 06:49Z, 31 Dec: the lead's 06:48 card: two typed rows of first.json over their bound at moments no case plays

IE-X: the first write's thump in 20 ms, of the idle's own (bound 0.5), at 1d41b0ad: the primaries' bore out
0.688 at 1040 to 1056 samples on, the length out 0.690 at 1048 to 1064; a rise over ~60 samples and a cliff
inside 8; the difference some 800 samples after the write; the turbine's inlet pressure the first value to
part by 1 %, ~310 samples after; N1's ramp law does not end it.
Prediction, before any run: the cause is the steepening primaries under a glide. A typed primary moves its
delay (dNom) while a blowdown pulse is in the line. The arrivals written for the old delay and those for the
new cross, and Duct::read's reader (rF, ageF, the dPrevF - 0.5 floor) bunches them into a step at the
turbine's face. The cliff is whether the pulse's front was written before or after the glide began. Cuts I
expect to end it: the primaries not steepening (steep 0) ends both rows; the glide taken out (the size at
once) moves or ends them; the turbine's housing is the place the step is heard, not its cause.

Read (07:16Z): the floor's binds per primary are the same with the typed write as without it (d0 1455, d1 1937,
d2 2340, d3 1908 over the run): my "the floor binds under the glide" MISSED as a mechanism. The cuts
change the whole engine, so they may move the hill: withdrawn as a finding (page section 1b). 1d41b0ad
over the whole cycle (75 starts, every 80): bore out 0.69 and length out 0.60 at 1040 alone, every other
start under 0.5.
Prediction (07:16Z), before the shift test runs (the typed run against the alone shifted -48 to +48 samples,
over the first 20 ms, the thump of the difference): at 1040 the unshifted 0.69 and 0.60 fall under 0.2 at
a shift of a few samples (not 0). The write moves the engine's next pulse in time, and the measure's
difference of two near-alike pulses saturates near the pulse's size: IE-X's "three changes at one
height". If instead no shift brings it under 0.4, the difference is a sound of its own, and the floor is
back in question.

Read (07:27Z), by IE-X's measure (its message, 07:27): NOT A SHIFT IN TIME. My prediction MISSED.
- The idle against itself 1, 4 and 16 samples later reads only 0.034, 0.096 and 0.234.
- The typed run's next pulse is really 1.30 times the ordinary, 18 samples later, smooth.
- The engine left alone makes such pulses by itself: 5 of 66 in 2 s over 1.15 of the median depth.
So the meter reads "outsized less ordinary". Next, mine: what makes the outsized pulse in the untouched
idle. Prediction (07:27Z), before it runs: the outsized pulses are the steepening primaries' (with the
primaries not steepening, or no floor, the untouched idle has none over 1.15 of the median in 2 s).

Read (07:41Z): the outsized pulses are NOT the steepening's: without it 4 of 68 over 1.15 (up to 1.32); without the
floor 5 (1.37); against 2 (1.22) on 1d41b0ad. My prediction MISSED. Nor the cylinders' work (IMEP 0.95 to 1.04),
the flow noise (5, 1.33) or the mechanical voices (2, 1.22). Page g-typed-primaries.md section 1c.

Prediction (07:42Z), before the core bench probe runs (the lead's 07:42): first.json with the listener's stated sizes,
2 s of pulses (the left ear's troughs, as before) after 4 s of idle, three ways:
- free: as the listener's, 1 to 3 over 1.15 of the median, the largest about 1.2;
- the speed held fixed at the idle's own (the dyno): the tail's pulses even, NONE over 1.10 of the median, the
  largest under 1.08 (within the cylinders' own 0.95 to 1.04 and a little);
- the held speed wandering by +-15 rpm (30 rpm, the idle's own) at 0.5 Hz: the outsized ones back, 1 or more
  over 1.15;
- held fixed with the turbine's part cut out: even, as held fixed.
If held fixed still gives pulses over 1.15, the unevenness has another maker.

Read (07:46Z), the core bench probe ([.gheld], scratch, 1d41b0ad): THE OUTSIZED PULSES ARE THE TURBINE HOUSING'S.
- As shipped: free 1 of 68 over 1.15 (the largest 1.42); the dyno held 2; wandering +-15 rpm 8 (1.49).
- The housings cut out (no housing on the exhaust's side, the turbo still running): free 0 over 1.10 (the largest
  1.048); held 0 (1.058); wandering 0 over 1.15 (1.119); pinned 0 (1.042).
MY PREDICTION: "held fixed -> even" NOT TESTED as asked: no hold I could reach is fixed at the firing's scale (the
dyno 991 to 1031 rpm; the bench's holdSpeed does not act at idle; the crank's speed written each block 993 to
1039). "With the turbine cut, even as held": HELD. My reading, the pipes' acoustics with the speed's wander:
MISSED. The pulses are even within the cylinders' own (1.04) once the housing is out, whatever the speed does.

Prediction (07:47Z), before the probe runs on N4's turbo stack (sim 5cba88a8, rebuilt by its sums over 1d41b0ad;
content 4fedbeb9 with n4-turbo-builds-2): first.json's idle, 2 s of pulses, as [.gheld] reads them.
- the build as shipped (1d41b0ad's first.json: one scroll fed) on the stack's code: STILL UNEVEN, 1 or more of 68
  over 1.15, the largest over 1.2, as on 1d41b0ad;
- the stack's own first.json (both scrolls fed, its short manifold, A/R 0.50): EVEN, none over 1.10, the largest
  under 1.08: near the cylinders' own, as with the housings cut out.
Each read twice: with the listener's sizes stated over it, and as the file states it.
If the stack's own four is still uneven, the unevenness is the housing's and not HEAT's mean of two houses.

Read (07:50Z), N4's turbo stack (sim 5cba88a8, by its sums; content 4fedbeb9), first.json's idle, [.gheld]:
- the build as shipped on the stack's code: EVEN. Free, none over 1.10, the largest 1.052 (the listener's sizes;
  1.046 as the file states); wandering, none over 1.15 (1.118). MY PREDICTION ("still uneven, one scroll fed")
  MISSED, because N2's n2-scroll-feed (93c841c6) runs a twin scroll fed by one collector as one scroll IN CODE:
  the shipped four is no longer one-fed-of-two on the stack, whatever its file says.
- the stack's own first.json: EVEN, the largest 1.066 free, 1.106 wandering. HELD.
- 1d41b0ad, the same probe: uneven, 2 of 68 over 1.15, the largest 1.399 (as the file states it).
An empty G_BARE counted as set in my first loop, so its two columns were one run twice; re-run with it unset.

## 11:05Z, 31 Dec: the lead's 11:04 card: the turbo's hiss, which maker after the turbine

N3: on the stack at 3000 rpm the 2 kHz octave is 10 dB under the unblown engine's at the turbine's outlet and
6 dB over it at the tail. The makers after the turbine (network.fm, READ):
- the flow's noise at a branch: flowK 0.017 x the loss coefficient x 1/2 rho u^2, u = the branch's flow over its
  area; no cap; pressure ~ u^2, power ~ u^4;
- the jet at the tail's mouth: jetK 0.005 x un^3 x puff x area, un = (the mean flow / the area) x 0.025, capped at 4
  (160 m/s); power ~ u^6 to the cap.
Prediction, before any run (first.json floored on the dyno, warm, at 3000 and 6000; the octaves of the output; each
maker's part as the energy the output loses with it off; 1d41b0ad first):
- the jet at the tail makes most of the 2 kHz octave on the turbo (it goes off and the octave falls 6 dB or more);
  the flow's noise at the joints is the smaller part;
- with the turbo the jet's part is 10 dB or more over the unblown engine's: the mean flow is about twice, and u^6
  gives 18 dB for twice the speed;
- the cap is not reached (un under 4) at 3000; it may be at 6000.

Read (11:10Z): the turbo's hiss. My "the jet the larger part" MISSED: at 2 kHz the flow's noise at the joints is the larger
on both trees (stack 3000: -36.2 against the jet's -38.5). "The jet's part 10 dB or more over the unblown's" HELD on the
stack at 3000 (+13.1); on 1d41b0ad there is little hiss at all (turbo and unblown within 1 dB above 1 kHz). "The cap not
reached at 3000, perhaps at 6000": HELD (un 3.31; 5.49). Why more: the derived pipes follow the displacement alone, so the
turbo's gas runs 1.77 times as fast at the tail (132 against 75 m/s). Page g-turbo-hiss.md.

## 11:15Z, 31 Dec: the lead's 11:08 card: a pipe at another mean pressure takes its own (g-pipe-mean)

Prediction, before the builder's half runs in scratch on 1d41b0ad (Duct::set at a mean the builder gives; before
a turbine outside + pTurb, after it outside + pConv / pMuf; the tail at the outside's; nothing for an unblown build;
the valve's gain NOT yet mended, the lent line asked). first.json floored on the dyno, 8 s, the output's octaves:
- the firing band (the 125 Hz octave at 3000 rpm) at the tail rises 3 to 6 dB with the turbo (N3's trial: 4 to 7
  given back);
- the torque at 3000 falls a few per cent (N3's: 323 for 335 on the stack): on 1d41b0ad from 353 to 335 to 345;
- the unblown first.json the same to the bit (the switch).

Read (11:16Z), the builder's half in scratch on 1d41b0ad (the valve's gain not mended), [.ghiss]:
- unblown first.json at 3000 and 6000: THE SAME TO THE DIGIT in every octave and the torque. HELD.
- turbo at 3000: the 125 Hz octave -26.56 for -30.02, +3.5 dB (predicted 3 to 6: HELD); 250 Hz +8.3; 2 kHz -1.5.
  Torque 351 N m for 353: my "335 to 345" MISSED, it moved 0.6 %.
- turbo at 6000: 250 Hz +8.7, 500 Hz +9.5; torque 291 for 287.

Read (11:18Z), the whole mend in scratch (the builder's half, Valve::gkOf at the port's mean, the one lent line in
sim/engine.fm): turbo first.json at 3000: the 125 Hz octave -27.10 for -30.02 (+2.9), 250 Hz +6.4; torque 354 for 353.
At 6000: 250 Hz +8.7, 500 Hz +7.3; torque 292 for 287. Unblown: the same to the digit.
Prediction (11:18Z), before the census ([.simhash] with parts, the mend against 1d41b0ad) is read: only builds with a
turbine on the builder's exhaust move: the turbo archetypes, their engine parts, first.json, the turbo combos and
findings; every unblown and every supercharged build (no housing) the same to the bit; and every build of exhaust
model 0 the same (the switch reads the builder's housings).

Read (11:24Z), the census on the whole mend ([.simhash] with parts, against 1d41b0ad, the same content): 50 of 305 move,
every one a build with a turbine on the builder's exhaust (boost.kind turbo or twin turbos, the machine's); none
unblown, none supercharged (boost/roots-v8 and the supercharged V8 the same), none of exhaust model 0. HELD.

Read (11:26Z), WITH NO PREDICTION WRITTEN BEFORE IT (my slip: the probe was run before I wrote one): the turbine's loss
at the firing tone, first.json floored, by a per-sample probe of my own ([.gloss]: the collector's wave arriving at
the housing against the downpipe's leaving it, p^2 / z, within 8 Hz of the tone):
  1d41b0ad: 16.90 dB at 3000 (100 Hz), 13.57 at 6000 (200 Hz): N3's 16.5 and 13.6 by another probe;
  the whole mend: 12.93 and 7.67: inside the sources' 6 to 13 (N3's trial: 13.0 and 8.3).
The pipe before the turbine now has z 2.45e5 to 2.86e5 for 1.0e5 to 1.05e5 (its gas at 236 to 290 kPa absolute).

Read (11:31Z), WITH NO PREDICTION WRITTEN BEFORE THEM (my slip, twice more): (a) the drift over a floored rise from idle
(first.json, 3 s): the output's sharpest corner 0.0126 on the mend for 0.0158 on 1d41b0ad, its thump 0.107 for 0.135,
the peak 0.098 for 0.059: no click from the moving mean. (b) Figure (4), a scratch trial never to be filed (model 0's
headers at outside + the ports' mean, and the builder's switch off): the Default, the V8, the small block and the V6
floored at 3000 and 5000: the torque -1.6 to +3.2 %, the A level -0.7 to +1.4 dB, an octave up to +4.5 dB.

Read (12:10Z), the default tier on the mend (clean tree wtPM: 1d41b0ad, the five sim files, the three cases; no prediction
written for the tier: my slip): 1100 passed, 4 failed, 0 skipped of 1104. host.sim.bakes and ui.build: the tables' sim
key. calibration.boost.rest (GateTest.cpp:81): the turbo four's exhaust over intake port at 6500, 1.76 for 1.65 on
1d41b0ad (bound 1.7). diesel.brakes (BrakeTest.cpp:247, 262, 263): the variable-vane brake on High at 2000, manifold
130 kPa for 270, 196 kW for 365. By cuts: the pipes BEFORE the turbine at their mean, in z, do it (V5 127 kPa; V2, V4
with them off 270 and 269; V3, rho at the outside's, 130). Not traced.

Read (12:16Z), the lead's test of my guess (the mean frozen at its fired value as the brake comes on, scratch): the brake
is WORSE, not held: shaft 0.177 at 1 s, 0.003 at 12 s; pTurb below the outside's. MY GUESS (a loop of the mean through
the pipes' own z) IS REFUTED. With the steepening off the brake holds (0.886); counted, the steepening's clamps and
floor are what the mend's waves reach (the floor 80 % of the brake's first 2 s, for 6 %).

Prediction (12:19Z), WRITTEN BEFORE THE COUNT (the lead's condition (4) for g-steepening-high): first.json floored at 3000
and 6000, settled 8 s, one second counted, the steepening's x at its +1 and -0.6 clamps and the shock floor binding, per
builder duct, on the whole mend and on 1d41b0ad. Today's law was fitted to 0.7 bar; with the mend a release pulse writes a
wave about 2.5 times the height it did (z at 2.4 to 2.9 times), so I predict: on 1d41b0ad the clamps never or almost never
bind on the primaries (under 0.5 % of samples) and the floor binds under 10 %; on the mend the +1 clamp binds on every
primary at both speeds (1 to 10 % of its samples), the floor 20 % or more, more at 6000 than at 3000. If so, the four's
figures (12.9 and 7.7; 9.0 and 7.0 on the stack; the torque 320) were made on a clipped wave and are provisional.
Downstream of the turbine (side 0's pipes) nothing binds on either.

Read (12:20Z), the count (scratch probe [.gclamp], wtTW: the whole mend plus four counters in Duct::write; the base a copy
of 1d41b0ad's sim/ with the same counters, by TEE_CORE_SIM; first.json floored, 8 s settled, 1 s = 96,256 writes per duct;
the raw output in probes/g-clamp-first-mend.txt and g-clamp-first-1d41b0ad.txt):
  1d41b0ad: x never at either clamp on any duct; the floor binding on the four primaries 3.3 to 4.6 % at 3000 and
    2.8 to 3.6 % at 6000; the collector d[32] 2.4 and 1.3 %; the downpipe d[48] 0.3 and 0.5 %.
  the mend: x at +1 0.00 % at 3000 and at most 0.01 % (two primaries) at 6000, never at -0.6; the floor on the primaries
    10.0 to 13.5 % at 3000 and 15.9 to 18.9 % at 6000; d[32] 8.0 and 10.2 %; d[48] 1.4 and 5.3 %.
  Against the prediction: 1d41b0ad held (clamps under 0.5 %, floor under 10 %). The mend: the +1 clamp on every primary
  at 1 to 10 %: MISSED (it all but never binds: the wave on the four is high but inside x's fit range; the brake's 7,184
  is the brake's own). The floor 20 % or more: MISSED (10 to 19 %). More at 6000 than at 3000: held. Nothing downstream:
  MISSED (the downpipe's floor 1.4 and 5.3 %).
  So: the four's figures were not made on a clipped x, but on a wave whose shock floor binds 3 to 5 times as often
  as today's; whether that floor keeps what the wave carries is the file's case (1); until it says so the figures
  (12.9 and 7.7; 9.0 and 7.0; the torque 320) are provisional.

Prediction (12:23Z), WRITTEN BEFORE THE CASE IS BUILT OR RUN (g-steepening-high case (1), the first form). The case: one
long steepening duct (2 m, gas at 900 K, its wall and its loss off so only the steepening acts), standing at 100, 250
and 400 kPa (the forward wave's mean preset so outside + 2 m = P); a half-sine pulse of 2 ms written in at its near end,
its peak a share pi of P: +0.3, +0.8, +1.5 and a rarefaction -0.5; the far end read. Mass is the integral of the wave
over its mean, energy the integral of its square (one pipe, one z); each against the equal-area solution worked in the
case itself (Whitham 1974, sections 2.8 and 6.11: each sample on its own characteristic at c + u from the exact simple
wave, 6 (1 + pi)^(1/7) - 5 for gamma 1.4; where they cross, the shock fitted by equal areas). The two laws I reason from
the code (Duct::write and read): the floor (no arrival sooner than half a sample after the one before) holds a
shock's high samples back instead of cutting a lobe, and the reader takes what has arrived between arrivals, so:
  (a) the mass out against in: within 1 % where the floor does not bind (pi +0.3 at every mean); where it binds
      (+0.8, +1.5) off by more than 1 %, and I predict GAINED (the held-back samples spread over more time);
  (b) the energy: over the equal-area solution's (kept where a real shock dissipates) by 2 % or more at +0.8 and +1.5;
  (c) the x law at +1.5 (x 1.3, clamped at 1): the peak arrives late against the exact c + u (2.0 for 1.56);
  (d) the -0.5 rarefaction (x -0.43, inside the clamp): mass within 1 %;
  (e) the same pi at the three means gives the same result to 1 % (the law is in pi), so the case is red at every mean
      or none for a given pi, NOT red at 400 alone; a blowdown of fixed mass is a smaller pi at a higher mean
      (its wave in Pa does not depend on the mean: case 1 of g-pipe-mean), so it steepens LESS at 400.

Read (12:29Z), the case (scratch, wtTW: tests/sim/exhaust/SteepHighTest.cpp, [exhaust][steep-high], XTest::steepRun; a
row at pi +0.1 added after the prediction, said; my case's own first faults mended before reading: the reference's
lead-in too short for a shock to run ahead of the front, and the floor's count overwritten by the linear run). The
same to the digit on the mend and on 1d41b0ad's sim (the steepening does not read z), and the same at 100, 250 and 400:
  pi +0.1: no shock (the equal-area's energy 1.0000): mass out/in 1.0068, energy 1.0072; the floor never binds.
  pi +0.3: mass 0.895; energy 0.831 of the equal-area's (its own 0.9989: a shock just formed); floor 113 writes.
  pi +0.8: mass 0.728; energy 0.642 of the equal-area's 0.951.
  pi +1.5: mass 0.655; energy 0.605 of the equal-area's 0.908; x clamped at 1.
  pi -0.5: mass 2.563 (the trough's return stretched); energy 3.50 of the equal-area's 0.717; floor 693.
  Against the prediction: (a) within 1 % at +0.3: MISSED (a shock forms in 2 m at +0.3; mass 0.895); where it binds
  off by more than 1 %: held, but LOST not gained for a compression (gained for the rarefaction): my sign MISSED.
  (b) energy over the equal-area's by 2 % or more: MISSED (under it, by 36 to 40 %, for the compressions; over for
  the rarefaction). (c) not measured as written (the peak's arrival); the peak's height kept, 1.500. (d) the
  rarefaction within 1 %: MISSED (2.56). (e) the same at the three means: HELD to the digit; red at every mean,
  not at 400 alone.
  The cause, by a replica in Python (probes/g-steepsim.py.txt): the floor (no arrival sooner than half a sample after
  the one before) holds the peak back on a rising front (here 12 samples), and past the peak goes on pulling the delays
  down half a sample a sample until they meet the natural ones, so the high samples behind the peak are packed at
  half-sample spacing: their mass is lost. The replica: 0.874 with the floor, 0.988 without it (a reader between
  arrivals). The floor, not the clamps, is what breaks; and it breaks at any mean wherever it binds.

Prediction (13:55Z, 31 Dec), g-steepening-high, the census (the lead's condition 2): where today's floor binds on the
unblown builds and on model 0, before the law. The set: every build under content/builds whose exhaust is model 0
(the reference's) or whose aspiration is natural, parts/ left out (its engines are the archetypes' again): 70 builds.
Each on the dyno at full throttle at 0.45 and 0.85 of its redline, 8 s settled, 1 s counted, every duct with steep on
(model 0: prim, sec, pipe; model 1: the network's), on 1d41b0ad's sim with the counters (simbase). The count: the
writes where the floor (no delay under the last one's less half a sample) binds, over the writes.
  (a) no build of the 70 is without the floor binding somewhere at full throttle: the set where it never binds, and so
      where the new law could stay to the bit unswitched, is EMPTY at full load;
  (b) on the headers it binds 1 to 6 % of the writes in every build at both speeds; more at 0.85 than at 0.45;
  (c) after a collector (model 0's sec and pipe, model 1's collector and downpipe) under 3 %, and in the main pipe
      under 1 %;
  (d) the bikes (short headers, high speeds) the most, the diesels and the truck sixes the least.
So I predict the switch by the build is what keeps them to the bit, not a law that never acts on them.

Read (13:59Z), the census (probes/g-floor-census-1d41b0ad.txt, its probe probes/g-floor-census.cpp.txt; 140 rows, the
70 builds at the two speeds, run 13:56:53 to 13:58:40 on simbase, 4 shards, nothing else running):
  (a) the floor binds somewhere in 68 of the 70 at both speeds: HELD, the set where it never binds is empty. Two rows
      are NOT READ, not a "never": large-diesel found its 24 ducts but none written in the counted second (an engine
      not running on the dyno, I believe, not checked); combo/findings/x036-random103 the same to the digit at both
      speeds (the dyno's speed not reaching it, I believe, not checked).
  (b) on the headers 1 to 6 %: MISSED, by far. model 0's prim: median 17.0 % (4.8 to 38.0) at 0.45, 30.7 % (10.4 to
      52.6) at 0.85. More at 0.85 than at 0.45: HELD in every row read.
  (c) after a collector under 3 %, the main pipe under 1 %: MISSED. model 0's sec: median 5.5 % (1.0 to 10.3) at 0.45,
      9.8 % (2.8 to 20.3) at 0.85; its pipe the most of any duct: median 45.5 % (0.4 to 50.8), 59.4 % (1.8 to 63.3).
      model 1's network ducts: median 16.2 % (0 to 60.4), 29.5 % (0 to 75.6).
  (d) the bikes the most, the diesels the least: MISSED, the other way for the bikes: they are the LEAST of the set (all
      ducts 2.6 to 14.7 %), the turbos next (turbo-six-boost 4.2/4.4 %, x004 3.8/1.1 %), the diesels in the middle
      (7 to 23 %); the most the rotary and the high-revving NA eights, sixes and twelves (33 to 47 % of all writes).
  Why I was low: my figure was first.json's (3 to 4.6 % on its headers), a turbo, whose turbine smooths its waves;
  the unblown engine's waves are not smoothed. The main pipe's high count is its length: the floor is a half sample a
  sample whatever the delay, so a long delay's own swing over a wave passes it far more often.
  So: the new law, wherever it differs from today's in a write the floor binds, moves 68 of the 70; to keep them and
  model 0 to the bit (the lead's condition 2) it must be switched by the build, not left to a "never binds".

Read (14:05Z), the census's two rows not read (the lead: find out why before the census is called whole). Both were
not running: Bench::start cranks 1 s, and neither fires in 1 s.
  large-diesel: its plugs first: it fires after 12.5 s of cranking (CarRowsTests waits for it the same way), then holds
      both dyno speeds (1265 and 2361 rpm). Read so: the floor binds on 23.3 % of all its writes at 0.45 and 37.1 % at
      0.85; its headers 24 to 28 % and 41 to 45 %, sec 15 and 25 %, pipe 22 and 25 %.
  combo/findings/x036-random103: cranked 20 s it stays cranking (142 rpm) and never fires; off when the key comes
      back. It is one of the four combo fixtures known never to start (v-cams-start.md), a free main intake valve. Its
      counts were the ducts settling with no engine. It is model 0 with a turbo, so the ruled key holds its law off
      whatever it does. Not a "never binds": no engine to bind on.
  So the census whole: the floor binds in 69 of the 70 at both speeds; the 70th does not run.
  And sim/ref, by reading: the same floor, sim/ref/pipes.fm:476, df = fminf(fmaxf(df, fmaxf(dPrevF - 0.5f, 2.0f)),
  cap - 4), its comment at 91 to 93 the same ("none may arrive sooner than half a sample after the one before"). The
  floor is the original's.

Withdrawn (14:29Z), my line in the 14:05 read that x036's law is "held off" by the key because it is model 0 with a
turbo: WRONG. Its boost model 1 implies the builder (exhaust.fm:14, `implied`), so the key is ON for it, as for
x004, x021 and turbo-six-boost (the hash table, g-steepening-high section 5). It never fires, so nothing of an engine
is moved by it; but the line was wrong.

Prediction (14:29Z), g-steepening-high 5c: the energy the six primaries pass (the [.gbrake] fixture, truck-15l-six with
the vane turbo on the builder, stage 3 at 2000 rpm). Scratch counters in Duct: the forward wave's energy written,
sum of (in - mean)^2, against read at the far end, sum of (out - mean)^2, before the wall and the gain; summed over
the six; over 1 s fired (the last second before the brake) and over the brake's first second. Two runs: the law (the
crossing exact, 5b) and today's floor (the cut switched off, the same tree, the pipe-mean mend in both).
  (a) fired, the law: out/in 0.97 to 1.00 (the cuts' dissipation small at full fire);
  (b) fired, the floor: out/in under the law's, by 2 % or more (it packs and loses);
  (c) the brake's first second, the law: out/in 0.80 to 0.92: the cuts take 8 to 20 % of the release pulses' energy;
  (d) the brake's first second, the floor: under the law's (it binds four writes in five there, 8b of g-pipe-mean).
If (c) holds, the law dissipates in the brake what the case does not test; if (c) reads near 1, the energy is not
lost in the primaries' lines and the brake's fault is elsewhere (what the turbine gets from the collectors).

Read (14:31Z), 5c, the primaries' energy (scratch counters: per primary the variance over the window of the wave
written and of the wave read at the far end, before the wall and the gain, the window's own mean common to both;
summed over the six; a first form against the running mean read over 1 in the brake because the step from fired to
braking moves the mean between a write and its read, and was replaced before reading):
  the law:   fired 1 s 0.9940 (14,758 cuts, 17 fallbacks); the brake's first second 0.9659 (32,170 cuts, 312 fallbacks),
             shaft 0.556 at its end;
  the floor: fired 0.9629; the brake's first second 1.2182, shaft 0.511.
  (a) the law fired 0.97 to 1.00: HELD. (b) the floor under it by 2 % or more: HELD (3.1 %).
  (c) the law in the brake 0.80 to 0.92: MISSED: 0.966, the cuts take 3.4 %, not 8 to 20.
  (d) the floor in the brake under the law's: MISSED, the other way: 1.218, the floor GAINS 22 % (its stretched
      troughs, as the case's rarefaction gained 2.56 of its mass).
  So by my own branch: the energy is not lost in the primaries' lines, and the brake's fault under the mend is
  elsewhere. The law and the floor both collapse the brake (137 and 130 kPa) though one keeps the primaries' energy
  to 3 % and the other adds 22 %; and the steepening off holds it (0.886). What is common to both steepening laws and
  not to a linear line is the TIMING: a release pulse's high part arrives earlier than its own front's delay, at the
  collector and the turbine. That is my next guess, not shown.

Prediction (14:34Z), 5d, the fallbacks made to keep mass. The remaining "none found" (replayed, probes/g-steep-law-replay2:
the fold lies on a long expansion segment of the kept curve, 343 to 79 kPa over 13.6 samples, and the pending path
stays above it, so there is no crossing to find) and "pending too long": the pending samples still dropped, but the
mass they carried (the chain's R at the sample kept, less the kept curve's) kept as a debt on that sample and paid
out by the reader from its arrival, an eighth of what is left each sample. Then:
  (a) SteepHighTest the same to 4 digits (it has no fallback);
  (b) a new row of the scratch counters: the debt's sum over the brake's first 2 s as a share of the six primaries'
      mass written there (sum of |wave - mean|): under 0.5 %;
  (c) diesel.brakes: within 10 kPa and 15 kW of 5b's 137 / 209 (the fallbacks are not the brake's cause, 5c): still red.

Read (14:38Z), 5d, the fallbacks' mass as a debt (probes/g-steep-law-5d-debt.diff.txt; NOT KEPT, the scratch law put
back to 5b and checked: the case green, the brake's fixture fired at 0.939 and 0.388 at 12 s as before):
  (a) SteepHighTest the same to 4 digits: HELD (no fallback in it).
  (b) the debt under 0.5 % of the primaries' |mass| written: MISSED: 2.76 % since the start (the pay-out off to read
      it: 3.98e9 of 1.44e11), from 437 fallbacks in the brake's first 2 s (410 none found, 27 pending too long).
  (c) the brake within 10 kPa of 137: NOT READ: with the pay-out on, the truck does not start (state 0 after the probe's
      start; the debt paid back into the lines while it cranks). With the pay-out off it fires as before.
  So the polyline cut does not resolve these folds. In the replayed event the fold sits on a long expansion
  segment of the kept curve (one sample to the next, 343 to 79 kPa over 13.6 samples), and the overtaking samples'
  wave (96 kPa) is below the kept curve's there, not above it (an "inverted" loop): the segment's straight line is not
  what the gas between those samples does. Its intermediate pressures would arrive sooner than the line puts them.
  The fallbacks are few (0.04 % of the writes), but each carries a large share of a pulse. A law that resolves them
  needs the curve between samples, as the case's reference has (64 points a sample), or a conservative
  form of the transport (a finite-volume line). Neither is built.

Prediction (14:39Z), g-steepening-high (iv), ruled by the lead at 14:38: under the key the steepening OFF altogether
(the linear line), with g-pipe-mean's mean on; scratch, the same tree as the law's with the key's pipes read linearly.
  (a) diesel.brakes, unloosened: GREEN: the matched wheel's manifold 255 to 285 kPa and over 330 kW (8b of g-pipe-mean:
      the steepening off held the shaft at 0.886 at 12 s, 1d41b0ad 0.870);
  (b) the sound, the turbo four (boost/turbo-four), the six (combo/turbo-six) and the V8 (boost/twin-turbo-v8) on the
      dyno at 0.3 and full pedal, 2500 rpm and 0.97 of the redline, 1 s after 4 s settled, the left channel: against
      today (1d41b0ad's sim) the level above 2 kHz DOWN by 2 to 6 dB at full pedal at the redline and by 0 to 3 dB at
      0.3 and at 2500; the whole level within 1.5 dB of today's in every row; against the law the same signs, smaller;
  (c) the boost nightlies (tee-tests-boost [nightly]): the same reds as the mend on today's floor, and none new; I
      expect the four's boost ratio at 6500 rpm (1.76 under the mend, N4's bound) still red.

Prediction (14:41Z), g-steepening-high (iii), the brake's timing. The test: the law (5b) with the wave's pi clamped lower
than 4, so that a high pulse may outrun its delay by less: the clamp at 4 (the law as built), 1, 0.3 and 0 (no
steepening, through the cut's own reader). A release pulse at pi 3 runs at 2.29 a0 and arrives at 0.44 of the
primary's delay (some 43 of 76 samples sooner, 5 degrees of crank at 2000 rpm); at the clamp 1 it runs at 1.81 a0,
at 0.3 at 1.23. The [.gbrake] fixture, the shaft (of its limit) at 2 and at 12 s after the brake comes on:
  (a) the shaft at 12 s rises as the clamp falls, monotonically: 4 -> 0.39 (5b), 1 -> 0.55 to 0.80, 0.3 -> 0.75 to
      0.88, 0 -> 0.85 to 0.90 (the steepening off held 0.886);
  (b) at the clamp 0 the cut's reader gives within 0.03 of the linear line's 0.886.
If (a) holds, the brake is lost to how much sooner the release pulses' high parts arrive, not to mass or energy.

Read (14:45Z), (iii) the clamps (the [.gbrake] fixture's shaft, of its limit, at 12 s; the clamps' trees copies of the
law's, TEE_CORE_SIM): the clamp at 4 (5b) 0.388; at 1 0.391; at 0.3 0.400; at 0 (no steepening either way) 0.895.
  (a) rising as the clamp falls, monotonically, 0.55 to 0.80 at 1 and 0.75 to 0.88 at 0.3: MISSED: flat at 0.39 to
      0.40 until the steepening is gone. (b) the clamp 0 within 0.03 of the linear line's 0.886: HELD (0.895).
  So it is not how much sooner the high parts arrive. But my clamps capped the high side alone; the rarefactions
  (pi to -0.69, slower) steepened in all three. So:
Prediction (14:45Z), (iii) by sides: (c) only the compressions steepen (pi 0 to 4): the shaft at 12 s 0.80 or more;
  (d) only the rarefactions (pi -0.69 to 0): 0.45 or less. That is, the brake is lost to its rarefactions slowed.

Read (14:46Z), (iii) by sides: (c) the compressions alone (pi 0 to 4): 0.745 at 1 s, 0.864 at 2, 0.819 at 6, 0.844 at
12: HELD (0.80 or more). (d) the rarefactions alone (pi -0.69 to 0): 0.570, 0.496, 0.430, 0.409: HELD (0.45 or less).
  So the brake is lost to its RAREFACTIONS slowed, not to the compressions' timing. At the clamp -0.69 the exact
  simple wave's speed is 6 (0.31)^(1/7) - 5 = 0.08 a0: a deep trough stalls in the pipe, at up to 13 times its delay
  (the wave's c + u goes to 0 at pi = (5/6)^7 - 1 = -0.72, the flow back at the speed of sound); the old fit's clamp
  -0.6 gave 0.24 a0 (4 times). Under the mend the reference P is the pipe's (up to 3 bar fired), so a braking
  engine's waves read as deep rarefactions against a mean that falls at 0.5 Hz. My reading, not shown.

Read (14:46Z), (iv) the steepening off under the key:
  (a) diesel.brakes: GREEN, 12 of 12 cases (104,997 assertions), unloosened: the matched wheel 324 kPa and 462 kW at
      2000 rpm, 283 / 287 at 1500, 247 / 438 at 2400; the small wheel 260 kPa, 334 kW, five cylinders at the fewest.
      Green: HELD; the manifold 255 to 285: MISSED (324, over); over 330 kW: HELD.
  (b) the sound (probes/g-iv-levels.txt; the left channel, 1 s after 4 s settled, dB of full scale). The combo turbo six
      is the reference's turbo and exhaust (the key off): the same to the digit in all three trees, so the six read is
      archetypes/straight-six-twin-turbo-30 (the builder, twin machine turbos), rendered after the prediction, said.
      Off against today, above 2 kHz: the four -0.4 / -0.9 (full, 2500 / red), -0.3 / -1.2 (0.3); the V8 -0.2 / -1.5,
      +0.1 / -1.3; the six +1.6 / -0.6, +0.4 / -2.3. Down 2 to 6 dB at full at the redline: MISSED (0.6 to 1.5). Down 0
      to 3 at 0.3 and at 2500: HELD but in three rows it is up (+0.1, +0.4, +1.6): MISSED there.
      The whole level against today: the four +1.0 / -0.3, +1.0 / +0.6; the V8 +1.0 / +1.1, +0.8 / +1.3; the six +3.1 /
      +4.4, +0.5 / +5.0. Within 1.5 dB: HELD for the four and the V8, MISSED for the six (the law reads the same as
      off there, so the six's rise is the pipe-mean mend's, not the steepening's).
      Off against the law: within 0.6 dB in every row of the four and the six; the V8 at full at its redline LOUDER
      off, +2.4 whole and +4.2 above 2 kHz (the law takes 5.6 dB above 2 kHz from today's there), at 0.3 at the redline
      -1.9 above 2 kHz. The same signs as against today, smaller: MISSED.
  (c) the turbo nightlies: running (34 tests).

Read (14:55Z), (iv) (c), the 34 turbo nightlies on the off tree (14:43:18 to 14:54:45, 11.5 min, --parallel 3, nothing
else running): 27 passed, 4 failed, 3 skipped of 34 (the skips: combo.switch 11, 12, 13, "the program has 11
switches"). The four:
  combo.switch 10 (flip voices.model / turbo-six): click, excess 2.66 of 2.46;
  combo.switch 6 (flip fuel.model / turbo-six): click, excess 2.52 of 2.46;
  combo.targets, the new turbo (boost.model / turbo-six / boost-extras, ecu.model 0): click at the 2-3 shift, excess 3.03
      of 2.35;
  exhaust X-051 (ValveTest.cpp:476, no valve chatter on the shipped boosted builds): the valve solve's floor reached
      (c.floored, to be 0) on turbo-four-20-gdi pull 55, straight-six-twin-turbo-30 pull 209, inline-five-turbo-rally
      pull 4944, flat-plane-v8-39-twin-turbo pull 11979, twin-turbo-hot-vee-v8-40 pull 2392 and lug 1805.
  My (c), "the same reds as the mend on today's floor and none new": NOT YET READ: the mend's own run is below.
Prediction (14:55Z), those four, and the brake's nightly at 1500 / 2000 / 2400 rpm, on three trees (the scratch tree's sim/
swapped, each in turn, the off tree put back after):
  pristine 1d41b0ad: the two switch rows red as here (combo/turbo-six: the reference's exhaust and turbo, off the key,
      the same to the bit); combo.targets and X-051 GREEN; the brake rising with speed from 1500 to 2000 and falling or
      flat to 2400 (25 Nov's 288 / 359 / 331 on the package: the fall at 2400 is old, the brake giving its shaft room);
  the mend on today's floor: X-051 red (the mend's true-height waves into the valve solve), combo.targets red;
  the law: X-051 red, combo.targets red.

VOID, said (15:02Z): my first run of the three trees (14:55) swapped sim/ with rsync, which is not installed here: all
three ran on the off tree. Its "pristine" reading was the off tree again and is not used. Stopped; run again with cp
and a diff check before each tree.

Read (15:16Z), the four nightly reds and the brake's nightly on three trees (15:02:52 to 15:15:53, --parallel 3, each
swap checked, the off tree put back and checked):
  | | pristine 1d41b0ad | the mend, today's floor | the mend, the law | the mend, off (14:43) |
  | combo.switch 10 / 6 (flip voices / fuel, turbo-six) | red / red | red / red | red / red | red / red |
  | combo.targets, the new turbo (boost.model / turbo-six) | pass, 2.01 of 2.35 | pass, 2.27 of 2.76 | pass, 2.59 of 2.77 | RED, 3.03 of 2.35 |
  | X-051, the valve solve's floor (to be 0) | pass | red: 49 / 1112 / 10896 / 16148 / 2648 / 2531 | red: 142 / 958 / 8376 / 15089 / 2927 / 2835 | red: 55 / 209 / 4944 / 11979 / 2392 / 1805 |
  | the brake's nightly, matched wheel 1500 / 2000 / 2400 | pass: 289 / 361 / 326 kW | red: 155 / 188 / 227 | red: 171 / 206 / 276 | pass (12 of 12, 14:40) |
  (X-051's rows: turbo-four-20-gdi pull, straight-six-twin-turbo-30 pull, inline-five-turbo-rally pull,
  flat-plane-v8-39-twin-turbo pull, twin-turbo-hot-vee-v8-40 pull and lug. The new turbo's bound is the judge's own,
  from its reference copies on each tree, and moves with the tree.)
  Against the prediction: pristine: the switch rows red: HELD (old reds); combo.targets and X-051 green: HELD; the
  brake rising 1500 to 2000 and falling to 2400: HELD (289 / 361 / 326: THE FALL IS OLD). The mend on today's floor:
  X-051 red: HELD; combo.targets red: MISSED (it passes). The law: X-051 red: HELD; combo.targets red: MISSED.
  So against pristine the off tree has TWO NEW REDS: X-051 (the mend's, red in all three of its forms, the floors
  of the same order) and combo.targets (the off form's own: it passes on the floor and on the law).

Prediction (15:17Z), N3's 72 plays of X-097 (boost.model+fuel.model+car.model / turbo-six-mild / pull, both upshifts
moved by 12.3 ms + 25 ms x k, three copies; N3's probe, docs/handoffs/probes/n3-lift-click/; over when a play's largest
lift excess is above 2.4772), built on the gate tree (ebad0742, build-release):
  (a) on d872f13f (ebad0742's sim): N3's digits play by play, 14 of 72 over, largest 4.76 (probes/n3-lift-click/72-d872f13f.txt);
  (b) on the off form (1d41b0ad + the mend + the steepening off under the key; turbo-six-mild is the builder's with
      boost.model on, so the key is on for it): 0 to 4 of 72 over, largest under 3.0 (N3's trial of the pipes' own
      pressure 0 of 72, largest 2.48; all steepening off on d872f13f 7 of 72). The switches-off build (the reference's
      turbo) does not move, so the bound 2.4772 stands; I check it once without N3NOREF.

Read (15:33Z), N3's 72 (built on ebad0742's build-release, 15:18; each SIM run alone, 4 at once; the files
probes/g-x097-72-<form>.txt, columns as N3's):
  | sim | over | nominal copies over | median | largest |
  | d872f13f | 14 of 72 | 4 of 24 | 1.46 | 4.76 |
  | 1d41b0ad pristine (4426ef63) | 11 of 72 | 4 of 24 | 1.43 | 4.22 |
  | the mend, today's floor | 7 of 72 | 1 of 24 | 1.72 | 3.16 |
  | the mend, the law | 9 of 72 | 3 of 24 | 1.84 | 3.23 |
  | the mend, off (the file's form) | 11 of 72 | 4 of 24 | 1.62 | 3.05 |
  (a) N3's digits on d872f13f, play by play: HELD (diff empty); pristine gives N3's 4426ef63 figures too.
  (b) the off form 0 to 4 of 72, largest under 3.0: MISSED: 11 of 72, largest 3.05.
  The bound on the off form, read once without N3NOREF (u87.3, the reference's 80 copies): lift 2.48, the same as
  the 2.4772 used: the switches-off build does not move.
  So my mend does NOT cure X-097: its three forms give 7, 9 and 11 of 72 against pristine's 11. That is within chance
  of pristine and of each other (N3's caution); the largest falls from 4.22 to 3.05 to 3.23, still over. N3's trial
  of the pipes' own pressure (the pipes before the turbine only, by the collectors' mean, with the valve's gain) gives
  0 of 72, largest 2.48. Mine sets the pipes after the turbine at their side's mean too; whether that part is the
  difference is not measured.

Prediction (15:36Z), the lead's order (15:33 and 15:35): N3's trial as it is (probes/n3-lift-click/pipe-mean-trial.diff.txt
over d872f13f) as the control, on X-051 and on the 72. Read against my off form, N3's differs in MORE than the two
suspects named: (i) only the pipes before the turbine (XD_SIDE) take the mean, mine the pipes after it at their side's
too; (ii) N3 scales z alone, rho stays the outside's, mine takes rho at the mean as well; (iii) N3 keeps today's
steepening (the floor) on, mine is off under the key; (iv) its valve's gain is the primary's pMul, mine the port's
mean (the same figure, read differently); (v) its base is d872f13f (ebad0742's 44 patches), mine 1d41b0ad.
  (a) the 72 on N3's form: N3's own 0 of 72, largest 2.48;
  (b) X-051 on N3's form: RED, floors of the same order as mine (the troughs that reach vacuum are in the primaries,
      before the turbine, which both forms set at the collectors' mean: my reading of 15:35);
  if (b) holds, the after-turbine means are not X-051's cause, and the cuts below are read for X-097 alone.

Read (15:42Z), N3's form as it is (d872f13f + N3's diff; the 72 15:36 to 15:38; X-051 on the gate tree's build with its
sim/ swapped, checked, and put back, checked, 15:38 to 15:42):
  (a) the 72: 0 of 72, nominal 0 of 24, median 1.65, largest 2.48: HELD (N3's digits).
  (b) X-051: RED, HELD: turbo-four 335, straight-six 1975, boxer-four 3, rally five 14507, flat-plane 20763, hot vee
      pull 4332 and lug 3461 (mine, off form: 55 / 209 / 0 / 4944 / 11979 / 2392 / 1805). d872f13f alone is green on it
      (the gate's night: X-097 its only red). So X-051 is BOTH forms': the mean before the turbine. N3's floors are
      larger than mine: its z at the mean with rho at the outside's, its floor-steepening on.
Prediction (15:42Z), the cuts into my form, for X-097 (the 72) first:
  (c) my off form with the pipes AFTER the turbine at the outside's (their pMean 0; the ones before it at the
      collectors' mean as now): 0 to 3 of 72, largest under 2.7: the after-turbine means carry X-097;
  (d) my off form with the valve's gain at the outside's (the lent line out): 9 to 13 of 72 (no change: the gain is
      not X-097's).

Read (15:55Z), the two cuts into my off form (the 72 at 15:43 and 15:45; X-051 on the scratch tree's build with its
sim/ swapped and checked, 15:47 to 15:55, the off tree put back and checked; files probes/g-x097-72-<cut>.txt):
  | form | the 72: over, nominal, median, largest | X-051's floors (four / six / five / flat-plane / hot vee pull, lug) |
  | my off form | 11, 4 of 24, 1.62, 3.05 | 55 / 209 / 4944 / 11979 / 2392 / 1805 |
  | off, the pipes after the turbine at the outside's | 3, 2 of 24, 1.61, 3.00 | 58 / 270 / 4890 / 11874 / 2156 / 2086 |
  | off, the valve's gain at the outside's | 1, 0 of 24, 1.39, 2.64 | 85 / 1033 / 9695 / 19968 / 3278 / 3227 |
  | N3's form (d872f13f) | 0, 0 of 24, 1.65, 2.48 | 335 / 1975 / 14507 / 20763 / 4332 / 3461 (and boxer four 3) |
  (c) after-turbine cut 0 to 3 of 72: HELD (3); largest under 2.7: MISSED (3.00).
  (d) the gain's cut 9 to 13: MISSED: 1 of 72, largest 2.64: the valve's gain as my lent line hands it IS X-097's,
      more than the after-turbine means.
  X-051: red in every form and cut: the mean before the turbine (z), not either difference. Without the gain its
  floors are larger (the gain eases the trough at the valve).
  So the two reds part: X-051 is the pipes' mean before the turbine in all forms; X-097 is carried by the valve's gain
  as handed (and in part by the after-turbine means). N3's form has a gain too and reads 0: N3 hands the primary's
  pMul, (outside + pTurb) / outside, mine the port's mean exh.portMean; whether they differ in value under the lift
  is not read.

Prediction (17:44Z), N1's n1-shared-port-3 (sha256 2d90b42a) read for the exhaust: by reading, the exhaust's side of the
valve is to the bit in code (cylinder.fm's ppE line, engine.fm's qE0 / eShare / bE half-shift, exh.prim's near and z,
vE: none touched; Valve::flowAt is the intakes' alone, ex 0). But the joint solve acts under intake.model 1 on a shared
port, and archetypes/rotary-twin-13 has intake.model 1, so its exhaust's figures may move though the code does not.
On 1d41b0ad's sim with -3's sim/ applied (SCRATCH_SIM):
  (a) my ValveTest case "the exhaust hold's cycles are its exhaust events: the rotary twin at its power point": GREEN;
  (b) X-051 (ValveTest.cpp:476): GREEN, as on pristine (no exhaust change for it to catch).

Read (18:02Z), n1-shared-port-3 for the exhaust (the scratch tree's sim/ swapped, checked, put back to the off tree and
checked; 17:54 to 18:02):
  (a) the rotary twin's case: GREEN on both; pristine held 49 samples in 43 cycles of 254.6 exhaust events, -3 46 in
      40 of 254.6: its figure moves (the intake's joint solve changes how it breathes), its bound holds: HELD.
  (b) X-051: GREEN on both (405 assertions): HELD.
  VOID, said: a first read of these two at 17:44 to 17:53 through SCRATCH_SIM (Twin.h's sim override). It reaches the
  rotary case (the same figures as the swap) but NOT X-051: through it X-051 read the off tree's floors (55, 209) on
  pristine and on -3 alike. So SCRATCH_SIM is not to be trusted per case; my reads stand on the folder's swap only.

Prediction (20:07Z), n1-shared-port-4 (5384cbd2, replaces -3): by reading, duct.fm's hunk is -3's, the exhaust's lines
untouched; the joint solve now acts only under 8 kPa in the plenum. So the rotary twin's case at its power point
reads pristine's 49 samples in 43 cycles to the digit (N1's own prediction, taken as mine).

Read (20:11Z), n1-shared-port-4 (5384cbd2): the rotary twin's case 49 samples in 43 cycles of 254.6 at 7702 rpm,
pristine's to the digit: HELD (SCRATCH_SIM, which reaches this case: checked against the swap at 17:54). X-051 by the
folder's swap (checked, put back to the off tree and checked): GREEN, 405 assertions. -4's two exhaust-side lines are
the stepAreas call re-wrapped for the intake's area, its exhaust arguments the same; duct.fm's hunk is -3's flowAt.

Prediction (20:30Z), N4's n4-gate-stroke (fda2beba: the wastegate wide open 45 kPa over its spring, for 30; it applies
clean to 1d41b0ad and to my off form) read beside g-pipe-mean, on four trees: pristine, pristine + the stroke, my off
form, the off form + the stroke:
  (a) the turbo four (archetypes/turbo-four-20-gdi) floored on the dyno at 1733 rpm, held 26 s, the last 10 s: the gate
      shut at that point (N2: 0.000, 41.4 kPa), so the stroke moves nothing there: torque and boost the same to 0.5 %
      with and without it, on each form; the off form against pristine as the mend makes it;
  (b) X-051 (the valve floor's row): red on the off form with and without the stroke, its floors within half and
      twice of the off form's (55 / 209 / 4944 / 11979 / 2392 / 1805); green on pristine + the stroke (a gate's span
      does not reach the valve's face at the outside's mean).

Read (20:39Z), N4's gate stroke beside g-pipe-mean (the four at 1733 by TEE_CORE_SIM, scratch probe [.g1733]; X-051
by the folder's swap, checked, the off tree put back and checked, 20:31 to 20:38):
  (a) the turbo four floored at 1733 (the dyno holding 1804 to 1809 rpm, not 1733: said), the last 10 of 26 s:
      pristine 264.81 N m, 31.4 kPa boost, the gate 0.000; pristine + the stroke the same to the digit; the off form
      274.10 N m, 35.9 kPa, 0.000; the off form + the stroke the same to the digit. The stroke moves nothing there:
      HELD (the gate shut). g-pipe-mean's off form against pristine: +3.5 % torque, +4.5 kPa.
  (b) X-051: pristine + the stroke GREEN: HELD. The off form + the stroke RED, its floors 36 / 589 / 5672 / 12858 /
      1927 / 1715 against the off form's 55 / 209 / 4944 / 11979 / 2392 / 1805: within half and twice: HELD for five of
      the six rows, MISSED for the builder's six (2.8 times). The stroke neither makes nor cures X-051 beside the mean.

Prediction (00:10Z, 1 Jan), g-pipe-mean's first debt: X-051's face pressures. Scratch counters in Valve::flow, the
exhaust's side (ex 1), while its area is open: the face's linear pressure faceP(outside + 2 b), its lowest, and the
share of open samples under 30 kPa absolute; the five X-051 builds (turbo-four-20-gdi, straight-six-twin-turbo-30,
inline-five-turbo-rally, flat-plane-v8-39-twin-turbo, twin-turbo-hot-vee-v8-40) floored on the dyno at 0.85 of the
redline, 4 s settled, 1 s counted, per cylinder; pristine 1d41b0ad against my off form:
  (a) pristine: every cylinder's lowest over 40 kPa; none under 30;
  (b) the off form: the lowest at or under 5 kPa on the three rows with the most floors (five, flat-plane, hot vee),
      under 30 kPa on 0.5 to 5 % of their open samples; the four and the six higher, under 1 %.
  (c) the mean face pressure while open higher on the off form than on pristine by about the pipes' mean (pTurb).

Read (00:13Z, 1 Jan), X-051's face pressures (scratch probe [.gface]; TEE_CORE_SIM on pristine and the off form, each
with the face counters; floored at 0.85 of the redline, 4 s settled, 1 s counted; lowest kPa abs / % of open samples
under 30 kPa / the mean while open):
  | build | pristine | the off form |
  | turbo-four-20-gdi (5778 rpm) | 150.2 / 0 % / 273.5 | 1.0 (the faceP floor) / 5.07 % / 241.7 |
  | straight-six-twin-turbo-30 (5954) | 189.4 / 0 % / 268.0 | 35.0 / 0 % / 229.6 |
  | inline-five-turbo-rally (5947) | 185.6 / 0 % / 278.4 | 8.1 / 1.14 % / 232.6 |
  | flat-plane-v8-39-twin-turbo (6793) | 240.6 / 0 % / 328.0 | 36.0 / 0 % / 267.4 |
  | twin-turbo-hot-vee-v8-40 (5780) | 223.6 / 0 % / 327.2 | 1.0 / 2.93 % / 282.8 (cylinders 2 and 3 7.4 %) |
  (a) pristine over 40 kPa, none under 30: HELD (the lowest 150 kPa).
  (b) the off form at or under 5 kPa on the five, the flat-plane and the hot vee: HELD for the hot vee alone; the five
      8.1, the flat-plane 36.0: MISSED; the four and the six under 1 %: the six HELD, the four MISSED (5.07 %, to the
      floor itself).
  (c) the mean while open higher on the off form by about pTurb: MISSED, the other way: it is LOWER by 38 to 61 kPa,
      though pTurb stands higher (202 against 190 kPa on the four).
  So under the mean the face's pressure swings from some 250 kPa over its floor down to the floor itself, where
  pristine's stays within some 120 kPa of its mean: the waves are deeper, not the mean higher. The floor-hits X-051
  counts on its pull are this. The dyno points are not X-051's pull scenario: said.
  THE PHYSICAL QUESTION (the lead's): a source for a real turbo port's absolute pressure across a cycle at some 3 bar
  before the turbine: NOT FOUND in two searches. What was found is general: Heywood (Internal Combustion Engine
  Fundamentals) on blowdown across the exhaust valve up to 3 to 4 atmospheres; a twin-scroll explainer
  (x-engineer.org) that the wave-driven trough after a pulse can fall below the turbine inlet's pressure, from some 4
  bar at the valve's opening. Neither gives a trough in absolute terms. So whether a trough near vacuum at a turbo's
  port is real is not settled by a source; my judgement, not shown, is that it is the linear line's, since a real
  pipe cannot carry a rarefaction past the point where its gas reverses (pi -0.72, (iii)). A measured trace is owed.

From N3 (via the lead, 00:17): two measurements of the trough before a turbine in absolute pressure: Venkataraman,
Stenlaas, Cronhjort (SAE Int. J. Engines 16(7), 2023, 03-16-07-0055, fig. 4: a Scania 12.7 L six; the manifold's lowest
0.70 to 0.71 of its mean; a port led out with no turbine down to 0.58, 0.65 bar abs) and Raimbault's thesis (fig. 66, a
turbo petrol three at its exhaust valve, 1000 rpm full load: 0.82); beside them Costall's model (0.65). Nothing found
goes under 0.58 of its mean. So the bound to lean on: the face's lowest no deeper than 0.55 to 0.6 of its own mean
while open. From the 00:14 read: pristine 0.55 (the four) to 0.73; my off form 0.004 to 0.15.
Prediction (00:17Z), which form of the mean holds the face's lowest at 0.55 of its mean or over, on the five builds
(the same probe and points): the mend on today's floor, the mend with the law, my off form with the pipes after the
turbine at the outside's, my off form with the valve's gain at the outside's, N3's form (d872f13f + its diff):
NONE holds it on all five; each reads under 0.3 on the four and the hot vee. (X-051 is red on all of them: the floors
are this trough reaching 1 kPa; z at the mean makes a swing's share of the mean what it was and its absolute size the
mean's times, my reading at 15:35.)

Read (00:20Z), the face's lowest over its mean while open, by form (the same probe; the five builds four / six / five /
flat-plane / hot vee; lowest kPa / mean kPa -> the ratio):
  | pristine 1d41b0ad | 0.55 / 0.71 / 0.67 / 0.73 / 0.68 |
  | the mend, today's floor | 1.0/242.7 0.004 / 24.4/228.9 0.11 / 1.0/234.6 0.004 / 20.7/268.6 0.08 / 1.0/286.3 0.003 |
  | the mend, the law | 0.004 / 25.2/228.1 0.11 / 3.2/233.1 0.014 / 29.8/267.9 0.11 / 0.004 |
  | off, after the turbine at the outside's | 0.004 / 31.3/229.2 0.14 / 5.3/232.8 0.02 / 37.9/267.4 0.14 / 0.004 |
  | off, the valve's gain at the outside's | 0.004 / 13.9/223.7 0.06 / 1.0/218.1 0.005 / 10.8/256.2 0.04 / 0.003 |
  | N3's form (d872f13f's sim on 1d41b0ad's tests and content: said) | 0.004 / 18.3/225.3 0.08 / 0.004 / 15.3/263.7 0.06 / 0.004 |
  | my off form | 0.004 / 0.15 / 0.03 / 0.13 / 0.004 |
  NONE holds 0.55: HELD as predicted. Every form of the mean, N3's included, takes the four, the five and the hot vee to
  the 1 kPa floor. The measured troughs (0.58 to 0.82 of the mean, N3's two sources) say a real pipe does not, and
  pristine (0.55 to 0.73, no mean) does not either. So the trough's depth is not a matter of which pipes take the mean,
  nor of the valve's gain: it is what z at the mean does to every swing at once (the same share, its absolute size
  the mean's times), with nothing in the line to bound a rarefaction the way a real gas bounds it.
  My reading, not shown: the honest cures are (i) the mean in z with the rarefaction bounded where the gas would reverse
  (the law's rarefaction side, which (iii) showed breaks the brake as built: its speed stalls the trough), or (ii) z at
  the mean with the line's waves clamped at the face to no lower than a set share of the pipe's mean (a guard with a
  measured figure under it, 0.55). Neither is built. (ii) is a guard, not physics, and is the lead's to rule.

Prediction (00:21Z, 1 Jan), road (ii) as ruled (00:20): a TRIAL, not filed. THE GUARD: each cylinder's arriving exhaust
wave bE (after the shared port's half-shift, before stepAreas, so the valve's solve and the cylinder's ppE both see
it) held so that the face's linear pressure outside + 2 bE is no lower than 0.55 of its port's mean (exh.portMean:
0 under model 0 and unblown, where the guard cannot act). engine.fm beside my lent line: a second lent line if it
lands. Counted: open-valve samples and those clamped, per build. On my off form (tree-clamp), against pristine and the
off form:
  (1) X-051 GREEN; the face's lowest over its mean while open 0.55 or more on all five (by construction of the
      guard's floor against the port's mean, which stands above the face's mean: so over 0.55 of the face's);
  (2) the guard acts on 1 to 6 % of open samples floored at 0.85 of the redline on the four and the hot vee (their
      under-30-kPa shares were 5.1 and 2.9 %, and the guard's line is higher), under 1 % on the six and the flat-plane,
      and 0 at a cruise (0.3 pedal, 2500 rpm); I expect the four to be over 5 % and (ii) refused by the 5 % bar;
  (3) at the cruise (where it does not act) mass, pTurb and shaft the same as the off form to 0.1 %; at full load
      within 1 % except the four;
  (4), (5): read only if (1) to (3) hold.

Read (00:24Z, 1 Jan), road (ii), the face guard as a trial (scratch probe [.gclampbars], TEE_CORE_SIM; the off form
with the guard, tree-clamp; each build floored at 0.85 of the redline and at a cruise, 0.3 pedal and 2500 rpm; the
face's lowest over its own mean while open / the guard's share of open samples):
  | build | pristine floored, cruise | off floored, cruise | the guard floored | the guard cruise |
  | turbo four | 0.549, 0.505 | 0.004, 0.204 | 0.576 / 32.0 % | 0.599 / 14.1 % |
  | builder six | 0.711, 0.592 | 0.152, 0.491 | 0.609 / 24.3 % | 0.625 / 4.5 % |
  | rally five | 0.668, 0.429 | 0.035, 0.330 | 0.598 / 36.5 % | 0.621 / 11.0 % |
  | flat-plane | 0.733, 0.506 | 0.135, 0.442 | 0.534 / 34.4 % | 0.607 / 6.9 % |
  | hot vee | 0.700, 0.503 | 0.004, 0.357 | 0.541 / 30.9 % | 0.570 / 6.9 % |
  BAR 2 FAILS: the guard acts on 24 to 36 % of the open samples floored and 4.5 to 14 % at a cruise; the ruled limit
  is 5 %: by the lead's word (ii) IS REFUSED. It is not a guard here but the model.
  BAR 1 FAILS on two: the face's lowest over its own mean 0.534 (the flat-plane) and 0.541 (the hot vee): the guard's
  floor is 0.55 of the PORT's mean, and the face's own mean while open stands above it: my "by construction" was
  wrong. (X-051 not run: the trial is refused on bar 2 before it.)
  Against my prediction: (1) MISSED (two under 0.55); (2) 1 to 6 %: MISSED by far (24 to 36 %); "the four over 5 % and
  (ii) refused": HELD, and every build with it; (3) not read as a bar (the trial refused): at the cruise the guard
  acts too (4.5 to 14 %), so no point of "where it does not act" was found among these.
  Seen beside it, said: pristine's own lowest at a cruise is 0.43 to 0.59 of its mean, the five the lowest: the 0.55
  of N3's sources is a figure at load; a light load's pipes ring deeper on pristine too.

Prediction (00:26Z, 1 Jan), study (a) for a later window (a page, no file): which part of the mend gave the builder's six
its +3 to 5 dB, each ALONE on pristine: R-after (the pipes after the turbine at their side's mean; those before it at
the outside's, so the valve's gain reads 0; today's steepening on), R-gain (no pipe at a mean; the valves handed the
port's mean, outside + pTurb; today's steepening on), R-steep (no mean, no gain; the key's pipes read linearly). Bars
per remnant: the six's whole level (the bench's left channel, [.gsound], its four rows) against today; X-051 by the
folder's swap; diesel.brakes by the swap; the face's lowest over its mean floored and at a cruise ([.gclampbars]).
  (a) the six's rise is mostly R-gain's: at least 2 of the 3 to 5 dB at the redline rows (the valve's gain sets how
      much each release puts into the pipe); R-after under 1 dB; R-steep under 0.5 dB (it was within 0.3 of the law);
  (b) X-051 GREEN on all three (the floors came from z at the mean before the turbine, which none of them has);
  (c) diesel.brakes GREEN on all three (the brake was lost to the pre-turbine mean with steepening);
  (d) the face's lowest over its mean at 0.55 or more floored on all three, as pristine.

Read (00:51Z, 1 Jan), study (a): each remnant of the mend alone on pristine (the six's sound and the face by
TEE_CORE_SIM; X-051 and diesel.brakes by the folder's swap, checked, the off tree put back and checked at 00:50):
  | | the six's whole level against today, 0.3/2500, 0.3/red, full/2500, full/red | X-051 | diesel.brakes (matched, 2000) | the face's lowest/mean floored, cruise (four / six / five / flat-plane / hot vee) |
  | my off form (the whole mend) | +0.5, +5.0, +3.1, +4.4 | red | green, 462 kW | 0.004 / 0.15 / 0.03 / 0.13 / 0.004; cruise 0.20 to 0.49 |
  | R-after (the pipes after the turbine at their mean) | +0.0, +0.0, +0.2, +0.1 | GREEN | GREEN, 360 kW 265 kPa | 0.61 / 0.72 / 0.66 / 0.74 / 0.71; cruise 0.42 to 0.59 |
  | R-gain (the valves handed the port's mean) | -0.1, +0.2, -0.5, -0.2 | GREEN | GREEN, 365 kW 269 kPa | 0.66 / 0.76 / 0.71 / 0.78 / 0.75; cruise 0.42 to 0.61 |
  | R-steep (the key's pipes linear) | -0.1, +0.1, -0.0, +0.0 | GREEN | GREEN, 361 kW 266 kPa | 0.60 / 0.72 / 0.66 / 0.74 / 0.71; cruise 0.42 to 0.60 |
  (above 2 kHz each remnant within 0.4 dB of today in every row)
  (a) the six's rise mostly R-gain's: MISSED: no remnant gives it: all three within 0.5 dB of today. THE +3 TO 5 dB
      IS THE PIPES' MEAN BEFORE THE TURBINE (z at the mean) ITSELF: the same term that takes the face to its floor.
  (b) X-051 green on all three: HELD. (c) diesel.brakes green on all three: HELD (at pristine's 361 / 266 within 1 %).
  (d) the face's lowest at 0.55 or more floored on all three: HELD (0.595 to 0.779).
  So no remnant gives the owner part of what was asked: each keeps every bar and does nothing a level shows. The
  louder turbo engine and the floor-deep trough are one term; until a rarefaction is bounded as a gas bounds it (road
  (i)), the one does not come without the other.

Prediction (00:55Z, 1 Jan), card (c), the superbike's pop (HEAT's control: bike-superbike let fall alone from 1300 rpm to
its idle, the loudest 20 ms at 12.6 times the idle's). By reading: bike-superbike is the reference's exhaust and ECU
(model 0), whose pops are Combustion::charge's two: (1) a poor burn (last cycle's cBurn under 0.75: 20 kPa x (0.75 -
cBurn) x 0.5..1), (2) the overrun's fuel cut (dfco or the limiter: 30 kPa x 0.35..1, its chance falling over 2.5 s
from the lift), both scaled by ecu.pops (0.3). Scratch counters of each kind's firings and largest amplitude; the probe
holds 1300 rpm on the dyno pedal up 2 s, frees it, 3 s; the idle read 1 s after:
  (a) the loudest 20 ms at 8 to 16 times the idle's (HEAT's 12.6 within its copies' spread), and it is a kind (1)
      pop: a poor burn as the engine falls to its idle, no fuel cut at these speeds (kind (2) 0);
  (b) then a lift census over every shipped build (floored at half the redline, pedal up, free 3 s): the loudest 20 ms
      over the idle's; kind (2) pops the loud ones on a lift from speed; builds at 10 times or more: the bikes and the
      reference's V8s, a dozen or more.

Read (00:56Z, 1 Jan), card (c) as I could set it (scratch probe [.gpop], TEE_CORE_SIM on pristine 1d41b0ad with pop
counters; three runs, the same to the digit): bike-superbike as shipped IDLES AT 1352 rpm, not 860: held at 1303 and
freed, it does not fall: the loudest 20 ms 1.57 times the idle's (3.9 dB), no pop of either kind (0 and 0).
  (a) 8 to 16 times, a poor-burn pop: NOT READ: HEAT's fixture is not the build as shipped on 1d41b0ad ("made an inline
      four", "its idle of 860"): the build, its set values and its tree are owed from HEAT before the figure can be
      read again. (b) the lift census: not run before (a) stands.

HEAT's fixture (01:04Z, probes/heat-pick-pop.cpp.txt): bike-superbike with engine.layout 5, pin [0, 180, 180, 0], fireRev
[0, 1, 0, 1] written in one gesture: a flat-plane inline four that idles at 860. And its 12.6 is the sharpest ONE-SAMPLE
corner (the second difference) over the idle's, not a loudest 20 ms; over 1 ms (48 samples) 7.5. The fall (HEAT's
control): started by the key, pedal 0.1 until the crank is 1.5 times its idle, then 0, free, 1.5 s listened.
Prediction (01:04Z, 1 Jan), that engine on pristine 1d41b0ad with my pop counters, 24 falls:
  (a) the pops are the overrun cut's (kind 2: the crank well over its idle, pedal up, the fuel cut), none a poor
      burn's; a few falls in 24 pop;
  (b) the tick 8 to 16 times the idle's where one pops (HEAT's 12.6), the 1 ms thump 5 to 10 (HEAT's 7.5), the loudest
      20 ms only 1.5 to 3 times (a carved pulse lasts 0.25 to 0.85 ms).

Read (01:08Z, 1 Jan), card (c): HEAT's inline four on pristine, 24 falls: 12 pop, every one a POOR BURN (3.3 to 8.0 kPa),
none the overrun cut: (a) MISSED. The tick 10.9 to 39.4 (my 8 to 16: MISSED high), the thump 7.3 to 8.1 (5 to 10: HELD),
the loudest 20 ms 0.92 to 1.65 (1.5 to 3: MISSED low). The lift census (166 builds): the overrun cut's pops in 86;
tick 12.6 or more in 84; loudest 20 ms 10 or more in 3 or 4, not a dozen: MISSED. Written up in g-card-overrun-pop.md.

Prediction (01:19Z, 1 Jan), the red night row (IE-C's night on the window's tree 607e7acd, sim faccf7a1: RebuildKindTest.cpp:202,
first, exhaust.bypass 0 to 1, 2.5 s on: the sharpest step typed over built 0.693, held 0.70 to 1.30).
  By reading, my g-stated-lengths-v4 CANNOT act on first: first.json states no length (primLen, colLen, mainLen,
  mufLen, tailLen all unset), so statesLength() is 0 and net.newLines 0 on every path, the load path included.
  On ce7e9cf2's sim (d872f13f, the gate's: wtGB's release build; a scratch copy of the row, four seeds by themselves):
  (a) the ratio reads low here too, under 0.8 (the row on d872f13f: the gate's night passed it, but near; v4 is not in
      d872f13f and cannot act on first anyway);
  (b) it is the BUILT run's sharpest step that is large, not the typed run's that is small: in the seeds that read low,
      the built run's step over its own mean across seeds is 1.3 or more;
  (c) at the built run's sharpest sample the turbine outlet (boost.mach.dpTemp) stands at its 2500 K ceiling.
  faccf7a1 is not in my clone: that reading waits on its commit from IE-C.

Read (01:21Z, 1 Jan), the red night row on ce7e9cf2's sim (d872f13f; the gate tree's release build with a scratch copy of
the row, put back after; builtSo's own runs, four seeds by themselves, the sharpest step 2.5 to 3 s after the write):
  | seed | built | typed | typed / built | the outlet (dpTemp) at the built run's sharpest; the window's hottest, built / typed |
  | 0 | 9.64e-5 | 9.73e-5 | 1.009 | 612 K; 2500 / 2311 K |
  | 1 | 1.314e-4 | 8.53e-5 | 0.650 | 600 K; 1444 / 626 K |
  | 2 | 1.078e-4 | 7.99e-5 | 0.741 | 254 K; 1158 / 616 K |
  | 3 | 1.517e-4 | 9.22e-5 | 0.608 | 2500 K (the ceiling); 2500 / 617 K |
  The mean typed over built 0.752: IN its hold (0.70 to 1.30) on ce7e9cf2, near; the window's night reads 0.693.
  (a) under 0.8 here too: HELD (0.752).
  (b) the BUILT run moved, not the typed: HELD as a direction: the typed run's sharpest steady at 8.0 to 9.7e-5, the
      built run's 9.6e-5 to 1.52e-4. My figure (the built over its own seeds' mean 1.3 or more in the low seeds): MISSED
      (1.08 to 1.25).
  (c) the outlet at its 2500 K ceiling at the built run's sharpest sample: in ONE of the three low seeds (3); not in
      1 (600 K) or 2 (254 K): MISSED as a rule. But the built runs' window runs the outlet far hotter (1158 to 2500 K)
      than the typed runs' (616 to 2311 K, three of four near 620).
  So: the built engine (first with bypass 1 from the start, the load path) carries a sharper step 2.5 s on than the
  typed one, on 1d41b0ad's ancestor's sim already, the hot outlet in its window; the 2500 K moment is the sharpest in
  one seed of four. My v4 is not in d872f13f and cannot act on first. The window's 0.693 against d872f13f's 0.752 is a
  move of 0.06, about one of IE-C's 0.05 for the mean: not read here which of the window's files makes it.

Read (01:23Z, 1 Jan), the same row on the window's tree (laid by IE-C's 25 patches over ce7e9cf2 by git am: HEAD^{tree}
607e7acd, HEAD:sim faccf7a1, both checked; its own release build; the same scratch row, the only change to its sources):
  | seed | built | typed | typed / built | the outlet at the built run's sharpest; the window's hottest, built / typed |
  | 0 | 9.06e-5 | 9.56e-5 | 1.056 | 612 K; 613 / 741 K |
  | 1 | 1.594e-4 | 8.51e-5 | 0.534 | 250 K; 1592 / 1194 K |
  | 2 | 1.737e-4 | 8.35e-5 | 0.481 | 588 K; 2500 / 2500 K |
  | 3 | 1.351e-4 | 9.48e-5 | 0.702 | 614 K; 2500 / 1486 K |
  The mean 0.693: IE-C's night's figure to the digit.
  Against ce7e9cf2 (01:2x): the typed run's sharpest the same within 7 % in every seed (8.0 to 9.7e-5 there, 8.4 to
  9.6e-5 here); the BUILT run's grows in seeds 1 and 2 (1.31 -> 1.59, 1.08 -> 1.74 e-4) and falls in 3 (1.52 -> 1.35).
  So the window moves the BUILT engine's sharpest step 2.5 s on, not the typed one's.
  The outlet's 2500 K at the built run's sharpest sample: in NO seed on the window (250 to 614 K there); the ceiling is
  reached elsewhere in the window in seeds 2 and 3. So on this tree IE-C's guess (the 2500 K moment as the step) does
  not hold; the step is something else in the built engine. Not traced which of the window's files moves it; v4 cannot
  act on first (it states no length).

(a), said at 01:27: the row on the window's tree is DETERMINISTIC: three runs identical to the digit: red every time.
The outlet at the built run's sharpest sample AT OR NEAR ITS 250 K FLOOR (the lead, 01:24: the clip's other face):
ce7e9cf2 seed 2 (254 K); the window seed 1 (250 K). At the 2500 K ceiling: ce7e9cf2 seed 3. The rest 588 to 614 K.
Prediction (01:26Z, 1 Jan), the walk (IE-C's form): the window's commits over ce7e9cf2, each one touching sim/, in order;
the built run of seeds 1 and 2 alone, its sound hashed over all 700 blocks and its sharpest step 2.5 s on:
  (a) the first commit whose hash differs from ce7e9cf2's is h2-starter-back-v3 (a start's path) or s1-cam-rest;
  (b) the commit at which seed 2's sharpest step climbs past 1.5e-4 is the same one that first changes it (a new start
      meets the outlet's fault at another moment: a shift of the coin, not a growth), by IE-C's caution.

Read (01:32Z, 1 Jan), the walk (the window's 17 commits over ce7e9cf2 that touch sim/, in order; each one's sim/ swapped
into the window's worktree and its release build; the built run of seeds 1 and 2, hashed over 700 blocks; HEAD's sim/
put back and checked; probes/g-bypass-walk.txt):
  ce7e9cf2 and the next eight (a38687ce .. 86f0bddb): the same two hashes, the same steps (1.31e-4, 1.08e-4).
  7c205305 (s1-cam-rest, sha256 6d2278b0...: "ecu: with the pedal up near the idle the cams' maps are read at no more
      than a throttled engine's load"): BOTH hashes change, the steps to 1.59e-4 and 1.74e-4.
  the seven after it, mine (5fec98c7) among them: the same hashes as 7c205305's: none of them changes a sample of it.
  (a) the first door h2-starter-back-v3 or s1-cam-rest: HELD (s1-cam-rest). (b) the same door that first changes it
      is the one where the step climbs: HELD.
  IE-C's caution, read: TWELVE SEEDS on each side of the door (built and typed; probes/g-bypass-twelve.txt):
  | | before the door (86f0bddb) | the door (7c205305) |
  | typed / built, mean of 12 (sd) | 0.903 (0.219) | 0.787 (0.225) |
  | the case's own four | 0.752 | 0.693 |
  | the built run's sharpest, mean (sd) | 1.07e-4 (2.1e-5) | 1.26e-4 (4.2e-5) |
  | the typed run's sharpest, mean (sd) | 9.33e-5 (1.2e-5) | 9.10e-5 (6.2e-6) |
  | the built run's sharpest at the outlet's clip (<=260 or >=2490 K) | 4 of 12 | 2 of 12 |
  So the door GROWS the built engine's sharpest step 2.5 s on (by 18 % in the mean, its spread doubled), not only
  shifts it; the typed engine does not move. The case's four seeds already sat low of the twelve before the door
  (0.752 against 0.903): the row's edge on ce7e9cf2 is partly its four seeds' draw. The outlet's clip is at the sharpest
  sample in 4 then 2 of 12: it is in the built engine's steps, not the whole of them. Not read: (b) with the outlet's
  cure (waits on N4's lines).

CORRECTION (01:34Z, 1 Jan), by IE-C's reading of my twelve: I wrote "the door GROWS the built engine's sharpest step
(+18 %, its spread doubled), not only shifts it". NOT SHOWN: the built run's sharpest 1.071 to 1.262e-4 is t 1.42
(Welch), 1.52 paired, up in 8 of 12; a shuffle of the two groups gives as large a difference 17 % of the time; typed
over built 0.903 to 0.787, t 1.28; seed 10 alone (0.99 to 2.23e-4) carries much of it. What stands: the door is the
one commit that changes the built run's samples (the hashes). Whether it grows the step or shifts its moment is open.
And the row's own spread in my twelve is 0.22 a seed where the case holds 0.10 (RebuildKindTest.cpp's spreads, first,
settled, sharpest): its floor is too near for four seeds; a restatement by measure is the lead's to rule.
Prediction (01:34Z), 48 built runs a side (seeds 0 to 47, the built run alone, the sharpest step 2.5 s on), before the
door (86f0bddb's sim) and at it (7c205305's): the mean up by 5 to 20 %, the paired t over 2; up in 60 % of seeds or more.

Read (01:36Z, 1 Jan), 48 built runs a side of the door (seeds 0 to 47; the window's build, its sim/ swapped to 86f0bddb's
and to 7c205305's, HEAD's put back and checked; probes/g-bypass-48.txt):
  before: mean 1.120e-4 (sd 3.0e-5), median 9.82e-5; at the door: mean 1.142e-4 (sd 3.7e-5), median 9.47e-5.
  +2.0 %; paired t 0.45; up in 23 of 48; a paired sign-flip test p 0.67.
  My prediction (5 to 20 %, t over 2, up in 60 % or more): MISSED: NO GROWTH. IE-C's caution held.
  So s1-cam-rest changes the built run's samples (a new draw: the hashes) and not its sharpest step's size. The
  row's 0.693 on the window is the case's four seeds' coin on a row whose own spread (0.22 a seed) the case holds at
  0.10: at four seeds its floor is too near. The door moved the coin; it did nothing wrong by this row.

## 01:41Z, 1 Jan: g-rebuild-row-hold (the lead's 01:37Z), written BEFORE any of its figures

Read (01:39Z), the door's 48 TYPED runs a side, beside the 48 built (paired by seed; door-48-summary):
  built 1.120e-4 (sd 3.0e-5) -> 1.142e-4 (3.7e-5): +2.0 %, paired t 0.45, up 23/48, sign-flip p 0.67.
  typed 9.24e-5 (8.5e-6) -> 9.09e-5 (6.9e-6): -1.6 %, t -1.32, up 19/48, p 0.20.
  typed / built 0.878 (0.219) -> 0.862 (0.220): -1.8 %, t -0.54, up 25/48, p 0.59.
  s1-cam-rest moves neither run nor their ratio. NOTE: the ratio's true mean is 0.87, NOT 1.0 (3.8 of its standard
  errors under 1 at 48 seeds): the typed engine's sharpest step 2.5 s on is steadier and lower than the built one's
  (sd 8.5e-6 against 3.0e-5). That is a real difference between the two, not the coin; whether it is "something
  wrong" (a history the rebuild keeps) or the built engine's own rarer events (the outlet's clip at 2500 K) is open.

THE LAW (before the figures). The row must catch a part that a rebuild did NOT switch: the typed engine is then the
engine built with the OLD value, and its ratio to the new one is built(from) / built(to), per seed; that figure per row
is measured here beside the null and named the row's break. It must not catch two draws of the same engine: a typed
engine that is the built one. The flags (every used pipe's packing, scattering, wall: exact) are kept as they are;
they catch a flag not switched with no noise at all. The sound's hold is for what the flags cannot see.
The draw: the seeds are fixed, so a night's reading is fixed for a sim; a change to the sim redraws every sample (the
door did). So "red less than once in some hundreds" is over sims: the chance that N fixed seeds' mean falls outside
the bound, modelled by the seeds' own spread.

Prediction (before the measure; 24 seeds a row, all 45 rows, both sims, four figures: rms and sharpest, 0.5 s and 2.5 s
on; the built runs shared between rows of one key and base):
  1. rms: sd a seed 0.04 or under on every row, both windows, both sims; every row's mean within 0.05 of 1 except the
     three named transients (0.90 or so, as written).
  2. sharpest: sd a seed 0.08 to 0.25; first's bypass 0 -> 1 settled the largest (0.22) with its mean 0.87; most rows'
     mean within 0.10 of 1.
  3. within two of their own spreads (of the mean of four) of a bound today: first's bypass 0 -> 1 settled sharpest;
     and 2 to 6 others, all sharpest steps.
  4. the break (part not switched): rms alone catches it on the rows whose kinds differ in level by over 10 %: most of
     mufKind and resonator, not the converter's 1 <-> 2 nor primStepAt (their sound alike); there the flags catch it or
     nothing does. I predict 10 to 20 of the 45 rows have a break the sound cannot see at 24 seeds.
  5. seeds needed for a false red under 1 in 300 nights across the case's 180 figures: 12 to 24 at the 10 % and 30 %
     bounds; the case's time scales with them: 1341 s at four seeds now, some 60 to 120 minutes at 12 to 24.

## 01:45Z, 1 Jan: WHY 0.87 (the lead's 01:39Z), before the measure

Two candidates. (i) the outlet's Known: N4's n4-outlet-heat (the downpipe's heat summed over what blows out alone).
It does not apply by git on ce7e9cf2's machine.fm (its hunk at 944 has another context: turb.work()'s arguments and the
line numbers); laid BY HAND, the same three edits, on copies of ce7e9cf2's sim (d872f13f) and the window's (faccf7a1),
whose machine.fm are the same file (law/cure-by-hand-*.diff). (ii) the built engine not settled 2.5 s on: the same
ratio read 2.5, 5 and 10 s after the write (blocks 650-700, 900-950, 1400-1450), on the sims as they are.
The read: first's bypass 0 -> 1, 48 seeds (0-47), built and typed, each sim, the sharpest step and rms in the three
windows and the outlet's hottest and its blocks at the clip.
Prediction:
  (i) with the cure: no block at 2500 K on any run; the built run's sharpest falls to the typed one's; the ratio's mean
      0.95 to 1.02, its spread a seed under 0.12 (from 0.22). So (i) is the Known.
  (ii) without the cure: the ratio at 5 s and 10 s on stays 0.80 to 0.92 (no drift to 1): it is not the start's tail.
  If (i) is held and (ii) too, the hold is centred on 1 with a stated allowance on first's bypass 0 -> 1 settled
  (and any other twin-scroll row the 45-row measure shows off 1), named with N4's file.

(01:48Z) A THIRD candidate, S1's (01:48Z): the spread and the 0.87 are the muffler's and bypass's walls remade (pipes 57,
58, 62 with 53-55), a tick that falls in the built run's window (6.6 to 8.6 s) and never in the typed run's; cured by
s1-wall-carry (11dead43, sha256 checked; it applies by git on both sims, its sim hunks alone). Two more arms, the same
48 seeds and three windows: each sim with s1-wall-carry. Prediction, written before they run: with the wall's cure the
ratio 2.5 s on is 0.95 to 1.05 with sd under 0.10 on both sims (S1's 24 seeds: 0.086, 0.092); with the outlet's cure
alone it stays near 0.87 and 0.2 (so of (i) and (iii), (iii) is it). At 5 and 10 s on, as it is: the ratio moves with
where the ticks fall (S1: typed at 5.4-5.7 and 10.8-11.8 s): at 10 s on (blocks 1400-1450, 14.0-14.5 s) neither ticks.

Read (02:01Z, 1 Jan), WHY 0.87: first's bypass 0 -> 1, built and typed on the same seeds; the sharpest step typed over built,
mean (sd a seed), and how many seeds outside 0.70 to 1.30. The outlet and wall arms at 48 seeds and 34 of 48 (still
running); the plain arms at 37 and 38 of 48 (restarted at 01:55 with the walls' remake column). Finished counts follow.
| arm | 2.5 s on | 5 s on | 10 s on |
| ce7e9cf2 as it is | 0.901 (0.224), 9/37 | 0.996 (0.068), 0/37 | 1.014 (0.120), 1/37 |
| ce7e9cf2 + the outlet's cure | 0.868 (0.221), 13/48 | 1.012 (0.069), 0/48 | 0.986 (0.129), 2/48 |
| ce7e9cf2 + s1-wall-carry | 1.030 (0.083), 0/34 | 0.998 (0.102), 0/34 | 0.996 (0.062), 0/34 |
| the window as it is | 0.840 (0.225), 9/38 | 1.018 (0.105), 1/38 | 0.996 (0.089), 0/38 |
| the window + the outlet's cure | 0.886 (0.199), 12/48 | 1.004 (0.081), 0/48 | 0.995 (0.108), 1/48 |
| the window + s1-wall-carry | 0.981 (0.085), 0/34 | 1.000 (0.086), 0/34 | 0.995 (0.086), 0/34 |
  The rms typed over built is 0.998 to 1.002 (sd 0.003 to 0.011) in every arm and window: the level is the build's.
  THE COLUMN (the plain arms, 2.5 s on): the built runs sharper than 1.25e-4: 9 of 37 (ce7e9cf2) and 12 of 38 (the
  window); EVERY ONE of them has its sharpest sample within 25 ms after a wall of pipes 40 to 80 was remade (a change
  of the duct's cWall). The typed runs: none sharper than 1.25e-4 on either. Remakes fall inside the window in 15 and
  16 built runs, and in 13 and 15 typed; the typed run's remakes do not tick (S1: the muffler's 53 to 55 alone).
  5 s on: 0 sharp; remakes in the window in 2 runs a side.
  The outlet's cure takes every clip block away (0 of 48 runs, where 30 or more touch a stop as it is, at 250 K
  mostly) and leaves the ratio where it was: (i) IS NOT IT.
  My predictions: (i) with the outlet's cure the ratio 0.95 to 1.02, spread under 0.12: MISSED (0.868 and 0.886, 0.22
  and 0.20). (ii) at 5 and 10 s on, no drift to 1 (0.80 to 0.92): MISSED (1.00 and 1.00 at 5 s on): the
  ratio is 1 wherever no remake falls in the window. (iii) S1's, with the wall's cure 0.95 to 1.05 and sd under 0.10:
  HELD (1.030 / 0.083 and 0.981 / 0.085). So the 0.87 and the 0.22 are the walls' remake tick in the built run's
  window (6.5 to 7.0 s), the Known that s1-wall-carry cures; not the rebuild.

(02:03Z) The finished counts, all six arms at 48 seeds (probes/g-row-why-087.txt, the runs and the script):
| arm | 2.5 s on | 5 s on | 10 s on |
| ce7e9cf2 as it is | 0.878 (0.219), 13/48 | 0.987 (0.069), 0/48 | 1.010 (0.111), 1/48 |
| + the outlet's cure | 0.868 (0.221), 13/48 | 1.012 (0.069), 0/48 | 0.986 (0.129), 2/48 |
| + s1-wall-carry | 1.017 (0.082), 0/48 | 0.988 (0.091), 0/48 | 0.998 (0.071), 0/48 |
| the window as it is | 0.862 (0.220), 10/48 | 1.023 (0.100), 1/48 | 0.996 (0.092), 0/48 |
| + the outlet's cure | 0.886 (0.199), 12/48 | 1.004 (0.081), 0/48 | 0.995 (0.108), 1/48 |
| + s1-wall-carry | 0.989 (0.088), 0/48 | 0.997 (0.085), 0/48 | 0.992 (0.087), 0/48 |
  The plain arms at 48 are the door measure's to three places (0.878 / 0.219; 0.862 / 0.220): the probe's reads do not
  move the engine. The column, 2.5 s on: built runs sharper than 1.25e-4: 13 (ce7e9cf2) and 14 (the window), ALL within
  25 ms after a wall remake; typed: 0 and 0. The conclusion of the read above stands.

## 02:31Z, 1 Jan: the 45 rows measured (24 seeds, both sims), the hold chosen, the prediction before it runs

Read (the 45 rows by 24 seeds on ce7e9cf2's sim and the window's; rowhold/ in probes/g-row-45x24.txt):
  flags typed against built: 0 on every row, every seed, both sims.
  ONE row sits within two of its own spreads of a bound today: first's bypass 0 -> 1, the sharpest step in both windows
  (ce7e9cf2 0.870 (0.192) and 0.935 (0.214); the window 0.875 (0.245) and 0.852 (0.216)): the walls' Known, as read at
  02:05Z. No other figure of the 180 is nearer than 2 spreads of the mean of four; at four seeds as the case is, the
  other 176 figures give a false red of 4e-4 a night (normal).
  A PART NOT SWITCHED (built from over built to): 42 of 45 rows are red by their flags alone. Three are not: first's
  converter 1 <-> 2 (no used flag differs; the sharpest step 0.59 to 0.63 and 1.61 to 1.71: red by the sound, on the
  sharpest) and the four-cam V8's crossKind 0 -> 2 (no flag; rms 1.052 to 1.058, the sharpest 1.04 to 1.10: NOT red at
  10 % and 30 %: a part not switched that the case as written cannot see).
  The heavy tail: single seeds at 1.4 to 1.5 on rows otherwise at 1.00 (0.10) (the four-cam resonator 3 -> 2, the hot
  vee 0 -> 2, first's mufKind 0 -> 1 and 3 -> 0): the bootstrap (the 24 seeds resampled) gives at four seeds 4.4e-3 a
  night on ce7e9cf2 (1 in 230), where the normal gives 7e-4.
THE HOLD (tests only, RebuildKindTest.cpp's switch case):
  - SIX seeds (0 the application's engine, 1 to 5 by HEAT's recipe): false red a night over the 180 figures: normal
    3e-5 (ce7e9cf2) and 1e-4 (the window); bootstrap 7.5e-4 and 1.0e-4: under 1 in 1300 by either.
  - the bounds as the law had them, centred on 1: rms 1 +- max(10 %, 4 sd / sqrt 6), sharpest 1 +- max(30 %, 4 sd /
    sqrt 6); sd RESTATED, the largest of a family's rows on both sims (first 0.028 / 0.133 early, 0.041 / 0.138
    settled; hot vee 0.035 / 0.151, 0.038 / 0.135; four-cam 0.006 / 0.126, 0.005 / 0.141).
  - A THIRD, TIGHT LINE: settled rms within max(2 %, 5 sd / sqrt 6): the four-cam 2 %, the hot vee 7.8 %, first 8.4 %.
    It sees the four-cam crossKind 0 -> 2 not switched (1.058 where the line is 1.02).
  - the named transients restated (the lowest mean of their rows on both sims, the largest sd; floor mean - 4 sd /
    sqrt 6): first's mufKind 0 -> 2 rms early 0.905 (0.020) -> 0.872; the hot vee into X 0.900 (0.035) -> 0.843; the
    four-cam into X 0.909 (0.006) -> 0.899.
  - first's bypass 0 -> 1: THE WALLS' KNOWN (s1-wall-carry's): its sharpest step in both windows held one-sided at its
    own figure, early 0.870 (0.245) -> floor 0.470, settled 0.852 (0.220) -> 0.493; the 1.30 above kept. BESIDE IT, THE
    SAME RUNS READ AT 5 s ON (blocks 900 to 950), with NO allowance: the sharpest at the others' 30 %, the rms at the
    tight line, 2 % (its sd 0.009 a seed at 48). A fixed hour. The allowance and the 5 s reading go when
    s1-wall-carry lands; the old bound comes back.
  - the built runs shared between the rows that build the same (22 builds a seed): 6 x 67 = 402 runs, against 360
    today; first's bypass 0 -> 1's 12 runs 250 blocks longer.
PREDICTION (the new case, then the breaks, on both sims):
  - unbroken: GREEN on both, flags 0; first's bypass 0 -> 1 read early and settled over its floors (0.75 to 0.95) and
    at 5 s on 0.90 to 1.10 (sharpest) and 0.99 to 1.01 (rms).
  - the case's seconds: 1.10 to 1.20 of today's (both timed on this machine, the same load).
  - b2 (the three-pass's chambers not packed): red by flags (typed into 3 from 0 and 2). b4 (the post pipe's reset
    out): red by flags (the four-cam's X rows). b5 (the link's unpack out): red by flags (resonator 3 -> 1, 3 -> 2).
    b8 (the fade's rise 0.75 s): red on every row half a second on. b10 (0.75 for a second): red on 45 of 45 half a
    second on. A part not switched: red on 45 of 45 (42 by flags, 3 by the sound). bR, the remake at the wrong hour
    (every wall designed again 2.6 s after a rebuild, in the typed run's settled window): red on first's bypass
    0 -> 1 at 2.5 s on (the ratio over 1.30); on the other rows I do not know (S1: the muffler's pipes alone do not
    tick): said either way.

## 03:09Z, 1 Jan: the REAL wall break (the lead's 03:08Z), before it runs

bR (every wall designed again 2.6 s after a rebuild) was GREEN: a remake to the same gas is the same wall. The fault
the row must answer for is a rebuild whose walls are designed for the WRONG GAS. bW(e), on the window's sim: from the
rebuild on, every pipe's wall is designed for a gas whose sound speed is (1 + e) times its own (Duct::wall's
temperature, viscosity and depth all from it), at the rebuild and at every remake after. Only the switched engine has
it (apply() runs on a change alone). e = -0.30, -0.10, -0.03. Rows: first's bypass 0 -> 1 (all three lines), first's
mufKind 1 -> 0, and the four-cam V8's resonator 0 -> 3 on its X; seeds 0 to 5, as the case reads them (the case's
bounds by the same arithmetic, from the scratch probes: the case itself has no row filter).
By hand: at e = -0.30 the wall's loss (kap ~ sqrt(nu) / c) is some 21 % shallower, a slightly brighter pipe, not a tick.
Prediction: GREEN at -0.03 and -0.10 on all three rows and lines. At -0.30: the rms moves under 1 %, the sharpest up
5 to 10 %: green on the 10 % and 30 % lines; on the tight 2 % line (the four-cam's settled, the bypass row's) perhaps
red on the four-cam. If it is green everywhere, the row cannot see a wall designed for the wrong gas. That is the
row's limit, and the comment will say so and name what does see it.

Read (03:25Z), the breaks on the window's sim under the new hold (six seeds), the case whole unless said:
  b2 RED (flags, 2 rows: mufKind 1 -> 3 and 2 -> 3). b4 RED (flags, 2 rows: the four-cam's resonator 0 -> 1 and
  0 -> 3 on its X). b5 RED (flags, 3 rows: resonator 3 -> 1 and 3 -> 2 on first, 3 -> 2 on the four-cam). b8 RED on 45
  of 45. b10 RED on 45 of 45 half a second on (rms 0.690 to 0.853). A part not switched (the 24-seed runs, seeds 0 to
  5, by the case's bounds): RED on 90 of 90 row-sims, 84 by flags, 6 by the sound (first's converter 1 <-> 2 by the
  sharpest; the four-cam crossKind 0 -> 2 by the tight line alone, 1.058 / 1.059 against 1.02).
  bR GREEN (a remake to the same gas is silent): my prediction MISSED.
  bW (the walls of the switched engine designed for a sound speed e under its gas's; first's bypass 0 -> 1, mufKind
  1 -> 0, the four-cam's resonator 0 -> 3 on its X; seeds 0 to 5; the built runs the same to 1e-6): GREEN at e = -0.03,
  -0.10 and -0.30 on every line. At -0.30 the rms moves under 1 %; the sharpest 1.057 -> 1.214, 0.763 -> 0.924,
  1.046 -> 1.192 (the bypass row, early, settled, 5 s on), 1.012 -> 1.234, 0.983 -> 1.172 (mufKind 1 -> 0), 0.968 ->
  1.176, 1.017 -> 1.089 (the four-cam). My prediction: held at -0.03 and -0.10; half MISSED at -0.30 (the sharpest up
  17 to 23 %, not 5 to 10 %; the tight line not red). THE ROW CANNOT SEE A WALL DESIGNED FOR THE WRONG GAS up to 30 %
  in sound speed, nor can any case in the tree: said in the file's comment; card g-wall-design-check.

(04:03Z) g-rebuild-row-hold filed as docs/handoffs/patches/g-rebuild-row-hold.patch (sha256 7e563dd4...), tests only, one
commit (6bac5b2e) on the window's head 22c1b6ed: tests 1f097a42 by git am, checked; it applies on ce7e9cf2's file too.
Final runs (the four under one load): the new case GREEN on the window's sim (892 s) and on ce7e9cf2's (900 s); the
old case 801 s RED on the window's (bypass 0 -> 1 settled 0.693) and 788 s green on ce7e9cf2's. So +91 to +112 s
a night, 11 to 14 %. b8 and b10 re-read under the final bounds: red on 45 of 45 (the nearest 0.853 for 0.90).
Prediction, before the run, the whole default tier (ctest -LE nightly) on 22c1b6ed + the patch (wtWIN, the scratch
hook in Twin.h taken out first): every entry passes but the window's own known reds, if any; the patch touches a
nightly case alone, so the default tier is the window's without it.

Read (04:37Z), the whole default tier on 22c1b6ed + g-rebuild-row-hold: 1151 passed, 1 failed, 0 skipped of 1152; the red
host.sim.bakes, the window's known (the knock table keyed to the program). As predicted. VER-S: GO (04:20Z).

## 04:39:04Z, 1 Jan: g-pipe-mean again, with N4's face law (the lead's order). The port's pressure, by my hand, before it runs

READ (the window's sim, duct.fm): X-051's nFloor, my [.gface] counters and the refused guard all take
faceP(outside + 2 b), the pipe's linear pressure WITH NOTHING FLOWING. The converged solve's own face pressure is
faceP(outside + 2 b + z g q), the flow's wave in it; the passes' is max(outside + 2 b, 8000) + z g q. So N4's point 1
holds by the code: what I measured was not the port's pressure.
The measure: counters in copies of pristine (1d41b0ad's sim) and my off form (law/tree-off, the same tree N4 used),
every exhaust valve call. The port's pressure WITH the flow, faceP(outside + 2 b + z g q) from the solve's own q and g,
over the whole cycle (a shut valve: the pipe's pressure at rest) and over the open samples; beside it the at-rest
reading as before. Five turbo builds floored at 0.85 of the redline, 4 s settled, 1 s counted; valveSolve 0 (as
shipped: the passes) and 1 (converged). Per build the worst cylinder's lowest over its mean.
Prediction: converged, whole cycle, the port's lowest over its mean on my form 0.50 to 0.80 (N4: 0.52 to 0.77) and on
pristine 0.70 to 0.90 (N4: 0.73 to 0.89); the at-rest reading far lower (0.003 to 0.42, as before and as N4 reads it
converged); the passes' figures with the flow near the converged ones (within 0.05).

Read (04:41:01Z), the port's pressure (probes/g-port-pressure.txt); per build the worst cylinder's lowest over its mean:
| build (0.85 redline) | my form at rest | my form with the flow, passes / converged | pristine with the flow, passes / converged |
| four | 0.004 | 0.425 / 0.452 | 0.730 / 0.735 |
| six | 0.152 | 0.631 / 0.653 | 0.891 / 0.893 |
| five | 0.035 | 0.587 / 0.661 | 0.830 / 0.830 |
| flat-plane | 0.135 | 0.570 / 0.596 | 0.807 / 0.808 |
| vee | 0.004 | 0.338 / 0.424 | 0.807 / 0.808 |
  (whole cycle and open the same: the lowest is always with the valve open.)
  N4's point 1 CONFIRMED BY MY HAND: the port's pressure with the flow is far above what I read (0.42 to 0.66 of its
  mean on my form, converged, where at rest I had 0.004 to 0.24). But NOT to N4's figures: N4 gives 0.52 to 0.77 on my
  form; my four (0.45) and vee (0.42) are under that, and under N3's measured troughs (0.58 to 0.82). Pristine 0.73 to
  0.91, inside or just over N3's range.
  My prediction: my form 0.50 to 0.80: MISSED low on the four and the vee; pristine 0.70 to 0.90: HELD but the six
  (0.89 to 0.91); the passes near the converged within 0.05: MISSED on the five (0.07) and the vee (0.09).
  WHAT X-051 AND THE GUARD SHOULD READ: the valve's root, faceP(pl + z g q), is what the solve's psi sees. A root in the
  tail or at the 1000 Pa guard is "the clamp's, not the gas's"; the pipe's pressure at rest is only where the solve
  starts. So the count X-051 means to make is of the ROOT in the tail, not of the start: X's row; X must agree.

Read (04:54:29Z), N4's six lines on my off form, converged (probes/g-face-law-on-my-form.txt); not predicted beyond N4's own
figures, which I read as the prediction:
  THE PORT with the flow, the worst cylinder's lowest over its mean: four 0.515, six 0.678, five 0.653, flat-plane
  0.628, vee 0.480 (without the law 0.452 / 0.653 / 0.661 / 0.596 / 0.424). The law lifts the four and the vee by
  0.06, the others by 0.03 or less. The vee is still under N3's lowest measured (0.58).
  X-051, 27 drives: without the law RED on 6 (the pull on four builds and the vee's lug: floored 55 to 11979; chatter
  0 and unfinished 0 on all 27); with the law ALL 27 GREEN. BUT the floored count reads faceP(outside + 2 b), and
  under the law faceP never reaches its 1000 Pa guard for any pressure the pipe makes (at -38 kPa on a 300 kPa mean it
  gives 90 kPa). So the law's green on X-051 is by the count's construction, not evidence of the gas. What X-051 does
  still see (chatter, unfinished) was 0 without the law too. The law's case is its physics (the simple wave's exact
  relation below the mean, in place of a tail fitted to nothing), not X-051.
  THE SOUND, converged, floored at 0.85 of the redline, 1 s, against pristine (my form / with the law, dB):
  60 to 250 Hz: four +10.4 / +10.5, six +6.3 / +6.3, five +5.7 / +5.7, flat-plane +5.1 / +4.9, vee +8.3 / +8.4;
  1 to 8 kHz: -0.7 / -0.8, -0.7 / -0.7, +1.1 / +1.1, +0.3 / +0.4, -1.3 / -1.1. The law moves the sound 0.2 dB or less.
  (N4's gains, +6.9 / +5.6 / +4.5 / +3.8 / +8.3, are under mine on four builds by 0.7 to 3.6 dB: its band's reading or
  its point; to be put side by side.)
  TORQUE with the law against my form: within 0.5 % on all five.

(04:55:58Z) My form on the WINDOW's sim (faccf7a1): the off form's diff against 1d41b0ad's sim laid by git apply, one hunk
by hand (network.fm: cutReset() now in timeLine(), my v4's), and N4's law over it. Counters as before.
Prediction, converged, floored at 0.85 of the redline: the port's worst cylinder over its mean within 0.05 of the
1d41b0ad reading (with the law four 0.52, six 0.68, five 0.65, flat-plane 0.63, vee 0.48; the window as it is 0.70 to
0.92); the 60 to 250 Hz gain against the window as it is within 1 dB of the 1d41b0ad gains; torque within 1.5 %.

Read (05:05:52Z), on the WINDOW's sim (probes/g-pipe-mean-window-reads.txt):
  The port (converged, worst cylinder over its mean): the window 0.73 / 0.90 / 0.83 / 0.80 / 0.81; my form 0.444 /
  0.647 / 0.661 / 0.598 / 0.425; with N4's law 0.515 / 0.673 / 0.653 / 0.626 / 0.476 (four / six / five / flat-plane /
  vee). Within 0.01 of the 1d41b0ad reading: HELD.
  60 to 250 Hz against the window as it is, converged: my form +10.4 / +6.3 / +5.7 / +5.0 / +8.3, with the law +10.5
  / +6.3 / +5.7 / +4.9 / +8.4: within 0.1 dB of 1d41b0ad's: HELD. Torque within 1.5 %: HELD.
  THE CLEAN FORM (law/wclean; probes/g-pipe-mean-clean-on-window.diff.txt, 87 lines): wtPM's mean (Duct z and rho at
  pMean, gkOf at it, the builder's pMean, portMean to the valves by the lent line), the steepening off under the same
  key as a pipe's flag (Duct::linear, its two reads; the builder sets it with the mean), N4's law in Valve::faceP, and
  XBuild::vLaw handed each port's mean in the back-pressure book. Without the law and vLaw's mean its sound is the
  scratch off form's TO THE BIT on all five builds (cmp): the clean writing is the form measured.
  With them, converged: +10.5 / +6.3 / +5.7 / +4.7 / +8.4 dB (vLaw's mean moves 0.2 dB at most); X-051 27 of 27 green
  (the floored count by construction, as said). ON THE PASSES (as shipped, printed not judged): chatter 1 to 184 on
  fourteen of 27 drives (the six's lug 184, the three's pull 80, the four's lug 68, the flat-plane's pull 61) and
  floored up to 122352. SO THE FORM NEEDS THE CONVERGED SOLVE WHERE ITS KEY IS ON (N4's condition).

(05:08:02Z) The scratch route for option (a) (law/wcleanC: the clean form, and the exhaust's valves converged where a
turbine stands in the builder's exhaust; the key read from shape(), so the first block of a run is on the passes: a
scratch, not the lent line): its sound at the shipped default is the converged one's within 0.2 dB on all five builds.
Prediction, before the run: the whole default tier (ctest -LE nightly) on the window's head with its sim/ swapped to
wcleanC: every entry passes but host.sim.bakes (the knock table, stale on any sim change) and the cases that hold a
turbo build's exhaust sound or pressure to today's figures, which move: I expect 2 to 8 such, named when read. Each red
is read and said, not loosened; the ones a mean of the pipes' is meant to move are the file's to restate with a reason.

Read (05:37:17Z), the whole default tier on the window's head with its sim swapped to wcleanC (the clean form + the scratch
route for (a); swapped back and checked): 1147 passed, 5 failed, 0 skipped of 1152.
  host.sim.bakes (known). And four that are the form's:
  - host.sim.cases, EngineTest.cpp:1128: first.json stepped at 1503 rpm, 224.7 N m +- 2 % (N1's holds): 5.46 N m off (2.4 %).
  - calibration.boost.rest, GateTest.cpp:81: the turbo four's exhaust port over its intake port < 1.7 (Watson and
    Janota 1.0 to 1.5): 1.77.
  - exhaust.harness, ExhaustTest.cpp:355: a housing's junction passive, rise <= 1.03: 1.298 (N4: the steepening's
    switch alone).
  - listen.sim, listen/EngineTest.cpp:472 and :847: an exposed-against-cabin gap (-13.47 for under -15.19) and burned
    over carved (-32.3 for over -28.6).
  My prediction (2 to 8 that hold a turbo build's sound or pressure): HELD in count; the back-pressure ratio over its
  source is a FINDING, not a figure to restate.
Prediction, before it runs: N4's variant, the same clean form with the steepening KEPT ON under the key (Duct::linear
never set), on those four entries and the brakes (diesel.brakes): exhaust.harness GREEN (N4); the brakes' 12 GREEN
(N4: the shaft 0.94 of its limit); the back-pressure ratio unmoved by the steepening (still over 1.7: it is the
mean's); the torque at 1503 and the two listening cases: I do not know which half moves them; said when read.

Read (05:41:20Z), N4's variant (the steepening KEPT ON under the key), by my hand, on the four reds and the brakes (the
window's head, its sim swapped to law/wcleanOnC and back, checked): 7 of 8 passed.
  exhaust.harness GREEN, host.sim.cases GREEN (first at 1503 rpm), listen.sim GREEN (both its reds), the three
  diesel brake cases GREEN. So those four reds were the steepening's switch, as N4 said; the brakes hold with it on.
  My prediction: HELD on exhaust.harness and the brakes; the torque and the listening cases I did not know: they were
  the switch's.
  STILL RED: calibration.boost.rest, GateTest.cpp:81, the turbo four's exhaust port over its intake port < 1.7:
  | rpm | the window as it is | with the mean (either steepening) |
  | 3500 | 252 / 221 kPa, 1.14 | 258 / 221, 1.17 |
  | 5000 | 293 / 211, 1.39 | 302 / 211, 1.43 |
  | 6500 | 299 / 181, 1.65 | 318 / 181, 1.76 |
  The case's source (Watson and Janota, ch. 7) gives 1.0 to 1.5 for the TURBINE INLET over the boost; the window
  already reads 1.65 at the port at 6500 (inside the case's 1.7), and the mean lifts the port's cycle mean by 19 kPa
  (the stronger pulses). The turbine inlet over the intake is 1.03 to 1.08 on both. NOT LOOSENED: the case's owner's
  and the lead's to judge (the port or the turbine inlet is what the source speaks of).
  SO THE FILE DROPS THE STEEPENING'S SWITCH: the mean, N4's law, vLaw's mean, the lent line; the steepening as today.

(05:44:19Z) THE FINAL FORM (law/wfinal, on the window's sim): the mean (wtPM's), N4's law, vLaw's mean, the lent line
(convE also where exh.b.turbined: the builder sets it in shape(), at every build), the steepening as today; X's count
(the converged floor at the root's guard; nKnee, said) and the port row's counters (pRootMin / Sum / N, read by cases).
Cases (tests/sim/exhaust): PipeMeanTest.cpp (wtPM's three, the key's census over every shipped build, the port row
said), and ValveTest's X-051 with its shipped arm judged.
Prediction, before they run: the two pulse cases and the gain case GREEN (as on 1d41b0ad); the turbine's loss on the
turbo four 6 to 13 dB GREEN (N4: 8.4 to 12.7); the key's census: on for every build with a turbine on the builder,
off for the rest, 0 not as they should be; the boosted-by-the-machine builds with no turbine: the superchargers, some
(named when read); the port row: the four and the vee UNDER 0.58 (said), the guard 0; X-051 both arms 0 on all 27.

Read (05:50:23Z), the final form's cases (the window's head, its sim swapped to law/wfinal and back, checked):
  [pipe-mean]: 5 cases, 483 assertions, ALL GREEN. The pulse 3987.1 / 3987.1 Pa and 4039.8 / 4039.8 Pa; the gain at
  250 kPa 1.00676 (at the outside's 1.01669); the turbine's loss on the turbo four 12.90 dB at 3000 rpm and 7.56 at
  6000 (inside 6 to 13; 3000 near its top). THE KEY'S CENSUS: on for 50 shipped builds, off for 255; 0 not as they
  should be. Boosted by the machine with no turbine in the builder's exhaust (the key off, the valves as they were):
  11 builds (the superchargers:  archetypes/supercharged-v8-62 boost/roots-v8 combo/findings/x022-supercharger-itb-small-charge combo/findings/x026-redline combo/findings/x026-seed298-leak-back combo/findings/x026-single-big-blower ...).
  THE PORT ROW (said): the four 0.533 and the vee 0.470 UNDER 0.58 (open); the six 0.697, the five 0.640, the
  flat-plane 0.605; roots under the knee 42 to 45 % of the open samples; at the guard 0 on all five.
  X-051: both arms (converged stated, and as shipped with the key converging it) chatter 0, unfinished 0, floored 0
  on all 27 drives: 54 of 54. So the one block a build runs on the passes before the key is read makes no chatter.
  My prediction: HELD on every line (the supercharged builds named above).

(05:53:59Z) The key-off census to the bit: every shipped build, 2 s at the bench from its key, the left channel hashed, on
the window's sim (faccf7a1, a clean copy) and the final form's (wfinal); the builder's key printed. Prediction: every
build with the key off the same hash on both (255); every build with it on different (50).

(06:01:10Z) THE FOUR, N4's 0.78 AGAINST MY 0.515 / 0.533 (N3's and X's ask: split it on one tree first). N4 told me its way
(05:28Z): the lowest over the mean of ALL cylinders' ports, whole cycle, read at the 48 kHz output (one inner sample
of several). Mine: every inner solve, each cylinder over its OWN mean, open. The probe [.gtrough] reads both on one
tree (the final form with two scratch fields: the valve's last root face, and each downpipe head's pressure), and for
X the turbine outlet (the downpipe head) at the trough, its lowest and its mean, over the cylinder's mean; with the law
and without it (wnolawX).
Prediction: the four read at the output rate 0.70 to 0.80 (N4's), at every solve 0.52 to 0.55 (mine): the trough is
shorter than an output sample, and the two figures are the same gas read two ways; the downpipe head at the trough
0.45 to 0.60 of the cylinder's mean, so the root sits over the outlet by 0 to 0.1; without the law the root under it.

Read (06:02:31Z), probes/g-pipe-mean-trough-census.txt:
  THE KEY-OFF CENSUS TO THE BIT: 305 shipped builds; the key OFF on 255, every one the SAME hash on the final form as on
  the window's sim; ON on 50, every one different. As predicted. (Condition (3)'s second half, measured.)
  THE FOUR, TWO WAYS ON ONE TREE (the final form): every solve, cylinder 2 over its own mean 0.529; the output rate,
  cylinder 0 over its own mean 0.537, over all cylinders' mean 0.536. The two ways agree within 0.01 on all five
  builds (six 0.685 / 0.687, five 0.638 / 0.649, flat-plane 0.601 / 0.609, vee 0.472 / 0.476). My prediction (the
  output rate 0.70 to 0.80, N4's figure by its way of reading) MISSED: N4's 0.78 is not its way of reading; the trees
  differ (N4's: the turbo window's with the outlet's cure and its own form). To be split by N4 running [.gtrough]
  (probes/, the case's text in g-pipe-mean's page) on its tree, or I on its.
  THE TURBINE OUTLET (the downpipe head) over the trough cylinder's mean, with the law / without it:
  | build | the trough | the outlet at the trough | the outlet's lowest | its mean |
  | four | 0.537 / 0.487 | 0.379 / 0.401 | 0.360 / 0.364 | 0.411 / 0.414 |
  | six | 0.687 / 0.673 | 0.380, 0.400 / 0.378, 0.398 | 0.355 / 0.356 | 0.383 / 0.382 |
  | five | 0.649 / 0.662 | 0.393 / 0.399 | 0.345 / 0.352 | 0.379 / 0.381 |
  | flat-plane | 0.609 / 0.592 | 0.298, 0.296 / 0.297, 0.295 | 0.284 / 0.287 | 0.301 / 0.302 |
  | vee | 0.476 / 0.401 | 0.346, 0.310 / 0.360, 0.319 | 0.269 / 0.280 | 0.327 / 0.331 |
  (two figures: the two sides' downpipes.) EVERY trough is OVER its outlet's pressure, with the law by 0.13 to 0.31 of
  the mean and without it by 0.04 to 0.30 (the vee without the law the nearest: 0.401 against 0.360 and 0.319). My
  prediction (over by 0 to 0.1 with the law; under without it): MISSED: without the law it is not under. So N3's
  outlet tripwire does not bite on the form without the law at these points: X's check of the line fails; said.

(06:04:04Z) Two measures, predicted before they run.
(1) THE PAIR (the lead's ask: an engine that differs only by a turbo also differs in how its exhaust valves are
solved; by how much): three unblown builds (economy-four-15, straight-six-32-high-rev, flat-plane-v8-45) on the
window's sim, each floored at 0.85 of the redline and at a cruise (0.3, 2500 rpm), the passes against the converged
solve: torque and 60 to 250 Hz and 1 to 8 kHz. Prediction: torque within 1 % and the bands within 0.5 dB (the passes
and the root differ where the drop is small; the window's own reading on the turbo builds: 0.1 dB).
(2) THE FOUR'S BORE on the final form: derived (52 / 50 mm), 57 and 62 mm main and tail: torque at 1700, 0.85 and
the redline; the port row at 0.85; the bands. Prediction: at 57 the torque at 1700 within 2 % of derived (N4: 371 N m),
up 2 to 5 % at the redline; at 62 the same or a little more; the port row up 0.03 to 0.10 (N3: the pipes first); the
60 to 250 Hz band down 0 to 2 dB.

Read (06:05:45Z), probes/g-pipe-mean-pair-bore.txt:
  THE PAIR, the converged solve less the passes on three unblown builds (the window's sim):
  | build | torque floored / cruise | 60-250 Hz floored / cruise | 1-8 kHz floored / cruise |
  | economy four | -0.5 % / -0.1 % | -0.10 / -0.02 dB | -0.41 / -0.24 dB |
  | high-rev six | -0.5 % / +0.2 % | -0.00 / +0.04 dB | -0.05 / +0.16 dB |
  | flat-plane V8 4.5 | -0.7 % / -0.1 % | +0.08 / +0.45 dB | -0.02 / +0.53 dB |
  So an engine whose exhaust valves converge because it has a turbo differs by the solve alone by under 1 % in
  torque and under 0.6 dB in any band. My prediction (1 %, 0.5 dB): HELD but the V8's cruise (0.53 dB).
  THE FOUR'S BORE (main and tail) on the final form:
  | bore | torque at 1700 (the dyno held 1597 to 1617) | at 0.85 redline | port row | 60-250 Hz | 1-8 kHz |
  | derived (52/50) | 264.5 N m | 302.4 | 0.529 | - | - |
  | 57 mm | 271.1 (+2.5 %) | 305.4 (+1.0 %) | 0.524 | +2.92 dB | -2.37 dB |
  | 62 mm | 276.6 (+4.6 %) | 306.6 (+1.4 %) | 0.525 | +4.49 dB | -3.87 dB |
  (my "redline" point sat on the limiter, torque -112 to -115: no reading; my fault, the probe's point.)
  My prediction: torque HELD in sign (up), MISSED in size at 1700 (+2.5 and +4.6 %, not within 2 %); the port row
  MISSED: the bore does not lift it (0.524, 0.525 against 0.529): N3's first suspect, the four's pipes, is NOT it on
  this form; the band MISSED in sign: the wider pipe is LOUDER in the firing band (+2.9, +4.5) and quieter above 1 kHz
  (-2.4, -3.9): the two halves of the owner's complaint, both the right way. GateTest's three rows with the bore: to
  run (a content swap, after the tier).

(06:08:08Z) N4's ruling (the owner of GateTest.cpp:81): the case stands; the four's pipe goes to the real car's 62 mm main and
tail with its gate at 24.5 mm, in N4's file, not mine (my second commit dropped). N3's measured trace (Raimbault, a
1.2 L three: manifold over manifold 1.74 at its rated 5500 rpm): my form's 1.76 at 6500 is no finding against it.
Two reads, predicted:
(1) X's LUG (the long gap between pulses): the five at 1500 rpm floored, 10 s settled, on the final form and without
the law: the trough over its outlet. Prediction: the troughs deeper than at 0.85 of the redline on all five; without
the law at least one under its outlet (the vee, the four); with it none.
(2) THE FOUR AT N4's VALUES (62 / 62, gate 24.5 mm) against the four as it is, on the final form, 0.85 of the
redline: the port row and the two bands. Prediction: the port row within 0.01 of 0.53 (the bore did not lift it);
60 to 250 Hz +3 to +5 dB, 1 to 8 kHz -3 to -4 dB (the 62 mm reading, the gate's part small).

Read (06:09:47Z), probes/g-pipe-mean-lug-n4values.txt:
  (1) X's LUG, the five at 1500 rpm floored (the dyno held 1437 to 1580), with the law / without it: the trough over
  its own mean: four 0.831 / 0.823, six 0.833 / 0.825, five 0.869 / 0.864, flat-plane 0.886 / 0.888, vee 0.840 / 0.838.
  The outlet at the trough over the same mean: 0.778 / 0.778; 0.772 and 0.760 / 0.771 and 0.758; 0.873 / 0.874;
  0.881 and 0.899 / 0.882 and 0.900; 0.854 and 0.799 / 0.853 and 0.799. At the lug the boost is 6 to 22 kPa: the
  pipes' mean is near the outside's, the law hardly acts (the troughs with and without it within 0.008), and the trough
  sits ON the outlet's pressure: over it by 0.05 to 0.06 on the four and the six, level with it within 0.01 on the
  five and the flat-plane (the five 0.869 against 0.873 at the trough: under by 0.004), and the vee between its two
  sides' outlets (0.840 against 0.854 and 0.799). So at the lug too the line does not tell the form with the law from
  the form without it. My prediction (deeper troughs; without the law one under its outlet): MISSED: shallower (0.83 to
  0.89), and the two forms the same there.
  (2) THE FOUR AT N4's VALUES on the final form, 0.85 of the redline: the port row 0.671 (every solve; 0.682 at the
  output rate) against 0.529 as it is; torque 307.9 against 302.4 N m; boost 82.3 against 70.7 kPa; 60 to 250 Hz
  +4.75 dB, 1 to 8 kHz -4.50 dB, the whole +0.74 dB. My prediction: the bands HELD (+3 to +5, -3 to -4: -4.5 a shade
  past it); the port row MISSED: it rises by 0.14 (the bore alone did not lift it, 0.525: the gate at 24.5 mm does, the
  boost with it). So the four's low row was its gate and pipe together, and at N4's values it reads 0.67: inside N3's
  "doubtful under 0.6".

(06:11:20Z) X's point (N3, via X's page 3a): the lug at the lowest speed with the turbine on boost; the hot vee first, then
the three-into-one six; each trough against its own outlet; red where the form without the law is more than 0.05 of
the mean under its outlet and the law's form is not. My 1500 rpm had 6 to 22 kPa of boost: not that point. The vee and
the six at 2000 and 2500 rpm floored, both forms. Prediction: boost 60 to 120 kPa at 2500; the troughs 0.6 to 0.8;
without the law the vee 0.00 to 0.05 over its outlet, with it 0.05 to 0.15 over: the line NOT red (nothing more than
0.05 under).

Read (06:13:02Z), the boosted lug (probes/g-pipe-mean-lug-n4values.txt, its tail), the trough over its own cylinder's mean,
with the law / without it; the outlet at the trough (two sides):
  vee 2485 rpm (boost 122 kPa): 0.745 / 0.720; outlet 0.487 and 0.448 / 0.488 and 0.449.
  vee 1981 rpm (boost 31 kPa): 0.790 / 0.781; outlet 0.703 and 0.742 / 0.697 and 0.734.
  six 2020 rpm (boost 100 kPa): 0.772 / 0.752; outlet 0.517 and 0.497 / 0.521 and 0.500.
  six 2532 rpm (boost 100 kPa): 0.754 / 0.735; outlet 0.476 and 0.510 / 0.505 and 0.473.
  Every trough OVER its outlet, by 0.23 to 0.30 on boost (0.05 to 0.09 at the vee's 1981, 31 kPa). Nothing more than
  0.05 under on either form: BY X's RULE THE LINE STAYS SAID. My prediction: the troughs (0.6 to 0.8) HELD; the vee
  without the law 0 to 0.05 over its outlet MISSED (0.23 to 0.27 over); NOT red: HELD.

CORRECTION (06:14:31Z, X's catch at 06:14Z): in the boosted lug's read I gave the margins over the LOWER of each build's two
outlet sides. Against the HIGHER side (the one that binds), the margin on boost (100 to 122 kPa) is 0.23 to 0.26, not
up to 0.30; and the vee at 1981 rpm (31 kPa) is only 0.047 to 0.048 over its outlet (0.790 against 0.742 with the
law; 0.781 against 0.734 without), not 0.05 to 0.09. The nearest point to the line. The ruling (said) does not move.

Read (06:21:42Z), THE FOUR'S SPLIT WITH N4, placed: N4's 0.78 is its own four's FILE (52 / 50, A/R 0.47, one scroll, gate 22.3
mm, spring 45: its gate steady at 0.66), not its tree; N4 reads the branch's SHIPPED four (the file both my trees carry:
twin scroll, no A/R, the gate matched, 31 mm, spring 60) 0.633 to 0.644 on 5cba88a8, its gate hunting 0.05 to 0.50.
Mine, the shipped four on the final form, the gate's lift over the second read: 0.070 to 0.950 (HUNTING, across
nearly all its travel): the port row 0.529 is a hunting gate's reading. At 62 / 62 with the gate 24.5 mm (smaller
than the matched 31: the boost up, as it should be) the lift 0.763 to 0.968 and the row 0.671. So the four's low row
was its gate's hunt, not the gas and not the form. The four to be read for the page is N4's whole exhaust when it exists.

Read (06:26:43Z), THE WHOLE DEFAULT TIER ON THE FINAL FORM (the window's head with its sim swapped to law/wfinal, whole build;
swapped back and checked): 1149 passed, 3 failed, 0 skipped of 1152.
  host.sim.bakes (known); calibration.boost.rest (GateTest.cpp:81: the four's port over its intake, 1.76 at 6500 for
  1.7: N4's whole exhaust for the four mends it, the case standing as written, the order N4's to say); and
  ui.build (BuildTests.cpp:417: ui.build.bake.stale, the bake not done in its 600 s, "baking cam 81 of 85"). It
  passed in the clean form's tier (the solve forced there too, the steepening off) and this tier ran while my probes
  loaded the machine (05:50 to 06:20): I suspect the load, not the form. Prediction: ui.build GREEN run alone on the
  final form, the machine otherwise quiet.

(06:37:23Z) ui.build alone on the final form, the machine quiet: GREEN (its bake 159 s of 600). As predicted: the tier's red
was the load. THE DRAFT: docs/handoffs/patches/g-pipe-mean-v2-DRAFT.patch (fb28c71d...), 599e2d8a on 6bac5b2e, sim
a16c10cd; its cases on the tree as committed: [pipe-mean] 5 of 5 (484 assertions), X-051 1 of 1 (486), green.

## 06:38:51Z, 1 Jan: g-wall-design-check (the lead's card, before s1-wall-carry lands), before it runs

The check, read as the flags are read: after a rebuild (typed at 4 s, read at 5 s), and built from the start, every
used pipe's wall: (a) its gas within the remake's reach of the gas its wall was designed for (|c - cWall| within the
1.5 m/s threshold, with 1.5 m/s of drift allowed between two checks); (b) its length, bore, rate and outside as
designed; (c) its three shelves (sb0, sb1, sa1) equal, to 1e-5, to those Duct::wall itself gives for that design (a
fresh pipe in the exhaust harness, the same sim's code: not a copy of the formula). Rows: a rebuild of each kind the
switch case has (mufKind, resonator, converter, bypass, primStepAt, the hot vee's and the four-cam's crossKind).
Prediction: GREEN on the window's sim, every pipe; RED under bW (the switched engine's walls designed for a sound
speed 3, 10 or 30 % under its gas's) on every row at all three sizes, by (c): the shelves are not the design's.

Read (06:49:41Z), g-wall-design-check: unbroken GREEN (the day case and the night's ten rebuilds, typed and built: every
used pipe's gas within reach of its wall's, its shelves the design's); under bW at -0.03, -0.10 and -0.30 (on the
final form's sim): the ten switched engines RED on every used pipe by their shelves, the ten built from the start
green. As predicted. The patch (docs/handoffs/patches/g-wall-design-check.patch, 0366d9fa...) applies alone on the
window's head, on g-rebuild-row-hold, and behind s1-wall-carry-v4. Prediction, before it runs: with s1-wall-carry-v4's
sim laid over the final form (its hunks apply cleanly), GREEN: the carry keeps the wave's states over a remake, not the
shelves' design.
  Read: with s1-wall-carry-v4's sim laid over the final form, [wall] GREEN (2 of 2, 50 assertions). As predicted.

## 06:56:23Z, 1 Jan: g-pipe-mean v2 (the lead's word at 06:48: D's lend form, VER-F's flap line, the list of downstream reads), before any of it runs

What v2 carries over the draft (599e2d8a): (1) D's valveLaws(), as D wrote it, at the end of readSpec() and of
configure(); (2) VER-F's flap line (slots.fm:1302: the density carried from the pipe's MEAN to the flap's, not from
the outside's); (3) from my own read of every downstream use: (a) Duct::wall's viscosity at the pipe's mean, remade
when the mean moves 2 % (my page said this was done; the draft left it at the outside's: a miss of mine, VER-F's
find); (b) the main pipe behind a fitted flap at the pressure after the flap (pFa), not before it; (c) a primary and
a collector at the collectors' mean only where a turbine follows them (an open primary, or a side with no turbine,
at the outside's). Everything else on the list reads the gas's own density or impedance once.
Predictions: the key-off census (255) the same to the bit as the window's head; the 50 keyed builds move against the
draft (the first block and the wall), each under 1 dB in any band and under 1 % in torque; the block-size case
(a turbined cold start in calls of 64, 512 and 4096) the same to the bit, RED on the draft; the flap case (the
pickup at 1000 rpm, flap shut, turbine modelled) its pressure before the flap within 10 % of the key-off build's and
its braking torque within 10 %, RED on the draft; X-051 both arms 0; the tier as the draft's (1149/1152, the same
three or fewer).

Reads (07:32:19Z), g-pipe-mean v2 (26605fb7 in my window tree, behind g-wall-design-check; the page's section 12):
- The key-off census: 255 of 255 the same to the bit. AS PREDICTED.
- The block-size case: the same to the bit on v2; RED on the draft (the rally five 0.71 apart from 16 ms). AS PREDICTED.
- The flap case: pickup 120.0 kPa (key off 120.0) and -171 N m (-175); tractor 128.6 (123.6) and -696 (-694). Within
  10 %, RED on the draft (350 and 268 kPa). AS PREDICTED.
- X-051's two arms: 0. AS PREDICTED.
- The 50 keyed builds against the draft: under 1 dB in any band and under 1 % in torque: MISSED. 30 of 100 rows moved
  over 1 dB (up to 3.66 dB, most in 31.5 to 63 Hz), 13 over 1 dB above 63 Hz (most 1.44), one torque row +1.21 %. D's
  change alone, which acts only in the first 16 ms, moves the same rows as much (31 over 1 dB, 1.96 above 63 Hz), so a
  one-second window's bands carry some 2 dB of trajectory spread: the prediction was written against a measure too
  coarse to hold it, and it stands as a miss.
- Not predicted, found while listing: the H pipe sat at the outside's between two pipes at their means (mended); a
  loaded turbined wall case added (RED on the draft). The tier on v2: running.

## 07:33:08Z, 1 Jan: g-converter-stated (the page: docs/handoffs/g-converter-stated.md), before any code

Predictions: the null census with the field at 0: 305 of 305 the same to the bit; the stated case: R = 60000 Pa s/m^3
x (T/700)^0.7 to 1e-4, the same at 45 and 62 mm bores to the bit, kind 2 the same, kind 0 none: GREEN on the file, RED
(the field absent) on the window; at work, first at 0.85 of the redline: pConv up with 10 kPa stated by R Q within
15 %; the default tier as the window's (the same reds).

Read (08:09:33Z), v2's default tier on the window's head (26605fb7, behind the wall check and the row hold; before the
(B) lay): 1148 of 1152 passed, 4 failed, 0 skipped. Predicted "the draft's three or fewer": MISSED by one new red and
one of my own making.
- host.sim.bakes: known.
- calibration.boost.rest: known (GateTest.cpp:81, N4's four).
- host.sim.cases: NEW. EngineTest.cpp:1128, first held at 1503 rpm: 229.5 N m against N1's 224.7 within 2 % (4.79 for
  4.49). The draft passed it. It is the torque move VER-F and N4 read at the foot of the boost; N1's pin, not loosened.
- exhaust.engine-all: MINE. v2's new engine day cases carried no [part-1]/[part-2] tag. Tagged in the (B) lay.
- ui.build: green this time.

## 08:37:42Z, 1 Jan: g-pipe-mean v2 over window (B) (the lead's ruling at 07:36: D's three calls), what was run, and the tier's prediction

v2 laid over (B): the window and the row hold, then (B)'s h2-opened-parts-v2, heat-switch-keeps-v2, heat-open-duck-v2
and heat-angle-glide (sim 15af241d, 283084f0 and b4435b58, as P's table), the wall check with VER-S's two mends, and
v2 with D's d-valve-laws-b form (valveLaws() also remodel()'s last line). Read there, before the tier:
- [pipe-mean] 9 of 9, [wall] 3 of 3, X-051 6 of 6, exhaust.engine-all's list empty.
- D's switch case (boost.model and exhaust.model on at 2.048 s in a running truck-15l-six and diesel-v8-truck, 64
  against 4096): the same to the bit; RED with two calls (0.131 and 0.168 apart from 2.065 s).
- The key-off census on (B): 255 of 255 the same to the bit against (B)'s sim b4435b58.
- X's turbo-six-mild pull red reproduced on (B), eight copies: shift 2-3's excess median 2.41 on (B), 2.85 on v2. The
  worst step moves from 8.561 to 8.584 s. With the valves on the passes: 2.16. With no pipe's mean: 2.61. With no
  remake of the wall by the mean: 3.41. With z's moves ramped: 3.58, the step still at 8.585 s. So it is the two
  together, and neither the wall nor z's bookkeeping. Cause not yet found.
Prediction for (B)'s default tier: host.sim.bakes and calibration.boost.rest known; host.sim.cases red as on the
window's head (first at 1503 rpm); no other red.

Reads (09:23:17Z), X's click on v2 over (B), the turbo-six-mild pull, valve+intake+boost, shift 2-3, eight copies.
**NO PREDICTION WAS WRITTEN BEFORE THESE PROBES: SAID, a breach of the rule.** The attribution runs (08:10 to 09:15Z)
went straight from a question to a measure.
- Median excess: (B) 2.41; v2 2.85; v2 with the builder's steepening off 1.67; (B) with it off 2.18; v2 with it off
  before the turbine only 1.67; on the main pipe only 2.33.
- The (B) tier on v2: 1155 of 1158, 0 skipped, the three predicted reds. AS PREDICTED (written at 08:37:42Z).
- The first primary at full load: the wave in over its mean 140 against 68 kPa at 3000 rpm and 133 against 60 at 4500;
  x at most 0.62 against 0.29 and 0.37 against 0.17.

## 09:26:24Z, 1 Jan: the turbine's passing of a front (the lead's ruling at 09:22): a first form, before it runs

What I read: the housing already holds a volume (turbine.fm, BoostHousing; machine.fm:618, 4 pi r_c A_noz), solved
implicitly against its pipes. Its time constant V / (gamma p Y), about 0.2 ms at 2 bar on one pipe of 1.5e-3 m^2,
spreads a front from the primaries over some ten samples before the wheel. With the main pipe's steepening off alone the
click read 2.33 (about (B)'s 2.41); with the primaries' off, 1.67. So the one-sample front at the tail is mostly made
again in the main pipe behind the turbine, from the pulse the housing lets through.
The form tried (scratch, over v2 on (B)): the main pipe keeps no steepening where a turbine stands before it (its side's
turbSide); the primaries, steps and collectors keep theirs; an engine with no turbine as today.
Predictions: (i) the key-off census 255 of 255 to the bit; (ii) the mild six's shift 2-3 row, the same eight copies:
median under 2.6 (between v2's main-off 2.33 and (B)'s 2.41, within the spread); (iii) the cut row
(valve+boost+ecu): its median within 10 % of (B)'s; (iv) the ten cars' levels (the one-second window, held floored at
0.85 of the redline, the engine's LU by the window's own measure): within 1 dB of v2's on each; (v) torque at the foot
(first at 1503 rpm) within 0.5 % of v2's.

Read (09:34:16Z), the first form (no steepening behind a turbine), against its prediction at 09:26:24Z:
- (ii) the mild six's valve+intake+boost shift 2-3: 2.33 (1.55 to 2.81). AS PREDICTED (under 2.6).
- (iii) valve+boost+ecu's cut: 2.30 against (B)'s 1.91 (+20 %): MISSED (within 10 % predicted). The same row's shift 2-3
  rose to 3.08 (B 1.73, v2 2.08).
- (iv) the ten cars' rms over a 10 s hold at 0.85 of the redline: within 0.8 dB of v2's (the flat-plane +0.79). AS
  PREDICTED as a level (I had named LU; there is no LU measure in the host's library, so the rms is what was read:
  said). Not predicted, the bands: the 500 Hz octave 1.0 to 3.9 dB under v2's on seven of ten (the six and the hot vee
  -3.9); the kei -3.3 at 1 kHz.
- (v) first at 1503 rpm: 235.86 against 235.86 N m. AS PREDICTED.
- The eight copies' spread (1.2 to 3.6 on one row) is as wide as the moves; my events stopped at the drive's end, so X's
  late cut cluster (13.3 to 13.7 s) was not in them.
## 09:34:16Z: the next reads, before they run
Sixteen copies (dT -0.4 to +0.4), the events over the whole pull from the drive's start, rows valve+intake+boost and
valve+boost+ecu, on (B), v2, v2 with no steepening behind a turbine, and v2 with none before a turbine (the lead's (a)).
Predictions: (a), none before a turbine: every event's median within 15 % of (B)'s or under it, on both rows. The first
form: at least one event more than 15 % over (B)'s, as on eight copies.

Reads (09:40:41Z), g-converter-stated (its page section 5): the null 305 of 305 to the bit: AS PREDICTED. The stated case
green: AS PREDICTED. At work, pConv's rise by R Q within 15 %: MISSED (0.82 or 0.53 of R Q by two reads of the flow that
disagree by 40 %); the case restated to the rise's order, R Q said.

Reads (09:50:28Z), sixteen copies over the whole pull (medians; (B) / v2 / no steepening behind a turbine / none before it):
valve+intake+boost: shift 1-2 1.75 / 3.10 / 2.44 / 1.55; shift 2-3 2.42 / 3.06 / 2.50 / 1.61; cut 10.6 s 1.57 / 1.42 /
1.40 / 1.61; lift 10.6 s 1.57 / 1.65 / 1.68 / 1.64; shift 3-2 1.50 / 1.23 / 1.43 / 1.61; lift 11.2 s 1.30 / 1.27 / 1.43 /
1.70; cut 11.3 s 1.68 / 3.25 / 3.15 / 1.81.
valve+boost+ecu: shift 1-2 2.40 / 1.60 / 1.43 / 1.45; shift 2-3 1.66 / 1.94 / 2.63 / 1.58; cut 10.6 s 1.47 / 1.37 / 1.57 /
1.64; lift 10.6 s 2.53 / 2.01 / 2.17 / 1.69; shift 3-2 1.84 / 1.35 / 1.57 / 1.67; lift 11.2 s 1.84 / 1.55 / 1.55 / 1.72;
cut 11.3 s 1.71 / 3.60 / 3.41 / 1.74.
- The first form (none behind a turbine): at least one event over (B) by more than 15 %: AS PREDICTED (the late cut 3.15
  and 3.41; shift 2-3 2.63 on the second row). It does not mend the late cut: the front that reaches the tail there comes
  through the turbine.
- (a), none before a turbine: every event within 15 % of (B)'s or under it: MISSED on one of eighteen (valve+intake+
  boost's lift at 11.2 s, 1.70 for 1.30: +31 %, a low excess); the rest within 12 % or under, the late cut 1.81 and 1.74.

## 09:51:24Z, 1 Jan: (a) written as a form (no steepening on a chain whose collector feeds a turbine, under the key), before it runs
Predictions, over (B): the key-off census 255 of 255 to the bit; [pipe-mean], [wall], X-051 green, and a new day case
(first's primaries and collectors without steepening, an unblown build's with it) green; X's two rows as scratch (a)'s
within the copies' spread (it is the same pipes, placed by the key); the ten cars held 10 s at 0.85 of the redline:
rms within 1 dB of v2's on each, the 500 Hz octave as much as 4 dB under v2's on some (as the narrow form's); torque
within 0.5 %; the default tier: the same three reds as v2's, no more.

Reads (10:06:15Z), (a) as a form over (B), against 09:51:24Z:
- The key-off census: 255 of 255 to the bit. AS PREDICTED.
- The new day case (first's primaries and collectors: none steepen; the high-rev six's eight: all do; the main pipe keeps
  its own): green. [wall] 3 of 3, X-051 6 of 6. AS PREDICTED.
- [pipe-mean]: RED, one assertion: MISSED. The flap case's tractor reads 141.8 kPa before the flap for 123.6 with the key
  off (+14.7 %, held at 10 %), braking -712 N m for -694; the pickup 125.2 for 120.0 (+4.3 %), -174 for -175. v2 read the
  tractor 128.6. Not loosened.
- The ten cars held 10 s at 0.85 of the redline, against v2: rms within 0.5 dB on nine; the rotary +1.76 dB: MISSED (within
  1 predicted). The octaves: the 500 Hz band as much as 4 dB under predicted; the rally five -6.6 dB there: MISSED; the
  rotary -4.2 at 63 Hz and +4.0 at 500; the boxer -3.3 and the four -1.8 at 250; the kei -3.2 and the six -2.1 at 1 kHz;
  the hot vee -3.8 at 500.
- Torque within 0.5 % on all eleven (first at 1503 rpm +0.46 %). AS PREDICTED.
- X's rows and the tier: not yet run on this form.

Read (10:18:06Z), X's two rows on (a) as a form, sixteen copies: every event's median the same as the scratch (a)'s, to the
digit (the same pipes, placed by the key). AS PREDICTED. (a) is committed on top of v2 in my (B) tree (eaf81167); neither
is cut: the lead's 09:53 rests the choice on VER-G's thirteen shipped builds and X's meaning of the bound.

## 10:19:10Z, 1 Jan: our bank's trace every 15 degrees against N3's Ford trace (the lead's ask at 09:25), before it runs
The hot vee, one scroll, target 60 kPa (N3's point: 17.2 to 17.4 bar), full pedal, 2000 rpm; 30 cycles folded by the
first cylinder's angle; the first primary's port end and housing 0, absolute. Predictions: v2's port trace sd about
0.3 bar and its peaks 2.1 to 2.4 (N3's 0.31 and 2.2 to 2.3); (B)'s about 0.25 and 2.1; the steepest 15-degree rise on v2
about half Ford's in bar (Ford's 0.76 bar in 15 degrees, -105 to -90), and on (B) under v2's.

Read (10:20:12Z), our bank's trace against Ford's: NOT AT N3's POINT, so no comparison is drawn. My run (the hot vee,
boost.scrolls 1, boost.target 60000, full pedal, dyno 2000 rpm, 6 s settled, 30 cycles) read 435 to 438 N m, 13.7 bar of
mean pressure, not 17.2; the first primary's port end ran 0.97 to 1.49 bar absolute (mean near 1.2), where N3 read a mean
of 1.57 and peaks of 2.2 to 2.3 on my form. At my point v2 and (B) differ little (peaks 1.49 and 1.45). The predictions
(sd about 0.3, peaks 2.1 to 2.4) cannot be judged at the wrong point: said as not met, the setting to be matched to N3's.

## 10:30:56Z, 1 Jan: the lead's test of minutes (10:07): the gain before the heard output's ceiling lowered, before it runs
The output stage (sim/listen/listen.fm, finish0, :918): a gentle compressor, a limiter holding the peak to 0.85 (:949),
a soft ceiling, tanh above 0.7 (:958). The gain before it: spec.sound.level (dB). X's row (valve+intake+boost, the mild
six's pull), sixteen copies, on v2 and on (B), at sound.level 0, -6 and -12; X's excess by event, and the heard peak in
each event's window. My line of 10:07 ("the output's saturation turns its top into one step") is already contradicted
by N4's trace (10:07Z: the largest step, 0.343, lies under the ceiling; the ceiling cuts steps). Predictions: the heard
peak at the late cut under 0.7 at -12 on v2; X's excess on v2 at -6 and -12 within 15 % of its own at 0 (the click is the
pipe's, not the ceiling's); (B)'s the same.

Read (10:41:48Z), the level test at 0, -6 and -12 dB (eight copies, the mild six's valve+intake+boost pull):
- X's excess barely moves on either sim: v2's shift 2-3 3.41 / 3.44 / 3.48, its late cut 3.06 / 3.06 / 3.06; (B)'s shift
  2-3 2.41 at all three. Within 15 % on every event but v2's shift 1-2 (3.02 / 3.08 / 3.51, +16 % at -12): one miss.
- The heard peak: on (B) it falls under the ceiling at -12 on most events (0.61 to 0.80), the excess the same; on v2 it
  stays at 0.84 to 0.86 even at -12 (the compressor makes up most of the fall, the limiter stays on): MISSED (under 0.7
  predicted). So -12 dB does not take v2 under its ceiling, and the test is not yet whole for v2.
## 10:41:48Z: the rest of the test, before it runs
The same at -24 dB (the field's floor) on both sims; and the loudest shipped turbo builds (the twin-turbo six, the hot
vee, the flat-plane, the rally five, the turbo four) through the same pull as shipped, four copies, at 0 dB: each
event's excess and heard peak. Predictions: at -24 v2's peak under 0.7 on every event and its excess within 15 % of its
own at 0; the shipped builds' peaks at the ceiling (0.84 or more) on (B) and on v2 alike at their shifts, with excesses
under 2.5 on both.

Read (10:42:09Z), g-converter-stated's tier over (B): 1156 of 1158, 0 skipped: host.sim.bakes (known) and docs.parameters (the
new field's line in the two generated lists, outside my paths). Predicted "the same reds as the window's": MISSED by
docs.parameters, which I did not foresee.

Read (10:54:02Z), the level test's second half:
- At -24 dB on the mild six: (B)'s heard peaks fall to 0.27 to 0.68; v2's stay at 0.84 to 0.85 at the 1-2 and 2-3 shifts
  and the late cut. The trace of one copy at -24: v2's surroundings peak 0.06 to 0.19 and one 2 ms cell at 8.582 s
  reaches 0.833 (some 18 dB over them); (B)'s reaches 0.348 there. So the click is a transient in the signal itself,
  far over its surroundings, and NOT made by the output's ceiling: the excess at -24 is v2's own (3.18 at 1-2, 3.06 at
  the late cut). MISSED: "v2's peak under 0.7 at -24". (The 2-3 shift's excess fell to 2.08 there: within its spread.)
- The shipped builds through this probe gave no events (their pulls are driven otherwise): not read; VER-G reads them.
## 10:54:02Z: the next, before it runs
A cause the figures point at: the pipes' mean (pTurb, pConv, pMuf) follows the gas over 0.2 s (kMean, slots.fm:273),
longer than a shift's cut, in which the housing empties (N4: to 1 kPa). The first pulse after it is then born on a z
and a face law set for the pressure before the cut. Scratch: the same with the meters at 30 ms. Prediction: the late
cut's and the shifts' excess on v2 fall to within 20 % of (B)'s, the 18 dB transient with them.

Read (10:57:37Z), v2 with the meters at 30 ms (scratch), sixteen copies, against (B) and v2:
valve+intake+boost: shift 1-2 1.75 / 3.10 / 3.04; shift 2-3 2.42 / 3.06 / 2.76; late cut 1.68 / 3.25 / 1.88.
valve+boost+ecu: shift 1-2 2.40 / 1.60 / 1.58; shift 2-3 1.66 / 1.94 / 1.96; late cut 1.71 / 3.60 / 1.73.
Against "the late cut and the shifts within 20 % of (B)'s": the late cut AS PREDICTED (both rows, +12 % and +1 %); the
2-3 shift within (+14 %, +18 %); valve+intake+boost's 1-2 shift MISSED (3.04 for 1.75). So the late cut's click is the
mean's lag, a fault of v2's form; the 1-2 shift's is not that alone.

## 10:58:20Z: the meters at 10 ms (scratch), valve+intake+boost, sixteen copies, before it runs
If the 1-2 shift's click is the mean's lag too, it moves toward (B)'s 1.75 at 10 ms; if not, it stays near 3.0.
Prediction: it stays near 3.0 (within 15 % of 3.04): the 1-2 shift is another thing. The late cut stays near (B)'s.

Read (11:00:45Z): the meters at 10 ms: valve+intake+boost shift 1-2 2.64 (30 ms 3.04, v2 3.10, (B) 1.75), 2-3 2.16 ((B) 2.42),
late cut 1.44 ((B) 1.68). "The 1-2 shift stays within 15 % of 3.04": AS PREDICTED at the edge (-13 %), though it moves
the same way as the rest: the lag is the main road of all three.
## 11:00:45Z: the pipes' mean over the engine's last cycle (v2 + a cycle meter), before it runs
The form: the collectors', heads' and mufflers' pressures summed every 4th sample over one engine cycle (120 / rpm s,
rpm floored at 300) and each cycle's mean published as the pipes' means; the 0.2 s meters stay for the telemetry and the
bangs. No tuned constant: the cycle is the gas's own period, so a steady engine's mean has no ripple and a cut is
followed within one cycle. Predictions, sixteen copies, valve+intake+boost and valve+boost+ecu: every shift and cut
within 15 % of (B)'s or under, the 1-2 shift included; the key-off census 255 of 255 to the bit; [pipe-mean], [wall],
X-051 green; the ten cars held 10 s within 1 dB of v2's in rms and 2 dB in any octave; torque within 0.5 %.

Read (11:22:31Z), the cycle mean published once a cycle: MISSED on every count.
- X's rows, sixteen copies: every event 2.0 to 5.4 (valve+intake+boost 1-2 4.87, 2-3 4.65, late cut 2.02; valve+boost+ecu
  1-2 5.39, 2-3 3.51), against (B)'s 1.3 to 2.5 and v2's 1.2 to 3.6. The flap case red (the tractor 136.9 for 123.6,
  +10.8 %).
- Why: the hot vee's pre-turbine mean at full load varies from cycle to cycle, 226 to 287 kPa, where the 0.2 s meter
  read 248 to 266. Published once a cycle, every pipe's z steps by up to 12 % at each publish, and each step is a click.
  So the mean must move smoothly as well as quickly.
## 11:22:31Z: a one-pole over one cycle (time constant 120 / rpm s, updated every 4th sample), before it runs
The same members, the mean now pm += k (p - pm), k = 1 - exp(-4 / (rate x cycle)). Predictions: X's rows within 15 % of
(B)'s or under on every shift and cut; the flap case green; the port row as v2's within 0.05.

Read (11:35:13Z), v2 with the pipes' mean followed by a one-pole over one engine cycle (my (B) tree, branch v2cyc):
- [pipe-mean] 9 of 9 (the flap case green: the tractor 132.3 for 123.6, +7.0 %; the pickup 124.5 for 120.0), [wall] 3 of
  3, X-051 6 of 6. AS PREDICTED for the flap.
- X's rows, sixteen copies, against (B): valve+intake+boost shift 1-2 3.25 (+86 %), 2-3 2.60 (+8 %), lift 10.6 s 2.00
  (+27 %), late cut 1.57 (-6 %), the rest -4 to -18 %; valve+boost+ecu every event -39 % to +9 % (late cut 1.59, -7 %).
  "Every shift and cut within 15 % of (B)'s or under": MISSED on valve+intake+boost's 1-2 shift (and its lift at 10.6 s,
  +27 %); met on the other sixteen. The late cut, v2's worst (3.25 and 3.60), mended.
- The port row: MISSED ("as v2's within 0.05"): the hot vee 0.577 for v2's 0.462, the rally five 0.684 for 0.624, the
  flat-plane 0.620 for 0.578; the six and the four within 0.01. The mean that follows the cycle moves the steady state
  where the gas's own mean wanders (the vee's pre-turbine mean: 226 to 287 kPa cycle to cycle at full load).

Read (11:42:45Z), the v3 candidate (one-pole over a cycle) against 11:00:45Z's predictions:
- The key-off census: 255 of 255 to the bit. AS PREDICTED.
- The ten cars held 10 s at 0.85 of the redline, against v2: rms within 0.72 dB on all (the hot vee -0.72). AS
  PREDICTED. Torque within 0.34 % (first at 1503 rpm -0.09 %). AS PREDICTED. The octaves within 2 dB: MISSED on two:
  the hot vee -4.07 dB at 500 Hz, the flat-plane -2.69 dB at 31.5 Hz; the rest within 1.6.
- [pipe-mean] (D's block and switch cases among them) 9 of 9, [wall] 3 of 3, X-051 6 of 6. AS PREDICTED.
- Its tier over (B): starting now.
Prediction (11:43:05Z), the v3 candidate's default tier over (B) (00d4a5c8 in my tree): the same three reds as v2's
(host.sim.bakes; calibration.boost.rest; host.sim.cases at first's 1503 rpm, N1's pin), no more.

## 11:43:58Z: a two-cycle meter (the lead's (d) at 11:39), before it runs (after v3's tier)
The same one-pole with its time constant two engine cycles (240 / rpm s). Predictions against the one-cycle candidate:
the port troughs nearer v2's (the hot vee between 0.46 and 0.58, under 0.55); X's late cut within 15 % of (B)'s still;
the 1-2 shift of valve+intake+boost not mended (over 2.5); the flap case green; torque within 0.5 % of v2's.

## 11:46:27Z, 1 Jan: g-converter-stated v2 (the lead's word at 11:44: the real brick's law), before it runs
The form: the stated drop D (Pa at 0.1 m^3/s of gas at 700 K, unchanged) split as the EPA's SCR brick splits it (N3,
n3-brick-loss.md: a 0.70 and b 0.64 kPa: 0.522 laminar, 0.478 square): laminar R = 0.522 D x 10 (T/700)^0.7 per m^3/s;
square kap = 0.478 D x 200 rho (Pa per (m^3/s)^2), rho the brick's gas's. So at the stated point the two sum to D; at a
quarter, a half and one and a half of the stated flow 0.16, 0.38 and 1.86 of it (the EPA's 0.31 to 0.39 at a half;
exponent 1.40 between a half and the whole, the EPA's 1.35 to 1.45). A new int field, convLaw: 0 a flow-through brick
(the split), 1 a particulate filter (all laminar, as v1). The square part goes where the flap's does (a node's loss, or
behind a turbine a resistance at the mean flow). 0 stays today's rule.
Predictions: the null 305 of 305 to the bit; case 1 on an unblown build: R and kap each the split's to 1e-4 under a 45
and a 62 mm pipe, the filter all laminar with no kap, none nothing; case 2 (first, 10 and 20 kPa) still in order;
docs.parameters green after tee-schema.

## 11:55:00Z, 1 Jan: g-converter-stated v2 remade by the lead's rule (11:45, 11:54): two fields, a and b, each the brick's own
convDrop[side] stays a, the laminar part (Pa at 0.1 m^3/s of gas at 700 K, linear as in v1); a new convDropSq[side] is b,
the square part (Pa at 0.1 m^3/s of gas at 0.5 kg/m^3): loss = a (Q/0.1)(T/700)^0.7 + b (Q/0.1)^2 (rho/0.5), rho the gas's
just before the brick by its own pressure and temperature (outside + pConv, over R T). Both 0: today's rule. A filter: b 0.
The split-kind (convLaw) of 11:46 is withdrawn. Predictions: the null 305 of 305 to the bit; v1's case (6 kPa as a alone)
green as it was; a new case: the EPA's SCR brick stated (a 700, b 640 Pa) on an unblown build, its R and its square part
each the law's to 1e-4; docs.parameters green after tee-schema.

## 12:02:32Z, 1 Jan: v3's vacuum case (the lead's condition at 11:53, D's finding), before it runs
The case: a turbined build floored in neutral onto its limiter, 2 s up then 3 s read every 4th sample: every collector
junction's absolute pressure (outside + jP) at or over nought. Day: the rally five; night: every shipped build with a
turbine in the builder's exhaust. Predictions: the rally five RED on v2 and on v3's candidate (D: 3.3 % and 1.1 % of
looks), GREEN on (B); first, the hot vee and the two-litre diesel green on all three (D).
