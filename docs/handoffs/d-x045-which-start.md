# X-045: which start is right, built at the load or at the first fade (D, the integrator; 10 Dec, 20:58 UTC by `date -u`)

The question as I left it on 29 Nov (docs/handoffs/d-next-window-list.md, section 4):
- the line, sim/engine.fm `dialsMoved()` `|| exh.wanted() != exh.model`, also changes how a build that asks for the
  builder starts from its load;
- ten builds move;
- the DecisionsTest step waits for X.

This page answers the question from a reading of the code and a probe. It changes no code and needs no bake.

## What a load does today (measured 10 Dec, c9681433, `[.x045load]`: the exhaust the load leaves before the key)

| build | the switches ask for | exh.model and tel.exhaust.model before the key |
|---|---|---|
| archetypes/four-cam-v8-50 | exhaust.model 1, boost.model 1 | 1 and 1 |
| archetypes/turbo-four-20-gdi | exhaust.model 1, boost.model 1 | 1 and 1 |
| exhausts/zoomies | exhaust.model 1, boost.model 0 | **0 and 0** |
| exhausts/dual-x-resonated-valved | exhaust.model 1, boost.model 0 | **0 and 0** |
| combo/findings/x038-boost-tiny-primary | exhaust.model 0, boost.model 1 (the builder implied) | **0 and 0** |

(The same five read the same on today's tree and with item 15's stage 1, which doesn't touch this.)

**Why, from the code:**
- A configure clears the exhaust and takes `model = wanted()` (sim/exhaust/exhaust.fm, `clear()`). So any build whose
  load moves a dial gets the builder it asks for at the load. That's every archetype: their layout, size, fuel or
  aspiration differ from the default program's.
- A build that differs from the default program ONLY in exhaust.model or boost.model moves no dial. It gets no
  configure, so the switch is taken by `holdModel()` and the builder waits for the first fade, in a rendered block
  after the key. These are the eight exhaust presets ("a part build: only spec.exhaust") and the two x038 findings
  (boost.model 1 and a bore).

The two starts are not two designs. The second is an accident of which fields a load happens to move. The 29 Nov null
says it: 157 of 167 identical with the line, and the ten that move are exactly the builds that change nothing but those
switches.

## Recommendation: built at the load

- **It is what every shipped car already does.** Two archetypes were read directly above. All 31 are unmoved by the
  line (29 Nov), which they would not be if any waited for the fade. The line makes the ten others do the same, and
  moves none of the 157.
- **It is what the program initialised over the build does** (#337's reference: the decisions case's "over" route).
  The line makes the load agree with it. Today a stopped engine on a part build reports tel.exhaust.model 0 while it
  asks for 1: X-045 as found.
- **The fade exists for a switch while running,** so a change doesn't click. A build loaded on a stopped engine has
  nothing sounding to cross-fade from. Building it at the load is the at-rest build the exhaust already does after a
  configure (`atRestBuild`, the pipes soaked at rest).
- **Against it:** the first second of running moves on the ten (speed 3 s after start by up to 6 rad/s: dual-x 96.10
  to 102.27). That's a change to what those builds sound like as they start, the same as the archetypes already
  sound. Nobody has ruled the late start right; it's only what happened.

## What the ten builds' references and findings would need

- **The eight exhaust presets:**
  - No combo reference, Known.h entry or bound reads them by name: a grep of tests/ and tools/ for "exhausts/".
  - Their readers are tests/host/LoaderTest.cpp:78 (load only) and tests/sim/exhaust/EngineTest.cpp:569 (the dual X
    soak). The soak loads only the preset's spec.exhaust over the v8 build and applies the whole build, which by its code
    moves the v8's dials and so configures. Neither reads the start's sound.
  - So their start moves and no recorded figure does. What's needed: the ten builds' `[.simhash]` rows restated in the
    window's null as "moved by X-045, by ruling", and nothing else. To confirm in the window by running the exhaust
    package's tier on the line.
- **combo/findings/x038-boost-tiny-primary and -tailpipe:**
  - Package X's reductions of X-038 (a primary or tail of hundredths of a millimetre, diverging), run as
    `tee-fuzz --build <file> --seed 298 --seconds 10`.
  - X-038 is retired (the bores' 10 mm floor, 5ff6b27d; the bake's soak 223f4301) and Known.h holds no record for it.
  - With the line, the builder is built at the load, before the first second. What's needed: one `tee-fuzz` run of each
    on the line's tree, to confirm the floor still holds them, which is X's tool. If either diverges, X-038 reopens for G.
- **The decisions case:** its `exhaustBuilt()` split sets the model-0 pipes aside while the builder runs, as FieldDiff.h's
  inertKind does. It's written first, in X's file with X's read, red on today's tip and green with the line (the
  lead's order of 29 Nov). X-045's two Known.h records leave with the line.
- **The stopped engine and the air (found 10 Dec, item 15's case):** a pressure written while stopped reaches the
  parts only at the key. `dialsMoved()` doesn't count `spec.env.pressure`. Same class; if the window rules "built at
  the load" for the exhaust, the same reading asks whether a stated pressure should configure a stopped engine too.
  It's a question, not part of X-045.

## The order, when the window opens

1. X's restated decisions case (red today).
2. The line (the case green).
3. The null with the ten named.
4. `tee-fuzz` on the two x038 findings.
5. The exhaust package's tier.

The line and the case land together. Local now: x045-local c04ee2e7, and the stash of 29 Nov (the line, and Known.h's
two records out).
