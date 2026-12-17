# FunkGui 0.29.0 in TheEngineEngine: the lead's handoff for phases 0 and 1

*17 Dec 2026. The owner's request of that day, in phases; cards in `docs/plan/fg-funkgui-029.md`; each package's own
page is `docs/handoffs/fg0-pin.md`, `fg0b-app-tree.md`, `fg1-keys.md`, `fg2-app-window.md`, `fg3-detached.md`,
`fg4-keys.md`, `fg5-fonts.md`; FunkGui's faults and gaps are `docs/handoffs/funkgui-0.29-findings.md`; the proposal
for phase 2 is `docs/plan/fg-phase2-proposal.md`.*

**Where it lives.** Branch `claude/funkgui-029` only. Its FunkGui pin names `b9690f4`, the head of FunkGui's draft
pull request 39, which is not on FunkGui's `main`: so nothing here is merged into the integration branch or `main`.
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
  sweep, both also run by CI on macOS and Windows; F11 full screen; key releases on for the window; a key's release
  goes where its press went (a fault of ours, found by FG4, mended).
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
`docs/plan/STATUS.md`. The final tip `78c776e`: built the way CI builds in a fresh directory (992 steps, no
warning), the ten window tests pass; `ctest --preset dev` 663 of 663; CI run 50093132652 green on Linux (16:36),
macOS (16:28) and Windows (16:20 UTC). A soak for the nightly tests (eight window tests among them) rides FG3's
last push: its result is added below when it ends.

**What went wrong, and what it taught.** Twice CI went red on work that passed everywhere here: a build-order
dependency missing (the kit compiled before FunkGui's generated font header existed: only a FRESH tree shows it),
and a window test that ran a program CI's application step does not build (only building the way CI builds shows
it). Both were ours. "It builds" now means a fresh directory built with CI's own lines. And messages reach a
package only between its commands: a hold the lead believed lifted cost FG0 two and a half hours.

**Not run, by anyone:** a real GPU (the runners' Metal is a virtual machine's, their Direct3D is WARP; Linux is
Mesa's software Vulkan); a real display's vsync with two windows; a screen reader; a person's hands. The resize
sweep on the macOS runner resized nothing (its window already stands at the frame's smallest): being mended.

**What a person should look at** (the owner, on a Mac, from the trial branch's macOS package):
1. `TheEngineEngine --screenshot ~/Desktop/tee.png`, then close the window: the first frame from a real GPU.
2. Drag the window's edge slowly, then fast. FunkGui's own Notes example shook while resized on a real Mac; if ours
   shakes, stretches or lags, run once with `TEE_RESIZE_TRACE=1` from a terminal and keep what it prints.
3. SCOPE's OWN WINDOW on a second display while driving; the chat's text; F1 on a control; F11.

**FunkGui's findings: no regression against 0.28.0; six defects (D-1 to D-6), ten missing pieces (M-1 to M-10).**
The ones that changed what we did: D-3 (`App`'s `beforeTick` runs for a window that does not tick), D-5 (`post()`
draws a frame), D-6 (a frame's fingerprint follows the order faces were loaded in), M-9 (ASCII-only line editor).

**Ours, older than this work, seen on the way:** `ui/` configured alone has not linked since 0.28.0; a gcc-only
`-Wshadow` in `ui/views/drive/DriveWorkspace.cpp`; the reference panel's header shader is refused on Windows
("reads the uniform ORANGE"), at 0.28.0 too; the known flake `shell.window.edits` (same rate at either FunkGui).
