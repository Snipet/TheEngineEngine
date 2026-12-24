# M: m-rate-strikes: a strike the same event at any rate (N3's 48 kHz find, 24 Dec)

`docs/handoffs/patches/m-rate-strikes.patch` (one commit, `git format-patch`; sha256 `a37e75f0b4863a4e…`; sim
tree `6dd0b430`, tests tree `58af7d4f`). **Refiled at 10:46 UTC** in place of 2b59e31c. The only change is a comment
in `RateTest.cpp`, which carried this page's first, wrong account of the rattle; the trailing blank line went with
it. The sim tree is the same. The checks below ran on 2b59e31c's commit, 741f9754; on the refile, the rate case was
run again and passed. It is based on the tip a980f475 with `s1-guard-bounds.patch` (04e6dd49) applied
by `git am`, and it touches only `sim/sound/**` and `tests/sim/sound/**` (mine). Written 24 Dec, about 10:00 UTC.
It asks for the lead's read, and VER-G reads it for the sound.

## The find, confirmed

N3 found that at 48 kHz (ECONOMY, the sim with `#define TEE_ENGINE_RATE_48000`) the mechanical sounds are about 6 dB
too loud. My run used one binary and both rates (`tee-render --sim`, two trees that differ only by that define). It
measured the voices alone: the A-weighted energy of the mix minus the same mix with `sound.mechanical 0` and
`voices.level −60`, at the same rate. Settings: `sound.autoLevel 0`, camera 'Engine bay', `p-idle-warm`, 8 to 14 s.

| Build | 48 over 96, before | after |
|---|---|---|
| first | +5.6 dB(A) | −0.2 |
| archetypes/small-block-57-carb | +5.8 | +0.0 |
| diesel-pickup-tuned | +5.9 | +0.0 |
| archetypes/v12-65 | +5.7 | −0.0 |

**The cause.** Every strike is a kick one sample long into a cookbook bandpass (`lib/biquad.fm`, 0 dB at its
centre). A unit kick rings exactly b0 of energy into such a filter (checked in double: Σh² / b0 = 1.0000), and b0
grows as the sample does: about twice as large at 48 kHz. The block has the same problem: it is driven by the
pressure's rise over one sample. Strikes per second do not change with the rate, so at 48 kHz each one rings about
twice the energy: about 6 dB. Noise was already rate-normalised (`nScale`), and phase-driven tones do not depend on
the rate.

## The mend

Each kick is scaled so the same strike rings the same energy at any rate:

- **High resonators:** `osc.fm`'s new `strikeGain(fc, q, rate)` = sqrt(b0(96 kHz) / b0(rate) × rate / 96000), one
  value per mode, computed at setup. This covers the reference's valves (2.3 to 6.4 kHz), its injectors (7.2, 10.5
  kHz), the knock (6.2, 9.6 kHz), the diesel's clatter (six modes), the pump, the solid lifters (4.8, 7.5 kHz) and
  the direct injectors (4.5, 8.2 kHz).
- **Low resonators:** a plain `kS` = rate / 96000, which is what `strikeGain` comes to there. This covers the block's
  drive (dp/dt), the piston's slap, the starter's knock, clack and strike, the gate's chatter, the gearbox's rattle,
  and the bike's chain and dry clutch.

The plain halving first left the V12 at +1.2 dB. Once the valvegear's scheduled taps were scaled too, the high modes
were still 0.4 to 1.1 dB low at 48 kHz: near the top, the cookbook design warps and b0 grows less than twice. That is
why the high resonators use `strikeGain`.

**96 kHz to the bit.** `strikeGain` at 96 kHz is x / x × 1, and sqrtf(1) = 1, exactly. kS is 96000 / 96000 = 1.
Each kick is the old kick × 1.0f, which is exact.

- **The census** (D's `[.simhash]` with the parts, `TEE_CORE_SIM` pointed at the old tree and then at the new one):
  306 of 306 identical.
- **The four builds above:** the 96 kHz renders, with the voices on and off, are identical byte for byte (8 of 8).

## Every other place that kicks or differentiates per sample (item 3), a line each

- **Gear whine, the final drive, belts, the fan, the timing chain's whine:** phase-driven tones, so they do not
  depend on the rate. Their noise is `nScale`'d. Nothing to do.
- **The gearbox's neutral rattle (gears.fm): OPEN, a later card of mine (the lead, 10:10).** Its kick is now scaled
  (kS), but its level still moves with the step. In the rig (a dog box at 13.3 Hz, a 4 % ripple), against 96 kHz,
  it reads +1.7 dB at 48 kHz and +2.1 at 192, ±0.15 dB from one window to the next. Measured in the real solve (the
  first read of this page guessed micro-strikes from a Python copy; that was wrong):

  | Rate | Strikes a second | Σk² a second |
  |---|---|---|
  | 48 kHz | about 320 | 3.6e3 |
  | 96 kHz | about 213 | 2.4e3 |
  | 192 kHz | about 320 | 3.6e3 |

  The crank's drive is the same at every rate. **So 96 kHz is the odd one:** the three loose gears' bounce settles
  into a different pattern at its step. 48 and 192 agree. A threshold that treats a slow strike as resting changes
  nothing (no strike is under 0.01 rad/s).
  - **What the mend would be:** a contact solve that does not depend on the step. Each strike's moment would be found
    within the sample (where the gear crosses its backlash), not at the sample after, and the restitution applied
    there.
  - **What it would move at 96 kHz:** the census, 0 of 306 hashes. I ran it with the rattle silenced outright, and
    nothing moved: the census window never rattles (that needs neutral, the clutch in, the box driven). Where it does
    rattle, the level moves by up to about +1.7 dB, towards 48's and 192's, if the step-free solve lands where they do.
    That is not measured until the solve is written.
- **The supercharger (drives.fm):** a phase-driven whine and `nScale`'d noise. Nothing to do.
- **The turbo (N2's boost):** its whistle and noise are rate-normalised. Its anti-lag bang is a one-sample kick
  (`sound.fm:196`, `bangRes.tick(kick)`, from `alKick` in `machine.fm:~1032`). Its chance is drawn each sample
  (`randf > 0.9935`, `machine.fm:~1026`), and `alLeft` is 48 samples. So its rate, its length and its size all
  depend on the rate. That is N2's to mend; I have not touched it.
- **The starter (starter.fm):** knock, clack and strike are scaled (kS). The reference's `tickStarter` (extras.fm) is
  continuous. Nothing more to do.
- **G's exhaust pops:** already rate-aware (`pop.fm`'s `pClick`, `aClick`).
- **The gate's chatter, the bike's chain and dry clutch:** scaled (kS), in the case below.

## The case and its break (item 4)

`tests/sim/sound/RateTest.cpp`, `[sound][rate]`, "rate: every strike rings as loud at 48 kHz as at 96, within 0.5 dB".
Nine strikes are each played at 48 kHz and at 96 kHz (the rig now takes a rate and carries the reference's bay on
channels 20 to 22), and their levels are compared over 1 s. With the mend, the largest gap is +0.26 dB (the bay's
valve and injector clicks). The others are within 0.2 dB (the knock −0.03, the solid lifters +0.02, the direct
injectors −0.10, the clatter −0.11).

**The break:** with `sim/sound` back as on the tip, the case fails at 48 kHz, every strike 5.4 to 5.8 dB too loud
(the knock +5.4, the solid lifters +5.7, the direct injectors +5.5, the gate +5.8, the clutch +5.8).

## Checks, on this patch over a980f475 + s1-guard-bounds.patch

- **`[guard]`:** `tee-tests-core` 11 cases and `tee-host-tests` 4: green.
- **The six fuzz entries** (`combo.nightly fuzz:` #220 to #225), with `combo.fuzz:` #218 and #219: 8 of 8
  passed on the first run (#222 to #225 in 284 to 342 s, three at a time).
- **The whole default tier on the filed file** (`ctest -LE nightly -j6`, commit 741f9754 = this patch, as first filed, over
  a980f475 + `git am` s1-guard-bounds.patch 04e6dd49; dev, Linux; 24 Dec, 10:10 to 10:30 UTC by `date -u`): **1047
  of 1048 pass.** The red one is `host.sim.bakes` (5 cases, `knockLimitCurrent` false on the shipped V12). The
  window's keys are stale, as on every patch under `sim/`: the base alone fails the same 5 cases, and the tip
  passes them. This patch alone on the tip fails them too, because the key hashes every source under `sim/`.
  **Prediction for the window's bake:** every key moves and no value moves. The bake measures torque and knock, and
  this patch is sound only.
  - The null's other rates and blocks are in that tier, and `ctest -R "null|sound" -LE nightly` was 44 of 44.
- **The census:** 306 of 306 identical, as above.
- **Lint:** ok (731 sources).

## VER-G's reading (10:33 UTC): GO, and what it adds

- **The whole engine,** engine bay, Places listener, 48 kHz over 96, dB(A), tip → this patch: at idle, `first` +5.4
  → −0.3, the small block +4.4 → −0.1, the 6.7 pickup +3.6 → 0.0, the 2.0 diesel +5.5 → +0.4, the tuned pickup +4.4
  → 0.0. At 3000 rpm, the diesels +3.0 to +3.7 → 0.0 to −0.1.
- **A known limit of ECONOMY, not a fault of this patch.** The spectrum is the same up to 10 kHz: the nine channels
  by thirds are within 0.5 dB to 6.4 kHz, and within 1.8 dB at 8 and 10 kHz. Above that, 48 kHz is lower: −1.7 to
  −2.4 dB at 12.8 kHz and −3.5 dB at 16 kHz. That is the bandpass's own zero at half the rate (24 kHz). No gain on
  the kick moves it, because it is the shape of the filter at that rate, not the strike's energy.
- **The rattle is better than this page first said.** The +1.7 to +1.9 dB that stays is one state only: the dog box
  at 13.3 Hz with 4 % ripple, most of it in the 1.6 kHz third. The dog box at 2 % ripple or at 20 Hz, and a manual
  box at 4 %, are within 0.3 dB at both rates (the tip has them at +5.8 and −6.0). It stays open, as above.
- **Eight of VER-G's breaks were green** (each scale taken out in turn): the pump, the block's dp/dt, the chain's
  lash, the gear rattle, the starter's three alone and together. The code was right, but the case didn't hold them.
  The old starter line holds the motor, which covers the strikes even in the first 30 ms.

## The follow-up: m-rate-strikes-cases.patch (tests only)

`docs/handoffs/patches/m-rate-strikes-cases.patch` (one commit over this patch; sha256 `a4c3ef3f67eaf9e1…`; tests tree
`842ccd8a`; `tests/sim/sound/RateTest.cpp` and `rig.fm` only). It adds a line for each scale the case missed,
played alone at both rates:

- the pump's tick alone;
- the block alone (driven, no slap);
- the slap alone (no drive);
- the starter's strikes alone (a key tapped for one sample: `starterTap`, so the motor never rises);
- the dog box's rattle at 2 % ripple;
- the chain's lash closing at 4.5 rad/s.

The rig parts the bay with `bayClicks`, `baySlap` and `bayDrive` (each 1, as before) and `bayPump` (0, as before).
The old starter line is now named for the motor.

- **With the mend:** 15 lines, all within 0.38 dB (the rattle at 2 %, −0.38; the bay's clicks, +0.26).
- **Each scale taken out alone:**

  | Scale taken out | Its line |
  |---|---|
  | the pump | +5.9 |
  | the block's drive | +6.0 |
  | the slap | +6.0 |
  | the lash | +6.0 |
  | the rattle | +5.6 |
  | the starter's knock | +0.7 |
  | the starter's clack | +1.2 |
  | the starter's strike | +5.3 |
  | the starter's three together | +5.9 |

  Every one is red.
- **The whole mend taken out:** +5.4 to +6.0 dB, except the motor's line at +0.01, as it should be.
- **Other checks:** `ctest -R "null|sound" -LE nightly`, 44 of 44; lint ok.

**VER-G's GO carries to the refile:** the patch-id of `sim/` is the same in both commits, 741f9754 and 343d52f1 (`git diff c~1 c -- sim | git patch-id --stable`: fe581f4a68244fa7… in both).

## Card (3): the noise that took no rate scale: m-rate-noise.patch

`docs/handoffs/patches/m-rate-noise.patch` (one commit, fee0336a, over `m-rate-strikes-cases`; sha256
`a4599a101a8081d2…`; sim tree `79c5cb71`, tests tree `7a8f2024`). **Refiled again at 12:26 UTC** in place of f1a7dfe2:
the squeal's line takes 4 s (below). Tests only: the `sim/` patch-id is still 1b14db7d3e6eabce…, so L's, D's and
VER-G's reads carry. The earlier refile, below, is f1a7dfe2 in place of 54e76144. **Refiled at 11:52 UTC** in place of 54e76144,
with the two lines below that hold the air's colour and the grind's envelope. The change is tests only: the
patch-id of `sim/` is the same in 96d69b68 and 64bf495a (1b14db7d3e6eabce…). By the lead's ruling (10:55): one writer for one
form. `vehicle/sound.fm`, `truckair.fm` and `roadranger.fm` were given to me; HEAT reads the `listen/scene.fm`
hunk; VER-G reads it for the sound.

**The cause.** A sample of white noise has the same strength at any rate, so a band of it is as wide as the sample
is short. At 48 kHz every unscaled noise is about 3 dB too loud. The voices' noise already carried `nScale`; these did
not.

**Measured, each alone, at both rates** (one binary; trees with the source zeroed; the A-weighted energy of the
difference over 24 to 30 s; `autoLevel 0`; the cruise is first.json in D at 0.35 pedal, 47 m/s at both rates):

| Source | File (owner) | 48 over 96, before | after |
|---|---|---|---|
| the listener's wind | `listen/scene.fm` (HEAT reads) | +2.6 dB(A) | −0.1 |
| the tyres' rumble | `vehicle/sound.fm` (given to M) | +2.6 | −0.0 |
| the wind past the car | `vehicle/sound.fm` | +2.5 | −0.1 |
| the tyres' squeal | `vehicle/sound.fm` | +3.3 (rig) | +0.28 (rig) |
| the truck's air (the dryer's purge) | `vehicle/truckair.fm` (given to M) | +3.4 (rig) | −0.39 (rig) |
| the range box's grind | `vehicle/roadranger.fm` (given to M) | +2.9 (rig) | −0.09 (rig) |
| the reference car's road | `vehicle/car.fm` (the reference's) | +3.1 dB(A) | **left: it stays to the bit** |
| the exhaust's flow and jet noise | `exhaust.fm`, `network.fm` (G's) | −0.6 dB(A) | **left: already scaled** |

The squeal, the truck's air and the grind are silent at a steady cruise, so they were measured in the rig. The
reference car was measured on its own pull-away (first gear, the clutch let out over 2 s, 24 m/s), because it has no
automatic.

**The mend.** Each noise is scaled by `nScale` = sqrt(rate / 96000), as the voices' is: exactly 1 at 96 kHz, so
x × 1.0f is exact.
- **The truck's air:** its one-pole high-pass's 0.9 a sample (a corner of about 1.5 kHz at 96 kHz) is now that corner
  at any rate: `hpA` = 0.9 at 96 kHz exactly, exp(log 0.9 × 96000 / rate) otherwise.
- **The range box's grind:** its envelope's 0.002 a sample (about 5 ms) is now that time at any rate, 0.002 ×
  96000 / rate.
- **The bike:** it rides the same `VehSound`, so its tyres and wind are mended with the car's.

**The exhaust is NOT wrong in this form.** Its flow and jet bands are made unit-strength by the rate already
(`fnN`, `jetN` = sqrt(rate / bandwidth), `nScale` on the network's). The −0.6 dB at 48 kHz is not the +3 of an
unscaled noise, so I left it, as the lead's rule says. G may want to know where the 0.6 goes; I have not traced it.

**Where the exhaust's 0.6 dB goes (traced, the lead's hour, 11:47; no patch; for G).** `first` runs the network
exhaust (`network.fm`; `exhaust.fm`'s noise is silent in it). Each part alone, 48 over 96, dB(A): the jet −0.6, the
flow bands −0.8, `wn` −1.1.
- **The flow bands and `wn` are not clean.** Taking them out moves the network's own tones: `wn`'s difference is
  −20 dB at 125 Hz, the flow bands' −2.6. So their "on − off" holds more than the noise.
- **The jet is clean, and flat:** −0.6 ± 0.1 in every octave from 63 Hz to 4 kHz, then −1.4 at 8 kHz and −5.1 at
  16 kHz.
- **The top two octaves** are the one-poles near half the rate, the same ECONOMY limit as the strikes' above 10 kHz.
- **The flat part is not the scale.** `jetN` = sqrt(rate / (2.693 f)) keeps the band's density per hertz independent
  of the rate, and `jetA` is rate-aware. A filter's shape cannot make a level flat across six octaves.
- **It is the engine's operating point at 48 kHz.** At the same pedal over the same 6 s, 48 kHz against 96: the
  engine's torque −1.2 %, its power −0.9 %, the exhaust's Mach numbers −0.4 to −1.5 %, and the tail's level meter
  `endLevel` −5 % (−0.22 dB).
- **The jet goes as un³** (un from the smoothed flow, `network.fm:601–605`), so a flow 1.5 % lower is −0.4 dB by
  itself. The rest, about −0.2, comes with the puff's share of the same flow; I have not separated it.
- **Reading:** nothing in the noise wants mending. Whether the ECONOMY engine's 1.2 % less torque at the same pedal is
  a matter for the simulator's step is not the sound's question; I name it for D and the lead.

**The readers (24 Dec):**
- **L** (the listener's owner): the scene's hunk is right, 11:50.
- **D** (the vehicle's owner): `VehSound` is right by the filters' own transfer functions, 11:58 (rumble +0.01,
  squeal −0.02, wind +0.04 dB(A) in theory).
- **VER-G:** GO, 12:05 (`ver-g.md` section 31). The whole car, 48 over 96, dB(A): Chase +2.6 → −0.3, Driver +1.8 →
  −0.1, Rear +1.7 → −0.1. At 96 kHz, twelve runs give the same bytes.

**The squeal's window** (D's low, ruled in by the lead, 11:58). Over 1 s the squeal's band (about 105 Hz) scatters
about 0.6 dB on the difference, past the 0.5 bound. Its +0.28 was chance: VER-G measured +0.05 over 60 s. It now takes
4 s (about 0.3 dB) and reads −0.15. The other lines' windows against their bands, by about 4.3 / sqrt(BT) dB at each
rate, times sqrt 2 for the difference:

| Line | Band | Window | Scatter on the difference |
|---|---|---|---|
| rumble | about 590 Hz | 1 s | 0.25 dB |
| wind past the car | about 3700 Hz | 1 s | 0.1 |
| listener's wind | about 2250 Hz | 1 s | 0.13 |
| truck's air | about 18 kHz | a burst of about 0.13 s | 0.13 |
| grind | about 20 kHz | 1 s | 0.05 |

**The air's −0.39 is real** (VER-G): the one-pole's top is 2a / (1 + a), 0.947 at a = 0.9 and 0.895 at 0.81, so
−0.49 dB by arithmetic. One factor in setup would take it out. No one would hear it, VER-G does not ask for it, and
it is left.

**Model 0 at 48 kHz** (L's note, ruled by the lead at 11:55): the scene's wind sounds under `sound.model` 0 too, so
model 0's 48 kHz renders move by the wind's −2.6 dB while 96 kHz stays to the bit. That is covered: the null is at
96 kHz, and nothing holds model 0 at 48 kHz to anything. The scene is ours under either model. What stays untouched by
ruling is the reference's own source, its car's road: the file, not the rate.

**The reference car's road** has the same form and the same +3.1 dB. It stays as the reference has it, to the bit
(the lead, 10:55).

**The case:** six lines more in `RateTest.cpp`, each noise alone at both rates (the rig now reads `sim/vehicle` and
`sim/listen`, and carries `VehSound`, `TruckAir`, `Roadranger` and a `Scene` on channels 23 to 28).
- **Every level is now the power below 20 kHz** (an FFT), what the 48 kHz output keeps. At 96 kHz a broad noise has
  half its power above 24 kHz, and a plain rms counted it: the truck's air read −3.7 and the grind −3.1 that way.
  The strikes' lines barely move with the change (0.05 dB at most).
- **With the mend:** 21 lines, all within 0.39 dB.
- **The break** (the four files as before the mend): the six noise lines red, +2.7 to +3.4 dB.
- **What a level cannot see, held by a case of its own** ("rate: the truck air's colour and the grind's envelope are
  the same at 48 kHz as at 96"; the lead asked for it at 11:47). Taken out alone, the corner moved the level line only
  from −0.39 to +0.35 dB, and a steady grind's level does not depend on its envelope time.
  - **The air's colour:** the ratio of 200–800 Hz over 4–12 kHz, −21.1 dB at 96 kHz and −21.3 at 48. With the 0.9 a
    sample put back, it reads −16.8 at 48: red.
  - **The grind's envelope:** its time to half, 3.60 ms at 96 kHz and 3.58 at 48. With the 0.002 a sample put back,
    7.21 ms at 48: red. The rig reads the envelope on channel 29.
  - Nothing in the mend is now unheld. `ctest -R "null|sound" -LE nightly`: 45 of 45; lint ok.

**At 96 kHz to the bit:** the cruise's 96 kHz renders are identical byte for byte (8 of 8, the base and three zeroed
trees). The census and the rest are below.

**Checks, on 96d69b68** (the first filing: the same `sim/` as the refile; since then only the case has grown) (= this patch over `m-rate-strikes-cases` d631e3cb, over
`m-rate-strikes` 343d52f1, over a980f475 + `git am` s1-guard-bounds 04e6dd49; dev, Linux; 24 Dec, by `date -u`):
- **The census** (`[.simhash]` with the parts, 11:04): 306 of 306 identical to the strikes' tree, which is itself
  306 of 306 identical to the tip.
- **The whole default tier** (`ctest -LE nightly -j4`, 11:14 to 11:36): **1047 of 1048 pass.** The red one is
  `host.sim.bakes`, the keys stale as on every patch under `sim/`. Prediction for the window's bake: every key moves,
  no value moves (sound only).
- **`[guard]`:** `tee-tests-core` 11 cases and `tee-host-tests` 4: green.
- **The six fuzz entries** #220 to #225, with `combo.fuzz` #218 and #219 (11:36 to 11:45): 8 of 8 passed on the
  first run.
- **Lint:** ok (732 sources).

**Who reads what:**
- **HEAT:** the `listen/scene.fm` hunk (three lines: a field, its setup, the wind's draw scaled).
- **G:** nothing to read. The exhaust's noise is not touched, because it is already scaled.
- **VER-G:** the sound.

## ECONOMY's torque against FULL (the lead, 11:47 and 11:55; one table, no patch)

**How.** `tee-dyno --predict` makes the steady curve the DYNO card draws (warm, full pedal, the program's brake, 3 to
14 cycles a point, refined). It ran on each of the 31 archetypes (content/builds/archetypes, all 31), once with the
tip's program at 96 kHz and once with the same tree with `#define TEE_ENGINE_RATE_48000` (the 48 kHz program, as
Economy compiles it). Both played the tables as shipped, baked at the full rate.
- **Why not `--inner-rate 48000`:** every archetype has `boost.model` Machine, and the predictor keeps a Machine build
  at the program's own rate (`Predict.cpp:955`). The 48 kHz curves must come from the 48 kHz program, as on Economy.
  Each file says "inside at 48000 Hz".
- **The three points come off each build's own curve, on the same grid at both rates:** the first point (the idle end,
  1000 rpm for most), the 96 kHz peak of power, and the grid's point nearest the middle of the two.
- **What it is not:** one run each, with no copies. N3's copies (n3-economy.md, section 2) put the torque's own spread
  at 0.10 % median.

**The figures** (torque, 48 over 96 kHz, in %; power's gap within 0.6 of torque's in every cell but one, the kei triple's idle end, 2.0 apart, not traced):

| | cells | median | range | below 0 |
|---|---|---|---|---|
| all | 93 | −0.10 | −1.53 to +7.64 | 55 |
| the idle end | 31 | +0.09 | −1.53 to +7.64 | 14 |
| the middle | 31 | −0.22 | −0.98 to +0.67 | 22 |
| peak power | 31 | −0.10 | −1.10 to +3.14 | 19 |
| naturally aspirated (17 builds) | 51 | −0.04 | −1.10 to +0.72 | |
| the supercharged one | 3 | −0.10 | −0.50 to +0.15 | |
| twin turbos (5) | 15 | −0.22 | −0.98 to +0.95 | |
| turbos (8) | 24 | −0.26 | −1.53 to +7.64 | |

The median of the gap's size is 0.28 %.

**The worst five:**

| Build | Point | Torque, 96 → 48 kHz | Gap |
|---|---|---|---|
| three-cylinder-10-turbo | 1000 rpm | 77.2 → 83.1 N m | **+7.6 %** |
| pickup-diesel-67-inline-six | 2774 rpm | 981 → 1012 N m | +3.1 % |
| diesel-20-common-rail | 1392 rpm | 196.3 → 193.3 N m | −1.5 % |
| economy-four-15 | peak, 6300 rpm | 135.8 → 134.3 N m | −1.1 % |
| straight-six-twin-turbo-30 | 4040 rpm | 501.8 → 496.9 N m | −1.0 % |

- **The three-cylinder** is knock-limited at both rates. Its boost is 0.9 kPa at 96 kHz and 6.7 kPa at 48, at the same
  pedal and speed.
- **The two diesels' cells** are boost-hunting points, with means over windows: the pickup's swing is 27 to 31 kPa,
  the 2.0's 10 kPa. Their means are not a measure.

**No sign:** 55 of 93 cells are lower at 48 kHz and 38 higher, so it is not "always less".

**No pattern with revs or runners:**
- The six highest-revving naturally aspirated builds at peak (7700 to 8900 rpm) are within −0.62 to +0.18 %.
- Runner length against the gap's size: r = 0.45, −0.26 and 0.28 at the three points, over 17 builds, with no
  consistent sign.

**The one term with a pattern is the turbo below its boost target at low speed.** It is N3's finding (2 to 6 kPa more
at 48 kHz below the target; at the target nothing moves), and here the three-cylinder's 0.9 against 6.7 kPa is +7.6 %
of torque. Its owner is the boost machine's (N2, `boost/machine.fm`), not `engine.fm`'s step.

**Reading by the lead's rule:**
- **Naturally aspirated and at the boost target:** the step's own price is about a per cent at worst (economy four's
  peak −1.1 %), with no sign. One line in the QUALITY paragraph would say so ("torque within about a per cent, either
  way"), with a case holding it at a drawn bound.
- **Far off:** one build, the three-cylinder turbo below its target, +7.6 %. That term goes to its owner.
- **The cruise's −1.2 %** (the exhaust trace above) was the vehicle at part pedal, not the dyno at full. It is one
  operating point, not this table's figure.

**The QUALITY paragraph today** (`docs/controls.md:109`, the F9 Audio menu) says "Economy: 48 kHz inside, about half
the load, the top octave lost". It says nothing of torque. `SimHost.h:192`'s comment says "torque within some
1.2 %", from Q's earlier measures.

**The dyno card on Economy, as the code is today:**
- **The DYNO card's predicted curve and its runs** (`app/FrameSources.cpp` `LateDyno::tick`) are made once, from the
  program playing when the engine is first ready, and never again. Started on Full (the default), the card stays at
  96 kHz after a switch to Economy. Started on Economy (the settings file's quality), it stays at 48 kHz, even after
  a switch to Full. In the second case a person's printed curve differs from the same build's on Full by this
  table's share.
- **The GARAGE library's curves** (`GarageLibrary::takeProgram`) follow the playing program: on Economy, at 48 kHz.
- **The bakes** (`LateBake::tick`) follow it too. The keys hash the defines (`Sim.cpp` `hashOf`), so picking Economy
  rebakes every shipped table at 48 kHz (B's measure, `b-economy-rebake.md`: about two minutes). "The tables as
  shipped, baked at the full rate, played at both" is what a person on Economy has only until that bake is done.
  After it, the tables are 48 kHz's own, and this table does not measure that.
- **`PredictOptions::innerRate`** is never set by the application. The one inner-rate route (`Predict.cpp:955`) skips
  Machine builds, which is every archetype.

**Every cell** (rpm: torque % (power %); u: unsettled at a rate; h: boost hunting):

| Build | Boost | idle: rpm, torque % (power %) | middle | peak power |
|---|---|---|---|---|
| air-cooled-flat-six-36 | Natural | 1000: -0.49 (-0.34) | 3880: -0.27 (-0.23) | 6600: -0.44 (-0.45) |
| big-block-74-pushrod-v8 | Natural | 1000: +0.14 (+0.00) | 3007: -0.48 (-0.50) | 5013: +0.02 (+0.00) |
| big-bore-70-pushrod-v8 | Natural | 1000: -0.31 (-0.37) | 3660: -0.33 (-0.30) | 6700: +0.17 (+0.17) |
| boxer-four-turbo-unequal | Turbo | 1000: -0.07 (+0.00) | 4040: -0.27 (-0.29) | 6900: -0.26 (-0.28) h |
| diesel-20-common-rail | Turbo | 1392: -1.53 (-1.40) h | 2568: -0.80 (-0.80) | 3940: -0.53 (-0.53) h |
| economy-four-15 | Natural | 1000: -0.48 (-0.91) | 3473: +0.21 (+0.20) | 6300: -1.10 (-1.12) |
| flat-plane-v8-39-twin-turbo | Twin turbos | 1000: -0.39 (-0.37) | 4573: +0.37 (+0.38) | 7900: -0.31 (-0.32) h |
| flat-plane-v8-45 | Natural | 1000: -0.24 (-0.39) | 4593: +0.07 (+0.05) | 8700: -0.10 (-0.11) |
| four-cam-v8-50 | Natural | 1000: +0.09 (+0.00) | 3893: +0.21 (+0.21) | 7200: +0.24 (+0.23) |
| hot-hatch-16-16v | Natural | 1000: +0.57 (+0.00) | 3753: -0.22 (-0.18) | 6507: +0.00 (+0.00) |
| inline-five-turbo-rally | Turbo | 1000: -0.50 (-0.60) | 4040: -0.16 (-0.16) h | 6900: -0.96 (-0.93) h |
| kei-660-triple-turbo | Turbo | 1000: +0.23 (+2.22) | 4127: -0.32 (-0.49) h | 7700: +0.31 (+0.38) |
| pickup-diesel-67-inline-six | Turbo | 1118: +0.04 (+0.00) h | 1946: -0.25 (-0.24) h | 2774: +3.14 (+3.16) h |
| pushrod-v6-38 | Natural | 1000: +0.43 (+0.31) | 2760: -0.15 (-0.10) | 4520: +0.32 (+0.34) |
| rotary-twin-13 | Twin turbos | 1000: -0.21 (+0.00) h | 4127: +0.29 (+0.30) h | 7253: -0.67 (-0.68) |
| rotary-twin-na-side-port | Natural | 1000: -0.56 (-0.67) | 4593: -0.50 (-0.57) | 8700: +0.18 (+0.20) |
| small-block-57-carb | Natural | 1000: -0.10 (-0.24) | 3240: +0.45 (+0.47) | 5400: +0.19 (+0.20) |
| straight-six-32-high-rev | Natural | 1000: +0.11 (+0.00) | 4127: +0.67 (+0.62) | 7700: -0.62 (-0.60) |
| straight-six-twin-turbo-30 | Twin turbos | 1000: +0.95 (+0.97) h | 4040: -0.98 (-0.99) h | 6900: -0.09 (-0.06) h |
| supercharged-v8-62 | Supercharger | 1000: +0.15 (+0.16) | 3287: -0.10 (-0.07) | 5900: -0.50 (-0.50) |
| three-cylinder-10-turbo | Turbo | 1000: +7.64 (+7.41) | 3427: -0.28 (-0.32) h | 6200: -0.39 (-0.40) h |
| tractor-15-inline-six | Turbo | 1238: +0.25 (+0.25) h | 1428: -0.52 (-0.52) h | 1666: +0.48 (+0.49) h |
| turbo-four-20-gdi | Turbo | 1000: +0.42 (+0.00) h | 3933: -0.53 (-0.55) | 6700: -0.14 (-0.15) h |
| twin-cam-roadster-18 | Natural | 1000: +0.39 (+0.00) | 3660: -0.24 (-0.32) | 6700: -0.25 (-0.26) |
| twin-turbo-hot-vee-v8-40 | Twin turbos | 1000: -0.06 (-0.30) h | 3933: -0.22 (-0.24) h | 6700: -0.29 (-0.30) h |
| two-stage-cam-20 | Natural | 1000: -0.36 (+0.00) | 5107: -0.11 (-0.10) | 8900: -0.05 (-0.06) |
| v10-52 | Natural | 1000: +0.67 (+0.71) | 4453: +0.08 (+0.11) | 7907: -0.04 (-0.05) |
| v12-65 | Natural | 1000: +0.30 (+0.33) | 5053: -0.13 (-0.14) | 8800: +0.16 (+0.17) |
| v6-35-na | Natural | 1000: +0.14 (+0.33) | 3520: +0.12 (+0.08) | 6400: -0.28 (-0.31) |
| v6-35-twin-turbo-pickup | Twin turbos | 1000: +0.53 (+0.57) h | 3507: -0.38 (-0.40) h | 5900: -0.53 (-0.52) h |
| vr6-28 | Natural | 1000: -0.18 (+0.00) | 3080: -0.08 (-0.12) | 5507: +0.72 (+0.78) |

Natural: 51 cells, median -0.04 %, range -1.10 to +0.72
Turbo: 24 cells, median -0.26 %, range -1.53 to +7.64
Supercharger: 3 cells, median -0.10 %, range -0.50 to +0.15
Twin: 15 cells, median -0.22 %, range -0.98 to +0.95

## The vehicle noise's level: held by nothing but the rate case (VER-G's one green break; the lead, 12:05)

**Tried, not argued:** `VehSound`'s three noises 3 dB up at both rates (`nScale` × 1.414, a probe never committed),
on fee0336a's tree.
- **The whole default tier** (12:24 to 12:49 UTC): 1048 of 1049. The one red is `host.sim.bakes`, the stale keys,
  as with any change under `sim/`.
- **The census** with the parts (12:49 to 12:59): 0 of 306 hashes differ. Its window drives no car: the engine is
  free, mode 0.
- **So nothing holds the car's rumble, squeal and wind at a level.** `RateTest.cpp` holds 48 against 96, which a lift
  at both cannot move. **A line for D to write in its module, not mine** (the lead's ruling).

## The case that holds ECONOMY's price: m-economy-torque.patch (tests only, nightly)

`docs/handoffs/patches/m-economy-torque.patch` (one commit, 435b50d2, over m-rate-noise; sha256 `0068cc963ba75617…`;
**refiled at 13:17 UTC** in place of 1bf461c2, VER's GO on the first read, 13:10), tagged `[sound][rate][nightly]`: 2.5 min on 4 cores.
- **What it plays:** each naturally aspirated archetype's DYNO curve (`tee::predictCurve`) on the 96 kHz and the 48 kHz
  program, the tables as shipped, at its idle end, its middle and its peak of power, each within **1.5 %**. The
  bound is drawn from the table above: −1.10 and +0.72 beside it.
- **Measured:** 17 builds, 51 cells, the worst −1.09 % (economy-four-15's peak).
- **The break:** at a bound of 0.5 %, nine cells are red.
- **The 14 boosted archetypes** (8 turbos, 5 twin turbos, the supercharged one) are named in it and left out until
  the boost machine's rate dependence is mended (N2's, ordered: `machine.fm:781`), then to join with their own bound.
- **One hunk lent by the lead** in the host's `tests/host/PredictTest.cpp`, words only, for C to see when it
  surfaces. Its rate case said "on each shipped build" and holds four builds on the reference's boost (default, v8,
  v10, large-diesel). Its title now says so, and a comment points here for the archetypes. No check changed.
- **How it gets the 48 kHz curve:** it makes it on the 48 kHz program itself, as Economy has it.
  `PredictOptions::innerRate` would keep every archetype at 96 kHz, and so does `PredictTest.cpp`'s rate case, which
  therefore compares no archetype at 48.

**The manual's line** (pushed, 33725ceb): the QUALITY paragraph (`docs/controls.md:109`) now says "on Economy the
engine's torque is within about a per cent of Full, either way, except a turbo below its boost target, which can make
several per cent more until the boost machine's mend". `SimHost.h:192`'s "within some 1.2 %" is C's comment (the lead
tells C).

## The truck's purge: how loud a source bears it (the lead, 13:41; no patch before a figure)

**The source.** Commission Delegated Regulation (EU) No 540/2014, Annex V, "Compressed air noise"
([legislation.gov.uk](https://www.legislation.gov.uk/eur/2014/540/annex/V/2020-01-31), read 24 Dec):
- "The noise during venting the pressure regulator is measured with the engine at idling speed", that is, the
  governor's cut-out and its purge.
- It is measured with the vehicle stationary, "at a distance of 7 m from the contour of the vehicles and at 1,2 m
  above ground"; the "highest A-weighted sound level shall be registered"; "the metre reading is reduced by 1
  dB(A)".
- "The sound level shall not exceed the limit of 72 dB(A)."

**An idling heavy truck at a stated distance:** 64–65 dB Lmax at 50 ft (15 m), from the University of California, Santa
Cruz, 2021 Long Range Development Plan EIR, section 3.12 (noise), "idling 18-wheel heavy truck". A warehouse-traffic
paper (INCE, 2023) has measured idles "as low as 64 dBA at fifty (50) feet". At 7 m that is about 71 dB(A) (6 dB a
doubling of distance, a free field). **So a purge that meets the limit is within about a dB of the idle at 7 m**, a few
dB over it at most for a quieter idle. It is not tens.

**Ours** (archetypes/tractor-15-inline-six, `p-idle-warm` held 160 s, `autoLevel 0`; the purge comes at 116 s, from
600 to 830 kPa). The level is taken over 125 ms windows: the median of 60–100 s for the idle, the loudest window of
110–124 s for the purge (an Lmax, as a meter reads it; the 1 s windows HEAT used read the same at 96 kHz, +25.0 at the
tailpipe, but move by several dB with where the burst falls).

| Camera | idle, 96 kHz | purge Lmax | over the idle | peak |
|---|---|---|---|---|
| Tailpipe | −55.7 dB(A) | −25.0 | **+30.7** | 0.73 FS |
| Chase | −53.0 | −22.2 | **+30.8** | 0.58 |
| Driver | −48.0 | −39.6 | +8.4 | 0.14 |

**Well over what the source bears outside:** about 30 dB over the idle, against about a dB. Inside, +8 dB at the
driver's seat (the cab's walls take the rest). Our cameras are not at 7 m, and the tailpipe hears the exhaust's near
field, but no distance makes 30 dB of 1.

**The proposal, with its figure:**
- The purge enters at `sim/engine.fm:2262`, `listen.extra(LS_PLACE_RIGHT, 10.0f * air.lastPurge)`, "(judgement: a
  purge is as loud as an idling truck nearby)". The judgement is the source's; the 10 is not.
- 10 to 0.3 (−30 dB) puts the purge's Lmax at about the idle's at Tailpipe and Chase, as the regulation's limit bears.
  The driver's seat then hears it some 20 dB under the idle; whether a cab should hear a purge at all is a judgement
  of its own.
- The line is in `engine.fm` (D's), and the truck's air is D2's model (given to me today for its rate form only). It
  moves the truck builds' sound at 96 kHz (their census hashes, as the purge falls in or out of the census's 3 s
  window; not yet counted). For the lead to place.

**At 48 kHz, as a person on Economy heard it this morning (the tip) and with `m-rate-noise`.** The purge's peak sits
at 0.70 to 0.73 of full scale at every rate, near the listener's own ceiling, so the rates compare roughly:

| Camera | 96 kHz | 48 kHz, tip | 48 kHz, mended |
|---|---|---|---|
| Tailpipe, Lmax | −25.0 | −25.0 | −26.7 |
| Tailpipe, burst exposure | −30.4 | −29.1 | −31.1 |
| Chase, Lmax | −22.2 | −20.8 | −20.8 |
| Chase, burst exposure | −27.8 | −25.0 | −26.0 |
| Driver, Lmax | −39.6 | −33.6 | −40.4 |
| Driver, burst exposure | −47.6 | −40.4 | −51.8 |

- **On the tip at 48 kHz:** outside, the purge was about as loud at its peak and 1 to 3 dB more in energy. Inside it
  was 6 to 7 dB louder. The idle under it was 4.6 to 5.8 dB louder at every camera: the strikes, which
  `m-rate-strikes` mends.
- **With `m-rate-noise` at 48 kHz:** within about 2 dB of 96 kHz outside, either way. One burst in a noise near the
  ceiling is not a measure finer than that. The rig's steady comparison, −0.39 dB, is the mend's own figure.

## The purge mended: m-truck-purge.patch (the lead's ruling, 13:51)

`docs/handoffs/patches/m-truck-purge.patch` (one commit, b1d896dc, over D's `d-vehsound-level` over `m-economy-torque`;
sha256 `660dbdac2a6b72e8…`; sim tree `34d65d28`). It touches `sim/engine.fm` (one call's factor and its note: S1
reads the hunk; card D2's line, lent) and `tests/sim/sound/PurgeTest.cpp` (new).

**The factor:** 10 to **0.03**. The scale is linear below the ceiling, by the tailpipe's purge alone, the truck's air
on less off:

| Factor | Purge against the idle | Note |
|---|---|---|
| 0.3 | +16.6 dB | still pressed a little by the ceiling: the 10's true excess was some 47 dB, not 31 |
| 0.06 | +5.6 | |
| 0.044 | +2.9 | |
| 0.03 | −0.4 | (the case, through SimHost: −0.5) |

At 0.03 the purge is −5.7 dB against the idle at Chase. The mix's own Lmax over the idle's median at the Tailpipe is
+3.5 dB: the idle and the purge together.

**The driver's seat:** the purge alone is some 43 dB under the idle there. The cab's paths take it: card L's floor,
firewall and glass with their filters. The engine reaches the driver by those paths and by its own mounts; a purge
outside reaches the driver by the air alone. I found no source that a driver hears a dryer's purge, so it is left as
the model gives.

**The case:** `tests/sim/sound/PurgeTest.cpp`, `[sound][truck][nightly]`, 1.5 min.
- It plays the tractor at `p-idle-warm` for 125 s with the truck's air and without, and takes the purge alone (the
  difference) by its loudest 125 ms, against the idle's median.
- The band is ±5 dB: not under the idle by more than a few, not over it by more than a few, as the source bears.
- With the 10 it is red (+30.6); with 0.03 it passes (−0.5).

**D's line:** `d-vehsound-level` holds no line on the truck's air yet. If VER-G's ask brings one that reads the purge,
this patch moves it by about −50 dB, for this reason.

**Checks** (census, `[guard]`, the whole tier, the six fuzz entries): running at 13:58 UTC; the line follows.

## What it needs

The lead's read, and VER-G's for the sound. It touches only `sim/sound/**` and `tests/sim/sound/**`, so it lands in
whichever simulator window the lead chooses. It is independent of the guard's patch: the two touch no file in common.
