# ENGINE's four handles: what stands between the pilot and a person (IE-3, 1 Jan 2027, 11:51 UTC)

*Asked by the lead at 11:47. "Measured" was run today on (B) with H2's key, tree `fc2edd1a`, Linux. The rest is read, or said to be judgement.*

**In short: it works on a running engine, and little is missing.** One fault to mend before pictures go to the owner (the column lags a drag), then the switch and its goldens.

## WHERE IT STANDS: paused at the owner's word (1 Jan, 12:05 UTC)

**The lag (point 5) is mended and cased, NOT FILED.** `patches/wip-ie3-column-follows-NOT-FILED.patch`, a plain diff over `fc2edd1a` ((B) with `h2-rotary-key`). Lent by IE-1 (`AppFrame.cpp`, `.h`) and by V for IE-2's ground (`FieldInspector`, `RowsPage.h`, `InspectTests.inc`), each yes on 1 Jan.
- While a value is held, the page's worked-out lines alone take their values of now. Nothing is laid out. An Escape puts them back; the page is made again once, at the let-go. It mends a row dragged in the column too, on today's default stage.
- MEASURED: the two new cases green (`inspect.follows`, `build.engine.follows`); broken eleven ways, 11 red.
- **NOT DONE:** `ui`'s day tier, lint, a night; no golden looked at.
- **OWED to IE-1:** the cost of a frame of a drag on the heaviest page, before and after, in ms; the focus held in the frame's case (the typing and every row's place are held in the kit's); the sum when filed.
- **OWED to V:** one thing beyond the words of the loan, to be said and agreed: `layout()`'s count of a result's lines is now a small function of its own, used by it and by `followResults()`, so that the two cannot differ. Its behaviour is meant to be the same.
- **Next, exactly:** tell V; measure the cost; day tier, lint, night; file; VER-G and VER-E read.

**Then the question to the owner** (the lead puts it): the pictures of the built thing, the column following, and VALVES' lines confirmed by IE-C. Nothing is uploaded yet. **The lines to start it with, from today's `main`.** In the folder that holds the application:

| | As a person types it |
|---|---|
| macOS, in Terminal | `./TheEngineEngine.app/Contents/MacOS/TheEngineEngine --pilot engine --pilot valves` |
| Windows, in PowerShell | `.\TheEngineEngine.exe --pilot engine --pilot valves` |

MEASURED on Linux alone, on (B): both switches together start the application and ENGINE's handles are there. Not tried on macOS or Windows, nor on `main` itself (READ: both pilots and the switch are in it).

### The whole program, driven as a person would (the lead's ask of 11:46): a REHEARSAL, green

On `fc2edd1a`, a release build in a real window under Xvfb with software Vulkan and a silent sound device, 1600 x 1000, both pilots on (12:01 to 12:02 UTC). Two revs; three builds opened over the running one; a bank's angle dragged out and back by its row, and undone; the bore dragged by its wall, and undone; `intake.model` and `exhaust.model` to 0 and back; a four-rotor picked over the V6, switched off and started again, twice; the first build opened again.

- **The engine ran after every step; 0 faults; every value asked of the simulator was there.** 47 of 82 checks held. The other 35 are all my own error: each asked the window for `peak`, which it does not know. They are out of the script now.
- **The sound, read from the window's own recording:** silent only 0.39 or 0.40 s at each of the four builds opened, at the four-rotor picked and at one model flipped; and where the key was off (0.65 and 0.73 s). **Not silent under either drag.** Nobody listened.
- **To do on P's final tree, once it is named:** the same again. `probes/ie3-person.txt` (the script) and `probes/ie3-quiet.py` (the silences of a recording):
  `SDL_AUDIODRIVER=dummy scripts/xvfb-run.sh build-app/bin/TheEngineEngine --first-build content/builds/first.json --workspace engine --pilot engine --pilot valves --size 1600x1000 --frames 10 --script ie3-person.txt --record out.wav --screenshot out.png`
  The application is built with `cmake --preset release -B build-app -DTEE_BUILD_APP=ON -DTEE_BUILD_TESTS=OFF`; the first build takes some twelve minutes.

**Nothing of mine is running.** No wake-up of mine is set. **(B): nothing open;** `ie3-stage-sides-2` and `ie3-listen-bound` wait for the window after it. The search's card stays a card (the lead, 11:47).

---

1. **Built, and on `main`.** Bore, stroke, rod and compression, dragged, typed or by the keys: `ie3-engine-pilot` and its followers, 22 Dec, behind `--pilot engine`. VER-G: GO on each. Its cases run in every day tier (508 of 508 today) and night (30 of 30).
2. **Turned on by a launch flag alone,** `TheEngineEngine --pilot engine`. There is no setting in the application. It is off because the plan says so: "today's ENGINE stays the default until you say otherwise". The owner has not been asked.
3. **The road under it is (B)'s, measured.** Each handle dragged to and fro for 2.4 s over seven idling builds, listed and own, through the host: 25 drags, **0 engines made, 0 silences, none stopped.** The idle fell by 23 % at most (the big diesel's compression) and came back. So the sound follows the hand, as the owner chose on 22 Dec.
4. **The owner's cap of 21 Dec holds and is said.** The bore dragged under a valve's width: the section draws both valves at the bore and says "HELD AT THE BORE". The handle stops at the bore's least with a hatched edge and the reason. ENGINE says nothing of an intake runner over the bore: its page is AIR.
5. **FAULT, measured: the column lags.** Held at 99 mm the drawing says 2.86 L while the column still says "Displacement 1.98 L, a cylinder 496 cc", beside a bore that does follow. It is right on letting go. The page is made again only when no gesture is open (`AppFrame.cpp:2202`).
6. **A limit a person can reach:** the bore at its very least (27.8 mm on the 2.0 L four, 0.23 L) brings the engine down to 233 rpm. The amber words are there; the stop is the simulator's own.
7. **What it does not do:** a rotary and a two-stroke keep today's drawing. A listed engine's rod is dim and says why. No layout, bank or pin by hand on the drawing: phase 3 of the plan.
8. **Nobody has held it:** no person, and no Mac or Windows window test of a drag that I know of (`shell.window.edit` is Linux's). The plan's own last condition is "you have seen it, and tried it on your Mac".
9. **To finish, judgement:** (a) the column's worked-out lines follow during a drag: some 30 lines and a case; (b) ENGINE's default made the pilot's stage: two one-line files, and the goldens that move, 15 of `engine.*` at most, `frame.engine`, and each other frame with ENGINE behind it, each named with its reason; (c) the tests of today's stage kept or retired, one by one. **Two to three hours of mine and a night.**
10. **Grants:** (a) `ui/app/AppFrame.cpp` or `ui/kit/inspect/FieldInspector.cpp`, IE-1's and IE-2's ground; (b) `ui/views/engine/register.h` and `pilot.h` are mine, the goldens move only by the lead's ruling after the owner's yes. VER-F and VER-G to read.

**My order:** (a) now, for it is a fault whether the switch is thrown or not. Then pictures to the owner, at rest, held, stopped, with one question: does it go on by default? Then (b) and (c) on their yes.

**The same question stands for VALVES** (`--pilot valves`, IE-C's): built, read, off in the same way. One question to the owner could cover both.
