# Handoff: FG4 (keys), branch `claude/funkgui-029`, FunkGui b9690f4 (0.29.0, pull request 39's head)

**Done** (Linux, clang, `--preset dev`, cloud container), as the lead ruled on 17 Dec:
- Releases: `Item::keyUp` (ui/kit/gui/Items.h:63), handed to every item by `GuiPanel::keyUp` (GuiPanel.cpp:742),
  `Board::keyUp` (Board.cpp:313, then its inner Panel) and `Panes::keyUp`. **Option, default off**:
  `GuiPanel::Options::keyReleases` (GuiPanel.h:70, `setKeyReleases`), `Board::setKeyReleases` (the frame passes it to
  its field pages: AppFrame.cpp:864, 2175). Off: no release is trusted, the 0.3 s timer exactly as before. On: Space
  or Return on a `down=` holds until that key's release, repeats consumed (GuiItems.cpp:1521-1555); it never sticks:
  also ended by a pointer press, focus loss (`focusChanged`), hide, `closeGestures`, and a net `kKeyNet` 1.5 s after the
  last press or repeat (GuiItems.h:369; with key repeat off a key holds 1.5 s at most). A screen reader's press: timer.
- START (ui/ref/Strip.cpp:106-131): its key release lets go at once where releases are on; its own 1.5 s (renewed by
  repeats) is the net; pointer press, focus loss, hide end it; a repeat no longer shifts a gear again.
- Repeats act once: `.gui` switch/menu Enter/Space (GuiItems.cpp:725), Button, Toggle, TextField's Enter/Space
  (Basic.cpp), AskDialog (AskDialog.cpp:146), KeyDialog. Kept: arrows/pages/Home/End, steppers, lists, XY, tabs,
  characters, Backspace, Ctrl+Z.
- F1 (no modifier): the focused item's help at once with its ring (GuiPanel.cpp:718, Board.cpp:256) through
  `Tooltip::now` (Tooltip.cpp:86, the one entry point); on the inspector the focused row's (RowsPage.cpp:95,
  `FieldInspector::helpOfFocus`). Insert: nothing. dpi(): nothing reads it.
- Cases (tests/ui/KeyTests.inc): pointer.key.release, pointer.key.ends, pointer.key.timer, keys.repeat.once,
  keys.f1.help, ref.strip.keys, inspect.f1. Each seen failing without its change (the timer case guards what is kept).
- Proof (merged tree): tee-ui-tests all 0 of 83 failed, tee-view-tests all 0 of 177, tee-ui-build-tests 37 ok 0 FAIL,
  `ctest --preset dev` 648 of 648, lint ok, no golden changed.

**Not done** (app/, FG2's): `setKeyReleases(true)` on the frame and the reference panel where the window is made;
F11's hook wired to the Window. F1 reaches the real window since FG2 (a) (499d86f); not run there by me.
**F11** (the lead's word, 13:35): `FrameServices::toggleFullScreen` and `fullScreen` appended (ui/app/Workspace.h),
empty by default; AppFrame::key calls the first on F11 with no modifier, after the two dialogs and before any item or
workspace, once a press (repeats taken, nothing done); not served: not taken. app/ (FG2) wires them to the Window's
`setFullscreen` (funkgui desktop/App.h:188). Case: tee-view-tests `frame.f11` (fails without the binding or the
repeat guard at FrameTests.cpp:2713).
**Ours, for FG2**: a release does not go where its press went (app/WindowEvents.h): Space pressed while a field types
is the host's; the field closed with Space down, its up goes to the driver. The case (red today, not committed: it is
in tests/shell, FG2's) was sent to the lead.
**FunkGui findings** (b9690f4, Linux): M-4 HeadlessHost sends no release, no repeat, no F1-F12/Insert
(`keys("f1,insert,f11")` -> keysIgnored 3; stand-in: `pressKey`/`keyOf` in KeyTests.inc). M-5 a Panel cannot ask
whether its host sends releases (stand-in: the option). D-4 no release for a key pressed before the desktop menu shows
or a modal child opens (HostWindow.cpp:1279, 1289-1294; from source; stand-in: the 1.5 s net).
**Break it once**: delete the two lines `if (e.repeat) return true;` at ui/app/AskDialog.cpp:146 ->
`tee-ui-tests keys.repeat.once` fails at KeyTests.inc:191-193.
