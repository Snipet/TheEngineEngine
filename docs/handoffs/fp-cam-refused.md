# The idle gate's verdict on a baked cam map, said (FP, 30 Dec): FILED, `patches/fp-cam-refused-v3.patch`; NOT LANDED

sha256 `e48cdd0d0173968efd62a669d657756da37cd46d9a4f4143f2ee86a484680659`. Over C's gate in its fourth form (`c-idle-gate-v4` 980bac95), and with it, in one window. Base: the whole next application round (the queue's list, 20 files) and then the gate's five commits, all by plain `git am`; `fp-car-rows-v5` goes over it plainly too.
**It does not apply on the gate alone:** its cases stand on `fp-own-keys`, `fp-followup` and `a-fault-stop-cases-v3`. Those test files are the only conflict; no line of the program.

What v3 changed over v2 (4c8c4095):
- The news is a verdict's, never a person's switch (VER-E: v2 said it again at the switch). "in use: ..." in `get_status` for a map a person switched on (A).
- The nightly real bake (`ui.build.bake.camgate.pictures`) asks 200 rpm, not 250: at 250 the engine sat on the gate's bound by the seed (VER2's finding on C's cases, and mine had the same). It now holds that the warm idle is past the bound by more than 10 rpm: MEASURED 350 rpm against 200, 150 off, the bound 100.
- C's unrounded figures (`camRefusedIdle`) are not used: a person reads whole rpm, and the words carry them.
- Seven breaks on this base, each red. My cases by day and night green, `ui.build.tunenightly` among them (625 s beside another).

The gate measures whether the idle HELD THE SPEED ASKED, not a stall (C): so the words say that.

| State | The status line, once, 20 s | TUNE, as long as it is so | `get_status`, `intakeCam` |
|---|---|---|---|
| Refused here | "Cam map not used: it did not hold the idle asked (warm 350 rpm against 250, sd 28; cold 502 rpm, sd 14): see TUNE"; at 1100 the warm idle's figures alone, in two lines | "Intake cam: automatic: its baked map did not hold the idle asked"; the note over the table, at every width: "FORMULA IN USE: the map baked for this build did not hold the idle asked, so it is not used." | "automatic: the map baked for this build did not hold the idle asked, so it is not used" |
| Refused in an earlier session (the file's mark) | nothing | the same | the same |
| Refused, and switched on by a person | nothing at the switch; when judged again and still not held: "Cam map did not hold the idle asked (...): see TUNE", never "not used" | "Intake cam: baked; in use; did not hold the idle asked", or "Did not hold the idle asked" where there is no room | "the map baked for this build, by the owner's own switch, though it did not hold the idle asked" |
| The verdict being measured again | nothing (the ruling) | as it was | `settled` false, `waitingOn` "the check of the idle on the baked cam map" |
| The refusal ended by the idle put right | "The cam's map is in use again" | "Intake cam: baked; in use" | gone |
| Never idled (no content folder) | nothing | "...; in use; not checked for idle" | nothing |
| A person's own switch to the formula, over a map or over one reset by hand | nothing | today's words | nothing |

**No "at N rpm" in a person's hands:** the idle may have been moved since the verdict, and then N would be wrong; the figures carry it where they were measured on the build in view.
The words are of the build in view alone by C's keys; my own guard is out, and VER-E's cases are green without it.
A refusal's news is said again when that build is opened again in one session. LOW, left.

*Cases.* `build.bake.camrefused` (each state by its fields, the hole among them: the map reset, Auto on, the key current), `ui.frame.bake.stale` (the line and the picture), the assistant's; and NIGHTLY by real bakes, 70 s, `ui.build.bake.camgate.pictures`: refused, with its picture; another refused build; its spark baked alone; switched on by a person and judged again (C's page: not tried there); the idle put right; "not checked" of its own build alone.
Sixteen breaks, each red. MEASURED, Linux. One line no case holds: the note drawn again when only the refusal changes and the engine is at rest.

Lint clean. **The whole default tier: 1099 of 1100 (1549 s); the one red `host.sim.bakes`, at EngineTest.cpp:1508 alone (the shipped cams, stale until the window's bake: C's, by design). `asan`: 494 of 494.** MEASURED, Linux, ended 16:55 UTC (my local a63f49f).

(The line above is v2's.) **v3: the tier and `asan` on the base above: passed 1124, failed 1, skipped 0 of 1125; `asan` passed 502, failed 0 of 502.** The red: `host.sim.bakes`, five cases, all at `EngineTest.cpp:1558`: the shipped V12's tables are not current on a simulator the gate has changed, until the window's bake (C's, by design, as v2's :1508). MEASURED, Linux, 30 Dec, ended 20:48 UTC; not run again.
**A: GO on the assistant's half** (a break of its own red at `ToolsTest.cpp:2408`). VER-E reads `ui/`.
To read: VER-E (`ui/`), A (`Tools.cpp`, `ToolTable.cpp`: the words and one state more), C (the table above).
