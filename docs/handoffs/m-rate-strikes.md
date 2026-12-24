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

`docs/handoffs/patches/m-rate-noise.patch` (one commit, 64bf495a, over `m-rate-strikes-cases`; sha256
`f1a7dfe237a2efd7…`; sim tree `79c5cb71`, tests tree `d714813b`). **Refiled at 11:52 UTC** in place of 54e76144,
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

## What it needs

The lead's read, and VER-G's for the sound. It touches only `sim/sound/**` and `tests/sim/sound/**`, so it lands in
whichever simulator window the lead chooses. It is independent of the guard's patch: the two touch no file in common.
