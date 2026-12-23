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

## Refiled 23 Dec, on the third window's tip, with the older exhaust's case (the lead's ruling of 10:33)

`docs/handoffs/patches/g-solve-open.patch` is now sha256 `384095ae76bc45ecde4f96e38c939f71577620818ca8c09f96d6c7955c2338f5`
(it replaces `fd920df4…`, which replaced `1751a3c3…`; see the last section for what changed). Two commits on `07ed2611` (sim `5a71fa80`, the tip with the default-0 patch and
`n1-shape-returned` landed): the mend unchanged, then its older-exhaust case. After `git am`: sim `9e3a0d34`, tests
`e67722e7`.

- **Why a case.** VER and VER-F each took the older exhaust's half (`exhaust.fm`'s tail) away and nothing failed,
  because every case and drive ran the builder. 192 of the 306 shipped files run the older exhaust (neither
  `exhaust.model` nor `boost.model` stated). But a non-custom build has no bore to move in place: `engine.bore` is read
  only with `engine.custom` on and a stroke stated (engine.fm:502), and on `default.json` the edit changes nothing, to
  the digit. The custom V8 among them (`combo/pack/v8-custom`) idles with a corner of 0.20 to 0.24, some 2000 times
  first's, and with the half taken out its output moves by 0.01 % of its energy and its corner by nothing.
- **The build made for it.** `first.json` with `exhaust.model 0` and `boost.model 0` stated (checked in the case), its
  custom bore and stroke stated in every run (82.5 / 92.8 mm), the bore +12 % at 4 s. The corner 4–9 s over the same
  engine left alone; the bound stated before the run: under 6.

  | the corner over the engine's own | with the half | the half taken out |
  |---|---|---|
  | dragged over 1 s, on 0b92f624 | 2.85 | 31.0 |
  | typed, on 0b92f624 | 6.28 | 66.5 |
  | dragged over 1 s, on the tip 07ed2611 | 2.28 | 24.0 (fails at RadiateTest.cpp:165; :145 in fd920df4, not the :143 this page first said) |
  | typed, on the tip | 5.31 | 58.6 |

  The dragged drive is judged. The typed drive is printed, not judged, on the lead's ruling: it read 6.28 against 6
  on the first tree. It meets 6 as a check with the junction's patch: an engine bore glides `lay.pipeD` with
  `lay.tailD`, and the pipe before the tail steps its impedance once in 16 samples too.
- **Measured on the tip with both commits.** [.simhash] with the parts, through `TEE_CORE_SIM` against the tip's own
  sim/: 306 of 306 identical. The exhaust's dev entries (engine-1, engine-2, engine-all, harness): 4 of 4. Lint: ok
  (711 sources). The whole dev tier on this tip (wtS, fd920df4's trees): 999 of 1000. The one red is host.sim.bakes,
  which passes on the tip's own sim/: it REQUIREs the shipped tables "baked on this program" (knockLimitCurrent), so
  any change under sim/ makes them stale until the window's bake. It is not a fault of this patch.
- **Over the fourth window's stack** (N1's 2 s pipes beneath), the typed tail bore, median over the engine left alone
  at 75 starts: `first` 21.5 → 2.91 (22 of 75 starts at 3 or over), the roadster 3.88 → 1.39, the hot-vee 32.5 → 4.61
  (every start over 3). Dragged, every engine is under 1.9. What is left on the typed bore is neither the open end nor
  the wall switch (the refiled wall switch leaves these rows identical to the digit). My reading, untested: the
  junction with the pipe before the tail, in `network.fm`. No case claims 3 on the typed tail bore.

## Refiled again: the case holds that something happened (VER-F's breaks, the lead's ruling of 11:54)

VER-F found that the older-exhaust case passed with nothing moving: with the bore's write taken out (1.00), and with
the tail's glide frozen in `pipesGlide` (2.54). Now, with the bounds stated before the run:

- the bore is read back at its new size after both drives (within 1e-6 of 1.12 times the stated bore). With the write
  taken out the case fails at RadiateTest.cpp:161.
- the dragged run's energy from 4 s must differ from the engine left alone by more than 1 %. Measured 245.8 against
  202.7.
- nothing reads the older tail's own bore back, so with the tail frozen the case still passes (2.54; typed 4.89). The
  lead ruled sim/ stays 9e3a0d34, so no telemetry field was added. Over 24 starts VER-F reads dragged 1.40 to 2.70
  and typed 2.44 to 5.73. With the tail held still the typed drive reads 4.89 of its 5.31: what is left there is not
  the tail's. That fits the junction reading.
- the case is named for what it holds: "an engine bore dragged on the older exhaust stays under six times the engine's
  own corner at its open end".

The mend's commit is unchanged; sim/ is `9e3a0d34` and the reads of it stand. Tests: `e67722e7`.
