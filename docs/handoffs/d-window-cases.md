# d-window-cases: the clutch's tests cut to seconds by day and under ten minutes by night, and VER-E's asks (card D, 31 Dec)

**TESTS ONLY. THE LAST OF THE NEXT `sim` WINDOW's FILES, and none of its trucks' sounds lands without it.** Reader: VER-E; K for the entries.

**The patch (filed with its tier):** `patches/d-window-cases.patch`, sha256
70d8deae9b4e8e91106abbe6dc36e899410d8b4775882ddab8a1e4a4c1bac87d, commit 81fe9862. Over the window's stack: `d-clutch-case-day-v2`, `d-clutch-state-tel-v4`,
`d-starter-own-clutch`, `d-truck-sounds-v4`, `d-reverse-stays`. `sim` stays 4eb22308; tests become 8c082e04.

## Why

`vehicle.clutch` grew to 150 to 253 s on the runners with the light's, the starter's, the trucks' and the reverse's cases; the day's rule is 90 s on every
platform. By night the same entry would have passed its limit on the soak.

## The entries (this machine's seconds, each by itself on an idle machine)

| entry | here | the slowest runner by my ratios (day: Windows x3.06; night: the soak on a 7763, x2.46) |
|---|---|---|
| day: `vehicle.clutch` (the closing's laws) | 23.0 s | 70 s |
| day: `vehicle.clutch.word` (the clutch's word, the refusals) | 27.1 s | 83 s |
| day: `vehicle.clutch.reverse` (reverse, the starter, a truck's phantom release) | 27.0 s | 83 s |
| night: `vehicle.clutch.nightly` | 179.8 s | 442 s |
| night: `vehicle.clutch.word.nightly` | 149.0 s | 367 s |
| night: `vehicle.clutch.word.reference.nightly` | 138.8 s | 341 s |
| night: `vehicle.clutch.reverse.nightly` | 176.8 s | 435 s |
| night: `vehicle.clutch.trucks.nightly` | 203.6 s | 501 s |

The right column is arithmetic, not a runner's reading. The ratio by day, x3.06, is my worst reading of a Windows runner against this
machine (`d-clutch-case-day.md`). Tonight's slow Windows runner, by the lead's reading, took 67.06 s for `vehicle.clutch` (the entry as it is before this window) where a quick
runner took 32: x2.1 between runners. That is another base than mine, so the two are not to be multiplied; no runner has yet read these entries. Under `-j4` in the tier the day's three took 23.5, 27.9 and 27.0 s.

Every case is in one entry: no case lost, none twice (`--list-tests`: 25 by day, 27 by night). Three by day where there was one, five by night where there was
one: **the night has 281 entries** where K was told 280.

## What moved, and what was cut

- The long forms go to the night; a short one of each law stays by day: one build and one car for each, every kind of box for reverse at 2.7 s.
- The starter's cases use the kept player (each had compiled its own), and look for 1 s after the key, not 2. The converter's case is 3 s, not 5: a clutch
  says slipping at 2.25.
- **The word's sweeps drive warm engines**, as the application starts them (they drove cold ones, which make more). The bands moved with it: rotary-twin-13's
  pull-away 0.35 to 0.85 s, the side-port's 0.5 to 1.05, the plain V8's 3.0 to 6.5.
- **The plain V8 on the reference's car** slips some 5 s as it pulls away floored and warm, and says so (4.8 s of it): the clutch of the original, the same on main.
  It is held to say so. "It stood on the line" on the light's page was a cold engine's sweep.
- **The trucks' sounds by night are held to the newer listener on the mean of three trucks** (within 2.5 dB(A)), each truck loosely at its one moment beside
  its pin. The check "no truck more than 2 dB quieter at the wheel", read at one instant, is out (VER-E's MEDIUM; the lead's ruling of 18:28).

- **Who says slipping, warm:** in an upshift on the vehicle model 2 of 29 (rotary-twin-13 2.24 s, rotary-4 0.97), on the reference's car 4 of 37 (rotary-twin-13 6.63,
  the side-port rotary 8.66, rotary-4 8.45, the V12 1.16); pulling away, on the reference's car alone: the V8 4.82, the side-port 0.77, rotary-twin-13 0.58.

## VER-E's breaks that no case saw, now held

- The reference's car, past its redline in reverse and out of gear, refuses reverse, and takes it once slowed.
- The pedal let up while the air system is out is no hiss when it is fitted again.
- The parking brake set (+8.0 dB over the idle) and the pedal let up (+1.6) are heard, each within 3 dB: lost, or at half, is red (VER-E's breaks).
- `ref-starter-paddles.patch` names `NullTest.cpp`, where its record is.

## A break

The newer listener's three sounds at 1.5 times: the mean red at 14 of 15 (the cabin's grind passes, for it stands 1.2 over by ruling), each truck's own distance at 13.
The other breaks of these laws are on their own pages; the cases moved entry and kept their checks.

## The tier

`ctest -LE nightly -j4`, to 19:52:44 UTC: **1131 passed, 1 failed, 0 skipped of 1132.** The one is `host.sim.bakes`, the tables stale to the window's `sim`. Then the eight
entries each alone, to 20:08:09: all passed. Lint exit 0. (Run on f0515e7f, the same tree as 81fe9862, 629cc9cb: only the commit's words differ. An earlier run, c2c0a602, was green
too, but two of the day's entries stood at 93 s on Windows by the ratio: cut, and run whole again.)

# d-truck-sounds-words: one comment behind it

**The patch (filed with its tier):** `patches/d-truck-sounds-words.patch`, sha256
fdbd7a77857cf0b3986e9e620a6669c55e0c385e5df163c918fef4d1d013f3f7, commit 33c87aaf. WORDS ONLY, in `TruckSoundsTest.cpp`, straight behind
`d-window-cases`; tests 8c082e04 to c772e690; `d-signed-speed` applies over it. How far one truck's reading moves with the moment: "2 to 5 dB(A)", withdrawn by VER-E, becomes what my
five moments show at the wheel and over the bay: up to 1, and 2.5 on the mechanical over the bay.

Tier, 23:08:45 to 23:27:56 UTC: **1131 passed, 1 failed (`host.sim.bakes`), 0 skipped of 1132**; the trucks' five cases by name: all passed. Lint exit 0.
