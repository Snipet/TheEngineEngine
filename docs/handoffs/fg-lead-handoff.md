# FunkGui 0.29.0 in TheEngineEngine: the lead's handoff for phases 0 and 1

*17 Dec 2026. The owner's request of that day, in phases; cards in `docs/plan/fg-funkgui-029.md`; each package's own
page is `docs/handoffs/fg0-pin.md`, `fg0b-app-tree.md`, `fg1-keys.md`, `fg2-app-window.md`, `fg3-detached.md`,
`fg4-keys.md`, `fg5-fonts.md`; FunkGui's faults and gaps are `docs/handoffs/funkgui-0.29-findings.md`; the proposal
for phase 2 is `docs/plan/fg-phase2-proposal.md`.*

**Where it lives.** Branch `claude/funkgui-029` only. Its FunkGui pin names `4195214`, the head of FunkGui's draft
pull request 39, which is not on FunkGui's `main`: so nothing here is merged into the integration branch or `main`.
(The pin first named `b9690f4`; the pull request's head moved at 12:26 UTC, the lead saw it at 16:59 and re-pinned
at 17:23, `5ab5274d`: five commits, fixes to the live resize and to transitions. Every test named below passes
again at the new head, in the lead's trees and on CI's three platforms; each package was broken once, at the first
head, and phase 0's figures of cost were measured there.)
When that pull request is merged: re-pin to the commit of FunkGui's `main` (both pins: `cmake/TeePins.cmake` and
`ui/CMakeLists.txt`), run the tiers, then merge. The integration branch and `main` are untouched but for documents.

**Phase 0: the pin moved, nothing else changed.** At the pin exactly one file failed to compile
(`ui/kit/gui/GuiItems.cpp`: three switches over `funkgui::Key`, now with a `default:`). No golden was re-blessed: all
211 frame fingerprints held. Whole default tier 640 of 640 at 0.28.0 and at the pin (three machines). CI on the pin
commit alone (`cbda3525`, run 50056791470): Linux, macOS and Windows green; the packed application runs there on
"FunkGui 0.29.0" (Metal; Direct3D 11) with `faults=0`. Cost (compiler cache off): the test library that carries
FunkGui's sources 11 s -> 26 s; the application 240 s -> 257 s; the binary 85.3 MB -> 86.5 MB. The package gains
`stb-LICENSE.txt` and `nanosvg-LICENSE.txt` with no change of ours. Every frame a test draws now requires
`PrimList::rejected == 0` (`tests/ui/Frames.h`, `TEE_DRAW`; a scan test fails a bare draw), and so does
`tee-headless --shot`; no present frame of the application had a rejected call.

**Phase 1: taken.**
- **The application on `desktop::App` and `Window`** (FG2): the same window tests as before; the window's title
  ("<build name> * - TheEngineEngine"); a close that stays silent and asks only when keeping the unsaved changes
  fails; a build dropped on the window or given by "Open With"; `--screenshot` (what the GPU drew) and a resize
  sweep, both also run by CI on macOS and Windows (the sweep fails if it resizes nothing); F11 full screen; key
  releases on for the window; a key's release goes where its press went (a fault of ours, found by FG4, mended).
- **Keys in the kit** (FG4): a held Space or Enter lasts until its release (an explicit option; a press can never
  stick); a held key acts once on buttons, toggles, switches and dialogs; F1 shows the help of what has the focus,
  inspector rows included.
- **Prose in a proportional face** (FG5): the chat, the hover help and GARAGE's notes in Inter 4.0 (a pin of its
  own, `inter`: the upstream's variable face at its default instance, sha256 checked at configure, OFL shipped),
  UTF-8 kept whole, Greek and the common signs drawn, anything no face has shown as a visible mark; every figure
  keeps the bundled monospaced face, pixel for pixel. Eleven goldens regenerated, each group with its reason.
- **SCOPE in a window of its own** (FG3): an OWN WINDOW button on SCOPE's stage; one live SCOPE at a time; the
  driving keys act from either window; its close button brings it back.
- **The tests** (FG1): every key a test presses or types goes through the host and requires that none was ignored.

**Phase 1: left, and why.** `App::post()` for the worker's results: it draws a frame a post (finding D-5), against
our rule that an idle window draws nothing; our own wake stays, and the `post()` form is written and kept aside.
Pictures, gradients and shadows: the look is phase 2's third question. `HostServices::dpi()`: nothing here wants the
number. UTF-8 ENTRY in our text fields: FunkGui's line editor keeps ASCII (finding M-9); only the chat's own line
takes it.

**Proved by.** The lead ran every package in its own tree and broke each once; the list by test name is in
`docs/plan/STATUS.md`. The tip `78c776e` (FunkGui `b9690f4`): CI run 50093132652 green on Linux, macOS and
Windows. **The final tip `9d04273` (FunkGui `4195214`):** in the lead's trees, the re-pin alone passes `ctest
--preset dev` 663 of 663 with no golden changed and, built fresh the way CI builds (992 steps, no warning), the
default and the eight nightly window tests; the tip passes the twelve default window tests. CI run 50118125679 is
green on Linux (18:16; 663 of 663), macOS (18:33; 662) and Windows (18:56 UTC; 653), each built from the new head.
The resize sweep on the runners: Windows, down from 1280x800 to the smallest and back, 52 of 52 sizes
drawn; macOS, whose display (1024 points wide) is smaller than our smallest window, the WIDTH from 1100 to 1988 and
back past the display's edge, 52 of 52 drawn on Metal. A soak for the nightly tests rides FG3's push `dbe9169`
(FunkGui `b9690f4`): its result is the last paragraph of this page.

**What went wrong, and what it taught.** Twice CI went red on work that passed everywhere here: a build-order
dependency missing (the kit compiled before FunkGui's generated font header existed: only a FRESH tree shows it),
and a window test that ran a program CI's application step does not build (only building the way CI builds shows
it). Both were ours. "It builds" now means a fresh directory built with CI's own lines. Messages reach a package
only between its commands: a hold the lead believed lifted cost FG0 two and a half hours. The resize sweep on the
macOS runner "reached" 52 sizes while resizing nothing, and was reported so before anyone read its numbers: a check
now counts what changed. And the lead looked at the pull request's head once, at 11:06, and found its move five
hours late.

**Not run, by anyone:** a real GPU (the runners' Metal is a virtual machine's, their Direct3D is WARP; Linux is
Mesa's software Vulkan); a real display's vsync with two windows; a screen reader; a person's hands; a resize by
dragging (the sweep resizes by program, one size at a time: it shows each size drawn, not how a drag looks); the
window's HEIGHT changing on macOS (the runner's display has no room for it).

**What a person should look at** (the owner, on a Mac, from the trial branch's macOS package):
1. `TheEngineEngine --screenshot ~/Desktop/tee.png`, then close the window: the first frame from a real GPU.
2. Drag the window's edge slowly, then fast. FunkGui's own Notes example shook while resized on its owner's Mac;
   the head now pinned carries FunkGui's fix, which its changelog says "has not yet been seen on a Mac". If ours
   shakes, stretches or lags, run once with `TEE_RESIZE_TRACE=1` from a terminal and keep what it prints.
3. SCOPE's OWN WINDOW on a second display while driving; the chat's text; F1 on a control; F11.

**FunkGui's findings: no regression against 0.28.0; six defects (D-1 to D-6; D-1 is mended at the new head),
eleven missing pieces (M-1 to M-11).**
The ones that changed what we did: D-3 (`App`'s `beforeTick` runs for a window that does not tick), D-5 (`post()`
draws a frame), D-6 (a frame's fingerprint follows the order faces were loaded in), M-9 (ASCII-only line editor).

**Ours, older than this work, seen on the way:** `ui/` configured alone has not linked since 0.28.0; a gcc-only
`-Wshadow` in `ui/views/drive/DriveWorkspace.cpp`; the reference panel's header shader is refused on Windows
("reads the uniform ORANGE"), at 0.28.0 too; the known flake `shell.window.edits` (same rate at either FunkGui).

**The soak: RED, by the known flaky test alone.** Run 50103871271 on `dbe9169` (FunkGui `b9690f4`), ended 19:21
UTC on 17 Dec. The nightly tier: 229 of 229 (9,176 s on an AMD EPYC 7763; `main`'s of 16 Dec took 6,776 s on an
EPYC 9V74; the runners' gauges are 1.43 s and 1.08 s, so the two are within about 2% once scaled). The window's
nightly step: 8 ran, 7 passed, the two new ones among them (`shell.window.resize.full` 15.1 s,
`shell.window.detached.minimised` 29.3 s); `shell.window.edits` failed at script line 28 (`valve.inPhase < 0.5`,
read 2.33 at 8.11 s), one of its five known lines, as it failed `main`'s scheduled soak of 16 Dec at line 62 on
FunkGui 0.28.0. Nothing was re-run. Its fast-tier jobs on Linux and Windows are green; GitHub never started its
macOS job (no runner acquired). **Measured since (21:12 UTC, FG2: 40 runs of each, alternating, one machine,
nothing else running, both trees built the way CI builds):** the trial tip on `desktop::App` failed 3 of 40 (lines
28, 37, 62); `main`'s tip on `DesktopHost` failed 3 of 40 (lines 22, 28, 62); Fisher's exact p = 1.000. The same
lines, the same rate, like frame counts (medians 1190 and 1211 frames, 10.1 and 10.8 a second). So the move to
`App` did NOT make the flake more frequent; the day's earlier tally (5 in 16 against 3 in 31) was chance. The
pooled rate is 6 in 80: a soak that runs the test once goes red about one night in thirteen. **Its cause is now
known (FLK, 20:17 and 20:26):** the script runner's own race (a check is read after the frame, and the script's
next edit, falling in the same frame, is applied first) for lines 22, 28, 37 and 62; line 46 is the application's
(the start key's hold counted in the pedals' clamped time step); no edit is lost. The mend is written and being
measured; it lands on the integration branch after `main` has moved.

## Phase 2's first step, the GARAGE pilot (UI-P1), as it stands at 23:32 UTC on 17 Dec

*The owner's word, 19:44: "Start GARAGE pilot". It answers the first half of the proposal's question 4 and nothing
else; questions 1 (`.gui`, INSP-1), 2 (the components' look), 3 (one face or two), 4's second half (GARAGE's
reference pictures) and 5 (the duplicates) are open, and nothing of them was started.*

**What is on `claude/funkgui-029`** (tip `f9bc933` when this was written; FunkGui pin `4195214`): the GARAGE screen
rebuilt as a `funkgui::ui::View` (`ui/views/garage/GarageView.*`, with the logic both screens share in
`Listing.*`), hosted on the real frame's stage by `tee::ui::ViewWorkspace` (`ui/app/ViewWorkspace.*`), dressed by one
shared sheet of tokens (`ui/app/Sheet.*`), and a comparison tool (`tests/ui/pilot/`, `tee-pilot`). It is OFF unless
the application is started with `--pilot garage`. Today's GARAGE is whole and the default; none of its 15 reference
pictures was touched; `.gui` and the inspector were not touched. Its handoff: `docs/handoffs/ui-p1-garage.md`.

**What the lead ran itself (Linux, its own trees, the tip above):** `tee-ui-tests` 0 of 92; `tee-view-tests` 0 of
217; the assistant's view tests 595 assertions in 24 cases; a fresh tree built the way CI builds (996 steps, no
warning); the window step 16 of 16 and the nightly window tests 9 of 9 (Xvfb, software Vulkan). Breaks made by the
lead: the chosen card's ring left out while the load question is open fails `GarageViewTests.cpp:794`; a button's
width changed in the shared function fails the PRESENT GARAGE's reference pictures (so one function is proved on
both screens); a code piece shown as prose fails `CodeMarksTest.cpp:325` and `:347`. Not run by the lead: macOS,
Windows, a GPU.

**What the lead saw in the pictures** (old beside new, six states, two window sizes, two themes): the bar, its
buttons, the captions and the chosen card's ring now sit where today's do. Kept different on purpose and told to
the owner: the notes are one multi-line text area (today a drawn paragraph and a one-line field); hover help is one
sentence without its title line (FunkGui's tooltip takes one string: finding M-14); the ring lies on the card's
edge, not 3 px outside; read-only notes are cut where the box ends; scrolling is immediate; a pixel or two of
vertical offset. In BOTH, and ours from before: the load question is titled CLAUDE ASKS (`ui/app/AskDialog.cpp:176`).

**A frame's cost** (`tee-pilot timings`, medians in ms, inside the frame, software drawing at density 2, the demo's
builds repeated to 400, an unloaded run at `7b0bfc5`): at 1100 x 700 old 0.10 at rest, 0.09 a card chosen, 0.48 a
key in search; new 0.04, 0.17, 0.42. At 1600 x 1000 old 0.33, 0.32, 0.73; new 0.09, 0.48, 0.79. The new screen is
cheaper when nothing changes and dearer when something does: any handler that runs rebuilds the whole View (finding
M-13). Not timed: a GPU, the shipped library.

**The owner has the comparison as a page** (given in the lead's session at 23:03, pictures refreshed 23:08): old and
new flipped in place, the new screen in its three looks (dressed as today's controls; FunkGui's default look; labels
and buttons in Inter), the differences, the timings, and the five questions that are still theirs.

**Phase 1's review (REV) is closed but for these, all written in `docs/handoffs/rev-phase1-review.md`:** SCOPE's own
window does not yet end a held key when it loses the keyboard (FG2's last push tonight, or open); a close answered
inside a frame FunkGui draws from its event watch has no case; nothing was run by a person on a Mac or on Windows.

**The trial branch does not reach `main`** until FunkGui's pull request 39 is merged and both pins are re-made on
FunkGui's `main` (`cmake/TeePins.cmake`, `ui/CMakeLists.txt`). It also does not have tonight's engine-side work
(item 15, the bake): it takes the integration branch by one merge the lead makes and proves, at a checkpoint; a dry
run of that merge at 22:17 showed two conflicts, both in tests (`tests/ui/CMakeLists.txt`,
`tests/ui/views/AirTests.cpp`).

**The trial branch's last tip of 17 Dec, `54b4597` (documents after it, `42429f7`), in the lead's own trees (Linux;
written 00:38 UTC on 18 Dec):** the dev tree built with no warning; `tee-ui-tests` 0 of 92; `tee-view-tests` 0 of
218; `ctest --preset dev` whole **718 of 718** (816 s, 00:23 to 00:36); the tree built the way CI builds, no
warning; the window step 16 of 16 (126 s). The nightly window tests were run at the tip before it (`f9bc933`): 9 of
9. The lead's break at this tip: `DetachedWorkspace::keysLost` emptied fails `DetachedTests.cpp:343` and `:344`.
(A first attempt at the tier ran the nightly tests too, by the lead's wrong command, and was stopped at 683 passed
and none failed; the count above is the dev preset's.) CI for this tip: run 50183778061, to be read; its macOS job
competes for the same scarce runners as the integration branch's.

**CI's last run on the trial branch, 50183778061 on `54b4597`: GREEN ON THE THREE PLATFORMS, read by the lead from
the three logs (00:39 UTC, 18 Dec).** What ran, and where:
- **linux-x64** (ended 00:24): 718 of 718; the window step 16 of 16; the application for real on Vulkan (Mesa's
  software driver on Xvfb), four runs ending "tee-app: ok" and "tee-app: ended, exit 0"; the three "open:" lines (a
  bare path, a drop on the window, a drop on the application) from the folder `open-José-Μηχανή`; the wake answered
  in 0.13 s while minimised.
- **windows-x64** (ended 00:25): 708 of 708; the application for real on Direct3D 11, five runs ending "tee-app: ok"
  (one at 49 frames a second with the engine at 6,500 rpm); the resize sweep "from 1280x800 down to 1100x700 ... 52
  steps, 52 reached, 52 changed the drawable"; the three "open:" lines with the Greek-named folder through argv;
  "manifest: TheEngineEngine.exe carries the UTF-8 code page". No wake on Windows (no link there, as before).
- **macos-arm64** (ended 00:21): 717 of 717; the application for real on Metal, five runs ending "tee-app: ok" (60
  frames a second); the resize sweep WIDTH ONLY "from 1100x700 up to 1988x700 ... past the display's edge" (the
  runner's display holds nothing larger than our smallest frame), 52 of 52; "Info.plist: OK" and "plist: the
  document type is declared: public.json at the rank Alternate"; the three "open:" lines; the wake answered in
  0.08 s while minimised.
- **On every run's line:** "before-tick=N hooks=N+0 shared=0", the work equal to the ticks, as the universal check
  requires; "keys-lost=0+0".
- **To ask FG2:** the sweep's own line on Windows and macOS reads "engine-state=nan rpm=nan" (frames 168 and 154,
  watch 105 and 107); whether that run has no engine by design is not checked by the lead.
- **NOT run by anyone:** a person's hands on either system: a live drag of the window's edge, F1 and F11, SCOPE's
  own window on a second display, Finder's or Explorer's Open With, a drop on the Dock icon, `--pilot garage`, a
  screen reader, a real GPU under a person's eyes.


## 21 Dec: the pin is FunkGui's `main`, and the working branch is merged in (the lead)

- **The pin.** FunkGui's pull request 39 merged on 21 Dec at 11:32 UTC. The trial branch pins that merge, 517c1de
  (version 0.29.0), since ebf6e0ad; its tree is the tree of the commit the trial pinned before, so no golden and no
  line of ours changed with it. FunkGui has no `v0.29.0` tag yet: the pin is by commit.
- **CI on ebf6e0ad (run 50795677910):** Windows 708 of 708; macOS 717 of 717 (its job started again by the lead
  after GitHub gave it no runner); Linux 717 of 718, red by `assistant.sim` at `ToolsTest.cpp:950`, the 20 s bound
  on a predicted curve that the working branch had already raised to 50 s. Not FunkGui's; nothing was re-run.
- **The merge, dc68fc63 (13:54 UTC):** the working branch at 9716ab52 into the trial. Seven files conflicted; the
  rules and the lead's proof are in `docs/plan/integration-queue.md` (21 Dec). On Linux before the push: 729 of 729,
  an application tree from empty with no warning, the window step 16 of 16, the nightly window tests 9 of 9. Run
  50815828903 judges it on the three platforms with a long run.
- **Found by the merge, ours and not FunkGui's:** four lines of the trial's own code make a path from SDL's UTF-8
  text through a narrow string (`app/WindowCommands.cpp`'s `openDropped`, `app/Main.cpp`'s `writePng`). They are
  sound in the application on Windows 10 1903 and later, because its programs carry `app/windows/utf8.manifest`
  (the lead first wrote that they throw there; FG2 corrected it); elsewhere they are not. B mends them; no gate.
- **The sweep's `engine-state=nan rpm=nan` on Windows and macOS** is ours and only the closing line's (the sweep
  does not wait for the engine's compile); not a FunkGui finding. FG2's read, 21 Dec.
- **Still not run by anyone:** a person's hand on a real Mac or Windows machine (drag-resize, F1, F11, SCOPE's own
  window, Open With, a dropped file with an accented name).
- **On `main` since 15:19 UTC, 21 Dec:** dc68fc63 was green on the three platforms (729, 728, 719) and in its long
  run (233 of 233; nightly window 9 of 9). `main`, the working branch and `claude/funkgui-029` were fast-forwarded
  to 4da3ea64 (dc68fc63 with the working branch's docs). Phases 0 and 1 are done and on `main`; the pilot is on
  `main` and off by default; phase 2 beyond the pilot has not started and waits for the owner's five answers.
