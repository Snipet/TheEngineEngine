# X-068's like-for-like bound: the steward's local variant (for X's review)

The variant is a hidden case, `[.x068][nightly]` (tests/sim/combo/X068Test.cpp, in x068-variant.patch, applied
only on a scratch tree). It is MEASUREMENT ONLY: it is never in a tier, and it changes nothing in Combo.cpp's judge.
Each row is played as the soak plays it: the nominal 293.15 K, with the unchanged `judge()` giving the case's event
windows and today's `excessBound`. Each event is then printed against three bounds:

- **old:** today's bound, twice the reference's lowest whole-run excess (`stepExcess`) over `kBoundNudges`.
- **(a), per event:**
  - The reference is played at the same five copies and judged into windows by the same `judge()`, with no bound.
  - For each copy, its WORST window at each event is taken. An event can have many windows (the limiter's cuts, about
    forty in a tour), and a case copy fails on its worst.
  - The bound is twice the LOWEST of those over the five copies, as today takes the lowest copy.
- **(b), the same listener:** as (a), but the reference keeps `sound.model` on, with the case's camera and spot, where
  the row's set holds `sound.model`. For an as-built corpus row, every switch is off but `sound.model`, at the build's
  own value. The single row `sound.model` alone keeps (a)'s model-0 reference: the one place where Places is judged
  against the other listener.
- **An event the reference lacks** (a cut its ECU does not make, a flip): (a) and (b) fall back to the old bound for
  that event, flagged "fallback".

**Faithfulness checks so far (the smoke run, main's sim 22314cde).** The case's worst windows equal the soak's figures
for the same rows: intake+exhaust+sound / turbo-six / tour, limiter 3.00; the rotary as built, limiter 2.62. Before
the fix to "each copy's worst window, then the lowest", the variant took the lowest over every window of every copy,
which was far too tight; that was caught on the smoke run.

**What each bound sees and is blind to.**
- (a) compares like with like at each event. It tightens where the reference's whole-run worst step sat elsewhere:
  the V8's pull, 3-2 at 2.62 against 3.91. It loosens where an event has many windows, since a copy's worst of about
  forty limiter windows is high: the turbo six's tour limiter at 4.09 against 2.97.
- (a) is blind to a fault that appears at an event the reference lacks, which falls back to the whole-run bound.
- (b) removes the listener's own share: the spot and the limiter of Places. So it cannot see a fault the listener
  makes, X-065's kind. Only the row "sound.model" alone keeps watching that.

**Predictions**, written at 17:55:18 UTC before any code: in the steward's scratchpad (x068-prediction.md), copied in
the queue with the results.
- 3(a): of the 43 over, 20 to 35 stay over, and 10 to 40 rows not over today go over.
- 3(b): the sound rows mostly go under.
- 4: X-014 and X-015 still fail (X-015's tour by 5 to 25 %); the diesel's trains (X-033 to X-035) still pass, one
  within 15 %.

**Three questions for X (the lead's):**
1. Is the per-event reference drawn as the case's events are?
2. Is there a reason in X's own notes that the reference stayed whole-run after part B?
3. What would X do where the reference lacks an event?
