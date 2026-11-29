# The archetypes' levels at their defaults, before and after X-065 (choice B and the look-ahead), 29 Nov

Package L's table for the lead's restatement of the validation's level checks (29 Nov). Text only; the renders are not
kept.

- **How:** tee-render of the validation's own scenarios, `validation/scenarios/p-free-rev.json` and `p-idle-warm.json`,
  at each archetype's defaults (Places, the Tailpipe camera), 48 kHz.
- **Trees:** main's sim (tree 22314cde) and the X-065 window's (8f52a89a: the Tailpipe camera's staging x 0.28183815,
  the look-ahead limiter).
- **Free-rev peak:** the largest sample over the whole free rev.
- **Idle:** the rms of both channels over 8 to 14 s, in dB of full scale.
- **Limiter:** `tel.sound.limiter` from 5 to 9 s (the pedal floored): the median, the mean and the deepest, in dB.
- **Cross-check:** tee-validate on rotary-twin-13, main: peak 0.581 and idle -31.26 dB, against 0.585 and -31.3 here.

| archetype | free-rev peak, main | after | idle dB, main | after | limiter median / mean / deepest, main | after |
|---|---|---|---|---|---|---|
| air-cooled-flat-six-36 | 0.708 | 0.517 | -21.0 | -32.0 | -7.2 / -5.3 / -8.4 | 0.0 / 0.0 / 0.0 |
| big-block-74-pushrod-v8 | 0.708 | 0.698 | -18.2 | -29.2 | -10.2 / -7.9 / -11.4 | -0.0 / -0.1 / -0.4 |
| big-bore-70-pushrod-v8 | 0.723 | 0.719 | -14.2 | -24.5 | -24.2 / -21.0 / -26.3 | -13.2 / -10.9 / -15.3 |
| boxer-four-turbo-unequal | 0.617 | 0.174 | -24.1 | -35.1 | 0.0 / 0.0 / 0.0 | 0.0 / 0.0 / 0.0 |
| diesel-20-common-rail | 0.381 | 0.107 | -32.5 | -43.5 | 0.0 / 0.0 / 0.0 | 0.0 / 0.0 / 0.0 |
| economy-four-15 | 0.706 | 0.288 | -26.2 | -37.2 | -1.4 / -1.2 / -3.3 | 0.0 / 0.0 / 0.0 |
| flat-plane-v8-39-twin-turbo | 0.709 | 0.701 | -16.3 | -27.3 | -10.3 / -9.6 / -15.1 | -0.5 / -1.5 / -4.1 |
| flat-plane-v8-45 | 0.719 | 0.705 | -14.0 | -25.0 | -26.8 / -22.2 / -27.8 | -15.8 / -12.3 / -16.8 |
| four-cam-v8-50 | 0.706 | 0.701 | -20.8 | -31.8 | -10.1 / -8.4 / -12.6 | -0.2 / -0.4 / -1.6 |
| hot-hatch-16-16v | 0.707 | 0.332 | -24.9 | -35.9 | -2.9 / -2.1 / -4.5 | 0.0 / 0.0 / 0.0 |
| inline-five-turbo-rally | 0.734 | 0.701 | -19.7 | -30.7 | -24.9 / -18.2 / -32.1 | -13.9 / -9.8 / -21.1 |
| kei-660-triple-turbo | 0.427 | 0.120 | -33.8 | -44.8 | 0.0 / 0.0 / 0.0 | 0.0 / 0.0 / 0.0 |
| pickup-diesel-67-inline-six | 0.408 | 0.115 | -31.6 | -42.6 | 0.0 / 0.0 / 0.0 | 0.0 / 0.0 / 0.0 |
| pushrod-v6-38 | 0.706 | 0.541 | -22.4 | -33.4 | -8.3 / -5.6 / -8.8 | 0.0 / 0.0 / 0.0 |
| rotary-twin-13 | 0.585 | 0.165 | -31.3 | -42.3 | 0.0 / 0.0 / 0.0 | 0.0 / 0.0 / 0.0 |
| rotary-twin-na-side-port | 0.737 | 0.710 | -19.7 | -30.7 | -17.8 / -14.8 / -20.0 | -6.8 / -5.7 / -9.0 |
| small-block-57-carb | 0.712 | 0.415 | -25.3 | -36.3 | -5.5 / -4.1 / -6.5 | 0.0 / 0.0 / 0.0 |
| straight-six-32-high-rev | 0.734 | 0.707 | -18.6 | -29.6 | -20.8 / -17.7 / -21.5 | -10.0 / -7.9 / -10.5 |
| straight-six-twin-turbo-30 | 0.697 | 0.197 | -24.9 | -35.9 | 0.0 / 0.0 / 0.0 | 0.0 / 0.0 / 0.0 |
| supercharged-v8-62 | 0.715 | 0.702 | -19.2 | -30.2 | -11.9 / -9.5 / -13.1 | -1.0 / -1.0 / -2.1 |
| three-cylinder-10-turbo | 0.322 | 0.091 | -29.4 | -40.4 | 0.0 / 0.0 / 0.0 | 0.0 / 0.0 / 0.0 |
| tractor-15-inline-six | 0.751 | 0.686 | -33.2 | -44.2 | -0.0 / -0.0 / -0.0 | -0.0 / -0.0 / -0.0 |
| turbo-four-20-gdi | 0.528 | 0.149 | -25.8 | -36.8 | 0.0 / 0.0 / 0.0 | 0.0 / 0.0 / 0.0 |
| twin-cam-roadster-18 | 0.705 | 0.318 | -24.5 | -35.5 | -3.4 / -2.2 / -4.1 | 0.0 / 0.0 / 0.0 |
| twin-turbo-hot-vee-v8-40 | 0.708 | 0.351 | -24.1 | -35.1 | 0.0 / -0.9 / -5.0 | 0.0 / 0.0 / 0.0 |
| two-stage-cam-20 | 0.753 | 0.710 | -21.1 | -32.1 | -18.2 / -14.7 / -19.5 | -7.2 / -5.1 / -8.5 |
| v10-52 | 0.706 | 0.701 | -17.6 | -28.6 | -12.0 / -9.0 / -12.8 | -1.0 / -0.9 / -1.8 |
| v12-65 | 0.743 | 0.706 | -11.0 | -22.0 | -26.3 / -22.2 / -27.8 | -15.3 / -12.4 / -16.8 |
| v6-35-na | 0.709 | 0.605 | -21.8 | -32.8 | -6.8 / -5.8 / -9.8 | 0.0 / 0.0 / 0.0 |
| v6-35-twin-turbo-pickup | 0.701 | 0.212 | -23.4 | -34.4 | -0.0 / -0.1 / -0.7 | 0.0 / 0.0 / 0.0 |
| vr6-28 | 0.704 | 0.376 | -24.3 | -35.3 | -3.8 / -2.8 / -5.6 | 0.0 / 0.0 / 0.0 |

- **Deeper than -6 dB (median) after B:** 7 archetypes: big-bore-70-pushrod-v8, flat-plane-v8-45, inline-five-turbo-rally, rotary-twin-na-side-port, straight-six-32-high-rev, two-stage-cam-20, v12-65. A figure, not a check.
- **The quietest after B:** free-rev peak 0.091 (three-cylinder-10-turbo); idle -44.8 dB (kei-660-triple-turbo).
  The validation's floors are set about 1 dB under these: 0.08 and -46 dB.
- **first.json** is turbo-four-20-gdi.

## first.json at every camera, after B (main differs only at camera 0)

| camera | free-rev peak | idle dB | limiter median |
|---|---|---|---|
| 0 Tailpipe | 0.149 | -36.8 | 0.0 |
| 1 Rear | 0.159 | -37.9 | 0.0 |
| 2 Side | 0.152 | -38.7 | 0.0 |
| 3 Engine bay | 0.201 | -47.7 | 0.0 |
| 4 Driver | 0.118 | -42.5 | 0.0 |
| 5 Trackside | 0.113 | -43.1 | 0.0 |
| 6 Chase | 0.133 | -39.8 | 0.0 |
| 7 Free (its default position) | 0.133 | -42.5 | 0.0 |

On main, first.json at the Tailpipe camera peaked at 0.528 with its idle at -25.8 dB, 10 to 11 dB over every other camera.
Under B it sits with them.
