# shell.window.fullscreen's crash on Linux: old, in bgfx, not A's (M3, 31 Dec, 16:20 UTC)

*Asked by the lead: CI run 52969687987, job 164002369199, a806ea1a: SIGSEGV after 13.45 s, no output kept. Measure only: no code changed.*

**The fault.** While the window goes into or out of full screen, bgfx for one frame draws an area of 1920 x 1080 into an image of
1280 x 800. Mesa's software Vulkan (lavapipe) writes past the end of the image, and the process dies or its memory is spoilt.

**Where (read).** bgfx as FunkGui 0.29 pins it (v1.153.9385-561), `src/renderer_vk.cpp`:
- `createSwapChain` clamps the image to the size X gives the window at that moment (Mesa's X11 code allows no other);
- the frame being drawn was laid out for the size the application knew: line 9782, `renderArea = m_view[view].m_clippedRect`, is handed to
  `vkCmdBeginRenderPass` with nothing holding it inside the framebuffer. Vulkan forbids that.
- **Upstream has mended it:** bgfx's master (read today) has `renderArea.setIntersect(renderView->m_clippedRect, framebufferRect)` there.

**Shown.** A small Vulkan layer of mine (`m3-area-layer.c.txt`) compares the two sizes at every pass. A script presses F11 200 times a run,
two runs at a time on 2 cores:

| | Runs that ended by themselves | Mismatches seen | Runs that crashed |
|---|---|---|---|
| a806ea1a (A, my release build) | 2 | 0 in both | 1: SIGSEGV, right after its one mismatch |
| 1d41b0ad (before A, CI's own binary) | 1 | 0 | 1: SIGILL in lavapipe, right after its one mismatch |

A sixth run (1d41b0ad) is left out: its X display was closed under it, by my harness giving two runs one display number.

Before the layer, one run of A of six with freed memory filled (MALLOC_PERTURB_) crashed too. Its core gives the sizes: llvmpipe's thread, in the
colour clear of the tile at row 768, at row 800 of an image of exactly 1280 x 800 (stride 5120, 4,096,000 bytes, unmapped after), the scene's
size 1920 x 1080; the main thread waits in `bgfx::vk::RendererContextVK::flip`. The layer's crash on A has the same instruction and the same frames.
No thread of the bake, of FullRateProgram or of PlayedCar is in any of it.

**How rare.** The entry itself never fell here: a806ea1a 200 of 200 passed four at a time, and CI's binary of it 200 of 200 one at a time on 2 cores;
1d41b0ad's CI binary 200 of 200 on 2 cores. The 200-press script: 0 of 8 runs without the filled memory or the layer.

**ASan and TSan of the application on a806ea1a:** ASan 15 entries and one 200-press run: nothing. TSan 7 entries and one 200-press run: two
reports each time, both wholly inside lavapipe (a mutex and a condition destroyed); none in our code. Neither tool sees inside the driver.

**Is it CI's crash?** Very probably, not proven: CI kept no core. For it: the entry is the one that changes to full screen and back, the signal
is the same, and 13.45 s falls near the second F11, not at the close (the green run of the entry took 15.64 s).

**My prediction was wrong in part:** I said a race at the close. It is a race, but at the change of size; that it is not the bake held.

**Not run:** the lead's step 4 (.edit, .open, .drop.dirty, 100 each): the fault was found first. Not looked at: whether bgfx's other backends
(the Mac's and Windows') have the like.

**The mend (judgement; not mine to make):** FunkGui's, by a newer bgfx or that one line in its pin. Until then the entry can fall on any
commit. A test that cannot show it is no help: CI should keep the core and the binary of a window test that falls.

## The workaround here: m3-bgfx-render-area.patch (17:14 UTC; the lead's card; filed, not pushed as code)

`docs/handoffs/patches/m3-bgfx-render-area.patch`, sha256 `de5d1c55402522b58ec9619412c93287b23011d30c14cbd5075bca60842e1da4`. (void: see "second form" below.)
It lays upstream's own lines (bgfx aa736d56, 2 Aug 2026, three days after the pin; the rest of that commit left out) over bgfx as we build
it: `shell/cmake/patches/bgfx-render-area.patch`, one marked block in `shell/cmake/TeeGpu.cmake`, two comment lines in `cmake/TeePins.cmake`
(they move CI's cache key, as K asked). The clone stays clean: the mended file is made in the build tree and compiled in place of bgfx's.

**It stops the configure, tried:** another `renderer_vk.cpp` than the pinned one; a patch that gives another file; bgfx amalgamated. The sums are of the
committed bytes, so a Windows checkout's line ends do not matter (by reading; not run on Windows). A bgfx of one's own is built as it is, and said.
**Taken out** by deleting the patch file and the marked block (64 lines, not the three asked: the checks are the length).

**Proof.** The 200-press script under the layer, two runs at a time on two cores; the prediction (16:37) was 2 to 8 runs of 16 with a mismatch, none after:

| | Runs | A pass larger than its image | Crashed |
|---|---|---|---|
| without the mend | 20 (16 and 4) | 8 runs | **7** |
| with it | 32 (16 and 16) | **0** | **0** |

The race still happens with it: in the second 16 the layer also counted frames laid out for a larger size than their image: 11, in 7 runs, none drawn
past it, none fell. (In the first 16 that count was wrong, my layer's fault: it compared with the pass before; not used.)
Also: the window's and probe's entries by day 21 of 21 and by night 9 of 9; lint ok; a configure from nothing; one file compiled again, and none on
the next build. **Not run:** Windows, macOS; the default tier (without TEE_BUILD_APP the file returns before the block).

**The Mac and Windows, read only, at our pin:**
- Windows (Direct3D 11): the area is not held either, but there it is only a viewport and a scissor, which Direct3D cuts at the target; and bgfx
  sizes the swap chain itself to the size asked. I see no road to this fault.
- The Mac (Metal): the area goes unheld into `setScissorRect`, and Metal asks for a scissor inside its target. bgfx sets the layer's size
  itself to the size asked, so a mismatch needs a picture of the old size handed out after that; I cannot say whether that happens. bgfx's master
  holds it there too. Nothing of the kind has been reported to me from the Mac.

**Would the stacks alone have been enough?** (the lead, K) No, not for the cause. They give the driver's thread falling and the main thread in bgfx's
`flip`: enough to clear the bake and to say "the drawing". The sizes came from the driver's memory and registers; `bt full` and `info locals` would
give nothing there, for Ubuntu's driver has no debug names. What helped at once: `x/i $pc`, `info registers` and the mappings about the
bad address, which show a write just past the end of a mapped image, without the process's environment.

### The application tree's whole tier, and Metal read again (31 Dec, 17:46 UTC; the lead's two)

**The tier,** the application's tree (release, as CI configures it) with the patch, nightly left out: 1142 entries: **1137 passed, 5 failed**:
#131 to #135, the cases of tee-dyno, tee-render and tee-validate, "not found": CI's settings for this tree build no tools
(`TEE_BUILD_TOOLS=OFF`). With the three tools built in the same tree the five passed, 5 of 5. So each of the 1142 has passed with the
patch, not all in one run. The nine of the window's night: 9 of 9, before.

**Metal: can a frame's scissor be larger than its picture?** By the order in the source: **no**; one link cannot be told by reading.
- The layer's size has two writers, both on the main thread: SDL's Metal view, at the window's pixel-size event and before any other watcher
  (`SDL_cocoametalview.m`, `SDL_MetalViewEventWatch`), and bgfx, at a reset (`renderer_mtl.cpp` 4541).
- FunkGui reads the window's size at a frame's start (`HostWindow.cpp` 760), lays the frame out for it and calls bgfx on the same thread;
  `submit` applies the new size first (5182) and only then asks for the picture (`nextDrawable`, 4641). I found nothing between that lets the window
  change. On X11 the fault comes because another process, the X server, changes the window meanwhile.
- Not to be told: whether `nextDrawable`, just after the size is set, can still hand out a picture of the old size. Apple's page on
  `drawableSize` does not say.

**If it did:** Apple's rule is that the scissor lies wholly inside the target. With Metal's validation on it aborts. With it off, as in an application
started by a person, Apple does not say what happens; one report elsewhere (OpenJDK, JDK-8369348) had the abort with validation only.

**Upstream's Metal lines would not help here, and I would not take them.** They are another commit, `e75ab293` (2 Aug 2026), and they hold the area
to the size bgfx was ASKED for, not to the picture's own. In the one doubtful case those two differ, and in every other the area already fits.

Sources: [OpenJDK JDK-8369348](https://bugs.openjdk.org/browse/JDK-8369348),
[Apple, setScissorRects](https://developer.apple.com/documentation/metal/mtlrendercommandencoder/setscissorrects(_:).md).

### The patch, second form (17:50 UTC): VER3's three LOW, and one of my own

The same file name, sha256 `60839a839736af68d3ad79f1be96d24a7fb347c195feffadc894fe132f274ac3`; de5d1c55 is void. bgfx's lines are unchanged; only the CMake block is new:
1. **It judges the file bgfx really compiles, by its sum, not a folder's name.** Trying VER3's first showed me worse: bgfx keeps the folder of a tree's
   first configure in a cache entry of its own (`BGFX_DIR`), so the folder the first form looked at need not be the one compiled. The step now
   runs at the end of the configure, on the target's own source. The pin's file is mended wherever it lies; another file in the pin's clone stops
   the configure; another file elsewhere gives a WARNING and is built as it is.
2. **It says "mended", with the sum, at every configure**, and keeps the patch's own sum beside the file: another patch over a mended tree is noticed.
3. **A word on the Xcode generator** in the block.
4. **Mine:** the first form did not look at bgfx's own file once a mended one was there, so a moved pin in an old tree would have gone unseen.

Tried, each by the configure's answer and the source named in build.ninja: over the first form's tree; again; a word in the patch's head
(nothing compiled again); another patch; a moved pin; amalgamated; the pin's file elsewhere; another file elsewhere; no git there; told of one folder while bgfx keeps
another. A configure from nothing. Lint ok. The three programs it builds are the same bytes as the first form's, so the runs and the tier above stand and
were not repeated. Without TEE_BUILD_APP build.ninja is the same
with and without the block, each at a tree's second configure (a first differs from a second by itself: FMinus's pffft lines).
**Left as it is:** the committed bytes are what is mended, so an uncommitted edit of `renderer_vk.cpp` in a bgfx clone of one's own is not built.
