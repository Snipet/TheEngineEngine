# The calibration bake's start: the application and the shipped chain give the same tables (C, 24 Dec)

The lead's ruling of 24 Dec: **a table is a function of the build, not of its history**. Two people with the same
build have the same tables, whatever they edited on the way, and whichever of the shipped chain
(`content/builds/archetypes/cams.py`, through `tee-dyno`) or the application's own service (`CalibrationBakeService`,
through `LateBake`) baked them.

## What I read at 04:55, and what is true

I read that the service's first spark ran on the build's old cam map, where the chain starts from the cam's formula,
and expected other tables. **That was wrong in its main part.** `consider()` turns a stale table's Auto switch on in the
copy it hands the worker (`host/src/Bake.cpp`, the lines after "a table still playing from an earlier consider"), so with
both stages stale the first spark already runs on the formula, as the chain's does. The one path on which the
coordinator really starts otherwise is an edit of a field the cam's key holds and the spark's does not (the intake, the
exhaust, most of the engine's section): the spark stays current, and the service keeps it as its first stage, where the
chain bakes a fresh one.

## Measured (each bake at its own options' defaults, on c-spark-no-table's base)

The service against the chain on the same build, the six owned fields (`ecu.maps.knockLimit`, `knockLimitAuto`,
`knockLimitKey`, `camIn`, `camInAuto`, `camInKey`) compared to the bit:

| build | the edit | result |
|---|---|---|
| twin-turbo-hot-vee-v8-40, as shipped (both stages stale) | compression 10.5 to 10.2 | equal, with the mend below and without it |
| the same, a cam map of 60 degrees everywhere planted first | the same | equal, without the mend |
| turbo-four-20-gdi, the same planted map | the same | equal, without the mend |
| twin-turbo-hot-vee-v8-40, baked by the chain first | intake runner 0.25 to 0.40 m (spark current, cam stale) | equal on the service as it is: 1656 assertions, 7.7 min |
| turbo-four-20-gdi, baked by the chain first | intake runner +0.15 m | equal: 1100 assertions, 318 s |
| v6-35-twin-turbo-pickup, baked by the chain first | intake runner +0.15 m | equal: 1476 assertions, 425 s |

## Why they are equal, and what would break it

The cam stage's choices do not move at the grid's resolution for a slightly different spark, and the spark again is
measured afresh (with no table: `c-spark-no-table`) on the final cam. **A finer cam grid, or a cam stage that reads the
spark more closely, could make them differ.** The nightly control (`c-bake-control.patch`: the hot vee, the runner edit)
goes red then.

## The mend not landed

The service made to start as the chain does whenever a stage is stale (the owned tables taken out, the Autos on, the
whole chain run) is written and passes the control; it moved no table measured, and it costs a spark bake on every
cam-only edit (about a third of a chain, unless the cache has it). The lead's ruling: it does not land. Its diff is kept
in C's scratch (`start-as-shipped-mend.diff`, 86 lines), not filed.

## Two differences that remain between the two, by reading

1. **The options**: `tee-dyno` replaced each bake's `predict` with its own; they agree with the service's only while two
   sets of defaults do. The cure (`tee-dyno` starts from each bake's own options and changes only the switches given,
   and `--bake-calibration` runs the service itself) is the next patch.
2. **The idle gate**: `tee-dyno --bake-cam --save` refuses to save a cam map that fails the idle gate (`checkIdle`, warm
   and cold), and `cams.py` then keeps the formula; the service applies its cam map with no such gate (only its
   acceptance against the auto cam). A build whose baked map fails the gate ships the formula and gets the map from the
   application's re-bake. Not measured; none of the controls above failed the gate.

## With the gate (c-idle-gate.patch)

The second difference is closed by the gate patch: the service and the chain gate a cam map alike
(`applyIntakeCamGated`), and a refused map is written as the formula under the bake's key (`ecu.maps.camIn` at its
default, `camInAuto` on, `camInKey` the key), which `intakeCamRefused` reads as the refusal's own mark; a person's own
switch to the formula over a current baked map keeps the map, so it reads current and no refusal.

**What a person without content sees.** The application finds its idle scenarios under the content folder
(`content/validation/scenarios`, app/Offline.cpp:237-239). With no content folder found it has none, so the service
applies its cam map unchecked, as before the gate, and says so: `BakeStatus::camIdleUnchecked` is set ("not checked for
idle"), `camRefused` is empty. Nothing is refused there and nothing is written as the formula.
