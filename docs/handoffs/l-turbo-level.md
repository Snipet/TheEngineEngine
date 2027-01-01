# L: the listener's own level and a turbo's exhaust (1 Jan 2027)

**Asked by the lead (01:43 UTC),** after VER-G's section 65: floored, the turbo's engine falls 13 to 21 LU from the
seat on ten builds, and hardly at the tailpipe. A page, no file. Measured 01:45 to 01:46 UTC by `date -u`, one reading
each, no ear.

## (1) What `loudnessOf` does, and why

- **What:** `Listen::loudnessOf` (`listen.fm:985`) is model 1's stand-in for the reference's two per-layout tables
  (`exTrim`, `gainNorm`). It gives each engine one gain on its exhaust, by its firing alone:
  - n_eff is the lowest order of the cycle at which the firings' comb reaches half its whole;
  - the gain is 26 dB a decade of n_eff, against the V8's, and a rotary is 16 dB down.
- **Its fit:** the reference's sixteen piston layouts at full load, 0.75 of the redline, each on its own size and
  pipes (least squares 26.96 dB a decade). So it levels layouts as the reference's tables did; the spread at full load
  is 11.3 dB against the tables' 17.1.
- **It knows the engine only.** It knows nothing of the exhaust (a muffler still makes a car quieter) and nothing of a
  turbine. It is not physics: it is the reference's levelling by layout, kept.
- **What the owner's "true levels with a fixed gain" (27 Nov) covers** (`places-sound.md` section 2): ONE fixed staging
  after the last stage's compressor, the same for every build, camera and distance, and no per-camera, per-build or
  per-source gain there.
  - That ruling was made and checked with `loudnessOf` in place. It did not rule on it either way. So the levelling by
    layout stands beside "true levels" as the reference's inheritance, not as a level the owner chose.
- **A turbo's term in `loudnessOf` would break the ruling in spirit:**
  - It would be a per-build gain by a build's property (its turbine), which is exactly what the ruling said the level
    should not be.
  - It would hide a fault of the exhaust's physics behind a listener gain.
  - And one figure cannot fit both places (below): the fault is a band, not a level.

## (2) Why the seat falls 15 LU where the tailpipe falls 0 to 4: A BAND, MEASURED

**The setup:** the turbo four ("Try first", `turbo-four-20-gdi`) on the turbo window's tree (N4's 17, the stroke, the
spring, with `l-one-intake-voice-v2`). Its turbo on, and the same build with `boost.kind` Natural. Floored at 4000 rpm
on the dyno, warm, 6 to 9 s read. **The tailpipes alone:** a PROBE define in scratch silences every other source and
the cabin's boom.

| the tailpipes alone, the turbo's change, dB | 31.5 | 63 | 125 | 250 | 500 | 1 k | 2 k | 4 k | 8 k | LU |
|---|---|---|---|---|---|---|---|---|---|---|
| **at the Tailpipe camera** | −7.0 | −11.2 | −11.6 | −9.8 | −0.1 | **+7.5** | **+8.6** | **+10.9** | **+11.8** | **−1.2** |
| **in the Driver's seat** | −6.7 | −10.3 | −10.6 | −9.2 | −2.4 | +5.6 | +7.2 | +1.5 | −6.2 | **−10.5** |

- **The turbo takes 10 to 12 dB off the exhaust's firing band** (63 to 250 Hz, where a four's firing and its low
  orders lie), **and adds 7 to 12 dB above 1 kHz** (the gas's rush). That is with the torque doubled: 170 N m off, 354
  on, 121 kPa of boost.
- **The radiation at the tail** (`tel.sound.exhaustLevel`, before any gain) falls 5.4 dB overall.
- **At the tailpipe** the added highs nearly pay for the lost band, and K-weighting hears the highs: −1.2 LU.
- **In the seat** the exhaust comes in through the floor, a 260 Hz two-pole low-pass (the same filter in both
  listeners, `scene.fm` floorF, `listen.fm` cabEx). So the seat hears the firing band the turbo took and little of what
  it added: −10.5 LU.
- **So VER-G's "the engine too quiet in the seat" is the exhaust's firing band, lost at the turbine.** It is a cause,
  as the lead smelled, not a level.
- With the whole sound in the seat the turbo's change is −12.8 LU; the 2 kHz octave's +23 there is the inlet's air.
- **Predictions (01:45, before the run):**
  - "the radiation falls 6 to 12": wrong, −5.4;
  - "the tailpipe 0 to 4, the seat 12 to 18": the tailpipe right (−1.2), the seat a little under (−10.5);
  - "the difference under 250 Hz, the firing's orders lost, the hiss above 1 kHz kept": right.

## (3) A listener-side mend, and what I would not do

- **There is no honest one for this.** The listener's paths are one physics for every build. The seat's floor is
  right (measured cabin transmission falls steeply above a few hundred hertz), and it is the same for the unblown
  engines.
- **Anything that lifts a turbo's exhaust at the listener is a gain by a build's property, at a cost of nothing on the
  unblown only because it is gated on the turbo.** That gate is the thing that makes it wrong.
- **What I would NOT do:**
  - a turbo's term in `loudnessOf`;
  - a turbo's gain by camera;
  - the floor re-tuned for turbos;
  - the fixed staging moved for them.
  - Each would fit the seat or the tailpipe, not both (they want some +10 and +1 on this build), and each would stand
    over a fault the physics still has.
- **Where the mend is:** the turbine's loss at the firing orders, and whether the rush above 1 kHz is as strong as
  ours. That is N3's question now:
  - ours takes some 11 dB off the firing band net while the source doubles its torque. Against the turbo-off engine
    at its own lower load, the turbine's own insertion loss there is larger still;
  - if a real turbine takes 5 to 10, the mend is in the physics (N3, G), not in the listener.
- **What the listener can still do, and should not do without a ruling:** nothing here.
  - The intake's double voice is a separate fault and is mended by `l-one-intake-voice-v2`.
  - The cleaner (`l-air-cleaner.md`) takes the air down, which mends the balance, not the engine (VER-G: 15 to 17 LU
    of balance, an engine left at −40).
