# N3: does a compressor surge when a pulse carries it to its line for a few milliseconds?

For the lead's ruling, N4 (`n4.md` sections 67, 68) and G. The lead's order of 08:00, 1 Jan. Written 08:14 UTC, 1 Jan 2027.
READ = I opened the page; EXTRACT = a search's quotation, the page not opened or refused; MEASURED = my run of ours; WORKED OUT = my arithmetic; JUDGEMENT = mine.

## In short
- **(1) No: a real one rides through such dips.** The flow must stay left of the line long enough to reverse, against the system's own time: surge runs at 3 to 30 Hz. **Ours rides through them too:** its vee stands quiet with dips to 0.86 to 0.89 of the knee.
- **(2) What measurements say depends on WHERE the pulse enters.** At the OUTLET, as the cylinders draw: the surge line moves slightly LEFT (three laboratories). **At the SHAFT, from uneven exhaust: nobody has measured it that I found; one published model of our very case, two turbos on a cross-plane V8, moves it RIGHT by 250 rpm.** N4's chain is that one.
- **(3) Simulators solve it as ours does** (the gas's inertia in the duct against a map drawn on past the line, Greitzer's way). GT-Power's users add a lag of two shaft turns. **I put that lag into ours: it mends nothing.**
- **The surge's edge will not be mended at its root.** I also put a MEASURED speed line, left of its peak, in place of ours: the vee's edge on G's form comes down by some 100 rpm, and below the edge the surge is deeper and the torque lower.
- **My advice: ask the owner about sizes. The edge on G's form is believable for this engine as built:** single-scroll turbos, each fed by a cross-plane bank.
- **One thing of ours IS wrong, and it is another card's:** the shape left of the peak (section 4).

## 1. How long must it stand there?
- Surge in turbochargers, all READ: 7 Hz on a large test plenum; **3.1 Hz on a twin-turbo V6, its pair in turns**; 5 to 20 Hz on a 1.0 three; 20 to 30 Hz with little volume. An engine's pulses are 40 to 200 Hz.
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
- **The owner's question is an honest one:** these compressors are large for a cross-plane bank on one scroll. Linköping says such a V8 needs more margin. Real makers even out the pulses as well (a manifold across the banks, or a divided housing: my knowledge, not looked up); in ours that would be two scrolls a turbo. N4's to say what it costs.
- **A card, later:** the map left of the peak, by Ohio State's measured lines, judged on OUR V6 PICKUP against their stable 1000 to 2000 rpm.

## 6. Not found, not done
- A measurement of the shaft's ripple against the surge line, on any engine.
- The flat-plane: not run. Its pulses are a tenth of the vee's (N4) and its mean itself stands at the knee, so none of the above need hold for it.
- My trials are one run a cell, 75 to 150 rpm apart. The measured shape is one compressor's, read from a figure.

Sources: [Paul 2023](https://www.euroturbo.eu/paper/ETC2023-221.pdf), [Thomasson and Eriksson 2015, page 15 on](https://ep.liu.se/ecp/119/ecp15119.pdf), [Ohio State, the engine and the map](https://mae.osu.edu/sites/default/files/2021-11/J98.pdf), [mild surge](https://mae.osu.edu/sites/default/files/2021-11/J82.pdf), [deep surge](https://mae.osu.edu/sites/default/files/2021-11/J96.pdf), [in three dimensions](https://mae.osu.edu/sites/default/files/2021-12/J105.pdf), [Galindo 2009](https://www.osti.gov/etdeweb/biblio/21227406), [pulsed back pressure](https://www.sciencedirect.com/science/article/abs/pii/S1270963819317808).
