# The intake cam at rest at a shut throttle near idle (S1, 24 Dec)

## FILED, 30 Dec: the tier green but for the two known

`patches/s1-cam-rest.patch`, sha256 `b406207f7f8bebb459c4ad357d9a45705d8c7a96cdf5eb7d6ecce5ff4db6d95d`. The same file as the NOT-FILED one of 25 Dec, to the byte. **Its order:** `n1-click-against-control` (9f8b3bfe), `s1-cam-events` (b80186d3), `s1-cam-maps-smoothed` (b02bee01), then this.

**The checks (measured):**

- **The tier, on that order: 1052 passed, 2 failed, 0 skipped of 1054.** Both are known: `host.sim.bakes` (stale keys, until the bake) and `host.sim.cases` (the coin at `EngineTest.cpp:636`).
- **The nightlies** of the valves, core, ECU, boost, geometry, the cams and the long fuzz: 21 of 21 on 24 Dec, on the same simulator to the byte; running again on this tree. The V12 lives from 45, 55 and 60 km/h, and from 50 in the tier.
- **H2's rows on it** (`h2-idle-law` 86e949b1 over my three and this one): 22 of 22 core cases, the nightly ones with them, and 27 of 27 ECU cases. The two patches add test cases at one place in `EcuTest.cpp`; both are kept, nothing else meets.
- **The bake with it:** 31 of 31 build. All 14 with a cam map idle where the ECU asks, warm (off by 0 rpm, spread at most 9.2) and cold, all running. Against a bake of the same 14 without it, **every map is the same to the last digit** (28 of 28 of theirs; the other 17 builds have no cam map to read), and the idles within 1 rpm.

### The red: luck in the case, not the patch

*"geometry in place: one write of a larger bore at idle makes no click"*, on `first`, the bore x1.1145: 0.0523 after the write for 0.0312 before, where the case allows 1.5 times.

- **The patch does nothing after that write.** With it and without it, the cam is asked 0 degrees and stands at 0 in every block of the 3 s; the manifold is at most 0.40, where the patch acts only over 0.6. At the case's own moment the lowest speed is 957 rpm on both, the strongest firing 55 and 54 N m. My first guess, that the cam acts there, was wrong.
- **What differs is which firing is the loud one.** The runs part 0.05 s after the key, at 168 rpm with the manifold full: without the patch the maps ask for 10.5 degrees while the starter turns, with it 0.
- **The case goes red without the patch as well.** 40 writes, 2.03 s of idle apart:

| Loudest sample of the 3 s after over the loudest of the 1 s before | Median | Most | Over 1.5 |
|---|---|---|---|
| The write, without the patch | 1.27 | 1.62 | 4 of 40 |
| The write, with it | 1.19 | 1.68 | 2 of 40 |
| No write at all, without the patch | 1.13 | 1.41 | 0 of 40 |
| No write at all, with it | 1.05 | 1.35 | 0 of 40 |

- **A first set, put aside:** 40 moments only 0.032 s apart read 1 of 40 without the patch and 8 of 40 with it. They are not 40 readings. With no write, all 40 have the same loudest sample: they share one run of firings.
- **N1 has restated the case** at the lead's word (`n1-click-against-control`): the write against the same engine with no write, at twenty moments, by the sharpest corner. N1 reads 1.47 at the worst on this tree, for a bound of 3.
- The probe: `probes/s1-write-at-idle.cpp.txt`.

### The census: 15 of 306 move, and by how much

The 14 archetypes with a cam map, and `first`. One run each: a 1 s start, 14 s of idle, 2 s of full pedal, 9 s shut. With the patch against without it:

| | The difference, at most, over the 15 |
|---|---|
| Cranking | the cam stays at 0, where it moved 3 to 8 degrees; running at the same time to 0.01 s; the flare within 8 rpm |
| Idle | mean speed 0.3 rpm, mean torque 0.4 % |
| The pull | mean speed 0.25 %, mean torque 1 %, the most cam 0.3 degrees |
| 3 s after the lift | mean speed 1.2 %, the least 2 % |
| The 6 s after that | mean speed 0.7 rpm; the three-cylinder 6 rpm |

None stalls. Single loudest samples differ by up to 45 % either way; from one run each, I read nothing in that. **These runs do not reach where the patch does its work:** a car braked to a stop in gear, further down.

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
