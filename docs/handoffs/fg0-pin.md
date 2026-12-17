# FG0: FunkGui 0.29.0, the pin moved and nothing else (branch `claude/funkgui-029`)

*Session `session_01LFAGgScF5oAgJ9CVqBqh8r`, 17 Dec 2026, a Linux cloud container (4 cores, clang 18). Items 6 and 7
are FG0b's, FG1 is its own session, item 8 was read by the lead (the card and the lead, 17 Dec).*

**Items 1 and 2.** The root pin and the three `default: return false;` are the lead's `cbda352`. Reproduced first:
without them, `GuiItems.cpp:711:17, 859:17, 1472:17` "13 enumeration values not handled in switch: 'f1', 'f2',
'f3'..." [-Werror,-Wswitch], three errors and nothing else; with them the dev tree (1076 steps) has no warning.
`ui/CMakeLists.txt`'s own pin moved from `b7bc1cd` (0.27.0) to `b9690f44…` (4e866be).
**Item 3** (a clone of FunkGui): `git diff 19d06ab b9690f4 -- cmake/FunkGuiDeps.cmake` changes comments only;
`shaders/fs_custom_prelude.sc` and `varying_custom.def.sc` are byte for byte the same; `FunkGuiTargets.cmake`'s
shaderc rule and profiles (`mtl=osx:metal spv=linux:spirv`, `dx11=windows:s_5_0`) are unchanged; `shaders/` gained
four files and lost none; `git grep u_grad` finds none of the seven reserved names in our shaders or sources.
**Item 4**, `build-dev` at a925cdf (0.28.0) against a tree at b9690f4: tee-ui-tests all 0 of 76, then 0 of 77;
tee-view-tests all 0 of 176 both; tee-ui-build-tests all 37 ok both; ctest with the dev preset's filter 640 of 640
(1049 s), then 642 of 642 (912 s); the name lists differ by `ui.frame.rejected` and `ui.frames.checked` only; no
`*golden*` file changed. On the tip merged with FG2 (a) and FG4 (7047d0b): 0 of 84, 0 of 176, 37 ok, 649 of 649.
**Item 5**, `rejected == 0` on every frame: `tests/ui/Frames.h`'s `TEE_DRAW(host)` takes all 85 host draws under
`tests/ui` (28 files) and FG3's three in `DetachedTests.cpp` (1f58c5f). `ui.frames.checked` fails on a bare
`draw()` under `tests/ui`, `tests/shell`, `tests/assistant` (shown failing once). `ui.frame.rejected`: a NaN-wide bar
is counted, records nothing and is caught. `tests/assistant/view/ChatViewTest.cpp` requires it of its two Canvas
frames. `tee-headless --shot` (`app/Offline.cpp`, by the lead's ruling) prints `error: <file>: N draw calls rejected`
and fails the run. No present frame has rejected > 0: the three programs, and the 6 default-tier `shell.*` tests.

**Ours, older than this work (not mended).** `ui/` configured alone has been dead since 0.28.0. At a925cdf with its
own pin (0.27.0) it builds with clang (313 steps) and passes 252 of 252. At 0.28.0
(`-DTEE_UI_FUNKGUI_COMMIT=19d06ab…`) and at b9690f4 its test programs fail to link: `funkgui::shaders::has`, `set`,
`hasTexture`, `setTexture`, `bindTexture` undefined from `libtee_ui_kit.a`. A top-level FunkGui ≥ 0.28 defines
`FunkGui::desktop`, so `ui/CMakeLists.txt:103` turns `TEE_UI_GPU` on and leaves `ShaderLibraryNone.cpp` out,
while the tests link no GPU layer. With gcc it fails earlier, on `-Wshadow` at
`ui/views/drive/DriveWorkspace.cpp:377` (clang does not warn there).

**FunkGui findings from this card:** none of kind R, D or M.

**Not run here:** the nightly tier (the `--shot` tests it holds among them); the application tree and the window
(FG0b); macOS and Windows (the pin's run 50056791470 is green on all three, read by the lead). CI on c9eb10c was
red at "Build the application" on Linux and Windows. The cause is FG5's `ui/kit/gui/ProseFace.cpp`: `BundledFont.h`
cannot find `FunkGuiFonts.h`. That step failed the same way on all three platforms on 340a10b, before this push.
