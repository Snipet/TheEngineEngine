# A cam written across its range in one step (V, 24 Dec 2026)

## FILED, 30 Dec: `patches/v-cam-write.patch`

sha256 `4033bf310d820c552d613466c3895d21762afafbeb37a173ee7250f065cc62ac`, one commit (d0707ab9) over the tables' window's thirteen (the thirteenth `h2-continuous-lift` 1cd44211), by plain `git am`. For VER; then a simulator window with a bake of the keys. Sections 1 to 5 below are the study
of 24 Dec that led to it; where a number differs, this section is the later one.

**What it does.** Only the growth of the valve overlap is held to a rate: the *Cam* control 0.55 of its range a second upwards, the Lab's cams 25 degrees of overlap a second (`sim/valvetrain/lobes.fm`). A change that adds no overlap is taken as today.
So is any change on an engine that stands still, at a fresh start, and where the engine is configured again.

**A build loaded over a running engine** that needs no configure takes a cam with more overlap at the rate (the lead's ruling, 30 Dec: it is a write across the range like any other). Tried, and a case holds it:
`archetypes/small-block-57-carb` loaded over itself with an intake duration of 360 falls to 623 rpm at the least and idles on. Another engine loaded over it has its own cam at once.

### The two numbers, on the window's tree

**The Lab:** every one of 66 builds, each of four lobes thrown to its end, and the wild cam on the 31 archetypes, two instants:

| | no limit | 35 degrees/s | **25** |
|---|---:|---:|---:|
| Dead of 590 | 255 | 51 | **37** |

Then the 32 throws that killed at either rate, at four instants each, and each engine started on that cam to see whether it can run on it:

- **25 and not 35.** Eight builds that can run on their cam stop at 35 and not at 25: `archetypes/four-cam-v8-50` (both centres), `pushrod-v6-38`, `straight-six-twin-turbo-30`, `v6-35-na` (exhaust centre), `turbo-four-20-gdi` and `first` (intake centre),
  `twin-turbo-hot-vee-v8-40` (intake duration), `two-stage-cam-20` (the wild cam).
- **Not slower than 25:** 18 saves no further build outright, and stops `turbo-four-20-gdi` and `first` once each.
- **Four builds still stop at 25 on a cam they can start on:** `cams/hot-street` (H2's hunting cam, in 1 to 3 instants of 4), `cams/early-intake-closing` (3 of 4), and two with phasers, `archetypes/v6-35-na` (intake duration and centre) and `archetypes/v12-65` (intake centre; it
  started on that cam once of two). **`v6-35-na`'s intake centre is worse at 25 (4 of 4) than at 35 (0 of 4).** I did not trace it. S1's cam at rest may cure the two with phasers; **it is not filed, so this is to be measured again when it is.**
- The other 16 throws are cams on which the engine did not start.

**The control: 0.55.** H2's row and two others on its five engines, and 0 to 1 on all 60 builds that use it: at 0.55 and at 0.5 the same runs die, `engines/rotary-4` (H2's) and `v10.json` (which does not start at 0). 0.5 saves nothing. The least rpm on the five engines is 428 for 450.

### The price

- **A drag of the control over half a second lags 284 ms for today's 87,** and cannot be as today: it is as fast as what kills. A drag over one second lags 92 ms for 88 (computed; the case reads 97 with its blocks).
- A whole throw of the control takes 1.8 s; the largest throw of one Lab lobe 2.6 s; a duration 10 % longer about half a second.
- It holds at any speed, also where an engine at 5000 rpm would not need it.

### The checks, on the file as filed

- **The whole default tier: passed 1058, failed 1, skipped 0 of 1059.** The one is `host.sim.bakes`, the keys. No compiler warning; lint clean.
- **The nightly case: passed** (7 min): H2's row at 14 instants on five engines, and four archetypes with four lobes at three instants: 118 throws, none dead, the least 433 rpm.
- **A cam nobody touches:** `[.simhash]` equal on all 166 whole builds, against the same tree without the patch.
- **Breaks, 8, each red:** the limit out of the control; out of the Lab; an engine at a stand limited; the configure not told; downwards limited too; the second stage's overlap not counted; the tables made only at the end; the old fault of the floating drag; (made at 35, the cases have
  since only changed that number).

**The three Lab cases, restated** (each says so where it stands):

| Case | Before | Now |
|---|---|---|
| "a cam edited while the engine runs" | in within the run, valve shut | the bigger cam within the rate's time and two turns, not sooner; back again within two turns; every step with the valve shut |
| "a cam dragged while the engine floats" | each step within two turns | the same, on steps whose centres go out so that no overlap is added; then the centres back in, within the rate's time and two turns |
| "two stages: the second lobe dragged into float and out" | 400 ticks each way | into the float as before; out of it, which adds 30.5 degrees, with the rate's time |

**With the window's other patches:** over the thirteen and then `d-car-speed`, `heat-slow-states`, `g-junction-step` and `g-rebuild-glide` it goes in by plain `git am` (applied only, not run).

**Not done:** a car in gear or a load; macOS and Windows; listening.

---

Asked by the lead (21:04), found by H2 (`h2.md`, 13b). MEASURED unless marked READ or JUDGEMENT.
The valvetrain is package E's by its files' heads (READ); I took the question as it was sent to me.

## In short

- **Confirmed.** The cam put from 0.35 to 0.9 in one write kills the V10, V16, W12 and W16, 14 of 14 each (H2 has 10 of 14 on the V10: other instants). From 0 to 1 it kills **the default V8** too, and the 13 builds made on it.
- **It is wider than the control.** Half the shipped builds, every archetype among them, do not use that control but the Lab's cams. There a duration or a lobe centre typed far kills as well: 100 of 190 runs.
- **One cause:** the valve overlap grows faster than the idle can follow. Lift, the lobe's shape, port quality and any change that shrinks the overlap never killed.
- **I propose a limit on how fast the overlap may grow:** the control at 0.55 of its range a second, the Lab's cams at 25 degrees of overlap a second. H2's row: **0 dead of 70 on today's idle, 0 of 70 on H2's law.**
- **It does not save every Lab build:** 22 of 190 of those hard throws still kill, against 100 today. Most of the rest die by their phasers or cannot idle on that cam at all.

## 1. What exists today (READ)

| What a person writes | What spreads it |
|---|---|
| The *Cam* control (`valve.cam`, model Reference) | the dials' 80 ms filter (`kDial`, `engine.fm`): 95 % there in 0.24 s, whatever the change |
| The Lab's durations, lifts, centres, shapes, free valves' angles | **nothing.** A new table is made, and each cylinder takes it at its next shut valve: all within a turn or two of the cam |
| Valve sizes, port quality, number of valves | the same: a new table |
| The phasers' range | the phaser's own rate (200 degrees a second, asked by map or schedule) |
| Bore, stroke, displacement | the dials' 80 ms or N1's sizes in place; **S1's clock is to carry them.** Nothing here touches them |
| Two stages, a free valve, the second exhaust event turned On | switches: at once |

So S1's clock and this do not meet: no cam angle is on it.

## 2. The control: how fast an engine can follow

H2's law applied; one write or a straight ramp; warm idle. Dead of 14 instants, 0.35 to 0.9:

| | one write | over 0.25 s | 0.5 s | 1 s | 1 s, today's idle |
|---|---:|---:|---:|---:|---:|
| V10 90 | 14 | 14 | 14 | 0 | 0 |
| V16 | 14 | 14 | 14 | 0 | **8** |
| W12 | 14 | 14 | 14 | 0 | 0 |
| W16 | 14 | 14 | 14 | 0 | **9** |
| T-plane triple | 0 | 0 | 0 | 0 | 0 |

**The time grows with the change, so it is a rate.** The shortest ramp of those tried with none dead on any of the four (four instants each):

| Change | 0 to 0.5 | 0.35 to 0.6 | 0.35 to 0.75 | 0.5 to 0.9 | 0.35 to 0.9 | 0 to 1 |
|---|---|---|---|---|---|---|
| Shortest | one write | one write | 0.75 s | 0.75 s | 1 s | 1.5 s |
| That is, a second | | | 0.53 | 0.53 | 0.55 | 0.67 |

(0.7 to 1 is another matter: the W16 hunts at 0.7, down to 193 rpm as it stands, and died from there at every length tried, in 1 to 3 instants of 4.)

**All 60 shipped builds on this control, 0 to 1, two instants:** one write kills 19 of them; over 2 s only `rotary-4` still dies (H2's, known).
Not counted: `v10.json`, which does not start at a cam of 0; it lives through 0.35 to 1.

**Downwards nothing dies:** 1 to 0, 0.9 to 0.1 and 0.9 to 0.35 in one write, on six engines at three instants, 54 of 54 live.

## 3. The Lab's cams

Seven builds, each field in one write to the end of its range, two instants:

| Kills | Never kills (from what the build has) |
|---|---|
| intake or exhaust duration to 360; intake or exhaust centre to 60 | lift to 2 mm and to 20 mm; port quality to 0.5 and to 2; the lobe's shape; durations to 150; exhaust centre to 160 |

(The intake centre to 160 stops one bike, which does not start on that cam either.) All that kill make the overlap larger. The control does the same: 0 to 1 is 88 degrees of it.

Then every Lab build: one field thrown to its end, and, on the archetypes, a wild cam typed whole (both durations 340, both centres 85):

| Dead of 190 | today's glide | 35 degrees/s | **25** | 18 |
|---|---:|---:|---:|---:|
| one field | 50 of 128 | 20 | 13 | 10 |
| the wild cam whole | 50 of 62 | 15 | 9 | 7 |
| **All** | **100** | 35 | **22** | 17 |

**Who is left, looked into at 35 degrees a second, 24 cases:**
- **The phasers.** The V12 dies of nearly all of these, even over 6 s. With its phasers' range at 0 it lives through all four single fields. As the revs dip its cam map adds 40 degrees of overlap on top: S1's finding, whose cure is S1's "cam at rest near idle" (`s1-cam-rest.md`). The same frees the wild cam on the hot vee, the twin-turbo six, both 3.5 V6s, the GDI four and the three-cylinder.
- **Cams the engine cannot idle on.** Eleven of the 24 do not run even when started on that cam. No ramp can help.
- **A few are saved by slower still:** the four-cam V8, the pushrod V6, the hot vee's intake duration.

## 4. The proposal

**The overlap may grow no faster than a rate; everything else is as today.**

- **The control:** its 80 ms filter stays, and its step upwards is held to **0.55 a second**. One line in `engine.fm`.
- **The Lab:** the durations, centres and free valves' angles move together from where they stand to what is asked, so that the overlap grows at most **25 degrees a second**. A change that does not grow it is taken at once. A person changing both durations at once is seen as one change.
- **A stopped engine takes everything at once,** and so does a load.

**Why a rate and not N1's `clamp(change / rate, least, cap)` on a cubic.** It is the same law: the length is the change over the rate. But a cubic is begun again at each write of a drag, and would lag behind a hand where today's filter does not (JUDGEMENT: I did not try the cubic). The rate only acts when the hand is faster than the engine. The least is today's 80 ms; the cap is the range over the rate, 1.8 s.

**How it reads to a hand** (the control, 0.35 to 0.9; computed from the filter):

| | Half-way behind the hand: today | proposed |
|---|---:|---:|
| a write of 0.05 | 55 ms | 56 ms |
| a drag over 3 s | 88 ms | 88 ms |
| a drag over 1 s | 88 ms | 92 ms |
| a drag over 0.5 s | 87 ms | **284 ms** |
| one write | 55 ms | **500 ms** |

A drag as fast as half a second **is** held back, and must be: it kills the engine as the write does. On the Lab a duration 10 % longer (23 degrees) takes about half a second, where today it takes a turn or two.

**Two choices for the lead:**
1. **25 or 35 on the Lab.** 25 saves 13 more of 190 and makes the largest throw 2.6 s for 1.8. I would take 25.
2. **The control at 0.55 or 0.5.** 0.5 has more in hand (the V16's least 482 rpm against 428, 0.35 to 0.75) but a one-second drag then lags 120 ms. I would take 0.55, for "a drag by hand reads as today".

## 5. The trial (scratch, not a patch)

`probes/v-cam-write-trial.diff.txt`: `engine.fm` and two files of `sim/valvetrain`, some 120 lines, with 0.55 and 25.

- **H2's row in one write:** 0 of 70 dead on today's idle, 0 of 70 on H2's law. The lowest any engine fell in any of the control's rows at 0.55 is 428 rpm.
- **An engine whose cam nobody touches is the same to the bit:** `[.simhash]`, all 167 whole builds the same. The keys move all the same, as the source text does.
- **The default tier without the bakes, at 35 degrees: 1041 passed, 3 failed, of 1044.** The three are the Lab's own cases which ask that an edited cam is taken within two turns: "a cam dragged while the engine floats", "a cam edited while the engine runs", "two stages: the second lobe dragged into float". Each must be told the new promise, by its owner's word: a grown overlap arrives at the rate, still with every valve shut.
- **Not run:** the nightlies; the 25 through the tier; anything with a load, a gear or a pedal; listening. In the trial an engine at 5000 rpm is held to the same rate, though it would not need it.

**What the patch would need:** those three cases restated; H2's row at 14 instants on its five engines; a Lab archetype's duration and centre; a downward write and a stopped engine taken at once; a one-second drag's lag. It goes over `h2-idle-law`, in a window with a bake.

Probe: `probes/v-cam-write.cpp.txt`. Some 4600 runs, one engine at a time from its own start, 8 s of idle before the write.
