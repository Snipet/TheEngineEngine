# The level guards' next form: a proposal (P, 22 Dec, 20:40 UTC by `date -u`)

The lead asked at 20:25 for this, on two measures:
- VER, `docs/handoffs/ver-item17-sound.md` §2, §3 and §8;
- N2, `docs/research/diesel-idle.md` §9.

**This page is documents only. No code.** What it needs from the host is listed at the end, for the host's owner in a window.

## Why the guards change again

- **Today's guards fail on the shipped simulator itself.** VER §2: moving the key's release by 0.1 s (1.9 or 2.1 s against the filed 2.0) fails the pickup's idle guard, and fails the 2.0 CR's free-rev peak at 1.9 and 2.1 s.
  - A guard against "level lost by accident" that fails on an untouched simulator is measuring the start's phase, not the level.
- **Most of what moved is below what a person hears.** VER §3: 56 % of the pickup's loud idle is one line at 17.85 Hz, infrasound from the boost system's oscillation. Above 400 Hz the loud and quiet states agree within 0.3 dB.
  - A broadband rms, which the idle guard is and the free-rev guard is since today's p-free-rev-measure, counts that line in full.
- **One floor for all 31 is too coarse** (VER-S, 19:33). −39.2 dB sits 1 dB under the quietest build. A loud engine can lose 6 dB and still pass: with the output gain halved, only 7 of the 31 trip it.

## What each guard reads (proposed)

| Guard | Scenario, window | Band | Statistic | Floor |
|---|---|---|---|---|
| A free rev is loud enough | p-free-rev, 5 to 9 s (pedal floored) | **50 Hz to 10 kHz** | **the 90th percentile of 100 ms rms frames**, in dB | its own shipped level **−3 dB** |
| The idle is audible | p-idle-warm, 8 to 14 s | 50 Hz to 10 kHz | the 90th percentile of 100 ms rms frames | its own shipped level −3 dB |
| The limiter, a guard on a floored free rev | unchanged (`sound.limiter` mean, a telemetry row) | | | unchanged |
| Invariant: within full scale | unchanged: the peak, the contract's (02-contracts.md §1) | | | unchanged |

- **The band: 50 Hz to 10 kHz** (N2's), with one cost named.
  - It drops the infrasound: VER §3's 17.85 Hz oscillation, and N2 §9.
  - **At warm idle, 26 of the 31 builds fire below 50 Hz** (computed from each build's idle speed and cylinders): the three-cylinder at 20.0 Hz, the kei at 21.3, the fours at 25.0 to 26.7, the rotaries at 26.7, the V8s at 40 to 47. So at idle the band reads the firing's harmonics, not its fundamental.
  - That is still a fair measure of "level lost": an engine that loses its sound loses its harmonics too.
  - **No band edge can separate the oscillation from the fundamentals:** 17.85 Hz against the lowest fundamental, 20.0 Hz. A gentle high-pass at 30 Hz would keep most fundamentals but let the oscillation half through.
  - At the floored free rev every build fires above 50 Hz, so there the band keeps the fundamental.
  - A-weighting (as a person hears it) would read much the same as this band: it takes about 30 dB off at 50 Hz and 50 dB at 20 Hz. **The owner may prefer it.** The host's half below makes either a one-word change.
- **The statistic: a high percentile of short frames, not the maximum and not one long rms.**
  - The maximum is one sample: the crest that moved −17 % to +45 % at unchanged energy (G §10.3).
  - One long rms is pulled by a single loud second.
  - The 90th percentile of 100 ms frames reads the level that the engine holds for most of the window.
- **Start phases: three.** Each scenario runs with the key released at 1.9, 2.0 and 2.1 s, VER's nudge.
  - **The guard passes only if all three pass.** The level must hold whichever state the start lands in, and in band the two states differ little (VER §3: within 0.3 dB above 400 Hz).
  - The spread across the three is printed beside the row as information. A spread over 1.5 dB in band is a finding to report, as the pickup's 10 dB was today.
- **Floors: each archetype's own, 3 dB under its own shipped level** (VER-S's suggestion), rounded down to 0.5 dB.
  - "Shipped" means the measure on the release's tip. Today that would be ba279ff6, the window as landed.
  - A 6 dB loss on any build then trips it: 31 of 31, by construction, as long as its phase spread stays under 3 dB.
  - The floors come from one measuring run and go into the generator as a table (like PLACE_POINT and ROW_NOTES). `generate.py --check` (lint rule 13) holds the files to it.
  - A build's floor is set again only by a named decision, as the free-rev guard's was today.
- **No ceiling.** Too loud is the full-scale invariant's job and the limiter guard's. These guards are only for level lost by accident.

## What the host would need (for its owner, in a window)

At `host/src/Validation.cpp:416-423` the audio measures are `peak`, `rms` and `step`. The proposal needs three things, each small and each testable without the simulator:
1. **A band.** `"band": [50, 10000]` on an audio target: a band-pass, for example a 4th-order Butterworth as two biquad sections, applied to `mid` before the measure.
   - Measures.h has the spectral pieces (`peakHz`), but no time-domain filter.
   - Cases: a 20 Hz sine reads at least 20 dB down, a 1 kHz sine within 0.1 dB, and a 15 kHz sine at least 12 dB down.
   - If the owner chooses A-weighting, `"weighting": "A"` is the same kind of filter (IEC 61672's poles).
2. **A percentile of frames.** `"audio": "rms"` with `"frame": 0.1, "percentile": 90`: the window cut into 100 ms frames, each frame's rms, and the 90th percentile of them in dB.
   - Cases: a steady tone reads its rms; a tone loud for 5 % of the window and quiet for the rest reads the quiet level; and the same tone loud for 20 % reads the loud level.
3. **Start phases.** These are content only; no host change:
   - the generator writes p-idle-warm and p-free-rev at three key releases (`-k19`, `-k20`, `-k21`, the third event at 1.9, 2.0 or 2.1 s);
   - each guard row comes three times, one per phase, with one floor;
   - report.py folds the three into one row on the page (the least, and the spread).
   - The validator runs each scenario once for all targets that share it, so this adds 4 renders a build: some 5 to 8 minutes to the page end to end.

**Nothing here moves a bake key:** the targets and scenarios under content/validation/ are in no key.

## The order I'd propose

1. **Host window:** the band and the percentile, with their cases. The host's owner writes them; I read.
2. **Then, a content commit of mine:**
   - the three-phase scenarios and the new guard rows through the generator;
   - the floors measured on the shipped tip of that day and put in the generator's table;
   - the page made again end to end, with the row-by-row change from today's guards.
3. **Until then,** today's guards stand: the free-rev rms at −39.2 dB, and the idle at −46 dB with the pickup's note.
