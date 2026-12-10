# B: one build, three power figures (the owner's report 5.1) — the read and a proposal, 10 Dec

The owner's Fit (L15A7, redline 6,800, the Tune's limiter 6,600) showed three figures for one build:

- DYNO "predicted": 104 lb-ft / 119 hp
- DYNO's measured sweep: 101 lb-ft / 114 hp at 6,854 rpm
- GARAGE's card: 101 lb-ft / 108 hp at **6,197** rpm

Read from the tree at 1703231f. No code here; nothing was run for this page.

## Where each figure comes from

| | DYNO "predicted" | DYNO's run | GARAGE's card |
|---|---|---|---|
| What runs | the predictor (`tee::predictCurve`, Predict.h): steady points, each held until two cycles agree within 1 % | `tee::runDyno` (Dyno.h): a real sweep of the sim (or held steps) | `tee::runDyno` too: **a sweep, not a prediction** |
| Made by | ServiceDyno's predictor (ui/app/host/HostSources.cpp:24; app/FrameSources.cpp:29), default `PredictOptions` | ServiceDyno::startRun (HostSources.cpp:143) with the DYNO workspace's plan | GarageLibrary's own `tee::DynoService` (app/GarageLibrary.cpp:179) with `DynoPlan{}` (:187) |
| Speed range | from 1,000 rpm (or idle) to **the redline less 300 rpm** (`PredictOptions::to = 0`, Predict.h:59-62): 6,500 if the engine reports the 6,800 redline | the owner's From/To/Rate on DYNO (DynoWorkspace.cpp:130-139); the To was at least 6,854 | **150 to 650 rad/s = 1,432 to 6,207 rpm, fixed** (Dyno.h:34-35), whatever the build's redline |
| Step / rate | 6 coarse points, then refined to 16 | the owner's rate (a sweep), or held steps | 60 rad/s² sweep, a point every 10 rad/s |
| Warm or cold | warm, exhaust walls settled per point | warm (DynoPlan::warm); a sweep's walls are not settled ("settled -1") | warm, a sweep: walls not settled |
| Which copy of the build | the document as it stands | the document as it stands | **the file on disk** (GarageLibrary.cpp:183-186); the current build's card shows a curve only while the document's hash equals the file's (:154) |
| When remade | a moment after each edit | when the owner presses Run | once per file hash, **never again for that hash**: `curves_` is keyed by the build's hash alone. The program (`sim_`) is taken once (:171) and never changes with a QUALITY change or a new program |
| Called | "predicted" | the run's name | `traceOf(curve, "predicted")` (:189, :210): **labelled "predicted" though it is a sweep**. The card itself shows no source at all (GarageWorkspace.cpp:797-809) |

Claude's `predict` tool (assistant/src/Tools.cpp:998) uses the same default `PredictOptions` as DYNO's "predicted",
so it agrees with DYNO's, not with the card.

## Why the card's differs

1. **Its sweep stops at 6,207 rpm.** `DynoPlan{}` ends at 650 rad/s for every build. The card's peak power is its
   last point, 6,197 rpm, because the curve ends there. The power is still rising, so 108 hp is the power AT 6,197,
   not the build's peak. This is the "below redline" the owner saw. Torque peaks lower (3,506 rpm), so the card's
   torque, 101, agrees with DYNO's sweep, 101.
2. **It is a sweep, not a prediction.** At 60 rad/s² the crank accelerates through each point and the exhaust walls
   do not settle, unlike the predictor's held, settled points. Its torque therefore matches DYNO's sweep (101), not
   DYNO's prediction (104). I have not measured the size of that gap; the direction is the one the owner saw (sweep
   about 3-4 % under the prediction).
3. **It can be stale.**
   - It is keyed by the build's hash only, never by the program. After a QUALITY change or a new program it shows
     the old program's curve.
   - It is made from the file. Unsaved edits show no card curve (the hash differs), and so does a build whose tables
     the bake re-baked: the document's hash moves off the file's. The latter grows once the bake-dirty rule lands,
     since such a build reads clean but still differs from its file.

An open question for U4, not a claim: the owner's sweep read 114 hp at 6,854 rpm, above the Tune's limiter (6,600).
Does the engine dyno run the limiter, or hold the speed past it? If it holds past it, a sweep's top points read power
that the car never makes, and a "peak" there is not one.

## The proposal: one named source

**"This build's power" is the predictor's curve, with the default `PredictOptions`**: steady, warm, settled, from
1,000 rpm to the redline less 300. DYNO already shows it as "predicted", and Claude's `predict` already returns it.
The card shows the same curve, and every place says what it is:

- **GARAGE's card:** "predicted, to N rpm", where N is the curve's top speed.
  - The current build: the DYNO's predicted curve itself, the same object (the document's values, unsaved edits
    included, the bake's tables included). So the card and DYNO cannot differ.
  - Any other build: the same predictor on the same options, on its file. Keyed by (program, build hash, options),
    and remade when the program changes.
- **DYNO:** "predicted (steady, warm, to N rpm)". A run is "measured: sweep R rpm/s, A to B rpm" or "measured:
  steps", never "predicted".
- **A peak at the curve's last point** is marked as such ("at the top of the range"), so a cut-off curve never
  passes for a peak.
- **Claude** (`predict`, and get_status if it quotes power) says "predicted" with the same range; a run quoted is
  "measured" with its plan.

Not "one figure shared" across predicted and measured: a sweep and a prediction are different measurements and
both are useful. The fault is calling the card's sweep "predicted" and cutting it at a fixed 6,207 rpm.

Cost, to be measured by whoever builds it: the predictor is heavier than one sweep (it uses the machine's cores less
one). For the library's other builds, make the card's curve on demand (the chosen or visible card first), queued
behind DYNO's own prediction and the bake. The current build's costs nothing more.

## What each owner would do

- **B (app/GarageLibrary):** drop the library's `DynoService(DynoPlan{})`. The current build's card takes DYNO's
  predicted curve; other builds go to a predictor service on the current program, keyed by program, hash and
  options, dropped when the program changes. Cases: the card's peak speed and value equal DYNO's predicted for the
  current build; a build with a 7,500 rpm redline gets a curve past 6,207; a QUALITY change remakes the curves.
- **U4 (DYNO):** the labels above, the predicted curve's range shown ("to N rpm"), and the run's plan in its name.
  Answer the limiter question. Expose the predicted curve to the library (ServiceDyno's, through FrameServices or
  LateDyno; U1's ui/app/host file, so U1 is told).
- **U5 (GARAGE's card):** a source line under the peaks ("predicted, to N rpm"), and the peak marked when it is the
  curve's last point. Unchanged: the card still reads `BuildSummary::curve`; the library fills it from the one
  source.
- **A (the assistant):** `predict` and get_status say "predicted" with the range. A small change, or none if they
  already state it.
