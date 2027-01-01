# The steepening at a high mean: a true-height wave carried, and what it carries kept (G, before `g-pipe-mean`)

Ruled by the lead at 12:15Z and 12:16Z: this file comes before `g-pipe-mean`, and the turbo window waits for both. Readers: N3 and VER-S.

The conditions as ruled:
1. A known pulse through a long pipe at 100, 250 and 400 kPa: its mass and its energy out against in. The case is red on today's clamps at 400. It is held against a SOURCE for a finite wave's steepening and a weak shock's decay, read and named.
2. Where today's law does not bind, the same to the bit. Say for which builds today's floor binds at all. If it binds on unblown engines, the new law is switched as the mean is, so that an unblown engine and model 0 stay to the bit. The census proves it.
3. The brake's case (`diesel.brakes`) green, unloosened.
4. First, the count below.

## 0. The count on `first.json` floored (12:20Z; MEASURED, scratch; the prediction was written before it, at 12:19Z)

**How it was measured:**
- Probe `[.gclamp]` in scratch tree wtTW: the whole mend of `g-pipe-mean`, plus four scratch counters in `Duct::write` (x over +1, x under -0.6, the floor binding, the writes).
- The base is a copy of 1d41b0ad's `sim/` with the same four counters, run by `TEE_CORE_SIM`.
- `first.json` was floored at 3000 and 6000, settled 8 s, then one second counted: 96,256 writes per duct.
- The raw output is in `probes/g-clamp-first-mend.txt` and `probes/g-clamp-first-1d41b0ad.txt`.

The floor is the share of writes where the floor `df >= dPrevF - 0.5` binds, meaning a shock's front. Six ducts steepen on this build: the four primaries d[0..3], the collector d[32] and the downpipe d[48].

| duct | 1d41b0ad, 3000 | the mend, 3000 | 1d41b0ad, 6000 | the mend, 6000 |
|---|---|---|---|---|
| primaries d[0..3], floor | 3.3 to 4.6 % | 10.0 to 13.5 % | 2.8 to 3.6 % | 15.9 to 18.9 % |
| primaries, x at +1 | 0 | 0 | 0 | at most 0.01 % |
| primaries, x at -0.6 | 0 | 0 | 0 | 0 |
| collector d[32], floor | 2.4 % | 8.0 % | 1.3 % | 10.2 % |
| downpipe d[48], floor | 0.3 % | 1.4 % | 0.5 % | 5.3 % |

On the other ducts x never reaches either clamp.

**Against the prediction:**
- Held: 1d41b0ad's clamps never bind and its floor stays under 10 %.
- Held: more binds at 6000 than at 3000.
- Missed: I predicted the +1 clamp on every primary at 1 to 10 %. It all but never binds.
- Missed: I predicted the floor at 20 % or more. It is 10 to 19 %.
- Missed: I predicted nothing binding downstream. The downpipe's floor binds 1.4 and 5.3 %.

**What it means for the four's figures.** They were not made on a clipped x. They were made on a wave whose shock floor binds 3 to 5 times as often as today's. Whether that floor keeps the wave's mass and energy is this file's case (1). Until the case says so, the four's figures (the turbine's loss 12.9 and 7.7; 9.0 and 7.0 on the stack; the torque 320) are **provisional**. `g-pipe-mean.md` now says so at its head.

**What it says about the law.** The brake's collapse (x at +1 7,184 times and at -0.6 4,497 times in 2 s, the floor 80 %) is the brake's own, at the turbine's closed vanes. On the floored four, x stays inside its fit. The floor is the part of today's law the floored four leans on.

**A note for condition (2).** Today's floor binds on 1d41b0ad too, 3 to 5 % on this blown build. Which unblown builds it binds on is the census still to run.

## 1. The source (12:24Z; READ)

The source is G. B. Whitham, *Linear and Nonlinear Waves* (Wiley, 1974), read in its own text:
- **Section 2.8, shock fitting.** A multivalued part of the profile must be replaced by a discontinuity that "cuts off lobes of equal area" (Fig. 2.8). Both curves satisfy conservation, so the integral under each is the same.
- **(2.45)–(2.47)** give the shock analytically.
- **A single hump** decays to the triangular wave (2.50)–(2.52). Its shock strength falls like t^-1/2, and only the hump's area A survives.
- **Section 6.11, weak shocks in simple waves, (6.111)–(6.114).** For weak or moderate shocks, keep the simple wave, c + u = a0 + (gamma+1)/2 u, and fit shocks moving at the mean of the characteristic speeds on the two sides. This is true to first order in the shock strength.
- **The entropy jump is third order** (the table after (6.107)): a shock dissipates energy while the wave's integral is kept.

From the same simple wave, at gamma 1.4 the exact characteristic speed over a0 is 6 (1 + pi)^(1/7) - 5, with pi the pressure over the pipe's mean, absolute. Today's law, 1 + x - 0.437 x² with x = 0.87 pi, is its fit.

## 2. The case, first form (12:29Z; MEASURED, scratch; the prediction was written at 12:23Z, before it was built)

**The case.** `tests/sim/exhaust/SteepHighTest.cpp`, `[exhaust][steep-high]`, with `XTest::steepRun` in the harness. A copy is in `probes/g-SteepHighTest.cpp.txt` and the output in `probes/g-steep-case-mend.txt`.
- One duct 2 m long, 40 mm bore, gas at 900 K, its wall and loss off.
- It stands at 100, 250 and 400 kPa absolute, the forward wave's mean preset there.
- A half-sine of 2 ms is written in, its peak pi times P.
- The equal-area solution is worked inside the case. Each point runs on the exact c + u. Where the arrivals fold, the jump is placed where its loop takes no mass, which is (2.45) at one station. The reference's mass is 1.0000 in every row.
- The bounds were stated before the first run: mass within 1 %, energy within 3 % of the equal-area solution's.

| pi | mass out/in | energy out/in | the equal-area's energy | out over it | floor binds (of 2379 writes) |
|---|---|---|---|---|---|
| +0.1 | 1.0068 | 1.0072 | 1.0000 (no shock) | 1.007 | 0 |
| +0.3 | **0.895** | 0.831 | 0.999 | **0.831** | 113 |
| +0.8 | **0.728** | 0.610 | 0.951 | **0.642** | 152 |
| +1.5 | **0.655** | 0.549 | 0.908 | **0.605** | 166 |
| -0.5 | **2.563** | 2.509 | 0.717 | **3.50** | 693 |

- Every row is the same at 100, 250 and 400 kPa to the printed digit.
- The mend and 1d41b0ad's sim give the same output, because the steepening does not read z.
- The case is red at every mean for every pi from +0.3, and for the rarefaction. It is **not red at 400 alone**: the law is in pi, and the mean only sets which pi a pulse has. A blowdown of fixed mass makes the same wave in Pa at any mean (`g-pipe-mean` case 1), so at a higher mean it is a smaller pi.

**The cause** (a replica of `Duct::write` and `read` in Python, `probes/g-steepsim.py.txt`, run on the case's own trace at pi +0.3):
- The replica gives a mass of 0.874 with the floor, against the duct's 0.895.
- Without the floor (a reader between arrivals, which must be monotone) it gives 0.988.
- **The floor is not conservative.** "No arrival sooner than half a sample after the one before" holds the peak back on a rising front (12 samples here). Past the peak it goes on pulling each delay down half a sample a sample, until it meets the rising natural delays. The high samples just behind the peak are packed at half-sample spacing, so their mass and energy are lost.
- On a rarefaction the same floor stretches the trough's return, so its mass is gained (2.56 times).
- The clamps are not what breaks: at +0.3 and +0.8, x stays inside them.

**For the engine.** Wherever the floor binds, mass and energy are lost from the wave, at any mean:
- the floored four: 3–5 % of samples on 1d41b0ad, 10–19 % on the mend (section 0);
- the brake: 80 %.

This fits the lead's word that "the line stops passing the pulse's energy to the turbine". The four's figures stay provisional (section 0).

## 3. The law this points to (12:29Z; reasoned, NOTHING BUILT)

At one station, the equal-area rule is a self-intersection.
- Let A_j be sample j's arrival and R_j = ∫ p dA along the samples, the mass arrived along the curve. R_j = Q_j + G(p_j), with Q the mass written and G(p) = ∫ p D'(p) dp, so it is local and known when the sample is written.
- Lobes of equal area in (A, p) are the same thing as the curve (A, R) crossing itself.
- The entropy solution's mass arrived by t, M(t), is that curve with its loop cut out. The wave read is M(t) - M(t-1).
- This keeps the mass by construction, and it dissipates what the shock dissipates.

**Same to the bit (condition 2).** Where every arrival is at least half a sample after the one before, today's floor never binds. There the reader stays exactly today's, between the last two arrivals. Only where a write would bind the floor does the new handling take over.

**Open:**
- whether this is implementable at the duct's cost;
- the census of where today's floor binds on unblown engines, which answers whether the switch must follow the mean as `g-pipe-mean`'s does.

## 4. The census, the key, and sim/ref (13:55 to 14:05Z)

- **The census** (prediction 13:55, read 13:59 and 14:05, in `g-predictions-24dec.md`; `probes/g-floor-census-1d41b0ad.txt`): the floor binds in 69 of the 70 unblown or model-0 builds at full throttle at both speeds. The 70th (`x036-random103`) never fires. Model 0's headers bind 17 % and 31 % of their writes in the middle, its main pipe 45 % and 59 %, the builder's ducts 16 % and 30 %. Three of my four predictions missed.
- **The key, ruled by the lead (14:00Z):** the new law is on only where the exhaust is the builder's and a turbine is fitted. That is the same switch as `g-pipe-mean`'s mean (`slots.fm`'s `shape()`, its `turbo`). It is off for every unblown engine, for a blower without a turbine, and for the reference's exhaust, which stay to the bit.
- **What the hold keeps wrong, on every engine where it is off:** where the floor binds it loses mass and energy, 0.895 to 0.655 of a pulse's mass and 0.64 to 0.83 of its energy by the case, and 2.56 of the mass on a rarefaction.
- **sim/ref has the same floor** (by reading, `sim/ref/pipes.fm:476`, its comment at 91 to 93). It is the original's, so changing it outside the turbo key is the owner's to choose.

## 5. The law, in scratch (14:06 to 14:23Z; NOT FILED; `probes/g-steep-law-duct.diff.txt`)

**What it is:**
- No floor: each sample arrives on its own characteristic at the exact simple wave's c + u, a0 (6 (1 + pi)^(1/7) - 5), pi the wave over P (x / 0.87, clamped -0.69 to 4).
- The curve (A, R), R the integral of p dA along it (trapezoids, kept in double), is cut where it crosses itself: the equal-area rule. Its loop is taken out and the reader reads the kept curve between its last two arrivals.
- Under the key the wave's mean is tracked at 0.5 Hz, not 5. At 5 Hz a pulse moves its own mean, and its mass goes 1.007 at pi 0.1 and 1.072 at 1.5.
- Its first form was a Python prototype (`probes/g-steep-law-proto.py.txt`).
- **I wrote no prediction before the duct's first run.** The prototype's figures stood for one and are not a written prediction. The duct with its mean held matched the prototype to the digit: 0.9990, 0.9975, 0.9981, 0.9992.

**The case (`SteepHighTest`, its bounds unchanged, stated before its first run): GREEN, 125 of 125 assertions.** The same at 100, 250 and 400 kPa:

| pi | mass out/in | energy over the equal-area's | fallbacks |
|---|---|---|---|
| +0.1 | 1.0007 | 1.0007 | 0 |
| +0.3 | 1.0009 | 1.0014 | 0 |
| +0.8 | 1.0027 | 1.0027 | 0 |
| +1.5 | 1.0067 | 1.0073 | 0 |
| -0.5 | 0.9994 | 0.9993 | 0 |

The old law (`G_LAW=1`) reads as it did: 0.8952 at +0.3.

**To the bit where the switch is off: HELD.** Item 15's null (`[.simhash]`: every shipped build, 3 s from its start, both channels and the speed hashed), simbase (1d41b0ad's sim plus counters) against the scratch tree, which also carries the pipe-mean mend (`probes/g-steep-law-simhash.txt`):
- 142 of 166 are the same to the bit.
- The 24 that move all have a turbo on the builder's exhaust.
- Four of them name exhaust model 0 (x004, x021, x036, turbo-six-boost). Their boost model 1 implies the builder (`exhaust.fm:14`, `implied`), so the key is on for them as ruled.
- Every unblown build and every build on the reference's exhaust is the same to the bit.

**The brake (`diesel.brakes`, unloosened): STILL RED.** The variable-vane brake on High at 2000 rpm, matched wheel:

| | manifold (case: 250 or more) | settled power (case: over 330) |
|---|---|---|
| 1d41b0ad | 270 kPa | 365 kW |
| the pipe-mean mend, today's floor | 130 | 196 |
| the mend and the law | 179 | 266 |

- With the law the small wheel's shaft reaches 0.982 of its limit (the case wants over 0.985), and the brake keeps all six cylinders.
- `[.gbrake]`, the brake's first 2 s over the six primaries: 54,513 cuts and 8,923 fallbacks.
- 8,911 of the fallbacks are "none found": the pending path runs past the last kept arrival without crossing the kept curve. Only its forward segments are searched, and the fallback drops the pending samples' mass.
- With the 5 Hz mean the brake is about the same (shaft 0.72 at 12 s, against 0.70). So the tracker is not the cause.
- **My reading, not shown:** with the release pulses' ringing the pending path folds more than once, and the crossing falls on a backward segment, which the search does not test.

### 5b. The "none found" fallbacks, found and mended; the brake WORSE (14:28Z)

- **The cause, by a replay** (`probes/g-steep-law-replay.py.txt`). The stream was written to the first primary until its first "none found", 0.2 s after the key came on, while it was firing, not braking.
- Inside a segment I interpolated R linearly, which takes p as the segment's average. A short fold (here a single sample run back by 0.11) overlaps only the end of a long forward segment, and there the average's error, about 50, is larger than the loop. So the sign change is lost.
- With p linear in A, R is quadratic within a segment. With R exact the replay finds the crossing: 34 cuts and no fallback, where the linear R gave 33 cuts and 1.
- **Mended in scratch:** `rSeg`, R exact within a segment; the crossing halved to (24 steps); the crossing point's R exact.
- **The case:** unchanged to the digit, GREEN.
- **The brake's first 2 s:** 62,768 cuts, 638 fallbacks (607 "none found", 31 pending too long), where it was 8,923.
- **The brake: WORSE.** `diesel.brakes` matched wheel 137 kPa / 209 kW, where the linear R gave 179 / 266. The small wheel settles at 223 kW and 147 kPa.
- `[.gbrake]`: shaft 0.637 at 1 s, 0.574 at 2, 0.626 at 6, 0.388 at 12; `pTurb` 50 kPa over at 12 s.
- **So the fallbacks were not what broke the brake.** If anything their floor-like fronts held it up.
- The cut law itself passes the case: single pulses keep their mass, and their energy is the equal-area solution's.
- On the brake's primaries the floor would bind on 17 % of the writes, and a cut comes every 18 writes. Each cut takes out a lobe's energy, which is the shock's dissipation.
- The steepening off altogether holds the brake (8b of `g-pipe-mean.md`: shaft 0.886 at 12 s).
- **My reading, not shown:** the cuts on the release pulses' sample-scale ringing take out more energy than a real pipe's shocks would. The case's smooth half-sine has no ringing and does not test that.
- The next reading is the energy the six primaries carry to the collector, in against out, with and without the cut, over the brake's first second.

### 5c and 5d (14:29 to 14:38Z; their predictions and reads in `g-predictions-24dec.md`)

- **x036:** my line that it is "held off" is withdrawn. Its boost model 1 implies the builder, so the key is on for it.
- **5c, the primaries' energy in the brake.** It is measured as the variance of the wave written against the wave read, over a common window.
  - The law: fired 0.994; the brake's first second 0.966.
  - The floor: fired 0.963; the brake's first second 1.218 (it gains).
  - So the law's cuts take only 3.4 % in the brake. The brake's fault under the mend is not energy lost in the primaries' lines.
  - Both steepening laws collapse the brake, and the linear line holds it. **My guess, not shown:** the timing (a release pulse's high part arrives early).
- **5d, the fallbacks' mass as a debt: FAILED, not kept.**
  - The debt is 2.76 % of the primaries' |mass| written.
  - Paying it out keeps the truck from starting.
  - The scratch law is back at 5b.
- **The remaining fallbacks are "inverted" loops:** a fold on a long expansion segment, which the straight line between two samples misrepresents.
- **So the law as built does not keep mass in an engine,** and by the lead's rule it is not filed. 437 fallbacks in 2 s on six primaries, 0.04 % of the writes, each carry a large share of a pulse.

## 6. Next

1. The lead's ruling on the form:
   - (i) the curve between samples resolved: each segment split where its pressure range calls for it, as the case's reference does with 64 points a sample, at a cost;
   - (ii) a conservative finite-volume line for the forward wave's transport, conservative by construction, at a cost of cells per pipe per sample;
   - (iii) the timing guess for the brake first, since 5c says the energy is not what is lost.
2. Then `g-pipe-mean` over it, and the derived pipes' law.
3. For the owner, the floor where it stays (unblown, model 0, sim/ref's own): what the law would do to the Default's and the V8's sound, as a figure, measured in scratch and never filed. Only once the law is whole.
