# A cam map the idle gate refused, said (FP, 24 Dec): FILED, `patches/fp-cam-refused.patch`; NOT LANDED

sha256 `b3c6b7c21e425658dc363fb011a19ae88da16f4fd875b581853c598cad43ec7c`. The lead's ask of 09:45 UTC, on C's distinct mark (`c-idle-gate.patch` 8bca1715).
**Order:** the round's 27, `fp-followup`, `fp-true-stop`, then C's `c-tee-dyno-options`, `c-cam-both-lobes`, `c-idle-gate`, then this. All plain. `ui/`, `assistant/`, tests.

What a person sees when the map baked for their build would not idle and the automatic cam was kept:

| Where | Words | How long |
|---|---|---|
| The status line | "Cam map not kept: it would not idle (warm 350 rpm against 250, sd 28; cold 502 rpm, sd 14): see TUNE" (whole at 1100, in two lines; shorter forms without the figures) | 20 s once the bake is done, once a refusal. After a stop's words and a load's; under a load's it loses none of its seconds |
| TUNE, over the cam's table | "FORMULA IN USE: the map baked for this build would not idle, so it was not kept." | as long as it is so |
| TUNE, at the map's top | "Intake cam: automatic: its baked map would not idle" | the same, where there is room |
| The assistant, `get_status` | `intakeCam`: "automatic: the map baked for this build would not idle, so it was not kept" | the same; not there otherwise |

**A person's own switch to the formula over a baked map keeps today's words everywhere**, by C's mark, with a case in `ui` and one in the assistant's. A build opened that was refused earlier: TUNE and the assistant say it, the status line has no news.

**The line at the map's top was not enough, and its test did not see that.** In a picture at 1100 TUNE left the words out for want of room, while the test, which reads the words and not the picture, was green. So the note over the table has them, which is drawn at every width, and the cases now read what was drawn (`tuneMapDrawn`).

**C's `camIdleUnchecked`** (no content folder, so the map was never idled): TUNE says "...; in use; not checked for idle", or "Not checked for idle" alone where that has no room. Not in the status line nor the assistant's: my choice, it needs a broken installation (JUDGEMENT).

*Cases:* `ui.frame.bake.stale`, `ui.build` (its case `build.bake.camrefused`), the assistant's, and one NIGHTLY by a real bake: C's economy four asked to idle at 250 rpm, through the application's service and frame, with its picture (`ui.build.bake.camgate.pictures`, 23 s). Twelve breaks red.
**One break is not caught:** the note not drawn again when only the refusal changes. In the test's rig the running engine redraws it anyway. The line stays, for an engine at rest.
Lint clean. The whole tier and `asan` on this top: running; shipped builds' cams read stale under C's version 6 until the window's bake, so C's by-design red (`host.sim.bakes`) is expected there.
To read: VER-E (`ui/`), A (`Tools.cpp`, `ToolTable.cpp`), C (whether the words say what the gate means).
