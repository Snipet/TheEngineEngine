# IE-1: the eighteen-speed's clutch worked for the driver (31 Dec 2026)

*The owner chose it (the lead, 10:47 UTC: "Go with your recommendations", to the automatic clutch pressing it for them with a word when it is off). The lead's grant of 10:47, `shell/input/Driver`; H2's nine points, D's notes.*


**1 Jan 2027, 09:36 UTC: what follows is the FIRST form (`d234373e`), VOID, and no count of grinds on this page or in my reports before 07:00 UTC today is evidence: the rig could miss a short one. The fourth form is under test and NOT FILED; `patches/ie1-truck-hands-wip.patch` is kept here against the loss of the machine only: not for reading, not for landing. This page is written anew with the file.**

## The file: `ie1-truck-hands.patch`, right after `ie1-gear-says-v2`

Filed 31 Dec, 14:20 UTC, sha256 `d234373e205453aaa864bc08cdef52ebe68c863957de036e8745bb07c7d5f554`. For H2 (`shell/input`) and VER-G (the whole). No line of `sim/` or `host/`. **It wants four files the grants do not name: `app/Offline.cpp` (the ratios handed to the Controls, 12 lines), `shell/CMakeLists.txt` (one name), `tests/shell/app/DriveRig.h` and `TruckHandsTest.cpp` (new, with a name in `tests/shell/CMakeLists.txt`).**

**What a person has, MEASURED on the shipped trucks through the application's own panel and simulator:** E alone from a stand takes first in some half a second and the truck pulls away; E and Q go through all eighteen, the range among them, with **no grind**; N at speed and then E is a gear the engine can hold; to a stand in gear it does not stall; E before START starts it and then takes first.

| Shift | How it is done | Takes, here |
|---|---|---|
| From a stand | Clutch to the floor (the clutch brake), the lever, the clutch up with the revs | 0.45 s |
| The splitter, up | Clutch down for a moment | 0.1 s, then 0.25 to take up |
| The lever, up | Neutral, the engine falls to the speed (some 37 rad/s a second), the lever | 0.6 to 0.9 s; second to third 1.6 to 2 |
| The lever, down | Neutral, the throttle brings the engine up, the lever | some 0.5 s |

- **The lever goes in only when the speeds meet:** within 4 rad/s, the engine nearly steady, and 0.4 s after the torque came off. That last was found by a grind: the propeller shaft rings, and the box's output swings 5 to 40 % about the road's speed at first, up to 5 % at 0.4 s (MEASURED on the bobtail).
- **No ratio is written here.** What each gear wants is FP's `PlayedCar`, asked of the simulator. Nothing in `sim/` is needed.
- **As they were:** a wheel's shifter with its clutch pedal; the clutch setting Yours. The hands take the lever over as it stands. A stall or START held off leaves the box in neutral.
- **Reverse is driven on the slipping clutch,** the pedal at 0.53, up to 5 km/h: the box lets reverse go otherwise. Once D's mend is in (a11d249a) neither is needed; both do no harm meanwhile (by reading).

**What it does not do:** stopped in a high gear it stays there, as a manual does; N, then E, is first. From a stand in 16th it slips the clutch and creeps, and does not stall.

**The sound card's delay** (the answer comes a block late), MEASURED at 1, 2, 3 and 4 frames a block (17, 33, 50, 67 ms): no grind at 1 and 2; one in the whole drive at 3. The largest buffer the menu offers, 2048 samples, is 43 ms. JUDGEMENT: with it a grind may be met now and then, some hundredths of a second long. The 67 ms run proved nothing for one case, which could not switch its engine off.

## With it

- **"clutch: yours (Left Shift)"** (the lead, 11:58): beside GEAR now, "The clutch is yours", "Left Shift, then a gear", while the engine idles in neutral at rest. The status line has no room at all at the smallest window, so no order of its fields would do. For the truck too, with the automatic clutch off.
- **An engine that catches for a moment and dies** within a second is said not to have started (H2).
- **VER-G's list on `ie1-gear-says`:** cases for the clutch down, short of the floor and on another key; the box's kinds; the switch's bound; the time-out; one that never turned; reverse at a crawl. The rpm bar keeps 240 px from 1100 to 1920, tried by 40. **Not done:** the screen reader's words and `drawKey`'s `todo`; `kOutcomeSeconds`; `x007-heavy-piston` tapped, which I have not looked at.

## Cases and breaks

`tests/shell/app/TruckHandsTest.cpp`: by day two trucks, and twelve gears up and down (18 and 21 s here); by night all five trucks, all eighteen gears with a pull in each, and again with a sound buffer of two frames. `ControlsTest.cpp`: when the hands are on, and what they leave behind.

**Breaks, each red:** the lever pushed at once; the clutch short of the floor from a stand; no wait for the ringing; the engine still racing; a second press that takes no neutral; first asked for at speed; the lever not taken over as it stands; a stall that leaves the gear; a gear sent to the starter; reverse with the clutch let up; the clutch let up at once; a shifter's gate worked too; one frame of running taken for a start; the start's word never ending; the readouts keeping their room.

**Run, Linux:** the whole default tier 1126 of 1126; the application's tree, no warning of ours, 21 of 21 window and probe tests; the three nightly drives green; lint 0. **The nightly entry they are in, `shell.app.cases.nightly`, was RED once (11 of 12 cases): `QualityBakeTest.cpp:411`, "an edit's bake that a QUALITY change interrupts", its own premise: the bake was over before the switch ended.** The case alone then: with this file 1 red of 3, without it 0 of 3; then the two programs in turn, 12 and 12, all green. So it fails now and then; nothing ties it to this file, which asks the simulator nothing unless the box is an eighteen-speed (by reading), and nothing rules it out. The first red ran while this machine was building; the second right after. After that run two sections more in one case of `ControlsTest.cpp` and nothing else: `shell:*` and `gearbox:*` again, 76 of 76. **For K: `shell.app.cases.7` and `.8` took 72 and 70 s beside the others, over the 60:** more shards. NOT run: `asan` (no `shell.*` in its preset), macOS, Windows, a real wheel, a real sound card, a person's hands.
