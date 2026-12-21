# m-di-fuelcut.patch on the 11 builds it moves: old against new in one binary (M, 21 Dec)

The lead's questions of 21 Dec 18:02 on d4446bfe (the DI fuel-cut, in the integrator's stack). Nothing under sim/ is
pushed; the patch is applied only to a scratch copy of sim/ (c6fe4e15's), rendered with the same tee-render against
the tree before (`--sim simold`) and after (`--sim simnew`).

**(1) The eleven, and why each.** Exactly the builds in content/ with `spec.voices.model` Voices and
`spec.voices.injection` Direct, none a diesel (the change touches only package M's gasoline direct-injection tick):
first.json and the archetypes flat-plane-v8-39-twin-turbo, flat-plane-v8-45, four-cam-v8-50,
straight-six-twin-turbo-30, three-cylinder-10-turbo, turbo-four-20-gdi, twin-turbo-hot-vee-v8-40, v10-52, v12-65,
v6-35-twin-turbo-pickup. Each states `"voices": {"model": "Voices", "injection": "Direct", ...}`. My statement of
10 Dec ("nothing at the default") was right about `voices.model` 0 and wrong in its scope: I nulled the 17 top-level
builds and not the archetypes, ten of which state the voices.

**(2) What moves, and by how much.** p-free-rev warm (idle, full pedal to the limiter 5 to 9 s, the lift), the auto
level off (`sound.autoLevel` 0: true levels), the default camera and Side; p-full-load-3000 (the dyno) at the default
camera. "Removed vs mix": the rms of old less new against the old mix's, in the window. "4.5 / 8.2 kHz": the whole
mix's band, new against old (the tick's rings).

- **Speed and torque: identical in every render** (largest difference 0, both scenarios, all 11, both cameras).
- **Idle (3 to 4.5 s): identical to the bit** in all 11.
- **Full load (p-full-load-3000):** not identical to the bit, and no level moves. The dyno pulls the engine to 3000
  rpm with the throttle shut from 0.53 to 2 s (a fuel cut, flag 8), so the tick stops there as intended (76 to 102 dB
  under the mix at the default camera); after it, the closing tick's jitter draws from the fuel voice's own noise
  stream fewer times, so every later tick is the same tick with another of its ±15 % jitters: 8 to 10 s at full load,
  the difference is 90 to 122 dB under the mix and the mix's level changes by under 0.001 dB.
- **The limiter (6.5 to 8.5 s):** the limiter's cut cycles silence the tick (no flag 8 there: the limiter's per-cycle
  cut): the change 66 to 112 dB under the mix at the default camera, 39 to 77 dB at Side, the 4.5 kHz band 0.0 to
  -0.6 dB.
- **The overrun (9.5 to 11.5 s, flag 8 held throughout):** the tick stops. Default camera: the change 71 to 108 dB
  under the mix (median 84), no band moves by 0.1 dB. Side: the 4.5 kHz band falls on 9 of 11.

Side, the overrun, the 4.5 kHz band (new against old), largest five and median:

| Build | 4.5 kHz | 8.2 kHz | Removed vs mix |
|---|---|---|---|
| v6-35-twin-turbo-pickup | -7.1 dB | -3.4 dB | -53.2 dB |
| straight-six-twin-turbo-30 | -6.6 | -3.4 | -51.6 |
| twin-turbo-hot-vee-v8-40 | -5.9 | -2.6 | -52.9 |
| three-cylinder-10-turbo | -4.5 | -3.2 | -39.3 |
| first.json, turbo-four-20-gdi (the same figures) | -4.2 | -2.7 | -44.6 |
| **median of the 11** | **-4.2** | | **-52.9** |

v12-65 and flat-plane-v8-45 move by 0.0 there (their tick is 70 to 77 dB under the mix even at Side). Nothing changes
kind: no new sound, no level of the mix moves by 0.01 dB in any window at either camera; a sound stops where the fuel
does.

**What a person would hear:** at the app's opening camera, nothing. Standing beside the car (Side), on the lift and
on the limiter's cut the injectors' fast ticking stops, as on a real direct-injection engine; at idle and under load
it is as it was. On 9 of the 11 the overrun's 4.5 kHz band is 2 to 7 dB lower at Side.

**(3) P's baked tables.** None holds a value that moves. The bake's tables (cam, knock, calibration:
`host/src/Bake.cpp`) come from the engine's torque and the predictor, and read no sound; torque and speed are
identical in every render above. The bake's keys hash sim/, so they move regardless; what P compares sees the same
numbers.

## The tables in full

### camera default, auto level off (true levels), p-free-rev warm
| Build | speed, torque max diff | idle | limiter (cut share) | limiter: removed vs mix, mix change, 4.5 kHz | overrun (cut share) | overrun: removed vs mix, mix change, 4.5 kHz, 8.2 kHz |
|---|---|---|---|---|---|---|
| first | 0, 0 | identical | 0.00 | -70.8 dB, +0.00 dB, -0.0 dB | 1.00 | -76.6 dB, +0.00 dB, +0.0, -0.0 dB |
| flat-plane-v8-39-twin-turbo | 0, 0 | identical | 0.00 | -82.5 dB, -0.00 dB, -0.0 dB | 1.00 | -91.0 dB, -0.00 dB, +0.0, -0.0 dB |
| flat-plane-v8-45 | 0, 0 | identical | 0.00 | -100.0 dB, -0.00 dB, +0.0 dB | 1.00 | -97.4 dB, -0.00 dB, -0.0, -0.0 dB |
| four-cam-v8-50 | 0, 0 | identical | 0.00 | -92.3 dB, -0.00 dB, -0.0 dB | 1.00 | -91.6 dB, +0.00 dB, +0.0, +0.0 dB |
| straight-six-twin-turbo-30 | 0, 0 | identical | 0.00 | -73.5 dB, -0.00 dB, +0.0 dB | 1.00 | -82.7 dB, -0.00 dB, +0.0, -0.0 dB |
| three-cylinder-10-turbo | 0, 0 | identical | 0.00 | -66.1 dB, +0.00 dB, -0.0 dB | 1.00 | -70.9 dB, +0.00 dB, +0.0, -0.0 dB |
| turbo-four-20-gdi | 0, 0 | identical | 0.00 | -70.8 dB, +0.00 dB, -0.0 dB | 1.00 | -76.6 dB, +0.00 dB, +0.0, -0.0 dB |
| twin-turbo-hot-vee-v8-40 | 0, 0 | identical | 0.00 | -75.4 dB, +0.00 dB, +0.0 dB | 1.00 | -83.7 dB, -0.00 dB, +0.0, -0.0 dB |
| v10-52 | 0, 0 | identical | 0.00 | -84.0 dB, -0.00 dB, +0.0 dB | 1.00 | -77.5 dB, -0.00 dB, -0.0, +0.0 dB |
| v12-65 | 0, 0 | identical | 0.00 | -111.8 dB, -0.00 dB, -0.0 dB | 1.00 | -107.7 dB, +0.00 dB, -0.0, -0.0 dB |
| v6-35-twin-turbo-pickup | 0, 0 | identical | 0.00 | -75.5 dB, +0.00 dB, +0.0 dB | 1.00 | -84.2 dB, -0.00 dB, -0.0, +0.0 dB |

### camera Side, auto level off (true levels), p-free-rev warm
| Build | speed, torque max diff | idle | limiter (cut share) | limiter: removed vs mix, mix change, 4.5 kHz | overrun (cut share) | overrun: removed vs mix, mix change, 4.5 kHz, 8.2 kHz |
|---|---|---|---|---|---|---|
| first | 0, 0 | identical | 0.00 | -38.6 dB, -0.00 dB, -0.1 dB | 1.00 | -44.6 dB, -0.00 dB, -4.2, -2.7 dB |
| flat-plane-v8-39-twin-turbo | 0, 0 | identical | 0.00 | -51.9 dB, +0.00 dB, -0.0 dB | 1.00 | -65.9 dB, +0.00 dB, -0.4, -0.3 dB |
| flat-plane-v8-45 | 0, 0 | identical | 0.00 | -67.0 dB, -0.00 dB, -0.0 dB | 1.00 | -69.6 dB, -0.00 dB, +0.0, -0.0 dB |
| four-cam-v8-50 | 0, 0 | identical | 0.00 | -59.3 dB, -0.00 dB, -0.4 dB | 1.00 | -58.7 dB, -0.00 dB, -2.4, -0.5 dB |
| straight-six-twin-turbo-30 | 0, 0 | identical | 0.00 | -41.8 dB, -0.00 dB, -0.4 dB | 1.00 | -51.6 dB, -0.00 dB, -6.6, -3.4 dB |
| three-cylinder-10-turbo | 0, 0 | identical | 0.00 | -41.0 dB, -0.00 dB, -0.1 dB | 1.00 | -39.3 dB, -0.00 dB, -4.5, -3.2 dB |
| turbo-four-20-gdi | 0, 0 | identical | 0.00 | -38.6 dB, -0.00 dB, -0.1 dB | 1.00 | -44.6 dB, -0.00 dB, -4.2, -2.7 dB |
| twin-turbo-hot-vee-v8-40 | 0, 0 | identical | 0.00 | -42.7 dB, -0.00 dB, -0.6 dB | 1.00 | -52.9 dB, -0.00 dB, -5.9, -2.6 dB |
| v10-52 | 0, 0 | identical | 0.00 | -54.6 dB, +0.00 dB, +0.0 dB | 1.00 | -48.3 dB, +0.00 dB, -2.9, -3.8 dB |
| v12-65 | 0, 0 | identical | 0.00 | -77.4 dB, +0.00 dB, -0.0 dB | 1.00 | -76.7 dB, +0.00 dB, -0.0, -0.0 dB |
| v6-35-twin-turbo-pickup | 0, 0 | identical | 0.00 | -43.8 dB, -0.00 dB, -0.1 dB | 1.00 | -53.2 dB, -0.00 dB, -7.1, -3.4 dB |

full load 3000 (p-full-load-3000), default camera, identical to the bit: False ['first', 'flat-plane-v8-39-twin-turbo', 'flat-plane-v8-45', 'four-cam-v8-50', 'straight-six-twin-turbo-30', 'three-cylinder-10-turbo', 'turbo-four-20-gdi', 'twin-turbo-hot-vee-v8-40', 'v10-52', 'v12-65', 'v6-35-twin-turbo-pickup']
