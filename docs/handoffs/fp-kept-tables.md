# FP: a kept table

**SHELVED, 23 Dec 21:36 UTC, by the lead.** No simulator change that waits needs it: by P's rehearsal the fourth window's stack is identical in the bake (31 of 31
knock first stages, 14 of 14 cam printouts) and goes with an ordinary bake, and `g-wall-switch`, the one hoped for, is refused on 8 builds. `fp-kept-host-v2.patch`
stays filed with its two GOs and is not landed; the judge and the tool are not built. **If a mend arrives that the measure would keep, owed:** the tool (section 4) and the
cases at the end of section 8, and the whole tier again on the tip of that day. **Ruled for the tool:** P agrees to seven copies on each program and means within max(3 pooled s,
floor); a point is NOT JUDGED over a pooled s of 0.25 deg, 0.02 atm or 1.5 % of the torque, and a build is refused with over 10 % of its points not judged; the null (X against X on seven
other nudges) sets it, and P ran it (`p-kept-tables.md` section 6, P's measure): 1 false failure in 2706 points, where I had reckoned 0.85, but 8 knock tables refused by the caps on
today's simulator against itself, so with today's bake those 8 cannot be kept; the tool reads the results at full precision, not the bake's printout.

*Package FP, 23 Dec 2026, 19:50 UTC; section 4 and the cases revised 19:51 on P's measure and the integrator's fifteen breaks. The page before the patch, on the lead's ruling of 19:46 and the integrator's
specification. THE HOST'S HALF IS BUILT AND FILED (section 8); the judge and the tool wait for P's answer. READ is from the source at 0987d35c, MEASURED is mine on the Linux container, PROPOSED is for
the lead, C and P to rule on.*

**The need.** A baked table's key holds a hash of the simulator's source, so any change under `sim/` makes every shipped table
stale. The bake does not yet decide steadily (`p-bake-coin.md`), so baking again throws the tables anew. A table is **kept**
when it was baked on simulator X, simulator Y is running, and it has been measured that Y gives the bake the same readings.

## 1. Where the key and the currency test live (READ)

- `host/src/Bake.cpp`: `knockKeyOf` (line 924) and `camKeyOf` (131) hash the program (`Sim::sourceHash()`, 64 bits), the bake's
  version and the build's own fields that move the table, down to 31 bits. The cam's key also holds the knock's base key.
- `knockLimitCurrent` (978) and `intakeCamCurrent` (173): the Auto switch is off and the stored key equals the one worked out
  now. Everything else asks these two: the service (`consider`, `see`, `takeAndApply`), `tee-dyno`, the tests.
- MEASURED: 29 whole builds carry tables and all are current on sim 5a71fa80 (28 archetypes and `first.json`; 15 of them a cam
  map too). 28 files of `parts/tunes` carry the same keys and never read current alone: the key is the whole build's.
- The economy program has another hash (its define is in it), so shipped tables are stale there today. Keeping does not change that.

## 2. The rule (PROPOSED)

A table is current when its stored key is the running program's, as now, **or** when the build holds a record for that table with
all three of these true:

1. the record's `key` is the stored key;
2. its `for` is the running program's `sourceHash()`;
3. the stored key equals the key worked out from this build's fields with the record's `from` in place of the program's hash.

(3) is what makes it safe: the key is checked against X, not taken on trust. It follows, with no code of its own, that:
- **a person's edit** of any field in the key makes the table stale, and undoing it makes it current again, as today;
- **the next simulator change** makes it stale again, since `for` is then another program;
- **a new version of the bake's rules** makes it stale, since the version is in the key;
- **a new Spec field** in the key's sections, unless it is one the key leaves out at 0, makes it stale: X's key is no longer
  what is stored. Such a window has to bake.

The functions take the program's hash as a number; `sim/` is not touched, and no Spec field is added.

## 3. The file

A top-level entry beside `name` and `sources`, not in `spec`:

    "kept": { "ecu.maps.knockLimit": { "key": 584825748, "from": "64f5c7defe784363", "for": "<Y>" },
              "ecu.maps.camIn":      { ... } }

- **Bytes:** in a build file only this entry is added; the tables, keys and every other byte stay. At most 57 files (the 29 and
  the 28 tune parts). `bake-maps.json` and `generate.py` carry it too, as they carry the keys, so the generated files stay
  generated. `content/builds` is a counted tree, so its hash moves.
- **An older application** ignores the entry (READ: `Build::load` reads only the entries it knows), finds the table stale, and
  bakes, as today. If it saves the build, the entry is lost.
- **In memory** a Build remembers every record it has read, and `save` writes only those whose `key` is the one stored now. A
  record is a fact about that key, so holding one too many is harmless, and undoing a load needs no journal entry. It is not in
  `Build::hash()`: no curve's cache moves and no file becomes unsaved.
- **What a person sees:** GARAGE nothing new. For TUNE the integrator asks for words that say the table is kept; a person can do nothing
  with that, so I would leave "baked". FOR THE LEAD: words mean a small change under `ui/` as well.
- **A build a person saved** from a kept build carries the record and is current. One saved before the update is stale and is
  baked or checked by the application, as today.

## 4. The measure and the tool

**The tool** (`tee-dyno --keep`): given X's simulator folder, Y's, and the builds. It
1. checks that X's folder hashes to the program that the stored keys were made from, and refuses otherwise;
2. bakes each build on X and on Y, **seven copies on each** (P's nudges: the rod length, on a rotary the displacement, by 0, ±1e-6,
   ±3e-6 and ±1e-5), and keeps the readings the bake itself took, at its own grid, from its own result (`KnockBakeResult::measured`,
   `CamBakeResult::torque`): nothing is copied from the bake's code. The cam is measured on both with the old tables applied;
3. judges each point (P's quantities: load, mean retard and torque for the knock limit, torque for the cam). A point measured on one
   simulator only fails, unless the copies themselves show it both ways;
4. writes a report, and the records only for tables that pass. One that does not pass gets none and is named.

**The judgement (P's, with one change PROPOSED).** P's floors stand: 0.1 deg, 0.005 atm, 0.3 % of torque. P's rule is one new reading
within 4σ of seven copies' mean. σ from seven copies is itself uncertain, which makes the tails far heavier than a normal's. RECKONED
by simulation on normal noise, for P's 9000 tests:

| rule | points that did not move, failed | a real shift of 4σ at a point, caught |
|---|---|---|
| one reading, 4 s of seven copies (P's) | 86 | |
| one reading, 10 s of seven copies | 0.8 | 2 % |
| medians inside each other's seven (this page's first) | 1160 | |
| **seven copies on each, the means within 3 pooled s (PROPOSED)** | 0.85 | 90 % |

So the second program needs its seven copies too. Real readings are not normal (P's K1 and K2 are cliffs), so the 3 is checked on a null
before it is used: X against X on seven other nudges must fail about as few.
**A point whose spread is over a cap is NOT JUDGED, never "equal",** and a table with too many of those is refused (the caps: P is asked).

**Cost (JUDGEMENT):** P's 217 bake chains took 75 minutes at 4 jobs. X's seven are made once for each X (P's run of 19:48 is the first); Y's
seven are as much again at each window. The null is one such run more, once.

**The report** (committed beside `bake-maps.json`; the integrator's three): both programs' hashes and the git trees of `sim/`; the
build type, the bake's version and grid, the copies and the nudges; each point's two means and spreads; each table's verdict; the smallest
planted change the tool refused. `tee-dyno --keep-check BUILD` measures one build again on the window's tree and prints whether it agrees.

**Never by hand:** a case fails any record in a shipped file that the report does not hold with a pass.

## 5. The cases, by the integrator's breaks (each is tried and its red quoted here when the patch is made)

| break | the case | entry |
|---|---|---|
| 1, 3 | `for` another program than the one running: stale. A record merely being there is never enough | `host.sim.bakes` |
| 2 | `key` not the stored one, or the stored one not X's for this build's fields: stale | `host.sim.bakes` |
| 4 | the spark's record and the cam's, each alone: the build as a whole reads stale and the service asks for the other | `host.sim.bakes` |
| 5 | the build loaded on a second program: the loaded `Sim`'s hash decides | `host.sim.bakes` |
| 6 | a freshly baked table beside an old record: current | `host.sim.bakes` |
| 7, 9 | the tool on a failed measure, or with a spread missing or 0 and no floor: refuses | `host`, no simulator |
| 8 | A's record put on B: stale, by the key; and the report is by build | `host.sim.bakes` |
| 11 | a simulator planted to move knock (the octane index's K, as the verified reuse's case plants it): refuses. One that moves only the listener: keeps | nightly |
| 12 | the grid is the bake's result's, with no second copy to differ | by construction |
| 13 | GARAGE and TUNE: current, no bake asked, the build not unsaved | `shell.app.garage` |
| 14 | `EngineTest.cpp:597-637`, `:1422` and `:1423` on kept tables | `host.sim.cases`, `host.sim.bakes` |
| 15 | one comment byte under `sim/`: every kept table stale | `host.sim.bakes` |
| mine | an edit in the key, undone; a save and a load; a tune part put on its own engine; a shipped record not in the report, or the report for another program | `host.sim.bakes` |

**Three of the fifteen I would settle otherwise:**
(The integrator, 19:52: AGREED on all three, and on 4 as the table has it. In 10's place: the tool writes the records and the report in
one commit. Its three builds: turbo-four-20-gdi or first, one with a cam phaser, twin-cam-roadster-18.)

- **10 (one undo step removes the record):** the application never writes a record; the tool writes files. So there is no step to undo.
- **11 (P's rod nudge of 1e-5 as the change that must be refused):** that nudge is one of the seven copies, so it lies within the spread by
  definition, and it changes the build, not the simulator. The octane index's K is the plant instead.
- **The window's re-measured "one diesel":** the diesels have no baked table (28 of the archetypes carry a spark table, 14 a cam's). A
  supercharged or unboosted build would be the third.

## 6. What could go wrong

1. **The measure passes because it cannot see.** The likeliest failure. Where a build's own spread is wide (the turbo four at
   1786 rpm: a mean retard of 0 to 0.6 by copy), a real change of that size is inside it. Hence NOT JUDGED, and hence the tool must
   also state the smallest planted change it refuses, or a pass means little.
2. **Drift over windows.** Each keeping is measured against X, the program that baked the table, never against the last kept one, so
   small differences cannot add up unseen. X's source must still compile then; when it does not, the tool refuses and the table is baked.
3. **What the bake does not measure.** The claim is that a bake on Y would read the same, not that the engine sounds or drives the
   same. The window's other checks stand as they are.
4. **The host changes too.** The key holds the bake's version, not the host's source. A change to the host that moves readings and
   forgets the version is not seen, today or with this. The steady bake (P's and C's) must move the version.
5. **Two people in one file.** That work edits `Bake.cpp` now. This patch touches the two key functions and the two currency
   functions there; the measure goes in a file of its own.
6. **A mixed build.** The spark kept and the cam baked, or the reverse, is right by construction: each table has its own record,
   and the cam map's values are in the knock's key.

## 7. Ruled

- **The lead, 19:52:** seven copies on both programs and 3 pooled s, at the price of a second run at each window; a point too wide is not
  judged, a table with too many is refused, and the report states the smallest planted change the tool refused; TUNE's word stays
  "baked"; the host's half may start.
- **Open, for P:** the statistic confirmed, the caps over which a point is not judged, the null.

## 8. The host's half: `fp-kept-host-v2.patch`

sha256 fd288dabeee8dc96767ee5a1fccd191af0dba27bd8c467c7387b70110e72393b, base 0734c7f (in place of 287efed0: the same code, C's two conditions). `Build::KeptTable`, `keptTable`, `rememberKept`, the file's
"kept"; `tableStands` behind `knockLimitCurrent` and `intakeCamCurrent`. No shipped file has a record, so nothing a person or a test reads
changes yet.

**How long a record lives:** a Build remembers every record it has read, with no undo step. So a file with no record, opened after one
of the same tables that had it, reads current in that session, and its save then carries the record. C, 20:25, on the design (the patch not
read yet): acceptable, on two conditions, both in it: a save writes only the records of the tables the build holds now (a case for it), and
`docs/formats.md` says the session's memory beside "kept".

**The breaks, each made and seen red** (`KeptTableTest.cpp`, 3 cases, 179 assertions):

| the break | red at |
|---|---|
| 1, 3, 15: `for` not compared with the running program | 123, 124 |
| 2: the record's `key` not compared with the table's | 141, 160, 161, 216 |
| 2, 8, and an edit: the key not worked out again on `from` | 135, 136, 144, 164, 165, 172, 173, 271, 272 |
| 4: the cam honoured and not the spark | 121 and 12 more |
| 4: the spark honoured and not the cam | 122 and 10 more |
| 6: the record judged before the table's own key | 152 |
| the cam's key on `from` without the spark's base key on it too | 115 and 9 more |
| every record saved, not the table's own | 217 |
| a tune part's record not read | 237, 238 |

5 is 1's: the running program is the loaded `Sim`. 13 is `GarageLoadTest.cpp`'s new case: the application on `sim/` with a comment more
opens a kept build clean, both tables in use and no bake waited on; the same file without the records has its spark set aside.
7, 9, 11, 12 and 14, and the shipped records against the report, come with the tool.

**Run (Linux, Release):** `host.sim.bakes`, `host.sim.cases`, `host.timing`, `shell.app` garage, undo, bake, commands and entries, the headless
runs, `docs.parameters`: 20 of 20; `tee-host-tests` less the simulator's 95 cases; `tee-shell-tests` 70; lint. Not the whole tier, nightly,
tsan, macOS or Windows.

**Reviewed, 23 Dec.** C: GO, about 21:07 UTC. Its condition for landing: the whole default tier, alone, on this patch as it lands, over whichever
bake patch goes first. VER-S: GO, 21:30 (`ver-s.md`: the tier 1036 of 1036 and asan clean, on its machine). It is not landed.

**Taken for the tool's patch**, from the two reviews (none is written yet):

1. A right record remembered under the other table's path makes neither table current, both ways round.
2. A right record with `knockLimitAuto` or `camInAuto` at 1: not current. The gap is older than this patch, and it is a case's, not the code's:
   both currency functions test the switch (READ), and VER-S's probe reads a switched-off table as stale.
3. LOW: a newer record with the same key and `for` takes the older's place (a wrong `from`, then the right one: current).
4. LOW, code: among the records with the table's key a save writes the one for the attached program, else the newest. Today it is the newest
   always, so a build kept for Y that then reads a file kept for Z is current on Y in memory and, saved and opened again on Y, bakes. Its case with it.

VER-S's sixth break that passes, the record handed back with its key at 0, changes nothing: no caller reads that key.

**The whole default tier (MEASURED, Linux, Release, ctest -j3, 23 Dec 21:33 UTC):** on c010f85 with this patch, 1054 of 1054 in 1506 s. No bake patch
was under it, so it does not meet C's condition: that run is still owed.

## 9. Over C's keys (24 Dec; VER's find, by the lead)

`fp-kept-host-v2` is FILED, NOT LANDED (queued until a window keeps its tables), in no round's order, and no longer applies as it is: `c-economy-keys` moved the lines under it (`git apply --check`: `docs/formats.md`, `Bake.h`,
`Bake.cpp`, `Build.cpp`, `GarageLoadTest.cpp`). C's patch keys the tables by `Sim::bakeHash` (the rate's define left out). When this one's turn
comes it is refiled as v3 over C's keys, and takes `bakeHash` at every place it reads `sourceHash` today:

- `keyOn(...)` and the `keptTable(...)` call in `tableStands`;
- `camKeyOf`, `knockKeyOf` (both calls) and the key on a record's `from`;
- a record's `from` and `for`, in the file and in the cases; its line in `docs/formats.md`.

The case it owes: a table kept at Full stands at Economy, and is never said to be for another program; red with `sourceHash` left at any one of
those places. A record written before is still right: with no rate define `bakeHash` is `sourceHash`.
