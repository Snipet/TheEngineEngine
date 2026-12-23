# FP: frame stutter

*Package FP, 23 Dec 2026 (session_01LFAGgSJQmderVEccUviyW4). PARKED at the owner's word (10:33 UTC) until they can test at 60 Hz;
`docs/plan/STATUS.md`, "Blocked, or wanting a decision". Each figure says MEASURED, READ or JUDGEMENT. Every measure is from
one Linux container (4 cores, Release, Xvfb, software Vulkan, SDL's dummy audio): it shows what the interface's thread costs,
and shows nothing about a real GPU, a real display, macOS or Windows.*

## Causes found in this repository

**1. GARAGE's library read every build file again every three seconds, whatever workspace was shown** (`GarageLibrary::tick`
calling `rescan()`; READ, then MEASURED). It opened and parsed all shipped and user builds on the interface's thread.
- MEASURED, first.json, two 22 s runs with cause 2 mended: single ticks of 111 to 190 ms, 3 s apart, 7 in one run and 6 in
  the other. With the mend, one run: none.
- JUDGEMENT: this is the likeliest of the three to be seen as separate hitches, and it is likely dearer on Windows, where
  opening many files usually costs more. Not measured there.
- Mend: `fp-garage-looks.patch`. It compares names, sizes and times, and reads when they differ or the program's fields do.

**2. `Build::hash()` was worked out at every call** (`host/src/Build.cpp`). It is the document's revision, so the interface
asks for it many times a frame, and each call printed all 2947 values of the Spec.
- MEASURED, time a call: 0.53 to 0.97 ms (medians of 2000 calls, three runs each on first.json and on
  twin-turbo-hot-vee-v8-40).
- MEASURED, calls a frame on the interface's thread (one run each):

| | garage | engine | valves | air | exhaust | tune | dyno | drive | scope |
|---|---|---|---|---|---|---|---|---|---|
| first.json | 21.9 | 20.2 | 20.4 | 21.1 | 21.2 | 23.1 | 13.7 | 18.0 | 14.3 |
| twin-turbo-hot-vee-v8-40 | 22.0 | | | | | 23.3 | | | 14.1 |

- Together, reckoned from the two: 7 to 22 ms a frame, or 44 to 135 % of 16.7 ms and 87 to 270 % of 8.3 ms.
- MEASURED in the window (first.json, the launch workspace, the last 11 s): the app's work, tick and draw take 14.7 ms a frame
  (median, one run) with the hash as it was, and 0.85 to 1.12 ms (five runs) with it kept.
- Mend: `fp-hash-kept.patch`. The value is the same, so the caches' keys stand. A kept answer costs 2 to 3 ns.

**3. The scope's copies came slower than the frames** (`SimHost::publish`). The next copy was due 1/60 s after the block that
made the last one, so whole blocks rounded the pace down.
- MEASURED at 48 kHz over 10 s of samples, the stand-in simulator, copies a second:

| block | 128 | 256 | 441 | 480 | 512 | 1024 |
|---|---|---|---|---|---|---|
| before | 53.5 | 46.8 | 54.4 | 50.0 | 46.9 | 46.9 |
| after | 120.0 | 120.0 | 108.8 | 100.0 | 93.8 | 46.9 |

- MEASURED: with the old pace put back, 11 to 57 of 120 frames at 60 a second found no new copy (blocks of 128 to 768); with
  the mend, none.
- A device with blocks of 1024 still gives 46.9: the simulator runs once a block. Not mended.
- MEASURED at C's asking, the real simulator, `HostStats::hostMicros` averaged over 4 s, the scope (44668 bytes) asked 60
  times a second, three runs each, microseconds a block:

| | first.json, 256 | first.json, 480 | v12-65, 256 | v12-65, 480 |
|---|---|---|---|---|
| before | 7.3 to 8.8 | 13.9 to 19.0 | 10.2 to 11.7 | 15.7 to 19.8 |
| after | 17.7 to 22.6 | 23.6 to 41.1 | 21.4 to 25.0 | 26.1 to 43.4 |

  A block of 256 lasts 5333 us and one of 480 lasts 10000: the host's work with the scope asked stays under half a percent of
  the block on average. The 99th percentile was 33 to 74 us before and 46 to 126 after. Unasked: 1.8 to 3.3, both.
  C's note (23 Dec 11:10; its GO stands): a block's mean grows by some 10 to 25 us, more than one 44.7 KB copy should cost, so
  the copy may be meeting cache misses or the reader of the same buffer. Not looked into. If the host's `[timing]` case on the
  real program ever nears its bound, look there first. (The 126 us was a block of 480; the worst at 256 was 68: 1.3 % of the
  block each.)
- Mend: `fp-scope-pace.patch`.

## Measured, with no mend

- **The predictor's workers after an edit: NOT SETTLED HERE.** Two runs, two edits each. The interface's own work stays at 1.0
  to 1.4 ms while they run. The interval between frames grows from about 30 to 40 ms to about 45 to 55 ms, starting some 1.5 s
  after an edit. But the software Vulkan draws on the same four cores, so this container cannot say what a machine with a GPU
  would show.
- **The edit itself costs one long frame:** 30 to 70 ms in the app's work and tick (four edits). Where it goes was not looked
  into.
- **SDL's timer hint** is not set in the running app (MEASURED on Linux, printed by the recorder), so SDL's own default holds:
  1 ms on Windows (READ, `SDL_timer.c`).
- **Audio blocks:** what is drawn is the newest block's, never interpolated (READ). The recorder counts them.

## The 60 Hz theory: READ and JUDGEMENT, waiting for the owner's test

FunkGui starts a full-rate frame no sooner than 12.8 ms after the last one started (`WebClock.h` lines 43 and 57;
`HostWindow.cpp` line 892). Presenting waits only when its queue is full: bgfx passes a latency of 0 to
`SetMaximumFrameLatency` (`dxgi.cpp` line 571), which Microsoft's page for `IDXGIDevice1::SetMaximumFrameLatency` says resets
it to the default, 3; on Metal bgfx allows 3 drawables (`renderer_mtl.cpp`, `SwapChainMtl::resize`). At 60 and 75 Hz the queue
fills and the display sets the pace. Above some 78 Hz nothing waits. A toy model gives, for the time each picture stands:

| display | pictures |
|---|---|
| 60, 75 Hz | all equal |
| 120 Hz | 46 % 8.3 ms, 54 % 16.7 ms |
| 144 Hz | 15 % 6.9 ms, 85 % 13.9 ms |
| 165 Hz | 87 % 12.1 ms, 12 to 13 % 18.2 ms |

This is separate from the three causes above, which act at any refresh rate. It is D-11 in `funkgui-0.29-findings.md`.

## The recorder: `fp-frame-times.patch`

`--frame-times` prints a page when the window closes and keeps it as `frame-times.txt` beside the settings file.
`--frame-rows FILE` does that and writes every frame as a line. `TEE_FRAME_TIMES=1`, or `=FILE`, asks for the same without a
command line. The lead approved `--frame-times [FILE]`; it is two flags because an optional value cannot be told from the
build file a bare path names.

The page gives the display, renderer, audio device and machine; the intervals between drawn frames; the time in each part, and
which part each late frame was late in; the audio callbacks a frame; and which of four things the numbers point to: pace, late
frames, heavy frames, audio blocks.

What it cannot see:
- When a picture is on the glass. The refreshes it lists are worked out, and say so.
- The wait and the events apart, or the submission without bgfx's own stamps (M-17).
- On Xvfb the display's rate reads 0, so the pace verdict has run only on made-up frames.
- It has not run on macOS or Windows. The patch adds it to CI's run of the packed application, whose machines are virtual: that
  will prove that it runs there and reads a renderer's time, and no figure of smoothness.

**Proposed, not built: no terminal needed.** A menu entry beside File and Audio, "Record frame times", then "Stop and copy the
page", through the window's clipboard. JUDGEMENT: about 100 lines in `app/`, none in `ui/`, and the recorder's 15 MB taken
when it is pressed.

## The patches

In `docs/handoffs/patches/`. They touch different files and each applies alone.

Base `44ba83c5`. sha256:

- `fp-hash-kept.patch` 9ab28fb465b263e65b85623d4072322955f28acd43f4ee48df04d9b1a7a2265d
- `fp-scope-pace.patch` 15732411d137b26baebdfee0b807981cae1e6e8df973c25008948b3b92ff80c7
- `fp-garage-looks.patch` 7d907703ed7a829bf6c79d4d3c682aaefa3cddde8af2601c76db76fe60ff3abb
- `fp-frame-times.patch` 552d0efe99873d04cb63269573eb62df4fceb65991a7d66ae92693108ff3001a
- `fp-garage-held.patch` 00b3ff5b36889c685327bbf20dff4374029220afa530d6b7a7c589f6000f27a4: OVER `fp-garage-looks`, and to land with it.
  VER-G's finding (23 Dec 11:16): a file held by another program as GARAGE read it was missing from then on. It is now tried
  again at each look, it alone, and each file is read once instead of twice. Run with it: 22 shell entries (garage, undo, bake,
  commands, pilot, window first, open, drop, gpu, workspaces, headless), `tee-shell-tests` 66 cases, `tee-shell-frame-tests` 7,
  lint. Breaks: never tried again, not remembered, cards made again at each look, put out of its place. The case stands a
  held file in by a function, not by a real lock: a real one on Windows has not been tried.
- `fp-frame-clock.patch` 324e3ae33cecef5c90ded97814849cfb7e09b36cd7f0803d0d7ac39a6d94fc7a: OVER `fp-frame-times`, and to land with it.
  VER-G's finding (23 Dec 11:56): bgfx's stamps are on the wall clock on macOS and Linux (`bx/src/timer.cpp`,
  `gettimeofday`), and were set against the steady clock once. The two are now read together at every turn, a stamp is taken
  only by a frame it falls in, and frames left with no split are counted on the page. Run with it: window gpu, first, open,
  detached, the tick hook's guard, `shell.app.entries`, `tee-shell-tests` 68 cases, lint. Breaks: stamps past the frame's end
  or before its drawing taken, the count, and VER-G's two LOW (the empty turns' count, the percentiles).

Run on the four together (Linux, Release, app on; the four applied give the tested tree, 3e829f51):
- `ctest -R '^(shell|host|ui)\.'` without nightly: 521 of 521.
- `tee-host-tests` without `[sim]`, `[timing]`, `[nightly]`: 89 cases. `tee-shell-tests` without `[sharedsim]`, `[nightly]`: 66.
  `tee-shell-frame-tests` without nightly: 6. `scripts/lint.sh`: ok.
- Not run: each patch built alone, the whole default tier (`sim.*`, assistant), nightly, tsan, macOS, Windows.

Breaks, each seen to fail its case: the hash with four of its six forgets removed one at a time (undo, redo, change, the write outside
the journal) and with nothing kept; the scope at the old pace; the garage always reading, never reading, reading at each new
program, and blind to a changed name; eight in the recorder's sums. Not broken: the forget in `defaults()` (a case covers it),
and the window test's page (`shell.window.gpu`).

C read both host patches (23 Dec 11:06, read, not run): GO for `fp-hash-kept`; GO for `fp-scope-pace` with the measure above asked.

VER-G (23 Dec 11:49): GO for `fp-garage-looks` with `fp-garage-held` (its run with a file that really could not be read passes:
back one look later) and for `fp-hash-kept`. OWED AFTER THE PUSH, LOW: three breaks pass the garage's cases: `f.size` never
read, `out.fields` never set, `docNotes_` not compared. A line in a case for each.
GO too for `fp-scope-pace` (11:56: 105 and 79 of 479 stale frames to 0 there), and for `fp-frame-times` WITH the mend above.

To read closely: whether `values_` has a writer that does not forget the hash; and whether anything counted on GARAGE being
read again every three seconds. A file rewritten with the same size and the same time is not seen.

## Landed, 23 Dec

d73fc2d `fp-hash-kept`, 675c67f `fp-scope-pace`, b79aab4 `fp-garage-looks`, e19e17c `fp-garage-held` (12:33); 8fc9cef
`fp-frame-times`, bea411b `fp-frame-clock` (12:49); all six are on `main` since 15:27 (2e729b92). bbbf1d7
`fp-telemetry-whole-v2`, af245aa `fp-frame-lookback`, f9bf13a `fp-frame-last` (15:31, with `[soak]`: run 51369579179, not read
here yet). NOTHING OF FP'S IS WAITING TO LAND.

## A read of the telemetry that fails: `fp-telemetry-whole-v2.patch` (landed, bbbf1d7)

sha256 113a8a85d74892a49537bdda2bee19d2a8c26ec9a9770db0ca1aa96910d49bee, base bea411b. VER-G's find, the lead's order. (The first filing,
95bbfba9, was withdrawn for this one: the same mend, C's change to its case.)
`SimHost::telemetry` read straight into the caller's frame. When the audio thread's writes spoiled all eight tries, it said
false over bytes already written, and the interface showed them for one frame.
- **The mend:** `telemetry()` and `scope()` read into spare bytes and swap them in once the read is whole.
- **Where those bytes live:** in the caller's own frame (`TelemetryFrame::spare`, `ScopeFrame::spare`), so readers on different
  threads share nothing. They are allocated at a frame's first read and kept. The audio thread's side is not touched.
  `SimScope::poll` makes a new `ScopeFrame` at each call, so it allocates each time, as it did before.
- **`SimAdapter::refresh`** needs no change of code: the frame it holds stays the last whole one.
- **The case that needs no race (C's):** a frame filled from a host that has played, read again from one that has not: that read
  fails every time, and every member stays. With either read put back it fails at once.
- **The case under contention:** a thread plays blocks of one sample without a pause while another reads. MEASURED: 0.1 s a run; 6 runs gave 872
  to 1882 failed reads of the telemetry and 10 of the scope, none changing the frame. With either read put back as it was, it
  failed 8 runs of 8. Where a machine's reads never fail it says "not judged on this machine" and passes.
- **Run (Linux):** `tee-host-tests` less `[sim]`, `[timing]`, nightly; 27 entries of host, shell, window and `ui.build`; under
  ThreadSanitizer both cases, and `[simhost]` as first filed, no report; lint. Not macOS, not Windows, not the whole tier.

## CI, read 23 Dec 13:26 UTC

- **Windows, bea411b9 (all six):** passed, 1015 tests. **macOS, e19e17c3 (the first four):** passed. **Linux, a5f688d9 (holds
  all six):** build, tests and window tests passed. **macOS, 2e729b92 (holds
  all six; read 14:29):** passed, 1024 tests.
- **The recorder's first page from Windows** (Direct3D 11 on a virtual machine: it proves the recorder runs there, and nothing
  of smoothness): the display read as 64.00 Hz, bgfx's stamps found, SDL's timer hint not set, so 1 ms.
- **It showed a fault of mine:** "3 frames have no split", laid to the clock. The rows say why: each drawn frame followed by
  three or more that drew nothing lost its split, 4 of 4, and none of the 155 others. Mend: `fp-frame-lookback.patch`
  6531265f2cb2282e7cb27d32f6f99283844d32b31a2286217c3dd8d54f571b25, for the next application batch, with a case that fails without it. Until then that
  line of a page may mean only this.

- VER-G (13:38): GO for `fp-frame-lookback`. Its LOW, mended in `fp-frame-last.patch` 630bea5044bca47d978527a65e7f6babebdcbb6188e6170ba24af45ebbe1eac0, over
  it, to land with it: the last drawn frame of a recording that ends on frames that drew nothing was counted as having lost its
  split. Cases for how far back stamps are looked for too. Run: the recorder's 12 cases, `tee-shell-tests`, window gpu, lint.

## The loop's wait can run late: a caution for the 60 Hz test

From the rows of CI's two pages (both VIRTUAL machines, dummy or virtual audio; one run each). For each full-rate frame that
had to wait, how long after FunkGui's 12.8 ms it began:

| | frames | median | 95 % under | late by over 3.87 ms |
|---|---|---|---|---|
| macOS (Metal, 60 Hz) | 532 | 5.42 ms | 10.56 ms | 62 % |
| Windows (Direct3D 11, 64 Hz) | 418 | 0.00 ms | 0.33 ms | 3 % |

MEASURED there; what it means for a real Mac is not known. At 60 Hz the pace is even only if frames are ready before 16.67 ms,
so a wait that ends 3.87 ms late misses the refresh and the queue never fills. On that macOS machine the present took 0.03 ms (nothing held
back) and the page said PACE, 15 % uneven, AT 60 HZ. The wait is SDL's: on macOS it is
`nextEventMatchingMask:untilDate:` (`SDL_cocoaevents.m`, READ). **So on a Mac, a stutter that stays at 60 Hz does not clear the
loop's clock.** The page tells the two apart: "waiting, events" well over 12.8 ms less the work, a present near 0, and PACE.

## Owed, all LOW: a line in a case for each

- `fp-telemetry-whole-v2` (C: GO; VER-G: GO): `SimAdapter::refresh` keeping `have_` after a failed read (an adapter whose read
  fails after a good one, its `value()` the same); one spare shared by all readers.
- `fp-garage-looks`: the size, the program's fields, the document's notes. `fp-scope-pace`: three breaks of its pace that pass.

## How to take this up again

1. **First, that the owner's build is of 2e729b92 or later.** It must hold the first three mends, or the test mixes their
   causes with the display's: an older build shows a hitch every three seconds at any refresh rate. A build of f9bf13a or
   later also has the recorder's two small mends.
2. **Ask:** the refresh rate each display is set to, and whether there is more than one. Then with each at 60 Hz: does the
   stutter go, lessen or stay? Is it a constant unevenness or separate hitches, and when? With the engine stopped, or only
   running? Which workspace is worst?
3. **Run:** the app with `--frame-times`, a minute of what stutters, close the window, send `frame-times.txt`. Once at the
   usual rate and once at 60 Hz, on each machine.
4. **What the answers would mean:**
   - Still there at 60 Hz on a Mac, and the page says PACE with a present near 0: the loop's wait runs late (above). It is
     D-11's clock all the same, by another road.
   - Gone at 60 Hz, and the page says PACE at the higher rate: the 60 Hz theory holds. D-11 goes to FunkGui's owner with the
     two pages under it.
   - Hitches at any rate, and LATE FRAMES for the interface's tick or draw, or the app's work: something in this repository.
     `--frame-rows` gives the times to look at.
   - LATE FRAMES for present or renderer at 60 Hz: the GPU, its driver or the compositor.
   - LATE FRAMES for waiting: the system did not wake the loop in time. See whether it is after an edit (the predictor).
   - AUDIO BLOCKS: the picture steps with the device's buffer. A smaller `--buffer` is the test.
   - Nothing found, and the owner still sees it: it is between the present and the glass, where the recorder cannot see.
