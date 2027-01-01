# IE-1: a refused gear, and a start that came to nothing, said beside GEAR (31 Dec 2026)

*The owner: "I cannot get out of neutral for those" (the large diesels). M3 found the cause and that no word of it can be read ([m3.md](m3.md)). The lead's grants of 10:23 and 10:56. The owner's pictures: https://claude.ai/artifact/4XsWXidcQhBu8yProm7J8E (private).*

## Each box's reasons (READ in `sim/vehicle` and `sim/ecu`; the shell's words MEASURED unless said)

| Box | It refuses | Why | Does the simulator say so | What a person is told |
|---|---|---|---|---|
| Eighteen-speed | A forward gear | The input shaft over 8 rad/s from the gear's; clutch up, the shaft is the crank | `car.shift` 3 while the lever is pushed | At rest "Clutch: hold Left Shift"; moving "Left Shift, or match revs"; the clutch down and moving "Match the revs" (read) |
| | Reverse | Clutch under 0.5, or 5 km/h and over | **No** | At rest the clutch; moving "Stop first". The shell sees the lever at R and the gear not there |
| | The splitter alone | The same, 15 rad/s | No: the old gear stays in | Nothing |
| Manual, the lever | A forward gear | Clutch under 0.95 down and over 30 rad/s apart | `car.shift` 3 | As the eighteen-speed |
| | Reverse | 5 km/h and over, whatever the clutch | `car.shift` 3 | "Stop first" |
| Manual by paddles, sequential, dual clutch, motorcycle | A downshift | It would pass 0.97 of the redline | **No**: the gear is kept | **Nothing: it wants D's `shiftWhy`** |
| Manual by paddles, sequential, dual clutch | Reverse | 5 km/h and over: neutral | **No** | **Nothing: the same** |
| Automatic, CVT | Reverse | 5 km/h and over: neutral | **No** | "Stop first". The shell sees the selector at R |
| Any, at START | To turn the engine | A gear in, the clutch at 0.75 or under: the starter's switch (`ecu.fm`) | No | "Hold Left Shift, or N"; automatic, CVT, dual clutch "Press N, then START" |
| Any, cold | To catch | START let go too soon | No | "Hold START until it runs" |

- **A wheel:** where its pedals are read, "Clutch to the floor" and "Clutch, or match revs". On Windows none are read (M3), so the key is named. By reading; not run there.
- **The start's words follow the engine, not the box:** they come only where it stays off under the key for half a second. When D's file lets a dual clutch open its own clutch for the starter, its engine turns and the words are not said, with no change here. If D's file leaves the automatic refusing in D, "Press N, then START" stays true for it.

## The file: `ie1-gear-says-v2.patch`

REFILED 31 Dec, 14:20 UTC, sha256 `f42e5efce48237d8406b2ec613c7204d37f95c4a39132761f8d6b7121f813f41` (before it 617daba7, not to be used). One case more, by VER-G's MEDIUM, and the commit's message: a refusal of 0.15 s is not said, five in a row neither; red with the 0.2 s wait taken out, and with the wait counted over several. Nothing else moves; `shell:*` and `gearbox:*` 73 of 73 on it, the whole tier on 617daba7. For VER-G (GO, with D's mend of reverse before it or beside it) and H2 (GO). Over the round's 24, `ie1-notice-by-box`, `fp-tune-notice`, `fp-car-rows-v5` and `fp-page-top`, on 1d41b0ad. No line of `sim/` or `host/`. **The owner has the pictures and has not answered: not to land before.**

- **Where:** a widget of the cockpit's (`GearSays`), left of GEAR, in the warning's ink with a frame, so it does not lean on colour. It takes the rpm bar's room; in a window under 1240 px the engine brake's lamps give way, and LAMBDA. The words are the shell's (`Controls::gearAsk`), for only it knows the clutch's key.
- **Not at once:** a refusal is said after 0.2 s, so a gate passed on the way to its clutch is not one. MEASURED: driven hard through four gears by E on a manual, a dual clutch, an automatic, a sequential and a CVT, nothing was said once.
- **The status line:** the truck's sentence and "the gear did not go in" are out of it. **"clutch: yours (Left Shift)", for a manual with the automatic clutch off, stays its last field and is cut off the same way (by reading).** Not touched: it was not ruled on.

**What the old cases held, and what holds it now:**

| Sentence | Held by | Now |
|---|---|---|
| "eighteen-speed: the clutch is yours (Left Shift ...)" | `GearboxDrivingTest`, by the shift-up key | The same case: E alone gives no gear, and "Clutch: hold Left Shift" is asked |
| "start in L (key 5) with the clutch down" | The same | **Nothing, and it is said no more.** E goes to L by itself; key 1 is still third. `docs/controls.md` says it |
| "the gear did not go in: the clutch down, or the revs matched" | The shifter's edges, a gate at speed | The same case: "The gear did not go in", "Clutch, or match revs" |

- **The picture's own text is read** (`tests/shell/app/GearRefusedTest.cpp`): the words whole, over nothing, close by GEAR, the rpm bar left at least 240 px, at three window sizes. Two cases, 11 to 12 s each here.
- **Breaks, each red:** not drawn; not laid out as it comes; laid over the rpm bar; 80 px from GEAR; LAMBDA keeping its room; a wheel told of a key; an automatic told of a clutch; reverse unsaid; left standing once the gear is in; reverse at speed told the clutch; a start in gear unsaid; said of a start that turns; a cold start unsaid; a start's words left at the next press, and after N.
- **Run, Linux:** the whole default tier 1122 of 1122 (1189 s); the application's tree, no warning of ours, its window and probe tests 21 of 21; lint 0. `shell.app.cases.7` and `.8` took 55 and 57 s beside the others, near K's 60. NOT run: `asan` (its preset has no `shell.*`), nightly, macOS, Windows, a real window by hand, a real wheel.

## Next: the truck's clutch worked for the driver

Filed: [ie1-truck-hands.md](ie1-truck-hands.md). With it these words are seen on a truck only with the automatic clutch off, or by a wheel's shifter.
