# N3: how low a real exhaust port's pressure falls, by kind of engine (for X-051 and `g-pipe-mean`)

1 Jan 2027, 05:44 to 05:57 UTC. Asked by the lead for X's row and G's form. It takes in and replaces section 11 of `n3-turbine-loss.md`. Sources, and a gas model of my own in scratch; the simulator was not run. No mend is proposed.
"Trough" below is the lowest pressure over the cycle's mean, both absolute.

## 1. In short
- **Measured traces exist for threes and sixes, not for the kinds in question.** Found: one petrol three with a turbo, three diesel sixes, two open or throttled single cylinders. **NOT FOUND: a turbo four (either scroll), a five, any V8, a hot vee, an unblown multi-cylinder at full load.**
- **Blown, measured: 0.67 to 0.82. No turbine, an open pipe: 0.58 to 0.61.**
- **How sure: no better than 0.1, and the sensor is the reason.** Two sensors at one place 2 cm from the port differ in the trough by 0.1 to 0.25 of the mean (section 2, Leach).
- **What the gas says makes the difference (section 3): how long the longest GAP is between two pulses into ONE turbine entry, and how small the volume before the turbine.** In the gap the pipes drain through the turbine toward its OUTLET's pressure. It is emptying, not a returning rarefaction.
  - Even pulses 180 degrees apart or closer (a four, a five, a flat-plane bank, each into one entry): shallow, some 0.8 to 0.9.
  - Gaps of 240: 0.7 to 0.9. Gaps of 270 and more (a cross-plane bank; a four's two cylinders on a scroll): **0.5 to 0.85, and about 0.5 with short pipes.**
- **So for G's two open readings: the hot vee's 0.480 is what such an engine may truly do. The four's 0.515 is not explained by the gas, while its four cylinders go into one entry.** One thing comes first: section 5.

## 2. The measured traces
READ off figures by eye, unless marked; the third column's error is my reading alone.

| engine, point | sensor | trough | peak / mean |
|---|---|---|---|
| **Three, petrol, turbo, 1.2 L,** 1000 rpm, full load. Raimbault's thesis, fig. 66 | at the exhaust valve, in the head or close to it (the text says "exhaust valve pressure"); 0 to 5 bar absolute | **0.82** ± 0.03 | 2.0 |
| **Six, diesel, turbo, three cylinders an entry,** 2500 rpm, 9.0 bar. Marzouk's thesis (Imperial, 1976), figs. 5.6b, 7.9 | "close to the exhaust port" of cylinder 1; flush, water-cooled; 50 cycles averaged | **0.75** ± 0.04 | 1.2 |
| the same, 2000 rpm, 9.0 bar, fig. 7.8 | the same | **0.82** ± 0.04 | 1.4 |
| **Six, diesel, turbo, three an entry,** boost 1.4 to 1.5 bar; speed not stated. Patent US 2012/0042649 (Mitsubishi), fig. 12 | "exhaust gas pressure", place not stated, and not said whether measured or reckoned | **0.67** ± 0.03 if the axis is gauge, as I take it (it runs to -50); 0.4 if it were absolute | 1.6 |
| **Six, diesel, one variable turbine, 12.7 L,** 1500 rpm, 1000 N m; the other seven points 0.70 to 0.79. Venkataraman et al., SAE 03-16-07-0055, fig. 4 | in the manifold, NOT at a port | **0.70** ± 0.02 | 1.27 |
| one cylinder of that engine on its own pipe, **no turbine,** 1500 rpm, 1000 N m; 1900 rpm, 500 N m | **at the port** | **0.61; 0.58** ± 0.03 | 1.9; 1.6 |
| **Single, diesel, 0.5 L, no turbine, throttled** to 1.75 bar over the outside, 2000 rpm, "representative of full load". Leach et al., Rev. Sci. Instrum. 88 (2017) 125004, fig. 11 | 2 cm from the port: a cooled piezoresistive; an optical one beside it | **0.88; 0.64** ± 0.03 | 2.1 |
| the same, lighter loads, figs. 9 and 10 | the same pair | 0.89 and 0.90; 0.78 and 0.72 | 1.4; 1.5 |
| Three, petrol, UNBLOWN, 1.0 L, 2000 rpm, 15 % throttle. Kim et al. (Vaasa), fig. 2 | in the exhaust line | 0.94: part load, no use here | 1.1 |

- **Leach's pair is the best evidence on the sensor.** The cooled sensor sits behind a long narrow passage, which fills a trough in; the optical one reads low as it warms (the authors' own account, and they correct a part of it). The truth lies between: **so any single trace's trough is good to some ± 0.1.** X's caution (a transducer shallows a trough) is right, and some err the other way.
- An average over 50 cycles, as Marzouk's, shallows it too.
- **Looked at and not used:** Chalmers' two theses (single cylinder; the fast sensor was out of calibration), Brunel's Miller thesis (traces about top dead centre alone), Colorado State's 18 L V6 and Costall (models), KTH's theses and two universities' pages (closed to automated reading: diva2:1804474, 583227 and 1598432 are the ones a person should open: a Scania six at the port).

## 3. What should differ, by the gas itself (a model of mine, not a measurement)
**What it is:** the full one-dimensional gas equations (not linear), cylinders emptying through valves, a pipe a cylinder, a small joint, a pipe to a nozzle for the turbine; 0.5 L a cylinder; the nozzle sized to give the mean asked for. No intake flow in the overlap, no wastegate, one temperature. Nothing of our simulator is in it. Halving its step moves nothing.

**Held against section 2 first** (each engine's pipes guessed):

| | measured | the model |
|---|---|---|
| Raimbault's three | 0.82 | 0.81 to 0.84 |
| Marzouk's six, 2500 | 0.75 | 0.72 to 0.79 |
| the patent's six | 0.67 | 0.56 to 0.68 |
| the Scania's manifold | 0.70 | 0.81 to 0.87 |
| its single open pipe | 0.61, 0.58 | 0.72 to 0.85 |

**So it meets three within 0.1, and reads two too SHALLOW, by 0.1 to 0.25.** It ranks kinds; it does not set a line by itself.

**About 150 engines a kind, drawn at random** (2500 to 7000 rpm; pipes 60 to 350 mm; mean 1.9 to 3.4 bar, outlet 1.1 to 1.45; valves, cylinder pressure and volumes varied); the worst cylinder, 2 cm from the valve:

| cylinders into one turbine entry | longest gap, degrees | least | lowest twentieth | middle | highest twentieth |
|---|---|---|---|---|---|
| four, one entry; a flat-plane V8's bank | 180 | 0.78 | 0.81 | 0.88 | 0.92 |
| five, one entry | 144 | 0.74 | 0.79 | 0.86 | 0.92 |
| three (half a six; a three) | 240 | 0.63 | 0.71 | 0.85 | 0.91 |
| **four of a cross-plane V8's bank** | 270 | **0.48** | 0.60 | 0.72 | 0.82 |
| **two (a four's twin scroll)** | 360 | **0.53** | 0.58 | 0.71 | 0.87 |

**The length of the pipes** (mean 2.7 bar, outlet 1.25; 3000 and 6000 rpm together):

| | 60 mm | 120 | 250 | 450 |
|---|---|---|---|---|
| four, one entry; flat-plane bank | 0.80 to 0.86 | 0.82 to 0.88 | 0.84 to 0.90 | 0.85 to 0.92 |
| cross-plane bank | **0.48 to 0.58** | 0.53 to 0.67 | 0.62 to 0.78 | 0.70 to 0.82 |
| two an entry | **0.47 to 0.56** | 0.50 to 0.62 | 0.58 to 0.71 | 0.65 to 0.78 |

- **The lead's guess holds in its direction: short pipes, deeper troughs; a hot vee MAY read lower than a long-pipe six.** The cause is not the one named. With the gap long and the volume small the pipes empty to about the turbine's outlet pressure: moving that from 1.05 to 1.6 bar at a 2.0 bar mean moves the trough from 0.53 to 0.79, and the four into one entry hardly (0.78 to 0.85).
- **A floor from that:** where the gap is long, the trough comes down to about (the turbine's outlet pressure) / (the port's mean), and in none of these runs went under it by more than a few hundredths. X could use it as a tripwire that no figure of mine enters: both are in the simulator.
- **Unblown** (four into one, open pipe, 3000 and 6000 rpm): 0.77 to 0.90; a cross-plane bank 0.61 to 0.84; a single 0.66 to 0.88. The measured single (0.58) says this is too shallow.
- **No trace was found that shows the vee's low reading.** It is the gas's word and not a measurement.

## 4. The lines I can stand behind, and those I cannot

| kind | measured | the gas, 5 to 95 % | **doubtful under** | G's form with the law |
|---|---|---|---|---|
| three cylinders an entry (the six) | 0.67 to 0.82 | 0.71 to 0.91 | **0.55** (0.67 less 0.1) | 0.678: inside |
| four, one entry | none | 0.81 to 0.92 | 0.6 | **0.515: outside** |
| flat-plane bank, one entry | none | 0.81 to 0.92 | 0.6 | 0.628: at the edge |
| five, one entry | none | 0.79 to 0.92 | 0.6 | 0.653: inside |
| cross-plane bank, one entry (the hot vee) | none | 0.60 to 0.82, least 0.48 | 0.4 | 0.480: inside |
| four, two an entry | none | 0.58 to 0.87, least 0.53 | 0.4 | no build here runs so |

- **"Doubtful under" is the gas's lowest twentieth less 0.2,** for the most the model read too shallow, and the sensor's 0.1 is within that. **Only the first line rests on measurement.** The rest are JUDGEMENT from a model, fit to SAY a build and not to turn it red, in X's own sense.
- `main`'s 0.55 lowest: I do not know on which build. On the vee it is inside; on a four into one entry it is outside, as G's.

## 5. First of all: two readings of one thing do not agree
G's list (`probes/g-face-law-on-my-form.txt`) and N4's table (`n4.md` section 60) both read G's form with the law, at the port, the whole cycle, converged:

| | N4 | G |
|---|---|---|
| **four, 5800 / 5752 rpm** | **0.78** | **0.515** |
| six | 0.64 | 0.678 |
| five | 0.74 | 0.653 |
| flat-plane | 0.61 | 0.628 |
| vee | 0.59 | 0.480 |

On the four they differ by 0.26, and N4's is where the gas puts it. The trees differ (N4's trial stood on 1d41b0ad), and perhaps the probes; I have not looked. **What would split it:** both probes on one tree. Another thing to look at on the four: it is a twin scroll in its file, and where its one collector feeds one scroll alone the turbine it sees is half the size (`n3-turbine-loss.md`, sections 6 and 12).
**I would not judge the four until this is settled.**

## 6. The mean before the turbine over the boost, near rated speed (for `GateTest.cpp:81`, 1.7)
**A real one passes 1.7.** Raimbault's thesis, fig. 97 (p. 98): the 1.2 L petrol three with its turbo, MEASURED on the bench at full load, makers' setting; exhaust manifold (slow, mean) over intake manifold, both absolute; READ by eye, good to some 0.03:

| rpm | 2000 | 3000 | 3600 | 4000 | 4500 | 5000 | **5500, its rated power** |
|---|---|---|---|---|---|---|---|
| exhaust / intake, kPa | 238 / 217 | 275 / 229 | 307 / 232 | 326 / 231 | 343 / 227 | 353 / 216 | **359 / 206** |
| the ratio | 1.10 | 1.20 | 1.32 | 1.41 | 1.51 | 1.63 | **1.74** |
| the turbo four (G's page, 1d41b0ad; G's form) | | | 1.14; 1.18 at 3500 | | | 1.39; 1.44 | 1.65; 1.76 at 6500 |

- **So the four has the shape of a real small petrol turbo, and lies under it at the same speed.** The ratio climbs because the boost falls with speed while the back pressure does not.
- **Another engine of the same thesis,** a 1.3 L petrol four of 120 kW with its gate driven open to spare its exhaust (figs. 168, 170, measured): some 1.2 at 4500 and 5000, over the COMPRESSOR's outlet. So the range is wide and is the match's own.
- **Watson and Janota's passage I do not hold.** 1.0 to 1.5 as quoted fits the thesis up to 4500 rpm and not at rated speed.
- **The port over the turbine's inlet: NO measured pair found.** The table is the manifold's. In my gas model the port's mean is the higher of the two, by some 1.1 to 1.4 times in most runs, but there the inlet's static pressure is low because its gas is fast, so I would lean nothing on it.
- **What I would say of the bound (judgement; the case is N4's):** 1.7 at 6500 rpm is under a measured engine at 5500. Some 1.9 would hold both; or keep 1.7 up to 5000, where the measured one reads 1.63.

**My predictions (05:50, before the runs):** the model within 0.08 of the three and of the single pipe: right, and WRONG (0.11 to 0.25 too shallow). Blown 0.55 to 0.80: too low for even pulses. The cross-plane bank the lowest: right, with the pair beside it. Shorter pipes HIGHER: WRONG, lower. Unblown lower than any blown: WRONG in the model.

Sources: [Raimbault](https://hal.science/tel-02460029v1), [Marzouk](https://spiral.imperial.ac.uk/server/api/core/bitstreams/4ca7df3a-f9ac-4bb3-be9d-7a025c3db23c/content), [the patent](https://patents.google.com/patent/US20120042649A1/en), [Venkataraman et al.](https://saemobilus.sae.org/downloads/articles/03-16-07-0055/Full%20Text%20PDF), [Leach et al.](https://www.wika.com/media/Others/EN-GB/reviewscientificinstruments_en_gb.pdf), [Kim et al.](https://osuva.uwasa.fi/server/api/core/bitstreams/f4ee1e3e-eb01-489c-ae58-22660917f6ee/content). The model is 90 lines of C++ in my scratch; I will file it as text if G or X asks.
