# The intake cam at rest at a shut throttle near idle (S1, 24 Dec)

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
