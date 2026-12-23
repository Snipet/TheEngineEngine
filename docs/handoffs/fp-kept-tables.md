# FP: a kept table

*Package FP, 23 Dec 2026, 19:50 UTC. The page before the patch, on the lead's ruling of 19:46 and the integrator's
specification. Nothing is built. READ is from the source at 0987d35c, MEASURED is mine on the Linux container, PROPOSED is for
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
- **What a person sees:** nothing new. TUNE says "baked", as for any current table. PROPOSED: leave it so; the record is for us.
- **A build a person saved** from a kept build carries the record and is current. One saved before the update is stale and is
  baked or checked by the application, as today.

## 4. The measure and the tool

**The tool** (`tee-dyno --keep`): given X's simulator folder, Y's, and the builds. It
1. checks that X's folder hashes to the program that the stored keys were made from, and refuses otherwise;
2. measures the bake's own points on X and on Y, seven copies each (P's nudges): for the knock limit every pedal and boost step
   at every speed, WITHOUT the bake's pruning, which is itself decided by the coin; for the cam every advance at every speed, on
   the shipped knock table;
3. judges each point on mean retard, torque, load and validity;
4. writes a report, and the records only for builds that pass. One that does not pass gets none and is named.

**The judgement (PROPOSED; P is asked):** at a point, Y's median lies inside X's seven, and X's median inside Y's. Some points
will miss by chance, so the number allowed comes from a null measured first: X against X on seven other nudges. **A point whose
spread is over a cap is NOT JUDGED, never "equal",** and a build with too many of those is refused.

**Cost (JUDGEMENT):** P's 217 bake chains took 75 minutes at 4 jobs. This is as many copies on each of two programs, unpruned, so
some hours. A window can run it overnight.

**Never by hand:** the report is committed beside `bake-maps.json` (both programs' hashes, the bake's version, each point's two
spreads, each build's verdict). A case fails any record in a shipped file that the report does not hold with a pass.

## 5. The cases

| case | fails when | entry |
|---|---|---|
| a table kept from X for the running program is current; with `for` another program, or `from`, or `key` changed, it is not | any of the three checks is dropped | `host.sim.bakes` |
| an edit of a field in the key makes it stale, undone it is current; the same through a save and a load, and a tune part put on its own engine | the record is trusted without the key, or lost | `host.sim.bakes` |
| every shipped record is in the report, passed, for the running program | a field written by hand, or an old report | `host.sim.bakes` |
| the judge: equal readings pass; a shift past the spread fails; a point too wide to judge is not counted as equal | the judgement is loosened | `host`, no simulator |
| the tool on a simulator planted to move knock (the octane index's K, as the verified reuse's case plants it) refuses; on one that moves only the listener it keeps | the measure is not made, or cannot see | nightly |
| the shipped tables' own cases (`EngineTest.cpp:1422`, `:1423` and the held steps) pass on kept tables | | `host.sim.bakes`, `host.sim.cases` |
| GARAGE and TUNE show a kept table as baked, start no bake, and leave the build saved | the application asks another question than the two functions | `shell.app.garage` |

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

## 7. To rule on

- **For the lead:** at most 57 content files change by one entry each. The other way is one file of records in `content/`, looked up
  by key: no build file moves, but the host must then find and trust a second file, and the currency test needs more than the
  build and the program. I propose the entry in the build, as ruled.
- **For P (asked):** the raw points of the 31 by 7, the tolerance, the cap, the pruning.
- **For the integrator (asked):** what else the cases must break, and what it needs to see at the window.
- **For C, once the first two are answered:** the record's place in `Build`, and the two currency functions.
