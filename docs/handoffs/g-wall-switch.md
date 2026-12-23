# G: the wall filters' switch (duct.fm:329), mended: `g-wall-switch.patch`

**DRAFT, NOT FILED (05:21Z, 23 Dec).** The patch file is not here yet. It waits for the dev tier on 8ac0145d (running) and the lead's ruling on one nightly red: host.sim.nightly, tests/host/EngineTest.cpp:993. first.json's held turbo step at 1796 rpm reads 392.3 N·m against 384.2 ± 2 %; the base 0b92f624 reads 391.5 and passes. Not yet shown to be a coin.

Card G, 23 Dec. The patch `docs/handoffs/patches/g-wall-switch.patch` holds two commits on
`g-valvesolve-default-0.patch` (0b92f624, on 966c1896). It applies after that patch; sim/ has not moved on
the tip since 966c1896 (checked at 76b57fd5).

## What it mends

A pipe's wall filters (three first-order shelves, `Duct::wallOn` when the loss at 10 kHz passes 0.5 dB) switch on
and off as the gas warms or a length or bore is edited. At an off→on switch the shelves took up the states they held
when they last went off. Those states belong to another moment's waves, so the sound stepped in one sample: a click.
IE-X measured it at a cold start (three-cylinder 22×, kei 7.9×) and VER-G heard it on a bore edit.

The mend: at an off→on switch, each shelf's state is put at its steady state on the next sample's wave,
s = (1 − b0)·x. Each shelf passes the lows whole, so the first sample after the switch is the wave unchanged and
the shelves take hold from there. Off switches are not touched; no measure below needs it.

The mend is a departure from the reference, like `portHeat` and `flowClose`. A hidden field,
`spec.exhaust.wallSeed` (default 1, "Whole"; 0, "Reference"), goes through `XBuild::wallSeed` to each builder
pipe's `Duct::wallSeedOn` in `shape()`. Model 0's pipes never seed, and neither do intake runners. The two identity
tests (EngineTest.cpp:105–108, ExhaustTest.cpp:40) set the field to 0 beside the other departures they already
turn off. Their bounds are unchanged.

The second commit exists because the first gated the seed on `Duct::wallWhole`. Its tier failed both identity
tests: exhaust.engine-1 measured −0.03 to −1.6 dB against ≥ 60, and exhaust.harness −55.5 and −54.2 dB against
< −60. Those two reds are why the gate is now its own field.

## Evidence (the tip with the default at 0; IE-X's harness, `build.zstart`: a cold start over 16 s, each switch's 3 ms corner against the 30 ms either side)

- **Moved files.** 36 of 306 files move and 270 are identical (table below). Under the final gate (8ac0145d) the
  sweep is identical line for line to the first gated form's, on all 306 files and all 274 switch rows, the 81 off
  switches included.
- **On switches.** Tip: 194 on switches, 3 over 3×: three-cylinder (part) 22.08×, the diesel-20's archetype
  8.86× and the kei (part) 7.87×. Mended: 193 on switches, one over 3×, the diesel-20's at 8.86×. It is unchanged
  and is the knock, not the wall.
- **What an off switch does.** Tip: 80 off switches, none over 3×. Mended: 81 off switches, worst 1.51×
  (diesel-marine-v12). An off switch leaves its shelves' states as they are and passes the wave whole from the next
  sample, so there is nothing to step.
- **Edit case** (`tests/sim/exhaust/WallSwitchTest.cpp`, [exhaust][engine][wall][part-2]). This is VER-G's drive:
  the three-cylinder's bore at 800-sample frames, the hand at frame 240.
  - +12 % over 60 frames, held 1.5 s and given back: tick 0.130, peak 1.05× the idle's.
  - +12 % dragged over 3 s: tick 0.049, peak 1.03×.
  - The bounds are tick < 1 and peak < 1.5. At the tip the same case reads 11.391 / 6.83 and 7.552 / 4.03, and
    fails.
- **VER-G's three ways** (`verg-return.cpp.txt`, the three-cylinder's bore +12 %, the twelve moments, N1's
  `shapeUsed` line in for all three), measured on the final gate. Tip → mended:
  - way 1 (VR_OUT=60, given back), the tick at the return: 0.56–6.74 → 0.054–0.144; the peak 1.01–3.63× →
    1.00–1.21×.
  - way 2 (VR_OUT=150, given back, at rest), at the return: 0.52–11.39 → 0.082–0.227; the peak 1.13–6.83× →
    1.03–1.21×.
  - way 3 (VR_OUT=180, dragged, not given back), on the way out: the four moments that clicked,
    7.55 / 5.12 / 7.79 / 7.61 → 0.049 / 0.350 / 0.235 / 0.253. They are now inside the 0.09–0.41 the other eight
    moments read at the tip and still read.
- **Reference.** ref.null 11/11; exhaust.engine-1, engine-2 and harness pass.
- **Tier**: running (ctest --preset dev on wtV 8ac0145d); predicted 986/988, reds host.sim.bakes and host.sim.cases (:636–637, stale tables) only

## The 36 moved files (tip → mended)

| file | switches | worst ON switch, times its surroundings | worst OFF switch | sharpest corner at a switch |
|---|---|---|---|---|
| archetypes/air-cooled-flat-six-36.json | 8 → 8 | 1.02 → 0.77 | 1.06 → 1.06 | 0.05268 → 0.04600 |
| archetypes/big-block-74-pushrod-v8.json | 5 → 5 | 1.19 → 1.19 | 0.00 → 0.00 | 0.00448 → 0.00448 |
| archetypes/boxer-four-turbo-unequal.json | 4 → 5 | 0.82 → 0.81 | 0.67 → 0.98 | 0.02249 → 0.03412 |
| archetypes/diesel-20-common-rail.json | 6 → 6 | 8.86 → 8.86 | 0.82 → 0.84 | 0.02698 → 0.02698 |
| archetypes/economy-four-15.json | 5 → 5 | 0.71 → 0.86 | 0.54 → 0.84 | 0.02752 → 0.02868 |
| archetypes/flat-plane-v8-39-twin-turbo.json | 5 → 5 | 0.68 → 0.56 | 0.48 → 1.12 | 0.07106 → 0.04197 |
| archetypes/hot-hatch-16-16v.json | 2 → 2 | 0.80 → 0.83 | 0.90 → 0.94 | 0.03370 → 0.03370 |
| archetypes/kei-660-triple-turbo.json | 3 → 3 | 0.92 → 1.08 | 0.00 → 0.00 | 0.00015 → 0.00017 |
| archetypes/pushrod-v6-38.json | 11 → 11 | 0.93 → 0.93 | 0.88 → 1.36 | 0.02199 → 0.01842 |
| archetypes/small-block-57-carb.json | 4 → 4 | 0.78 → 0.78 | 0.00 → 0.00 | 0.02318 → 0.02318 |
| archetypes/straight-six-twin-turbo-30.json | 5 → 5 | 0.51 → 0.48 | 0.00 → 0.00 | 0.00016 → 0.00017 |
| archetypes/three-cylinder-10-turbo.json | 3 → 3 | 0.35 → 0.85 | 0.00 → 0.00 | 0.00022 → 0.00022 |
| archetypes/turbo-four-20-gdi.json | 5 → 5 | 0.82 → 0.83 | 0.64 → 0.65 | 0.01748 → 0.02313 |
| archetypes/twin-cam-roadster-18.json | 4 → 4 | 0.79 → 0.79 | 0.47 → 0.43 | 0.03766 → 0.03768 |
| archetypes/v6-35-na.json | 8 → 8 | 0.75 → 1.09 | 0.45 → 0.94 | 0.01663 → 0.01051 |
| archetypes/v6-35-twin-turbo-pickup.json | 8 → 8 | 0.86 → 0.84 | 0.68 → 0.52 | 0.01593 → 0.01670 |
| archetypes/vr6-28.json | 5 → 5 | 1.14 → 1.22 | 0.00 → 0.00 | 0.00366 → 0.00366 |
| combo/findings/x004-six-launch.json | 2 → 2 | 0.58 → 0.58 | 0.41 → 0.67 | 0.04477 → 0.04477 |
| combo/pack/small-four-all.json | 2 → 2 | 0.74 → 0.74 | 0.68 → 0.78 | 0.17556 → 0.17216 |
| combo/pack/turbo-six-all.json | 2 → 2 | 0.87 → 0.87 | 0.66 → 0.50 | 0.11060 → 0.11060 |
| exhausts/dual-x-resonated-valved.json | 4 → 4 | 0.55 → 0.37 | 0.55 → 0.70 | 0.10943 → 0.10943 |
| first.json | 5 → 5 | 0.82 → 0.83 | 0.64 → 0.65 | 0.01748 → 0.02313 |
| parts/engines/air-cooled-flat-six-36.json | 4 → 4 | 0.62 → 0.62 | 0.78 → 0.78 | 0.04902 → 0.04906 |
| parts/engines/big-block-74-pushrod-v8.json | 5 → 5 | 0.74 → 0.80 | 0.00 → 0.00 | 0.00720 → 0.00720 |
| parts/engines/boxer-four-turbo-unequal.json | 6 → 7 | 0.95 → 1.04 | 0.77 → 0.78 | 0.04020 → 0.04085 |
| parts/engines/diesel-20-common-rail.json | 4 → 4 | 0.01 → 0.01 | 0.98 → 0.84 | 0.00154 → 0.00139 |
| parts/engines/economy-four-15.json | 3 → 3 | 0.60 → 0.43 | 0.46 → 0.42 | 0.02075 → 0.01835 |
| parts/engines/kei-660-triple-turbo.json | 2 → 2 | 7.87 → 0.48 | 0.00 → 0.00 | 0.15224 → 0.00145 |
| parts/engines/pushrod-v6-38.json | 15 → 15 | 1.06 → 1.06 | 0.72 → 0.97 | 0.06146 → 0.08673 |
| parts/engines/small-block-57-carb.json | 3 → 3 | 0.61 → 0.61 | 0.00 → 0.00 | 0.01172 → 0.01172 |
| parts/engines/straight-six-twin-turbo-30.json | 5 → 5 | 0.87 → 0.87 | 0.00 → 0.00 | 0.00086 → 0.00086 |
| parts/engines/three-cylinder-10-turbo.json | 3 → 3 | 22.08 → 0.74 | 0.00 → 0.00 | 0.23670 → 0.00217 |
| parts/engines/turbo-four-20-gdi.json | 5 → 5 | 0.88 → 0.83 | 0.50 → 0.87 | 0.01754 → 0.01522 |
| parts/engines/v6-35-na.json | 16 → 14 | 0.76 → 0.92 | 0.85 → 0.77 | 0.05874 → 0.08659 |
| parts/engines/v6-35-twin-turbo-pickup.json | 12 → 12 | 0.90 → 1.13 | 0.89 → 0.80 | 0.04596 → 0.06601 |
| parts/engines/vr6-28.json | 5 → 5 | 0.72 → 0.72 | 0.00 → 0.00 | 0.00599 → 0.00599 |
