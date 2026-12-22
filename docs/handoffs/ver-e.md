# VER-E: the independent review of the editing packages' patches (22 Dec 2026)

*Each patch applied as filed, read against [interactive-editing.md](../plan/interactive-editing.md) and the lead's rulings, built, run and broken on Linux
(clang, the dev preset). MEASURED: run here. READ: in the code. JUDGEMENT: mine. Not run by me for any patch: macOS, Windows, a real window, a person's hand.*

| Patch | sha256 | Verdict |
|---|---|---|
| `iec-valves-handles-pinned.patch` | `1ef23990…` | **GO** |
| `iec-valves-today.patch` | `a8d34771…` | **GO** |
| `iec-valves-bench-cap.patch` | `40a4bc07…` | **GO** |
| IE-1's eight, `ie1-fielddoc-gesture` to `ie1-table-left` | section 2 | **GO**, together |

## 1. Today's cam stage: IE-C's three (verdict 12:24 UTC)

**GO for all three. No fault left that I could find; four rare corners no test holds, each LOW, none a reason to wait.**

### Applied and run

- `git am` in order on `3a4db99`, the base the page states: no conflict. sha256 in full:
  `1ef239903c74b6dc78a3f4ba055f0b0e853aefd2245646cd095ca37be5101695`, `a8d34771db7fdada86b8a7c978fcbfa0b6657f80daf9077b859e18e73bd5153c`,
  `40a4bc077bbaa69ecf38d22a95613f716e5137ca2a364520d620bb74084652bc`.
- Paths: `ui/views/valves/` and its two test files only. Nothing outside the package's own.
- Build: no warning. Lint ok (637 sources). No golden file changed.
- **The three together, the whole default tier: 772 of 772, no failure.** Run in two halves, two jobs each, and
  `host.timing` by itself. (Corrected 12:36 UTC: the machine was not quiet for `host.timing`, as I first said; a test run of mine in another
  tree, which I thought stopped, was still going. It passed under that load, which is the harder case. This tree was not touched by it.)
- Nightly, those the page names: `ui.build.reverse`, `shell.workspace.valves`, `shell.workspace.engine`: 3 of 3. (`ui.frame.pictures` checks nothing; not run.)
- **Not run:** the first or the second of these filings alone. The first of the FIRST filing (`fe99bf21…`) alone: 763 of 763 without `host.timing`.

### The first filings, and what they led to

Twelve mutations on the first filings (`fe99bf21…`, `94e601b7…`, `43033276…`): four caught, eight not. With the eight applied together, 320 of 320 `ui.` tests passed.
On the real document a peak dragged straight across dropped the lift's noted source, by a rounding of the lift. IE-C mended the fault and pinned all eight, and refiled.

### Broken again on the refiled three (all VALVES cases run for each)

| Broken in `ui/views/valves/` | Result (`ValvesHandleTests.cpp`, or as named) |
|---|---|
| The lift can only go up | caught, `moves`, 167 |
| A reach of 13.5 px, not 11 | caught, `reach`, 225 |
| The reach doubled sideways | caught, `reach`, 225 |
| `closeGestures()` leaves the gesture open | caught, `closed`, 352 and 354 |
| Left and Right taken by the stage | caught, `pedals`, 501 |
| "Moved" not cleared at the next press | caught, `press`, 296 |
| The bore's cap only from 1.1 times the bore | caught, `valves.benchcap`, `ValvesTests.cpp` 669 and 670 |
| A port mark goes the wrong way; jumps to the hand; writes the other port's duration | caught, each, `ports`, 387, 388 and 391 |
| The exhaust's centreline goes the intake's way | caught, `moves`, 167 |
| The 1 mm duration worked out from where it is now, not from the press | caught, `moves`, 156 and 167 |
| A mark may be dragged off the end of the plot | **NO TEST FAILS** (1) |
| A seat mark pushed past its lobe's middle stops at 0 and does not grow again | **NO TEST FAILS** (2) |
| A free valve with stage B engaged: its ring writes stage B's lift | **NO TEST FAILS** (3) |
| A free valve's closing not wrapped at the cycle's end | **NO TEST FAILS** (4) |

### Findings

| | Weight | |
|---|---|---|
| Survivors 1 to 4 above | LOW | MEASURED. Gaps in the tests, not faults in the code. (3) is a state the page already calls wrongly drawn today (its fault 5), so pinning it now would pin a fault |
| A press that does not move, on the real document | cured | MEASURED on the first filings: no undo step, the source kept |
| A drag straight across, on the real document | cured | MEASURED on the refiled three: the lift and its source untouched; a drag straight up leaves the centreline and its source |
| A drag out and back to the start leaves an undo step that changes nothing, and drops the redo steps | MEDIUM, not this package's | MEASURED on `tee::Build`, where the gesture keeps a change whose two ends are equal. `MemoryDoc` does not do it, so no case on `MemoryDoc` can show it. It is with the host's sessions |
| A free valve stated to close at exactly 720 degrees is written as 0 by a drag of its peak straight up | LOW | READ (`en::wrap(kept(close) + turned, 720.0)`): the same place in the cycle, another number |
| Escape does not take a drag back on today's stage | as the plan says | READ. Known; the shared handle brings it |

**Could a person lose work or be surprised?** A click leaves the build, the undo steps and the redo steps alone. A drag is one step. A drag the window interrupts keeps what was done, in
one step, and holds no later edit. The driver's four arrows stay the driver's during and after a drag.

**The application's tree** (added 13:11 UTC; I had not built it when I gave the verdict). The dev preset leaves the application out. The four files these patches
change are all compiled by the dev tree. Built since with `TEE_BUILD_APP=ON`, the three on top of IE-1's seven as filed at 12:33: no warning from our code, and the
window and probe cases 17 of 17 (Xvfb, software Vulkan). Not run: those cases with the three alone.

**On the working branch's tip of 12:24 UTC** the three apply with no conflict. I did not build them there.

## 2. The interface under the handles: IE-1's eight (verdict 14:19 UTC)

**GO, the eight together** (the lead's ruling is one push). They cure a fault of today's application, below. Five gaps in their tests are named; none is a reason to wait.

### Applied and run

- `git am` in the page's order on `a9f28d6`, no conflict; the sums are the page's of 13:49 (`bf258970…`, `9f3628ed…`, `4c466981…`, `c43b46fa…`, `ca3523b7…`, `a1ce298b…`,
  `527815e7…`, `1022e911…`).
- Paths: `ui/kit/bind`, `ui/app` and their tests; outside them, on the lead's word, four files of `app/`, two of the shell's test files, `docs/controls.md`, and a few lines in the two
  demos' read-only documents.
- **The dev tree, the eight:** no warning, lint ok (643), no golden changed. The whole default tier 773 of 773, `host.timing` last with nothing beside it. Nightly: 8 of 8 (of the 16 the page names).
- **The application's tree, the eight:** no warning; window and probe cases 17 of 17 (Xvfb, software Vulkan). `app/Main.cpp` is the one changed `.cpp` that only this tree compiles.
- **Not run:** any of them without those after it; the other eight nightly cases; macOS, Windows; a Shift held in a real window's drag; the eight built by me on today's tip.

### The fault they cure: Undo lost to one notch of the wheel (HIGH, in today's application)

A notch of the wheel over the panel's CYLINDERS or DISPLACEMENT row changes a field that makes the page again. The row went with its page, and the undo step it held open was never
closed. MEASURED, one notch and three seconds of rest, the application's own frame:

| Tree | Undo afterwards | Later edits |
|---|---|---|
| `main`, `8ea7ca74` | takes back OLDER edits, never the notch; once, after another engine was opened, it put a value of the old one into the new (compression 13.58 to 10.00) | cannot be undone |
| The tip `456fa9ce` | does nothing | cannot be undone; they do reach the running engine (idle 878 to 1249 rpm; 1256 in the control) |
| The eight | takes back the notch, then each earlier edit in its turn | undone in their turn |

A save and a load lose nothing on any of them. READ: the assistant refuses every edit while a gesture is open (`assistant/src/Tools.cpp:811`), so with the leak, until a restart.

**My error in it.** I first laid this on the seven and asked the lead to stop them (13:43), having not measured the base. A minute later I had: the base has it too. Withdrawn at 13:44.

### Broken by me

| | Result |
|---|---|
| `undo()` not clearing "just ended"; a step taken back with a silent revision; a map or a curve written outside a gesture | failed no test in the first filing; held since by `fielddoc.abandon.after` (the map and the curve broken again: caught, `FieldDocTests.cpp` 163) |
| The "before" curve: the drag's start read a frame late; Escape not bringing back the one before; its name lost | caught, `BeforeCurveTests.cpp` 75, 75, 38 |
| A controller's redo undoes | caught, `FrameTests.cpp` 1105 |
| The shared wiring without `dragOpen`; without `keysToText` | caught, `KeysTypingTest.cpp` 432; 192 |
| A Shift of the drag's, still held at its end, forgotten | caught, `KeysTypingTest.cpp` 447 |
| Cmd+Y undoes; F6 taken with Cmd, Ctrl or Alt; the card's burst, or a table's, not closed before an undo; a right press asked of the handle | **NO TEST FAILS.** IE-1 has cases for the five in a patch of their own (`ie1-frame-cases`) |
| The right Shift left out of the drag's rule | no test fails, and none can today: nothing binds that key |
| Shift+F6 going the same way as F6 | equivalent with two panes, as the page says |

The last three, run after the verdict:

| | Result |
|---|---|
| Every key in a drag taken as the drag's, not Shift alone | caught, `KeysTypingTest.cpp` 437 |
| A handle's press leaves an open card over the drawing | caught, `HandleKeysTests.cpp` 443 |
| The handle asked also for a press off the stage or on the open card | **NO TEST FAILS**, LOW. READ: a press on the open card, above a handle, would then close the card. The code as filed asks only on the stage and off the card |

### Findings

| | Weight | |
|---|---|---|
| The five gaps above | MEDIUM for the card's and the table's burst, LOW for the rest | MEASURED: gaps in the tests, no fault seen in the code |
| Tab in mid-drag, then Escape: the drag is not taken back | MEDIUM | MEASURED on the shared handle on a Board. The cure is the frame's (`ie1-shift-tab`, to come); the case is IE-2's (`ie2-tab-case`) |
| An undo or F6 within half a second of a step was swallowed | cured | READ first, then held by `frame.undo.burst` and, over the real handle, `handle.frame.burst` |
| The chat opened without the pointer, and the window minimised, inside that half second | LOW | the page's own words: not covered, and they heal when the page is ticked again |
