# U4: a run's points at the rev limiter (B's finding, 10 Dec)

The engine dyno's sweep obeys the limiter. The host's runner marks none of a run's points: `DynoPoint` has no
`limited`, while the predictor's `PredictPoint` has. So a run swept past the limiter draws the cut's torque as if it
were measured. On first.json with a 5,000 rpm limiter (Maps), the runner's last points read 270, 142, 10, then -37
down to -97 N m at 7,000 rpm. That is a false drop, unmarked, and it would enter the run's figures where they go
below the peak.

## Built: `docs/handoffs/patches/u4-dyno-limiter.patch` (one commit, 53aa910c, ui/ and tests/ only)

- **When DYNO starts a run,** it keeps the limiter the build has then, by ENGINE's one rule (`engine::revLimitOf`,
  U2's). It keeps it with that run's row, so a later edit does not move a run's marks.
- **When the run lands,** its points at or past that speed (within 1 rpm) are marked `limited` on DYNO's copy. They are
  drawn as the predictor's limited points already are: out of the curve, which breaks there, as a dim ring each, with
  "LIMITER, NOT MEASURED" on the legend. They are left out of the peaks, the header's figures and the "is in" line,
  and they carry `rev_limited` 1 in the CSV.
- **A runner that marks its own points keeps its word** (the demo's does). So does a run DYNO did not start, or a
  document the rule cannot answer: such a run is drawn as it came.

## The cases

- **`build.dyno.limiter`** (`tee-ui-build-tests`, about 9 s): the real Spec and the host's runner, on first.json with
  Maps and a 5,000 rpm limiter, run to 7,000.
  - The runner's own trace marks nothing.
  - DYNO's trace marks exactly the points at or past 5,000 rpm.
  - Both peaks fall below the limiter.
  - With the marking taken out, 23 checks fail.
  - Picture: `out/ui/build.dyno.limiter.png`.
- **`dyno.limiter`** (`tee-view-tests`): on the demo, the runner's own marks stand, though the build's limiter (6,000
  stated) is lower than the demo's (6,600).

Counts with the patch applied, each program run whole:
- `tee-view-tests all`: 0 of 173 failed.
- `tee-ui-tests all`: 0 of 74 failed.
- `tee-ui-build-tests all`: 31 cases, none failed.

## What it cannot see, and the host change that would (host/, C's: not built)

- **The points just below the limiter** (corrected 22:55: not the soft band; first.json's limiter is the fuel-cut kind,
  which has none). first.json's run falls about 3 N m a point from its peak to 4,746 rpm (308.5), then 289.8 at 4,844
  and 270.3 at 4,935. The limiter reads the instantaneous crank speed, not a mean: `speed.rpm`, ecu1.fm:160, which is
  `omega * 9.549` (idle.fm:46), every 16 samples. The firing ripple's peaks pass 5,000 while the point's mean speed is
  still some 60 to 160 rpm under it, and the fuel cut then holds until the instantaneous speed is 140 rpm under
  (limiter.fm). So those points are partly cut.
- **A run DYNO did not start** (the assistant's tools, a script) carries no limiter.

**Can DYNO mark them from what it holds? No, only the runner knows.**
- How far below the limit the cuts begin is the ripple's amplitude. That depends on the cylinders, the flywheel, the
  load and the absorber, and nothing in the document or the trace gives it.
- A fixed margin would mark good points on a smooth V12 and miss cut ones on a rough single.
- The soft kind (Maps, `ecu.limiter.kind` Soft) adds a known band below the limit, `ecu.limiter.soft`, retard over its
  first half (SoftHold, limiter.fm:50). DYNO could mark that band from the document, but the ripple's early cuts would
  still be unseen. A partial rule would be a confident wrong mark, so I would not build it.
- The runner sees the limiter's flag at every sample (tel.engine.flags FLAG_LIMITER, engine.fm:1936, which under Maps is
  `limiter.active`, ecu.fm:373: the soft retard and every cut). The change below marks all of these: the ripple's cuts, the soft
  band, and runs DYNO did not start.

The change:

1. `host/include/tee/Dyno.h`: give `DynoPoint` a `bool limited`, as `PredictPoint` has, with the same meaning: "the rev
   limiter acted in the point's span, the torque the cut's".
2. `host/src/Dyno.cpp`: accumulate it in the point's `Sum` from `tel.engine.flags`' FLAG_LIMITER, the bit `Predict.cpp`
   reads as `limiting_`. Set it in `point()` as `p.limited = s.limited`.
3. `ui/app/host/HostSources.cpp` (`ServiceDyno::traceOf` for a `DynoCurve`): `t.limited.push_back(p.limited ? 1 : 0)`,
   as its predictor overload already does.

DYNO's speed rule then yields to the runner's word, with no change in DYNO.

## Left as it is

The band under the plot (boost, lambda, advance) draws every point of every curve, limited ones included, as it
already does for the predicted curve. Those values are what happened during the cut. If they should break too, that is
one rule for both curves, U1's band.

## Also: TUNE's fuel band under the reference ECU (`docs/handoffs/patches/u4-fuel-reference-ecu.patch`, 44a26064)

- The knock-limit table is read only under the Maps ECU (`sim/combustion/combustion.fm`, inside `if (e1)`). The knock
  model's octane term acts either way.
- Before this patch, under the reference ECU a change of grade or octane in the FUEL band still said "the knock-limit
  table re-bakes" and switched to that map.
- Now, after a change under the reference ECU, it says "the reference ECU reads no knock-limit table; the octane moves
  the knock itself. Set the ECU model to Maps for the table." The map stays where it was.
- Case `tune.fuel.reference`: 21 checks fail without the change. With it, `tee-view-tests all` 0 of 173 failed and
  `tee-ui-tests all` 0 of 74.
- It applies on the tip alone, and also on top of u2-tunerows.patch (checked).
