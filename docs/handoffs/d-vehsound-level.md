# d-vehsound-level: the vehicle's own noises hold their level (card D, 24 Dec)

`docs/handoffs/patches/d-vehsound-level.patch`: one commit, tests only (`tests/sim/sound/VehLevelTest.cpp`, new),
sha256 954abc0482c863eb… (commit 04b8e86; the refile of 14:05, which replaces 9a3bf263). It answers M's probe (`m-rate-strikes.md`, "The vehicle noise's level"): VehSound's rumble,
squeal and wind 3 dB up at both rates moved no test and no census hash. It is the lead's case of 13:08.

**Base:** the guard stack (e97ac65b + s1-guard-bounds + p-guard-bounds-bake), then m-rate-strikes,
m-rate-strikes-cases and m-rate-noise (a4599a10), applied with `git am` in that order. It uses m-rate-noise's rig
channels 23 to 25, so it lands with M's stack, after it.

**The case.**
- Each noise alone from the rig, which is VehSound's own signal before any listener, at 96 kHz.
- Measured in dB(A) by the power below 20 kHz (M's measure; IEC 61672 A-weighting, 0 dB at 1 kHz).
- At the cruise M and VER-G measured: first.json in D at 0.35 pedal, 47 m/s, asphalt. VehSound's output depends only on
  the speed, the surface and the squeal, so the rig at 47 m/s gives the car's own module output. The squeal is silent at
  a steady cruise, so it runs on the rig's slide at 0.5.
- The figure for each: white noise of variance 1/3 through the module's own filters, weighted, to 20 kHz, times its gain.
- Each bound is drawn from the line's own scatter (bandwidth × seconds, with fixed seeds).
- At 96 kHz the rate's scale is exactly 1, so the figure is the mended one at both rates.

| noise | expected dB(A) | bound | measured | with M's probe (3 dB up) |
|---|---|---|---|---|
| the rumble at 47 m/s, over 2 s | -15.44 | 0.25 | -15.51 | -12.51 (red) |
| the squeal at 0.5, over 4 s | -5.42 | 0.4 | -5.32 | -2.32 (red) |
| the wind past the car at 47 m/s, over 2 s | -28.42 | 0.15 | -28.47 | -25.47 (red) |

The probe was nScale × 1.4125 in `sim/vehicle/sound.fm`, reverted at once (`git status` clean on sim/).

**The tier's line** (24 Dec, 13:11:22 to 13:11:56 UTC, dev RelWithDebInfo, this patch over the base above):
- `ctest -R '^sound\.' -LE nightly`: **31 of 31**;
- tee-tests-sound built with 0 warnings;
- lint exit 0.

**The refile (14:05): three more noises and the car's sum** (VER-G's low, the lead's ruling):

| noise | expected dB(A) | bound | measured |
|---|---|---|---|
| the truck's air: the dryer's PURGE, one burst at 1, its first second | -20.91 | 0.4 | -21.01 |
| the range box's grind at 40 Hz | -25.85 | 0.15 | -25.90 |
| the listener's wind (Scene) at windK 1 | -16.57 | 0.4 | -16.61 |

- The figures come from each source's own filters. The air's is a one-pole high-pass at 0.9 a sample under the purge's
  0.25 s decay, whose mean square over the second is 0.125. The grind's is white noise under the clash train, mean
  square 0.15 / 5 × 1/3 = 0.01. The scene's is its TPT one-poles, high-pass 250 Hz and low-pass 2500.
- Each bound is about 3 times M's scatter (0.13, 0.05, 0.13).
- **The truck's air line reads the purge, not a steady hiss.** M's coming purge mend moves its figure, with its reason
  (told 14:06).
- A second case: VehSound's own sum (the rig's new channel 30, what tick returns) equals the rumble, the squeal and the
  wind sample for sample, 2.3e-7 at worst. The rig gains one field and channel 30 (`tests/sim/sound/rig.fm`).
- Red, each break alone and reverted: the truck's air, the grind and the listener's wind each 3 dB up (one line red
  each), and the car's wind left out of the sum.
- **The refile's whole default tier** (built 14:05:38 with 0 warnings; `ctest -LE nightly -j4`, 14:05:38 to
  14:54:37 UTC, commit 04b8e86): **1056 of 1057**. The one red is `host.sim.bakes`, the same 5 stale-key cases at
  EngineTest.cpp:1422.

**The first filing's whole default tier line** (24 Dec, built 13:13:44 to 13:21:39 UTC with 0 warnings, then `ctest -LE nightly -j4`,
13:21:39 to 14:02:14 UTC, dev RelWithDebInfo, this patch's commit over the base above): **1055 of 1056**.
- The one red is `host.sim.bakes`: 5 of its 19 cases, all at `tests/host/EngineTest.cpp:1422`
  (`knockLimitCurrent`: the shipped table "baked on this program").
- That is the stale keys, because M's stack changes files under `sim/`. M reported the same 5 for its own patch.
- It goes green with the window's bake. Nothing in this patch touches it.

(This page replaces the patch first filed at 13:09, sha256 d5d7cf84: unweighted mean square at 30 and 50 m/s within a
flat 0.5 dB. The lead asked for dB(A) at the cruise, with bounds from each line's scatter.)
