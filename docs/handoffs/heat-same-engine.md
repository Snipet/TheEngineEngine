# A build is the same engine every time it is opened (HEAT's card, the lead's ruling of 30 Dec 16:29; AFTER the window; first form filed 31 Dec)

## WHAT A PERSON MEETS TODAY: a switch flipped while the engine runs gives it other cylinders (for the owner; 31 Dec, 08:33 UTC)

**Every model's switch does it, the voices' and the sound's as well as the car's or the fuel's:** the engine is made anew under a short fade, and each making deals the cylinders again. Flipped back, they are others still.

- **(a) What the percentages are:** the heat one cylinder's burn gives, over what it would (`combustion.fm:149`, `:266`, `:370`: a factor on the charge's heat), evenly between -2.5 and +2.5 %, meant to be that cylinder's for good. **How many: 301 of the 305 shipped builds, by the voices' switch and by the sound's alike; the other four are findings that never run.** The most one cylinder moved: 5.0 points of heat. With form A: 0 of 305.
- **(b) Is it heard? AT IDLE, NO.** Six builds idling, the voices' switch flipped and back, 30 s before against 30 s after, each firing's own pulse at the tailpipe (A-weighted, the mean of some 180 to 250 cycles):

| | the most one pulse moved, dB | the whole level, dB | the same with nothing touched, dB |
|---|---|---|---|
| economy four | 0.52 | 0.02 | 0.03 |
| high-revving six | 0.08 | 0.02 | 0.14 |
| flat-plane 4.5 | 0.31 | 0.03 | 0.07 |
| V12 | 0.45 | 0.01 | 0.10 |
| turbo four | 0.29 | 0.09 | 0.08 |
| small block | 0.17 | 0.05 | 0.05 |

  A swing in level is reported heard from about -25 dB of modulation, some 1 dB from crest to trough (Viemeister 1979 and later work, by a search's extract; the papers not read). These are half of that at the most.
- **Under load it can be a figure:** the turbo boxer at 3000 rpm floored made 256 to 266 N m with cylinders dealt so (`heat-seeds.md`). Not run for a switch flipped under load.
- **(c) The case:** "a model switched and switched back while it runs": three builds, four switches, and it asks that the engine was made anew twice, or it would ask nothing. **24 of 24 red on 1d41b0ad's simulator, green on form A.** Not in d43d7721: it rides the refile.
- On `main` (b8aa4a4a) the line that deals them is the same, by reading.

## WHAT THE OWNER'S APP PLAYS (the lead's question; measured 31 Dec, 05:47 UTC)

**The engine a person hears when they open a build fresh does not change: on all 305 shipped builds the same sound to the bit** (4 s, a start and a rev).

**CORRECTED (31 Dec, 09:21 UTC): "never plays" is too strong: the build the application is LAUNCHED with, or has when the audio device is changed, comes in by the bake's road (`heat-routes.md`, 4). It holds for a build opened from the library.** What stood here:

**FINDING: the bake has measured an engine the app never plays, on 111 of the 305 shipped builds, 23 of the 31 archetypes among them.** So has TUNE's predicted curve: both go through `predictCurve`.
- **How:** the predictor writes the build and starts the engine up on it (`Predict.cpp:142` on); the application writes the build over the default. With the cylinders' differences drawn from wherever the stream stood, the two drew other numbers.
- **Seen:** the predictor's own opening steps beside the application's, every cylinder's bias read after both. Today the same on 194 of 305 (176 of the 179 eights, and 18 others, the diesels' big sixes among them; why those I did not trace), other on 111. Of the archetypes the 8 eights are the same and the 23 others are not. **With form A the same on 305 of 305: the CYLINDERS, that is.** Between the two ways in, 44 builds still differ a little in the rest of their state (G's routes, below; the largest known 4.3 N m, the VR6): there the bake is still not on quite the engine the app plays.

| | the app's cylinders 1 and 2 | the bake's until now |
|---|---|---|
| turbo four, economy four | -2.28 +0.67 % | -0.42 -2.17 |
| the high-revving six | -2.28 +0.67 | -1.21 -1.95 |
| V12 | -2.28 +0.67 | -0.49 +1.27 |
| three | -2.28 +0.67 | +0.31 -0.42 |
| flat-plane 4.5, an eight | -2.28 +0.67 | the same |

**Its size: NONE THAT CAN BE SEEN OVER THE BAKE's OWN SCATTER** (VER-S, 07:33 UTC: the turbo four, four rods 1 in 100,000 apart on each simulator). The patch moves 20 to 29 cells, 3.8 degrees at the most; the rod alone 19 to 33, 3.8 at the most; the mean of the four, old to new, +0.09. My 3.4 was one bake each: scatter. What is sure is which engine is right, and that no eight among the archetypes moves (three other eights do: `engines/inline-8`, `engines/ref-12-v8-cross`, finding X-001).

**What a person would meet:** no sound changes until the bake lands; then a build's knock table is of its own engine.

## VER-S's VERDICT on d43d7721 (31 Dec, 07:33 UTC): GO WITH

Its own probes give every figure here again. **Before it lands:** the lint's rule reading everywhere and `line` in X's `Scenario::seed`; P's values bake; the nightlies. **Its LOW, closed for the refile:** with the pressure left out of `spreadSeed()` every case stayed green, for both routes agreed on the wrong engine. A seventh core case now holds the figures themselves (`default`, `first`, `default` in thin air: what 1d41b0ad draws, to 1e-8): red with the pressure out and with the two seeds changed about, and no other case is.

## THE NIGHT (31 Dec, 06:19 to 08:16 UTC; written 08:22 UTC): no new kind of red

All 270 nightly entries on the filed tree (24dc5252, tree 5a3308ec): **231 passed, 14 skipped, 25 failed.** 1d41b0ad's own long run (`k-soak-1d41b0ad.md`): 233, 14, 23. Laid side by side:

| | |
|---|---|
| **combo rows printed; red** | 2003; **54, against 53.** Of the 53, **51 are the same to every printed figure** |
| apart: all four are the turbo six with one switch flipped on and off as it drives | `fuel.model` 2.52 to 2.38 (green now), `sound.model` 2.20 to 2.49 and `car.model` 2.26 to 2.55 (red now), `voices.model` 2.66 to 2.79; bounds 2.46 to 2.49 |
| `ui.build.overprint.near.pictures`, `ui.frame.text.over.1.pictures` | red in both |
| `ui.build.reverse` | red here only: `BakeTablesTests` 90, 156, 157: the stale tables, the bake's |

**The four flips, run again on both simulators with one test program: K's figures and mine come back to the digit.** They are this patch's doing, and it is right:

**A FAULT A PERSON MEETS, not known before: today EVERY model switch flipped while the engine runs, the sound's and the voices' too, gives it other cylinders;** back again, others still. The turbo six's first three, %:

| | before | the switch on | off again |
|---|---|---|---|
| today, `sound.model`, `car.model` or `voices.model` | -2.28 +0.67 -2.19 | +0.26 -1.13 -0.65 | -1.33 +2.44 -2.20 |
| with form A, each of the four | -2.28 +0.67 -2.19 | the same | the same |

So those rows play another engine than they did, and the judge (one played draw against its bound) tosses them: 2 red become 3, none by more than 13 % over, and that one was red before. Whose coin that is: X's judge v4, ruled on elsewhere.

**The cases that ride a seed** ("every part a rebuild switches...", the clicks off the line, the launch's further seeds, the helper's): green.

## FILED, SECOND FORM (31 Dec, 05:39 UTC): `patches/heat-same-engine-v2.patch`

sha256 `d43d77219baf28d9e7d4d2711ab2655efec273ed99597386e85e5f6b34c9b2b1` (refiled 31 Dec, 05:47 UTC as one commit with its message: 4a961ed2 was a bare diff and `git am` refused it, S1's catch; the tree is the same 5a3308ec), over 1d41b0ad and `c-after-first-v2`; tree 5a3308ec, `sim` 5a3f22bb (the first form's, not a letter moved). Reader: VER-S. **It wants a values bake.** 

**The whole default tier on this very tree: 1103 passed, 2 failed, 0 skipped of 1105** (`ui.build`, `host.sim.bakes`; no nightly run). Five of the six checks red in `host.sim.bakes` are stale keys, the bake's, as are `ui.build`'s. **The sixth is no key, and no bake cures it:** `tests/host/EngineTest.cpp:642`, C's (below, under the first form): C restates it, and form A does not land before (the lead).

### What the second form adds (the lead's ruling, 04:30)

**1. A seed says what it means, or `scripts/lint.sh` is red** (rule 14, `scripts/lint-seed.py`). Every string `"noise.rs"` in the code of `tests/` and `tools/` must be one of: another ENGINE (`"line"` written on its line or in the 3 before), another MOMENT (`// lint: moment` on it), or a read or a comparison.
- **Why the lint and not a helper:** the seed is written through four doors (the Bench's `write`, the instance's, `LoadOptions::initial`, `afterFirst`); a helper sees its own. The string is in every one.
- **Red on every old form,** all five files as they stood; and on `GeometryInPlaceTest` with its `line` taken away. Clean on the patch.
- **A GAP FOUND BY VER-S (06:03 UTC): it does not read `host/`,** where X's judge writes its seeds (`host/test/Scenario.cpp`). Mended for the refile over P's stack, **by having no list to be whole: the rule reads every file git knows** but `docs/`, `sim/` and its own two. Planted alone in `app/`, `host/test/`, `content/` (a .json) and `scripts/`: red at all four; red on X's two lines; clean as it stands. X's own `x-judge-line` lands right behind this file and writes both numbers, which covers every caller of `Scenario::seed`. The file as filed has the gap.
- **What slips past it:** the path put together from pieces; a mark that lies; `"line"` within 3 lines that belongs to something else; probes in `docs/`, which no lint reads.
- Ten writes in the landed tests are moments and say so now (`core/EngineTest.cpp` 4, `EngineExplore.cpp` 5, `AfterFirstTest.cpp` 1). The four of `EngineTest.cpp` that pair two routes write the biases by hand after.

**2. MY FIRST FORM WOULD HAVE BEEN RED IN CI:** rule 12 of the lint, `sim/engine.fm:600`, the literal 101325. I had run the tier and not the lint. The literal is right there (it asks whether the dial stands where start-up set it; nothing reads air from it), so it is in `scripts/lint-air.allow` with that reason: **for the reader to judge.** The whole lint: ok, but for its rule 7, not run here (the tier has the case).

**3. The landed cases moved: engines, all five, by their authors' own words, and the same engines to the bit.**

| case | its words | its builds |
|---|---|---|
| `vehicle/EngineTest.cpp` `launchSeeds` | "another engine off the line" | `v8` |
| `vehicle/ClutchHoldTest.cpp` `helperLaunch` | "six other engines" | the roadster |
| `core/GeometryInPlaceTest.cpp` `clickRun` | "another engine off the line" | `first` |
| `exhaust/RebuildKindTest.cpp` `builtSo` | "another engine off the line" | `first`, the hot vee, the four-cam |
| `host/AfterFirstTest.cpp` | "at load, another engine" | `first` |

Shown on the builds, not by re-running each case both ways: today's simulator with the seed in `noise.rs`, this one with it in both; 4 s of sound with a start and a rev, two seeds, every shipped build in the application's order: **187 of 305 the same hash, every build above among them.** Started up on its own build, as `RebuildKindTest` does: its three, three seeds, 9 of 9.

**4. THE OTHER 118 WERE NEVER OTHER ENGINES, AND I HAD WRITTEN THAT THEY WERE.** The first form's page said the new way gives "today's kind 3, number for number". Not for the builds on the default's own dials (`default.json`, 94 of `parts/`, the `cams/`, 8 `exhausts/`, 3 `cars/`, some findings): nothing configures them after start-up, so today a seed before the first block leaves their cylinders alone. **Whoever counted "other engines" on `default.json` so has counted moments.** With `line` they are other engines, and read differently than before. No landed case does it on such a build. Whose counts lean on it: I read every page here that names a seed. The seeded builds are `first`, the roadster, the turbo four, the economy four, the boxer, the three, the hot vee, the four-cam, the V12, the bikes: all configured, so those counts stand. X's combos too: X measured all six and the 31 archetypes (06:02 UTC): a seed at load changes every one. **So nobody's count leans on it.**

**5. The filed patches, read one by one. THIS REPLACES THE FIRST FORM'S LIST, WHICH WAS WRONG IN TWO:**

| patch | write | wants |
|---|---|---|
| `c-after-first-v2` | both kinds | nothing: this patch goes over it and does it |
| `n1-pipes-ramp-law-rows` | its unplayed way: before the first block | **`line`** |
| | its played way: at block 1 | the mark |
| `x-judge-copies` | `Scenario::seed`, into `initial` | **`line`** |
| | `seedAfterFirst` | the mark |
| `s1-volume-clock` | after the first block | the mark alone (I had said `line`: wrong) |
| `v-cam-write` | once it idles | the mark alone (I had said `line`: wrong) |
| `g-stated-lengths` | both routes, the biases written by hand | the mark alone |
| `d-clutch-hold-v2`, `n1-click-day-night`, `g-rebuild-seeds` | landed | done here |
| N4's `wip` stand files, none filed | 18 writes | N4 to say which |

Mechanical: each patch's added lines were put through the rule; it flags every row above that wants something. M's: none.

### G's two routes: form A closes NONE of the 44, and could not

The two ways to a build (written after the default; started up on itself), paired as G pairs them: **44 of 305 apart on 1d41b0ad, 44 with form A, the same 44,** by my own probe and by G's `[.groutehash]`, one list. The pairing writes the cylinders' differences and the noise by hand in both routes, so what is left is by its making not the cylinders'. G has traced them since (`g-stated-lengths.md`, 6b): 41 of its 42 run exhaust model 0, whose order is the reference's and stays; what else parts them is state the first block reads from the build before (the VR6: twelve units' state each matter). **That is HEAT's next card, after this patch:** which line reads what, who meets it, and whether `configure()` can derive it first with no fresh hash moved.

Unpaired, as the two routes come: the cylinders differ on 111 of 305 today and **on none with form A;** the sound still differs on the same 122, for start-up on itself draws a different number of times and stands at another place in the stream: the same engine, another moment.

---

## The first form (04:58; superseded by the above; its measurements stand, its list and its "number for number" do not)

sha256 `a30d9285298a7edf930cfe68570049b7c8080999691a924ceb95a36a45434486`, over 1d41b0ad and `c-after-first-v2`. `sim` 5a3f22bb. No reader yet. **It wants a values bake.**

**What it is:** form A. `Engine::spreadSeed()` gives the biases' stream its seed at every configure from the build's own dials, compared with start-up's fixed values, the outside's pressure among them. The engine's own noise still moves on by the numbers a configure drew.

**Shown:**
- **No fresh engine changes:** 305 of 305 shipped files, 4 s of sound with a start and a rev, the same hash. (One keeps the hash and not its cylinder: finding X-039, which blows up at 0.27 s and is remade by the guard: today with another cylinder, now with its own; silent either way.) (306 less the camshaft that left with the window.)
- **The cases:** six in `tests/sim/core/SameEngineTest.cpp` (after another build had run; started up on itself; a layout and size typed there and back; the pressure alone; a fault taken back; another engine asked for) and one through `SimHost` (the device again, 44.1 kHz, Economy and back). On today's code 28 of 586 and 10 of 183 checks red; with it none.
- **The default tier on this very tree: 1103 passed, 2 failed, 0 skipped of 1105.** `ui.build` and `host.sim.bakes`: stale keys, the bake's; **and in the second one check that is no key:** below.

**What the bake would move, a first figure** (the knock table alone, from the shipped builds, both simulators; one bake each):

| build | cells moved of 64 | the most, degrees | the mean |
|---|---|---|---|
| turbo four | 35 | 3.43 | +0.32 |
| twin-turbo six | 31 | 1.03 | +0.13 |
| V12 | 17 | 1.20 | -0.04 |
| 1.5 economy four | 18 | 0.77 | +0.05 |
| 1.0 three | 32 | 0.40 | -0.08 |
| high-revving six | 8 | 0.31 | +0.02 |
| **flat-plane 4.5, an eight (the check)** | **0** | **0** | **0** |

So, as read: the eights among the archetypes stay to the bit, the others move by about what a bake moves on nothing (the turbo four, its rod longer by 1 in 100,000: 27 cells, 2.6 degrees: `heat.md`, section 8). The cam maps were not baked.

**The check that is no key:** `EngineTest.cpp:642` (C's: the turbo four at 4500 rpm, its first lobe moved alone, "changes nothing" within 0.5 %) reads -1.26 %. **It is one reading of a knock-limited point.** At nine speeds 0.4 % apart the same difference has a mean of +0.12 % (sd 0.61) with this patch and +0.02 (sd 0.40) today, and is OVER the 0.5 % at 3 of the 9 speeds, **and at 2 of the 9 today.** 4500 happens to be one of ours. Held 16 s in the player it is 0.1 %, on the same engine. The rod nudged by parts in a million does not toss this coin (eight of eight stay): I took it for a real effect at first. Asked of its owner: the mean of a few speeds against the same 0.5 %.

**WHAT A SEED DOES CHANGES, and every probe of the fleet must know it:** `noise.rs` before the first block is now another MOMENT, not another engine. **Another engine: write `line` and `noise.rs`, both with the seed,** before the first block (or in `LoadOptions::initial`): the engines are then today's kind 3 (on 187 of 305 builds: see 4 above). A quality change loses `line`, as it loses the seed. Moved in the patch: `RebuildKindTest`, `GeometryInPlaceTest`, vehicle's `EngineTest` and `ClutchHoldTest`, `AfterFirstTest`. **Filed and not landed:** the list in 5 above.

---

**The fault:** each cylinder's `bias` (up to 2.5 %, "it never changes", `sim/core/cylinder.fm:104`) is drawn at every configure (`sim/engine.fm:684`) from wherever the engine's one random stream stands. A build opened after another has run gets other cylinders each time. The turbo boxer, 3000 rpm, full pedal, heat free: 265 N m fresh, 256 to 266 after others. Table and mechanism: `heat-seeds.md`.

**So does any edit that configures while the engine runs** (another layout, size, fuel, aspiration: `dialsMoved`), read in the code, not measured: typing a displacement there and back gives another engine.

## The aim

Every configure draws the biases a FRESH open of that build draws. And no fresh engine moves.

**Can every fresh hash be kept? Yes, by reading.** I had told the lead that a mend moves them all; that was wrong. The fresh draw depends on nothing but the build: from the 1st number for the 119 builds that need no configure after start-up, from the 9th for the other 187.

## FORM A, ruled by the lead (30 Dec, 16:36)

Its odd rule is to be said in the code's comment as what it is: today's behaviour kept. Form B stays open as a later tidying that needs the owner's yes.

## The two forms

| | A: the fresh draw, exactly | B: one draw for all |
|---|---|---|
| the bias from | a stream of its own, set at each configure to the 1st number if the build's dials are start-up's (compared with start-up's fixed values: see the condition below), else to the 9th | a stream of its own, always the 9th |
| the engine's own stream | still moved on by n numbers, thrown away, so everything after is as it was | the same |
| fresh hashes | **0 of 306 move** (to be shown) | 119 of 306 move: `default.json` among them |
| its price | an odd rule: "start-up's dials" must be remembered, and the air is one of them, so the same build in other weather is another engine, as today | those 119 sound a little different once |


## Three more ways to another engine (found by VER3; the lead, 30 Dec 18:57)

A device opened again, a sample rate changed, a quality changed: each makes a new instance and starts it up **on the build already in place**.

**Why they differ, from the code and the generator by hand:** start-up's own configure then draws for the build's n cylinders, not the default's eight, so the next configure draws from the (n + 1)th number, not the 9th. On `first`, a four, the 5th and 6th numbers are -0.42 and -2.17 %: VER3's figures exactly. It is the predictor's and the tests' second order once more. By reading, a custom eight comes out as fresh.

| | today | with form A |
|---|---|---|
| the device opened again, or its rate changed (`SimAdapter::prepare`, `SimHost::makeLive`) | another engine, unless an eight | **the fresh one's biases** |
| the quality changed (`SimHost::setQuality`; it carries the heat alone) | the same | **the same** |
| a fault inside the engine recovered (`Engine::recover`; by reading, HEAT's addition) | another engine: drawn from wherever the stream stands | **the same** |

**So form A cures them all, by reading, on ONE CONDITION I had not written:** "are the dials start-up's?" must compare the build's own layout, size, fuel, aspiration, geometry, air temperature **and outside pressure** with start-up's fixed values. It must NOT ask "was a configure needed?" (`dialsMoved()`), nor count the configures. Both answers depend on the way the build was reached: a build that differs from start-up in its outside pressure alone needs a configure when opened fresh, and none when the engine starts up on it.

**What it does not make equal:** the stream's place after start-up (n numbers drawn, not eight), so the burns' scatter differs. That is the same engine at another moment, not the same sound to the sample. An economy engine also runs at 48 kHz inside, and its sound differs by that.

## The cases, red today but where said

1. A build opened after another has run 2 s and 5 s: every cylinder's bias equal to the fresh one's, to the bit (a four, a six, an eight, a twelve).
2. The displacement typed away and back while running: the same.
3. **The same build is the same engine after a device change and after a change of quality** (VER3's find): the biases to the bit after `prepare` again at the same rate, at another rate, and after `setQuality` there and back; on a four, a six and a twelve (red today), and an eight (green today, by reading).
4. A build whose outside pressure alone differs from start-up's: opened fresh and started up on, the same biases (the condition above).
5. After a recovered fault: the same biases.
6. The census: 0 of 306 move (form A).

## What moves

- Tests that load by `reset()`, `applyBuild`, `reset(rate, true)`, on builds of other than eight cylinders: their engine becomes the application's. To be counted and named before the patch.

## The second half: the predictor's engine (the lead, 30 Dec 16:36)

**By reading,** the predictor writes the build and then starts up on it (`Predict.cpp`), the tests' second order: a baked four, six or twelve is baked on other cylinders than the ones a person opens, an eight on the same.

1. **Measure first, when the window is out:** one four, one six, one eight: the predictor's biases at a baked cell against the application's.
2. **The two halves cannot land apart, if the reading holds.** The predictor runs this same simulator: once every configure gives a build its fresh draw (form A), the predictor's engine IS the application's, with nothing changed in `Predict.cpp`. **So form A itself moves baked cells** of fours, sixes and twelves, though no freshly opened engine's sound but through its tables. It goes with a values bake of P's and its chain, never with a bake of keys.
3. What the bake would move is not known: up to 2.5 % a cylinder, on knock's threshold and on flat cam tops.

## How it lands (the lead, 30 Dec 16:36)

- **One patch, and it wants a VALUES BAKE of P's and its chain from the start:** in a window of its own, or with others that move values.
- "0 of 306" is the census on the tables as they are; it is not a claim that a bake of keys would do.
- **The owner is told beforehand** which builds' tables move and by how much. The first figures for that are step 1's: one four and one six, with the eight as the check that should not move.
- After the window. Nothing before.

**Size:** some ten lines in `sim/engine.fm`, a case in `tests/sim/core/`; the device's and the quality's cases go through `SimHost`, in the host's tests.

**Waiting on this card:** S1's "dials that ease" goes ON TOP of it (`s1-large-size.md`, "The older low item"). When form A is filed, S1 is told its sum, to refile over it (the lead, 31 Dec 01:35).

## REFILED as v3 (1 Jan, 01:47 UTC)

**`patches/heat-same-engine-v3.patch`,** sha256 `dcad23106509b9259529954f6834556c747427ec314c2aa8efdd0830bb134d33`, tree ad9fcb5d, one commit over main's 0429792f; d43d7721 is superseded. `sim/` is changed as before. New: the lint's rule is the 16th (B took 14 and 15) and reads every file git knows; which engine a fresh open is, by its figures (VER-S); a model switched and switched back; a scenario's seed writes its `line` too (X). **The whole default tier on that tree: 1120 passed, 2 failed, 0 skipped of 1122:** `ui.build` and `host.sim.bakes`, the stale keys the values bake clears.

## REFILED as v4, laid over the next window (1 Jan)

**`patches/heat-same-engine-v4.patch`,** sha256 `a503baca2130227320833990de25a0b75671ef5b79741da20a975199a2362d98`, tree 55cca74b, one commit over P's 9870ef29 (the 32 over main's 0e841ee6); dcad2310 is superseded. `sim/` is changed as before. **The whole default tier on that tree: 1169 passed, 2 failed, 0 skipped of 1171:** `ui.build` and `host.sim.bakes`, the stale keys the values bake clears. The exhaust's night rows that write a seed: 15 of 15, and G's "every part a rebuild switches" green (708 s). Free disk 19 to 20 GB.

**Re-laid, and what changed:**
- **Over S1's `s1-high-band-day`** (`GeometryInPlaceTest.cpp`, `clickRun`): three-way; both intents kept, its kept player and the seed's `line`.
- **G's `g-rebuild-row-hold` needed nothing:** its readings take their seed through the helper that writes `line` beside `noise.rs`.
- **N1's two new writes in `RadiateTest.cpp`:** the one before the first block is another engine, and writes `line`; the one after it is a moment, and says so. S1's wall writes its own through the helper.
- **DOES A SEED LEAK THROUGH A KEPT PLAYER (IE-C)? No.** By reading, a reset starts the program up again and `Engine`'s init sets `line` to 0. By a case: a kept player that ran with one `line`, reset and given a second, is the second on a fresh player to the bit; reset with none, the application's.
- **N1's coming guard, one Bench alive at a time:** "another engine off the line" keeps its two in scopes of their own.
- The case of a model switched there and back asks a remake of `boost.kind` only, so it holds with the flips' file beneath or without.

**OVER WINDOW (B)** (to the glide's v2, `sim` 2cdfa89e): it goes on by plain `git am`, and its own cases, the flips', the drags', the openings', the duck's and the exhaust's day ones are green there. Its whole tier was not run there.

**KNOWN, measured by VER-S (1 Jan), on `main` today and not changed by v4:** a build with start-up's own dials (118 of the shipped files, the Default among them) whose size, air pressure or air temperature is changed while the engine runs is ANOTHER engine than the same build saved and opened again: its cylinders differ among themselves by up to 2.5 % otherwise (the air's only until the key is turned off and on). The edit in place keeps the first seed; the opened file draws the second. Bore over stroke and compression: the same. On every build with other dials: the same. The cure first ruled, one seed for all, is withdrawn (below); cured otherwise, by the file below.

## FILED: `patches/heat-spread-in-place.patch`, straight behind form A v4 in window (C) (1 Jan)

sha256 `3ea0cc4d7543903732c4bc3bdc4f404051f8d15c8f1e346a9f1c2bbb95fd9c63`, tree 67546483; on the page's tier it stood on window (B) with `heat-duck-stopped` e8a40b6a (without L's trim) and `heat-same-engine-v4` a503baca; it goes on plain over form A v4 alone too. **The whole default tier on that tree: 1181 passed, 1 failed, 0 skipped of 1182:** `host.sim.bakes`, the stale keys. 10:24 to 10:50 UTC, free disk 19 GB. No bake, no shipped file's sound or table moved. Reader VER-S.

- **What it does:** where an edit in place carries the dials off start-up's own, or back, the cylinders' differences are drawn again at once, from the seed the build would have when opened. No engine is made.
- **Why not one seed for all:** it ends the null against the original, which draws from both places. On four of the fourteen null cases: 236130416 for all, 2 red (`default`, free revs, depth -1.6 dB); 123456789 for all, 4 red. With this file all fourteen are green.
- **The case** (`SameEngineTest.cpp`): size, the air's pressure, bore over stroke, compression on three builds, each moved on a running engine: equal to the same build opened, to the bit, no engine made, and back. Without the cure the Default's size and pressure are red.
- **KNOWN, kept: the air's TEMPERATURE** is the engine's from its next start on, as today and as the original does. Drawn at once, the original's cold-start null fell to 15.8 dB. Cased: unchanged while it runs, the opened build's once the key is off.
- **A case of item 15 changed, not loosened** (`AirTest.cpp`): "a pressure written while running ... no configure" took an unchanged difference as its proof, which now follows the pressure. Its witness is a mark that only a configure wipes; red when one is forced.
- `scripts/lint-air.allow`: the one line it quotes is reworded as in the source.
