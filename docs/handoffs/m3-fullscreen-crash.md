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

`docs/handoffs/patches/m3-bgfx-render-area.patch`, sha256 `de5d1c55402522b58ec9619412c93287b23011d30c14cbd5075bca60842e1da4`.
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
