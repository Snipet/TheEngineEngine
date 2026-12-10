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
