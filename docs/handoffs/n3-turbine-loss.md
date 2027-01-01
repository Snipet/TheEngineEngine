# N3: what a turbocharger's turbine takes from the exhaust's firing tone, from measurements (31 Dec)

The lead's question of 10:49 UTC, after N1's page (`n1-turbo-air.md`): the turbo costs `first.json`'s exhaust 14 dB in the 125 Hz band, floored. Is that inside what real turbines do?
Sections 1 to 5 are sources only; section 6 is the simulator measured. No mend is proposed. **Values off a printed curve are my reading by eye, good to about 1 dB.**

## 1. In short

- **Two different things are called a turbine's loss.** One is its **transmission loss**: the wave that arrives against the wave that leaves, in one running turbine. The other is what a listener has:
  **the same engine with and without a turbo.** N1's 14 dB is the second kind.
- **Transmission loss at the firing frequency, measured: 5 to 13 dB** on car turbines at work. A two litre four with a fixed housing: **some 6 to 13 dB at 3000 rpm (100 Hz) and at 6000 (200 Hz)**.
  Only a variable turbine with its vanes nearly shut goes higher, to some 17, and that is a checked model's figure.
- **With and without, measured: 2 dB in the firing band**, 4.5 dB(A) overall, on the one pair of sister engines I found. A design rule allows 6 dB overall.
- **So 14 dB is not inside.** As a transmission loss it is a little over the top of the range for a fixed housing. As a with-and-without figure it is far over the one pair measured.
  N1's blown engine also makes twice the torque, so its turbine is given more to pass on, and must be taking more than the 14.
- **What this does not settle:** one pair of 14 litre truck diesels is thin evidence for a two litre four; pipes tuned for one engine and not the other move such a figure by several dB.
  The straight test, in the simulator, is section 6: **1d41b0ad's turbine loses 13.6 to 17.2 dB, N4's stack 12.6 to 14.8.**
  **And section 7 has the largest cause: pipes under pressure are reckoned at the outside's, so a turbo engine's pulse is born 5 to 6 dB too weak.**

## 2. Transmission loss, measured on running turbines

| who, what, how | state | loss downstream, 100 to 300 Hz |
|---|---|---|
| **Tiikoja, Rämmal, Åbom, Bodén, SAE 2011-01-1525**, fig. 11. Garrett GT1749V, variable vanes; cold rig, loudspeakers, up to 1600 Hz. **Read whole** (reprinted in Tiikoja's thesis, Tallinn 2014) | vanes shut, pressure ratio 1.5 to 3.3 | 11 to 13 dB |
| the same | vanes half or fully open, 1.4 to 1.9 | 5 to 7.5 |
| the same, and a GT1752 with a fixed housing | no flow, wheel still | 1 to 3 |
| **Kabral et al., ETC2017-363**, fig. 5. The twin-scroll turbine of a BMW petrol six; cold rig, 0.2 kg/s, 80 to 2250 Hz. **Read whole** | gate nearly shut, ratio 1.78 | 11 to 13 at 80 to 150 Hz, some 15 at 300 |
| the same | gate wide open, ratio 1.18 | 7 to 9 at 80 to 150 Hz, some 11 at 300 |
| **Soler Blanco, thesis, Valencia 2020**, ch. 5, fig. 5.16. A variable turbine, one entry. A model, checked against six pulsed runs at 1500 to 3500 rpm of a four. **Those chapters read** | ratio 2; vanes 10, 40, 90 % open | some 14 to 15, 11 to 12, 8 to 9 |
| the same, over all ratios from 1.1 to 2.6 | vanes 10, 40, 90 % open | 11 to 17, 9 to 13, 6 to 12 |
| the same thesis, ch. 3, figs. 3.15 and 3.16. A twin-scroll turbine, strong pulses into ONE scroll, cold and hot | 48 runs, 90,000 to 150,000 rpm | the pulse's height leaves at 0.09 to 0.43 of itself: 21 to 7 dB |

- **On frequency:** flat up to some 400 to 600 Hz, as the first paper says, then rising to a peak of 20 to 35 dB near 1 kHz. So the low orders are what a turbine passes best.
- **On load:** the first paper finds the loss growing with the flow. The Valencia model finds it greatest at a ratio of 1.4 to 1.6 and 1 to 4 dB LESS by 2.6. These disagree; the turbine's opening matters more than either.
- **The gate open costs less:** 4 dB less loss in the one test of it.
- **Hot or cold:** ch. 3 finds both in the same range. The rigs' tones are small (under 1 % of the pressure); an engine's are not, and ch. 3 says its pulses were beyond the linear.
- **The last row is not a four's case.** One scroll pulses and the other runs steady, so half the outlet's flow carries no pulse. It reads high for an engine whose every pulse goes through one housing.
- **Not used:** the first paper's fig. 13 has more curves, among them the fixed GT1752 at work, but it mixes compressors with turbines and I could not tell which is which.

**A check of my own, by arithmetic.** For a wave long against the turbine, passing a choked throat with a steady outlet: at a pressure ratio of 2 and an outlet at Mach 0.2 the loss of power is 14 dB between equal pipes, 11 into an outlet of twice the area.
At Mach 0.3 it is 10 and 7; at Mach 0.1, 20 and 17. So the law gives the measured size, and **the outlet pipe's speed is a strong lever**: a wide, slow outlet raises the loss. A real turbine is not choked all through a pulse, so this is the high side.

## 3. The same engine with and without

- **DOT-TSC-OST-74-5, "Noise control handbook for diesel-powered vehicles" (1974), fig. 4.3 and p. 66. Those pages read.** Unmuffled exhausts at 50 ft, 2100 rpm, firing at 105 Hz.
  Cummins NHC-250 (unblown) against NTC-350 (turbocharged):

| octave band, Hz | 63 | **125** | 250 | 500 | 1000 | 2000 | 4000 | 8000 |
|---|---|---|---|---|---|---|---|---|
| unblown | 89 | **100.5** | 94.5 | 92.5 | 90 | 97.5 | 93 | 84 |
| turbocharged | 85 | **98.5** | 93.5 | 89.5 | 88 | 91 | 88 | 77.5 |
| less by | 4 | **2** | 1 | 3 | 2 | 6.5 | 5 | 6.5 |

  - **The firing band loses the least and the high bands the most: the other way about from our `first.json`**, which loses 14 dB at 125 Hz and gains 2 to 4 above 1 kHz.
  - The book gives 4.5 dB(A) overall, and says that with mufflers fitted the difference seemed to be gone. It does not state the load. By their names 350 hp against 250; I take them for sisters of one size from a truck registry, not from the maker.
  - The same figure has a third engine, Mack's turbocharged ENDT-675: 89.5 dB in that band, 11 under the unblown Cummins. It is another engine, so not a pair, but it shows the spread.
- **UFC 3-450-02 (US Army), eq. 2-3 and its text, read:** 6 dB off the overall level for a turbo, because it "takes energy out of the discharge gases". The octave split is the same table for blown and unblown, so 6 dB in the firing band too. A rule, not a measurement.
- **A silencer maker's allowance for a turbo:** I found none with a figure.
- **No measured pair for a car's petrol engine was found.**

## 4. What I could not read whole

- **Peat, Torregrosa, Broatch and Fernández, J. Sound Vib. 295 (2006) 60-75,** the paper N1 names: not even its abstract. Others say of it that the loss varies with flow and pressure ratio, mainly upstream. **SAE 2010-01-1424 is not Peat's:** it is Rämmal, Åbom, Tiikoja and Bodén, on the KTH rig; abstract only.
- **An earlier paper of Peat's (Loughborough) read whole:** a model, not a measurement, for a 12 litre diesel at 1000 to 1500 rpm. Its figure runs from 0 to 10 dB. It says it is unproven.
- **Ruppert et al., SAE 2019-01-1488,** abstract: four turbochargers, gate and vanes varied; the low band's loss "increasing considerably with mass flow and pressure ratio". No figures. It would be the best to buy.
- **Veloso et al., SAE 2012-01-1560,** abstract only. KTH's own thesis server refuses automatic downloads; I left it alone.

## 5. For N4 and G

1. **The two sorts must not be crossed.** The table of section 2 is to be held against the simulator's own transmission loss: the forward wave just before `first.json`'s turbine and just after it, at the firing frequency, at 3000 and 6000 rpm floored. N1's tailpipe pair is to be held against section 3. I can run the first if asked.
2. **If the housing itself reads 6 to 13 dB,** the turbine is right, and the rest of the 14 is elsewhere: the pipes after it, or the unblown engine being loud on pipes sized for the turbo. **If it reads well over 13,** the housing passes too little.
3. **The high bands are the second clue.** The one pair measured loses 5 to 6 dB from 2 to 8 kHz, where ours gains. N1's item 4 (the hiss) and this point the same way.

## 6. The simulator's own loss (MEASURED, 31 Dec, 10:59 to 11:02 UTC)

**What was read.** `first.json` as the application opens it, warm, floored on the engine dyno for 12 s, then 1 s at 96 kHz: the wave arriving at the housing from the collector, against the wave leaving into the downpipe, as power (p^2 / z), in 16 Hz about each firing order.
The simulator is untouched: its own fields read by path (`exh.b.net`). **1d41b0ad** is `sim` 4426ef63; **the stack** is N4's 17 files and the trial bake (whole tree 8ea01827, `sim` 5cba88a8, `content` 88abab8c). One reading a cell, one engine.
The rigs of section 2 also count the flow's own speed; that would take up to 1 dB off these.

**Loss at the firing tone, dB (the sources: 6 to 13):**

| | 3000 rpm (100 Hz) | 4000 (133 Hz) | 6000 (200 Hz) |
|---|---|---|---|
| 1d41b0ad, the gate where the ECU has it | **16.5** | **17.2** | **13.6** |
| the stack, the same | **12.8** | **14.8** | **12.6** |
| 1d41b0ad, its file set to one scroll and nothing else | 9.5 | 14.3 | 11.0 |
| the gate held wide open: 1d41b0ad, the stack | 6.5, 5.0 | not run | 7.7, 8.8 |
| the gate held shut: 1d41b0ad, the stack | 21.7, 17.3 | not run | 24.1, 19.9 |

- **1d41b0ad is over the range; the stack is at its top,** in it at 3000 and 6000 and some 2 dB over at 4000. Wide open both agree with the one test of an open gate (7 to 9).
- **Shut is not a fair row:** the housing runs to 4.2 to 10.4 bar, a pressure ratio of 2.8 to 6.2, which no engine sees.
- **The cause on 1d41b0ad is the second scroll that no pipe feeds** (HEAT's fault, mended by the stack). `first.json` is a twin scroll there with one collector. The empty housing stands at 83 kPa, under the air outside, beside the fed one at 228;
  `machine.fm`'s `downpipe()` drives the pipe by the MEAN of the two (READ), so half of every pulse is lost there. With one scroll the loss falls by 7, 3 and 3 dB. That row also changes the boost (155 kPa in the housing for 228 at 3000), so not all of the 7 need be the scroll.

**Above 1 kHz the housing gives no gain.** Loss by third-octaves:

| Hz | 100 | 200 | 400 | 800 | 1000 | 2000 | 4000 | 8000 |
|---|---|---|---|---|---|---|---|---|
| 1d41b0ad, 3000 | 16.5 | 14.0 | 16.0 | 15.5 | 15.8 | 16.1 | 17.4 | 20.7 |
| the stack, 3000 | 12.8 | 13.4 | 13.1 | 13.0 | 7.3 | 14.9 | 16.3 | 20.9 |
| 1d41b0ad, 6000 | 15.0 | 13.6 | 14.7 | 14.0 | 14.2 | 14.5 | 15.5 | 18.3 |
| the stack, 6000 | 14.0 | 12.6 | 14.5 | 2.4 | 5.5 | 14.9 | 10.6 | 19.6 |

- **The hiss is made AFTER the turbine.** The stack at 3000 rpm, the 2 kHz octave: the wave leaving the turbine is 10 dB BELOW the unblown engine's at the same place, and at the tail it is 6 dB ABOVE. At 6000: 12 below, 4 above.
  In the code the makers of such noise after the turbine are the flow's noise at the junctions and the jet at the tail's mouth (READ, `network.fm`); which of them it is I did not split.
- The real turbine's peak of 20 to 35 dB near 1 kHz is not in the model: its loss is flat to 2 kHz and climbs 4 to 6 dB by 8.
- The stack's dips (2.4 dB at 800 Hz, 7.3 at 1000) are bands where little arrives; that the nozzle makes harmonics of the large low pulse there is my guess, not shown.

**Where the with-and-without figure comes from.** The same file with `boost.kind` Natural; dB, the firing tone; plus is louder with the turbo:

| | 1d41b0ad 3000 / 4000 / 6000 | the stack 3000 / 4000 / 6000 |
|---|---|---|
| the wave that reaches the turbine | +0.5 / -3.1 / -3.4 | +4.7 / +2.3 / -1.7 |
| the wave that leaves it | -14.6 / -18.7 / -15.8 | -6.8 / -10.7 / -12.9 |
| at the tail | **-14.2 / -18.2 / -14.3** | **-9.2 / -13.4 / -14.8** |

- **So on the stack a turbine near the top of the range still leaves the tone 9 to 15 dB down at the tail,** where the one real pair is 2 down. Two things besides the turbine: **the pulse that reaches it is hardly stronger than the unblown engine's** though the engine makes about twice the torque,
  and the pipes after it take 2 to 3 dB more.
- **For G:** whether a blown engine's pulse in the collector should stand well over the unblown one's is the next question. If the real pair's 2 dB and a loss of 6 to 13 are both true, it must stand some 4 to 11 dB over.
  I have no source that measured it, and the pair is a truck's.
- N1's 14 dB (floored, a sweep, the 125 Hz band) is met here by another road: 14 to 18.

**The predictions (written 10:59, before any run):** 1. 1d41b0ad 14 to 18 at 3000, 12 to 16 at 6000: right. 2. The stack 3 to 6 dB less, 9 to 13: the figures right, but at 6000 it is only 1 less. 3. The gate open 2 to 5 less: wrong, 4 to 10.
4. No gain above 1 kHz, the hiss made after: right; that the loss climbs with frequency: only above 2 kHz.

## 7. Why the blown engine's pulse arrives no stronger: the pipes are reckoned at the outside pressure (MEASURED, 31 Dec, 11:04 to 11:07 UTC)

**In one line: it is the model, not physics.** `duct.fm:363` gives every pipe the impedance of gas at the OUTSIDE pressure, `z = 1.4 outside() / (c A)`. Before a turbine the gas stands at 228 to 283 kPa and is 2.2 to 2.8 times as dense.
A pulse of mass m makes a wave of c m / A in a pipe at any mean pressure. The model gives the pipe the pulse's VOLUME, which is smaller in a dense pipe, times a z that does not know the pipe is dense: so the wave is too weak by the ratio of the pressures, 6 to 7 dB.
Read off the running engine: the density in the collector's z is 0.33 kg/m3 where P / RT there is 0.71.

**One cylinder's outflow, the same way of reading as section 6** (cylinder 1, floored; "unblown" is the same file with `boost.kind` Natural):

| 1d41b0ad | unblown 3000 | blown 3000 | unblown 6000 | blown 6000 |
|---|---|---|---|---|
| torque, N m | 161 | 346 | 163 | 287 |
| cylinder at the valve's opening, kPa | 783 | 1791 | 879 | 1496 |
| the manifold's mean, kPa | 116 | 228 | 136 | 279 |
| their ratio | 6.8 | **7.8** | 6.5 | 5.4 |
| let out before bottom dead centre, mg | 254 | 561 | 164 | 279 |
| let out after it, mg | 222 | 495 | 362 | 617 |
| the blowdown's share | 53 % | 53 % | 31 % | 31 % |

- **The high manifold does not swallow the blowdown here.** The cylinder's pressure rises as much as the manifold's; the valve is choked at its opening on both, and the shares are the same. The stack reads alike.
- **The housing sends back nearly all of what arrives at the firing tone** (0 to -0.2 dB): a nearly closed end. Valencia's pulses came back at 0.53 to 0.98 of their height, KTH's twin scroll at over 0.3 below 150 Hz: the model is at the top of these. This does not weaken the arriving wave.

**Followed in the firing band, blown over unblown, dB:**

| | 1d41b0ad 3000 | the stack 3000 | 1d41b0ad 6000 | the stack 6000 |
|---|---|---|---|---|
| mass let through the valve | +6.9 | +6.6 | +3.7 | +4.3 |
| the wave made in its primary, pressure | **+1.8** | **+1.3** | **-1.4** | **-1.4** |
| the wave at the turbine, pressure | +0.3 | +4.5 | -3.5 | -1.8 |
| the same as power | +0.6 | +4.7 | -3.4 | -1.7 |

So 5 to 6 dB are gone in the primary's first sample, before any pipe, volume or turbine has had its turn.

**The trial, in scratch copies only; not a proposal.** The primaries, the collector and what lies between are given their impedance at their own mean pressure (`pTurb`), and the valve's stiffening the same; nothing else, on both engines alike:

| | 1d41b0ad 3000 | the stack 3000 | 1d41b0ad 6000 | the stack 6000 |
|---|---|---|---|---|
| the wave made in the primary, blown over unblown | **+7.0** (was +1.8) | **+6.5** (+1.3) | **+4.9** (-1.4) | **+4.6** (-1.4) |
| **the turbine's loss** (sources: 6 to 13) | **13.0** (was 16.5) | **9.4** (12.8) | **8.3** (13.6) | **8.3** (12.6) |
| **the tone at the tail, turbo against none** | **-9.4** (was -14.3) | **-5.1** (-9.2) | **-7.6** (-14.2) | **-10.4** (-14.8) |
| torque, blown, N m | 346 (346) | 323 (335) | 295 (287) | 281 (283) |

- **The wave then follows the mass, and the turbine's loss falls to the middle of the measured range by itself.** Two independent checks, neither tuned.
- **It gives the tail back 4 to 7 dB of tone.** It moves other numbers too: 12 N m off the stack's four at 3000. The unblown engine changes by 1 to 3 dB as well, for its own manifold stands at 116 to 136 kPa.
- **What the trial leaves as it is:** the losses at the joints and the walls' loss upstream, still at the outside's density; and every pipe AFTER the turbine, where the same line is wrong by less (the downpipe stands at 118 to 156 kPa: 1 to 4 dB). Whether the intake's runners under boost have the same fault I have not looked.
- One reading a cell, one engine, floored. The sound was not listened to; other builds, idle and the lift not run.

**The yardstick, plainly.**
- **The unblown `first.json` is not a real unblown engine.** It is the turbo engine with the turbo taken off: 1984 cc, 9.6 to 1, the turbo engine's cams, mixture (1.13 of the chemical, for 1.2 blown) and exhaust. It makes 161 N m, 81 a litre, where a real unblown two litre with its own compression and cams makes some 90 to 100 (my general knowledge, no source sought).
  A low compression leaves more pressure at the valve's opening, so if anything it is a loud yardstick.
- **The real 2 dB is one pair,** two unmuffled 14 litre diesels of 1974 at a load the book does not state. I would hold no mend to it. The turbine's own range of 6 to 13 dB is the firmer one, and the law c m / A needs no source.

**The predictions (written 11:04, before the runs):** U1, the cylinder's pressure and the mass twice: right at 3000 (2.3 and 2.2), 1.7 at 6000; the blowdown's share smaller: WRONG, the same. U2, the wave too weak by the pressures' ratio, some 7 dB: right in cause, 5 to 6 in size.
U3, half of the blowdown swallowed by the manifold: WRONG, none is.

## 8. The intake under boost, by the same measure (MEASURED, 31 Dec, 11:09 to 11:21 UTC)

**The same fault, little torque in it, and in the seat it works against the owner's wish.** The runners are set once, at the outside's pressure and 350 m/s (`intake.fm:238`, READ): 1.16 kg/m3 in their z where the charge has 2.35 at 3000 rpm and 2.00 at 6000.
On the intake it is the VOLUME the piston draws that stays the same under boost, so a true wave grows with the density; the model's does not.

**The wave at the valve** (the pressure there, moving part, over one to sixteen half-orders): 6.5, 7.7, 8.1 and 6.1 dB too weak at 3000, 4000, 5000 and 6000 on 1d41b0ad; the stack within 0.2 of it. By the pressures alone 6.9 and 5.5 were due at 3000 and 6000.

**The trial, scratch only, not a proposal:** the runners at the plenum's own pressure (its mean over 0.1 s), the valve's stiffening the same. Floored, `first.json`:

| | 3000 | 4000 | 5000 | 6000 |
|---|---|---|---|---|
| torque, 1d41b0ad / the stack | +2.2 / +0.3 % | +1.5 / +2.1 % | -0.2 / -0.3 % | +2.4 / +2.1 % |
| air a cycle | +1.9 / -0.2 % | +1.5 / +2.1 % | +0.4 / +0.4 % | +3.2 / +3.2 % |
| both files' trials at once (this and section 7's), torque | +2.6 / -3.3 % | -0.5 / -0.2 % | +1.0 / -1.5 % | +5.1 / +1.7 % |
| the unblown engine, torque | -0.1 % | +0.2 % | -0.2 % | -0.8 % |

So the ram's tuning is worth 0 to 3 % of filling here, by where the speed falls on it. The boost is held by its loop: the plenum's mean moves by under 1 kPa.

**In the driver's seat** (N1's solo switch on scratch trees, camera Driver, the cabin's boom taken off, held floored; dB(A) re full scale, one ear). "Inlet" is the engine's pulsing out of the compressor's inlet, N1's source 4:

| | exhaust | intake | inlet | whistle | **the three airs together over the exhaust** |
|---|---|---|---|---|---|
| 1d41b0ad, 3000 / 5000 / 6000 | -55.1 / -54.3 / -51.6 | -55.9 / -50.4 / -46.1 | -51.5 / -47.8 / -49.0 | -50.7 / -50.2 / -50.9 | **+7.7 / +9.8 / +8.2** |
| the exhaust's trial | -48.0 / -45.4 / -43.6 | -54.1 / -50.6 / -46.6 | -50.1 / -48.9 / -50.9 | the same | **+1.4 / +0.4 / -0.6** |
| the intake's trial | -54.9 / -54.5 / -51.5 | -52.2 / -42.5 / -46.5 | -44.9 / -41.4 / -46.8 | the same | **+11.6 / +15.9 / +8.6** |
| both | -47.8 / -46.7 / -43.5 | -50.8 / -42.2 / -46.6 | -42.9 / -41.6 / -48.2 | the same | **+6.1 / +8.1 / +0.1** |
| the stack | -49.4 / -49.7 / -50.4 | -53.5 / -50.0 / -45.4 | -49.1 / -47.1 / -48.1 | -50.7 / -50.4 / -51.0 | **+3.4 / +5.5 / +7.6** |
| the exhaust's trial | -45.4 / -43.7 / -44.9 | -51.9 / -49.5 / -45.1 | -47.5 / -46.6 / -47.5 | the same | **+0.6 / -0.1 / +2.4** |
| the intake's trial | -49.5 / -49.6 / -50.8 | -50.3 / -42.2 / -46.0 | -42.1 / -41.0 / -45.8 | the same | **+8.4 / +11.3 / +8.5** |
| both | -45.5 / -43.6 / -44.9 | -48.7 / -41.3 / -45.5 | -40.6 / -40.4 / -44.9 | the same | **+5.9 / +6.0 / +3.2** |

- **The exhaust's half alone is the owner's cure:** the exhaust comes up 4 to 9 dB(A) in the seat and stands level with the air.
- **The intake's half alone, or with it, puts the air back on top:** the inlet up 2 to 7 dB(A), the intake up to 8 at 5000. It is right as physics at the valve; what then reaches the ear passes the plenum, the throttle, the charge pipe and the compressor,
  and I have not measured what those take in the model. A real compressor at work takes 5 to 11 dB of the tones from 100 to 400 Hz on their way back out to the inlet, one working point 10 to 15; standing still, 1 to 2 (three car compressors, KTH, section 2's first paper, fig. 10, by eye). **That loss is the thing to check before the intake's half goes in.**
- **Not run:** other builds, a light pedal, idle, the lift; nobody has listened.

**For G's file, two more facts.** The intake's share is another module (`intake.fm`), and nothing in the exhaust's half needs it. **And "an unblown engine the same to the bit" leaves a small wrong standing:** the unblown `first.json`'s own manifold is at 116 kPa at 3000 and 136 at 6000, and section 7's trial moved its tone at the tail by up to 2.6 dB.

**The predictions (written 11:10, before the runs):** I1, 6.8 dB too weak at 3000 and 5.2 at 6000: right (6.5, 6.1). I2, torque +1 to +4 % at 6000, within 2 at 3000: right but for 2.2 on 1d41b0ad. I3, the intake's voice up by only 1 to 3 dB in the seat: WRONG, 0 to 8. I4, unblown nothing moves: right within 0.8 %.

## 9. The compressor's passage is right; two other things on the air's way out are not (MEASURED, 31 Dec, 11:23 to 11:25 UTC)

**The compressor's loss, a wave from the charge side out to the inlet, dB** (`first.json` floored, 12 s, then 1 s read). Worked out as KTH's rig would find it, with echo-free pipes of the compressor's own bores (43 mm out, 45 in), from the map's slope and the duct's inertia:

| | 100 Hz | 133 | 200 | 300 | 400 | 800 | 1600 |
|---|---|---|---|---|---|---|---|
| 1d41b0ad, 3000 rpm (0.105 kg/s, ratio 2.2) | 4.1 | 4.4 | 5.3 | 6.8 | 8.3 | 13.1 | 18.7 |
| 1d41b0ad, 6000 (0.178, 1.9) | 8.4 | 8.5 | 9.0 | 9.8 | 10.8 | 14.6 | 19.8 |
| the stack, 3000 / 6000 | 4.0 / 8.1 | 4.3 / 8.2 | 5.2 / 8.7 | 6.8 / 9.6 | 8.3 / 10.6 | 13.1 / 14.5 | 18.7 / 19.8 |
| **KTH, three car compressors at work** | 5 to 11 | 5 to 11 | 5 to 11 | 5 to 11 | 5 to 11 | 8 to 25 | 13 to 27 |

- **Inside, but for 3000 rpm under some 170 Hz, up to 1 dB low.** With pipes of 50 and 60 mm it is 0.5 to 2.5 dB more. The intake's trial of section 8 changes it by under 1 dB. The real one's peaks near 1 kHz are not in the model.
- **The run itself agrees:** the pressure behind the wheel over the flow through it, read at the firing tone, is 1.5e5 + 3.1e5 i Pa s/kg where the map and the duct say 1.1e5 + 3.0e5 i (3000), and 6.5e5 + 6.3e5 i for 6.4e5 + 6.1e5 i (6000). At the higher orders at 3000 it scatters more.
- **KTH's source:** SAE 2011-01-1525, fig. 10, upstream; three turbochargers (KKK K24, Garrett GT1752, GT1749V), cold rig, loudspeakers, 0.04 to 0.19 kg/s; read whole, the curves by eye. One working point stands at 10 to 15.
- **How little gets that far.** The moving flow at the firing tone, as a share of the mean, 1d41b0ad at 3000 / 6000: the valves 96 / 105 %, the throttle 35 / 36, the intercooler's duct 12 / 21, the compressor 7.3 / 1.7. With the intake's trial 9.6 / 2.3.

**So it is not the compressor. What puts too much air in the ear are two other things (READ, and their size measured):**

1. **The same pulsing is played twice.** On a turbo engine the intake's voice is still the air box rung by the THROTTLE's flow (`intake.fm`, `plenum1`), turned down 9 dB by the listener because "a turbo's compressor stands between" (`listen.fm:696`). That stood for the compressor before there was one.
   With `boost.model` 1 the machine plays the real pulsing out of its own inlet beside it. `engine.fm:1758` says of such an engine that there is "no air box between".
2. **The real one goes out past no air box.** `boost/sound.fm` says so of itself: "the boost path reads no box", with two 1 kHz stages in its place, "judgement". An unblown engine's box of the same file (90 Hz, Q 2.2) takes 12 dB at 200 Hz and 25 at 400, and adds 5 at 100.

**What each would do in the seat, the three airs over the exhaust, dB(A), 3000 / 5000 / 6000.** WORKED OUT from section 8's takes, source by source, not run in the simulator; the box is the default's law laid on the inlet's take, its rush with it:

| | as it is | without the second copy | and the inlet through a box |
|---|---|---|---|
| 1d41b0ad | +7.7 / +9.8 / +8.2 | +7.0 / +8.5 / +4.8 | +5.9 / +5.1 / +1.1 |
| the stack | +3.4 / +5.5 / +7.6 | +2.5 / +4.2 / +4.1 | +0.2 / +0.5 / -0.1 |
| the stack, the exhaust's trial | +0.6 / -0.1 / +2.4 | -0.4 / -1.5 / -1.0 | -3.7 / -5.5 / -5.7 |
| **the stack, both trials** | +5.9 / +6.0 / +3.2 | +5.3 / +3.6 / +0.9 | **-0.4 / -3.4 / -5.0** |

- **So the intake's half can go in with the engine still in front, if the inlet's box goes with it.** The box is the larger of the two.
- What is left then is mostly the whistle, -50 to -51 dB(A) in every cell, whose level is F's judgement ("nobody here has heard them").
- **Not known:** what box a real turbo four carries (volume, neck); the default's is made from the engine's size. One reading a cell, one engine, floored, one ear; nobody has listened.

**The predictions (written before the runs):** C1, 5 to 8 dB at 100 to 200 Hz: half right, 4 to 5 at 3000 and 8 to 9 at 6000. C2, 10 dB at 400 Hz, 18 to 20 at 1.5 kHz, no peaks: right. C3, not the compressor: right; that the pulsing is played twice I had not foreseen.

## 10. The seat, run and not worked out; and what a real air cleaner takes (MEASURED, 31 Dec, 11:26 to 11:37 UTC)

**The runs confirm section 9.** Scratch trees over the stack with the exhaust's trial (section 7). "One copy": the intake's voice silent while a machine feeds the engine. "The box": the inlet's flow through the intake's own default box (4.0 litres, 90 Hz, Q 2.2) before it sounds; its rush and the whistle not.
`first.json`, camera Driver, one ear, 1 s held after 12; the airs (intake, inlet, whistle) summed as they sound together, over the exhaust, dB(A):

| pedal, rpm (torque) | 1d41b0ad | the stack | the exhaust's trial | and one copy | and the box |
|---|---|---|---|---|---|
| floored, 3000 (322 N m) | +9.0 | +4.3 | +1.9 | **-1.0** | -2.9 |
| floored, 5000 (321) | +9.8 | +6.6 | +1.4 | **-1.9** | -5.7 |
| floored, 6000 (281) | +10.8 | +9.5 | +4.4 | **-0.8** | -5.7 |
| 0.3, 2500 (338) | +4.6 | -0.1 | -1.2 | -1.1 | -0.6 |
| **0.3, 4000 (247)** | **+15.6** | +8.7 | +4.2 | +3.9 | **-1.0** |
| 0.12, 2500 (74) | -13.2 | -13.5 | -14.1 | -12.9 | -6.2 |

With the intake's trial as well (both halves): +7.0 / +8.1 / +5.7 floored; one copy +4.6 / +3.3 / +1.1; and the box **-0.6 / -3.2 / -5.1**. At 0.3: 4000 rpm +6.1, +6.3, +4.5; 2500 rpm +0.9, +1.1, +1.3.

- **The levels are cleaner than sections 8 and 9.** There the cabin's boom was taken off by power; it is one wave with the tone, so here it is taken off sample by sample. That moves single sources by up to 3 dB, and the airs, now summed as they sound, stand up to 2.6 dB higher over the exhaust than section 8 has them. No conclusion changes.
- **The double voice is proven:** the intake's copy and the inlet add IN PHASE: floored, the airs together are 1.5 to 2.3 dB over the sum of their powers. They are one pulsing. Taking the copy out gives 3 to 5 dB floored; at a part pedal it gives nothing, for there the copy is some 20 dB under the inlet already.
- **Pedal 0.3 is not a light load on a held dyno:** the turbo brings it to 338 N m at 2500. At 74 N m the turbo makes 6 kPa and the exhaust leads by 13: the owner's complaint is of an engine that pulls.
- **The worst place in the table is 0.3 at 4000, and there it is the inlet alone** (-43.6 dB(A) on every tree without a box). Neither the exhaust's file nor the copy's cures it; the box does.
- **The default box has a price at low speed:** it rings at 90 Hz, on the four's firing tone at 2500 to 3000, and ADDS 5 dB there. It lifts the air by 7 dB at the light load, where the exhaust still leads. The real cleaner below adds nothing at 100 Hz.

**What a real one takes, by measurement**

| source | what was measured | figure |
|---|---|---|
| **Donnelly, Tokar and Wagner (Donaldson), DOT-TSC-OST-73-38, 1974,** table 2, pp. 19 to 26 read. A TURBOCHARGED Cummins NTC-335 on a dyno, the highest level from high idle to full load, 75 inches from the inlet and square to it | the open pipe, then 17 production air cleaners | **95.0 dB(A) open; 74.0 to 88.0 with a cleaner: 7 to 21 less, the middle one 19.5** |
| the same, table 1: a Detroit 8V-71, blower-scavenged, no turbo | the same cleaners | 102.2 open; 80.2 to 96.7: 5.5 to 22 less, the middle one 15.7 |
| **Veerababu et al., Int. J. Acoust. Vib. 28 (2023) 353,** fig. 13, by eye. A car-type round filter of 7.7 litres with its paper, no flow, 30 mm tubes with cones | transmission loss | 23 dB at 100 Hz, 28 at 200, 31 at 300, **8 from 450 to 650**, 21 at 900 to 1000 |
| **Cha et al., JSME Int. J. C 47 (2004) 873,** fig. 5, by eye. A passenger car's whole intake: manifold, hoses, cleaner; engine not named | transmission loss | 30 to 42 from 125 to 225 Hz, dips to 7 to 15 near 50 to 90 and 260 to 280 |
| our default box, worked out for the second row's rig | transmission loss | 15 at 100 Hz, 21 at 200, 25 at 300: **some 6 to 8 under the real 7.7 litres**; with 45 mm pipes 9, 15, 19 |

- **The Donaldson report says it in words too:** "intake noise from a turbo-charged engine is easier to attenuate than the intake noise from a naturally-aspirated or blown engine", for it lies higher, and a cleaner takes the higher sounds best.
- **So a real turbo engine is never heard past a bare inlet, and ours is.** A cleaner takes the hiss and the whistle as well as the pulsing. Our whistle, -50 to -51 dB(A) in every cell that pulls, passes no box. WORKED OUT, not run: with it behind a real cleaner the exhaust would lead by 6 to 14 floored in the "and the box" column.
- **Still not known:** a turbo petrol car's own box, its volume and its duct. No such measurement was found; the turbo engine above is a 14 litre diesel. An abstract names one for a small turbo petrol engine (Siano, 2015 and 2017, Proc. IMechE); not read.

**The predictions (written before the runs):** the worked-out row floored: without the copy and with the box right within 0.8 dB; "as it is" stands 1.3 to 2.0 higher, for I had added the two copies as powers. At 0.3 the exhaust leading by 3 to 6 as it is: WRONG, only level at 2500 and behind by 4 at 4000. The copy worth 1 to 2 there: WRONG, nothing. The box under 1: WRONG, 5 at 4000.

## Sources
- Tiikoja's thesis with SAE 2011-01-1525: https://digikogu.taltech.ee/en/Download/f817b3ba-f185-4a4d-aeff-f059e315c995
- Kabral et al.: https://www.euroturbo.eu/paper/ETC2017-363.pdf
- Soler Blanco: https://riunet.upv.es/handle/10251/141609
- DOT-TSC-OST-74-5: https://ntlrepository.blob.core.windows.net/lib/50000/50200/50222/DOT-TSC-OST-74-05.pdf
- UFC 3-450-02, the page read: https://buildingcriteria2.tpub.com/ufc_3_450_02/ufc_3_450_020017.htm
- Peat, Elsari, Dequand: https://academy.edu.ly/ar/publications/77/download-file
- SAE 2010-01-1424, 2012-01-1560, 2019-01-1488: abstracts, through OpenAlex and SAE's pages
- DOT-TSC-OST-73-38 (Donaldson): https://rosap.ntl.bts.gov/view/dot/11977
- Veerababu et al.: https://doi.org/10.20855/ijav.2023.28.41959
- Cha et al.: https://www.jstage.jst.go.jp/article/jsmec/47/3/47_3_873/_pdf

**(Replaced by `n3-port-troughs.md`, 1 Jan, which has more traces and the kinds.)**

## 11. How low the pressure falls before a real turbine (asked by the lead for G's `g-pipe-mean`, 1 Jan 2027)
**Two measurements in absolute pressure found. The lowest over a cycle is 0.70 to 0.82 of the mean before a turbine, 0.58 to 0.78 in a port with no turbine. None is near vacuum, and none is a petrol engine at high speed.**
READ off the figures by eye, good to some 0.03 bar.

| source | engine, point | lowest, bar abs | mean | highest | lowest / mean |
|---|---|---|---|---|---|
| **Venkataraman, Stenlåås, Cronhjort**, SAE Int. J. Engines 16(7), 2023, 03-16-07-0055, fig. 4. Measured; least, mean and most, not a trace | Scania six, 12.7 L diesel, one variable turbine. In the manifold: 1500 rpm, 1000 N m | **1.66** | 2.36 | 3.0 | **0.70** |
| | the same, 1500 rpm, 820 N m | 1.35 | 1.93 | 2.45 | 0.70 |
| | the same, 1900 rpm, 500 N m | 1.24 | 1.74 | 2.19 | 0.71 |
| | the same, 700 rpm, 740 N m | 1.04 | 1.31 | 1.67 | 0.79 |
| | its cylinder 6, led out by a pipe of its own **with no turbine**, at the PORT: 1500 rpm, 1000 N m | 0.71 | 1.17 | 2.27 | 0.61 |
| | the same port, 1900 rpm, 500 N m: **the lowest of all** | **0.65** | 1.12 | 1.82 | 0.58 |
| **Raimbault**, thesis, fig. 66 (p. 77). Measured, a trace over 720 degrees, beside a model of its author's; sensors of 0 to 5 bar absolute | turbo petrol three, 1.2 L, at the exhaust valve, 1000 rpm, full load | 1.07 | some 1.3 | 2.6 | some 0.82 |
| Costall, thesis, Imperial, fig. 6.5 (p. 271). **A MODEL:** non-linear one-dimensional gas, an imagined three | at the exhaust valve, 4000 rpm | 1.62 | some 2.5 | 3.35 | some 0.65 |
| | 1600 rpm | 0.98 | some 1.6 | 2.65 | some 0.6 |

- **For G:** its pristine turbo four, 150 on 273 kPa, is 0.55: a little deeper than anything here. Its form with the mean taken out, 1 kPa, has nothing like it here. That supports G's judgement and does not prove it: **no measurement found is of a petrol engine near its redline.**
- The diesel's manifold reading is from the main manifold, not a port; a port before the same turbine was not read there. Full load of Raimbault's point is my reading of his text (the model is checked on the full-load curve); the figure's own caption gives the speed alone.
- Not read: "Simulation of turbocharged SI-engines" (KTH, DiVA diva2:7928) has measured pressures at the turbine's inlet by a search's extract; that archive refuses automated downloads, so a person would have to open it.

## 12. What a real turbine takes from an engine's noise, against VER-G's 13 to 21 (asked by the lead, 1 Jan 2027, 01:44 to 01:54 UTC)
**A real turbo takes some 3 to 10 dB(A) off the exhaust; ours takes 12 to 20 at the turbine's outlet. And no real pair of cars found is quieter inside at full throttle by more than about 1 dB with the turbo; three of the four are louder. So most of our fall is a fault in the physics, in two parts: the pipes before the turbine, then the turbine.**

### The sources
**The engine's exhaust, with a turbo against without.** READ where the last column says so; an EXTRACT is what a search quoted, the document itself not opened.

| source | what | less with the turbo | how known |
|---|---|---|---|
| DOT-TSC-OST-74-5 (1974), fig. 4.3: Cummins NHC-250 and NTC-350, 14 L diesels, unmuffled, 50 ft, 2100 rpm | measured, one pair | **4.5 dB(A); 2 dB in the firing's band**, 1 to 6.5 in the others (section 3) | read |
| ELAB/SINTEF STF44 A81017 (Abrahamsen, 1981), "Noise from heavy vehicles" | "approximately **10 dB(A)**", the exhaust "straight from the engine"; it cites another work, truck diesels | 10 dB(A) | read |
| UFC 3-450-02 (US Army) | a rule | 6 dB, the same in every band | read |
| EPA, truck noise background document, March 1976 | a statement, truck diesels, unmuffled | around 5 to 10 dB(A) | extract |
| EPA archive, on the interstate carriers' rule (1970s) | a statement: "than the same engine without a turbocharger" | 3 to 5 dB(A) | extract |

**The turbine alone, its transmission loss at the low orders:** 5 to 13 dB on car turbines at work (section 2, among them a petrol six's twin scroll, 7 to 13); up to 15 at 300 Hz.

**Inside the car, full throttle, the same body with and without** (Edmunds' track tests, "Db @ Full Throttle"; every one an EXTRACT, for the site refuses automated reading):

| body | without | with | the turbo car is |
|---|---|---|---|
| BMW 528i, 2011 six 3.0 against 2012 turbo four 2.0 | 66.3 | 69.0 | 2.7 louder |
| BMW 328i, 2010 six 3.0 against 2012 turbo four 2.0 (the body changed too) | 70.2 | 73.9 | 3.7 louder |
| BMW 3 series E90, 330i against 335i, both 3.0 sixes (quoted on a forum) | 76.0 | 74.9 | 1.1 quieter |
| BMW 5 series F10, 528i against 535i, both 3.0 sixes (quoted on forums, which disagree: 73.4 or 70.7) | 66.3 | 70.7 to 73.4 | 4.4 to 7.1 louder |

- **What this table can say:** nobody who buys the turbo car finds it 13 to 21 quieter. **What it cannot:** what the turbine takes. Each maker tunes its exhaust, its inlet and its cabin to the engine, and the reading holds tyres and wind.
- **Ours for the same question,** engine and air together from VER-G's table, WORKED OUT: the turbo four, boxer, kei, three and rotary 7.6 to 8.2 LU quieter with the turbo, the six 19, the hot vee 18.

### Ours, measured on VER-G's simulator (`sim` d872f13f), by another road
Floored on the dyno at 0.85 of the redline, warm, 12 s and more, then 1 s at 96 kHz, one run a cell; the blown build, and the same with `boost.kind` Natural. The waves before and after the turbine as in section 6, all collectors or sides summed by power. Columns 2 to 5 at the firing tone.

| | reaches the turbine, blown less unblown | **the turbine's own loss** (real: 5 to 13) | leaves it, blown less unblown | at the tail, the tone | at the tail, K-weighted | VER-G's tailpipe |
|---|---|---|---|---|---|---|
| turbo four 2.0 (and `first`) | -3.2 | **14.0** | -16.0 | -14.6 | -3.8 | -4 |
| boxer | -0.1 | **14.3** | -11.6 | -13.6 | +1.4 | 0 |
| kei | -4.6 | 11.4 | -14.5 | -13.7 | -10.4 | -11 |
| three | -2.9 | **17.2** | -18.7 | -20.0 | -1.7 | -3 |
| rotary, two turbos | -3.4 | 12.5 | -14.6 | -14.1 | -11.9 | -12 |
| twin-turbo six | -1.7 | **16.4** | -17.0 | -17.8 | -18.6 | -20 |
| hot vee V8, two turbos (all under 500 Hz, for its firing tone cancels unblown) | -3.1 | **17.3** | -19.2 | -19.5 | -11.4 | -13 |

- **VER-G's table stands.** Two probes that share nothing agree within 2 dB at the tailpipe on every build.
- **The seat hears the tone; the tailpipe hears the hiss.** The tone falls by 14 to 20 at the tail on every build. On the four, the boxer and the three, noise made after the turbine fills the tailpipe's reading up again, so VER-G reads only 0 to 4 there. It falls 13 to 19 in the seat, where the body keeps the highs out (that last is my reading of the two tables, not traced). A figure fitted at the tailpipe would leave the seat too quiet.
- **Two causes, in order:**
  1. **The wave that reaches the turbine is weaker than the unblown engine's (0 to 5 dB), where the engine makes up to twice the torque.** Section 7's fault: the pipes are reckoned at the outside's pressure, where the manifold stands at 158 to 331 kPa. Its trial gave 5 to 6 dB back on `first`. Owner G, whose `g-pipe-mean` is withdrawn: as it stands that form takes the valve's face to the floor.
  2. **The turbine takes 11 to 17 dB, the middle 14: over the top of the real range on five of seven.** Owner N4. On the four, the six and the hot vee the second scroll still has no pipe feeding it: its housing stands at 81, 60 and 53 kPa beside 283, 279 and 330 (section 6's fault; N4's stack mends it, and gave 1 to 4 dB there).
- **If both were right, WORKED OUT, not run:** the wave 2 to 3 dB over the unblown one in place of 3 under, a turbine of 6 to 13: a fall of some 3 to 11, where ours is 12 to 19. **So of our 15 or so a real turbo accounts for 3 to 11, and 4 to 12 are ours.**

### Section 10 against VER-G's table
- **Floored they agree:** the four's air over its engine, mine +9.0, +9.8, +10.8 dB(A) at 3000, 5000 and 6000; VER-G's +7 at 3178, +12 at 5087, +11 at 5780 LU. VER-G's +5 near the redline (6600) I have not read.
- **At a light pedal they seemed to differ, and it is the ear's weighting:** at pedal 0.3, 2500 rpm, mine says the air is 4.6 OVER, VER-G's 8 UNDER. The same takes of mine read K-weighted, with the cabin's boom counted to the engine as VER-G does, give **9.9 under**. dB(A) all but drops the firing tone at 83 Hz; LU keeps it. Neither is wrong; say which when a target is set.
- **What section 10 adds:** the air's own faults are real (the pulsing played twice, the inlet past no box) and worth 5 to 10 dB(A) floored, but VER-G is right that the air is no louder than the unblown engine's: mending the air alone leaves a quiet car.

### For the owner's choice (judgement)
1. The turbo's engine should be quieter than its unblown twin, by some 3 to 10 dB. Bringing it all the way back would be wrong too.
2. (Corrected in section 13: no listener figure is offered any more.) A make-up in the listener is a mask over two faults that have owners. If it goes in first, make it one figure that can be taken out again as G's and N4's mends land, or the engine will come up twice. About 4 to 12 dB is what is ours to give back; the middle, 8, is no more than the middle.
3. The seat is the place to fit it, by LU.

**Not found:** a petrol engine measured with and without its turbo at the exhaust; one turbo against two; any band figures but section 3's pair. All the with-and-without figures are of truck diesels. **Not opened:** the EPA's documents (its site denied the automated reader) and Edmunds' pages; a person could open both.
**The predictions (written first, `T1` to `T3`):** the loss 12 to 18: right but for the kei's 11.4. The wave -4 to +2: right but for the kei (-4.6) and the hot vee, whose firing tone alone reads +9.6, for it cancels in the unblown engine. The tail's tone 13 to 20 down: right but for that same tone (-4.2); K-weighted less: right but for the six.

Sources of this section: ELAB/SINTEF https://nonoise.org/epa%20index/roll11/roll11doc3.pdf ; EPA 1976 https://nepis.epa.gov/Exe/ZyPURL.cgi?Dockey=9101ZYU1.TXT and 9101TT4R ; Edmunds https://www.edmunds.com/car-reviews/track-tests/track-tested-bmw-528i-six-vs-four.html , .../track-tested-bmw-328i-six-vs-four.html , .../track-tested-2010-bmw-328i-sedan.html ; forums: https://www.e90post.com/forums/showthread.php?t=55119 , https://f10.5post.com/forums/showthread.php?t=423590 , https://5series.net/forums/f10-discussion-33/f10-535i-track-times-103167/

## 13. The firing orders against the highs: the answer to L's band (1 Jan 2027, 01:55 to 01:57 UTC)
L (`l-turbo-level.md`) measured the tailpipes alone, the turbo four at 4000 rpm on the turbo window's tree: the turbo takes 10 to 12 dB from 63 to 250 Hz and ADDS 7 to 12 above 1 kHz.

| | 60 to 250 Hz | above 1 kHz |
|---|---|---|
| **real, the turbine alone** (section 2, read) | **5 to 13 dB:** 5 to 7.5 with the vanes open, 7 to 9 with the gate open, 11 to 13 with the vanes or the gate nearly shut | **MORE:** flat to some 500 Hz, then a peak of 20 to 35 near 1 kHz |
| **real, one pair with and without** (section 3, read; truck diesels) | **1 to 4, 2 in the firing's band** | **2 to 6.5 less** |
| ours, the turbine alone: the stack at 3000 / 4000 / 6000 rpm (section 6) | 12.8 / 14.8 / 12.6 | 5.5 to 16 from 1 to 4 kHz |
| ours, the turbine alone, VER-G's tree, 0.85 of the redline, by octaves (the takes of section 12, seven builds) | 10 to 20; the boxer's 125 and 63 Hz bands more, where its two collectors meet | 10 to 26 |
| ours, with and without, at the tail | 10 to 12 (L), 9 to 15 (section 6), 3 to 21 (section 12) | **7 to 12 MORE** (L; the boxer and the three 4 to 8 on VER-G's tree) |

- **L's figure and mine are one.** At 4000 on the stack the turbine takes 14.8 of the tone, the wave that reaches it is 2.3 over the unblown one, and 10.7 is missing where it leaves (section 6; an unblown pipe's own junction there takes some 1 to 2). L reads 11.6 at the tail.
- **The firing orders: no clean answer "3 to 8".** A real turbine alone takes 5 to 13. Ours on the window's tree stands at the top of that or up to 2 over, and some 4 to 6 over its middle. What is far outside is the WITH-AND-WITHOUT figure: 11 where the one real pair has 2.
  With a turbine at the middle of the real range, 2 missing would need a wave some 7 over the unblown at the turbine; ours is 2 over. **So about half of the missing band is before the turbine (the pipes, G) and half the turbine's (N4).** It rests on one truck's pair: a yardstick, not a target.
- **The highs: ours has the wrong sign, and it is not the turbine.** It takes the highs as it should, if without the real one's peak near 1 kHz. The noise is made AFTER it: on VER-G's tree the wave leaving the turbine from 1 to 8 kHz is 11 to 29 dB under the unblown engine's on all seven, and on the boxer and the three it is over it again at the tail.
  In the code that is the flow's noise at the junctions and the jet at the tail (READ, section 6; not split). Owner of those: G.
- **Is a turbo car that much quieter at the seat? No source says so,** and no real pair of cars found does (section 12). But the one pair with bands is a diesel's.

**Section 12's judgement on a make-up is corrected: L is right.** I offered one figure for the listener, to be fitted in the seat. It would want some +10 in the seat and +1 at the tailpipe on this build, for what is lost is a band. I no longer offer it: the mend belongs in the pipes, the turbine and the noise after it.

## 14. The hiss after the turbine: the laws are right, the pipe is too narrow (asked by the lead, 1 Jan 2027, 02:42 to 02:47 UTC)
**For G's card (A). The exponents and the level of our flow noise both stand inside the sources. What is wrong is the gas's speed: 184 to 218 m/s in a 50 mm tail, for the derived bore does not know of the boost. G said so first (`g-turbo-hiss.md`, 31 Dec, sections 3 and 4) and left the test undone; here it is done, and G's reading holds.**

### The law of a real exhaust's flow noise
Sound power against the gas's speed U, the pipe the same:

| source | law | twice the flow | how known |
|---|---|---|---|
| Nelson and Morfey, J. Sound Vib. 79 (1981) 263, as AIVC's CR02 review gives it | **in a duct: 40 log U under the duct's cut-off, 60 log U over it** | +12; +18 dB | the review read, the paper not |
| **Green and Smith,** heavy vehicles' exhausts; the law in Ricardo's WAVE, as Novak's thesis gives it (eq. 2.4, 4.9, fig. 2.4) | **45 log U + 20 log D** - 17.5 log T + 10 log p + an efficiency of 66 to 83 dB by the chamber's length | **+13.5 dB** | the thesis read, the paper not |
| a teaching page (nvhlab.com), no source named | 4.5th power, measured slopes 4.21 to 5.48; flow noise over the orders from some 500 Hz; usual tail speeds 100 to 150 m/s, "a poorly designed turbo installation can exceed 200" | +13.5 | read; weak |
| Gordon (Bolt Beranek and Newman), NASA N69-002231, 1969 | a plain pipe's end: 8th power at high speed, tending to the 6th as it falls; an obstructed pipe: 6th | +18 to 24 | extract |
| Kunz and Garcia, SAE 950546 | the Mach number orders the overall level best | | extract |

- **So Lighthill's eighth power is not the exhaust's law.** At a tail's Mach 0.2 to 0.4, with a silencer and joints before it, the sources stand at the 4th to the 6th, 4.5 for a whole exhaust.
- **Ours:** the joints' noise goes as the 4th power, the tail's jet as the 6th (READ, `network.fm`). Together, MEASURED by taking both out: the 4.7th from 105 to 184 m/s, the 3.6th from 147 to 218, where the jet is held at its cap. In range.
- **Its level too:** the flow's noise over 1 kHz is 97.6 dB of sound power at 184 m/s and 86.2 at 105. Green and Smith give 92 to 109 and 81 to 98 (900 K taken by me; WORKED OUT). Ours is a third of the way up.
- **For a given mass of gas a wider pipe pays twice:** 45 log U + 20 log D is -70 log D: 50 to 65 mm is -8 dB.

### What the pairs say of the tail's highs
- **The one pair (section 3) is 2 to 6.5 dB quieter over 1 kHz with the turbo.** The same book says why an unblown engine has highs at all: the gas at the exhaust valve "may be the dominant source of high frequency" noise. A turbine stands between that and the tail. The pair's pipes and gas speeds are not stated.
- **Ours does the same once its flow noise is out.** No measured pair was found that gives the tail's broadband level against the flow.

MEASURED on N4's stack (`sim` 5cba88a8), the turbo four floored, 1 s, one run a cell, turbo on against off; sound power over 1 kHz at the tail, dB:

| | 4000 rpm: on, off, **difference** | 6000 rpm: on, off, **difference** |
|---|---|---|
| as it is | 97.7, 89.8, **+7.9** | 100.1, 95.0, **+5.1** |
| the joints' flow noise and the tail's jet out | 81.2, 87.3, **-6.1** | 83.5, 88.9, **-5.4** |
| and the valves' hiss out too | 80.2, 78.9 | 82.7, 82.5 |

- L's +7 to +12 is met (+6.2 to +10.0 by octaves here). The unblown engine's highs are mostly its valves' hiss, and the turbine takes them as the real pair's does. **The wrong sign is the flow noise alone.**

### The pipe, tried
The same, with a bore stated in the file and nothing else changed (`exhaust.tailD`, or `mainD` and `tailD`):

| the turbo four | gas at the tail, 4000 / 6000, m/s | over 1 kHz, against the unblown at its own 50 mm | the firing band (125 Hz at 4000, 250 at 6000), the same |
|---|---|---|---|
| derived: 50 mm | 184 / 218 | +7.9 / +5.1 | -13.4 / -14.7 |
| the tail alone 65 mm | 113 / 134 | **+0.4 / -0.5** | **-7.4 / -9.0** |
| main pipe and tail 60 | 139 / 167 | +5.2 / +3.8 | -8.9 / -10.1 |
| main pipe and tail 65 | 123 / 149 | +3.2 / +2.7 | -7.1 / -8.1 |
| main pipe and tail 70 | 110 / 133 | +1.1 / +0.8 | -5.6 / -6.3 |

- **The bore mends the hiss and gives back some 6 dB of the lost firing band at once:** a wider mouth radiates the lows better. The torque moves by under 3 %.
- **But it is no special cure for a turbo's lows:** the unblown engine on the same wider pipe gains as much, and the turbo is then 13 to 16 under it again. The pipes' pressure before the turbine is still owed.
- **With the main pipe wide as well the hiss falls less** than with the tail alone. I have not traced why (the muffler's own cases are by bore).
- **What a real one has:** a forum gives a stock Golf GTI (Mk7, 2.0 turbo) 65 mm, others there some 60; not the maker's figure. That would put our 50 mm under it, and our speed over the usual 100 to 150.
- **Real cars' bores, listed since:** `n3-pipe-bores.md`. A catalogue's clamp gives the GTI 65 mm outside.
- **Where:** `kPipe`, `sim/engine.fm`: the layout's bores by the 0.45th power of the displacement, boost left out (G, READ). None of the 31 archetypes states a main or a tail bore, so all thirteen with a turbo have it.

**For G:** leave the two laws and their strengths alone. The lever is the derived bore's law, by the flow the engine is to pass. What a maker does by rule (a tail speed, a back pressure) I did not find.
**Not run:** other builds, a part pedal, idle (a wide pipe's own resonances move), the seat, an ear. **Not opened:** Gordon's report and Honda's paper (their hosts did not answer), the papers of Nelson and Morfey, Green and Smith, Kunz, and Desantes et al. (Acta Acustica 87 (2001) 46).
**The predictions (written first):** that with both makers out the sign turns: right (-6.1, -5.4 for "-5 to -15"); that the turbo's own highs are nearly all flow noise: right. The bore's: the highs 7 to 10 down: right for the tail alone at 4000 (7.5), 5.6 at 6000, and WRONG with the main pipe (4.8, 2.4). The firing band within 3 dB: WRONG, it rises by 6.

Sources: https://www.aivc.org/sites/default/files/members_area/medias/pdf/CR/CR02_Flow_generated_noise.pdf ; Novak's thesis (University of Windsor; on an intake's noise); https://nvhlab.com/learn/noise-sources/exhaust-orifice-noise ; https://ntrs.nasa.gov/api/citations/19690002231/downloads/19690002231.pdf ; https://saemobilus.sae.org/papers/simulation-measurement-hot-exhaust-gas-flow-noise-a-cold-air-flow-bench-950546 ; https://www.golfmk7.com/forums/index.php?threads/stock-exhaust-diameter.343878/
