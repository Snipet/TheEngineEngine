# Each field's source in the build file: the host's design (card C, 10 Dec)

The lead accepted P's proposal (docs/plan/spec-to-build.md, Part 3, 785ef4ae) in principle at 21:48 UTC, and asked C
for this page before any code. It answers the owner's desktop report, section 6, P2 "Field provenance"
(docs/handoffs/owner-desktop-link-report.md).

**Status:**
- This page is a design. The code is to come as a patch file in docs/handoffs/patches/ for the next host window.
- host/ is frozen until the soak on c7b1aa8e is read.

## The file

A top-level `"sources"` object, beside `"notes"`. It is keyed by the field's path as `set_fields` names it (the Spec
path without `spec.`):

```json
"sources": {
  "engine.bore":   {"source": "Honda's spec sheet", "confidence": "published"},
  "valve.inLiftB": {"source": "fit_to_targets, 117 hp at 6600", "confidence": "fitted"}
}
```

**The confidences:** one closed list, in order of trust: `published`, `derived`, `recalled`, `class`, `fitted`,
`estimate`. P's Part 3 defines each one.

**What `save` writes:**
- `sources` comes after `notes` and before `spec`, with its entries in path order.
- An empty object is not written, so a build without sources saves byte for byte as today.

## 1. Where it lives, and its API (tee::Build)

A private member beside `unknown_`:

```cpp
std::map<std::string, std::string> sources_;   // path ("engine.bore") -> the entry's JSON, kept whole as written
```

An entry is kept as its JSON text, whole. So any key a later program adds to an entry (a date, a link) round-trips
untouched, as an unknown field's value does today. The two known keys are read from it when asked.

```cpp
struct FieldSource
{
    std::string source;       // the entry's "source" ("" when absent)
    std::string confidence;   // its "confidence" as written ("" when absent)
};
// Read one: false when the path has no entry.
bool source(std::string_view path, FieldSource& out) const;
// Every entry, path order (the inspector's and the assistant's read).
std::vector<std::pair<std::string, FieldSource>> sources() const;
// Write one; write many in one undo step; remove one. False when a confidence is outside the list (a tool's write
// is checked; a file's is not) or the path is empty. The path need not be a field's (as the loader keeps them).
bool setSource(std::string_view path, const FieldSource& s);
bool setSources(const std::vector<std::pair<std::string, FieldSource>>& many);
bool removeSource(std::string_view path);
// The confidences, in their order of trust; and the file's entries the list does not know, for the note below.
static const std::vector<std::string>& confidences();
std::vector<std::string> sourceNotes() const;
```

`setSource` writes `{"source", "confidence"}`, replacing the whole entry. A tool that wants to keep the other keys of
an entry has none to keep today.

## 2. Edits, and the journal

**A person's edit of a field removes that field's entry.**
- It happens in `Build::change`, the one place every journaled write goes through: set, setValues, setCurve, setMap,
  setChoice, reset.
- When a field's value really changes (change() returns early when it does not) and the field has an entry, that
  entry's removal is recorded in the same step as the value.
- So Undo puts the entry back with the value, and Redo removes it again.

**The journal can carry it.** `Change` gains a source part:

```cpp
struct Change
{
    int field;                                    // -1: a source's change alone
    std::vector<double> before, after;
    std::string sourcePath;                       // "" when no source moved
    std::optional<std::string> sourceBefore, sourceAfter;   // the entry's JSON; nullopt: none
};
```

- undo() and redo() put back `sourceBefore` and `sourceAfter` as they put back the values.
- In a gesture, changes merge by field, and source-only changes merge by path. The first `before` is kept and the last
  `after` is taken, as the values do now.
- Nothing else in the journal changes. A step's id, gestureOpen() and setValuesOutside behave as now.

**A tool's write** (set_fields today; apply_spec and fit_to_targets later) is the value's set followed by
`setSource`, inside the gesture the tool already opens (assistant/src/Tools.cpp:724). The set removes the old entry
and setSource writes the tool's own. Both merge into the same step:
- Undo puts back the value and the entry the field had before.
- If the value was already so, change() records nothing, and setSource alone is the step (field -1).

**The bake's writes** (setValuesOutside) touch no entry. The bake's tables are not a person's edit and carry no
source today.

**Loading** is one step (as now): the whole object's change goes into that step as per-path source changes. So Undo of
a load puts the old sources back with the old values.

`rebind` (a program reloaded) keeps `sources_` whole, by path. A path whose field went away is kept, as the loader
keeps it.

## 3. Loading

- **An entry whose path is no field** is kept as written, saved back, and never applied to a value. It is not warned
  about, unlike an unknown field under `spec`, which warns: an entry is a note, not a value.
- **A confidence outside the list** (or an entry that is not an object, or has no `source`) is kept as written and
  never rewritten.
  - It is reported once through `sourceNotes()`, not through the load's warnings. So reopening the file does not warn
    every time.
  - The note's one line names how many and which: `2 sources state a confidence outside the list (published,
    derived, recalled, class, fitted, estimate): engine.bore "honda", car.mass "guess"`.
  - Who shows it: the inspector (U1, later) once per file opened; the assistant's read of the build (`get_build`) in
    its reply; and `tee-validate` on shipped content (P's content gate), where it is an error, since shipped builds
    are cited.
- **A part's file** (engine, car, tune) carries only its own sections' entries: those whose path's first word is a
  section of that part.
  - Loading a part's file replaces only those entries and keeps the others.
  - An entry whose first word is no section goes with the whole build only.
- **A build loaded over another** (a whole load) replaces the whole object. An absent `"sources"` means none.
- **Save As** keeps it: `saveFile` writes what `save` writes.
- **A file that is not well formed** (`"sources"` not an object) loads as no sources, with one load warning: `its
  "sources" is not an object: not read`. That is a damaged file, so the warning is right there.

**An old program and a new file:**
- An old program does not read the object and does not warn: an unknown top-level key is ignored today.
- It drops the object at its first save: `save` writes only the keys it knows.
- The owner loses the sources by opening and saving in an old program. The manual says so.

## 4. What does not move

- **Build::hash** is of the Spec's known values only (Build.cpp), so sources never enter it. The dyno's cache key and
  B's clean Mark both read that hash.
- **Every bake key:** knockLimitKey, intakeCamKey, the fields keys and matchKey hash Spec fields only.
- **The shipped tables:** no shipped build has a `sources` object today, and none of the above reads one.

**The proof (the null):** for every shipped build (content/builds/**/*.json, the archetypes and the presets), its
`Build::hash`, knockLimitKey, intakeCamKey and `save()` bytes are compared before and after the change, with the old
and new tee-host-tests on the same tree. They must be equal for every file. A scratch case prints them; it is not
committed. The patch's page gives the count and the result.

**One thing does move, on purpose:** what "unsaved" means.
- B's `BuildFile::Mark` (shell/files/BuildFiles.h:78) is the hash, the name and the notes.
- A tool that writes only an entry, on a value already so, changes the file without moving the hash.
- So the Mark should gain `Build::sourcesText()` (the object's JSON as save writes it) beside the notes.
- That line is B's, in shell/. I'll send it to B with the patch.

## 5. The format's paragraph

**For docs/formats.md** (in "A build", after notes):

> `sources` (optional): each field's source, keyed by its path without `spec.` ("engine.bore"), each entry
> `{"source": text, "confidence": one of published, derived, recalled, class, fitted, estimate}`.
> - It is outside the Spec, the hash and every bake key: a note, never a value.
> - An entry whose path is no field is kept and written back.
> - A person's edit of a field removes its entry. A tool's write replaces it.
> - A part's file carries only its sections' entries.
> - A program before this one drops the object at its first save.

**For docs/manual/build-files.md:** the same, in the manual's words, with the example above. It also says that a
person's edit clears the field's source (Undo brings it back), and that saving in an older version of the app loses
the sources.

## 6. The tests (tee-host-tests "[build]", the stand-in program, no simulation)

1. **The round trip.** Sources written, saved and loaded back are the same entries. An entry with an extra key keeps
   it, byte for byte, through save. A build with no sources saves as today, with no "sources" key.
2. **An edit's removal and its Undo.**
   - set() on a sourced field removes its entry. undo() puts back the value and the entry; redo() removes it again.
   - The same in a gesture: a knob dragged over many values is one step and one removal.
   - A tool's set plus setSource in one gesture is one step. Its undo puts back the old value and the old entry.
   - A set to the value already there removes nothing.
   - setValuesOutside removes nothing.
3. **A part's file.** save(Engine) carries only `engine.*` (and the engine part's other sections') entries. Loading
   a tune file over a build replaces the `ecu.*` entries and keeps the `engine.*` ones.
4. **The unknown path and the unknown confidence.**
   - A path that is no field is kept and saved back, and no value moves.
   - A confidence outside the list is kept as written, named in sourceNotes() and not in the load's warnings.
   - setSource with a confidence outside the list is refused.
5. **The hash and the keys unchanged.** Two builds that differ only in their sources have the same hash(). Their
   knockLimitKey and intakeCamKey are equal too, where the stand-in has the fields.

Each case is broken once by hand (the removal taken out of change(), the part filter dropped, the entry parsed and
rewritten, the hash fed the sources), with the line that fails, given in the patch's page.

## The view (U1's, later)

The inspector's row reads `Build::source(path, out)` for the field it shows, and `Build::sourceNotes()` once per file
opened. U1 needs nothing else from the host. The confidence's word is the closed list's, for U1 to style (a quiet
badge for `published`, a warning tint for `estimate`: U1's call).

## The patch (10 Dec, 22:30 UTC; accepted design, the lead's 21:56)

**docs/handoffs/patches/c-sources.patch**, sha256 `ee7709e578a14d1bd5b0d667d5ce39aa0af9e3612de479c7b3c3d2b3648a4f10`.
Two commits by `git format-patch`, on b0a4894e. It also applies on f6798e10 (`git apply --check`).
- **faf0d6cd host:** `Build`'s sources, as designed above. It also carries the paragraphs for docs/formats.md and
  docs/manual/build-files.md.
- **bb1a2e0d tools:** `tee-validate --sources`, the content gate. It loads every .json under content/builds/ (one
  that is no build is passed over and counted), prints each build's `sourceNotes()`, and exits 1 when any entry is
  outside the list.
  - Today it prints "306 builds (2 .json that are no build passed over), 0 carrying "sources", 0 with an entry outside
    the list". So the shipped content passes it before and after.
  - Its test is tests/host/ValidateToolTest.cpp, on the stand-in program.

**For B, a patch of its own: docs/handoffs/patches/c-sources-shell-mark.patch**, sha256
`c6b08f97482c4b4da4b03d00e47335c17c322906a7d7d2372b7536fb40d6c0d3`. One commit (ae992317), on bb1a2e0d. It applies on
top of the two above.
- shell/files' `BuildFile::Mark` gains `sources` (`Build::sourcesText()`), and `dirty()` compares it.
- The reason: a tool's entry on a value already so moves no hash, yet the file has changed.
- Test: tests/shell/BuildFilesTest.cpp, "shell: a field's source alone makes the build unsaved; its undo and a save
  make it clean".
- It is B's file and B's call. It lands after the host commit in the same window.

**The tier on exactly the three commits** (faf0d6cd, bb1a2e0d, ae992317 on b0a4894e): `ctest -LE nightly -j8
--timeout 900` in build-dev, alone on the box, Linux x64, dev preset. "100% tests passed, 0 tests failed out of 632".
- The host commit alone gave "631" on faf0d6cd. The new tools case makes it 632.
- Not in the run: the nightly label; the app-on tree; macOS and Windows.

**The cases and their breaks**, each broken once by hand and then restored. Test names, and the lines that failed:
- "a build's sources round-trip whole …": the entry parsed and rewritten (only source and confidence kept) fails
  BuildTest.cpp:313. The same break fails :440 in "a source for no field …".
- "a person's edit of a field removes its source …": the removal taken out of change() fails BuildTest.cpp:335 and
  :350.
- "a part's file carries its sections' sources …": the part filter in save dropped fails BuildTest.cpp:402, :403 and
  :406.
- "sources move no hash …": the hash fed the sources fails BuildTest.cpp:470 and :478.
- "tee-validate --sources passes the shipped builds and fails a source outside the list": its exit forced to 0 fails
  ValidateToolTest.cpp:57.
- B's "shell: a field's source alone makes the build unsaved …": the Mark's comparison taken out fails
  BuildFilesTest.cpp:134 and :141.

**The null:** all 306 shipped builds under content/builds gave the same hash, knockLimitKey, intakeCamKey and save()
bytes from the old program and the new one, on the same tree and sim. Two data files that are no build were refused
alike by both. It was done with a scratch case, not committed: the old binary was built with host/ and BuildTest put
back, then the outputs were compared with cmp.

**The assistant** (A's, later): set_fields would call `setSource(path, {source, confidence})` after its sets, inside the
gesture it opens (Tools.cpp:724). get_build would add `sources()` and `sourceNotes()` to its reply. Nothing in this
patch touches assistant/.

## For that window's list: the predictor at the top of the turbo four's curve (the lead's note, 21:56)

This is from P's fit runs (docs/plan/spec-to-build.md, Part 2) on the shipped turbo-four-20-gdi.
- **What P found:**
  - The predicted curve's last point is at 6500 rpm, 190.8 kW. That is under the dyno's peak of 199 kW at 6663 rpm
    (table P2), so the predicted peak power reads 4 % low and falls "at the curve's last point".
  - The hunting flags at 1000 to 2100 and 5033 to 6500 rpm report "a mean over windows" with no size.
  - Torque agrees within 0.5 N m.
- **What I would do in a window:**
  - **The top point.** The curve's top is the redline less `redlineMarginRpm` (300 rpm). That margin keeps the top
    point off the limiter (the cam-bake cure, 26 Nov). But on a build whose peak lies within the margin, the curve ends
    before the peak.
    - Add one more point between the top and the redline, at the redline less 100 rpm. Keep it only when it is not
      `limited` (the flag exists), and drop it otherwise.
    - The ribbon's peak then reads the engine's own top, or says plainly that the last point stands under the limiter.
    - The bakes keep their own speeds (they pass explicit ones), so no table or key moves.
    - Test: the turbo four's predicted peak within 1 % of the stepped dyno's 6663 rpm row, or the extra point flagged
      `limited` and dropped.
  - **The hunting's size.** A hunting point (`boostHunting`) is a mean over windows, like a knock-limited one, which
    already carries `retardMin` and `retardMax`.
    - Give it `torqueMin` and `torqueMax`: the windows' least and most mean torque. Also `boostSpread`: the boost's
      swing over those windows, in Pa.
    - The interface and B's power figures can then show "190.8 kW ± x".
    - The fields are new in PredictPoint and in its key's version, and no table moves.
- B's power-figures patch (report item 5) reads the same curve, so both changes reach it.

## The patch revised on X's examination (10 Dec, 23:25 UTC)

X's findings (docs/handoffs/x-examines-c-sources-u2-t1.md) are mended. **docs/handoffs/patches/c-sources.patch** now
holds four commits on b0a4894e, sha256 `b717406e248dd8a70319ab8ffca6b9a171a6174bd12067fdfac65f83b767a13f`. The
earlier file (ee7709e5…) is replaced.
- host: the sources, as before.
- tools: the gate, as before.
- tests/host: X's nine `[xsources]` cases, as X wrote them. On the unmended code :56, :59 and :92 fail.
- **The mend:**
  - **F1.** A source has one change in a gesture, wherever it was first recorded. A person's set that removes a tool's
    entry set earlier in the same gesture ends that change, and does not start another whose before is the tool's entry.
  - **F2. The one spelling is set_fields', without `spec.`** (`"engine.bore"`).
    - setSource and setSources refuse a path beginning `spec.`.
    - A file's `spec.` entry is kept as written and named by `sourceNotes()`.
    - I did not accept both spellings. A `spec.` key would be one more spelling for every tool and reader to know, and
      a person's edit finds a field's entry by the one spelling.
  - **The gate** (`tee-validate --sources`) now fails on all of these:
    - a `"sources"` that is not an object (G1: the load's warning, now read);
    - a source for no field of this program (G2);
    - a file that is no JSON (G3), while JSON that is no build, a table's data, is still passed over;
    - a `spec.` path.
  - The formats.md paragraph and the manual state the one spelling and X's observations:
    - an older application drops the object silently at version 1, a choice stated as one;
    - a duplicate path keeps the last;
    - the bake's writes leave a table's source as it was.

**B's patch, docs/handoffs/patches/c-sources-shell-mark.patch,** is now on top of the four, sha256
`d8c1597f8da07fb7117521e4006a9ec49e82c5226023d6dd66caa4124dfea4d7`. Same content as before.

**The tier:** `ctest -LE nightly -j8 --timeout 900`, build-dev, alone on the box, Linux x64, dev preset: "100% tests
passed, 0 tests failed out of 641".
- It ran on the chain faf0d6cd, bb1a2e0d, ae992317 (B's), f9c5d19f (X's), 9906787e (the mend).
- The patch files are that chain with B's commit moved last. Applied in order, the four and then B's give the same
  tree as 9906787e, checked by tree id.
- Not in the run: the nightly label, the app-on tree, macOS and Windows.

**Breaks, each once by hand and restored:**
- F1's rule taken out: XSourcesProbeTest.cpp:56 and :59 fail.
- F2's refusal taken out: :92 fails.
- G1's warning not read: ValidateToolTest.cpp:70 fails.
- G2's field check taken out: :73 fails.
- G3's broken file passed over: :75 fails.

The shipped content still passes: 306 builds, 2 passed over, 0 carrying, 0 refused.

## Also posted: item 12, the stepped dyno's shaft settle (d-next-window-list.md)

**docs/handoffs/patches/c-dyno-shaft.patch:** my side branch's two commits (99d51cc4, d09cb7b0) by `git
format-patch`. It applies on the tip (99f667be, `git apply --check`).
- Its own measures are in its commit message: first.json at 1796 rpm 383.4 N m after 27.1 s held; without a turbine,
  five CSVs byte-identical; a default case and a nightly one, each failing with the rule off.
- Not re-run on today's tip: its tier is owed when its window comes.

## Two more patch files for the window after sources (10 Dec, 23:52 UTC)

### docs/handoffs/patches/c-predict-top.patch: the predictor's top point and a windowed point's size

sha256 `ba02d4e7210665de34643ef6721ecf09cce306c93031565e6cdc6036aebe9f90`. Two commits on 391cdc6d (87a43fb0,
721b3f6a); it applies on the tip.
- **The top point.** `PredictOptions::topPointRpm` is 100.
  - Where the speeds are the program's own, there is one more point at the redline less 100 rpm. It is measured last,
    after the grid, and kept only when the limiter did not act in it and it is valid.
  - The bakes set it to 0. Their first curves are checked against the grid's length taken from the options, so a top
    point in a bake's grid would be an error. This also settles the lead's nit on whole().
- **The hunting size.** A knock-limited or hunting point gets `torqueMin`, `torqueMax` and `boostSpread`.
- **tee-dyno:** `--top-point`, and the hunting size printed.
- **The figure.** The turbo four's top point is 6700 rpm, 198.3 kW, settled and not limited, against the dyno's 199 kW
  at 6663 (before: 6500 rpm, 190.8 kW, 4 % under).
  - Its 16 grid points are digit-identical with and without the top point.
  - The economy four's top point is on the limiter and dropped. The V12's is kept at 8800 rpm.
- **The null.** The bakes on three builds (hot-hatch-16-16v 757, economy-four-15 1178, rotary-twin-13 1075 bytes) are
  byte-identical from the old tee-dyno (host/ ef1715f6) and this one.
- **Tier on 721b3f6a:** "100% tests passed, 0 tests failed out of 627". The first commit alone failed two cases that
  counted the default curve's points (PredictTest.cpp:61 and :241). Those are restated on their property in the
  second commit.
- **Breaks:**
  - limited top points kept: EngineTest.cpp:626, :627, :633;
  - the coarse speeds over the whole list: :620, :621;
  - torqueMin unset: :597;
  - the bakes' opt-out removed with limited tops kept: :457.

### docs/handoffs/patches/c-dyno-limited.patch: the engine dyno's runner marks the limiter (U4's host half)

sha256 `c368fa5a3789fda95f596c3bd5e103f8516db8d9bff0af6f3ce00e594f336087`. One commit on c8ef0cd3 (f235b1fb); it
applies on the tip.
- `DynoPoint::limited` is set from FLAG_LIMITER in the point's span. ServiceDyno::traceOf copies it.
- v8.json's sweep CSV is byte-identical from the old tee-dyno and this one.
- Test: DynoTest.cpp, "a sweep's points the rev limiter held are marked limited; under it none". The flag never set
  fails :96.
- **Tier on f235b1fb: "99% tests passed, 1 tests failed out of 634": `ui.build`.** This is U4's
  build.dyno.limiter, landed on the tip, which pins today's runner:
  - DynoLimiterTests.cpp:62 asserts the runner's own trace marks nothing. It marks now.
  - :75 expects 4,935 rpm (270.3 N m) unmarked. The runner marks it, because the ripple's early cut acted there, the
    very point U4's page says only the runner can see.
  - Both lines are U4's to restate when this lands, in the same window. U4 is told.

## The three patches after the sources window, refreshed on VER's reads (17 Dec, 22:30 UTC)

All three are now made on the tip that carries P's bake (738d5f70, the bake for item 15), with
c-sources.patch's four under them (13450467). Each applies on today's tip (f9d7a5b6) over the sources patch
(`git apply --check`).

**docs/handoffs/patches/c-dyno-limited.patch**, sha256
`7e2e8617766f33e7b01098d31f899407c72d648c869d1b128d40b5c9100cc547`. One commit, fb146cbe, with the code unchanged.
It is refreshed only for its new base. U4's u4-dyno-limiter-restated.patch lands with it.

**docs/handoffs/patches/c-dyno-shaft.patch**, sha256
`8861f492ddafd119aca390a103915e27e72cb93d5703e8c04670b2d82b21b86d`. Three commits, stacked on c-dyno-limited:
e5466965 and 184904c3 are the two before, and bdc9d236 holds VER's two findings.
- **(i) The held loop carries the limiter's mark.** Case: first.json on Maps with its limiter at 5,000 rpm, a step held
  at 5,300 rpm (-73.8 N m after 6.6 s held), is marked limited, and the 1503 rpm step is not. Without the mark,
  EngineTest.cpp:777 fails.
- **(ii) The rule is gated on boost.model 1, as ruled.** A model-0 turbine's steps take the planned path. Case:
  combo/turbo-six at 3000 rpm: no hold, no spool, under 10 s simulated. Without the gate, :767 (held 4.008 s) and :769
  fail.
- **Tier**, on sources, limited, the three and U4's restated checks: "100% tests passed, 0 tests failed out of 653".

**docs/handoffs/patches/c-predict-top.patch**, sha256
`1f807737e805484d78dcf0676b6a04bf34b72ab099886f9803521b3b137deb5f`. Three commits on the sources: the two before, and
the hunt-window mend in the same patch, as ruled.
- **The mend:** on a boosted build, the curve's top point is not called settled before boostHuntSeconds.
- **The figure restated:** the turbo four at 6700 rpm reads 277.9 N m, 195.0 kW, boost hunting, 257.3 to 301.0 N m,
  swing 19.4 kPa. Before, it read 282.6 N m and 198.3 kW, settled. That is 2 % under the dyno's 199 kW at 6663.
- **Top point only, chosen.** Applied to every point, the rule moved no grid row and cost no engine time on three
  turbo builds' ribbons:
  - the turbo four: 119.16 s of engine time both ways;
  - the twin-turbo V6 pickup: 96.28 s both ways;
  - the turbo triple: 101.02 s both ways;
  - every row the same digits.

  But the bakes measure single explicit points under the same rule, so a shipped table could move, and the top point
  has no bake.
- **Case:** the hunting case also runs the ribbon's own curve (20 s the case) and requires the top point kept, not
  limited, hunting, with a swing over 5 kPa. With the top point not waiting, EngineTest.cpp:632 and :633 fail.
  - A two-point grid's top settles late either way, so the case would not bite there. That is why it runs the full
    curve.
- **Tier**, on the sources and its three: "100% tests passed, 0 tests failed out of 652".
- Not in either run: the nightly label, the app-on tree, macOS and Windows.

## The fifth and sixth commits: a path as UTF-8 text, and the tools' UTF-8 code page (21 Dec, 11:35 UTC)

**docs/handoffs/patches/c-path-text.patch**, sha256 `44f069601ad9a75a544151f35177e54d068586a19136a603e1133367b2d49bfe`.
**docs/handoffs/patches/c-tools-utf8-manifest.patch**, sha256 `7ede408614ed9a98bafc3121abbd63d3394209d50cef8995138256a5250aff31`.

The order: tip 2eb330f3, then B's b-file-names-utf8.patch (two commits), then c-sources.patch (my four), then these two.
Each applies with plain `git am`, and the four need no refresh over B.


The lead's ruling (21 Dec, 11:03) applies to A's finding of 18 Dec. On Windows, a path's narrow forms (`string()`, `generic_string()`) convert to the ANSI code page, and they throw for a name outside it. The commit goes on my four and before B's mark.

- **`host/include/tee/PathText.h`**, callable from shell/ and app/:
  - `pathText` gives the path as UTF-8 text with '/' separators.
  - `pathTextNative` gives the native separators.
  - `pathFromText` builds a path from UTF-8 text.
  - `withSuffix` appends to a path without passing through a narrow string. It is used for `.part` and the like.
- **The sites:** wherever a name became a narrow string in host/src and tools/ (17 files). The temporaries are now built as paths.
- **Left out:** B's three functions in Build.cpp (loadFile, saveFile, Presets::list). They move onto the helper only after B's own commit lands.
- **Two cases, each in a folder named `ελληνικά-日本`:**
  - EngineTest: the calibration bake's cache is written there and taken back.
  - ReplayReloadTest: the reloader watches a folder there, and an edit is reloaded.
  - **On Linux these cases cannot fail against the old code**, because a narrow path is UTF-8 there. They bite only on the Windows runner. The Windows CI is what proves this commit.
- **Measured:** the whole default tier on the four plus this commit, before B's, gave 100%, 657 of 657. Lint ok.

### The tools' arguments: the sixth commit (c-tools-utf8-manifest.patch; the lead ruled 11:21)

`argv` in a tool's `main` is also converted with the ANSI code page, so a name outside it is mangled before any path is made.

The lead ruled for the UTF-8 `activeCodePage` manifest, not wide arguments:
- `tools/windows/utf8.manifest` has the same text as the application's `app/windows/utf8.manifest`.
- `tools/CMakeLists.txt` attaches it to each tool on WIN32.
- The Windows Build step prints "manifest: tee-validate.exe carries the UTF-8 code page", and fails if it is missing.

What it does not cover:
- Windows before 10 version 1903 ignores the manifest. There, tee::pathText still carries every name the code page has.
- The application and tee-headless take app/windows/utf8.manifest, which comes with the trial branch's merge.

### Amended at 11:46 UTC: the helpers never throw (the lead's point, 11:28)

On Windows, `u8string()` throws on a name that is not valid UTF-16 (NTFS allows a lone surrogate). A path made from a u8string throws on text that is not valid UTF-8. So PathText.h now does its own conversions, and states what each helper returns instead of throwing:
- `pathText` and `pathTextNative` always give valid UTF-8, with each unit that is not text as U+FFFD.
- `pathFromText` gives the empty path for text that is not valid UTF-8, on every platform.
- `withSuffix` appends nothing for such a suffix.

On Linux, a name made of bytes that are not UTF-8 now reads with U+FFFD in messages and keys, where it was raw bytes before.

tests/host/PathTextTest.cpp has three [path] cases (45 assertions):
- A real file named in non-UTF-8 bytes.
- Six kinds of ill-formed UTF-8.
- Windows' UTF-16 conversion run on char16_t, with lone surrogates.

Breaking the three conversions by hand fails :41–43, :50–52, :67–68, :86 (×6) and :92.

**Measured on the whole stack**: tip 2eb330f3, then B's two, my four, the fifth and the sixth.
- The default tier: 100% tests passed, 0 failed out of 660 (657 plus the three [path] cases).
- Build clean; lint ok.
- Not in the run: the nightly tier, and Windows (only the Windows runner proves the two Windows cases and the manifest).

The sums above are the amended files'.

## The window on the merged line (dc68fc63, FunkGui 0.29.0): the -029 patch files and the plan (21 Dec, 14:21 UTC)

These patches are rebased on claude/funkgui-029 = dc68fc63, which is the working branch merged into the trial. The old files are kept.

Plain `git am`, in the order below, gives the tree on which the whole default tier passed: lint ok (627 sources), build clean, `ctest --preset dev` "100% tests passed, 0 tests failed out of 744". That is 729 on dc68fc63 alone plus 15. It ran alone on the box, in 12m57s. Not in the run: the nightly tier, Windows and macOS.

| # | File | Commits | sha256 | Areas | Needs first |
|---|---|---|---|---|---|
| 1 | c-sources-029.patch | 4 | `c9c43a57fdd46614cb5297b347160d948e00fd848cf8a8b15ea76ec421c45890` | host, tools, tests/host, docs | [soak] (host) |
| 2 | c-path-text-029.patch | 1 | `146c13b04911a6f0ad8e48990432a46ae257729270e4174591d8fc310abf3078` | host, tools, tests/host | [soak] (host); the Windows runner proves its two Windows cases |
| — | B's shell mark (c-sources-shell-mark), B's to rebase on the top of 1 | | | shell | B's |
| 3 | c-tools-utf8-manifest-029.patch | 1 | `181f7adc9d8c83b12725898786126186211e1607d1e3c8a3937a338fb8156e32` | tools, .github | the Windows Build step's "manifest:" line is its proof |
| 4 | c-dyno-limited-029.patch | 1 | `f3df1870d76220d314629115880c3fd3fe6fecf3e7528951d7a01c0e7802c852` | host, tests/host, ui | [soak] (host) |
| 5 | u4-dyno-limiter-restated-029.patch (U4's) | 3 | `ff96cb340c0547dd62695aba3729ce3d50a03a19c7032c8ebe88d7b4503a0aa8` | ui, tests/ui, docs | after 4 (it reads DynoPoint::limited) |
| 6 | c-dyno-shaft-029.patch | 3 | `f9c272c6285297dbcf0488cf96e662eceeb7537963b7aaff2a8d2efc8d6b5e8a` | host, tools, tests/host | [soak] (host); after 4 (its held step sets `limited`) |
| 7 | c-predict-top-029.patch | 3 | `cd38a9364728a254fcbe061fa4d6902f72cf7570c7dda11dcaee76c42639784a` | host, tools, tests/host | [soak] (host); VER re-measures the top point after it lands |

Notes on the table:
- **No re-bake by P.** No patch touches sim/. The bakes set `topPointRpm` to 0 (Bake.cpp:265 and :995), so the predictor's top point does not reach them, and they do not call the stepped dyno. I did not re-check the shipped tables byte for byte on dc68fc63.
- **Row 5, U4's patch.**
  - Plain `git am` of the posted 202c06e4 fails on context alone in tests/ui/build/DynoLimiterTests.cpp. `git am -3` merges it with no conflict left.
  - Its second commit carried two bare `host.draw()` calls, which the trial's ui.frames.checked refuses. In the -029 file both are `TEE_DRAW(host)`: the governor case's picture, and tests/ui/views/DynoTests.cpp:868. The lead ruled this is the trial's rule, not a change of U4's meaning.
- **The other six** apply clean on dc68fc63 as posted. Their -029 files differ from the old ones only in their base.

### Eighth in the window: c-build-abandon-029.patch (Build::abandonGesture; the lead's ask, 15:06; added 15:28 UTC)

**docs/handoffs/patches/c-build-abandon-029.patch**, one commit on the stack's tip (after c-predict-top-029), sha256 `6d100ceee800cc18cc80921821c2dbf43e1b9234dddf3aa8745f4455f29676f6`. Areas: host, tests/host. Needs [soak] (host).

`bool Build::abandonGesture()` takes a gesture back as if it had never begun:
- Every value and source it changed is put back, and sent again.
- No step is made or kept, and nothing goes on the redo stack.
- The redo stack goes back to what it was before the gesture began. undoStep() and redoStep() read as they did then.

What it takes back:
- **An open gesture:** all the gesture holds, from its outermost begin. An inner abandon takes back the outer's earlier changes too. The gesture stays open, and each begin still owes its end.
- **A gesture that just ended, with no change, undo, redo or new gesture since:** its step comes off the top of the undo stack.
- **Anything else:** false, and nothing is touched.

Who uses it:
- A's set_fields guard: on a fault, abandon, then end.
- The guard on Build::load's gesture, in the window after: the same call.

The cases are six sections [build][undo] in tests/host/BuildTest.cpp, and four hand-breaks fail them; the commit message names the lines.

**Measured:** the whole default tier on the stack plus this commit gave "100% tests passed, 0 tests failed out of 745" (744 plus this case). Build clean; lint ok.

## For the host window after the simulator window: VER's two LOW notes, as cures (21 Dec, 20:02 UTC)

Two commits on cc23135f, which is docs over the sources window's tip 482531fb. Each is its own patch file, and they apply in this order with plain `git am`. Both need [soak] (host). The lead rules when they land.

| # | File | sha256 | Areas |
|---|---|---|---|
| 1 | docs/handoffs/patches/c-dyno-cut-approach.patch | `40405db6d0be79c8e73cd0647c03ae3fdb20e7d347aeed96d198ed577f03a2af` | host (Dyno.cpp, Dyno.h, Predict.h), tests/host |
| 2 | docs/handoffs/patches/c-build-journal-first.patch | `96731b8b3951cceba14082bd4bf16b82fd58e17473b8a7eb2f551d0f7aed109d` | host (Build.cpp, Build.h), tests/host (Alloc.cpp, Support.h, BuildTest.cpp) |

**1. The stepped dyno reaches a step near the cut from close below, as the predictor's top point is.**
- The dyno's probe now reads tel.engine.redline beside tel.engine.hysteresis. The probe is the second on the dyno it already ran before planning the timeline.
- A step within 300 rpm of the redline is let down to 200 rpm under it, or to the step before where that is lower. It is held 0.3 s, then ramped up at 100 rad/s², on both the planned path and the held turbo path.
- Further from the cut, steps run as before. Where the cut still holds a step, DynoPoint::limited marks it.
- Predict.h's topPointRpm and Dyno.h's steps note each say that the limiter's act at the top depends on the approach.
- **Case:** the V12 (v12-65, redline 8900 rpm) at 8800 rpm, stepped from the warm-up's 150 rad/s. Without the cure it reads the cut's −203.7 N m, limited, against the predictor's 635.2 (EngineTest.cpp:907 and :908 fail). With it, 633.5, unmarked.
- **Tried beside the case:** the rally five and the twin-turbo six at 6900 rpm read 388.1 against 387.3, and 439.1 against 434.7, both unmarked.

**2. Build::change journals first.**
- Every allocation comes before the value is set: the change's copies, the source's entry, and room in the gesture or on the undo stack. A throw there leaves the value, its source and the journal untouched.
- A throw in the send to the simulator leaves the change made and journaled. Undo or abandonGesture takes it back. Build.h says this beside abandonGesture.
- **Test hook:** tests/host/Alloc.cpp's operator new (Linux and macOS, not TSan) gains AllocationCounter::failThisThreadAfter(n).
- **Case:** every allocation of one edit is made to fail in turn, outside a gesture and inside one; allocations 1–5 each fail once in each. After each, the value, the saved file, undoStep and redoStep are unchanged.
- **Against the old change():** BuildTest.cpp:366, :367 and :369 fail, and :401–:405 after.
- **Found and left as it is:** Build::fieldOf is noexcept and builds "spec." + a short path, so an allocation failing there terminates. That happens before any change, so nothing is left half done.

**Measured:** the whole default tier on the two commits over cc23135f: "100% tests passed, 0 tests failed out of 748" (747 before, plus the allocation case; the V12 case runs inside the grouped host.sim.cases entry), 12m15s. Lint ok, build clean.

### Third, on VER's read (22 Dec, 00:02 UTC): c-endgesture-reserve.patch

**docs/handoffs/patches/c-endgesture-reserve.patch**, sha256 `b7d5956726ab195c4c1e78e93859a5b8ea8fc7bee62fdd2157488c5d716d1e47`. One commit on the two above, in the same window, with [soak]. Areas: host (Build.cpp, Dyno.cpp, Dyno.h), tests/host.

- **Build::endGesture** reserves room on the undo stack before it closes the gesture. A failing allocation there now leaves the gesture open with all it holds, and abandonGesture takes it back. Case: without the cure, BuildTest.cpp:434 and :437 fail.
- **The merge and same-source paths inside a gesture** get a case. Against the old change(), the same-source pass fails (:496, :497, :504). The same-field pass cannot fail there, because its copies already came first.
- **DynoPlan::cutApproachRpm** (300; 0 sets every step straight) makes "further from the cut, as before" testable. The V12 at 6000 rpm, with the rule on and off, gives the same torque, speed and simulated time to the bit. With the approach applied to every step, EngineTest.cpp:919–:921 fail.
- **The V12 case's comment** now says it is stepped from the plan's `from`.
- **Left out:** the rally five's and the twin-turbo six's 6900 rpm figures are not in a case; they were read once.

**Measured:** the whole default tier on the three commits over cc23135f: "100% tests passed, 0 tests failed out of 750", 14m47s. Lint ok, build clean.

**Refiled 22 Dec, 00:20 UTC, on the lead's break.** In the journal-first case the undo stack had room, so the reserves made outside a gesture were held by no line. The patch now adds a case for a new build's first edit, and for a new gesture's first edit, with no room anywhere. Each reserve taken out fails its own lines:
- undo_'s: BuildTest.cpp:449, :450, :457;
- undoIds_'s: :449, :450, :451, :454;
- the step's (in the journal-first case): :366, :367, :369;
- gesture_'s: in all three cases' gesture passes.

The sum above is the refiled file's. The whole default tier on the three: "100% tests passed, 0 tests failed out of 751", 14m10s. Lint ok, build clean.

## For the next host window: the gesture's scope, its depth, closeAllGestures (filed Tue, 22 Dec 2026 14:29:54 GMT
)

**docs/handoffs/patches/c-gesture-scope.patch**, sha256 `010383b7f36066b6d6dc7e140aafed9a739991d4f49d2a241633c6a44b7dfdc1` (refiled 16:19:16 GMT: the level numbers, H2's read of 14:53, and H2's hole of 15:25, below). One commit. It applies after h2-empty-gesture.patch, as in the window's order, and needs [soak] (host). Areas: host (Build.h, Build.cpp), tests/host (BuildTest.cpp).

What it adds, on the lead's ruling of 22 Dec and IE-1's find (a wheel notch left the inspector's gesture open, and Undo then stayed dead):
- **`Build::gesture()`** returns a move-only `GestureScope` that ends the gesture once: by `end()`, or when the scope itself ends. Its end never throws. If the step's room cannot be had, the gesture is taken back whole and closed.
- **`gestureDepth()`** counts the open levels, for tests.
- **`closeAllGestures()`** ends every open level and returns how many it closed. It is loud by design, and only the frame calls it, at its safe moments.
- **Nothing in Build closes a gesture by itself.**
- **Each level has its own number** (IE-1's generation, refiled 22 Dec 15:06:43 GMT). A scope ends its own level alone. Once its level was closed over its head (by `closeAllGestures`), its end does nothing, so it cannot end a gesture begun since. It is sound with nesting: ended outer first, the gesture stays open as the inner's, and the one step ends with the last level. So `x = b.gesture();` over an open `x` leaves one level, the new one (it is begun inside the old before the old ends). I chose this over "an end closes the levels inside it too": that would end an inner owner's open drag under it, and would leave nothing open after the assignment.
- **The Build must outlive the scope** (IE-2's note, in the header), as with any reference.
- **On H2's read (14:53):**
  - H2's measured case (a row's scope outliving `closeAllGestures()` ended another control's gesture) is cured by the level numbers. Their probe G7 passes on this patch.
  - `closeAllGestures()` no longer throws when the step's room fails. It falls back as the scope's end does: the gesture is taken back whole, every level is closed and counted. Their probe G9 passes.
  - The end's comment now says that a source's put-back can fail too. If the take-back's own put-back then fails (memory gone for good), the noexcept end ends the application. H2 judged that acceptable.
  - The assignment `x = b.gesture()` over an open `x` makes one step, not two, as the header says. H2's G8 expects two and fails by design.
- **On H2's second read (15:25), the hole the level numbers opened:** a bare gesture ended before a scope begun inside it (`beginGesture(); auto s = gesture(); endGesture(); s.end();`) left depth 1 for good, since the bare end popped the scope's number. That case is reachable through AppFrame's bare gesture round a workspace's call. Cured as H2 tried it:
  - bare levels carry the number 0;
  - a bare `endGesture()` ends the innermost bare level, and the innermost of any kind only when no bare one is open;
  - a scope's end goes through the same inner end, with its own number moved last.

  Two cases: the bare end before the scope's (then one step), and a bare gesture left open inside a scope that goes. Breaking the rule (a bare end taking the innermost level) fails BuildTest.cpp:864 and :865. H2's refiled probes on this patch: 13 of 14 pass, G17 (this hole) among them; only G8 fails, by design.

The cases:
- a row destroyed mid-drag;
- a scope ended once (by `end()` and then its own end, a moved-from scope, inside an outer gesture);
- a scope assigned over an open one (one level left);
- closed over its head, then a new gesture: the old scope's end leaves the new one open;
- outer ended first: still open, undo refused, then the inner's end makes one step (undone whole);
- closeAllGestures with the step's room failing: 2 closed, depth 0, taken back whole, nothing thrown;
- a bare gesture ended before a scope begun inside it; a bare one left open inside a scope that goes;
- closeAllGestures (3 levels closed; 0 at rest);
- the scope's end with its allocation failing.

Broken by hand: no destructor end fails BuildTest.cpp:789, :790, :792; a move that keeps the source live fails :784, :793, :794, :804, :812; no count fails :889; no take-back fails :913–:915. An end that ignores its number fails :832; one that ends the innermost level instead of its own fails :823, :848, :850, :851; a move-assign that keeps the old number fails :823; closeAllGestures rethrowing fails :944–:948; a bare end that takes the innermost level fails :864, :865.

**Measured (refiled):** the whole default tier on the tip plus h2-empty-gesture plus this commit: "100% tests passed, 0 tests failed out of 787", 24m15s. Not run: the nightly tier. Lint exit 0 (640 sources).
