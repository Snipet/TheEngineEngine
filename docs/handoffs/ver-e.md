# VER-E: the independent review of the editing packages' patches (22 Dec 2026)

*Each patch applied as filed, read against [interactive-editing.md](../plan/interactive-editing.md) and the lead's rulings, built, run and broken on Linux
(clang, the dev preset). MEASURED: run here. READ: in the code. JUDGEMENT: mine. Not run by me for any patch: macOS, Windows, a real window, a person's hand.*

| Patch | sha256 | Verdict |
|---|---|---|
| `iec-valves-handles-pinned.patch` | `1ef23990…` | **GO** |
| `iec-valves-today.patch` | `a8d34771…` | **GO** |
| `iec-valves-bench-cap.patch` | `40a4bc07…` | **GO** |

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
