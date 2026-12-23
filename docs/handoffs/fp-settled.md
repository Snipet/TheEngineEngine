# The status that never says Settled: `fp-settled-v2.patch` (FP, 23 Dec)

**`fp-settled` alone does not close "never settles".** The bake's worker can leave the state on Checking after its bake was given up, rarely, and the status then never says Settled either
(`fp-stamps.md`, row 3). That is closed by `fp-stamps-given-up.patch`, in `host`, C's to read. Only with both in is it closed as far as I know.

**v2, 23:00 UTC, in place of `fp-settled.patch` (9c4c200e).** VER-S found that the first mend said Settled early in a new way: 22 of its 62 Settled came with the coarse curve in and the whole one
ready but not yet taken, for one frame (the old code: 1 of 28 that way). The coarse curve carried the build's hash too. **The cure, VER-S's:** a curve that is not refined is not current.
**The case:** `build.dyno.current`, in `ui.build`: the real predictor, stopped being ticked after its coarse curve until it is done. It comes every time (8 of 8). VER-S measures the application again.

| The break in `ServiceDyno::predictedCurrent` | Red in `DynoBeforeTests.cpp` |
|---|---|
| the hash alone (v1) | 86, 88 |
| the refined curve alone, of whatever build | 94 |
| always current; never | 83, 86, 88, 94; 90 |

**Trees touched:** `app` (`FrameSources.cpp`, `.h`), `ui` (`AppFrame`, `Demo`, `Workspace.h`, `HostSources.h`), `tests` (`shell/CMakeLists.txt`, `GarageLoadTest.cpp`,
`FrameTests.cpp`). Not `shell`, `host`, `sim` or `content`. `app` is counted, so it lands with a `[soak]` of its own or another push's. Reader: VER-S.

**What holds the too-early Settled:** `ui.frame.settled.askedTwice`, `FrameTests.cpp:2223`: in the idle frame between a request and its making, with the old curve in, the frame must
still wait. It is a scripted dyno, so the frame comes every time. `shell.app.settled`'s last check asks the same of the real `ServiceDyno` and `LateDyno`: an edit no frame has seen,
nothing busy, not settled. No case catches the idle frame in the real application, where it comes by chance.

VER-S's finding (`ver-s.md`), given to FP by the lead. MEASURED on Linux, Release, 4 cores, through the application's own frame
(`app::makePanel`, no window), unless marked. "Stuck": nothing at work, and the frame still waits on "the dyno's prediction of the last change",
watched for 8 s; VER-S watched a minute, and READ, nothing would end it but another edit.

## What happens

| Tree | What was done | Result |
|---|---|---|
| tip 09fb971 | A build opened 1 s after the start: `first.json` and the 31 archetypes, once each | **stuck 32 of 32** |
| `main` 028a81d9 | The same, `first`, `vr6-28`, `rotary-twin-13`, `v12-65`, `diesel-20-common-rail`, `turbo-four-20-gdi` | **stuck 6 of 6** |
| both | `turbo-four-20-gdi` at once after the start | stuck 2 of 2 |
| both | the same, 5 s after | stuck on `main` (1 of 1), settled on the tip (2 of 2): chance, below |
| both | the same, 15 s after, or once the start had settled | settled 4 of 4 |
| `main` | `diesel-pickup-tuned` open and settled, then **two ordinary edits 2 s apart** (the car's mass) | **stuck** |

So it needs no opening soon after the start: **any change made while the prediction of the one before is still being made** does it, if no bake
follows. A prediction took 3 to 25 s here. On a build with a baked table most engine edits are followed by a bake, whose tables are a change
of their own and hide it. A diesel has no table, and no edit of the car is baked.

**What a person sees:** the status line without the word Settled, though the curve shown is right and current. **What the assistant sees:** `get_status` with
`wait_seconds` waits out its whole limit and answers not settled (READ, `assistant/src/Tools.cpp:495-518`).

## The cause, shown

The frame's own, not the host's prediction, which ends and gives the right curve. `AppFrame::tick` took the document's revision when
`busy()` rose and gave it to the curve when `busy()` fell. The dyno is busy through an edit's quiet, and still busy with the old curve, so two requests
are one busy stretch. The frame's state at each change (revisions by their first half):

```
busy 1 doc b44b4dfa asked b44b4dfa curveOf b44b4dfa   the start's prediction
busy 1 doc d33c8645 asked b44b4dfa curveOf b44b4dfa   a build opened: "the dyno's prediction"
busy 0 doc d33c8645 asked b44b4dfa curveOf b44b4dfa   its curve is in: "the dyno's prediction of the last change", for good
```

The chance at 5 s: if the old curve ends inside the new edit's 0.25 s quiet, the request finds the predictor idle, and a frame can fall between the request and
its thread's first act. That idle frame lets the revision be read again.

**The same frame is a fault the other way:** there the old code says **Settled while the curve is still to be made**. Seen once in the traces (a bake's
tables written, `busy 1`, `busy 0` with nothing waited on, `busy 1`). One frame long, but one who polls can catch it.

## The mend

`DynoSource::predictedCurrent()`: the curve is of the build as it stands now. `ServiceDyno` compares the hash its curve is of with the build's, both of
which it kept already; `LateDyno` passes it on; the demo says its own. `waitingOn()` asks that, and the frame's three members for it go. 11 files, nothing under `sim/` or `host/`.

**The cases:** `ui.frame.settled.askedTwice` (a scripted dyno: the two edits, the idle frame, a prediction that fails), and `shell.app.settled` (the real application: a
diesel opened during the start's prediction, then an edit no frame has seen; 16 to 23 s here), an entry of its own.

| The break | Red |
|---|---|
| The old code put back | `FrameTests.cpp:2215` (never settled) and `2223` (settled early); `shell.app.settled` (never settled) |
| `waitingOn()` without `predictedCurrent()` | `ui.frame.settled`, `askedTwice` 2223, `shell.app.settled` |
| ... without the error's test | `askedTwice` 2227 |
| `ServiceDyno` always current; never current | `shell.app.settled`, each |
| `LateDyno` always current; never current | `shell.app.settled`, each |
| The demo not saying its new curve's revision | `ui.frame.settled` |

## The patch

sha256 `5933b16687aca0df5940252b67c694f258c35b02e3bdc3a2644dcf4f73d3c7ed`, base 09fb971. It applies to the tip, to `main` 028a81d9, and with `fp-kept-host-v2` in either order
(one tree both ways).

**Run of v2:** `ui.build`, `ui.frame.settled` and `askedTwice`, `shell.app.settled`: pass; lint ok. The whole default tier 1056 of 1056 (23:33 UTC) and the `asan` preset 485 of 485, on this commit.

**Run of v1:** `asan` preset 485 of 485, and the whole default tier 1056 of 1056 in 1377 s (22:41 UTC), both on the same code with the application's case at the end of
`GarageLoadTest.cpp`; it was moved up in the file afterwards, so that the two patches do not meet. The filed commit itself, on its base: built, lint ok, and both cases with the
garage's, the bake's, the undo's and the entries' 10 of 10. Not run: nightly, tsan, macOS, Windows, a real window.
