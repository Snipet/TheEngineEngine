# A cam written across its range in one step (V, 24 Dec 2026)

## PAUSED, 25 Dec (00:11 UTC, on the owner's word)

**The lead's ruling of 24 Dec, 23:19:** go for a patch in the form of section 4; its two rates to be chosen on the window's tree, S1's cam at rest included.

**Filed:** nothing. This page and the probes are on the branch.

**Half done: `patches/wip-v-cam-write-NOT-FILED.patch`** (sha256 7a4120d6...), one commit over the window's thirteen patches, in the lead's order of 23:20, on 83516c83. All thirteen go in by plain `git am`, and mine after them.
- **In it:** the limit (`sim/valvetrain/lobes.fm`, new, with both rates), the three Lab cases restated with what each held before, and five new cases in `CamWriteTest.cpp` (one a nightly).
- **Checked on that tree:** the four quick new cases and the restated ones pass. Nine breaks: each turns a case red, among them the limit taken out of either model and the old fault of the floating drag. No compiler warning; lint clean.
- **Not run on it:** the whole tier, the new nightly, the hashes of the builds nobody touches. (The scratch form of section 5 had its tier and its hashes.)

**The rates so far, on the window's tree WITHOUT S1's cam at rest:** 66 Lab builds, four lobes each thrown to the end, and the wild cam on the 31 archetypes, two instants, dead of 590: **51 at 35 degrees a second, 37 at 25.** Not a verdict: S1's cure is not in it.
- 25 saves some that can idle on the cam they are given: `archetypes/four-cam-v8-50` and `archetypes/pushrod-v6-38` (exhaust centre), `archetypes/twin-turbo-hot-vee-v8-40` (intake duration). By the lead's rule that points to **25**.
- It also loses a few that 35 keeps: `v12-65` (the wild cam), `v6-35-na` and `v6-35-twin-turbo-pickup` (intake centre). All three have phasers.
- The control's 0.55 against 0.5 was not yet compared on this tree.

**Next, in this order:**
1. S1's cam at rest over patch 3, when it is filed; the throws again at 35 and 25, and the control at 0.55 and 0.5. For each death, whether the build runs when started on that cam.
2. The rate chosen, in `lobes.fm` and in the two test files that hold it as a number.
3. The whole tier, the nightly, the hashes; then the patch filed, for VER.

**FOR THE LEAD:** no question that stops me. One thing to know: a build loaded over a running engine that needs no configure takes a cam with more overlap at the rate, not at once (READ; not tried). You ruled "a load as today"; I read this case as within the mend's purpose, and will do as you say.

---

Asked by the lead (21:04), found by H2 (`h2.md`, 13b). **No patch: what exists, what I measured, a proposal to be ruled.** MEASURED unless marked READ or JUDGEMENT.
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
