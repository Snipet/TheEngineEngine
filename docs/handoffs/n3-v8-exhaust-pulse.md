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

## 6. How a volute spreads a front before the wheel (N4's first question of 09:46)
**In short: N4's picture is the literature's. The wheel fed all round its rim, each place a little later than the last, is the "curved slot" of Chen and Winterbone; no paper I could open states a smearing TIME. By our sizes it is 0.22 to 0.31 ms on the vee.**

- **Fed round the rim: YES, a published form.** Chen and Winterbone's model "allows circumferential feeding of the rotor from the volute", a "curved slot" with mass leaving along its whole length (Brunel's review, READ). Ding, Martinez-Botas and others, Energy 2017, keep the unevenness round the rim and held it against Imperial's rig (abstract, EXTRACT). Galindo and others, Valencia 2014: the flow "along the volute" solved as a pipe, the radial flow leaving it sideways (abstract, READ), and "a quasi-bidimensional volute to improve high-frequency results" (EXTRACT).
- **The speed a pulse goes round at: sound plus the gas's own** (c + u). From a flow computation (CFD) by Yang and others, held against Imperial's rig (READ): 385 m/s in the inlet, sound 356 and gas 40; inside the volute the gas runs at 170.
- **The wheel itself adds nothing worth counting:** it may be taken as steady at each instant (Valencia 2013, READ).
- **The smallest form, MY reduction and in no paper (WORKED OUT):** the volute narrows as it feeds, so a front runs round nearly whole, and the wheel sees the pressure at the volute's mouth averaged evenly over the last **tau = 2 pi R / (c + u)**, R the throat's centre radius (ours 0.6 of the wheel's diameter).

| | way round | tau, gas at 1000 to 1200 K, u = 200 m/s | the same, u = 0 |
|---|---|---|---|
| the vee, wheel 50.7 mm | 0.191 m | 0.23 to 0.22 ms | 0.31 to 0.28 |
| the flat-plane, 61.3 mm | 0.231 m | 0.28 to 0.26 | 0.37 to 0.34 |

  So N4's 0.3 ms is the upper end, still gas. It halves the power (3 dB down) at 1.4 to 2.0 kHz on the vee and has notches at every 1 / tau; a real one's notches will be blurred.
- **Two sources that do not sit with it, both to be told:**
  - Yang and others: inside the volute the pulse is so fast that its shift "can be ignored, and the pressure in the passage varies almost simultaneously". But their pulses were 60 Hz and their time step about as long as the shift, as they say. They rule on pulses, not on fronts.
  - Winterbone 1991 (in a KTH thesis, READ): the torque lagged the inlet's pressure by 40 degrees of a 35 Hz pulse, 3 ms, more than the wave's way. Valencia: 1.1 ms from inlet to wheel, pipes included. Lags of the whole, not smears.
- **What it cannot do:** change a pulse's height. Ford's rises over some 4 ms (section 1). It touches the front alone.
- **Whether the pressure or the flow is averaged:** the slot averages the FLOW into the wheel, each part at its own pressure. Near choke they are the same; near a ratio of 1 they are not (JUDGEMENT).

## 7. The leak between two scrolls (his second)
**In short: NO measured share of the throat was found for any production housing.**
- Ford's 15 mm hole is 177 mm2, fitted to measured traces. Our vee's whole nozzle is 348 mm2, so it is half of ours; Ford does not give its own turbine's throat, so the share is not theirs.
- Mitsubishi (EXTRACT): the other scroll's pulse drives "in-leakage to the lower pressure scroll". BorgWarner (EXTRACT): the passages meet in "a smaller common channel just before the turbine wheel". All side-by-side housings leak; its dual volute is sold for leaking less.
- A GPPS paper of 2024 (READ) models it as Ford did, a hole between the scrolls, but in a housing with one made on purpose, and gives no size that can be used.
- **Better than a hole's size: what comes across.** Ford's figure 103, by eye: the other scroll's pulse stands 0.3 to 0.5 as high over the trough as the cylinder's own (0.7 to 1.2 bar against 2.3 to 2.6), at 1500 rpm. **I would set the hole so that ours gives that at that point, and call it one engine's, for that is what it is.**
- Scaled by size rather than kept at 15 mm: the gap under the divider runs round the rim, so its area goes with the wheel's diameter (JUDGEMENT).

## 8. The exact run behind "ours", for G (1 Jan, after 10:21)
**G has not yet reproduced section 1's row for G's form: at G's own point it read 13.7 bar of mean pressure, not 17.2. Until both read one point it is one session's reading.** I ran mine again six ways; it stands each time.
- **Build:** the shipped `twin-turbo-hot-vee-v8-40.json`. Changed: `boost.target` 120000 to 60000, `boost.gateSpring` 60000 to 54000 (it must lie under the target; it turns out not to matter). NOT changed: `boost.scrolls` (one already), size 0.80, all else. The file's own maps and tables, knock control on.
- **Simulator:** `sim` tree 74d13bf6 (N4's stack with G's clean form), and 5cba88a8 (N4's stack without). Not v2.
- **Run:** host's start, warm (coolant 368 K, oil 378, walls 455); control mode 2, dyno speed 209.44 rad/s, pedal 1; 96 000 samples a second.
- **CORRECTION, and it holds for every run of mine in `n3-surge-pulses.md` too: what I called "24 s" of settling was 12.** My tool counts the seconds at 48 kHz. Nothing was read before it stood still; the shortest below is 3 s.
- **What was read:** the pressure at the head of each of the bank's four primaries, 101325 + 2 x `exh.prim[i].near` + `exh.prim[i].z` x `cyl[i].qEa`, ports 0, 2, 4, 6; folded over 720 degrees, 32 cycles, mean of the four. In the housing: `boost.mach.house[0].p`.

| G's form | mean pressure | boost, absolute | mean, sd, peak at the ports |
|---|---|---|---|
| warm, 3 s | 16.5 bar | 158 kPa | 1.54, 0.30, 2.16 |
| **warm, 6 s; 12 s** | **17.2; 17.2** | **162** | 1.57, 0.31, 2.22; 2.23 |
| cold start, 6 s | 18.3 | 162 | 1.60, 0.33, 2.30 |
| gate spring left at 60, warm; cold | 17.2; 18.3 | 162 | 1.57, 0.31, 2.22; 1.60, 0.33, 2.30 |

- **So look first at the boost: mine stands at 162 kPa absolute.** At 13.7 bar G's most likely had not.
- **The rise is the plainest gap:** over its steepest 15 degrees Ford's goes up 0.76 bar, ours 0.33 on G's form and 0.27 without. So 2.3 times too slow, where the height is 1.8 times too small.

G's form, every 15 degrees, turned to lie best on Ford's (section 1):

| -180 | -165 | -150 | -135 | -120 | -105 | -90 | -75 | -60 | -45 | -30 | -15 |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1.20 | 1.16 | 1.12 | 1.12 | 1.25 | 1.53 | 1.85 | 1.97 | 1.76 | 1.51 | 1.39 | 1.30 |
| 0 | 15 | 30 | 45 | 60 | 75 | 90 | 105 | 120 | 135 | 150 | 165 |
| 1.26 | 1.23 | 1.21 | 1.22 | 1.38 | 1.71 | 2.03 | 2.15 | 1.91 | 1.64 | 1.61 | 1.76 |
| 180 | 195 | 210 | 225 | 240 | 255 | 270 | 285 | 300 | 315 | 330 | 345 |
| 2.02 | 2.13 | 1.95 | 1.77 | 1.65 | 1.56 | 1.49 | 1.44 | 1.39 | 1.37 | 1.49 | 1.80 |
| 360 | 375 | 390 | 405 | 420 | 435 | 450 | 465 | 480 | 495 | 510 | 525 |
| 2.12 | 2.21 | 1.98 | 1.70 | 1.55 | 1.46 | 1.40 | 1.36 | 1.33 | 1.29 | 1.26 | 1.23 |

Source: [Ford's report](https://digital.library.unt.edu/ark:/67531/metadc837810/m2/1/high_res_d/1047700.pdf), its pages 73 to 83 and 97 to 100. Sections 6 and 7: [Brunel's review](https://bura.brunel.ac.uk/bitstream/2438/15889/3/Fulltext.pdf), [Energy 2017](https://www.sciencedirect.com/science/article/abs/pii/S0360544217307302), [Valencia 2014](https://riunet.upv.es/entities/publication/d746fcf4-e26c-47a9-baf6-dd6219698ce4), [Valencia 2013](https://scispace.com/pdf/characterization-of-a-radial-turbocharger-turbine-in-2os41dvhaw.pdf), [Yang and others](https://journal.gpps.global/,75953,0,2.html), [KTH](https://www.mech.kth.se/thesis/2010/phd/phd_2010_fredrik_hellstrom.pdf), [GPPS 2024](https://gpps.global/wp-content/uploads/2024/09/GPPS-TC-2024_paper_171.pdf), [Mitsubishi](https://www.mhi.com/technology/review/sites/g/files/jwhtju2326/files/tr/pdf/e501/e501023.pdf), [BorgWarner](https://www.borgwarner.com/newsroom/press-releases/2018/09/06/borgwarner-introduces-dual-volute-turbocharger-for-gasoline-engines).
