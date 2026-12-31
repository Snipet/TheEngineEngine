# A build is the same engine every time it is opened (HEAT's card, the lead's ruling of 30 Dec 16:29; AFTER the window; first form filed 31 Dec)

## FIRST FORM FILED (31 Dec, 04:58 UTC), NOT FOR A READER YET: `patches/heat-same-engine.patch`

(The hour first written here, 05:16, was wrong: it was typed, not read from the clock.) **A second form follows, by the lead's ruling of 04:30:** a test's old use of `noise.rs` before the first block must be made loud, not go on silently as another moment.

sha256 `a30d9285298a7edf930cfe68570049b7c8080999691a924ceb95a36a45434486`, over 1d41b0ad and `c-after-first-v2`. `sim` 5a3f22bb. No reader yet. **It wants a values bake.**

**What it is:** form A. `Engine::spreadSeed()` gives the biases' stream its seed at every configure from the build's own dials, compared with start-up's fixed values, the outside's pressure among them. The noise throws the same count away.

**Shown:**
- **No fresh engine changes:** 305 of 305 shipped files, 4 s of sound with a start and a rev, the same hash. (306 less the camshaft that left with the window.)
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

So, as read: eights stay to the bit, the others move by about what a bake moves on nothing (the turbo four, its rod longer by 1 in 100,000: 27 cells, 2.6 degrees: `heat.md`, section 8). The cam maps were not baked.

**The check that is no key:** `EngineTest.cpp:642` (C's: the turbo four at 4500 rpm, its first lobe moved alone, "changes nothing" within 0.5 %) reads -1.26 %. **It is one reading of a knock-limited point.** At nine speeds 0.4 % apart the same difference has a mean of +0.12 % (sd 0.61) with this patch and +0.02 (sd 0.40) today, and is OVER the 0.5 % at 3 of the 9 speeds, **and at 2 of the 9 today.** 4500 happens to be one of ours. Held 16 s in the player it is 0.1 %, on the same engine. The rod nudged by parts in a million does not toss this coin (eight of eight stay): I took it for a real effect at first. Asked of its owner: the mean of a few speeds against the same 0.5 %.

**WHAT A SEED DOES CHANGES, and every probe of the fleet must know it:** `noise.rs` before the first block is now another MOMENT, not another engine. **Another engine: write `line` and `noise.rs`, both with the seed,** before the first block (or in `LoadOptions::initial`): the engines are then today's kind 3, number for number. A quality change loses `line`, as it loses the seed. Moved in the patch: `RebuildKindTest`, `GeometryInPlaceTest`, vehicle's `EngineTest` and `ClutchHoldTest`, `AfterFirstTest`. **Filed and not landed, each to take one more line:** `d-clutch-hold-v2`, `n1-pipes-ramp-law-rows`, `s1-volume-clock`, `v-cam-write`, `x-judge-copies`; N4's scratch drivers. Left alone they stay green and test one engine where they mean several.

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
