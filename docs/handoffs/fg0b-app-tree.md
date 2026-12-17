# FG0b: the application tree at FunkGui 0.29.0 (b9690f4) against 0.28.0 (19d06ab)

*Branch `claude/funkgui-029`, 17 Dec 2026. No code changed. Linux x86-64, clang 18, a 4-core cloud container, no GPU.
New = the tip `753c742` (pin `cbda3525`); old = a worktree at `2fb44b2` (the commit before the pin). Application
trees configured as build.yml's "Configure the application" (`--preset release -B build-app -DTEE_BUILD_APP=ON
-DTEE_BUILD_TOOLS=OFF -DTEE_BUILD_TESTS=ON`, ccache launcher). macOS and Windows not run here: they are CI's.*

**1. It builds at both.** 71 warnings at each pin, the same 71, all in bgfx.cmake's 3rdparty sources of shaderc
(spirv_msl.cpp 63 and spirv_glsl.cpp 2 `-Wdeprecated-this-capture`; glsl-optimizer builtin_functions.cpp 3
`-Wmacro-redefined`; glslang ParseHelper.cpp 2 `-Wdeprecated-enum-enum-conversion`; tint parser.cc 1
`-Wunknown-warning-option`). None in our code, none in FunkGui's. They appear because this cache has no prebuilt
shaderc, so it is built in the tree; with one (`-DTEE_SHADERC=`) the whole tree builds with 0 warnings. FunkGui's
sources are not silenced: they compile with `-Wall -Wextra -Wshadow -Wpedantic -Werror -Wno-error` and no `-w`, and
give none. `ninja -t commands TheEngineEngine`: 76 FunkGui sources at the new pin (50 at the old), every one with
`-Wno-error`; FunkGuiTargets.cmake's lists for Core, Gpu and Desktop (lines 628, 808, 883) hold no generator
expression. (`-Wno-error` shows twice per command: `tee_app_gui` runs for two targets; harmless.)

**2. The window on Xvfb** (openbox, Mesa's lavapipe; tee-app says renderer=Vulkan). `ctest --test-dir build-app -R
'^shell\.(window|probe)\.' -LE '^nightly$'`: 6/6 at both (35.9 s new, 34.8 s old). With `-L '^nightly$'`: 6/6 at
both (176.9 s, 172.8 s). `shell.window.edits` alone, six runs a pin, alternated: 0 of 6 failed at each (70.8 to
72.1 s; "checks: 34, 0 failed"); 0 of 7 with the nightly batch's run. No failing line to give; the flake did not show
at either pin, so this sample shows no difference.

**3. Build time and size** (`CCACHE_DISABLE=1`, `-j3`, fresh trees, one at a time, `/usr/bin/time -v`):

| target, tree | pin | wall s | CPU s | steps (compiles) |
|---|---|---|---|---|
| tee_ui_test_funkgui, dev | new / old | 26.0 / 11.0 | 75.0 / 27.4 | 66 (63) / 44 (41) |
| TheEngineEngine, app, shaderc built in tree | new / old | 696.0 / 676.9 | 2070.9 / 2014.1 | 1511 / 1479 |
| TheEngineEngine, app, prebuilt shaderc | new / old | 257.0 / 239.7 | 762.8 / 711.3 | 712 (652) / 680 (626) |

shaderc is about 986 steps and 2,000 CPU-s at both pins; without it the pin costs +17 s wall and +51 CPU-s (+7 %).
The whole tree with a prebuilt shaderc is 1,293 steps new (the lead's 1,295), 1,183 old. `bin/TheEngineEngine`:
86,500,056 bytes new, 85,280,064 old (+1.4 %); stripped 72,095,384 and 71,104,816 (+990,568, +1.4 %); the same
with either shaderc.

**4. The package's licences** (build.yml's "Pack the application" body run as a script, RUNNER_OS=Linux): exit 0 at
both. `bin/licences` gains `nanosvg-LICENSE.txt` and `stb-LICENSE.txt` at the new pin; the other five (JetBrainsMono,
bgfx, bgfx.cmake, bimg, bx) are byte-identical. The packed `licences/` differs by those two only. No change of ours.

**Findings:** none of kind R, D or M. **Notes:** (a) the pack step copies a LICENSE for every folder in
`$TEE_DEPS_DIR/src`, so a cache holding both clones ships `funkgui-0.28.0-LICENSE` beside `funkgui-0.29.0-...`
(identical texts), at either pin: cosmetic, the pack step's owner's. (b) The "about 2,000 CPU-seconds" of
`shell/cmake/TeeGpu.cmake` for an in-tree shaderc matches what was measured here.
