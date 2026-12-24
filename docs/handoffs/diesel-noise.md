# The diesel's noise against its timing (HEAT's second card)

24 Dec 05:31 UTC. Asked by the lead, 24 Dec 05:10: warm and settled, a later timing does not lower the noise on this model; is the model wrong or
the case's sentence? Measuring and reading only; nothing is proposed in `sim/` yet. Simulator: `sim` a361d871 (`heat-coolant.patch`
755552d3).

## The answer

- **The sentence is true wherever some of the fuel still burns premixed, and false where none is left to lose.** The case stands on the edge: the 15 L truck, 1200 rpm, full pedal, **300 K air**. There the premixed share is already on its floor of 0.05, so a shorter delay changes nothing.
  In 288 K air, at the same point, it is 0.09 and the noise falls, 173 to 132 Pa for 6 degrees.
- **At part load the model has the published shape,** the turn back up past the top included.
- **The case's meter is partly deaf to the burn:** 23 to 37 % of its energy there is the exhaust valve's flow chattering from sample to sample, not
  combustion, and that share grows with the retard. It hid a small fall in the burn's own part.
- **Two things of the model stay open:** the floor itself, and a burn that starts at full slope however short the delay.

## 1. What the "noise" is

`tel.ecu.pressureHf` (`heavy.fm`, `sample`): cylinder 1's pressure, its second difference from one sample to the next at 96 kHz, rms over the
**whole** cycle. No band; it weighs a frequency by its square, and it hears the valves as well as the burn. A test bench's combustion noise is the pressure's
spectrum through the block's attenuation. Beside it I took:
- **burn:** the same second difference, -40 to 90 degrees about the firing top only;
- **band:** the burn's pressure, 0.5 to 5 kHz, A-weighted, in dB against the build's own timing. No block attenuation, so not a published "CNL".

## 2. What a real diesel does

**Payri, Benajes, Molina and Riesco, Oil and Gas Science and Technology 61 (2006) 247-258,** read by me. A truck-size single, 1.85 L, 1500 rpm, 62 mg a stroke,
air to fuel 46, one injection. From its figures 3 and 10 (graphs, my reading):

| injection starts, degrees after the top | -8 | -4 | 0 | +4 | +6 |
|---|---|---|---|---|---|
| ignition delay, ms | 0.59 | 0.57 | 0.66 | 0.80 | 0.95 |
| burned premixed, % | 22 | 24 | 30 | 44 | 55 |
| most pressure rise, bar/degree | 5.3 | 4.1 | 3.65 | 4.1 | 4.5 |
| combustion noise, dB (calculated) | 89 | 89 | 88 | 88 | 87 |

- The rise is least with the injection at the top and grows again past it. The noise falls by some 2 dB over the 14 degrees.
- From -8 to -4 the premixed share stands still and the rise falls all the same: the burn moves into the expansion.
- **Not found:** the same sweep at full load, where the case stands; any measured (not calculated) noise against timing.

## 3. Where the model sits

**The paper's kind of point,** the truck six at 1500 rpm, 0.4 pedal, warm, 300 K air. Its boost is higher (1 bar against 0.5), so compare the shape, not the
level:

| injection starts, after the top | -15 | -9 | -6 | -3 | 0 | +3 | +5 |
|---|---|---|---|---|---|---|---|
| delay, ms | 0.76 | 0.39 | 0.31 | 0.26 | 0.25 | 0.25 | 0.27 |
| premixed, % | 31 | 19 | 14 | 11 | 9 | 10 | 12 |
| most rise, bar/degree | 13.8 | 9.2 | 6.7 | 4.5 | 3.0 | 3.1 | 3.1 |
| burn, Pa | 310 | 206 | 159 | 124 | 109 | 112 | 121 |
| band, dB | 0 | -3.7 | -5.9 | -7.9 | -9.0 | -8.8 | -8.1 |

The least of each lies at the top, as published. The model's delay is about half the paper's, its premixed share lower, and its fall steeper (9.2 to 3.0 bar a degree where the paper has 5.3 to 3.65).

**The six diesels, warm; band in dB against each one's own timing. The first four columns are at full pedal. The truck, the V8 and the mechanical one in their own 300 K air, the others in 288 K:**

| build, rpm at full pedal | +3 | -3 | -6 | -9 | premixed at 0 / -3 | 0.25 pedal, -9 |
|---|---|---|---|---|---|---|
| 2.0 common rail, 2500 | +5.3 | -3.4 | -3.7 | -3.9 | 0.088 / floor | -3.2 |
| pickup 6.7, 1700 | +5.6 | -3.8 | -3.5 | -3.3 | 0.084 / floor | -2.5 |
| mechanical 14 L, 1300 | +2.8 | -4.2 | -9.5 | -9.5 | 0.164 / 0.097 | not firing at that pedal |
| truck 14.9 L, 1200 | +7.5 | -0.3 | 0.0 | +0.2 | 0.055 / floor | -2.9 |
| tractor 15 L, 1200 | +2.7 | +0.5 | +1.0 | +1.3 | floor / floor | -3.2 |
| V8 truck 16.4 L, 1200 | +4.4 | +0.3 | +0.7 | +0.9 | floor / floor | -2.9 |

- **It falls until the share meets its floor, then stops.** On the three big boosted ones the build's own timing is already at or beside it. At 0.25 pedal every
  engine that fires gets quieter all the way, 1 dB for each 3 degrees.
- **On the floor it creeps up,** by up to 1.3 dB, while the rise rate goes on falling. The remaining burn starts at full slope whatever the delay, and nearer the top it meets a smaller volume.
- **Warm or cold is not the divide.** With the engine held at 288 K the three big ones behave alike: the truck's band -0.4, -0.1 and +0.1 dB. The case used to pass on
  one instant some 5 s in, the boost still coming up (115 to 117 kPa against 124 settled): I take that for the reason, by inference.
- **The air is.** The truck at full pedal, 1200 rpm:

| air | premixed at 0 / -6 | meter at 0 / -6, Pa | band |
|---|---|---|---|
| 288 K | 0.091 / floor | 173 / 132 | -4.1 dB |
| 300 K (the case) | 0.055 / floor | 123 / 125 | +0.1 |
| 313 K | floor / floor | 109 / 114 | +0.8 |

**Scatter:** five copies, the air within 0.07 K of 288.15: the meter within 3 Pa, the band within 0.1 dB, the rise within 0.2. The rest are one run each.

## 4. The meter's late part

At full pedal on the truck a third of the meter comes at 180 to 200 degrees, as the exhaust blows down: steps of one sample and straight back, up to 2.5 kPa. **It is the valve's flow solve, not the engine.** With the builder's exhaust on and the converged solve (`exhaust.valveSolve` 1)
the second difference from 175 to 230 degrees falls from 198 Pa to 3. The truck ships on the reference's exhaust, where that switch does nothing. The same family as X-051, on a build
its case does not play. Whether it can be heard I did not measure. The other five show little or none of it (the mechanical 14 L up to 28 %, late timings).

## 5. The model or the sentence?

**The sentence, and the point it was asked at.** The model does what the sentence says wherever its premixed share can move, with the turn at the top a measured engine shows.

**What I would propose, each on the lead's word:**
1. **The case** asks its question where it has an answer: 1500 rpm, 0.4 pedal, and is a check again (206 Pa against 310 with the injection 6 degrees later, scatter 3). The full-load census stays, with its reason.
2. **`docs/models/diesel.md`** and the case's comment, as filed in `heat-coolant.patch`, say "a later timing does NOT lower the noise on this model". That is too wide: true at that
   load in 300 K air. To be put right with 1.
3. **The meter** to the burn's window: a small change in `heavy.fm`, telemetry only.

**Open, more than this card, and the diesel has no owner:**
- **The floor of 0.05** (`combustion.fm` 329, the reference's own): Watson's fit falls under it at full load on every big engine here. I have no source for a full-load premixed share, so I cannot say it is wrong.
- **The burn's start at full slope.** The paper's noise keeps falling where its premixed share stands still; the model's does not.
- **The delay,** about half the paper's at a like point, at higher boost: not taken apart. **Section 7: not short, by a second engine.**
- **The valve's chatter on the reference's exhaust:** the exhaust's owner.

## 6. The lead's rulings of 05:32, and the patch: `patches/heat-diesel-noise.patch`

sha256 `6cb1631d3b0355b94965dc5ed257cbe1a71064d856b4ff3902f13b0bc6320c98`, one commit directly over `heat-coolant.patch` 755552d3, which does not move. Tests and documents only; `sim` stays a361d871. **The whole default tier was run on this very tree
(tests 10d5c6c2): 1055 of 1056, the one red `host.sim.bakes`, by design.**

- **The case is a check again:** 1500 rpm, 0.4 pedal, warm and settled: 312.6 Pa at the timing, 205.3 with it 6 degrees later; it must fall by a fifth at least. At full
  load the two figures are printed, not judged, with the reason.
- **Two breaks, each caught:** a premixed share that does not follow the delay (300 and 305 Pa); the timing not read (313 and 313). Both also fail the rise's check.
- **Put right:** the too-wide sentence, in the case and in `docs/models/diesel.md`.
- **Its time:** the case 22 s; its entry, `diesel.governor-injection`, 87 s in this tier.
- **For a later window:** the meter confined to the burn (`heavy.fm`, `sample`: telemetry only, but a simulator change).

**For the exhaust's owner, in one line:** `content/builds/truck-15l-six.json` as shipped, engine dyno 1200 rpm, full pedal, warm, 300 K air: cylinder 1 from 175 to 230 degrees after its firing
top, 267 Pa rms in the pressure's second difference at 96 kHz, up to 2.5 kPa a step; with `exhaust.model` 1 it is 198, and with `exhaust.valveSolve` 1 as well, 3.

## 7. The third card: the floor, the burn's start and the delay, ordered by what is heard (24 Dec 06:02 UTC)

Asked by the lead, 05:32. Measuring only. Each of the three changed alone in a scratch copy of the simulator (`sim` a361d871), on the three archetype
diesels, warm, 288.15 K air: at idle, at a quarter of the pedal, at full pedal. One run each unless said.

**In short: none of the three asks for a patch.** The knock is heard where it should be, at idle and light load; there the delay and Watson's fit set it, and both are in a
measured engine's range as far as I can check. The floor is heard only at full load from the engine bay. The burn's start is not heard at all.

### How the burn reaches the ear

Not by the cylinder's pressure. At each firing `engine.fm` 2145 strikes a "clatter" voice (six panel modes, `extras.fm`) with the premixed share's own rise rate to the
power 0.55. So the ear hears the **premixed share**; the burn's start at full slope never reaches this voice.

**The clatter alone, against the whole sound, dB(A)** (the same run with and without it; the cylinder identical to the byte, so the difference is the voice):

| build | | tailpipe (the default camera) | beside the car | engine bay |
|---|---|---|---|---|
| 2.0 common rail | idle | -0.2 | -0.2 | -0.1 |
| | 0.25 pedal, 2000 rpm | -0.5 | -0.2 | -0.1 |
| | full, 2500 rpm | -13.2 | -3.2 | -1.0 |
| pickup 6.7 | idle | -0.1 | 0.0 | -0.2 |
| | 0.25 pedal, 1500 | -2.3 | -0.1 | 0.0 |
| | full, 1700 | -19.2 | -6.1 | -1.2 |
| tractor 15 L | idle | -0.4 | -0.1 | -0.8 |
| | 0.25 pedal, 1200 | -2.6 | -0.6 | -0.3 |
| | full, 1200 | -26.0 | -11.3 | -4.7 |

- **At idle and light load the clatter is nearly all there is to hear,** at the tailpipe too. At full load it stays in the engine bay.
- **Is it a diesel's?** In kind, yes: loudest against the rest at idle, made by the premixed burn (0.52 to 0.56 of the fuel at idle, 0.37 to 0.42 at a quarter of the pedal, 0.05 to 0.09 at full).
  **Whether it should cover the exhaust note at the tailpipe at idle I cannot say:** no source looked for yet, and nobody here can hear.

### The three, one at a time

Change in the whole sound, dB(A), and in torque:

| changed | idle | 0.25 pedal | full pedal, tailpipe | full pedal, engine bay | torque at full pedal |
|---|---|---|---|---|---|
| **the delay doubled** | +0.4 to +0.7 | +0.5 to +1.1 | +0.1 to +0.6 | +1.0 to +2.2 | -4 to -22 N m (under 1.3 %) |
| **the floor at 0.20** for 0.05 | 0 to +0.1 | 0 to +0.2 | -0.5 to +0.1 | **+1.2 to +2.0** | -1 to -45 N m (under 1.7 %) |
| **a soft start** of the slow burn (its exponent 2.6 for 1.9) | -0.1 to +0.2 | 0 to +0.3 | +0.2 to +0.5 | -0.2 to 0 | -2 to -24 N m (under 2.4 %) |

The first three columns are at the tailpipe. The full-pedal rise rate is another matter: the floor at 0.20 takes the tractor from 12 to 24 bar a degree, over what a real engine is let do, with no change
at the default camera.

**In order of what is heard:**
1. **The delay.** It works at idle and light load, where the knock is the sound, but doubling it is worth half a decibel to one.
2. **The floor.** Full load only, and only from near the engine.
3. **The burn's start.** Not heard; it shows in the meter and the rise rate.

**A reading not to use:** the pickup's idle has two levels 3 dB apart, taken at random under a nudge of 0.05 K of air, unmodified as well as changed (four copies each: -40.0, -40.0, -37.1, -37.1 dB unmodified). Not traced. The range in the
table for idle at the tailpipe did not meet it.

### Sources, looked for once more

- **The premixed share at full load: none measured was found.** Prasad, IJME 8(1) (2021), gives 20.9 and 25.9 % at full load on a 3.6 L four, but from the author's own simulation with Watson's formula,
  the family ours is of: not a source. **The floor stays "judgement"**, the reference's own.
- **The delay, a measured engine:** "Detection of Combustion Properties in a Diesel Engine using Block Mounted Accelerometers", 19th IFAC World Congress (2014), table 2: a 12.8 L six, 16.2:1, one injection. It counts
  the delay **to 10 % of the heat released**. Ours on that same count (the 14.9 L truck, warm; the paper's load taken as our share of full torque, near):

| rpm, load | injection after the top: paper / ours | to 10 % burnt, degrees: paper / ours | ours to first light |
|---|---|---|---|
| 1200, full | 0 / +0.1 | 6 / 7.2 | 1.6 |
| 1200, half | -5 / -4.3 | 4 / 6.6 | 2.4 |
| 1200, half | +7 / +6.5 | 6 / 6.2 | 2.5 |
| 1200, quarter | -10 / -9.6 | 5 / 7.1 | 4.9 |
| 1200, quarter | +8 / +7.3 | 6 / 6.1 | 3.8 |
| 1500, full | -8 and -7 / -7.8 | 7 and 9 / 8.0 | 2.3 |

  **So I withdraw "the delay is about half the paper's" as a fault.** Against this engine the burn is no earlier than measured, if anything 1 to 3 degrees late at the early
  injections. Lighting early and burning slowly at first can hide one another in this count; which of the two is off it cannot tell.

### What I would do

1. **No patch to the burn.** None of the three is worth its bake: 2 dB at most, from one camera, at full load, on a figure with no source.
2. **The meter to the burn's window,** as already ruled for a later window.
3. **For ears, not for me:** the three archetype diesels at a warm idle, tailpipe camera and engine bay: does the knock belong that far over the exhaust note?
4. **The pickup's two idle levels,** if anybody hears one.
