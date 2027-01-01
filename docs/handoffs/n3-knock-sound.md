# N3: what a real knock sounds like, and how loud (for S1's card "a knock is silent unless the charge lit before its spark")

1 Jan 2027, written 11:49 UTC. Asked by the lead (11:45). Papers and patents read; levels marked WORKED OUT are mine. No run of ours, no mend.

## 1. In short
- **Our ring's pitch and length are right for a car's bore. Its level is not checked by anything, and it does not follow the bore.**
- **Pitch: 6.5 kHz for an 86 mm bore, as one over the bore; length: it falls to a third in some 1.3 ms.** Ours: 6.2 kHz and 1.5 ms.
- **Level, by pressure: a heavy knock (1.7 bar of swing either way) makes that one cycle's combustion noise 17 dB louder than a cycle without.** A mild one, a few dB.
- **In the cabin a light knock is NOT heard, and a hard one barely.** A car's bulkhead holds back 57 dB at 6 kHz (MEASURED on a car). So a hard knock reaches the seat at some 35 dB for a thousandth of a second.
- **Makers set it so on purpose:** knock is allowed "but it is not permitted to become loud enough to be heard by the vehicle occupant" (GM, 1976; Ford said the same in 1998).
- **So when the ring is let out: plainly heard by someone at the open bonnet when it is heavy, faintly in the seat, and nothing at all in the seat for light ones.** VER-G's finding that light ones are not heard is how the real car is.

## 2. The pitch
First modes of a round chamber: f = a c / (pi x bore), a = 1.84, 3.05, 3.83 (Sandia, SAE 2014-01-1272, table 3, READ). c some 950 m/s in the burned gas (JUDGEMENT; it falls as the gas cools).

| bore, mm | 67 | 81 | 86 | 96 | 108 | 137 |
|---|---|---|---|---|---|---|
| first, kHz | 8.3 | 6.9 | **6.5** | 5.8 | 5.2 | 4.1 |
| second | 13.8 | 11.4 | 10.7 | 9.6 | 8.6 | 6.7 |
| third | 17.3 | 14.3 | 13.5 | 12.1 | 10.7 | 8.5 |

- MEASURED by others: 6 kHz both in the cylinder and at a microphone (MIT, SAE 2007-01-0007, EXTRACT); 7.9 falling to 7.4 kHz WITHIN one knock (Saab's 1.6, READ). Ford listens from 4 to 10 kHz, for "very little spark knock energy" lies outside (US 6012426, READ).
- **Ours: 6200 and 9600 Hz for every engine** (`sound/extras.fm:92`). Right for 90 to 96 mm. A motorbike's should stand near 8 to 9, a big V8's near 5.

## 3. How long it rings
- Sandia's figure 4 (OSTI 2517930, 86 mm, 1400 rpm; my reading by eye): 150 kPa at its start, 50 after 11 degrees, 25 after 20, 10 after 30 to 40. **So a third in 1.3 ms, a tenth in 3, gone in 5.** It starts at once, and slows as it dies.
- **Ours: 1.5 and 0.8 ms to a third** (from its two filters' figures). Right.

## 4. How loud
**At the engine.** Sandia, 500 cycles in a row at the knock limit, gasoline, 1400 rpm; noise worked from the cylinder's pressure by a generic engine's damping, A-weighted, READ:

| | dB(A) |
|---|---|
| a cycle that does not knock | 65.7 |
| the mean of the 500 | 72.4 |
| **the hardest knock, 1.69 bar** | **82.3** |
| the spread of single cycles | 64 to 84 |

- It is the unevenness that is heard: "intermittent loud noise, which is typically considered more bothersome than constant-level noise".
- **The same damping, used for the ring alone** (some 107 dB at 6 to 6.5 kHz, read by eye, 2 dB). In the burst, 1 m from the engine, WORKED OUT:

| swing either way, bar | 0.25 | 0.5 | 1 | 1.7 | 5 |
|---|---|---|---|---|---|
| **dB in the burst** | 72 | 78 | **84** | 89 | 98 |
| | no knock by most rules | light | **MIT's onset of AUDIBLE knock: 2 bar peak to peak** | the hardest at the limit | heavy, harmful |

**MIT's point, the one measured threshold found:** many cycles light by themselves before anybody hears it; knock is HEARD once cycles pass some 2 bar peak to peak at 6 kHz (EXTRACT; a test cell, a microphone by the engine).

**In the cabin.**
- **The bulkhead: -57 dB at 6 kHz, -52 at 3, -40 at 1** (an electric car, MEASURED by others, Inter-noise 2014 paper 110, figure 9; single places -51 to -65). A modern petrol car should be alike (JUDGEMENT).
- So at the seat, WORKED OUT, taking the bay some 4 dB over 1 m: MIT's threshold knock 31 dB in its burst, the hardest 36, a 5 bar one 45. An ear's own limit there is some 15 dB for a long tone, and some 15 to 20 more for a click of a millisecond or two (JUDGEMENT). **So the threshold knock is at the edge of hearing in a silent cabin,** and under full pedal, tyres or wind it is gone. That fits GM's "barely discernible to the trained ear of a person riding within the vehicle".
- **Does a driver of a car with knock control ever hear it?** Seldom: the makers' rule above says it is calibrated under hearing. By patents, not by a survey; I found none. When heard: windows down beside a wall, a hard pull at low speed, bad fuel, a dead sensor, an older car.

## 5. Against ours
| | real | ours (VER-G, `ver-g.md` section 80) |
|---|---|---|
| light knock, seat | not heard | not heard: nothing today; 86 LU under the whole with the ring let out |
| hard knock, seat | at the edge of hearing, some 30 dB or more under a pulling engine | full strength, V12: 51 under, in a band otherwise empty |
| hard knock, over the open bonnet | plainly heard; the cycle 17 dB over a clean one | "some 15 dB over the block's own ring" (the file's own note); not read at full pedal |

- **For S1: letting the ring out is right, and its pitch and length can stay.** To settle by a run: with a full-pedal knock, the bay's single cycle should stand some 10 to 17 dB over a clean one in the COMBUSTION's own sound, and the seat's should hardly move.
- **Loudness by size:** the sound goes as the pressure's swing, so twice the swing is 6 dB. Ours goes by the share of charge that lit, which is fair: that share burning at once in a 0.5 litre cylinder at full load is worth some 0.8 bar a hundredth (WORKED OUT, an upper limit for the swing). **So a share of 0.02 to 0.03 is about MIT's audible threshold at the engine.**
- **The pitch by the bore** would be a small line; it matters for the bikes and the big V8s.

## 6. What I did not get
MIT's thesis and the review "Knock: a century of research" refused me; Hyundai's study of knock by ear is behind a wall (EXTRACT only: 6 to 8 kHz). No measured cabin level of a knock was found anywhere.
