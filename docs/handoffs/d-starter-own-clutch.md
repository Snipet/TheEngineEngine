# d-starter-own-clutch: a box that works its own clutch starts with a gear in (card D, 31 Dec)

**FOR THE NEXT `sim` WINDOW**, the second of four (after `d-clutch-state-tel-v4`). Reader: VER-E. M3's finding, the lead's ruling
of 10:30 and 12:02.

**The patch:** `patches/d-starter-own-clutch.patch`, sha256 71ea0a1973f86a0d6dd3cd9545e0918c5d7b06e3e33ac4f1feb83f9b2a49d44b, commit 46835924.
Over the light's v4 (sim 2fd31a1f, tests d3939cdd) it gives sim 3acc1067, tests 8d3f1eb0.

## What was wrong, and the mend

- The starter's switch asks the clutch pedal in gear. It asked it of a dual clutch, a sequential, a manual on its paddles and a
  motorcycle too, whose clutch is their own: a gear asked before START left the default car dead until neutral.
- `Car::ownClutch()`: those start. A manual by the lever, an eighteen-speed and an automatic keep the switch, and
  `tel.car.starterHeld` says that it holds the starter off, for a frame's words.
- **The reference's car on its paddles too: a stated departure** (`tests/sim/ref-starter-paddles.patch`); `sim/ref` is untouched. To
  take it out alone: `ownClutch`'s line for model 0, that file and its name in `Ref.h`.

## MEASURED

| | before | after |
|---|---|---|
| a gear asked, then START: the default car, the rally five, the V8 coupe on paddles | dead | runs |
| the superbike switched off in gear, started again | dead | 1,539 rpm |
| a manual by the lever and the 15 L truck, the pedal up; down | held off; starts | the same, and `starterHeld` says it |
| the null's new row, by the shifter | the same to the bit | the same to the bit |
| the null's new row, on the paddles, with the departure stated | | the same to the bit |
| the record: the untouched original on the paddles; ours | | 0 rpm; 1,468 |

- Four breaks, each red on a case. The shipped builds' census (MEASURED, 13:33 UTC: 305 builds, free, both channels hashed, against sim d872f13f): **305 of 305 the same to the bit.**
- An automatic that finds its gear while cranking (the pickup, some 0.3 to 0.5 s in) loses the starter then, as before.

## The tier

`ctest -LE nightly -j4`, 13:56:11 to 14:14:28 UTC: **1105 passed, 2 failed, 0 skipped of 1107**; the two are the stale tables
(`host.sim.bakes`, `ui.build`). For its first two minutes light git and lint runs of mine shared the machine. `vehicle.clutch` 199.5 s in it: over the
90 s of 01-rules section 3, by the cases of this window and of `d-clutch-closing`; `d-clutch-case-day` and `d-window-cases` bring it back. Lint exit 0.
