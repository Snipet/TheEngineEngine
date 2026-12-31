# L: one intake voice (`l-one-intake-voice`, 31 Dec 2026)

**The card (the lead, 11:25 UTC, from the owner's report "when I use a turbo, the engine sound is much quieter and
overpowered by an air sound").** N3 (`n3-turbine-loss.md` section 9) found the same pulsing played twice on a turbo
engine. The intake's voice is still the stand-in from before the boost machine, turned down 9 dB "because a compressor
stands between" (`listen.fm:696`). Meanwhile `boost.model` 1 plays the real pulsing out of the compressor's inlet
beside it.

**The patch:** `docs/handoffs/patches/l-one-intake-voice.patch`.
- Commit 0a7d66c3 on c9ff8962 (the branch's head at 11:30).
- sha256 `5a907f49d14fde1ac97f782492af77327289143c4121c70c43dd4378fab50e7e`; patch-id d45c3355.
- Resulting `sim` tree 653ba746.
- **It lands in the turbo window after N3's run confirms the figures.** VER-G reads it; N4 reads the boost's side.

## What each copy is (read, 11:26 to 11:31)

- **The stand-in** (`sound/extras.fm:243-252`):
  - `mouth` is the rate of change of the **throttle's** flow through the extras' air box, a box "between the throttle
    and the snorkel" (with `intake.model` 1, `Intake::sound` in its place).
  - `in` is that plus the throttle's hiss (0.9 · q · drop² · noise).
  - Places plays `mouth` at the intake's mouth (`LS_INTAKE`, `sIn` with the 0.35, `listen.fm:915`) and `in − mouth`
    in the bay.
- **The real one** (`boost/sound.fm` `inlet`, `machine.fm:1248` `outInlet`):
  - the rate of change of the **compressor's** inlet flow (`machine.fm:1373`: the air through the compressors' own
    inlets), through two 1 kHz one-poles and no box, with the rush and the whistle;
  - it comes in `boost.turbo` and is played in the open bay (`LS_BAYOPEN`, `sTb`).
- **Which goes: the stand-in's `mouth`, and only it** (N4 agrees, 11:28; the lead ruled, 11:28).
  - In the machine's model the throttle stands **after** the compressor for every kind: it draws from the volume after
    the cooler (`machine.fm:888`, `pressure()` and `draw()`). So no snorkel opens behind it, and the throttle's
    pulsing reaches the air only through the compressor.
  - Taking the box's sound out moves no torque: with a machine feeding, `intake.fm:394` does not let the box's
    pressure act (N4).
- **The throttle's hiss stays,** in the bay. It is real on a boosted engine (a part-throttle hiss in the charge pipe)
  and ~0 at full pedal.

## The mend

- **The gate.** `Listen::block` has a new last argument: 1 where `spec.boost.model != 0 && boost.mach.active != 0 &&
  boost.mach.kind != 0` (engine.fm: only my call's arguments).
  - It is **not** `boost.mach.active` (= `intk.fedByMachine`) alone: `machine.fm:434` sets that on `kind != 0 ||
    nShot > 0`, so an unblown engine with nitrous on the machine would lose its only intake voice.
- **The glide.** Places multiplies the mouth by a gain that glides to 0 there over 10 ms (`kGlide`), and is 1 exactly
  elsewhere (`x × 1.0f` is exact). A switch of `boost.model` makes no click.
- **Places only.** Model 0's 0.35 stays as the reference has it (the lead's ruling).
- **Superchargers on the machine are in, named apart**, by the same rule (the lead, 11:28): the model puts their
  throttle after the blower too.
  - In life a Roots or a screw blower usually has its throttle BEFORE it, with the box and snorkel before that. That
    is the machine's arrangement, not the listener's, and a card for N4 if the owner wants the blower's own way.

**For a time a turbo's intake has no air box at all.**
- The real pulsing goes out past none, and N3 says the box is the larger half of the excess air. The box is N1's,
  with the intake's half.
- The pulsing is heard from the open bay, not the intake's mouth. The placement moves with N1's box, later (the lead).
- N4 noted two things that end only with that move:
  - the listener's INTAKE dial does nothing on a boosted engine (`intakeK` is in `sIn` alone);
  - the machine's inlet is played 3.2 dB hotter than an unblown mouth on the same 0.02 · dQ/dt scale (`sTb` 1.259
    against `sIn` 0.875).

## The census (11:35 to 11:52, `[.simhash]`, the patched tree against the head's)

- **305 builds with the parts:** 17 move, exactly the 17 that play Places on a machine with a compressor. The other
  288 are identical to the byte. No engine's speed moves.
- **The 17:** the 14 boosted archetypes, `first.json` (the turbo four), and two combo findings (`x004-six-launch`,
  `x024-tiny-engine-huge-inducer`).
- **Boosted builds on the machine that play the reference listener (model 0), so they keep both copies** (the cure's
  reach):
  - **in content/builds, 16:** `boost/roots-v8`, `boost/turbo-four`, `boost/twin-turbo-v8`,
    `combo/findings/x021-diesel-boost-vehicle`, `x022-supercharger-itb-small-charge`, `x026-redline`,
    `x026-seed298-leak-back`, `x026-single-big-blower`, `x026-single-small-pipe`, `x026-tiny-engine-supercharger`,
    `x036-random103`, `x039-single-blower-blowoff`, and `combo/pack/` `large-diesel-all`, `turbo-six-all`,
    `turbo-six-boost`, `turbo-v8-dual-all`;
  - **parts:** the 15 `parts/engines/` and `parts/turbos/` files of the boosted archetypes, and
    `parts/superchargers/supercharged-v8-62`, when they are loaded alone.
- 12 builds are boosted on the reference's boost: untouched.

## What moves, the 16 builds (first.json being the turbo four), LU (K-weighted), before and the change

Warm. Idle (bench, 8 to 14 s); the gain's point (dyno, 45 % of the redline, pedal 0.3); floored from 25 to 98 % of
the redline in 10 s (dyno); floored on the rev limiter (bench). One run each, true levels, `out/xvoice/` (not
committed).

| build | Driver: mid / pull / rev limiter | Engine bay: mid / pull / rev limiter | Tailpipe (all four) |
|---|---|---|---|
| turbo four (first.json) | −33.3 −1.0 / −30.1 **−3.9** / −34.2 **−3.9** | −26.5 +0.2 / −24.9 −0.4 / −25.5 −1.0 | ±0.1 |
| boxer four | −26.7 −0.7 / −25.6 −2.2 / −33.3 −3.2 | −27.5 −3.5 / −24.4 −0.4 / −25.3 −0.5 | 0.0 |
| diesel 2.0 | −35.6 −3.0 / −32.6 −3.0 / −29.7 −3.5 | −25.3 +0.4 / −22.4 −0.1 / −21.1 −0.3 | −0.2 at idle |
| kei | −37.7 −1.3 / −33.0 −2.0 / −31.4 −3.9 | −31.5 −0.2 / −27.5 −2.8 / −25.6 −1.9 | ±0.1 |
| three | −37.0 +1.6 / −32.2 −2.1 / −32.0 −3.8 | −31.3 +1.8 / −25.3 −1.4 / −23.9 −1.2 | 0.0 |
| rotary (turbo) | −38.2 +0.1 / −32.0 −2.5 / −33.8 **−4.7** | −26.8 0.0 / −23.7 +0.2 / −24.4 −0.1 | 0.0 |
| pickup diesel | −33.4 −1.8 / −29.4 −0.3 / −28.6 −4.5 | −25.1 −0.1 / −22.1 0.0 / −20.3 −1.0 | −0.1 |
| straight six | −27.8 0.0 / −30.3 −0.3 / −33.6 −2.3 | −32.8 −1.1 / −26.4 −0.3 / −24.0 −1.7 | 0.0 |
| hot vee | −30.2 −0.1 / −30.7 −0.2 / −31.6 −2.8 | −33.7 +0.7 / −26.6 −0.5 / −21.6 −3.6 | 0.0 |
| pickup V6 | −23.8 −0.1 / −27.9 −0.1 / −36.0 −0.1 | −31.3 +0.7 / −26.0 −0.1 / −26.2 −0.1 | 0.0 |
| flat-plane 3.9 | −15.2 0.0 / −17.9 −0.1 / −20.8 0.0 | −15.2 0.0 / −17.4 −0.1 / −19.1 −0.2 | 0.0 |
| rally five | −17.1 0.0 / −17.8 0.0 / −17.5 0.0 | −21.4 0.0 / −21.8 0.0 / −17.6 0.0 | 0.0 |
| tractor | −26.4 −0.1 / −23.9 +0.1 / −30.1 +0.4 | −26.3 −0.1 / −22.8 −0.1 / −22.0 −0.4 | −0.2 at idle |
| combo x004 | −20.0 0.0 / −20.8 −0.1 / −20.4 +0.3 | −24.1 +0.1 / −22.3 −0.2 / −17.6 −2.1 | 0.0 |
| combo x024 | −65.8 +0.9 / −49.5 **−6.8** / −56.4 −1.6 | −43.0 −0.2 / −36.6 −2.3 / −33.3 −0.1 | −0.2 |
| **supercharged V8, apart** | −23.3 0.0 / −22.3 +0.1 / −17.3 0.0 | −26.4 +0.1 / −22.4 −0.9 / −17.2 −1.9 | 0.0 |

- **Idle** moves −1.2 to 0.0 everywhere: the diesel 2.0 −0.8 in the seat, the tractor −1.2 in the bay.
- **The Tailpipe camera hardly moves** (within 0.2): the intake's mouth is far from it.
- **The supercharger** is the blower's voice: in the seat it does not move (its whine is the case's, `cased`). In the
  bay it falls 0.9 on the pull and 1.9 on the rev limiter.
- **Some readings rise** (the three's mid +1.6 and +1.8, the hot vee's and the pickup V6's bay mid +0.7). Taking a
  source out can lift the rest through the loudness stage: it hears less and turns down less. That is read, not
  traced.
- **These are levels of the whole sound**, not the air over the exhaust that N3's table reads. N3's run is the one
  that tells whether the air now sits under the engine.

## The cases (each red under its break)

- **`EngineTest.cpp`, "one intake voice: where a boost machine's compressor plays its inlet, the stand-in's mouth is
  not played"** (`[listen][engine][sim]`, 9 s with the next one). The listener's own gate, read in the whole engine:
  - 0 on the turbo four and on the supercharged V8 on the machine;
  - 1 to the bit on the same four on the reference's boost, on an unblown V8 with nitrous on the machine (its machine
    active: the trap is real), and on an unblown V8.
  - **Breaks:** the gate ignored, red on the two machine rows. The gate on `active` alone, red on the nitrous row.
- **`ListenerTest.cpp`, "one intake voice: the stand-in's mouth goes out over 10 ms, without a click"** (`[listen]`).
  A 300 Hz tone as the intake's mouth, switched off mid-run.
  - The largest sample step in the 50 ms after the switch is 1.49e-5, the tone's own 1.49e-5. After it the mouth is
    442 dB down.
  - **Breaks:** the glide removed, 2.01e-5, red at 1.05 times. The gate ignored, 0.0 dB, red.
- **The listener's default cases:** 39 of 39 pass, 1,096,573 assertions.
- **The whole default tier** (`ctest -LE nightly -j4`, 11:54 to 12:20 UTC): **1103 of 1105.**
  - The two reds are the bake keys' pair, stale on every patch under `sim/`: `host.sim.bakes`, and `ui.build`
    (`ui.build.bake.cells`: the tables wait to bake).
  - Prediction for the window's bake: every key moves, no value moves (sound only).

## Predictions (written 11:34 UTC, before any run), against the results

- V1 (the engine case's five rows, the nitrous trap real): **right.**
- V2 (the switch's step within 5 %; the mouth over 80 dB down): **right.**
- V3, the breaks red: **right.** "The glide removed: about 30 times the tone's step": **wrong.** It is 1.35 times: the
  scene's paths smooth the cut. The bound still bites.
- V4 (the census: the machine's boosted builds on Places move, nothing else): **right**, 17 of 305.
- V5: **wrong both ways.**
  - "The turbos fall 0 to 1 dB in the seat floored": the pull falls up to 3.9 (the turbo four), and the rev limiter up
    to 4.7 (the turbo rotary).
  - "The supercharger 0.5 to 2 in the seat": it does not move in the seat, and falls 0.9 to 1.9 in the bay.
