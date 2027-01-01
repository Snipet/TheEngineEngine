# N3: the pressure before the turbine of a real cross-plane V8's bank, and its surge

For G and N4; the lead's order of 09:18, 1 Jan 2027. READ = I opened the page; MEASURED = my run of ours; WORKED OUT = my arithmetic; JUDGEMENT = mine.

**The source: Ford's report to the US energy department on a 5.0 litre twin-turbo direct-injection V8** (DE-FC26-07NT43276, public, READ; its pages 73 to 82 are those of SAE 2011-01-0337, "Blowdown Interference on a V8 Twin-Turbocharged Engine"). Cross-plane, 90 degrees, firing 1-5-4-8-6-3-7-2, each bank 90, 180, 270, 180. Made and run on a dynamometer.

## In short
- **G's taller pulse goes the right way and is still too short.** At 2000 rpm and 17 bar of mean pressure the real bank swings 0.56 bar (sd) and peaks at 2.9 bar absolute; ours 0.31 and 2.2 on G's form, 0.24 and 2.1 without it.
- **So G's pulse is not what makes our shafts swing too much.** That leaves the rotor's inertia (light by about 1.5, `n3-surge-pulses.md` section 10) the better suspect.
- **THIS CHANGES THE SURGE PAGE. That real V8, with two scrolls a bank, was "limited by comp surge" at full load below about 2600 rpm.** And its compressors surged at 1.2 to 1.4 times the flow of the maker's own surge line. Ours let go at 1.3 to 1.4 times the knee.

## 1. One scroll: the trace
Figure 89: pressure measured in all four runners of the right bank, log manifold, very short runners. The four are "nearly identical". 2000 rpm, 17 bar. My reading of the picture by program, the four curves' middle, good to about 0.05 bar; round 90 degrees filled in by hand across a printed line. Crank degrees, and bar (taken as absolute: it falls to 0.95):

| -180 | -165 | -150 | -135 | -120 | -105 | -90 | -75 | -60 | -45 | -30 | -15 |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1.03 | 0.99 | 0.96 | 1.00 | 1.31 | 1.90 | 2.66 | 2.73 | 2.28 | 1.94 | 1.70 | 1.54 |
| 0 | 15 | 30 | 45 | 60 | 75 | 90 | 105 | 120 | 135 | 150 | 165 |
| 1.42 | 1.34 | 1.28 | 1.24 | 1.48 | 2.06 | 2.60 | 2.74 | 2.30 | 1.95 | 1.89 | 2.14 |
| 180 | 195 | 210 | 225 | 240 | 255 | 270 | 285 | 300 | 315 | 330 | 345 |
| 2.64 | 2.87 | 2.57 | 2.29 | 2.07 | 1.87 | 1.67 | 1.50 | 1.36 | 1.24 | 1.34 | 1.91 |
| 360 | 375 | 390 | 405 | 420 | 435 | 450 | 465 | 480 | 495 | 510 | 525 |
| 2.59 | 2.73 | 2.23 | 1.90 | 1.65 | 1.46 | 1.34 | 1.25 | 1.20 | 1.18 | 1.16 | 1.12 |

- Mean 1.79, sd 0.56, least 0.95. Peaks 2.65 to 3.0 (they differ by runner), at about -83, 100, 193 and 370 degrees.
- After the 90 degree gap the pressure does not fall under 1.85 before the next pulse; after the 270 gap it falls to 0.95.

**Ours at that point** (MEASURED, scratch: the vee at 0.80, one scroll, `target` lowered to 60 kPa, full pedal, 2000 rpm, 17.2 to 17.4 bar; folded over some 30 cycles; one run each):

| | mean | sd | sd over the mean above the air | least | peak |
|---|---|---|---|---|---|
| **Ford's V8** | **1.8** | **0.56** | **0.7** | **0.95** | **2.65 to 3.0** |
| ours, G's form, at the ports | 1.57 | 0.31 | 0.56 | 1.10 | 2.2 to 2.3 |
| ours, N4's stack, at the ports | 1.56 | 0.25 | 0.45 | 1.19 | 2.1 |
| ours in the turbine's housing, G; N4's stack | 1.55 | 0.31; 0.24 | | 1.09; 1.18 | 2.20; 2.06 |

- **Not like for like:** theirs is 5.0 litres for 4.0 (a quarter more gas a pulse), 9.5 to 1, held back by knock on 91 octane, so burning late and hot; its turbines' size is not given. Its higher mean says they are smaller for it than ours. **These push its pulse up; I judge they do not explain nearly twice.**
- Ours was surging lightly there (air back 10 to 13 % of the time), which muddies the shaft, not much the pulse.
- Where to look (JUDGEMENT): the volume between valve and wheel (ours 0.2 m a cylinder and 0.06 m; theirs "very short"), then the valve's opening.

## 2. Two scrolls: figure 103
Left bank, two scrolls, 1500 rpm, load not stated on the figure (the text round it: 11 to 14 bar). MEASURED by Ford and matched by its GT-Power model. By eye, 0.1 to 0.2 bar; **its scale is misprinted**, I read it as 0 to 4 evenly:
- a cylinder's own pulse, and its scroll-mate's: peaks 3.4 to 3.6 bar;
- **the other scroll's pulse comes across at 1.7 to 2.2:** the two are not sealed from each other. Ford's model needed a hole 15 mm wide between them;
- between pulses 0.9 to 1.2.
So parting the scrolls makes each pulse TALLER, by some half a bar, though the speed and load are lower.

## 3. Its surge (figures 132, 133)
The two-scroll turbos came from a production four; the maker's map said they fitted. "However, the compressor surge line on the running engine was found to lie significantly within the surge line supplied by the manufacturer."

| pressure ratio | maker's line, kg/s | observed on the V8 | times |
|---|---|---|---|
| 2.0 | 0.062 | 0.078 | 1.26 |
| 2.2 | 0.074 | 0.091 | 1.23 |
| 2.6 | 0.100 | 0.126 | 1.26 |
| 2.95 | 0.115 | 0.166 | 1.44 |

(by eye, 2 %; the observed line is the one Ford drew.)
- Full load below about 2600 rpm was held down by it, on E85, at 26 to 31 bar of mean pressure: far more than our vee's 22. On petrol, knock came first and it "was not a limit".
- **Ours: 1.30 at the edge on N4's stack, 1.36 to 1.42 on G's form (MEASURED, `n3-surge-pulses.md` section 7).** The same place.
- So a bank's uneven pulses do move the line right, by a quarter to two fifths, MEASURED on a real cross-plane V8. Ford gives no cause. Linköping's simulation said the same of its own.
- It limits what two scrolls can be promised to do: this engine had them.

## 4. What I take back
- `surge-one-page.md` (B), "NOT the engine's: surge at steady full load. No maker sells that." The second half stands: this was a prototype. **The first is wrong: a real one was limited by exactly that, and near our speed.**
- My own "nobody has measured it" (`n3-surge-pulses.md`, its opening): this report has, by its effect.

## 5. For S1, by the way
Burned gas MEASURED on the same V8 at 1500 rpm, 11 bar, cams 70 degrees overlapped: one scroll 3.8 to 7.7 % by cylinder, two scrolls 3.5 to 5.6 %. So at a middling to high load a real engine holds 4 to 8 %, as `n3-cam-phasing.md` supposed.

Source: [Ford's report](https://digital.library.unt.edu/ark:/67531/metadc837810/m2/1/high_res_d/1047700.pdf), its pages 73 to 83 and 97 to 100.
