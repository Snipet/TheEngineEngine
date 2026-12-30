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

- **A lower bound (23 Dec, the lead's ruling on g-filter-order's census):** "306 of 306 identical" below means
  nothing moved in the hash's 3 s (a start, 1 s idle, 1 s full pedal, 1 s off, free). IE-X's longer drives were not
  run against this patch for a census, so far as I know.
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

`docs/handoffs/patches/g-solve-open.patch` is now sha256 `1fd397ae029cc4241d8e1a3033dd9f855b983e313afe66e4b89bec6391ab863c`
(it replaces `861ac21f…`, `384095ae…`, `fd920df4…` and `1751a3c3…`; the last sections say what changed). Two commits on `07ed2611` (sim `5a71fa80`, the tip with the default-0 patch and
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

## Refiled a third time: the older tail's bore read back (the lead's ruling of 11:54:50)

The patch is now THREE commits on `07ed2611`:
1. the mend, unchanged;
2. `tel.exhaust.tailD`, a read-only telemetry field of its own: the bore of the tail's open end as it runs (the older
   exhaust's first tail; under the builder its first open end's pipe, `XNet::openD`), appended at the end of the
   exhaust's section;
3. the case.

After `git am`: sim `afc2e329`, tests `3b982cb0` (the case's commit amended: below).

- **The field changes nothing it is not asked for.** [.simhash] with the parts, 306 of 306 identical against the mend
  without it (sim `9e3a0d34`), predicted first. Listed in `docs/models/exhaust.md` beside `openEnds` (no page lists
  every telemetry field; `tests/host/schema.snapshot` holds no telemetry). OWED: C's word that nothing in the host or
  tools reads the exhaust's telemetry by count or position (asked 12:10).
- **The case now requires, with the bounds stated before the run:**
  - the engine's bore read back at 1.12 times;
  - the older tail's bore read back at what the new size owes it, (1.12²)^0.45 = 1.1074 times (the pipes follow the
    swept volume as its 0.45th power, `sizesInPlace`), within 0.5 %. Measured 50.00 → 55.17 mm, 1.1035 times, the same
    dragged and typed; the engine left alone, its tail unmoved;
  - the dragged sound's energy more than 1 % from the engine left alone (245.8 against 202.7);
  - the dragged corner under 6 times the engine's own (2.28).
- **VER-F's breaks, run again; each fails:**
  - the write taken out: RadiateTest.cpp:171;
  - the tail's glide frozen in `pipesGlide`: :175;
  - the older half taken out: :180 (23.99).
- The exhaust, ref.null and exhaust-view entries on this tree: 52 of 52. Lint: ok.

### The field read back under the builder too (VER-F's two small ones, 12:27)

- Under the builder `tel.exhaust.tailD` was read by no case: making `XNet::openD` return 0 failed nothing. The builder's
  radiate case now reads it back (bound stated before the run: within 0.1 mm of the bore written): 45.00 mm left alone,
  60.00 mm after the typed bore. With `openD` made 0 the case fails at RadiateTest.cpp:144.
- The older tail lands at 1.1035, 0.35 % under (1.12²)^0.45 = 1.1074. By reading (not measured), this is the swept
  volume's clamp at the layout's (`kPipe = max(scale, 1)^0.45`): the stated 82.5 × 92.8 mm sit some 0.8 % under
  first's own swept volume, so the first part of the bore's rise owes the tail nothing.

## The older exhaust's half held by itself (24 Dec 05:02Z, the lead's ruling of 04:58): `g-solve-open-older-held.patch`

Tests only, for the next `ui/`-`tests/` round. One commit, sha256
`a68ef04b08909dd86110bbcb8edd132410e4ae8d500211a615f08688e0601bb8`, on the branch's tip `5d99c215` (where this patch's
first three are): tree `347e14eb`, tests `3e02771f`, sim `108c8099` unchanged (`git am` checked on a fresh tree).

IE-1's measures and VER-E's breaks: with N1's pipes' ramp in, the older-exhaust case read 1.92 against its 6 with
`exhaust.fm`'s half taken out (21.10 only with the ramp cut too): the half could be lost with every case green.

- **The case**, "an engine bore typed on the older exhaust, its tail moved 8 times faster than the ramp, is not heard as
  a tick" (`RadiateTest.cpp`, [exhaust][engine][radiate][part-2]): `first.json` on the older exhaust, the bore +12 %
  typed at 4 s; once the engine's own ramp of the tail's bore runs, its time is advanced 7 × 16/48000 s more each
  control step (the case plays 16-sample chunks then), so the tail moves in some 0.25 s, the factor 8 stated before
  the run; the pipe's ramp at its own pace. Bound under 6 times the engine's own corner, stated before the run.
- **Measured:** with the half 3.31; with it taken out 26.22 (fails at `:246`). Predicted 2 to 5 and 10 to 60: held.
  `[radiate]` 3 of 3; lint ok.
- **A miss on the way, kept:** the tail landed in ONE control step reads 1454 times with the half and 5158 without (I
  had predicted under 3 and over 10). The half takes three quarters of it; the rest is, by my reading, the older
  exhaust's own junction before the tail. So a much shorter ramp would click on the older exhaust with the half or
  without it until that junction is mended (for N1's ramp table). The one-step form is kept in G's scratch for the day
  the junction's mend lands (the lead's (b)).
