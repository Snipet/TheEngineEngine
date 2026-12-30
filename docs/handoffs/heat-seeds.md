# Independent runs: a seed, not a nudge (HEAT, 30 Dec 2026, 13:08 UTC; the lead's question; measured on four builds)

## The recipe

**One field: `noise.rs`** (an int, `sim/engine.fm:234`; set to 123456789 at every init). Every run starts from it, so two runs of one build draw the same numbers in the same order.

| you use | write it so | what is new |
|---|---|---|
| `EnginePlayer` | after `reset(rate, true)`, before the first `process()`: `instance().write(schema(), "noise.rs", seed, error)` | the cycle to cycle draws AND each cylinder's fixed bias |
| `EnginePlayer` | the same, after the first block | the draws alone: the same engine, another moment |
| `SimHost` | `LoadOptions::initial.push_back({"noise.rs", seed})` | the sound is another, and the same again for the same seed (shown); the bias not read there |

- **Seeds far apart: `1 + 1000003 * k`.** The generator's first number is nearly the seed itself: 1001 and 1002 gave cylinder 1 the same bias to five places.
- **Comparing A with B:** the same seed in A and in B, then the mean of the differences over the seeds. A chance is counted over SEEDS, never over runs.

## What it reseeds, and what not

- **Yes** (they draw from `noise`): the burn's size and length, the spark's and a diesel's scatter, misfire at the dilution limit, knock's draws, pops, a diesel's delay, and the exhaust's flow and jet noise: the newer exhaust shares it too (`exhaust.fm:230`, `shared = 1`; its own `net.rs` stands unused).
- **Each cylinder's bias** (2.5 % at the most): drawn at load, so only by a seed written before the first block.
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
