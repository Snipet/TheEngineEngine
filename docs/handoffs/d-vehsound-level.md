# d-vehsound-level: the vehicle's own noises hold their level (card D, 24 Dec)

`docs/handoffs/patches/d-vehsound-level.patch`: one commit, tests only (`tests/sim/sound/VehLevelTest.cpp`, new). It
answers M's finding (`m-rate-strikes.md`, "The vehicle noise's level"): nothing held VehSound's level, and the
rumble, the squeal and the wind 3 dB up moved no test.

**Base:** the guard stack (e97ac65b + s1-guard-bounds + p-guard-bounds-bake), then m-rate-strikes, m-rate-strikes-cases
and m-rate-noise (a4599a10), in that order. It uses m-rate-noise's rig channels 23 to 25, so it lands after it.

**The case.** Each noise alone, at 96 kHz, as a mean square in dB, against a figure from the module's own filters
(white noise of variance 1/3 through each transfer function to the Nyquist frequency, times the module's gain), within
0.5 dB. At 96 kHz the rate's scale is exactly 1, so the figures hold with or without m-rate-noise's mend.

| noise | expected (dB) | measured (dB) | 3 dB up (dB) |
|---|---|---|---|
| the rumble at 30 m/s, over 2 s | -21.84 | -21.844 | -18.845 |
| the squeal at sq 0.5, over 4 s | -5.32 | -5.217 | -2.218 |
| the wind at 50 m/s, over 2 s | -26.07 | -26.101 | -23.101 |

The "3 dB up" column is red: nScale times 1.4125 in sim/vehicle/sound.fm, reverted at once (`git status` clean on
sim/). The squeal's +0.10 is inside its scatter: about 0.21 dB over 4 s of a 105 Hz band.

**Checks** (24 Dec, 13:05-13:09 UTC, dev RelWithDebInfo): tee-tests-sound built with 0 warnings; the case green; lint exit 0
(732 sources). Not run: the whole sound tier over the patch. It adds one case and touches nothing else, but that is
the window's to run.
