# U2: TUNE's rows the engine does not read (proposal, 10 Dec)

The lead's item (TUNE opened to U2 by name): under the reference ECU, TUNE shows every setting of ECU model Maps, which
the engine does not read: the confusion the owner asked to remove on ENGINE. Proposal only; nothing of it is built.
`sim/` read at tip 3605efe7, not changed. Every reading below is to be proved by case T1 on the model, not trusted.

## 1. What the engine reads, by the sim's own code

**The switch.** `Ecu::control` (sim/ecu/ecu.fm:299-306) runs the reference's `control0` always and `control1` (the whole
Maps ECU, `Ecu1` in sim/ecu/ecu1.fm and its modules limiter.fm, launch.fm, overrun.fm, knockctl.fm, idle.fm,
traction.fm, maps.fm) only under `model1()` (ecu.fm:117-120: `spec->model == 1`). `Ecu1::control` (ecu1.fm:157) is the
reader of the blocks below (ecu1.fm:165-198).

| TUNE rows (`ecu.` …) | Read when | By the code |
|---|---|---|
| `limiter.kind`, `.soft`, `.retard` | Maps | ecu1.fm:180-181 (`limiter.control`, inside `control1`) |
| `limiter.speed` | Maps | ecu1.fm:179; the redline, ecu.fm:127 under `model1()` (u2-rev-limits.md) |
| `launch.*` (on, speed, retard, flat-shift) | Maps | ecu1.fm:182-183; the car's launch, engine.fm:953 (`spec.ecu.model != 0 && launch.on`) |
| `traction.*` (on, slip target, pit limiter) | Maps | ecu1.fm:185; the car's traction, engine.fm:953 (`spec.ecu.model != 0 && traction.on`) |
| `overrun.*` (fuel, retard) | Maps | ecu1.fm:177, 231-232 (the overrun cut, its fuel and its retard) |
| `knock.*` (on, step, most, recovery) | Maps | ecu1.fm:191; the sensor, combustion.fm:447-451: under the reference a fixed 1.5 degrees a knock to 15 |
| `idle.*` (cold fast idle, idle speed) | Maps | ecu1.fm:165 (`idle.speed`) |
| `antiLag.*`, `nitrous.*` | Maps | ecu1.fm:187-190; their outputs only under `model1()`, ecu.fm:467, 472 |
| `maps.*` (seven maps, their formula switches, the knock limit) | Maps | baked into `one.maps` (ecu.fm:414-420); each output read only under `model1()` (ecu.fm:444-460) |
| `timing` | always | engine.fm:1708, into every charge (combustion.fm:94-104, 147, 362, 434) |
| `starter` | always | engine.fm:1710, 851 |
| `pops` | **reference ECU, petrol, fuel model 0 only** | engine.fm:1709 → `comb.charge(…, set.pops, …)`; but `charge` hands it on only on the reference petrol path (combustion.fm:109, 129-131): a diesel goes to `chargeDiesel` (:96-99) and Maps or fuel model 1 to `charge1` (:101-104), neither of which takes it. Under Maps the pops are the Overrun block's. |
| `governor`, `droop`, `highIdle`, `ratedSpeed`, `fuelBoost`, `afc`, `engineBrake`, `brakeSwitch`, `brakeValve`, `brakeMin`, `exhaustBrake`, `exBrakeSwitch` | **a diesel** (`fuel.kind` 1), either ECU model | sim/combustion/heavy.fm:189 (`on = fuelUse != 0 && (governor || engineBrake || exhaustBrake)`: nothing of it on a petrol engine); engine.fm:526, 1692 (rated speed, only when `fuelUse != 0`) |
| `model` | always | the switch |

**The reverse case (rows Maps ignores):** `pops`. Under Maps the engine does not read it (the Overrun block sets the
overrun's fuel and its retard, whose late burns are the pops). Nothing else of the reference's is ignored by Maps:
`timing` and `starter` are read under both.

### Pops under Maps, sourced (the lead asked for this one most carefully)

What makes the overrun's pops under Maps: unburned fuel let into the pipe and lit there, through the fuel account
(combustion.fm:470-491, `ecu->one.account`), which runs only when the pipe burns (`pop[0].burnPipe != 0`). That needs:

1. **the builder exhaust**: `exhaust.model` 1; the reference exhaust clears `burnPipe` every 16 samples (exhaust.fm:763-768);
2. **its Bangs on**: `exhaust.bang` 1, "Burned in the pipe", the default (slots.fm:1883 `bangSet(sp->bang)`, exhaust.fm:1591);
3. **fuel that reaches the pipe unburned**, from one of Maps' own blocks: the **Overrun** block's fuel (`ecu.overrun.fuel`,
   a share of overrun firings fuelled and burned `ecu.overrun.retard` late: ecu1.fm:46-47, 231-232); a **spark-cut limiter**
   (`ecu.limiter.kind`); **anti-lag** (`ecu.antiLag.*`).

So the note under the section, for a Maps build: "POPS: UNDER MAPS THE OVERRUN BLOCK'S FUEL MAKES THEM, BURNING IN THE
BUILDER EXHAUST'S PIPE (EXHAUST MODEL BUILDER, BANGS ON)". With the reference exhaust it says that no bangs are burned at
all ("...: SET THE EXHAUST MODEL TO BUILDER").

**Were the 73 Maps builds meant to pop?** Read in their files:
- 65 state Pops above 0 (63 at **0.1**, one 0.5, one 1.0; Pops' default is 0.3, so 0.1 was chosen, not left); 8 state 0.
- **None of the 73 states any Overrun fuel** (all at the default 0): under Maps none of them makes overrun pops.
- 33 of the 65 run the **reference exhaust**: no fuel burns in their pipe at all under Maps.
- Other routes to bangs: 2 have a spark-cut limiter, 2 anti-lag.

So the 65 look meant to pop a little on the overrun (0.1), and under Maps they do not. That is a content (or a sim)
question, not the page's: either those builds state their overrun as Maps reads it (an Overrun fuel), or Maps is to honour
Pops. Named for the lead and the owner; the page only says the truth of the engine as it is. (A file read; T1 is the run
that proves Pops moves nothing under Maps.)

## 2. Checked on the shipped builds (the files, 306 with a spec, at 3605efe7)

- Reference-ECU builds stating any Maps-only block: **0** (so leaving those rows out under the reference hides no value
  any shipped build set).
- Builds stating `pops` where it is not read: **82** (73 under Maps, 9 diesels). These are values a person sees on TUNE
  and changes to no effect today.
- Files stating diesel rows with no diesel fuel: **3**, and none is a petrol build: they are tune part files for diesel
  engines with no fuel section of their own (`parts/tunes/diesel-20-common-rail.json`: governor, ratedSpeed, fuelBoost;
  `parts/tunes/pickup-diesel-67-inline-six.json`: those and exhaustBrake, exBrakeSwitch;
  `parts/tunes/tractor-15-inline-six.json`: those and engineBrake, brakeSwitch). Nothing for P to tidy.
- The 9 diesels stating Pops (all under the reference ECU) state **0**: the value does nothing either way
  (combo/findings/x021-diesel-boost-vehicle, combo/large-diesel, diesel-marine-v12, diesel-mechanical-classic,
  diesel-pickup-tuned, diesel-v8-truck, large-diesel, truck-15l-six-bobtail, truck-15l-six). Nothing for P to tidy.
- N1's `n1-pops-seam.patch` (the pipe's burns under Maps) **has landed**: its commits 991a00d3 and 2470f87c, then 682ba1fe
  (25 Nov), are in today's sim; the patch file no longer applies either way because 682ba1fe changed `release()` after it.
  The Pops section above was read from the sim with it in, so it stands as written.
A file read, not a model run: T1 below is the proof that these rows are dead.

## 3. Proposed: what the page does

One function in TUNE's files, `ecuRowsNotRead(doc)`: each `ecu.*` path not read in this state, from the table above, by
three facts only: the ECU model, the fuel's kind, the fuel's model. TUNE's generated `ecu` page:

- **Left out** (`sectionOmits`: no row; the frame writes its `absent` line, the search still finds it, the every-field
  check counts it as said), with **one line under the section** (`sectionNotes`) for each reason that applies, in TUNE's
  words:
  - reference ECU: "THE REFERENCE ECU HAS ITS OWN LIMITER (AT THE ENGINE'S REDLINE), IDLE, OVERRUN CUT AND KNOCK RULE.
    SET THE ECU MODEL TO MAPS FOR THE LIMITER, LAUNCH, TRACTION, ANTI-LAG, NITROUS, KNOCK CONTROL AND THE MAPS."
  - not a diesel: "THE GOVERNOR AND THE ENGINE AND EXHAUST BRAKES ARE A DIESEL'S."
  - Pops not read: "POPS: UNDER MAPS THE OVERRUN BLOCK SETS THEM." / "POPS ARE A PETROL ENGINE'S." / "POPS: THE
    PHYSICAL BURN (FUEL MODEL) LIGHTS ITS OWN."
- **Not "shown and marked":** a dimmed row a person can still turn is the confusion we are removing; the sidebar's rule
  (only what the engine reads is a row) is kept for TUNE too.
- TUNE's `inspectorKey` follows the three facts (it already follows the ECU model and the redline in u2-revlimits.patch),
  so the page is made again when they move.
- A left-out row says its own reason only through the frame: the frame writes "Not read by this build." for every
  `sectionOmits` path. If the lead wants the search to answer "Read under ECU model Maps" per row, that is one change in
  U1's frame (an omit with a reason); named, not worked around.
- **TUNE's stage** (the map list and its editor) under the reference ECU: the maps are not the engine's. Proposed: one
  line over the list ("THE REFERENCE ECU DOES NOT READ THESE MAPS: SET THE ECU MODEL TO MAPS"), the editor kept (the
  owner may set a map before switching). U4's stage: for the lead to rule; not in this change unless ruled.

## 4. Cases

- **T1, the reading proved on the model:** a petrol and a diesel shipped build, each under each ECU model (and the petrol
  under fuel model 1): every `ecu.*` field in turn moved within its range (a switch flipped), the model run a fixed
  number of blocks over a fixed script (bench, a throttle step past the limiter's speed, a lift for the overrun, knock
  provoked by timing), its outputs (the crank's speed, the torque, the sound's samples) compared bit for bit with the
  untouched run. A row `ecuRowsNotRead` calls dead moves nothing; a row it calls live moves something in at least one
  run, else the case names it ("not reached by the script") instead of passing it. Fails under: a dead row called live
  (e.g. pops under Maps), or a live one called dead (e.g. timing under Maps).
- **T2, the page:** the four states (reference/Maps × petrol/diesel): the left-out rows are not on TUNE's page and are in
  `AppFrame::fieldsNotRead()`; the notes are the ones above; the frame's every-field check holds.
- **T3:** no build changes value on load or when its TUNE page is opened (the shipped builds).

## 5. Goldens

TUNE's view goldens (`tune.stage`, `tune.stage.dpi1`, `tune.large`, `tune.large.dpi1`, `tune.paper`) come from
TuneDemo's document, which has `ecu.maps.*` and no `ecu.model`: no ECU model is read as Maps, so nothing is left out and
these are predicted not to move (to be shown by `tee-view-tests all` on the change). The frame's real-Spec pictures
(`build.frame`, `build.rows.pictures`: pictures, not goldens) will show the shorter TUNE page. Any golden that moves is
U4's: listed with its command for the lead, not blessed by me.

## 6. Built (10 Dec, after the lead's rulings of 21:17 and 21:32): `docs/handoffs/patches/u2-tunerows.patch`

**The rule** (ruling 1): a row is left out only when a choice made elsewhere stops the engine reading it: the ECU model,
the fuel's kind, the fuel's model. `tune::ecuRowsNotRead` (ui/views/tune/TuneRows.h), each rule naming its reader:
- reference ECU: the Maps ECU's blocks (limiter, launch, overrun, knock, idle, traction, anti-lag, nitrous, the maps,
  over-boost);
- not a diesel: the twelve diesel rows and the seven behind the diesel's own switches (exhaust brake's pressure and leak,
  the full-load curve, the torque and power ceilings);
- Pops: under Maps, on a diesel, under fuel model 1;
- a diesel under Maps: the limiter's kind, soft band and soft retard ("a diesel's limiter cuts fuel"); its speed stays.
Rows behind a switch on their own page stay (Maps' tables behind their formula switch; the diesel's rows behind its own
brake and governor switches). A document without `ecu.model` (a view's stand-in) leaves nothing out.

**TUNE:** `sectionOmits("ecu")` is that list; `sectionNotes("ecu")` is the redline's line and one line a reason, cut
short so the ECU's rows stay above the fold at 1100 x 700 (looked at; out/ui/u2-tune/, not committed). The map list
under the reference ECU ends with "NOT READ BY THE REFERENCE ECU: SET THE ECU MODEL TO MAPS"; in the narrow layout (no
list) the map frame's title says "NOT READ BY THE REFERENCE ECU". The editor is kept. TUNE's inspector key follows the
three facts and the exhaust's model (the Pops note names the builder exhaust).

**T1 (a), fast, `ui.build.tune` (its own default-tier group, some 17 s):** six states (petrol: reference, Maps,
reference + fuel model 1, Maps + fuel model 1; diesel: reference, Maps). Per state one run with every left-out row
moved at once, their gates open, against the same gates untouched: 314 left-out rows, none moves the engine. Broken
once: `timing` left out under the reference ECU: the case names `ecu.timing` in the three reference states.
**What (a) cannot see:** two left-out rows whose effects cancel to the bit (not credible); a row dead in these six states
and live in a seventh (another build's state); a live row the script does not reach (that is (b)'s).

**T1 (b), nightly, `ui.build.tunenightly` (label nightly, some 400 s):** each shown row moved alone, its gate open in
both runs. 280 shown rows run; **222 not reached by the script**, each named by state in the case (`kNotReached`, its
count may only fall; a listed row that starts to move fails, so the list stays true). Behind a button, a mode or a
condition the script does not make: launch (its button), traction and the pit limiter (drive mode), nitrous (its button),
knock (knocking), over-boost, the diesel's brakes (their switch), the full-load curve's speeds and the ceilings (governor
2). **Two open questions this run raised, for the lead:**
1. **Maps' tables do not move the engine even with their formula switch off** (each table's every element moved, its
   `…Auto` 0 in both runs), in all three Maps states. Either the script's run never reads them (a bake step, or the table
   read only from a key T1 does not set), or they are dead there. Not decided by me; they stay shown (ruling 1) and
   listed as not reached until read in sim/.
2. **On a diesel under Maps nearly every Maps block does not move the engine** (idle, overrun, anti-lag, nitrous, knock,
   the maps). Some are likely dead on a diesel (a spark map, knock control); the governor may override others. A rule for
   them waits on reading sim/ (the diesel's governor against `Ecu1`), as the redline's did.

**T2, `build.tune.rows.page`:** four states; the left-out rows are on no page and in `AppFrame::fieldsNotRead()`, the
kept ones on a page, every field shown or said, each state's note present (the diesel under Maps: its limiter's and
Pops'). Broken once: `sectionOmits` returning nothing: 166 failures (each left-out row "on a page or not said").
**T3, `build.tune.rows.untouched`:** 306 shipped builds opened on TUNE: no field moved.

**Goldens:** none moves (`tee-view-tests all`: TuneDemo's document has no `ecu.model`). R4 (`build.engine.redline.views`)
restated on its property: under Maps the limiter's speed is shown and the note says the trim is unused (TUNE now leaves
out other rows under Maps, the diesel's).

**What reads clumsily** (for U1's omit-with-a-reason): a search for a left-out row answers "Not read by this build." (the
frame's fixed words), not its reason; the reason is in the notes at the page's head. The notes are amber, the colour of a
warning, for what is a statement of fact.

**The CMake lines** (tests/ui/CMakeLists.txt, J2's): `build.tune` and `build.tunenightly` added to `TEE_BUILD_GROUPS`,
the second labelled nightly. Asked of J2 through the lead.

## 7. The second commit (10 Dec, the lead's rulings of 22:36, 22:46 and 22:49): `docs/handoffs/patches/u2-tunerows-maps.patch`

**Maps' tables (question 1 of section 6, the lead's read, verified):** `Maps::read` (sim/ecu/maps.fm:131-136) gives the
formula when `automatic || map->nx < 1 || map->ny < 1`: a table is read only once it has axes, which the bake writes.
- **T1 (b)** gives each moved map four speeds and four loads in BOTH runs: the spark table and more now move the engine;
  `kNotReached` fell from 222 to 203 (by the diesel rows below, to 185; by the telemetry now compared, Maps' anti-lag band and overrun retard move: 183).
- **In the app (the lead's question iii):** TUNE's switch writes the switch alone (SwitchPort::setValue01); on a build
  whose map was never baked (turbo-four's spark: nx 0, ny 0) the list said "table", the "FORMULA IN USE" note went, the
  editor showed no cell, and the engine went on reading the formula. Nothing could be edited, so no edit was lost; but
  the page said "table" of a formula. **Mended:** `tune::mapTableRead` (the switch off AND the axes); the list says
  "formula: no table yet", the note "NO TABLE YET: the ECU reads its formula until BAKE makes the table." **T4**
  (`build.tune.notable`): the rule false with no axes, the model agreeing (the table's every element moved: the engine
  does not move), true with axes. Broken: the rule without the axes: T4 fails.
- **Can the host make ONE map's table from its formula, touching nothing else?** Read (host/ and ui/, not changed):
  `ctl.bakeMaps` (a counter, host/include/tee/SimHost.h:73) makes the simulator write every map's formula at its
  breakpoints into the Scope (sim/ecu/ecu.fm:414-420), a read-out, not the build; TUNE's `copyBake` (TuneWorkspace.cpp)
  then copies the SHOWN map alone into the document, its axes and values, and turns its switch off, in one gesture.
  No other map and no other value is touched. **So yes:** TUNE asking for the bake when the switch goes off on a map
  with no table is a third commit of its own (the bake is asynchronous: the switch would wait for it, as BAKE does).
  Nothing is asked of C.

**U4's findings in the first commit:**
- **(a)** the narrow map frame's title said "NOT READ BY THE REFERENCE ECU" on every map, Wastegate duty (boost.duty)
  included. Now only when the shown map's own path is not read (`tune::ecuRowRead`). Each row of the wide list says the
  same of itself ("not read (reference ECU)").
- **(b)** the list's feet (the reference ECU's line; "N more maps not in this build") sat at fixed places while the rows
  ran down to the list's foot: on a short list they met. Now the feet are anchored at the foot and the rows stop above
  them. **T5** (`build.tune.stage`): on a real Spec at 1600 x 700, 760, 820, 900, 1000 no text of TUNE's stage meets
  another (the view tests' text-collision check, copied); in the narrow layout Wastegate duty's stage is the same under
  either ECU, the spark map's is not. Broken: the title on every map (fails :608); the rows down to the foot (fails :584
  at 700, 760, 820).
- **Goldens:** `tune.large` and `tune.large.dpi1` move (TuneDemo's "1 more map not in this build" now at the list's foot);
  made again in the patch. Before and after side by side: `out/ui/u2-tune/goldens/tune.large.before-after.png` (not
  committed). The others do not move.

**D2's diesel under Maps (the lead's ruling):** left out with their reason in a diesel's words ("A DIESEL: NO SPARK,
KNOCK, LAMBDA OR OVERRUN CUT TO SET; ITS LIMITER CUTS FUEL, ONLY ITS SPEED."): the overrun block (ecu.fm:369-376), knock
control and the spark and lambda maps (combustion.fm chargeDiesel reads none). Anti-lag stays shown (read; lit only with
the housing over 750 K, machine.fm:1023: a state of the run), on `kNotReached`.

**X's examination of T1 (a), its four mends** (docs/handoffs/x-examines-c-sources-u2-t1.md):
1. A gate is never among the rows moved in the run it gates: the rows behind the gates are moved with every gate open;
   the gates themselves (left out too) are moved in a run of their own.
2. Both channels, every sample, are hashed.
3. The telemetry a row could move without moving the sound in 4 s is compared bit for bit each block: the engine's
   torque and speed, the boost, the lambda, the spark asked.
4. A left-out row the script does not reach is proved by neither run: such rows are counted apart, each block with its
   reader (`kReaders`), and the case's line says both counts: **"6 states, 332 rows left out: 85 proved by a run; 247
   proved by the read of sim/ alone"**; the second may only fall (`kByReadMost`).
**What T1 (a) cannot see, in X's words:** see X's page; in short: two left-out rows whose effects cancel to the bit; a row
dead in these six states and live in another; and, before mend 4, a left-out row the script does not reach (X built it:
Maps' launch block mislabelled "not read" under Maps passed). After the mends that mislabelling still passes the run (the
launch button is out of the script's reach), and it is now COUNTED among the rows proved by the read alone, not by a run.

## 8. The third commit (10 Dec, the lead's GO to build, 23:26): `docs/handoffs/patches/u2-tunebake.patch`, not pushed

The formula switch on TUNE's stage, turned off on a map with no table (no axes), asks the bake for that map
(`TuneWorkspace::bake`: the host's `bakeMaps`, then `copyBake` copies the shown map's formula in at its breakpoints and
turns its switch off, one gesture) and writes nothing itself; with no bake to be had, nothing is written and the page
says why. A map that has its table turns off as before. The knock limit and the wastegate are not the ECU's formula to
bake: their switch is unchanged. **T6** `build.tune.bakeswitch`: on turbo-four under Maps, the spark map's switch pressed
off with no table and no bake (the rig has none): stays on, the map unchanged; with its table: off. Broken: the switch
written off whatever the table: T6 fails (:708). Not covered by a case: the bake's own path through the host (only the
running application has `bakeMaps`). **Not changed:** the inspector's own page for a map (`switch …Auto "TABLE"
"FORMULA"`, a generic switch row) still writes the switch alone; a row that asks the bake is the kit's (an action), named
for the lead.
