# The pickup's idle on its surge line: read and a proposed mend (N2, 22 Dec; reads only, nothing under sim/)

The lead's ask, 19:06 UTC, on G's finding (docs/handoffs/item17-pair-8ea7ca74.md §10.2). The base is sim 9be9960e,
the branch's tip. Every figure below is `tee-validate` on scenario p-idle-warm, 8-14 s, with scratch validation
targets (scratchpad, not filed). Each statement is marked measured, suspected or recalled.

## 1. Reproduced (measured)

pickup-diesel-67-inline-six, as built: **−42.66 dB, surge flag 0.2167**, exactly G's.

The build's stated air pressure, nudged in a scratch copy of content:

| air | level dB | flag | compressor flow min / mean / max, kg/s | ratio max | shaft rad/s | boost |
|---|---|---|---|---|---|---|
| −20 Pa | −42.67 | 0.211 | −0.0086 / 0.0435 / 0.1021 | 1.102 | 2427 | 9.19 kPa |
| −5 Pa | **−53.07** | **0** | 0.0396 / 0.0433 / 0.0464 | 1.089 | 2281 | 8.51 kPa |
| as built | −42.66 | 0.217 | −0.0089 / 0.0436 / 0.1022 | 1.102 | 2426 | 9.22 kPa |
| +5 Pa | **−53.10** | **0** | 0.0396 / 0.0433 / 0.0463 | 1.089 | 2280 | 8.55 kPa |
| +20 Pa | −42.64 | 0.210 | −0.0087 / 0.0436 / 0.1025 | 1.102 | 2426 | 9.22 kPa |

- **The two states have the same mean flow** (0.0436 against 0.0433 kg/s), so the same operating point.
- What differs is an oscillation of the compressor's flow. In one state it swings from −0.009 to +0.102 kg/s, 2.3
  times its mean and through zero. In the other it is steady within ±7 %.
- The loud state spins the shaft 6 % faster (2426 against 2280 rad/s) and makes 0.7 kPa more boost.

## 2. Why (measured where marked)

1. **The flag is not the map's surge line** (measured, machine.fm:1428). The surge flag is set when the compressor's
   flow is negative, OR when phi is under 0.9 of the knee AND the ratio is over 1.15. At this idle the ratio peaks at
   1.102, so only the first clause fires. The flag counts the oscillation's moments of reverse flow (0.21 of the
   time). It is not a steady operating point past a line.
2. **The sound is the oscillation itself, not a noise keyed on the flag** (read in the code, sim/boost/sound.fm:3-9).
   The compressor inlet's source is a monopole on the rate of change of its volume flow. A flow swinging 0.11 kg/s
   through zero at the firing pulses' rate makes the engine bay and the intake mouth 7 to 13 dB louder (G's table),
   with the exhaust unchanged.
3. **What makes an oscillation possible** (read in the code, compressor.fm:19-23). Every speed line rises from
   shut-off (0.88 of the knee's rise) to the knee: "its slope positive between, which is what makes surge". Below
   flow 0 a Moore-Greitzer reverse branch takes over. At idle the compressor sits far left of its knee (mean phi small,
   ratio 1.09), on that positive slope. That slope with the charge pipes' and cooler's volume is a mild-surge
   oscillator, and the diesel's unthrottled intake pulses drive it.
4. **Why two states, decided by 5 Pa** (suspected, not shown). The same operating point with two amplitudes is the
   mark of a driven nonlinear oscillator with two stable branches: the start lands it on one or the other. G's "one
   held sample during cranking" decides it as the air's 5 Pa does. To show it: the oscillation's frequency against
   the firing rate (37 Hz at this idle) and a ramp in air pressure each way, for hysteresis.
5. **Why diesels and not petrol builds** (suspected, from the table in §3). At idle a petrol build is throttled and its
   blow-off valve stands open (flag bit 16 at idle on every petrol turbo build). The compressor then works into a
   vented volume with the throttle between it and the cylinders. An unthrottled diesel's compressor feeds the
   cylinders directly, so their pulses reach it.
6. **Real engines** (recalled, not sourced on this page; to be cited before any mend):
   - Greitzer's B parameter (1976) sets whether a compression system surges deeply (flow reversal) or only stalls.
     B grows with the rotor's tip speed, and at an idle's few thousand rad/s on a small wheel B is small: no deep
     surge.
   - A light diesel's turbo at warm idle, ratio about 1.05-1.1 and a few tens of grams a second, is not heard surging
     in service.
   - The model has no such dependence: its positive slope is in every speed line whatever the tip speed.
   - So I read the fault as the **model's**, at low tip speed. It is not this build's map (content): the 2.0 CR does
     it too, with a different turbo.

## 3. Which shipped builds (measured, warm idle, 8-14 s)

`boost.flags` is a bit field. Its mean mixes the blow-off's 16 with the surge's 1, so the table reads the compressor's
flow minimum (negative means reverse flow) and its ratio.

| build | level dB | flow min kg/s | ratio max | verdict |
|---|---|---|---|---|
| pickup-diesel-67-inline-six | −42.66 | −0.0089 | 1.102 | oscillates; **bistable** on ±5 Pa (§1) |
| diesel-20-common-rail | −43.52 | −0.0058 | 1.057 | oscillates at **every** air from −20 to +20 Pa (flag 0.34-0.34, level −43.51 to −43.53): always the loud state |
| combo turbo-six (not an archetype) | −26.39 | −0.0013 | 1.004 | reverse flow, small |
| rotary-twin-13 | −42.26 | turbo 0 +0.0065; turbo 1 ±1.7e-10 | 1.001 | **false flag**: its stopped secondary (shaft 0.13 rad/s) flips sign on round-off |
| combo finding x024 (tiny engine) | −65.38 | −7.5e-7 | 1.000 | **false flag**, round-off |
| every other boosted build (40) | | > 0 | ≤ 1.04 (the tractor 1.233, its flow min +0.088) | no reverse flow |

- **The pickup is not alone.** The 2.0 CR has the same oscillation and is never quiet. Its idle level has always been
  the loud state.
- **The margin** each build sits at is not a number the telemetry gives (phi against phiK is not exported). The
  flow's minimum over its mean is the measured proxy here.
- **Cruise was not read:** there is no cruise scenario in content/validation, and none was made for this page.

## 4. The mend proposed (a design; no patch until a window and the lead's word)

1. **The flag:** reverse flow counts only past a floor, `mdot < −1e-3 · mMatch`. That removes the two false flags
   (rotary, x024) and moves no sound. It is telemetry only.
2. **The physics:** the low-speed speed line's positive slope gated on Greitzer's B. Below the critical B (about 0.8
   in the literature as I recall it; to be cited), the line from shut-off to the knee is flat (τ0 = τK). That takes
   away the negative damping, so no oscillation can start where a real compressor cannot surge. Above it, today's
   line exactly.
   - B is computed from what the machine already has: the tip speed, the charge volume (spec.boost.chargeVolume or its
     match) and the inducer's area.
   - The compressor duct's length is the one new number. Judgement, or a few inducer diameters, sourced before
     landing.
   - **What it would move (predicted, not measured):**
     - the pickup's idle settles in the quiet state at every air: about −53.1 dB, flag 0;
     - the 2.0 CR's idle drops by a similar 8-12 dB;
     - full-load cells move under 0.5 % (B is large at load);
     - every petrol build's idle is unchanged (it does not oscillate).
   - **Consequence:** the pickup's guard "the idle is audible" (≥ −46 dB) then FAILS on the quiet state. That guard has
     been passing on the oscillation. It needs re-setting on the quiet idle's level, sourced from what a light diesel
     idles at, by its owner.
3. **The case that holds it:** each diesel at warm idle under −50, −20, −5, 0, +5, +20 and +50 Pa of stated air. The
   compressor's flow minimum is positive in every run, and the idle levels agree within 1 dB. Today it fails: the
   pickup splits −42.7 / −53.1 and the 2.0 CR reverses at every air.

## Not done

- The oscillation's frequency, and hysteresis under a slow air ramp (§2.4).
- A sourced citation for Greitzer's B and its critical value (§2.6).
- Cruise.
- The idle at cold.
