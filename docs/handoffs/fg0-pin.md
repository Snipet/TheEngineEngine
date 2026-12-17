# FG0: FunkGui 0.29.0, the pin moved and nothing else (branch `claude/funkgui-029`)

*Session `session_01LFAGgScF5oAgJ9CVqBqh8r`, 17 Dec 2026. Linux cloud container (4 cores, clang 18), Xvfb not used.
Items 6 and 7 went to FG0b; FG1 to its own session (the card, 17 Dec).*

**Done.** (1) The root pin is the lead's `cbda352` (b9690f4, `0.29.0-b9690f4`, trial comment); `ui/CMakeLists.txt`'s
own pin moved `b7bc1cd` (0.27.0) to `b9690f44…` (4e866be). **ui/ configured alone is dead since 0.28.0, not mended:**
at 0.27.0 (a925cdf, its own pin) it builds (313 steps, clang) and its ctest passes 252 of 252; at 0.28.0
(`-DTEE_UI_FUNKGUI_COMMIT=19d06ab…`) and at b9690f4 the test programs fail to link, `funkgui::shaders::has`, `set`,
`hasTexture`, `setTexture`, `bindTexture` undefined from `libtee_ui_kit.a`: a top-level FunkGui ≥ 0.28 defines
`FunkGui::desktop`, so `TEE_UI_GPU` is ON and `ShaderLibraryNone.cpp` is left out, but the tests link no GPU layer.
(2) Reproduced: without the defaults, `GuiItems.cpp:711:17, 859:17, 1472:17`: "13 enumeration values not handled in
switch: 'f1', 'f2', 'f3'..." [-Werror,-Wswitch], three errors, nothing else; with them the dev tree (1076 steps) has
no warning. (3) Checked in a clone of FunkGui: `git diff 19d06ab b9690f4 -- cmake/FunkGuiDeps.cmake` changes only
comments; `shaders/fs_custom_prelude.sc` and `varying_custom.def.sc` are byte for byte the same (`git diff | wc -c`
= 0); `FunkGuiTargets.cmake`'s shaderc rule and its profiles (`mtl=osx:metal spv=linux:spirv`, `dx11=windows:s_5_0`)
unchanged; `shaders/` gained four files and lost none; `git grep u_grad` finds no shader or source of ours.
(4) The proof, `build-dev` at a925cdf (0.28.0) against a tree at b9690f4: tee-ui-tests all 0 of 76 then 0 of 77;
tee-view-tests all 0 of 176 both; tee-ui-build-tests all 37 cases ok both; ctest (the dev preset's filter) 640 of
640 (1049 s) then 642 of 642 (912 s); the sorted name lists differ by `ui.frame.rejected` and `ui.frames.checked`
only; no file under `*golden*` changed. After merging FG2's and FG4's pushes (7047d0b): see the last line.
(5) `rejected == 0` on every frame: `tests/ui/Frames.h`'s `TEE_DRAW(host)` (all 85 host draws under `tests/ui`,
28 files); `ui.frames.checked` fails on a bare `draw()` under `tests/ui`, `tests/shell`, `tests/assistant`
(shown failing once); `ui.frame.rejected` shows a NaN-wide bar counted, recorded nothing and caught;
`tests/assistant/view/ChatViewTest.cpp` requires it of its two Canvas frames. No present frame has rejected > 0.

**Not done, or not mine.** `tee-headless --shot` (`app/Offline.cpp:531`) records frames and does not check
`rejected`: FG2's path; the proposed lines are with the lead. Items 6 and 7 are FG0b's. Not run here: the nightly
tier, the application tree, the window, macOS and Windows (CI's runners: item 8 below).

**FunkGui findings:** none of kind R or D from this card. The ui/-alone route is ours, not FunkGui's.

**CI (item 8):** filled in when the run is read.
