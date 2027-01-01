# N3: how loud a real turbo's air is against its engine

1 Jan 2027, written 12:02 UTC. Asked by the lead, for G, L, VER-G and N4, on the owner's first complaint ("when I use a turbo, the engine sound is much quieter and overpowered by an air sound"). Nothing of ours was run or changed. READ: I opened the source. EXTRACT: a search quoted it, I did not open it. WORKED OUT: mine, from a source's figures. Our own levels are VER-G's (`ver-g.md` 78 and section on v2).

## 1. In short
- **What a turbine takes off the exhaust: some 6 dB** (READ: a US military manual's design figure, out of a survey of some 50 engines). The one pair of sister engines I found measured reads 4.5 dB(A) (`n3-turbine-loss.md`). G's form leaves us 6 to 12 LU short of the unblown engine, and 4 to 10 over N4's stack. **The right size on the stack, a little too much without it.**
- **The hiss under the bonnet: a real one runs 10 to 13 dB(A) UNDER the engine's own noise** at full load (WORKED OUT from the same manual). Ours stood over the engine on six of ten, and with v2 still on three, by up to 2. **So ours is too loud there, by some 10.**
- **The hiss from the seat: 11 under is on the right side, and at the loud edge.** My estimate is 20 or more under when the compressor runs clean. Near surge it can come up by 5 to 15.
- **The intake's ROAR is the thing that is wrong.** Ours stands level with the engine to 5 LU over it on the five small cars (with G's v2). Three sources say a turbo SILENCES the intake's pulsing. It should be well under the engine.
- So the owner's words describe a fault, not a real turbo car. What is left of it is the roar, more than the hiss.
- **NOT FOUND: a measured cabin spectrum that splits turbo air from engine, and any level for a blow-off.**

## 2. The best source: one manual, three sources of noise, a turbo term
"Power Plant Acoustics", TM 5-805-9 / UFC 3-450-02, tables 2-1 to 2-4, READ. Made from measured engines, diesel and gas; the casing's spread is 2.1 to 2.5 dB. Sound power at full load, hp rated:

| | overall, dB | dB(A) |
|---|---|---|
| exhaust, no silencer, no turbo | 119 + 10 log hp | 12 less |
| **the same, with a turbo** | **6 less** | |
| engine's casing | 93 + 10 log hp | 2 less |
| **turbo's air inlet** | 94 + 5 log hp | 3 less |

In octaves, a turbo engine of 220 hp, unweighted (WORKED OUT; an 8 foot exhaust):

| Hz | 63 | 125 | 250 | 500 | 1k | 2k | 4k | 8k | whole, dB(A) |
|---|---|---|---|---|---|---|---|---|---|
| exhaust, no silencer | 125 | 131 | 127 | 119 | 115 | 109 | 99 | 91 | 123 |
| casing | 102 | 109 | 109 | 108 | 110 | 109 | 103 | 96 | 115 |
| turbo's inlet | 95 | 93 | 93 | 94 | 97 | 98 | 97 | 89 | 103 |
| **inlet less casing** | -8 | -17 | -17 | -15 | -14 | -12 | -7 | -8 | **-12** |

- By size: -10 at 110 hp, -12 at 220, -13 at 400. So a small engine's turbo is the more audible.
- **The turbo is nearest the engine at 4 to 8 kHz, and even there 5 to 9 under.**
- A silencer of 20 to 30 dB(A) brings the tailpipe to 93 to 103. So outside the car, a turbo's OPEN inlet can equal a silenced tailpipe. A road car's sits behind a filter box and a long hose.
- Its limits: stationary engines, mostly larger and slower than a car's; no petrol; "turbine configuration and noise output can vary appreciably". For under about 450 hp it counts the inlet's noise within the casing's. My rows at 110 and 220 hp use its table, which does go down to 8 hp, all the same.

## 3. The turbine's share
| source | what it says |
|---|---|
| the manual | 6 dB, READ |
| Peat's model of a car's turbine | some 2 to 8 dB up to 500 Hz at 1000 to 1500 rpm; a model, "no way to confirm the accuracy", READ (off a picture) |
| Aachen, four turbos from small petrol to large diesel, measured | loss rises "considerably" with flow and pressure ratio; "a high damping potential"; READ, abstract only |
| `n3-turbine-loss.md`: a pair of 14 litre truck diesels, with and without | 4.5 dB(A), 2 in the firing band |
| the same page: a running turbine's own loss at the firing tone | 5 to 13 dB |

- **They agree: about 6 on the whole sound, within 3 to 10;** more on the firing tone alone, and more at full load than at part.

## 4. The intake's roar: a turbo silences it
| source | what it says |
|---|---|
| "Akustik aufgeladener Motoren", abstract, READ | "The typical sound of the intake ... is lost through the silencing effect of the intercooler and compressor"; makers then pipe it back to the cabin on purpose |
| Honda's review of its hybrid sports car | the turbocharger takes some 15 dB(A) off in the firing range as the car accelerates; EXTRACT |
| Ruppert, Aachen | "mostly leads to reduced orifice noise of both intake and exhaust"; EXTRACT |
| Priede, unblown engines (`n3-real-loudness.md`) | inlet and exhaust alike grow by 45 log of the speed; READ earlier |

- **So against the same engine unblown, the roar should fall by some 15 and the exhaust by some 6.** The roar should lose 9 more than the exhaust does.
- Ours on the five small ones, seat, full load, with G's v2: the air is 0 to 5 over the engine (the draft on N4's stack: 2 under to 5 over). **Judged on Honda's 15, that is the row to mend.**
- One thing to read before anyone mends: how far OUR compressor quiets the firing tone between the plenum and its inlet. If it is well under 15 dB, there is the fault. If it is 15, the fault is beyond it: the hose, the filter box or the path to the seat. I have not measured it.
- The exception is a car with a pipe made for it (the "symposer"). A stock GTI has one, so a strong intake note there is honest; but it is taken AHEAD of the throttle on purpose, and through the bulkhead.

## 5. The hiss: where it sits and when it is heard
- **Petrol: whoosh at 4 to 13 kHz. Diesel cars: 1 to 3 kHz.** Both EXTRACT, several papers.
- It is broad, and grows toward surge. In mild surge the inlet rises 10 to 20 dB and a sound-level meter outside 5 to 15, at 1 to 3 kHz (Ohio State and Ford, READ in a lecture's slides). Loudest at the boost's foot at full load, and on tip-in and tip-out.
- A bend close ahead of the wheel: up to 5.5 dB(A) more (EXTRACT).
- **To the seat (WORKED OUT, rough).** One bulkhead's loss, -40 dB at 1 kHz, -52 at 3, -57 at 6 (Inter-noise 2014, READ earlier), carried below 1 kHz by my guess of 8 dB an octave, on section 2's spectra: the inlet stands 14 to 17 dB(A) under the casing, its part over 1 kHz 22 to 25 under. The exhaust and the mounts only add to the engine's side.
- **So: clean running, 20 or more under and masked. Near surge, 5 to 15 under: heard.** A hiss that stays 11 under through a whole pull is too even, more than too loud.

## 6. In the cabin: whole levels
Car and Driver's figures, all EXTRACT through forums, dB(A):

| | idle | full throttle | 70 mph |
|---|---|---|---|
| Civic Si 2014, 2.4 unblown | 43 | 77 | 69 |
| Civic Si 2017, 1.5 turbo | 40 | **83** | 71 |
| Civic saloon | 38 | 78 | 71 |
| Porsche 911 Carrera S 2025, turbo | 48 | 88 | 74 |

- **A turbo car at full throttle is 7 to 14 over its own road noise, and need not be quieter than the unblown one:** the exhaust and the trim decide. One pair, two different cars: one reading.
- At part throttle on the road the tyres and wind, some 70, cover both engine and turbo.

## 7. Blow-off
- NOT FOUND: a level. The one study on a car (a 2.0 petrol, 2021) names the recirculating valve as the source of the noise at a lift, and surge as that at tip-in; no figures in what I could open.
- A stock car's valve vents back into the hose behind the filter box, so it should be a short, dull breath under the bonnet. A valve open to the air is an aftermarket part. That is JUDGEMENT.

## 8. What I would hold ours to
| at full load, past the boost's foot | real | ours (VER-G) |
|---|---|---|
| exhaust, against unblown | 6 less (3 to 10) | 6 to 12 less; on the stack 4 to 10 |
| the roar, against unblown | some 15 less | not split out |
| **the roar against the engine, seat** | well under | **level to 5 OVER on five small cars** |
| hiss against the engine, bonnet | 10 to 13 under; near surge up to level | over on three, by up to 2 |
| hiss against the engine, seat | 20 or more under; near surge 5 to 15 | 11 or more under |

The seat's figures are my weakest; the turbine's 6 and the bonnet's 10 to 13 the strongest.

## 9. Where I stand at the pause (12:03 UTC, 1 Jan)
- **Done:** this page, and `n3-brick-loss.md` section 5. Both sent to those who asked.
- **Running:** nothing; no reminder or watcher of mine is set.
- **Next, only if the lead says so:** read how many dB our compressor takes off the firing tone between the plenum and its own inlet, on the five small cars (section 4). Not begun.
- **Owed to others:** nothing now due. Waiting on others' files: the seat rows with L's file and G's exhaust file together over N4's stack, once both are filed.
- **Still not found:** the GTI's two bricks' sizes; a cabin spectrum splitting turbo air from engine; a blow-off's level.
