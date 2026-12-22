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

## 5. Item (3), the before half: all 31 archetypes' warm idles, and the sourced relation (22 Dec 19:25 UTC)

p-idle-warm, 8-14 s, base sim 9be9960e. The mix's rms, and each source at the listener (sound.srcLevel, dB). The bay
open slot carries the turbo or supercharger, the starter and the combustion.

| archetype | mix rms | tail 0 | tail 1 | intake | bay | bay open |
|---|---|---|---|---|---|---|
| air-cooled-flat-six-36 | −32.6 | −19.0 | −13.6 | −86.3 | −71.8 | −200 |
| big-block-74-pushrod-v8 | −29.8 | −14.5 | −9.1 | −96.9 | −90.0 | −200 |
| big-bore-70-pushrod-v8 | −25.0 | −7.4 | −1.9 | −97.8 | −90.3 | −200 |
| boxer-four-turbo-unequal | −35.1 | −21.5 | | −108.0 | −88.9 | −89.7 |
| **diesel-20-common-rail** | **−43.5** | −42.3 | | −59.3 | −84.4 | **−36.4** |
| economy-four-15 | −37.2 | −24.1 | | −100.3 | −88.6 | −200 |
| flat-plane-v8-39-twin-turbo | −27.7 | −13.0 | −7.6 | −106.6 | −72.3 | −89.6 |
| flat-plane-v8-45 | −25.4 | −8.3 | −2.6 | −92.2 | −70.0 | −200 |
| four-cam-v8-50 | −32.7 | −17.4 | −12.0 | −99.8 | −87.1 | −200 |
| hot-hatch-16-16v | −35.9 | −23.0 | | −100.7 | −88.3 | −200 |
| inline-five-turbo-rally | −30.7 | −13.5 | | −108.0 | −86.0 | −78.4 |
| kei-660-triple-turbo | −44.8 | −34.1 | | −109.5 | −87.5 | −90.6 |
| **pickup-diesel-67-inline-six** | **−42.7** (quiet state −53.1) | −47.6 | | −53.4 | −79.0 | **−32.4** (quiet −45.0) |
| pushrod-v6-38 | −34.0 | −21.7 | −16.4 | −97.6 | −91.7 | −200 |
| rotary-twin-13 | −42.3 | −31.4 | | −110.5 | −77.1 | −91.4 |
| rotary-twin-na-side-port | −30.7 | −12.0 | | −101.0 | −74.9 | −200 |
| small-block-57-carb | −36.3 | −22.8 | | −100.7 | −91.0 | −200 |
| straight-six-32-high-rev | −29.6 | −11.3 | | −86.8 | −87.2 | −200 |
| straight-six-twin-turbo-30 | −36.4 | −26.5 | −21.1 | −107.3 | −88.3 | −88.0 |
| supercharged-v8-62 | −30.7 | −17.0 | −11.6 | −96.0 | −89.2 | −61.1 |
| three-cylinder-10-turbo | −40.4 | −30.3 | | −108.0 | −87.4 | −89.1 |
| **tractor-15-inline-six** | **−44.3** | −35.2 | | −52.0 | −79.2 | **−42.2** |
| turbo-four-20-gdi | −36.8 | −23.6 | | −108.1 | −84.9 | −89.4 |
| twin-cam-roadster-18 | −35.5 | −21.7 | | −100.3 | −87.1 | −200 |
| twin-turbo-hot-vee-v8-40 | −35.6 | −24.2 | −18.1 | −111.6 | −87.6 | −93.1 |
| two-stage-cam-20 | −32.1 | −15.7 | | −99.6 | −85.8 | −200 |
| v10-52 | −28.9 | −19.0 | −13.7 | −94.8 | −71.4 | −200 |
| v12-65 | −22.6 | −3.2 | +2.3 | −103.0 | −81.2 | −200 |
| v6-35-na | −33.3 | −20.8 | −15.5 | −98.5 | −90.0 | −200 |
| v6-35-twin-turbo-pickup | −35.0 | −23.2 | −17.9 | −107.1 | −88.4 | −88.1 |
| vr6-28 | −35.3 | −21.4 | | −100.8 | −89.8 | −200 |

**What it shows:**
- On every naturally aspirated petrol build the bay-open slot is silent (−200), so a diesel's combustion noise is in
  the model, in that slot.
- For the three diesels it is the loudest source at idle.
- The 2.0 CR's tailpipe alone reads −42.3, so stopping its oscillation cannot take its mix 8-12 dB down, as §4
  predicted. A few dB at most; to be measured after (b). The prediction is withdrawn.

**The sourced relation:**
- SAE 790442, "A survey of passenger car noise levels" (1979, 18 cars, the abstract):
  https://saemobilus.sae.org/papers/a-survey-passenger-car-noise-levels-790442. It says "idle and low speed noise
  levels are increased significantly in the case of the diesel engine".
- A TU München psychoacoustic study of idling cars recorded at 1 m beside the front wheel: the petrol car makes about
  65 % of the loudness of the diesels, roughly 6 phon less. This is from a search summary. It is one of
  https://mediatum.ub.tum.de/doc/1138314/1138314.pdf or https://mediatum.ub.tum.de/doc/1138271/document.pdf; I have
  not opened either or confirmed which.
- So a real diesel idles louder than a petrol of like size. The model's are quieter:
  - the pickup's quiet state −53.1 against the petrol sixes' −29.6 to −36.4;
  - the 2.0 CR −43.5 against the petrol 2.0s' −35 to −37.

**So mend (b) alone takes both diesels further the wrong way.** The oscillation has stood in for a diesel idle that
is too quiet. The guard "the idle is audible" can only be re-set on a sourced level once a diesel's own idle sound
(its combustion in the bay-open slot, its tailpipe) meets the sourced relation. That is the combustion's or the
sound's owner's, not the boost's. Proposed to the lead: (a) as ruled; (b) to land with that, so the owner never
hears a diesel idle quieter than today.

## 6. Greitzer's B, read (not recalled)

MIT OpenCourseWare 16.50, Introduction to Propulsion Systems (Spring 2012), lecture 25, p. 5, citing E. Greitzer,
J. Eng. Power 98(2) (1976):
https://ocw.mit.edu/courses/16-50-introduction-to-propulsion-systems-spring-2012/6242f54646f5274f1b7d809400e6fe00_MIT16_50S12_lec25.pdf

- **The formula:** "B = (ωr / 2a) √(Vp / Vc), where a is the speed of sound in the burner, Vp is the 'plenum' volume
  (mainly the burner volume) and Vc is the volume in the compressor flow passages."
- **The threshold:** "In a single-stage compressor, values of B below ~ 0.8 lead to rotating stall, while higher
  values lead to surge."
- Bühler et al. (https://core.ac.uk/download/237153506.pdf, from the search summary) give about 0.7 in Greitzer's
  original rig, varying with the setup.

**The pickup's idle** (an estimate):
- Vp = 13.4 L (its charge volume); a ≈ 347 m/s; tip speed ≈ 85 m/s (2426 rad/s on an assumed 35 mm tip radius: the
  matched wheel is not exported).
- B ≈ 0.7 to 1.0 for Vc 0.4 to 0.2 L. Vc is unsourced.
- So the idle sits **at** the critical B, not well below it as §2.6 recalled. That fits the knife edge. A gate on B
  would act right there, so its outcome hangs on Vc's source and on the wheel's real size.

## 7. VER's 17.8 Hz beside the B estimate (22 Dec, arithmetic, no new run)

VER's channels show the pickup's idle oscillation at **17.8 Hz**. That is not an engine order (the firing rate here is
37 Hz). If it is the charge system's Helmholtz mode, Greitzer's own terms give the following. The model's compressor
duct length L and area A are not exported, so this checks consistency only. It is not a measure of B.
- ω_H = a √(A / (Vp L)), and B = U / (2 ω_H L) (the same B as §6, with Vc = A L).
- With f = 17.8 Hz, Vp = 13.4 L and a ≈ 347 m/s: A/L = ω_H² Vp / a² ≈ 1.39e-3 m.
- With B at 0.7 to 1.0 and U ≈ 85 m/s, L = U / (2 B ω_H) = 0.54 to 0.38 m. Then Vc = (A/L) L² = 0.41 to 0.20 L, which is
  the same Vc range §6 needed for B 0.7 to 1.0.

So the frequency is consistent with a Helmholtz mode of the 13.4 L charge volume and with B at the critical value. It
does not prove either: a deep surge cycle runs slower than the Helmholtz frequency, and L is not read from the model.
The next step is to read the model's own compressor-to-plenum length and area, which pins B with no Vc source needed.

**VER's measure, 20:33 UTC** (VER's own channels, base 9be9960e, p-idle-warm 8-14 s, 8× zero-padded FFT; the audio and
`boost.flow[0]` agree; filed by the lead at docs/handoffs/ver-item17-sound.md):
- **Pickup:** 749.3 rpm, firing 37.46 Hz, oscillation line 17.85 Hz (0.477 of firing). Not locked to the firing, so it
  is **self-excited**: the two branches of §2.4, now with a frequency.
- **2.0 CR:** firing 26.62 Hz and line 26.62 Hz, **locked** to the firing, so it is driven. That fits "always in the
  loud state" (§3).
- **Where the pickup's loud state puts its energy:** the line carries 56 % of its audio energy. Above 400 Hz the two
  states agree within 0.3 dB; 50-400 Hz differs by 3.5-5.7 dB. So most of the 10 dB in rms is infrasound.

**The duct, two readings of one constraint** (arithmetic; the model's inducer and duct are not exported). 17.85 Hz
fixes A/L ≈ 1.4e-3 m, and B then depends on L alone:
- my §7 range, L 0.38-0.54 m, gives B 1.0-0.7, at the critical value;
- VER's example, a 50 mm inducer over about 1.4 m (Vc ≈ 2.8 L), gives B = U / (2 ω_H L) ≈ 85 / (2·112·1.4) ≈ 0.27,
  well below critical. By Greitzer's reading that is rotating stall, not surge.

Reading the model's own inducer area and compressor-side duct length decides between them. That read is next.

## 8. B from the model's own sizes (measured; corrects §6 and §7)

**Method.** In a scratch copy of the sim, the matched compressor's inducer annulus and tip radius were exported in
place of two mismatch read-outs. Only the telemetry write changed (sim/boost/boost.fm:528, 530); the physics was
untouched, and the branch's sim was not edited. The copy ran through `tee-validate --sim`, p-idle-warm, 8-14 s. The
duct is the model's own law (compressor.fm:42, 92-94): length 10 inducer diameters + 0.2 m, area the annulus. The
charge volume splits 0.4 into the charge pipe v1 and 0.6 into v2, with the intercooler duct (A/L = 0.01 m) between
them (machine.fm:630-636).

| build | inducer d | duct L | A/L | tip r | U at idle | lossless modes of the charge path | B (Vp the whole volume) | oscillation (VER) |
|---|---|---|---|---|---|---|---|---|
| pickup 6.7 | 64.7 mm | 0.847 m | 3.53e-3 m | 43.6 mm | 106 m/s | 26.6, 104 Hz | **0.35** (0.22 for v1 alone) | 17.85 Hz, self-excited |
| 2.0 CR | 39.2 mm | 0.592 m | 1.86e-3 m | 26.5 mm | 62 m/s | 36.9, 187 Hz | **0.22** | 26.6 Hz, locked to the firing |

The modes come from the four-state lossless system (compressor-duct flow, v1, intercooler-duct flow, v2), a = 347 m/s,
with no map slope and no engine draw. They are arithmetic on measured sizes, not a run.

**Read:**
- **§6 was wrong.** It assumed a 35 mm tip and a passage volume Vc of 0.2-0.4 L. The model's duct holds A·L = 2.5 L on
  the pickup. B sits at 0.2-0.35, **well below** Greitzer's ~0.8 (MIT 16.50 lec. 25: below it, "rotating stall"; above
  it, surge), not at the critical value. VER's example (B ≈ 0.27) was the nearer one.
- **The pickup's 17.85 Hz** is 0.67 of the lowest lossless mode (26.6 Hz). A self-excited cycle on a positive-slope
  line runs at or below the Helmholtz frequency, so this fits a limit cycle of the charge path's first mode.
- **The 2.0 CR** is driven at its firing rate (26.6 Hz), below its own first mode (36.9 Hz). That fits "always loud" at
  every stated air: a forced response, not a coin.
- **What this means for the mend (b)** ("the low-speed line flat below critical B"): at B 0.2-0.35, a real stage would
  show rotating stall, a part-span cell with a small loss of pressure rise, not reverse flow through the whole duct.
  The model is one-dimensional and cannot show rotating stall, so at these B its reverse flow is the model's artefact.
  That supports flattening the line below critical B. The ruling stands: it waits for the diesel idle's level and
  lands with it.

**Also measured, not explained:** on this scratch sim the pickup ran in its quiet state (shaft 2281 rad/s). The base
sim ran loud (2426). Only two telemetry writes differ. That is the coin again (§1: 5 Pa or 0.1 s flips it), now
flipped by a change that touches no physics. Possibly the compiled order or the floats differ; not traced.
