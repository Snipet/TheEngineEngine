# Handoff: FG4 (keys), branch `claude/funkgui-029`, FunkGui 4195214 (0.29.0, pull request 39's head)

**Done** (Linux, clang, `--preset dev`, cloud container), as the lead ruled on 17 Dec, with REV's 9, 12 and 15 mended:
- Releases: `Item::keyUp`, handed to every item by `GuiPanel::keyUp`, `Board::keyUp` (then its inner Panel) and
  `Panes::keyUp`. **Option, default off**: `GuiPanel::Options::keyReleases` / `setKeyReleases`, `Board::setKeyReleases`
  (the frame passes it to its pages); each item is told before a key (`Item::setKeyReleases`). Off: no release is
  trusted, the 0.3 s timer exactly as before. On: Space or Return on a `down=` holds until that key's release, repeats
  consumed; it never sticks: a pointer press, focus loss, hide, `closeGestures`, the Panel losing the keyboard
  (`keysLost()` on GuiPanel, Board, the frame, Panes; `Item::keysLost`), and a net `kKeyNet` 2.5 s of the host's clock
  (`HostServices::nowSeconds`, not frames) after the last press or repeat. A repeat after the net presses nothing again
  (the lead's (B): it restarts the net's clock only, its release is quiet); a hold belongs to the key that began it
  until THAT key's release (REV's 17); `closeGestures` ends every key's hold. A screen reader's press: the timer.
- START (ui/ref/Strip.*): the same rule (its net 2.5 s of host time with releases on; off, its 1.5 s as before); a
  repeat never engages the starter again once let go; a screen reader's press is not ended by a key's release.
- Repeats act once: `.gui` switch/menu, Button, Toggle, AskDialog, KeyDialog; TextField: the repeats of the key whose
  press opened it are swallowed (Space no longer wipes the name), a space bar pressed in the open field types; the
  inspector's rows: a held Return or Space folds, flips, opens or presses once, and the Return that opened a value
  does not commit it. Kept: arrows/pages/Home/End, steppers, lists, XY, tabs, characters, Backspace, Ctrl+Z.
- F1 (no modifier): the focused item's help at once (`Tooltip::now`), PINNED to the focus while the pointer only rests;
  a key, a press or the pointer moving lets it go (GuiPanel and Board `helpPinned_`); on the inspector the focused
  row's (`FieldInspector::helpOfFocus`). F11: `FrameServices::toggleFullScreen`/`fullScreen`, once a press.
- Cases (tests/ui/KeyTests.inc): pointer.key.release, .ends, .timer, .net; keys.repeat.once, keys.repeat.field,
  keys.f1.help, keys.f1.pinned; ref.strip.keys, .net, .owner; pointer.key.owner; inspect.f1, inspect.repeat;
  tee-view-tests frame.f11.
  Each seen failing without its change (the timer case guards what is kept).
- Proof (merged tree d335ac5 + mine): tee-ui-tests all 0 of 89 failed, tee-view-tests all 0 of 186, tee-ui-build-tests
  37 ok 0 FAIL, `ctest --preset dev` 671 of 671, lint ok, no golden changed.

**Not done**: wall time against frame time is not separable headless (HeadlessHost's clock moves only as it ticks);
the code reads `nowSeconds`. Not run in a real window by me.
**For FG2 (app/)**: `setKeyReleases(true)` on the frame and the reference panel where the window is made; on the
window's focus loss, minimise and hide `tee::ui::AppFrame::keysLost()` and the reference panel's `GuiPanel::keysLost()`; F11's hooks to the Window's `setFullscreen`. Ours: a release
does not go where its press went (app/WindowEvents.h; the red case was sent to the lead).
**FunkGui findings**: M-4 HeadlessHost sends no release, no repeat, no F1-F12/Insert (stand-in: `pressKey`/`keyOf`);
M-5 a Panel cannot ask whether its host sends releases (stand-in: the option); D-4 no release for a key pressed before
the desktop menu shows or a modal child opens (from source; stand-in: the net and `keysLost`).
**Break it once** (each run, then restored): 9: delete `helpPinned_ = true;` (Board.cpp:275) -> keys.f1.pinned fails
KeyTests.inc:335, 338. 12: kKeyNet 2.5f -> 1.5f (GuiItems.h) -> pointer.key.net fails :454, 455, 461. 15: delete the two
lines `if (e.repeat && ... == openedBy_) return true;` (Basic.cpp:489) -> keys.repeat.field fails :380, 383.
