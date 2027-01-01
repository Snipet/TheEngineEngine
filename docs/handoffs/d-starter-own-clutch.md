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

## A start in gear with H2's starter under it (the lead's question of 31 Dec, 23:18)

H2's half second of help (`h2-starter-back-v3`) asks for neutral or a clutch that is down, so a box that works its own clutch does not get it in gear. Does any build start in neutral and
not in gear? **MEASURED, 1 Jan: none, warm, as the application starts an engine.** My stack (c9aec5a3) with H2's `h2-starter-back-v3` (91c3d28d: taken from the folder before it was filed; the filed one is the same to the byte, H2's word); 305 builds, each
run warm, idled 3 s, stopped, a gear asked with the engine off, started: after 4 s with START let go as it catches, four moments; the key off for 0.2 s, four moments; after 4 s with
START held 3 s.

- **Of the 300 whose engine runs at all: 2700 starts of 2700 in gear live,** 2511 by the paddle, 189 by the lever with the pedal down (the eighteen-speeds and the boxes that take no gear by the paddle;
  the probe pressed the pedal on the automatics too, which have none: in the application they start in neutral alone, and the light says so).
- The five that never start, in neutral either: five of the combination tests' found faults (`x007`, `x026` twice, `x036`, `x039`), under `combo/findings`.
- **The large diesel trucks have no such door.** An eighteen-speed is not a box that works its own clutch: in gear with the pedal up the starter is held off and the light says so; with it
  down H2's help is there as in neutral.
- **Cold, one in twelve:** the V8 of `combo/pack/v8-pops-*`, on the Maps ECU, which H2's help does not reach: START let go 0.15 s after the press, in gear: dead once in 12 moments, in neutral
  never; the same with H2's file and without it; held, it lives 12 of 12. On main, before this file, 31 of its 36 starts in gear die. The other builds were run cold at four moments, by a
  probe that held START 3 s: none that lives in neutral died in gear but these three of that one engine.

Probe: `probes/d-gear-start.cpp.txt`.
