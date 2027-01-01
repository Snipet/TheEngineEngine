# S1: where the ECU reads its maps, told (`s1-tune-loads`)

`patches/s1-tune-loads.patch`. Window (C), under the one bake, right behind `s1-cam-light-pedal` (the lead, 1 Jan, 10:41, 10:43).
FP lent `TuneWorkspace.cpp`, `TuneDemo.cpp`, `tune.md`; `fp-tune-dots` lies behind this. Readers: VER-F the fields, VER-E the page.

**The fault.** TUNE lit the cam maps' cell at the manifold's load. On a light pedal the ECU reads them at 0.65 and the plate asked for (the pedal, on every shipped build): the
V12 at 1000 rpm and 0.15 showed 0.94 and was read at 0.80. Who edited the cell under the dot heard nothing change.

| `tel.ecu.` | What | Against `ecu.load` |
|---|---|---|
| `camLoad` | where both cam maps are read | less on a light pedal |
| `sparkLoad` | where the spark's map is read | its formula over 1 atm, a table over the air outside |
| `knockLoad` | where the last charge read the knock-limit table, in use or not | over 1 atm always |
| `pedal` | the ECU's own pedal, the pedal map's y axis | a held speed or a blip moves it, not the foot |

On the page this file draws the two cam dots alone, by `camLoad`, and by `ecu.load` where a program lacks it. FP draws the
others. `docs/models/ecu.md` and `docs/ui/tune.md` in step; each field has its demo value.

**It moves the tables' KEYS alone, no VALUE, no sound.** The fields are written, and read by nothing in the simulator; the knock
table is read at the same quotient as before, now kept in a field. Measured: 24 held points (the V12 and the turbo four, three
speeds, four pedals), torque to 0.001 N m, load, cam, knocks and retard the same to the last digit without and with it.

**Cases, and what turns them red.** At 80 kPa and a full pedal: load 0.984, the spark's 0.777, the knock limit's 0.773.

| Broken | Red |
|---|---|
| TUNE's cam dots by `ecu.load` (today) | `ui.tune.camlive` |
| `camLoad` told as the averaged load | the cams' case |
| `pedal` told as the foot the application sends | the same case: a speed held with the foot up |
| `sparkLoad` told as `load`; `knockLoad` over the air outside | the thin air's case, each its own line |

**Known.** An intake cam parked too late is advanced by a second reading, at the manifold's own load; the dot shows the map's. No
shipped build has one. Under `ecu.model 0` the four are 0, as `load` is.

Day tier, over `s1-cam-light-pedal` on the window's tree: 1171 passed, 1 failed of 1172 (host.sim.bakes, the keys).

Refiled 11:19 as 67b6ea99 (for c19e9923): `scripts/lint.sh` was red, which I had not run (FP's finding): the knock table's quotient moved
to a line of its own, and `scripts/lint-air.allow` named the old one. That one line of the list changed, no code; lint green on
both of my files.

Renewed as b005c34f (for 67b6ea99): laid over `s1-cam-light-pedal` 7a7b59e4, whose bound goes by the plate asked for; the same
fields, the same page, three lines of words. The tier over both is running.

**b005c34f IS VOID: use 62fbb326.** FP found it (11:32): my merge of this file onto the renewed bound took the pedal map's read out of
the ECU, and the throttle with it. `git am` and the lint were clean, and I filed it before its tier had run and without running its
own cases on it, where five checks go red. The line and its comment are back; `ecu1.fm`'s difference is the two fields, their
resets and their two reads, read line by line. Beside them the case reads the plate. 182 rows (held, idle, 14 builds) are the
same to the last digit as before either file's last change. The tier over both runs.

## Where it stands at the pause (1 Jan, the owner's word passed on by the lead at 12:02)

**Filed now: 0e653d93 (for 62fbb326), over `s1-cam-light-pedal` 7a7b59e4. ITS DAY TIER HAS NOT RUN: not ready to be laid.** The same
`sim/`, page and demo as 62fbb326; only its cases grew:

- **The lead's case (11:34):** the throttle follows the pedal's map on the running ECU. The V12 at 3000 rpm on a full pedal: load
  0.981, 605 N m; its pedal's map drawn at 0.2 while it runs: 0.792, 239 N m. On b005c34f it is red (0.457, -29 N m).
- **VER-E's:** `ui.tune.camlive` asks the exhaust cam's row too; that row put back to the load turns it red. The demo is unmoved (the
  field is the case's own: in the demo it moved two pictures).

Run: its three cases on the simulator and `ui.tune`, `ui.air`, `ui.dyno` (45 of 45); lint; `git am` of the pair.

**Did a tier see b005c34f? Yes, at once, without the new case.** The older cases over its simulator: 10 red of the first 30 to end
(two entries of the exhaust on an engine, core's engine cases and idle cases, the diesel's governor, the host's sim cases, two of
combo's fast, the ECU's whole, vehicle.launch), of which host.sim.cases was not looked into. Stopped there, 450 in all. The fault was
mine: I filed before I ran.

**"The same to the last digit", said again of the pair:** the sim of 62fbb326 and 0e653d93 against the bound alone by the pedal:
182 rows, held and idle, 14 builds. Not run on the pair: away in first (70 rows; equal for the bound by the plate alone).

**Running at the pause:** nothing. Stopped by me: the tier on 62fbb326 (started 11:38, for the new cases' sake, no result) and the
run over b005c34f above.

**Next, in order:** (1) the day tier over 7a7b59e4 and 0e653d93 (some 20 minutes; `host.sim.bakes` alone may be red); (2) the sum to
FP, VER-F, VER-E, P and C: they hold 62fbb326, whose simulator is the same; (3) the three readings; (4) the knock's ring, after
C's tables.
