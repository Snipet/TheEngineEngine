# X-068's first soak read (run 46190870701 on 7c9f9b44): the four questions (X, 28 Nov)

The first soak under the restated judge was red. 21 combo rows failed outside Known.h, on 18 tests, out of 2695 rows
(116 of them held by Known.h). The lead asked four things before any judge change or test push. This page answers them.
It is docs only, so it starts no run. The figures come first; my own view is a separate section at the end.

**Sources.**
- The soak's kept test log, from artifact tests-linux-x64-soak.
- A local run of all 138 nightly cases on 9ed9adef (sim 22314cde, content d17e3b18), 22:56:57 to 23:55:04 UTC: 104
  passed, 14 skipped, 20 failed.
  - It used a local-only debug build that prints each window's bound, its basis, the by-time reading, the whole-run
    bound and the reference's worst event window. The build changes no figure and is not pushed.
  - Its counts reproduce the soak's: pull 272, tour 235 and flip 23 rows with a by-time window.
- A second local-only build that also prints each by-time window's highest reference copy, for item 3's time basis.
- Every figure is one nominal draw unless it says otherwise.

**Predictions** (written 22:55:52 UTC, before any read beyond the failure list), and how they came out:

| # | prediction | result |
|---|---|---|
| 1 | 2 check-name mismatches in this log | held: 2 |
| 2 | targets by time at events the reference doesn't share; all pass under the whole run and the reference's worst event | held, but two flip windows on the turbo six fail the whole run too (X-053's rows, already held) |
| 3 | 10 to 25 % of reference event windows with the nominal over twice the lowest | wrong: 2.8 % of windows (any copy, not only the nominal) |
| 4 | by-time names mostly shift 3-2, lift and limiter, over 90 % of windows | held: 100 % on the tour and the pull |

Separately, my silent-records prediction for tonight was 150 to 250 silent of 300 to 400 played. The local run reads
**139 of 241**: wrong on M, since fewer records apply per played row than I counted.

## 0. Which reference judges each scenario, and whether it plays the same script (the lead's first column, 23:56)

| scenario (the row's label) | the case's script | its reference | same script? | rows | FAILED tonight (local) | the bound before X-068 (that reference's whole run) | windows over: restated / whole run | own reference's cost (5 copies a build) |
|---|---|---|---|---|---|---|---|---|
| tour, pull, launch, cold (generator) | the scenario | referenceBound(build, kind), every switch off | yes | 2205 | 7 | (the same reference) | | |
| tour, pull (corpus, shipped pulls, tractor) | the scenario | corpusReference: the build, every switch off | yes (a lever-driven box's reference drives on its presses) | in the above | | | | |
| X-003 | the cold start | referenceBound(b, Cold) | yes | 1 | 0 | | | |
| launch-control, dog-box, wet-*, limiter-0..3 (TargetsTest) | each its own timeline | its own baseline, the SAME timeline with the switches under test off (`baseline` / `bangBaseline`, played in the case, never stored) | yes, same script; but the baseline's car (car.model 0) is not the case's box (no dog box, no traction control), so its limiter and cut episodes are not the case's | 10 | 5 | (its own baseline's whole run) | | 0 (already its own) |
| flip | the flip timeline (shifts at 3.0 and 7.0 s, flips at 5.0, 6.5, 8.0, 9.5 s, off at 12 s) | referenceBound(build, Pull) | NO | 23 (v8 11, turbo six 12) | 6 | v8 3.91, turbo six 2.67 | 8 / 2 (the 2: X-053's held rows) | about 13 s a build: 26 s (52 s counting flip-all-at-once's timeline apart) |
| step | each section's options stepped while revving in neutral | referenceBound("v8", Tour) | NO | 10 | 0 | 3.94 | 0 / 0 | about 18 s a section, under 180 s |
| boost-extras | the turbo pulling, anti-lag and nitrous switched | referenceBound("turbo-six", Pull) | NO | 2 | 0 | 2.67 | 0 / 0 | about 12 s |
| dyno | the engine dyno at 3000 rpm, full throttle from 3.5 s | referenceBound(build, Tour) | NO | 16 (6 builds) | 2 | 3.08 to 4.68 by build (turbo-v8-dual 4.53) | 2 / 0 | about 9 s a build: 54 s |
| short-key | the key let go early | referenceBound(build, Tour) | NO | 12 (6 builds) | 0 | 3.08 to 4.68 | 0 / 0 | about 6 s a build: 35 s |
| X-001 | the custom engine over the default build | referenceBound("v8", Tour) | NO: another build and another script | 1 | 1 | 3.94 | 1 / 0 | about 9 s |
| load | builds loaded over each other while running | the step alone (no excess bound) | n/a | 2 | 0 | | | |
| random, corners (the fuzz) | random Specs | none (the step alone) | n/a | 412 | 0 | | | |

- The cost column is five copies of the scenario's own script at its length and the rows' mean core share (17 to 20 %).
  All the other-script scenarios together come to about 6 minutes of a process a soak, about 1.5 minutes of soak wall
  at 4 in parallel. They would be kept in the store like any reference.
- **Under the whole-run bound they had before X-068**, the other-script scenarios have 2 windows over, both X-053's
  held flip rows on the turbo six. Under the restated judge they have 11: the flips 8, the dyno 2 and X-001 1.

## 1. Check names: a record whose check is not the one the judge emits

**The soak's log gives 2**, and the local run gives the same 2. Both are at shift 2-3 on the turbo V8's pull, where
the judge emits `click-shift-cut` and Known.h records `click`:

- engine.custom+car.model+sound.model / turbo-v8-dual / pull: X-072. X-036's `dc` entry on the same row is a
  different check and not a mismatch.
- boost.model+fuel.model+car.model / turbo-v8-dual / pull: X-048.

**Why.** Both rows hold car.model. The car's own shift cut (car.flags 32) puts a window "at an upshift's cut", so the
judge names the failure click-shift-cut. The shift-cut ruling accepts that only for ecu.model without fuel.model, so on
these rows it needs a record under that check. This is the same mismatch as the "all" record dropped at 90dd7ff9.

**Candidates, not proved.** These records could emit click-shift-cut on copies the nominal draw did not show: 17
records with check `click` at an upshift (or with no event) on pull rows holding car.model.
- X-072: 12 records on the turbo V8's pull.
- X-030: 3 records on the turbo V8's pull.
- X-048: 1 record.
- X-043: 1 record (event-less, on the turbo six).

Each is read only by its 17 copies with [.boundproof]'s `check` field. Nothing is fixed here.

## 2. The rows asked about: one nominal draw each, every window over its bound

The table lists each row's windows over their restated bound, with the reading under three bounds:
- "by time": the restated judge's reading where the reference lacks the event name, the reference's worst step over the
  same span;
- "whole run": the bound before X-068;
- "any event": twice the reference's lowest worst window over all its events.

| row | windows over | events (basis) | nearest-over window: excess / bound | whole run | any event | pass under whole / any |
|---|---|---|---|---|---|---|
| engine.custom / defaults / X-001 | 1 | cut (event) | 3.31 / 3.30 at 9.202 s | 3.94 | 4.82 | 1/1, 1/1 |
| none / turbo-v8-dual / dyno | 1 | the rest (event) | 3.65 / 2.67 at 8.402 s | 4.53 | 4.81 | 1/1, 1/1 |
| ecu.model+car.model / v8 / dog-box | 7 | limiter 4, shift 1-0, shift 2-0 (time); lift (event) | 3.65 / 1.64 at 6.583 s (shift 2-0) | 5.89 | 5.89 | 7/7, 7/7 |
| ecu.model+car.model / v8 / limiter-1 | 1 | limiter (event) | 3.75 / 3.24 at 6.803 s | 5.54 | 5.54 | 1/1, 1/1 |
| ecu.model+car.model / v8 / wet-traction-on | 20 | limiter (time) | 2.45 / 1.69 at 4.106 s | 5.54 | 5.54 | 20/20, 20/20 |
| ecu.model+car.model / v8 / wet-rolling-traction-off | 22 | limiter 20 (time); shift 1-2, the rest (event) | 3.59 / 1.55 at 4.588 s (shift 1-2) | 5.54 | 5.54 | 22/22, 22/22 |
| ecu.model+car.model / v8 / wet-rolling-traction-on | 2 | shift 1-2, the rest (event) | 4.03 / 1.55 at 4.585 s (shift 1-2) | 5.54 | 5.54 | 2/2, 2/2 |
| flip intake.model / turbo-six | 1 | flip (time) | 2.64 / 2.40 at 5.035 s | 2.67 | 3.16 | 1/1, 1/1 |
| flip valve.model / turbo-six | 1 | flip (time) | 2.64 / 2.40 at 5.035 s | 2.67 | 3.16 | 1/1, 1/1 |
| flip boost.model / turbo-six | 1 | flip (time) | 2.65 / 2.46 at 9.524 s | 2.67 | 3.16 | 1/1, 1/1 |
| flip engine.wallHeat / turbo-six (X-053, held) | 1 | flip (time) | 2.91 / 2.40 at 5.035 s | 2.67 | 3.16 | 0/1, 1/1 |
| flip exhaust.model / turbo-six (X-053, held) | 2 | flip (time) | 2.94 / 2.40 at 5.038 s | 2.67 | 3.16 | 1/2, 2/2 |
| flip engine.custom / v8 | 1 | flip (time) | 2.18 / 2.07 at 9.693 s | 3.91 | 3.91 | 1/1, 1/1 |
| flip engine.wallHeat / v8 | 1 | flip (time) | 2.28 / 2.07 at 9.688 s | 3.91 | 3.91 | 1/1, 1/1 |

These are my nominal plays on 9ed9adef. They differ from the soak's on two rows: the dog box has 7 windows over here
against 5 there, and wet-rolling-traction-on has 2 against 1. Both are scenarios whose ECU and traction events start
at the run's own times.

**The targets' failing windows** (the lead's ask, 00:01). Each target is judged against its own baseline: the same
timeline with the switches under test off. That is the same script, but the baseline's car (car.model 0) has no dog
box and no traction control, so it is a different machine.

| scenario | event | windows over | the name in the baseline? | by name | by time | the baseline's whole run | excess | under the whole run |
|---|---|---|---|---|---|---|---|---|
| wet-traction-on | limiter | 20 | no | - | 1.53 to 1.73 | 5.54 | 1.63 to 2.45 | 20/20 |
| wet-rolling-traction-off | limiter | 20 | no | - | 1.43 to 1.77 | 5.54 | 1.56 to 2.48 | 20/20 |
| wet-rolling-traction-off | shift 1-2 | 1 | yes | 1.55 | 1.55 | 5.54 | 3.59 | 1/1 |
| wet-rolling-traction-off | the rest | 1 | yes | 1.76 | 5.54 | 5.54 | 2.28 | 1/1 |
| wet-rolling-traction-on | shift 1-2 | 1 | yes | 1.55 | 1.55 | 5.54 | 4.03 | 1/1 |
| wet-rolling-traction-on | the rest | 1 | yes | 1.76 | 5.54 | 5.54 | 1.83 | 1/1 |
| limiter-1 | limiter | 1 | yes | 3.24 | 2.29 | 5.54 | 3.75 | 1/1 |
| dog-box | limiter | 4 | no | - | 1.70 | 5.89 | 1.81 to 2.13 | 4/4 |
| dog-box | shift 2-0 | 1 | no | - | 1.64 | 5.89 | 3.65 | 1/1 |
| dog-box | shift 1-0 | 1 | no | - | 1.81 | 5.89 | 1.94 | 1/1 |
| dog-box | lift | 1 | yes | 1.15 | 5.89 | 5.89 | 1.22 | 1/1 |

- **The emergent events are the ones the baseline does not have at all:**
  - the wet road's limiter episodes (rev and traction cuts on a spinning wheel);
  - the dog box's limiter;
  - the dog box's changes into neutral (2-0 and 1-0, which no script command asks for).

  By time they meet a quiet stretch of the baseline. Against its whole run every one of them passes.
- **The scripted events the baseline has by name:**
  - the 1-2 upshift on the wet rolling start, 3.59 and 4.03 against 1.55: the same command, but the case's car slips
    and the baseline's car has no traction control;
  - limiter-1's limiter, 3.75 against 3.24;
  - the dog box's lift, 1.22 against 1.15.

**Scripted or emergent, and where the reference came from.**

- **The targets** (dog-box, limiter-1, wet-*). The reference is TargetsTest's own baseline (`baseline` or
  `bangBaseline`): the same scenario with the switch under test off, played in the case itself, never stored.
  - Their limiter windows are EMERGENT: rev-limiter and traction cuts at times the case alone makes. The baseline has
    no limiter on wet-traction-on or wet-rolling-traction-off, so those windows go by time, against a quiet stretch.
  - Their shifts are SCRIPTED, but on a wet road the car's own slip moves them, so "shift 1-2" by name meets a
    baseline 1-2 that sits elsewhere.
  - The dog box's "shift 2-0" and "shift 1-0" are gear changes the case makes and the baseline does not. They are
    emergent.
- **The flips.** The flips are scripted (5.0, 6.5, 8.0 and 9.5 s). The reference is the generator's pull reference,
  every switch off, from the store or played in the job: the same build, but a different script, since the pull and
  the flip run's own timeline differ.
  - The flip window has no name in the reference, so it goes by time: the reference's pull over the same 0.3 s.
  - The flip run's shifts (3.0 and 7.0 s) meet the pull reference's same-named shifts at other times.
- **The dyno and X-001.** Different scripts under one name; see item 3.

## 3. The reference against its own bound

**The dyno row.** The case and the reference play DIFFERENT scripts.
- The dyno case starts the engine, holds it on the engine dyno at 3000 rpm from 3.0 s, and opens the throttle fully
  from 3.5 s.
- It is judged against `referenceBound(build, Kind::Tour)`, the tour's reference: free revs, the limiter and a blip.
- So its "the rest", full load at a held speed, is matched by name to the tour reference's "the rest", free running.
  It is not the reference failing its own copies.
- X-001 is the same pattern: a custom engine over the default build, its own script, against v8 / tour.

**Where one of the reference's own five copies exceeds twice the lowest**, from the reference sets alone. Store
format 2 keeps each copy's whole-run excess and its worst window per event name. The figures are the 58 sets the
local run kept; TargetsTest's baselines are not stored, so they are not counted.

| scenario | event windows (restated bound) | with a copy over twice the lowest | reference sets (whole-run bound, before X-068) | whose copies spread over 2:1 |
|---|---|---|---|---|
| cold | 10 | 0 | 5 | 0 |
| launch | 25 | 0 | 5 | 0 |
| pull | 72 | 3 | 11 | 1 |
| tour | 177 | 5 | 37 | 2 |
| **all** | **284** | **8 (2.8 %)** | **58** | **3 (5 %)** |

- **The eight event windows:**
  - turbo-six / pull, the rest: 1.58 to 3.29;
  - corpus tour cuts: turbo-four-20-gdi 1.08 to 2.50, straight-six-32-high-rev 1.43 to 3.93, air-cooled-flat-six-36
    1.51 to 3.90, supercharged-v8-62 1.88 to 4.35;
  - corpus diesel-20-common-rail / tour, the limiter: 1.19 to 3.12;
  - corpus pulls' shift 3-2: three-cylinder-10-turbo 1.15 to 2.41, boxer-four-turbo-unequal 1.14 to 2.30.
- **The three whole-run sets:** kei-660 / pull 1.39 to 3.35, kei-660 / tour 1.36 to 3.47, supercharged-v8-62 / tour
  1.67 to 4.35.

**By time** (the second local build, on the 67 nightly cases with a by-time window, 23:55:43 to 00:37:21 UTC). For
each window judged by time, the build reads the reference's lowest and highest copy over the case window's own span.
**In 1789 by-time windows, the highest copy is never over twice the lowest.**

| scenario | by-time windows | highest copy over twice the lowest |
|---|---|---|
| pull | 822 (limiter 562, shift 3-2 259, shift 1-0 1) | 0 |
| tour | 235 (lift 233, limiter 2) | 0 |
| flip | 209 (flip 92, limiter 102, gear changes 15) | 0 |
| launch | 79 (limiter) | 0 |
| cold | 3 (cut) | 0 |
| the targets: wet-rolling-traction-off 252, dog-box 72, wet-traction-off 65, wet-traction-on 27, launch-control 25 | 441 | 0 |
| **all** | **1789** | **0** |

- The ratio of highest to lowest copy: median 1.25, 90th percentile 1.62, largest 1.82.
- Caveat on the targets' 441: their baselines are one run (`baseline`) or three (`bangBaseline`, the largest taken,
  halved). So "the reference's own copies spread" means little there; one run cannot spread at all.
- The flip windows are against the borrowed pull reference, and void as findings by the lead's ruling of 00:01. Its own
  reference (the flip timeline with no flip) is the steward's no-flip run: the V8's went over 2 of 17, the case copies
  spreading, not the reference's.

**So, on the reference's own copies:**

| basis | windows or sets | spread over 2:1 |
|---|---|---|
| by event | 284 | 8 (2.8 %) |
| by time | 1789 | 0 |
| the whole run, before X-068 | 58 | 3 (5 %) |

Where "twice the lowest of five" fails its own copies, it is at named events (the corpus tour cuts, a shift 3-2, one
"the rest", one limiter). It does not fail at the same span of the same run.

## 4. The windows bounded by time on the tour and the pull: which names the reference lacks

Counted over every tour and pull row of the local run:

| scenario | event name | windows | rows | the builds whose reference lacks it |
|---|---|---|---|---|
| pull | shift 3-2 | 259 | 211 | turbo-six (129), turbo-v8-dual (128), kei-660 corpus (2) |
| pull | limiter | 562 | 95 | v8 (438), flat-plane-v8-39 corpus (64), turbo-six (35), large-diesel (19), turbo-six-mild (5), tractor (1) |
| pull | shift 1-0 | 1 | 1 | |
| tour | lift | 233 | 230 | large-diesel (64), turbo-six-mild (63), turbo-v8-dual (56), turbo-six (50) |
| tour | limiter | 2 | 2 | |

**Why valve.model+ecu.model+car.model / v8 / pull reads its limiter by time** (the lead's ask, 00:01).
- The V8's pull reference, every switch off, never reaches its rev limiter: its upshifts come first, so its event list
  is cut, lift, shift 1-2, shift 2-3, shift 3-2, start and the rest, with no "limiter".
- With ecu.model and car.model on, the case reaches its limiter in first gear (its window at 4.690 s): an emergent
  event, at a moment where the reference is pulling through first.
- So it is judged by time against the reference's pull at that span: 2.89 against 2.73.
- Most of the pull's 95 by-time limiter rows are the same story: 438 of their 562 windows are on the V8.

**The reference event lists, from the soak log:**
- On the tour, turbo-six, turbo-six-mild, large-diesel and turbo-v8-dual have no "lift"; small-four, v8 and the
  corpus builds do.
- On the pull, turbo-six's and turbo-v8-dual's references have no "shift 3-2"; most pull references have no "limiter".

**Why the tour's lift is missing.** A sample belongs to the first event that covers it, in the order start, flip,
shift, limiter, cut, lift, and each limiter or cut episode runs 0.3 s past its fall.
- On those four builds the throttle's falls (8.5 s, and the blip's at 9.6 s) come while the reference is on its
  limiter and then in its overrun cut. So the reference's lift samples belong to the limiter and the cut, and no
  "lift" window is made.
- A case whose ECU ends those episodes sooner gets a lift window, and it is judged by time.
- That is caveat (4) of the review of 28 Nov, "overlapping events", and it covers 230 of the 235 tour rows.

## My view (separate from the figures)

**The fallback by time.** Fair where the case and the reference play the same script and the event is scripted. Not
fair where the event is EMERGENT or the scripts differ.
- **Fair: the flip.** It is the same timeline's moment, against a reference that runs through it.
- **Not fair: the tour's lift.** It is an artifact of window ownership. The reference does lift at that moment; its
  lift is merely owned by its own limiter and cut. So by time compares the case's lift with the reference's lift, its
  limiter and its cut all at once: like for like in time, but under another name.
- **Not fair: the limiters and the dog box's neutral changes.** These are emergent: the reference's same span is
  quiet, so the bound is the reference's quietest kind of window. That is where most of tonight's reds are.

**What I would propose, in order of how sure I am:**
1. **The reference passes its own bound by construction:** bound = max(2 x lowest of the copies, the copies' highest),
   in every window and on every basis. It moves nothing outside the rare windows counted above.
2. **An EMERGENT event the reference lacks** (a limiter or traction cut, a gear change the script did not ask for) is
   bounded by the reference's worst window over any of its events, not by the same span. The same span says how quiet
   the reference was there, which is not what the event is being asked.
3. **A lift owned by the reference's limiter or cut**: match it by name across ownership. Read the reference's own
   lift with ownership switched off for that one name, or bound it by the windows that own those samples. This needs
   its own measurement before it is ruled.
4. **A case played on a different script from its reference** (the dyno, X-001, the flips' shifts): it needs a
   reference on its own script, or the whole-run bound and a flag "not like for like". The case should not borrow
   another script's event names.

**On the targets** (the lead's lean of 00:01: by time only for an event the script makes; an emergent event the
baseline does not make at all is read against the baseline's whole run, and the row line says so).
- I agree, and the figures support it. Every emergent window over tonight passes under the baseline's whole run:
  - wet-traction-on 20/20;
  - wet-rolling-traction-off 20/20;
  - the dog box 6/6.
  Its quiet span is no measure of the event.
- The scripted events the baseline has by name are not touched by that rule, and two of them still fail:
  - the wet rolling start's 1-2 upshift, 3.59 and 4.03 against 1.55. That is the same command, but the baseline's car
    has no traction control, so its 1-2 is another machine's;
  - limiter-1, 3.75 against 3.24.
- One more thing for the ruling: the baseline turns off car.model with the switch under test, so it is not the same
  box. A truer twin keeps the case's car (dog box, traction control) and turns off only the ECU or the model being
  tested. I don't know yet whether TargetsTest's rule (the lead's, with card H) meant that; I say it so it can be ruled.

None of this is coded, and no test or judge change is pushed until the lead rules.
