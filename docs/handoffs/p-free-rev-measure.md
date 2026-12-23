# The free-rev level guard read as loudness, and the pickup diesel's idle row explained (P, 22 Dec, 19:16 UTC by `date -u`)

This answers the lead's ruling of 19:06, on G's `item17-pair-8ea7ca74.md` §10.

**The patch:** **docs/handoffs/patches/p-free-rev-measure.patch**, sha256 `9a0588a96260459b156f98aa4ea1477e029a1c8c8e56256ba053177375c19ef2`. Two commits on 9d437fba, under content/validation/ only. VER-S reads it.

| # | Commit | What changes |
|---|---|---|
| 1 | 09070199 | "Sound: a free rev is loud enough" reads the rms over the floored seconds (5 to 9 s), at least **−39.2 dB**, instead of the single largest sample at 0.08. Through the generator: 31 files |
| 2 | 891153e6 (was 3d3fe7a1) | The pickup diesel's "Sound: the idle is audible" keeps its guard (−46 dB) and reads as it falls. Its source says why (`ROW_NOTES` in the generator, this one row): the shipped level was the compressor in reversed flow at idle, an oscillation (§10.2; N2's n2-idle-surge.md), open with the boost model (N2). Reworded at 19:31 on VER-S's low |

- **Where it lives:** the targets in content/validation/archetypes/, through the generator. tee-validate already reads `"audio": "rms"` with `"during"`, as the idle row does, so nothing changes under tools/ or host/.
- **It moves no bake key.** The validation targets are in no key (Bake.h).
- **"Invariant: within full scale" keeps the peak.** That row is the contract's (02-contracts.md §1), not a level guard. All 31 pass it, with 3.0 dB headroom on the stack (my 18:45 report).

## The threshold

- On the shipped simulator (9be9960e, content d294b9bd), the quietest archetype is the diesel 2.0 common rail at −38.17 dB.
- **−39.2 dB is about 1 dB under it**, as L set the peak guard about 1 dB under its quietest on 29 Nov.
- The peak guard had kept almost none of that margin: the diesel 2.0 read 0.0801 against 0.08, about 0.01 dB.
- On the stack, the quietest is still the diesel 2.0, at −38.19 dB: **1.0 dB over the guard.**

## The window chosen

- **5 to 9 s:** the pedal is floored at 5 s (with a 0.15 s ramp) and held on the limiter until 9 s. That is G's window in §10.3.
- 5.5 to 9 s (the ramp left out) reads within 0.46 dB of it on every build (the largest: the unequal boxer, −30.68 against −30.22 dB; VER-S's correction), so the choice is not sensitive.

## Measured: all 31, the shipped simulator and content against the next window's stack baked

The stack baked is the rehearsal's 6fcebfc0: sim 67b78c96, content 1394ce70. Each figure is tee-validate's own row, from the build tree's tools with `--sim`.

| Archetype | rms 5–9 s, shipped | rms 5–9 s, stack baked | move | peak, shipped | peak, stack |
|---|---|---|---|---|---|
| diesel-20-common-rail | -38.17 dB | -38.19 dB | -0.02 | 0.0801 | 0.0625 |
| kei-660-triple-turbo | -36.86 dB | -36.87 dB | -0.01 | 0.1201 | 0.1197 |
| three-cylinder-10-turbo | -36.52 dB | -36.59 dB | -0.07 | 0.0905 | 0.0921 |
| rotary-twin-13 | -35.52 dB | -35.87 dB | -0.35 | 0.1638 | 0.1540 |
| tractor-15-inline-six | -34.17 dB | -34.03 dB | +0.14 | 0.3829 | 0.3829 |
| pickup-diesel-67-inline-six | -33.75 dB | -33.74 dB | +0.01 | 0.1145 | 0.1115 |
| turbo-four-20-gdi | -33.40 dB | -33.40 dB | +0.00 | 0.1482 | 0.1414 |
| straight-six-twin-turbo-30 | -31.28 dB | -31.40 dB | -0.12 | 0.1841 | 0.1760 |
| v6-35-twin-turbo-pickup | -30.29 dB | -30.36 dB | -0.07 | 0.1904 | 0.2752 |
| boxer-four-turbo-unequal | -30.22 dB | -30.26 dB | -0.04 | 0.1737 | 0.1871 |
| twin-turbo-hot-vee-v8-40 | -29.37 dB | -29.29 dB | +0.08 | 0.2856 | 0.2630 |
| economy-four-15 | -28.79 dB | -29.09 dB | -0.30 | 0.2881 | 0.2503 |
| twin-cam-roadster-18 | -27.56 dB | -27.73 dB | -0.17 | 0.3177 | 0.3137 |
| hot-hatch-16-16v | -27.26 dB | -27.41 dB | -0.15 | 0.3315 | 0.3365 |
| vr6-28 | -25.66 dB | -25.65 dB | +0.01 | 0.3764 | 0.3736 |
| air-cooled-flat-six-36 | -23.22 dB | -23.30 dB | -0.08 | 0.4337 | 0.4181 |
| pushrod-v6-38 | -23.08 dB | -23.15 dB | -0.07 | 0.4550 | 0.4545 |
| small-block-57-carb | -23.08 dB | -23.09 dB | -0.01 | 0.4147 | 0.4005 |
| v6-35-na | -22.93 dB | -23.02 dB | -0.09 | 0.5609 | 0.5016 |
| rotary-twin-na-side-port | -22.02 dB | -21.86 dB | +0.16 | 0.7058 | 0.7058 |
| four-cam-v8-50 | -20.37 dB | -20.51 dB | -0.14 | 0.6969 | 0.6613 |
| inline-five-turbo-rally | -20.24 dB | -20.55 dB | -0.31 | 0.7007 | 0.7012 |
| supercharged-v8-62 | -20.02 dB | -19.77 dB | +0.25 | 0.6990 | 0.5882 |
| v10-52 | -19.42 dB | -19.49 dB | -0.07 | 0.6910 | 0.6963 |
| big-block-74-pushrod-v8 | -19.13 dB | -19.13 dB | +0.00 | 0.6023 | 0.6302 |
| two-stage-cam-20 | -18.54 dB | -18.54 dB | +0.00 | 0.7077 | 0.7072 |
| flat-plane-v8-39-twin-turbo | -17.74 dB | -17.83 dB | -0.09 | 0.6996 | 0.6996 |
| flat-plane-v8-45 | -17.64 dB | -17.72 dB | -0.08 | 0.7020 | 0.6998 |
| straight-six-32-high-rev | -17.29 dB | -17.22 dB | +0.07 | 0.7041 | 0.7109 |
| v12-65 | -17.22 dB | -17.09 dB | +0.13 | 0.6989 | 0.6984 |
| big-bore-70-pushrod-v8 | -16.71 dB | -16.58 dB | +0.13 | 0.7124 | 0.6974 |

- **The rms moves at most 0.35 dB on any build:** rotary-twin-13 −0.35, inline-five −0.31, economy-four −0.30.
- The peak it replaces moved −22 % to +45 % on the same runs.
- **The real files were checked with tee-validate** on the two diesels:
  - the diesel 2.0's guard: −38.17 dB pass (shipped) and −38.19 dB pass (stack);
  - the pickup's idle: −42.66 dB pass (shipped) and **−53.07 dB MISS** (stack), with its note.

**VER-S's read (22 Dec 19:23 and 19:33): GO.**
- It moves no bake key and no hash (measured by VER-S).
- With the output gain halved, the new guard catches 7 of the 31, where the old peak guard caught 5.
- **For later:** a floor for each archetype would guard the loud builds too. One −39.2 dB floor for all 31 cannot see a loud engine that loses 6 dB.
