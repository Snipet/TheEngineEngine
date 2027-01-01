# The late answer's test, and the runner that was slow (FP, 1 Jan)

**`docs/handoffs/patches/fp-gears-redrawn-sure.patch`**, sha256 0a568b8cafbea75682c6aa79e61a8662176a6ab06ad07a06f1b5a852e80b2705, commit c93e3ba8, over the branch's 6fd0c711. Tests only: one file, `tests/ui/build/GearsTests.cpp`. For the head of window (B). Reader: VER-E.

**What failed** (run 53117266904, windows-x64, by the lead's reading): `GearsTests.cpp:509: followed >= 2: 1`. CAR's page asks the simulator on another thread what gears the car plays; the case counted the answers that came after the call that asked, and wanted two of four. On that runner three were in before the call came back. Nothing it judges was wrong.

**The seam** is one that exists, `FrameServices::playedCar`: the function the frame asks. The case's service is `ServiceCar::Answers::waited`, whose answer is always ready; what the frame is given stands behind a gate the case shuts before each edit and opens after, and behind it stands what `ServiceCar` leaves there: the last car, `current` false. Nothing in `ui/` is touched.

| case | hung on the runner | now |
|---|---|---|
| `build.gears.redrawn` | two late answers of four | all four late; before the answer the OLD top speed is read from the frame and the key stands; the answer moves the key once and the new speed is written. Two edits answered at once: written, and nothing drawn again. An answer that moves no gear (the drag area): late, always |
| `build.gears.late` | over 150 late of 200; under 100 probes for the drag | one late call (of() does not wait: all 200 in the call is a service that waits); at most 2 probes after the drag's last build is put (the one being asked, and the last) |
| `build.gears.program` | over 20 changes of 40 with an answer on its way; an answer within 0.8 s | changes are made until 20 are trials, or 200 if they give one; none in 2000 is a service that waits. A minute for an answer, which is a fault anywhere and no measure |

**Looked over and left** (no count or branch on an off-thread answer): the other cases of `GearsTests.cpp`, `CarRowsTests.cpp`, `ClutchSlipTests.cpp`: their service waits, and CAR's late car (`build.car.press`) is the case's own value. Where they wait for the predicted curve (`build.gearsnightly.road`, `build.carnightly.press`) they wait a minute or two and then fail: a fault, not a count.

**MEASURED, Linux, 4 cores:**
- Red: the answer out of `CarWorkspace::drawKey` (5 fails); its number alone out (the drag area's); the key moving for nothing (10); of() waiting; each of a drag's builds asked in turn (187 probes); an answer of the program before taken; the program kept.
- **A slow runner made here** (nine calls of ten held 40 ms after they ask, so that the answer is in before they come back): all three green.
- `redrawn` and `late`, 200 times each alone, 200 each in 8 processes abreast, 200 each in 8 abreast beside 12 busy loops: 1,200 of 1,200. `program` beside the same: 8 of 8, and no more were run (each compiles a program).
- What is not shown: Windows. Nothing here compiles for it; the code is the standard's own. The runner proves it.
- **The tier and `asan`**, 1 Jan, 10:28 to 11:23 UTC, on 6fd0c711 and this file: the tier passed 1193, failed 0, skipped 0 of 1193; `asan` passed 508, failed 0, skipped 0 of 508. `ui.build.gears` 37.8 s beside the others.

**VER-E: GO** (11:18 UTC). A LOW, older than this file, for my next change of these tests: that the page follows a drag by the answers to its middle builds is held by no case.
