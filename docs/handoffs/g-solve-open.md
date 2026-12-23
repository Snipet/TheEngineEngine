# G: the open end's sound while a bore glides (network.fm solveOpen), mended: `g-solve-open.patch`

Card G, 23 Dec. The patch `docs/handoffs/patches/g-solve-open.patch` (sha256 1751a3c3d02dd2b67871638a679410aac80afec25806ec5a983c9c1909033ae8) is one commit on
`g-valvesolve-default-0.patch` (0b92f624, on 966c1896). It does not depend on `g-wall-switch.patch`, which is held.
Trees after `git am` of both on 966c1896: sim 04bfb68e, tests e1b3567c (the same as the commit, 441cce2e). On the lead's ruling it changes nothing at rest, so it does not
wait for the nightly combinations' judgement and can ride the fourth window.

## What it mends

The sound out of an open end is its flow's change from sample to sample (network.fm `solveOpen`; exhaust.fm's tail,
for the older exhaust). A typed bore glides, and the end pipe's impedance moves with it once every 16 samples. The
flow out of the same wave then stepped, and its change was a spike: a tick. IE-X measured a typed tail bore at 23
and 28 times the listening case's limit.

The mend: while the end pipe's area moves, the last sample's flow is re-expressed at the new impedance
(`radPrev = radDq/z − loss(radS, z)`) before its change is radiated, so only the wave's change is heard. At rest the
area doesn't move (the gas's temperature moves the impedance through c, not the area), the branch isn't taken, and
the arithmetic is as before.

## Evidence (on 0b92f624)

- **At rest:** [.simhash] with the parts (TEE_SIMHASH_PARTS=1; a start, 1 s idle, 1 s full pedal, 1 s off),
  306 of 306 identical to the base, read through `TEE_CORE_SIM` against the base's own sim/. Check that the
  variable bites: the held wall-switch tree, through the same variable, differs on 33 of 306.
- **The case** (`tests/sim/exhaust/RadiateTest.cpp`, [exhaust][engine][radiate][part-2]): first.json's tail bore
  stated at 45 mm and typed to 60 mm at 4 s. The sharpest corner over the next 5 s against the same engine left
  alone reads 3.26 times, against a bound of 6. With the tip's open ends it reads 23.2 times and fails (measured on
  0be0dd71). IE-X's control, with the impedance moved every sample, reads 5.9.
- **Typed tail bores** (measured on 0be0dd71): first 24.6 → 3.15, hot-vee 12.7 → 1.45, roadster 4.29 → 1.37.
  **Not yet measured:** what is left in first's 3.15 against the listening case's limit of 3.
- **Dev tier** (`ctest --preset dev`): 986/988, as predicted; the reds are host.sim.bakes (:1399) and host.sim.cases
  (:636–637), the stale tables.
- **Nightly, run on purpose** (label `^nightly$`, `-R '^host\..*nightly|^combo\.nightly'`, 24 entries): 24/24, as predicted (the base's own nominal draw: no drive edits a bore). host.sim.nightly :993 passes.
