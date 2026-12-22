# VER-S: S1's fourth and fifth patches (`s1-two-stage-float`, `s1-free-valve-stage`), the second measurement

*22 Dec, Linux container (4 cores), dev preset. This page only is pushed; no code. MEASURED means by me, here, with my own probes
unless a case is named; READ and JUDGEMENT are marked. "Before" is patches 1 to 3, "after" is all five.*

## VERDICTS

- **`s1-two-stage-float.patch` (4c81e11d): NO VERDICT YET.** S1 is refiling it with the step at a change mended (finding 2), and the verdict waits for that file (the lead,
  14:57 UTC). As filed, everything it claims about torque, drags and hashes holds here, and I found no blocker. It should also gain a case for an edit of stage B's lobe on the
  running engine (finding 1).
- **`s1-free-valve-stage.patch` (c16716fb): GO WITH.** It keeps a free valve free on stage B and does nothing else. **Before it or in the same window:** the mend of finding 5, or a
  free valve on a sprung two-stage build goes from running to dead at high speed. If that mend is not ready, hold this patch (judgement). A case for a valve made free on the
  running engine (finding 4) can follow.

## The trees

- d2ca3a9 and the five by plain `git am`, in order; every sha256 as on S1's page. `git rev-parse HEAD:sim`: 50f42e0e with 1 to 3, 8cacd031 with the fourth, e5131bd1 with all five.
- Built whole (1115 steps, dev preset): no warning. `scripts/lint.sh`: ok, 640 sources.

## The claims, measured

### The fourth

**A sharp stage A, held on stage B** (`two-stage-cam-20`, N m; one run through 5000, 7000, 8400, 8900 rpm):

| Build | 7000 | 8400 | 8900 |
|---|---|---|---|
| Shipped, before and after | 196.9 | 191.3 | 187.1 |
| Intake A at 224/208, before | 197.1 | **100.4** | **5.0** |
| the same, after | 197.1 | 191.7 | 186.6 |
| Exhaust A at 222/206, before | 197.2 | **165.1** | **135.0** |
| the same, after | 197.2 | 191.2 | 186.7 |
| Intake B at 240/224 (floats at 8657), before | 204.6 | 197.1 | 192.1 |
| the same, after | 204.6 | 197.1 | 125.1 |

S1 has 104 against 198 at 8400. My run reaches 8400 after two other speeds; the effect agrees.

**The change-over.** Held at 8400 with the stage's speed moved across it: before, no cylinder ever leaves the floating stage A (72.9 N m, then 95). After, all four
are on B within the first 512-sample block; the flag drops and torque climbs without a jump from 73 to 191. In the lab (8 cylinders, 8594 rpm) the change takes 0.48
to 0.51 of a cycle either way, and no cylinder is left on the wrong lobe.

**The drag** (the roadster, 219.5/204 at the start, twelve writes):

| Side, rpm | Ends at | Before: 10/s, 60/s | After: 10/s, 60/s |
|---|---|---|---|
| Intake, 5500 | 230, sound | 65.9, 65.8, floating | 169.6, 169.7 |
| Intake, 5500 | 222, sound there | -20.6, -20.9, floating | 170.2, 171.0 |
| Intake, 6500 | 230, sound | -40.9, -42.8, floating | 172.1, 172.7 |
| Intake, 6500 | 222, **floats at 5840** | -44.9, -45.9, floating | 22.3, 22.3, **floating, as it must** |
| Exhaust, 5500 | 230, sound | 135.5, 136.1, floating | 168.9, 168.8 |
| Exhaust, 6500 | 230, sound | 62.3, 63.3, floating | 169.3, 169.7 |
| Exhaust, 6500 | 222, **floats at 6223** | 61.5, 62.8, floating | 149.5, 150.0, **floating, as it must** |

- 50 ms after the last write, the flag is down in every drag that ends on a sound cam.
- **Take-up:** over 300 rests after random edits (60 lab engines, both stages, 2900 to 9500 rpm), none is lost and the worst is **0.67 of a cycle**. S1's 0.38 is the
  worst in its own case, and its page says so. Both are right; the bound to rely on is the two cycles its cases hold.
- **Not floating: the same to the bit.** The lab's areas in 6 runs, and the engine's sound in 7: drags of each side at 900, 2500 and 5000 rpm, and both stages edited through
  the two-stage's change.
- **An edit of stage B on the running engine** (8900 rpm on B): B's intake dragged to 240/224 floats (124.6), dragged back it stops (187.7); B's exhaust to 226/212 floats (134.3).
  Before, neither floats at all.

**No click found.** The sharpest step in the sound (greatest second difference), for 15 edits between roadster cams: at most 0.040 within 60 ms of the edit, 0.049 in the steady
sound before them and 0.060 after. Before the patch the edits give 0.041. Measured on the signal; nobody has listened.

### The fifth

- **To the bit:** with no spring stated, a free intake, and a free exhaust, on `two-stage-cam-20` at 5000, 6500 and 8000 rpm give the same sound with stages as without. With the
  fourth alone they do not (201.3 against 202.5 N m at 6500). The lab says the same with both valves free, and through an edit.
- With a spring stated they differ by 0.1 N m at most. JUDGEMENT on why: the bounce is remade when the four lobes' severities have moved by 0.01 in sum, and stage B's now count in it.
- **Read, every place that asks for stage B's lobe:** the request (`lab.fm:175` to 182), the phaser's shift (by profile, the same for A and B), the lobe in use, the 1 mm
  figures, the Scope's lift. All follow the profile's own kind. None is missed.

## The hashes

`[.simhash]` with the parts, one binary, three trees: **306 lines each. The fourth moves one, `parts/cams/turbo-four-20-gdi`. The fifth moves none.** S1's claim holds.

That build, full throttle (N m, kW):

| rpm | Before | After |
|---|---|---|
| 2000 (peak torque) | 489.6 | 489.6 |
| 5300 (peak power) | 374.2, 207.7 kW | the same |
| 6300 | 290.6 | 290.6 |
| 6400 | 278.7 | 280.4 (+0.6 %) |
| 6450 | 274.0 | 275.7 (+0.6 %) |

S1 has 494.1, 209.2 kW and +0.9 %; its sweep differs from mine. Well inside the owner's 3 %. I took the peaks' speeds from S1 and did not search for others.

## Findings

1. **MEDIUM, MEASURED: nothing tests an edit of stage B's lobe on the running engine.** The code is right. But with stage B's float speed worked out once and never again, all 26 cases
   pass, and the old fault is back for whoever drags B: 192.9 N m and no float where 124.6 is right. *To follow:* a case that drags B's lobe into float and out.
2. **LOW, MEASURED: the step at a change is not bounded by the leak, as S1's page says.** True of a stage change (3.0 % of the peak area at most). Not of an edit taken up while floating:
   up to **58 %** in one tick. `buildNext()` leaves the new table with no bounce; a cylinder is judged shut on it and moved; then, in the same tick, the bounce is made and the
   valve is in the middle of it. LOW because the sound shows no click, and because float beginning or ending under an edit already steps by up to 60 % on both trees.
   *Mend, tried:* after `tab[t].noTail()`, `if (i < 4) flt.tailFor(&tab[t], flt.sev[i]);`. The step falls to 3.2 %.
3. **LOW, MEASURED, older than the patch: the bounce can stay on the wrong valve.** The tails are remade when the *sum* of the severities moves. Exchange the intake's and the exhaust's
   lobes in one edit (equal valves) and the sum does not move: the sound intake goes on bouncing over 61.5 degrees and the floating exhaust never does. The same on both trees;
   1 of my 300 random rests met it. It takes several fields in one edit. *Mend, tried:* `sevMade = -1.0f;` where the float speeds are worked out. 0 of 300, and the exchange is right.
4. **MEDIUM, MEASURED: nothing tests a valve made free on the running engine.** With the fifth's lines acting only at the start, every case passes, and a person who picks Free valve
   while on stage B keeps the cam (opens at 293.5, not 350). The code is right today. *To follow:* one case; let it read the flank too (break f02).
5. **For the lead's ruling, MEASURED, older than these patches: a free valve is floated by the cam's spring.** The roadster ships with a spring for its cam. Make its intake free and it
   floats from 1894 rpm: 170.6 N m at 3000 becomes -30. Until now stage B hid this on a two-stage engine by turning back into a cam. With the fifth, `two-stage-cam-20` with a
   free intake makes **-50.8 N m at 6500 where it made 198.1**. Seven files under `content/builds` state a free valve (two intake-closing cams, two rotaries
   each as archetype and part, and `combo/findings/x036-random103`) and none a spring (read), so none floats. **The lead has ruled (15:07): a free valve does not float by the cam's
   spring, in this window, with the fifth.** JUDGEMENT: an actuator has no cam to leave.
   *Mend, tried:* `speedFor` returns 0 for a cam of `kind` 1. The roadster then makes 168.1, and the two-stage 202.5 at 6500, with stages and without, to the bit.
6. **MEDIUM, MEASURED, older, not S1's: Free valve picked a second time can stay a cam.** `cam.fm`, `requestFree`: `kind = 1` is set before `kind != 1` is asked, so a change of kind
   alone is never seen. On the shipped roadster (240 at the seat, 110 centreline: the free valve's own defaults), cam, free, cam, free leaves the cam's table, 329.9 to 610.1, not
   350 to 590. The fifth gives stage B the same. *Mend, tried:* set `kind` after the comparison; the free valve then opens at 350 the second time too.
7. **LOW, READ: two texts are out of date.** `docs/models/valvetrain.md:187` ("both give no area at its angle") and `lab.fm`'s header ("So no lift jumps").
8. **LOW, MEASURED, unchanged by the patch: a cylinder at rest when the engine floats stays at rest**, at full load too, until it stops floating (S1 says so on its page). It needs a deactivation
   window that reaches the float speed.

## Breaks (mine, one at a time, each on a clean copy of the five's `sim/`)

Run on the valvetrain's 26 default cases, compiled from the tree's own test files with only the simulator's folder made a parameter. The unbroken tree passes.

| # | The break | What fails (`ValvetrainLabTest.cpp` unless named) |
|---|---|---|
| m01 | "shut" always true | :380, :381, :450, :664 |
| m02 | "shut" up to a tenth of the peak | :380, :381, :450, `IntegratedTest.cpp:185` |
| m03 | the intake's new table not asked | :380, :450 |
| m04 | the exhaust's old table not asked | :381, :1005 |
| f03 | B's intake free whenever the exhaust is | :700 |
| f04 | B's free exhaust given B's lift | :698 |
| **m05** | B's float speeds worked out once only | **NONE. MEDIUM** (finding 1) |
| **m12** | the same, by never asking for B's turn again | **NONE. MEDIUM** (finding 1) |
| **m11** | B's exhaust speed from the intake's mass | **NONE. LOW**: 7528 rpm for 7978, 102.6 N m for 134.3 |
| **m10** | under continuous lift the exhaust read as on A | **NONE. LOW**: three features at once |
| **m06** | the bounce on the newest copy alone | **NONE. LOW**: part of one cycle |
| **m07** | a new table does not ask for its bounce (older line) | **NONE. LOW** |
| **m08** | the clatter from the intake alone (older line) | **NONE. LOW** |
| **m09** | the flag misses the last cylinder | **NONE. LOW**: part of one cycle |
| **f01** | B free only at the start | **NONE. MEDIUM** (finding 4) |
| **f02** | B's free intake with a flank of its own | **NONE. LOW**: 174.9 N m for 186.4 at 8000 |

Six fail a case, ten do not. For m05, m11, f01 and f02 the figures are measured; the other grades are judgement.

## The tiers

- **The whole default tier on the five, once: 793 of 794.** The one red is `host.sim.bakes`, five cases, all at `EngineTest.cpp:1344` (the baked tables' key): the expected one.
  S1 has 771 of 772 on an older tip, and :1340 there.
- **The valvetrain's nightly entry, `valvetrain.integrated.nightly`: passed, both its cases (2 of 2).**

## Not done

macOS and Windows; the release preset; the other nightly cases; the CPU cost; a listen; the mends of findings 2, 3, 5 and 6 against the hashes or the cases.
