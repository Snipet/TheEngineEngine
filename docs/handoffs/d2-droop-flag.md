# The limiter flag of a governed diesel, from its own droop band (D2; 21 Dec, 16:52 UTC by `date -u`)

This answers the integrator's ask of 21 Dec, which follows the verifier's read in the queue on 17 Dec. It goes in
the next sim window, last in the order. It is a patch file on 694da7ce
(`docs/handoffs/patches/d2-droop-flag.patch`); nothing under sim/ is pushed.

## The finding

- **The two readers.** `tel.engine.flags`' FLAG_LIMITER (engine.fm:1965) and the dash's lamp (`showLamps`,
  engine.fm:1600) read `ecu.limiting || comb.droop < 0.95`.
- **`comb.droop` is the reference charge's governor:** `(ecu.redRpm + 50 - rpm) / 250` (combustion.fm:212), keyed to
  the reference's redline. On a governed diesel, heavy.fm's rack replaces that lever (combustion.fm:217-218), so the
  reference's droop no longer governs anything.
- **So on diesel-v8-truck the flag sets near 2,152 rpm** (its redline of 2,343, plus 50, less 0.05 of 250), past its
  governed high idle of 2,014. At its governor's high idle it never sets.
- **The lamp has the same fault.**

## The mend

- **heavy.fm** gains `band`: the share of the full-load fuel the governor's droop line toward high idle lets through,
  `clamp((highIdle - omega) / (droop x rated), 0, 1)`, every 16 samples for a governed diesel, else 1.
  - For the Electronic governor it equals its `cap` (heavy.fm:298), the same expression.
  - For the Mechanical one it is the flyweights' droop line at full pedal (their `aim` with the pedal at high idle),
    read on the crank's speed.
- **engine.fm:1600 and :1965** read `(comb.diesel.lever >= 0 ? hd.band : comb.droop) < 0.95`. Where heavy.fm sets the
  rack (`diesel.lever >= 0`: a governor stated), the flag is the governor's band; everywhere else it is as it was.

## Where the flag now sets: governor at 0.95 of its band

| build | rated | droop | high idle | the flag from (rpm) | today's flag from (reference) |
|---|---|---|---|---|---|
| diesel-v8-truck | 1900 | 0.06 | 2014 | 1906 | some 2152 |
| archetypes/tractor-15-inline-six | 1900 | 0.06 | 2014 | 1906 | (its redline + 37.5) |
| diesel-marine-v12 | 1800 | 0.05 | 1890 | 1805 | |
| diesel-mechanical-classic | 2100 | 0.08 | 2268 | 2108 | |
| truck-15l-six, and its bobtail | 2100 | 0.06 | 2226 | 2106 | |
| diesel-pickup-tuned, archetypes/pickup-diesel-67-inline-six | 2900 | 0.06 | 3074 | 2909 | |
| archetypes/diesel-20-common-rail | 4000 | 0.06 | 4240 | 4012 | |

The rated point itself stays clear (band 1.0 at rated) on every build.

## Predictions, written before any run (16:53 UTC)

1. **The case** (diesel-v8-truck, free, full pedal, 3 s after 3 s to settle, at the governor's run-out near 2,020
   rpm): FLAG_LIMITER set in every block with the mend. Today it is set in no block. Held on the dyno at 1600 rpm, full
   pedal: clear in every block, both.
2. **The null:** `[.simhash]` over the 167 shipped builds, 167 identical. It hashes the sound and the speed; the flag
   moves neither.
3. **What else reads the flag:**
   - Host's Predict marks a point `limited` when FLAG_LIMITER is set in a counted cycle (Predict.cpp:689, :575), and a
     bake treats a limited point as missing (Predict.h:129-131). So a governed diesel's predicted points between its
     band's start and today's reference start (1906 to 2152 rpm on the v8 truck) become limited.
   - No shipped build carries baked data, so nothing shipped moves.
   - `content/validation`'s three governed archetypes: their predicted curves move only if a validation speed lies
     inside the new band. Predicted: none does (each archetype's validation ends at or under rated). tee-tests-host
     whole, before and after: the same counts.
4. **The dash's lamp:** lights on the v8 truck at its run-out with the mend; today it does not. Not asserted (a view's).
