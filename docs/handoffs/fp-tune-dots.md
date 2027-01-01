# TUNE's live dots: at the cell the ECU reads (FP, 1 Jan; the lead's ruling of 10:43)

**`docs/handoffs/patches/fp-tune-dots.patch`**, sha256 1fa18590afd3519b5c96a9a21a25b6b2113a692fa78b3f96048af91f40ac7866, commit 98d444b9. For window (C), behind `s1-cam-light-pedal` (e59c91df) and `s1-tune-loads` (67b6ea99), whose numbers it draws. `ui/views/tune/TuneWorkspace.cpp`, `docs/ui/tune.md`, one test file. No `sim/`. Reader: VER-E.

**The principle:** a person edits the cell under the dot and must hear it. So every dot is drawn at a number the ECU tells, never at one the page reckons; a number that is not there draws no dot.

| map | the dot went by | the ECU reads it at | now |
|---|---|---|---|
| Spark | the manifold over the air outside | its formula over 1 atm; its table over the air outside | `ecu.sparkLoad` |
| Knock limit | the same | 1 atm, always (whether it should is C's and VER-F's card: the dot follows) | `ecu.knockLoad`; no dot before a charge has read it |
| Pedal to plate | the foot the application sends | the ECU's own pedal: a held speed or a blip moves it | `ecu.pedal` |
| Boost target | the gear, 0 and R too: the cell was right, the words said 0 | below first as first | the same floor |
| Cams | S1's: `ecu.camLoad` | | |
| Lambda, lift | `ecu.load` | the same | as it was |
| any, under the reference ECU | the corner (its loads are 0) | it reads no map | no dot |

The slices under the table say "along gear" and "along pedal" on those two maps; they said "load".

**The case, `build.tune.dots`** (15.8 s, in `ui.build.tune`) asks the running ECU and not a number: the V12, held at 3,000 rpm; each of the eight maps laid flat, the lit cell alone raised, and what the ECU has from that map must move by its share. At sea level and at 80 kPa: 0.53 to 0.95 of the edit read on all sixteen. Then the spark's formula in use over a drawn table (the dot in the row it is read at: 0.777), and the reference ECU.

**Red on** the page as `s1-tune-loads` leaves it (6: the knock limit's at 80 kPa heard 0.04 of the edit the wrong way, the pedal's had no dot, the boost's words, the reference ECU's corner), and on each of: the spark by the load; the knock limit by the load, and by another; the pedal by the foot; the cams by another load; the words; a dot with the reference ECU.

MEASURED, Linux. The Windows look: clean. **What it caught on its first day:** S1's renewal of 11:31 (`s1-cam-light-pedal` 7a7b59e4, `s1-tune-loads` b005c34f) lost the one line that reads the pedal's map between the two files, clean under `git am` and lint: the throttle followed no pedal, and `build.tune.dots` was red on it (an edit of the pedal's map heard 0.000; a full pedal at 0.42 of load). With the line back where 7a7b59e4 has it: green, MEASURED. S1's next, `s1-tune-loads` 62fbb326, has it back: sixteen of sixteen, 0.55 to 0.86 of the edit read, lint ok.

This file goes over 62fbb326 as filed. The run begun at 11:24 was stopped by me, its base being replaced; the one that counts began at 11:40 UTC on 6fd0c711, `fp-gears-redrawn-sure`, S1's two and this (4f54b160). **MEASURED, Linux, ended by 12:23 UTC: the tier passed 1193, failed 1, skipped 0 of 1194** (`host.sim.bakes`, five cases at `EngineTest.cpp:1659`, `knockLimitCurrent`: the shipped tables' keys, stale on S1's `sim/` until the window's bake); **`asan` passed 509, failed 0, skipped 0 of 509.** `ui.build.tune` 28.0 s in the tier. No picture was looked at but by the cases: the words alone change.
