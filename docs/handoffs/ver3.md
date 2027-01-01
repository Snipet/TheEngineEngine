# VER3: the verdicts, one section each

*A reader's page: verdicts and findings, no code. Each patch is checked at the sum given, laid by plain `git am`, built and broken on Linux. Times are by `date -u`. "The keys' pair" is `host.sim.bakes` and `ui.build`, red until a bake. From 31 Dec 2026, 22:51; sections 1 to 6 are filled in afterwards from the messages the verdicts were sent in.*

*Placed on the branch by the lead, 31 Dec 22:53 UTC, from VER3's text unchanged: VER3's brief is that it pushes nothing and its pages come to the lead as text. Each later verdict is added the same way.*

| | File | Sum | Verdict | Sent |
|---|---|---|---|---|
| 1 | `s1-volume-clock` | `9bc5a69d` | GO WITH 2 LOW | 31 Dec 10:31 |
| 2 | `h2-opened-live` | `b44c210b` | GO WITH 1 LOW | 31 Dec 18:37 |
| 3 | `m3-bgfx-render-area`, second form | `60839a83` | GO | 31 Dec 18:37 |
| 4 | `h2-recover-means` | `814bce59` | GO | 31 Dec 21:10 |
| 5 | `heat-switch-keeps` | `a320bb6f` | **NO GO as it stands: 1 HIGH**, 1 LOW | 31 Dec 22:18 |
| 6 | `k-soak-three-parts-v8`; `k-night-lists-two` | `8e58f94d`; `6be9d2aa` | GO both; exactly one is laid | 31 Dec 22:27 |
| 7 | `s1-high-band-day` | `e04a84b5` | GO | 1 Jan 00:05 |
| 8 | `h2-starter-back-v3` | `91c3d28d` | GO | 1 Jan 00:25 |
| 9 | `c-drop-bound` | `50fa4dd6` | GO WITH 1 LOW | 1 Jan 01:36 |
| 10 | `h2-opened-parts-v2` (the first form `71ea706f`: NO GO, 1 HIGH) | `2f828e73` | GO WITH 3 LOW | 1 Jan 03:33 |
| 11 | `k-host-night-split-v2` | `2364ca0b` | GO WITH 1 LOW | 1 Jan 03:39 |
| 12 | `heat-switch-keeps-v2` (the first form: section 5) | `94c04a54` | GO WITH 2 LOW | 1 Jan 04:15 |
| 13 | `s1-wall-carry-v3`, its new cases (v4 to come) | `983d48b3` | GO WITH 1 LOW, only behind `n4-outlet-heat` | 1 Jan 04:38 |
| 14 | `s1-wall-carry-v4` | `1c3fb4d9` | GO, only behind `n4-outlet-heat` | 1 Jan 05:22 |
| 15 | `c-compiles-joined` | `07561abc` | GO WITH 1 LOW | 1 Jan 07:03 |
| 16 | `k-night-lists-window`; `k-soak-three-parts-v9` | `ab2e5737`; `6ff09e48` | GO both, 1 LOW in words; exactly one is laid | 1 Jan 07:10 |
| 17 | `h2-rotary-idle` | `13979ab4` | GO WITH 2 LOW, only with `h2-size-alone` | 1 Jan 07:49 |
| 18 | `heat-angle-glide-v2`, the glide and the host's judge (v1 `e0ea07d6`: 2 HIGH) | `35c418d3` | GO WITH 1 LOW | 1 Jan 08:54 |
| 19 | `k-window-count-22` | `edfd7e82` | GO | 1 Jan 08:56 |
| 20 | `iec-look-slash` | `cc8a4da6` | GO WITH 1 LOW | 1 Jan 09:57 |
| 21 | `h2-size-alone` | `09c7f21a` | GO WITH 1 MEDIUM, 1 LOW | 1 Jan 10:47 |
| 22 | `iec-look-slash-v2` | `430a0083` | GO | 1 Jan 10:47 |
| 23 | `heat-duck-stopped` | `e8a40b6a` | GO | 1 Jan 11:10 |

Waiting: `h2-opened-parts` with `heat-switch-keeps` v2, together, on a base that holds `s1-volume-clock`; `h2-starter-back` v3, the difference between its two forms only.

## 1. `s1-volume-clock` `9bc5a69d` (S1): GO WITH 2 LOW

- **Base:** 1d41b0ad + `h2-starter-back-v2` 1fc8ac2c + `s1-valves-in-place` 437a2d2a + `s1-cam-rest` 6d2278b0 + `v-cam-write` 39d81c16 + N1's law 89dc251f + rows 44dadf0c. With it `sim` 62445ed1.
- **LOW 1:** `mPlenum` not made again stays green: no case would miss that line. S1 measured that it does no harm.
- **LOW 2, not S1's:** the day case "a larger bore at idle makes nothing over its null in the high band" took 73 s in the tier, against 30.
- **Run:** tier 1112 of 1114 (the keys' pair); geometry nights 19 of 19; census of 305 builds the same to the byte with and without it; none of the 160 runs stops, worst corner 2.63; nine breaks of ten red.
- **Not run:** the live host, by ear, sanitizers, a size typed on the engine dyno.

## 2. `h2-opened-live` `b44c210b` (H2): GO WITH 1 LOW

- **Base:** 1d41b0ad + `h2-starter-back-v2`, its cases, `h2-two-stroke-start` b2b005b6, `h2-redline-at-rest-v2` a87221ba. With it `sim` 9224f858, `tests` ac8fcfc2.
- **LOW:** a hold of 9.5 turns for the two stays green (60 rad for 12.6). H2 says it is mended in `h2-opened-parts`.
- **Run:** 305 builds opened one after another, those that stop before and after: bench 22 and 7, neutral 23 and 9. Median time to the idle on the bench 1.85 and 0.90 s. Nothing opened: 305 the same to the bit. Tier 1104 of 1106 (the keys' pair).
- **Still stops:** four fuzz findings that die alone; governed diesels after a fault (section 4 mends it); an engine of the same size with another's cams or parts (`h2-opened-parts`, to come).
- **Not run:** the nights (H2's 14 of 14); undo, redo and `attach` through the application; by ear.

## 3. `m3-bgfx-render-area` `60839a83` (M3), second form: GO

- **Base:** a806ea1a. No `sim` in it.
- **First form** de5d1c55, 17:40: GO WITH 3 LOW, all closed by the second.
- **Run, first form:** 200 presses of F11 a run, 20 runs a side: without it 3 died, with it 0. bgfx's lines are upstream's (aa736d56).
- **Run, second form:** every road by which bgfx's file could go on unmended: mended, stopped, or warned of.
- **Not run:** Windows, macOS (read only); the F11 loop again on the second form.

## 4. `h2-recover-means` `814bce59` (H2): GO

- **Base:** section 2's, with `h2-opened-live` on it. With this file `sim` 712fb843, `tests` 6e6c7138.
- **Run:** a NaN put into every float store that moves, 12 builds: without it torque, power and bmep are not numbers for good, and two diesels stop; with it every telemetry field is finite after the second run and all 12 turn. Each of the seven lines out: red. Never faulted: 305 builds the same to the bit. Tier 1104 of 1106 (the keys' pair).
- **Seen, old, no card asked:** when the NaN has reached the coolant the engine comes back cold and idles some 200 rpm higher for over a minute.
- **Not run:** the nights (H2's 14 of 14); the application.

## 5. `heat-switch-keeps` `a320bb6f` (HEAT): NO GO as it stands

Read for how it lies with H2's files of `sim/engine.fm`.

- **Base:** 9c851746 + `heat-same-engine-v2` d43d7721 + `heat-predict-start` 9ca729a7 + `heat-one-road` 27a18ce8, this file, H2's six. Merged `sim` 31705ebb. Left out because they did not apply: `scripts/lint.sh` of the first, and `tests/sim/core/SameEngineTest.cpp` of this file.
- **HIGH: engines opened over a running one die, by this file alone.** Dead of 8 moments, on its base, with it, with H2's files without it, with both:

| opened | over | base | with it | H2's alone | both |
|---|---|---|---|---|---|
| `ref-00-single` | `bike-single` | 0 | **8** | 0 | **8** |
| `ref-01-twin-360` | `bike-twin-360` | 0 | **8** | 0 | **8** |
| `ref-02-twin-270` | `bike-twin-270` | 0 | **8** | 0 | **8** |

  The same in neutral. An opening flips models and moves sizes in one step; a flip no longer asks for `configure()`, and with the same layout and count nothing else does. `OpenedLiveTest.cpp:209` is red on it. **Ruled by the lead, 22:18:** a flip keeps the engine only when it is a flip alone; one function in `sim/engine.fm`, asked by all, says what a step is; H2 writes it.
- **LOW:** `h2-opened-live` does not go on over it by plain `git am` (`sim/engine.fm:2273`); the second to land is refiled.
- **What it does well:** of 305 openings 41 no longer make the engine again. Of those 41, dips under 0.7 of the idle 17 to 3, rises over 1.5 of it 34 to 3. A NaN inside a flip's fade: nothing left waiting.
- **Run:** `ModelFlipTest` 6 of 6, `RedlineAtRestTest` 2 of 2, `OpenedLiveTest` 3 of 4.
- **Not run:** the merged tree's tier and nights; the application; the duck; `s1-volume-clock` was not in this base.

## 6. `k-soak-three-parts-v8` `8e58f94d` and `k-night-lists-two` `6be9d2aa` (K): GO both, exactly one is laid

The three parts only on the owner's yes, with no two-part soak running.

- **Base:** main 0429792f + `b-full-rate-cards-v2` 7cf83cd5 + `b-full-rate-shards` 8158130b + `x-known-ceiling-v5` 8684e144. Trees f937559a (three parts) and faeb2931 (two).
- **Run:** `shell.app.cases.nightly`'s two shards by the binary's own listing: 6 and 5 cases, the eleven, none twice; both green side by side. 289 names, each in one part. The split's check and the skips' guard go red as they should, for two and for three. The two-part file touches nothing under `.github/` or `scripts/`.
- **Entries over two thirds of their own TIMEOUT, by weight on the soak's runner: none.** Nearest: `combo.nightly` shard 11, 0.53. `host.sim.economy.measure` is read by its own 272 s (estimated), not the 1089 of its four lanes.
- **Not run:** a soak on GitHub's runner; the nights; K's minutes.
- **Stale as soon as a night case is added or renamed.** Withdrawn by K, my GO with it: v7 `1e489d1a`.

## 7. `s1-high-band-day` `e04a84b5` (S1): GO

Tests only, for the push after the window. Closes both LOWs of section 1.

- **Base:** section 1's, with `s1-volume-clock` on it. `sim` 62445ed1, unchanged; `tests` b147cd20.
- **The kept player, reset, against a player of its own:** nine runs of the cases' shape (`first` and the roadster, 0, 1 and 18 writes, three other noise streams): the sound the same to the bit, no float store apart after the reset and load. No case holds two at once (read).
- **5 s heard against 10:** the same verdict on the shipped simulator and on four broken ones (pipes stepped, pipes in 10 ms, the volume at 20 and at 6 a second). The loudest frame and sharpest step that a break makes fall within 0.9 s of the write.
- **The plenum's bound, 0.985:** 200 moments a build: `first` 0.9884 to 0.9931, the roadster 0.9916 to 0.9965; with the line out 0.9685 to 0.9758 and 0.9718 to 0.9812. The case itself is red on both builds with the line out.
- **Run:** every "geometry in place" entry, day and night, four abreast: 47 of 47. The day case 21 s alone and 27 s beside three others, the new case 12 and 15 s.
- **Not run:** the whole tier (one test file); the old form of the case beside the new (S1's table has it).

## 8. `h2-starter-back-v3` `91c3d28d` (H2): GO

Read for the difference from v2 1fc8ac2c, no more.

- **Base:** ce7e9cf2 + D's five (b9163b47, 71ea0a19, 2ddec866, cb741302, 70d8deae), `sim` 4eb22308. With it `sim` 05293e93, `tests` be4b3e73. `h2-starter-back-cases` and `h2-two-stroke-start` go on behind it by plain `git am`: `sim` 4f71e0e4, then f5e14f6d. All P's figures.
- **The difference:** one line of context, D's `&& ownClutch == 0` at the starter's switch. Every added and removed line is v2's.
- **With D's file, measured on f5e14f6d:** every build started by the key in a car or on its motorcycle, in neutral and with first asked, the clutch up (bikes and small engines four moments each, the other 237 one). 39 crank in first; 36 run on, all ten motorcycles among them. The three that do not: two diesel pickups, automatics, which lose the starter as they find their gear (on D's page, as before); and `combo/findings/x007-heavy-piston`, a fuzz build, dead in first 4 of 4 with H2's file and without it.
- **Not run:** the tier and the nights on it (H2: 1137 of 1138, `host.sim.bakes`; 14 of 14).

## 9. `c-drop-bound` `50fa4dd6` (C): GO WITH 1 LOW

One file of tests, for the macOS red of run 53049823445.

- **Base:** ce7e9cf2. `sim` d872f13f unchanged; with it `tests` 61df5b8a. No warning.
- **The fact it checks** cannot be true if the service waited for the compile (read, `FullRateProgram.cpp`): an object is not ready only while its own compile runs, and the count says whose compile that is.
- **The second read of `preparing`** is sound: microseconds, against a compile of 7 to 9 s. **`of(economy)`** leaves nothing behind when the case is green.
- **LOW:** a drop that stalls for seconds without waiting for the compile passes: the wait's step at 2.5 s for 20 ms is green, and would be red under 0.1 s. A backstop of 1.0 s in place of 5.0 would hold it.
- **Breaks:** the service waiting for the compile, and the destructor joining every compile: each red at 3404, 3405 and 3406.
- **Run:** the case 3 of 3; the whole entry `host.sim.bakes` once, 27 cases, 116 s, green.
- **Not run:** macOS; under load (C's 50 of 50 and 5 of 5); the tier. That the red was a late wake-up is C's inference; I have not reproduced it either.

## 10. `h2-opened-parts-v2` `2f828e73` (H2): GO WITH 3 LOW

- **Base:** ce7e9cf2 + the window's files as P lists them, without `s1-wall-carry`, with `d-signed-speed`: `sim` faccf7a1. With it `sim` 15af241d, `tests` 3ffcd6a1, H2's figures.
- **The first form, `71ea706f`: NO GO, 1 HIGH** (1 Jan 01:05, withdrawn). A cam lobe's peak dragged in VALVES writes lift and centreline at every frame; each frame counted as another engine opened, and the crank was held for the whole drag: the pedal dead at 750 rpm for 1.5 s, a coast standing at 4742 rpm.
- **v2:** the same drag, idling, at two pedals and coasting, on `first` and `cams/race`: the base's rpm to the figure, held in 0 of 281 blocks. It tells another's cams by the sides moved, intake and exhaust, not by how many fields.
- **LOW 1: a size typed by more than a tenth still holds the crank some 0.3 s** at the idle: with the pedal put down in the same moment the engine answers 0.3 s late (the bore x1.18 on `first`; the same where a drag's first frame is that large). Before the file it answered at once.
- **LOW 2: the two extra turns where sizes or cams glide in are held by no case:** taken out, every `[opened]` case is green, and seven pairs of mine, in neutral, four moments each, live alike. They make part of LOW 1's wait. Show what they are for, or leave them out.
- **LOW 3: a load split over two calls gets no help, and the application can split one:** `SimHost` pushes a build field by field, with no mark for the whole, and the audio thread takes what is there. `parts/cars/tractor` over `cams/continuous-lift` in neutral: whole, 0 of 8 stop; the exhaust's fields one block late, 8 of 8 (8 of 8 without the file too). It needs a block to fall inside the pushes, so it is rare. The mend would be the host's.
- **305 openings one after another:** stops without and with: bench 6 and 5, neutral 4 and 5. Those left are four fuzz findings that die alone and `engines/rotary-4`, which stops by itself. Under half the idle 8 and 6, 10 and 6; over 1.5 of it 99 and 77, 84 and 61.
- **Breaks, 8:** seven red (the sides' rule, the drag's memory, the second opening's guard, the 60 degrees, the grain, the turns at most, the size); green: LOW 2's.
- **Run:** tier alone 1151 of 1152, `host.sim.bakes` (the stale keys). Nothing opened: 60 builds the same to the bit.
- **Not run:** the nights (H2's); the application itself; stage B's lobe, which the rule does not read.

## 11. `k-host-night-split-v2` `2364ca0b` (K): GO WITH 1 LOW

- **Base:** the window's files as P lists them, without `s1-wall-carry`, with `d-signed-speed` and `h2-opened-parts-v2`. It also goes on main 0e841ee6 plainly. Three files of `tests/`, no `sim`.
- **It lands with the lists dealt over the 322, never before them:** today's name no `host.sim.nightly.workers`, and the night's check would stop on it.
- **The split, by the binary's own listing:** 25 and 2, the old 27, none twice. All 80 `[sim]` cases of `tee-host-tests` stand in exactly one of its five entries. The night has 322 names. `host.sim.nightly` keeps 3600 s; `.workers` has 1800 s.
- **If one of the two cases is renamed it is not lost (read):** the exclusion by name no longer matches, and `host.sim.nightly` runs it again. If both are, `.workers` matches nothing, and that is red.
- **`-d yes`** is on the seven entries named, and changes no case.
- **LOW, words:** `host.sim.nightly` is the gauge by which docs/testing.md scales the soak's wall and an entry's room, against 620.57 s of an old run. Its contents have changed since, and this file takes out two cases more. Say there from which run on the gauge is the 25 cases, with a new figure for the reference; walls scaled across that line do not compare.
- **Run:** `host.sim.nightly.workers` by ctest, alone: green, 316 s (169 and 147 s by the new lines).
- **Not run:** `host.sim.nightly`'s 25 cases (K's 1197 s); a soak on GitHub's runner.

## 12. `heat-switch-keeps-v2` `94c04a54` (HEAT), over `h2-opened-parts-v2`: GO WITH 2 LOW

- **Base:** section 10's, with `h2-opened-parts-v2` on it, `sim` 15af241d. With this file `sim` 283084f0, HEAT's figure. Plain `git am`, no warning.
- **Section 5's HIGH is mended:** only a step that `stepIs` calls a flip alone keeps the engine. The three pairs: 0 of 8 stop each.
- **305 openings one after another**, the window's base against both files: stops on the bench 6 and 6, the same six; in neutral 4 and 5, the one more `engines/rotary-4`, which stops by itself. Over 1.5 of the idle 99 and 66, 84 and 52. Median time to the idle 0.84 and 0.71 s, 0.70 and 0.62 s.
- **Ten switches on four builds by five roads of a hand** (the pedal put down 50 ms after, coasting, there and back in 0.1 s, a pedal let go, a bore dragged under it), 200 runs: none stops, none is worse than without the file by speed, manifold or peak; engines made again 40 for 240.
- **LOW 1: `keepAir` remembers the last engine's air.** `airKept` and `airLeft` are cleared at the start and in `recover()`, not where the engine is made again; another engine opened within 0.5 s of a flip of `valve.model` is steered toward the old one's air. Tried on three pairs, four moments each: no harm found. Clear them in `configure()`.
- **LOW 2: held by no case:** the wait for the listener (`gone()`) and the clearing of a flip taken back. Each taken out is green.
- **Breaks, 8:** six red (the step's question, the remake at every flip, the ECU's handing over, the manifold's half second, the 10 ms of silence, the listener's tail); green: LOW 2's two.
- **Seen, old, the same with and without:** a switch flipped, and its section written again in the next block, is lost. And `supercharged-v8-62`'s blower put on `parts/exhausts/stock-quiet` at the idle falls to 217 rpm, and in one order of openings stops: an edit by H2's rule, so it gets no help.
- **Not run:** the tier and the nights on it (HEAT's tier 1152 of 1154, the stale keys); by ear (VER-G's); VER-S has read it by measure.

## 13. `s1-wall-carry-v3` `983d48b3` (S1), the new cases alone: GO WITH 1 LOW

- **Base:** section 10's (`sim` faccf7a1) + `s1-one-player` 4567d697. With it `sim` a4aa026b, `tests` a438d8e9. The lines of `sim/` it adds and takes out are 11dead43's.
- **It lands only behind `n4-outlet-heat`:** on this tree `ui.build.exhaustnightly`, which neither my tier nor S1's had run on the first form, is red at one place by my run: `first`, 960 samples on, the muffler's length typed: 0.659 for 0.5, S1's figure to the digit. Nothing else in it is red. N4's file does not apply here, so that it cures this is S1's measure, not mine.
- **Is "standing" a fair one (S1's question):** yes. `wallWhole` is written before the block that takes the length, nothing sets it back but a new setup, and at 1 it differs from 2 in the carry alone.
- **LOW: the 0.01 compares two figures that are mostly the same figure.** The sharpest corner comes before the wall has any part in it: in 9 of the day's 10 moments carried and standing read the same to the last digit, in the tenth 0.0002 apart. So the states thrown away pass it by a hair (0.012 for 0.01). Take the thump of the two runs' DIFFERENCE, carried less standing, in the idle's own: as filed at most 0.003, a carry three times too strong 0.008, thirty times 0.12, the states thrown away 0.93. The same bound then has room on both sides.
- **Breaks, 5, with the day's wall cases:** all red: no carry, its sign turned, 30 and 300 times too strong, the states thrown away. The typed length's own case is red for the last three.
- **Run:** the day case green, 42 s; `ui.build.exhaustnightly` by ctest, 1024 s.
- **Not run:** the night's case every 240 samples; the exhaust's other nights (S1's 74 of 75); the tier; the bypass row, which is v4's.

## 14. `s1-wall-carry-v4` `1c3fb4d9` (S1): GO

Read for what is new since v3 (section 13). Section 13's condition stands: behind `n4-outlet-heat`.

- **Base:** section 10's (`sim` faccf7a1) + `g-rebuild-row-hold` 7e563dd4 + `s1-one-player-v2` 7baec63e, all plain. With it `sim` a4aa026b, as v3; `tests` 049e622f. No warning.
- **The typed length** is held by the thump of carried less standing, at 0.01: at most 0.0063 by night. Section 13's LOW is closed.
- **The idle's night case** counts the blocks sharper than 12.5e-5 that lie by a wall designed again, at most one. As filed 0 of 378. Breaks, mine, all red by the count and by the old hold on all four seeds: no carry 18, a carry three times too strong 18, its sign turned 20, the states thrown away 94. So three times too strong, which the typed length lets by, is red on an engine too.
- **The bypass row** is held as G's others: 0.979 early and 1.016 settled, within 30 %. The case's own words say that this row will not see the tick come back; the idle's case does.
- **Run:** the three night cases by ctest, two at once: 3 of 3: the idle's 76 s, the typed length's 261 s, G's whole rebuild case 1488 s (four processes on the machine for part of it).
- **Not run:** the tier (S1's was running); `ui.build.exhaustnightly` on N4's cure; the exhaust's other nights.

## 15. `c-compiles-joined` `07561abc` (C): GO WITH 1 LOW

- **Base:** main 0e841ee6. One file of tests; `sim` d872f13f unchanged; with it `tests` 16c93669. No warning.
- **The four counts and the saturation report** each join the compiles still running first. Right (read): `finishAll()` joins only what runs, and a program nobody holds is freed before its thread ends, so the next `of()` starts its own.
- **The turns measure's compile end** is the object in flight, found again right after the first service lets go, and held only until it is ready. It can only find that compile: seconds of it are left. The new check, over 1 s, refuses the 0.018 s that was read before. Here the compile read 24.0 to 33.1 s.
- **The backstop at 1.0 s** closes section 9's LOW: the wait's step at 2.5 s for 20 ms, green there, is red here at 3406.
- **LOW, not reachable as shipped:** the block above the drop's section (3367 to 3369) asks that a Full program be ready at once, and a compile of its Economy twin left running would be found in its place: red at 3369 when planted. No other case in that entry compiles a twin. Move the first `finishAll()` above that block.
- **Run:** the saturation report straight before the keep case (seed 4), four abreast: 4 of 4 green. The drop's case green, 28 s. `host.sim.economy.measure` by ctest: green, 175 s.
- **Not run:** the tier (C's 1127 of 1127); IE-C's four seeds over the whole night's filter; macOS, Windows.

## 16. `k-night-lists-window` `ab2e5737` and `k-soak-three-parts-v9` `6ff09e48` (K): GO both, 1 LOW in words; exactly one is laid

The three parts only on the owner's yes, with no two-part soak running.

- **Base:** main 0e841ee6 + the window's 33, each by plain `git am`: tree 6819a64b, `sim` faccf7a1, `content/builds` 8b7ab8f3. With (A) tree b77ed649, with (B) a19ff3ee.
- **First commit of each:** `k-host-night-split-v2` (section 11), unchanged by its patch-id. Section 11's condition is met: split and lists come as one step.
- **Lists:** my own build of (A)'s tree gives 322 night entries by ctest. Each stands in one part, none twice, none missing, none strange: (A) 161 + 161, (B) 108 + 107 + 107. The weights are the same in both. Two of X's entries have none and are dealt at the median, 95 s.
- **Entries over two thirds of their own TIMEOUT, by weight on the soak's runner: none.** Nearest: `host.sim.nightly` 0.55 (1972 of 3600), `combo.nightly`'s dearest shard 0.53. `host.sim.economy.measure` is read by its own time, not its four lanes' 1089.
- **Guards, the Test step's own shell with a stand-in ctest, both files:** a new entry, an entry gone, an empty night, a list or the skips' list gone, a skip more or fewer: red; a red ctest stays red. The night's reading 3 of 3 for (A), 9 of 9 for (B). (A) touches nothing under `.github/` or `scripts/`; (B)'s workflow and scripts are those of v8 (section 6), line for line.
- **LOW, words:** docs/testing.md says now that the gauge is 25 cases and that its reference comes from the window's own soak, which closes section 11's LOW. The next line still scales by 620.57 s as if nothing had changed: say there too "older runs only", when K writes the new figure in.
- **Not run:** a soak on GitHub's runner; the nights; K's minutes (240 a part for (A), 163 for (B)) are K's reckoning.
- **Stale as soon as a night entry is added or renamed.**

## 17. `h2-rotary-idle` `13979ab4` (H2): GO WITH 2 LOW, only with `h2-size-alone`

- **Base:** section 12's (`sim` 283084f0) + `h2-air-conditioner-v3` 486bb492, `sim` 67510b5a; that file is not read here. With this one `sim` 60f4ffdd, `tests` aa34e025. Plain `git am`.
- **It lands only with `h2-size-alone`:** H2's own finding: a four-rotor OPENED over a running engine stops, 65 of 288; that file gives it its valve. Not run by me.
- **What it cures:** `engines/rotary-4` with the walls' heat on, a light pedal held 3 s and let go: before it 256 of 256 stopped; with it 2.
- **Stops with it,** pedals of 0, 2, 5 and 15 % let go, four airs from 253 to 313 K, bench and in neutral in a car, 256 runs a row: `rotary-3` as it ships 0; `rotary-4` as it ships 0; with the runners' waves 0; with the waves and the walls' heat 0; with the walls' heat alone 2. From the key, after a blip and out of a coast, three rotaries under the four pairs, 96 runs: none stops.
- **LOW 1: the 2 of 256** (and 1 of 4 in another set): `rotary-4`, walls' heat on, waves off, in a car in neutral, a pedal of 2 or 5 % let go. No shipped build of four rotors has that pair; a person who flips the switch does. H2 names that engine's unevenness as not cured.
- **LOW 2: two of the constants are held loosely:** the look ahead at 0.14 s for 0.19 and the spark's gain at 4.5 for 3.0 are green by day and by night. H2's own words have four rotors stop at 0.14. Red: the winding at 0.5 (by day); the gain at 2.4, the valve's gain at 0.125, the first seconds' half (by night).
- **Who else reads it: nobody.** 305 builds, started, run, stopped and started again, sound and speed against the tree beneath: 300 the same to the bit; the five that differ are the three `engines/` rotaries and the two `parts/engines/` ones.
- **Run:** its three day cases and its night case green.
- **Not run:** the tier and the other nights (H2's 1151 of 1152, 16 of 16); in gear on the road; by ear.

## 18. `heat-angle-glide-v2` `35c418d3` (HEAT), the glide and the host's judge: GO WITH 1 LOW

Not read here: the duck's click (C), the flips' night entry (H2, K).

- **Base:** section 17's (`sim` 60f4ffdd) + `heat-open-duck-v2` 60d38334, that one not read here. With this file `sim` 8b6f1d82, HEAT's figure. Plain `git am`, no warning.
- **Section 12's two LOWs** are closed in it, each with a case or a word: red with the clearing out, red with a flip taken back left standing; `gone()` named a safeguard.
- **v1, `e0ea07d6`: 2 HIGH** (1 Jan 05:33, at `Build::openingBy`): an angle's "not after all" took back a silence that a blower or a fuel had asked for in the same step; and a crossing was remembered for ever, so a bank picked 4 s after a pin was made again and heard.
- **v2:** the angles' silence has a mark of its own and only that is taken back; the memory ends at the remake or after a second. My table again: nothing made with sound in its block: blower or fuel before and after the angles; a bank picked 0.1, 0.3, 0.6, 1.1 and 4 s after a pin.
- **LOW: an angle nudged 0.3 to 0.35 s after a build is opened makes the engine a second time, as the sound comes back.** `anglesInPlace` glides nothing for 0.5 s after an opening (`opened > 0`); the host takes the small step for a glide and asks nothing. Three builds, a pin by 3 degrees: two engines made for one; the second heard at 0.30 and 0.35 s on all three, its sharpest corner up to 3.1 of the idle's. **That condition is held by no case, and nothing I tried needs it:** taken out, one engine at every moment, none heard, and the day's [drag], [flip], [opened] and [open] cases all green. Leave it out, or show what it is for.
- **The engine's part, five engines by 13 roads** (pins to 480 degrees a second, the pedal, a coast, the bore beside it, `intake.model` flipped, the key off and a fault in the middle, in neutral in a car): none stops; afterwards each fires where its fields say to 0.001 degree, but where two cylinders end firing together and the table runs.
- **The three old cases** (`GeometryInPlaceTest.cpp`) ask by twelve degrees where they asked by one; every bound is the one that stood.
- **Breaks, 6:** five red (the masses, the longest gap, the headers' grouping, the way back to where it began, the backward step); green: the LOW's.
- **Run:** the day's [drag], [flip], [opened] and [open] cases green.
- **Not run:** the tier and the nights (HEAT's 1178 of 1180, the stale keys; its openings' night is to be run again); by ear; with `l-firing-trim`.

## 19. `k-window-count-22` `edfd7e82` (K): GO

For the red of run 53109028760's step "The window's tests' verdict (Linux)": 22 tests ran and passed where the step asked for 21.

- **Base:** a2c92d63. Three lines of `.github/workflows/build.yml`, nothing else.
- **The names:** the step's own filter on that tree finds 22 entries; the error line and the comment name exactly those. The new one is `shell.probe.wheel`, the window's.
- **Every other pin a new test can move:** the window's nightly count, 9: still 9, by its own filter; the night's two lists: 322 (section 16); `scripts/soak-skips.txt`: no file of the 33 adds a skip (read).
- **Run:** the application's tree configured, both filters listed; the workflow parsed.
- **Not run:** the workflow on GitHub; the 22 tests themselves here (22 of 22 in that run, by K's and the lead's word).

## 20. `iec-look-slash` `cc8a4da6` (IE-C): GO WITH 1 LOW

- **Base:** `6fd0c711`, plain `git am`. Clang 18, MinGW's headers and libc++ 18 installed here for it.
- **It cries at what it should.** The check over every source and header of ours: on `a2c92d63` (803 files) exactly `BankDragTests.cpp:458` and `EngineChoiceTests.cpp:341`, the two red on Windows; on `6fd0c711` (804 files) nothing. Through the whole script, with the two faults put back uncommitted: both named, exit 1.
- **Its cases:** 36 of 36 green. Five breaks, each red: the pattern out, `==` out, comments read, `generic_string()` taken for `string()`, the finding not counted in the exit.
- **Quiet at** `generic_string()`, a path printed or joined with "/x", a comment, a text with no slash, two paths held against each other.
- **LOW 1: the same fault in other words is passed over.** 17 forms tried that are equally wrong on Windows and are not named. The likely ones: `"a/b" == p.string()`, `find(std::string("/x"))`, `compare("a/b")`, `find_last_of("/")`, `strstr(p.string().c_str(), "/x")`, Catch's `ContainsSubstring("/x")`, and the call broken over two lines. The docstring owns only to the variable. None of the ones I searched the tree for (the reversed `==`, `compare`, `find_*_of`, Catch's matchers) is in it today, so nothing is missed now; one line in the docstring, or the reversed `==` and `find_*_of` in the pattern, would do.
- **A note, no finding:** it goes by the word `string()`, so a JSON value's `.string() == "https://a/b"` would be named wrongly. There is none in the tree.
- **It adds no step:** neither ctest nor build.yml calls the look; it is run by hand before a push.
- **`docs/handoffs/probes/iec-pins.py` (a look, no verdict):** on `a2c92d63` with K's 22 it agrees with the tree on 22, 9, the night's 322 in 2 parts and the skips' 14. Turned wrong one at a time, it names: a count, a name missing from the list, a lost night entry, a changed skip, a build folder that is not there. Three things it lets by with exit 0: (a) a count written another way (`"$ran" = 9`) while the other stays, though its text says such a form is never passed over; (b) a `part-3.txt` in the folder that build.yml does not run, for the workflow names parts 1 and 2 by hand; (c) by its text, not run: nothing ties the two builds to TREE, so an old build folder answers for an old tree.
- **Not run:** the look over all 236 sources of the window (IE-C's run); Windows itself.

It does not hold (B); it may go with it.

## 21. `h2-size-alone` `09c7f21a` (H2): GO WITH 1 MEDIUM, 1 LOW

- **Base:** win-rot (the window's sim with h2-rotary-idle), plain `git am`; `sim` f788f36e.
- **What it mends holds.** 305 builds opened one after another, on the bench and in neutral: `rotary-4` over the pony car, which stopped, now lives. What still stops (5 on the bench, 4 in neutral) stopped before it as well: four fuzz findings, and on the bench `supercharged-v8-62` over `stock-quiet`, which stops or lives by the moment.
- **A size alone is an edit:** 15 factors from 0.5 to 2.1 on every one of the 305 builds, there and back: 10500 of 10500. Of 6000 pairs of whole builds, all 4252 that differ by a tenth in size or in cylinders are openings.
- **Nothing opened, nothing moved:** 33 builds started, run, stopped and started again are bit for bit the same (24 mixed, 9 rotaries).
- **Breaks:** all six in the day's [opened] cases red; both in the night's case red (115 and 247 rpm against 90).
- **MEDIUM 1, the night case "a four-rotor stays close to its idle" hangs on one moment of the noise.** Shipped seed: 60 in the car, 49 on the bench with the walls' heat on, bound 90: green. With `noise.rs` alone moved, 2 of 12 other seeds are red on the bench (207 and 218). By single drives there (16 seeds, 8 moments each): over 90 rpm under the idle 13 of 128 as it stands, 65 of 128 at a gain of 4.5 (corrected by VER3 at 11:10, all seeds finished; it read 8 of 96 and 49 of 96 with 12 finished per side); 223 at the most, always after the light pedal is let go; none stopped. So the engine does it sometimes, and the comment's "as they stand 49 to 60" is not so. The car's half is sound: 60 to 67, and 115 to 129 at a look of 0.14. H2 found the same alone (2 and 30 of 48) and replaces the case by a count over sixteen seeds in `h2-rotary-key`.
- **LOW 1:** ports left written in a four-stroke (`portExOpen` and its kin, rotors 0) make the sum so large (37738 to 74538) that its rounding passes the thousandth: a bore typed alone is then taken for another engine 52 to 368 times of 400; with no ports 0 of 400. All it costs is the short hold of the crank there was before. Leaving the ports out where there are no rotors would do.
- **Known, H2's own:** a four-rotor picked live on the Maps ECU and switched off within 5 s does not always start again; `h2-rotary-key` is for it.
- **Not run:** a whole tier on this tree (H2's).

## 22. `iec-look-slash-v2` `430a0083` (IE-C): GO

- **Base:** `6fd0c711`. Against v1: the reversed comparison, `compare` and the four `find_*_of` are named; the docstring lists what stays unseen. Section 20's LOW is answered.
- **Run:** 39 of 39 cases green; the two new parts of the pattern out, one at a time: red each. Over all our files: the two lines on `a2c92d63`, nothing on `6fd0c711`.
- `iec-pins.py` as of `dba64810`: read, not run again: it now asks for exactly two counts, for a job for each part, and for builds of the tree's own commit.

## 23. `heat-duck-stopped` `e8a40b6a` (HEAT): GO

- **Base:** the glide's v2 over the duck's v2 over h2-rotary-idle (win-g2, without h2-size-alone), plain `git am`; `sim` 92ebd8ef, `host` 55a05263, `tests` fd388c80.
- **Two mends, not one.** `opened > 0` is out of `anglesInPlace` (section 18's LOW); and, in the host, an engine stopped by its faults ends the duck, so fields that waited for the sound to fall are taken and the next start is heard.
- **The nudge:** 3 builds opened, a pin moved 3 degrees at ten times from 5 ms to 1 s after: 30 of 30 make one engine in all and none that is heard. With the condition back, 60 to 280 ms after makes a second engine on all three, and at 280 ms it is heard.
- **Nothing else moves:** the 305 builds opened one after another, on the bench and in neutral, print the same figures line for line with and without the patch.
- **Breaks, each red:** the condition back (24 checks); the duck kept over a stop (2); `remodel()` without its reading of the Spec (2; this third case holds code that was there already, a switch made in calls of 64 and of 4096).
- **Run, green:** the host's [open] by day 11 cases, [simhost] by day without them 28, the core's [flip], [opened] and [idle] by day 49. No warning in the build.
- **A note:** the patch's own case nudges at 0.30, 0.35 and 0.80 s; the earlier times above are mine and in no test.
- **Not run:** a whole tier, the night's [open] entries, and it together with h2-size-alone (the two touch different functions of engine.fm): (B)'s own tier has to show that.
