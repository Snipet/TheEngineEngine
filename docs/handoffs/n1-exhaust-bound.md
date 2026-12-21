# The exhaust valve's bound: what it would move, and why it binds only under item 17 (card N1, 21 Dec)

The lead's ruling of 18:12, (2): the exhaust's per-sample bound is a separate item, not in this window. This page sets
out:
- which builds it moves;
- by how much, on G's measures for item 17's 83;
- whether item 17's converged solve changes the picture.

It is docs only. No patch is proposed here, and nothing under `sim/` is pushed.

## 1. What the bound would be

It is the intake's bound (n1-x089-bound-029, `Cylinder::heldFlow`) applied to the exhaust valve's flow, after
`vE.flow` returns. That is:

    q* = (p − pq) V / (γ max(p, pq) dt)

held only past 1e-5 of pq. Under item 17's converged solve, pq is the converged face's pressure (`Valve::faceP`). Under
the three passes it is the outside plus twice the arriving wave, as at the intake. I measured it as a scratch variant
of the stack; it is not filed.

## 2. Where it binds, and why only under item 17

**The stack, current:** 694da7ce plus the cap, item15-stage2-029, the lint-air allow, the overrun mends, G's (iii),
items 19 and 20, M's fuel-cut, D2's flag, g-item17-x060-029, n1-x089-bound-029 and n1-itb-books-029.

- **On this stack, by `[.simhash]` with the parts:** 79 of 306 builds move, exactly the builds with the exhaust model
  on (G's list of 83) less four. The four are the tractor six's two, the large-diesel pack, and the long-tube X-pipe
  part. No build with the exhaust model off moves.
- **On the same stack without item 17** (cut before g-item17-x060-029, with my two patches applied there): **0 of 306
  move.** So the bound never binds on a shipped build under the three-pass solve.
- **So the overshoots are item 17's.** Its converged solve gives the exhaust valve the flow the equation asks for at
  the overlap, with the cylinder near its clearance volume and the exhaust valve still open. That flow can carry the
  small volume past the pipe's pressure within a sample: the V12's largest was 74.5 Pa, at 365°, 44 cc, with a −33
  kPa wave arriving.
  - The three passes stop short of that root and never carry it past.
  - None of these overshoots diverges, and the largest per-sample share of a cylinder's mass the exhaust moves on a
    shipped build is 0.17 (the rotaries' ports).
- **This bears on item 17, G's,** more than it asks for a bound of its own. Item 17 is a correction with its own table.
  Whether its converged flow should also be held where it would carry the cylinder past the pipe within a sample is a
  question for G's solve. The answer here is that, without such a hold, it does so at the overlap on 79 builds by a
  few to 75 Pa, without harm.

## 3. By how much (G's probe, `docs/handoffs/probes/`, one binary, the 83, the stack without and with the bound)

- **Determinism:** the tree run twice gives 83 of 83 identical.
- **Bit-identical under the bound:** 3 of the 83 (the tractor six's two and the large-diesel pack). By the 306's hash
  the long-tube X-pipe part doesn't move either. This probe's drive differs from the hash's, so it counts it with the
  80 that move.

| measure | median | median of the size | over 1 % | the largest |
|---|---|---|---|---|
| peak torque | 0.00 % | 0.09 % | 4 | straight-six-twin-turbo-30 −2.9 % (its part −2.1 %), v6-35-twin-turbo-pickup part −1.2 %, two-stage-cam-20 +1.1 % |
| peak power | 0.00 % | 0.09 % | 5 | boxer-four-turbo-unequal −4.9 %, turbo-four-20-gdi part −2.1 %, rotary-twin-13 part −1.5 %, first and turbo-four-20-gdi +1.35 % |
| idle speed | 0 rpm | 0.5 rpm | — | v6-35-twin-turbo-pickup part +4.6 rpm, flat-plane-v8-45 part −3.3 |
| idle manifold | 0 | 30 Pa | — | v6-35-twin-turbo-pickup part −0.9 kPa |
| idle level | 0 dB | 0.01 dB | — | ±0.3 dB at most |
| level at peak power | 0 dB | 0.02 dB | — | v10-52 −0.72 dB (its part −0.53) |

- **The peak speeds move on flat curves.** x029's finding's torque peak goes from 6200 to 3364 rpm, four-cam-v8-50's
  from 3255 to 6073, and the V10's and V12's power peaks by about 680 rpm. The value at the peak moves under 3 %.
- **Changes of kind are small.**
  - Knock-limited points move by one on six builds: big-block 0 → 1, boxer-turbo 6 → 5, flat-plane-v8-45 4 → 3,
    inline-five 3 → 4, rotary-twin-13 7 → 8, straight-six-32-high-rev 4 → 5.
  - The supercharged V8's limiter in the hold goes from 50 to 54.
  - The three-cylinder turbo's knock retard in the hold goes from 0 to 1.5°.
  - No stall, fault or invalid point.

## 4. What I'd put to the lead

- **The exhaust bound isn't needed for stability today.** Nothing shipped or fuzzed diverges at the exhaust, under the
  three passes or under item 17.
- **Its whole effect is to hold item 17's converged flow at the overlap,** where it now carries the cylinder a few to
  75 Pa past the pipe within a sample. That changes the 79 by the table above, mostly under 0.1 %, at most −4.9 % peak
  power on the unequal-header turbo boxer, and it needs a bake.
- **So I'd fold the question into item 17's,** for G and the lead, rather than file it as a bound of its own. Two ways
  are possible:
  - item 17 lands as filed, and its overlap overshoots stand as a known, harmless property of the converged solve;
  - or G holds the converged flow where it would cross within a sample, in the cylinder after the solve as the intake's
    bound is, and item 17's table is read with that hold in it.
- **Either way it is ruled with item 17's table, not separately.**
