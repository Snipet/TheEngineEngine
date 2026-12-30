# A build is the same engine every time it is opened (HEAT's card, the lead's ruling of 30 Dec 16:29; AFTER the window; nothing built)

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
| the bias from | a stream of its own, set at each configure to the 1st number if the build's dials are start-up's, else to the 9th | a stream of its own, always the 9th |
| the engine's own stream | still moved on by n numbers, thrown away, so everything after is as it was | the same |
| fresh hashes | **0 of 306 move** (to be shown) | 119 of 306 move: `default.json` among them |
| its price | an odd rule: "start-up's dials" must be remembered, and the air is one of them, so the same build in other weather is another engine, as today | those 119 sound a little different once |


## The cases, each red today

1. A build opened after another has run 2 s and 5 s: every cylinder's bias equal to the fresh one's, to the bit (a four, a six, an eight, a twelve).
2. The displacement typed away and back while running: the same.
3. The census: 0 of 306 move (form A).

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

**Size:** some ten lines in `sim/engine.fm`, a case in `tests/sim/core/`.
