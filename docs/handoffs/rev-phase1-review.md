# The review of phase 1 (REV): findings and what became of each

*Kept by the lead. REV is a read-only session that read everything phase 1 of the FunkGui 0.29.0 adoption changed
on `claude/funkgui-029` (17 Dec), for faults with a concrete scenario, before the owner runs it on a Mac and on
Windows. CONFIRMED: REV made it happen. PLAUSIBLE: the path was read end to end and not made to happen (most need
macOS or Windows). A mend is its owner's push; REV then checks that the scenario is gone and that the new test
fails when its line is broken. Started 19:51 UTC; this page as of 21:23 UTC. The review ended at 20:18 with nineteen findings and a list for the manual; REV stays as the checker of the mends.*

| # | What | Where | Kind | Owner | State |
|---|---|---|---|---|---|
| 1 | `shell.window.detached` and `.detached.minimised` can pass with a crash at close: "ok" is printed before the two windows close, and a PASS expression makes ctest ignore the exit code | `tests/shell/CMakeLists.txt`, `app/Main.cpp` about 1482 | CONFIRMED (a stand-in) | FG3 | MENDED `ae32cce` (20:13): no PASS expression, the exit code judged; an abort in the workspace's destructor and a SIGSEGV after the device closes each fail both. **REV's check (20:22): the mend holds** (a SIGSEGV delivered inside the App's destruction fails the test; no way found to pass while something dies at close). **REV corrects its finding:** in the real application a crash at close loses stdout's block-buffered tail, so the old PASS expression was NOT found and the test went red: red by buffering, not by design |
| 2 | `raise()` never restores a minimised window on macOS or Windows: SHOW does nothing for a minimised SCOPE window; a command key from SCOPE opens a dialog in a minimised main window | `app/Main.cpp` about 733, 1046, 1154 | PLAUSIBLE (SDL's and FunkGui's source) | FG3 | MENDED `4d2f201` (21:06): `bringForward()` restores a minimised window, then raises it (FunkGui's half is D-9); the nightly two-window test fails with the restore out. REV's check: holds (a maximised window is not un-maximised) |
| 3 | "a field has the keyboard" is the main frame's focus applied to keys from SCOPE's window: the car cannot be driven from SCOPE while a field in the main window is focused; undo there goes to the hidden field | `app/WindowEvents.h` about 54, 116; `app/Main.cpp` about 740 | PLAUSIBLE | FG3 | MENDED `4d2f201`: the failing case first; a focused field holds keys only from the main window while it has the system's focus. REV's check: holds. The undo half WITHDRAWN by REV (FG3's run: undo and redo reach the document) |
| 4 | frames FunkGui draws from its event watch (a live resize) run without our `beforeTick` under `App`: during a drag on Windows the dials stand still and the driver's keys are not read. `DesktopHost` ran it there | `app/Main.cpp` about 778; FunkGui `HostWindow.cpp` 225 to 237, 1097; `App.cpp` 315 | CONFIRMED on Linux (20:39: the quick sweep's sixteen watch-drawn frames of 143, none with our `beforeTick`); FunkGui's: filed as D-8 | FG2 | sent 20:00, after its measurement |
| 5 | a dropped file or "Open With" opens over unsaved changes with no question; several dropped files open one over the other | `app/WindowCommands.cpp` about 187 to 202 | CONFIRMED (20:34: a dirty document, `openDropped`: opened, clean, nothing kept, no question; undo brings the fields back but not the typed notes or the name) | FG2 | sent 20:00, after its measurement |
| 6 | "Open With" cannot reach the application: no document type in the macOS bundle's plist; on Windows and Linux the path arrives as an argument and is refused as an unknown option | `app/Window.cmake` about 39 to 44; `app/Options.cpp` about 289 | PLAUSIBLE (macOS); the argument to be confirmed | FG2b | MENDED `ef55552` (21:04): a bundle document type (`public.json`, Editor, Alternate); a bare path opens that build. REV's check: holds. macOS and Windows proved only by CI's `plist:` and `open:` lines: to be read |
| 7 | Windows: a non-ASCII path from a drop or "Open With" is read in the ANSI code page and not opened (the file chooser's route too, older than this branch) | the path's conversion at `BuildDocument::open` | PLAUSIBLE (needs Windows) | FG2b | MENDED `ef55552`: a UTF-8 code-page manifest (the runtime has already converted argv before main). REV's check: holds on Linux; the Windows step fails if the manifest is not merged. Windows before 10 1903 ignores it |
| 8 | `--screenshot` can exit 0 having written nothing (the window closed first, or the write failed) | `app/Main.cpp` about 678 to 680, 1169 to 1176 | CONFIRMED (20:32: an unwritable path, the window closed by a signal: "error: no screenshot", then "tee-app: ok", exit 0) | FG2 | sent 20:00, after its measurement |
| 9 | F1's help is gone on the next frame whenever the pointer rests on another control (it nearly always does): F1 "flashes" | `ui/kit/gui/GuiPanel.cpp` 716 to 728, 405 to 413; `ui/kit/widgets/Board.cpp` 255 to 271, 56 to 61 | CONFIRMED (the shipped case rebuilt with a second button under the pointer) | FG4 | MENDED `6ebfb24` (21:05): F1 pins its help to the focus until a key, a press or the pointer moving. REV's check: holds |
| 10 | SCOPE's own window is placed off the display at a display scale of 150 to 200 % on Windows and X11: the fit compares a logical size with window units that are pixels there | `app/Main.cpp` 1057 to 1082; `app/DetachedWindow.h` 48 | CONFIRMED (Xvfb 6000x2160, scaling factor 2: 848 px off the right edge) | FG3 | sent 20:18 |
| 11 | (6's second half) a bare path argument is refused: "no option ...", exit 2 | `app/Options.cpp` about 289 | CONFIRMED | FG2b | MENDED `ef55552` with 6. REV's check: holds |
| 12 | the 1.5 s net ends a legitimate hold when the system's first key repeat comes later than 1.5 s (macOS's longest delay, GNOME's): `down` goes dead for the rest of the hold; START re-engages the starter; and the net counts clamped tick time, which stops when minimised | `ui/kit/gui/GuiItems.cpp` 1501 to 1505; `ui/ref/Strip.cpp` 108 to 117 | PLAUSIBLE. The net was the lead's ruling: restated (2.5 s in wall time; a late repeat re-arms and never presses; a held key released when the Panel loses the keyboard) | FG4 | MENDED `6ebfb24`: 2.5 s of wall time; a late repeat presses nothing; `keysLost()` in the kit (FG2 wires the window). REV's check: holds; a case for wall time against frame time is being added |
| 13 | code blocks in the chat: text past the mono face's set (an umlaut) or a tab shifts every later highlighted run off its text | `assistant/view/Markdown.cpp` 633 to 640, 452; `ui/kit/gui/ProseFace.cpp` 157 | PLAUSIBLE | FG5 | MENDED `ab0ee45` (21:08): every code glyph on the grid; a tab to the next stop of four. REV's own example did not fail (those letters are nearly a cell wide); "ÆŒÆŒ" did. REV's check: asked |
| 14 | invisible code points are drawn as marks ("[U+FE0F]" after an emoji, "[U+00AD]" inside a word pasted from the web), and a mark can be cut in half | `ui/kit/gui/ProseFace.cpp` 159 to 164; `ChatView.cpp` 166 to 172 | PLAUSIBLE (Inter's table checked) | FG5 | MENDED `ab0ee45`: Unicode's whole default-ignorable list dropped; no cut inside a mark. REV's check: asked |
| 15 | holding Space on a closed text field (Save as, Notes, Search) opens it and the first repeat types a space over the whole selected name; inspector rows act on every repeat (older) | `ui/kit/widgets/Basic.cpp` 473 to 477; `ui/kit/inspect/FieldInspector.cpp` 1437 to 1488 | PLAUSIBLE | FG4 | MENDED `6ebfb24`: the repeats of the press that opened a field are swallowed; an inspector row acts once. REV's check: holds (in a real window too) |
| 16 | a close with unsaved changes while another question or the key dialog is open: the close question is queued and not shown, the close button seems dead, a second click closes with nothing kept | `app/WindowState.h` 63 to 83; `AppFrame.cpp` about 1295 | PLAUSIBLE (needs a keep that fails) | FG2 | sent 20:20, after its measurement |
| 17 | a second key takes over a held key's hold (Space held, Enter tapped: the hold ends); a keyboard release ends an accessibility press's hold; closing the window while Space holds START leaves it held | `ui/kit/gui/GuiItems.cpp` 1534; `ui/ref/Strip.cpp` 110 to 123; `GuiPanel.cpp` 782 to 791 | PLAUSIBLE, low | FG4 | sent 20:20 |
| 18 | the gate before a frame's work is "a window is not minimised", not "a window ticks this turn": the work runs on turns where no Panel ticks (main minimised, SCOPE not due) | `app/Main.cpp` 674, 785 | PLAUSIBLE, low | FG2 (with 4) | sent 20:20, after its measurement |
| 19 | three tests prove less than they say: one tests its own copy of Main's wrapper; one asserts only that the main window was shown; the windows' destruction order is pinned by nothing, and the page says `panelGoing` closes the detached window, which it does not | `tests/shell/app/DetachedKeysTest.cpp` 57 to 65; `tests/ui/views/DetachedTests.cpp` 213 to 214; `app/Offline.cpp` 370 | read | FG3 | sent 20:20 |
| - | options that do nothing silently (`--detached-shot` without `--detach`, `--info --screenshot`, `--resize-quick` without `--resize-sweep`) | `app/Options.cpp` | small | FG2b | started 20:00 |

**Found on the way, by FG3 while mending 1, ours and mostly older than phase 1 (20:15 UTC):** the same shape in
every other window test with a PASS expression (`shell.window.gpu`, `ref`, `plain`, `first`, `last`, `edits`,
`stage.cold`, `twostage`, `wake`, `info`; and today's `fullscreen`, `resize`, `resize.edge`, `resize.notrun`,
`resize.full`, `post`): ctest ignores the exit code, and the last good line is printed before the window, the host
and the frame are destroyed. The older ten are on `main`: FLK closes them on the integration branch in its patch
(the runner prints the exit status after the program has ended; every PASS expression ends on it). Today's six are
FG2's on the trial branch, after its measurement.
**Corrected at 20:22 by REV's own trial:** those tests are red on a crash at close today, because the unflushed
tail of stdout is lost with the process; they would turn green the day anything flushes after the last good line.
Judging the exit status is still the right form; the urgency is LOW, and both sessions do it last.

**Found on the way, by the pilot's host session (UI-P1a), ours and older than phase 1:** a press through
`AppFrame::a11yAction` never reaches a stage or the inspector: `Panes` tags its panes' ids at bit 28 and up, and
`Board::a11yAction` treats any id at or over 2^24 as one of the frame's own items and drops it. On `main` too; no
test pressed through the frame. The lead read both functions and agrees. Mend: a commit of its own on the trial
branch with cases on a present workspace and on the inspector; the lead carries it to the integration branch.

**Checked by REV and found sound (not findings):** a key's release following its press across the two windows; the
close guard on a double close and on Cancel; quitting with SCOPE's window open; detaching twice; a build reloaded
while detached; the shutdown order (the App before the frame); the resize sweep cannot pass vacuously but for its
deliberate NOT RUN; the UTF-8 decoding (overlong, surrogate, truncated: no read past the end); backspace erases a
whole sequence; Inter's checksum cannot be skipped at configure (a change to the cached file after a configure is
embedded without a new check: low); the face is embedded, so it cannot go missing at run time; `build.yml`'s counts
(12 and 8) fail loudly on any later test.

**The manual (REV's list; session DOC, started 20:20, documents only, on the trial branch):** F1, F11 and "a held
key presses once" in `docs/manual/controls.md` and `docs/controls.md`; SCOPE's own window in `docs/ui/scope.md`;
the machine's options (`--screenshot`, `--resize-sweep`, `--resize-quick`, `--detach` and its three) in
`docs/controls.md`; prose in Inter and the "[U+XXXX]" mark in `docs/manual/claude.md`. Held back until their mends
land: the drop and "Open With" (`docs/manual/build-files.md`: FG2b, FG2), SHOW on a minimised window, how long F1's
help and a held key last.
