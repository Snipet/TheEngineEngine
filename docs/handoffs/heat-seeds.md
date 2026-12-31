# Independent runs: a seed, not a nudge (HEAT, 30 Dec 2026, 13:08 UTC; the lead's question; measured on four builds)

**WHEN `heat-same-engine` HAS LANDED (filed 31 Dec), KIND 3 IS WRITTEN OTHERWISE:** a seed in `noise.rs` is then always another MOMENT. Another ENGINE: write `line` and `noise.rs`, both with the seed, before the first block (or both in `initial`). In a test, a moment's line says `// lint: moment`; `scripts/lint.sh` is red otherwise.

**AND TODAY, BEFORE IT LANDS, KIND 3 DOES NOT WORK ON 118 OF THE 305 SHIPPED BUILDS** (measured 31 Dec, two seeds): those on the default's own layout, size, fuel and air: `default.json`, most of `parts/`, `cams/`, some `exhausts/` and `cars/`. Nothing configures them after start-up, so the seed leaves their cylinders as they were: you ran kind 2. Read `cyl[0].bias` after the first block: -1.4079 % with a seed is the default engine still. **Whose counts lean on it:** of the pages here that name a seed, none but perhaps X's combos (asked, 31 Dec); every other ran on a build that is configured.

## READ THIS FIRST: which engine did you run? (30 Dec; the lead's and N4's catch)

Each cylinder burns a little more or less than its neighbours for good (its `bias`, up to 2.5 %). **It is drawn from the same stream, at every configure.** So a seed can give you another ENGINE, not another moment. Three kinds of run; say which yours is:

| kind | how | for |
|---|---|---|
| **1. The default engine** | no seed | what a person meets: a stall, a torque, a table for the owner. **Measured first, and given by itself in every count (k = 0)** |
| **2. The same engine, another moment** | the seed written AFTER the first block | how much of a reading is chance, for the default engine |
| **3. Another engine off the line** | the seed written before the first block, or `SimHost`'s `LoadOptions::initial` | whether a law or a bound holds across engines; labelled so |

Seen on `first`, cylinder 1: -2.28 % by default, -2.46 with a seed at load, by which every reading of torque and sound moves a little.

**`SimHost` with `initial` IS KIND 3** (read and measured, `first`): the first two cylinders' biases -2.28 and +0.67 % without, -2.46 and +0.85 with a seed. It has no way to kind 2: `hold` would write the seed before every block and freeze the stream.

**THERE IS NOT ONE DEFAULT ENGINE** (corrected 30 Dec, 16:36: I had written "any build" of the fresh open, and that the tests' order is never the application's). The engine's stream starts at 123456789; start-up draws eight biases from it for the default's eight cylinders; each configure after that draws again from where it stands. Reproduced by hand from the generator. Cylinders 1 to 4, %:

| how the build is reached, no seed anywhere | biases | drawn from |
|---|---|---|
| **the application, opened fresh: 177 of the 306 shipped builds, every archetype** | -2.28 +0.67 -2.19 -0.25 | the 9th number on |
| **the same: 119 builds**, whose layout, size, fuel and air are the default's (no configure is needed) | -1.41 +2.28 +1.65 +0.31 | the 1st on |
| ten singles | cylinder 1 -2.28, the rest unused | the 9th |
| **opened after `default.json` had RUN 2 s; 5 s** | +1.73 -2.20 +1.07 +0.62; -1.95 -1.07 -0.64 +0.21 | wherever it had got to |
| opened after `default.json` was open and never started; stopped and started; opened over itself | as fresh | |

**The two orders of calls in a test:**

```
// THE APPLICATION'S ENGINE (the census's order)
player.reset(48000.0);           // the default's engine
applyBuild(player, build);       // the build over it

// NOT the application's, but for builds of eight cylinders
player.reset();
applyBuild(player, build);
player.reset(48000.0, true);     // start-up on the build itself: n biases drawn for ITS n cylinders,
                                 // then again from the (n + 1)th number
```

The second gives a four -0.42 -2.17, a six -1.21 -1.95, a twelve -0.49 +1.27; an eight the application's own. So `RebuildKindTest.cpp`'s hot vee and four-cam V8 ARE the application's engines, its `first` is not.

- **So a person who opens a build after playing another gets another engine each time.** The turbo boxer at 3000 rpm, full pedal, through SimHost: 265 N m opened fresh; 256 to 266 after others had run; one seeded 272. (Heat free from the application's warm start, the engine dyno, 20 s in.) `cylinder.fm:104` says of the bias "it never changes".
- **Ruled a fault** (the lead, 30 Dec 16:29): the card is `heat-same-engine.md`.

### A second trap of the same kind: is the heat FREE or HELD?

A probe that writes the warm engine's temperatures again and again (coolant 368 K, oil 378, walls 455) does not run the engine a person drives: under load theirs move. **Every figure says which.**

- **FREE** (the application: `SimAdapter`, `LoadOptions::initial = warmEngine()`, written once): anything started so or cold and then left alone. Of mine: the long census, the stops and restarts, the walls' 25 minutes, the seeds and switches above.
- **HELD, by design:** the dyno's sweeps and `tee-dyno` when warm (`Dyno.cpp`), the predictor and with it the bakes and TUNE's curves (`Predict.cpp`; `Bake.cpp`'s idle gate when its timeline is warm), any timeline or scenario with `"warm": true` in `tee-render` and `tee-validate` (`LoadOptions::hold`), the calibration tests (`tests/sim/calibration/`). Of mine: every dyno point on `knock-light-load.md`, the camera and clatter probes.

So the curve TUNE shows and the car's pull are two engines by their heat (P and FP measured the gap: `heat.md`, section 11).

### My own patches by this rule

| | rests on | on the default engine |
|---|---|---|
| `heat-coolant`, `heat-diesel-noise`, `heat-loudness-highpass`, the long census, H2's and D's subsets | no seed anywhere: the default engine, ONE draw a cell | they are it. What they lack is kind 2: a "0 of 30 died" is one moment of each |
| `heat-slow-states`; the walls' 25 minutes | the same; the three module cases have no engine | they are it |
| the walls and the hot vee's crossover, 1 to 2 | seeds, kind 3 | read now (an eight, so the application's): 0.899 without the walls, 0.903 with. Kind 2, twelve moments: 0.916 and 0.923, paired +0.007 (standard error 0.012) |
| `first`'s muffler off, 60 seeds | kind 2 already (written at block 5) | the un-nudged pair was the outlier, 1.344 |
| the Scope's case, ten cycles' mean (over 1000 kPa) | nudges | default 1160 with the walls, 1166 without. Twelve moments 1142 to 1186; twelve other engines 1144 to 1174. The bound stands on all three kinds |
| the stopped engine | a proposal | nothing run |

## The recipe

**One field: `noise.rs`** (an int, `sim/engine.fm:234`; set to 123456789 at every init). Every run starts from it, so two runs of one build draw the same numbers in the same order.

| you use | write it so | what is new |
|---|---|---|
| `EnginePlayer` | after `reset(rate, true)`, before the first `process()`: `instance().write(schema(), "noise.rs", seed, error)` | the cycle to cycle draws AND each cylinder's fixed bias |
| `EnginePlayer` | the same, after the first block | the draws alone: the same engine, another moment |
| `SimHost` | `LoadOptions::initial.push_back({"noise.rs", seed})` | **another engine: the biases redrawn** (measured), the same again for the same seed |

- **Seeds far apart: `1 + 1000003 * k`.** The generator's first number is nearly the seed itself: 1001 and 1002 gave cylinder 1 the same bias to five places.
- **Comparing A with B:** the same seed in A and in B, then the mean of the differences over the seeds. A chance is counted over SEEDS, never over runs.

## What it reseeds, and what not

- **Yes** (they draw from `noise`): the burn's size and length, the spark's and a diesel's scatter, misfire at the dilution limit, knock's draws, pops, a diesel's delay, and the exhaust's flow and jet noise: the newer exhaust shares it too (`exhaust.fm:230`, `shared = 1`; its own `net.rs` stands unused).
- **Each cylinder's bias** (2.5 % at the most): drawn at every configure: a seed written before the first block redraws it, and so does whatever ran before.
- **No** (each its own fixed seed at init): the mechanical voices and the forced induction's noise (`ex.noise.rs`), starter, fan, gears, valve gear, injectors, belts, gates, bike, the pops' own crackle, the scene's tyres and wind, truck air. If your reading is of one of those, write that one too. On these four idles `ex.noise.rs` and the pops changed no spread by more than half a point.
- Not looked at: two-strokes.

## The measure that tells them apart

Two runs of one build look alike anyway: the same start, the same settling (raw correlation 0.7 to 1.0 whatever one does: **useless**). So: the mean of 24 other seeds taken off each run, and what is left correlated between runs, 12 a way, 10 ms blocks of idle.

| what is left, correlated at 1 to 2 s / 3.5 to 4.5 s / 6 to 7 s | nudged (coolant + 0.001 to 0.012 K) | seeded |
|---|---|---|
| `first`: sharpest step | 0.49 / 0.18 / 0.14 | 0.06 / 0.00 / 0.08 |
| `first`: rms | 0.76 / 0.17 / 0.46 | 0.16 / -0.01 / -0.04 |
| `v8.json`: sharpest | 0.61 / 0.62 / 0.47 | 0.05 / 0.06 / 0.07 |
| `v8.json`: rms | 0.52 / 0.59 / 0.40 | 0.05 / 0.00 / 0.00 |
| economy four: sharpest | 0.61 / 0.41 / 0.39 | 0.06 / -0.01 / 0.06 |
| hot vee: sharpest | 0.43 / 0.15 / 0.13 | 0.05 / 0.05 / 0.04 |

- **The quick test:** `noise.rs` read at the same moment of two runs. Equal in 100 % of nudged pairs at 4.5 s on `v8` and the economy four, 15 % on `first` and the hot vee; in none of the seeded.
- **What it costs:** N runs that share a correlation r are worth N / (1 + (N - 1) r). At 0.18, eighty are worth five. At 0.4, twenty are worth two and a half.
- **What it did to me:** `first`'s muffler typed off read 1.14 at "12 sigma" over 80 nudged runs, 0.98 at 1.5 sigma over 60 seeds.
- **And the other way:** a nudged spread can be too NARROW. `v8`'s sharpest step in the last half second: sd 3 % over ten nudges, 12 % over ten seeds. A bound set from nudges is then too tight, and a sound change goes red.

## When which

- **A SEED** asks: how much of this reading is chance? Bounds, floors, medians of copies, "is A different from B", "how often is this case red".
- **A NUDGE** asks: does the outcome hang on the start? A latch, two idles, a stall or not, a bake's near tie: one draw held still while the state moves by a hair. That is right, and a yes there is a yes. Its COUNT (3 of 12) is not a probability.
- **Both** when a state is chosen and you want how often: seeds, each with its nudges.
- A nudged set that shows a wide spread still shows it. One that shows a narrow spread, or a mean apart, shows little.

## Limits

Idle, bench, 7 seconds, one tree (the exhaust walls over G's stack). At load, or with the bias redrawn, not measured. The figures are of ten to twelve runs a way.
