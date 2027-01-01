# b-economy-drop-joined: the ten drops judged by their compile still running, not by a tenth of a second

Card B's, on the lead's lend of `tests/host/EngineTest.cpp` 3530 to 3560 (10:58) and with C's YES on the form, no word
changed (11:13). K's row 1 (`docs/handoffs/k-clock-verdicts.md`). For VER3; its place is (B)'s head. NOT YET FILED.

## STOPPED FOR THE OWNER'S PAUSE (1 Jan, 12:04 UTC by `date -u` 12:04:58)

**Where it stands:** written and measured in `/home/user/tee-ed` (branch `b-economy-drop-joined` off 6fd0c711), not
committed. The working file also holds a SCRATCH case (appended at the file's end, `[scratch]`) that must be taken out
before the commit. The mend's own diff is kept apart, in the repository, at `patches/b-economy-drop-joined.wip.diff` (a work file, NOT the filed patch: `git apply` it over 6fd0c711).

**The change** (case "a bake asked at Economy measures at the full rate: the full-rate service's tables to the bit",
`[engine][sim][bake][nightly]`, the night entry `host.sim.nightly`): in the ten-toggle loop, the reset's
`CHECK(elapsed < 0.1)` at :3546 becomes C's :3443 form: `compileRanOn` (`!FullRateProgram::of(economy)->ready()` and
`compilesStarted()` unchanged) CHECKed, with `seconds < 1.0` as a backstop and `CAPTURE(seconds)`, plus a two-line
comment. 1 file, +8 −1, all inside 3543 to 3556. The count of one compile after the loop stays. VER3's LOW at
:3403 to :3405 is NOT taken (C has it in its knock file; the lead and C: keep to 3530 to 3560).

**MEASURED:**
- The case alone, green: 150.5 s, 5645 assertions. 0 warnings.
- The break (`~CalibrationBakeService` waits on `FullRateProgram::of(sim_)->waitFor(10 min)` when the program is
  rate-defined): red at `compileRanOn` on every toggle, and at the backstop, each drop 7.8 s.
- The judged block repeated (the scratch case: `finishAll()`, then the ten drops, judged as the mend judges them):
  **200 times alone: 2000 drops, 0 red, the longest drop 0.0204 s** (11:12:34 to 11:42:30).
- **Four processes abreast, 50 repeats each, beside four CPU hogs (11:42:30 to 12:06:29): 2000 drops, 0 red; the
  longest drop 0.0295, 0.0329, 0.0291 and 0.0301 s.** The hogs were stopped with the run. Both halves of the 200 are in.

**Next step when we resume:** take the scratch case out (`git checkout` the file, then apply
`patches/b-economy-drop-joined.wip.diff`, then delete that work file); commit signed; `scripts/lint.sh`; the tier from empty trees; `git format-patch` into
`patches/b-economy-drop-joined.patch`; its sha256, base 6fd0c711 and tier to VER3, P, K, IE-C and the lead.

## Owed elsewhere, as we stop

- `b-shared-sim` (fc9c0998): VER-E GO with two LOWs (section 67); its place is the head of the window after (B). LOW 1
  is mine before that window: with a program given, `Options::checks` is ignored without a word (a line, or a word in
  the field's comment).
- GARAGE v4 (d2faf7c6): with VER-F; IE-C's lay through the lead.
- HEAT's `heat-build-whole` (window (C)) carries one line of mine in `applyFields()` and a case in
  `tests/shell/BuildFilesTest.cpp`, on my yes.
- K's row 6 (`WindowPostTest.cpp:155`): mine to judge, a card after (B); the margin is wide, so it waits.
