# A build is the same engine every time it is opened (HEAT's card, the lead's ruling of 30 Dec 16:29; AFTER the window; nothing built)

**The fault:** each cylinder's `bias` (up to 2.5 %, "it never changes", `sim/core/cylinder.fm:104`) is drawn at every configure (`sim/engine.fm:684`) from wherever the engine's one random stream stands. A build opened after another has run gets other cylinders each time. The turbo boxer, 3000 rpm, full pedal, heat free: 265 N m fresh, 256 to 266 after others. Table and mechanism: `heat-seeds.md`.

**So does any edit that configures while the engine runs** (another layout, size, fuel, aspiration: `dialsMoved`), read in the code, not measured: typing a displacement there and back gives another engine.

## The aim

Every configure draws the biases a FRESH open of that build draws. And no fresh engine moves.

**Can every fresh hash be kept? Yes, by reading.** I had told the lead that a mend moves them all; that was wrong. The fresh draw depends on nothing but the build: from the 1st number for the 119 builds that need no configure after start-up, from the 9th for the other 187.

## Two forms, for the lead to choose

| | A: the fresh draw, exactly | B: one draw for all |
|---|---|---|
| the bias from | a stream of its own, set at each configure to the 1st number if the build's dials are start-up's, else to the 9th | a stream of its own, always the 9th |
| the engine's own stream | still moved on by n numbers, thrown away, so everything after is as it was | the same |
| fresh hashes | **0 of 306 move** (to be shown) | 119 of 306 move: `default.json` among them |
| its price | an odd rule: "start-up's dials" must be remembered, and the air is one of them, so the same build in other weather is another engine, as today | those 119 sound a little different once |

**I would take A:** the ruling's words are that a fresh open's engine does not move. B is the cleaner engine if a values bake is due anyway.

## The cases, each red today

1. A build opened after another has run 2 s and 5 s: every cylinder's bias equal to the fresh one's, to the bit (a four, a six, an eight, a twelve).
2. The displacement typed away and back while running: the same.
3. The census: 0 of 306 move (form A).

## What moves

- Tests that load by `reset()`, `applyBuild`, `reset(rate, true)`, on builds of other than eight cylinders: their engine becomes the application's. To be counted and named before the patch.
- **The bakes, to ask P:** the predictor starts up on the build itself (`Predict.cpp`: the Spec written, then `init`). By reading, that is the keep order's engine, so a baked four, six or twelve is not the one a person opens. How often it configures before a cell is read: not looked at.

**Size:** some ten lines in `sim/engine.fm`, a case in `tests/sim/core/`. A bake of keys at the least; of values if P's answer is that the baked engine changes.
