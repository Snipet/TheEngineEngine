# VER-E: the independent review of the editing packages' patches (22 Dec 2026)

*Each patch applied as filed, read against [interactive-editing.md](../plan/interactive-editing.md) and the lead's rulings, built, run and broken on Linux
(clang, the dev preset). MEASURED: run here. READ: in the code. JUDGEMENT: mine. Not run by me for any patch: macOS, Windows, a real window, a person's hand.*

| Patch | sha256 | Verdict |
|---|---|---|
| `iec-valves-handles-pinned.patch` | `1ef23990…` | **GO** |
| `iec-valves-today.patch` | `a8d34771…` | **GO** |
| `iec-valves-bench-cap.patch` | `40a4bc07…` | **GO** |
| IE-1's eight, `ie1-fielddoc-gesture` to `ie1-table-left` | section 2 | **GO**, together |
| IE-2's four, `ie2-handle` to `ie2-burst` | section 3 | **GO**, together; no stage handed to a person before `ie1-shift-tab` has landed |
| `ie1-bursts-chat-window.patch` | `62894959…` | **GO** |
| `ie1-frame-cases.patch` | `59e547bc…` | **GO** |
| `ie1-gesture-closed.patch` | `ef5dbe62…` | **GO** |
| `ie1-shift-tab.patch` | `053b8d96…` | **GO** |
| `ie2-burst-owner.patch` | `7408d238…` | **GO WITH** `ie2-scrub-back` (`de2a8c96…`); corrected 16:58 UTC from GO |
| `ie1-frame-cases-2.patch` | `e75ca90b…` | **GO** |
| `ie2-tab-case.patch` | `3852d017…` | **GO** |
| `ie2-gesture-watch.patch` | `aaa445d8…` | **GO** |
| `ie2-handle-inks.patch` | `0f2546c0…` | **GO** |
| `ie2-shift-tab-in.patch` | `fba483db…` | **GO** |
| `ie2-wheel-cases.patch` | `37abbf6f…` | **GO** |
| `ie1-overprints.patch`, four commits | `31b30d11…` | **GO**, each of the four; LISTEN's with `ie1-overprints-2` in the same push |
| `ie1-tune-lamp.patch` | `3e095f82…` | **GO WITH** `ie1-tune-lamp-2`, not without it |
| `ie1-tune-lamp-2.patch` | `d20e7bc7…` | **GO** |
| `ie1-overprints-2.patch` | `6fe1b983…` | **GO** |
| `ie1-over-cases.patch` | `21cc9b6e…` | **GO** |
| `ie1-listen-bike.patch`, first filing | `2f66626e…` | **NO-GO**: a source's label is lost (section 10) |
| `ie1-listen-bike.patch`, refiled | `c7c17295…` | **GO** (section 11) |
| `ie1-over-cases-2.patch` | `59956773…` | **GO** (section 11) |
| `ie1-page-scroll.patch`, `ie1-page-held.patch`, `ie1-page-gone.patch`, in this order | `c74412e6…`, `342f0d6a…`, `a3816f47…` | **GO**, one push (sections 13 and 14) |
| `ie1-page-keys.patch` | `e9d02157…` | **GO** (section 15); its missing cases are in `ie1-page-same` |
| `ie1-wheel-rest.patch`, refiled | `dd4404e1…` | **GO** (section 16), after `ie1-page-keys` |
| `ie1-held-listen.patch`, `ie1-page-same.patch`, `ie1-wheel-long.patch`, tests alone | `9b54bf6a…`, `d2efa085…`, `4e88402d…` | **GO**, the five one push (section 16) |
| `insp1-page-outline.patch` (INSP-1's step 1) | `57dabd15…` | **GO** (section 17) |
| `ie1-settings-wheel.patch` | `1fc5043f…` | **GO**, when `main` has moved (section 18) |
| `ie1-settings-rest.patch`, `ie1-settings-cases.patch`, tests alone | `edab493c…`, `7c3cd286…` | **GO**, after `ie1-settings-wheel` (section 18) |
| `insp1-generated.patch` (INSP-1's step 2) | `b705b939…` | **GO** (section 19) |
| `insp1-tables-case.patch`, tests alone | `d1bb14a6…` | **GO**, with step 2 (section 19) |
| `insp1-four-pages.patch`, `insp1-sections.patch`, `insp1-engine.patch` (steps 3 to 5), in this order | `408f3e37…`, `068b27c0…`, `dcd9e6a2…` | **GO** (section 20) |
| `insp1-own-cases.patch`, tests alone | `b9e2b120…` | **GO**, with step 5 (section 20) |
| `insp1-four-pages-case.patch`, `insp1-sections-case.patch`, `insp1-engine-case.patch`, tests alone | `9ab0fc3b…`, `d7078703…`, `2795c853…` | **GO**, with steps 3, 4 and 5 (section 20) |
| `insp1-rows-cases.patch` (6a), `insp1-no-text.patch` (6), `insp1-five-rows.patch` (7), `insp1-one-closer.patch` (8a), in this order | `184988ca…`, `759472ea…`, `e74e9d0c…`, `9f3a6821…` | **GO** (section 21) |
| `ie1-settings-lines.patch` | `531650ca…` | **GO** (section 22); void: `4f8c1d1d…`, its GO withdrawn: the patch's own fault, which I had called LOW |
| `m3-picture-folder.patch` | `8cc9076f…` | **GO** (section 22); void: `4ee73427…` |
| `fp-stamps-tables.patch` | `d9aef05c…` | **GO** (section 23) |
| `fp-stamps-asked-v2.patch`, `fp-stamps-run-fails-v2.patch`, `fp-stamps-one-run-v2.patch` | `292b2256…`, `ad1fe8ba…`, `bf1dfc5e…` | **GO** each (section 23); void: `6862afac…`, `f36ce051…` (a MEDIUM each), `93a8e925…` |
| `ie1-list-again.patch`, `ie1-long-drags.patch` | `bcf2609b…`, `95d07e7d…` | **GO** each (section 23); void: `6e43639c…`, `33fb552f…` (the same code) |
| `iex-air-warnings.patch`; then `n2-scroll-feed-ui.patch` with `iex-air-warnings-n2.patch` | `1886e0f5…`; `9f8433c6…`, `4e40e024…` | **GO** each (section 24); void: N2's `c70c52fc…`, GO WITH (section 23) |
| `iex-air-warnings-2.patch`; `g-solve-open-older-held.patch` | `ec4404bc…`; `a68ef04b…` | **GO** each (section 25) |
| `iex-air-warnings-3.patch` | `68580f6a…` | **GO** (section 26) |
| `fp-stamps-seen-case.patch`, `fp-stamps-cells-kept.patch`, `fp-load-warnings-v6.patch` (its `ui/`), `fp-bake-reason.patch` | `483a8168…`, `0d78bf51…`, `08e938c1…`, `7d52b2e4…` | **GO** each (section 27); void: `fp-load-warnings` before v5, a MEDIUM |
| `fp-reason-line.patch`, `fp-rest-words.patch` | `b8a87598…`, `001002b7…` | **GO** each (section 28) |
| `fp-load-follow.patch`; `fp-fault-stop.patch` (its `ui/`) | `528ba15f…`; `3daab93a…` | **GO** each, with `fp-stop-words` `bf0f2de6…` and `fp-draw-checked` `987be65a…` over them (section 28) |
| `fp-followup.patch` | `7c615d1c…` | **GO** (section 29) |
| `fp-cam-refused-v2.patch` (its `ui/`) | `4c8c4095…` | **GO** on what it does; a v3 follows C's refile, to be diffed (section 30); void: `b3c6b7c2…`, a MEDIUM |
| `fp-own-keys.patch`, `fp-preparing.patch` | `827aa858…`, `701e2e26…` | **GO**, both (section 31) |
| `fp-text-past-v2.patch` | `26a90c00…` | **GO** (section 32); void: `581b0806…`, a MEDIUM |
| `fp-gears-chart.patch` | `5b0226e4…` | **GO** (section 33); a MEDIUM each for the label and the rotary's clutch, both older |
| `fp-gears-road.patch` | `554dac96…` | **GO** (section 34) |
| `fp-gears-async.patch` | `75aab08d…` | **NO-GO** as filed: pictures with no window (section 35) |
| `fp-gears-async-v2.patch` | `d375a58a…` | **GO** (section 36) |
| `fp-car-rows-v5.patch` | `b2488aa1…` (v2 `d90f0db5…`, v3 `6468b3e0…`, v4 `6ece9f40…` not to be used) | **GO**, three LOWs; HELD for the owner's eyes (section 37) |
| `ie1-held-by-day.patch` | `ad5afd0a…` | **GO** (section 38) |
| `iec-listen-idles.patch` | `50c99ff5…` | **GO**, one LOW, its cure a patch after it, `iec-listen-due` (section 39) |
| `iec-second-event.patch`, `-2`: the golden `valves.lab` only | `62429f7e…`, `37940679…` | **GO** for the moved golden (section 40) |
| `iec-listen-due.patch` | `d1c01eef…` | **GO** (section 41); it closes section 39's LOW |
| `fp-cam-refused-v3.patch` (its `ui/`) | `e48cdd0d…` | **GO**, two LOWs (section 43); in place of v2 |
| `d-clutch-hold.patch` | `ad473481…` | the law **GO** on the tables' window; **the file is to be refiled**: it does not apply after `h2-idle-cold-start` (section 46) |
| `d-clutch-hold-v2.patch` | `b7f4e33a…` | **GO** (section 46, its end); in place of `ad473481…` |
| THE TABLES' WINDOW: the 32 and `p-window-bake.patch` | `64934b8e…` | **GO** (section 48) |
| `heat-ref-whole.patch` | `dd254fdf…` | withdrawn; read in section 50 |
| `heat-ref-staged.patch` | `c38c359a…` | **GO** (section 51); three LOWs |
| `heat-ref-staged-2.patch` | `d12b0395…` (first `1577f776…`) | **GO** (section 53) |
| `ie1-notice-by-box.patch` | `f83f6f1a…` (first `9b97401c…`) | **GO** (section 53) |
| `d-clutch-closing.patch` | `4f703d30…` | replaced, and v2 `32d32ae3…` too (section 55) |
| `d-clutch-closing-v3.patch`, `d-clutch-closing-lows.patch` | `0e4e66fa…`, `d074bc44…` | **GO**, both (section 55, its end); needs the tables' keys |
| `fp-page-top.patch` | `14f33644…` | **GO** (section 56) |
| `fp-car-clutch.patch` | `d9159ce7…` | replaced by v2 |
| `fp-car-clutch-v3.patch` | `ccb3b235…` (first `d9159ce7…`, v2 `0b652504…`, not to be used) | **GO** (section 56, its end) |
| `d-clutch-state-tel-v4.patch` | `b9163b47…` (first `94b86441…`: NO-GO; v2, v3 replaced) | **GO** (section 57, its end); next window |
| `fp-clutch-light-v2.patch` | `c571a4d1…` (first `9cac741a…`) | **GO** on D's (section 57); next window |
| `fp-clutch-light-warm-v2.patch` | `1147e98e…` (first `24a07732…`) | **GO**, tests alone (section 57, its end) |
| `d-clutch-case-day-v2.patch` | `0e470220…` | **GO** for B (section 58) |
| `d-starter-own-clutch.patch` | `71ea0a19…` | **GO** (section 58); next window |
| `d-truck-sounds.patch` | `cd7b6285…` | GO taken back: `ListenerTest.cpp:532` red (section 58) |
| `d-truck-sounds-v2.patch` | `6b8419b6…` | **NO-GO**: the cabin's level (section 59) |
| `d-truck-sounds-v3.patch` | `60529e3e…` | no verdict, replaced: heard too loud in the cabin (section 60) |
| `d-truck-sounds-v4.patch` | `2ddec866…` | **GO** with `d-window-cases` (section 61) |
| `d-reverse-stays.patch` | `cb741302…` | **GO**, the same sum over v4 (sections 58, 61) |
| `d-window-cases.patch` | `70d8deae…` | **GO** (section 62) |
| `d-signed-speed.patch` | `c3b26c83…` | **GO** (section 62) |
| `d-truck-sounds-words.patch` | `fdbd7a77…` | **GO** (section 62) |
| `s1-one-player-v2.patch` | `7baec63e…` (first `4567d697…`) | **GO** (section 63); the push after the window |
| `n1-one-bench.patch` | `9aa5e7fb…` | **GO** (section 64); the push after the window |
| `n1-bench-guard.patch` | `251072d5…` | **GO** (section 64); behind it |
| `ie3-combo-filter.patch` | `ce4ab246…` | **GO** (section 65) |
| `fp-gears-redrawn-sure.patch` | `0a568b8c…` | **GO** (section 66) |
| `b-shared-sim.patch` | `fc9c0998…` | **GO** (section 67) |
| `s1-tune-loads.patch` | `0e653d93…` (before it `62fbb326…`, run; `b005c34f…`, **NO-GO**) | the page: **GO** on 62fbb326; 0e653d93 read, its run owed (section 70) |
| `fp-tune-dots.patch` | `1fa18590…` | **GO** with S1's 0e653d93 once run (section 70) |
| `k-core-flips-split.patch` | `21399900…` | **GO** (section 69) |
| `k-listen-shards.patch` | `2ede75c0…` | **GO** (section 69) |
| `ie1-text-over.patch` | first `048d4926…` (section 9); refiled `353cfcd4…` | READ, right; not run by me; it waits for the open rows |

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

**GO, the eight together** (the lead's ruling is one push). They cure a fault of today's application, below. Six gaps in their tests are named; none is a reason to wait.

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

## 3. The shared handle, and the rows' drag and wheel: IE-2's four (verdict 15:02 UTC)

**GO, the four together.** One MEDIUM is open, Escape after a Tab in mid-drag; its cure is the frame's, `ie1-shift-tab`, not in these four. No stage uses the handle yet, so nobody meets it
through a handle until one does. What a person has from these four at once is in the inspector's rows: how a value drags, and how the wheel steps it.

### Applied and run

- `git am` in order on IE-1's eight as I judged them: no conflict. `ie2-handle` `1d43eec2…`, `ie2-handle-2` `7afa67c2…`, `ie2-rows-press` `094b1322…`, `ie2-burst` `5132f1ad…`.
  They also apply with no conflict on the tip `80b24cff`; I did not build them there.
- Paths: `ui/kit/handles` (new), `ui/kit/inspect`, their tests and the two CMake lists. Nothing else.
- **The dev tree:** no warning, lint ok (650), no golden changed. The whole default tier 794 of 794: two halves side by side, then `host.timing` with nothing beside it.
- **Nightly 7 of 7:** `ui.build.reverse`, `.inspect.pictures`, `.rows.pictures`, `.rows.focus.pictures`, `.tunenightly`; `shell.app.cases.nightly`, `shell.workspace.engine`.
- **The application's tree:** no warning; window and probe cases 17 of 17. The dev tree compiles every `.cpp` the four change; none is the application tree's alone.
- **Not run:** any of the four without those after it; the other nightly cases; macOS, Windows, a real window, a real trackpad.

### Broken by me

Twenty-five breaks of the first three, before the fourth was filed: 9 caught, 16 not. Put back on 22 Dec, 17:36 UTC, over all of
IE-2's patches as filed by then: **all 16 are caught** (`HandleTests.inc`; the row's in `InspectTests.inc` 271).
Five of the fourth:

| | Result |
|---|---|
| A trackpad's swipe never ends | caught, `InspectTests.inc` 346 |
| The stored value of the other axis put back | caught, `HandleTests.inc` 248 |
| The undo that closes a burst is taken, and does not go on to the frame | caught, `HandleTests.inc` 434 |
| A wheel with notches is not heard for half a second after a trackpad's scroll | **NO TEST FAILS** |
| What is left over of a scroll on one row is carried to the next row | **NO TEST FAILS** |

### Findings

| | Weight | |
|---|---|---|
| Tab in mid-drag moves the focus; Escape then does not take the drag back | MEDIUM, open | MEASURED: the bore stayed at the dragged value and the gesture open. The cure is `ie1-shift-tab`, to be judged next |
| The two breaks above that no test fails | LOW | MEASURED: gaps in the tests; the code as filed is right |
| The gesture opened late; the place let go of not written; a drag that passes a stop and comes back lost the value; (0,0) taken for a place | cured | MEASURED. My points on the first filing; put back, the first two and the last fail `HandleTests.inc` (106, 219, 232). The return from a stop: by my probe, the value the same to the bit |
| Thirty small events of a trackpad moved a value 30 mm | cured | MEASURED: about 7 mm |
| A wheel's step and the drag after it, elsewhere, were one undo step | cured in the frame | MEASURED: two steps, `handle.frame.apart`. On a bare board, without the frame, still one |
| A wheel's notch that makes the page again leaves the undo step open | not theirs | MEASURED: these four do not cure it. IE-1's eighth does, and is on the branch |
| A handle destroyed while it holds a gesture | open here | READ: `ie2-burst-owner` is for it, judged on its own |

## 4. IE-1's four after the eight (verdicts 16:30 UTC)

**GO for each of the four.** No fault found in the code. Five breaks fail no test, each LOW (a sixth, corrected 16:57 UTC, changes nothing).

### Applied and run

- `git am` in the page's order on the eight and IE-2's four: no conflict; the sums are the page's.
- **The whole chain ran with `ie2-burst-owner` on top of them, never without it:** no warning, lint ok (653), no golden changed; the default tier 803 of 803, `host.timing` last and
  alone; nightly 8 of 8 (`ui.build.reverse`, `.inspect.pictures`, `.rows.pictures`, `.rows.focus.pictures`, `.tunenightly`; `shell.app.cases.nightly`, `shell.workspace.engine`, `.valves`);
  the application's tree no warning, window and probe cases 17 of 17. None of the four changes a file that only that tree compiles.
- **On the eight alone, with nothing of IE-2's:** 85 interface cases, the burst's and the rows' groups on the real document, and `[keys]`: all pass.
- **Not run:** the default tier on just the eight and the four; the four on today's tip (IE-1 and the lead did); macOS, Windows; a real window minimised or losing the keyboard.
- The chain was green at 15:33. I told the lead at 16:30: my script spoke only once the breaks had ended.

### Broken by me

| | Result |
|---|---|
| The card's burst not closed before an undo; a table's not; Cmd+Y undoes; F6 taken with Cmd, Ctrl or Alt; a right press asked of the handle (the five no test failed in section 2) | caught, each: `HandleKeysTests.cpp` 597; `BurstTests.cpp` 37; `HandleKeysTests.cpp` 634, 644, 613 |
| The keyboard lost ends a drag the pointer holds | caught, `FrameTests.cpp` 1798 |
| The burst closed when the chat closes, not when it opens | caught, `FrameTests.cpp` 1784 |
| Tab still in a drag, Shift+Tab not | caught, `HandleKeysTests.cpp` 819, 821 |
| The watch never finds a gesture left open at rest | caught, `HandleKeysTests.cpp` 690 |
| The handle asked also for a press off the stage or on the open card | **NO TEST FAILS** (as in section 2) |
| The keyboard lost closes the inspector's bursts only, not the stage's | no test fails, and rightly: equivalent. `panes_->keysLost()` in the same function tells the stage's items too (IE-1's point, 16:49; I had missed that line) |
| Tab does nothing also within the half second after a wheel's step | **NO TEST FAILS** |
| Shift+Tab goes back in whichever pane has the keys; with a button of the frame focused; with the stage in a window of its own | **NO TEST FAILS**, each of the three |

The last three, run after the verdicts: a watch that takes the pointer as still held after its release: caught, `HandleKeysTests.cpp` 165. A leak put into the rows (a burst that rests five
seconds, not half of one): caught, by the rows' own cases (`InspectTests.inc` 141, 145) and by the watch, which names it (`HandleKeysTests.cpp` 165: "opened at or after the wheel"). A watch that does not pass on a key's release:
**NO TEST FAILS**, LOW, a gap of the test kit alone. Of the 18: 11 caught, 1 equivalent, 6 not.

### Findings

| | Weight | |
|---|---|---|
| The five above | LOW | MEASURED as gaps in the tests. JUDGEMENT: the code as filed is right in each |
| Tab in mid-drag, then Escape | cured | MEASURED on a stand-in handle in the frame (`frame.tab.drag`). On the real handle: VER-G's measurement, not mine; `ie2-tab-case` is next |
| The watch passes on every call of FunkGui's `Panel` | | READ: it hides nothing from the cases under it |

## 5. Whoever opened a gesture closes it: `ie2-burst-owner` (verdict 16:50 UTC)

**GO WITH `ie2-scrub-back.patch` (`de2a8c96…`), not without it** (corrected 16:58 UTC; my verdict of 16:50 was GO, and said no fault was in the code).

**The fault, MEDIUM, READ at 16:58, MEASURED at 17:12 (below); found by IE-2 behind one of my gaps.** A row dragged a few pixels with Shift, and Shift let go of before the button: "back at the start" is then judged by the coarse
half pixel, and the small change just made is thrown away with no word. I had named the line as untested and said the code was right in it, without following it through. This patch brings
the fault; the four on the branch do not have it. A handle does not do it. Three breaks fail no test.

- **Applied** on the eight, IE-2's four and IE-1's four, no conflict; also with no conflict on the tip `bcee76df`, not built there. Paths outside IE-2's own: `ui/kit/widgets/Tables.{h,cpp}` and
  `ui/kit/bind/Binding.cpp`, on the lead's word and with IE-1's consent.
- **Run:** the chain of section 4 is this patch's, exactly as stacked here: 803 of 803, nightly 8 of 8, the application's tree 17 of 17, no warning. No changed `.cpp` is compiled only there.
- **READ:** each owner ends its own gesture when it is destroyed. The table's own class does not: a workspace's source may go before its items, and the patch leaves that end to the owner whose
  source outlives it. `abandonGesture()` in the middle of a drag leaves the gesture open in both documents, so the drag may go on.

| Broken | Result |
|---|---|
| Destroyed and not closed: a handle's burst; a row's scrub; a row's burst; a map's burst and drag; an array's; a curve's point | caught, each: `HandleTests.inc` 418; `InspectTests.inc` 407, 447, 471 |
| The keyboard lost: the row's burst, the table's, left open | caught, `InspectTests.inc` 404, 447 |
| A handle brought back to its start: not taken back whole; one axis back counted as both | caught, `DragBackTests.cpp` 65, 66; `HandleTests.inc` 805 |
| A handle pressed and not yet moved, then destroyed: its gesture left open | **NO TEST FAILS**, LOW |
| A row dragged slowly, with Shift: "back at the start" ten times too wide, so that a small change made on purpose is taken back | **NO TEST FAILS**; the fault above lies behind it |
| A row forgets, at every other move, that the drag has written something: brought back, it is then not taken back | **NO TEST FAILS**, LOW |
| "Has written" not cleared at the handle's press | no test fails; READ: equivalent, an empty gesture taken back is nothing |

**What it cures.** A drag out and back to the start left an undo step that changed nothing and dropped the redo steps (MEDIUM in section 1, for the handles and the rows): held on the real
document by `build.dragback`, and seen to matter by a break. The cams' stage of today has drags of its own, which this does not touch.
**Not run:** the patch without IE-1's four under it, except by IE-2; macOS, Windows, a real window.

### The mend, `ie2-scrub-back` (17:12 UTC)

**It cures the fault.** IE-2's new cases on the code without the mend: `inspect.scrub` fails (`InspectTests.inc` 214, 216, 217). With it: `inspect.scrub`, `inspect.owner`, `handle.owner` and
`handle.release` pass, no warning. My own probe, a row where a pixel is one unit and a tenth with Shift, from 100.0:

| The drag | Without the mend | With it |
|---|---|---|
| 3 px with Shift, the button let go first | 100.3, one step | the same |
| 3 px with Shift, Shift let go first, or both with no move told between | **100.0, no step: the edit lost** | 100.3, one step |
| Shift let go, pressed again, 2 px back; Shift let go before the button | **100.0, no step: lost** | 100.1, one step |
| Shift let go, pressed again, all the way back | 100.0, no step | the same |
| 10 px out and back without Shift; the same with Shift tapped on the way, the hand still | 100.0, no step | the same |
| 10 px out, 4 px with Shift, then 10 px back without | 100.0, no step | 100.4, one step |

The last line is what the condition promises: the small change stays (JUDGEMENT: right). The whole chain with the mend: end of section 7.

## 6. The frame's last gaps: `ie1-frame-cases-2` (verdict 17:12 UTC)

**GO.** Tests only, one file. Applied on IE-1's four and all of IE-2's to `ie2-wheel-cases`, no conflict, no warning; every handle, inspector, frame and watch case passes.
Each real gap of section 4 put back is caught now, all in `HandleKeysTests.cpp`: the handle asked off the stage; Tab dead in a wheel's half second; Shift+Tab from any pane; from a button of the frame (929);
with the stage in a window of its own (940); the watch keeping a key's release (958). The keyboard's loss is still not caught, rightly: equivalent.
The whole tier with it: end of section 7 (IE-1's own: 845 of 845).

## 7. IE-2's other five (verdicts 17:18 UTC; the nightly cases green at 17:27)

**GO for each.** Only `ie2-shift-tab-in` changes the product (`ui/kit/gui/Items.h`, `Board`, `Handles`); the other four are tests only.

- **Run**, the five in the page's order on everything up to `ie2-burst-owner`, without `ie2-scrub-back`: no warning, lint ok (653), no golden changed; the default tier 806 of 806, `host.timing` last and alone;
  nightly 8 of 8 (those of section 4); the application's tree no warning, window and probe cases 17 of 17. No changed `.cpp` is compiled only there. **Not run:** macOS, Windows, a real window.
- **The open MEDIUM of section 3 is cured, MEASURED on the real handle in the real frame:** Tab or Shift+Tab in mid-drag, then Escape: taken back (`handle.frame.tab`). With Tab let through again it
  fails (`HandleFrameTests.cpp` 157), and so does `frame.tab.drag`.
- **My breaks, 11: 10 caught.** Tab let through; both wheel gaps of section 3 (`InspectTests.inc` 532, 540); Shift+Tab entering at a handle that takes nothing (`HandleTests.inc` 487); the way of a Tab lost by the
  board (480) or by a stage with an order of its own (490); a stop, a refusal, a doubt and the hatched edge in the wrong ink (548, 560, 533, 549).
- **The one not caught, LOW, its line followed:** Shift+Tab round to a set that already has the keys. It acts only where the set is the board's one Tab stop, and the keys then stay on the handle they were on.

**The mend's breaks** (`ie2-scrub-back`): the fault put back, and the fine rule dropped while Shift is held: caught (`InspectTests.inc` 214, 211); a press destroyed: caught (`HandleTests.inc` 431). "Has written" kept only at
every other move: no test fails, LOW, followed: the code sets it at every move, and drags of several moves came back whole in my probe. The zone always as narrow as Shift's: no test fails,
LOW, followed: without Shift it matters only where the hand comes back between two pixels, under half a pixel from the start; the code takes that as back, which is right. Always wide: caught (211).

**The whole chain with everything on top** (IE-2's seven after its four, the mend among them, and `ie1-frame-cases-2`; ended 18:01 UTC): no warning, lint ok (653), no golden changed; the default tier
**811 of 811**, `host.timing` last and alone; nightly 8 of 8; the application's tree no warning, window and probe cases 17 of 17. Stacked on the base of section 2, not on the day's tip.

## 8. Words over words: `ie1-overprints` (verdict 19:20 UTC)

**GO for the cockpit's, CAR's, LISTEN's and SCOPE's.** They do what they say and bring no new overprint. One MEDIUM, in the tests: they do not notice a word that is gone.
LISTEN's should land with `ie1-overprints-2`, or some rings lose their number. That patch and `ie1-tune-lamp`: READ, right; their whole chain is running, their verdicts follow it.

### Applied and run, on the tip `112c1e17`

- No conflict; no warning; lint ok (665). The default tier 864 of 864, `host.timing` last and alone; nightly 18 of 18 (the frame's, SCOPE's and LISTEN's pictures; `ui.build.reverse`, `.inspect.pictures`,
  `.rows.pictures`; `shell.app.cases.nightly`; the eleven `shell.workspace`, `.none` among them); the application's tree no warning, window and probe cases 17 of 17. No changed `.cpp` is compiled only there.
- **VER-G's probe** (`verg-text-over`) over DRIVE, CAR, LISTEN and SCOPE, 306 builds at five sizes, and the demo's 2,034 frames: **16 rows without the patch, none with it.**
- **A probe of mine, every word and its place, before and after,** with all three of IE-1's patches: 20 builds of every kind of vehicle, engines started, five sizes, LISTEN from each place and camera with the engine following
  each: 4,300 scenes. No two words meet that did not before. Gone, besides the rows named: `TUNNEL WALL` over a ring's number, 9 scenes.
- **Not run:** macOS, Windows, a real window; a card open, the chat open, a handle held.

### The lead's four questions

- **(a) The golden `listen.garage`.** MEASURED: in the whole picture only the garage's name moved. The old picture did not hold the fault: the name was 3.5 px clear of FRONT. The golden moves rightly, because the rule keeps a margin;
  the commit's reason ("held the fault") is wrong as written.
- **(b) The two further faults.** CAR's CENTRE box over REAR: MEASURED on 17 builds at 1600 wide, seen in a picture, cured. LISTEN's garage name over FRONT: MEASURED on real builds in 4 of 800 garage views (the CHASE camera), cured.
  Both have a case that fails without the mend (IE-1's breaks; not repeated by me).
- **(c) The lost label.** It may go where another ring keeps its number, and must not where it is the only one. On real builds the first patch alone loses more than one. With the second, over the 4,300 scenes: four lost ("10 m", in the GARAGE from the CHASE camera),
  and each of those views keeps "1 m" and "2 m"; about 500 views gain a number.
- **(d) VER-G's rule:** met, above; what the rule cannot see is in section 9.

### Broken by me: 13, 3 caught

Caught: the word by the lights too tight (`TextOverTests.cpp` 74); the walls' words always outside, PEAK below its point first (goldens). **Not caught, each line followed:** LIMITER not drawn where it has no room; the axles' titles empty, or always the
shortest; the walls' words not drawn outside; PEAK not drawn when its first place is taken; the split not told in the gearbox; the wrong ink for LIMITER; the centre's box never its own, or with no gap to the rear's; the garage's name always low.
The code is right in each: PEAK was drawn in 132 of 132 states of the demo, both tunnel walls had their words from all eight cameras, and LIMITER and the split were found in their new places in my word lists.

### Findings

| | Weight | |
|---|---|---|
| A case that asks only that no word lies over another is satisfied by deleting the word. `over.limiter`, `over.axles`, `over.walls`, `over.peak`: each should ask that its words are there | MEDIUM | MEASURED, by the breaks above. For LIMITER it is a warning that could vanish unseen |
| CAR: in the gearbox the centre's split has no `*` when it is the spec's default; in a box of its own it has. At the five sizes looked at it now always stands in the gearbox | LOW | READ (`CarWorkspace.cpp`, the line of `% FRONT`) |
| **An older overprint nobody had listed:** LISTEN on a motorcycle, `LISTENER, DRIVER` over `EXHAUST L`, two of the three motorcycles looked at, 20 views at 1100, 1280 and 1440 wide, and 5 from TRACKSIDE; not this patch's | MEDIUM | MEASURED, the same before and after; seen in a picture. READ: when the first place is taken the listener's word goes to the other side without asking whether that is free |

**An error of mine, withdrawn.** At 18:51 I told the lead that the patch puts the garage's name over the window's words. My probe had read the engine once a build, so the listener stood still and seven of eight cameras drew
one view that the application does not show. With the listener moving there is no such overprint.

## 9. The check over the shipped builds, `ie1-text-over`: what it does not look at (read 19:20 UTC)

1. **A word hidden by something opaque.** It is passed over in silence. CAR's hidden REAR makes no row in this check. MEDIUM, MEASURED on VER-G's probe, which has the same rule.
2. **Two texts of one style drawn one after the other,** the second beginning over the first's last letter: they are read as one word. MEASURED on a made case: up to 4 px of overlap, 2.85 px of ink, not seen; the first `TextInk.h`, glyph by glyph, saw it.
   `ie1-overprints-2` gives this rule to the `over.*` cases too. MEDIUM. The cure is small: compare the letters within a word as well; a sweep with that rule gave no false row.
3. **LISTEN's cameras.** The telemetry is taken before the buttons are pressed, so the listener stays where it was: the views are not the application's. The motorcycle's overprint of section 8 is missed for this. MEDIUM, READ; my own probe made the same mistake, MEASURED.
4. **A word that is gone.** It counts overlaps, not words. MEDIUM, as in section 8.
5. **States it does not make:** oil and coolant hot, the car moving, a gear in, a launch or a slipping wheel, an engine stopped; imperial units; the inspector's other pages; a card, the chat or a tooltip open; a handle held; widths between the five (CAR's second
   fault began near 1340); buttons on one build in twelve only, at two sizes, idling. A build that fails to load is left out without a count. LOW each, READ.

**What 1 and 2 hide today: nothing (MEASURED).** VER-G's probe with both rules added, all pages, 306 builds, 18,976 frames, over IE-1's three patches: no two texts of one style, and one covered row, a notice of TUNE's that lies over the map on purpose.
Without the patches the same probe names CAR's hidden REAR on 17 builds, so it does see. The other rows it gives are VER-G's own, still open.

## 10. IE-1's five after `ie1-overprints` (verdicts 20:27 UTC)

**GO for `ie1-tune-lamp` with `ie1-tune-lamp-2`, `ie1-overprints-2` and `ie1-over-cases`. NO-GO for `ie1-listen-bike` as filed.** Order: the page's.

### Applied and run

- On `ie1-overprints` over the tip `112c1e17`, in the page's order: no conflict. No warning, lint ok, no golden changed but the one of section 8.
- `ie1-tune-lamp` and `ie1-overprints-2`: the default tier 866 of 866, nightly 18 of 18 (those of section 8), the application's tree 17 of 17.
- All five: 866 of 866, 18 of 18, 17 of 17. No changed `.cpp` is compiled only in the application's tree. `host.timing` last and alone each time.
- **The four without `ie1-listen-bike`:** no warning; 402 of 402 interface cases (all but the `ui.build` parts for TUNE and ENGINE). The whole tier, nightly and the application's tree not run so.
- **Not run:** the five on the day's later tip; macOS, Windows, a real window.
- **LISTEN before and after `ie1-overprints` with `-2`, over all 306 builds** (TUNNEL and GARAGE, every camera, five sizes, the engine following: 24,480 views): no two words meet that did not before; no ring's number lost; the garage's
  name over FRONT, 8 views, and `TUNNEL WALL` over a number, 42, gone.

### `ie1-tune-lamp`: my own miss

I had called it "READ, right". IE-1 found that with it alone the long words fit no lamp in any window, so the limiter's speed is never shown (seen since in my own run). `ie1-tune-lamp-2` gives words that fit: from 1440 wide "spark cut 7000", and five digits too
("spark cut 10000", `bike-naked-twin`).

### `ie1-listen-bike`: what is wrong, and what is right

- **MEDIUM, MEASURED, seen in a picture.** `bike-naked-twin`, STREET from the TAILPIPE, 1100 wide: "ENGINE, TURBO, TYRES, TANK, -53 dB" stood whole and is no longer drawn. From the DRIVER and the TRACKSIDE there it is cut to "ENGINE, TURBO, TYR"; it was whole.
  READ: a source's label now prefers a place that is whole; the exhaust's, whose last letter was cut, takes the engine's, and that one, with no free place, is dropped in silence.
- **LOW, JUDGEMENT.** The listener's word may stand up to 54 px off its point with no line to it: 247 of 4,000 views by more than 25 px, 158 of them ordinary cars from the ENGINE BAY.
- **Right, MEASURED (20 builds, 4,300 scenes):** no word over another; the listener's word whole in 137 views where the plan's edge cut it, cars among them (I told the lead 155: a miscount). At most 4 changes of place in 6 s of hard revving, on four motorcycles (2 before).

### Broken by me

- **The ten of section 8, put back on `ie1-over-cases`: nine caught.** The tenth, the axles' shortest title left blank, is in a branch that no size or build I looked at reaches.
- **Nine on the new patches:** two caught (a ring numbered at its foot first; the limiter's speed not said), two did not build and were not redone, as those lines will change. **Not caught, each line followed, the code right:**

| Broken | Weight |
|---|---|
| CAR's `*` also where the build states the split | LOW: the case looks at a build that does not |
| TUNE's shorter word never used, "on" in its place | LOW |
| `ie1-listen-bike`: the farthest free place taken, not the nearest; a place past the plan's top or foot; the word not drawn when no place is good | LOW each; the first should be held when it is refiled |

### `ie1-text-over`, refiled (READ)

It counts covered words, compares the letters within a word, hears LISTEN from seven cameras with the engine following, looks at imperial units, and names at its head what it does not look at. That answers points 1, 2, 3 and part of 5 of section 9; point 4 is with the `over.*` cases.
One thing to know: the stages' buttons are still pressed without the engine following, so a row that comes only from LISTEN with a camera "pressed" may be a view the application does not show. LOW.

## 11. LISTEN on a motorcycle, refiled, and four more cases (verdicts 22:05 UTC)

**GO for both.** The label the first filing lost is there, whole, and no other is lost. Four breaks fail no test, each LOW.

- **Applied** on the tip `d8452d83`, `ie1-listen-bike` first, no conflict. Only `ListenWorkspace.cpp` of the product changes; the dev tree compiles it.
- **Run:** no warning, lint ok (687), no golden changed; the default tier 965 of 965, `host.timing` last and alone; nightly 18 of 18 (those of section 8); the application's tree no warning, window and probe cases 17 of 17.
  **Not run:** the first without the second; macOS, Windows, a real window; the tip as it has moved since.

### Every word before and after (MEASURED: 20 builds, 4,300 scenes, five sizes, LISTEN from every place and camera, the engine following)

| | Before | After |
|---|---|---|
| Views with one word over another | 27 | none |
| The listener's word cut by the plan's edge | 137 | none |
| A level whose minus sign the edge had cut, "53 dB" for -53 | 13 | none |
| Views that lose a source's label; that gain one | | none; 20 |
| Changes of place of a label in 6 s of revving, five cameras, two sizes: four motorcycles | 63 | 68; one label at most 5 times |
| The same: `muscle-auto`, `turbo-six-mild`, `v6-35-twin-turbo-pickup`, `diesel-marine-v12` | 45 | 48; one label at most 5 times, as before |

`bike-naked-twin`, STREET from the TAILPIPE, 1100 wide, seen in a picture: the engine's name and level under the exhaust's, a line to the dot. On `bike-adventure-twin` and `bike-cruiser` the engine has no name in that same view, before as after: IE-1 says so on the page.

### Broken by me: 11, 7 caught

Caught: a label moved aside is lost; a label cut where it has no whole place by its dot; the sources cut as before; the farthest place; the first pass's places kept (`listen` goldens); a silent source named; another's level.
**Not caught, each line followed, the code right, LOW:** no line from the listener's word to its point; none from a source's label that stands off its dot; a place over the plan's scale; a place over its title.

`ie1-over-cases-2` answers two of section 10's gaps (the `*` on a split the build states; TUNE's shorter word). READ; its own breaks are IE-1's, not repeated by me.

**A red run of mine that was not the patches':** the first unbroken run beside the breaks failed 11 cases. My view tests were a program of the evening's older base. Built from this commit: 108 of 108.

## 12. The inspector's page held under the hand: `ie1-page-held` (as code, 00:36 UTC, 23 Dec)

**The code is GO. It lands only with `ie1-page-scroll`, that one first** (the lead's ruling, 00:20 UTC); I judge the two together when the scroll's is filed.

- **Applied** on the tip `0be0dd71`, no conflict; `ui/app/AppFrame.cpp`, two conditions, and one test file. **Run:** no warning, lint ok (699), no golden changed; the default tier 993 of 993, `host.timing` last and alone;
  nightly 18 of 18 (those of section 8); the application's tree no warning, window and probe cases 17 of 17. **Not run:** macOS, Windows, a real window, a person's ear.
- **What it does, MEASURED on `twin-cam-roadster-18`:** Bore follows the hand to the end, one undo step (0.0830 to 0.1142; without it 0.0861, and the page goes from under the hand). Let go, another part chosen, another workspace, the window's focus lost, each in
  mid-drag: no gesture left open, one step. The undo fault of section 2 stays cured.
- **What it does and does not say:** the wheel's half second is held too. Three quick notches on CYLINDERS are one undo step, not three; on DISPLACEMENT, Bore and Stroke the second and third are no longer lost.

### A fault older than it, MEDIUM: the list jumps, and the next notch writes to another row

MEASURED, the same on `main` (`56280731`), on the tip, and with the patch. When the page is made again (half a second after a notch, or on letting go) the list goes back to its top while the pointer stays. On the roadster, ENGINE: a notch on Bore, a second's rest, a notch at the
same point: Cylinders goes from 4 to 5. So at three of the six heights at which I put the row (467, 477 and 487 px down, where the Cylinders row then stands), and at the same three for Stroke; a second drag at the same point does it for Bore. Undo takes it back.
READ: `remakeInspectorKeepingPage` keeps the page and not its scroll. With the patch the drag works at last, so everyone would meet it: hence the ruling.

### The sound, MEASURED by the patch's own case (times the idle's own)

| Bore dragged | The loudest sample (bound 2) | The tick (3) | The thump (1.7) |
|---|---|---|---|
| 7 px, the case that runs | 1.02 | 2.15 | 0.98 |
| 10 px, by hand | 1.08 | **3.87** | 1.04 |
| 25 px, by hand | 1.41 | **11.7** | **1.74** |
| 45 px, by hand | 1.74 | **15.7** | **2.32** |

The patch's text names the tick alone. The lead has ruled that it may land with both, no bound moved, both named at the head of the tests; the cure is the simulator's (N1).

### Findings

| | Weight | |
|---|---|---|
| My six breaks: four caught (`PageHeldTests.cpp` 69; `FrameTests.cpp` 2429). Not caught: the page held only while the pointer is down, which loses the wheel's cure | MEDIUM | MEASURED: the cure has no case; IE-1 has my steps for one |
| Not caught: the frame's own drags forgotten | LOW | the line followed; it is the older half of the condition, kept |
| While the hand is on Bore the page's text on the displacement is the one from before the drag | LOW | JUDGEMENT, as IE-1 weighs it: it is put right on letting go |
| Escape does not take a row's drag back, with the patch or without | as the plan's table says of the rows | MEASURED |

## 13. The list stands as it did, and the held page: `ie1-page-scroll` and `ie1-page-held` (verdict 02:02 UTC, 23 Dec)

**GO for the two, in this order, one push.** The jump of section 12 is cured, and nothing I tried on the row's own page writes to another row. One hole is left where the page itself is gone: older than the pair, for a small patch of its own.

### What was run on which filing

- The pair was refiled three times while I read it. **The whole chain on `1854dedd…` and `87121005…`:** no warning, lint ok (702), no golden changed; the default tier 995 of 995, `host.timing` last and alone; nightly 18 of 18 (those of section 8); the application's tree no warning,
  window and probe cases 17 of 17.
- **The last filing, `a7c2668b…` and `342f0d6a…`,** compared with it file by file: `PageStandsTests.cpp` shorter, one case of the held page renamed; every other file the same. On it: the build, the groups `build.page` (7), `.rows`, `.burst`, `.listen` and 117 interface
  cases. The whole tier, nightly and the application's tree not again.
- **Not run:** the first patch without the second; macOS, Windows, a real window, a real trackpad.

### The rule on every row (MEASURED)

Two builds (`twin-cam-roadster-18`, `diesel-v8-truck`), every row of every page that has rows, eight workspaces: a notch, a rest, a notch at the same point; and two drags so.

| | With the pair | Without |
|---|---|---|
| Tries; the page made again in | 1,672; 26 | ENGINE and VALVES only, 420; 16 |
| The second wrote to another row | **0** | **3, each to `engine.layout`, the whole engine's layout** (after Bore/stroke, Cycle, Stroke) |
| My first script, Bore and Stroke at the heights they can have | 0 of 28 | 9 of 24, to Cylinders |

A value half typed when the page is made again by another's write: "8", then "9" and Enter gives 89 mm, Escape gives back 83, a refused text keeps its reason. Without the pair the text is lost. A table's page: a notch writes at none of 816 places. The parts' cards, 14 values: none elsewhere.

### The hole that is left, MEDIUM, MEASURED

**The page the person is on is gone when the pages are made again.** `remakeInspectorKeepingPage` then shows another page, and since its title is not the old one's, neither the old stand nor the waiting is given to it. ENGINE with `engine.custom` on, the page BANK open; Cmd+Z takes the choice back; the pointer still; a notch:
`voices.level` changes. TUNE with `ecu.model` 1, the page KNOCK LIMIT: `fuel.grade`. Fifteen such pages; a notch wrote to the page that came at 175 of 600 places. VALVES has one too, when `engine.cycle` is undone: `valve.valves`. MEASURED on `main` (`56280731`): the same pages, fields and places, so it is older than the pair, which does not touch that path (READ). It needs an undo from the keys, or another's write, with the hand still, and the whole page changes
under the eye, so it does not hold the pair back. The cure looks like one line: a list that comes in another's place begins waiting.

### Broken by me: 14, on the shortened cases: 9 caught

Caught (`PageStandsTests.cpp`): the waiting forgotten (295), waiting for ever (124), the swipe forgotten (204), the list sliding under the pointer (116), an action's focus (269) and the search's keyboard (257) lost, CHANGED's drop not told (171), the keys not given back (248), the typed text lost (239).
**Not caught, each line followed:** a refusal's reason lost (IE-1 names it; my probe saw it kept); the pointer's row not first, or the nearest to the top kept instead (then the wheel waits when it need not: safe); a press that leaves the wheel waiting (safe). LOW each. And the old page's stand given to a page of another title:
the line of the hole above.

**Two runs of mine that were worthless and are not counted:** a chain beside two test runners I had not stopped; an unbroken run that was red because my script named a group without its last dot, which the newer runner refuses.

## 14. A page that comes in another's place: `ie1-page-gone` (verdict 03:36 UTC, 23 Dec)

**GO, on the pair of section 13, in the same push.** The hole named there is closed. `ie1-page-scroll` is `c74412e6…` now: its diff is the one I judged, the message alone is another.

- **Run, the three on the tip `9c24afd1`:** no conflict, no warning, lint ok (702), no golden changed; the default tier 995 of 995, `host.timing` last and alone; nightly 18 of 18 (those of section 8); the application's tree no warning, window and probe cases 17 of 17.
  **Not run:** macOS, Windows, a real window, a real trackpad.
- **What it does (READ):** when the pages are made again and the list shown is not the old one's successor, its wheel waits until the pointer moves. The frame keeps the pointer's place, since a table's page has no list to ask. A change of units makes the pages again too: IE-1 found that path, I had not.

### The sweep (MEASURED): three notches with the pointer still, the places at which something was written

| The page was changed by | Pages; places | Without the patch | With it |
|---|---|---|---|
| An undo from the keys | 15; 600 | 294 | **0** |
| Another's write | 15; 600 | 294 | **0** |
| A choice set by another | 21; 840 | 430 | **0** |
| The units | 46; 460 | 187 | **0** |

After a move of 3 px the wheel writes again (at 175, 175, 267 and 88 of those places a value is under the pointer). The scripts of sections 12 and 13: 0 of 28, 0 of 600. Section 13's fifteen pages have ENGINE's four, TUNE's ten (`ecu.model` eight, `fuel.kind` ECU 1 and ECU 2) and VALVES'.
**Not counted:** 480 more places with Escape after a part was chosen. Escape does not change the list, so they tested nothing.

### What is left, LOW

A workspace or a page chosen from the keys while the pointer is still, a notch then writing to the row it is on: IE-1 leaves it as the person's own act; I agree. A PART chosen from the keys (Tab on a stage's handles, the All button) is the same and the message does not name it: MEASURED through the frame's own call, 19 of 120 places, once
`engine.layout`. The same call would close all three.

### Broken by me: 8, 3 caught

Caught (`PageStandsTests.cpp` 361): a table's page not asked for; the units not told; the pointer not followed as it moves. **Not caught, each line followed, the code right, LOW:** the pointer's place not taken from the wheel, a press, a drag, a release (a move comes before each, but for a hand that jumps); the title not asked, so that a list page
which goes gives its stand to another. The case has tables' pages and the units, and no list page that goes; my sweep has (VALVES, TUNE's ECU 1), nothing written.

## 15. The wheel writes only to a row the pointer went to: `ie1-page-keys` (verdict 11:38 UTC, 23 Dec; the breaks 12:09)

**GO.** sha256 `e9d0215700081d0500b41619d6fb9ed18bde6f86299b81c2896cf431e2975b5e`, over `29fd3251`; no hunk moved. `AppFrame`, `FieldInspector` and `PageStandsTests.cpp` only; the dev tree compiles all of them.

- **Run:** no warning in the dev and the application's trees, lint ok (703); the default tier 997 of 997, `host.timing` last and alone; window and probe cases 17 of 17; nightly 18 of 18 (those of section 8). **Not run:** macOS, Windows, a real window; the pointer coming to rest while the list still glides
  (READ: a notch then scrolls until the next move; nothing is written).

### Both directions (MEASURED)

| | Without the patch | With it |
|---|---|---|
| Random walks of 1 to 4 steps, the pointer still, then notches: another row written | 258 of 1,051 | **0** of 1,069; second seed **0** of 1,058 |
| The same: the pointer's own row written | 316 | 267; 281 |
| Then the pointer moved to a number, a notch: written | 655 of 800 | 718 of 862; 704 of 828 |
| The choice cleared by a call, 60 places: written | 16 | **0** |
| Another part chosen by a call, 60 places: written | 3 | **0** |
| 980 rows of ENGINE, VALVES, TUNE and CAR, a second notch or drag at the same spot: another value | 0 | 0, the same line for line |
| Section 14's sweep, 2,500 places | not run again | **0** |

The numbers not written after a move are as many with the patch as without; not traced one by one. A part chosen from the keys, left open in section 14, is closed.

### Broken by me: 10, 8 caught

Caught: the first row that comes back is the wheel's; the wheel does not ask; a press, or a move, does not count; `stand` forgets the row; the list does not wait; the pointer's place not given; the settings and the chat not seen. **Not caught, each followed:**

- **MEDIUM, a missing case; the code is right.** `AppFrame::listWaits` returns when the list is the same one (`listSeen_`). Without that return every `arrange()` makes the wheel wait, and the frame arranges by itself: a bake begins or ends, the limiter's bar comes or goes, the build stops fitting.
  MEASURED on Bore, Stroke and Cylinders, a notch, the frame laid out again with the value still under the pointer, a notch: as filed both write; broken, the second is dead on all three. The case to add is those two notches with a resize of 2 px between them.
- **LOW, a missing case; the code is right (READ).** The keyboard's row dropped when the list is made to wait: no case has the keys on a row and then changes the page.

**Seen on the way, LOW, not this patch's:** the settings opened and closed from the keys lose the keyboard's row, 24 of 24 tries, with the patch and without it.

## 16. A roll that began as a scroll, and the chain of five (verdicts 12:54 and 13:33 UTC, 23 Dec)

**GO on the five as one push, in this order:** `ie1-page-keys` (section 15), `ie1-wheel-rest` `dd4404e1643b4f0fdc1f71d2f5d703084f2975d3f3d87974e060306f4d0b7bf9` (its first filing `60fc4e90…` not to be used), `ie1-held-listen` `9b54bf6ab01e0a2aaa10b6df08e0cf5d6d5d615a63e740ba34da62ceeed81ae3`,
`ie1-page-same` `d2efa0856cc7e2428b89c14ce0c94913534ac65fa536743bc5fd8b7473822fc5`, `ie1-wheel-long` `4e88402d944e033dc647ec0ea8184de1f78692266cc0ea887f88e057be0bc839`.

- **Run, the five over `8cba7b18`:** no conflict, no warning in either tree, lint ok (714); the default tier 1,025 of 1,025, `host.timing` last and alone; window and probe cases 18 of 18; nightly 18 of 18 (those of section 8). `ie1-wheel-rest` on `ie1-page-keys` over `44ba83c5` before it: 997 of 997, 17 of 17, 18 of 18. **Not run:** macOS, Windows, a real window.
- **Outside IE-1's paths:** `docs/manual/controls.md`, on the lead's word.
- **What `ie1-wheel-rest` does (READ):** a notch that scrolls, or would were the list not at its end, begins half a second in which every notch scrolls. A list all in sight does not begin it (IE-2's find, the refiling).

### Rolls of 24 notches, a notch every 2, 8, 20 or 28 frames, the hand trembling a pixel (MEASURED)

| | Another value written, begun beside a value | Begun on a value | Its own written |
|---|---|---|---|
| `ie1-page-keys` alone | 102 of 429 | 3 of 287 | 222 |
| With `ie1-wheel-rest` | **0** of 429 | **0** of 287 | 222 |
| Broken: a notch in the half second does not begin it again (the first seed alone) | 36 of 199 | 2 of 152 | 117 |

After a rest and a move a notch writes, at 87 of 101 and 275 of 282 places; not where a value is at its end, I take it (not traced).

### Broken by me

`ie1-wheel-rest`: 12, 7 caught by its own cases. **Not caught, the code right:** a notch in the half second not beginning it again (**MEDIUM**, the last row above: the fault the patch cures); LOW: a rest of 0.1 s, of 0.3 s, its clock doubled, a notch at the list's top not counted. **All five are caught with `ie1-wheel-long`**, by my own run. The two of section 15 are caught with `ie1-page-same`, by my own run; the page not held is caught.

### Left, LOW

`ie1-held-listen`'s worst tick is 2.68 for 3 by IE-1's count of 75 moments: 0.89 of its bound, and 0.89 by my own play of the 75 (the thump 0.64, the next nearest), where the check of a simulator window (`Listen.h`) goes red at 0.9. A window that moves the idle's beat a little may turn it red with nothing wrong in the interface. `Listen.h` still says the nearest is 0.82.

## 17. The inspector's page built directly, step 1: `insp1-page-outline` (verdict 14:10 UTC, 23 Dec)

**GO.** sha256 `57dabd15b8114bf6d396aadec239a1efdf3a23ac6ba93d47f78ddbdfe0b5a1d2`, on IE-1's five over `8cba7b18`; no hunk moved. The builder alone (`ui/kit/inspect/Outline.*`) and its cases; nothing calls it yet.

- **Run:** no warning in either tree, lint ok (715); the default tier 1,026 of 1,026, `host.timing` last and alone; window and probe cases 18 of 18. **Not run:** the nightly entries (nothing calls the code: no picture can move); macOS, Windows.
- **READ, beside `pageGui()`, `withNotes()` and `outlineOf(page)`:** the same entries for every page made today. The cases compare every member of an entry. **Blind** where the two sides share a function: `cutText`, `upper`, `arrayElements`, `arrayAsTable`, `splitPages`.
- **Its own count, here:** 306 builds, 212 different generated pages, 1,380 pages of selections.

**Broken by me: 15, 14 caught:** the title ignored, or put before the group; the array's label lost; a path for a label; a curve for a map; the notes' lines broken in a word, at 45, or with their space kept; the last heading kept; a new line kept; an absent path the document has not, dropped; absent lines told apart by field; the empty page silent; headings not in capitals.
**Not caught, LOW, the code right:** the fields of a table counted as shown (`outline::page()`): without it a field comes again under its own table, or is said absent while the table shows it. Tried by hand on three pages, built and read alike. Wanted before step 4.

**A difference not on INSP-1's page, LOW, READ:** a note or a reason with a double quote or a new line goes into today's text raw, and would break it; built directly it reads as a single quote. No shipped page has one.

## 18. The settings page's wheel, and the list given back: `ie1-settings-wheel` (verdict 14:52 UTC, 23 Dec)

**GO, when `main` has moved.** sha256 `1fc5043fc49a688348b58ba6b1268f0bda6d149815a67d6b654cb739371ceef4`, on `95c51dcb`; no hunk moved. It closes the find at the end of section 15.

- **Run:** no warning in either tree, lint ok (715); the default tier 1,027 of 1,027 (`host.timing` after the rest, while breaks of mine ran in another tree: it passed); window and probe cases 18 of 18; nightly 18 of 18 (those of section 8). **Not run:** macOS, Windows, a real window; the chat opened over the settings and back (READ: right).
- **The list given back (MEASURED), from Bore and from Compression:** with nothing else done, the units changed, a value written or the cylinders changed while the settings were open, the page, the list's place and the keyboard's row come back, and the next arrow steps that row. Another build loaded meanwhile: the same page, the place another, Bore's row gone with its list.
- **A question open over the settings (MEASURED):** a notch changes no unit, the pointer still or moved; closed, the next steps the unit under the pointer.

### Broken by me: 13, 4 caught

Caught: each notch not beginning the rest again; the list given to a page of another title; the list's wheel not waiting; steps the wrong way. **Not caught, each line followed, the code right, LOW:**

- a rest of 0.1 s, or of 0.4 s: the roll's notches come every 0.05 s. The case to add is `ie1-wheel-long`'s: a notch every 0.3 s for some seconds, and one 0.4 s after a scroll;
- a notch up at the page's top not counted as a scroll; a press not counted as going to a unit; the page found again by its place and not its title (an older line, moved here); the page scrolling under a dialog; a search typed on after the settings close;
- the chat not asked in `stepperAt`, the pointer not followed in a drag: other lines cover both, nothing to be seen.

### The two test patches after it (15:00 and 15:07 UTC)

**GO for both, tests alone:** `ie1-settings-rest` `edab493ce175818f5eef53a2a887fd712cdd7aec6efaaea5da5779304daf6301`, `ie1-settings-cases` `7c3cd2865561f9d58fd83dd6ae80e854121f1f3528ea960590538a7210da7033`. By my own run they catch seven of the nine: the rest of 0.1 s and of 0.4 s; the press; the notch at the top; the page under a question; the page found by its place; the search typed on.
The other two show nothing. A rest of 0.45 s is not caught: finer than the case means to be. Run: the settings' cases, `build.page.`, lint; not the whole tier again.

## 19. The frame's generated pages built directly, step 2: `insp1-generated` (verdict 15:29 UTC, 23 Dec)

**GO, over step 1.** sha256 `b705b939a7494b03f2c2d55b89e7fcaa71977823a7a4081e770a341dbc54ae80`, over `c15ee6fc`; no hunk moved.

- **Run:** no warning in either tree, lint ok (715); the default tier 1,026 of 1,026, `host.timing` after the rest; window and probe cases 18 of 18; nightly 18 of 18 (those of section 8). No golden moved. **Not run:** macOS, Windows, a real window; together with `ie1-settings-wheel`, which applies cleanly over it.
- **Its case here:** 306 builds, 559 of the frame's own pages, 706 pages of 686 selections: the same built and read, and the rows shown are the page's. It walks every page the frame has.

### Broken by me: 9, 6 caught

Caught: an absent table not said by `fieldsNotRead()`, or by the page; the default reason in other words; each table's page made of the first; a missing table's page with a title; a page of one entry shown as no rows. **Not caught, the code right:**

- **MEDIUM, a missing case:** `AppFrame::openTable()` picks the page by the table's field. Broken to take any table's page, nothing fails. MEASURED, the row of every table pressed on seven builds, all workspaces, seven selections:

  | | Opened its own page | Another's |
  |---|---|---|
  | As filed | 1,025 | **0** |
  | Broken | 207 | 818 |

  The gap is older than this patch. Wanted before step 6: two tables or more of one workspace, each pressed.
- Nothing to be seen: `heldAlone()` never true made no second page in those 1,025; the rows' first width and height exchanged are set again a few lines on.

### Under AddressSanitizer, and the case for the tables (16:43 and 17:07 UTC)

- **From 23 Dec, 16:07 UTC (the lead): every verdict on `ui/` or `tests/ui` has a run of the `ui.` entries under the `asan` preset.** Step 2 alone on `ad703556`, with IE-1's settings patches: 482 of 482, no report. Its GO was held from 16:19 to 16:43 for it.
- **`insp1-tables-case`** `d1bb14a63dcb3c14c4eb2dc1632a0ecf21a93bb8024a8983a10ecd55de2a6503`, tests alone: **GO, with step 2.** The MEDIUM above is closed by my own run. The asan preset 483 of 483. LOW: back always to the first page fails nothing.

### What I passed and should not have

`build.page.stands.settings` (section 18, `ie1-settings-wheel`) asked a frame that was gone: `f`, bound at `PageStandsTests.cpp:726`, was used at 791 after `open(rig)` had made another. I read those lines and passed them; an ordinary build runs them green. K's ASan job found it. A fault of the case, not of the application. IE-1's mend `028a81d9`: READ, right; red under ASan without it,
green with it, by my own run. A script that finds this one finds no other in `tests/ui`; it knows the common form alone.

## 20. The workspaces' own pages built directly, steps 3 to 5 (verdict 17:26 UTC, 23 Dec)

**GO for `insp1-four-pages`, `insp1-sections`, `insp1-engine`, in this order, and for `insp1-own-cases` in one push with the last.** sha256 `408f3e37ebc997e1b89e6d5c18da50cc3efa931810c1d4042006405470ee8180`, `068b27c01217853a46467af79e95e13f9e7bb4ec8194624bedb9b08fa3e2a685`, `dcd9e6a2745dbd78d332f37f1476da684708397ab5dae47dfacce8e9997af6bc`,
`b9e2b12003b38fcc05e0d6774aa0db625ba470d825efe608a1e9a23a52e2b648` (its first filing `69ee9e3a…` is void: the head comment alone changed; my breaks ran on the first).

- **Run, the three together over step 2 on `ea8dedba`:** no warning in either tree, lint ok (717); the default tier 1,027 of 1,027, `host.timing` after the rest; window and probe cases 18 of 18; nightly 18 of 18 (those of section 8). No golden moved. **All six of INSP-1's on `25fdf080`, the asan preset:** 484 of 484, no report.
  **Not run:** each of the three alone (INSP-1's own count); macOS, Windows, a real window.
- **Where their comparison is blind:** from step 4 on the outline and the text are made from one description (`PageText.h`), so what it loses they lose together. INSP-1 says so itself.

### Round the blind place (MEASURED)

What the inspector holds, written out by the tree before step 3 (which reads the text back) and by step 5's, over the same random builds, edits, units, workspaces and selections: **4,998 states, 12,716 pages, 405,615 entries, 0 differing.** A fault planted in the shared `shownOf()` (one array kept of a section's) shows in 2,246 lines of 600 states; `build.outline.*` passes it.

### Broken by me: 19, 13 caught

By the comparison, 6: the warnings lost; the page's note lost; an action never lit; its help cut at a label's length; the room of 64 by the page's order; TUNE's switch lost. By older cases alone, 7: a field named twice; a section of words alone; the amber of ENGINE's size; the amber of its layout; a motorcycle's groups; VALVES' absent lines; LISTEN's reference.
**Not caught, 6, the code right in all.** (`ui.build.page`, `ui.build.listen` and `ui.build.dyno` were not run on them.)

- **MEDIUM, two, both closed by `insp1-own-cases`, by my own run:** a chosen cylinder's page showing the first cylinder's fields, whichever was chosen (a person would write to the wrong one); ENGINE's page of one's own engine with one of its four tables.
- **LOW, two:** AIR's title for a part whose fields have no group (closed by `insp1-four-pages-case`, below); "the lab is off" lost from VALVES' springs (closed by `insp1-sections-case`, below).
- Hidden fields let in, by `shownOf()` and by EXHAUST: no page I tried names one.

**For step 6:** a test's text is made from the outline from there on, and the comparison holds nothing by itself. What holds the pages then is `build.outline.holds`, the older cases, and a dump against the tree before.

### The pages said by path (verdict 18:12 UTC on the first filing, 18:18 on the second)

The lead's break, VALVES' two cams exchanged on the timing page, failed nothing: neither had I found it. **GO for the three cases it led to, tests alone, each with its step:** `insp1-four-pages-case` `9ab0fc3bcfcc20c3e6c8b5473ce5280e8389274cc51cfd781d20eeb25e3d6c9e`, `insp1-sections-case` `d70787030c47d8390c92e179ee6d7ff52713fb2c4508b83f4c3e9ce7f95870a4`,
`insp1-engine-case` `2795c8530104bd972a6b8f243fab4c000e5ecbabcfbf4a31f081ac46b78d5256`. (The last two first as `e823e6f9…` and `fadf71e8…`, void: a header moved into the first case and a head comment changed, nothing else; I compared the trees.)

- **READ, every expected line against the workspaces' source and not against the output:** VALVES' 29 pages, LISTEN's two, ENGINE's for each kind of engine. All follow from the code.
- **Run, on `2f37935d` with steps 3 to 5 and `insp1-own-cases`:** no warning, lint ok (724), the eleven `build.outline` cases, the asan preset 484 of 484, no report. The default tier not again by me.
- **Broken by me: 14, all caught:** the lead's; the running stage not first; the free valve's flanks; the head's warning; the power valve's page in the ports' order; the lab's note on the springs; LISTEN's reference never, and its view lost; ENGINE's buttons lit the wrong way; the size's button lost; the friction's words; a field neither shown nor absent; one table of four; always the first cylinder.
- **The 65 pages of EXHAUST, CAR, AIR and TUNE (`build.outline.parts`):** READ against the four workspaces' field lists: all follow. On `4f049206` with steps 3 to 5 and all their cases: lint ok (725), the asan preset 484 of 484, no report; the same at each landing point, step 3 with its case and step 4 with its (18:30 UTC). Broken by me: 11, all caught: AIR's title; a collector's volume of the first; left and right exchanged; fields lost from the tail,
  the stinger, the turbo, the tyres and a motorcycle's aero; the runners' order; the car's groups for a motorcycle; TUNE's switch.
- **Not held, READ:** what the words, the results and the reasons say; ENGINE's amber lines (older cases read them in the text).
- **LOW, older than these patches (MEASURED):** seven names in those lists are in no Spec and make no row: `intake.filter`, `intake.throttle`, `intake.plenum`, `intake.runner`, `boost.wastegateSpring`, `car.tractionControl`, `exhaust.cat`. No page lacks anything for it.

## 21. The hidden panel gone, and what follows it: INSP-1's 6a, 6, 7 and 8a (verdicts 22:10 and 22:53 UTC, 23 Dec)

**GO for the four, in this order:** `insp1-rows-cases` `184988cad8b7ea7e4ae16b96d3314068be211e78a5ecc13fdf799a2af015a7ba` (tests alone), `insp1-no-text` `759472eaa58a5a4fcdb3a3a13a940c506609df987b5835af6c1d615e5c35a5b4`,
`insp1-five-rows` `e74e9d0c4b8b8edefa45ec85a3e2059fe1e1718a5f423edf002c829adcabfeaf`, `insp1-one-closer` `9f3a682100c9e29b45995afd984e0beedd6e1318aced875c439bb4770384d066`. Void: `18bcf0e6…`, `78e22f08…` (6); `6b66f88f…`, `836380c8…` (7).
Step 6 had GO WITH one case at 22:10; it came at 22:19, `ui/` the same to the byte.

- **Run, 6a, 6 and 7 on `2d3c25eb` (their form before the last; `ui/` the same):** no warning in either tree, lint ok (727); the default tier 1,043 of 1,043; window and probe cases 18 of 18; nightly 18 of 18 (those of section 8). No golden moved. All four with the two of section 22: the line at the end of that section.
- **The `asan` preset at each landing point, on `9f329c6a`:** 491 (6), 491 (7), 492 (8a), all passed, no report; 6a on `2d3c25eb` 489.
- **Not run:** macOS, Windows, a real window.

### Old and new driven alike (MEASURED)

The same random clicks, wheels, drags, keys, writes, units, page turns and window sizes on the tree before and after; after each, the frame as drawn (`HeadlessHost::writeDump`), `needsDraw()`, every value, whether a gesture is open.

| | Frames differing |
|---|---|
| Step 6, 10,000 actions | **0** of 18,873 |
| Step 7, no two-stroke loaded | **0** of 4,698 |
| Step 8a against step 7 | **0** of 4,703 |
| Faults planted in step 6: the rows' own key; a panel not laid out again | 28; 27 |

What the pages hold, step 7 against the tree before 6: 6,353 pages of 2,500 states, nothing lost, only rows of two-strokes gained. A two-stroke of one's own with no bore and stroke had lacked **seven** rows, not five (`engine.tsConeSteps` and `engine.tsChamber` too): in the message and in `build.outline.engine` since.

### Three closers, and which is needed (MEASURED on step 6)

3,000 times a page turned, the chat or the settings opened, another workspace or part chosen, some 1,890 of them with a burst or a drag open; each closer taken out alone and with the others:

| Out | Turns that go otherwise than on the old tree |
|---|---|
| `letGo()`; `closeInspectorBursts()` in the two places; `Panes::set()`'s: any one | 0 |
| `letGo()` and `closeInspectorBursts()`; `closeInspectorBursts()` and `Panes::set()`'s | 0 |
| `letGo()` and `Panes::set()`'s | 2,058 |
| All three | 2,276 |

`letGo()` made the two calls that `Panes::set()` makes a moment later. By the lead's ruling it is out (8a); `Panes::set()`'s is held by `frame.rows.left`, `closeInspectorBursts()` by `frame.rows.card` (the part's card, which is no pane): each red under my own break. 8a on the same 3,000: 0.

### Broken by me

- **Step 6: 13, 5 caught.** Not caught: three of `letGo()` (out since). **MEDIUM, closed in the refiling:** `makePanel()`'s `attach()`: a table's page made after the host took no drag (1,177 of the 3,000 turns otherwise), and nothing failed. LOW, older: a table's own redraw, and its hover help (no frame of 4,703 otherwise). Nothing to see: a table's label and a curve written as a map in the text (the Spec has no curve).
- **`keysLost()`'s loop over the pages, gone:** right. Twelve states of a covered table, old and new alike: nothing is held on a page out of sight.
- **On the refiled three: 6, 5 caught.** LOW, older: `Panes::set()`'s `pointerExit()` on a pane that leaves; its case comes in INSP-1's step 8.

### Runs of mine that were void

Four, none reported as a result: the closers first measured on the old tree, the commit being named by a tree I had moved; and three jobs that met in one tree, each time because a script waited on words that another's output held too. From here a run prints the commit it stands on, and waits on a process.

## 22. The settings' two lines, the picture's own folder, and the round of six together (verdicts 23:30 UTC, 23 Dec)

**`ie1-settings-lines` `4f8c1d1d4a828cde9f83758ddb6c3e58c2ecac27c6c12045865824f3a77b3b32`: GO at 23:30, WITHDRAWN at 23:32; it is refiled.** Two lines out of `AppFrame.cpp`, and cases.
Four breaks of mine, all caught: the list's rest left standing; the page's; the stepper kept; the list's row kept. Alone under `asan`: 484 of 484, no report.
**MEDIUM, READ (the finding I had filed as LOW):** the list under the settings is not ticked while they are open, so what is left of its scroll's half second stands still, and a notch in the first half second after they close scrolls the list.
`k.list->swipeRest = 1.0f`, one of the two lines the patch takes out, was what prevented it. **What I passed and should not have:** I read the effect and did not follow it to that line, so I called an older oddity what the patch itself brings; its message says the half second runs out by itself, and for the list it does not. IE-1 said it is not meant; the lead keeps that line, with a case.

**`m3-picture-folder` `4ee734272d80c0770074dd076ea9271e080050a71d65303bdb198688b038151e`: GO.** Tests only. READ: no fault. In a tree with no `out/`: `ui.build.reverse` green (22 pictures), then 509 of 509 `ui.` entries,
the picture cases among them (without `build.listen`, `build.reverse` and the pilot), 544 pictures. Alone under `asan`: 485 of 485, no report.
Four breaks, three caught: the folder not made; the host's not made; the picture written past the helper. LOW, MEASURED: `TEE_PICTURE` that does not fail its case when the picture is not there: **no test fails**; the helper is right today.

### All six together

`de310117` = `9f329c6a` with 6a, 6, 7, 8a, `m3-picture-folder`, `ie1-settings-lines`, in this order (the last in the form since withdrawn); one commit from the first line to the last, nothing uncommitted:

| | |
|---|---|
| Warnings, dev tree and application's tree | none |
| Lint | ok (728) |
| Default tier | 1,045 of 1,045 |
| Window and probe cases | 18 of 18 |
| Nightly (those of section 8) | 18 of 18 |
| `ui.` entries under `asan` | 493 of 493, no report |

Not run: macOS, Windows, a real window; the nightly cases outside `ui.` and `shell.`.

### `ie1-settings-lines` refiled (verdict 23:51 UTC, 23 Dec)

**GO for `531650ca8cd377343c8a22075690b049c5632f88c07687324d74b2a85667c925`.** On the other five it is `e5f99f61`; no hunk moved. Against `4f8c1d1d`: `k.list->swipeRest = 1.0f` is back with its reason, and one case in `build.page.stands.settings` takes the place of the loop; nothing else.

- **Run on `e5f99f61`:** the `ui.` entries under `asan` 493 of 493, no report, no warning; lint ok (728). The whole chain was not run again: the application's code differs from that of `de310117` by that one line, which `9f329c6a` has too.
- **Broken by me, 4:** the line out, and `0.0f`: both caught by the new case (the list scrolls by 437 px, Bore is not written); the list's row kept: caught. `0.49f`: no test fails, and it is as good as rested a frame later.
- **MEDIUM, older, not this patch's (MEASURED, the same on `9f329c6a`): the chat and a page turn do what the settings did.** A scroll of the list; the chat opened, or another page shown, for ten seconds; back; to Bore's value; a notch at once: the list scrolls by 437 px and Bore is not written. With no scroll before, or with nothing in between, Bore takes it.
  Nothing is written wrongly. No test holds it. In scratch, `s.swipeRest = 1.0f` beside `s.under = -1` in `AppFrame::listWaits()` cures both, and 490 of 490 `ui.` entries stay green (without `build.reverse` and the pilot). Another workspace in between: not measured, the probe did not find the row again.
- **Void:** the first run of these breaks (its filter named no such test) and two runs of the probe (it had not built, and the program before it ran).

### `m3-picture-folder` refiled (verdict 00:00 UTC, 24 Dec)

**GO for `8cc9076f219359781f9f3954c220995762c714eac94790a457e9e58807a8528c`.** Against `4ee73427`: the case `picture.folder` in `tests/ui/Tests.cpp` alone. It asks, by `TEE_PICTURE`, for a picture whose folder's place a file holds, once from a host and once from an image; its own count must go up by one each time, and is put back.

- **My LOW is closed.** Four breaks, all caught by this case: a picture not there is not said; not said for a host; not said for an image; said twice.
- **Run on `f216c8a3`** (all six, with both refiled forms): the `ui.` entries under `asan` 493 of 493, no report, no warning; lint ok (728). The whole chain was not run again.
- The entry is green with two FAIL lines in its log, which are meant; the line before them says so.
- **Void:** the first run of these breaks, on a program that does not hold the case. From here a break counts only when the unbroken run has shown the case's own line from the same program.

## 23. For the round after: four of FP's mends, two of IE-1's, one line of N2's (verdicts 04:04 UTC, 24 Dec)

**The run, all of it together:** `67742ef0` = the tip `b71f9aef` with FP's twelve in FP's order, `ie1-list-again` and `ie1-long-drags` (its first form, `6e43639c`; the refiled one, which changes that one case, ran on `69641e83`). None needed a hand to apply.

| | |
|---|---|
| Warnings, dev tree and application's tree | none |
| Lint | ok (739) |
| Default tier, from a build folder made anew | 1,059 of 1,059, each listed entry run once |
| Window and probe cases; nightly (those of section 8) | 18 of 18; 18 of 18 |
| `ui.` entries under `asan` | 494 of 494, no report |

Of the twelve I read four; the others are other readers'. Not run: macOS, Windows, a real window.

### FP: what the bake says is of the tables it made (`fp-stamps-tables` `d9aef05c`): GO

- **Real bakes under it (MEASURED):** the twin-turbo six and the V12-65 keep 2 cells each, and TUNE is told 2; the big-block opened after either, 0; their own files opened again, 2. The economy four: 0.
- **LOW, older, MEASURED:** the program started again on a file so saved says 0 where 2 still knock. The cells are not in the file, and the service "does not know" and says none.
- **Broken by me, 5; 3 caught.** Not caught, LOW: the table's key not compared; the cam's table left out of "calibration checked".

### FP: a yes is to the build it was asked of (`fp-stamps-asked-v2` `292b2256`): GO

- **MEDIUM on the first form `6862afac`, closed:** a value turned by the wheel, Ctrl+N or a dropped file within half a second, "Discard them": refused, "the build changed while you were asked". The burst's step got its number after the question, and the question went by steps. By my own probe with a real wheel in the application's panel: refused on v1, done on v2 and on the code before, for New and for the drop.
- **Broken by me, first form 8, 3 caught; v2 4, 2 caught.** Not caught, LOW all: a bake's write followed even over an edit made meanwhile (then Claude's edit goes with the yes; right today by one comparison in `absorbBake`, worth a case); the name and the notes not compared; GARAGE's words when it refuses, absent or the wrong ones; and, older, LOAD taking the card chosen now and not the one asked of, and a second question over the first (the dialog stands over both).

### FP: a dyno run that fails is over (`fp-stamps-run-fails-v2` `ad1fe8ba`), and one run at a time (`fp-stamps-one-run-v2` `bf1dfc5e`): GO each

- **MEDIUM on the first form `f36ce051`, closed:** `LateDyno::runError()`, by which the application hears of it, taken out, and no test failed. v2's case is red without it.
- **Broken by me, first form 6, 2 caught.** The rest: `LateDyno`'s (above); the short words where the long have no room, LOW; two that change nothing a person can meet. One run at a time: 4, all caught.

### IE-1: a list that comes again (`ie1-list-again` `bcf2609b`): GO

It mends the MEDIUM of section 22. **Broken by me, 7, all caught**, the swipe carried over a page made again among them. With the cure out, the settings, the chat and another page are red and another workspace is green: IE-1's word that it has not the fault is right. A swipe still going as a page is turned: READ, as it was; no case wanted.

### IE-1: Bore's long drags always listened to (`ie1-long-drags` `33fb552f`): GO

- **Every moment of the cycle by my own run, the room at 0.9:** green; the most of any bound 0.68 (25 px, the thump, at 4640), as IE-1 says. The loudest sample 0.0552, the idle it comes to 0.0544.
- **Does it still hear the tick?** Yes, and the head credits half of what cured it (LOW):

| Taken out of the simulator | The worst tick, of its bound |
|---|---|
| Nothing | 0.38 |
| The pipes' ramp (0.08 s for 2 s) | 0.52, green |
| The open end's mend (`2a4626dd`) | 0.49, green |
| Both | **4.60, red** at 10, 25 and 45 px |

  So one of the two can be lost and this case will not say so. I had READ that each has its own case in `tests/sim`; IE-1 ran it, and it is not so for all: the ramp cut to 0.08 s, and `exhaust.fm`'s half of the open end's mend, fail nothing there alone (IE-1's measure, `ie1.md`; the lead has put it to N1 and G).
  **Refiled as `95d07e7d2425840986f39ce153bce74690fb137cd88fc94842064746766cb627`: GO (04:55 UTC).** The head's comment and the message alone moved, and say this; no code.

### N2: AIR's line for a twin-scroll housing on one collector (`n2-scroll-feed-ui` `c70c52fc`): GO WITH

The bit is free and stands in its place. **MEDIUM, MEASURED:** the sentence is cut at the right edge of a window of 640 px, alone; at 696 it fits. **MEDIUM, READ:** no case in `tests/ui`: `air.mismatch.turbo` for 256 and 0, `air.cards` and `build.overprint.small` at 415 for 159. LOW: not in the others' form; the header's list of bits ends at 8; a bare diff, which `git am` does not take.

### Runs of mine that were void

- **A default tier of 1,297, never reported:** an old build folder listed 475 entries twice, and halves of such a list leave some out: 921 of 1,059 had run. The tiers of sections 21 and 22 were looked at for the same: every entry once. From here the run counts what was listed against what ran.
- A default tier stopped at its time limit, and one begun again and stopped as FP refiled: no result of either is used.

## 24. AIR's warnings on a low stage, and N2's line over them (verdicts 04:41 UTC, 24 Dec)

**GO for `iex-air-warnings` `1886e0f53b429c1c4d369a626134097ba4e8bafee56296589abb23d8f91ffc96`** (IE-X), alone or first. **GO for `n2-scroll-feed-ui` `9f8433c614a26d28eceab77e01d1d2e41308da5b1113b11ba6a3633a08347184`** over it (`git am -3`), with `iex-air-warnings-n2` `4e40e0240b6cfa00f3b12bbbe153fdf0a321bff905542c2895a111b01e99ddb1`: section 23's two MEDIUMs on N2's line are closed, and its LOWs.

- **Run, the three on `9c9f973e` (`d9ab36e2`):** no warning, lint ok (731); the default tier 1,055 of 1,055, each once; nightly 18 of 18 (those of section 8); the `ui.` entries under `asan` 495 of 495, no report. No golden moved.
  **Not run:** the application's tree and its window cases (the patches touch AIR and its tests alone); macOS, Windows, a real window, a real screen reader.

### The scan (MEASURED)

Every one of the 128 sets of warnings, N2's among them; six widths, 640 to 1290; heights 440 to 599, each for the fullest sets and one in three for the rest; five builds, still and running: 433,800 frames.

| | The map without the 1.00 on its axis | A word off its card |
|---|---|---|
| Without the patch | 4,500 | 1,092 |
| The cards' least at 85 px | 1,260 | 816 |
| **As filed, 86 px** | **0** | 816 |

The word is SURGING, at the most 2.5 px, at three heights of 640 px wide (593 to 595, 558 to 560), with no warning too: LOW, older. `build.overprint.heights` does not see it, for it never surges.

### The press (MEASURED)

6,000 random actions on a real build in a window of AIR's own, 1,174 of them a turn (509 by the pointer, 481 by the reader's action, 184 by Tab with Enter or Space), the size and the warnings changing between: every turn changed what is shown, was drawn, and moved the reader's revision; none moved the selection, the build's hash or its undo step. The lines on the screen and the button's value together were all the warnings, each once, every time.

**What the reader's item can and cannot tell.** It is one button, titled "and 5 more: press for the next", its value the hidden warnings joined by "; ". One of them has a "; " in its own words, so the ear cannot always tell where one ends. The warnings that ARE on the screen are in no item: the value alone does not have them, and AIR gives them to no reader, as before the patch (LOW, READ). Whether a reader speaks a button's value, and speaks it again as it changes, only a real one says.

### Broken by me: 9, 4 caught

Caught: the first line kept past a shorter list's end; the outline for the shown alone; a turn not in the draw key; 85 px. Not caught: a held key turns on and on (LOW); the focus ring gone (LOW: the one sign of where the keyboard is); a press with the menu's button turns (LOW). Nothing to see: one line at the least for two (no size there is comes to it); the hits asked before the line (none lies under it).

## 25. AIR's second patch, and the older exhaust's half held (verdicts 05:35 UTC, 24 Dec)

**GO for `iex-air-warnings-2` `ec4404bc79caf2f3bbdd06d423c8e7640cc25fdadce30f599f3b2953aa73fcbe`** (IE-X), after the first, **and for `g-solve-open-older-held` `a68ef04b08909dd86110bbcb8edd132410e4ae8d500211a615f08688e0601bb8`** (G, tests alone).

- **Run, on `a656a3f5` with IE-X's two, N2's line, `iex-air-warnings-n2` and G's (`333f9df5`):** no warning, lint ok (731); the default tier 1,055 of 1,055, each once; the `ui.` entries under `asan` 495 of 495, no report. Not run: nightly, the application's tree, macOS, Windows.
- **AIR: section 24's LOWs of the patch's own are closed. Broken by me, 6, all caught:** the menu's button turns; a held key turns; a held key let through to the window; no ring; a ring without the focus; "; " again.
- **G's case, broken by me (times the engine's own corner, for 6):**

| Taken out, or wrong | The case before it | G's |
|---|---|---|
| Nothing | 0.98 | 3.31 |
| `exhaust.fm`'s half | 1.92, green | **26.22** |
| That half without its loss | **858** | **976** |
| That half on a wave 2 % off | **1,149** | **1,359** |
| `network.fm`'s half | 0.98, green (the builder's case is red) | 3.31, green |
| The ramp at 0.08 s | 2.20, green | **67.78** |

  So it holds what it says, and the ramp at 0.08 s with it, which no case held before (section 23). It leans on the ramp's 2 s, written in it as a number: another length, and the check that the tail has landed says so or the reading moves. One break fails nothing and is nothing to hear: the area remembered once only, so that the flow is read again at every sample.

## 26. AIR's third patch: the warnings heard, SURGING on its card (verdict 06:08 UTC, 24 Dec)

**GO for `iex-air-warnings-3` `68580f6a0e3cb0255a4ddd06e61d5d5b4f133ef4f577da050f52a5d0429c5de9`** (IE-X), after the first two. It cures section 24's two older LOWs.

- **Run, on `5b396ab5` with IE-X's three, N2's line, `iex-air-warnings-n2` and G's case (`b8705a84`):** no warning in either tree, lint ok (731); the default tier 1,056 of 1,056, each once; window and probe cases 18 of 18; nightly 19 of 19 (those of section 8 and `overprint.near.pictures`); the `ui.` entries under `asan` 496 of 496, no report. Not run: macOS, Windows, a real window, a real reader.
- **The scan of section 24 once more (MEASURED),** still, surging with the nitrous armed, CHOKED, OVER-SPEED and running plain, all 128 sets of warnings: 618,150 frames, **0** faults (816 before).
- **What is heard (MEASURED):** in the application's window at two heights, none to seven warnings: each one text, over its own words, and no id twice among all the window's items. In AIR's own window over section 24's 6,000 actions: the texts are the lines on the stage, in order, every time; no id twice.
- **Broken by me, 6, all caught:** the ids of the items under it; not read-only; the word at the card's very foot; the word 6 px higher, into the line above; the hidden ones as texts too; "Check: " gone.

**What only a real reader can settle: IE-X's four, and three more (READ).** (1) A text's id is its place in the block, not its warning: after a turn the same id has other words. Does a reader that stands on it say them, or keep the old ones? (2) Can a text that takes no focus be come to at all in the window, by the reader's own keys, on each system? Tab goes to the button alone. (3) How the signs are said: "-" for a value not known, "kg/s", "cm2", "A/R".

## 27. FP's four: a case, the cells in the file, what a load changed, the bake's reason (verdicts 07:47 UTC, 24 Dec)

**GO for `fp-stamps-seen-case` `483a8168b157980316b3e09da82575be27d2fdfcb8282bdbeaae3e0dda393326`, `fp-stamps-cells-kept` `0d78bf510b4c4dffff80015d559bd7a4b23706664048609da0fafb20a5d71a9a`** (its `ui/`, and its `host` as TUNE leans on it),
**`fp-load-warnings-v6` `08e938c1f0d7c61e59f39d703ed922447c9ec0e38f9903ad302feb4b3ec216ea`** (its `ui/`: the words, the status line, both GARAGE views, the question before a save), **`fp-bake-reason` `7d52b2e436e11c41761c08968b23fa52e16bf16bb16d33fe0035f6e455d594a5`**.
The rest of the load's patch is VER-S's and C's; `fp-cells-bound` `c089c4d5…` I READ, no fault, and it is C's.

- **Run, the whole next round but N2's line:** `8aa317a8` = `532970b0` with FP's fifteen, these with `fp-cells-bound`, IE-1's two, IE-X's three and G's case, in this order. No warning in either tree, lint ok (742); the default tier 1,076 of 1,076, each once; window and probe cases 18 of 18; nightly 19 of 19 (those of section 26); the `ui.` entries under `asan` 497 of 497, no report. Not run: macOS, Windows, a real window.

### What a load changed, on the status line

- **MEDIUM on v3, closed by v5 (MEASURED):** a sentence that came while another stood kept the other's layout. The first in one line, the next needing two: its second line was never placed, for all its 20 seconds: "Injection timing 61.0 to". Through the application's panel, loads, edits, undos, redos and sizes at random: **269** of 3,214 looks not whole; one load alone at 81 widths, watched for 18 seconds, always whole. **On v5: 0** of 3,214, and 0 of 81 with another load a second before. FP's case is red with the old line back.
- **Of FP's own finding from it:** the bake's reason, joining a bake already on the line, was dropped for want of room. Mended, with a case; three breaks of mine, all caught.
- **GARAGE's list** by picture, both views, at 1100 and 1280, with thirteen lines and long notes: whole, legible, over nothing; the wheel reaches its end. **LOW, MEASURED:** another build loaded finds the list scrolled where the last was left, so the values it cut may stand out of sight above.

### Broken by me

- **`seen-case` and `cells-kept`: 7, all caught.** My two LOWs of section 23 are closed.
- **The load's words and views: 16, 8 caught.** Not caught, LOW all: the sentence for 2 seconds and not 20; the "does not fit" advice over the sentence; the list not scrolled by the wheel; the notes giving way to nothing; SAVE's question not let go of as GARAGE is left, and its answer not taken then (LOAD's twin has the case); a part's sentence counting older loads' lines; the pilot's list with no card chosen.

## 28. The status line's last four: the reason's line, a bake at rest, a load's list, an engine its faults stopped (verdicts 08:42 and 09:32 UTC, 24 Dec)

**GO for `fp-reason-line` `b8a875989627017b275871fe665bf5d943e4a9c08b0e19007e708d9ce526243f` and `fp-rest-words` `001002b7da3f93bab322cfc6ce5b9186cd4281b24afeeb0d6116705443a50c0e`.**
**GO WITH for `fp-load-follow` `528ba15ff015e477806a66462f3d7b0c8e47f930f1389f62bfa25ec84d7e3a70` and `fp-fault-stop` `3daab93af1478393945e28fff4392d53921027442073cf846c298390e206bf4e`** (its `ui/`; over C's `c-restart-policy` `bcfc9ebd…`): each brings one red case into the default tier. No fault of the program in either.

- **Run to `fp-reason-line`** (`429325cd`: section 27's top, `fp-status`, this): no warning in either tree, lint ok (742); the default tier 1,077 of 1,077, each once; window and probe cases 20 of 20; nightly 19 of 19; the `ui.` entries under `asan` 497 of 497, no report.
- **Run to `fp-fault-stop`** (`b5f30cda`: that, `fp-rest-words`, `fp-load-follow`, `c-restart-policy`, this): no warning, lint ok (743); window and probe cases 21 of 21; nightly 19 of 19; `asan` 497 entries, one red, no report; **the default tier 1,078 of 1,080:**
  1. `ui.frames.checked`: `fp-load-follow`'s case draws a frame round `TEE_DRAW` (`GarageLoadTest.cpp`). The macro alone does not mend it: `tee-shell-app-tests` does not link its check. It is the one red under `asan` too.
  2. `shell: an engine the host's guard restarted is not said to be stopped` (`fp-status`): it holds a NaN for 200 blocks, and under C's policy the third fault, at block 48, stops the engine, as it should. Green before C's patch, red from it on; green with the fault held for 20 or 40 blocks (scratch).

### Random looks at the line (MEASURED)

| | Looks | Wrong |
|---|---|---|
| The bake, its reason of all 476 field names, the tables, waits; 1100 to 1900 wide | 18,000 | 0 of the patch's |
| The same with a stop and a load's sentence besides | 30,000 | 0 of the patches' |

The stop goes before a load, a load before the bake; each whole, in the longest form that fits; the reason said once, on the line or under it, for its six seconds where the tables want the place.
**LOW, older:** at 1100, with no reason, "Baking the spark map again 22 of 64" loses its total. Seen in both runs (59 and 14 looks); nothing else was.

### Broken by me

- **The reason's line: 8, 6 caught.** Not: its six seconds at one (LOW); one that the line's own cutting hides.
- **The three others: 9, 5 caught.** Not, LOW: a load's sentence put before the stop's; the stop's words for any reason the engine gives and not the policy's alone; those words kept a moment after a start; the list's redraw asked for once less, which shows nothing.
- **Void:** five of these nine at first. My filter named no case, the command failed for that, and the failure read as "caught". From here a break counts as caught only with the failing check's own line.

**Closed (09:41 UTC): GO for both, with `fp-stop-words` `bf0f2de66f565ebd7e8c5217016123c11eb9792ecd8f56eb6340c58a5318e779` and `fp-draw-checked` `987be65a7816ebd97e3cf3b3c0dd73275b9865a33a0350eccafccce3c0176a74` over them, in one round.** READ, no fault; neither touches `ui/`.
On my top (`7d7cdf60`): no warning, lint ok (743); both red entries green, with the 26 others whose names speak of a stop or the guard, and the nine cases of what a load changed. The whole tier and `asan` on them are FP's: 1,099 of 1,099 and 494 of 494; not run again by me.
`fp-stop-words` gives each of the host's words its case, which answers one of my four uncaught breaks (the words kept a moment after a start). `SimAdapter`'s rule itself is VER-S's to read.

## 29. FP's follow-up, and the whole tier with the mends in (verdict 10:32 UTC, 24 Dec)

**GO for `fp-followup` `7c615d1c5a65c1d0e45d38798594a85c29f683faec6e93992e602cee11ddac3f`**, over `fp-draw-checked`; for after the round.

- **Run** (`4f185a84`: section 28's top, `fp-stop-words`, `fp-draw-checked`, this): no warning in either tree, lint ok (743); the default tier 1,081 of 1,081, each once; window and probe cases 21 of 21; nightly 19 of 19; the `ui.` entries under `asan` 497 of 497, no report. So the two mends of section 28 have a whole tier of mine too, under this patch. Not run: macOS, Windows, a real window.
- **Section 28's older LOW is closed (MEASURED):** 30,000 looks as there, the bake's count now asked to have its total: 0 wrong; 14 times in a shorter form, always the longest that fits.
- **Broken by me, 6, 3 caught:** the shorter forms never asked for; the reason's six seconds at one; a load put before a stop (the last two were section 28's uncaught). Not caught, LOW: always the shortest form; the middle form gone; the shortest without its count, which no room at 1100 comes to.
- **Open, FP's own and the lead's:** a stop that is not the restart policy's is not said by the frame at 1100 (READ by FP; I have not made one).

## 30. The idle gate's verdict on a cam map, said (verdict 17:28 UTC, 24 Dec)

**GO for `fp-cam-refused-v2` `4c8c4095d96bc228459897c784e56b16360c3a48e7847d9188a26a53051cc0f1`, its `ui/`**, over C's gate `9aa3d7e0…`. FP has a v3 in hand for C's next refile: what differs is to be read then. The assistant's two files are A's.

- **Run** (`537f3c76`: section 28's stack, `a-fault-stop-bound`, `fp-case-folders`, A's two v3, `fp-followup`, `fp-true-stop-v2`, C's three, this): no warning in either tree, lint ok (744); **the default tier 1,081 of 1,082, each once; the one red `host.sim.bakes`**, C's by design until the window's bake: the gate adds fields under `sim/spec`, so every shipped table reads stale, and five cases stop at their first line, `EngineTest.cpp:1508`, the only failing check of the log. **What those five go on to test has not run on this stack;** it has to be seen green after the bake; window and probe cases 21 of 21; nightly 20 of 20, FP's real bakes (`camgate.pictures`) among them; the `ui.` entries under `asan` 497 of 497, no report. Not run: macOS, Windows, a real window.
- **MEDIUM on v1 (`b3c6b7c2…`), MADE with real bakes, closed: one build's refusal said of another.** The economy four at 250 rpm refused; the V12 opened; then the twin-turbo six, refused by its file's mark: the status line gave it the economy four's figures, as news. The guard that stood beside it would not have done: a build whose spark alone is baked still got them (made in scratch). C's words carry the key of the build they are of now, the refusal's, the lifted one's and "not checked" alike; FP's nightly has both sequences.
- **Nine transitions of one build by real bakes** (refused, switched on, off, undo, another build between, opened again, its idle put right, wrong again): state, TUNE and figures right each time. **LOW, MEASURED:** the page says nothing is said at a person's switch; the line has its news again at each, for 20 s. The words are true. FP's v3 mends it.
- **Random looks at the line with five claimants:** 29,899 on v1 and 29,845 on v2 with the new states: 0 wrong; the news has its own 20 s after a load's.
- **By picture, TUNE at 91 widths, 1100 to 2000, in the three states:** the note over the table says a refusal at every width; the line at the top is left out from 1360 to 1740, where the note stands; "Did not hold the idle asked" and "Not checked for idle" take the long line's place from 1360 to 1650 and to 1580. The four pictures looked at: whole, over nothing.
  LOW, older: at 1100, "not in this program yet" in the knock's card runs some 15 px past the card.
- **Broken by me:** v1 8, 4 caught; v2 8, 7 caught. Not, LOW: the switched-on map's words over every map of TUNE's (a case comes in v3).

## 31. A bake that is preparing, and the bake cases' own keys (verdict 19:03 UTC, 24 Dec)

**GO for both:** `fp-own-keys` `827aa858d1f8e13960b18ccf73f7ce0d3eb1d4ec39ef565c28eaf3950faf597a` (one test file) and `fp-preparing` `701e2e26152e0f0fd5072315e55592e78ae24d18304e56bb2a92f4a8012c7645` (over C's `c-economy-keys`, which is VER-S's or the lead's to read, not mine). Applied as filed, no hunk moved. READ, no fault.

- **Run** (`dd77f531`: section 28's stack, `a-fault-stop-bound`, `fp-case-folders`, A's two v3, `fp-followup`, `fp-true-stop-v2`, `fp-own-keys`, `c-economy-keys`, `fp-preparing`; without the idle gate): no warning in either tree, lint ok (744); the default tier 1,082 of 1,082, each once; window and probe cases 21 of 21; nightly 20 of 20, `ui.build.bake.preparing.pictures` among them; the `ui.` entries under `asan` 497 of 497, no report. Not run: macOS, Windows, a real window.
- **`fp-own-keys`, MEASURED:** a line added under `sim/`: `build.bake.cells` and `build.bake.checked` green with the patch, both red with its helper emptied.
- **`fp-preparing`, real sequences at Economy:** left alone: in a moment, preparing (7.6 s), baking the spark map; the edit undone while it prepares: nothing said; another build opened: nothing said; another edit: "in a moment, restarted: compression changed" for as long as the first compile still runs (some 6 s, longer than the wait itself), then baking. All true enough; nothing to mend.
- **Random looks at the line with the phase in it:** 30,000, 0 wrong; all 476 field names whole at 1100.
- **Broken by me: 4, 3 caught** (the phase not counted as working; other words; the host's flag not read). The fourth, preparing put over waiting, changes nothing: `Bake.cpp` never has both, each set under one lock. No finding.

## 32. No word lies across a card's edge (verdict 20:19 UTC, 24 Dec)

**GO for `fp-text-past-v2` `26a90c00d04e302bf2891c66f5b077639b0538751ccd93b20b90a947fa5ea692`**, over `fp-preparing`. Void: v1 `581b0806…`, a MEDIUM. Applied as filed, no hunk moved.

- **Run** (`1de13ea3`: section 31's stack and this): no warning in either tree, lint ok (745); the default tier 1,082 of 1,082, each once; window and probe cases 21 of 21; nightly 20 of 20 by section 31's list; the six `frame.text.over` parts 6 of 6, run by themselves at 20:23 (this line first said they were in the 20: my filter had missed them); the `ui.` entries under `asan` 497 of 497, no report. Not run: macOS, Windows, a real window.
- **MEDIUM on v1, MEASURED, closed: the check passed a word that climbs out of the top of its card.** It measured sideways only, and there was such a fault, older than the patch: CAR's list of gear speeds. Eighteen gears at 1100: two lines out. Six gears, before a start: 152 of 241 looks at 1100, 123 at 1280, 26 at 1440. v2 takes the rule I measured with (any word any card's edge cuts), and brings the list down.
- **Old against new, every word of every page, every shipped build, five widths, before a start (10,945 frames each):** v1 moved only the words FP names, nothing at 1920; from v1 to v2 only CAR's column, its count of gears and EXHAUST's note moved. By my own rule v2 leaves three words across a card, LISTEN's, all meant.
- **Pictures:** CAR with eighteen gears before a start and running at 1100 ("EVERY 2ND OF 18"), running at 1440 (all eighteen); six before a start at 1280; EXHAUST's note; v1's VALVES and TUNE. Whole, over nothing. In neutral only: the live gear of a shortened list I have READ, not seen.
- **The 26 names, each meant:** 12,404 cuts of the nightly by the box that cuts: LISTEN's by the car's outline (11,673) or the drawn 6 by 7 m garage's wall (731), never by a real card; ENGINE's SPARK by a low box, about 130 by 18.
- **LISTEN's " POP", added after the names are fitted:** 2,341 looks, never past the plan (16 px to spare at 1100).
- **Broken by me:** v1 6, 2 caught; one more void (it changed nothing), and VALVES' mend taken back whole instead: red in three nightly parts, green by day. v2 9, 3 caught. One cannot show. **LOW: no case asks what the shortened list says:** which gears, the one it is in, the "2ND", the count under GEARBOX.
- **LOW, READ: the search for how many gears to skip has no end** in a card with room for two lines (under about 115 px high) and three gears or more. No window comes to it: a CAR window of its own at its smallest has nine. `step < n` closes it.
- **Older, MEASURED:** LOW, CAR in a window of its own 640 wide: "WHEELBASE 2430 mm" 6.8 px past its card; no text check looks at such windows.
  **MEDIUM: CAR's gearing chart is wrong for far more than the eighteen-speed FP found.** 208 of the 304 files that show two gears or more give every gear one road speed (the Roots V8: six gears, 225 km/h each). READ: `car.autoGearing` is on by default and the simulator then makes the ratios itself; the chart draws the file's, all 1. Its top speed is reckoned from the same.

## 33. CAR's chart draws the gears the simulator plays (verdict 22:52 UTC, 24 Dec)

**GO for `fp-gears-chart` `5b0226e4984992321744590884a30ccd2176e830ef9cc1e28393463a6b0e7d9c`**, over `fp-text-past-v2`. Applied as filed, no hunk moved. It closes section 32's MEDIUM on the chart and its three LOWs. Only the application's tree compiles `app/Offline.cpp`.

- **Run** (`34e0d09a`: section 32's stack and this): no warning in either tree, lint ok (749); the default tier 1,083 of 1,083, each once; window and probe cases 21 of 21; nightly 27 of 27 (listed by name before the run: the 20, the six `frame.text.over` parts, `ui.build.gearsnightly`); the `ui.` entries under `asan` 498 of 498, no report. Not run: macOS, Windows, a real window.
- **The gears, MEASURED: 1,500 random builds** (a shipped file, kind, box, model and "Gear it for the engine" at random, one to eight of 69 `car.` fields moved) against the state of the engine that plays them: 0 wrong, 0 without an answer. At Economy the same car on six builds.
- **The top speed's two loops, against a search by brute force:** 13 shipped builds the same within 0.1 %; 6,000 made-up curves and cars that end by the limiter: 30 off by more than 1 %, the worst 4.9 %, where a coarse curve ends far short of it. LOW: a curve that runs PAST the limiter is read to its last point under it and not at it (565 of 6,000 off, the worst 12 %, always low); none of the 13 has one; it could be met between an edit of the redline and the next curve. As before the patch.
- **The road, seven more builds driven by FP's case:** the tractor +4.0 %, `diesel-v8-truck` +2.9, the hot hatch +0.7, the V12 +1.7, the rally five +1.4, the flat six +1.7. So the last power held to the limiter stands, on the two whose curve ends 15 % short of it too (the comment says "some 5 %"). **`rotary-twin-13` +11.0 %, and not the chart's: its clutch slips for good.** After 199 s flat out in fifth: engine 7,946 rpm, the wheels' speed says 6,406; the engine makes 183 kW, the road takes 141. **MEDIUM, older, `sim/`'s:** READ, the clutch holds 1.35 times the engine's own estimate of its peak torque (`vehicle.fm:315`). FP's own runs and mine give the same speeds to 0.1 km/h.
- **What an edit costs, MEASURED:** the instance is asked on the UI thread, in the frame, not beside it: 3 to 8 ms a changed build at the median, 15 the worst of 720. So a drag of any field with CAR open holds each frame that long: inside a 60 Hz frame, not always inside a 120 Hz one. LOW. The chart is never behind the edit for it. Off the audio thread: READ, yes. On other pages nothing is asked.
- **Before an answer:** no gears, no speed, a line that says why. READ: an answer that is not sound would say "not ready yet" too; none of the 1,500 was.
- **MEDIUM, older, seen in a picture: "TOP SPEED 153 km/h (LIMITER)" covers part of another word at the small widths.** It stands on an opaque ground and runs past the limiter's line. All six of twelve builds held by their limiter, 1100 to 1140 wide: the top of the top gear's speed cut by 1.6 px, or on the V12 "LIMITER 8900 rpm" by 7 px, there to 1340. No text check sees it: none draws CAR with a predicted curve.
- **Pictures:** the V8 at 1440; the CVT and the eighteen-speed at 1100; the flat-plane V8 (its own ratios) at 1280; the tractor at 1920. Right, but for the label above.
- **Broken by me, 12; 2 caught by day** (the shift points, the gear beside the top speed). LOW, no case of the day: the page told when the simulator comes; a new program asked again; a program with the checks left alone; the belt's fan, its count of gears and its live gear; the reference car's drag and rolling (159 of 216 builds; READ right against `car.fm`; the V8's road case judges them once D's mend is in). The limiter's end is held by the nightly's truck (FP's). The search's end shows nothing in any window.

## 34. The road's case waits for a warm engine (verdict 23:09 UTC, 24 Dec)

**GO for `fp-gears-road` `554dac96a8c75cb312d0aa38411b6bfdc4b893b5438219959163978535681610`**, over `fp-gears-chart`. One test file; applied as filed. READ, no fault.

- **Run** (`2c8ecf86`): no warning, lint ok (749); `build.gearsnightly.road` green in 403 s (its entry's limit is 1,800 s), every figure FP's to 0.1 km/h: truck -2.9 %, CVT +3.3, flat-plane +2.8, automatic +1.9, bike +3.5; the V8 +16.4, driven and not judged. The rest of the tier not run again: no other case is touched.
- **Broken by me, 3, each as it should be:** the limiter's end taken out: red (the truck -7.5 %); the drag a tenth less: red three times (+6.4 to +7.2 %), the truck and the automatic not moved, as FP says; the guard of the platform taken as another's with half the drag: +28.7 % reported, passed. On macOS and Windows itself: not run.
- **To know:** a drive that never holds its speed in 600 s would be judged where it stands, without a word; none of the six comes near (329 s the longest).

## 35. CAR's chart asks off the frame's thread (verdict 23:34 UTC, 24 Dec)

**NO-GO as filed for `fp-gears-async` `75aab08d39c7dbc2cee9215d46dd0c1b89e7e3db87bd60aed12436b78b5aaee4`: one MEDIUM, a small mend; the rest of it is right.** The whole tier waits for the refile. Built (`c371dcfd`): no warning, lint ok (749), its five daily cases green.

- **MEDIUM, the patch's own, MEASURED with the real `tee-headless`: pictures taken with no window are wrong.** (a) `--workspace car --frames N --shot`: "NO GEARS YET" in 12 of 12 at 5 and 30 frames, and with `--frames 60 --dyno-wait 60`; on the version before (`2c8ecf86`) each has its gears. The page is first drawn at the shot, and the shot does not wait. (b) A script's edit of the final drive and a shot at the same time: the gears of the build before the edit (382 km/h in 7th, the new build's 308), and nothing says so. JUDGEMENT: no frame is held up there; `Answers::waited` is made for it. No case of the tier sees it.
- **In a window's time, MEASURED at 60 frames a second:** after one edit the chart is behind for 1 frame, 2 on the marine V12, with the predictor at work or not; first shown within 3 frames. A dragged frame: 1.8 to 2.6 ms at the median, 5.6 and 6.3 on two builds with the predictor at work; the worst 9.7. In those frames the last car stands beside the new fields and its top speed is reckoned of both: false for a frame or two, not to be read.
- **ThreadSanitizer, on the class:** `build.gears.late` and a stress of mine (150 services, 24 calls each, some let go in the middle of an ask): no report; a race planted in it: six. The compiled simulator itself is not seen by it. A current answer was never another build's. READ: who joins at the close: its destructor, after one ask at the most; it goes before the engine's program does.
- **The labels:** 3,500 looks at random powers and sizes over seven builds: nothing hidden, nothing across a card.
- **Broken by me, 10; 4 caught**, one of them by never ending; one void (it did not build). **LOW, no case:** the page drawn again when a late answer comes (without it the old gears stay on the screen); an answer of the program before drawn for the new one, which the head of `build.gears.late` says it fails under, and does not; the car kept over a change of program; a drag's answers shown on the way; how far under the limiter's words the label goes.
- **LOW, READ:** with CAR closed after a change of QUALITY the service keeps the old program in memory until CAR is opened again.

## 36. CAR's chart off the frame's thread, refiled (verdict 10:19 UTC, 30 Dec)

**GO for `fp-gears-async-v2` `d375a58a864ea4ca924d0ae7795fdfc023a774a078dba659b3f87544289f6ce4`**, in the place of section 35's `75aab08d…`, over `fp-gears-road`. It needs `b-quality-reason-v4` `9959adb7…` under it, and then applies as filed. READ whole against v1, no fault.

- **Section 35's MEDIUM is closed, MEASURED with the real `tee-headless`:** ten pictures of CAR at 1, 5, 30 and 60 frames, each with its gears; three scripts that edit the final drive and shoot at the same time: the chart is the one of half a second later, point for point.
- **Run** (`ad6548e6`): no warning in either tree, lint ok (751); window and probe cases 21 of 21; nightly 27 of 27; the `ui.` entries under `asan` 498 of 498, no report. **The default tier 1,083 of 1,084, each once; the one red `shell.app.cases.5`, `QualityBakeTest.cpp:183`, my stack's and not the patch's:** B's case waits for a bake after a change of QUALITY, and C's keys, there in their first filing (`706338cb…`), start none; C's refile (`00839d19…`) writes that case anew. On the round's own stack (`a5ceec77`: B's v4, C's refile, FP's six and `fp-car-rows-v2`) the case is green, 29 assertions. The whole tier on that stack comes with section 37. Not run: macOS, Windows, a real window.
- **ThreadSanitizer:** `build.gears.late`, `.redrawn`, `.program` and my stress (150 services, `follow` called at odd moments, some let go in the middle of an ask): no report; a race planted: six.
- **Broken by me, 10; 5 caught**, the two that v1 let through among them. Two show nothing. LOW, no case: a drag's answers shown on the way; how far under the limiter's words the label goes; the application's own call that lets a program go.
- LOW, FP's own note: a script's `shot` in a WINDOW may be a frame or two behind an edit.

## 37. CAR's rows and the one press (verdict 15:05 UTC, 30 Dec)

**GO for `fp-car-rows-v5` `b2488aa1918401ba25a4f628d2d4e06e792bbbeb6d465b2fed1853f392128c14`, over `fp-gears-async-v2`. It stays HELD for the owner, by the lead's word; this is the engineer's reading and not theirs.** Applied as filed on the landed round (`2ad8e81a`) with `fp-own-keys`, C's keys (`00839d19…`), `fp-preparing`, `fp-text-past-v2` and FP's three of CAR's chart; no hunk moved. READ whole, and against v4, no fault.

- **Run** (`4da843d2`, that stack): no warning in either tree, lint ok (760); the default tier 1,092 of 1,092, each once; window and probe cases 21 of 21; nightly 28 of 28; the `ui.` entries under `asan` 499 of 499, no report. Not run: macOS, Windows, a real window; nor C's and B's refilings of this afternoon under it (`37a1ee07`, `b68f920c`).
- **Broken by me, 17, each caught by a check's own line.** Seven of them passed v4 unseen (brakes, a wheel's inertia, the efficiency, half a gearbox kept, a hover of the build before, the law of grip, `current` always true): FP's new cases hold them all.
- **What v2 to v4 had, closed in v5, MEASURED:** the press gave a motorcycle another vehicle (v2, MEDIUM: `v8` 9.35 to 12.55 s to 100 km/h, `bike-i4-600` 17.5 to 33.4): it is refused, writes nothing, and says why. A search named the press on 281 of 440 builds that refuse it (v3): 0 of 440 now. A refusal's reason lay out of sight at 1100, and stood over a change of build (v3): the reason is in the button's place, and goes with the build's change. `Shift time` stood where no shift asks for it: hidden on Manual, Sequential and Eighteen-speed only.
- **1,200 random builds and 1,500 of the owner's kind (their own values in CAR):** no value of theirs written over where refused, no gear count changed. Of the 1,200, 55 trucks shift otherwise after the press, 6 % sooner to 100 km/h as a rule and 15 % at the most; the hover says so. One undo gives back every value.
- **The page:** nothing jumps when DRIVE, the gears, the gearbox or its automatic gearing change (0 px). A frame at rest 1.03 ms, dragged 1.84.
- **LOW, seen in a picture at 1100 px:** after the press and its undo the page stands at CAR's heading, so the head's words and the button come back just above what is in sight.
- **LOW, words:** `CarWorkspace.cpp` says the kit draws no button that cannot be pressed. It does (`Button::setEnabled`, `ui/kit/widgets/Basic.h:30`); the outline's own action is what cannot. **LOW, words:** `Outline.h:55` still gives a hover 240 characters; the bound is 480.
- For the owner to judge, and no fault: whether rows that go are better than rows that stand dimmed; whether a truck's 6 % is near enough to be called the same truck.

## 38. One long drag of Bore by day (verdict 15:48 UTC, 30 Dec)

**GO for `ie1-held-by-day` `ad5afd0a0c946004efb175d7471fe6ef9651df3ff2355b45427a2e4c7218b8ca`, over `b8aa4a4` alone.** Applied as filed, no hunk moved. READ whole, no fault: one test file; bounds and listener unchanged; the night's form plays what the landed case played, by the same function.

- **Its main claim holds, MEASURED:** with both mends of the tick lost the day's one drag is red, 4.49 of the bound; at 15 moments of the cycle red at each, 4.09 at the least (sample 3200), 4.73 at the most.
- **Day beside night, eight breaks of mine in the simulator, one verdict from both each time:**

| Broken | Day, the most of a bound | Night |
|---|---|---|
| Both mends lost, the ramp 0.08 s | red, tick 4.49 | red, 4.60 |
| The same, 0.3 s | red, tick 1.34 | red, 1.37 |
| The same, 0.6 s | green, tick 0.91 | green, 0.91 |
| The same, 1.0 s | green, tick 0.59 | green, 0.61 |
| The pipes at once | red, tick 126 | red, 126 |
| The pipes in steps of 1 mm | red, tick 14.3, thump 4.7 | red, 14.7 and 4.7 |
| Steps of 0.2 mm, the open end's mend lost | red, tick 27.9, thump 7.5 | red, 27.9 and 8.6 |
| The shape made at each write | green, tick 0.32 | green, 0.36 |

  The greens are the bound's own reach and older than this patch. The day hears nothing less than the night here.
- **What the day loses is as IE-1 says:** the worst thump (0.68 at 25 px, by day 0.58) and the worst loudness (0.51, by day 0.49).
- **Over N1's `n1-pipes-ramp-law` `40d9d7c8…`, which moves this very ramp:** both forms green, the tick 0.35, the day's thump 0.66.
- **Run** (`9f2d6b10`): no warning, lint ok (746); the default tier 1,089 of 1,089, each once; `ui.build.enginenightly` (the night's form in it, by name) and `ui.build.reverse` passed; the `ui.` entries under `asan` 497 of 497 and the night's form, no report. The application's tree not built: no file of it moves. Not run: macOS, Windows, a CI runner, so the time there is IE-1's estimate; here 11.3 s for 31.5, the machine busy.

## 39. The engine alone is not played where no hand plays (verdict 18:19 UTC, 30 Dec)

**GO for `iec-listen-idles` `50c99ff5ca94d51a57eff09b95ff55184f719ff828a1217176d9967e3c558182`, over `ie1-held-by-day` `ad5afd0a…`. One LOW.** Applied as filed, no hunk moved. READ whole, no fault: `tests/ui/build/Listen.h` alone.

- **No drag reads an engine alone from a moment not played** (the lead's question). READ: the engine alone is made in each moment's own turn, after the skip, and nothing carries it to another. MEASURED: the three nightly listens (22, 20 and 94 drags) and the night's 5 long drags print the same with the patch and without, to the last digit, but for the lines of wall time; the day's drag reads as the night's at its moment.
- **What goes with a skipped moment:** the checks of the engine alone there (that it is heard, that it has not stopped). No hand is judged there.
- **IE-1's break is still red with it on top:** both mends lost, the day 4.49 of the bound (0.023843 for 0.005315); over the cycle (`TEE_LISTEN_EVERY=400`) red at 15 moments of 15. The pipes in steps of 1 mm: red.
- **LOW, MEASURED: a listening case that plays no hand passes.** Three breaks of the harness that NO TEST FAILS: `playsHere` never true (0 drags, green in 0.0 s); "none plays" made "one does not play" (the night's drags 3 of 5, the valves' 12 of 20); the cycle made to keep `once` (1 drag of 3). An empty list of hands passed before too; the new `continue` can skip everything. IE-C has it: `iec-listen-due`, after this one, holds each hand's moments against those due. Not filed at this writing, not read.
- **Run** (`4d1600e7`): no warning, lint ok (746); the default tier 1,089 of 1,089, each once; `ui.build.enginenightly` and `ui.build.reverse` passed; the `ui.` entries under `asan` 497 of 497 and the night's form, no report. The application's tree not built: no file of it moves. Not run: macOS, Windows, a CI runner.

## 40. Two readings: a moved golden, and a count of shards (30 Dec)

**The golden `valves.lab`, moved by `iec-second-event` `62429f7ee7d17a2a7a2355c48d4a0a2a9038085069b6f791e2f666ccd23b1a58` and `-2` `379406796a6e8e257587fbc11ec7480d9563f0f69e5ecc2201d814738a984967`: GO for the golden; the two patches are not mine to judge.** Every primitive written out before and after:

- **What moves:** 44 letters more and nothing else, the line CANNOT START: SECOND EXHAUST EVENT AT THE FIRING TOP. Every other primitive is the same to the bit, its colour too (the fingerprint does not hash colours; I compared them apart).
- **Why:** the case has had the second event on, at its defaults, since its first commit. JUDGEMENT: it is the picture that golden should hold.
- **No other golden moves:** all 380 view cases ok with the two in, over `b8aa4a4` and `v-compression-brake-out`.

**`k-app-cases-shards` `7e4fa9d6…`: VER-S's verdict (GO), not mine.** A second hand on it: plain on `b8aa4a4`; the 21 cases there, listed by the entries' own arguments, fall in 8 shards, each once, none empty. Listed, not run.

## 41. The listener counts its drags (verdict 18:43 UTC, 30 Dec)

**GO for `iec-listen-due` `d1c01eef70686bc1237656444d0b99fd55a587dbc7ceda8273d52c9b0f32aa9c`, over `iec-listen-idles` `50c99ff5…`. No finding. It closes section 39's LOW.** Applied as filed, no hunk moved. READ whole, no fault: `tests/ui/build/Listen.h` alone; what is due comes from the lists, and `playsHere` is not asked.

- **Breaks, eight kinds, all red, MEASURED.** My three of section 39: `playsHere` never true (heard at none, due at 5520); "none plays" made "one does not play" (the night's form, and the valves' four hands); the cycle made to keep `once`. Five more: the hand at the last moment for the first (heard at 4960, due at 5520: a bare count would pass it); a drag counted twice; no hands; no moments; the hand played 5520 samples early, which the bounds catch, not the count.
- **Nothing else moves:** the three nightly listens and the night's form print the same as under section 39 but for wall times and the new line: 22 of 22, 20 of 20, 94 of 94 (30, 30, 34), 5 of 5.
- **IE-C's question, a list that goes back to a file (A, B, A):** READ: a hand played `once` would play twice and be red. JUDGEMENT: right so: it is louder than a drag nobody asked for, and no case has such a list.
- **Run** (`9ff9e7c1`): no warning, lint ok (746); the default tier's `ui.` entries 497 of 497, and the same 497 under `asan` with the night's form, no report. The rest of the tier not run again: section 39 has it at the patch below, and no other program includes the file. Not run: macOS, Windows, a CI runner.

## 42. The turbo engines, a second hand on N4's table (written 21:09 UTC, 30 Dec; no patch, no verdict)

**READ THIS FIRST (added 22:06 UTC, 30 Dec): NO SIZE IS TO BE CHOSEN FROM THE HOT VEE's FIGURES HERE.** The lead, on HEAT's and N2's finding (not measured by me): on the four twin-scroll archetypes, the hot vee among them, the second scroll gets no gas. So every size and spool figure of the hot vee below, and N4's, is of half a turbine: a true BEFORE column, no more. The lead has withdrawn the question of the size.

The lead's ask. **My own probe, not N4's; I had read N4's section 23 first.** MEASURED, Linux, Full quality, one run a figure unless a spread is given.

**The engine:** `reset(48000)`, the build applied, no seed, the warm start written once, the engine dyno. "Free": the heat left alone from there. "Held": coolant 368 K, oil 378, walls 455 written before every block. The exhaust's, intake's and intercooler's slow heat raised to its rest (`heatSettle`, three times from 10 s after the pedal); then held 160 s at least (260 for the free rows of `main` and of the bare 23), until two 20 s windows agree within 0.5 %. "fl.": the air runs back through the compressor 27 to 41 % of the time; where nothing is said, under 1 %.

**The trees:** `main` b8aa4a4 (`sim` 45adf5c7). The 23: P's list (`probes/p-window-push-order.txt`, with `g-rebuild-seeds`) by plain `git am`, every sum checked: `sim` 42261eba, `content` f5b5c6ac, `host` 68a26e1a. The 23 with the bake: `p-window-bake.HELD` eb0cdd04 over it, plain: `content` 76837b54. That the probe reads the tree's own `sim/`: a copy with one broken line does not compile.

### The hot vee's five sizes, settled, N m: free / held

| tree, size | 2000 | 2500 | 3000 | 6000 |
|---|---|---|---|---|
| `main` 1.0 | 516 / 525 fl. | 652 / 687 fl. | 695 (back 7 to 9 %) / 734 (4 %) | 638 / 664 |
| `main` 0.95 | 584 / 598 fl. | 655 / 690 fl. | 698 / 730 | 630 / 656 |
| `main` 0.9 | 583 / 597 fl. | 658 / 689 fl. | 686 / 719 | 620 / 646 |
| `main` 0.85 | 621 / 642 fl. | 661 (back 25 %) / 723 (none) | 683 / 714 | 610 / 635 |
| `main` 0.8 | 642 / 656 fl. | 687 / 714 | 674 / 705 | 598 / 622 |
| the 23, 1.0 | 530 / 525 fl. | 688 / 687 fl. | 739 / 738 | 664 / 664 |
| the 23, 0.95 | 603 / 598 fl. | 691 / 690 fl. | 732 / 731 | 655 / 656 |
| the 23, 0.9 | 599 / 595 fl. | 691 / 689 fl. | 724 / 723 | 645 / 646 |
| the 23, 0.85 | 647 / 641 fl. | 725 / 724 | 715 / 714 | 634 / 635 |
| the 23, 0.8 | 658 / 656 fl. | 716 / 714 | 706 / 704 | 622 / 622 |
| **with the bake, 1.0** | **531 / 525 fl.** | **679 / 678 fl.** | **726 / 725** | **658 / 659** |
| **with the bake, 0.95** | **603 / 599 fl.** | **679 / 677 fl.** | **719 / 719** | **649 / 650** |
| **with the bake, 0.9** | **599 / 596 fl.** | **677 / 675 fl.** | **712 / 712** | **639 / 640** |
| **with the bake, 0.85** | **635 / 633 fl.** | **711 / 711** | **704 / 704** | **629 / 630** |
| **with the bake, 0.8** | **631 / 628 fl.** | **702 / 701** | **696 / 695** | **617 / 618** |

- **Beside N4's:** on `main`, free, no row more than 0.9 % apart; on the 23 with the bake, my free rows, 1.0 % at the most (0.95 at 2000: 603 for 597), the rest within 0.8.
- **Chance:** four moments on each of eleven rows, free: 0.8 % at the most (the boxer with the bake, 343 to 345; the hot vee at 2000, 529 to 531).
- **The coolant:** on `main` it stands at the program's ceiling, 420 K, on every hot vee row at 3000 and 6000 (at 6000 by 8 s). On the 23: 365 to 370 K everywhere. **`heat-coolant` does what it says.**
- **The flutter at 3000 goes with the 23, not with the bake.** The six at 1800: 562 free, 560 held, none back, bare and baked alike (VER-S: `s1-cam-events` alone does it).
- **The bake takes 1 to 2 % from 2500 up, and 4 % from 0.8 at 2000.**
- **Every size but 1.0 plays 1.0's baked tables** (READ: the simulator does not look at their key). The chosen size is to be baked and read once more.

### The dyno's screen and the engine as driven, N m

| the 23 with the bake | free | held | `runDyno` | the predictor |
|---|---|---|---|---|
| boxer 3000 | 343 | 340 | **335** | **293** |
| five 3000 | 434 | 434 | 434 | **364** |
| six 2600 | 565 | 564 | 564 | 561 |
| hot vee 2000 | 531 | 525 | **519** | **483** |
| hot vee 2500 | 679 | 678 | 677 | 674 |
| hot vee 3000 | 726 | 725 | 725 | 726 |
| hot vee 6000 | 658 | 659 | 657 | 658 |

- **"The screen is the engine as driven, within 0.4 %" holds away from the boost's threshold, not on it.** There `runDyno` reads 2 to 3 % low. My held probe does not, so it is not the held heat. JUDGEMENT: it stops while the boost still climbs (it held those two 16 to 20 s).
- **The predictor is 9 to 16 % low there,** marked "not settled". On its own grid (the 23 bare) the five at 2900 reads 276 for 437; at 2520 252 for 236. Known (`n2-the-gate.md`), and the same on `main`. I asked it here at three speeds of my own.
- **On `main` the screen was 5 to 12 % over the free engine:** boxer 336 for 301, five 433 for 413, six 558 for 528.

### What a person feels: the pull (the 23 with the bake, free)

Floored from a settled cruise at 1500 rpm, in the car, its automatic set to Manual so that it does not kick down. N m passing each speed; seconds from 1500 to 4000 rpm.

| gear, size | 2000 | 2500 | 3000 | 3500 | s |
|---|---|---|---|---|---|
| 6th, 1.0 | 403 | 511 | 695 | 703 | 14.6 |
| 6th, 0.85 | 429 | 606 | 683 | 685 | 13.9 |
| 6th, 0.8 | 444 | 632 | 671 | 677 | 13.9 |
| 8th, 1.0 | 429 | 617 | 713 | 707 | 47.2 |
| 8th, 0.85 | 482 | 659 | 690 | 686 | 45.3 |
| 8th, 0.8 | 524 | 680 | 682 | 681 | 44.9 |

The pedal's fall at a held speed, from an 80 N m cruise (the header's wall 570 K at 2000, 607 at 2500). In brackets: the slow heat kept at its rest, once a second.

| speed, size | N m at 2, 5, 10, 30, 60 s | settled | s to 90 % of the settled boost | s to 90 % of the settled torque |
|---|---|---|---|---|
| 2000, 1.0 | 404, 450, 468, 483, 496 | 530 | **115** (7.9) | **18** (4.5) |
| 2000, 0.85 | 434, 556, 607, 608, 622 | 635 | 56 (4.9) | 5.4 (3.7) |
| 2000, 0.8 | 451, 618, 623, 626, 629 | 630 | 7.2 (3.6) | 3.9 (3.0) |
| 2500, 1.0 | 483, 673, 672, 674, 679 | 679 | 3.8 (3.1) | 3.4 (2.8) |
| 2500, 0.85 | 582, 691, 709, 709, 710 | 712 | 2.1 (2.0) | 2.3 (2.2) |
| 2500, 0.8 | 634, 700, 699, 698, 700 | 702 | 1.8 (1.7) | 2.0 (1.9) |

- **Near the threshold the settled row is what the engine makes after minutes, and a pull never sees it.** The boxer in sixth passes 3262 rpm at 284 N m on the bare 23; held at 3280 it makes 399.
- **At 2000 the wait is mostly slow heat** (exhaust, intake and intercooler, not told apart), above it hardly.
- JUDGEMENT: a real engine of this kind has its full torque at 2000 in some 1.5 to 3 s, and does not wait for its manifolds to warm. At 2500 ours is near that at every size; at 2000 only 0.8 comes near.
- **On the road the header's wall is 350 K (77 C) at the 62 km/h cruise, 392 at 97.** READ: `heat2.fm` cools the headers by the road's wind as it does the tailpipe. JUDGEMENT: far too cold, above all inside a vee. For the exhaust's owner; what mending it gives is not measured.
- **The coolant on the road:** on `main` the boxer floored in sixth from 97 km/h stands at 420 K by 26 s; on the bare 23 at 370 at the most over 60 s, its torque from 24 s on the held drive's.

Not run: macOS, Windows, Economy, other seeds, the smaller sizes on tables of their own.

## 43. The idle gate's verdict, said: v3 (verdict 22:04 UTC, 30 Dec)

**GO for `fp-cam-refused-v3` `e48cdd0d0173968efd62a669d657756da37cd46d9a4f4143f2ee86a484680659`, its `ui/` and `tests/ui`, in place of v2 `4c8c4095…`. It lands with `c-idle-gate-v4` `980bac95…`, and only in a window with a bake after it.** The assistant's half is A's (GO).

- **Applied** plain, no hunk moved, over `b8aa4a4`, 22 files of the next round and the gate's five commits. The trees are those A named: `ui` d195c25a, `tests` f16737da here for A's a2fab71c (not the same list of test patches under it; not looked into), `assistant` 7af496d9.
- **READ against v2, no fault.** In `ui/` one thing changed: news is a verdict's own figures, no longer the words in view. The rest is cases, and C's new key in them.
- **Section 30's two LOWs are closed, MEASURED by a real bake** (the economy four asked for 200 rpm, refused at 350): switched on, off, on, off by a person: nothing said, TUNE right each time. Its idle put right: "The cam's map is in use again"; wrong again: said again, with that verdict's figures. Another build opened, then the first: no news, TUNE's state right.
- **Broken by me, 15: 11 caught**, "over every map" among them, which v2's cases let by. NO TEST FAILS for four, each followed to its line:
  - LOW: `camUnchecked()` without its map: "not checked for idle" would stand over the knock limit's table too.
  - LOW: `camUnchecked()` without its switch: the same words over a formula in use.
  - The note not drawn again when only the refusal changes: FP's page says so.
  - "In use again" without its two guards (`camNewsForms`): I made no state that needs them.
- **Run** (`9ee81c4d`): no warning in either tree, lint ok (764); **the default tier 1,104 of 1,105, each once; the one red `host.sim.bakes`**, five cases, all at `EngineTest.cpp:1558`: the shipped tables stale under the gate, by design until a bake. **What those five go on to test has not run here.** Nightlies 15 of 15 (`camgate.pictures`, `tunenightly`, `reverse`, the frame's and the bake's); window cases 19 of 19; the `ui.` entries under `asan` 502 of 502, no report. Three pictures looked at: whole, over nothing. Not run: macOS, Windows, the other `ui.` nightlies.
- **A fault of mine:** a script of mine built the test program while the first nightlies ran on it. Those are void and not counted; the 15 are of a clean build after.

**The five `host.sim.bakes` cases, looked at on the tables' window's tree with P's held bake** (`sim` 42261eba, `content` 76837b54, 30 Dec, before 22:06 UTC): 21 of 26 cases pass; the five stop at `EngineTest.cpp:1606`, `knockLimitCurrent` false. By design: a table's key hashes the simulator's source, and that bake was made on another `sim`. They can be green only on the final tree with its own bake: still owed.

## 44. The four twin-scroll petrols, a second hand on N4's section 27 (written 23:17 UTC, 30 Dec; no patch, no verdict)

**No torque of mine is 3 % from N4's.** MEASURED, Linux, Full quality, one run a cell, by my own probes of section 42; I had N4's figures before I ran. Matched: N4's four files (`data/n4-matches/`) on the 23 with N2's five by plain `git am`, `sim` 3ad8c481 as N4's. As it stands: the 23 with P's held bake (42261eba, `content` 76837b54), the archetypes' own files.

**Settled,** N m free / held (N4's), and the share of the time the air runs back:

| engine, rpm | as it stands | matched |
|---|---|---|
| hot vee 2000 | 531 / 525 (528 / 523), 36 % | 468 / 467 (468 / 466), 36 % |
| hot vee 3000 | 726 / 725 (726 / 725), none | 733 / 732 (733 / 732), none |
| six 1800 | 562 / 561 (562 / 560), none | 400 / 398 (400 / 398), none |
| six 2500 | 569 / 569 (570 / 569), none | 584 / 583 (583 / 582), none |
| flat-plane 2310 | 425 / 422 (425 / 422), none | 603 / 599 (600 / 596), none |
| flat-plane 3000 | 688 / 686 (688 / 687), 36 % | 803 / 802 (802 / 802), none |
| four 1500 | 226 / 224 (228 / 227), none | **244 / 243 (250 / 248)**, none |
| four 2000 | 391 / 390 (391 / 390), none | 375 / 375 (375 / 374), none |

The widest is the matched four at 1500, 2.4 %: it stands on its threshold (32.6 kPa for N4's 35). Mine was held twice as long; which of the two is nearer its rest I have not looked at.

**The pull in sixth,** driven as N4's README has it (two differences: I brake down to 1500 rpm before the 60 s; my pedal's loop there is my own), N m passing each speed (N4's):

| | 2000 | 2500 | 3000 | 3500 | 4000 | s to 4000 |
|---|---|---|---|---|---|---|
| hot vee, as it stands | 410 (410) | 525 (523) | 710 (714) | 701 (708) | 692 (695) | 14.6 (14.6) |
| hot vee, matched | 425 (424) | 473 (471) | 593 (594) | 707 (705) | 701 (701) | 15.1 (15.1) |
| six, as it stands | 421 (433) | 565 (561) | 546 (547) | 514 (516) | 504 (506) | 19.6 (19.4) |
| six, matched | 387 (386) | 474 (477) | 574 (573) | 563 (561) | 540 (540) | 19.7 (19.7) |
| flat-plane, as it stands | 317 (318) | 377 (375) | 509 (503) | 692 (674) | 711 (717) | 9.5 (9.5) |
| flat-plane, matched | 437 (437) | 478 (480) | 533 (533) | 689 (692) | 774 (772) | 7.7 (7.7) |
| four, as it stands | 272 (271) | 391 (391) | 364 (367) | 353 (352) | 359 (359) | 36.5 (36.6) |
| four, matched | 299 (300) | 362 (361) | 335 (338) | 344 (343) | 348 (349) | 38.1 (38.0) |

**The turbine's gauges: here we differ, and it is the way of reading.** The first turbo's telemetry, its mean over 20 s:

| | inlet K | inlet kPa | over the charge pipe's |
|---|---|---|---|
| hot vee 3000, as it stands | 771 (763) | 151 (153) | 0.67 (0.68) |
| hot vee 3000, matched | 1265 (1253) | **210 (226)** | **0.94 (1.01)** |
| six 2500, matched | 1088 (1084) | **194 (176)** | **0.95 (0.86)** |
| flat-plane 3000, matched | 1282 (1284) | **203 (188)** | **0.87 (0.80)** |

READ, N4's `wip-n4-stand4`: the gauges are printed from one block at the run's end. The pressure before a turbine beats with the exhaust's pulses, so one block is a moment of the beat; that fits differences to either side. On the matched vee I read both houses of the first turbo: 210 and 209 kPa, so it is not which house. **A table should have the means.**
- What the table says of them stands: the inlet some 400 to 500 K hotter, and its pressure near the charge pipe's where today's is two thirds of it.

Not run: the "fed, not matched" column, the pedal's step, 6000 rpm and the other speeds, other moments.

## 45. The turbo builds' pipes before the turbine: a second hand on HEAT's lengths (written 23:39 UTC, 30 Dec; no patch, no verdict)

**In plain words. HEAT is right that they are far too long, and it is worse than HEAT says: `primLen` is only half of the way.** After it the model has a second pipe, 0.38 m by default, that no build sets. A row of four has some 0.2 m from valve to turbine in life; ours has 0.75 to 0.84, and 0.55 with `primLen` at 0.17. **With both pipes near the real figure the six has 90 % of its boost in 3.6 s, the four in 6.4, the hot vee at 2000 in 11** (today 45, 50 and 115).

### What the model has (READ, `sim` 42261eba)

- **Two pipes in series:** each port's primary (`exhaust.primLen`; 0: the layout's, times 0.61 at `headers` 0), then the collector's own (`exhaust.colLen`; **0: 0.38 m on any engine but a bike**); the turbine's housing is at the END of the second (`slots.fm`: `kColUp = branch(jHouse, XD_COLL)`). Both carry waves, and both have walls that take heat (`sections()`).
- **So nothing is lost when `primLen` is cut: the second pipe stays, whole.** None of the thirteen builds sets `colLen`.
- **The port in the head has heat and no length:** `portLoss()` cools the gas over 1.6 port diameters, but the primary begins at the valve. A length measured from the head's face lacks the port's 60 to 100 mm.
- `primLen` and `colLen` are arrays, one value a port, one a collector: a trial must set them all.

### The geometry, valve's seat to the housing's inlet, the mean over the cylinders

**Written down before I opened HEAT's section 4.** NO MEASURED OR DRAWN MANIFOLD FOUND, for any of the thirteen, in some ten searches. So every length is DERIVED BY RULE: the port 0.75 to 1.2 bores; along the head the mean distance to a turbo at the row's middle (one spacing for four, two thirds for three, 1.2 for five, 1.5 for six); 40 to 110 mm out and round the bend (20 to 60 where the manifold is cast in the head). The allowances are JUDGEMENT.

| build | today: primary + second pipe, m | the real way, whole: range (middle) | spacing, mm; the kind |
|---|---|---|---|
| hot vee V8 | 0.46 + 0.38 = **0.84** | 0.17 to 0.30 (0.23) | 90, PUBLISHED (M177/M178, Wikipedia); in the valley |
| twin-turbo six | 0.34 + 0.38 = **0.72** | 0.14 to 0.27 (0.20) | 91, recalled (a forum has it for the S54); two of three |
| turbo four | 0.37 + 0.38 = **0.75** | 0.15 to 0.25 (0.19) | 88, PUBLISHED (EA888, Wikipedia); cast in the head |
| flat-plane 3.9 | 0.43 + 0.38 = **0.81** | **0.35 to 0.60**, judgement | tubular, of equal length, below |
| boxer four | 0.28 and 0.48 + 0.38 = **0.66, 0.86** | **0.6 to 1.1**, judgement | the crossing pipe and the up-pipe: long in life too |
| inline five | 0.40 + 0.38 = **0.78** | 0.19 to 0.32 (0.25) | 88, recalled; a log |
| kei three | 0.34 + 0.38 = **0.72** | 0.12 to 0.22 (0.17) | 75, by rule from its bore |
| three 1.0 | 0.34 + 0.38 = **0.72** | 0.11 to 0.20 (0.15) | 80, by rule; cast in the head |
| V6 pickup | 0.34 + 0.38 = **0.72** | 0.16 to 0.28 (0.21) | 106, recalled |
| rotary | 0.45 + 0.38 = **0.83** | 0.15 to 0.35, judgement | two ports, a short cast manifold |
| diesel 2.0 | 0.37 + 0.38 = **0.75** | 0.16 to 0.29 (0.22) | 88, recalled |
| pickup 6.7 | 0.34 + 0.38 = **0.72** | 0.26 to 0.43 (0.34) | 120, recalled |
| tractor 15 | 0.34 + 0.38 = **0.72** | 0.35 to 0.56 (0.45) | 165, by rule from its bore |

- **The flat-plane's class IS tuned:** equal-length manifolds of several welded cast steel pieces (Wikipedia, Ferrari F154); "longer, equal-length" headers (dealers' and press pages on the 488). No length given anywhere I found. At the least 0.30 m: equal pipes are as long as the farthest cylinder's. Today's 0.81 is over my range too, but far less so.
- **Beside HEAT's section 4:** its 0.14 to 0.17 m for a row of four and mine agree on the rule (one spacing) and on what comes after the head's face. **We differ by a third in the whole, for one reason: it leaves the port out.** 0.08 m of port on its figure gives mine. It does not name the second pipe.
- The hot vees, by a maker's own words, are built to shorten this way (HEAT's citation, BMW N63). I add no better source.

### The measure: the pedal's fall from an 80 N m cruise, held speed

MEASURED, Linux, my own probe, the 23 with P's held bake (`content` 76837b54), turbines half-fed as shipped, heat free, one run each. N m at 3 / 5 / 10 s, then the seconds to 90 % of the settled boost. HEAT's in brackets.

| build, rpm | as it stands | `primLen` 0.17 | `colLen` 0.05 alone | both |
|---|---|---|---|---|
| whole way, six / four / vee | 0.72 / 0.75 / 0.84 m | 0.55 | 0.39 / 0.42 / 0.51 | **0.22** |
| six, 1800 | 425 / 460 / 465, 45 (438 / 463 / 462, 45) | 474 / 518 / 532, **18** (474 / 544 / 567, **5.2**) | 463 / 501 / 508, 60 | **514 / 563 / 563, 3.6** |
| four, 1800 | 262 / 277 / 286, 50 (263 / 275 / 280, 59) | 281 / 317 / 385, 7.9 (281 / 307 / 383, 8.7) | 273 / 293 / 327, 17 | **286 / 331 / 382, 6.4** |
| vee, 2000 | 427 / 450 / 468, 115 (432 / 450 / 456, 86) | 455 / 496 / 531, 31 (460 / 502 / 531, 29) | 432 / 467 / 483, 86 | **463 / 507 / 537, 11** |
| flat-plane, 2500 | 409 / 449 / 500, 16 | 402 / 447 / 506, 9.8 | 405 / 444 / 487, 18 | not run |

- **HEAT's three rows come out again** within 3 % of torque on the four and the vee. **On the six not:** 5 and 6 % lower at 5 and 10 s, and 18 s for 5.2. On HEAT's content (no bake) the same: 477 / 520 / 534, 17 s. I have not found why.
- **The six at 1800 stands between two states:** as it stands it settles at 500 N m and 69 kPa after the cruise, at 562 and 100 floored from the start (section 42). `primLen` typed at 0.34, about the layout's own 0.337, already sends it to the second, in 87 s. **So its seconds are no measure of a length;** its torque at 5 s is a better one.
- **The flat-plane gains nothing from either:** settled 576 as it stands, 523 with the short primary, 548 with the short second pipe. As HEAT says: leave its headers.
- The colder question, how much of this is heat and how much the waves, I did not take apart.

### What I would put to the lead

1. **Set the two together,** so that their sum is the real way; `primLen` alone cannot reach it. For the vee, the six and the four 0.17 + 0.05 is the middle of my range. JUDGEMENT.
2. The default of 0.38 m is a road car's pipe from the merge to a flange; before a turbine it means nothing real. Content can state `colLen` on the eleven logs; no line of the simulator need move.
3. **The match is to be made after, not before:** it chose housings against a pipe over three times too long.
4. A measured manifold would replace all of this: one casting on a bench and a piece of wire.

Not run: N2's feed, the match, the road, the sound (the pulses come closer together), the other nine builds.

Sources read, as a search's extracts, the pages not opened: en.wikipedia.org/wiki/Mercedes-Benz_M176/M177/M178_engine (90 mm); en.wikipedia.org/wiki/List_of_Volkswagen_Group_petrol_engines (EA888, 88 mm); en.wikipedia.org/wiki/Ferrari_F154_engine and autozine.org/Archive/Ferrari/new/488.html (equal length, long); grassrootsmotorsports.com, "DOHC bore center list 91mm" (BMW S54).

### The three lengths agreed with HEAT (23:43 UTC, 30 Dec)

HEAT had found the second pipe by itself (`heat-headers.md` section 5) and now counts the port. **Its proposal, whole = `primLen` + `colLen`: the vee 0.26 = 0.20 + 0.06; the six 0.23 = 0.17 + 0.06; the four 0.20 = 0.14 + 0.06. I AGREE to all three:** inside my ranges and at most 0.03 m over my middles; and the split is right: the log is the collector, so what is left of `colLen` is the housing's neck. That is an agreement of two rules, not a measurement.

MEASURED, by my own probe as above, one run each; N m at 3 / 5 / 10 s, s to 90 % of the settled boost:

| | today | agreed | settled, N m, today / agreed |
|---|---|---|---|
| vee, 2000 | 427 / 450 / 468, 115 | 460 / 501 / 533, **15** | 530 / 556 |
| six, 1800 | 425 / 460 / 465, 45 | 513 / 564 / 563, **3.6** | 499 / 563 |
| four, 1800 | 262 / 277 / 286, 50 | 286 / 332 / 380, **6.3** | 387 / 380 |

- **The vee's seconds overstate its wait:** it has 90 % of its settled TORQUE in 5.0 s, for 18 today.
- To watch at the bake, HEAT's figure and not mine: the four loses 8 to 12 % at 3000 rpm on the old tables, by knock.

### HEAT's other eight, and the boxer (00:05 UTC, 31 Dec; `heat-headers.md` section 7)

Laid against the table above, which I wrote before I had seen any of HEAT's. **Seven yes, one no.** Geometry alone: nothing of it run by me, and two rules agreeing is no measurement. For the diesels the yes says nothing of their loop.

| build | HEAT's whole, m | my range (middle), m | |
|---|---|---|---|
| 2.0 diesel | 0.20 + 0.06 = 0.26 | 0.16 to 0.29 (0.22) | yes |
| pickup 6.7 | 0.32 + 0.06 = 0.38 | 0.26 to 0.43 (0.34) | yes |
| tractor 15 | 0.42 + 0.07 = 0.49 | 0.35 to 0.56 (0.45) | yes |
| V6 pickup | 0.185 + 0.06 = 0.245 | 0.16 to 0.28 (0.21) | yes |
| inline five | 0.22 + 0.06 = 0.28 | 0.19 to 0.32 (0.25) | yes |
| kei three | 0.14 + 0.06 = 0.20 | 0.12 to 0.22 (0.17) | yes |
| rotary | 0.17 + 0.06 = 0.23 | 0.15 to 0.35 (0.25) | yes; mine is a guess of the class, no rule |
| **three 1.0** | 0.155 + 0.06 = 0.215 | 0.11 to 0.20 (0.15) | **NO: 0.10 + 0.06 = 0.16** |

- **The three:** an engine of this kind has its manifold cast in the head (recalled of both makers' 1.0, no source opened), like the turbo four's. HEAT took the run out from the head's face, and part of the port, off the four and not off the three. By its own rule for the four (0.14 less one spacing of 0.09) the three is 0.05 + 0.053, 0.10. It is over a quarter off my middle for that alone.
- **HEAT's lean to the long side on every row of cylinders,** by 0.03 to 0.04 m: its port and run out are my upper middle. Of no weight: section 45's runs hardly feel it.

**The boxer: LEAVE IT, yes.**
- **It is not 0.66 m but 0.66 and 0.86:** the flat four's second bank has 1.75 times the length (`layouts.fm` `hdrBank1`, `slots.fm` `shape()`), so primaries of 0.28 and 0.48 m, spread further by the build's `primSpread` of 0.25; then the 0.38.
- **Its real manifold is unequal** (published of the EJ257). The turbo of that engine stands high at the back on one side, not low at the front: low at the front is the later FA20's. RECALLED, both; two searches gave no page that says where. The far bank's gas crosses under the engine, the two meet, and one up-pipe climbs to the turbo.
- **So here the second pipe IS a real part, the up-pipe,** and 0.38 m is a fair length for one. The whole by judgement 0.6 to 1.1 m; no length published that I could find. Today's stands within it. What may be short is the difference between the banks: 0.2 m, where the crossing pipe is more by the look of it. A question for the burble, not for the boost.
- READ, small: the walls' heat takes one length for all the primaries and leaves the 1.75 out (`sections()`), so the long bank's extra pipe loses no more heat than the short one's.

## 46. A clutch that holds its engine, on the tables' window (verdict 00:32 UTC, 31 Dec)

**GO WITH, for `d-clutch-hold` `ad473481921033ed…`: the law is right and wanted here; THE FILE MUST BE REFILED, for in the lead's order it does not apply.** Three LOWs in its cases, one worth a line.

- **It does not go on.** Over the 23 and `g-rebuild-seeds` alone: plain. After `h2-idle-nights` `1dad8e6e…` and `h2-idle-cold-start` `701f00ce…` (`sim` c28f1300): `git am` stops at `sim/engine.fm:578`; both write the first lines of `configure()`. The two touch nothing in common, so either order does the same. All below is on a merge of MY OWN, both kept (`sim` d5a264f6): not a thing to land; the refile's sum is to be compared with it.
- **The law is what VER2 passed:** the patch-id of its `sim/` part is the same in 5a973761 and ad473481 (8e684dfa0304); between them only tests moved. READ, no fault: the mean is by angle over the engine's own cycle; the capacity is never under 1.35 times the last whole cycle's mean; a hand-set clutch and the lock-up are as they were.

**1. The fault.** MEASURED, my own probe, floored from a settled 1500 rpm, 60 s, heat free, P's held tables; the most slip, rad/s, and where it is over 5:

| | `main` | the window without it | with it |
|---|---|---|---|
| the six, own box (dual clutch), seventh | 5.9, 2386 to 2519 rpm | **20.6, 2344 to 2853, 3.4 s** | 0.0 |
| the six, box Manual, seventh | 11.1, 2386 to 2562 | **21.0, 2340 to 2843, 3.7 s** | 0.0 |
| the six, own box, sixth, three moments | not run | 6.9, 8.2, 14.2 | 0.0 each |
| "Try first", own box, sixth | 7.7, 2293 to 2802 | 8.0, 2259 to 2829, 1.7 s; two more moments 7.9, 8.0 | 2.4 |
| "Try first", box Manual, sixth | 7.9 | 8.2 | 2.6 |
| the rotary, box as shipped, fifth | not run | **530, still growing when the run ended at 7365 rpm** | 1.0 |

  The clutch over the most torque: the six 0.96 to 0.97 without, 1.33 to 1.35 with; "Try first" 0.98 and 1.31 to 1.32; the rotary 0.67 and 1.38. **D's finding stands: both slip in every pull I made. It is smaller by my hand:** D has 45 rad/s on the six and 17 on "Try first"; I make 575 N m at the most for D's 594, and 409 for 425. The way the cruise before it was settled differs; I have not taken it apart. The box is not the cause: own and Manual read alike.

**2. The breaks.** The five day cases and the four night ones green unbroken. Nine breaks:
- Caught by day: never learned; learned from the 16-sample pulse; learned three times too large (a spike); never forgotten when the engine is remade. By night: never fading.
- **NO TEST FAILS, each followed to its line:**
  - LOW, worth a case: **a hand-set clutch ignored** (`dryCap()` without `car.clutchTorque`). The line is right as filed, but the field is a person's, and the unblown rotary ships with 350 N m in it.
  - LOW: the estimate halved: a cold clutch before its first cycle.
  - LOW: the torque seen not put back at a reset of the car.
  - Fading in 6 s for 60: harmless by the law's own floor, the last whole cycle's mean.
- **A spike in life:** the capacity takes the single strongest cycle. In my launches, drops and pulls it never came to more than 1.38 times the engine's most torque: no cycle stood out.

**3. What a person will feel: next to nothing, but in the pull.** Without / with it on the window:

| | 0 to 100 km/h | the clutch slips in first |
|---|---|---|
| "Try first", launched floored from idle | 7.38 / 7.38 s | 1.09 / 1.09 s |
| "Try first", dropped at 4000 rpm | 7.09 / 7.09 | 0.09 / 0.09 |
| the roadster (unblown, manual), launched | 8.79 / 8.66 | 1.16 / 1.14 |
| the roadster, dropped at 4000 | 8.08 / 7.88 | **0.68 / 0.27** |
| the six, launched; dropped | 6.94 / 6.93; 7.85 / 7.86 | 0.78 / 0.78; 0.05 / 0.05 |

  Dropped in third at 40 to 44 km/h with the engine at 5000: "Try first" slips 0.40 s, the six 0.45, the same with and without; **the roadster 1.07 s for 2.70.** So it still slips when it should. An unblown engine's clutch bites harder than today's (the roadster's estimate is 141 N m, and it makes 181 in its best cycle): the one thing a person who knows that car may notice.

**4. The automatics' lock-up does not slip on this window.** In its own box, floored: the box kicks down, and the lock-up carries 591 N m of its 648 on the V6 pickup (most slip 0.4 rad/s), 703 of 808 on the hot vee (0.0), 1071 of 1463 on the pickup diesel (0.0). The worst I could make is a pedal just short of the kickdown, 0.89, from 100 km/h in seventh: the V6 pickup 634 of 648, **2.5 rad/s for a moment; `main` has 2.8 there.** No work for this window; it wants its line before the turbo window.

- **Run** (`76477d31`, my merge): the `vehicle.` entries of the default tier 41 of 41; `vehicle.clutch.nightly` passed. No whole tier: the last gate's. One run a figure but where three moments are given. Not run: macOS, Windows, other seeds.

### The refile: `d-clutch-hold-v2` (verdict 00:58 UTC, 31 Dec)

**GO for `d-clutch-hold-v2` `b7f4e33a867fd635d1d5913630158c21224c74d16a23b7ba351068f764d1add1`, in the place of `ad473481…`.**

- **Applied** plain over the 23, `g-rebuild-seeds`, `h2-idle-nights`, `h2-idle-cold-start`: `sim` 4426ef63, `tests` 29c0639f, as D says.
- **READ against my merge (d5a264f6), all of it:** in `sim/` one line stands elsewhere, `forgetTorque()` after H2's three lines of `configure()` and not before; the two write nothing in common, so all of this section's figures are this file's too. In `tests/` one case more, for the LOW above.
- **The case holds it, MEASURED:** the unblown rotary flat out in first, 350.0 N m; with the field ignored, red (`ClutchHoldTest.cpp:328`). `vehicle.clutch` green, 6 cases.
- LOW, words: the commit says every break is red by day; my "never fading" is red by night only.
- **After it, `g-tail-one-moment`, `n1-click-day-night` and `d-neutral-timeout-v2` `1b6b5dc5…`** go on plain: `sim` 4426ef63, `tests` 34d35e34. Of the last I read the entries alone, not the case: the vehicle program's cases, listed by the entries' own arguments, are each in one entry, none lost, none twice.
- Not run again: the whole tier (the last gate's), the nightlies.

## 47. N4's petrols' page, a second hand on its key rows (written 01:47 UTC, 31 Dec; no patch, no verdict)

**No torque of mine is more than 3 % from N4's section 32, and most are within 1 %. The flutter agrees held, but for one word: the V6's and the six's second state is a matter of CHANCE, not of coming from above.** MEASURED, Linux, Full quality, my own probes, N4's figures known to me before. Its builds as filed (`data/n4-lengths/`) on `sim` 3ad8c481; today: the 23 with P's held bake (`sim` 42261eba). One run a cell but where a count is given.

**The pull in sixth,** floored from 1500 rpm, box Manual, `car.clutchTorque` 5000 on all: N m (N4's), then the change against today by my own two columns:

| | 2000 | 2500 | 3000 | 3500 | 4000 | s to 4000 |
|---|---|---|---|---|---|---|
| vee today | 410 (410) | 525 (520) | 706 (712) | 703 (706) | 691 (695) | 14.6 (14.6) |
| vee 0.80, two pulls | 460 (460) **+12 %** | 691 (690) **+32** | 720 (720) +2 | 714 (713) +2 | 701 (701) +1 | 13.1, 13.2 (13.2) |
| vee 0.75 | 490 (488) **+20** | 708 (700) **+35** | 714 (712) +1 | 702 (703) 0 | 689 (688) 0 | 12.9 (12.9) |
| six today, three pulls | 434 (427) | 563 (565) | 545 (546) | 514 (516) | 502 (504) | 19.5 (19.5) |
| six at A/R 0.45, three | 449 (449) **+4** | 583 (582) +4 | 578 (577) +6 | 574 (574) +12 | 565 (565) +12 | 17.7 (17.7) |
| six on its shipped housing, three | 434 0 | 584 +4 | 576 +6 | 574 +12 | 560 +12 | 18.1 |
| four today | 270 (271) | 390 (390) | 364 (363) | 351 (352) | 360 (359) | 36.7 (36.6) |
| four at A/R 0.50 | 288 (288) **+7** | 393 (392) +1 | 369 (370) +1 | 346 (346) -1 | 352 (354) -2 | 36.7 (36.7) |
| V6 today | 411 (411) | 492 (493) | 613 (613) | 598 (599) | 593 (593) | 11.7 (11.7) |
| V6 on its length | 460 (462) **+12** | 633 (632) **+29** | 625 (625) +2 | 608 (608) +2 | 602 (601) +2 | 10.7 (10.7) |

- **The air back in the pull,** per cent of the second about the speed, at 2000 / 2500 / 3000 (N4's): vee today 36 / 31 / 5 (47 / 34 / 0); at 0.80 25 / 12 / 0 (18 to 24 / 16 to 18 / 0); at 0.75 11 / 2 / 0 (12 / 0 / 0). The first differs by 11 points: a count over a second against N4's own window, in a pull where it comes and goes. The six: today it fluttered in three pulls of three (31, then 25 at 2500), at 0.45 and on its shipped housing in one of three each (25 at 2000, none at 2500). The four and the V6: none.

**Held,** N m and the share of the time the air runs back, from below; from above (come down from 4000 rpm):

| | from below (N4's) | from above |
|---|---|---|
| vee today, 2000 | 530, 36 % (528, 37) | 532, 36 |
| 2500 | 679, 36 (679, 37) | 678, 36 |
| 3000 | 726, none (726, none) | 725, none |
| vee 0.80, 2000 | 604, 34 (601, 34) | 603, 34 |
| 2500 | 708, 14 (708, 14) | 708, 14 |
| 3000 | 730, none (730, none) | 730, none |
| vee 0.75, 2000 | 651, 37 (652, 37) | 652, 37 |
| 2500 | 719, none (720, none) | 719, none |
| 3000 | 721, none (721, none) | 722, none |
| six 1800: today | 562, none | 562, none |
| at 0.45 | 493, none (491, none) | 488, 28 |
| shipped housing | 441, none (440) | 458, 27 |
| four 1500: today; at 0.50 | 225; 216 (217), none | 228; 217, none |
| four 2000: today; at 0.50 | 391; 388 (388), none | 391; 388, none |
| V6 2000: today; on its length | 482; 627 (625), none | 481, none; 627, none |
| V6 1673, today | 413, none (414) | 421, 31 |

**The two states, by the moment.** The same held row come down to at several moments of the pedal (0 to 1.43 s apart), from 4500 rpm as N4 does and from 4000:

| | from 4500 | from 4000 | in all |
|---|---|---|---|
| V6 on its length, 2000 rpm | 1 of 3 flutter, 27 % | 1 of 4 | **2 of 7** |
| six at 0.45, 1800 rpm | 1 of 3, 28 % | 4 of 4 | **5 of 7** |
| V6 today, 2000 rpm | 0 of 2 | 0 of 1 | 0 of 3 |
| six today, 1800 rpm | 0 of 2 | 0 of 1 | 0 of 3 |

- **(READ THE NEXT SECTION WITH THIS: every "from above" here was a STEP of the dyno's speed at full pedal, which no person makes.)** So N4's finding stands of a step: both gain a second, fluttering state where today's have none there. But "none from below, 27 from above" says more than one run can: from above it is now one, now the other. The share when it does is N4's to a point.
- **The torque hardly knows it:** the V6 624 fluttering, 627 quiet; the six 489 and 493. What a person would have of it is the sound, and I have not listened.

**On the choice for the vee, by these rows (JUDGEMENT):** 0.75 is the better one to drive: 20 and 35 % more at 2000 and 2500 in the pull, no flutter held from 2500 up, level with today from 3000. Its price is N4's 637 for 657 N m held at 6000, not read by me.

Not run: 6000 rpm, the other seven builds, "Try first" by itself, Economy, other seeds, the sound.

### The two states, reached as a person reaches a speed (02:02 UTC, 31 Dec; on the lead's question and `n4.md` section 34)

**My "from above" of section 47 was a STEP, all seven of seven:** 15 s floored at 4500 or 4000 rpm, then the dyno's set speed put at the row's at once, the pedal still down. "Several moments" were moments of the pedal's first fall, not ways of coming down.

**By two ways a person has,** from 4500 rpm, three moments each (0, 0.81, 1.43 s), the share of the time the air runs back held after it. MEASURED, one run each:

| | down over 3 s, floored | the pedal lifted, the speed down over 2 s, 1 s more shut, floored |
|---|---|---|
| **six at 0.45, 1800** | none, 3 of 3 | none, 3 of 3 |
| six today, 1800 | none, 3 of 3 | **32 % in 1 of 3** (500 N m for 562), none in 2 |
| **V6 on its length, 2000** | none, 3 of 3 | none, 3 of 3 |
| V6 today, 2000 | none, 3 of 3 | none, 3 of 3 |
| **V6 on its length, 1673** | **35 %, 3 of 3** (482 N m for 469) | none, 3 of 3 |
| V6 today, 1673 | **31 %, 3 of 3** (421 for 413) | none, 3 of 3 |
| **V6 on its length, 1500** | **34 %, 3 of 3** | none, 3 of 3 |
| V6 today, 1500 | **33 %, 3 of 3** | not run |

- **N4 is right on the two exceptions as they were told: the six at 1800 and the V6 at 2000 do not flutter when a person comes to them.** They were the step's.
- **On the six today's is the worse,** but by my hand in one lift of three, where N4 has three of three.
- **On the V6 it is NOT "today and not after".** Dragged down at full pedal, as on a hill in a high gear, both flutter at 1500 and at 1673, the same share within 4 points. Compared at one speed they are alike: nothing gained, nothing lost.
- Not run: the kei, other speeds of the six, a way down slower than 3 s, a real hill in the car.

## 48. The tables' window's last gate (verdict 02:30 UTC, 31 Dec)

**GO for P's commit 19818670, by its patch `p-window-bake` `64934b8ece0e31ebe5e4881389ed5a963ad38120270941c366405930ca4a58d5` over the 32 of `p-window-push-order.txt`.**

- **Assembled here** from `b8aa4a4` by plain `git am`, every sum checked, 39 commits and the bake. Every tree is the lead's: `sim` 4426ef63, `content` d18d2a50 (f5b5c6ac before the bake), `tests` b22709b0, `host` 68a26e1a, `tools` b953fe4a, `.github` d9cded27; the bake's patch-id 2c6a4872f8686a66. My commit's id is another (5d96b731), its trees the same.
- **Built from nothing,** Linux: 0 warnings, lint ok (756).
- **THE WHOLE DEFAULT TIER, alone, `ctest --preset dev`: 1,104 of 1,104, each once, no other name; 1,280 s.** By name: **`host.sim.bakes` PASSED (75.3 s), `ui.build` PASSED (15.8 s)**, `vehicle.clutch` and `ui.frames.checked` passed. The tree clean and the same commit after. By night 270 entries listed; none run by me.
- **The five cases of `host.sim.bakes` owed since section 30 are seen green,** the program run by itself: 26 of 26 cases, 4,164 assertions; among them the edits that keep, set aside, undo and rest.
- **The commit's words, checked against the files by a script:** the 32 names, their order and sums; 59 files (28 archetypes, their 28 tunes, `first.json`, `bake-maps.json`, `builds.md`); `bake-maps.json` 6966549a; against the bake of the twenty (`eb0cdd04…`) only the three kinds of key differ in any build, no cell; `stillKnocking.key` equals `knockLimitKey` on all 4; 18 knock tables and 14 cam maps listed as it counts them. "Cells that move under a nudge of the start"; no "coin", no "toss"; `[soak]` alone on the last line. READ and not measured again: the nudged copies' ranges, and what each patch did to the cells.
- Not run: the long run, macOS, Windows, `asan`, the application's window.
- **If H2's `3edabab1` joins, this GO is not for that tree:** the tier runs again.

## 49. N4's petrols' page, the other rows, on the pushed window (written 02:49 UTC, 31 Dec; no patch, no verdict)

**Every row N4 has is N4's by a second hand: no torque of mine is 2 % from it here. No build's clutch slips with D's hold and nothing in scratch, but the three's at its own firing.** MEASURED, Linux, Full quality, my own probe. "Today": the pushed `1d41b0ad` (`sim` 4426ef63, `content` d18d2a50). "Then": the same with N2's five, plain by `git am` (`sim` aab5ae1a), N4's builds (`data/n4-lengths/`), whose tables were baked before the window's last twelve patches. Section 47's method, box Manual, `car.clutchTorque` as shipped. One run a cell, the kei three.

N m today to then, the change, N4's change in brackets:

| top gear read | 2000 | 2500 | 3000 | 3500 | 4000 | s to 4000 |
|---|---|---|---|---|---|---|
| five, sixth | 195 to 214, +10 (+10) | 206 to 235, +14 (+14) | 229 to 292, +28 (+28) | 314 to 414, +32 (+32) | 431 to 425, -1 (-1) | 12.2 to 10.4 |
| three 1.0, sixth | 109 to 125, +15 (+16) | 123 to 177, +44 (+45) | 171 to 178, +4 (+3) | 172 to 176, +2 (+3) | 174 to 176, +1 (+2) | 43.9 to 36.5 |
| rotary, fifth | 215 to 275, +28 (+28) | 310 to 318, +3 (+2) | 304 to 313, +3 (+3) | 308 to 315, +2 (+3) | 302 to 309, +2 (+2) | 19.8 to 17.9 |
| boxer, sixth | 188 to 191, +2 (+2) | 218 to 227, +4 (+4) | 249 to 280, +12 (+12) | 388 to 393, +1 (+1) | 398 to 392, -2 (-2) | 30.8 to 28.9 |
| flat-plane, sixth of seven | 317 to 437, +38 (+37) | 377 to 478, +27 (+27) | 509 to 533, +5 (+6) | 692 to 689, 0 (0) | 711 to 773, +9 (+8) | 9.5 to 7.7 |
| kei, fifth, pipes left, three each | 58 to 58, 0 (+1) | 62 to 64, +3 (+3) | 68 to 72, +6 (+5) | 78 to 87, +12 (+12) | 94 to 93, -1 (-1) | 22.9 to 21.8 |

- **The kei's exception stands, small:** passing 2500 the air runs back 3 % of the second about it, in three pulls of three; today none in three. At 2000 both flutter, 10 for 9.
- **The three flutters more where it flutters today,** at 2000: 17 for 8 (N4: 17 to 18 for 7 to 8). The flat-plane loses its flutter: today 29, 36, 31, 12 % at 2000 to 3500, then none. The five, the rotary, the boxer: none, today or then.
- **The vee held at 6000, the smaller turbo's price,** free / held: today 657 / 658; 0.80 651 / 652 (**-1 %**); 0.75 637 / 638 (**-3 %**). N4's 657, 651, 637.
- **The clutch, as it is pushed,** the most slip in the pull then: 0.0 rad/s on the five, the flat-plane, the six (595 N m), the V6, the vee at both sizes; 0.1 the boxer; 1.0 the rotary; 2.3 the kei; 2.4 the turbo four. **The three 5.8, over 5 for 0.3 s at 2509 rpm** (4.6 today): its pulse at each firing, which D names. No flare anywhere. So section 47's rows on the six, the four, the V6 and the vee come out the same without the scratch clutch, within 1 %.

Not run: "Try first" by itself, other moments but the kei's, Economy, other seeds, tables baked on this very tree, the sound.

## 50. `heat-ref-whole.patch` (verdict 04:27 UTC, 31 Dec)

**WITHDRAWN by its author before this was written; the news reached me after. The patch to land is section 51's.**

**GO as filed: `dd254fdf38cb91bad92f33cf330ab8eaa6b3453e51fef9fd11cf421eb99a5645`, over `1d41b0ad`, plain by `git am`, no hunk moved. Four lines more are recommended for Windows (finding 1).** One file, `tests/support/Ref.h`; only `tee-tests` compiles it, nothing of the application.

- **The fault, my own run, MEASURED on `1d41b0ad`:** `null: quick, a pair of each kind` eight at a time, ten rounds: **14 of 80 red**, each a syntax error in a half-written file.
- **With the patch: 0 of 80,** the shared directory REMOVED before each round. (Without that only the first round can race: the rest find the finished copy.)
- **A harder race:** a small program that only calls `refMendedDirectory()` and compares the 16 files, eight at a time from nothing, 200 rounds: **0 of 1,600 red**, one directory left each time.
- **Not a byte moved:** the 16 files equal those written before the patch, by hash (the list's sum 055ae5a1).
- **The whole default tier: 1,104 of 1,104,** each once, 1,205 s; 0 warnings; lint ok (756). The build was incremental: the files that include `Ref.h`.
- **READ:** the staging name is the content's key, a `random_device` number and the steady clock's count: a process's own, and no pid to be used twice. The files are closed and checked before the rename. A process that finds the name taken removes its own and looks again.

My breaks, in the small program, red of 1,600 (no test of the tier drives the race on purpose, so none of these is sure to be seen by one green tier):

| break | red |
|---|---|
| written in place again | 1,034 |
| in place, but skipped if the directory is there | 149 |
| one staging name for all | 153 |
| no second look after a refused rename | 123 |
| no first look | 0: right, the rename and the second look carry it; the first only saves the writing |
| the rename always refused | 1,600, "could not name" |

Findings:

1. **MEDIUM, JUDGEMENT for Windows, MEASURED here for the logic.** Windows refuses to rename a directory while any handle is open on a file inside it, and a scanner may hold a file just written. Then nobody has the name, and the process goes red with "could not name", though its own copy is whole. Let it play its own instead: `if (fs::exists(made)) fs::remove_all(own, ignored); else made = own;` in place of the removal and the error. Tried: 0 of 1,600 with the rename as it is, 0 of 1,600 with it always refused. I have no Windows here: how often it happens is not known. The other case, another process reading the finished copy, is covered: the rename is refused, the second look finds it.
2. **LOW, MEASURED.** A finished copy damaged later stays damaged: a file cut by hand in it is read as it is by every run after. Before, each run wrote it afresh. The cure is to delete `ref-mended`.
3. **LOW, MEASURED.** A full disk is now named ("could not write"), where before the write was not checked; but the part-written directory is left, one a try. A killed process leaves one too, and each change of `sim/ref` or its two patches leaves the last one: some 340 KB each.

Not run: macOS, Windows, `asan`, the nightly cases (they call neither function: K's reading, not mine).

## 51. `heat-ref-staged.patch`, in place of section 50's (verdict 05:07 UTC, 31 Dec)

**GO: `c38c359a6d80e2662b96ce3bef8f707cb0fe970dac547db6c7d2088c267d524e`, over `1d41b0ad`, plain by `git am`, no hunk moved.** Two files, `tests/support/Ref.h` and `tests/ReferenceTest.cpp`; only `tee-tests` compiles them. No finding stands in its way. All of this was run again on this patch; only the 14 of 80 before it is section 50's.

- **My 80 runs:** 14 red before, **0 with it**, the shared directory removed before each round.
- **The harder race** (section 50's small program): **0 red of 1,600**, one directory left each time.
- **The 16 files byte for byte as before** (the list's sum 055ae5a1).
- **The whole default tier: 1,105 of 1,105,** each once, 1,221 s; the one new entry is the case (0.06 s). 0 warnings, lint ok (756). Incremental build.
- **The case** by itself: 2,640 files read, 0 cut short, 0 missing.

**The two refusals on Windows, asked by the lead.** READ, and the logic MEASURED here with the rename always refused: 0 red of 1,600, and the case green.

- Refused because another's stands: that one is used. "The same content by its name" is true: the name is a 64-bit hash of every file's name and every byte. An older tree's directory carries the key of its own content, so it is taken only if it was written from the same files. What the name does not promise: that the files are still as they were written (finding 3).
- Refused with none standing: the process plays its own copy. No refusal is a red. This is what section 50 recommended.

My breaks:

| break | the case, three runs | the small program, red of 1,600 |
|---|---|---|
| written in place again | red, 420 to 440 cut short | 963 |
| in place, skipped if the directory is there | red, 142 to 174 cut short | not run |
| rename refused, no copy of its own used | red, all missing | not run |
| **a process's name for its copy: the thread's count alone** | **GREEN** | **131** |
| **the key of the names only, not the contents** | **GREEN** | not run |
| `refMendedDirectory()` returns the old shared directory | green; the null itself is red | not run |
| no second look: the other's taken for granted | green | 0: it matters only where a rename is refused with none standing |
| no first look | green | 0: it only saves the writing |

Findings, all LOW, none in the way:

1. **MEASURED. The case shares one directory, `ref-staged-case`, among processes, and empties it each round.** Two `tee-tests` running it at once: 17 of 20 red, files missing, none cut short: the kind of fault the patch mends, in its own case. The tier starts it once, so no tier falls on it; two tiers in one build folder, or the program run by hand during one, can. Cure: a random number in that directory's name.
2. **MEASURED. No test fails** if the copies' names stop being a process's own (the case's askers are threads of one process), or if the key stops reading the contents. The second would let an edit of `sim/ref` or its patches play the old copy without a word. Cure for it: two sets of files with one byte between them must be given two directories.
3. **MEASURED in section 50, the same here by reading.** A finished copy damaged later stays so until `ref-mended` is deleted; a killed run or a full disk leaves a directory of up to some 340 KB.

Not run: macOS, Windows, `asan`, the nightly cases.

## 52. The petrols HELD at full pedal, a second hand on N4's sections 40 and 41 (written 06:20 UTC, 31 Dec; no patch, no verdict)

**In short.**

- **N4's held rows are right: every cell I read agrees within 3 %, but one** (the boxer at 2750, settled: 352 for N4's 337).
- **TO BE NAMED TO THE OWNER, more than 5 % under today's, settled: the turbo four (0.50 at 1750 to 1850 and 3000; 0.45 at 3000 only), AND THE TWIN-TURBO SIX at 1775 to 1825 rpm: 15, 12 and 7 % under.** Section 41 says no other engine is over 3 %; its table goes from 1750 to 2000 and steps over the six's hole.
- **The second figure is not 20 seconds' driving.** The walls are pressed to their settled heat. In 20 real seconds the window's four and six are level or STRONGER at every speed read below 3000, but by 2 to 3 % (the four's 0.50 at 1500, its 0.45 at 2000); the holes open only after a minute or more.
- **The dip at 3000 is the short pipes', alone.** The lead's guess is right.
- **For the four, 0.45 before 0.50:** my hand gives the same reason as N4's.

MEASURED, Linux, Full quality, my own probe (`EnginePlayer`, the dyno holding the speed, warm start, a shut pedal, then floored). N4's figures were known to me before. Today: `1d41b0ad`. The window: N4's files by plain `git am`, every sum checked, `sim` 5cba88a8, content a90efbc3 and a65b4475. "3 s": 2.75 to 3.25 s after the pedal. "Settled": the exhaust's, intake's and boost's heat pressed from 3 s on, read 31 to 39 s after the pedal. "20 s, real": nothing pressed. One run a cell.

**The bakes.** The four at 0.50 and 0.45 baked here by `cams.py` on 5cba88a8 with today's host. 0.50's cells are N4's `m.four.s50` to the digit; my 0.45's, baked before N4's file came, are `m.four.s45`'s to the digit. The knock cells of today, 0.50 and 0.45 are NOT the same cells: the load axis differs, and near 3000 rpm the cam map's cells do by 5 degrees. The filed `n4-turbo-builds` carries today's cells, on purpose. The other nine: N4's files with their own tables.

### 1. The turbo four: N m after 3 s, settled (N4's); then 20 s real

| rpm | today | 0.50 | 0.45 | 20 s real: today, 0.50, 0.45 |
|---|---|---|---|---|
| 1500 | 204, 225 (203, 227) | 198, 216 (195, 217) | 203, 227 (199, 229) | 215, 210, 220 |
| 1700 | 216, 265 (216, 265) | 218, 257 (217, 258) | 225, 342 (224, 327) | 240, 244, 278 |
| 1750 | 218, 295 (217, 287) | 222, 272 (220, 270) | 227, 375 (227, 374) | 247, 254, 315 |
| 1800 | 224, 387 (223, 387) | 227, **301** (227, 300) | 236, 377 (236, 377) | **257, 265, 377** |
| 1850 | 227, 388 (226, 387) | 234, **350** (233, 337) | 244, 378 (243, 378) | 271, 287, 378 |
| 1900 | 232, 389 (231, 388) | 242, 385 (241, 385) | 253, 378 (251, 378) | 290, 319, 377 |
| 2000 | 240, 391 (240, 391) | 260, 388 (259, 388) | 275, 379 (273, 379) | 390, 387, 379 |
| **3000** | 284, 350 (285, 351) | 274, **328** (267, 328) | 323, **324** (317, 325) | 347, 326, 323 |
| 3250 | 352, 355 | 347, 344 | 347, 345 | 353, 343, 343 |
| 4000 | 362, 363 (364, 362) | 359, 357 (358, 357) | 359, 356 (359, 356) | 361, 356, 355 |

- 0.45 at 1700 and 0.50 at 1850 still climb: read at 19 to 21 s, as N4 did, they are 330 and 341, within 1 %. Today's 3 s at 3000 is with N4's second of shut pedal; after my eight it is 296.
- **No air back** on any of the three at any of these.
- **How long the hole takes to open, walls free, 1800 rpm** (20 s; 80 to 90 s; 200 to 210 s): today 257, 296, 386; 0.50 265, 284, 300; 0.45 377, 377, 377. At 1850: today 271, 388, 388; 0.50 287, 320, 343. So 0.50 is the stronger for the first part of a minute, and the weaker in a long climb at one speed.

### 2. The dip at 3000: what each part does alone (settled, today's own tables, N m; boost 120 kPa in every row)

| the four at 3000 | N m | volumetric efficiency | spark, degrees |
|---|---|---|---|
| today's code and build | 350 | 0.906 | 2.0 |
| the window's code (the feed), today's build | **360** | 0.926 | 2.1 |
| the window's code, the new housing 0.50, today's long pipes | 352 | 0.910 | 2.0 |
| **today's code, the short pipes alone** | **325** | 0.845 | 1.4 |
| **the window's code, the short pipes, today's housing** | **333** | 0.860 | 2.0 |
| all three | 326 | 0.848 | 1.8 |
| all three, on its own bake | 328 | 0.852 | 1.9 |

- **The pipes take 7 to 8 % on either code; the feed gives 3 %; the housing moves 2 %, up on today's code (358), down on the window's.** The boost is met in every row, so it is not the turbo's want. Spark: within 0.6 degree, knock takes 1. The bake gives 0.4 %. What is lost is air: the engine fills 6 % less at the same boost.
- **Pressure before the turbine does not explain it:** 213 to 225 kPa on the window's code with long pipes and with short. (Today's code reads some 155 there, 225 with the feed: not the same gauge's meaning while half the housing gets no gas; I compare within one code only.)
- **By length,** the primary, the second pipe at 0.06, 0.50: 0.14 m 326; 0.20 333; 0.30 344; 0.40 349; 0.50 357; 0.60 361. It climbs all the way: a pulse's timing given up. At 2800 every row is 383 to 390; at 3250 the pipes still take 4 %.
- **No mend proposed.** A longer pipe buys it back and costs low down, settled at 1900: 387 at 0.20, 337 at 0.40; and the real one is short (section 45). It is the price of the right length.

### 3. The other nine: my cells, settled, N m (N4's); air back in the first turbo

| engine | rpm: today; window |
|---|---|
| hot vee, 0.80 then 0.75 | 1750: 420, 42 % (419); 480, 31 % (480); 530, 30 % (531). 2000: 530, 36 % (521); 602, 34 % (601); 652, 38 % (650). 2500: 680, 36 % (678); 708, 14 % (708); 719, none (719). 6000: 657 (657); 651 (651); 637 (637) |
| **six at 0.45** | 1700: 429; 433. 1750: 474 (467); 457 (457), -4 %. **1775: 562; 475, -15 %. 1800: 562; 492, -12 %. 1825: 563; 522, -7 %.** 1850: 564; 550, -2 %. 1900: 566; 576. 2000: 568 (568); 579 (579). 2250: 573 (573); 584 (585). 6000: 444 (444); 474 (474) |
| flat-plane | 2250: 414 (412); 556 (555). 2500: 577, 37 % (571, 35); 741, 35 % (731, 34). 3500: 741 (740); 802 (802) |
| V6 | 1750: 424 (425); 500 (500). 2000: 481 (481); 627 (627). 4000: 604 (603); 611 (611) |
| five | 2500: 234 (234); 335 (333). 2750: 272 (271); 433 (432). 3500: 428 (427); 419 (419). 6000: 397 (397); 390 (390) |
| three | 2000: 113, 13 % (112, 9); 129, 27 % (129, 23). **2250: 124, none (123); 153, 33 % (154, 32).** 2500: 149 (147); 178 (178). 6000: 152 (153); 153 (154) |
| rotary | 1750: 205 (205); 282 (281). 2000: 303 (302); 306 (306). 3000: 306 (306); 314 (315). **The first turbo: no air back,** as N4 says |
| boxer | **2750: 257 (257); 352 (337).** 3000: 341 (332); 391 (391). 3500: 403 (403); 395 (394) |
| kei | 2000: 59, 7 % (59, 6); 60, 7 % (60, 6). 2250: 62, 9 % (62, 8); 63, 11 % (63, 10). 3000: 76 (76); 87 (85). 4000: 94 (94); 93 (93) |

- **After 3 s** every one of them agrees too, once entered as N4 enters. After eight seconds of shut pedal instead of one the cells still spooling read up to 7 % higher; eight of those run again N4's way are within 2.5 %. The flat-plane at 3500 after 3 s: 621 for today's 653, 5 % under, as N4 has it.
- **The six's hole is the four's again:** today's climbs to its full 100 kPa from 1775 rpm if it is held for minutes, the window's from some 1875. In 20 real seconds the window's is the stronger: 1800: 415; 446. After 80 to 90 s they are level (472; 475); after some 200 s today's is 562 and the window's 487. On the SHIPPED housing the hole is deeper, 1800: 440 (-22 %), and still 12 % at 1900. Section 47 had the row (562; 493) and did not name it: my own miss.
- **The three at 2250:** the new air back is there, 33 %. In 20 real seconds too, 32 %.
- The boxer at 2750 still climbs when read: 346 at 20 s.

**Not run:** 0.40; the kei's and the three's pulls again; other seeds and moments of the pedal; the six from above; Economy; the sound; whether a person holds one speed at full pedal for a minute (a long hill in a high gear is the case).

## 53. The round's two test patches: `heat-ref-staged-2` and `ie1-notice-by-box`, both as refiled (verdict 07:20 UTC, 31 Dec)

**GO for `heat-ref-staged-2` `d12b03959f8c315aab89eb771a3f9350e64c8d48a079a0378b8d458cc4b4f090` and GO for `ie1-notice-by-box` `f83f6f1a525e40f01ce9815bf0546c22941430d5f2a336e1bcecad448c331ec4`.** `1577f776` and `9b97401c`, which I read first, are void: each author mended what I found within the half hour.

- **Assembled:** IE-C's 24 over `1d41b0ad`, plain, the last tree `a3506815` as IE-C has it; then these two, plain, last tree `806178bc`. Tests alone (`Ref.h`, `ReferenceTest.cpp`, `TextOverTests.cpp`); nothing the application's tree alone compiles.
- **Built,** 0 warnings, lint ok (773).
- **The whole default tier: 1,121 of 1,121,** 1,259 s, on the 24 with the FIRST filings; `host.sim.bakes`, `ui.build`, `vehicle.clutch`, `ui.frames.checked` by name. After the refilings, which move test files alone: `ui.`, `docs.` and `ref.` by day all pass; **the six nightly picture parts 6 of 6, 47,031 frames, no find;** the `ui.` entries under `asan` 502 of 502, no report.

### HEAT's second

- **My section 51's LOWs 1 and 2 are mended.** Two at once, 20 times: 0 of 40 red (17 of 20 before). The race on the copy alone: 0 of 1,600.
- **The directory's exclusive making, READ:** the system makes a directory once and tells one asker so; a leftover's number is stepped over; a number freed by a rename or a removal is free only when its owner has done with it. Windows, by reading: a directory being deleted refuses the making, the next number is taken.
- **Breaks, each three runs, all red:** the making not asked who made it; looked for first and then made; a name by the process's own count; the key without contents; written in place.
- **Every rename refused: green now.** The first filing was red there: it wanted the copy under its content's name, where the function rightly gives a process its own.
- LOW, not held by a case: the key without the files' names, or without the mark between them. Two references that differ in a file's name alone do not occur.

### IE-1's notice

Read on the page itself, the V6 pickup's TUNE, 31 frames at the five sizes:

| break on the page | the old check | first filing | refiled |
|---|---|---|---|
| as it is | red at 1280 | green | green |
| the box clear; half as wide; 8 px high; drawn after its words | red | red | red |
| a number over the notice's words | red | red | red |
| moved down under the map | red | red | red |
| moved up over the map's head | red by another notice's words, but "Knock limit: -; not in use" and "Smoothed # cells" pass hidden | the same | **red by those two** |
| one stray number on its empty ground | red | **GREEN** | **red** |
| moved up 120 px, or left over the axis: other NUMBERS hidden | green | green | green |

- **The last row is what it still does not see,** LOW: which numbers the notice hides is not asked. The axis numbers are numbers too.
- **Breaks in the check itself:** only the notice's first line known: red; its lines' left edge not asked: red. LOW, no test fails: the colour, "not a number", "drawn right after the last" each taken out by itself, and a clear box taken for the notice's (its pairs are then not hidden and stay finds). Each is held up by the others.

**Not run:** the whole tier on the refiled pair; macOS, Windows; with `fp-tune-notice` on it (IE-1 did).

## 54. The turbo four at A/R 0.47, a second hand on N4's section 45 (written 07:33 UTC, 31 Dec; no patch, no verdict)

**Every cell asked for agrees within 3 %. NO CELL OF 0.47 IS MORE THAN 5 % UNDER TODAY's, settled or in the pull; the worst is 3000 rpm, 4 %. The back pressure's bound holds: 1.68 for 1.70.** MEASURED, Linux, Full quality, my own probes; N4's figures known to me before; one run a cell.

The tree: `1d41b0ad`, N4's order of section 40 with `n4-turbo-builds-2` 615c8e38, `n4-four-housing-47` 46f2a0f9 and the vee at 0.80, plain (`sim` 5cba88a8, `content` 887a7f2b). The bake made here by `cams.py`: N4's cells to the digit.

**The ratio at 6500, bound 1.70:** the case itself, run by me: **1.68** (295 over 175 kPa), on the filed tables and on its own bake; the other cases of `[boost]` by day green with it. 0.45 in the same case: 1.71, red, as VER-F and N4 have it. By my probe with the heat pressed: today 1.650, 0.50 1.616, **0.47 1.656**, 0.45 1.684 (N4, pressed: 1.685).

**Settled,** floored from a shut pedal, N m (N4's); no air back anywhere:

| rpm | today | 0.47 | |
|---|---|---|---|
| 1500 | 225 (228) | 222 (224) | -1 % |
| 1700 | 265 (265) | 286 (284) | +8 |
| **1750** | 295 (291) | 332 (325) | +13 |
| 1775 | 386 (329) | 378 (377) | -2 |
| **1800** | 387 (387) | 379 (380) | -2 |
| **1850** | 388 (388) | 381 (381) | -2 |
| 1900; 2000; 2500 | 389; 391; 390 | 382; 385; 389 (382; 385; 389) | -2; -2; 0 |
| **3000** | 350 | **337** | **-4** |
| 3250 | 355 | 345 | -3 |
| 3500; 4000; 5000; 6000 | 357; 363; 334; 288 | 349; 356; 328; 284 | -2 each, 6000 -1 |

- **Today's at 1775 is on its edge:** 341 at 20 s, 386 at 35 s, N4's 329 read earlier. Not a disagreement about 0.47.
- N4's "within 2.2 % outside the dip" is 2.8 % at 3250 here.

**The course at 1800, the walls left to warm by themselves, both starts side by side,** N m (N4's from the cruise):

| | | 3 s | 10 | 20 | 60 | 180 |
|---|---|---|---|---|---|---|
| from a cruise, 80 N m for 60 s | today | 264 (263) | 288 (289) | 301 (303) | 387 (387) | 387 |
| | 0.50 | 263 (263) | 283 (283) | 287 (286) | 295 (294) | 300 |
| | **0.47** | **279 (279)** | **340 (339)** | **375 (371)** | **380 (380)** | 379 |
| from a shut pedal, 8 s | today | 223 | 251 | 256 | 278 | 385 |
| | 0.50 | 227 | 262 | 266 | 277 | 299 |
| | **0.47** | **232** | **291** | **308** | **353** | 378 |

So 0.47 is ahead of today's from either start for the first half minute at the least; from the shut pedal for more than a minute. The two hands' earlier difference was the start and nothing else.

**The pull in sixth from 1500** (the clutch as shipped), N m at 2000, 2500, 3000, 3500, 4000 and seconds to 4000: today 271, 389, 365, 353, 360, 36.7; 0.50 286, 390, 369, 344, 352, 36.7; **0.47 308 (309), 389 (389), 355, 345, 353, 36.3.** Passing 3000: 3 % under today's.

**The 3000 on 0.47 is better held (337) than 0.45's 324 and 0.50's 328, and worse in the pull (355 for 0.50's 369). That is its cam map and not its housing:** its baked cells stand at 50 degrees at 2772 rpm and 0 at 3131, where 0.50's stand at 60 and 10 and 0.45's at 60 and 5. So at 3000 it asks 18 degrees held, nearer what the big lobe wants, and less in the pull than the small lobe wants. It bears out N4's finding (section 42: the map's line across the lobe's change), and corrects the weight of my section 52: the length makes the dip possible, that line makes it 7 %. **Until H2's and C's mend is in, the figure at 3000 hangs on which 5-degree cells a bake picks.**

**Not run:** the whole tier with 0.47; 3000 come to from below; other seeds; Economy; the sound.

## 55. `d-clutch-closing.patch` (verdict 08:50 UTC, 31 Dec)

**GO: `4f703d307b776c1bdd2b72a3fd61766c973f55e43838d87eb524984b7e4532bb`, over `1d41b0ad`, plain by `git am` (`sim` 45684c2d, `tests` 318140ca, as D says).** The law is what was ruled, on every gearbox I tried. One MEDIUM for the lead to rule, on two engines alone; four breaks no case sees. Neither holds the push.

- **THE WHOLE DEFAULT TIER, alone: 1,102 of 1,104, 1,231 s.** Red: `host.sim.bakes` (five cases, every one `REQUIRE( knockLimitCurrent(build, *sim) )`, `EngineTest.cpp:1606`) and `ui.build`: the tables' keys go stale with any change of `sim/`. **So the patch needs P's keys in its push,** as v2 did. 0 warnings, lint ok (756).
- **By night:** `vehicle.*` 7 of 7; the idle's feet, held, held twin, moves, jolts and restarts, the launch control's hold and the 36 t rig's two: 9 of 9.
- One file under `sim/`, two test files; the application's tree compiles none of them.

### The law, by my own probe

The crank's speed hashed at every 16 samples from the press until the clutch is shut, on three simulators (without v2; v2, `1d41b0ad`; the patch). MEASURED, Linux, the flat-plane V8 4.5 and the twin-turbo six:

| the shift | without v2 against the patch | seconds, most N m (V8, to second): without v2; v2; the patch |
|---|---|---|
| paddles: as built, and boxes 1 and 2 of the list | the same to the bit, all 12 | 0.201, 464; 0.152, 678; 0.201, 464 |
| by lever and clutch pedal, to second | the same to the bit, both | 0.546, 464; 0.364, 669; 0.546, 464 |
| floored to second, and back down to it (the V8) | the same to the bit, all three | down: 0.213, 464; 0.213, 644; 0.213, 464 |
| closings longer than the guard: by lever and pedal to third (both), one of the six's paddle shifts to third | part from it once the guard comes in, as the law says | V8 to third by pedal: 4.1 s; 0.50; **1.90** |

- **So "exactly as before v2" is true of every closing shut within some 0.8 s.** A longer one is quicker than before v2: the rotary, the two-stage cam (its floored 1-2 2.53 s before v2, 0.94 on v2, 1.52 now), and a foot's shift at full throttle on any car.
- The automatic's lock-up is not touched, by reading; my probe drove no automatic.

### Findings

1. **MEDIUM, MEASURED: the guard's seconds are carried into the next gear if it is asked for before the last closing is shut.** `closeT` is put to nought only when a closing begins from a shut clutch (`if (!closing)`). The rotary floored, the next gear pressed 0.8, 1.1 or 1.4 s after the last: **a closing begins at 1.93, 1.55 or 1.89 times the estimate's capacity,** which is v2's closing again; the two-stage cam at 1.32 and 1.38. Pressed when shut, or on an engine that shuts within the guard, never. By the ruling's words a shift is on the estimate until shut; by its sense one may say the clutch has already shown that it needs more. **The lead's to rule.** The cure is one condition, a shift under way puts the seconds to nought: tried, every `[clutch]` case by day green, each closing begins at 1.00; its price is a slower chain (the rotary pressed every 0.5 s: its last gear shut in 1.93 s for 1.36).
2. **LOW, MEASURED, NO TEST FAILS, by day or by night,** each followed to its line:
   - **the seconds never put to nought at all** (the `if (!closing)` line out): after one guarded shift every later one is v2's. The rotary's case asks that the LONGEST passes 0.8 s, and the first alone does. Asking it of each of the three would tell.
   - **the clutch pedal's engagement not asked** (`engage >= 0.999f` out): a foot's shift closes on v2's capacity, 669 N m for 464 on the V8. No case shifts by the pedal.
   - **the capacity falling at the lock after the guard,** D's first mend to the trial: the two-stage that showed it was taken out of the cases.
   - **the ramp once shut made 3 s,** or 0.05 s; **the guard stepped** instead of 0.5 s. (CORRECTED, 08:53 UTC: the guard begun at 0.3 s is green by day and RED by night, `apart < 0`: it is held.)
3. **LOW, READ:** `sinceSync` and `closeT` are not put back when another engine is loaded in place (`forgetTorque()` is); harmless, the capacity is the estimate until the new engine has shown a torque.

Red as they should be, in the day's cases: the slip's threshold at 30 rad/s; the robot not asked; the neutral clause out; a hand-set clutch not asked.

**Not run:** D's table of 43, the large diesel's combo rows and the shaft's 5,059 N m (D's and N1's hands); the rest of the nights; the sound; macOS, Windows; the round's 24 with it.

### `d-clutch-closing-v2` `32d32ae3dc70e55312870da21adcf5a1467bfc019d15a4faa4f06e0558908935` (31 Dec, 10:05 UTC; the MEDIUM of 10:14): to be replaced by a third filing

- **Finding 1 is mended:** a shift, or the gear changing, puts the guard's seconds to nought. The rotary at 0.3 to 1.4 s apart and the two-stage at 0.5 to 1.1: every closing begins at 1.00 of the estimate; the last gear always locks, in 1.9 to 2.5 s. The 12 paddle shifts, the pedal's to second and the V8's downshift: again the same to the bit as before v2. Its case is red on 4f703d30.
- **The whole default tier:** 1,102 of 1,104 (the stale keys), 1,351 s; `vehicle.*` by night 7 of 7.
- **MEDIUM, MEASURED, after my GO, and I had missed it on the first filing too: the launch helper is on the estimate as well.** `Vehicle::launch()` takes its clutch from `dryCap()`, and a launch is one long closing; before v2 the helper had 1.35 times the torque seen. `rotary-twin-13` with traction control on, 0 to 100 km/h, up at the redline:

| | before v2 | v2, 4f703d30 | 32d32ae3 | with the cure |
|---|---|---|---|---|
| drag slicks (tyre 6) | 7.58 s | 6.97 | **13.99, the clutch never shut** | 6.97 |
| tyre 7 | 7.32 | not run | **14.09** | 7.30 |
| road tyre | 10.88 | 6.44 (4f703d30 6.82) | 9.15 | not run |

  The six, the V8s, the roadster, the hot hatch, the kei, the two-stage: within 0.1 s of before v2, or quicker. Traction control is off by default and no shipped build turns it on. **Cure, tried:** the helper's `most` is the full capacity, a hand-set clutch its own; every `[clutch]` case by day green, the paddle shifts still to the bit, the chain still at 1.00. The lead has ruled it in.
- **Tapping up and down** every 0.5 to 1.5 s for 20 s on the rotary: shut 0 to 21 % of the time, as fast as before v2 within 3 % at the worst; held after it, locked in 1.7 to 2.0 s.
- LOW, no test fails: "or the gear changing" taken out.

### THE THIRD FORM, `d-clutch-closing-v3`: GO (31 Dec, 11:11 UTC), and its lows file: GO (11:45)

**`0e4e66fae0253d1cd844f39abdbb6daa20dc51231387b12bb9e11f53212258c2` over `1d41b0ad`, plain (`sim` d872f13f, `tests` a36166a9); then `d-clutch-closing-lows` `d074bc44e9f82192ecf0b602cfb1490b8f564b1817ff545d3efedb0757c1af74` (tests alone, ae16e98b).**

- **The one line:** `Vehicle::launch()` sizes on `fullCap()`, which `dryCap()` reads too. The rotary on slicks with traction control 6.97 s, on the other tyre 7.30 (7.58, 7.32 before v2; 13.99, 14.09 on the second form).
- **The 12 paddle shifts, the pedal's to second, the V8's downshift: to the bit as before v2, the third time.** The chain begins at 1.00 throughout.
- **"The line acts only with traction control on": TRIED, TRUE.** Seven builds, floored 15 s, stopped, floored again, with and without launch control, road tyre and slicks: traction control off, the second and third forms the same to the bit, 21 of 21. On, the third is within 0.1 s of before v2 to 100, or quicker, 21 of 21.
- **The whole default tier, both patches in: 1,102 of 1,104** (the stale keys), 1,848 s beside my probes; `vehicle.*` by night 7 of 7.
- **The breaks no case saw are red now, by day:** the pedal not asked, the lever's half out, the fall at the lock, the guard from 0.3 s, the guard stepped, the ramp at 0.05 and at 3 s, the helper on the estimate.

## 56. FP's two after `fp-car-rows-v5`: `fp-page-top` and `fp-car-clutch` (verdict 09:36 UTC, 31 Dec)

**`fp-page-top` `14f336441145c48c9a5618c0763556734d68cd998925e782afa6b8aa8fc44f22`: GO. `fp-car-clutch` `d9159ce7dc809b0addc5f965e9b6afd240a48a6f1a79de103bfd6b58964fda8a`: GO WITH ONE CONDITION (finding 1): the sentence is false where the build states its own clutch.** They mend my LOWs (7) and (8) of section 37.

- **Assembled:** `1d41b0ad`, IE-C's 24, `heat-ref-staged-2`, `ie1-notice-by-box`, `fp-car-rows-v5` `b2488aa1`, these two: plain, no hunk refused. 0 warnings, lint ok (776). The application's tree compiles all their files under `ui/`.
- **THE WHOLE DEFAULT TIER: 1,122 of 1,122,** 1,304 s. **The `ui.` entries under `asan`: 503 of 503,** no report. No golden moved.
- **By night, `ui.build.carnightly`:** RED on that base, one line: `engines/w16` 3.31 s, pressed 3.64, over the tenth. **With D's `d-clutch-closing` 4f703d30 under it: GREEN, `w16` 3.31 and 3.31.** So v5 lands with D's or after it, never before; it is v2's closing, not FP's code.
- **My GO on v5 stands on this base,** by the same runs. It wants no other look.

**The page's top.** Breaks of mine, all red in `build.page.stands.top`: 40 px scrolled counted as the top; the pointer, the focus, the search each not asked.

**The clutch's sentence.** Red in `build.car.press`: the bound at 1.3 and at 1.0; every speed counted; a truck's sentence put first. `rotary-4` 5.87 s to 3.88 with D's, `ref-16-rotary-2` 4.01 to 3.62: quicker, as it says.

1. **MEDIUM, MEASURED. On a build with a clutch of its own (`car.clutchTorque`) the page says the vehicle model's clutch holds "so it is quicker", and it does not.** `rotary-4` with 150 N m stated: said; 0 to 100 km/h 5.87 s before the press, **48.39 s after.** The press rightly keeps the build's own value, which the reference's car never read, so the row is not on the page. No shipped build of the reference's car states one; a person's saved build can. **Cure, tried: say it only where `car.clutchTorque` is 0;** the case green, the sentence gone at 150 and there at 0. That a press then gives so slow a car without a word is v5's own, and LOW: the hover could name a clutch the build states.
2. **LOW, MEASURED.** Another engine loaded over a rotary: the sentence stays for some 0.8 s, until the new engine's first curve: it asks `predicted()` and not whether that is of the build as it stands. `predictedCurrent()` is there to ask.
3. **LOW, NO TEST FAILS:** points on the rev limiter counted in the average (`limitedAt` not asked).

**Not run:** macOS, Windows; the round's other files under it (FP and IE-C did); the picture parts by night.

### `fp-car-clutch-v2` (read 10:00 UTC, 31 Dec): GO

**`0b6525048daccd4a2b377c445ea857071def3736631ab3c9716bb14f001c92e5`, in place of `d9159ce7`, after `fp-page-top`. The condition is met, and the two LOWs with it.** I read the difference and ran it.

- **A build's own clutch:** "quicker" is never said of it. Where that clutch slips by the same measure, "This build's own clutch slips on this engine, and the vehicle model keeps it."; where it holds, nothing.
- **Another engine loaded:** judged on a curve and a car of the build as it stands; while the next curve is awaited the word stands for the same `engine.` values alone.
- **My breaks,** red in `build.car.press`: the limiter's points counted; whose curve it is not asked; the curve not asked whether it is current; any field taken for the engine's; the engine's values read once; the own clutch measured by the reference's figure; "quicker" said over an own clutch that holds.
- **Run:** 0 warnings, lint ok (776); with D's 4f703d30 under it `ui.` and `docs.` by day 504 of 504 and `ui.build.carnightly` green; `ui.` under `asan` 503 of 503, without D's. The whole tier not run again: files under `ui/views/car` and one case differ from the tree that had 1,122 of 1,122.
- LOW, READ: a change of the boost or the fuel is not "another engine" to it, so the old word stands until the new curve, about a second. An own clutch that holds where the reference's slips is quicker after the press and nothing says so (FP's own row: 5.87 to 3.63 s).

### `fp-car-clutch-v3` (read 10:43 UTC, 31 Dec): GO

**`ccb3b2357afd20e3f4aff11681d677debf9138de961519e9c64fef6c4bfcfafd`, in place of v2; it wants D's `d-clutch-closing-v2` or later under it.** The difference from v2 is the sentence and the nightly block that holds it: "The reference's clutch slips on this engine; the vehicle model's takes hold in 1 to 2 s."

**TRUE OF ALL FIVE, by my own measure** (as cars, a gear up at the redline and held, seconds until the slip is under 10 rad/s; to second, third, fourth; on D's 32d32ae3):

| | the reference's | pressed |
|---|---|---|
| `rotary-4` | 1.9, 2.4, 4.9 | 1.0, 1.1, 1.1 |
| `rotary-3` | 2.0, 2.4, 4.8 | 1.1, 1.1, 1.2 |
| `ref-16-rotary-2` | 2.0, 2.1, 4.3 | 1.1, 1.1, 1.2 |
| `rotary-twin-na-side-port` | 4.5, 5.6, 9.2 | 1.4, 1.6, 1.6 |
| `rotary-twin-13` | 2.5, 5.2, 8.1 | 1.3, 1.4, 1.4 |

- **LOW, MEASURED: as a TRUCK it says the lesser thing.** In a truck's low gears the reference's clutch does not slip on the three large rotaries, once a shift is over (it stands at the limiter, slip 0, up to thirteenth); the press makes them quicker by the quicker shifts, 16.1 to 14.8 s, which is the truck's sentence, and that one is not said then. On the two small rotaries it slips from about thirteenth on, and both would be true.
- **Run on D's 32d32ae3:** 0 warnings, lint ok (776); `ui.` and `docs.` by day 504 of 504; `ui.build.carnightly` green, `w16` 3.31 and 3.31. The own clutch, whose curve it is and the limiter are v2's lines, with v2's breaks.

## 57. The clutch in a word, and its light: `d-clutch-state-tel` and `fp-clutch-light` (written 12:33 UTC, 31 Dec; for the next `sim` window)

**`d-clutch-state-tel-v3` `62ffc926e00ba2f4586e750910b2eb9fcdab6e808fcca7c8bdba91304cb614d3`: GO WITH one MEDIUM. `fp-clutch-light-v2` `c571a4d1917350887ba211e40db7faecb6576d3b53ae609381519aa6f94c2096`, on it: GO.** Their first forms (`94b86441`, `9cac741a`): NO-GO, a HIGH, mended by both within minutes. The tier and `asan` on the two are running as this is written.

### The first form's HIGH: an ordinary floored upshift was "slipping"

Floored from rest, up at 95 % of the redline, 20 s, warm engines, 38 builds on each car model. MEASURED, my own probe. "By time alone" is the first form:

| said slipping after an upshift | vehicle model | reference's car |
|---|---|---|
| by time alone (0.3 s) | **23 of 38** | **16 of 38** |
| not if the slip fell by 15 % in them (my cure) | 7 | 5 |
| not if by 5 % (D's, second and third form) | 3 | 3 |
| the same, or 2 s of it in all (tried, below) | 3 | 4 |

- **It came 0.51 s after the press and lasted as long as the closing:** the hot hatch 1.0 s, the roadster and the flat six 0.8, the V10 0.4 to 0.7. **D's 5 % is right where my 15 was not:** on the rev bar the hot hatch still showed 2.1 s of 15 at mine, 0.00 at D's.
- **The true ones stay:** `rotary-4` on the reference's car 17.7 s; from rest, the two twin rotaries and the plain V8 near its torque's peak.
- **A pull-away reads closing on all the others,** at full and at half pedal; a converter never says it; a bike's slipper neither.

### Findings on the third form

1. **MEDIUM, MEASURED: a clutch that does slip is not said.** The V12 6.5 on the reference's car slips 12.1 of the 20 s, for 1.7, 2.4, 3.5 and 5.7 s after its upshifts, and loses a little over 5 % in each 0.3 s: closing, for ever. **Cure, tried:** the seconds since it was applied in full, counted while it slips; from 2 s it is slipping whatever the slope. The V12 is then said for 5.7 s and no other build is added; an everyday closing is over in some 1.4 s. D's five cases by day green.
2. **LOW:** the night's two cases want exact lists of names. The four-cam stands on the line; my run does not say it and says the flat six once (0.8 s). A bake may turn them red with nothing wrong.
3. **LOW, NO TEST FAILS:** the slip's sign turned round, on either car; 5 rad/s made 50; the launch helper's exception out; the wheelie control's out; the speeds' reason said as an over-rev by a manual's lever; an automatic's and the reference car's "reverse" out; the state left as it was when nothing is driven. FP's case holds the sign on the reference's car.
- **READ, the slip:** rad/s, the crank less the gearbox's input, on both cars; a converter's own on a converter's box. Pull-aways read positive, downshifts negative.
- **"Read by nothing in the simulator": TRIED, TRUE.** 14 builds on both models (two bikes, three trucks, two converters among them), 20 s floored, slowed through the gears, away again: sound and engine speed the same to the bit, 28 of 28.

### The light

- **It asks state 3 and nothing else,** READ and MEASURED on the frame: the default, the hot hatch, the roadster and the big block's automatic dark; `rotary-4` lit 4.8 of 8 s.
- **The hatching is the revs lost:** from the engine's speed less the simulator's slip to the engine's speed, in the bar's own scale; the gearbox's end 0.9 % from the road's speed in that gear.
- **No golden file moves;** `ui.` and `docs.` by day 505 of 505 on the first form.
- **The V8 that FP read dark and I read lit is one file:** FP's engine starts cold and makes too little torque; warm it slips in first from 3.8 to 5.4 s. Run cold, my probe reads 0.00 too. LOW: the case's "dark" is therefore of cold engines.

### `d-clutch-state-tel-v4` (read 13:21 UTC, 31 Dec): GO

**`b9163b473aa96bd91026fbf3df43b29161542f74217670128665220811063b21` (`sim` 2fd31a1f), in place of v3.** The MEDIUM and the three LOWs are mended.

- **The second clock, at 2.25 s and not my 2.0:** right, the high-rev six's longest closing is 2.04 by D. My 38 on both models, warm: said after an upshift on 7 of 76: the four rotary rows of before and the side-port's, the flat six once, and now the V12. No other everyday shift.
- **THE V12: 0.39 s OR 4.9? BOTH, AND THE ENGINE'S HEAT IS THE DIFFERENCE.** From a WARM engine my run says it for 0.15, 1.26 and 3.49 s after its shifts into third, fourth and fifth, **4.90 s in twenty.** From a COLD start 0.37 s, D's figure: cold it slips less (to 1.6 to 2.8 s after a press, for 5.7 in fifth warm). The clock is not at fault and the slip does not fall under 3. The application starts warm, so 4.9 is what a person sees. LOW: D's sweeps, like FP's case, drive cold engines, the kinder half.
- **A superbike's rider easing the clutch for the rear's grip** is a closing (`eased`), and its case is red without it.
- **The breaks:** seven red in the day's cases (the sign on either car, the helper's and the rider's exceptions, the manual's lever, the state left when not driven, the clock out or at 1 s), 50 for 5 rad/s red in the word's own case. Two are held by no case yet: an automatic's and the reference car's "reverse", which come with `d-reverse-stays`.
- **By night** the two sweeps pass here. LOW: the two rotaries' pull-aways are held to bands of half a second; a bake may move them.

**The tier and `asan` on v3 with FP's light over the round:** 1,122 of 1,123, `host.sim.bakes` alone red, on the keys; `ui.` under `asan` 504 of 504. Not run again on v4: `vspec.fm` and `bike.fm`'s word alone differ.

### `fp-clutch-light-warm` (read 13:39 UTC, 31 Dec): GO

**`24a077321465262877b2c75cd1bc8595361b5322c5db9252127dad102e310839`, tests alone, over `fp-clutch-light-v2` on D's v4.** My LOW is mended: the case drives warm engines, the V8's true slip in first is in it, and by night the V12's on the reference's car (1.39 s of 14).

- **Run here:** 0 warnings, lint ok (778), `ui.` and `docs.` by day 505 of 505, both cases green, the night's among them.
- **Breaks:** D's first law red by day (hot hatch 2.11 s, roadster 1.75) and by night; D's 5 % without the second clock red by night (the V12 dark). The slip's sign on the vehicle model passes here, no lit car being on it; D's own case holds that.
- Not run by me on it: the whole tier, `asan` (FP's run).

### `fp-clutch-light-warm-v2` (31 Dec, 14:50 UTC): GO

`1147e98e0f15b936abf53cdea8533d97891ee8054c516ebe270b15a106f94ce5`, in place of `24a07732`: the case byte for byte, and `build.car.slip` has an entry of its own (`ui.build.car.slip`, there in the configured list).

## 58. D's starter, truck sounds and reverse, and the clutch's day entry (written 14:56 UTC, 31 Dec)

### `d-clutch-case-day-v2`, for B: GO

**`0e470220464ee72c44b9837ff943fae987e7400490c76da53f4b6cde9ba30b03`, over `d-clutch-closing-v3` and its lows.** `ClutchHoldTest.cpp` alone. Seven cases go to the night by their tag, their bodies unchanged; four short ones are new.

- **Times here, alone:** `vehicle.clutch` 23.5 s; `vehicle.clutch.nightly` 189.5 s, green.
- **Twelve breaks of the closing on the day's cases alone: twelve red** (the first and the second filing; v2; the law before it; the lever's half; the pedal; the fall at the lock; the guard at 0.3 s and stepped; the ramp at 0.05 and 3 s; the helper on the estimate). The third form green.
- What the day no longer holds: the shifts the same to the sample as before v2. It asks the capacity to 0.5 N m.
- **The entry's 90 s was my miss too:** the times stood in my tiers and I did not hold them to the rule.
- Not run: the whole tier on it, Windows, macOS.

### The three for the next `sim` window, over `d-clutch-state-tel-v4`

**`d-starter-own-clutch` `71ea0a1973f86a0d6dd3cd9545e0918c5d7b06e3e33ac4f1feb83f9b2a49d44b`: GO. `d-truck-sounds` `cd7b628579200a87f2ba28774ab7437c03609849248710b4bb449a6614d34724`: MY GO OF 14:08 TAKEN BACK, it breaks a standing case. `d-reverse-stays` `cb741302958357b291e4333e3943e2ecb1d87470842f0adc7f53ccd2cf1a8b24`: GO on its difference; it is laid again over the sounds' next form.**

- **THE WHOLE DEFAULT TIER on the stack with FP's light: 1,126 of 1,128.** Red: `host.sim.bakes`, on the keys; and **`listen.another package's source heard from its place: Listen::extra`** (`ListenerTest.cpp:532`, `CHECK( off < -250.0 )`): it holds "dropped in model 0", the law that the truck sounds change. The case has to be restated in the same patch. I had given the GO by reading and by breaks, before my tier, and had not looked for who else held the law.
- **The starter:** six breaks red (the ECU's half; the bike; the sequential; an automatic let through; in the null's rows the reference's car). A start with a gear in and the pedal floored drives off at once: 29 km/h three seconds after the key.
- **The reverse:** seven breaks red. My own drive on nine boxes: floored backwards for 8 s, a forward gear asked while it runs back at up to 89 km/h, floored, stopped, off, started: nothing stalls, nothing passes the limiter, nothing is not finite.
- **THE TWO STATED DEPARTURES FROM `sim/ref`, each taken out alone as its page says: TRIED.** The null's six new rows stay the same to the bit either way; only the record's own lines go red.
- **LOWs:** the reference's car refusing reverse past its redline is held by no case; `ref-starter-paddles.patch` names `RefCarTest.cpp` for the record, which is in `NullTest.cpp`; the sounds' case passes at three times the gain and with the right channel silent, and nobody has listened to the level.

## 59. `d-truck-sounds-v2`: no go, waiting for v3 (written 15:56 UTC, 31 Dec)

**`6b8419b65d0aa26f68931558399bcba66bc6c1d690c096388b7a5a641f91d6be`, `sim` e753694c. NO-GO as filed. L found it and is right: the older listener's gain by view was set at the EXHAUST view alone. Both my readings of these sounds were at that view too, and missed it.**

MEASURED at the five views: each sound over that listener's own idle, the older less the newer, dB, the mean of the channels; the 15 litre six / the diesel V8 / the mechanical one.

| view | valves, v2 as filed | valves, L's row (0.22, 0.24, 0.20, 0.12, 0.21) |
|---|---|---|
| EXHAUST | -7.8 / -5.2 / -5.4 | -5.6 / -2.4 / -1.7 |
| REAR | -2.8 / +2.8 / +0.3 | -2.5 / +3.2 / +0.7 |
| SIDE | +1.2 / +3.1 / +1.6 | +0.7 / +2.6 / +1.2 |
| BAY | +3.1 / +3.4 / +1.8 | -1.1 / +0.3 / -1.0 |
| CABIN | **+13.9 / +22.6 / +18.4** | **+12.1 / +20.2 / +14.9** |

- **HIGH: the cabin.** L's first row does not mend it (its later one does: below). With 0.03 for the cabin in place of 0.21 the valves stand at -3.6 / +5.7 / -1.9 and the purge at -3.8 / +5.5 / -2.0. The grind, by the starter's row, is over there too: +3.4 / +13.7 / +11.3. The numbers are L's to choose.
- **HIGH: the output is a blunt reading.** What follows the mix squeezes it: at BAY twice the gain moves the valves by 0.5 dB, and a row 24 dB lower on the path by 4. A level case at that view on the truck's output would pass almost any gain; the balance by view has to be held on the path, in `ListenerTest`.

What stands:

- Applies plain. `d-reverse-stays` (`cb741302…`, the same sum) goes over it, its difference byte for byte the one I passed.
- `[trucksounds]` with its night case green, `[reverse]` green. The release at the first START is gone at both listeners.
- **Fifteen breaks, eleven red:** the gain at two and three times and at half; the left, the right channel out; the purge, the valves lost; the parking brake remembered as set, as off; the engine's line out; the pedal taken as full.
- **LOW, four that fail no test:** the found pedal not taken (READ: the system switched off with the pedal down and on again with it up would hiss); the service brakes' hiss lost; the spring brakes' setting exhaust lost; the purge and the valves both 6 dB down at their source, since the case reads one listener against the other.
- **The nights on the stack** (the starter's, these sounds and the reverse over the light): the vehicle's, the bike's, the diesel's and the listener's, **25 of 25 passed**. Four at a time and with other work beside them: `vehicle.clutch.nightly` 524 s, `vehicle.neutral` 280 s, `vehicle.road` 136 s.
- NOT RUN: the whole default tier on v2. I stopped it when v3 was announced; v3 needs its own.

### L's second rows, and why the grind and the hiss part in the cabin (16:11 UTC)

(The table above first named REAR and SIDE as SIDE and FRONT; corrected here.)

- **L's rows on the source** (EXHAUST, REAR, SIDE, BAY, CABIN; the axle and the right 0.72, 0.47, 0.49, 0.41, 0.34), tried in a copy: the valves in the cabin stand at +2.5 / +11.8 / +4.2 and the purge at +1.9 / +10.9 / +4.1. My 0.17 was too low. The cabin's output is linear there; the squeeze is at BAY. LOW: the V8 truck's +12 is its own, not traced.
- **The grind with L's first row for the gearbox** stood 18 to 30 dB under the idle in the cabin, 1.5 to 10 under the newer listener.
- **The gap between the grind and the hiss in the cabin follows the SOUND's SPECTRUM. MEASURED**, one gain for both, at a tenth of v2's:

| older less newer, CABIN, dB | the valves | the grind |
|---|---|---|
| as they are | -0.1 / +9.2 / +1.6 | -13.7 / -4.8 / -12.6 |
| the grind through the valves' high-pass | | **-0.5 / +8.5 / +0.5** |
| the valves without their high-pass | **-12.6 / -4.1 / -11.9** | |
| the grind made steady | | -13.8 / -4.6 / -12.4 |

  From the other's place either moves by 0.5 dB or less. The newer listener's cabin takes the floor's sources through a low-pass that passes the grind's lows; the older has none. A rig that measures the path has to send the grind's own noise. L's interim 1.08 for the gearbox in the cabin is what these figures ask (1.07).
- At EXHAUST the high-pass changes nothing; the place moves the grind by 5 dB. The other views were not cut apart.

### At which level the output may be read (16:34 UTC)

MEASURED: five views, both listeners, the three trucks and the tractor; each sound at gain 1, then its source scaled in `engine.fm`. Straight is +20 dB for ten times.

- **`sound.level` -24 is not enough.** From a tenth to 1 the worst truck reads, older / newer: the grind 19.1 / 19.8, the valves 17.8 / 17.7, the purge 15.5 / 15.2. Twice the gain moves the older listener's purge by 0.4 to 4.7 dB at EXHAUST, REAR and SIDE and by -0.2 to 1.7 at ENGINE: a 2.5 dB band lets it pass.
- **-24 with the source at a tenth is straight:** 19.7 to 20.0 from a hundredth to a tenth, at every view, for every sound, at both listeners. A case has to read there.
- (SUPERSEDED by the warm table below: these were read cold, the channels averaged in dB.) **The gains on the source that match the newer listener, read there** (the mean of the three trucks; in brackets half the spread between them):

| | EXHAUST | REAR | SIDE | ENGINE | CABIN |
|---|---|---|---|---|---|
| grind | 0.81 (1.7 dB) | 0.64 (3.7) | 0.72 (2.4) | 0.96 (1.7) | 0.84 (4.6) |
| valves | 1.57 (1.8) | 0.79 (3.7) | 0.78 (2.7) | 0.73 (1.6) | 0.17 (4.7) |
| purge | 1.76 (1.6) | 0.81 (3.7) | 0.83 (2.5) | 0.71 (1.6) | 0.17 (4.7) |

- The valves and the purge ask one row within 1 dB: they are one noise. The litre six alone asks 1.27, 0.26 and 0.26 in the cabin.
- One row cannot hold 2.5 dB against the newer listener at REAR and in the CABIN: the V8 truck stands 5 to 9 dB from the other two there.

### The rows by the one protocol (17:01 UTC)

The lead's ruling: warm, 10 s of idle, 48 kHz, drive mode with the gear out, both channels' energy, `spec.sound.level` at -50 written into the instance. MEASURED; read again at -24 with the source at a tenth, the two agree within 0.3 dB in the mean.

| gain asked (half the three trucks' spread, dB) | EXHAUST | REAR | SIDE | ENGINE | CABIN |
|---|---|---|---|---|---|
| grind | 0.80 (2.1) | 0.66 (3.4) | 0.92 (3.0) | 1.07 (0.4) | 0.74 (5.1) |
| valves | 1.54 (2.1) | 0.78 (3.4) | 0.94 (3.0) | 0.79 (0.3) | 0.14 (4.5) |
| purge | 1.68 (2.1) | 0.80 (3.4) | 1.01 (3.0) | 0.77 (0.3) | 0.14 (4.4) |

- **Warm or cold matters:** the litre six's grind in the cabin asks 1.27 cold and 0.83 warm. The application starts warm.
- **The cabin's grind no quieter than the newer listener on any of the three** asks about 1.24, by the mechanical truck; the litre six is then 3.5 dB over and the V8 10.
- **L's figures at ENGINE parted from mine by 2 dB by the idle:** the sounds agree within 0.5 dB at both listeners; L's idle was read one second after the starter let go.
- **`sound.level` as a parameter is clamped at -24;** -50 has to be written into the instance.

## 60. `d-truck-sounds-v3`, replaced before a verdict, and the rows in dB(A) for v4 (written 18:27 UTC, 31 Dec)

**`60529e3ef7e7b012bcc33aa565df918f3bb045bb4660c34918bb84e70fedf73b`, `sim` 4cf4e918: NO VERDICT, REPLACED.** VER-G heard the cabin too loud and too bright: the table in plain energy, mine too, let the truck's rumble hide the hiss. The rows are now set in dB(A).

- **v3 as filed:** no warning, lint clean, the whole default tier 1,130 of 1,131 (`host.sim.bakes`, the keys); `d-reverse-stays` over it byte for byte. Twelve breaks on the night's litre six: eleven red, the twelfth the cabin's grind at 1.24, inside the range left to the ear. On the day's path pins every break of the older listener's gains is red.
- **Times at -j4:** `vehicle.clutch` 252 s, against 90; v3's night cases add 329 s to `vehicle.clutch.nightly`. `d-window-cases` has to take both.

**My two readings in dB(A)** (warm; the standard's analogue curve as a gain on the spectrum; the loudest tenth over the idle's loudest tenth; twice the source +6.02 within 0.001 on the first reading, the second not doubled). What the three trucks' mean still asks of D's scratch rows (`sim` 7a10c594), dB(A), after 10 s of idle and after 12:

| | grind | valves | purge |
|---|---|---|---|
| EXHAUST | -0.4, -0.7 | -0.8, -1.1 | -0.1, -0.4 |
| REAR | +0.2, +0.1 | -0.4, -0.4 | -0.4, -0.4 |
| SIDE | +0.3, +0.2 | -0.3, -0.4 | -0.3, -0.4 |
| ENGINE | -0.3, -0.3 | -0.8, -0.7 | -0.5, -0.4 |
| CABIN | -1.3, +0.2 | -0.8, +0.8 | -0.4, +1.1 |

- **The rows are agreed:** the mean of the two readings is within 1 dB(A) everywhere.
- **WITHDRAWN (section 61: a click of my own at the window's edge). MEDIUM: one truck's figure at the wheel is worth 2 to 5 dB(A).** The grind there, older less newer, at 10 s and at 12: the litre six +1.9 and -3.1, the V8 +3.2 and +5.6, the mechanical -1.5 and -3.1. The idle's loudest tenth moves. "No truck more than 2 dB quieter" holds at the case's moment, not as a law.

## 61. `d-truck-sounds-v4` (written 19:44 UTC, 31 Dec)

**`2ddec8667edcecef81c39c60501f186d1320f32c5195ded585fd5e513d6f1d32`, over `d-starter-own-clutch`, `sim` c32df4bc: GO, with `d-window-cases` in the same window. `d-reverse-stays` (`cb741302…`) goes over it byte for byte: its GO stands.**

- **The rows by digit** are those agreed in dB(A). Read again clean, the three trucks' mean stands within 0.8 dB(A) of the newer listener at the four outside views and at the wheel, but for the grind there, +1.1 to +1.3, by the lead's ruling.
- **The whole default tier on the stack: 1,131 of 1,132.** Red: `host.sim.bakes`, on the keys, until P's tables are baked. No warning, lint clean. The three `[trucksounds]` night cases green, 302 s together. The other nights were run on v2's stack, not again.
- **Bit for bit:** the litre six and `first`, five views, both listeners, with and without the patch: the only renders that differ are the truck's three sounds by the older listener.
- **Eleven breaks on the cabin's floor and its road, ten red by day:** the filter out, at 400 Hz, at 1,000 Hz; the exhaust's own filter shared; at every view; its tail cut; ringing for ever; laid on the output; `finite` out; the grind's row at 1.5.
- **LOW, the eleventh:** the road not emptied on leaving the cabin fails no test (READ: a few ms of an old ring on coming back).
- **LOW, standing:** the V8 truck's refused gear at the wheel, 5.3 dB(A) over the newer listener's.
- **Times at -j4:** `vehicle.clutch` 270 s against 90. `d-window-cases` cures it, and the window does not land without it.
- **Why my per-truck figures parted from D's by 5 dB(A):** I cut my second of idle out and weighed the piece; the rumble stopping dead at the edge is a click. Weighed whole, or with the edge tenths left out, the litre six reads +0.1 and -0.1 at 10 and 12 s, the V8 +5.3 and +5.4, the mechanical -1.4 and -1.9. D's medians are right.
- NOT RUN: Windows, macOS, `asan` (no `ui/` file is touched); an ear is VER-G's, not mine.

## 62. `d-window-cases` and `d-signed-speed`, the end of the next `sim` window (written 23:48 UTC, 31 Dec)

Laid over 185d5759 in P's order: `d-clutch-state-tel-v4`, `d-starter-own-clutch`, `d-truck-sounds-v4`, `d-reverse-stays`, then these two. All plain; `sim` 4eb22308, then c9aec5a3, as their pages say.

**`d-window-cases` `70d8deae9b4e8e91106abbe6dc36e899410d8b4775882ddab8a1e4a4c1bac87d`: GO.**

**`d-signed-speed` `c3b26c839ffd5ac30d330a1b1d2935e6004f03b127a573330d8b425f8b5f5410`: GO.**

- **The whole default tier on both: 1,136 of 1,137.** Red: `host.sim.bakes`, on the keys. No warning, lint clean.
- **The entries, seconds here:** by day at -j4 `vehicle.clutch` 25, `.word` 28, `.reverse` 27 (one entry of 270 before). By night, one at a time: 173, 148, 139, 179, 210, all passed. The vehicle's 113 cases: none lost, none in two entries.
- **Seventeen breaks** of the reverse, the word, the refusals and the air: nine red by day, seven by night, among them the four of mine that no case saw on the sounds' second form and the reference car's reverse past its redline. The one left (the reference's car asked for reverse again while it is in it and runs forwards) I hold unreachable, READ.
- **The signed speed:** four more breaks, three red by day (the way taken from the gear, km/h, a lagging value). The fourth, `car.v` for `speedNow()`, reads the same on every car the case drives. Nothing in `sim/` reads the field, and the sound is the same to the bit with and without it on the litre six, the V8 and the 600, 120 renders standing at idle (the driven ones are D's, 36 of 36).
- **What the day no longer holds,** by night only now: the over-rev on the way into reverse; the word's 2.25 s clock on a drive (its arithmetic stays by day in "clutch word: over 5 rad/s"); the levels of the trucks' sounds on a truck (their gains stay pinned by day on the listener's path).
- **LOW, words:** `TruckSoundsTest.cpp` still says "one truck's moves by 2 to 5 dB(A) with the moment (VER-E)". I withdrew that (section 61): some 0.5.
- **Seen, not theirs:** four other day entries stand over 90 s at -j4 here: two of `core` (183 and 136), `listen.sim` 98, `exhaust.engine-2` 93.
- NOT RUN: Windows and macOS, so the slow runners' seconds are D's arithmetic; the other packages' nights; `asan` (no `ui/` file is touched).
- **The LOW IS CLOSED (23:51 UTC) by `d-truck-sounds-words` `fdbd7a77857cf0b3986e9e620a6669c55e0c385e5df163c918fef4d1d013f3f7`: GO.** Two comments in `TruckSoundsTest.cpp`; with the comments taken out the file is the same to the byte. Laid plain behind `d-window-cases`, `d-signed-speed` plain over it (`sim` c9aec5a3). Its figures (up to 1 dB(A), 2.5 on the mechanical over the bay, by five moments) are D's; my two moments do not part from them. No tier run for it.

## 63. `s1-one-player`, for the push after the window (written 04:18 UTC, 1 Jan)

**`4567d69732ce10728a4fd7aa32d5401338e7210c50affc22e945951985a346d9`, tests only: GO.** Laid plain over the window's order from 1 to 18 (`sim` 9ed65767). Old and new test programs built from the trees just before it and with it; no warning, lint clean. Everything below by my own runs, MEASURED where not said.

**1. Does any case now depend on what ran before it? None found.**

- `exhaust.engine-2` (16 cases), `exhaust.harness` (29), `core: the engine's cases` (84): old in the declared order, new in the declared order, new in Catch2's random order with seeds 1, 2, 3. All green; **every printed line the same**, but for three cases that print a stopwatch.
- The 22 touched cases of the day, each ALONE in its process (the two of the bore brought back together), old and new: the same verdicts and lines; the 14 that live in a shared entry print alone what they print in the whole.
- Most of these cases print little, so I hashed every expression Catch2 expands, 1.07 million in `engine-2`: old, new, and new in random order the same, case by case. In the harness's random order two cases differ by one expression each: the check that the harness compiled moves to whichever case runs first. Neither is touched by the file.
- The three touched night cases, alone, old against new: 10, 228 and 22 lines, the same.
- **No two hold the player at once.** With a mark at each taking, no touched case has two of the shared benches alive; the takers of `keptPlayer()` one at a time by READING. Two cases that the file does not touch have: "item 15: the air box's air is the stated air's" and "custom on with the Spec's own geometry". So they stood before.
- Why it holds, READ: `EnginePlayer::reset` zeroes the whole instance, puts the Spec's defaults and the controls back and runs `init`; FMinus's `malloc` gives zeroed memory, so nothing comes back through the heap.

**2. A case that compiled to test the compile: none is handed the shared one.** No touched case reads an error's words or counts compiles. The one whose subject is a fresh player, EngineTest's "a kept player reset is a fresh player, to the bit", keeps its own.

**3. Five breaks in `sim/`, old against new over the touched entries: the same cases red, every other line the same.**

| break | red, old and new |
|---|---|
| a sign: a re-aimed ramp takes its rate the wrong way | the ramp re-aimed mid-way |
| a constant: the heat released counted 1.1 times | the bangs' books; a burn in the pipe releases its heat whole |
| a line dropped: a re-aimed ramp keeps its old rate | the ramp re-aimed mid-way |
| a fallback lost: a throttle size set back to 0 keeps the stated one | the intake size set back to 0 |
| a gate lost: the valve's switch acts with the exhaust model off | the valve's solve only under its model; the switch not heard, to the bit |

**4. Seconds here,** old and new: one entry at a time `exhaust.engine-2` 128 and 65, `exhaust.harness` 80 and 72, the bore brought back 94 and 36. Four at once: `core: the engine's cases` 284 and 244 to 260. S1's figures hold.

- **LOW: the proof the sharing rests on does not hold the controls.** With `controls_ = Controls{}` taken out of `EnginePlayer::begin`, so that one case's pedals and lever reach the next, both "a kept player reset is a fresh player" and the whole of `engine-2` stay green. The line is there today, and the older shared bench leans on it as much. Cure: in that case, let the first engine leave a pedal, a lever and a mode set. The same case with `instance_->reset()` out is red.
- NOT RUN by me: the whole tier (S1's, 1,171 of 1,171 by its word at 03:49), the nights the file does not touch, Windows, macOS.

### `s1-one-player-v2`: GO, the LOW closed (written 04:34 UTC, 1 Jan)

**`7baec63e2c4908af747cc042720eb5532533bc6c6d5d557fe1c40533430b4c45`, in place of `4567d697…`.** From the first form it differs in one case of `EngineTest.cpp` alone, "a kept player reset is a fresh player, to the bit". The first engine leaves all seventeen controls set (READ against the struct), and the next one's are compared with a fresh player's byte for byte. What I read of the first form stands.

- The case green; no warning, lint clean; `core: the engine's cases` whole, random order, seed 4: 84 of 84.
- **Breaks:** the controls not put back, red twice; one control alone kept (`strip`, which no sample shows), red; the instance not zeroed, red. The Spec's defaults left out of `begin` stays green, and is harmless: followed to its line, `applyBuild` sets them itself before every build.
- NOT RUN: its whole tier.

## 64. `n1-one-bench`: GO, and a guard for the bench's rule (written 05:19 UTC, 1 Jan)

**`9aa5e7fbe0b5b941ffae9ab44e63e6671c58fb49472d9bbbec0d195351b348e6`, tests only: GO.** The first bench of two cases ends before the second is made; braces, nothing else. Every expression of both, expanded, is the same before and after. Plain over the window's order, `s1-one-player-v2` and `g-rebuild-row-hold` plain over it; no warning. NOT RUN: a whole tier on it.

**Should the bench refuse two alive on its one player? Yes.** Today it says nothing: the second resets the player under the first. Tried in a scratch tree, NOT FILED; in `tests/sim/core/Engine.h`:

- a static count of the live benches on the kept player (a fresh one is exempt); `REQUIRE((fresh || live() == 0))` first in the constructor; the count raised as its LAST line, for a constructor that throws runs no destructor; lowered in the destructor; the copy deleted.
- **MEASURED:** the two cases as they stood before N1's file are both red by it. With N1's file, every entry of the four programs that use the bench (core, vehicle, listen, diesel), day and night: **179 of 179 passed.** So no other case breaks the rule, and the guard costs no case a change.
- It does not watch `test::keptPlayer()`, which hands out a bare pointer: there the rule stays a reader's.

### `n1-bench-guard`: GO (written 06:07 UTC, 1 Jan)

**`251072d53419d0bd7e11ac8b7b5c455a9b38097efbadb00fa3e7f4c120bd9c1a`, tests only, behind `n1-one-bench` and before `s1-one-player-v2`: GO.** All three plain over the window's order 1 to 18 (`sim` 9ed65767); no warning, lint clean.

- **It is the guard above, better placed:** the refusal stands in `Bench::shared()`, so a direct call of it (EnergyTest's) is watched too while a bench is alive; it throws, so a case can ask for the words. The count is raised as the constructor's last line, a fresh bench is left out, the copy is deleted.
- **Its words say what to do:** "two benches alive on the one kept player: end the first bench before making the second". Its comment names what it does not watch, `test::keptPlayer()` among it.
- **MEASURED:** the two cases as they stood before N1's braces are red by those words, and green with them. Core, vehicle, listen and diesel, day and night, all three files in: **179 of 179 passed.**
- **Eight breaks:** five red (no guard; refused only after the player is reset; the count raised first; never lowered; a fresh bench refused), one does not compile (the copy allowed).
- **LOW, two that fail no test:** a fresh bench counted; the count raised before the build is loaded, so that a build that does not load would leave it up. Either makes later cases red for nothing; neither hides a clash. Cure for the first, one line: a fresh bench alive while a kept one is made.
- NOT RUN: a whole tier on the three, Windows, macOS.

## 65. `ie3-combo-filter`, `main`'s red on Windows (written 09:08 UTC, 1 Jan)

**`ce4ab2467fb39f8285ffe74e18f76cc54020e6f402f90dd260db00c985a7ac2a`, over a2c92d63, tests only, three files under `tests/ui/build/`, tree 8f3a7846: GO.**

- **The same set, MEASURED:** of 307 builds the old filter and the new take the same 267. With the paths written in backslashes the new one takes the same 267.
- **On Windows the relative path is neither empty nor `..`** (READ; tried with Python's Windows paths, not with MSVC): the walk's entries are the folder's own spelling with names appended, and both slashes part a path there. The case's own check goes red on an empty one.
- **Breaks:** the backslashes not read, `/combo` a prefix again, only `findings` left out, the combo builds let in: four red, the last on the files and checks of the Windows log. **LOW:** the whole path searched in place of the part under the builds fails no test; it matters only in a checkout under a folder named `combo`, where the old filter left every build out.
- **Ran:** `ui.build.engine` green; `ui.build.*` day and night, 29 of 29 passed; the `ui.` entries under `asan`, 508 of 508; lint clean. NOT RUN: Windows, the rest of the tier.

## 66. `fp-gears-redrawn-sure`, the second red on Windows (written 11:18 UTC, 1 Jan)

**`0a568b8cafbea75682c6aa79e61a8662176a6ab06ad07a06f1b5a852e80b2705`, over 6fd0c711, tests only, `GearsTests.cpp` alone: GO.**

- **The lateness is now the case's own.** What the gate gives while shut is what `ServiceCar` gives while its answer is out: the last car, `current` false (READ against `PlayedCar.cpp`). The bound of two probes after the drag's last build is the service's own law: one being asked, and the last.
- **Eight breaks of `ServiceCar` and the page, six red:** the car always said to be current; `of()` waiting; the program before drawn; the answer not numbered anew; the drag's first build asked in place of its last; no gears shown while the answer is out.
- **LOW, the other two are one gap, and it was there before:** the page following a drag as it goes, by the answers to its middle builds, is held by no case. With those answers never shown, or with the page's key made of `current` in place of the answer's number, the old file and the new are green alike.
- **Under load:** eight at once beside eight busy loops, 69 of 69 green (34 `redrawn`, 22 `late`, 13 `program`).
- The `ui.` entries under `asan`: 508 of 508. No warning. NOT RUN: Windows; the tier (FP's).

## 67. `b-shared-sim`: the application's tests over one compiled simulator (written 11:35 UTC, 1 Jan)

**`fc9c09981516cdb1d89d6fddf4e51c6070d4c004304ec7772e0ad4db71e3da4d`, plain over 6fd0c711: GO.** One field and one line in `app/`, the rest tests.

- **Can one engine's state reach the next over the shared program? Not found, and by READING there is nowhere for it:** a `Sim` is written once as it is compiled; what runs is each host's own instance. Its one thing that changes is the claim of a program with checks, and no shared rig asks for those. The register of full-rate programs was the process's before, keyed by what the program is, and holds nothing when no one else does.
- **My own carry-over, harder than the case's, MEASURED in a scratch test:** an engine with every model switched on, driven flat out, 400 dials thrown to their ends, QUALITY changed there and back, **left alive and playing beside the next**; and a second, faulted by a held NaN until the simulator restarted it twice, alive too. The next engine each time: every parameter, and both channels to the sample, as an engine of its own compile. A bake in flight and the listener: READ, and by the bakes' own cases below.
- **The day's cases:** old 92, new 93, in the declared order; new in random order, seeds 5 and 77; each of the 93 alone: all green. 3,660 checks and 3,735, which is the new case's 21 and one for each of 54 rigs. 784 s and 337 s. **The five night entries, new: 5 of 5.**
- **The shipped road:** nothing outside the tests sets the field; no flag, settings key or script reaches it (READ). `tee-headless`'s start, rev and stop: the WAV the same to the byte, old and new, and the same sum as on B's page.
- **Breaks, new file:** the given program not passed on, red; a given program played cold, red; QUALITY carried to the next engine, red in three cases. B's own were not run again.
- **LOW:** with a program given, `Options::checks` is ignored without a word; the comment asks for a program without them. One REQUIRE in `loadEngine`'s road would say it.
- **LOW, older than the file:** with the application's engine loaded cold (`so.warm` false) every day case is green, old and new.
- NOT RUN: the window program (B's), the rest of the tier, Windows, macOS, `asan`.

## 68. `s1-tune-loads`, the page's half

**As renewed at 11:30, `b005c34f3c2cb4c7243c07f7fd3432b3fcb22bf0b6be9bd296789744efbf4792`, over `s1-cam-light-pedal` 7a7b59e4: NO-GO.**

- **HIGH, MEASURED: the throttle is dead on every engine with `ecu.model` 1.** The renewed file takes out of `ecu1.fm` the line that reads the pedal into the plate, and the comment under it. The plate stays 0. Flat out in neutral for 2 s: the V12 1,155 rpm for 8,924, the turbo four 1,040 for 6,867. S1's own two cases are red on it. `s1-cam-light-pedal` 7a7b59e4 alone is sound. Cure: leave that line, change only the declaration of `camLoad`.

**Its page's half, read on the first form `c19e992334dc851d67851bb3ea2c193e25cbc7a56791e5efc639a33501ac0fa0`** (the forms since change nothing of the page):

- The page lights the cam maps' cell at `ecu.camLoad`, and at `ecu.load` where a program lacks it. The trail and the slices go by the same point (READ).
- **MEDIUM: the exhaust cam's half is held by no case.** With its row put back to the load every case of TUNE is green. `ui.tune.camlive` asks the intake cam alone. Cure: the same question of map 4, its table given too.
- **Breaks:** the intake cam's row put back, no fallback, another name asked: red. **LOW:** the lift's row by the cams' load fails no case; `fp-tune-dots` draws that one.
- **READ, no finding:** the ECU reads the cams at the speed averaged over 35 ms and the page goes by the speed now; they part in a hard pull alone.
- The first filing failed lint at `combustion.fm:385`; the later ones are clean.
- RAN: `ui.tune.*` and `ui.build.tune*` by day, 12 of 12; the `ui.` entries under `asan`, 509 of 509; S1's two cases of the fields. NOT RUN: the tier; the fields are VER-F's.

## 69. K's two splits for window (B) (written 11:53 UTC, 1 Jan)

Laid at the end of (B) as P has it: fifteen files over 6fd0c711, tree 5a71c848, `sim` 4719dd24, P's to the hash. Both plain, tests only, each one `CMakeLists.txt`. No warning.

**`k-core-flips-split` `21399900900b9f558f84ce4561f78ac7a8694cea23ec345b553f4efb97e86bb5`: GO.**

- By the program's own lists: 99 cases are 85 and 14, none in both; the four day entries are the 141 of `[engine]~[nightly]` to the name. The two filters part the old one by logic, so a case added later cannot fall out between them (READ).
- Green: 244 s and 127 s alone, the same at -j4. **Known, K's own words:** the first still stands over the 90 s of 01-rules.

**`k-listen-shards` `2ede75c0c5e6549dd706a5e2b7272d7b310c5ce7f384e933f47774a319f9fd22`: GO.**

- The six shards, four cases each, are the 24 to the name. Green: 17 to 37 s at -j4.
- `--order decl` is needed: without it the shards take 9 cases twice and lose 9 here (K saw 5 and 5; it goes by the seeds).
- **LOW:** nothing holds that. With `--order decl` lost one day, or the count and the range parted, cases go unrun and every entry stays green. The application's shards have `shell.app.entries` for it; `listen.sim` has no such entry.
- NOT RUN for either: the rest of the tier, the nights, Windows, macOS.

## 70. TUNE's live dots: `s1-tune-loads` mended, and `fp-tune-dots` (written 12:06 UTC, 1 Jan)

Laid over 6fd0c711 with `s1-cam-light-pedal` 7a7b59e4, all plain, `sim` 1c051db3. No warning, lint clean.

**`s1-tune-loads` `62fbb3267ee34a2c36bc9dcf1b0100e407c20b523571fef4ee488377aa6248b3`, in place of `b005c34f…`: the page's half GO.** The NO-GO of section 68 is closed: the line that reads the pedal into the plate is back, and flat out in neutral the V12 reaches 8,924 rpm and the turbo four 6,867, as with the light-pedal file alone. S1's two cases are green. The fields are VER-F's.

**S1 filed it once more at 12:04, `0e653d93928b09df8db3bff9820655a9b3f87188d8d1be9d039d2290be4afbb3`: READ against 62fbb326, NOT RUN.** Tests alone differ: `ui.tune.camlive` now asks the exhaust cam too (`CHECK(lit(4) == 1)`), which is the cure for the MEDIUM below, and a new case holds the throttle to the pedal's map. My GO on the page is for 62fbb326's run; on this form it waits for one run of its two cases and the break.

**`fp-tune-dots` `1fa18590afd3519b5c96a9a21a25b6b2113a692fa78b3f96048af91f40ac7866`: GO, with S1's 0e653d93 under it once that is run; over 62fbb326 the MEDIUM below stands open.**

- Its case asks the running engine: the lit cell alone is raised, and what the ECU has from that map must move. That is the right question.
- **MEDIUM, MEASURED, for both files: the exhaust cam's dot on a light pedal is held by no case.** `build.tune.dots` holds the pedal to the floor, where the cams' load and the manifold's are one; `ui.tune.camlive` asks the intake cam alone. With the exhaust cam's row put back to the load, the fault that the two files mend, every case is green. Cure: the cams' two rows of `build.tune.dots` at 1,000 rpm and a pedal of 0.15; or map 4 in `camlive`, its table given.
- **Ten breaks of the page, five red:** the intake cam by the load, the lift and the lambda by the spark's load, the spark by the load, the speed across wrong.
- **LOW, the other four:** the lift by the cams' load (the same cure holds it); the knock limit by the spark's load, which the case's head says it fails under, but the spark is on its formula when it is asked; no floor under the gear (the cell is the same, the words say 0); a knock dot before any charge.
- RAN: the `ui.` entries under `asan`, 509 of 509. NOT RUN: the tier on either (S1's and FP's), Windows.

## 71. WHERE I STAND at the owner's pause (written 12:06 UTC, 1 Jan)

- **Done, and with the lead:** sections 65 to 69. **Done, not yet sent to anyone:** section 70. By the lead's word of 12:02 I send no message; this page is the word.
- **Nothing of mine is running.** No run was cut short but one: at 11:05 my load test of `fp-gears-redrawn-sure` was stopped for its slowness and made again with a count (69 of 69).
- **Owed to the lead, S1 and FP:** section 70's word, unsent. To nobody else.
- **Next step, when the lead says go:** `s1-cam-light-pedal` 7a7b59e4, `s1-tune-loads` 0e653d93, `fp-tune-dots` 1fa18590 over the base of the day; run `ui.tune.camlive`, `build.tune.dots` and the cases of `MapLoadsTest.cpp`; then the exhaust cam's row put back to the load, which has to turn `camlive` red. Some ten minutes. Then the queue is empty.
- My trees are clean. No watcher, reminder or wake-up of mine is set.
