# L: is the Driver camera too coherent? (1 Jan 2027)

**The card (the lead, 02:37 UTC), a page and no file, for VER-G to read.** It rides nothing until the turbo's physics
has landed: it must not be fitted to a fault that is about to move. It starts from VER-G's boxer: v2's boxed pulsing
and the exhaust cancel in the seat (−13.6 dB in the 125 Hz octave at 3500 rpm); bare, they add.

Measured 02:39 to 03:17 UTC by `date -u`, one reading each, no ear.

## (1) How far it reaches on today's `main` (no v2, no turbo window)

**The setup:**
- `main` 0429792f (`sim` d872f13f), the 33 shipped builds that play Places (the four `listeners/` V8s as one), at the
  Driver camera.
- Floored on the dyno at 0.3, 0.55 and 0.8 of the redline, 4 to 6 s read.
- **The whole against its six groups' powers summed,** third octaves from 50 Hz to 1.6 kHz. The groups, each kept
  alone by a PROBE define in scratch: the tailpipes, the intake's mouth, the bay, the bay carrying, the underbody
  lines, the boom.
- 693 renders.

**The counts:**
- **Under 250 Hz, 24 of 33 builds stand more than 3 dB UNDER their powers at some band, and only 4 over.** One
  engine's pulses, coherent on their paths, cancel more often than they add.
- **12 builds cancel past −6 dB somewhere:** the V10 −9.2 (50 Hz), the small block −8.4 (200), the VR6 −7.9 (252), the
  three −7.8 (252), the turbo rotary −7.5 (800), the flat-plane 4.5 −6.9 (50), the roadster −6.8 (126), the flat-six
  −6.7 (504), the economy four −6.6 (252), the big block −6.4 (252), the flat-plane 3.9 −6.3 (1600), the V6 −6.2 (63).
- **The level, the whole's LU less its powers':** within 2 dB at all three speeds on 21 of 33. The worst:
  - the economy four −5.3 (0.8 of the redline);
  - the hot hatch −4.9;
  - the small block −4.5;
  - the roadster −3.9;
  - **the turbo four ("Try first") +3.0 and −2.3** at two speeds.
- **Above 500 Hz it is not all within 3:** the turbo rotary at 800 Hz −7.5, the flat-six at 504 −6.7, two builds at
  1.6 kHz near −6.
- **So on today's `main`, at the Driver camera, a build's seat level and tone hang on phases as well as levels,** on
  a third of them by more than 2 dB, and on the turbo four among them. That is part of what the owner may be hearing,
  on which build and camera not known.
- **Predictions (02:39:10 by the file), said plainly: all four wrong.**
  - "Above 500 Hz all within 3": wrong.
  - "10 to 20 builds departing, more over than under": wrong (24, nearly all under).
  - "2 to 6 cancelling past −6": wrong (12).
  - "The LU within 2 on 28 or more": wrong (21).

**A READ finding on the way, and a test of it.**
- **The intake's monopole has the opposite sign to the exhaust's.** The exhaust radiates the rate of change of its
  flow OUT (`exhaust/ends.fm:9`). Every intake radiates that of its flow IN: `AirBox` (`qn`, in through the snorkel,
  `intake/airbox.fm:128`), the extras' box (the throttle's flow), and the machine's inlet (`boost/sound.fm`: "the
  volume flow in").
- A mouth that draws in radiates the opposite sign to one that blows out, so one of the two conventions is 180° off.
- **Tested on five cancelling builds with the mouth's sign flipped** (a PROBE, Places only): the nulls MOVE and do not
  go. The economy four's LU −5.3 → +0.9; the hot hatch −4.9 → −0.2; the roadster −0.7 → −2.9 (its 63 and 79 Hz now
  −11); the small block +0.6 → −2.2; the V10 −1.5 → −1.9.
- **So the sign is a question for the intake's owners (N1, N4), not a cure:** which convention is the physics, and
  what it does to every build's tone. It moves every build, the reference too, and the reference is held to the bit by
  rule.
- Prediction (03:16:40 by the file): "the fours' mouth band mended, the V10's 50 Hz unmoved": half right; the V10's 50 Hz moved too.

**VER-G's reading (03:34 UTC, `ver-g.md` section 71):** the measure holds for how coherent the seat is, and it agrees
with the three refusals. Two limits, both right:
- **It is a least figure:** what cancels INSIDE a group (the exhaust's two tails and its three ways through the body) is
  hidden.
- **The bands are counted without their weight,** so the LU column is the one to judge by.

From VER-G's own stems:
- **the turbo's 13 to 21 LU fall of the engine is a loss of POWER,** within 0.7 LU on nine of ten builds: not phase;
- **the unblown fours' whole stands 4 to 11 LU under its powers at 0.85** of the redline, deeper than my census's
  groups show;
- **v2 by powers:** the worst eighth is the four −9, the boxer −10 (heard −17: 7 of it the phase), the kei −11, the
  three −7, the rotary −5. **So v2's NO does not hang on the phase.** My (4) above ("some −7 to −8" for the boxer) is
  VER-G's −10 by the whole pull.

## (2) What a real cabin does at 60 to 250 Hz, and what the Driver camera has today

- **A car's cabin is MODAL there, not diffuse.** A sedan cabin of some 3.35 m³ shows large peaks and dips at low
  frequency, coinciding with its eigenfrequencies; the first near 111 and 130 Hz (COMSOL's car cabin model). Cabin
  studies limit themselves to under 200 Hz for that reason (Whear 1994, Oxford Brookes, a Rover Metro). The crossover
  to a diffuse field (Schroeder's frequency) is used for cabin-sized enclosures (Archives of Acoustics).
  - For that volume and a cabin's short reverberation it lies at or above some 250 Hz. **That is my own working from
    Schroeder's formula, not a figure I read.**
- **So my "a real cabin would average the two" was WRONG below some 250 Hz.** At one point in a real cabin the
  coherent contributions of one engine sum with their phases: a transfer-path analysis sums them complex, not as
  powers.
- **What a real cabin has and ours does not:** modal transfer. The phase of each path swings fast with frequency and
  with the listener's place. A null sits at one rpm and one head position, not across a whole octave at two ears
  alike.
- **The Driver camera today:**
  - the airborne paths (floor, firewall, glass) are dry filters and delays, with no airborne cabin mode. The six cabin
    modes in `cabin.fm` are the boom's, the structure-borne path only;
  - its room share is the outside place's reverb × 0.3 (`wetT`, `listen.fm:936`): in a Field, 0.03 of the room dial's
    share × 0.3, about nothing.
  - **So the camera is as coherent as a model can be:** two ears 16 cm apart, one phase across each band.

## (3) The smallest honest change, and what I would not do

| change | what it does to the level (the census's column) | to the tone | honest? |
|---|---|---|---|
| (a) the paths summed by power below some frequency | each build moves to its powers: −5.3 to +3.0 dB, 12 builds past 2 dB at some speed | every null and every in-phase peak gone | **No:** a real cabin does not sum powers at a point |
| (b) a little decorrelation (an all-pass a source) | part of (a), by how much it scrambles | nulls shallower, the tone smeared | **No,** the same fiction in small |
| (c) a larger room share in the cabin | a diffuse part fills the nulls a little; every build louder in the seat by its share | a cabin's reverberation, short and coloured | in kind yes, but a real cabin below 250 Hz is modes, not a diffuse tail |
| **(d) airborne cabin modes** (the boom's six, or the cabin's own, on the airborne paths' way to the ears) | nulls and peaks move with rpm as in a car; the level by band swings, on average near the powers | a car's cabin | **Yes, and the largest:** a card of its own |

- **"True levels with a fixed gain" is kept by (d) alone,** for it changes the physics of the path, not a gain. (a)
  and (b) are gains by phase in effect.
- **What I would NOT do:** (a) or (b); a fit of the cabin's share to make the census's column nought; anything before
  the turbine's loss lands.

## (4) What it would do to v2's figures on the boxer

- The boxer at 3500, the seat, v2 (on the window's stack): the exhaust and the mouth together −39.7 LU; their powers
  summed −30.1 (my 02:37 probe).
- **Under (a) that moment rises some +9.6 LU,** so VER-G's worst eighth of −17 would shrink by about that much, some
  −7 to −8. That is WORKED OUT from one moment, not run over the pull.
- Under (d) it is not known. The null would move with rpm, and the boxer's pull would cross it rather than sit in it.

## (5) The census again, with the physics' sign on all 33 (1 Jan, 04:16 to 04:19 UTC)

Same 693 renders' groups, same Driver camera, same three speeds; only the "whole" renders are re-made with a probe in a
scratch copy of `main`'s sim that radiates d(flow OUT)/dt at the mouth (`LS_INTAKE`) **and** at the boost machine's
inlet (the `turbo` term of `LS_BAYOPEN`). The powers (groups 1 to 6) do not hang on a sign, so they are the same.

**A fault of mine, withdrawn:** my first run of this (04:10) flipped the mouth only, so on the 15 machine builds the
mouth and the compressor's inlet stood at opposite signs. Its figures (22 under, 18 cancelling, the turbo four −9.0 LU,
the rotary −10.1) are **withdrawn**; they are no sign that ships.

| | as is (`main`) | physics' sign, mouth + inlet |
|---|---|---|
| over +3 dB somewhere under 250 Hz | 4 | 5 |
| under −3 dB somewhere under 250 Hz | 24 | 20 |
| a cancelling past −6 dB in some third-octave | 12 | 16 |
| LU, whole less powers, within 2 at all three speeds | 21 | 21 |

- **Predictions.** 04:10 UTC (written for the whole flip): past −6 from 12 to 10–16, under −3 at 18–26, LU within 2 on
  18–24. All three **right** (16, 20, 21). 04:16 UTC (for the re-run): the turbo four's and rotary's −9/−10 shrink by
  3 to 8 dB. **Wrong in size:** they went away entirely (four +1.2, rotary +3.3 at 0.55), a shrink of 10 and 13 dB.
- **The sign moves the nulls, it does not remove them.** The deepest bands with the sign: kei −14.5 dB at 315 Hz
  (0.8), three −13.8 at 200 (0.55), boxer −13.3 at 125 (0.3), roadster −11.0 at 63 (0.3), big block −9.9 at 315,
  four-cam V8 −9.3 at 250, hot hatch −9.1 at 63, the V8 −8.9 at 63, pickup diesel −8.4 at 125, tractor −7.8 at 125;
  six more at −6.0 to −6.3.
- **LU, the largest moves** (0.3/0.55/0.8): economy four −0.5 −1.1 −5.3 → −2.1 −0.7 +0.9; small block +0.6 −4.5 +0.2
  → −2.2 +1.1 −1.7; hot hatch −0.7 −4.9 −1.5 → −3.1 −0.2 −0.1; three +2.0 +0.6 +0.7 → −2.3 +3.7 +2.7; kei +1.7 −0.5
  +1.9 → −0.4 +3.7 +1.7. The sign swaps which speed a build loses or gains at; it leaves the spread about where it was.
- **For the cabin's card (d):** write it against this column. The Driver camera is still fully coherent under the
  physics' sign, and the nulls it makes are as deep and as many (16 builds past −6, the boxer's 125 Hz null is still
  there at −13.3). So (d) is needed for the same reason as before, and the sign is no mend for it.
- Renders and the tables are in `out/xcoh/` (`census-flip.txt`; the withdrawn run kept as
  `census-flip-mouthonly.txt`), not committed.

## (6) My census and N1's at −24: which table the owner is shown, and why they differ (1 Jan, pushed 07:32 UTC)

**The owner is shown N1's table at level −24** (`n1-intake-sign.md`, 29d6e320): at the Driver, builds past −6 dB in
some band, **5 today, 10 flipped**. Section 5's 12 and 16 are mine, on another measure. They are kept only for what
they show: the flip moves the nulls, it does not remove them.

| | level | groups summed as powers | bands counted | window | past −6 at the Driver, today → flipped |
|---|---|---|---|---|---|
| mine, section 5 | 0 (the listener's compressor working) | 6 (tails, mouth, bay, machine and starter, underbody lines, boom) | within 40 dB of the speed's loudest | 2 s of a 6 s render a speed | 12 → 16 |
| mine, the same renders, N1's band floor | 0 | 6 | within 25 dB | the same | **9 → 13** (run just before 07:32 UTC) |
| N1, first | 0 | 4 (tails, mouth, machine's inlet, the rest) | within 25 dB | the last 3 s of each 5 s hold, one render | 11 → 15 |
| **N1, at −24** | **−24 (a straight chain)** | 4 | within 25 dB | the same | **5 → 10** |

- **Why they differ:**
  - **The band floor** takes 3 builds off each of my counts (12 to 9, 16 to 13).
  - **The groups and the windows** take N1's 11 and 15 to my 9 and 13. Six groups summed as powers are a different
    reference from four, because the pairs inside a group are summed coherently.
  - **The level is the largest cause** (N1's 11 to 5, 15 to 10). At level 0 the compressor squeezes each group heard
    alone otherwise than the whole, so whole against powers compares unlike things, as VER-G said.
- **What stands of mine:** the direction, that the flip adds deep bands at the Driver, and the rows named in section 5.
  Their depths were read at level 0, so they are squeezed. The cabin card is measured on N1's method at −24 (section 7,
  to come).

## (7) The card's first question: the smallest honest cabin that takes the Driver's flipped count back to 5 (1 Jan)

**The answer: none of the three tried does, and I do not expect one of this kind to.** A cabin is a linear path from
each way in to the ears, and the nulls are between two coherent sources: the tailpipes, in through the floor, and the
mouth, in through the firewall. Such a path can move where the two meet in antiphase. It cannot make them stop meeting.
Measured, it moved them, and on every variant it **raised** today's count as well.

**The method is N1's at level −24,** re-run here, and it reproduces N1's 07:00 table exactly (5 → 10, 14 → 11,
+9.3 / −5.1). Each cabin's whole is compared with the powers of its own four groups through the same cabin, so each
cabin's own level does not enter the count.

**The cabins (a probe, not a file):** the Driver's floor and firewall paths, as they are, feed the air of a rigid box
of a car's inside, 2.6 × 1.45 × 1.15 m.
- Its 16 modes under 260 Hz, with the pressure mode (0,0,0) let out at 15 Hz.
- Each way in is coupled to a mode by its panel's mean of the mode's shape, each ear by the shape there (x 1.25 m from
  the firewall, y 0.37 ± 0.08 m, z 0.95 m).
- Weighted as the modal sum's own terms (Q / w_m / Λ_m), and crossed with today's paths at 250 Hz (LR4).
- Its level is matched to today's over 40 to 250 Hz: roughly, −9 to +8 LU by build. The count does not hang on it.

| the Driver, 33 builds, level −24 | past −6 dB in some band, today → flipped | under −3 below 250 Hz | predicted (07:30:42) |
|---|---|---|---|
| no cabin (today's paths) | 5 → 10 | 14 → 11 | 5 → 10, **right** |
| 1: whole panels, Q 8 | 8 → 10 | 12 → 15 | 6–9 → 8–11, **right** |
| 2: whole panels, Q 4 | 10 → 10 | 13 → 14 | as 1 within 2, **right** |
| 3: the tunnel and the rear floor; the firewall's passenger half; Q 8 | 10 → **17** | 11 → 24 | 6–10 → 7–11: today right, **flipped wrong** |

- **What moved, variant 1 against none:**
  - mended: the three (flipped −14.6 to −7.7), the pickup diesel (−11.4 to −5.5), the V10 (today −8.5 to −3.1), the kei a
    little (−16.3 to −15.0);
  - made deeper: the boxer flipped (−14.7 to −19.0), the hot hatch flipped (−8.8 to −19.3), the roadster flipped (−10.6
    to −13.4), the economy four today (−6.4 to −13.2).
- **Variant 3 is the telling one.** Giving the ways in their own shapes makes the two paths differ more in phase, which
  is what a cabin was hoped to do. It doubles the deep bands under the flip (10 to 17) rather than spreading them.
- **What this means for the owner:** the flip's cost at the Driver is not a cabin's to carry. The cabin card (d), the
  airborne modes, stands or falls on its own, as a cabin's sound. It is no mend for the sign, and it should not be
  written as one. Whether the flip lands is the owner's choice of the physics' sign against today's sound at the seat;
  the cabin does not decide it.
- **What was not tried:** a cabin with loss spread in frequency (the seats and trim, frequency-dependent rather than one
  Q); sources entering at more than two places; the wind and the glass. None of these changes the argument above: a
  linear path between two coherent sources.
- **The probe:** `docs/handoffs/probes/l-cabin-modes/`. It holds `scene.diff.txt` (the cabin, under `#if LCAB`, over N1's
  switch), `gen.py.txt` (the modes and couplings), `mk.py.txt` and `one.sh.txt` (the renders, level −24) and `cmp.py.txt`
  (the count). The driver is N1's `drive.py` with the cabin's number added. 792 renders, in `out/` (not committed).
- **A fault of mine on the way:** the three variants' first run died at 07:46 with the container, and I read it at 09:22
  as slow without looking at the process. It was restarted at 10:54.

## Sources

- COMSOL, car cabin acoustics model: https://doc.comsol.com/6.1/doc/com.comsol.help.models.aco.car_cabin_acoustics/models.aco.car_cabin_acoustics.pdf
- Whear 1994, thesis, Oxford Brookes: https://radar.brookes.ac.uk/radar/file/128fcc46-56e5-4728-b73b-6bb3c3bd15f3/1/whear1994investigationRADAR.pdf
- Modal distribution and crossover in cabin-sized enclosures, Archives of Acoustics: https://acoustics.ippt.pan.pl/index.php/aa/article/view/4290
