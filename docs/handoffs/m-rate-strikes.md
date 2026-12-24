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

## What it needs

The lead's read, and VER-G's for the sound. It touches only `sim/sound/**` and `tests/sim/sound/**`, so it lands in
whichever simulator window the lead chooses. It is independent of the guard's patch: the two touch no file in common.
