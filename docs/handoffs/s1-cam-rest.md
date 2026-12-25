# The intake cam at rest at a shut throttle near idle (S1, 24 Dec)

## PAUSED, 25 Dec: written, checked, NOT FILED: one red of its own

`patches/s1-cam-rest-NOT-FILED.patch`, sha256 `b406207f7f8bebb459c4ad357d9a45705d8c7a96cdf5eb7d6ecce5ff4db6d95d`, one commit on `s1-guard-bounds`, `s1-cam-events` and `s1-cam-maps-smoothed` (b02bee01). My whole state and order of work: the head of `s1-large-size.md`.

**The checks (ended 24 Dec 23:51 UTC):**

- **The tier: 1051 passed, 3 failed, 0 skipped of 1054.** Two are the known ones (`host.sim.bakes`; the coin at `EngineTest.cpp:636`).
- **THE THIRD IS NEW AND NOT EXPLAINED:** "geometry in place: one write of a larger bore at idle makes no click", on `first`, the bore x1.1145: the largest sample 0.0523 after the write for 0.0312 before, over the case's 1.5 times. The largest *step* rose from 0.00025 to 0.00038 only, so it is a louder firing or two, not a click. The turbo four from the same family reads 0.0427, just under. The case passed on the three patches below this one. **My guess, not measured:** the write starves the engine a moment (the large size's fault), the manifold fills, and the cam now stays at rest through it, so the next firings are stronger. If so, the large size's patch may cure it, and the two should be tried together before anything else.
- **The nightlies** of the valves, core, ECU, boost and the long fuzz: 21 of 21. The V12 lives from 45, 55 and 60 km/h, and from 50 in the tier.
- **The census: 15 of 306 move:** the 14 archetypes with a cam map, and `first`. More than I had said ("the 14 at most"). How much, and at which of idle, pull and lift: not measured.
- **Not run:** the bake with P's idle gates; H2's rows on it.

**The form as written** (it replaces the proposal's below): the cam is not forced to 0. With the pedal up (under 0.01, free from 0.03) and the speed falling from 1.6 to 1.2 times the idle the ECU asks for, **both cams' maps are read at a load of at most 0.6.** A drawn map is still obeyed. **The 0.6, the band and the pedal's bounds are my judgement: the source says only "most retarded while idling".**

- **At rest is the map's 0** on all 14 builds and `first`: the intake cam's parked, latest position; each map asks for it up to a load of 0.75. No shipped build has an exhaust cam map; that cam goes by our own schedule, at rest under 12 % of the redline.
- **No idle sits in the band:** the idle asked for holds the cold rise, so a fast idle stands at 1.0 of it, too.
- **No step:** the band crossed in 4 s with the manifold full, at most 0.008 degrees in a step of the ECU, where a phaser moves 0.033. **Three breaks, each caught:** a threshold for the blend (50 degrees), the pedal not asked, no rest at all.
- With this form the V12's least is 642, 540, 465 and 429 rpm, from 45, 50, 55 and 60 km/h. The table below is the first form's.


*For the lead, H2 and P. Measured and read; no patch yet. It goes on `s1-cam-maps-smoothed`, in the tables' window. `archetypes/v12-65`, warm, air 15 C, driven in first to the speed and braked at 0.5 to a stand with the pedal up (HEAT's row, H2's drive).*

**The answer.** The cam should stay at rest there, and that alone saves the V12: **4 of 4 live, where 4 of 4 died.** Real engines do it, by name. My smoothed maps do not cure it.

## Measured

| Lowest rpm, then its fate, braked from | 45 km/h | 50 | 55 | 60 | The cam under 1400 rpm |
|---|---|---|---|---|---|
| The tip | dies | dies | dies | dies | 46 to 50 deg |
| The tip, my smoothed maps on | dies | dies | dies | 296, lives | 46 to 50 deg |
| **The tip, the cam at rest** | **611, lives** | **550, lives** | **481, lives** | **469, lives** | **0** |
| H2's idle law | 867 | 848 | 822 | 811 | 0 |
| H2's idle law, the cam at rest | 867 | 847 | 816 | 819 | 0 |

- **What happens on the tip** (from 50 km/h): at 678 rpm the manifold has filled to 0.71 of the outside, at 560 to 0.84, and the map answers with 16, 33, 46 degrees. More overlap, more spent gas, no torque. I had predicted the cam came too late to matter, from H2's trace. **That was wrong.**
- **With H2's law** the engine never falls that far, so the rest changes nothing there. The two are not in each other's way. The rest is the second net, for an engine that is falling for another reason.

## What real engines do

- **Toyota, Technical Training**, a VVT service document as filed with the US road safety agency ([INRD-PE21005-17010](https://static.nhtsa.gov/odi/inv/2021/INRD-PE21005-17010.pdf)): *"The intake valve timing is set to the most retarded angle while the engine is idling."* And of moving it there by hand: *"when the valve timing is changed at idle with an active test, the engine will run rough or may die."* That is our V12.
- **Toyota's VVT-i modes**, as [a Toyota club's page](https://toyota-club.net/files/faq/16-01-01_faq_vvt_4_eng.htm) lists them (not the maker's own): idling, the latest intake opening, least overlap; starting and stopping, least overlap, *"prevention of exhaust gases by-pass to intake"*.
- **Looked for and not found:** the pedal and speed thresholds a maker uses (Bosch ME7's camshaft function by name). So the numbers below are judgement.
- **Our own formula does it already** (`valvetrain/phaser.fm`, `schedule`): nothing under 12 % of the redline. Only the map path lacks it.

## The proposal

In `Ecu1`, on both cams' map readings: **with the pedal up (under 0.01, free from 0.03) the cams go to rest as the speed falls from 1.6 to 1.2 times the idle asked for.** With the pedal down nothing changes, so a pull from idle keeps its 50 degrees, and the bake's full-load cell stays honest.

**It moves** (to be measured with the patch): idles whose map asks for something there; the 14 phased builds at most. **Its case:** H2's row, the V12 from 50 km/h: the cam at 0 through the fall, and the engine alive without H2's law.
