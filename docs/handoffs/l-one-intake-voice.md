# L: one intake voice (`l-one-intake-voice`, 31 Dec 2026)

**REOPENED, 1 Jan 2027 (the lead, 00:56 UTC): `g-pipe-mean` is withdrawn, so this file is read again on the turbo
window's tree as it now is.**
- **The tree, assembled here** (01:00 UTC by `date -u`): 1d41b0ad + N4's 17 by plain `git am` in N4's order (`sim`
  5cba88a8, `content` 2c648b96, `tests` b569a697, as N4 states them), + `n4-gate-stroke` (`sim` f58b3404) +
  `n4-four-spring-45` (stack head b9733b36).
- **v2 over it: one plain `git am`, no fuzz:** the head 01fea188, `sim` f280b567.
- **On that tree the listener's default cases pass: 40 of 40** (01:02).
- **VER-G's three readings (as it is / with v2 / with v2 and a cleaner's loss) are VER-G's.** How the cleaner would
  be done: `docs/handoffs/l-air-cleaner.md`.


**The card (the lead, 11:25 UTC, from the owner's report "when I use a turbo, the engine sound is much quieter and
overpowered by an air sound").** N3 (`n3-turbine-loss.md` sections 9 and 10) found the same pulsing played twice on a
turbo engine, and adding in phase. The intake's voice is still the stand-in from before the boost machine, turned
down 9 dB "because a compressor stands between" (`listen.fm:696`). Meanwhile `boost.model` 1 plays the real pulsing
out of the compressor's inlet beside it.

**The rulings:**
- 11:28: the stand-in's mouth goes; the throttle's hiss stays; the gate is mine; model 0 is untouched.
- 11:29, form (ii): the compressor's pulsing at the intake's mouth, under the INTAKE dial, heard once.
- 11:39: through the box an unblown mouth has.
- 12:22: the gate does not land alone.

The 11:29 and 11:39 rulings reached this session only at 12:23, after v1 had been filed.

**THE FIGURES BELOW ARE ON `sim` 4426ef63. They are made again (the census, the levels, the tier) on the turbo
window's stack when it is assembled, over G's files** (the lead, 13:05). The head's `sim` has since moved to d872f13f,
by `sim/vehicle/vehicle.fm` alone; v2 applies there.

**THE LEAD's RULING (14:58), after VER-G's NO alone:**
1. This file lands only in the turbo window, and only over G's `g-pipe-mean`: never before it, never in a push without
   it.
2. On the assembled stack (G's file, this one, N4's), the five builds floored (the turbo four, the boxer, the kei, the
   three, the turbo rotary), by **eighths of the pull**, from the seat: today, with G's alone, with both. No eighth of
   any of the five may be more than 3 LU under today's unless VER-G hears it as right. **That table goes here once G's
   file is filed** (not yet at 14:59).
3. From now on the census gives the **worst eighth** beside the pull's mean.

## THE FILE TO LAND: `docs/handoffs/patches/l-one-intake-voice-v2.patch`

- **It replaces `l-one-intake-voice.patch` (v1, the gate alone, 5a907f49), which does not land.**
- Commit e64d8766 on c9ff8962 (the branch's head, `sim` 4426ef63).
- sha256 `405554e053229a60e2e5d0dc245ad8a7ad8f7052e6488c4b0d4277fd1e0ffade`; patch-id 1a0d6d54.
- Resulting `sim` tree 4870e28c.
- **One file.** Its `sim/boost/machine.fm` hunk is N4's `n4-inlet-pulse.patch` (sha256 b975b915) as N4 gave it:
  `outPulse` = `snd.inLp2`, the sums untouched.
- **Readers:** N4 reads the boost's side, N1 the box's hunk (the routing through it in `listen.fm`), VER-G the whole.
- **It lands in the turbo window.** N3's run is in (section 10).

## What each copy is (read, 11:26 to 11:31)

- **The stand-in** (`sound/extras.fm:243-252`):
  - `mouth` is the rate of change of the **throttle's** flow through a box "between the throttle and the snorkel": the
    extras' Biquad low-pass (90 Hz, Q 2.2), or with `intake.model` 1 card E's `AirBox`, whose `f0` is from its stated
    or default geometry and whose Q is 2.2.
  - `in` is that plus the throttle's hiss.
  - Places played `mouth` at the intake's mouth (`LS_INTAKE`, with the 0.35 on a turbo, `listen.fm:915`).
- **The real one:** N4's `outPulse` is the rate of change of the **compressor's** inlet flow (`machine.fm:1373`:
  `mInlet / rho`), through two 1 kHz one-poles. It was played in the open bay inside `boost.turbo` (`sTb`), with the
  rush, the whistle, the valve and the bang.
- **Where the machine's throttle stands, for each `boost.kind`:** after the compressor for every kind, turbos and
  superchargers alike. It draws from the volume after the cooler (`machine.fm:888`, `pressure()`, `draw()`), and a
  supercharger's bypass opens with the vacuum after the throttle (`machine.fm:1493`). So the stand-in's box, between
  a throttle and a snorkel, is not on the machine's way for any kind.

## The mend (v2)

- **The gate.** `Listen::block` has two new last arguments (engine.fm: only my call's arguments):
  - `inletOn` = `spec.boost.model != 0 && boost.mach.active != 0 && boost.mach.kind != 0`;
  - the box's `f0`: `intk.box.f0` with `intake.model` 1 (0, no box, for trumpets open to the air), 90 Hz otherwise.
  - The gate is **not** `active` alone: `machine.fm:434` sets it on a nitrous shot, so an unblown engine with nitrous
    on the machine would lose its intake.
- **The mouth.** Where the gate is on, `LS_INTAKE` plays `outPulse` through a Biquad low-pass of Q 2.2 at that `f0`,
  at the intake's strength without a turbo's 0.35 (`sInB`), under the INTAKE dial.
  - Both boxes are a linear second-order low-pass on the flow, and the pulsing is the flow's rate of change, so the
    box after the derivative is the same box.
  - The stand-in crosses to it over 10 ms (`kGlide`): no click at a switch of `boost.model`.
- **Heard once.** The bay's turbo is `turbo − (share at the mouth) × outPulse`: the whistle, the rush, the valve and
  the bang stay on `sTb` in the bay. The throttle's hiss stays in the bay.
- **To the bit where the gate is off.** The share is exactly 0 there, and both lines take their old form by a
  branch, so no `+ 0` touches a sample.
- **Model 0** keeps the reference's 0.35, as the reference has it.

## N3's warnings, said and NOT mended here (the box's own: N1's, with the intake's half)

1. **The default box is short, and it rings at 90 Hz.**
   - It takes 6 to 8 dB less than a measured 7.7 litre car-type filter box (Veerababu 2023: a transmission loss, both
     in 30 mm tubes).
   - It rings at 90 Hz: N3 found it adds 5 dB on a four's tone near 3000 rpm, and lifts the air by 7 at a light load.
     It is measured below: the turbo four at pedal 0.3 and 2500 rpm (83 Hz firing) comes **+5.9 LU** in the seat.
2. **The whistle passes no box.**
3. **Donaldson for the US DOT (1974)** is another quantity, and **our box has not been compared with it.** That is
   the level in the open with and without a cleaner on a running turbocharged Cummins: open inlet 95 dB(A), 17
   production cleaners 74 to 88, 7 to 21 dB(A) less, the middle 19.5.

## The census (`[.simhash]` with the parts, 305 builds, v2's tree against the head's)

- **17 move**, exactly those that play Places on a machine with a compressor: the 14 boosted archetypes, `first.json`
  (the turbo four), `combo/findings/x004-six-launch` and `x024-tiny-engine-huge-inducer`. These are the same 17 as v1.
- **The other 288 are identical to the byte:** the reference's boost, blowers without the machine, unblown builds and
  model 0. **No engine's speed moves.**

**Boosted on the machine but heard by the reference listener (model 0), so they keep both copies:**
- **16 whole builds:**
  - `boost/roots-v8`, `boost/turbo-four`, `boost/twin-turbo-v8`;
  - `combo/findings/` `x021-diesel-boost-vehicle`, `x022-supercharger-itb-small-charge`, `x026-redline`,
    `x026-seed298-leak-back`, `x026-single-big-blower`, `x026-single-small-pipe`, `x026-tiny-engine-supercharger`,
    `x036-random103`, `x039-single-blower-blowoff`;
  - `combo/pack/` `large-diesel-all`, `turbo-six-all`, `turbo-six-boost`, `turbo-v8-dual-all`.
- **Parts:** the boosted archetypes' 31 `parts/` files, loaded alone.
- **Which a person picks from the library: the `boost/` three only.** `combo/` is the test suite's fixtures and is
  never listed (`app/GarageLibrary.h:54`, `files::BuildLibrary::kFixtureFolders`).
- **For the lead's ruling later: a gate at listener model 0.** A build with `boost.model` other than 0 is no reference
  build (the reference has no machine), so a model-0 gate that acts only where the machine plays its inlet leaves every
  reference build to the bit; the null holds it.
  - **What it would take:** model 0 has no mouth's place of its own. Its intake is one signal, `in` (mouth and hiss),
    through each view's intake gain `gIn` (with the 0.35 on a turbo), and the machine's inlet rides in `turbo`
    through `gTb`.
  - So the same two moves inside model 0's mix: `in` with the mouth replaced by the boxed `outPulse`, at `gIn`
    without the 0.35, and `gTb` on `turbo` less it. Some ten lines in `listen.fm`'s model-0 sample.
  - **What the three would sound like against today: NOT MEASURED.** By the Places figures, I'd expect the same
    kind: the second copy gone, the inlet under the INTAKE dial, a 63 Hz octave fuller at part load and the 250 Hz
    octave down. The views' gains are not Places' paths, so the sizes would differ.
  - `boost/roots-v8` would change little: its inlet is smooth (N4).
- **For the lead's ruling:** for those three to be heard once, their files would ask for Places (`sound.model` 1).
  That is a content change, and it changes their whole listener, not only the intake. The other choice is nothing:
  the reference's listener stays untouched by rule.

## What moves: the 16 builds, in the driver's seat (LU, K-weighted): today, and v1 / v2 against today

Warm, true levels, one run each (`out/xvoice/`, not committed):
- idle: bench, 8 to 14 s;
- pedal 0.3 on the dyno at 2500 rpm (17 to 20 s) and at 4000 rpm (23 to 26 s);
- floored from 25 to 98 % of the redline in 10 s;
- floored on the rev limiter.

The tractor and the pickup diesel are held at 0.9 of their redline where 2500 or 4000 rpm is past it.

| build | p0.3 at 2500 | p0.3 at 4000 | floored pull | rev limiter |
|---|---|---|---|---|
| turbo four (first.json) | −33.0: +2.5 / **+5.9** | −30.5: +0.1 / −2.4 | −30.0: −3.9 / −3.0 | −34.2: −3.8 / −4.9 |
| boxer four | −26.0: −0.7 / −0.8 | −31.2: −0.7 / +2.4 | −25.6: −2.2 / **−8.3** | −33.2: −3.1 / −4.0 |
| diesel 2.0 | −32.0: −5.7 / −0.8 | −29.2: −4.0 / −6.6 | −32.6: −3.0 / −1.4 | −29.7: −3.4 / −6.9 |
| kei | −33.5: +0.3 / +1.7 | −41.0: −3.5 / +5.2 | −33.0: −1.9 / −0.5 | −31.5: −3.9 / **−10.0** |
| three | −33.4: +0.9 / +3.5 | −37.7: +2.0 / +2.0 | −32.2: −2.0 / +0.3 | −32.0: −3.7 / −9.5 |
| rotary (turbo) | −34.4: −0.5 / −3.7 | −39.0: −0.1 / −3.3 | −31.8: −2.4 / −3.1 | −33.9: −4.8 / −6.8 |
| pickup diesel | −32.6: −1.1 / −1.7 | −29.3: −1.9 / −2.4 | −29.4: −0.2 / +0.4 | −28.6: −4.5 / −5.0 |
| straight six | −25.6: −0.2 / −0.8 | −30.1: +0.1 / −4.1 | −30.2: −0.2 / −0.4 | −33.6: −2.2 / −2.5 |
| hot vee | −29.1: 0.0 / +0.1 | −34.7: +0.2 / −0.7 | −30.5: −0.2 / −0.4 | −31.7: −2.7 / −2.7 |
| pickup V6 | −24.0: −0.1 / −0.3 | −28.9: +0.1 / −2.0 | −27.9: 0.0 / −0.3 | −35.8: −0.1 / +0.2 |
| tractor | −30.8: +1.5 / +3.0 | −30.8: +1.5 / +3.0 | −23.8: +0.1 / +0.1 | −30.1: +0.4 / −2.3 |
| flat-plane 3.9 | −15.6: +0.1 / +0.1 | −17.2: +0.1 / +0.2 | −17.9: −0.1 / −0.1 | −20.8: 0.0 / −0.1 |
| rally five | −16.1: 0.0 / +0.1 | −17.8: 0.0 / +0.3 | −17.8: 0.0 / −0.1 | −17.7: 0.0 / 0.0 |
| combo x004 | −20.9: 0.0 / +0.1 | −23.2: −0.1 / −0.1 | −20.7: −0.1 / −0.1 | −20.5: +0.5 / +0.4 |
| combo x024 | −56.9: −1.1 / −8.6 | −64.2: −2.2 / −3.3 | −49.5: −6.7 / −10.7 | −56.3: −1.6 / −1.7 |
| **supercharged V8, apart** | −23.1: 0.0 / −0.1 | −23.3: 0.0 / 0.0 | −22.1: +0.1 / +0.1 | −17.2: 0.0 / 0.0 |

- **Idle:** in the seat the diesel 2.0 moves −0.8 (v1) and −2.2 (v2); everything else is within 0.1.
- **The engine bay** (v2 against today): from −6.0 (the kei's rev limiter) to +5.6 (the turbo four at 0.3 and 2500).
  The hot vee's rev limiter is −3.9. The supercharger moves −1.0 on the pull and −1.8 on the rev limiter.
- **The Tailpipe camera** stays within 0.4, except the diesel 2.0's idle at −3.0 (v2).
- **The loud builds hardly move** (the flat-plane 3.9, the rally five, x004): their exhaust leads by far.
- **These are levels of the whole sound**, not the air over the exhaust that N3's section 10 reads. N3's split is the
  one that says whether the air now sits under the engine. On the turbo four at 0.3 and 4000 rpm the whole sound
  falls 2.4 LU in the seat, where N3 worked out the air going from +4.2 to −1.0 against the exhaust.

**The supercharged V8, as asked** (the lead's 11:29 (4)):
- In the seat it does not move under v1 or v2.
- Its 200 to 400 Hz band in the seat is the same, within 0.1 dB, at 0.3 at 2500 and 4000 and on the pull. It falls
  1.2 dB on the rev limiter (−29.1 → −30.3).
- **The INTAKE dial does nothing on it under v2 either** (below).
- **Why, by N4's reading (13:06; read, not traced):** the positive-displacement path draws a smooth inlet.
  - `mInlet` carries the blower, as `pd.mDel − pd.mLeak`, but `mDel` is the inlet's density × displacement × the
    rotor's speed: a mean flow, with no pocket in it. Only the leak back through the clearances sees the charge
    pressure move, and it is a small share. So `outPulse` is near nought, and my 0.0 dB is the model's true answer,
    not a fault of the wiring.
  - That is half right as physics: a Roots or a screw shuts the engine's own pulsing off from the inlet.
  - What is missing is the blower's own suck: its pockets open to the inlet some times a turn. The model plays the
    pockets only as the case's whine (`outCase`).
  - **So on that build the INTAKE dial has nothing to turn after v2.** A centrifugal blower and every turbo go by the
    compressor's own duct, and do pulse.
  - N4's card 23 takes it, with the blower's throttle before it: one job, both are the blower's inlet. Nothing for
    this window.
  - **So the INTAKE dial is NOT given back on a supercharger on the machine.** A Roots's inlet pulses hard in life;
    it is N4's card, and this file is not held by it.

**The floored pull: its mean and its WORST EIGHTH, v2 against today, on 4426ef63 (v2 alone, without G's file)**
(eighths of 1.25 s, 25 to 98 % of the redline; LU):

| build | seat: mean / worst eighth | bay | tailpipe |
|---|---|---|---|
| turbo four | −3.0 / **−11.9** (6th) | −0.4 / −1.8 | 0.0 / −0.5 |
| boxer four | −8.3 / **−12.1** (6th) | −1.0 / −3.4 | −0.1 / −0.6 |
| kei | −0.5 / **−9.8** (8th) | −0.9 / −3.6 | 0.0 / −0.7 |
| three | +0.3 / −4.1 (8th) | −0.9 / −3.7 | +0.1 / 0.0 |
| rotary (turbo) | −3.1 / −7.0 (4th) | +0.1 / −1.2 | 0.0 / −0.1 |
| diesel 2.0 | −1.4 / −6.1 (2nd) | +0.1 / −0.2 | 0.0 / −1.3 |
| straight six | −0.4 / −3.0 (8th) | −0.1 / −1.0 | 0.0 / 0.0 |
| hot vee | −0.4 / −1.1 | −0.4 / −1.1 | 0.0 / −0.1 |
| pickup V6 | −0.3 / −1.0 | −0.1 / −3.1 | 0.0 / 0.0 |
| pickup diesel | +0.4 / −0.9 | +0.1 / 0.0 | 0.0 / −0.1 |
| tractor | +0.1 / −0.4 | +0.1 / −0.1 | 0.0 / −0.3 |
| supercharged V8 | +0.1 / −0.2 | −1.0 / −2.1 | 0.0 / 0.0 |
| flat-plane 3.9 | −0.1 / −0.6 | −0.1 / −0.4 | 0.0 / 0.0 |
| rally five | −0.1 / −0.6 | −0.1 / −1.0 | 0.0 / 0.0 |
| combo x004 | −0.1 / −0.4 | −0.2 / −0.7 | 0.0 / 0.0 |
| combo x024 | −10.7 / **−19.4** (5th) | −2.7 / −7.9 | −0.4 / −2.7 |

The holes are in the seat, at the top of the pull; at the tailpipe nothing moves past 2.7.

**THE FLOORED PULL BY PARTS, in the seat** (VER-G's ask, 14:58: the pull's mean hides its top; the same renders, 2 s
parts; rpm at the part: LU today, v1 / v2 against today):

| build | ~2200 | ~3200 | ~4200 | ~5200 | ~6200 |
|---|---|---|---|---|---|
| turbo four | −33.2: +0.1 / +3.8 | −28.3: −4.6 / −1.9 | −28.2: −4.2 / **−9.6** | −29.5: −5.0 / **−11.4** | −33.7: −6.8 / −4.8 |
| boxer four | −24.2: −1.5 / −4.8 | −23.5: −2.2 / **−11.6** | −25.9: −1.9 / **−11.3** | −26.9: −3.1 / **−12.1** | −30.7: −5.2 / −7.8 |
| kei (2600 to 7300) | −33.7: +0.4 / +2.7 | −35.8: −4.2 / +4.6 | −34.4: −3.0 / −0.2 | −31.6: −2.3 / −4.5 | −31.3: −2.4 / −8.7 |
| three (2100 to 5900) | −31.6: +0.3 / +1.1 | −33.1: −0.8 / +4.2 | −31.3: −6.0 / −1.0 | −31.8: −3.6 / −4.0 | −33.8: −2.1 / −3.9 |
| rotary (2600 to 7300) | −30.4: −2.2 / −4.6 | −33.2: −2.9 / −4.5 | −32.9: −5.5 / −5.3 | −32.2: −1.3 / −0.7 | −31.2: −2.0 / −2.1 |
| diesel 2.0 (1400 to 3800) | −35.2: −1.1 / −1.3 | −33.9: −2.9 / −4.1 | −33.2: −4.8 / +0.6 | −31.2: −3.6 / −0.9 | −30.9: −2.5 / −2.7 |

- The sixes, the vees, the pickups, the tractor, the supercharger, the flat-plane and the five are within 1.5 at every
  part; the pickup diesel's is +3.3 at 1900.
- **So VER-G is right: above some 3200 rpm, v2 leaves the turbo four and the boxer some 10 to 12 LU down in the seat**,
  near −38 to −41 where an unblown four stands at −23 to −33. VER-G's split: the boxed inlet falls 12 dB an octave above
  the 90 Hz ring, and the rest is thin.
- **VER-G's verdict (14:58): NO alone; GO WITH the turbo exhaust's mend in the same push, heard again there.** If the
  seat is still thin on the window's stack, the box's slope comes before its ring.

**The turbo four at pedal 0.3, by octave, in the seat** (13:06 to 13:07 UTC by `date -u`, the lead's ask; one run, reached from idle to
2000 rpm, then 2500, then 3000, each held 8 s, the last 3 s read; dB unweighted, the change against today):

| | LU: today, v1, v2 | 31.5 | 63 | 125 | 250 | 500 | 1 k | 2 k and up |
|---|---|---|---|---|---|---|---|---|
| 2000 rpm (67 Hz firing) | −30.9, +0.8, **+2.5** | +1.1 / +3.1 | +1.1 / +3.1 | −0.6 / −1.2 | −1.0 / −0.3 | +0.6 / +0.6 | 0.0 / −0.3 | 0.0 / −0.3 |
| 2500 rpm (83 Hz) | −32.6, +1.3, **+2.3** | +1.4 / +2.6 | +1.7 / +3.2 | +1.1 / +1.8 | −0.3 / **−4.1** | −0.6 / −2.2 | 0.0 / −0.1 | 0.0 |
| 3000 rpm (100 Hz) | −30.6, +0.9, **−2.8** | +0.7 / −1.4 | +1.1 / −2.4 | +1.0 / −2.5 | −0.2 / **−6.9** | −0.6 / −0.9 | 0.0 / −0.1 | 0.0 |

- **The rise is in the 31.5 to 125 Hz octaves**: +3.1 to +3.2 dB in the 63 Hz octave at 2000 and 2500. The box takes
  the 250 Hz octave down 4 to 7 dB. Above 1 kHz nothing moves.
- **SAID PLAINLY: the +5.9 LU of the table above does not reproduce.** The same point, 2500 rpm at 0.3, reached
  through 2000 instead of from idle, reads +2.3 under v2. Today's level is the same both ways (−33.0 and −32.6); v2's
  is not (−27.1 and −30.3). One reading each; the turbo's state on the way in moves it, and that is not traced. **VER-G
  should hear both ways in.**
- At 3000 rpm the whole falls 2.8 LU: the box's ring is below the firing there, and the 250 octave goes −6.9.

**The INTAKE dial's reach, in the seat, dial at its most over its least (dB): today / v1 / v2:**

| | p0.3 at 2500 | p0.3 at 4000 | pull | rev limiter |
|---|---|---|---|---|
| turbo four | −4.0 / 0.0 / **+2.6** | 0.0 / 0.0 / **+8.9** | +5.0 / 0.0 / +4.3 | +5.5 / 0.0 / +0.2 |
| supercharged V8 | 0.0 / 0.0 / 0.0 | 0.0 / 0.0 / 0.0 | 0.0 / 0.0 / 0.0 | +0.1 / 0.0 / 0.0 |

- **v1 took the dial away entirely; v2 gives it back on the turbo**, most at the part load where a person drives.
- Today's −4.0 at 2500 rpm (louder dial, quieter sound) is read as the stand-in and the bay's copy partly cancelling;
  it is not traced.

## The cases (each red under its break)

- **`EngineTest.cpp`: "one intake voice: where a boost machine's compressor plays its inlet, the stand-in's mouth is
  not played"** (`[listen][engine][sim]`). In the whole engine:
  - the gate is 0 on the turbo four and on the supercharged V8 on the machine, each with its pulsing through its own
    box (`listen.pulseF0` = `intk.box.f0`, 90.0 Hz);
  - it is 1 to the bit on the same four on the reference's boost, on an unblown V8 with nitrous on the machine (its
    machine active), and on an unblown V8.
  - **Breaks:** the gate ignored, red on the two machine rows; the gate on `active` alone, red on the nitrous row.
- **`ListenerTest.cpp`: "the stand-in's mouth goes out over 10 ms, without a click"** (`[listen]`).
  - The largest step after the switch is 1.49e-5, the tone's own 1.49e-5.
  - **Break:** the glide removed, 2.01e-5, red at 1.05 times.
- **`ListenerTest.cpp`: "the compressor's pulsing heard once, at the mouth, through the box, under the INTAKE dial"**
  (`[listen]`). A 200 Hz tone that is all pulsing:
  - gate off: in the bay 7.93e-5, at the mouth 0;
  - gate on: in the bay **0**, at the mouth 3.83e-5;
  - the dial's reach on it is 16.9 dB, which is (0.25 + 1.5) / 0.25;
  - the box takes 25.5 dB off a 400 Hz pulsing.
  - **Breaks:** the pulsing left in the bay's sum, red (7.93e-5 in the bay); the box bypassed, red (0.0 dB).
- **The whole default tier at v2** (`ctest -LE nightly -j4` on e64d8766, 12:47 to 13:08 UTC): **1104 of 1106**, the
  listener's cases among the passes. The two reds are the bake keys' pair, as at v1: `host.sim.bakes` and `ui.build`.

## Predictions, against the results

**v1 (written 11:34 UTC):**
- V1 (the engine case's five rows, the nitrous trap real): **right.**
- V2 (the switch's step within 5 %; the mouth over 80 dB down): **right.**
- V3, the breaks red: **right.** "The glide removed: about 30 times the step": **wrong** (1.35 times).
- V4, 17 of 305 move: **right.**
- V5: **wrong both ways.** The turbos fell up to 3.9 / 4.7 in the seat (I said 0 to 1). The supercharger did not
  move in the seat (I said 0.5 to 2).

**v2 (written 12:26 UTC):**
- W1 (heard once; the dial's 16.9; the box 24 to 28 dB at 400 Hz): **right** (25.5).
- W2 (`pulseF0` = the intake's own box, near 90 Hz): **right** (90.0).
- W3 (the breaks red): **right.**
- W4 (the same 17 of 305): **right.**
- W5:
  - "v2 within −1 to +2 dB of v1 floored": **wrong.** The boxer's pull is −8.3 against v1's −2.2, and the kei's rev
    limiter −10.0 against −3.9.
  - "The turbo four 1 to 4 under today at 0.3 and 4000": **right** (−2.4).
- W6, the dial on the turbo four:
  - "today 0.5 to 2": **wrong** (−4.0 to +5.5);
  - "v1 under 0.3": **right**;
  - "v2 2 to 6": **partly wrong** (0.2 to 8.9).
  - And the supercharger's dial does nothing under v2, which I had not foreseen.

**The octaves (written 13:06 UTC, by `date -u`):**
- "The rise in the 63 and 125 Hz octaves": **right** in place.
- "8 to 14 dB up there": **wrong**, +1.8 to +3.2.
- "2000 and 3000 rise +2 to +5 LU": **right at 2000** (+2.5), **wrong at 3000** (−2.8).
- And the +5.9 did not reproduce, which I had not foreseen.
