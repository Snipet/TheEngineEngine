# N3: does a compressor surge when a pulse carries it to its line for a few milliseconds?

For the lead's ruling, N4 (`n4.md` sections 67, 68) and G. The lead's order of 08:00, 1 Jan. Written 08:14 UTC, 1 Jan 2027.
READ = I opened the page; EXTRACT = a search's quotation, the page not opened or refused; MEASURED = my run of ours; WORKED OUT = my arithmetic; JUDGEMENT = mine.

## In short
- **READ `n3-v8-exhaust-pulse.md` FIRST (added 1 Jan, after 09:20): a real cross-plane twin-turbo V8 was limited by surge at full load below 2600 rpm, its surge line 1.2 to 1.4 times the maker's. Where a line below says nobody measured such a thing, that report has.**
- **(1) No: a real one rides through such dips.** The flow must stay left of the line long enough to reverse, against the system's own time: surge runs at 3 to 30 Hz. **Ours rides through them too:** its vee stands quiet with dips to 0.86 to 0.89 of the knee.
- **(2) What measurements say depends on WHERE the pulse enters.** At the OUTLET, as the cylinders draw: the surge line moves slightly LEFT (three laboratories). **At the SHAFT, from uneven exhaust: nobody has measured it that I found; one published model of our very case, two turbos on a cross-plane V8, moves it RIGHT by 250 rpm.** N4's chain is that one.
- **(3) Simulators solve it as ours does** (the gas's inertia in the duct against a map drawn on past the line, Greitzer's way). GT-Power's users add a lag of two shaft turns. **I put that lag into ours: it mends nothing.**
- **The surge's edge will not be mended at its root.** I also put a MEASURED speed line, left of its peak, in place of ours: the vee's edge on G's form comes down by some 100 rpm, and below the edge the surge is deeper and the torque lower.
- **My advice was to ask the owner about sizes. Sections 7 and 8 change it:** our surge line is where real ones are; the real engine has two scrolls a bank and a pipe joining the two compressors.
- **One thing of ours IS wrong, and it is another card's:** the shape left of the peak (section 4).

## 1. How long must it stand there?
- Surge in turbochargers, all READ: 7 Hz on a large test plenum; **3.1 Hz on a twin-turbo V6, one of its pair** (corrected: I had written "in turns"); 5 to 20 Hz on a 1.0 three; 20 to 30 Hz with little volume. An engine's pulses are 40 to 200 Hz.
- The flow field inside a wheel itself takes about **two shaft turns** to follow a sudden change (Greitzer's figure, used by Ohio State; READ). At 120 000 rpm that is 1 ms: short against a pulse of 5 to 10, so it filters little.
- "Instantaneous operation can be stable far to the left of the nominal surge line"; near surge on a pulsating bench the instant's point makes "significant excursions into the unstable side" (both EXTRACT, the second of Galindo 2009).

## 2. What was measured

| who | how | what |
|---|---|---|
| Galindo and others, Valencia, 2009 (abstract READ) | small compressor on a bench, pulsed at 40 to 67 Hz | pulses **increase the surge margin**; by their height, not their rate |
| Paul and others, Darmstadt and Rüsselsheim, 2023 (**READ whole**) | **one BorgWarner wheel on a steady bench and on a running 1.0 three**, the same 1.3 L behind it | the line lies "slightly" LEFT on the engine, more at higher speed. Four times the volume moves it back right, to no worse than the bench. On the engine the surge is mild where the bench's is deep |
| a third, pulsed back pressure (EXTRACT) | bench | surge "postponed remarkably" |
| Galindo 2013, a diesel, and Werner 2018, a petrol (as Paul tells them) | on engines | a shift on the diesel; none clear on the petrol |
| gas pipelines' large compressors (EXTRACT) | pulses at the inlet | the other way, over 30 % of the margin lost |

- No number for the shift in the text I could read; Paul's is a drawing.
- **None of these pulses the SHAFT.** All hold the turbo's speed nearly steady.

**The shaft's ripple: one paper, and it is our case.** Thomasson and Eriksson, Linköping, 2015 (**READ whole**; a simulation, its surge model checked by them against a real engine before): two turbos, a bank each, one intake, V8, 1400 rpm.
- The banks' uneven firing swings each shaft by 1.7 % either way; evenly fired it would be 0.6. A single turbo on a four: 0.4 (they cite a measurement).
- The flow through each compressor follows the shaft, "a consequence of the very flat characteristic of the speed lines" right of the surge line. The INTAKE's pulses do almost nothing.
- **Slowed until the pair surges: about 1250 rpm as built, about 1000 if the banks fired evenly.** With a pipe joining the two exhaust manifolds 1150.
- Their words: "parallel turbocharged V8 engines should be more sensitive to surge and require larger margin to the surge line compared to parallel turbocharged V6 engines."

Ours: about 1.0 % either way at 2900 today (MEASURED), some 1.6 on G's form (N4's 103 rad/s, WORKED OUT). Their 1.7 is at 1400 rpm, where a pulse has twice the time.

**A real V6 to hold ours against.** Ohio State's 2011 Ford 3.5 twin-turbo on a dynamometer (READ): full load at 1000 to 2000 rpm was **stable**, "in the vicinity of the surge line". It surged only when one wastegate was forced shut, at 1750 rpm and 93 % load. Our V6 pickup is that engine, and N4 reads a flutter on it at 1750 to 1950. That is the better test of our map than the vee.

## 3. What simulators do
- **GT-Power, as Ohio State used it (READ, three papers):** the instant's flow on a steady map that is extended left of the line by measurement and to reversed flow by a parabola; the pipes' gas with its inertia; **a first-order lag of two shaft turns on the flow,** one of "the options GT-Power offers". It then matched a real engine's surge in size and rate.
- **Linköping (READ):** Moore and Greitzer's equation, the instant's point, no lag. So is ours.
- **AVL Boost, WAVE:** nothing found.

## 4. Trials on ours (MEASURED; scratch copies, NOT proposals)
The hot vee 0.80, full pedal, each speed held from a start, 24 s and then 3 s read, one run a cell. W: N4's stack (`sim` 5cba88a8). G: the same with G's clean diff. "Edge": between the last speed where air runs back and the first where it does not.

| | W | G | G: N m at 2550, 2700 |
|---|---|---|---|
| **as it is** | 2475 to 2550 | **2700 to 2775** | 680, 698 |
| with GT-Power's lag, two shaft turns | 2475 to 2550 | 2775 to 2850 | 695, 707 |
| **the shaft four times as heavy** (the ripple cut to a quarter) | 2100 to 2250 | **2250 to 2400** | 707, 712 |
| **left of the peak, a real line's measured shape** | 2400 to 2550 | **2550 to 2700** | 664, 711 |
| left of the peak, as gently curved as right of it (no source) | 2250 to 2400 | 2400 to 2550 | 707, 710 |

- **The heavy shaft shows the cause:** take the ripple away and the edge falls 400 rpm, as in the paper (250).
- **W at 2550 to 2625 dips to 0.86 to 0.97 of the knee and does not surge; G at 2775 to 0.89.** So a few milliseconds over the line do not set ours off. N4's 1.05 at 2900 is not the trigger; the pair tips when one falls behind and the other takes its air.

**Our shape against a measured one.** Ohio State measured the Ford turbo's map far left of its surge line by leaving almost no volume behind it (READ; I read the figure by eye, about 1 %). The wheel's rise over its peak's, by the flow over the peak's:

| flow over the peak's | 0 | 0.43 | 0.53 | 0.62 | 0.70 | 0.78 | 1 | 1.4 |
|---|---|---|---|---|---|---|---|---|
| measured, peak ratio 1.9 and 2.1 | **0.77** (drawn on) | 0.91 | 0.95 | 0.98 | **0.99** | 0.99 | 1 | 0.98 |
| ours | 0.88 | 0.93 | 0.94 | 0.96 | 0.97 | 0.99 | 1 | 0.99 |

- A real line at these ratios is a plateau down to about 0.7 of the peak's flow, then falls off steeply. Ours falls at once, and not far enough. **With 2.7 L behind it the real one went into deep surge at about 0.76 of the peak's flow at ratios of 1.9 and 2.1, and at 0.9 to 1.0 at 1.6 and 1.7.**
- On a bench of my own (our compressor's equations alone, a throttle closed slowly): steady, ours lets go at 0.99 of the peak. Pulsed at the outlet at 67 Hz, 5 kPa peak to peak, 5.3 L: at **1.10**, so to the RIGHT, where the laboratories found left. With the measured shape 0.97 and 0.99: nearly still.
- **So by the only thing that was measured, ours is somewhat too easily tipped.** But on the vee the cure is worth 100 rpm of edge, no more, and under it the surge bites harder: 656 N m for 668 at 2400.

## 5. For the ruling
- **Not at the root, and not for this window.** The three candidates are tried: the lag does nothing; the measured shape moves the vee's edge by some 100 rpm of the 250 to 300 that G's form costs; and it touches every turbo build low down.
- **The owner's question is an honest one (but see section 7, which takes the next words back):** these compressors are large for a cross-plane bank on one scroll. Linköping says such a V8 needs more margin. Real makers even out the pulses as well (a manifold across the banks, or a divided housing: my knowledge, not looked up); in ours that would be two scrolls a turbo. N4's to say what it costs.
- **A card, later:** the map left of the peak, by Ohio State's measured lines, judged on OUR V6 PICKUP against their stable 1000 to 2000 rpm.

## 6. Not found, not done
- A measurement of the shaft's ripple against the surge line, on any engine.
- The flat-plane: not run here (its ripple is in section 7). Its pulses are a tenth of the vee's (N4) and its mean itself stands at the knee, so none of the above need hold for it.
- My trials are one run a cell, 75 to 150 rpm apart. The measured shape is one compressor's, read from a figure.

## 7. The shaft's inertia, its ripple, and what the real cars chose (the lead's order of 08:14, written after 08:31 UTC)
**In short**
- **Our inertia is inside the real range, which is wide: 0.7 to 1.4 of ours.** Over it the vee's edge moves from about 2900 to 2600 on G's form, 2650 to 2450 on N4's. So no honest inertia takes the surge out of the window; the best-documented rotor argues for the heavy end.
- **The ripple measured on a real engine: 0.4 % either way on a four, at second hand; and, found later (section 10), 0.7 % on the Ford V6's bank.** None for a twin scroll or for a V8's bank. So nobody has shown, or refuted, the large uneven ripple of a cross-plane bank.
- **Most real hot-vee V8s went to two scrolls a turbo; one shipped with a single scroll and, by the sellers' sizes, OUR wheel: the C 63.** Its maker claims 650 N m from 1750 rpm. Ours surges at full pedal below 2500 to 2750. **This takes back my words in section 5 that our compressors are "large for a cross-plane bank on one scroll".**

### The inertia
Ours (READ in `shaft.fm:34`, MEASURED in the running sim): vee 1.84e-5 kg m2 (compressor 56.3 mm, turbine 50.7); flat-plane 4.75e-5 (68.1 mm); four 1.63e-5 (54 and 50).

| rotor | compressor, turbine, mm | measured, kg m2 | ours for the same wheels |
|---|---|---|---|
| a car diesel's (Aachen 2017, EXTRACT) | 52, turbine not given | **1.70e-5** (turbine and shaft 1.06, compressor 0.64) | 1.23e-5, its turbine taken as 46.8; the compressor alone 0.44 for 0.64 |
| Holset 4LE, a truck's (Imperial thesis, READ) | 93.8, 91.4 | **2.26e-4** | 3.10e-4 |
| Garrett GT1548 (EXTRACT, the table garbled) | 48, 41 | 0.55e-5; its compressor's 0.08 cannot be right | 0.71e-5 |
| a virtual test rig's (Bath, READ) | not given | 1.6e-5 | |

- Carried to the vee's wheels by the fifth power (WORKED OUT): 2.5e-5 from Aachen's, 1.3e-5 from the Holset. **Range 1.3 to 2.5e-5.** The flat-plane likewise 3.4 to 6.6e-5; its real cousins have light titanium-aluminide turbines, about 30 % off the whole rotor (EXTRACT).
- BorgWarner's EFR training book (READ) gives no number, only "roughly 50%" off the turbine. Garrett, IHI, MHI: none found. A Korean paper measured a petrol 2.0's rotor; its site did not answer.

**What the inertia does to the edge (MEASURED; the build's own field `boost.inertia`, no change to the simulator; 75 rpm steps, one run a cell, method as section 4):**

| inertia, of ours | W (N4's stack) | G's form | ripple at 2925, W and G, either way |
|---|---|---|---|
| 0.7 (1.29e-5) | 2625 to 2700 | 2850 to 2925 | 1.2 %, 2.0 % |
| **1 (1.84e-5)** | **2475 to 2550** | **2700 to 2775** | 0.9 %, 1.5 % |
| 1.5 (2.76e-5) | 2400 to 2475 | 2550 to 2625 | 0.6 %, 1.0 % |
| 2 (3.68e-5) | 2250 to 2325 | 2475 to 2550 | 0.6 %, 0.8 % |

### The ripple
- **Measured, real:** 0.4 % either way, a car-sized turbo on a four (Westin 2005, as Linköping cites it; the thesis's site refused me, so its engine speed is unknown to me). Several laboratories have put speed sensors on shafts (Valencia, Bologna); the amplitudes are in papers I could not open.
- **Simulated, real:** 1.7 % for a cross-plane bank at 1400 rpm, about a third of it with even firing (Linköping).
- **Ours (MEASURED, full pedal, half the peak to peak, W):** the four 1.0 % at 1500, 0.8 at 2000, 0.7 at 2500; the vee 1.1 at 2550, 0.9 at 2925; the flat-plane 0.7 at 1500, 0.5 at 2000 and at 3000; the V6 1.4 at 1500, 1.1 at 2000, 0.8 at 2500. (Left out: the four at 1800 and the flat-plane at 2500, whose boost was still moving.)
- Linköping's 1.7 at 1400, carried to 2550 by a pulse's length alone, is 0.9: **ours agrees with them (WORKED OUT, rough).** Our four swings about twice the one measured four, if the speeds are alike, which I cannot say.
- **The V6 on G's form SURGES at 2000 rpm** (air running back 26 % of the time); on W it does not. Ohio State's real one was stable from 1000 to 2000. One run each. For G and N4.

### What the real cars chose

| engine | crank | scrolls a turbo | how the cylinders join |
|---|---|---|---|
| BMW N63, 2008 | cross | **one** (EXTRACT, a tuner's site) | a bank each; "relatively small" turbos (BMW's training book, READ) |
| BMW N63TU2, 2016 | cross | two | a bank each, 1-3 and 2-4, 5-6 and 7-8: "the furthest apart igniting exhaust flows were combined" (BMW's training book, READ) |
| BMW S63, 2009 | cross | two | **a manifold ACROSS the banks**: each turbo a pulse every 180 degrees (BMW's press text, EXTRACT) |
| Audi 4.0 TFSI, 2012 | cross | two | a bank each, the same pairs; single-branch housings let one branch "interfere with the adjacent branch" (Audi's self-study 920223, READ) |
| Porsche's 4.0, 2016; Cadillac's 4.2 | cross | two | EXTRACT |
| **Mercedes-AMG M177: C 63, GLC 63** | cross | **one** | a bank each (READ, Wikipedia; an older report says two) |
| the same engine: E 63, S 63 | cross | two | another manifold (READ, Wikipedia) |
| Ferrari's F154, McLaren's M840T | flat | two | not hot vees; EXTRACT |

- **Two scrolls do not even out the firing.** They part the two cylinders that fire 90 degrees apart, so that one's pulse does not blow into the other's pipe; the wheel still gets the bank's uneven order. Only BMW's manifold across the banks evens that (WORKED OUT from the firing order 1-5-4-8-6-3-7-2). N4 has since measured it in ours: the edge 2615 for 2840 on G's form (section 9).
- **Sizes (sellers' listings):** C 63, compressor 41.7 / 56.1 mm, turbine 50; S63, 45.7 / 59.4. Ours 56.3 and 50.7. Our vee IS a C 63, scroll for scroll.

**The C 63 as a test of our map (WORKED OUT; section 8 has since answered it: our line is NOT too far right).** 650 N m at 1750 rpm takes some 0.053 to 0.060 kg/s a turbo. Our knee stands at 0.066 at 213 kPa absolute and 0.072 at 224 (MEASURED). So the real one runs at 0.8 to 0.9 of our knee, steadily, on an uneven bank. Ours at 1750 does not surge, but reaches only 137 kPa and 456 N m. What could excuse it: a maker's torque plateau is a round claim; valve overlap blows extra air through the engine low down; the wheel's size is a seller's. What would settle it: a real map of a 42 / 56 mm wheel against ours.

### For the ruling
1. **The inertia is no cure.** At 1.4 of ours the vee's edge falls by some 100 to 150 rpm and every build's spool slows. (Section 10 has since given it a source of its own.)
2. **(Done since, in section 8: the line stands right, and the V6's trouble is its size.)** Before the owner is asked, look at where our surge line stands for this wheel. A real car with our wheel and one scroll is sold on the torque we cannot hold. Together with the V6 (above) that is two real engines on the quiet side of our line. This is the map's PLACE, not its shape, which section 4 tried.
3. **If the owner is asked: two scrolls is what most of these cars did,** with the C 63 as the honest exception. The manifold across the banks is BMW M's.

## 8. Our surge line against real maps, the outlet's pipes, and the pair taking turns (the lead's orders of 08:28 and 08:33)
**In short**
- **Our surge line stands where real ones do: inside the spread of six published maps of its class.** Against the one wheel nearly the vee's size (Garrett's GT2554R, 42 / 54 mm) ours is already 16 to 25 % further LEFT. **So the line is not our fault, and the C 63 in section 7 proves nothing against it.**
- **WITHDRAWN, 1 Jan, after N4's page: "our V6 pickup's fault is its size".** 46 mm is the 2011 to 2012 truck's wheel. Our build carries the 2017 truck's figures (640 to 690 N m), whose wheel is ours: section 11.
- **The pair taking turns is real, measured, and known to makers:** Audi's 4.0 of 86 x 86 mm has a pipe between the two compressor outlets that "helps prevent compressor surge".
- **A compressor's own pipe loses little: 0.3 to 0.4 kPa at 0.1 kg/s, as ours does.** More than that needs a cooler for each turbo, which Audi and BMW have and the Ford has not.

### The maps
Flows in kg/s, corrected. New here: the first two; I read both figures by eye, about 1 to 2 %. The other four, in the next table, are the repository's own readings (`published-compressor-maps.md`).

| pressure ratio | 1.4 | 1.6 | 1.8 | 2.0 | 2.2 | 2.4 |
|---|---|---|---|---|---|---|
| **Garrett GT2554R, 42 / 54 mm: surge** | 0.042 | 0.053 | 0.061 | 0.073 | 0.086 | 0.099 |
| its best efficiency | 0.104 | 0.124 | 0.147 | 0.159 | 0.162 | 0.165 |
| surge over best | 0.41 | 0.43 | 0.42 | 0.46 | 0.53 | 0.60 |
| **Ford 3.5's, 35.5 / 46 mm: surge** | 0.018 | 0.025 | 0.032 | 0.040 | not measured | |

- Garrett does not say how its line was found, nor with what volume behind. Ohio State's is deep surge with 2.7 L behind the wheel. Its speed lines' peaks stand at 0.025 (ratio 1.46), 0.034 (1.70), 0.046 (1.90), 0.058 (2.10); it prints no efficiency there.
- **Left of the peak Garrett's lines are plateaus too:** at ratios of 1.97 and 2.47 the line falls only 0.01 to 0.02 between its peak (0.117 and 0.125) and the surge line (0.070 and 0.103).

**All on one footing: surge flow over the inducer's diameter squared (kg/s per m2).** Ours is the knee; section 4 has it letting go there.

| | 1.5 | 2.0 | 2.2 |
|---|---|---|---|
| Ford 3.5 | 17 | 32 | |
| EFR 6258 (49 mm) | 21 | 32 | |
| GTX2860R Gen II (46, ported shroud) | 23 | 35 | |
| GT2560R (46) | 24 | 37 | |
| GT2860RS (47) | 25 | 37 | |
| GT2554R (42) | 27 | 41 | 49 |
| **ours (MEASURED)** | **about 17** | **34** | **41** |

- **So ours lies at the generous end low down and in the middle higher up.** N4 should not move it left for the vee's sake.
- **The C 63 again:** its 650 N m at 1750 needs 0.053 to 0.060 kg/s a turbo; these lines, scaled to its wheel, pass 0.055 to 0.073 at ratio 2.05. By any published map it stands at its edge or over it. So it blows extra air through on valve overlap, or its wheel or its claim is not what I was told. I cannot say which.

### The V6 pickup
- Stock 2011 to 2012 F-150: 35.5 / 46 mm (two sellers, EXTRACT). Ours 40.3 / 54.3 (MEASURED).
- With `boost.size` 0.72 (46 mm) for 1.0 (MEASURED, scratch, one run each, full pedal):

| rpm | G's form, as it is | G's form, 0.85 (50 mm) | G's form, 0.72 (46 mm) |
|---|---|---|---|
| 1600 | quiet, 445 N m | surges | surges |
| 1750 | quiet, 494 | surges | **quiet, 620** |
| 1850 | quiet, 547 | quiet, 626 | quiet, 624 |
| 1950 | **surges**, 594 | quiet, 629 | quiet, 627 |
| 2050 | **surges**, 629 | quiet, 631 | quiet, 629 |
| 2200 | quiet, 637 | quiet, 637 | quiet, 634 |

- The Ford was stable from 1000 to 2000 rpm at a LOWER ratio, 1.3 at 1000 to 1.8 at 1750. Ours at 0.72 asks 2.0 at 1600: its target is above the real one's there.
- **The price at 5000 rpm on N4's stack:** 558 N m as it is, 543 at 0.85, 527 at 0.72, where the boost also hunts by 38 kPa. A card for N4, not a proposal.

### The layouts of the cars, added to section 7
- **Audi's EA825, 86 x 86 mm, 3996 cc, the engine our vee's figures describe** (self-study 920493, READ): cross-plane, firing 1-3-7-2-6-5-4-8; **two scrolls a turbo, A BANK EACH**; charge pressure to 2.2 bar absolute; 660 N m from 1850 to 4500. It does not name the pairs nor give pipe lengths. Porsche's sister has two scrolls too (press text, EXTRACT).
- **Across the banks I found in BMW M's S63 alone** (its successor S68 too, EXTRACT). None of Audi, Porsche, BMW's N63, Mercedes.
- So N4's third road, across the banks, is a real car's, BMW M's, but not this engine's. Two scrolls within a bank help ours too, once paired as the makers pair them (N4, `n4.md` section 70).

### The compressor's outlet path
| engine | layout | loss |
|---|---|---|
| Ford 3.5, 2011 | each compressor its own duct, a symmetric Y, ONE cooler (READ) | **ducts' loss coefficients MEASURED by Ohio State: 0.50 and 0.65; cooler 0.32.** At 0.1 kg/s, 220 kPa, 400 K: 0.3 to 0.4 kPa through a 50 mm duct, 0.8 to 1.1 through 40 (WORKED OUT; the bore is not given) |
| BMW N63TU2 | a cooler to each bank (READ) | "approx. 11 mbar" a cooler, 1.1 kPa, at some 2.5 bar; flow not stated |
| BMW S63 | a pair of coolers | just under 1 psi, 6.9 kPa, for an aftermarket pair at 4800 rpm (the seller, EXTRACT) |
| **Audi EA825** | **a pulsation damper, a cooler and a throttle to each bank, and a pipe joining the two compressor outlets ahead of the coolers** (READ) | not given |
| Ford 2.7, 2015 | as the 3.5 | its one cooler 0.75 psi, 5 kPa, at the end of a pull (a seller's test, READ) |

- **N4's 2.5 kPa a compressor at 0.1 kg/s has no source here.** For a Y and one cooler, ours is right as it is. For a cooler each, 1.5 is a sum I can defend (BMW's 1.1 and a duct's 0.4).
- On the Audi the join is BEFORE the coolers, so the coolers' loss does not stand between the two compressors at all.
- Ferrari's 3.9, McLaren's, BMW's S55: nothing found.

### The pair taking turns
- **It has a name, co-surge, and has been MEASURED** (Thomasson and Eriksson, a poster, READ, its figures by eye): a bi-turbo V-engined car on a chassis dynamometer, a cooler each and one throttle. Full turns at about **2 Hz** for as long as they watched, 5 s; each flow swinging from about 3 to 90 g/s about a mean near 45; boost about 150 kPa absolute, shafts about 95 000 rpm.
- **What set it off was a disturbance near the line, lifting the pedal; not steady full load.** "On an otherwise stable operating point, one compressor can be pushed into the surge region."
- On Ohio State's Ford ONE compressor surged, at 3.1 Hz, at 1750 rpm and 93 % load, when the other's wastegate was forced shut; the other stayed stable, its flow rising as the first's fell (corrected: not in turns; section 10). With both working it was quiet, though its two compressors ran 20 % apart in flow (0.047 and 0.056).
- **What makers and laboratories do:** Audi's joining pipe; Linköping's control watches the two flows, and when they part opens throttle and wastegate until they agree. Owners of Nissan's twin-turbo six call it shuffle and divide the joint pipe (forums, EXTRACT).
- **Is an edge near 2500 rpm a real car's trait? The fault is; that place at full load is not sold.** Every maker above sells full torque from 1750 to 2000. They get there by margin and control: I found no car that is said to surge at steady full load.

### What I would do
1. **Leave the surge line where it is.** Six maps.
2. (Withdrawn: a card for the pickup's wheel; section 11.)
3. **The vee: its real cousin has two scrolls a bank and the joining pipe.** Two scrolls a bank keep each bank's uneven beat in its own pipe, so that road should change the voice least (JUDGEMENT; nobody has listened). It does not end the surge below 2315 rpm (N4).

## 9. One page for the lead (MY DRAFT; N4 has not yet agreed it)
**A. Ours, and wrong against a source**
1. (Withdrawn: the V6 pickup's wheel. Ours is the right one for the truck it stands for; section 11.)
2. The speed lines' shape left of their peak: real ones are plateaus down to the surge line, then drop (Ohio State, Garrett). Worth some 100 rpm on the vee; on the pickup it ends the surge at 1950 by itself (one run).
3. The vee's build has one scroll; the engine whose bore and stroke it has is sold with two, a bank each. **Paired as the makers pair them, two scrolls a bank help ours** (N4, MEASURED, G's form: edge 2615 for 2840, 613 N m for 461 in the pull at 2000; still surging from 1790 to 2315). N4's first finding, that they hurt, came of a wrong firing list and is withdrawn (`n4.md` section 70).
4. How our two compressors are joined: into one volume at once. Right for the Ford. Audi's is another layout, a pipe between the outlets and then a cooler and a throttle to each bank; we cannot build it today (JUDGEMENT, to be checked by N4).

**Ours, and right:** the surge line's place (six maps), the outlet's loss for a Y and one cooler, **Doubtful: the shaft's inertia,** inside the real range but probably light by 1.3 to 1.5 (the Ford's measured ripple and Aachen's weighed rotor agree; section 10). And our surge is three to four times too fast against the Ford's 3.1 Hz; cause not found.

**B. The engine's own**
- The pair taking turns (Linköping MEASURED about 2 Hz; on the Ford one of the two, 3.1 Hz), the cross-plane bank's uneven beat behind it, and a margin that shrinks low down. The Ford's two compressors pass 1.35 to 1.7 times their surge line's flow at full load from 1000 to 1750 rpm (figure 18, by eye). **Our vee at its edge on N4's stack passes 1.3 times its knee, on G's form 1.4: so ours lets go where the Ford still runs.** The Ford's banks fire evenly and the vee's do not; that may be all of it.
- **Surge at steady full load low down IS a real cross-plane V8's trait** (Ford's 5.0 prototype, `n3-v8-exhaust-pulse.md`). No maker SELLS it; they leave margin. (I had written the opposite.)

**C. What G's form adds:** the edge 2540 to 2840 on the vee (N4; 2475 to 2550 and 2700 to 2775 by my reading), through a larger shaft ripple, 1.5 % for 0.9 (MEASURED). On the pickup a flutter becomes a surge.

## 10. The Ford V6 as a yardstick: the ripple, the inertia, the surge's rate (for N4's three questions of 08:50; 1 Jan)
**In short: a MEASURED shaft ripple for one bank of a running V6 was in a paper I already had. Our pickup, put at that engine's point, matches its flow and shaft speed and swings its shaft too much: 1.3 % for 0.7 on G's form, 0.9 on N4's. Half as much inertia again brings G's form to 0.74.**

**The real one** (Ohio State, figures 7 to 11, READ by eye; 1750 rpm, 93 % load): shafts about 124 000 rpm; at the bank's firing rate, 43.75 Hz, each swings by some 850 rpm either way, **0.7 %**. Stable full load there: ratio 1.8, 47 and 56 g/s.

**Ours at its point (MEASURED, scratch, one run each):** wheel 46 mm (`size` 0.72), `target` 80 kPa for ratio 1.8, full pedal, 1750 rpm.

| | flow a turbo | shaft | ripple at 43.75 Hz: G's form | N4's stack |
|---|---|---|---|---|
| **the Ford** | 47 and 56 g/s | 124 krpm | **0.7 %** | |
| ours, inertia by our rule (0.67e-5) | 51 to 53 | **124** | **1.27 %** | 0.89 % |
| inertia 1.5 times | the same | 124 | **0.74 %** | 0.51 % |
| inertia twice | the same | 124 | 0.54 % | 0.38 % |

- **The flow and the shaft's speed come out right without fitting.**
- **The inertia: 1.5 times ours on G's form, 1.2 to 1.3 on N4's.** The Aachen rotor (section 7), weighed by hand, said 1.4. Two roads that agree: **our rule is probably light by about that.** Not proven: the Ford's figure was taken while its other compressor surged, and if our exhaust pulses are too sharp they ask for the same cure. What splits them: the Ford's true rotor inertia. Ohio State used it and does not print it.
- On the vee 1.5 times moves the edge from 2700-2775 to 2550-2625 on G's form (section 7). **So I take back "I would not touch it": it is a candidate with a source.** It slows every spool; N4 already has ours too slow.

**The surge itself, the Ford's against ours**

| | rate | flow | boost's swing | shaft's swing |
|---|---|---|---|---|
| **the Ford, one compressor** | **3.1 Hz** | their model, which fits the rest: -45 to 95 g/s | 16 kPa | 5 % peak to peak |
| ours as it is, 1950 rpm, G | 9.8 Hz | -15 to 127 | 11 | 10 % |
| ours at 46 mm, 1300 to 1500, G | 11 to 12 | -12 to 121 | 4 to 33 | 10 to 15 % |
| the same with the measured shape (section 4) | **6.5 to 9.4** | -15 to 122 | 8 to 31 | 11 to 24 % |
| half or twice the charge volume, 1950 | 10.5, 9.8 | the same | 9, 7 | 9, 8 % |

- **Ours is three to four times too fast.** Not the volume. The measured shape slows it by up to 1.8. The rest I have not found. Ours runs back at a third of the flow their model does.
- **The measured shape or twice the inertia each QUIETENS the pickup at 1950, at its present size, and at 46 mm at 1600** (no flow back at all). So on the pickup the shape matters, where on the vee it is worth 100 rpm.

**N4's three**
1. Linköping's inertia, pipes and volume: not found. Their paper is behind a shop and the thesis's site refuses me. The Ford is the better test: it is our own engine, and its whole state is above.
2. Inertia: for 56 mm 1.3 to 2.5e-5, best 2.5e-5 by Aachen; for 47 / 54 (the exducer 54) 1.1 to 2.1e-5 by the same scaling. WORKED OUT.
3. **The flow does reverse; the meter cannot show it.** Ohio State says so of its own: the sensor "does not allow measurements when flow is reversed" and read "approximately zero", while the engine's whole air "confirmed that the flow ... was indeed reversed". Linköping's text says its flows reverse and its trace stops at some 3 g/s: the same meter, I take it (JUDGEMENT).

## 11. The pickup's wheel: I was wrong; and the hunting at 5000 rpm (1 Jan, for the one page)
**Stock compressor wheels of the 3.5 EcoBoost pickup** (sellers and an owners' forum, all EXTRACT, inducer / exducer in mm):

| truck | wheel | its figures |
|---|---|---|
| 2011 to 2012 | 35.5 / 46 | 365 hp, 569 N m |
| 2013 to 2016 | 36.7 / 50.8 | the same |
| 2017 | 39.3 / 50.8 | 375 hp, about 637 N m |
| 2018 to 2020 | 40.8 / 51 to 53.4 | |
| **ours** | **40.3 / 54.3** | its note: 280 to 300 kW, 640 to 690 N m |

- **Our build is the 2017 truck and has its wheel.** Ohio State's engine is the 2011 one. So the wheel is NOT an error of ours, and 46 mm on our build is no correction.
- What stands: the map's comparison (by area); the ripple and the inertia of section 10 (there our model was put at the 2011 engine's own wheel, flow and ratio).
- So what quietens the pickup must be something else: N4 finds the two corrections do it at the present size (quiet from 1800).

**The 38 kPa at 5000 rpm with the 46 mm wheel** (N4 could not find it). MEASURED again, `sim` 5cba88a8: it is there at 4500, 4850, 5000 and 5150, after 24 s and after 40, from a start and from 3000 rpm; about 1.3 times a second, boost 200 to 220 kPa, BOTH shafts together, 158 to 186 krpm. On G's form it is not there (209 steady). At 0.85 it dies away; at 1.0 it is absent. Both together and no flow back: the wastegate's control hunting, not surge (JUDGEMENT). It matters to nobody now that the wheel stays.

## 12. What sets a surge's pace: the wheel's torque near no flow, and the way BACK through it (N4's three of 10:40, 1 Jan)
**In short**
- **Your suspect, the torque falling to nought with the flow, is what the model that FITS the Ford does too.** So it is not the fault by itself.
- **FOUND, AGAINST A MEASUREMENT: our way back through a stalled wheel is four to five times too narrow.** Bath blew air backwards through a turning wheel of 41 / 58 mm, all but our vee's. To push the flow back at the line's own peak pressure takes some 0.37 of the choke flow there, 0.52 in Ohio State's model, **0.10 in ours.**
- **Put right in scratch, with the measured shape, the pair's turns come at 2.0 to 2.8 a second, for the real 2 and 3.1. But only when they take turns; surging together they stay at 10 to 19; and the boost falls too far.** So a true fault, and not the whole cause.

### Torque at low flow
Ohio State's measured wheel (Dehner's dissertation 2016, figure 3.7, READ by eye; the Ford's, 46 mm): torque over its value at the best flow.

| flow over the best | 0.125 | 0.25 | 0.5 | 1 | 1.65 |
|---|---|---|---|---|---|
| **torque, MEASURED** | **0.27** | 0.42 | 0.67 | 1 | 1.3 |
| so work a kilogram | 2.1 | 1.7 | 1.3 | 1 | 0.8 |

- The extra work a kilogram at low flow IS the recirculation. **Ours has it: some 0.25 at an eighth of the best flow** (WORKED OUT from `efficiency` and `rise`).
- **At no flow: nobody measured it here.** They ASSUME nought, and the mirror image for reversed flow. With that their engine model gives the Ford's 3.1 Hz and its shaft's swing. The measured points run toward some 0.1, not toward 0 (my eye): room for a little, no more.
- Gravdahl and Egeland 2000 (READ): |m| r2 sigma U2 by Euler's equation: nought at nought, the same.
- **One difference:** they mirror the efficiency as well. Ours reads it at the negative flow, where it sits on its floor of 0.3: a wheel with flow going back takes up to twice what the mirror would.

### The Ford's shaft over one turn
Dehner, figures 5.9 and 5.11 (READ by eye). **It RISES while the flow is back:** from some 122 000 to 127 000 rpm in the 0.14 s, tops at 128 500 as the flow returns, then falls.

| | the shaft's rise while the flow is back |
|---|---|
| **the Ford** | **0.3 to 0.4 % in 10 ms** |
| ours, pickup, 46 mm wheel, 1300 and 1400 rpm | 2.5, 2.2 % |
| ours, pickup as built, 1950 | 2.0 % |

So yours races six times too fast, as you reckoned. In ours the wheel takes 0.17 to 0.26 of its forward power while the flow is back, at 8 to 15 g/s; theirs passes 45 and then less.

### The way back
Bath (Powers and others 2021, figure 8, READ by eye), total pressure ratio against corrected flow backwards:

| kg/s back | 0.018 | 0.03 | 0.05 | 0.08 | 0.095 |
|---|---|---|---|---|---|
| 115 000 rpm | 1.78 | 1.94 | 2.04 | 2.14 | 2.22 |
| 85 000 rpm | 1.42 | 1.46 | 1.54 | 1.69 | |

Forward, the same wheel peaks near 2.12 and 1.53 (static, their fitted model). It was steady all along this line, and surged with the valve shut. At high speed the line plunges near no flow. They call the supply heated, so the temperatures they print say nothing of the torque.

**In our file:** `rise`, the branch below nought: c = 1.2 (tauK + 0.03) / phiK^2. **Trial, scratch, not a proposal:** c = (tauK - tau0) / 0.37^2, or / 0.52^2. One run each, G's form:

| | as now | the measured shape | shape and way back 0.37 | 0.52 |
|---|---|---|---|---|
| pickup, 46 mm, ratio 1.8, 1400 rpm | 11.7 Hz, back 8 g/s | 6.8, back 10 | 11.8, together, back 42 | **2.4, in turns, back 38** |
| the same, inertia 1.5 times | 9.8, back 8 | | quiet at 1300 | quiet |
| vee 0.80 as built, 2100 | | 5.8, back 17 | **2.5, in turns, back 56** | |
| the same, inertia 1.5 times | | | **2.0, in turns, back 50** | |
| vee, 2300 | | 10.5, together | 13, together | |

- **Against the Ford and Linköping still wrong:** in those slow turns our boost sinks to 111 to 115 kPa absolute and the shafts to half speed. Theirs stand at 150 to 160 and 95 to 124 krpm. Mirroring the efficiency lifts it (126) and quickens the turns again (4.8).
- **Two ways of surging, then:** in turns, paced by the shafts; and together, paced by the common volume. The real pairs found did the first, or one alone. Ours too easily does the second. Where I would look: what lets both go at once (one volume right behind both wheels, where the Ford has a duct each and then a Y).

### Helmholtz
**I do not read it as above 100 Hz.** By `compressor.fm`'s own sizes the pickup's duct is 0.60 m and 11.6 cm2, on 7 L: **29 to 32 Hz** (WORKED OUT). Above the surge's pace, so your conclusion stands: filling, emptying and the shafts. But it is near enough to the 10 to 19 Hz of the two together to have a part in those.

Sources: [Paul 2023](https://www.euroturbo.eu/paper/ETC2023-221.pdf), [Thomasson and Eriksson 2015, page 15 on](https://ep.liu.se/ecp/119/ecp15119.pdf), [Ohio State, the engine and the map](https://mae.osu.edu/sites/default/files/2021-11/J98.pdf), [mild surge](https://mae.osu.edu/sites/default/files/2021-11/J82.pdf), [deep surge](https://mae.osu.edu/sites/default/files/2021-11/J96.pdf), [in three dimensions](https://mae.osu.edu/sites/default/files/2021-12/J105.pdf), [Galindo 2009](https://www.osti.gov/etdeweb/biblio/21227406), [pulsed back pressure](https://www.sciencedirect.com/science/article/abs/pii/S1270963819317808)., [Aachen's rotor](https://www.mdpi.com/2075-4442/5/3/29), [the Holset](https://spiral.imperial.ac.uk/server/api/core/bitstreams/4ca7df3a-f9ac-4bb3-be9d-7a025c3db23c/content), [Bath](https://purehost.bath.ac.uk/ws/files/111523156/GTP_15_1055_Final.pdf), [GT1548](https://doi.org/10.3390/app10217452), [EFR](https://www.borgwarner.com/docs/default-source/iam/boosting-technologies/efr_technical_training_book.pdf), [Audi 920223](https://content.datarunners.net/content/SSP/920223.pdf), [BMW N63TU2](https://ia600902.us.archive.org/26/items/BMWTechnicalTrainingDocuments/ST1511%20N63TU2%20Engine/N63TU2%20Engine.pdf), [BMW N63](https://en.wikipedia.org/wiki/BMW_N63), [BMW M6](https://press.bmwgroup.com/usa/article/detail/T0135219EN_US/introducing-the-all-new-bmw-m6-gran-coupe?language=en_US), [M177](https://en.wikipedia.org/wiki/Mercedes-Benz_M176/M177/M178_engine), [the C 63's wheel](https://www.turborebuild.co.uk/performance-billet-turbocharger-compressor-wheel-fits-borgwarner-kkk-b03g-417-561mm-ext5994-77-blade).
Section 8: [Ohio State, figures 17 and 18](https://mae.osu.edu/sites/default/files/2021-11/J98.pdf), [GT2554R](https://www.garrettmotion.com/racing-and-performance/performance-catalog/turbo/gt2554r/), [Audi 920493](https://www.vdveer-engineering.nl/documents/ssp-920493-the-audi-4-0l-v8-tfsi-engine-from-the-ea825-series/), [co-surge](https://www.linksic.isy.liu.se/files/ws131111_automotive2.pdf), [the 2.7's cooler](https://www.mishimoto.co.uk/mwdownloads/download/link/id/1865), [the S63's coolers](https://csfrace.com/products/8109-bmw-f1x-m5-m6-twin-charge-air-cooler-set-crinkle-black-finish), [shuffle](https://www.gtr.co.uk/threads/turbo-shuffle-again.102136/).
Section 12: [Dehner 2016](https://etd.ohiolink.edu/acprod/odb_etd/ws/send_file/send?accession=osu1480364505183253&disposition=inline), [Bath 2021](https://purehost.bath.ac.uk/ws/portalfiles/portal/220167764/TURBO_20_1156.pdf), [Gravdahl 2000](https://tomgra.folk.ntnu.no/papers/Gravdahl_CDC00.pdf).

## 13. Boost by engine speed on a real paired V6; why ours is short of it; the real diesel at an upshift (N4's two questions of 11:09; written 11:26 UTC, 1 Jan)
**In short**
- **A maker hardly stays under its line at all.** Ford's 2.7 twin-turbo V6, full pedal, has only 1.15 to 1.3 times its surge line's flow from 1250 to 2000 rpm. What climbs with speed is the line itself, and the boost climbs with it.
- **Ours has the opposite trouble: below 2000 rpm it cannot make that boost.** Our pickup makes a ratio of 1.18 at 1500 rpm where the Ford makes 1.6, held for a minute or drawn down from 3000. **So a target that climbs with speed would not bite there; the steady shortfall comes first.**
- **Two causes found in `compressor.fm`, both below the slowest speed line anyone read a map at.** Mending both in scratch gives the pickup +45, +82 and +66 N m at 1500, 1750 and 2000. About half the gap remains.
- **Real diesels do act at the cut.** Nissan opens the vanes and shuts the recirculation valve; Isuzu opens that valve. VW's book for our 2.0 names no relief valve and says nothing of a shift.

### The Ford, MEASURED by the US EPA (read from their tables)
2015 F-150, 2.694 L, a turbo a bank, on a dynamometer with its own control unit; the pedal taken from 0 to 100 % at each speed, each point held 30 s. Test data packages "Tier 2 Fuel, Cell 9" and "HD1", Nov 2019, epa.gov. 98 RON fuel. The two cells agree within 3 %.

| rpm | manifold, kPa abs | compressor's ratio (1) | air a turbo, g/s (2) | mean pressure, bar | before the turbine, kPa / C | spark, deg before top |
|---|---|---|---|---|---|---|
| 1000 | 116 | 1.21 to 1.25 | 13.5 | 10.7 | 108 / 616 | -1 |
| 1250 | 137 | 1.42 to 1.47 | 21.4 | 13.4 | 119 / 701 | -2 |
| 1500 | 153 | 1.59 to 1.64 | 28.4 | 16.3 | 129 / 715 | -1 |
| 1750 | 179 | 1.85 to 1.90 | 39.5 | 19.4 | 150 / 761 | -1 |
| 2000 | 198 | 2.05 to 2.10 | 50.1 | 21.0 | 173 / 809 | -1 |
| 2500 (3) | 191 to 193 | 1.97 to 2.03 | 60 to 62 | 20.5 to 21.3 | 174 to 178 / 830 | 1 to 3 |
| 3000 (3) | 199 | 2.06 to 2.12 | 80 | 23.1 | 211 / 690 | 4 |

(1) WORKED OUT: 1 to 4 kPa for the cooler and ducts, 0 to 1.5 for the filter: they measured neither. (2) WORKED OUT from fuel and lambda. (3) Steady points at 2500; at 3000 the first seconds after the pedal. Above 2000 their steady points may lie under full load: they say they left the enriched ones out.
- It bears out the other Ford's (1.3, 1.47, 1.64, 1.8 from 1000 to 1750): **two Ford V6s, one curve.**
- **A V8's measured curve: section 14** (this line first said none was found: wrong, I had it in a report already read).

### How far under the line
Its inducer 34.7 mm (two sellers, EXTRACT; no map of it found). Line: Ohio State's, of the sister 3.5's 35.5 mm wheel, MEASURED, deep surge, scaled by area (2 % down).

| rpm | flow over the line's flow | ratio under the line at that flow |
|---|---|---|
| 1250 | 1.14 to 1.23 | 0.08 to 0.13 |
| 1500 | 1.18 to 1.26 | 0.13 to 0.18 |
| 1750 | 1.20 to 1.26 | 0.15 to 0.2 |
| 2000 | 1.23 to 1.29 | about 0.2 (line carried past its last reading) |
| 2500 | 1.6 to 1.7 | not limited |

- Garrett's published lines for such wheels stand further right (section 8): by those the Ford is ON the line at 1500. So it uses what a mild-surge line would forbid.
- **Wheel for litre (CORRECTED, section 15):** inducer squared per litre a turbo 0.89 mm2 a cc (Ford); ours 0.93 (pickup), 0.87 (the vee AT SIZE 0.8), but 1.09 the vee as shipped, 1.31 the flat-plane, 1.08 the six. The Ford's ratios fit the first two as they are; the others stand nearer their lines at the same ratio.

### Ours against it (MEASURED; scratch, one run a cell; full pedal held 60 s; `sim` 74d13bf6, G's form; today's build files)
| rpm | the Ford: ratio, bar | pickup | vee |
|---|---|---|---|
| 1000 | 1.23, 10.7 | 1.08, 12.3 | 1.03, 9.8 |
| 1250 | 1.45, 13.4 | 1.12, 13.2 | 1.06, 10.5 |
| 1500 | 1.61, 16.3 | 1.19, 14.5 | 1.09, 11.3 |
| 1750 | 1.88, 19.4 | 1.32, 16.2 | 1.13, 12.2 |
| 2000 | 2.08, 21.0 | 1.72, 20.1 | 1.19, 13.2 |

- N4's stack (5cba88a8) reads 0 to 0.1 lower at the cells run on both. **From above** (spooled at 3000, drawn down, held 12 s; N4's stack): the same: pickup 1.18, 1.31, 1.52, vee 1.19 at 2000. The gate is shut.
- My section 8 has 494 N m for this pickup at 1750 and this run 451 (437 after 12 s): that was an older copy of the build file, with other cam and knock tables. Run again today it gives 494.
- **It is not the turbine's size.** At the same pressure ratio ours passes, a litre, some 10 % LESS than the Ford's.
- **It is the efficiency.** The air's ideal work over the gas's, on mean pressures (WORKED OUT): the Ford 0.81, 0.73, 0.66, 0.58, 0.48 from 1000 to 2000; our pickup 0.28 at 1500, 0.30 at 1750, 0.34 at 2000. Half or less. Mean pressures flatter both, since the pulses carry more.

### Two causes in the compressor's map, both under a tip speed of 230 m/s
Its notes say the map "claims nothing" there. Our wheels live there below 2000 rpm (30 to 60 krpm).
1. **The surge line stops falling.** The knee is held at 0.167 of a choke flow that itself never goes under 0.3 of its most. A real surge line goes to nothing with the wheel's speed. **So our vee and flat-plane surge at NO boost:** at 1500 rpm, ratio 1.08, the vee's flow swings from -8 to 68 g/s at 4.2 Hz, air going back a third of the time. (The Ford at 1000 rpm runs steadily, at a flow a wheel's area like ours and a HIGHER ratio.)
2. **The best efficiency runs away from the engine.** It sits at 4 times the knee's flow there; Garrett's GT2554R has it at 2.4 times the surge line's (section 8). So ours works at 0.45 to 0.57 where such wheels give 0.65 to 0.7.

**Trials (scratch, on N4's stack, NOT a proposal).** First alone: the knee falls with the wheel's speed below that line: the flat-plane's and pickup's run-back goes entirely, the vee's but for 1500 rpm (28 to 38 % of the time down to 3 to 10), and the boost stays as it was. With the second too (the island at most 2.4 knees out):

| rpm, held 60 s | pickup: before | both | vee: before | both |
|---|---|---|---|---|
| 1500 | 1.18, 397 N m | 1.30, 442 | (1.08, 355 at 12 s) | 1.12, 380 |
| 1750 | 1.30, 440 | 1.56, 522 | (1.12, 382 at 12 s) | 1.18, 413 |
| 2000 | 1.61, 531 | 1.89, 597 | 1.18, 418 | 1.27, 460 |

- The pickup gets about a third to two thirds of the way to the Ford's ratio. **The rest is the turbine's side, not traced:** the wheel's efficiency on a pulse, or the pulse's own energy. The vee stays far off; its one scroll a bank is one known reason.
- Not tried: the thirteen builds, a table baked, the surge's edges higher up, a sound. The diesel's clatter was why the knee was held still (the file's note): whoever mends it must hear that.
- **What would settle the first: a map read under 230 m/s.** None of ours goes there.

### The diesel at an upshift
**What makers do**
- **Nissan, diesel** (US 2006/0137660, READ): "the variable nozzle 24 is controlled so that it opens upon commencement of fuel cutoff control", to slow the shaft and keep out of surge; the recirculation valve shuts at the cut; its throttle is closed too, which is what makes the vanes needful.
- **Isuzu, diesel** (US 7047742, READ): at a closed pedal between 500 and 2000 rpm the recirculation valve opens fully, for 3 s, so the charge runs off into the exhaust; it says this saves a separate relief valve. Its drawing of the car without it crosses the surge line.
- The two do opposite things with that valve: two roads, not a contradiction. A patent shows the fault is real and the cure thought of, not that a car carries it.
- **VW's EA288, our 2.0** (self-study 820433, READ): vanes, an electric throttle before the charge cooler, two recirculation valves. The throttle shuts at engine stop and regulates during filter cleaning. **No relief valve is named; surge, the overrun and a shift are not mentioned.** The EA288evo shuts its throttle and opens the high-pressure valve on the overrun, to keep the exhaust warm (EXTRACT).
- A tuned BMW diesel on a bigger turbo does surge violently at a lifted pedal; he cured it with less boost (a forum, EXTRACT).

**Why it mostly needs nothing (WORKED OUT on EPA's BMW N57, 3.0 L, one turbo with vanes, MEASURED full load):**

| rpm | 1000 | 1250 | 1500 | 1750 | 2000 | 2500 | 3000 | 4000 |
|---|---|---|---|---|---|---|---|---|
| bar absolute before the cooler | 1.51 | 2.07 | 2.31 | 2.42 | 2.51 | 2.63 | 2.68 | 2.54 |
| air, g/s | 35 | 60 | 82 | 102 | 121 | 158 | 193 | 239 |
| vanes, % shut | 95 | 87 | 70 | 64 | 58 | 48 | 38 | 38 |

With the throttle open the engine swallows by its speed, fuel or none. A shift from 4000 to 2500 at unchanged boost lands on 2500's own full-load point, where the car runs all day. Three things spoil that: a throttle that shuts, a recirculation valve that feeds the engine in the fresh air's place, and vanes that close because the boost falls.

**For ours:** it has no throttle and no recirculation, so the vanes are the one thing to look at. They follow the boost's error, and nothing opens them at a cut (READ, `machine.fm`). N4's files already end its surge there (0 of 8, its section 75). If more margin is wanted, the vanes opened at the cut is a real maker's published way; a relief valve is not this engine's.

## 14. Each build's boost by engine speed, from its own engine or its nearest kin (N4's list of 11:10; written 11:30 UTC, 1 Jan)
Full load; kPa ABSOLUTE in the manifold unless marked. **Bold: a pressure somebody measured.** The rest WORKED OUT from a maker's torque diagram by the two Fords' own pairs of pressure and mean pressure; the spread is the two Fords'. The working's one check: BMW's N54 comes out at 158 to 172, its known 0.6 bar (EXTRACT) is some 161.

| rpm | 1000 | 1250 | 1500 | 1750 | 2000 | 2500 | 3000 | level or falling |
|---|---|---|---|---|---|---|---|---|
| **pickup**: Ford 2.7 V6 (EPA) | **116** | **137** | **153** | **179** | **198** | **191** | **199** | level 2000 to 4000 (**194**), **183** at 5000 |
| **vee**: Ford 5.0 cross-plane V8, 91 RON petrol (1) | **117** | **137** | **184** | **208** | **213** | **228** | **223** | its most at 2500; **179** at 4000, its knock limit |
| vee: BMW S63TU, 4.4, two scrolls across the banks (2) | 150-160 | 164-180 | 180-197 | level | | | | level to 5750 |
| vee: BMW S63, the older (2) | 130 | 151-163 | 180-197 | level | | | | level to 5650 |
| **six**: BMW S55, two turbos, one scroll each (3) | 125 | 145-150 | 168-185 | 198-218 | 200-228 from 1850 | level | level | level to 5500 |
| six: BMW N54, two turbos, 400 N m (4) | 137 | | 158-172 from 1300 | level | | | | level to 5000 |
| **flat-plane**: Ferrari 488 (5) | | | | | | | 199-228, top gear | level 3000 to 6000, top gear only |
| **2.0 diesel**: BMW N57, 3.0, at its own full load (EPA) | **151** | **207** | **231** | **242** | **250** | **261** | **265** | **255** at 3500, **249** at 4000 |
| the same engine AT OUR 2.0's mean pressure (6) | | | **223** | **236** | **243** | **251** | **255** | **253** at 3500, **243** at 4000 |

(1) US DOE DE-FC26-07NT43276, figure 131, MEASURED by Ford; read by eye, 2 kPa; one scroll a turbo, a bank each, 9.5:1, mixture 0.8. On E85: 118, 133, 193, 243, 284, 295 (2250).
(2) BMW ST1202, READ: 550 N m at 1000 and 680 from 1500 (the older 440 at 1000). Across the banks: not our vee's layout.
(3) BMW ST1404, READ: 283 N m at 1000, near a straight line to 550 at 1850.
(4) BMW ST916, READ: some 320 at 1000, 400 from 1300.
(5) 760 N m in seventh gear (Ferrari, EXTRACT); lower gears are held down by the control unit: a slope up to 700 at 6250 in the first three (Autozine, READ). One owner's log: 16 psi in seventh, 11 in the lower gears (EXTRACT: some 210 and 177 kPa). **Nothing found under 3000 rpm with a figure.**
(6) EPA's map read along 20.4 bar (320 N m in 1968 cc), 298 N m at 3500, 258 at 4000. **No figure of VW's own found.** N57's air a litre there: 27, 32, 37, 49, 63 g/s at 1500, 1750, 2000, 2500, 3000. A hobby log of an old 1.9 TDI asks for boost from 1300 and 200 kPa at 2000 (READ).

**The two big diesels (kPa ABOVE the air)**

| engine | figures |
|---|---|
| 6.7: Cummins QSB6.7, industrial, 220 hp (a dealer's copy of Cummins' sheet, READ) | **169 at 1500** (949 N m), 164 at 2200 (712 N m) |
| 6.7: a 2015 Ram's stock turbo on a tuner's dynamometer (READ) | **103 at 1500** (200 hp, 949 N m); 131 at 1750 (300 hp); 165 at 2000 (350); 200 at 2250 (400); 193 at 2500 to 3000 (400) |
| 15 L: Cummins QSX15, 525 hp, industrial (a dealer's copy, READ) | **188 at 1400** (2440 N m), 192 at 1800, 193 at 2100 |

- **The 6.7's two disagree at the very same torque and speed: 169 and 103.** The one is a working machine's fixed match, the other a pickup with vanes set by the tuner's file. A stock Ram's own log would split them; I found owners' peaks alone. I do not pick.
- **The 15 L: level from 1400 up. Under 1400 nothing found,** nor for a road truck (X15, DD15).

**What I would trust:** the pickup, the vee from 1000 to 2500, the 2.0 diesel. The six by the S55 within 10 %. The flat-plane below 3000, the 6.7 and the 15 L below 1400: no source, so by the lead's condition nothing is to be proposed there.

**And section 13 stands over all of it:** ours does not reach these pressures below 2000 rpm on the paired builds, so there a target set to them changes nothing yet.

## 15. The turbine's side: why our paired engines make no boost at the foot (the lead's order of 11:26; written 11:37 UTC, 1 Jan)
**In short**
- **Put at the Ford's own point, our exhaust offers as much as the Ford's. The fault is how much of it reaches the air: 0.43 of it against the Ford's 0.66.**
- **Three parts, all ours:** the compressor's efficiency low down (section 13; the largest), the exhaust pulse's height (G's side), and, on the vee and flat-plane as shipped, wheels too big for the engine.
- With the map mended and 11 % more turbine work, the pickup makes 1.41, 1.77 and 2.02 at 1500, 1750 and 2000 for the Ford's 1.61, 1.88, 2.08. From 1750 the gap is nearly shut.
- **The turbine's own law is not at fault as far as I can see.** I found no error in `turbine.fm`, and its size is right on the pickup.
- It feeds on itself: a slow wheel is a poor turbine (blade speed ratio 0.41 at 50 000 rpm, 0.59 at 90 000; best at 0.7). **So small losses cost a great deal of boost,** and small mends return it.

### The balance, shafts HELD at a speed (the simulator's own rotor dynamometer; MEASURED, scratch, N4's stack 5cba88a8 unchanged, one run each)
| at 1500 rpm | ratio | air a litre, g/s | before the turbine, kPa / C | needed (1) | got: compressor x turbine |
|---|---|---|---|---|---|
| **the Ford** | **1.61** | **21.1** | **129 / 715** | **0.66** | **0.66: it runs there** |
| pickup, held at 90 000 rpm | 1.61 | 23.7 | 138 / 733 | 0.68 | 0.58 x 0.75 = **0.43** |
| the same, the map mended (section 13) | 1.61 | 23.8 | 138 / 733 | 0.67 | 0.69 x 0.74 = **0.51** |
| vee as shipped, held at 80 000 | 1.59 | 21.9 | 127 / 713 | 0.93 | 0.49 x 0.79 = **0.38** |

(1) The air's ideal work over the gas's ideal work, both on mean pressures. Bearings' friction, some 5 %, comes on top.
- At 1750 and a ratio of 1.86 the pickup needs 0.58, just what the Ford uses, and gets 0.62 x 0.71 = 0.44.
- **The Ford's 0.66 asks much:** with a good compressor (0.70) its turbine gives 0.94 on mean pressures. Only tall pulses do that, and its thermometer, in pulsing gas, probably reads low. So its 0.66 may be some hundredths high (JUDGEMENT).

### The pulse
Work a pulse gives over the steady flow of the same mean, by a plain nozzle (WORKED OUT from section 1 of `n3-v8-exhaust-pulse.md`; 2000 rpm, 17 bar, outlet 1.07 bar):

| pulse | sd, bar | gain |
|---|---|---|
| **Ford's V8, MEASURED trace** | 0.56 | **1.19** |
| the same shape at our height, G's form | 0.31 | 1.04 |
| at our height, N4's stack | 0.25 | 1.03 |

- **So the height we lack is worth some 14 % of the turbine's work.** Inside ours the gain is 1.10 at 1500 and 1.04 at 1750 on the pickup, N4's stack; G's form 1.14 and 1.07.
- G's form thus gives 3 to 6 % more turbine work than N4's stack (MEASURED at four held points). Right way, a third of the way.

### The size
| | inducer squared a litre, mm2/cc | nozzle a litre, mm2 |
|---|---|---|
| **Ford 2.7** | **0.89** (sellers' 34.7 mm) | its flow agrees with the pickup's within 10 % |
| pickup | 0.93 | 194 |
| vee as shipped; at size 0.8 | 1.09; 0.87 | 217; 174 |
| six | 1.08 | 226 |
| flat-plane | 1.31 | 255 |

The vee and the flat-plane are sized for their peak power; a real flat-plane is too, so I do not call that one wrong.

### What each mend gives (MEASURED; scratch, full pedal held 60 s, N4's stack, one run a cell; NOT A PROPOSAL)
| ratio, N m | 1500 | 1750 | 2000 |
|---|---|---|---|
| **pickup** today | 1.18, 397 | 1.30, 440 | 1.61, 531 |
| + the map low down, both mends | 1.30, 442 | 1.56, 522 | 1.89, 597 |
| + 11 % more turbine work (2) | 1.41, 475 | 1.77, 572 | 2.02, 624 |
| **the Ford 2.7** | **1.61** | **1.88** | **2.08** |
| **vee at size 0.8** | 1.13, 373 | 1.23, 426 | 1.55, 551 |
| + the map | 1.18, 401 | 1.33, 471 | 1.77, 624 |
| + 11 % more turbine work (2) | 1.24, 429 | 1.59, 575 | 1.94, 659 |
| **Ford's 5.0 V8** (section 14; some) | **1.88** | **2.12** | **2.17** |

(2) `turbEta` 0.80 for 0.72, **only as a stand-in for a taller pulse**: I have no source for 0.80, and it must not be built.
- **The vee stays far off at 1500.** Three things known to be missing: its two scrolls (Audi's and BMW's have them); the mule's gas is hotter, some 790 C at 1500 for our 680 (late burning on 91 RON); and the pulse. Not parted.

### For the card, each with its source
| line | source | scratch figure |
|---|---|---|
| the knee falls with the wheel's speed under tip Mach 0.67 | a surge line goes to nothing with speed; no map read there | ends the surge at ratio 1.08 but for the vee at 1500; no boost |
| the best efficiency no more than 2.4 knees out | Garrett GT2554R (section 8), the one map it is read from | with the above, pickup +45, +82, +66 N m |
| the pulse's height | Ford's V8 trace, DOE | worth some 14 % of turbine work; G's |
| the vee's two scrolls | Audi 920493 | N4's, section 70 |

**What would change this:** a map of one small wheel read under 230 m/s, and its efficiency there. Everything about the second line rests on one published map carried below its lowest speed.

### One sweep down and up, to settle N4's reading and mine of the first mend (11:39 UTC)
MEASURED, scratch, N4's stack, shipped builds, full pedal, 3000 to 1000 rpm and back by 250, 3 s to settle and 1.5 s read, one run each. Speeds at which air runs back:

| | today, down / up | knee falling with speed, down / up |
|---|---|---|
| pickup | 1000 / 1250 to 2000 | **none / none** |
| six | 1000 / 1250 to 2250 | **none / none** |
| vee | 2750 to 1000 / up to 2750 | the same |
| flat-plane | 2750 to 1000 / up to 3000 | the same |

- **Both of us were right, by engine.** The pickup and the six fall into a surge at 1000 rpm and carry it up to 2000 or 2250 with the pedal down; the mend ends that wholly. The two V8s' surge is another one: it starts at 2750, at boost, and never lets go on the way down; the mend does nothing for it. From rest it did help them (section 13): they keep the state they arrive in.
- The ratio and the torque are the same within 3 % in both forms at every speed.

### The sweep again on G's exhaust form: my first answer was too wide (11:44 UTC)
The same sweep, `sim` 74d13bf6 (G's clean form), one run each. **CORRECTION: "the mend ends the pickup's surge wholly" holds on N4's stack only.**

| air runs back, down / up | today | the knee falling with speed |
|---|---|---|
| pickup | 1750 to 1000 / up to 2000 | **the same** |
| six | 1000 / 1250 to 2250 | **none / none** |

**What decides it is where the engine falls in.** On G's form the pickup falls in at 1750 rpm, at a ratio of 1.40: above the part of the map the mend touches. Once in, it stays in. The six falls in at 1000, at 1.09: inside that part, and is cured. So N4's "ends no surge" and mine were two runs of two things, and for the pickup on the exhaust that will ship N4's is the one that counts.

**For N1's warning of 11:54 (the twin scroll's unfed half on some builds makes the gas behind the turbine too small in volume), checked 11:56 UTC:** not in sections 8 to 15, nor in `n3-pipe-bores.md` sections 7 and 8. On both stacks used there (`sim` 5cba88a8 and 74d13bf6) the vee, the six and the flat-plane run with ONE scroll, the unfed half dropped (MEASURED: `turb[t].scrolls` 1, no flow in the other housing). `main` and my older pages read on it are not checked.
