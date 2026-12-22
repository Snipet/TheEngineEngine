# Item 17's pair and the sound guards: VER's independent measure (22 Dec)

*Filed by the lead from VER's message of 19:52 UTC, 22 Dec: VER's session pushes nothing. The text is VER's as
received, but for this note, which stands where its "Proposed path" line stood, and the interim in §6's last row,
which is from VER's message of 20:24. §6's last row is VER's to send when its run ends.*

**Author:** VER, the verifier. **Asked by:** the lead, 18:41 UTC: the pickup's idle and the 2.0 CR's free-rev guard flip "by the pair alone".

**Where it ran:** a Linux container, 4 cores.

**What was measured:**
- **Base:** c26b7a3, sim tree 9be9960e.
- **Pair:** `item17-pair-stack-ec89855c.patch`, sha256 76b93442…, its seven commits applied by `git am` → sim 4e98a1f8.
- **Passes:** the pair with the default of `spec.exhaust.valveSolve` set to 0 (Passes) in a frozen copy of its sim. It is one line, sim/spec/exhaust.fm:159.

**How:** each sim was frozen with `git archive`. One `tee-validate`/`tee-render`/`tee-tests-core` build served all three (the pair changes no host code), with `--sim <dir>` or `TEE_CORE_SIM=<dir>`.

**My figures were taken before I read G's messages.** G's reached this session at 19:24 UTC, after the key-release table below was measured.

**Marks:** MEASURED, READ (in the code) or JUDGEMENT.

## 1. Reproduced (MEASURED)

`tee-validate --sim <dir> content/validation/archetypes/<build>.json`, as filed:

| guard | base | pair |
|---|---|---|
| pickup-diesel-67-inline-six, "Sound: the idle is audible" (rms 8-14 s, ≥ −46 dB) | −42.66 pass | −53.07 MISS |
| diesel-20-common-rail, "Sound: a free rev is loud enough" (peak, ≥ 0.08) | 0.08014 pass | 0.06247 MISS |

To the digit, the lead's figures.

## 2. The coin: the key's release moved by 0.1 s (MEASURED)

**How:**
- A copy of content/ made with `cp -rs` (symlinks).
- In each copy, only `p-idle-warm.json` and `p-free-rev.json` were replaced, with their third event (the key let go to "on", 2.0 s as filed) moved to 1.9, 2.1 or 2.2 s.
- Each run was `tee-validate --simulator --content <copy> --sim <dir> <copy>/validation/archetypes/<build>.json`.

| build, guard | release | base | pair |
|---|---|---|---|
| pickup 6.7, idle rms | 1.9 s | **−53.07 MISS** | −42.66 pass |
| | 2.0 s (filed) | −42.66 pass | **−53.07 MISS** |
| | 2.1 s | −42.65 pass | −42.66 pass |
| | 2.2 s | −42.65 pass | **−53.07 MISS** |
| 2.0 CR, free-rev peak | 1.9 s | **0.07227 MISS** | 0.0828 pass |
| | 2.0 s (filed) | 0.08014 pass | **0.06247 MISS** |
| | 2.1 s | **0.07156 MISS** | **0.07617 MISS** |
| | 2.2 s | 0.08384 pass | 0.08366 pass |

- **The pickup's idle has two states, at exactly the same two levels on both sims.** Which one the start lands in moves with 0.1 s of the key.
- **The 2.0 CR's peak spreads 0.062-0.084 on either sim**, around its guard of 0.08. Its idle reads −43.52 at every release on both sims.

The same with `tee-render` (`--build content/builds/archetypes/pickup-diesel-67-inline-six.json --scenario <copy>`, rms 8-14 s of the WAV). `tee-render`'s path reads about 0.4 dB louder than the validator's.

| release | base | pair |
|---|---|---|
| 1.8 s | −52.43 dB, surge 0 % | −52.41, 0 % |
| 1.9 s | −52.40, 0 % | −42.25, 22 % |
| 2.0 s | −42.26, 22 % | −52.39, 0 % |
| 2.1 s | −42.25, 22 % | −42.25, 21 % |
| 2.2 s | −42.25, 21 % | −52.39, 0 % |
| 2.5 s | −42.29, 20 % | −52.41, 0 % |

"Surge" is the share of 8-14 s blocks with `boost.flags` bit 1 set.

## 3. Where the ten decibels go (MEASURED)

**Level over time** (`tee-render`, the filed scenario, rms per 0.5 s): both sims read about −52 dB from 3.5 to 4.5 s. At about 4.5 s the base steps up to −42 and stays there. The pair stays at −52. Both idle at about 745 rpm.

**Spectrum, 8-14 s, Hann window, band energies in dB:**

| | 0-50 Hz | 50-150 | 150-400 | 400-1000 | 1000-2500 | 2500-6000 | 6000-24000 |
|---|---|---|---|---|---|---|---|
| base (loud) | 59.3 | 44.3 | 34.2 | 35.6 | 40.5 | 42.4 | 33.3 |
| pair (quiet) | 46.7 | 38.6 | 30.7 | 35.7 | 40.4 | 42.5 | 33.4 |

- **The difference sits below 400 Hz.** Most of it is one line: 17.85 Hz carries 56 % of the base's audio energy (the pair's largest line is the firing, 37.5 Hz).
- **The line is not an engine order.** At 749 rpm the crank turns at 12.49 Hz, and six cylinders fire at 37.46 Hz. 17.85 Hz is 1.43 times the crank and 0.477 times the firing.
- **Before the step** (3.5-4.5 s) the two spectra agree band for band within 0.7 dB.

**The channel it lives on.** I rendered all 501 telemetry channels (one row per 512-sample block) and ranked each by its 17.8 Hz amplitude, base over pair, 8-14 s. At the top:
- `boost.flags`: the surge bit, set 21.7 % of the time on base, never on the pair;
- engine.trappedMass and engine.veAir, ×349;
- engine.veManifold, ×287;
- boost.compressorOut, ×264;
- boost.shaftSpeed, ×226 (mean 2426 against 2281 rad/s);
- boost.flow, ×116;
- boost.pressure and intake.manifold, ×59 (±1.54 kPa against ±0.16).

The exhaust channels barely move: turbineIn ×1.4, turbineInTemp ×1.3, exhaust.endLevel ×1.2. The compressor flow's own line is at 17.85 Hz, the same as the audio's.

**The exhaust valve itself at idle.** A per-sample probe (`tee-tests-core`, my scratch test file; 2 s at 48 kHz after a warm start, cylinder 0) gives:

| | peak mass flow | port junction pressure |
|---|---|---|
| base | 87.66 g/s | 56.9-70.1 kPa |
| pair | 88.53 g/s | 56.6-70.7 kPa |

- The spectra of the flow, the pressure and the audio agree band for band within 0.7 dB.
- The pair's exhaust hold fired once in the 2 s, taking off 1.7 Pa.
- In this drive neither sim surged, and the audio read −50.70 dB on base against −50.67 on the pair.

**Reading:**
- The pair does not take ten decibels out of the exhaust. The pickup's charge system has two states at warm idle, a compressor surge cycle and none, and they differ by ten decibels at the listener.
- The pair's slightly different exhaust pulse moved the filed start from one state to the other. A 0.1 s nudge of the key does the same on the base.

## 4. The movers that got louder or quieter (MEASURED)

**The free-rev peak at four releases of the key:**

| build | base peak (2.0 / 1.9 / 2.1 / 2.2 s) | pair peak | idle rms, both sims |
|---|---|---|---|
| v6-35-twin-turbo-pickup | 0.190 / 0.261 / 0.252 / 0.212 | 0.267 / 0.193 / 0.272 / 0.261 | −34.96 to −34.97 dB |
| supercharged-v8-62 | 0.699 / 0.693 / 0.697 / 0.697 | 0.598 / 0.596 / 0.577 / 0.630 | −30.67 to −30.68 dB |
| economy-four-15 | 0.288 / 0.271 / 0.290 / 0.303 | 0.252 / 0.259 / 0.262 / 0.258 | −37.16 dB |
| v6-35-na | 0.561 / 0.552 / 0.561 / 0.565 | 0.506 / 0.510 / 0.490 / 0.492 | −33.32 to −33.33 dB |

- **The twin-turbo pickup is a coin.** Each sim reaches both peak levels.
- **The other three are systematic.** The pair's peak is 8-17 % lower at every release.

**What the systematic change is, on the supercharged V8 at its limiter** (`tee-render`, the filed scenario, about 6150 rpm from 5 to 9 s):

| | rms 5-9 s | 99.9th percentile | spikes over 0.6 (5.5-9 s) | crest factor | 1500-4000 Hz | 0-200 Hz | 200-600 Hz |
|---|---|---|---|---|---|---|---|
| base | −19.00 dB | 0.615 | 55 | 5.98 | 64.8 dB | 74.2 dB | 74.1 dB |
| pair | −18.91 dB | 0.495 | 0 | 4.86 | 61.7 dB | 74.7 dB | 74.9 dB |

- The base's spikes rise over about 80 µs.
- **Per-sample probe, cylinder 0, full throttle at the limiter, 2 s, 102 exhaust events:**
  - Mass out per event: 1.264 g (sd 0.180) on base, 1.246 g (sd 0.177) on the pair.
  - Peak flow per event: 316-748 g/s on base (mean 416); 300-380 g/s on the pair (mean 343).
  - Some of the base's events peak at blowdown (232°): there the base's step reads 534 g/s against the pair's 197, at a cylinder pressure of 461 kPa.
- **This is X-051's own account of the passes** (READ, sim/exhaust/duct.fm, the pair's comment above `module Valve`). The passes are unconverged where a pulse meets a rarefaction. The flow jumps to the choked closed form for that sample.
- **Loudness and mass are unchanged; the waveform's crest and a band at 1.5-4 kHz are not.**

## 5. Which solve is right (JUDGEMENT, on §3 and §4's measures)

- **At idle (§3)** the passes and the converged solve agree within 1 %. Neither loses anything audible at low flow.
- **At the limiter (§4)** the converged flow is the root of the model's own equation (READ: flowConv). The passes' 534-748 g/s steps are not that root.
  - The base's extra 1.5-4 kHz edge and its 0.6-0.7 spikes were an artefact of the unconverged passes.
  - The pair removes them, with loudness and the mass through the engine unchanged.
  - It is a change in the waveform's crest, toward the model's own physics. The owner may hear it at the limiter as a cleaner note. I do not read it as a regression.

## 6. Valve flow at Passes gives the base back (MEASURED)

- The per-sample idle CSV (2 s, 96,000 rows: flow, cylinder pressure, port pressure, angle, audio, speed) is byte-identical between base and the pair at Passes (`cmp`).
- The rendered idle WAVs agree in every statistic in §2-§3.
- `tee-validate` across all 40 validation files, base against Passes, `--simulator`: [filled in when the run ends; the interim at 20:24 UTC: 11 of 11 builds compared so far are byte-identical].

## 7. Against N2's `docs/handoffs/n2-idle-surge.md` (MEASURED where marked)

**The two diesels' oscillation is not one thing.** Each line was pinned with an 8× zero-padded FFT, 8-14 s, base, the filed scenario. The audio and the compressor flow (`boost.flow[0]`, one row per block) give the same line:

| build | rpm | crank | firing | line | line over firing |
|---|---|---|---|---|---|
| pickup-diesel-67-inline-six | 749.3 | 12.49 Hz | 37.46 Hz | **17.85 Hz** | 0.477: not locked |
| diesel-20-common-rail | 798.5 | 13.31 Hz | 26.62 Hz | **26.62 Hz** | 1.000: locked to the firing |

- **The 2.0 CR is driven at its firing rate**, as N2's §2.3 reads it. That fits "always in the loud state": a driven response with one branch.
- **The pickup's is not driven at the firing rate.** At its own 17.85 Hz it is a self-excited oscillation of the charge system (Greitzer's mild surge, at the system's Helmholtz frequency). Self-excited is what allows two states, one with the oscillation and one without, picked by the start's phase. That is N2's §2.4 ("suspected, not shown"), now with a frequency.
- If the model's compressor-plus-charge-volume is a Helmholtz resonator, f = (a/2π)·√(Ac/(Lc·Vp)). With N2's Vp = 13.4 L and a ≈ 347 m/s, 17.85 Hz needs Ac/Lc ≈ 1.4e-3 m. For example, a 50 mm inducer (1.96e-3 m²) over about 1.4 m of duct. That is a plausible charge path (JUDGEMENT; the model's Lc is not exported).
- **N2's §5 (diesel idles too quiet without the oscillation) is not mine to judge.** What I add: the oscillation that stands in for that level is, on the pickup, a 17.85 Hz line, below most of hearing. Above 400 Hz the loud and quiet states agree within 0.3 dB (§3's table). The audible difference is 3.5-5.7 dB at 50-400 Hz. Most of the ten dB of rms is infrasound.

## 8. What a guard should read (JUDGEMENT)

- A one-sample peak, and an rms over a window on a build with a bistable charge system, are fragile. Base itself fails both guards with the key moved 0.1 s (§2).
- More robust: an rms in an A-weighted or above-50 Hz band, a high percentile rather than the maximum, and a check across two or three start phases. These are the guards' owner's to choose.

## Not done

- The surge's hysteresis under a slow ramp.
- The model's Lc, Ac and Vc as the machine has them.
- The other twelve of P's 17 movers. Four are in §4: one coin, three systematic.
