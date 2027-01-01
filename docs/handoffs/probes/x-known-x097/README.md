# X-097's ground: the judge's 40 copies at seven shift timings (d872f13f)

X's measure of 31 Dec, 14:03 to 14:15 by `date -u`, on the gate's `sim` d872f13f (WN's tree with D's
`d-clutch-closing-v3` vehicle.fm). The row is boost.model+fuel.model+car.model / turbo-six-mild / pull, and the event
is the lift. Pushed at VER-S's ask (15:09:48): the click turns on within milliseconds, so the offsets are given in full.

- **The offsets are exact.** Each file is named for the string passed as `TEE_X_PHASE`, read with `atof` and given to
  `scenario()`'s `shiftPhase`, which moves every upshift after the pull-away by that many seconds. For example,
  +0.17931 is not +0.179. They are seven of D's 144 timings (steps of 4.2 ms, `probes/d-lift-timings.txt`): its
  loudest, and the script's own (0).
- **The lines:** `XL | copy | dT | lift <figure> of <bound> | at <time> | step <dB> | phase <offset>`. The figure is
  the copy's worst lift window over its bound (2.4772 in excess, the reference's per-event bound). The copies are the
  judge's own 40: kBoundNudges, then the 35 temperatures of playTo, family 0. The `reference` line is the kept
  reference's 80 copies.

| offset (s) | copies | median of the bound | median in excess | copies over |
|---|---|---|---|---|
| -0.27522 | 40 | 1.127 | 2.792 | 31 of 40 |
| -0.25854 | 40 | 1.141 | 2.825 | 29 of 40 |
| -0.12510 | 40 | 1.102 | 2.731 | 28 of 40 |
| 0.00000 | 40 | 1.179 | 2.920 | 30 of 40 |
| 0.07923 | 40 | 1.220 | 3.021 | 34 of 40 |
| 0.09591 | 40 | 1.258 | 3.117 | 37 of 40 |
| 0.17931 | 40 | 1.248 | 3.092 | 32 of 40 |

The record's ceiling, 3.382, is the highest median (3.117, at +0.09591) with a median of 40's 8.5 %. Its median, 2.920,
is the script's own timing; IE-C (15:04) and VER-S (15:09) read the same to the digit.
