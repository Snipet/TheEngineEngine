# U2: the rev limits said together, and two follow-ups (proposal, 10 Dec)

The owner's report of 29 Nov (`docs/handoffs/owner-desktop-link-report.md`): item 6 (5.2, "several rev-limit concepts
with unclear precedence"), item 10 (5.5, "the Bore x Stroke readout updated late"), and the lead's follow-up on
"One of the 17 listed layouts." Item 1 is a proposal; nothing of it is built. Items 2 and 3 are cases on a local tree
(tip 1703231f), not pushed.

## 1. The rev limits (proposal)

### The rule the engine obeys (read in `sim/`, closed; not changed)

`Ecu::redlineFor` (sim/ecu/ecu.fm:125) and the base (sim/engine.fm:783-791). One redline, `ecu.redRpm`, used by the cut,
the gearing, the boost's design speed, the timing tables and the telemetry's `engine.redline`:

1. **ECU model Maps (`ecu.model` 1) with `ecu.limiter.speed` above 0:** the redline IS the limiter speed, at least idle +
   200 rpm. The layout's redline, the trim and your own engine's redline are not read.
2. **Otherwise:** base + `engine.redlineTrim`, at least idle + 1500 rpm, where the base is
   - your own engine (MY OWN ENGINE): its `engine.redlineSpeed` when above 0, else what keeps the pistons under 25 m/s
     (a diesel: 13.5 m/s), at most 20 000 rpm;
   - a listed layout: the layout's redline (a diesel: at most 0.6 of it and 405 / stroke).
   Under the reference ECU (`ecu.model` 0) `ecu.limiter.speed` is not read at all.

### What is wrong today

- ENGINE shows the trim and (own engine) Redline as live rows in every state, though under rule 1 neither is read.
- CAR's gearing chart (`CarWorkspace::limiter`, CarWorkspace.cpp:400) and TUNE's LIMITER lamp (TuneWorkspace.cpp:1535)
  take `ecu.limiter.speed` whenever it is above 0, also under `ecu.model` 0, where the engine ignores it. This is the
  report's 6 600 rpm that CAR "kept showing".
- Nothing says which one wins, or the figure the engine runs to.

### Proposed: one function, said in ENGINE, read by TUNE and CAR

**A. `RevLimit revLimitOf(const FieldDoc&)`** beside `sizeOf` (ui/views/engine/EngineModel.h, U2's): which rule is in
force (`limiter`, `ownRedline`, `ownPistonSpeed`, `layout`, `diesel`), the rpm it gives, the base and the trim it adds,
and whether the idle floor lifted it. A mirror of the sim's rule, as `sizeOf` is of the size, checked against the model's
own `ecu.redRpm` (`EnginePlayer::read`), never against a copy of the rule. The idle in the floor is the warm idle
(`idleBase` + the idle trim); the cold fast idle is not mirrored and the case says so.

**B. ENGINE's page** (RUNNING section, every state): a `result "Redline" "7000 rpm"`, and one line of words naming its
source, in the forms
- "The Inline 4's 6800 rpm, trim +200." / "Your Redline, trim 0." / "From piston speed (25 m/s), trim 0." /
  "A diesel: held to 3270 rpm by its stroke.";
- under rule 1: "TUNE's limiter speed sets it." and then `engine.redlineTrim` and `engine.redlineSpeed` are **absent**,
  each with the reason "TUNE's limiter speed (6600 rpm) is the redline while it is set: this is not used." (the
  sidebar's own rule: only what the engine reads is live; a search answers the rest with its reason);
- when the idle floor lifted it: "At least the idle + 1500 rpm."

**C. TUNE's limiter (U4).** `ecu.limiter.speed`'s row:
- under `ecu.model` 0: absent, reason "The reference ECU cuts at the engine's redline (7000 rpm, set on ENGINE). Set
  the ECU model to Maps to give the limiter its own speed.";
- under model 1, at 0: a result under it, "0: the engine's redline, 7000 rpm (ENGINE)";
- under model 1, above 0: a result under it, "This is the engine's redline: ENGINE's trim and Redline are not used.".
The LIMITER lamp's "at ..." reads `revLimitOf(doc).rpm`, not the field.

**D. CAR's gearing chart (U4).** `CarWorkspace::limiter()` returns `revLimitOf(doc).rpm` (or the telemetry's redline,
which is the same rule live). Its own field reading goes.

### Asked of U4 (TUNE and CAR)

1. TUNE's limiter row as in C, by the page's `absent` and `result` lines (TUNE's page, U4's).
2. TUNE's lamp and CAR's `limiter()` from `revLimitOf` (one include of `views/engine/EngineModel.h`; or the lead names
   a shared home and I move it there).
3. A case of theirs: `ecu.model` 0 with `ecu.limiter.speed` 6600 on a 7000 rpm build: CAR's chart limit is 7000
   (fails today).

### Cases (U2's)

- **R1, the rule as the model works it:** `revLimitOf(doc).rpm` against `ecu.redRpm` read from the player on every
  shipped build (the bake gate's way), and on edited states: model 0 and 1, the limiter at 0 and above, an own engine
  with and without Redline, a diesel, a trim that sinks the redline under idle + 1500. Fails under: the limiter read
  under model 0; the trim added under rule 1; the diesel's hold dropped.
- **R2, the page:** under rule 1 the trim and Redline are absent with the reason and the result says the limiter's
  figure; under rule 2 both are live. Fails under: the trim shown live with the limiter set.
- **R3:** no build changes value on load (C5's sweep, extended): the page writes nothing.

The owner's report also asked "derive one from another". This proposal derives nothing new: it states the rule the
engine already obeys, in one place, and makes every view quote that one figure.

## 2. The bore x stroke line (done: a case, nothing to mend in ENGINE)

Case `build.engine.boreline` (tests/ui/build/EngineSidebarTests.cpp): first.json; `engine.bore` typed "90" in its
row and committed with Return. The stage's text (every text primitive inside the stage's rectangle, hashed) is
compared with first.json loaded with a 90 mm bore from the start.

- While typed and not committed: the stage is unchanged (the document does not have the value yet).
- After the commit: the stage equals the reference on the **first** draw, 0 frames later. No bake is waited on (the rig
  has none).
- Forced failure: the stage's `model()` not remade on the document's revision: the case fails (its first guard: the
  stage's text no longer depends on the bore).

So the stage's BORE X STROKE line is current on the frame after the value is committed. What the report saw is either
the value typed and not yet committed (Tab or Return commits it; the agent's report says it committed with Tab), or the
DYNO ribbon's "on the old tables until baked", which is the bake and says so. Nothing to mend in ENGINE. Kit item 8
(the stored value shown while editing) is J2's and covers the first.

## 3. "One of the 17 listed layouts." (done: a case)

The figure is now the Layout field's own list's length (`engine.layout`'s choices); a document whose Layout field has
no list says "One of the listed layouts." Both the line and the button's help. Case `build.engine.listed`: the real
Spec's fields with the list as shipped (17), cut to 5, and empty. Forced failure: the figure written as 17 again: the
5 and the empty case fail. The goldens do not move (the shipped list is 17).
