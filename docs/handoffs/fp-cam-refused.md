# The idle gate's verdict on a baked cam map, said (FP, 24 Dec): FILED, `patches/fp-cam-refused-v2.patch`; NOT LANDED

sha256 `4c8c4095d96bc228459897c784e56b16360c3a48e7847d9188a26a53051cc0f1`. Over C's gate as refiled (`c-idle-gate.patch` 9aa3d7e0; the states: `c-idle-verdict.md`). It replaces `fp-cam-refused` b3c6b7c2.
**Order I ran it in:** the round's 28, `a-fault-stop-cases-v3`, `a-fault-stop-unread-v3`, `fp-followup`, `fp-true-stop-v2`, C's `c-tee-dyno-options`, `c-cam-both-lobes`, `c-idle-gate`, then this. All plain. P's chain patch comes between C's and this; not tried.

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

**Two mends of tests in it, not the program's:**
- (now `patches/fp-own-keys.patch`, sha256 `827aa858d1f8e13960b18ccf73f7ce0d3eb1d4ec39ef565c28eaf3950faf597a`, by itself for the round after, over `fp-true-stop-v2`) `build.bake.cells` and `build.bake.checked` (mine, in the round) took a shipped build's tables as current. After any change under `sim/` they are not, until the window's bake: RED on C's gate without this. They now write the keys themselves.
- `TuneRowsTests`' nightly walk (`ui.build.tunenightly`) took `camInRefused` for a row: RED on C's gate alone; left out beside the keys.

Lint clean. **The whole default tier: 1099 of 1100 (1549 s); the one red `host.sim.bakes`, at EngineTest.cpp:1508 alone (the shipped cams, stale until the window's bake: C's, by design). `asan`: 494 of 494.** MEASURED, Linux, ended 16:55 UTC (my local a63f49f).

**A v3 follows C's next refile of the gate** (in hand, `patches/wip-fp-cam-refused-v3-NOT-FILED.patch`): the news is a verdict's and not a person's switch, as the table above says (VER-E, MEASURED: v2 says it again at the switch); the words of a map switched on by a person over the cam's map alone (a case); "in use: ..." in `get_status` (A); and it goes over `fp-own-keys`.
To read: VER-E (`ui/`), A (`Tools.cpp`, `ToolTable.cpp`: the words and one state more), C (the table above).
