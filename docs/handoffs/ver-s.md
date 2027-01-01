# VER-S: S1's fourth to tenth valvetrain patches, the second measurement

## WHERE I STAND, 1 January 2027, at the owner's pause

Written at 12:08 UTC. Nothing of mine is running, and no reminder or watcher of mine is set. Nothing was stopped half way: the last run had ended. All of it Linux only.

**Done:** every patch I was sent has its verdict in its own section, but one.

**Open: HEAT's `heat-build-whole` (5b10d997).** Read whole, mostly measured, nothing found that stops it; the verdict is NOT given yet. What is measured and what is missing is in the last section. HEAT and the lead have had no message about it.

**The exact next step:** in my tree (tag `bw`, clean, but `tee-host-tests` there is still the binary of my break: build first) run `[open]~[nightly]`; take the new lines out of `holdModel` and see what goes red; take the `hold` out of the host and see the same; a census of the simulator against the file before it; then the verdict to HEAT and the lead. If the container has been replaced, the tree is w32 and HEAT's files in order, heat-build-whole last.

**Owed to others:** HEAT, that verdict. G, a reading of `g-pipe-mean` v2 when it is filed (does "within 4 % of its mean" still see a wall made for the wrong pressure, and is 4 % the remake's own rule). The flat-plane measured again after P's values are baked. S1's and G's further `duct.fm` files when they come.

## WHERE I STOOD, 30 Dec (older; superseded by the section above)

The pause of 25 Dec is lifted (the lead, 09:29 UTC, 30 Dec). `b-simulator-changed-v2` (b68f920c) has its GO; so have `b-headless-not-lowered-v3` (8bd3e6a0) and `b-bake-waits-by-progress-v2` (a723d38b). The rest of this section is as written at the pause.

Written at 00:11 UTC, at the owner's word by the lead. Nothing of mine is running. All of it Linux only; the figures are in the sections below.

**Verdicts given (name, first eight of the sha256, verdict)**

| Patch | Sum | Verdict |
|---|---|---|
| `fp-load-warnings-v6` (all but `ui/`) | 08e938c1 | GO |
| `fp-status` | d8ac50c8 | GO |
| `fp-fault-stop` | 3daab93a | GO, its condition met by the next line |
| `a-fault-stop-bound` | d8bd3abb | GO |
| `fp-stop-words` | bf0f2de6 | GO |
| `fp-draw-checked` | 987be65a | GO |
| `fp-case-folders` | 1382431c | GO |
| `b-quality-reason-v4` | 9959adb7 | GO |
| `fp-followup` | 7c615d1c | GO, the round after |
| `fp-true-stop-v2` | 2587d3b9 | GO, the round after |
| `a-fault-stop-cases-v3` | f0349605 | GO, the round after |
| `a-fault-stop-unread-v3` | be5c6be7 | GO, the round after |
| `n1-remake-carry`, third form | 790a7a48 | GO WITH P's re-bake in its window |
| `b-simulator-changed`, first form | b46637a4 | NO |
| `b-simulator-changed`, second form, B's wip | 0149a6de | nothing against it; GO goes with the filed one if its `app/` files are the same |

The verdicts up to the round of 24 December before these stand in their own sections.

**Half done:** `b-simulator-changed`'s second form as filed. B says the code is unchanged (patch-id 2dcf4285ff56, not checked by me) and that its two cases have an entry of their own, `shell.app.quality`, in two shards. Left to do: compare its `app/` files with the wip's, and see that `shell.app.quality` and `shell.app.entries` run each case once. I have not run a whole tier on the second form. My trees and probes are in this container only; if it is replaced, the stack is made again from the lead's list and the probes are written again from the sections below.

**What I would read next:** that filing, then the kept table's tool half when FP files it.

**FOR THE LEAD**
- Nothing blocks. One thing to give out when work resumes, if it is not given yet: after a true stop in a build with `--checks`, `get_status` still says "running" (you ruled it to C on 24 Dec); I have seen no patch for it.

*22 Dec, Linux container (4 cores), dev preset. This page only is pushed; no code. MEASURED means by me, here, with my own probes
unless a case is named; READ and JUDGEMENT are marked. The first half is the stack as refiled (e20ee31, ten patches). The second is the first filing (five), kept because its
findings are what the refile mends.*

## VERDICTS ON THE REFILED STACK

| # | Patch | Verdict |
|---|---|---|
| 4 | `s1-two-stage-float` (028dcf9d) | **GO WITH** 8 in the same step: alone it leaves steps of 52 % |
| 5 | `s1-free-valve-stage` (c87d7342) | **GO WITH** 9 in the same step (the lead's ruling) |
| 6 | `s1-scope-lift` (8bd5c3de) | **GO WITH** `iex-scope-events` in the same step (read): SCOPE's `events()` keeps the last opening it finds, which could now be a bounce or a second event |
| 7 | `s1-free-valve-twice` (0dafb137) | **GO** |
| 8 | `s1-float-by-lobe` (692c9725) | **GO** |
| 9 | `s1-free-valve-float` (a9a416cb) | **GO** |
| 10 | `s1-cases-more` (bd6f4b96), tests only | **GO** |

The ten apply by `git am` on d2ca3a9, sums as filed; `sim` is 31df8e4e. Built with no warning; lint ok (640 sources).

**`s1-cases-last.patch` (403b705b), tests only, after the ten and after the window (16:13 UTC): GO.** It applies, builds with no warning, lint ok. The valvetrain's 46 default cases pass on
the unbroken simulator, and each of the four breaks marked NONE in the table below now fails one: `ValvetrainLabTest.cpp:1499` (the trains), :1513 (the request), :1541 (stage B's bounce) and
`IntegratedTest.cpp:632` (the second event). The whole tier with it is S1's; I ran the valvetrain's alone.

## The refile, measured

**The step in a valve's area**, over 366,534 ticks of random edits, springs, speeds and stages (60 lab engines), as a share of the peak area:

| Tree | Worst step in a tick | Ticks over 8 % |
|---|---|---|
| Patches 1 to 3 | 59 % | 94 |
| With 4 alone | 52 % | 53 |
| With 4 to 9 | **7.8 %** | **0** |

- S1's 5.5 % is its own case's. Where a cylinder changes tables my worst is 5.1 % (S1: 3.0 %).
- **Why 4 needs 8.** The severities now move by small equal steps, so one lobe's rise and another's fall cancel in the sum, and the bounce is not remade until later, all at once.
- **The sound:** round 15 edits the sharpest step is 0.041, 0.049 in the steady sound before them and 0.063 after. No click found. Nobody has listened.
- **Take-up:** 0.76 of a cycle at worst over 300 rests (0.67 on the first filing); none lost, no bounce and no flag wrong 100 ticks after. Inside the two cycles.
- **Not floating:** the same to the bit as patches 1 to 3, lab and sound. The torque on stage B, the drags and the change-over are as in the first half's tables, within 1 N m.
- **Exchanged lobes:** the bounce is now on the right valve. **A valve set free twice** opens at 350 both times. **A free intake on the roadster, spring stated:** 168.1 N m at 3000, not -30.
- **The Scope:** the bounce shows on stage B (the intake shut at 609, not 587); a second event from 380 to 460 shows there; a resting cylinder reads shut, and right when it works again.
- **LOW, READ:** the severity's step is per tick and not per second, so the bounce grows faster at a higher sample rate.

**The hashes.** 306 lines each on patches 1 to 3, on 4 and on the ten; the 29 cam parts also on 5, 6, 7 and 8. Three move, all cam parts on the default V8:

| Part | Moves at | What moves (N m) |
|---|---|---|
| `turbo-four-20-gdi` | 4 | 6400 rpm: 278.6 to 280.3 (+0.6 %) |
| `tractor-15-inline-six` | 4, and again at 8 | 5100 rpm: 183.7 to 184.1 (+0.2 %) |
| `pickup-diesel-67-inline-six` | **8** | 4450 rpm: 161.5 to 159.4 (-1.3 %; S1 has -0.6 %) |

Inside the owner's 3 %. Under the float speeds nothing moves, S1's peaks included. Two of S1's peak powers are its grid's and not the engine's: I read the tractor's at 201.4 kW
at 4150 (S1: 187.9 at 3800) and the pickup's at 175.5 at 3550 (S1: 160.0 at 3150), both unmoved.

**Breaks.** Of the ten that failed no case on the first filing, nine were made again and each fails one now. The tenth, `sevMade` not reset by a build, was not re-run: S1 holds it harmless, and I agree on
reading. Twelve new ones:

| The break | What fails (`ValvetrainLabTest.cpp` unless named) |
|---|---|
| No small steps; steps four times larger | :1118, :1119 (both) |
| Steps ten times smaller | :573, :577, :579, :1486 |
| Small steps upward only | :1119 |
| The built table without its bounce | :1118 |
| The severities compared by their sum again | :1119 |
| The Scope's exhaust scaled by stage A alone | `IntegratedTest.cpp:581`, :582 |
| The bounce's lift as a plain share of the area | :1148 |
| A free valve spared the spring under the pushrod train only | **NONE. LOW**, worth widening: the shipped roadster has buckets |
| A second exhaust event added to the main one, not the higher of the two | **NONE. LOW** |
| The bounce's lift on stage B from A's shape | **NONE. LOW** |
| A cam's request not asking whether the valve was free | **NONE. LOW** |

**`tel.valve.inDur1mm` under continuous lift** (the lead's question; READ, by search of the branch and the filed patches): no interface code reads it. `ieh.md` proposes it as a check on the
drawn lobe, which would be wrong on such a build below full lift. VALVES reads `valve.overlap`, which by S1's page leans on the same estimate, before these patches too.

**The tiers on the ten.** The whole default tier, once: **806 of 807**. The one red is the expected `host.sim.bakes`, five cases, all at `EngineTest.cpp:1344`. The valvetrain's nightly
entry: passed, both its cases (2 of 2).

**Not done:** macOS and Windows; the release preset; the other nightly cases; the CPU cost; a listen; the stack together with the window's other patches.

---

## The first filing: verdicts of 15:11 (replaced by those above)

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

---

# P's `p-free-rev-measure.patch`: GO, refiled as 9a0588a9 (19:35 UTC)

**The refile, MEASURED:** the first commit is the same to the byte as in 3d10a6fb, which the rest of this section measured; the second changes the pickup's note alone, in the generator and in its file. The
generator's check passes. The note's new claim holds here on the shipped simulator: the key let go at 1.8 and 1.9 s gives -53.1 dB, at 2.0 (the scenario's), 2.1 and 2.2 gives -42.7. "Old and new" is only
half mine: I have no stack to run. **LOW, READ, no reason to hold it:** the note says "a nearly stopped compressor"; N2 has it at 2426 rad/s, some 85 m/s at the tip: slow, not stopped.

*22 Dec, 19:22 UTC. Validation targets only: `content/validation/archetypes/`, two commits on 9d437fba. Nothing under `sim/`, `host/` or `tools/`.*

- **MEASURED: it applies by `git am`**, and `generate.py --check` passes on the base and after each commit.
- **MEASURED, every file compared row by row:** in all 31 the only row changed by the first commit is "Sound: a free rev is loud enough" (`audio`, `during`, `range`, `unit`, `source`). The second changes one
  row's `source`, the pickup diesel's idle, and no figure.
- **MEASURED on the shipped simulator (sim 9be9960e, content d294b9bd), all 31 free revs run here:** every rms agrees with P's table to the printed figure, and every peak to its rounding. All 31 pass. The
  quietest is the diesel 2.0 at -38.17 dB, 1.03 dB over the guard. The pickup's idle is -42.66 dB, a pass.
- **The break, MEASURED:** with the guard at -38.0 dB the shipped diesel 2.0 is a MISS.
- **READ:** the window, 5 to 9 s, is the scenario's floored stretch (the pedal goes down at 5.0 with a 0.15 s ramp and up at 9.0). The note's figures (-42.66, about -53, 22 %, 5 Pa) are those of
  `item17-pair-8ea7ca74.md` 10.2, and N2 has reproduced them (`n2-idle-surge.md`).
- **It moves no key and no hash, MEASURED:** the bake cases (`[sim][bake]`, 17) pass on 9d437fba and with the patch, so every shipped bake is still current; the 31 archetypes'
  `[.simhash]` lines are the same with the patched content. Nothing under `sim/` or `content/builds/` is touched.
- **Does it still catch a level lost by accident? In part, MEASURED.** With the output gain halved (6 dB down) in the simulator, **7 of the 31 miss** the new guard: the diesel 2.0, kei 660, three-cylinder, rotary
  twin, tractor, pickup diesel and turbo four. The peak guard caught 5 of those (not the rotary, not the tractor). **The other 24 pass at half level**, the loudest by some 16 dB. So it is a better guard than the
  one it replaces, and not a guard for a loud engine. *For later:* a floor for each archetype, say 3 dB under its own shipped level.
- **The window, MEASURED:** all 31 use the one scenario, `p-free-rev.json`, and the pedal is floored from 5.15 to 9 s in it. Every engine is on its limiter for most of it. The slow ones climb first: the kei
  is at 3498 rpm at 6 s, 7446 at 7 and 7952 at 8. Leaving out the first half second moves the level by 0.46 dB at most (the unequal boxer; P says within 0.4).
- **NOT MEASURED: anything on the next window's stack.** 6fcebfc0 is not in the repository I can reach, so -38.19 dB for the diesel 2.0 and -53.07 dB (a MISS) for the pickup's idle are P's alone.
- **LOW, READ, mended in the refile: the first note called it "the surge line at idle".** N2 finds the flag there is not the map's surge line but moments of reversed flow in an oscillation.

---

# S1's three on a value that is not a number, and on the tick

*22 and 23 Dec, Linux container (4 cores), dev preset. Same words as above: MEASURED is by me, here, unless a case is named.*

| | Patch | Verdict |
|---|---|---|
| A | `s1-listen-notanumber.patch` (7eb10097) | **GO** |
| B | `s1-guard-carriers.patch` (13b3de83) | **GO** |
| Tick | `s1-reset-paths.patch` (100df788) | **GO** |

They apply in that order by `git am` on 8d69fd6 (sums as filed), build with no warning, and the lint passes (702 sources).

## How it was measured

- **The sweep.** An engine is started and run for 2.75 s, then copied by `fork` for each plant. A not-a-number or an infinity is written into every element of one store, 0.4 s is played, and the output is
  compared with a null played from the same state. If a fault is told, the key starts the engine again and it plays 2 s more. 3529 stores before, 3531 after, the first of each array of modules.
- "Moving" is a store that changed in 0.25 s of normal running. The rest are constants, or belong to a model that is not in use.
- **Not covered:** elements after the first of an array of modules; other speeds and loads; how a value would come to be there.

## Where a clamp hides a bad value from the guard (the lead's question, on `sim` 67b78c96)

| Place | What it hides | Reaches the output? | Cured by |
|---|---|---|---|
| `core/crank.fm:35`, `core/inertia.fm:129`, `:131`: floors at 0 | A torque that is not a number. **One sample of it stopped the default V8 dead**, 5439 to 8 rpm in 64 samples, the ECU still saying it runs | As silence, untold | B |
| `listen.fm:1293`: the resampler's clamp at 0.99 | Anything bad in the listener | **At -0.99 for good, untold** (40 stores at 48 kHz) | A |
| `listen.fm:1126`: `fmaxf(sC, 1e-12)` | The compressor's level | About 1.4 times as loud for good, untold | A |
| `listen.fm`, the soft ceiling's `tanhf` | An infinity in the limiter's delay | 0.95 for 2 ms, untold | A |
| `listen.fm:1031`: `finite()` on every source | A whole exhaust, intake or turbo gone bad | As a missing source, untold | B: told after 0.05 s |
| `cylinder.fm:505`, `:506`, `:667`, `:669`; `intake.fm:361`; the boost machine's floors | A bad pressure or temperature: that store is healed, its neighbours are not | As a changed sound, untold | B, by the carriers |
| **Not a clamp:** an index taken from `hall.ph` or `lnD` | | **The process crashed** | A |

**A bad value does arise by itself.** `combo/findings/x039-single-blower-blowoff` (the filed finding X-039) diverges 0.28 s into its start. Before: a fault on every call after. With B: one for each try.

## The sweep, before and after

"Hidden" is a moving engine store left bad, no fault told, the sound changed. "Loud" is above 1.05 times the engine's own largest sample. "Rail" is above 0.9 of full scale.

| Engine, not-a-number in every store | Hidden, before and after | Loud | Rail |
|---|---|---|---|
| Turbo four, 48 kHz | 77, **0** | 177, 35 | 49, **0** |
| Pickup diesel in the car, 48 kHz | 83, **0** | 197, 51 | 54, **0** |
| Twin rotary, 48 kHz before, 96 after | 81, **0** | 216, 57 | 49, **0** |
| Two-stroke 125, 48 kHz | 5, **0** | 1, 1 | 1, 1 (its own sample is 0.85) |
| Default V8, 48 before, 96 after, infinities too (after: on 3f718753) | 33, **0** | 1, 0 | 1, 0 |

Infinities on the turbo four, the pickup, the rotary and the two-stroke were swept on 3f718753 only: the turbo four's 162 hidden, both kinds together, became 1, the wall's, which the final file reads. An infinity in the
two-stroke pipe's `kr` or `kf` moves its level by 3 % and was untold there.

- **Told once, and it starts again.** After 5 or 11 ms in the middle, 405 ms at most. The restart has no second fault on any engine, at 0.92 to 1.37 of the null's level (the null ran on; the restarted engine is younger).
- Told on every call: only constants made at setup (21 to 26 stores an engine). Nothing writes them again.
- **The lead's bar, "never above the engine's own", is not met to the letter.** A dozen of the boost machine's stores (`v1`, `v2`, `house`, `comp[].t2`, `p1`, `t1`, `tBack`) heal at a floor inside one sample and the
  engine makes one loud pop, up to 0.70 of full scale, untold; `v2.m` also stalls it. Older than these patches and planted only: **LOW**, for the boost machine's owner.

**The listener alone (A), two elements of each array:** 524 plants a run on the turbo four at 44.1, 48, 88.2 and 96 kHz and the V8 at 48 and 96 (on 8c31252e), and from the Driver's seat with auto level and
the garage (on 7eb10097). On the last nothing but constants is untold and nothing is above 1.15 times the engine's own sample.

**The crank's own fault:** the same one bad sample of torque is now one fault and a stopped engine, on the default V8 and on the turbo four's custom crank.

## Does the guard ever stop a good engine?

- **MEASURED: no.** All 306 builds started, floored, let go, held 5 % past the redline on the dyno, at a third of it, motored, driven in the car through three shifts and switched off, on the final files. Only x039 faults, and it
  truly diverges. The nearest any carrier came to its bound is 0.16 (a cylinder's temperature).
- 400 random builds, half of them with fields at the ends of their ranges (on 3f718753): no fault, before or after.
- The bounds from both sides, 19 stores: three times over is told, either sign, except a compressor's level below zero; a hundredth of the bound is never told.

## The hashes

**0 of 306** on the final three together. On the filing before, 0 of 306 at each step.

## The tick

24 presses 5 ms apart, each against a null from the same state, both channels; the sharpest corner 4 to 20 ms after, as a multiple of the engine's own:

| Build, written | Before | After |
|---|---|---|
| `first`, valve model | 48.9 | 3.7 |
| `first`, layout | 48.9 | 8.0 |
| `first`, valve model, 96 kHz | 179 | 6.5 |
| `first`, valve model, from the Driver's seat | 122 | 0.6 |
| `big-block-74-pushrod-v8`, valve model | 7.9 | 0.6 |
| the same, Trackside | 7.0 | 0.5 |
| `twin-cam-roadster-18`, exhaust model | 3.3 | 0.6 |
| `v10-52`, intake model | 1.2 | 0.7 |
| `first` at 0.3 throttle; the roadster in the car at 0.3 | 0.7; 0.5 | the same |

What is left on `first` is S1's to explain (its page says the new engine's own first sound); that idle is very quiet. **The loud firing 20 to 500 ms after a remake is unchanged**, up to 32 times. Nobody has listened.

## Findings

1. **MEDIUM, mended before the landing:** in B as first filed, `recover()` did not clean the car. A bad value in the car's road or wind noise filters, which had cost nothing I could measure, became a fault on every call,
   and the key did not start the engine. The car is now put back; one fault, and it starts.
2. **MEDIUM, mended:** the engine's warmth was not kept over a fault, though B said so. My break of that line failed no case; S1 looked and found why.
3. **MEDIUM, a case added:** with `inertia.fm`'s floor put back nothing failed, and the crank's untold stop returned on the custom crank.
4. **LOW, mended:** carriers not read: the two-stroke's crankcase, the pickup's vane opening, the rotary's sequential transfer (near silent, untold), the wall. In A: an infinity in the limiter's delay, an infinite
   resampler phase (it hung the process), the sources' places (0.7 of full scale, untold).
5. **LOW, left:** the boost machine's pops, above. The call that tells a fault takes 4.6 ms against 3.0 for one of 128 samples (2.7 ms long; loaded machine, on 3f718753): one overrun, into silence. After a fault a car on
   the road stands still with its engine (S1's page says so).
6. **LOW, not S1's:** `EnginePlayer::setSpec` takes a value that is not a number (READ). Only the tools use it; the application writes through `SimHost`, which refuses one.

## Breaks

- **A** (on 8c31252e): 20 of mine, 9 failed a case. Three of the 11 that passed left an engine that never runs again; S1 added a store for each and a case from the Driver's seat. Not made again on the final file.
- **B and the tick, on the final files: 14, every one fails a case** (`GuardTest.cpp`, and `EngineTest.cpp:989` for the tick). Among them eight that passed on the filing before: the inertia's floor, the ducts, the extras,
  the warmth, the Spec, the first dropped sample, a bound in the wrong unit, the two-stroke.
- The two halves of the tick's cure, taken out one at a time on the filing before (same code): each fails `EngineTest.cpp:924`.

## The tiers

**The whole default tier on the three, once: 993 of 994.** The one red is the expected `host.sim.bakes`, five cases, all at `EngineTest.cpp:1399` (the baked tables' key). The listener's nightlies: 7 of 7. S1 has 992
of 993 and 7 of 7.

## Not done

macOS and Windows; the release preset; `tee-bench` (S1 has 0.5 to 1.0 microseconds a call for B); a listen; the three together with the window's other patches.

# N1's `n1-remake-speed.patch`, as mended (1cf97da2, then 72e4fb01): GO (23 Dec, 14:04 and 15:30 UTC)

*On bea411b9 or later with `n1-pipes-smooth-v2`, `-v2-2s` and S1's three: sim f3fde9d4, the same files as the refile below, so its measurements stand. Only the tests differ. MEASURED unless marked.*

**72e4fb01 (15:30 UTC): GO.** Against 1cf97da2 only the idle case's two bounds and their comment change: 0.98 to 0.95 and 0.85 to 0.75 (the lead's ruling, after the room below). The three
cases pass on it; the eight breaks and the first filing fail the same checks as before. Without the patch the idle case reads 0.633 to 0.639 and 0.541 to 0.599 and fails on all four
engines. The whole tier below was run on 1cf97da2 and not again.

**The tier:** 1032 of 1033; the one red is `host.sim.bakes` (expected while the simulator waits for its bake). No build warning; lint ok (716 sources). The three cases pass.

**The room in their bounds**, 60 points of each hold or idle on this machine, blocks of 512:

| Case | Reads | Bound | With the fault |
|---|---|---|---|
| Idle, the remake's block, four engines | 0.984 to 1.007 | at least 0.98, now 0.95 | 0.64 |
| Idle, the lowest in the second after | 0.873 to 0.973 | at least 0.85, now 0.75 | 0.54 to 0.60 |
| The dyno, 5000 rpm, the remake's block | 0.985 to 1.006 | 0.97 to 1.03 | 0.995 to 1.002 |
| The dyno, 5000 rpm, the next block | 1.010 to 1.021 | 0.90 to 1.10 | 1.217 to 1.224 |
| Switched off on the dyno, the highest | 0.974 to 1.003 | at most 1.01 | |
| Switched off on the dyno, at 0.5 s | 0.642 to 0.704 | below 0.95 | |

The tightest was the idle's 0.98: the big block comes to 0.9836. Hence 72e4fb01.

**Breaks**, eight, one at a time over the three cases. Each fails at least one check, the one nothing held before (`dynoNow` without its `ecu.state == 2`) included, whether it is taken
out of both calls, the remake's or `readControls`'. The first filing's `sim/` fails too.

# N1's `n1-remake-speed.patch`, the refile (1ca970df): GO WITH its dyno case mended before it lands (23 Dec, 11:27 UTC)

*On d5dbb5b with `n1-pipes-smooth-v2`, `-v2-2s` and S1's three: sim f3fde9d4, tests a3259381, as N1's. `sim/` is right as filed; N1 has agreed to mend the case
(11:27) and that file is read separately. MEASURED unless marked.*

**The mend.** Crank speed in the first block after a remake, over the block before:

| Where | Without | First filing | Refile |
|---|---|---|---|
| Idle, `first` / the roadster | 0.636 / 0.638 | 0.999 / 1.000 | 0.999 / 1.000 |
| The dyno, 3000 rpm, `first` / the roadster (worst of the first three blocks) | 0.641 / 0.639 | 1.493 / 1.500 | 0.987 / 0.987 |
| The dyno, 5000 rpm floored, the roadster, blocks of 512 (highest in the run) | 1.029 | 1.217 | 1.033 |
| In the car | no difference between the trees | | |

- A start on the dyno with the starter off is the same with and without.
- The loud firing after a remake is as on the first filing: 15 to 30 % lower, not ended.
- 52 bad values planted in the crank's and the moving masses' stores (the roadster at idle) behave the same with and without.
- Hashes: 0 of 306 move. No build warning; lint ok.

**The case that is red.** `a remake on the engine dyno keeps the crank's speed` fails here on the unbroken tree, the same in every run (`GeometryInPlaceTest.cpp:1065`): `first`
at 3000 rpm gives 1.0304 and 1.0441 against 1.03; N1 has it green on the same sim. *(Corrected 12:16: I first put this down to `first`'s own swing alone, measured in blocks of 256.
The test bench always plays blocks of 512, whatever the case asks.)* At 60 points of the hold, blocks of 512, the speed over the block before:

| | The remake's block | The same block, no remake |
|---|---|---|
| `first`, 3000 rpm | 0.949 to 1.034, 30 of 60 outside 0.97 to 1.03 | 0.938 to 1.016, 2 of 60 outside |
| The roadster, 3000 rpm | 0.971 to 1.016 | 0.995 to 1.006 |
| The roadster, 5000 rpm | 0.983 to 1.008 | 0.995 to 1.004 |

A remake on the dyno disturbs the speed by up to about 5 %, and did before this patch with the same spread (`first` 0.611 to 0.660 without it). JUDGEMENT: the absorber made again with
no torque, and the firings the engine loses. The cure asked of N1: at 3000 rpm keep only the check that `mm.j0` is the same to the bit, on both engines; it is what catches the fault. The
speed bound stays at 5000 rpm, where the fault reads 1.223.

**Breaks**, over the two new cases; the two reds above are not counted:

| The break | What fails |
|---|---|
| `dynoOn = 0` put back (the first filing's fault) | `mm.j0` in all four runs at 3000 rpm; the speed at 5000 |
| The remake not held | the idle's bounds on all four engines |
| The guard at 100 rad/s | the idle's bounds on one engine |
| The load left on while on the dyno | the speed on the dyno |
| `dynoOn` always 1 | the idle's bounds on all four engines |
| `dynoNow` without its `ecu.state == 2` | **nothing**; N1 names it on its page |

**The tier:** 1011 of 1013. Red: `host.sim.bakes` (expected while the simulator waits for its bake) and the case above.

# N1's `n1-remake-speed.patch`: the first filing (396dedbe) is NO AS FILED (23 Dec, 10:20 UTC)

*Superseded by the refile above. Everything here is on
b1149555 with S1's three, `n1-pipes-smooth-v2`, `-v2-2s` and this file (sim 0814f751). MEASURED unless marked.*

**The mend works out of gear and in the car, and adds a fault on the engine dyno.** Crank speed one block after a remake, over the speed of an identical
engine not written to:

| Where | Without | With |
|---|---|---|
| Idle, layout write, blocks of 64: `first` / the roadster | 0.636 / 0.638 | 0.999 / 1.000 |
| Lowest after it | 0.523 / 0.545 | 0.938 / 0.945 |
| The big block, 0.3 throttle, blocks of 512 | 0.643 | 0.997 |
| In the car | no difference between the trees | |
| **On the dyno, 3000 rpm, the roadster** (three blocks) | 0.639, 1.002 | 0.999, **1.500**, 1.436 |
| **On the dyno, 3000 rpm, `first`** | | **1.493** |
| **On the dyno, 5000 rpm floored, the roadster, blocks of 512** | | **1.217** |

- **Cause (READ).** `mechanicsSetup` sets `dynoOn = 0` and then takes the inertia with the load in it. The next `readControls` turns the dyno on, the load leaves the
  inertia, and the crank, stepped by its energy, speeds up. The integrator found the same independently. N1's cure is to set `dynoOn` first, as `readControls` does.
- **There before this patch:** going onto the dyno from idle throws the roadster's crank by 1.547 in one block, on both trees. Carrying the change of `j0` into
  `jNow` in `mechanics16` ends it but moves one hash of 306 (`x025-two-stroke-rotary-silent`), so it is not for this patch; N1 files it as `n1-dyno-inertia`.
- **The loud firing after a remake is lowered by 15 to 30 %, not ended.** My corner, 20 to 500 ms after, times the engine's own:

| Engine, write | Without | With |
|---|---|---|
| `first`, valve model | 23.0 | 19.0 |
| `first`, layout | 26.3 | 20.5 |
| The big block | 20.0 | 17.0 |
| The roadster | 11.7 | 9.5 |
| The V10 | 4.8 | 3.4 |

  The corner from 4 to 20 ms does not change.
- **S1's `recover()` and `resetPaths` need nothing from it.** `recover()` stops the crank before the build, so the 2 rad/s guard keeps the new line out (READ);
  bad values planted in every `mm` and `crank` store of the roadster give the same results with and without.
- **Hashes:** 0 of 306 move.

# FP's `fp-kept-host-v2.patch` (fd288dab): GO (23 Dec, 21:30 UTC)

*On f54334db. The first filing (287efed0) and this one differ only in one test case and `docs/formats.md` (READ, by the diff of the two patches), so what I measured on the first stands. MEASURED unless
marked. X is `sim/` as it is, Y and Z are X with one and two line ends more: other programs to a key, the same engine.*

**The rule**, by a probe of my own (28,762 checks, 0 wrong; the same under asan):

| What was tried | What it reads |
|---|---|
| Every Spec field of the 29 baked builds (15 with a cam map) moved, one at a time: 13,777 edits | On Y with its records a table is current exactly when it is on X without them; put back, current again |
| 90 records on one build: `from`, `for`, the key, the table | Only the two right ones make a table current. `for` another tree, a wrong key, the other table's key: stale |
| X's record for Y, and one from Y for Z, read on Z (two simulator changes) | Stale |
| A table that never was current, with a record; a table switched off, with a right one | Stale |
| A tune part on all 29 engines | As on X |
| The knock bake's version moved | All 29 sparks and 15 cams stale |
| The cam bake's version moved | The 15 cams stale, the 29 sparks current |
| 13 malformed or odd `"kept"` entries | Every file loads, nothing reads current, nothing crashes |

**What a person sees.** The application on Y with a content folder whose 57 files hold records; each of the library's 66 whole builds opened, 6 frames in GARAGE and 6 in TUNE. At each frame: the bake's state,
the status and stale lines, and every accessible text searched for the words of a bake.

| | Baked builds that show a bake or a stale table | Unsaved |
|---|---|---|
| With the patch, records | **0 of 29**; the same with GARAGE's pilot | 0 |
| With the patch, no records | 29 of 29 | 0 |
| An older application (the base), records | 29 of 29 | 0 |

**An older application** opens a file with the entry with no warning, bakes it (`first.json`, 187 s) and saves it without the entry; the tables it saved are current on Y.

**Breaks**, sixteen of mine, one at a time, on FP's cases. Ten fail, a save that keeps a record for a table the build no longer holds among them (`KeptTableTest.cpp:217`, the new case). Six pass:

| The break | |
|---|---|
| Any table's record serves for any table | The patch does not do this; **no case holds it**. Asked of FP |
| The Auto switch left out of `knockLimitCurrent`, or of `intakeCamCurrent` (two breaks) | **No case holds it**, nor any of the 22 default bake cases. There before this patch |
| Of two records with one key: the oldest saved; a newer one does not take the place of an older | LOW: `Build.h` says the newest is saved; no case holds it. The wrong way reads stale, never wrongly current |
| The record handed back with its key at 0 | Changes nothing |

**LOW, by design.** A Build that holds records of one table for two programs saves only the newest. Kept for Y, then a file of the same table kept for Z read: current on Y in memory, stale when saved and
opened again on Y.

**The tiers:** the whole default tier 1036 of 1036. The `asan` preset 484 of 484; the host's cases under asan too, the three here included (its simulator's others not). The preset does not build
the application, so `GarageLoadTest.cpp` has not run under asan. No build warning; lint ok (727 sources). Not run: nightly, tsan, macOS, Windows.

**Not this patch's: the status that never settles.** Opening a build whose tables are current, soon after the start, leaves the frame waiting on "the dyno's prediction of the last change" for as long as I
watched (a minute on the base; 8 minutes with the patch). The base does the same with a shipped build on its own simulator. READ, not shown: `AppFrame::tick` takes the document's revision when the
prediction begins; one asked again while the first still runs never shows an idle frame between, so the old revision is kept. A stale build hides it, since its bake asks for another prediction.

# FP's `fp-settled-v2.patch` (5933b166): GO (24 Dec, 00:53 UTC)

*On 73036822. MEASURED through the application's own frame at 16 ms a frame, unless marked. "Early": it said Settled, and within 40 frames the curve changed or it worked again.*

| | The old code | The first filing (9c4c200e) | This one |
|---|---|---|---|
| Opened 1 and 5 s after the start | stuck 12 of 12 (6 builds) | not finished; none stuck in 49 | 60 of 60 settle (30 builds) |
| Opened 15 s after | 6 of 6 settle, 4 early | | 30 of 30 settle |
| Two edits 2 s apart | stuck on both diesels | settle on 4 builds | settle on 5 builds |
| Settled in the runs of edits | 28 times, 9 early | 62 times, **22 early** | 65 times, **0 early** |
| Early in the 90 openings | | | **0** |

- **The first filing's fault:** the coarse curve counted as current, so the frame said Settled while the refined one was made and not yet taken. FP took the cure (`refined_`) and wrote the case.
- **Who read what the frame stamped (READ):** only `waitingOn()`, and through it the status line and `get_status`. The ribbon, DYNO and GARAGE's card ask `busy()` or `predictedFor()`, unchanged.
- **Breaks, five:** the request's own hash (`DynoBeforeTests.cpp:86, 90`), the first filing (`:86, 88`), the build last seen, the last request's (`shell.app.settled`, both). The fifth passes: no dyno made yet read as
  current. READ, harmless: until it is made the frame has its compile to wait on or its error to say.
- **Tier** 1038 of 1038. **`asan`** 485 of 485, and under it `shell.app.settled` and GARAGE's two entries. (The preset's folder can build them: target `tee-shell-app-tests`. With `TEE_BUILD_APP` on it stops in bgfx's shader
  compiler, a stack read past its end in `fcpp/cpp5.c:310`: a third party's tool, not ours.)

# The round of 24 December: nine of FP's and two of H2's, all GO (04:48 UTC)

*On cc7314d7, with FP's eleven in FP's order, then H2's two: one tree. `fp-settled-v2` has its own section above; `fp-stamps-tables` and `fp-stamps-one-run` are VER-E's. MEASURED unless marked.*

| Patch | sha256 | Verdict | The fault on the old code, by me |
|---|---|---|---|
| `fp-document-file` (row 7; Open, Undo, Save) | 2f40080e | **GO** | Made: below |
| `fp-stamps-recorder` (row 11) | 5099e147 | **GO** | Made 3 of 3: `push()` stalled 60 ms in its copy by a page that answers late, the block heads the next file |
| `fp-stamps-given-up` (row 3) | 32c8f022 | **GO**, C reads it too | Its case is red on the old code |
| `fp-stamps-run-fails-v2` | ad1fe8ba | **GO** | Its case is red with the mend out |
| `fp-stamps-asked-v2` (rows 4 to 6) | 292b2256 | **GO**, with VER-E | Its cases are red with the mend out |
| `fp-stamps-errors-v3` (row 10) | 5d3ff62c | **GO**, C reads it too | Its cases are red with the mend out |
| `fp-stamps-card-curve` (row 8) | 6ee206b7 | **GO** | The same |
| `fp-stamps-quality` (row 9) | c005aa0b | **GO** | The same |
| `fp-stamps-assistant` | 11ba978e | **GO** | Red by the hash, and with no look at all |
| `h2-stall` | 1e6b3434 | **GO, with `h2-dyno-hold` in the same step** | Its cases are red with parts of the mend out |
| `h2-dyno-hold` | 9a9b5178 | **GO** | The same |

**Runs.** The thirteen: tier 1067 of 1067, no build warning, lint ok (739 sources). `asan`: the preset 494 of 494; the application's shell entries 118 of 118 (8 of them after building `tee-headless` there); 19 of the host's. `errors-v3` (its test's tries
alone changed) and `assistant` came after: their cases, the assistant's four entries in dev and under `asan`. Not run: the whole tier with those two (FP: 1077 of 1077), nightly, macOS, Windows, a real window.

**After it (05:09 UTC), GO both:** `fp-stamps-recorder-v2` (412626ca) in place of 5099e147, and `fp-stamps-after-ver-s-v2` (a120393e), last of the stack. Together they are the tree above and four things more: writing into the recorder's ring is
`Block`'s alone; a case that holds `push()` itself on a page that answers late; X, B, X; two checks on GARAGE's question. That tree without the new case: tier 1067 of 1067, no warning, lint ok; 4000 more sequences of 60 steps, none broken. The new case alone: 20 of 20
as filed, red with `Block` not raising its flag and with `stop()` not waiting (`RecorderTest.cpp:224` to `226`), clean under the address and the thread sanitizer. Of the breaks below, `push()` and GARAGE's two are held now.

## A document and its file

Random sequences over `BuildFile` and `Build` with the real simulator's fields: open, edit, undo, redo, save, save as, save as named later, new, gestures ended or abandoned with loads inside, the bake's write, a rename. Two rules after each step: a
document that reads clean holds what its file holds; a plain save never puts one engine over another's file.

| | Sequences | Broken |
|---|---|---|
| The old code | 300 of 40 steps | **64: one engine saved over another's file** (the shortest: open, undo, save) |
| With the patch | 300 of 40 steps, 8000 of 60 | **0** |

By hand on the old code: Save as for A, B opened meanwhile: the file has B. On the first mend (`fp-stamps-save-as`, withdrawn): byte for byte A, but named over B's own file it left B reading clean. FP's rule now: the file is A's, B has none and is unsaved.
**LOW, READ:** X opened, then B, then X again: the second X is not a reading of the first (`open` looks at the document just before), so after a save of it the first, undone to, has no file and Save asks. Nothing is lost.

## The recorder

- With the patch the late block is in its own file, 3 of 3, and `stop()` waits it out (60 ms). 400 takes against a thread that never rests: no sample of another take.
- **Threads:** its own three cases under the thread sanitizer, 3 runs, no race; my 200 takes the same.
- **What the audio thread may now do that it could not (READ):** two stores and a load more a block. No wait, lock or allocation. The wait is `stop()`'s, on the interface's thread; it has no limit, so a block that never ended would hold it.
  Only `push()` makes one, and it ends with the copy.

## H2's question: can a live engine be taken for a stalled one?

84 whole builds (72 ran) through starts, blips, the dyno, a lugged drive, the bench, a fault and a restart: none that could turn by itself stood under 2 rad/s in state 2. 63 stood for about 1 s and turned again, each held at 0 by the engine dyno. Hence the two together:
`h2-dyno-hold` never asks for 0.

## Breaks: 58, one at a time; 45 fail a case

The thirteen that pass:

| The break | |
|---|---|
| **The recorder's `push()` without its `Block`** | **Row 11's fault back, and no case sees it:** the case makes a `Block` itself. Asked of FP, by a page that answers late (no sleep in the recorder) |
| The bake's stage, or its plan, said after it is given up | FP names both: nothing can read them once the state is Current |
| GARAGE loads the card chosen now, not the one asked about; the words after a refusal left empty | LOW. The dialog holds the keys while it is open |
| The dyno's runner kept after a failure; its error kept at Stop; the page's own forgetting | READ: a new start clears each |
| Two loads in one gesture keep the second's document | READ: undo swaps both back, to the same end |
| The bake's mark taken from the document looked at last | READ: every frame looks before a bake writes |
| The speed held by DYNO dropped in `ControlsBox` | The simulator's player does not use it (READ) |
| The starter's time, or the spent press's, left at a stall | READ: the first is 0 by then; the second needs a stall and a release within 0.15 s of the press |

**Is it a hole that row 3's case does not run on Windows?** No (JUDGEMENT): the mend is one lock and one flag in plain C++, the same everywhere; only the pipe that holds the worker still is missing there. Linux and macOS both build it.

## fp-load-warnings-v6 and fp-status (24 December, 08:29 UTC): GO, GO

**`fp-load-warnings-v6`** (08e938c1; all but `ui/`, which VER-E reads): **GO.** Linux.

- MEASURED, on the fifteen of `fp-stamps.md` and v6: no warnings, lint ok; default tier 1073 of 1073; `asan` 494 of 494, and the application's shell entries under asan 115 of 115.
- MEASURED, my own tests: 12,000 odd values in files, none changed without being said; 3,000 random sequences of edits, undos, loads and saves (9,697 saves looked at), Save asked exactly when a value would be lost.
- My three findings in v2 and v3 are mended: a table's word among its points dropped in silence; a line left spent after undo; Save asking about the person's own value after edit, undo, the same file again, redo.
- Breaks: 30, 25 caught. Not caught: m12 (Save asks about a part's lines) and m14 (the chooser asks from the old list), in the application's entries as well; m17 (a preset's lines not said), m19 (the assistant gives every load's lines), m21 (a build loaded by other hands taken as read), whose run on the application's entries had not ended at this writing.
- READ, low: a table whose version in the file was malformed loses its line when a bake writes the table.

**`fp-status`** (d8ac50c8): **GO.** Linux.

- MEASURED: no warnings, lint ok; `shell.window.faulted` 4 of 4; headless 12 of 12; window entries 18 of 18 (one was red first on a stale binary of my own break, and passes rebuilt).
- The whole tier on this patch alone was not run by me; it is run on the whole stack up to `fp-fault-stop`.
- Breaks: 5, 2 caught. The one worth a case: a real stop ("a fresh instance failed too") not said to the person. The others: a bounds check's restart said as a stop (development builds only), and a stop read once and never cleared.

## fp-fault-stop, fp-stop-words, b-quality-reason and n1-remake-carry (24 December, from 08:59 UTC)

**`fp-fault-stop`** (3daab93a, over C's bcfc9ebd; my part: `SimAdapter`, `app/`, the assistant's engine tool and `get_status`): **GO WITH** the count of faults in place of the clock, before landing. Linux.

- MEASURED, the fault: no audio block for 2.5 or 4 s after the assistant's press, the cause already put right: the answer says the faults stopped the engine again, with no new stop. At 0, 1 and 1.9 s it is right. (Found by reading; FP and A take the cure in.)
- MEASURED, right as filed: a fault 0.2, 0.7, 1.5 and 2.2 s after the press is said within a tenth of a second; 30 random sequences, 750 looks, 196 calls, 135 stops, none wrong. Nine of nine of its entries that I ran.

**`a-fault-stop-bound`** (d8bd3abb): **GO** (10:36 UTC), and with it `fp-fault-stop`'s condition is met. Linux.

- MEASURED: no audio for 2.5 and 4 s after the press now reads "did not start within 10 s"; a real fault after the press is still said within a tenth of a second.
- MEASURED: 40 random sequences of the refusal (the build made faulty and put right, the owner's START, the assistant's start and stop, silent and uneven audio): 1000 looks, 370 calls, 156 stops, 58 refusals, none wrong. The application's shell entries, the two window cases for faults and `ui.frames.checked`: 31 of 31, with `b-quality-reason-v4` on as well.
- READ, low, for after landing: `faultsOf()` gives 0 when the telemetry read fails; at the press that arms the refusal for no cause. An edit or the owner's START clears it.

**`fp-stop-words`** (bf0f2de6) and **`fp-draw-checked`** (987be65a): **GO, GO.** MEASURED: the whole default tier on FP's stack through `fp-stop-words`, C's restart policy in it, 1098 of 1099. The one red, `ui.frames.checked`, passes by itself with `fp-draw-checked` on; the tier was not run again with it.

**`b-quality-reason-v3`** (404154db): **GO** (09:57 UTC). MEASURED over FP's stack through `fp-draw-checked`: the application's shell entries 27 of 27; and a run of the words through an edit that overtakes QUALITY's bake, a second QUALITY change during the first's, QUALITY during an edit's bake, there and back, and an edit taken back: right at each step. READ only: a compile at the same quality, a bake that fails. **v4** (9959adb7) mends its place in a test list so that it applies over `a-fault-stop-bound`; its application code is v3's: **GO** in its place.

**`fp-followup`** (7c615d1c): READ. Its cases match my breaks m12, m14 and m21 of `fp-load-warnings`; m19 has nothing to stop today. m17 is caught by the application's entries.

**`n1-remake-carry`** (2056b02e, the first form; refiled, see the next section). MEASURED:

- its cases pass on it and fail on the tip; 0 of 306 hashes move;
- a pure remake on the dyno at 3500 rpm (`first`, the hot-vee): plenum within 1 %, loudness 0.94 to 1.11 from about 0.14 s on, where the tip ran 0.62 to 2.02; the price is a deeper quiet of some 0.1 s;
- the sharpest corner 20 to 500 ms after a switch, against the engine's own: `first` at idle 2.0 (tip 19.0), the big block 4.7 (17.0), the roadster 1.3 (9.5), the V10 0.9 (3.4);
- 14 breaks, 3 caught by its cases (the cylinders made new, the runners not filled, the exhaust cleared).
- the uncaught ones: spark and burn not put back, walls made afresh, the return at 80 ms, and the conditions on walls, books, notes, firing angle, fuel, the valves' memo, topology and the exhaust's signature. N1 refiles with cases for those that matter; the verdict is on that;
- the whole default tier 1054 of 1055. The red is `host.sim.bakes`, and it is **this patch's**: the same binary passes on the tip's `sim/` and fails on the carry's (`EngineTest.cpp:1422`, five cases), since the shipped tables' keys go stale. The landing needs P's re-bake; whether it comes out keys-only is for that run to say.

## The round after (24 December, from 11:03 UTC; pushed as the figures come)

**`fp-followup`** (7c615d1c) and **`fp-true-stop`** (17e957cd): **GO, GO.** MEASURED, Linux, over the application's round: the whole default tier 1099 of 1099.

- Found beside `fp-true-stop`, low, a build with `--checks` only: after a true stop `get_status` says "running" at the last speed, the assistant's start says "already running", its stop fails after 10 s. The lead gave it to C: the host publishes an engine at rest when it has no instance.

**`a-fault-stop-cases-v2`** (785ead3e): READ, it cures my LOW and FP's by one read. MEASURED: a read that never succeeds ends in 10.0 s with "could not be read", nothing pressed then or after; the owner's START while the call waits ends it at once; the seam is called by the test file only. **GO** (12:52 UTC): 30 random sequences, one read in three failing in most of them, 274 calls, 32 refusals, none wrong. Asked for, no condition: a case for the "could not be read" answer.

**A race in `tests/shell/app/FaultStopTest.cpp`** (told to the lead, FP and A at 12:20 UTC): every case deletes and copies one folder, `out/shell/fault-stop-sim`, and from `a-fault-stop-bound` on the cases fall in two entries that ctest runs side by side (`shell.app.cases.4` and `.5`). MEASURED: two cases started together by hand, 3 rounds of 3 red ("cannot copy: File exists", "file not found"). In the entries' own timing seldom: no whole tier met it by itself. The lead ruled the mend into the application's round.

**`fp-case-folders`** (1382431c), the mend, the case's own name in each folder: **CONFIRMED, GO.** MEASURED over `a-fault-stop-bound` with `b-quality-reason-v4`: four of the cases at one moment, ten rounds, 0 red of 40, alone in the folder; the five entries side by side, green 3 of 3; the nightly bake case beside two default ones, four rounds, 0 red of 12, each with its own file. READ: no two names give one folder at 80 characters.

**`fp-true-stop-v2`** (2587d3b9): v1's GO carries: the same but for the folder's line in the case. It applies with `fp-followup` and `a-fault-stop-cases-v2` over the round.

**`n1-remake-carry` refiled** (5b120ecb; sim 450981ca with `s1-guard-bounds` and `s1-cam-events` under it): **GO WITH P's re-bake in its window** (24 December, after 12:23 UTC). The case for the exhaust's store, below, is asked for and is no condition.

- MEASURED: the whole default tier 1056 of 1057; the one red is `host.sim.bakes`, five cases at `EngineTest.cpp:1422`, the shipped tables' keys, as on the first form.
- MEASURED: its cases pass, the nightly quiet too, and fail without the carry; 0 of 306 hashes move.
- 7 of my 14 breaks caught (3 before): the cylinders made new, the runners not filled, spark and burn, the walls' condition, the walls made afresh, the firing angle, the fuel.
- One is lost: the exhaust cleared at each remake passes the cases on this stack. The store matters: a pure remake on the dyno at 3500 rpm without it swings the plenum 0.92 to 1.08 of the engine left alone, with it 0.99 to 1.01. A case on `intk.pPlenum` within 0.96 to 1.04 over the 0.3 s after would hold it. N1 writes it.

**`a-fault-stop-unread`** (2247ea98, over `a-fault-stop-cases-v2`): **GO** (24 December, after 13:26 UTC), for the round after: the case asked for above. MEASURED, Linux, over the round with `fp-followup`, `fp-true-stop-v2` and `a-fault-stop-cases-v2`: the application's entries, the window's fault cases, `ui.frames.checked` and lint 33 of 33; red with the limit's answer taken out of `Tools.cpp`. Remark: `shell.app.cases.5` takes 133 s by itself here, where the list's note aims at some 60; more shards than five would spread the fault-stop cases.

**`a-fault-stop-unread-v2`** (26fb035a), in place of the first form: **GO** (13:45 UTC). The case is nightly now; its checks are the same, line by line. MEASURED: green in `shell.app.cases.nightly` (6 cases), red on the same six checks with the limit's answer taken out; the five default entries and `shell.app.entries` 6 of 6. `shell.app.cases.5` takes 102 s without it.

**`n1-remake-carry`, the third form** (790a7a48; sim 450981ca unchanged, one case added): **GO WITH P's re-bake in its window** (14:54 UTC), in place of 5b120ecb. MEASURED, Linux: the case for the exhaust's store is green (the plenum 0.967 to 1.039 of the engine left alone at the furthest) and red with the exhaust cleared at each remake (0.895 to 1.092); 8 of my 14 breaks caught; the whole default tier 1057 of 1058, the one red `host.sim.bakes` by the shipped tables' keys.

**`a-fault-stop-cases-v3`** (f0349605) and **`a-fault-stop-unread-v3`** (be5c6be7), in place of their v2: **GO, GO** (15:07 UTC). One case changed, shorter; the program is v2's to the byte. MEASURED, Linux: each of its two branches red with its own break (a failed read not waited for; a copy behind not waited for); 20.5 s alone; green 3 of 3 with sixteen busy loops on 4 cores; the application's entries 7 of 7, the nightly one among them.

## b-simulator-changed (24 December, from 20:36 UTC): the first form NO, its cure measured

Linux, on the lead's stack made here: the 42 (the four trees equal to the lead's), the nine after it, then B's.

**The first form** (b46637a4): **NO.** Every program after the first was taken for a changed simulator, a QUALITY's too, and an edit's bake that a QUALITY change interrupts (or an edit made while the quality compiles) then said "restarted: the simulator changed" from its rest on, to the assistant as well. MEASURED on `twin-cam-roadster-18`; on `turbo-six-mild` only for an edit in the very frame of the switch, since it bakes faster than the quality compiles. The whole default tier on it: 1114 passed, 0 failed, 0 skipped of 1114: no case met it.

**The cure**, one line, taken by B: `byNewProgram_ = made_ != nullptr && (now->bakeHash() != made_->bakeHash() || byNewProgram_)`. MEASURED here over the first form, twelve runs of the words: named in the three where `sim/` really changed (alone, with an edit waiting, and with its bake interrupted by a QUALITY change), in none of the nine others; an edit over a changed simulator's bake is said by its own field. The verdict is on B's refile.

**The second form, before its filing** (B's wip, 0149a6de; 23:34 UTC): nothing against it; the GO goes with the filed one if its `app/` files are the same. The reason is now carried across a QUALITY change and never changed. MEASURED over the stack with `c-economy-keys` df780aca: fifteen runs of the words, right in all (the simulator named in the five where `sim/` changed, in none of the other ten); B's two cases green, 72 assertions, and red with each of the rule's three parts undone; the application's cases entries and `shell.app.entries` 9 of 9. Remark: both cases stand in the last shard, `shell.app.cases.8`, 138 s here. Not run: the whole tier on it.

**`b-simulator-changed-v2` as filed** (b68f920c, 30 December, 16:03 UTC): **GO.** Linux, over 2ad8e81, `c-economy-keys-classes-v2` 37a1ee07, the six, `fp-preparing`, `fp-text-past-v2`, `fp-gears-chart`. MEASURED: its `app/` lines are the wip's; the whole default tier 1118 passed, 0 failed, 0 skipped of 1118; my fifteen runs of the words right in all; B's five cases, day and nightly, green, and red with each of four breaks (the reason not carried; every program taken for a new simulator; never the simulator; the reason never cleared); `shell.app.quality.1` and `.2` 25 and 30 s. By day no case catches a QUALITY change blamed on the simulator: the nightly does, by the lead's ruling.

**`b-headless-not-lowered-v3`** (8bd3e6a0): **GO** (30 December, 16:54 UTC), over FP's five and `b-simulator-changed-v2`.

- MEASURED by real bakes through the panel, the lowered threads counted: none with no audio; with a device the bake's, its two workers at FULL, its compile at ECONOMY.
- v1's case (d86f6f7c) stayed green with the option never handed to the bake, and with `tee-headless` not saying it has no audio. v3's makes a real bake each way and is red for both, and for never lowered.
- READ: with `--no-audio` no device can be opened later; a window whose device fails to open stays lowered. Not measured: the frame of a window run with `--no-audio`, whose bake is no longer below it.

**`b-bake-waits-by-progress-v2`** (a723d38b): **GO** (16:54 UTC). MEASURED: a real bake held dead turns `shell.app.undo` red after 311 s and its phase is said (v1 did not say it); one that counts without end is red at 313 s, since past its total the words lose their count. A bake begun again and again has only ctest's 600 s over it.

The whole default tier on the head of both: 1119 passed, 0 failed, 0 skipped of 1119 (17:26 UTC). Not run: the nightly tier but for B's three cases, asan, macOS, Windows.

**`k-app-cases-shards`** (7e4fa9d6, K's; 30 December, 17:50 UTC): **GO.** READ: one number, five shards to eight, and its comment. MEASURED, Linux, on the head of B's three: `shell.app.entries` finds 94 cases, each in one of 33 entries; the slowest of the eight 53 s in the whole tier.

## The supercharged V8 at 5900 rpm: the limiter, not a fault (30 December, 19:46 UTC)

The lead's question, on P's count of one faulted point in the bake's printouts. Linux; b8aa4a4's `sim/` and `content/`; `archetypes/supercharged-v8-62.json`.

- **In the application: no fault.** MEASURED through its loader and `SimHost` with the restart policy (the host's code from my B stack), warm start, heat free, opened fresh, no seed, 48 kHz: the engine dyno at full pedal, 20 s each at 5500, 5700, 5900 and 6100 rpm, at FULL and ECONOMY, and 120 s at 5900; two pulls through the gears at each quality, on the limiter in gears 1 to 5 (sixth stood at 4590 rpm). FLAG_FAULT 0, guard 0, restarts 0. The coolant went from 368.5 to its ceiling of 420 K within 8 s.
- **P's point is `limited`.** MEASURED in the predictor: 5900 rpm, 1.73 atm, 710.3 N m, valid, `limited` (FLAG_LIMITER), the curve's faults 0. A faulted point's torque is NaN.
- **Why there:** the only Soft limiter of the 31 archetypes; its band is 300 rpm and begins at 6200 - 300 = 5900, the bake's top speed (the redline less 300). At 5850 and 5880 rpm the point is not limited; at 5900 and 5950 it is. `Bake.cpp`'s `cellOf` takes limited and faulted points alike as missing, so the table's top row is extrapolated. `parts/tunes/supercharged-v8-62` has the same limiter.
- JUDGEMENT, a cure: the bake's top speed under a soft limiter's band. Not run: other draws of the engine, 96 kHz, macOS, Windows.

## The tables' window: which patch changes the turbo rows (30 December, 21:40 UTC)

The lead's question, on N4's two rows. MEASURED, Linux: b8aa4a4 and the 23 legs of `probes/p-window-push-order.txt`, one after another; 90 s at full pedal on the engine dyno, the last 20 read; opened fresh, no seed; N4's heat settles in every run. "Back" is the share of the turbo's flow readings under zero. Legs taken on main's tables: the legs that change `content/` leave these two builds alone.

**Both rows' back-flow is `s1-cam-events` (b80186d3), leg 2, in one step, by its code alone.**

`archetypes/straight-six-twin-turbo-30`, 1800 rpm, heat held:

| Build | N m | kPa | Back |
|---|---|---|---|
| main | 470.7 | 61 | 32.4 % |
| main's code, P's bake | 471.1 | 62 | 32.4 % |
| main + leg 2 | 560.3 | 100 | 0 |
| every later leg that changes `sim/` | 560.1 to 560.7 | 100 | 0 |
| the 23, P's bake | 560.4 | 100 | 0 |
| main's code, the inlet cam's map flat at 65 degrees | 560.7 | 100 | 0 |

The pedal at three other moments, and the row come down to from 3000 rpm: main 469.7 to 477.9 N m and 32.0 to 32.5 %, leg 2 560.3 to 560.6 and 0. Heat free: main 469.5 and 32.4 %, the 23 562.3 and 0. The last row of the table says how: with the cam standing still main is right too. READ: main can miss a valve's closing when its cam moves over it, which is what leg 2 mends.

`archetypes/twin-turbo-hot-vee-v8-40`, 3000 rpm, the pedal at five moments:

| Build | Heat | N m | Back | Coolant |
|---|---|---|---|---|
| main | free | 691.2 to 697.5 | 4.4 to 22.8 % | 420 K |
| main | held | 728.1 to 738.5 | 0 to 4.7 % | 368 K |
| main + leg 2 | free | 702.0 to 702.2 | 0 | 420 K |
| main + `heat-coolant` (755552d3) alone | free | 733.2 to 739.2 | 0 to 2.1 % | 367 K |
| legs 1 to 8 (one moment) | free | 739.5 | 0 | 367 K |
| the 23 (two moments) | free | 738.8, 739.1 | 0 | 367 K |
| the 23, P's bake (two moments) | free | 725.6 | 0 | 367 K |

So `heat-coolant` brings this row's torque (702 to 739) and makes the flutter rarer, but does not end it by itself. P's bake takes 1.8 % off again, with the knock retard gone from 14.8 degrees to 0.

- My first word to the lead and VER-E, that the hot vee pointed to `heat-coolant`, was wrong: it stood on one run of main with the heat held, which showed no flutter. Three of its other four moments show 0.7 to 4.7 %.
- Not run: other rows and builds, 96 kHz, macOS, Windows; the hot vee at every leg with its heat free (legs 2, 3, 8, 19, 20 and the end were).

## N4's three diesel patches: the second hand's measure (30 December, 21:48 UTC)

The lead's question. MEASURED, Linux, 48 kHz: b8aa4a4 with the window's 23 (`sim` 42261eba) against the same with `n4-surge-margin` 2991773a, `n4-diesel-peak` 0743e562, `n4-vanes-loop-2` 78d6a151 by plain `git am` (`sim` c5be97f7). The application's loader and `SimHost`, opened fresh, no seed; the engine dyno at full pedal 90 s, the last 20 read; N4's heat settles; heat held at 368 K. Two moments of the pedal where two figures stand. N m; kPa; the share of the turbo's flow readings under zero. The verdict on the code is VER-F's.

| Build, rpm | The 23 | With the three |
|---|---|---|
| `archetypes/diesel-20-common-rail` 1500 | 211; 64; 44 % | 230, 231; 79; 35 % |
| 1750 | 248; 88; 37 % | 313; 133; 8 % |
| 1800 | 254; 91; 37 % | 320; 140; 0 |
| 1800, heat free | 254; 91; 38 % | 320; 140; 0 |
| 2000 | 309, 310; 135; 15 % | 320; 140; 0 |
| 2500 | 320; 140; 0 | 320; 140; 0 |
| 3000 | 320; 140; 0 | 320; 140; 0 |
| `archetypes/pickup-diesel-67-inline-six` 1000 | 667, 674; 54, 55; 46 % | 690, 692; 59; 46 % |
| 1300 | 870; 90; 39 % | 907; 99; 38 % |
| 1700 | 997; 189; 0 | 997; 197; 0 |
| `archetypes/tractor-15-inline-six` 900 | 2403, 2404; 165; 13 % | 2406; 196, 198; 5 % |
| 1900 | 2386, 2387; 227; 0 | 2416, 2417; 207; 0 |

**Against N4's:** every torque within 1.2 %, every back-flow within a point or two. Over 2 % only the pickup's boost at 1000 rpm, 53.6 to 59.4 kPa to N4's 55 and 60.

**What a person feels:** the 2.0 at a held 1800 rpm, from 80 N m, floored; heat free; three moments, within 7 N m of each other. The mean over the second that ends there:

| After | The 23 | With the three |
|---|---|---|
| 2 s | 201 to 208 N m | 214, 215 |
| 5 s | 259, 260; the flutter begins | 296 to 298 |
| 10 s | 245, 246; 35 % back | 318, 319; none |
| 30 s | 247, 248; 36 % back | 319, 320; none |

On the 23 it peaks near 265 N m at 4 s and falls as the flutter sets in; with the three it never falls and its full 140 kPa stands at 9 to 10 s.

**The flutter stops in the sound too** (MEASURED on the rendered sound, 10 to 30 s after the pedal; I have no ears): on the 23 its loudness swings at 12.0 a second by 29 % and the loud moments stand 11 to 12 dB over the soft; with the three the swing there is under 1 % and the span 2 dB, at the same level.

Not run: other builds, the car on the road, Economy, 96 kHz, macOS, Windows.

## X's judge over copies, `x-judge-copies` (c7ffd203): not GO as filed (30 December, 23:56 UTC)

The lead's five questions. Linux; X's base: b8aa4a4, `c-economy-keys-classes-v2` 37a1ee07, `c-prepare-lock-v2`, `c-after-first-v2` 81c64539; `sim` 45adf5c7. MEASURED unless marked. The row broken by hand: `engine.wallHeat+ecu.model+voices.model` / v8 / pull, its reference's bounds scaled by me.

**1. To mend before it lands: a row over its bound can pass.** In `judgeCopies` each clicked event reads its median's interval at the 4th and 12th places, right for 15 copies. If an earlier event has already taken the row to 40, those places are its low end, and the event passes as "under". Four runs, at 0.53, 0.57, 0.59 and 0.63 of the bounds: 13 events passed so that should not have. By the 14th and 27th of 40, two are red and eleven NEAR:

| Scale, event | Judge's interval | Median | 14th to 27th of 40 | By the rule |
|---|---|---|---|---|
| 0.53, cut | 0.94 to 1.00, "under" | 1.099 | 1.028 to 1.137 | red |
| 0.57, start | 0.89 to 1.00, "under" | 1.077 | 1.031 to 1.114 | red |

Unscaled it shows in `flip car.model` / turbo-six: "median 0.91, its interval 0.72 to 0.81". The mend: the places by the count of copies. X's night can be read again from its kept figures. READ, the same kind: a bimodal record's "4 of 15" counts over 40 when another event took them there.

**2. Can follow:**

- A fault in any copy but the first is silent: a peak five times full scale, then a NaN, in copy +0.03: the row ok, nothing printed.
- Copies that are all copy 0 go unnoticed: "interval 1.20 to 1.20" for an event whose true median is 0.50. With the seed taken out of the nightly's own row all 30 day cases stay green.
- The cold reference plays all its copies but the first at +20 C, its rows at -20 C (older than this patch): coolant at 5 s 295 K and 257 K. Whole-run bound: v8 3.05, with all at -20 C 2.70; turbo-six 3.10 and 3.11.
- A references folder that cannot be written: the lock waits for ever (asleep at 60 s; the same day case takes 12 s with the store off).

**What holds:**

- A copy is the same engine: v8 and turbo-six, copies +1, -14 and +35 have copy 0's biases to five decimals at the run's end and other samples; copy 0 twice is the same to the bit; an engine off the line has other biases.
- A flip redraws the biases (four switches tried), and the flip rows that took copies say so.
- The second line is never red: its engines given five times full scale, then NaN: green, and printed.
- The bound halved: red. A click planted in the sound: red at 0.6 of full scale, not found at 0.3 at that loud moment. A pipe of another length: green, and rightly, since the judge reads clicks against the firing and not the tone.
- The day cases by ctest, one at a time: 64, 74 and 40 s; no case over 30 s. The new ones are about 24 s of it.

Not run: X's night, the bimodal record's break, asan, macOS, Windows.

**The mend tried, and the blind band** (31 December, 00:13 UTC).

- MEASURED: with the places taken by the count (14th and 27th once there are 40), the eleven wrong passes at 0.53, 0.57 and 0.59 come out by the rule: two red, nine NEAR; events truly under still pass. 0.63 not repeated. X has the same mend in d5ec2c78, not yet refiled; the fault in another copy and the copies all copy 0 go into the refile by the lead's ruling, the cold reference and the folder follow as cards.
- **The click the judge misses** (the lead's question). A click of 2 ms planted in every copy of the row above, as a share of full scale; the engine's own peak there is 0.84 to 0.86:

| Moment | Passed up to | Then |
|---|---|---|
| idle, 2.8 s | 0.2 | red at 0.3 |
| full pedal, 9.5 s | 0.4 | red at 0.5 |
| full pedal, 7.6 s | 0.4 | NEAR at 0.5, red at 0.6 |

  (At 0.3 to 0.4 and over, at full pedal, the peak check is red by itself, the sum passing full scale; "passed" above is the click check alone.)
- **Is it heard?** MEASURED against the engine's own level in 5 ms, in four bands from 100 Hz to 12 kHz: at full pedal a click of 0.3 lies 5 to 13 dB under the engine's median in every band, 0.4 lies 2.5 dB higher. At idle 0.3 stands 5 dB over the median at 500 to 2000 Hz and 3 to 5 dB under it in the others; 0.2 stands some 1 dB over there. JUDGEMENT: at full pedal the missed ones are covered by the engine; at idle one just under 0.3 may be heard, so that is the band to state. Nobody has listened.

### v4 as filed (35986ce1): GO (31 December, 06:04 UTC)

Linux. v1 and v2 are superseded; what they lacked is in the sections above. MEASURED unless marked.

- **The live breaks on v4**, on X's base: all 13 wrong passes of v1 come out by the rule (two red, eleven NEAR); copies all copy 0: red; five times full scale, or a NaN, in copy 4 alone: red, the copy named; a NaN in the engines off the line: red (the lead's ruling); five times full scale there: green, a figure.
- **The rules taken out of the judge itself, one at a time:** each turns a case red. The interval's is a case of the night (40 copies); by day its rule is held in its function alone.
- **The clip check fires for real:** with the simulator's own limiter broken and its sound doubled, `HostStats::clippedBlocks` reads 789 and the v8's day case is red.
- **On the round's simulator** (1d41b0ad with `heat-ref-staged`, C's three and v4; `sim` 4426ef63): it applies plain; the day cases 71, 85 and 43 s, green; rows with a record played there: X-092's three rows held, X-094's dual with `car.model` and X-095's tractor held, the flips of `boost`, `exhaust` and `car.model` green.
- **Its green night is not of that simulator.** X's 141 were played on 45adf5c7; the window's simulator is another. One night on the round's tree is owed; not run by me.
- A slip, harmless: in `playTo` the hook and `clipFault` stand twice; with the second pair taken out every case is the same.
- **It meets HEAT's `heat-same-engine-v2` badly:** `Scenario::seed` writes `noise.rs` alone, which there is no longer another engine. HEAT's lint does not look in `host/test/`, and is green with both applied. Whoever lands second writes `line` there.

## The soak's 52 red rows on 1d41b0ad: one of eight grew (31 December, 07:23 UTC)

The lead's question. MEASURED, Linux: the event's excess over its firing periods in 40 draws of the row, before the window (b8aa4a4, `sim` 45adf5c7) and on it (1d41b0ad, 4426ef63), each with its own content; copy 0 the played one, the rest seeded after the first block (the same engine, other moments). The rows are N1's list.

| Row | Event | Median, before to on | 10th to 90th, before | on | Over the soak's bound, of 40 |
|---|---|---|---|---|---|
| 1. flat-plane 3.9 as built, pull | 2-3 | **1.39 to 2.26** | 1.08 to 2.02 | 1.49 to 3.17 | 1, then 25 |
| 2. valve+fuel+ecu, small four, pull | 3-2 | 2.59 to 2.25 | 1.62 to 3.66 | 1.81 to 3.57 | 23, then 16 |
| 3. custom+fuel+ecu, V8, tour | cut | 2.38 to 2.45 | 1.84 to 3.11 | 1.89 to 3.81 | 3, then 5 |
| 4. intake+fuel+ecu, dual, pull | cut | 2.68 to 2.85 | 2.02 to 3.32 | 2.00 to 3.55 | 1, then 23 (the bound fell) |
| 5. custom+boost+car, mild six, tour | lift | 2.62 to 2.60 | 2.18 to 3.13 | 1.92 to 2.99 | |
| 6. wallHeat+boost+fuel, mild six, pull | 2-3 | 2.23 to 2.38 | 1.81 to 2.97 | 1.82 to 2.92 | 13, then 10 |
| 7. boost+exhaust+fuel, mild six, pull | 2-3 | 2.23 to 2.38 | 1.81 to 2.97 | 1.82 to 2.92 | |
| 8. boost+fuel+voices, mild six, pull | 2-3 | 2.24 to 2.38 | 1.83 to 2.96 | 1.83 to 2.99 | |

- **Only the first grew.** The soak reads one draw a row; on a row that naturally sits near its bound that draw is a coin (8 to 58 % of draws over, on rows whose median did not move). A row's own reference judged so: 0 to 2 % by event, 4.5 % at the most.
- **The flat-plane's growth is P's cam map.** Medians: the 23 legs without the bake 1.52; the old code with the bake 2.15; the window's simulator with the old cam and the new knock table 1.47, with the new cam and the old knock table 1.95, with both 2.26. `d-clutch-hold-v2` has no share (2.34 without, 2.26 with, D's closing trial 2.29).
- Not run: rows 9 to 12 and the other 41; nobody has listened here.

**X's judge v4 on this simulator.** It calls the flat-plane's 2-3 NEAR (1.06 of its bound), its 1-2 NEAR (1.08). A click planted in every copy at a shift (v8, `engine.wallHeat+ecu.model+voices.model`, the 3-2): at 1.5 times its bound RED, at 1.1 times NEAR.

**The GO on v4, with its condition:** it judges whether a row is over its bound, by the middle of many draws, and is right to pass rows that one unlucky draw made red. It judges level, not growth: a row that goes from 0.58 to 0.97 of its bound is at most a warning, so its green never means that nothing changed. Each night's row medians are to be compared with the last green night's.

## `c-lobe-mean-v2` (4ba5ff74): GO (31 December, 07:23 UTC)

C's case at `tests/host/EngineTest.cpp` restated over nine speeds, on HEAT's tree and on the window's simulator. MEASURED, Linux: green on both; the control's mean -0.04 % and +0.04 %, the phaser check's -0.11 % and +0.01 %, C's figures. My breaks: the second lobe moved the wrong way, red (the mean +15.6 %); not moved at all, red in both checks; moved nine tenths, red (-2.5 % for 0.77 %).

## HEAT's `heat-same-engine-v2` (d43d7721): GO WITH three things before it lands (31 December, 07:33 UTC)

Linux; 1d41b0ad with `c-after-first-v2`; `sim` 5a3f22bb, tree 5a3308ec. MEASURED by my own probes unless marked.

**To be done before it lands**

1. **Rule 14 reads `host/`, and X's `Scenario::seed` writes `line`.** As filed, with X's judge (35986ce1) in the tree the lint is green and X's five engines off the line have the played engine's cylinders to the last figure; X's own case stays green. HEAT has both mended for the refile; to be read there.
2. **A values bake** of P's, its chain whole (HEAT's own condition).
3. **The nightlies**, not run by anybody yet on this patch.

**What holds**

- Every shipped build that loads, 305, opened as the application does, 4 s with a start and a rev: the same sound to the bit as on 1d41b0ad.
- A seed before the first block never made another engine on 118 of them; on the other 187 `line` with `noise.rs` gives the old seeded engine to the bit, and the five moved cases' builds are among those. `RebuildKindTest`'s own route: 9 of 9. So those cases play what they played, and their breaks with them (READ; the cases were not broken again one by one).
- `line` makes another engine on all 305, `noise.rs` alone on none. After a device opened again every build keeps its cylinders; before, a four, a six or a twelve did not.
- Its cases: red on the old draw, on `line` unseen by `dialsMoved`, and on "start-up's dials" asked by the way the build was reached.
- `lint-air.allow`'s 101325: a good reason. It is compared with the dial and no air is reckoned from it.

**Why the knock tables move.** READ: the predictor writes the build and starts up on it, so it baked fours, sixes and twelves on other cylinders than a person opens; with the patch on the same. MEASURED, the turbo four baked eight times, each simulator with four rod lengths a hundred-thousandth apart: the patch moves 20 to 29 cells of 64, the most 1.8 to 3.8 degrees; **the rod's nudge alone, on one simulator, moves 19 to 33 cells, the most 1.0 to 3.8.** Mean of the four bakes, old to new: +0.09 degrees. So the 3.4 degrees is the bake's own scatter, not the cylinders.

LOW: no case says which engine a fresh build is, but for `first` (C's `AfterFirstTest`): with the pressure term taken out of `spreadSeed` every case stays green. Not run: 96 kHz, macOS, Windows, other builds' bakes.

**The flat-plane's cam row** (the soak's row 1): of P's six changed rows, each set back alone: 7700 rpm back to 25 degrees brings the 2-3's median to 1.58 from 2.26; 5786 back leaves it at 2.47. 3871, 2914, 1957 and 1000 back: 2.02, 2.29, 2.06, 2.15.

## X's cap at 15 copies, ahead of its file: the planted click (31 December, 07:51 UTC)

MEASURED, Linux, 1d41b0ad's simulator: a 2 ms click planted in the sound at the 3-2 shift of v8 / `engine.wallHeat+ecu.model+voices.model` / pull, 80 seeded draws a size; v4's rule on 20,000 resamples of them, the bound held still.

| The row's median, of its bound | 15 copies: red | NEAR | 40 copies: red | NEAR |
|---|---|---|---|---|
| 0.57 (no click) | 0 | 0 | 0 | 0 |
| 1.30 | 38 % | 62 % | 81 % | 19 % |
| 1.50 | 82 % | 18 % | 99.9 % | 0.1 % |
| 1.88 | 99.8 % | 0.2 % | 100 % | 0 |

A click never passes; at 15 copies one of 1.5 times the bound is only NEAR on about one night in five (X's scaled rows said 2.5 %). If the cap is taken, NEARs have to be read each night. One build, one shift, one shape of click.

**A middle way** (07:54 UTC): on to 40 only when undecided at 15 and the median of the 15 is over the bound. MEASURED on the same draws, 40,000 resamples, red at 1.31 / 1.51 / 1.88 of the bound: the cap at 15 37 / 83 / 99.8 %, the middle way 82 / 99.8 / 100 %, v4 83 / 99.9 / 100 %. No click: never red, never NEAR. False reds as v4's. Its price is NEARs on rows under their bound (a row at 0.90: 58 % for v4's 13 %). It is the one to take if the night does not fit at 40.

## `x-combo-lock` (d7cf66eb): GO (31 December, 08:34 UTC)

Over v4, plain `git am`, on the round's tree. MEASURED, Linux, live and not only by its case: a folder that cannot be written: one warning, the case green in 15 s, no wait; the holder killed (`kill -9`) in the middle of its draw: the next run clears its lock and is done in 16 s; four runs at once behind a dead holder's lock: all green, one set kept, no lock left. Its own case green. READ: two waiters may both clear a dead lock and both draw, and one may then take the other's lock away: the same set, drawn twice, never a wrong figure. Not run: macOS, Windows (no set is kept there).

## How a red should be confirmed, and a listed row held (31 December, 08:56 UTC)

The lead's two questions for X's next file. MEASURED by resampling (20,000) the draws of four real rows (v8, flat-plane 2-3, small four and mild six 3-2) and my planted clicks; the bound's scatter is X's figure. One simulator, one shape of click.

**Confirming a red:** redraw the row as well as the reference. False red of an unheld row, %, over the four rows:

| True median, of the bound | v4 | Reference at four times | The same, and 40 fresh row draws pooled to 80 |
|---|---|---|---|
| 0.95 | 0.2 to 0.6 | 0 to 0.3 | 0 to 0.05 |
| 1.00 | 1.9 to 3.9 | 0.2 to 1.3 | 0.1 to 0.4 |
| 1.03 | 3.3 to 14.8 | 1.8 to 5.7 | 0.6 to 5.1 |

The catch of a click does not change (83 % at 1.3 of the bound, 99.3 % at 1.5). A row truly over its bound is the list's to hold, so list from a median of 0.97 up.

**Holding a listed row:** a ceiling a third over its median hides clicks. A held row at 1.05, the click on top, red, %:

| Click, of the bound | Ceiling x 1.33 | x 1.20 | x 1.10 | Tonight's 14th of 40 over the listed night's 27th |
|---|---|---|---|---|
| none | 0 | 0 | 0 to 0.8 | 0.1 to 0.2 |
| 1.3 | 0.5 to 10 | 17 to 49 | 75 to 84 | 64 to 89 |
| 1.5 | 21 to 43 | 65 to 83 | 96 to 98 | 90 to 99 |
| 1.9 | 87 to 92 | 99 | 100 | 100 |

Advice: the listed interval is the ceiling, and it moves only by a word.

## X's two fallbacks, held: the middle way GO, the cap GO WITH (31 December, 09:11 UTC)

Neither is to land unless the night cannot be run as two jobs. Linux, over v4 and the lock, on the round's tree.

- **`x-judge-night-mid`** (9a4693bb): **GO.** MEASURED: its cases green, and red with the median's test taken out and with it turned round; the day cases green. Real clicks planted in the sound, through the judge: none, green at five copies; about 1.3 of the bound, on to 40 copies and red; about 1.5, red at 15. The NEAR line says the median's side.
- **`x-judge-night-15`** (758a9611): **GO WITH** a NEAR read every night, and played to 40 or taken as red when it comes two nights running. MEASURED: its cases and the day cases green. It turns a click of 1.5 times the bound red on about four nights in five. Not broken by hand.
- If runs must be saved, the references halved (with the width's floor at 0.045) cost less than either: the section above.

Not run: a night of either.

## B's `b-full-rate-cards` (5588cbb5): GO WITH one fault mended first (31 December, 10:28 UTC)

Linux, on B's stated base. MEASURED unless marked.

**To mend before it lands: with the ribbon folded, CAR and AIR lose the dyno's curve for good, at FULL as at ECONOMY.** Both read it: CAR's TOP SPEED, AIR's PREDICTED PEAK. The patch asks for the program only with the ribbon open or DYNO or GARAGE shown. `first`, the panel headless, the ribbon folded before the first frame:

| Shown, QUALITY | Before the patch | With it | With the cure below |
|---|---|---|---|
| CAR, FULL | 0.7 s | none in 45 s | 0.7 s |
| CAR, ECONOMY | 0.4 s | none in 45 s | 8.0 s (the full-rate compile) |
| AIR, FULL | not run | none in 45 s | 0.8 s |
| AIR, ECONOMY | not run | not run | 8.0 s |
| DRIVE, ECONOMY | not run | not run | none, as the rule wants |

CAR then says "TOP SPEED - NO PREDICTED POWER YET" (READ) until the ribbon, DYNO or GARAGE is opened.

**A cure that works,** two lines: a program with no rate define is always asked for (nothing compiles), and at ECONOMY CAR and AIR are needs too. B's two day cases stay green on it. Its price is the lead's to weigh: a person who folds at FULL and then takes ECONOMY keeps the full-rate program in memory (64 MB, B's figure). A case for CAR with the ribbon folded should come with it.

**What holds:** B's two day cases, four nightly, QUALITY's five nightly and GARAGE's two: green. **LOW:** (a) the day case holds the curve's figures and its program, not that it stays on the card: with the dyno's curve thrown away and made again at every QUALITY change it is green; GARAGE's nightly watches for that, the DYNO card's does not. (b) READ: `LateDyno::error()` says "the engine is being compiled" while the card is only not wanted. Not run: the whole tier, a window, macOS, Windows.

## X's `x-known-ceiling` (8cee9359): NOT as filed, two faults to mend; the design holds (31 December, 11:56 UTC)

Linux, on the round's tree. The filed patch only: X has mended both faults and the third point, and that refiling is not read yet.

**My line, by my own model: a change of `sim` that moves nothing turns a night red about 1 time in 100.** It takes X's rows (2,062 of v4's old-simulator night) and X's bound scatter; the model is mine: each row's level drawn from what its copies leave open, its shape from the rows with 40 copies, one bound shared by all rows of a build and event. 8,000 to 12,000 nights a figure (sampling error 0.1 to 0.15). A click that an older record covers is not red.

| Every row's width | As filed | Held rows red whatever older record there is | The same, with X's proposed factor for events the steady reference lacks |
|---|---|---|---|
| 0.02, X's scatter | 0.7 % | 1.5 % | 1.7 % |
| 0.02, scatter widened 1.65 times | 1.2 % | 1.7 % | 3.0 % |
| 0.065, X's scatter | 0.8 % | 1.4 % | 1.4 % |
| 0.065, widened | 0.7 % | 1.3 % | 2.0 % |

- "As filed" is low because of fault 1: a held row under an older record cannot be red.
- The 3.0 % is nearly all one row, `flip car.model` on the turbo six at its flip. It assumes that a flip's 20-copy reference scatters twice as much as one of 80, and that every row is at the narrow width.
- About 33 rows are held. v4 bare, in the same model but with older records' clicks counted: 90 to 100 % red.
- The rows' own widths are not in yet: 0.02 and 0.065 are the two ends. Rows that took no copies that night are not in the model. Script: `probes/ver-s-night-model/night.py`.

**The planted click through a held row, by the judge itself.** MEASURED, one run each: `valve+fuel+ecu`, small four, pull, shift 3-2, listed 27th 2.617.

| Planted | Its 14th of 40 | Its median, of its bound | Word |
|---|---|---|---|
| none | 2.089 | 0.89 | back under 0.90 |
| 0.3 | 1.976 | 0.88 | back under 0.90 |
| 0.5 | 2.551 | 1.12 | held |
| 0.8 | 4.077 | 1.76 | red; the 31st of 80 is 4.019: confirmed |

A click that raises a held row's median by a quarter stays held; one that nearly doubles it is red.

**To mend:**

1. MEASURED: a held row at three times its listed interval, "red", confirmed, passes its case when an older record in `Known.h` covers the row (X-043, `intake+exhaust+car`, turbo six, tour): the red goes out as a plain click and is taken as known.
2. MEASURED: a `finite` or `guard` fault in a fresh confirming draw is never said.
3. MEASURED: an event the steady reference does not name (the flips' "flip", the flat-plane's limiter on the pull) prints "no steady reference to list it against": it is never held, and its red is not confirmed. Today it costs 0.4 % of nights at most, because older records cover the rows nearest their bound. The list should at least name such rows.

**X's five cases for it:** green, unhooked binary. My first run of the third was stopped by my own limit of 250 s (SIGTERM); it needs 255 s alone here. The two judge cases add about 8 minutes to fast-1, whose limit is 900 s: **READ the whole of fast-1's time before it lands.** Not run: the rest of the tier, a night, macOS, Windows.

### At the rows' own widths, on the round's simulator (31 December, 12:30 UTC): the flips need a reference of 80 copies

X's rows of the window night (sim 4426ef63) carry each row's width; nearly every row near its bound is at 0.02. My model again, 12,000 nights a figure (`night-widths.py`):

| Events the steady reference lacks | X's scatter | Widened |
|---|---|---|
| As filed: neither listed nor confirmed | 8.6 % | 10.3 % |
| X's proposed factor (v2), the flips' reference of 20 copies | 2.5 % | 6.8 % |
| The same, that reference of 80 copies | 1.2 % | 1.8 % |
| A true steady bound for them | 1.3 % | 1.4 % |

**This corrects point 3 above:** I had put its cost at 0.4 % of nights at most, on the old simulator's rows. On this one it is 9 to 10 %. The turbo six's flips share one bound (2.444, from 20 copies): of those no older record covers, `ecu.model` stands at 0.92 of it, `voices.model` 0.91, `sound.model` 0.90. One low draw of that bound can redden them.

**So the lead's line, under 2 in 100, needs the flip timeline's references at 80 copies** as well as the factor. Judgement in it: the factor is taken as no help against the night's own bound, and 20 copies as scattering twice as much as 80. Those three medians are of five copies each. Not measured on the judge.

**X's correction, 12:31 UTC: the flips' bound is drawn from 9 copies, not 20** (READ: `kByTimeCopies` = 9, the only copies the by-time bound plays). So a reference of 80 copies alone changes nothing for the flips: the by-time copies must rise. The model again with v2's factor, taking the scatter to fall as the root of the copies:

| By-time copies | X's scatter | Widened |
|---|---|---|
| 9, as now | 5.3 % | 14.5 % |
| 40 | 1.6 % | 3.8 % |
| 80 | 1.4 % | 2.1 % |

These replace the middle two lines of the table above. X has offered to re-draw the bound at 9, 20 and 40 copies; that measure replaces my assumed scatter.

## X's `x-known-ceiling` v2 (9be9e5de): GO WITH the flips' by-time bound drawn from 40 copies (31 December, 13:04 UTC)

Linux, on the round's tree, my own probe laid in. The difference from the first filing READ whole.

- **The two faults are mended.** MEASURED with the probe that found them: a held row at three times its interval, on X-043's own row, now fails its case under a check of its own, `held`; a `guard` and a `finite` fault in the third confirming draw are each said. X's two new cases are green here.
- **The flips are listed.** MEASURED: `flip exhaust.model` on the turbo six is listed at 1.08 of its bound over 80 copies, basis `time`; `make-held.py`'s reader takes the new line.
- **The condition.** X measured the by-time bound's spread (81 copies, drawn again at each count) and found that the whole run's factor gives it no help. With X's spread in place of my assumption, nights red with nothing moved (16,000 nights a figure, `night-by-time.py`):

| By-time copies | X's scatter for the other rows | Widened |
|---|---|---|
| 9, as filed | 3.0 % | 3.1 % |
| 20 | 1.8 % | 1.9 % |
| 40 | 1.6 % | 1.7 % |
| 80 | 1.5 % | 1.6 % |

These replace every earlier figure of mine for the flips. 9 misses the lead's line of 2; 20 is under it by about the model's own error; 40 is clear, and 80 buys almost nothing more. The spread is one normal width for each count, fitted to X's median and 95th over four flips of one build: the V8's was not measured.

Not run by me: v2's whole tier (X: 1092 of 1092), a night, macOS, Windows.

**The V8 too (13:22 UTC).** X measured its by-time spread at 81 copies: wider than the turbo six's (95th 9.9 to 11.9 % at 9 copies, 3.9 to 6.0 at 40). With each build's own spread, X's scatter / widened for the other rows: 9 copies 3.6 / 3.6 %, 20: 1.8 / 1.9 %, 40: 1.5 / 1.6 %, 80: 1.4 / 1.5 %. **40 serves both.** Its cost by X's measure: 782 MB a process, some 2 minutes a flip reference.

## B's `b-full-rate-cards` v2, the work in progress (313447dd): GO, once its tier has run (31 December, 13:22 UTC)

Linux, on the base of B's first filing, not A's final tree. MEASURED unless marked.

**The fault is cured.** `first`, headless, the ribbon folded before the first frame, my probe of the first reading:

| Shown | FULL | ECONOMY |
|---|---|---|
| CAR | 0.7 s | 8.8 s |
| AIR | 1.1 s | 10.7 s |
| DYNO | 1.0 s | 10.2 s |
| GARAGE | 0.7 s | 9.7 s |
| DRIVE | none in 25 s | none in 25 s, as the rule wants |

- **The census** (READ, my own search of `app/` and `ui/`): every reader of the dyno's curve is one of B's five. None is left out.
- **The cases.** Seven by day and five nightly: green. With CAR and AIR taken out of the rule again, their two cases are red and the other five green.
- **Both LOWs are taken up** (READ): the card's revision is held across the switch, and the words say the curve is not asked for yet.
- **LOW, READ, not played:** the rule asks what the main window shows. A CAR or AIR page in a window of its own, the ribbon folded and DRIVE in the main window, is not a need: if `sim/` is edited and compiled anew then, its curve stays the old program's until a reader is shown in the main window. Only someone editing the simulator meets it. Asking for each detached page as well would close it.

Not run: the whole tier, on A's final tree or here; a window; macOS; Windows.

## N1's `n1-shared-port-2` (535fb2d8): GO as code; not to land before the bare rotaries' idle is mended and P has baked (31 December, 13:41 UTC)

Linux, over the round's tree (`sim` 4426ef63), my own probe (`probes/ver-s-shared-port/`). The patch READ whole. MEASURED unless marked.

**Nothing else moves.** All 305 shipped files hashed on both simulators: the two rotary archetypes and their two engine parts differ, the other 301 are the same to the bit. The null: 10 of 10.

**The made gas is gone, the torque stays.** Full pedal, then lifted for 11 s, today / with it:

| Build | rpm | Torque, N m | In at the valves once lifted, g/s (the throttle passes 0.31) |
|---|---|---|---|
| `rotary-twin-13` | 3500 | 309.1 / 310.2 | 0.30 / 0.33 |
| | 5500 | 280.8 / 281.6 | 1.22 / 0.30 |
| | 7500 | 248.8 / 249.1 | 4.19 / 0.30 |
| `rotary-twin-na-side-port` | 3500 | 214.0 / 214.6 | 1.63 / 0.27 |
| | 5500 | 220.9 / 220.9 | 3.04 / 0.32 |
| | 8500 | 224.5 / 224.5 | 6.55 / 0.37 |

The most the torque moves at full pedal is 0.4 %, over 2000 to 8500 rpm (the turbo twin at 8500 is past its limiter, and the same). It agrees with N1's 0.6 %. At 15 % pedal, and with the converged exhaust valves, the same picture.

**Idle and blips.** 60 s alone: 914 to 1057 rpm / 916 to 1058, and 905 to 1056 / 906 to 1055. Eight blips of 0.25 to 0.95 s: neither stalls, the least speed within 15 rpm of today's.

**The solve.** 5.2 to 8.9 evaluations each, none ran out. The flow it finds is taken by the step every time: 0 misses in a counter I put in a scratch copy, so no face is solved a second time against another pressure.

**The cases.** N1's three: green, and all three red on today's `sim`. G's restated one: 8 samples in 8 cycles, green.

**What holds it back, as N1 says:** MEASURED, on builds a person can make: `rotary-4` given `intake.model` 1 and the walls idles today (354 to 1396 rpm) and with it has stopped before my minute begins; `rotary-3` the same way swings 433 to 1247 rpm for today's 766 to 929. So H2's idle first, on this tree, then P's bake for the two twins.

Not run: the default tier (N1: 1102 of 1104, the two red the stale tables), ECONOMY's rate, the nightlies, the cost, anyone's ears.

## B's `b-full-rate-cards-v2` as filed (7cf83cd5): GO (31 December, 14:25 UTC)

The difference from 313447dd READ whole: a reader in a window of its own now counts as shown (my LOW), with a case; the switch case is split into a day and a nightly one. MEASURED on the first filing's base: the eight day cases and the new nightly one green. The whole tier, over A's final tree, is B's: 1126 of 1126, 21 of 21, 47 of 47.

## HEAT's `heat-predict-start` (9ca729a7) and `heat-one-road` (27a18ce8): GO, the second WITH a case for the quality change (31 December, 14:25 UTC)

Linux, over `heat-same-engine-v2` on the round's tree. Both READ whole; MEASURED unless marked.

- **The two cases:** 0 samples apart on every build. With the host as it was before `heat-one-road`, five of its eight builds are apart, as HEAT says. `heat-predict-start` not broken by me.
- **The revs.** With no section's rev moved, the case is red; with every section's moved, a case of `SimHostTest` is. Both ways are held.
- **The heat through a quality change and at a launch,** eight builds, the host before and after: the same, within 0.05 K. The same with a start 15 K cooler, but for one build at the launch (the VR6's `warmS`), where my probe had written a value no engine has.

**WITH: no case holds the quality change's half.** With that line put back as it was, all 30 day cases of `[simhost]` and both nightly ones stay green. The line itself is right, and it matters: 2.3 s from the key, an engine after a change to ECONOMY against the same build opened at ECONOMY:

| Build | With the patch | With the line put back |
|---|---|---|
| `engines/vr6` | 0 of 112,640 apart | 112,351 apart |
| `first` | 0 | 111,493 |
| `bike-cruiser` | 0 | 108,855 |

The case is written: "vor swap" in `probes/ver-s-one-road/VerOR.cpp.txt`, to be made one with a `CHECK(apart == 0)`.

**Together, or not at all (READ):** a baked table is kept across launches under a key of the build and the simulator, not of the host's code (`Bake.h`). `heat-predict-start` changes only the host, so landed apart from form A, whose change of `sim` makes every key new, the old road's tables would go on being served as current. HEAT's order already says "with form A or never". Curves are kept in memory only.

Not run by me: the whole tier and the nights (HEAT: 1104 of 1106, the two red stale keys; form A's own 25), the refiled form A, which is not filed yet, macOS, Windows.

## X's record X-097 (6f93cb68): GO for the round (31 December, 15:09 UTC)

`tests/sim/combo/Filed.h` alone, over v4 and the lock; Linux; the gate's simulator made here (`sim` d872f13f, the same tree id). MEASURED unless marked. The lead's five questions:

1. **It matches one row and no other.** Every combination of the switches, six builds, six scenarios, eight events, four checks: 2,361,600 asked, 1 held: its own.
2. **The ceiling is what is compared.** On the gate's simulator the row reads 2.920 over 40 copies and is held. Its figures raised to 1.4 times the bound: red, "ROSE". Raised by a tenth: red as well, by the stop at 15 below. With a real click planted beside the lift, the clicks at the other events are still red.
3. **The floor.** On the window's simulator the row reads 1.66 over 5 copies: green, not stale. Brought to 1.15: red, "STALE". See the second note.
4. **X's figures.** At the script's timing 2.920 and at -0.125 s 1.102 of the bound: X's to the digit. At +0.079 s 1.198 for X's 1.220, at +0.179 s 1.086 for 1.248: I had X's offsets to three decimals only, and the click turns on in milliseconds. X's own lines came after (`probes/x-known-x097/`): READ, and all seven medians worked out from them by me are X's to the digit; the full offsets are the difference.
5. **Not too loose.** 3.382 is 16 % over the filed median and 8.5 % over the loudest timing's. This row's own median of 40, drawn again, moves 4.8 % at its 95th. A click grown 1.2 times at the script's timing is red nine nights in ten.

**Two notes, neither against landing: this tree's seeds are fixed, so the gate reads 2.920 over 40 every time.** Both can make a false red after a later change of `sim`:

- **The judge may stop at 15 copies, and then the ceiling meets a median of 15.** At +0.096 s, X's loudest, my first 15 have their 4th at 1.24 of the bound, so it stops there; their median is 3.508, over the ceiling. The card's "a worse click than any timing shows" does not hold for that stop. By re-drawing: 4.5 % of nights at the loudest timing, 0.5 % if it always went to 40.
- **At a quiet timing the record would be called stale, and the click is not gone.** D's sweep has 18 of 144 single draws under the floor of 1.21; five neighbouring timings together, about what the judge reads, are under it at 3 of 140.

`x-known-ceiling` plays a held row to 40 always and has no stale red (READ), so neither note applies to a row it lists.

**`heat-one-road-v2` (7c598e52): GO (31 December, 15:28 UTC).** The difference READ whole: `laySpec` copies the Spec in one piece and sets the revs after; two cases added. MEASURED: all 34 cases of `[simhost]` green, the nightly ones with them. My case is red with the swap's line put back (112,351 apart), and the case that `init` writes nothing in the Spec is red with such a write planted in `Engine::init`. Tier and nights are HEAT's.

## HEAT's `heat-cooling-field` (1d00a3c6): GO WITH a night run on it before it lands (31 December, 16:30 UTC)

Linux, over `heat-one-road-v2` on the round's tree. Code and a sample of the files READ; MEASURED unless marked. Power lines: `probes/ver-s-cooling/power.txt`.

- **At Reference nothing changes:** 86 of 86 builds the same sound to the bit, 7 s from the key to the floor, against the simulator and files before it. The null and the contract: 18 cases green. A file without the field is Reference.
- **The coolant** under a long full pedal: 365 to 371 K on the 24 builds I played; 420 before on most. HEAT's two cases green.
- **For the owner's 3 %: thirteen motorcycle files pass it, hot.** After 40 s at full pedal, the largest of three speeds near the redline:

| Build | Before, kW | With it | |
|---|---|---|---|
| `bike-superbike` | 73.3 | 77.8 | +6.1 % |
| `bike-supersport-600` | 60.4 | 64.3 | +6.5 % |
| `bike-naked-twin` | 41.5 | 44.0 | +6.0 % |
| `bike-adventure-twin` | 70.1 | 73.8 | +5.3 % |
| `engines/bike-i4-600`, `-crossplane`, `-screamer` | 60.9, 73.0, 77.1 | 64.7, 77.7, 81.7 | +6.0 to +6.4 % |
| `engines/bike-v4-screamer`, `-vtwin-90`, `-triple` | 86.7, 65.8, 59.9 | 92.3, 69.9, 63.4 | +5.8 to +6.5 % |
| `engines/bike-boxer-twin`, `-twin-180`, `-twin-270` | 71.2, 41.9, 40.8 | 75.2, 44.2, 42.9 | +5.1 to +5.6 % |

  **It is power they had and lost.** In the first pull the same builds differ by 0.5 to 2.1 %, the inline-four screamer by 3.4 %. With the patch the hot figure is the first pull's within 2 %; before, it fell by 2 to 7 % as the coolant climbed. The Default +0.6 %, the V8 +1.1, the V10 +0.3, the large diesel +0.1.
- **From cold it is a slower warm-up** (HEAT's figures, not run by me): the V8 799 s for 166. The owner's to know.
- **WITH: a night on it.** None has been run, and the nightly rows play files it changes: `v8` and `large-diesel` in the combinations' suite among them (READ). Their references are drawn again, and their rows with them.
- **As it should be:** another engine taken into a build brings its own cooling, whichever the person had; so does a cam's or an exhaust's file taken as the engine.

Not run by me: the whole tier (HEAT: 1103 of 1106), the interface's pages, a night, anyone's ears.

## X's `x-combo-lock-win` (e9f488f1): GO (31 December, 17:35 UTC)

B (9c851746) stopped on Windows: `Combo.cpp(982,21): unused function 'bootId'`.

- **What it is:** `[[maybe_unused]]` before `std::string bootId()`, one line changed, none added, nothing else. It replaces 29f430e1, which put an `#if` round the function; I had read that one too, GO at 17:29, and X has withdrawn it. The compile below was run on both, with the same result.
- **Compiled for Windows here (MEASURED):** clang 18 for a Windows target with the MinGW headers, the workflow's warnings, all errors, no code made. On B as it is: the one same error at the same place, and no other, in the 16 files of `tests/sim/combo` and `host/test`. With the mend: 16 of 16 clean. Of the C++ sources B changes over `main`, 87 are clean; `app/Main.cpp` (it wants SDL) and `tests/shell/headless/CarPicture.cpp` could not be compiled here.
- **The nine sources changed since the last run green on Windows** (a806ea1a) are all among the clean.
- **`"wx"`** is never reached on Windows (READ): the key hangs on `/proc/self/exe`, so there it is empty, no set is kept and no lock is asked for; the lock's own case skips.
- Linux: builds, and the lock's cases are green with it.

**What this compile cannot see:** Microsoft's own library headers and its newer clang. A header used and not included, READ over both folders: only what `main` has already, and one `std::abs` in `BoundRulesTest.cpp` with neither `<cmath>` nor `<cstdlib>` named; I expect it to compile, and do not know it.

## IE-C's `iec-windows-look` (3b02108a): NOT as filed; four ways it passes what it did not read (31 December, 17:43 UTC)

Two scripts, for after the round; READ whole, and run here. Its six cases are green, it names B's own fault, and over `main` it reads 306 sources clean on the mended tree. What it reads, it reads well. The lead's five questions:

**1. "Not read" can be a pass.** MEASURED, each in a small tree of its own (`probes/ver-s-windows-look/holes.py`), all exit 0:

| Changed | It says |
|---|---|
| a header whose only includer is not in the build tree | 0 sources read, 0 not read |
| a header with one includer in the build tree and one out of it | 1 read, 0 not read |
| a `.inc` that breaks the source including it | 0 read, 0 not read |
| nothing: `--all`, with a source not in the build tree | 0 not read |

The first two are the everyday case: the `dev` build tree has no app, so a changed header of `app/`, or one of `host/` that the app includes, is passed over in silence. We have ten or so `.inc` files that sources include. In a tree with the app, `--all` read 472 and did not name 12 tracked sources it has no flags for, `shell/input/g29/RacingWheelWin.cpp` among them: the one source only Windows builds.

**2. The two left out by name** are right, and leave out only those. But a source that says `#error "Linux only` is counted and not named, whatever other error it has: a new one would pass as "1 that Windows does not build".

**3. The flags.** The warnings are the workflow's: `/W4 -Wshadow -Wpedantic`, all printed and all red. It lacks `WIN32_LEAN_AND_MEAN` (the app's targets), `_MSC_VER` and Microsoft's extensions (`-fms-compatibility`, `-fms-extensions`), and `_MT`. No source of ours asks for `_MSC_VER` (READ), so what is lost is small. `/bigobj` and `/utf-8` do not matter to a read.

**4. My two:** without the app in the build tree it says `app/Main.cpp` is NOT READ, exit 2: right. With it, both are read, clean.

**5. Its head** says Microsoft's headers, the flags, the link and the run. It should also say: a source or a header's includer that the build tree does not have.

**The mend I would ask for:** treat `.inc` as a header; a changed header none of whose includers was read is NOT READ; a tracked source outside the build tree that names a changed header is NOT READ, by name; `--all` names every tracked source it has no flags for; a "Linux only" source is named, and passes only when that is its one error. A case for each.

## N1's `n1-shared-port-3` (2d90b42a): GO as code, WITH one line moved; it lands with or after H2's rotary file (31 December, 18:03 UTC)

It replaces `-2` (withdrawn): the joint solve on the shared INTAKE ports alone. Read as a new file, whole; Linux, over `sim` 4426ef63, my own probe. MEASURED unless marked.

1. **The exhaust is today's.** No line of the exhaust's solve or its half-shift is changed (READ). All 305 shipped files hashed: the two rotary archetypes and their two engine parts move, by their intakes; the other 301 are the same to the bit. The null: 10 of 10. G's rotary case stands as it was: 46 samples held in 40 cycles.
2. **The place N1 asked me to look at hardest is sound.** The half-shift does not touch the solved flow (READ: its intake guess is 0 and not called); a counter in a scratch copy found 0 flows that missed the hand-over, in 23 rows.
3. **`-2`'s cures are kept.** Lifted at speed the twins take in 0.27 to 0.37 g/s for the throttle's 0.31 (up to 6.55 before). Torque at full pedal, 2000 to 8500 rpm: within 0.5 % of today's. Idle and eight blips: as today. The bare `rotary-4` on `intake.model` 1, lifted at 5000 rpm: 0.65 for 0.63.
4. **The case that may fail:** the mark is on that case alone; it prints 24.72 for its bound of 2, and the run exits 0.

**WITH: the check that no solve ran out (`nPortOut` 0) now stands only in the case that may fail,** so it guards nothing. It should stand in one that must pass: the lifted twin's, or the switch's. In my runs it was 0 throughout.

**What still binds from `-2`:** the bake by P. And the order: MEASURED, without H2's law `rotary-4` with `intake.model` 1 and the walls still stops within a minute (it idles today, 354 to 1396 rpm); `rotary-3` runs, 665 to 1031.

Not run by me: H2's law over it, ECONOMY's rate, the tier, the nights.

**Refiled as 172216f1: GO as code, the WITH met.** The simulator is the same tree (94b2cc6f); the only difference is that the lifted twin's case, which must pass, now asks for `nPortSolve` over 0 and `nPortOut` 0 as well. MEASURED: green, and red with the solve cut to two steps. The order and P's bake still bind.

**`iec-windows-look-v2` (a2ff2fe5): GO WITH one more hole closed (31 December, 18:04 UTC).** READ whole; its twelve cases green; my six holes each red or NOT READ, by name, none a pass. The flags borrowed for `RacingWheelWin.cpp` are right: its target links what `SdlInput.cpp`'s has, and SDL (READ); `WIN32_LEAN_AND_MEAN` is the application's targets' alone, not the shell's.

**The hole, mine to have seen the first time.** MEASURED: a source with an unguarded `#include <unistd.h>` and `::getpid()` is a pass, exit 0. MinGW ships headers that Microsoft does not: `unistd.h`, `dirent.h`, `sys/time.h`, `strings.h`, `pthread.h`, `getopt.h`, `libgen.h`, `sys/param.h`, `semaphore.h`, `sched.h`, `sys/file.h`. This is the commonest fault of its kind. None stands in our tree today: all sixteen places are behind a platform's branch, or in a source that is Linux's own (READ). **The mend:** a source or header of ours that enters one of these, as the preprocessor goes for Windows, is red. Their own headers may enter them.

**The judgement asked for: pass the four over by name, each with its reason,** so that exit 0 means "everything Windows builds was read". `RacingWheelMac.cpp` and `WheelDump.cpp` are the Mac's, `RacingWheelNone.cpp` is for a system that is none of the three, `PlaceholderMain.cpp` is for a build with no `ui/`. A name in that list that is no longer in the tree should be said, so the list cannot rot.

## IE-C's `iec-file-clock-text` (49ad5923), the Mac's compile error: GO (31 December, 18:24 UTC)

B's first mend stopped on macOS at `ReferenceCacheTest.cpp:171`. Linux, clang 18, over the mended tree; READ whole, MEASURED unless marked.

1. **Nothing new for the other two libraries.** The header's body stands wholly inside `_LIBCPP_VERSION`; outside it is one `<chrono>` the source has already. The object of `ReferenceCacheTest.cpp` is the same to the byte with it and without: as the tree compiles it (`-O2 -g`), and at `-O3` with no debug information. The dependency file names one header more, and that goes into no program.
2. **The specialization** stands before its first use and names the runner's type, `duration<__int128, nano>`.
3. **By my own hand, with LLVM's library (`-stdlib=libc++`):** without it the runner's error; with it, clean. For the Windows target the source is still clean.
4. **No CMake change is wanted:** the folder's glob takes `*.cpp`, and the header comes by its include. `lint.sh`: ok, 778 sources.

**Nothing else of this kind in the dev tree.** All of its sources, 477, compiled with LLVM's library: that one error and no other. The application's sources are not in that tree, so I have not read them; and Apple's own headers and clang are not here.

**The case has never run on a Mac, so I ran it as a Mac would meet it,** with no `/proc`: 24 checks, green three times of three.

## `iec-windows-look-v3` (fd14c51e): GO (31 December, 18:24 UTC)

The difference from v2 READ whole; its 17 cases green; my six holes as before, none a pass. The header hole is closed the right way, by what the preprocessor enters from a file of ours. **One limit more for its head, not a condition:** some POSIX names come from headers both have, and are clean here: `ssize_t`, `strcasecmp`, `S_ISDIR`, `clock_gettime`. Microsoft has none of them. None stands in our tree today in a way that matters: the Windows build step was green on it (the lead's word on run 53013481408).

## X's `x-known-ceiling-v3` (d1d689b9), the file after the round: GO WITH three small mends and a whole night on it (31 December, 18:48 UTC)

Seven commits over B with both mends; only `tests/sim/combo` changes. The code since v2 READ whole. Linux, `sim` d872f13f. MEASURED unless marked.

**What holds.**

- My condition on v2 is met: the flips' by-time bound is played from 40 copies, and its nightly case is green. My model put that at 1.5 to 1.6 % of nights red with nothing moved.
- A filed record's row plays its 40 copies: its nightly case is green. fast-1 green, 31 cases. The 19 sources of the two folders, the new ones among them, are clean for a Windows target and with LLVM's library.
- X-097's row through the judge: median 0.882 of its bound 2.302 over 40 copies, its 14th 0.662: X's figures to the digit.

**To mend before it lands.**

1. **X-097 is not "said every night" on its own row.** Its row comes out NEAR, and a NEAR event skips the record's line. So the count of copies over the bound and copy 0's figure, which the watch exists to print, never appear; the NEAR line only names the record.
2. **A false warning every night on every filed row.** The gap test on "the five copies" now runs after the row has its 40, reads all 40 and says `bimodal`. It should read the first five.
3. **Nothing guards the nudge in the judge.** With all five scopes taken out of `Combo.cpp`, fast-1, fast-2 and fast-3 are green. `NudgeTest` holds the function and the scenario, not that the night's copies, the confirming draws and the reference use them. The nightly cases drive a tour, which has no upshift (READ).

**Before it lands: a whole night.** The nudge changes every pull and launch row and its reference, and X's tier is the default one.

**For the lead to know.**

- **X-097's row now lets a click grow by half unseen.** Its lift raised 1.5 times: median 1.32 of the bound, its 14th of 40 at 0.993: NEAR, green. It would need about 1.55 times. With the record as it lands in the round, 1.19 times was red. That follows from the ruling that it is a watch; mend 1 would at least print it.
- **The nudge reaches a row only once its first run, which is never moved, is over 0.80 of the bound.** In X's own probe, of the 17 row-events that pool at 0.95 or over within the span, a single play is at or under 0.80 in 103 of 765, 13 %. Such a row takes no copies that time. So the page's "red at any window" is too strong; a held row always takes its copies.
- The page says each nudged row prints its worst timing and its share of copies over 1. The patch prints that for filed rows alone (READ).

Not run by me: the tier, a night, the list mode under the nudge.

## IE-C's `iec-mac-look` (2690755f): NOT as filed; it reads Linux's branches, not the Mac's (31 December, 18:58 UTC)

The difference over `iec-windows-look-v4` READ whole. Its 22 cases green, my six holes red or NOT READ by name, the warnings the workflow's. It names the Mac's own fault. But the Windows look tells clang it is on Windows, and this one stays a Linux compile with LLVM's library.

**MEASURED, each a pass, exit 0** (`probes/ver-s-windows-look/mac.py`):

| The source has | On the Mac |
|---|---|
| a function only the `__linux__` branch uses | unused: B's first red over again |
| a fault in the `__APPLE__` branch | red |
| `<sys/prctl.h>` or `<sys/epoll.h>`, unguarded | no such header |
| x86's `<immintrin.h>`, unguarded | the runner is arm64 |
| `pthread_setname_np` with two arguments | Apple's takes one |

**Most of it can be mended, MEASURED.** With Linux's names taken away and the thread library stated (`-U__linux__ -U__linux -Ulinux -U__gnu_linux__ -D_LIBCPP_HAS_THREAD_API_PTHREAD`) the function in the first row is named. All 486 sources of the dev tree, read so: 485 clean. The one red is `RacingWheelLinux.cpp`, Linux's own, to be passed over by name. So I have read our tree that way, and nothing of the kind stands in it.

- **Also to mend:** a list of headers the Mac has not, entered from a file of ours, red, as `NOT_MICROSOFTS` is. The x86 ones with them.
- **What cannot be read here must be said:** an `__APPLE__` branch. Thirteen of our files have one. A changed source with such a branch should be named, "read but for its Apple branch"; and the head should say so, and that this is x86 and the runner arm64.

**The judgement asked for: the third class is honest,** "cannot be read here (Apple's SDK)", named each time, exit 0 under `--all`, not 0 when the push changes one. With one thing more: it must not be 0 either when the push changes a header one of them includes. The list stays a list by name, each with its reason; anything else without flags is NOT READ as now. Apple's `.mm` files belong in the same class.

## B's `b-quality-hold` (9be72439): GO (31 December, 19:31 UTC)

Tests only. Over the tree with both mends; Linux. The patch and the bake's debounce READ; the rest MEASURED.

1. **The construction holds.** `consider()` sets the bake's start at 1.5 s or more from the edit, each edit sets it again, and the words say "Bakes in a moment" all that while (READ, `Bake.cpp`). With an edit every half second no bake of the old service can end. Two ways round it, neither one to fear: a single frame longer than the debounce and the whole bake together; and a switch over before the first edit, which `REQUIRE(edits >= 1)` says by name.
2. **The race, made by hand, which B lacked.** In a scratch copy the QUALITY switch waits before it compiles:

| Case | The switch held back | As it was | With the mend |
|---|---|---|---|
| (iv) | 60 s | red at its premise, :411, the words empty | green, 135 edits |
| (vi) | 200 s | red at its premise, :459, the words empty | green, 413 edits |

3. **The rules still bite.** With the mark set for every new program: (iv) red at :436, (vi) red at :560 and :561; no premise red.
4. **The time.** (iv) 35 s quiet, 141 s beside four busy loops; (vi) 56 s quiet.

**LOW, not this patch's: the entry they stand in has little room.** `shell.app.cases.nightly` is one entry of nine cases: 315 s here on a quiet machine, for a limit of 600. A machine twice as slow reaches it. Two shards would do.

**`iec-mac-look-v2` (609eb9ff): GO WITH its last line put right (31 December, 19:32 UTC).** The difference READ whole; its 30 cases green; my six holes red or NOT READ. Of my six Mac faults four are red now. The third class is as asked: exit 0 under `--all`, not 0 when the push changes one or a header it includes.

**The two it cannot see: said in full, but not where a reader looks.** MEASURED:

- A file with a fault in its `__APPLE__` branch is named, and then the last line counts it among the read: "1 read, 0 with something found, ... 0 NOT READ". The last line should say how many were read but for their Apple branch.
- A file no build tree has is called both "read but for its __APPLE__ branch" and "NOT READ". It was not read: the first line should go.

**`iec-mac-look-v3` (a584252c): GO.** The difference READ: the last line says how many were read but for their Apple branch, and a file with no flags is NOT READ alone. MEASURED: my case prints both rightly; its 32 cases green; my earlier cases as on v2. One LOW: a changed header with such a branch is counted there too, so the number may stand for headers beside sources.

## B's `b-g29-probe` (fbca60c6), the wheel's probe: NOT as filed; Ctrl-C does not stop the send (31 December, 19:41 UTC)

It is the one program of ours a person is asked to run that writes to a device, so I read every line of it that writes. Linux; the patch READ whole; no wheel and no Windows here.

**What it writes, and to what, is as the page says (READ).** One place calls the write, reached only with `--switch`, only for a G29 in compatibility mode, listed anew and at the same path before each form; two fixed reports a form, two forms at most. B's nine cases: green.

**To mend before the owner is given it:**

1. **MEASURED: "Ctrl-C stops it here: nothing has been sent" is not so.** The real program with a pretended wheel, its port replaced in a scratch copy: Ctrl-C one second into the notice, and three seconds later both reports are written. SDL takes the signal itself as its events start, on Windows too (`SDL_quit.c`, and `HAVE_SIGNAL_H` in its Windows configuration), and only notes that a quit was asked. **The cure, MEASURED:** with SDL's hint `SDL_HINT_NO_SIGNAL_HANDLERS` at 1 before `SDL_Init`, the same Ctrl-C ends the program and nothing is written. A case or an app entry should hold it.
2. **The owner would not see the notice (READ).** Everything goes to the standard output, and the page's own command sends that to a file: `... --switch > wheel-switch.txt`. So the window is blank while the three seconds pass. The notice should go to the error output as well; better, the program should wait for a typed word there before it writes, and send nothing without one.

**LOW:**

- With two G29s, one already in its own mode, the probe takes that one for the wheel that "came back" (READ).
- On Windows SDL pads form (a) to the device's length itself (READ), so (a) and (b) are one trial there, sent twice when it does not take. The page says it may be so; it is so.
- **From what I know, not measured:** a G29 turns by itself from stop to stop when it is plugged in, and may do so when it comes back in its own mode. The notice should say to keep hands off the wheel.

## N1's `n1-shared-port-4` (b02f548f), the joint solve only over an emptied plenum: GO, one check to put back (31 December, 20:56 UTC)

Read as a new file, on the round's tree; Linux. In `sim` it is one condition and one constant. The difference READ; the rest MEASURED here.

| | Today | -3 | -4 |
|---|---|---|---|
| Lifted twins, 2000 to 8500 rpm: g/s in at the valves, for 0.31 through the throttle | up to 6.55 | 0.27 to 0.37 | 0.29 to 0.36 |
| The same with converged valves or from a part pedal | up to 4.77 | 0.27 to 0.36 | 0.29 to 0.37 |
| Twins' idle, 60 s, rpm | 914 to 1057; 905 to 1056 | | the same |
| Bare `rotary-4`, `intake.model` 1 and walls, without H2's law: stops after (six pedal nudges) | 59 to 101 s, mean 81 | 30 to 82 s, mean 45 | 62 to 107 s, mean 84 |

- **It no longer harms the idle:** -3 did, by half the time to a stop. The bare engine still stops in every run, as today, so H2's law is wanted as N1 says.
- **Full load is today's,** to 0.6 N m but for the side-port at 7500 rpm: 222.3 for 222.9 (0.3 %).
- **The coming and going (N1's first question): no fault found.** The solve switches up to 1154 times in the 6 s after a lift (counted by 64 samples; there may be more). READ: nothing is stale across a switch. The sharpest corner of the sound over its window's rms, eight lifts: 7.5 to 20.3, today 5.0 to 26.7. At 7500 rpm on `rotary-twin-13` it is 7.5 for 5.0, the one row clearly over today's; well inside the range of the others.
- **The lifts a fifth over (the second question):** harmless in my judgement. Today's are up to twenty times.
- **The census:** of 305 files the four with a shipped rotary move, no other.
- **The cases bite.** Condition out: three red, as N1 says. The constant at 20 kPa: the pocket red. The solve cut to two steps, or the condition at 2 kPa (on the first sum, same values): the two lifts red.

**To put back: nothing checks any more that the solve never runs out of steps.** `nPortOut == 0` stands only in the cranked corner's case, marked `[!mayfail]`, and there the solve is no longer used: 0 solves in it (-3: 585824). With the solve cut to two steps that line stays green. `nPortSolve > 0` and `nPortOut == 0` belong in the lifted twin's case. It is 0 in all my runs.

**LOW:** `kPipeFloor` was put between the orifice table's comment and the table (`duct.fm:680`), so the comment now describes the wrong thing. The two-stroke's cylinder keeps a bare 8000 (`cylinder2.fm:434`), where the comment says "one figure for all who take it".

## X's `x-known-ceiling-v4` (28f3d068): the judge's code read, GO for the code; one figure to restate (31 December, 20:56 UTC)

The file is held for v5, which moves cases; the difference from v3 in the judge's code READ whole.

- **My three mends are in:** the watch is said on a NEAR row, the gap test reads the first five copies, and a case holds every copy's offset.
- **The watch's red ceiling (2.416): "under 1 in 100 false reds" is too good.** From X's 40 raw copies I get X's figures: 0.98 % with nothing moved; 35, 70 and 88 % at 1.19, 1.3 and 1.5 times. But that takes the 40 copies for the whole truth, and they are one draw. Allowing for that by drawing the 40 again (1500 times): **7.7 % on average, and over 26 % in one draw of ten.** So a red there is to be read as "look", not as proof. Either say so in the record, or file the watch from more copies.
- **LOW:** `report()` tells a watch's red from its printed words (`line.find(" ROSE ...")`). A changed word would turn the red into a line of text; `filedWord` already gives the answer. The hand-made case holds the start of the line, not that it fails.
- **Its day cases here,** beside other work: `[fast-1]` all passed, 74 s. `[fast-2]` all passed, 15 cases, 646 s (a first run was cut off by my own limit at 590 s). As X says, too long for the day; v5 mends that.

## B's `b-g29-probe-v2` (7964f176): GO WITH one mend before the owner is given it (31 December, 21:07 UTC)

The writing code and the program around it READ whole; the real program, its port replaced by a pretended wheel in a scratch copy, driven on a terminal here (Linux). No wheel and no Windows here.

**All five of my findings on v1 are mended.** MEASURED on the terminal:

| At the question | What it does |
|---|---|
| Ctrl-C | ends at once by the signal, nothing written |
| `switch`, or the end of input | nothing written, exit 3 |
| `SWITCH` | the two reports, once each; the notice is on the terminal also when the print goes to a file |
| no answer | nothing written, said at 60.0 s |

B's 12 cases green, twice.

**To mend first: the second report is sent even when the first has failed.** MEASURED: with the first write returning -1, the second follows, and the wheel is said to have taken the switch. The first report is the one the notice's undo rests on ("That is what the first report asks the wheel to do"). So a failed first write could leave the wheel in its own mode without the promised undo. Send nothing more after a failed write, and say so; a case with a stand-in whose first write fails.

**Should go with it: after no answer the program does not end.** MEASURED: it prints "the run ends with 3" at 61 s and then stays until Enter is pressed (at 90 s here). The thread still reading the keyboard holds the input's lock, and the C library's exit waits for that lock (seen in the debugger). It sends nothing, so it is a nuisance and no danger. A read that waits with a limit, or leaving by `std::_Exit` after a flush, would cure it. Windows not looked at.

**LOW (READ):** with two G29s the reading after the switch takes the first one listed, which may not be the one that came back.

**`n1-shared-port-4` at its new sum 2f02c89f: the GO carries (31 December, 21:32 UTC).** The difference READ: my check stands in the lifted twin's case, the orifice table has its comment back, and two more places read the one constant. MEASURED: all 305 hashes as on b02f548f; the five cases as before; with the solve cut to two steps `nPortOut == 0` is now red in a case that must pass.

## HEAT's `heat-switch-keeps` (a320bb6f), a model switch keeps the engine: GO for the code; its cases need another build (31 December, 22:02 UTC)

Linux. `sim` and the cases READ whole. **It does not lay on form A as pushed:** one hunk of `SameEngineTest.cpp` changes a case that only HEAT's newer form A has. I laid the rest over B's tree with form A v2, `heat-predict-start` and `heat-one-road-v2` (two rules numbered 14 in `scripts/lint.sh` had to be put side by side). So that hunk is READ, not run, and my tree is not HEAT's.

**The three claims, MEASURED:**

- **Nothing flipped, nothing moved:** 305 of 305 shipped files the same to the bit.
- **A flip makes no engine:** ten switches on eight builds (`default`, a motorcycle, six archetypes: turbo, blown, diesel, rotary among them), 0 made. Both ways on the six; on the other two both ways for `intake`, `exhaust` and `boost`, the rest one way.
- **The engine left is the one opened so.** At half the redline, full load, after 4 s: torque within 0.6 %, level within 0.3 dB, but for the turbo diesel. **The diesel is no fault:** 3.4 to 9 % low at 4 s, and today's remake is low by the same; after 30 s both are within 0.3 %.

**"Found by trying" (HEAT's own doubt): I looked for what a flip forgets.** Every number of the engine that stands still on one opened so was compared with the flipped one, and with today's remake. Left over are only momentary values, counters, and the fields of the model not in use. My check sees a planted fault: the valves' set-up taken out shows the wrong valve areas.

**Flurries:** 40 random flips some milliseconds apart, at idle, on the pedal and while cranking; 72 runs on six builds. None lost, none left waiting, no silence, no fault, no engine that did not run after.

**To mend in the cases: by day no case changes the pipes.** `exhaust.model` and `boost.model` each ask for the builder's pipes, and the roadster has both at 1, so flipping either one alone changes no pipes (its "flipped 158.65, opened so 158.60" for the exhaust is the engine it was before). The night has `default`, where both are 0, for the tick, but not for the pull. Add `default` or a motorcycle to the day's pull and to a day's tick case.

**Four lines of `remodel` are held by no case:** taken out one at a time, `exh.clear()`, `pipes()`, `breathing()` and `readSpec()` leave the four day cases green (`valves()` and `takeModel()` out: red). For the first the old pipes' state stays behind (seen in the fields), yet on four builds I found no change of torque over 0.4 % and on `default` no tick; for the other three nothing that lasts. They may stay as a safeguard, but the page should not count them as cased.

**LOW: the night's bound of 1.5 is near what chance gives.** With `exh.clear()` out, the one red of the night was not the pipes but `engine.wallHeat` flipped back on `default`, 1.68: a hair's change of the idle did it. HEAT's own table has `wallHeat` at 1.6 and `intake` at 1.5 at the most. As filed the night's two cases are green here.

**The four old cases:** they judge what they did. `boost.kind` makes the engine again, each asks that it was made (`nMade`), and the bounds are the old ones; green here: `[geometry]` by day 21 cases, the listener's case. **One thing is no longer asked by any case:** that the crank keeps its speed on the dyno when a model is flipped, which is what these asked of `valve.model`. My torque rows on the dyno show no harm.

## X's `x-known-ceiling-v5` (8684e144): GO WITH its nine night entries put in the night's lists, and a whole night on it (31 December, 22:22 UTC)

Linux, over B's tree with both mends. The difference from v4 READ whole.

- **The watch, filed from 200 copies: right.** From the 200 raw copies I get X's median (1.966) and 82 over the bound. The ceiling 2.438 gives, by my own draw, 0.3 % false reds with the 200 taken as exact and **0.9 % on average with the 200 themselves a draw** (over 2.3 % in one draw of ten); a click grown 1.19, 1.3 and 1.5 times is red on 25, 65 and 96 % of nights. X says 0.5 to 0.7 %, and 23, 58 and 93 %. Under 1 in 100 as asked, on average.
- **The day cases are quick again, MEASURED here alone:** `[fast-1]` 77 s, `[fast-2]` 95 s (v4: 646 s beside other work), `[fast-3]` 43 s; all green. The six night forms over real runs: 6 passed, 905 s one after another, the longest 230 s (a first run was cut off by my own limit at 560 s).
- **The fake copies are sound (READ):** the judge's own stages run on them, and only the engine's run and its verdict are made by hand. The night plays the same bodies over real runs.
- **Breaks of mine:** the by-time copies' nudge out: red by day. A watch no longer found among the clicks' records: red by day.
- **LOW: the last step to a red is held by no day case.** With `report()` made to print a watch's red instead of failing on it, all three day groups stay green. A case marked `[!shouldfail]` that calls `report()` on a grown watch would hold it.
- **For the push:** nine night entries (the six "over real runs", the forty case, the list mode's, the flips' by-time) are in neither `tests/night-parts` list. MEASURED: `scripts/night-parts.py check` names all nine, and the soak runs that check first. `build.yml` has the rule: a new night entry is dealt to a list in the patch that brings it.

## B's `b-full-rate-shards` (8158130b): GO, with its two names put in the night's lists (31 December, 22:22 UTC)

One number, from 1 shard to 2 (READ); laid on v2, the build lists `shell.app.fullrate.nightly.1` and `.2` (MEASURED). Each shard has folders of its own, so they may run side by side (READ). The times are B's; I ran neither shard. **For the push:** neither name is in a `tests/night-parts` list, and the night's check names both (MEASURED). (It also names nine `shell.window` entries here, from neither file: they exist where Xvfb is installed, as on this machine. Whether the soak's runner has them I have not looked at.)

## B's `b-g29-probe-v3` (5bb4eb37): safe to run; ONE mend more, or the owner's trial may tell them the wrong thing (31 December, 22:41 UTC)

The difference from v2 READ whole; the real program with a pretended wheel driven on a terminal here (Linux). No wheel and no Windows here.

**My three are mended, MEASURED:** the first write failing, the second is not sent and the run ends with 3; no answer, and half a word without Enter, end by themselves at 61 s with 3, nothing written; the wheel that came back is the one read (B's case). Ctrl-C, another word and the end of input as before. B's 15 cases green, twice.

**New, from the way v3 treats a failed SECOND write.** The second report makes the wheel leave the computer. So its write may well come back as failed because it worked: that is my judgement of the hazard; whether Windows and a real G29 do so I do not know. MEASURED with a pretended wheel that takes the switch, returns -1 and is back a second later: v3 says "NOTHING MORE SENT: the first report was sent, the second not", lists no device, finds "no G29 to read", and ends. The wheel had switched. **The mend:** after a failed second write send nothing more, as now, but wait for the wheel as after a good one, say "the write reported a failure; the wheel came back / did not come back", and read it if it did. It writes nothing, so it adds no risk. A case with a stand-in that takes the switch and returns -1.

**LOW:** "the wheel is as it was" after a failed first write is more than is known: a write can fail by its time limit and still arrive. "Should be as it was" would do.

## X's `x-watch-report-case` (661f719c), over v5: GO (31 December, 22:45 UTC)

Two test cases, nothing else; READ whole. They hold the step my LOW on v5 named. MEASURED, Linux, over B's tree with v5: `[fast-1]` 33 passed and 1 failed as expected of 34, at `report()`'s own line and nowhere else. With `report()` made to print the red instead, the group goes red.

**Can its `[!shouldfail]` case pass for the wrong reason? (the lead's question; 31 December, 22:46 UTC)** Today it does not, MEASURED: its one failure is `Report.cpp:387`, and with that line printing instead of failing nothing else in the case fails. **But the line is not pinned.** Any other failure would satisfy it: with a false check planted beside the printed red, and with the row's script left out, it still "fails as expected". The other new case guards most of that: the same row not grown must pass `report()`, so a failure both share shows there. What is left is a failure that a grown median alone brings. **LOW, one case more closes it:** the median at 2.6 and the pooled 80 at 2.3 (not confirmed) must pass `report()` too; it does, tried here. Then the two rows differ in the pooled figure alone. The GO stands without it.

**Refiled as df08d6b0 with that third case: GO (22:50 UTC).** The difference READ: the one case, nothing else. MEASURED: `[fast-1]` 34 passed and 1 failed as expected of 35, at the watch's own line.

## B's `b-g29-probe-v4` (009b8235): GO, it may go to the owner; best with a longer wait (1 January, 00:24 UTC)

The difference from v3 READ whole; the real program with a pretended wheel driven on a terminal here (Linux). No wheel and no Windows here. B's 16 cases green, twice.

**My mend and my LOW are in, MEASURED:**

| What the pretended wheel does | What v4 does |
|---|---|
| takes the switch, and the write says it failed | waits, says it took "though the write reported a failure", and reads it |
| the second write fails, the wheel stays | says it is there as it was, and reads it |
| leaves and never comes back | says so, and to unplug it |
| the first write fails | sends no second, "should be as it was", exit 3 |

Two writes at the most in every run. Ctrl-C, another word and no answer as on v3, nothing written.

**LOW, which I should have raised on v2: five seconds may be too short a wait.** MEASURED: a pretended wheel that is back after 8 s is told "did not come back within 5 s, in either mode: unplug it", though it had switched. The program's own notice says Windows sets the wheel up as a new USB device; the first time that may take longer than 5 s (my judgement, not measured). Unplugging would undo what the trial was to see. `comeBackMs` at 30000 costs nothing when the wheel is quick, for the wait ends as it comes back. If v4 goes out as it is, tell the owner: when it says the wheel did not come back, leave it plugged in for half a minute and run `--probe-input --probe-wheel` again, without `--switch`; that sends nothing.

## B's `b-g29-probe-v5` (5ea06fee), over v4: GO, nothing left over (1 January, 01:43 UTC)

The difference from v4 READ whole: the wait, a line while it waits, and the last end's words; nothing that writes. MEASURED on Linux, the real program with a pretended wheel on a terminal: back after 8 s, it took and is read, at once; never back, 32.8 s in all, a line every 5 s, then to leave it plugged in and run again without `--switch`; Ctrl-C in the middle of the wait ends it at once. Two writes each time. B's 17 cases green, twice. No wheel and no Windows here. It lands as v4, then this.

## G's red night row, `first` / `exhaust.bypass` 0 to 1, by my own draws, before G's file (1 January, 02:30 UTC)

MEASURED by me, Linux: 24 seeds of all 45 rows on `sim` d872f13f (ce7e9cf2) and faccf7a1 (the window); then that row to 12 s, 24 seeds, on both and with `s1-wall-carry` laid on faccf7a1; then all rows with and without the carry, 12 seeds. The seeds are the case's recipe. A remake is a change of `cWall` on any pipe 48 to 77 in use, seen to 10 ms.

**1. The row, 2.5 s on, sharpest step typed over built: mean 0.935 (sd 0.214) and 0.852 (0.216).** A mean of four seeds leaves 0.70 to 1.30 on 1.8 % and 8.6 % of nights with nothing wrong. G's 0.901 and 0.840 agree.

**2. It is alone.** Settled, no other row's mean is clearly off 1, rms or sharpest (`mufKind` 0 to 1 reads 1.056, t 3.4, at the edge of chance over 180 figures). No other row's sd is over 0.141, and none goes red by chance more than 1 night in 1000. Other rows do have remakes in their windows (the hot vee's every time); they do not tick so there.

**3. The cause is S1's: the tick of a wall designed again.** From 2.5 to 4.5 s on, both `sim`s:

| | |
|---|---|
| Built runs sharper than 1.25e-4 | 39 windows, **all 39 with the sharpest sample within 25 ms of a remake** |
| The share of the time that lies so near one | 1 to 7 % |
| The same with `s1-wall-carry` | **none sharp**, with as many remakes; the row 0.967 (0.092), 0 of 24 outside |

**4. A LATER HOUR: 5 s on is good, 7 s on is worse than today.** A switched engine ticks too, later:

| s on | ratio, ce7e9cf2 | ratio, the window | outside 0.70 to 1.30, of 24 each |
|---|---|---|---|
| 2.5 | 0.935 (0.214) | 0.852 (0.216) | 5, 5 |
| 3.0 | 0.866 (0.203) | 0.842 (0.204) | 7, 9 |
| 4.0 | 0.983 (0.100) | 0.948 (0.156) | 1, 2 |
| **5.0** | **1.000 (0.069)** | **1.015 (0.096)** | **0, 0** |
| 5.5 | 1.013 (0.082) | 0.993 (0.080) | 0, 0 |
| 6.0 | 0.994 (0.081) | 1.019 (0.068) | 0, 0 |
| 7.0 | 1.583 (0.549) | 1.493 (0.639) | 14, 11 |
| 7.5 | 1.389 (0.648) | 1.413 (0.554) | 8, 9 |

**My judgement:** for this row read the sharpest step at 5 to 6 s on, centred on 1, with no allowance. The quiet stretch is some 1.5 s wide and is the tick's, not a law: the case should say so, so that whoever finds it red after a file that moves the walls' clock looks there first. Once `s1-wall-carry` lands any hour does.

**5. Half a second on** some rows are off 1 that the case does not name, all inside its bounds: rms into `mufKind` 2 from 1 0.963 and from 3 0.984; sharpest into `crossKind` 2 0.90 to 0.94, `mufKind` 0 to 3 0.92.

## HEAT's refiled `heat-same-engine-v3` (dcad2310) and `heat-one-road-v3` (7912f03d): GO, both (1 January, 02:58 UTC)

Laid over main 0429792f with `heat-predict-start`; Linux. The differences from the forms I read before READ whole.

**Form A, v3.** My three are in: the seed rule reads every file git knows, `host/test`'s `Scenario::seed` writes `line`, and a case pins cylinders 1 to 4 of `default`, `first` and `default` in thin air. `[same]` green, 8 cases. It lays plain on the window's tree too, and its rule is green there. **For the order:** it changes `RebuildKindTest.cpp`, which G is rewriting; there a seed must write `line` beside `noise.rs`, whichever lands second.

**One road, v3: it does more than v2, in the host.** A fresh engine that fails as it starts was given up for good ("restart the application"). Now it is tried again each quarter second until it starts, its first words kept, and after eight failures it says so. READ: sound; words and counts are cleared by the start that works.

- **MEASURED, the new fault case: 24 of 24 green** in processes of their own, some 20 s each; the three one-road cases green.
- **The case holds the retry:** with it taken out, 14 of 16 runs are red, at START put right (:261). Two of 16 pass, so the fault is a race and one green run of a broken host is no proof.
- Not tried: a program that can never start, beyond the words' own case.

**CORRECTED (1 January, 03:18 UTC): my 24 draws of the 45 rows are not a second set.** Both G and I followed the case's recipe for its seeds, so they are the same draws as G's 24, to 5e-6 (G compared 17,280 values). They confirm G's figures across two machines and say nothing more of the spread. What stands as my own: the timing of the steps and the walls, the run to 12 s, and the rows with and without the carry. Seeds 1000 and up, which neither of us had used, are being played now.

## HEAT's `heat-switch-keeps-v2` (94c04a54): GO (1 January, 03:18 UTC)

Laid on the window's `sim` faccf7a1 and `h2-opened-parts-v2` (without IE-3's two and P's keys, which touch no `sim`); `sim` 283084f0 as HEAT says. Linux. The difference from v1 READ whole; my three points are in. It does more than v1: the manifold steered for half a second after a cam model's flip, the idle handed over between the ECUs, 10 ms more silence where pipes are cleared, and only a step that is a flip alone keeps the engine.

MEASURED, all against the tree beneath it:

- **Nothing flipped:** 305 of 305 files the same to the bit.
- **480 flips each side,** at idle on eight builds, none of them in HEAT's night case (tractor, blown V8, V10, VR6, three-cylinder, kei, two motorcycles), and at full load on the dyno and on a little pedal on four: **none stops; none falls more than 2 % of the idle below today's remake, none flares more than 2 % over it.** At full load the crank is steadier than today (the V12's cams: 4.97 for 5.18 of its idle). The steered manifold never went over what today's remake reaches.
- **Flurries:** 84 runs of 40 random flips on seven builds: none lost, stuck, silent, faulted or dead.
- **HEAT's seven day cases green; each of the four new parts is held:** the manifold out 4 red, the hand-over 1, the step's question 6, the 10 ms 2.

Not done here: its night cases, driving in gear, HEAT's 305 openings, any listening.

## B's `b-bake-lowered-early` (18fccce5): GO (1 January, 04:00 UTC)

One test case, READ whole; laid over main 0429792f with HEAT's form A v3, predict-start and one-road v3, Linux. The bake's own thread lowers itself in its first line, and only that thread says "Baking" or "Checking" (READ, `Bake.cpp`), so the count is final when the case reads it. MEASURED: green three times, 9 to 10 s beside other work; **green over a cache folder that holds the six's finished bake, where today's form waited 300 s and went red**; with the lowering taken out of `coordinator()`, red at the device half (0 for 1). Given up, and said in the file: a lowered bake is no longer timed to its end here.

## G's `g-rebuild-row-hold` (7e563dd4): GO (1 January, 04:20 UTC)

Tests only, one case of `RebuildKindTest.cpp`; READ whole; laid on the window's 25 (`sim` faccf7a1), Linux. Data: `probes/ver-s-rebuild-row/`.

**1. The lines, on draws that are nobody's but mine.** Seeds 1000 to 1023 (the bypass to 1047), which G had not seen and got only after filing; the bypass, the two rows I had named worst, and five by a die; both `sim`s; held against the lines as the filed code reckons them, six seeds a night. MEASURED: **0 of 320 night readings out.** Resampled, my eight rows together go red on 0.004 % (ce7e9cf2) and 0.023 % (the window) of nights. G's "under 1 in 2000" for all 45 agrees.

**2. The row is restated, not loosened.** At 5 s on it reads 0.999 (0.067) and 1.008 (0.091) on my seeds: the mean stands at 1, and 0.70 is the others' bound. Today's hour reads 0.876 and 0.878: the same on both `sim`s, so the window moved nothing.

**3. The case itself, MEASURED, each run whole:**

| | |
|---|---|
| The window's `sim`; ce7e9cf2's | green; green |
| Break: no switch made at all | **45 of 45 rows red,** 42 by flags, first's converter 1 to 2 and 2 to 1 and the four-cam's crossKind 0 to 2 by the sound alone, the last **only by the new tight line** (1.059 for 1.020) |
| Break of my own: a pipe once packed keeps its packing's figures, every flag right | **6 rows red** by the sharpest step alone (0.44 to 2.51); no flag differs |

The second break is the fault the sound is there for, and G had none of its kind: the 30 % line earns its place. G's b2 to b10 I did not repeat.

**4. The two stated limits: acceptable, as stated and with the card.** bR (a remake to the same gas) is no fault. bW is a true gap against the row's name: a switched engine whose walls suit another gas is NOT the one built from the start, and the row is green. I accept it because what it hides is small by G's figures (at 30 % in sound speed the level moves under 1 %, the sharpest step 17 to 23 %), because the case says it in plain words, and because a check of the walls' own fields, as the flags are read, is the right instrument and not a tighter ear. Condition, which is G's own: `g-wall-design-check` stands before `s1-wall-carry` lands, for that file changes how walls are made. I did not repeat bW.

**5. The night:** four runs side by side here took 677 to 697 s each. G's +91 to +112 s is not checked; with built runs shared it is 402 runs for 360, twelve of them longer, which fits.

**LOW, comment only:** "VER-S's 1.000 (0.069) and 1.015 (0.096)" are seeds 0 to 23, G's own draws again. My own are 0.999 (0.067) and 1.008 (0.091), 48 seeds. To be put right when the file is next opened (HEAT's re-lay of form A, or the carry).

## N1's `n1-shared-port-idle-count-v2` (21912ff4): confirmed, only the tag moves (1 January, 06:51 UTC)

Against 2f96c9e1: the test's tag `[rotaries]` added, and the places that follow from the file beneath (commit id, index line, two line numbers). MEASURED on N1's stack, laid here and right to the hash: the 32 on 0e841ee6 (tree 9870ef29), window (B) to row 4 (`sim` 60f4ffdd), then `n1-shared-port-4` and this (`sim` 1323653f). By `ctest -N` and the entries' own filters the case runs once, in the night entry **`core: the idle's rotaries, one process`**, and no longer in "the full forms". That entry run whole: green, 236 s of its 1800 (this case 131 s, 0 solves on all twenty rows; H2's 105 s).

**For the push of window (B):** two of its night entries, `core: the idle's rotaries` and `core: the idle's aircon`, are in neither list of `tests/night-parts`; the soak's first check goes red until they are dealt.

## G's `g-wall-design-check` (0366d9fa): GO WITH two small things: the bore, and a tag (1 January, 06:58 UTC)

Tests only; READ whole against `Duct::wall`; laid on the window's 32 (tree 9870ef29), Linux; each broken `sim` laid over the tree by a private mount. It closes the limit G and I had named, but for one of the five things a wall is made of.

**To mend: a wall made for another BORE is green.** A wall is made from the gas, the length, the outside's pressure, the bore and the rate. The case holds the first three against the pipe as it stands; the bore and the rate it only hands on to the shelf's reckoning, as the wall itself recorded them. MEASURED, a break of mine in which the remake keeps the first bore it was made for: **87 of 296 pipes carry a wall of the wrong bore (a 52 mm pipe with a 64 mm pipe's), and both cases pass.** The same break in the length: red on 17 of 20 runs. The mend: `|diam - dWall| <= 1e-5` and `rateD == rWall` beside the length. On whole engines both hold: 0 misses in 35,520 pipe readings, with and without the carry.

**To mend: by day the case runs nowhere, and the tree goes red for it.** Its tags are `[exhaust][engine][wall]`, without `[part-1]` or `[part-2]`, so neither `exhaust.engine-1` nor `-2` takes it. MEASURED: `exhaust.engine-all`, the entry that guards this, FAILS and names it. One tag mends both.

**The rest holds, MEASURED:**

| | G's check |
|---|---|
| The window's `sim`, ten rebuilds typed and built, six seeds of mine (1000 to 1005) | 0 of 120 red |
| `s1-wall-carry-v4`'s `sim` (a4aa026b), the same | **0 of 120 red** |
| Shelves made for a sound speed 0.3 % off, the design recorded right | 20 of 20 red |
| for a length 1 % off | 20 of 20 red |
| for a bore 1 % off | 20 of 20 red |

- **The harness's shelf is the sim's own code** (READ: it sets a pipe's five figures and calls `Duct::wall`). So a fault in the design's formula itself, the same everywhere, is not this case's to see; that is the reference test's.
- **The bounds have their reasons:** the gas came within 1.500 m/s of its wall's at the most in 35,520 readings, every 0.1 s after the rebuild, where the rule remakes at 1.5: 3.0 is twice that, some 0.5 % in sound speed. The length 1.0 mm for 2.0.
- An honest miss: I first thought the bore's place in the remake's rule was the hole. Taken out, it changes nothing in these ten rebuilds, for the gas or the length always moves with the bore.
- **For the push:** the night case is a new entry, to be dealt to a `tests/night-parts` list.

## HEAT's `heat-same-engine-v4` (a503baca): GO as a re-lay; and a gap in the form itself that I missed in v3 (1 January, 07:12 UTC)

Laid on the 32 (tree 55cca74b, HEAT's to the hash) and, for the meeting, over window (B) (`sim` 5ca6174a; with the glide's first form, for its v2 is not on the branch). Linux.

**The re-lay.** `sim/` is v3's to the letter. The tests moved by what the lay needed: N1's two seed writes, two Benches in scopes of their own, the flip-and-back case asking a remake of `boost.kind` alone; and one new case, a kept player's reset takes `line` back. READ whole. MEASURED over (B): its cases and the flips' day cases green together (10 and 9).

**Breaks, over (B), MEASURED:** the biases drawn from the engine's noise again, 8 of 10 cases red; the pressure left out of the seed, 1 red; the two seeds changed about, 1 red. **Mine, where the form meets a flip** (`remodel()` draws the biases anew): one of the form's cases red, and one of the flips'.

**THE GAP: a build on start-up's own dials, edited as it runs, is not the engine it is when opened so.** MEASURED, the cylinders' biases after an edit on the running engine against a fresh open of the same build:

| The edit, on `default` | After it | After the key off and on |
|---|---|---|
| size 5.76 to 6.34 L | **another engine** | **another engine** |
| the outside's pressure to 0.9 | **another engine** | **another engine** |
| the air 12 K warmer | **another engine** | the same |
| bore over stroke; compression | the same | the same |

On `first` every one is the same. `spreadSeed()` has two seeds, one for start-up's own dials. Those edits are taken in place and draw nothing, so the engine keeps the first seed, and the same build opened from a file gets the second. A person meets it so: the program's own V8, its size dragged, saved, and opened again: the cylinders differ among themselves by up to 2.5 % otherwise than before. It concerns every build that has start-up's dials (by HEAT's page 118 of the shipped files); no edit of an angle, for the glide wants a custom layout, which has the second seed already.

It is no worse than today's `main`, which did the same, and v4 changes nothing in it: no reason to hold v4. But "a build is the same engine however it was reached" is not true of these. **The plain cure is one seed for all.** It changes the sound and the tables of those builds once, by what one draw differs from another, and the values bake is the moment when that costs least. The lead's to rule; until then a Known, written in the form's page and in `spreadSeed()`'s comment.

**`g-wall-design-check-v2` (e0bf0a53): GO, nothing left over (1 January, 09:26 UTC).** The difference READ: the bore and the rate beside the length, the day case tagged `[part-1]`, the comment. MEASURED on the 32, day and night cases together: green on the window's `sim` and on `s1-wall-carry-v4`'s; the remake that keeps its first bore, green on v1, is red on 20 of 20 runs; the first length 17 of 20; the wrong gas by 0.3 % and a wrong rate 20 of 20 each. `exhaust.engine-all` green, and `exhaust.engine-1` runs the day case. **So my condition on `g-rebuild-row-hold` is met: `s1-wall-carry` may land behind this file.** The night case is a new entry for `tests/night-parts`.

## HEAT's `heat-duck-stopped` (e8a40b6a): GO for my part, `SimHost.cpp` and its case (1 January, 10:00 UTC)

Laid on window (B) as I could: the 32, then opened-parts v2, switch-keeps v2, conditioner v3, rotary idle, size-alone, duck v2, glide v2, IE-3's case; without L's trim. Linux. The host's four lines READ: where the host plays a stopped engine's silence it now puts the duck's state to rest, so nothing waits for a fall that no longer comes.

**MEASURED, 245 meetings on the stand-in, a stop by three faults at every stage of the duck** (each 5 ms from the opening to 0.85 s after it: the fall, the silence, the rise and past it; opened again once stopped; stopped first and then opened; opened between the faults):

| | With the mend | Without |
|---|---|---|
| An edit set while it stands is taken, nothing is heard in the stop, the next start is heard within 50 ms and runs | **245 of 245** | 138 of 245 |

Without it 37 of the 245 held the edit back: 2 with the stop in the first 5 ms after an opening, and 35 where a build was opened again once the engine stood stopped, or between the faults, a wider door than the one on HEAT's page. And the start was late, some 200 ms, for a stop anywhere in the silence, not in the fall alone. HEAT's case is red without the mend, and the duck's other day cases are green with it (11 cases).

The other three parts are others' to read: the glide after an opening (VER3), the pick's memory (VER-G), the calls of 64 and 4096 (D).

## HEAT's `heat-spread-in-place` (3ea0cc4d): GO (1 January, 11:05 UTC)

Laid behind form A v4 on window (B) with the duck's mend, without L's trim; Linux. READ whole. It cures the gap I found in the form, with no seed changed.

- **MEASURED, my table of this morning again:** on `default` a size or a pressure changed as it runs gives now the cylinders of the same build opened; bore over stroke and compression as before; the air's temperature from the next start, as ruled.
- **305 of 305 shipped files the same to the bit** as without it.
- **No click where the dials cross:** the size moved by 2 mL, 40 mL and 1.24 L on `default`, idling and on a pedal, free and held, four moments each: the sharpest corner of the next 0.4 s is 0.18 to 1.06 of the sharper side's beside 0.18 to 1.23 without the file, but for one row of 3.35 that is the same in both (the 1.24 L step itself).
- **A worry of mine that does not hold:** the running engine goes by the air it last took; a remake with the air moved meanwhile does not fall back to the old cylinders (three roads).
- **Breaks:** the redraw out, 2 red; the redraw by the dial's air and not the engine's, 1 red.
- **`AirTest.cpp`, item 15's new witness** (a mark that only a configure wipes): right, and it bites: an engine made again by a pressure turns it red (my break).

## HEAT's `heat-one-road-v4` (ec21f979): GO (1 January, 11:05 UTC)

On the same tree. Against v3 READ: in the code only `prepare()`, where the silence is cleared and a restart asked for where no engine could be made; the rest is cases.

- **MEASURED:** its twelve guard cases green. `prepare()` asking for no restart, 1 red; leaving the silence standing, 2 red, both at the case of the audio device opened again.
- **400 random sequences of 25 steps** on the stand-in (openings, faults, edits, the device opened again well and at a rate where none can be made, keys, pedals; 3527 stops): after the fault is put right every one runs, takes an edit, is heard, and is silenced and heard again by the next opening. This shows that nothing stays stuck for good, and no more: with either break above it stays green too. What guards the two lines is HEAT's case.
- The retry itself is v3's: 24 of 24 then; not played again here.

## HEAT's `heat-build-whole` (5b10d997): NO VERDICT YET, stopped at the pause (1 January, 12:08 UTC)

Laid behind `heat-one-road-v4`. My part: the queue held back while one call writes (`Commands.h`, `Build::Whole`), the Spec as asked kept beside the instance's (`Live::asked`), and the case in `OpenDuckTest.cpp`. Nothing below stops the file so far.

**MEASURED**

- **The queue alone, under the thread sanitizer:** two writers, holds inside holds, 40,000 groups: none seen in part, none torn, none out of order, no report. With a ring of 64 places (726,838 refusals): none torn, none out of order.
- **Random use on the real engine** (five builds; switches turned with another field of their section written 0 to 4 blocks later, edits, undo, redo, loads, the device opened again, keys): 100 runs of 60 steps, 41,300 settings compared, 0 not the document's, 0 switches in use not as asked.
- **The control:** the laying of the whole section from `asked` taken out, 40 runs: 58 of 16,520 settings not the document's. So the probe sees the fault, and that part of the mend is what cures it.
- **Cases:** `[whole],[guard],[commands]`: 18 cases, 0 failed.
- **One small gap (LOW):** a `spec.` field given by `LoadOptions::afterFirst` is lost at the next write to its section: compression 8.25, and 10.00 after the bore was set. The same by `hold` or `initial` stays 8.25. `asked` is taken before `afterFirst` is written. READ: nobody in the tree gives `afterFirst` a `spec.` field. A line in its comment would do, or `asked` taken after it.

**READ, not measured (LOW):** `Build::angled()` tells by `taken()` which block took an edit. While the queue is held a block may pass without taking, so two angle writes of one held call could be judged apart while the engine sees one step. The chance is some microseconds in a block of 10 ms.

**NOT done:** the control for the `holdModel` lines and for the hold itself on the real engine; `[open]~[nightly]`; the census of the simulator; a change of quality in the random use.
