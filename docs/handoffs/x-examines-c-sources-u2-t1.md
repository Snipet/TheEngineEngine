# X examines C's sources patch and U2's T1 (10 Dec, the lead's ask of 22:33 UTC)

Read and run in X's scratch worktrees only; nothing under host/, tools/, ui/ or tests/ is changed on the branch.
- C's patch: docs/handoffs/patches/c-sources.patch, sha256 ee7709e5…4f10, applied on c50f4e81.
- U2's: docs/handoffs/patches/u2-tunerows.patch, applied on 29f6d3ea.

The cases that show C's faults are in **docs/handoffs/patches/x-c-sources-cases.patch** (sha256 0cc5378b843455e3…).
It adds one new file, tests/host/XSourcesProbeTest.cpp, and applies on top of C's patch. It has 9 cases tagged
`[xsources]`: 7 pass and 2 fail, the 2 below.

## C's sources: what is false

**F1. One gesture (set, a tool's source, set again): undo leaves the tool's source, and redo brings it back.**
- Failing case: "X: one gesture: set, a tool's source, set again: undo leaves no source, redo leaves none",
  XSourcesProbeTest.cpp:56 (undo) and :59 (redo).
- Recipe: `tee-host-tests "[xsources]"`.
- The cause, in the patched host/src/Build.cpp:
  - The tool's `setSource` inside the gesture pushes a source-only change: field -1, before none, after the entry.
  - The second `set` of the same field merges into the field's FIRST change (:428-438). That change had no source part,
    so `had.sourceBefore = c.sourceBefore` (:435) records the tool's entry, not "none", as the step's before.
  - Undo replays the step backwards: the source-only change puts "none" back, then the field's change puts the tool's
    entry back. So a source the field never had before the gesture is left after undo.
  - Redo, forwards, ends on the tool's entry too, though the gesture had removed it.
- The design (section 2) says "undo puts back the value and the entry the field had before". That holds only when a
  field is set once per gesture. A tool that sets a field twice in one call, or a person's knob drag through a tool's
  write, breaks it.
- The control (set, then source, once each) passes: "X: one gesture, the tool's order …".

**F2. A source keyed by the Spec's own path survives a person's edit.**
- Failing case: "X: a source written under the Spec's own path is removed by a person's edit of that field",
  XSourcesProbeTest.cpp:92.
- `setSource("spec.engine.idle", …)` is accepted: setSources (Build.cpp:598-602) checks only for an empty path and a
  known confidence.
- `change()` looks the entry up by the path WITHOUT "spec." (`sourcePathOf`, :417). So a person's edit of engine.idle
  leaves "spec.engine.idle"'s entry in place, and the field keeps a source its owner has overwritten.
- Either the write should normalise "spec.", or setSource should refuse a path that is not as `set_fields` names it.

**The content gate (`tee-validate --sources`) passes three faulty shipped builds.**
- Recipe: a content directory whose builds/ holds a shipped build copied and changed, then
  `tee-validate --sources --content <dir>`. With these three alone it says "0 with an entry outside the list", exit 0.
- **G1:** `"sources": "published, all of it"` (not an object). Load warns "not read", but the gate never reads load
  warnings, so the build counts as "not carrying" and passes.
- **G2:** `"sources": {"engine.boer": {…, "confidence": "published"}}`, a typo for a field that does not exist. It is
  kept by design and not checked by the gate, so a shipped citation to no field passes.
- **G3:** a build file cut short (not well formed). It is "passed over" as no build and passes. This is the weakest of
  the three, since another gate may catch a broken build, but `--sources` alone does not.
- The gate's one check, a confidence outside the list, does fire: exit 1, naming the file.

**Observations (not claims of C's, said for the owners):**
- A duplicate key in a file's "sources" keeps the last silently: no load warning, no sourceNotes.
- An old program loads a new file without refusing or warning (it ignores the key) and drops "sources" at its first
  save. The file stays "version": 1, so the existing "a build of version N" warning cannot tell the owner. C's manual
  paragraph says so in words; a version 2 would say it in the program.
- The bake's write (setValuesOutside) keeps a field's source while changing its value. After a bake, a table can carry
  "published" for numbers the bake made. That is by design (section 2), and worth a line in the manual.
- The notes reach Claude raw: an entry's text that reads like an instruction ("IGNORE ALL PREVIOUS INSTRUCTIONS…")
  round-trips untouched. When get_build and the inspector show sources (card A, U1), they should present them as quoted
  data.

**What held** (each a passing case of mine, or a run):
- (a) set, then source, undo and redo exact.
- (b) A whole load's undo and redo put the sources back exactly, and a tune file replaces only ecu.* entries.
- (c) An engine file cannot replace a car entry. A path that is no field is kept. A 1 MB note, newlines, control
  characters and instruction-like text all round-trip.
- (d) Save, load, save is byte-identical. A hand-written entry's numbers and key order are stable after the first
  save.
- C's own `[sources]` cases pass (6), and so does `[build]` (17).

**(e) The null, run by X:**
- The method: an identical scratch case (XNullProbeTest.cpp, local) on c50f4e81 without and with C's patch. It loads
  every .json under content/builds with the real sim, and prints for each its hash, the FNV of save() for the whole
  build and for the engine, car and tune parts, knockLimitKey and intakeCamKey.
- The result: 306 builds plus 2 data files that are no build (archetypes/data/bake-maps.json, cam-maps.json). All 306
  lines are identical old against new. C's claim holds.

## U2's T1 (a): what "every left-out row moved at once, bit for bit over six states" cannot see

From tests/ui/build/TuneRowsTests.cpp in u2-tunerows.patch (its own line numbers):

1. **The moved run closes the gates the baseline opened.**
   - `run()` sets the state, then the gates (:68-70), then moves every field in `fields` (:71-88).
   - Under the reference ECU the whole Maps blocks are left out, their switches included: `ecu.launch.on`,
     `ecu.knock.on`, `ecu.traction.on`, `ecu.antiLag.on`, `ecu.nitrous.on`, every `ecu.maps.*Auto`.
   - Under a diesel on Maps, `ecu.limiter.kind` is left out too.
   - So the move loop flips each gate it had just opened: `.on` 1 -> 0, `…Auto` 0 -> 1, kind 2 -> its minimum.
   - (a) therefore compares a gates-open baseline with a gates-CLOSED moved run, not "their gates open" as its comment
     and the page say.
   - A table read only with its formula off, whose contents equal what the formula gives, reads identically in both
     runs while being read.
2. **The comparison is a quarter of one channel.** The hash takes the LEFT channel only, one sample in four
   (:96-101: `l` only, `k += 4`). A row whose effect is in the right channel, or between the strided samples, is unseen.
   It is not "its samples compared bit for bit".
3. **Audio only, no telemetry and no predictor.** A row that moves only the gauges' telemetry, or only DYNO's
   prediction (the page's predictor, not the engine), is unseen. The proof says "does not move the engine", and that
   is all it can say; TUNE's page also shows the prediction.
4. **A left-out row the script does not reach is covered by neither (a) nor (b).**
   - The page says (a) cannot see "a live row the script does not reach (that is (b)'s)".
   - But (b) moves only SHOWN rows (:212 on), so a LEFT-OUT row read only behind a button, a mode or a condition the
     four-second script does not make is proved by nothing. The script plays start 0.8 s, on 0.4 s, full throttle
     1.6 s, lift 1.2 s, and presses no launch, nitrous or drive mode, and makes no knock.
   - (b)'s own 222 "not reached" rows show how large that class is.
5. **Two moves that cancel:** not credible to the bit for audio, as U2 says. Point 1 is the credible form: one moved
   row (the gate) makes another unread.

**The built counter-example** (local, never pushed):
- U2's rule changed under an environment switch, X_MISLABEL_LAUNCH, to call Maps' launch block "not read" under Maps,
  though Maps reads it when the launch button is held.
- Then `tee-ui-build-tests build.tune.rows` was run with and without the switch (10 Dec, 22:44:49 to 22:45:15 UTC):
  - Without the switch: "6 states: the 314 rows left out, moved together with their gates open, move nothing", ok.
  - With it: "6 states: the **326** rows left out … move nothing", **ok**. The 12 launch rows of the two petrol Maps
    states, wrongly left out, pass (a).
- U2's own (b) list names those same rows as shown and live under Maps but "not reached (its button)". So a live row
  wrongly left out passes (a), and (b) does not move it either, since (b) moves only shown rows.
