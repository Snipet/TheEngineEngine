# G: a tail bore typed while idling, by day at one moment on the application's engine (`patches/g-tail-one-moment.patch`)

**Status: FILED; VER-G GO, no condition (19:27Z) (30 Dec).** Tests only, `tests/sim/exhaust/TailJunctionTest.cpp` alone, one commit `5fb00689` over
`g-rebuild-seeds` (head `3f6dc183`, the window's 23 with it). The patch's sha256 is
`8249916b9a8a2e4780b6d3f149fd39ad7a48b75ddfbfc06e7f28006508df63be`. `g-junction-step` 3af20f0a keeps its place and its
sum.

## Why

VER3 timed the window's day cases alone (30 s a case by day). `g-junction-step`'s "a tail bore typed while idling is
not heard as a tick, five moments" took 34.4 s, and the entry `exhaust.engine-2` 169 s, where it was 96 on the head.

## What it does

- **By day, one moment on the application's engine:** `first`, 3600 samples into the beat, with the build reached by
  `reset(rate)` then `applyBuild`, as a fresh open draws it.
- **The other moments are the night's.** "a tail bore typed while idling is not heard over a whole cycle" already
  holds 75 starts 80 samples apart, and the old five are among them. So no new entry is needed.
- **The case is renamed without a comma** ("... at one moment"). Catch splits a name at a comma, so neither the old
  name nor the first new one selected the case.

## Why one moment: the breaks (measured, Linux, on the window's 23 with `g-rebuild-seeds`)

`first`'s tail bore typed 4/3 at 4 s, typed over left alone, at the five moments of the old day case:

| | the application's engine | the engine the harness has always drawn |
|---|---|---|
| unbroken | 1.42 to 1.55 | 1.37 to 1.43 |
| b11: bc07e8f6's spreading taken out (junction and end step once a control step again) | 3.13 to 3.39 (5 of 5 red) | 2.82 to 3.09 (5 of 5) |
| b12: the end's part alone out | 2.61 to 2.87 (5 of 5) | 2.31 to 2.58 (2 of 5) |
| b13: the junction's part alone out | 2.72 to 2.97 (5 of 5) | 2.40 to 2.59 (3 of 5) |

So on the application's engine one moment catches each break, and 3600 is where the weaker part reads highest.

**The day case itself at 3600** (the bound 2.51):

| run | reads | result |
|---|---|---|
| unbroken | 1.490 | green |
| b11 | 3.372 | red |
| b12 | 2.837 | red |
| b13 | 2.973 | red |

## Times, alone, on my machine (the window's 23 with `g-rebuild-seeds`)

| | before | after |
|---|---|---|
| the tail case by day | 35.1 s (five moments) | 14.0 s (one moment) |
| the entry `exhaust.engine-2` | 169 s | 148 s |

About 8 s of the one moment's 14 is the case's own player compiling the sim. My cases in the entry each make their
own player (`test::enginePlayer`): this one, "a size typed on a three-pass muffler at idle" 13.7 s, the pack's
`[part-2]` 11.6 to 16.5 s, and the glide's 10.2 s.

## What the entry is made of after (148 s; for K, whether it is split)

| case | s | whose |
|---|---|---|
| an engine bore dragged on the older exhaust, six times the engine's own corner | 17.7 | N1 |
| a muffler typed to a three-pass is the one built from the start: its packing | 16.5 | G (the pack) |
| a tail bore typed while idling, at one moment (14.0 alone) | 15.9 | G (this) |
| an engine bore typed on the older exhaust, its tail 8 times faster than the ramp | 14.8 | N1 |
| a tail bore typed while idling is not heard as a tick (the older case) | 14.1 | g-solve-open |
| a size typed on a three-pass muffler at idle | 13.7 | G (the junction step) |
| the eight others | 55.3 | |

## Not done, said

- **Bringing the entry to 90 by the same means is not possible.** My other three day cases there are at one start or
  one pair already.
- **Sharing the entry's kept player** would save some 8 s a case. That is `EngineTest.cpp`'s, file-local: moving it to
  a header my cases reach. But a kept player carries its controls from case to case (a held dyno speed left set), so
  each case would have to set every control it does not use. A bigger change than tonight's; for K and the lead.
- The night's 75-start case still runs on the harness's own engine.

## VER-G's read (19:27Z, measured by VER-G on the 23 with `g-rebuild-seeds`, cited as VER-G's)

- GO, no condition. As filed: 1.490, 12 s alone. VER-G's own edits of the three breaks: both parts out 3.372, the
  end's 2.837, the junction's 2.973, all red, the same figures to the digit.
- The order is the application's. The night's 75 starts hold the five old moments. `exhaust.engine-2` takes the case
  by tag, and nothing names the old name.
- **What passes it (VER-G's):**
  - the junction's step spread over 2 samples in place of 16 reads 2.480 for 2.51: a stair cut to an eighth is not
    caught;
  - the exit losses alone stepped read 1.488: not heard on `first`.
- VER-G's thump probe for form 3: `docs/handoffs/probes/verg-thump.cpp.txt`.
