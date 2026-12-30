# Charges lost and given twice while a cam's phase moves (S1, 24 Dec)

**PAUSED, 25 Dec.** Both patches of this page are filed; nothing here is half done. S1's whole state: the head of `s1-large-size.md`.


*[`patches/s1-cam-events.patch`](patches/s1-cam-events.patch), for the steady bake's window, not applied. VER: GO. N3 found the lost charges. All figures are mine unless a name stands by them, on the unmodified simulator of the tip (sim of b458b75), dev build, Linux.*

**The answer.** On 13 of the 17 shipped four-strokes whose cams move or switch, `first.json` among them, about one cycle in a hundred at some speeds had no charge, or had it twice. The simulator found a valve's closing by asking whether the crank passed its angle between two samples, and the cam's phaser moves that angle. The patch makes each event come once a cycle. **No shipped build I counted loses or doubles one with it.**

## What a person will hear

At a steady speed under full throttle, some engines had a stumble once or twice a second: a cycle that did not fire, and the engine catching itself after it. **It goes away.** Nothing else in their sound is meant to change.

| Full throttle, held 20 s | Cycles more than 1 dB off the rest: today, with the patch | Torque (N m): today, with the patch |
|---|---|---|
| V6 twin-turbo pickup, 3014 rpm | **35 of 502**, 0 | 596.5, **604.4** |
| Straight six twin turbo, 1814 rpm | **29 of 302**, 0 | 398.4, 396.2 |
| Hot-vee V8, 3740 rpm | 15 of 623, 0 | 685.1, 688.7 |
| V12, 6675 rpm | 4 of 1112, 0 | 660.1, 662.6 |
| Flat-plane V8, 3200 rpm | 1 of 533, 0 | 377.2, 380.4 |
| Turbo four, 3356 rpm | 0 of 559, 0 | 334.5, 334.5 |

- **In the car (N3, the V6 pickup, one run each):** a full-pedal pull loses none; it leaves the map's slope in under a second. At 0.3 and 0.5 pedal over 45 s, 26 and 29 charges are lost: a single random miss about every 1.5 s in the 3000 to 3700 rpm the box holds.
- **What to listen for:** the V6 pickup (`v6-35-twin-turbo-pickup`) on the engine dyno at 3000 rpm, or the straight six (`straight-six-twin-turbo-30`) at 1800, full throttle, before and after. The flutter in the note is the fault.
- **The turbo four and `first.json`** had the other face, a charge given twice. In what I measured that is neither heard nor felt: the second charge replaces the first before it burns. It counted its heat and its valve's click twice.
- **The torque's steadiness:** its spread halves on the V6 (13.7 to 7.1 N m), the straight six (14.3 to 7.0) and the V8 (5.1 to 2.3).
- **The straight six's mean does not rise here** because 20 s is too soon: its turbos take two to three minutes to come up at that speed. Settled, it gains the most of all: the next section.
- **A cam dial dragged while the engine runs** (VER: the V6 at 3014 rpm, the intake cam moved 20 degrees either way every half second, 20 times): 15 charges lost and 3 twice today, none with the patch.
- **Nobody has listened.** These are levels of the left channel, a cycle at a time.

**Which of the events a person meets: the lost charge alone.** One event dropped by hand in cylinder 1, against the same run without:

| | V6, 3014 rpm, full pedal | V6, 0.3 pedal | Turbo four, 3356 rpm, 0.3 |
|---|---|---|---|
| A charge lost: that cycle's gas torque (N m) | **-119 of 710** | **-61 of 411** | **-75 of 306** |
| The exhaust's opening unseen | within the scatter | within the scatter | within the scatter |
| The exhaust's closing unseen | 0.00 | 0.00 | 0.00 |

A cylinder whose exhaust opening goes unseen still blows down: the valve opens by its area table. Only the pipe's fire and its fuel account miss it (read). The cycles after differ by up to 10 N m, as they do when nothing but the random numbers is changed.

## The torque it gives back

**At the five speeds where P's census blames a missed charge** (`p-bake-steady.md`, 3j), full pedal, three runs each with the air nudged by 0.01 K; N m, the middle run:

| | Today | With the patch | Gain |
|---|---|---|---|
| **Straight six twin turbo, 1833 rpm, settled 300 to 400 s** (two runs) | 477 to 489 | **549 to 550** | **+14 %** |
| Straight six twin turbo, 2623 rpm | 535.4 | 548.8 | +2.5 % |
| V6 pickup, 3008 rpm | 593.6 | 602.2 | +1.4 % |
| High-rev six, 1959 rpm | 280.7 | 285.8 | +1.8 % |
| Four-cam V8, 6314 rpm | 479.3 | 481.1 | +0.4 % |

On the last four, the patched engine with its cam moving makes what it makes with the cam held still, within 0.2 %: nothing is left to give back.

**The straight six at 1833 rpm: the lost charges push its turbos into surge, and they never leave it.** Each lost charge is a jolt in the air the engine draws. The compressors sit near their limit at that speed and start to blow back through themselves.

| Settled, full pedal | Boost | Surging | Torque |
|---|---|---|---|
| Today | 67 to 70 kPa | yes, throughout | 477 to 489 N m |
| With the patch | 100 kPa, the wastegate's setting | no | 550 N m |

- **It holds itself up:** stopping the cam on today's engine once it surges stops the lost charges but not the surge; it settles at 77 kPa and 512 N m.
- **It is slow:** for the first minute the two make the same torque, within 2 %, because surge spins the turbos a little faster. A hold of 20 s, mine or a bench's, does not see the difference.
- At 2623 rpm today's engine surges on and off at full boost, and the V6 pickup now and then; with the patch neither does once on boost.
- **Not cured by this patch:** at 0.15 pedal and 1814 rpm this six surges on both simulators. That is the engine's own match of turbo to speed.

## The cause

Each cylinder's events are looked for a sample at a time: did the crank pass the angle since the last sample? (`Cylinder::passed`.) Every 16 samples the phaser writes a new angle (`Valvetrain::place`).

- **The angle steps back past the crank** (the cam advancing): the crank is short of it at one sample and past it at the next, but past the *new* angle at both. The event is not seen. At the intake's closing no charge is made, and that cycle burns nothing.
- **It steps on past the crank just after the event** (the cam retarding): the crank passes it a second time.

**Measured, 10 s holds, full throttle, 288.15 K, every sample looked at:**

| | Closings lost | Twice | The phase at the closings |
|---|---|---|---|
| V6 pickup, 3014 rpm | 18 of 1507 | 0 | always advancing |
| V6 pickup, 3686 rpm | 20 of 1843 | 0 | advancing at 93 % |
| Straight six, 1814 rpm | 17 of 907 | 0 | always advancing |
| Flat-plane V8, 3200 rpm | 16 of 2133 | 9 | advancing at 68 % |
| Turbo four, 3356 rpm | 0 | 9 of 1119 | always retarding |
| Turbo four, 4144 rpm | 0 | 10 of 1381 | always retarding |
| **All six, the phaser frozen** | **0** | **0** | |

So the turbo four did not escape: a net count hides a charge given twice. I had predicted lost and doubled in equal numbers. That was wrong: the phase moves in step with the firings, so at every closing of an engine it is going the same way.

## Everything of the same kind

| Event | Its angle moves? | Seen |
|---|---|---|
| Intake closes (the charge, the trapped gas's books, a click) | the intake phaser, continuous lift | lost and twice, at holds and in pulls |
| Exhaust opens (what lights in the pipe), closes (the residual gas) | the exhaust phaser | up to 3 lost and 1 twice in 6 s of tipping in and out |
| A two-stroke's exhaust port, closing and opening | its power valve | 2 closings lost in 1172 turns |
| The change of stage | each lobe only while its valve is shut on both | none in two runs, 3933 cycles |
| The spark; a diesel's injection | no: set once a charge, well before it | none |
| A rotary's port edges, written while running | N1 moves them only while shut | not run |

## The mend

`core/event.fm`: an event is armed while the crank is a quarter of a cycle or more short of its angle, and comes at the first sample at or past it, wherever it then is. Once come, it is not armed again until the crank nears it on the next cycle. At an angle that holds still it comes at the same sample as before, to the bit.

**Five cases** (`tests/sim/core/EventsTest.cpp`): holds on the V6 and the turbo four; the V12 at a third of the pedal, where both cams move; a pull and a tip-in; both phases thrown 6 degrees back and forth every 7 samples; a two-stroke through its power valve's range. All five fail on today's simulator. **The thrown phases found a fault in my first version:** half a cycle away from the event the angle turns over, and a small move there set it off half a cycle late.

**Broken once each, and a case fails for every one:** each of the five events put back to the old test, the arming at any distance short, and no limit past the angle.

**Every shipped build** (parts apart; 161 four-strokes, full throttle at 35, 55 and 75 % of the redline, 2 s each): 13 lost or doubled today, 0 with the patch.

**N3's own table, on the mend** (its section 2c: 14 builds at every speed of their cam maps, full pedal; four speeds at 0.3; every sample read; and a pull with its lift, on the dyno): **0 lost and 0 twice in every one of the 185 cells** (114 at full pedal, 57 at 0.3, 14 pulls; 693,253 closings).

**The census of the shipped builds** (their sound and speed hashed: 1 s of idle, 1 s at full throttle, 1 s shut): 41 of the 306 move, 16 of the 167 and 25 of the 139 parts. Every one has a cam that moves. The other 265 are the same to the bit.

**The tests** (1036, dev, Linux, on the base before the last landings): two failed, both explained.

- `host.sim.bakes`, five of its 19 cases: the table shipped with `first.json` was baked on the simulator as it was. It fails so for every simulator change until the window's bake, as it did for my earlier patches.
- **"Geometry in place: a listed engine's displacement"** compares a changed engine with a fresh one, field by field, and named the new armed bit. The bit is the crank's place and nothing more: 13.8 million readings on two builds, none otherwise. The two runs' cranks stand elsewhere. The patch names the bit in that test; I did not loosen anything else in it, and its six cases of this kind pass.

Of the nightlies I ran the 20 of the valves, core, ECU and boost: all pass. **On the tip of today** (my three listener patches and N1's landed since) I ran only the five cases here and three of the geometry's: they pass. The whole set runs there next, with the second patch on.

### What it does to the baked tables, and which way the shipped ones were wrong

**Bake after it.** The whole bake (`cams.py`) gives back all 28 shipped tables on today's simulator. On the mended one it moves the tables of the 14 builds with a phaser and none of the other 14. Much of that is the bake's own unsteadiness (P's `p-bake-steady.md`: a millionth on the rod does as much), so I ran each sweep alone, from the shipped tables, on both simulators, and the spark sweep twice more on today's with the rod a millionth longer and shorter.

**At the points where charges were lost** (full pedal, over 0.5 % lost by N3's count: 33 points, 8 builds):

| Against the shipped simulator | Torque, mean | The knock limit's retard, mean (one point's range) |
|---|---|---|
| **The mend** | **+1.2 %** (0.0 to +4.0) | -0.06 deg (-0.5 to +0.6) |
| A millionth longer rod | +0.2 % (-1.7 to +5.4) | +0.05 deg (-0.4 to +0.6) |
| A millionth shorter rod | -0.3 % (-5.2 to +2.6) | +0.01 deg (-0.3 to +0.4) |

- **At full pedal the knock limit was measured right.** The mend moves it no more than a nudge does. The torque there was measured about 1 % low.
- **On the straight six at part load the new table asks for less, and I do not trust all of it.** Two nudged copies of each simulator agree with their own:

| Straight six twin turbo, degrees held back | Load 0.20 to 0.71 | 0.96 | 1.22 | 1.47 |
|---|---|---|---|---|
| 1814 rpm, shipped (and two nudged) | 5.2 (5.2, 5.2) | 7.2 (9.5, 8.7) | 4.6 (4.5, 4.6) | 7.5 (7.3, 7.3) |
| 1814 rpm, mended (and two nudged) | 0.0 (0.0, 0.0) | 0.0 (0.0, 0.0) | 2.6 (2.5, 2.5) | 6.9 (6.8, 6.9) |
| 2629 rpm, shipped | 0.0 | 3.3 (4.1, 3.7) | 4.1 (3.9, 4.7) | 6.8 (6.8, 7.0) |
| 2629 rpm, mended | 0.0 | 0.0 (0.0, 0.0) | 1.6 (1.7, 1.7) | 5.6 (5.7, 5.6) |

  - **At load 1.22 the change is real:** at quarter pedal today's engine surges and breathes hotter air; the mended one does not.
  - **At 0.96 and below, 1814 rpm, the new 0.0 is a gap in the bake, not a measurement.** The bake goes down the pedals and stops at a speed once it no longer knocks. Mended, it stops at 0.25 pedal. But at 0.15 pedal the engine surges and knocks again: held there, both simulators take back 11 degrees. The shipped table has a value there only because the fault kept the bake going one pedal further.
  - So after a new bake the live knock control must catch that corner alone. **The bake should measure the pedals below, too.** *(The first filing of this page said the engine did not need that retard. That was wrong.)*
- **The other 13 builds:** their knock tables move about as much as the nudged ones do (largest: 2.9 deg on the V12, against 1.8 nudged; 2.6 on the turbo four and on the V6 without turbos, against 2.6 and 3.0).
- **The cam sweep alone** holds each phase still, so it loses little: no torque in it moves by more than 2.5 N m. The phase chosen moves at 6 speeds of 5 builds, by 1 to 11 degrees, where the torque is flat. No nudge was run on that sweep.

## A second thing: the phase never rested

*The second patch: [`patches/s1-cam-maps-smoothed.patch`](patches/s1-cam-maps-smoothed.patch), on the first. H2 read the ECU ahead of it and found the load's part; its account is `h2.md`, section 7.*

**At a held speed the phaser moved all the time,** at 95 to 199 degrees a second. The cams' maps were read every 16 samples against the crank's speed and the manifold's pressure *of that moment*. Both swing with each firing, and the maps are steep in both: 15 degrees over 700 rpm on the V6, 1.5 to 3.25 degrees for each hundredth of load between 0.75 and 0.95 (H2). The phaser followed as fast as it can. N3 saw the same by its own hand: the phase asked swings 48.1 to 50.0 degrees on the V6, at the same crank angles every firing.

**What it costs with the events mended: nothing I can measure.** At six full-pedal holds the torque moves by 0.3 N m or less and the cycles' levels by 0.01 dB. This patch is for being right, not for the sound.

**A real phaser (judgement, no source looked up)** has about the pace the model gives it, 200 degrees a second by default. Its ECU reads a speed and a load averaged over a good part of a cycle, so it would not be asked to follow a firing.

### What of the ECU a ripple moves: the cams alone

The spread of what each map asks for at four full-pedal holds, the events mended (the 5th to the 95th part in a hundred, about its mean):

| | V6, 3014 rpm | Straight six, 1814 | 1.5 four, 1500 | Turbo three, 1800 |
|---|---|---|---|---|
| Crank speed (rpm) | 69 | 82 | 133 | 202 |
| **Intake phase asked (degrees)** | **0.68** | **0.66** | 0.00 | 0.00 |
| Spark, each charge's (degrees) | 0.03 | 0.06 | 0.07 | 0.04 |
| Mixture (lambda) | 0.0003 | 0.0003 | 0.015 | 0.004 |
| Exhaust phase, lift, boost target, plate | 0 | 0 | 0 | 0 |

The spark looked the likeliest and is not moved: it is read once a charge, at the same crank angle of each firing.

### The mend

- **The two cams' maps** (`sim/ecu/ecu1.fm`) are read at `speed.avg`, the smoothed speed the idle and the driver already use, and at a load smoothed over the same 35 ms.
- **The valvetrain's own schedule** (`lab.fm:456`), which a build with no cam map runs, is handed the smoothed speed (`ecu.rpmAvg`, so it holds under the reference's ECU too).
- **Nothing else changes** (the lead's ruling, 23:11): the other maps, the limiter, the launch, the anti-lag, the nitrous, the traction's gate, the idle, the key, the change of stage, the deactivation and the float read what they did. `default` and the hot hatch, which have no cam map, give the same output to the sample through 3 s on the limiter.

**How far the phase travels in a second** (8 s settled, 288.15 K):

| Held point | Before | After |
|---|---|---|
| V6 pickup, 3014 rpm, full pedal | 151 | 5 |
| 3.2 six, 2000 rpm, 0.15 | 145 | 7 |
| V12, 6675 rpm, full | 158 | 2 |
| V12, 2086 rpm, 0.3 | 196 | 10 |
| `cams/dohc-vvt` (no map), 2275 rpm, full and 0.2 | 175, 58 | 5, 2 |
| **V6 pickup, 3014 rpm, 0.2** | 199 | **54** |
| **Turbo four, 2900 rpm, 0.15** | 199 | **119** |

**Every shipped build with a phaser, held at full pedal** (35, 55 and 75 % of the redline, 2 s after 3 s; how fast the phase moves, in degrees a second: the first patch alone, then with this one):

| | 35 % | 55 % | 75 % |
|---|---|---|---|
| Boxer four turbo | 140, 7 | 97, 3 | 165, 3 |
| Economy four | 0, 0 | 44, 1 | 0, 0 |
| Flat-plane V8 twin turbo | 0, 0 | 87, 1 | 0, 0 |
| Flat-plane V8 4.5 | 144, 3 | 0, 0 | 198, **32** |
| Four-cam V8 | 0, 0 | 108, 2 | 51, 1 |
| High-rev six | 0, 0 | 0, 0 | 67, 1 |
| Straight six twin turbo | 197, 12 | 169, 4 | 0, 0 |
| Three-cylinder turbo | 0, 0 | 193, 10 | 0, 0 |
| Turbo four, and `first.json` | 147, 8 | 185, 9 | 36, 0 |
| Hot-vee V8 | 0, 0 | 101, 2 | 0, 0 |
| V10 | 37, 1 | 154, 2 | 193, 6 |
| V12 | 0, 0 | 155, 2 | 157, 2 |
| V6 without turbos | 0, 0 | 0, 0 | 35, 1 |
| V6 pickup | 0, 0 | 197, 12 | 0, 0 |
| `cams/continuous-lift` | 178, 5 | 173, 3 | 0, 0 |
| `cams/dohc-vvt` | 176, 5 | 173, 3 | 0, 0 |

The phase then stays within 0.2 degrees over the hold, at the same mean within 0.15; the torque moves by 2.2 N m at most. **Open:** the flat-plane V8 at 6750 rpm still moves, at 32 degrees a second within 0.1 degree. Not traced.

### What it does not reach

**The last two rows still move.** Their manifolds swing by 4 and 8 % of the outside's pressure with each firing, on the steepest part of the map, and 35 ms is only 0.85 of a cycle at 2900 rpm: it lessens the ripple and does not remove it. The case holds both to no worse (its bounds from twelve holds each). No event slips there with the first patch in.

**The turbo four's 6 degrees that H2 saw is mostly a drift,** not a ripple: the turbo is still spooling, the manifold's pressure rises, and the map turns that into phase. Its range over 4 s is 7.2 degrees after 2 s of settling, 1.9 after 8 s, 1.5 after 30 s and 1.3 after 60 s.

**The V12 at full pedal was the load's from the start** (its manifold stands at 0.933 of the outside, on the map's step). One firing's trace, with the speed alone smoothed: the manifold falls from 0.9329 to 0.9320 and comes back, and the phase asked from 35.56 to 35.37 with it, while the smoothed speed stands at 698.9 rad/s. With the load smoothed too it rests.

**Open, a better form:** the mean over one whole cycle, for the speed and the load. It is what an engine computer that samples by crank angle reads, and a firing's ripple is nothing in it at any speed. It would take, in `Ecu1`: the crank's angle handed in, two sums and their count, and a new mean each time a cycle has turned (the value held between). It is late by about a cycle in all (half for the mean, half for the holding): 41 ms at 2900 rpm and 185 at a 650 rpm idle, against 35 everywhere now. The idle, the held-speed driver and the overrun should **not** be moved to it unasked: their gains are set for 35 ms, and at an idle it is slower. A later patch, if the owner's ear or a measure asks for it.

### Its case

Seven held points: a map steep in speed, two steep in load at part pedal, the schedule at full and part pedal, and the two that still move. All seven fail before the patch; with the speed alone smoothed, four do. The events' cases of the first patch can no longer lean on the maps' own motion, so two of them now move the phases themselves; with the old intake test put back they still fail.

**Counts:** N3's table again, 0 lost and 0 twice in all 185 cells. The census: 45 of the 306 builds move from the first patch (17 of 167, 28 of 139 parts), every one with a cam that moves; the other 261 are the same to the bit.

**The bake** (`cams.py`, whole, against the first patch's): it moves tables of the 14 builds with a phaser and none of the other 14. The cam maps move by 5 to 15 degrees in some cells; the knock tables by more than a degree in four cells, on four builds, the largest 10.2 on the turbo four. P's nudges move both as much, so I read nothing into it. This patch and the first want one bake, together.

**The file: sha256 `4df39a54afbfb4acb5b888b9ea4feab187d50c9d476b57c383dea04697241711`. The whole tier on exactly this file, with the first patch (`b80186d3`), on 0acc0f9, dev, Linux, 24 Dec 02:46 UTC: 1051 of 1053 pass; the 21 nightlies of the valves, core, ECU and boost pass; no compiler warning.** The two red ones:

- **`host.sim.bakes`:** its table waits for the window's bake, as before.
- **`host.sim.cases`, "a boost-hunting point carries its size": a coin in the predicted curve, not this patch.** It wants the turbo four's top point, 6700 rpm, told as hunting. The engine hunts there on all three simulators alike, some 25 to 30 kPa over a hold of 40 s. But the predictor sometimes calls the point settled at about 90 cycles, just past the 1.5 s it waits. With the rod changed by a millionth to a hundred-thousandth, six copies each: **not told as hunting in 4 of 6 with the first patch alone, and in 3 of 6 with both.** So the case can go red at any change of the simulator. Its cure is in `Predict.cpp`, the host's. The lead has placed it with C.

**REFILED 24 Dec 22:55 UTC over the guard's mend, sha256 `b02bee013811e3f3410ed2704b9a85e3edf5139dfebec3be3d4bf72500c8c10a`.** The file above (4df39a54) does not go over `s1-guard-bounds` (04e6dd49): both write in the guard's list. The new one is the same change on the new lines: guard's mend, then `s1-cam-events` (b80186d3), then this. Nothing else differs. Run on that stack:

- **The tier: 1051 passed, 2 failed, 0 skipped of 1053.** Red: `host.sim.bakes` (the bake), and `host.sim.cases` at `EngineTest.cpp:636`, the coin that `c-hunt-census` narrows.
- **The nightlies** of the valves, core, ECU and boost: 21 of 21. **The six long fuzz entries:** 6 of 6.
- **The new store's margin** over the 400 builds of the long fuzz (`s1-guard-bounds.md`'s rule): `ecu.one.loadAvg` at most 481 against its bound of 1e6, some 2000 times.
- **The census** is the one below, 45 of 306: run on 4df39a54's code, which the guard's bounds do not move (0 of 306, measured on them alone).

**It replaces `ad41ad05`, by H2's reading (GO with one).** The averaged load kept a value that is not a number for good, and the engine's guard did not list it. Planted in `ecu.one.loadAvg`: no fault told, and the engine ran on. It is in the guard's list now (`Engine::carried`), and `GuardTest` plants it: the case fails without the term. The census against the replaced file: 0 of 306 move, so the figures above stand. The first file's tier had ten more red, all in the valvetrain's bench, which calls `ValveLab::control` directly; the patch brings its 17 calls along.

## Not done

A car on the road; part throttle but for the tip-ins; a diesel; the 0.8 atm and hot-day points. Nobody has listened. The probes: `probes/s1-events-count.cpp.txt` (the counts), `s1-events-armed.cpp.txt` (the armed bit), `s1-events-sweeps.py.txt` (the sweeps compared), `s1-events-spool.cpp.txt` (the turbos coming up).
