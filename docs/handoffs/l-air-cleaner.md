# L: how an air cleaner's loss would be done properly in the intake's voice (1 Jan 2027)

**Asked by the lead (00:56 UTC):** a short page, no file. If VER-G's form (c) (v2 with a cleaner's loss on the
inlet's path) is what answers the owner ("with a turbo the engine sound is much quieter and overpowered by an air
sound"), the file can follow within the turbo window. This is a design; nothing here is run. The sources are N3's
(`n3-turbine-loss.md` section 10) and IE-X's (`iex-turbo-air-levels.md`).

## What the measures give, and what they do not

| source | quantity | by band |
|---|---|---|
| Donnelly, Tokar and Wagner (Donaldson), DOT-TSC-OST-73-38, 1974, table 2: a turbocharged Cummins NTC-335 | **insertion loss**, overall: open inlet 95.0 dB(A); 17 production cleaners 74 to 88 (7 to 21 less, the middle 19.5) | none; in words: a turbo's inlet noise "is easier to attenuate", for it lies higher |
| Veerababu et al. 2023: a 7.7 L car-type round filter with its paper, no flow | transmission loss | 23 dB at 100 Hz, 28 at 200, 31 at 300, **8 from 450 to 650** (the box's first mode), 21 at 900 to 1000 |
| Cha et al. 2004: a car's whole intake | transmission loss | 30 to 42 from 125 to 225 Hz; dips to 7 to 15 near 50 to 90 and 260 to 280 |
| ours: the default box, worked out on Veerababu's rig | transmission loss | 15 / 21 / 25 at 100 / 200 / 300: some 6 to 8 short; above 1 kHz ours is two 1 kHz one-poles, "judgement" |

- **The quantity we need is Donaldson's:** insertion loss, the open inlet less the inlet with its cleaner, at a
  listener, in dB(A). A transmission loss (Veerababu, Cha) gives the curve's shape, not the level a person hears.
- **Not found:** any band figure above 1 kHz, where a turbo's rush and whistle lie, and any turbo petrol car's box.
  Siano 2015 and 2017 (Proc. IMechE) name one; not read. Until found, the top of the curve is judgement, and it is
  said so.

## The design

1. **A path, not a gain.** The cleaner is a filter on the inlet's way, with a curve by frequency. It has three parts,
   each with a physical handle, made from the build's own box:
   - **(a) The box as a Helmholtz resonator.** This is `AirBox`, already the build's own, by `spec.intake.boxVolume`,
     `snorkelLength`, `snorkelBore`, or from the engine's size. It gives 12 dB an octave above its f0 and the ring at
     it (90 Hz by default: the price N3 measured, +5 dB on a four's tone near 3000 rpm).
   - **(b) The box's first acoustic mode,** where the loss falls (Veerababu's 8 dB at 450 to 650 Hz). It sits at
     c / 2L for the box's length, with L from its volume at a stated or default shape. It is a narrow band of less
     loss, not a peak of gain.
   - **(c) The element and the box's higher loss,** a first-order fall above a corner near the first mode (Veerababu's
     21 at 900 to 1000). It takes the rush and the whistle.
   - Its top is judgement until a band figure is found. It is to be set so that the whole stands at Donaldson's
     insertion loss on a turbo diesel: **the middle figure, some 19.5 dB(A)**, with 7 and 21 as its bounds.
2. **Where it sits: everything that comes out of the compressor's inlet, and nothing else.**
   - Through it: the pulsing (N4's `outPulse`), the rush, the whistle and the blades, and a recirculating blow-off's
     breath (it goes back to the inlet).
   - Not through it: a blow-off to the air, a supercharger's case whine, anti-lag's bang, the exhaust.
   - **The machine must hand these apart:** today `outInlet` holds the rush and the whistle together. N4's
     `outPulse` is the pattern: one more field for the rest of the inlet, the sums untouched. That half is N4's.
   - **Heard at the intake's mouth** (`LS_INTAKE`), under the INTAKE dial, as the pulsing is in v2. Some of a real
     whistle comes off the compressor's housing in the bay; how much is not known. The first form sends the whole
     inlet through the cleaner and says so.
3. **The unblown builds have a cleaner too, and it must be the same filter.** Their mouth already plays the throttle's
   flow through (a): `AirBox` with intake.model 1, or the extras' 90 Hz box.
   - (b) and (c) would newly act on them. The unblown mouth has little above 1 kHz (the rate of change of a flow
     already low-passed), so their move should be small, **but it is not measured.** The census says which builds move
     and by how much at the named point.
   - If the unblown move past the named point's match (first.json beside its reference), that is an owner's question.
     It is not a reason to give the turbos a filter the unblown do not have.
4. **Whether a build states its own:** the box's size already is a build's (card E). What a build cannot say today is
   that it has **no** cleaner to speak of: an open cone filter, a race intake.
   - **Proposed:** one appended field, the cleaner's kind: a production box (the default), an open cone, none.
   - Each kind has its own (b) and (c), and none keeps only what the duct does.
   - That field is N1's (`spec.intake`), appended at the end, its default the production box.
5. **Whose is what:**
   - N1: the intake's box, its curve and its field;
   - N4: the machine's inlet handed apart;
   - L: where it is heard, the dial, the cases of the listener's half.
   - One file, with each hunk named for its owner, as v2 carries N4's.

## How it would be held

- **The filter's own curve against the measures,** by band in the rig: (a) and (b) within some 3 dB of Veerababu's
  shape from 100 Hz to 1 kHz for a 7.7 L box. The insertion loss on a turbo diesel's inlet (the 2.0 or the pickup, in
  dB(A), by D's protocol) inside Donaldson's 7 to 21.
- **The census:** every boosted build that moves and every unblown build that moves, named, with its level in the
  seat, the bay and at the tailpipe. The worst eighth of a pull beside the mean (the lead's rule of 14:58).
- **VER-G's bar:** no eighth of the five builds more than 3 LU under today's unless VER-G hears it as right.
- **Breaks:** the cleaner bypassed, red on its insertion loss; the whistle left out of it, red on the whistle's band.

## What I expect (WORKED OUT, not run)

- **Turbos:** in the seat the inlet's airs fall some 10 to 20 dB(A) floored, most in the rush and the whistle. N3's
  "and the box" column, worked out with a real cleaner, had the exhaust leading by 6 to 14 floored, on a tree with the
  exhaust's trial that is now withdrawn. On the window's tree it wants reading again (VER-G's (c)).
- **Unblown:** under 1 dB at the named point. To be measured.
- **The risk:** the cleaner takes the air away, and the complaint's first half ("much quieter") depends on what the
  exhaust gives back. On the window's stack (N4's 17, the stroke and the spring) IE-X reads Try first's exhaust some
  5 dB up, and v2 was not heard over it before. That is VER-G's (a) / (b) / (c) run, not this page's.
