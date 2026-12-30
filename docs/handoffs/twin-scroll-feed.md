# The twin-scroll turbines' second scroll is never fed (N2, with G's half)

Started 23 Dec 22:39 UTC. Owner of the boost model's mend: N2. Owner of the exhaust builder: G. Trace only: no mend lands
until the owner has heard the table in part 3 (the lead's ruling, 23 Dec 22:25).

**AT THE HEAD, BESIDE THE MATCHING (the lead's 00:25, three hands): the shipped 2.0 common-rail diesel, floored at
2014 rpm in a person's hands by default, surges about 65 kPa about once a second (1.09 s on the application's path,
VER: 56 up-crossings in 60 s) for as long as it is held, on most draws.**
- The application starts every build warm: app/Engine.cpp:237 (`so.warm = !o.cold`) and
  shell/player/SimAdapter.cpp:114-115 set LoadOptions::initial.
- VER on tee-render, no settles pressed: 4 of 5 copies cycle for the whole 300 s. From cold, all cycle for the first
  20 to 60 s, then hold steady to 900 s. After a hot key off and on, 3 of 4 cycle again.
- The predictor starts and holds warm (Predict.cpp:183-191). tee-render, tee-validate, tee-dyno (Dyno.cpp:222) and the
  bake's loads (Bake.cpp:819) hold only, and land either way. My probe's steady reading came from its settles pressed
  at 3 and 5 s.
- **First read:**
  - the two starts side by side from the first second: the vanes, the shaft, the turbine's inlet temperature, and
    the compressor's point against its line;
  - then whether the vanes' loop keeps a compressor off its surge line (a real controller limits the vanes' closing
    by flow), with a source.
- An aside of VER's, not mine: engine.coolant reads 372.5 K by 20 s after a cold start at full load, while the oil
  takes some ten minutes.

**STANDING STATE, 24 Dec 08:32 UTC (one line each; read this first)**
- **The series to read, on d843aef9, in order:**
  1. n2-stage-law 3401599e, sha 010529dc (VER-G GO);
  2. n2-scroll-feed da0df28f, a5d419af;
  3. n2-stage-split-case 1efab77e, 6b9be387;
  4. n2-scroll-feed-ui d6494d3b, 701b7a6d (patch-id cda6f536e480, the same as 9f8433c6; VER-E's GO carries);
  5. n2-scroll-feed-apply fac7ef8f, b3d36e13.
  Worktree: scratchpad feed2wt; its sim is the scratchpad's sp/simB5M plus patch 5. Tier 1044/1047; the reds are
  warn :239 (content), bakes, cases :891 and :636/:637 (C's coin).
- **VER-G on the series (09:46): GO** (the ui patch is VER-E's). A twin scroll fed by one collector runs as one scroll
  to every digit, held and dragged, over ten layouts; each of the three new cases fails under its break. Its tier reads
  1050 of 1053 with the same three reds. LOWs that pass every case:
  - `if (scr[t] < 1)` alone: on a divided manifold, a twin scroll asked down to one would keep two. The key holds it;
    no case does;
  - the volume left at half;
  - `ratioK[1]` left behind.
- **What turns each of the series' reds green at the landing** (the lead's 09:47; each has its patch named):
  - `calibration.boost.warn` (GateTest.cpp:239, the turbo four's 256): **the content patch.** The four goes to one
    scroll, as both forms in §3l do. The same patch carries the "no shipped build warns" case and the eight
    `content/builds/parts` files that say "Twin scroll".
  - `host.sim.bakes` (EngineTest.cpp:1422, knockLimitCurrent on the turbo builds): **the bake** on the landed model
    and content (P's), whose keys the case reads.
  - `host.sim.cases` :891 (first.json at 1503 rpm against 224.7): **restated on the mended model by a measure, not by
    taking the new number.** It is N1's two holds (20 s and 40 s within 2 % of their mean) run again on the landed
    model, content and bake, and the figure set to their mean with the run named. That goes in the content patch,
    since it is first.json's own figure.
  - `host.sim.cases` :636/:637 (the top's boost hunting): **C's `c-hunt-census`**, which lands earlier and narrows the
    coin. If it is still red after that, it is read on the series before the window is called.
- **Where the stack lands (the lead's 09:47):** the simulator window after "the tables' faults" at the earliest,
  together with the content (after the owner's word on the principle and (c) on the zc mend) and its bake.
- **Superseded:** 9b7e0461 and 3e77f732 (the per-scroll fault); 903f29a4 and 53cd65ab (the feed on 69d3ff74).
  §3d's and §3f's tables were on today's law; §3k's "the V8s lose top torque" and GateTest:81's red were the fault (§3m).
- **Standing figures:**
  - §3j's split (§3m: stage-alone within 1.8 kPa);
  - §3l's default table: M75 209/230/269/389, A40E 245/373/372/344, at 1500/1750/2000/3000. The tops may be about
    0.2 % off before patch 5;
  - §3n P's column;
  - §3p the other three and the kei;
  - §3q A40E's sound, +1.2 / +1.1 dB, the pull ×2.1 brighter. The WAVs were sent to the owner in N2's session.
- **Open LOWs:**
  - the residual in halves (a line, no case);
  - the compound's first turbine (no build, no case);
  - the vanes' k (said, not mended: it goes with the diesels' floor);
  - the volume left at half (a line).
- **The order (the lead's 08:31):**
  - (a) the diesels' idle floor: vaneMin to the sourced back pressure (the pickup 0.45-0.60, the 2.0 0.45, the tractor
    0.60-0.75), with the vanes' k; rows into the owner's table, with what it moves (fuelling, the bake's idle rows,
    the 18 Hz: 5 of 20 starts, 7 of 8 revs);
  - (b) the zc mend (machine.fm:781, the housing's give that doubles at 48 kHz) as its own patch, with N3's case (the
    map at 96 and 48 kHz within 0.5 %) and one turbo below target at both rates. **M's outside check** (m-rate-strikes.md,
    Economy's torque): unboosted builds read within about 1 % between the rates, with no pattern. The far rows are all
    boost below target or hunting:
    - the three-cylinder turbo at 1000 rpm +7.6 % (0.9 against 6.7 kPa);
    - the pickup diesel at 2774 rpm +3.1 % (hunting);
    - the 2.0 diesel at 1392 rpm −1.5 % (hunting).
    Prediction for (b), before it is written: the three-cylinder's boost at 1000 rpm the same at both rates within a
    kPa, and its torque within the unboosted builds' 1 %. M's nightly case then takes the boosted rows in with their own
    bound;
  - (c) the four's and the six's match re-read (predicted: the low end slightly down; A/R 0.38-0.40). The owner's
    table is final only after (c);
  - with (b), or right after it, one "nothing in the boost model is per sample" patch: **the anti-lag bang** (M,
    m-rate-strikes.md). It is rate-dependent three ways: the one-sample kick (sound.fm:196), the chance per sample
    (machine.fm about :1026), and `alLeft` counted as 48 samples. So at 48 kHz it fires half as often, lasts twice as
    long and hits twice as hard. The mend is M's idea (osc.fm's strikeGain; M's 2b59e31c): the chance per second, the
    length in seconds, the kick by the rate, with 96 kHz unchanged to the bit. Its case runs at both rates;
  - after (a), before or with (b), a page section and no patch: **the dual's bog** (D, d-x072-car.md, "Measured (24
    Dec)").
    - On turbo-v8-dual's pull, boost+car is on its limiter from 5.5 s.
    - Adding fuel.model, wallHeat or intake.model leaves it at 180 to 326 rad/s through 6.4 s; "all" barely reaches
      the limiter.
    - Owed: the trace of boost, torque and speed over those 2 s, boost+car against each of the three (the turbine's
      energy, the charge's temperature, the fuel film or enrichment, the walls taking the exhaust's heat), and which
      of them is physics (a cold manifold does delay boost) and which is a fault where two models meet. The fuel's
      side may be another card's;
  - then the mild six's cut trace (the second cut's hardness), then the pickup's idle oscillation;
  - then **the twin-turbo six's knock at light load that retard cannot reach** (HEAT, knock-light-load.md, item 4). At
    1000 rpm and 0.10 to 0.14 pedal, with the table's 25 to 29 degrees taken off, the control still holds 14 to 15 back
    and the torque falls from 78 to 53 N m; at 1675 rpm, earlier spark buys nothing. It is the model's (the charge's
    temperature, the residuals, the end gas's law), not the table's.
- **The pickup's idle oscillation, N3's figures (09:50)** for when it comes up:
  - oscillating in 6 of 10 airs 0.01 to 0.1 K apart: 17.9 Hz, the flow reversing (least −9.3 g/s), boost 9.69 kPa
    (sd 1.57), shaft 2486 rad/s;
  - steady in 4 of 10: least +39.8 g/s, 9.05 kPa (sd 0.19), shaft 2347 rad/s;
  - both states come at 48 kHz too, and at the tailpipe they sound the same to 0.01 dB(A).
- **G's exhaust rebuild (the lead's 16:35), answered 16:40:**
  - A read-only `housingPeek(h, drive, admit, tGas)` over a const `BoostHousing.answer(...)` is the clean seam. It
    is solve()'s closed form with nothing written; the answer depends on the caller's admittance through the
    denominator.
  - houseSeen must be reset at the CROSSOVER, not at the edit.
  - (b) changes the numbers, not the form. Keep the zc mend on the heard caller's side.
- **The owner's open choice:** for the default engine, (i) the matched area or (ii) A/R 0.40 against the source's curve.
  The lead recommends (ii).

**CAUTION, so that no row is lifted out of §3j (the lead's 03:42):** the stage-alone row is NOT a candidate to ship.
It is the starved scroll with a better law, and it shows only what the law is worth. With the scroll fed, the default
engine's low end is set by its match.

**THE BOOST's WINDOW, after the steady bake's** (the lead's 23:03; nothing of it lands piecemeal):
1. the scroll's feed, and the floor: (B), or a refusal, for two scrolls on one collector;
2. the four re-matched by content: the turbo four and the six to one scroll; the two V8s to the divided manifold
   (G's builder takes it as content);
3. the rotary's second gate (N3: machine.fm:1373-1374, the second gate given the boost unbled by the duty);
4. (a) with its springs on the mended model. **Its measure is THE CUT's HARDNESS, not a count** (the lead's 05:41 and
   05:52, from X's re-probe; the 23:59 count ruling is withdrawn).
   - X's "94 to 96 cut windows against the reference's 2" was an artefact of X's row count: it took every event window,
     where the reference's took only those owning a sample. Mended, X-092's row is 2 against 2, its bound back at 2.76.
   - **The "95 against 2" this page carried was X's count, never mine.** I took it into this list from the lead's
     23:59. I made no trace of the gate that counted cuts, so nothing of mine stands apart from X's artefact.
   - My nine-copy figures (shipped 1.36 to 3.00, median 2.66; with (a) 1.46 to 1.79, median 1.60) are read again as what
     they were: the worst window. X's 40 copies: the FIRST cut a median 1.31 against the reference's 1.53; **the SECOND
     a median 2.68 against 1.50**, the judge's "largest step 8.7 times the local level at 9.772 s".
   - Owed when (a) is measured again: a trace of both cuts, boost.model on and off, sample for sample (the housing's
     and the plenum's pressures, the gate's and the blow-off valve's positions, the compressor's flow), to show what
     makes the second cut harder (X's guess, not measured: a charge built up by a gate held shut over the longer full-
     throttle stretch); and one row of it on the mended stage law.
   - X-092 stands as filed: a click record, a fault, mine (`kFace`).
5. the surge tapers, where any surge still stands after all that.
6. **N3's held census, three rows named** (the lead's 23:32; the unmodified simulator, 288.15 K; N3's
   n3-fleet-census.md). No action tonight.
   - **diesel-20-common-rail at 2014 rpm, full pedal: a deep surge cycle for good.** 65 kPa every 2.1 s (about 160 to
     115 kPa), the flow reversing at the top, the vanes winding it up again, the torque swinging 59 N m on 309.
     It is still going after 180 s. Not in my census, whose builds were the ten wastegated ones.
   - **The same diesel from 800 to 1711 rpm at pedals 0.15, 0.5 and 1:** the flow reverses in all but one cell, the
     flag up 20 to 60 % of the time; 19 kPa every 4 s at half pedal and 1407 rpm. This is the vaned diesels' low-speed
     surge that the idle floor's area (gate page part 4, task 41) is about: one cause or two, to be read.
   - **The flat-plane twin turbo at half pedal, 2809 and 3445 rpm:** surge at its full 130 kPa, the flag up 88 and
     79 %, where full pedal at 3445 is clean. Read in the code:
     - **no map lowers the boost's target with the pedal.** The boost map's axes are speed and gear (ecu1.fm:203),
       and the formula's level is one for every speed;
     - **what stands between the compressor and a closing plate is the blow-off valve alone.** It opens on the
       pressure across the throttle (the charge after the cooler against the plenum), from its spring, 15 kPa by
       default (the flat-plane states none), fully open 10 kPa over it (machine.fm, the blow-off block);
     - so at half pedal the loop holds the charge at 130 kPa against a part-shut plate.
     - Suspected, not traced: whether the valve then opens and the surge is the compressor's flow falling with the
       plate's, or the valve's recirculation feeding it. A target that falls with the pedal, which production ECUs
       have in one form or another (load-based boost), is a question for the owner.
7. **The 2.0 diesel's two states at 2014 rpm are chosen by the start's temperature** (n2-the-gate.md §3, measured):
   started warm (LoadOptions::initial), it cycles for good; started cold, or only held warm, it is steady at 140 kPa.
   The rate and the block do not decide it. What the application starts with decides what a person gets (VER's
   third hand).
9. **Part-pedal surge: one question for three builds.**
   - The straight-six twin turbo at 0.15 pedal and 1814 rpm (S1, on both simulators; about 11 degrees of spark taken
     back there).
   - N3's half-pedal rows: the flat-plane twin turbo at 2809 and 3445 rpm, and the hot vee near 2300 and 2850.
   - The question: what lowers the boost's target as the pedal falls (no map does; only the blow-off valve stands
     between the compressor and the plate, item 6), and what a real control does there, with a source.
   - The six's source (two mono-scroll turbos) is on the matching table.
8. **N3: a smaller cycle on all three vaned diesels below about 1.4 times their boost threshold** (5 to 54 kPa, at
   every pedal): the back-pressure limit's integral (machine.fm, 3 a second) swinging against the shaft about every
   0.9 s, the boost loop frozen. With the limit raised from 1.4 to 3, the 2.0 CR at 1711 rpm and 0.15 pedal goes from
   11.5 to 0.2 kPa; the pickup and the tractor fall into surge instead. Shown as the cause, not a mend.

**THE MATCH PLAN for item 2 (the lead's 23:27): the target is the SOURCE's curve, not shipped's and not the first
re-match's.**
- **The default engine's source**, as its content names it: the EA888 generation 3 2.0 TSI of the Mk7 Golf GTI,
  1984 cc; VW's press presentation, as the content's note quotes it: **350 N m from 1500 to 4400 rpm, 162 kW from 4500
  to 6200**. Audi eSelf-Study 920243: a mono-scroll turbine, the 1-4 / 2-3 ports kept apart in the head to just short
  of the turbine.
- **Matched with everything task 20 allows,** not the A/R alone:
  - the turbine's wheel and trim, and the compressor;
  - the shaft's inertia: VER's 19.8 s to 90 % of target from rest at 2000 rpm, against shipped's 6.7, speaks to
    inertia, or to the turbine's efficiency at low flow, as much as to area;
  - the gate's diameter;
  - the integrated manifold's short runners, as the source describes them (G's builder, by content).
- **The measure:**
  - the held curve from 1200 to 6500 rpm against the source's;
  - the time to 90 % of target from rest at 1750, 2000 and 2500;
  - 1733 rpm from below and from above;
  - the base boost; the mix at idle and in a pull.
- **If no honest match reaches the source's low end, say what limits it.** That is a finding about the turbine's model
  at low flow, and would explain why the first match leaned on a half-dead nozzle.
- **The owner sees three columns: shipped, the best honest match, the source.** The same for the hot vee against
  its source's 850 N m from about 2500 rpm (AMG M177).
- The first re-match (part 3b: A/R 0.45, gate 22.3 mm) is right from 2000 rpm up and lazy below, by two hands:
  - held: −6.3 % at 1500 and −15.5 % at 1750 (25 against 46 kPa);
  - from rest at 2000: 19.8 s to 90 % of target against 6.7;
  - a 1500 to 2000 sweep over 10 s: 43 kPa where shipped is at 124 (VER).
- This is the boost window's main work, not tonight's.

**The rotary (item 3), ruled 23:28:** the narrow road first: the duty on both gates and a feed-forward that knows the
sequential pair. It touches the rotary alone. Its measure is the rotary's held curve, tip-in, shift and pull. The
integral's window touches every wastegated build and is its own choice, taken only if the narrow road leaves the
rotary short, then with every build's tip-in pins measured again.
- Why the window was a tenth: a7cda791 (25 Nov): "The integral of the plain PI gathered through the whole spool and
  held the gate shut past the target: first.json's tip-in at 3500 rpm peaked at 187 kPa against 120 and rang for
  5 s" (the comment at machine.fm:1332-1340).

## 0. What is measured

Four shipped builds ask for a twin-scroll turbine: turbo-four-20-gdi (the default engine), the flat-plane 3.9 V8 twin
turbo, the straight-six 3.0 twin turbo and the twin-turbo 4.0 hot vee. On all four, no exhaust pipe ever reaches a
turbo's second scroll.

- **Mine** (a scratch simulator reporting telemetry only; it gives the unmodified simulator's audio to the byte on
  combo/pull.json, sha256 56c9e1dd…f0b7):
  - houseSeen, the bits of the housings any pipe reached, reads 1 on the turbo four (housing 0 only) and 5 on the
    three twins (housings 0 and 2);
  - scroll 1's mean pressure stands under the outside air: the turbo four at 6700 rpm reads 271.7 kPa abs in scroll
    0 and 87.8 in scroll 1; the flat-plane at 7000 reads 248.8 and 60.5;
  - the gate's push reads scroll 0 alone (machine.fm, house[2t]), and so reads 170 kPa gauge where the scrolls' mean
    is 78. That is why (a)'s spring rule missed on exactly these four (n2-the-gate.md §2e parts 4 to 4c).
- **G's** (one print of the builder's collectors on each, and reading; G, 22:25 and 22:28):
  - each bank gets ONE direct collector: every port goes to autoPort(i) = its bank (slots.fm:305-308);
  - a collector's group is its order among its bank's direct collectors (slots.fm:374-395), so group 1 exists only
    where a bank has two;
  - the turbo four: all four ports to collector 0, housing 0. The two V8s: bank 0 to housing 0, bank 1 to housing 2.
  - The straight-six reaches the exhaust as two banks (engine.fm:566, the layout's bank: ports 4 to 6 on bank 1,
    though its spec.engine.bank is all 0). So it takes housingOf's two-bank branch, 2 × bank + group, not the one-bank
    line I had suspected.
  - Nothing in the exhaust reads the scroll count.
- **So it is content and model together.** Each of the four asks for a twin-scroll turbine and builds an undivided
  manifold.
  - The model then stands half the nozzle on a scroll with nothing in it (an = nozzle / scrolls, machine.fm:810), and
    half the gate (0.5 × area each, :880-881).
  - The same is so on the shipped tree since the twin-scroll housing was built. 1be30697 (24 Nov) is the one-bank
    twin's grouping, not this path.

## 1. The two mends, and what each is

**(A) The divided manifold a twin-scroll turbine has: content, through G's builder as it is.**
- exhaust.primaryTo[port] sets each port's collector, and exhaust.collectorTo[c] each collector's side
  (spec/exhaust.fm:33, :48). The builder takes them before its own layout rule (slots.fm:322-326).
- Give a bank's ports two collectors by firing-order pairs, both to that bank's side. The builder then counts groups
  0 and 1, and housingOf as it is feeds every scroll:
  - housings 0 and 1 for the single turbo four (machine.fm:692);
  - 0, 1 and 2, 3 for a turbo a bank (machine.fm:688).
- The turbo four, firing 1-3-4-2: primaryTo [0, 1, 1, 0] (1-4 and 2-3, each pair 360 degrees apart), collectorTo
  [0, 0]. Checked: houseSeen then reads 3, and scroll 1 carries 186 kPa abs at 500 rad/s.
- An even-firing four and a flat-plane bank pair cleanly. A cross-plane bank (the hot vee) does not pair at 360
  degrees; a three-cylinder bank (the six as it reaches the exhaust) cannot split evenly.
- **It changes the sound** (G, by reading; not heard or measured):
  - each scroll's collector carries two pulses a cycle, 360 degrees apart, instead of four;
  - the trains meet only at the wheel, and the collectors' own resonances move.
  - Downstream is unchanged: one pipe out of the turbine.
- Limits: a bank's third and later direct collectors all take group 1 (slots.fm:391). A true one-bank twin-scroll
  twin (one bank, two turbos, two scrolls each) cannot be expressed on either side today; none of the four shipped
  builds is that case.

**(B) The boost maps a lone collector to both scrolls: an undivided feed into a divided housing is in effect a
single-scroll turbine. The model's, mine.**
- Its effect is that of scrolls 1 on these builds: the whole nozzle and the whole gate on the one fed housing.
- **(B), or a refusal, is needed as the floor whichever content chooses.** A person can ask for a twin-scroll housing
  on any manifold in the application and must not get half a turbine.
  - The model knows after the exhaust's configure which housings a pipe reached (houseSeen, as unfedTurbo() reads
    it for a twin's second wheel). A turbo whose scroll 1 is unfed can be built as one scroll.
  - Or the build refuses the pair with a warning, as the charge system's mismatches are warned (boost.fm's X-021
    warnings).

## 2. What each of the four is meant to be (a reader's search, 23 Dec; the lines verbatim)

| build | what it names itself after | the real engine's turbine | its manifold | source |
|---|---|---|---|---|
| turbo-four-20-gdi | EA888 gen 3, Mk7 Golf GTI, IHI IS20 | **mono-scroll**, with a twin-scroll inlet | 1-4 and 2-3 kept apart in the head "to a point just short of the turbocharger turbine" | Audi eSelf-Study 920243, pp. 21 and 53 (maker) |
| flat-plane-v8-39-twin-turbo | a 3.9 L flat-plane V8, a turbo a bank (Ferrari F154's class) | twin-scroll, a turbo a bank | which cylinders feed each scroll: not found | SAE Automotive Engineering, May 2015, quoting Ferrari; press |
| straight-six-twin-turbo-30 | "two twin-scroll turbos each fed by three cylinders" | **no production six of that kind found.** BMW's S55 and S58: two mono-scroll turbos, 1-3 and 4-6. BMW's B58: one twin-scroll turbo for six. | 1-3 and 4-6, a twin pipe | BMW ST1926, section 8.2 (maker) |
| twin-turbo-hot-vee-v8-40 | a 4.0 L cross-plane hot vee | twin-scroll in the AMG M177/M178 of the E63/S63 (single-scroll in the C63), the Audi EA825 and the BMW S63 | AMG: a bank's 1 and 4 in one duct, 2 and 3 in the other. BMW S63: cross-bank "8-into-4", two cylinders of opposite banks 180 degrees apart per scroll. | Daimler press text; Audi eSelf-Study 920493, p. 73; BMW press release |

The lines:
- Audi 920243, p. 21: "The exhaust ports of cylinders 1 and 4 as well as cylinders 2 and 3 converge at the
  transition to the turbocharger." p. 53: "An all new mono-scroll turbocharger is used on both the 1.8L and 2.0L
  versions of the third generation EA888 engine"; "Twin-scroll channeling of exhaust gases from the cylinder head
  outlets is continued to a point just short of the turbocharger turbine."
- BMW ST1926, section 8.2.2: "The S58 engine has a twin-turbocharger system using mono-scroll turbochargers as also
  used on the S55 engine."
- Daimler (2017 E63): "The exhaust gas from the first and fourth cylinders of the cylinder bank is fed into one duct
  and exhaust gas from the second and third cylinders to the other duct."
- BMW (M5, S63): "Each of the four manifold outlets is fed into each of the four available scrolls of the two
  twin-scroll turbochargers."
- Audi 920493, p. 73: "two cylinders create one stream of exhaust which is kept separate in its own channel inside
  the turbocharger until it reaches the turbine."

**So, for P and the owner** (the content's choice, not mine):
- **The turbo four** is, by its own source, a mono-scroll turbine behind a divided manifold. The model's nearest
  forms:
  - scrolls 1 with the 1-4 / 2-3 collectors of (A) (the pulses kept apart to the wheel, one nozzle);
  - or scrolls 2 with (A) (fully divided).
  - Shipped, it is neither: a twin-scroll turbine behind an undivided manifold, with half of it dead.
- **The straight-six** names an engine not found: two mono-scroll turbos (scrolls 1, BMW's S55 and S58) is the real
  kind.
- **The flat-plane and the hot vee** are twin-scroll by their sources and want (A). The hot vee is a cross-plane:
  AMG's per-bank 1+4 / 2+3 pairs, or BMW's cross-bank pairs, which the builder's banks may not express (G's to say).

## 3. The table the owner hears before anything lands (measured 23:02 UTC)

**Set-up:**
- the shipped simulator (kFace 0.03, the shipped springs; neither (a) nor (b)), each build's own 288.15 K;
- tee-dyno held steps, upward in one engine, each step held until the shaft is steady and the heat settles pressed
  in rounds (Dyno.cpp:452), 20 s and measured over 5 s;
- the base: duty 0 (the target set to 0) at the build's base point;
- 1733 rpm on the turbo four: the held probe, a fresh engine, from below (held at 1733 from rest), and from above
  (4500 rpm to 40 s, then 1733), read 160 to 170 s, the two halves of the window within 0.3 kPa;
- sound: tee-render's own mix, the RMS level in dBFS.

Variants:
- **(A)** the divided manifold by content: the turbo four's primaryTo [0, 1, 1, 0], the flat-plane's [0, 1, 1, 0, 2,
  3, 3, 2] (houseSeen 3: both scrolls fed);
- **(B)** scrolls 1, the in-effect single-scroll turbine of the model's mend.

No (A) for the straight-six or the hot vee: a three-cylinder bank and a cross-plane bank have no even pairs in the
builder.

**Largest first: the full-load torque, N m (and the boost, kPa), shipped against each mend:**

| build | the largest move | the low end | from 3000 rpm up | the base boost |
|---|---|---|---|---|
| **turbo four** (the default) | **2000 rpm: 389 → 269 (A, −31 %) and 237 (B, −39 %); boost 120 → 40 and 22** | 2500: 393 → 248 (A, −37 %), 400 (B); 1500: 224 → 242 (A), 199 (B) | within −2 to +5 % | 67.7 → 60.9 (A), 60.8 (B) at 6700 |
| **flat-plane** | **2000: 359 → 475 (A, +32 %); 2500: 616 → 559 (A, −9 %), 430 (B, −30 %)** | 2000 (B): 343 (−4 %) | **3000: 689 → 806 and 810 (+17 %)**; 3500 to 7500: +4 to +8 % | 80.3 → 74.9 (A), 74.8 (B) at 7000 |
| **straight-six** | **2000: 556 → 398 (B, −28 %); boost 99 → 29** | 1500: 370 → 338 (−9 %) | +1 to +7 % | 77.2 → 71.9 at 6000 |
| **hot vee** | **2000: 524 → 418 (B, −20 %); 2500: 687 → 569 (−17 %)** | 1500: 370 → 357 (−4 %) | +4 to +5 % | 61.9 → 58.3 at 2833 |

**The boost threshold** (the first step held at 90 % of the target or over):

| build | shipped | (A) | (B) |
|---|---|---|---|
| turbo four | 2000 | 3000 | 2500 |
| flat-plane | 3000 | 3000 | 3000 |
| straight-six | 2000 | | 2500 |
| hot vee | 2500 | | 3000 |

**The turbo four's two states at 1733 rpm:**

| | from below | from above |
|---|---|---|
| shipped | 40.7 kPa, 266 N m, gate 0 | **120.0 kPa, 377 N m** (the upper state) |
| (A) | 32.0 kPa, 253 N m | 32.4 kPa, 255 N m |
| (B) | 13.3 kPa, 210 N m | 13.7 kPa, 211 N m |

- **With the second scroll fed, the upper state is gone, measured:** one level from both sides.
- The turbine's inlet temperature reads 1000 and 1007 K under (A) from below and from above, and 976 and 983 under
  (B). Shipped it reads 638 and 672 K, but that is the scrolls' mean with the starved one in it, so it cannot speak
  to C's loop. C's question is answered by the state's absence, not by a temperature.

**Back pressure:** shipped's turbineIn is the scrolls' mean, the starved one in it, and is not comparable. Fed, the
turbo four at 4500 rpm reads 265 kPa abs before the turbine against 221 abs of boost, a ratio of 1.20 (A and B
alike).

**Sound, the turbo four** (tee-render's mix):

| | shipped | (A) | (B) |
|---|---|---|---|
| idle-warm (from 3 s) | −36.7 dBFS | −35.2 (+1.5 dB) | −35.0 (+1.7 dB) |
| combo/pull (4.5 to 10.5 s) | −31.4 dBFS | −29.2 (+2.2 dB) | −29.0 (+2.4 dB) |

Not listened to; levels only. The twins' sound is not measured yet.

**What it means, measured and suspected:**
- **Measured:** shipped, half the nozzle stands on a scroll with no gas. The turbine then acts as one of half the
  area, small and quick, which makes the low end's boost.
  - Fed, the turbo four comes on boost 500 to 1000 rpm later, and loses 31 to 39 % at 2000 rpm.
  - The flat-plane's low end moves both ways under (A) (+32 % at 2000, −9 % at 2500) and gains 17 % at 3000.
  - Every build's top gains 2 to 8 % (the lower back pressure, B's more than A's).
- **Suspected, not traced:** every turbine's size was matched against a nozzle half of which was dead. The match
  (machine.fm's matched A/R and wheel) assumed both scrolls carry gas. With the feed mended, each of the four may
  want its turbine matched again, and the content's boost maps and knock tables (baked on half a turbine) baked
  again.
  - The real EA888's 350 N m from 1500 rpm (the content's own note) is nearer shipped's low end than either mend's.
  - So mending the feed alone moves the default engine away from its source at the low end: the owner's question
    before anything lands.

## 3b. The re-match: the feed mended and the turbines matched again to their sources (measured 23:15 UTC)

**Same set-up as part 3** (the shipped simulator, 288.15 K, tee-dyno held steps; 1733 by the held probe from both
sides, read 160 to 170 s).
- The model's own match, read on a scratch: the turbo four's turbine matched at A/R 0.566 in, its gate 31.5 mm. The
  hot vee's matched at 0.503 a turbo, the gate 31.6 mm.
- Shipped, the fed scroll had half of each.
- The source's points for the turbo four (the content's own note, VW's press presentation): 350 N m from 1500 to 4400
  rpm, 162 kW from 4500 to 6200 (344 N m at 4500, 250 at 6200).

**The turbo four, one scroll as its source says (Audi 920243: mono-scroll), the A/R swept, the gate at 22.3 mm** (half
the matched area, as shipped's fed scroll had). Full-load torque, N m:

| rpm | source | shipped | one scroll, A/R 0.28 | 0.34 | 0.40 | **0.45** | 0.50 |
|---|---|---|---|---|---|---|---|
| 1500 | 350 | 224.2 | 242.8 | 235.7 | 217.6 | **209.6** | 204.7 |
| 2000 | 350 | 389.4 | 229.9 | 307.8 | 381.5 | **387.9** | 260.1 |
| 2500 | 350 | 393.0 | 232.5 | 315.0 | 366.9 | **387.6** | 394.4 |
| 3000 | 350 | 377.2 | 289.1 | 315.9 | 342.8 | **365.5** | 380.8 |
| 3500 | 350 | 352.0 | 289.9 | 312.7 | 331.3 | **344.4** | 355.7 |
| 4500 | 344 | 356.7 | 312.3 | 330.2 | 343.2 | **352.1** | 359.4 |
| 5500 | 281 | 310.6 | 275.8 | 288.5 | 299.2 | **305.9** | 312.0 |
| 6500 | | 281.4 | 247.0 | 260.5 | 270.6 | **277.1** | 281.8 |

- **Half the nozzle (0.28) does NOT land near shipped, measured.** It makes the most boost at 1500 rpm (46.6 kPa) and
  the least torque everywhere: all the gas through half a nozzle, the back pressure high.
  - Shipped's "half" was half the area with the other half's scroll pulled under the outside air, not a small
    nozzle.
- **A/R 0.45 (0.8 of the model's match) lands closest:** within 3.1 % of shipped from 2000 to 6500 rpm, and the
  source's 344 N m at 4500 within 2.4 %.
  - 0.50 loses its boost at 2000 (33.7 kPa: the edge of spooling).
  - Nothing reaches the source's 350 N m at 1500 rpm, and shipped does not either (224).
- **With A/R 0.45, measured:**
  - **1733 rpm:** one state, 23.7 kPa from below and 24.9 from above, 230 to 234 N m. Shipped's two were 40.7 and
    120.0. The re-match is lower at 1733 than shipped's lower state; its threshold lies between 1733 and 2000.
  - **The base at 6700:** 72.7 kPa (shipped 67.7). The spring is unchanged at 60.
  - **The back pressure** (one scroll, now a real figure): 294 kPa abs before the turbine at 4500 rpm, against 220
    abs of boost, 1.33. Shipped's 178 was the scrolls' mean.
- The sound with the re-match is not yet measured (part 3's levels are for (A) and (B) unmatched).

**The hot vee under (A)** (the divided manifold: AMG's per-bank 1+4 and 2+3 by the bank's order of cylinders,
primaryTo [0, 2, 1, 3, 1, 3, 0, 2], collectorTo [0, 0, 1, 1]; houseSeen 15, all four scrolls fed), the A/R swept, the
gate 22.4 mm. Full-load torque, N m:

| rpm | shipped | (B) | (A), matched (0.503) | (A), 0.30 | (A), 0.35 | (A), 0.40 |
|---|---|---|---|---|---|---|
| 1500 | 370.0 | 356.9 | 372.5 | 355.0 | 366.1 | 372.6 |
| 2000 | 523.5 | 418.0 | 455.1 | 468.4 | 433.0 | 438.2 |
| 2500 | 686.7 | 568.6 | 523.6 | 593.8 | 612.1 | 617.3 |
| 3000 | 734.8 | 763.2 | 732.1 | 657.7 | 679.0 | 698.4 |
| 4500 | 716.5 | 741.4 | 724.8 | 667.5 | 686.2 | 701.4 |
| 6500 | 639.4 | 671.2 | 660.8 | 589.0 | 614.0 | 633.5 |

- **No re-match puts the hot vee back on shipped, measured.**
  - (A) as matched keeps the top (within 1 to 3 %) and loses 13 % at 2000 and 24 % at 2500.
  - A smaller A/R gives back part of the 2500 (617 at 0.40) and costs the top (−1 to −8 %).
  - Its source's class (700 to 850 N m from 2000 rpm) lies above all of them at 2000, shipped too.
- Not yet measured for the hot vee: 1733-like two states, its sound.

**For the owner (the lead's to put):**
- The default engine, as its source says (one scroll) with A/R 0.45, keeps shipped's curve within 3 % from 2000 rpm
  up and loses its upper state at 1733 (one state, 24 kPa).
- The hot vee, divided as its source says, keeps its top and loses 13 to 24 % at 2000 to 2500 rpm, whatever its
  nozzle.

**A second hand:** docs/handoffs/patches/scratch-t4-rematch.patch (the archetype's three lines: scrolls one,
turbAR 0.45, gateDiameter 0.0223). It is NOT for landing. For (B) alone, drop its two added lines. VER reproduces the
2000 and 1733 rows with it when the lead asks.

**The six:** its source's kind is two mono-scroll turbos, so its content's mend is one scroll with a re-match. Not
measured tonight.

## 3c. The re-matched turbo four's low end and sound; the hot vee against its source (23:19 UTC; the lead's 23:16)

**Under 2000 rpm, from below** (tee-dyno held steps upward, as part 3; one scroll, A/R 0.45, gate 22.3 mm):

| rpm | shipped: torque N m, boost kPa | re-matched | torque change |
|---|---|---|---|
| 1200 | 190.6, 9.6 | 182.2, 7.4 | −4 % |
| 1400 | 212.0, 15.2 | 200.0, 11.3 | −6 % |
| 1600 | 239.0, 25.2 | 220.1, 17.6 | −8 % |
| **1800** | **385.2, 120.0** | **246.4, 29.0** | **−36 %** |
| 2000 | 390.0, 120.0 | 387.6, 120.0 | −1 % |

- **Where a person feels it come on boost:** shipped between 1600 and 1800 rpm, the re-match between 1800 and 2000.
  Below that the re-match is 4 to 8 % under. At 1800 it is a third under, because shipped is already on boost.

**Sound** (tee-render's mix; the high band 2 to 8 kHz over the low band 20 to 500 Hz, summed spectra):

| | shipped | re-matched |
|---|---|---|
| idle-warm (from 3 s) | −36.7 dBFS, high/low 0.067 | −35.1 dBFS (+1.6 dB), high/low 0.102 |
| combo/pull (4.5 to 10.5 s) | −31.4 dBFS, high/low 8.9 | −29.2 dBFS (+2.2 dB), high/low 15.5 |

- **What differs in kind,** measured only as above, not listened to: the re-match is louder and brighter. The high
  band against the low is up half again at idle and three quarters in the pull. This is a turbine fed by all four
  pulses in one housing, where shipped had a starved half that soaked pulses below the outside air.
- Suspected, not traced: whether the brightness is the pulses' path through the turbine or the exhaust's new back
  pressure.

**The hot vee against its source** (part 2's sources): the AMG M177 of its class makes its peak torque from about
2500 rpm (850 N m in the E63's form; the content's own note: "700 to 850 N m from 2000 to 4500").
- Shipped's 687 N m at 2500 is already UNDER the source's class, and (A)'s 524 to 617 is further under.
- So the honest statement for the owner is NOT "it was a quarter too strong there". Shipped was too weak at 2500 by
  the source, and the divided feed makes it weaker still.
- Its match (the turbines' size against its displacement) is the larger question for this build, beyond the scroll.

**The two V8s' two-state check at 2500 rpm** (the held probe, a fresh engine; from below, and from 4500 rpm stepped
down at 40 s; read 160 to 170 s; the halves of each window within 0.25 kPa). Boost kPa, torque N m:

| | from below | from above |
|---|---|---|
| hot vee, shipped | 109.0, 644.8 | 109.0, 644.3 |
| hot vee, (A) | 42.5, 487.1 | 48.2, 508.2 |
| flat-plane, shipped | 72.4, 559.6 | 74.6, 562.7 |
| flat-plane, (A) | 39.9, 512.1 | 44.8, 531.4 |

- **No second state like the turbo four's,** measured. Under (A) the two approaches settle 5 to 6 kPa apart (4 to
  5 % of torque), each steady within 0.1 kPa over 10 s.
- Suspected: that gap is a slow carried heat, not a state; the turbo four's carried level decayed by 300 s. It would
  be read at 300 s before it is called either.

## 3d. THE DEFAULT ENGINE's TABLE: shipped, the best honest match, the source (measured 02:27 UTC; for the owner)

**Set-up:**
- the shipped simulator, 288.15 K;
- the application's own start: started warm (LoadOptions::initial = warmEngine()), no settles pressed;
- each low speed held 300 s from below (from rest at it) and from above (4500 rpm to 40 s, then the speed), read
  290 to 300 s; the two halves of each window within 0.6 kPa;
- above 2500 rpm, tee-dyno held steps;
- time to 90 % of the target: from rest at the speed, the same start, a 60 s run;
- the predictions were written before (the scratchpad's pred-match.txt).

**The candidates, apart and together,** from one scroll at A/R 0.45 with a 22.3 mm gate (part 3b):

| at rpm, from below / from above | 1500 | 1750 | 2000 | 2500 |
|---|---|---|---|---|
| shipped (twin scroll, half starved) | 225.8 / 226.3 N m (20.0 / 20.4 kPa) | **276.9 / 380.4** (44.8 / **120.0**: two states) | 380.9 / 380.1 | 374.7 / 374.4 |
| one scroll, A/R 0.45 | 209.9 / 211.4 (14.2 / 14.6) | 236.4 / 237.7 (24.8 / 25.4) | 377.5 / 377.9 | 369.9 / 370.4 |
| + the rotor's inertia × 0.5 alone | 210.6 / 211.7 | 236.5 / 237.6 | 377.5 / 378.1 | 369.6 / 370.4 |
| + the turbine's peak efficiency 0.72 → 0.80 alone | 224.3 / 225.7 (19.5 / 20.0) | **272.1 / 275.8** (42.0 / 43.9: one state) | 381.3 / 381.3 | 375.7 / 376.0 |
| both together | 224.5 / 225.6 | 273.8 / 276.7 | 381.6 / 381.2 | 375.1 / 376.4 |

| time to 90 % of the target from rest | 1750 | 2000 | 2500 |
|---|---|---|---|
| shipped | not within 60 s | 15.9 s | 4.0 s |
| one scroll, A/R 0.45 | not within 60 s | not within 60 s | 6.7 s |
| + inertia × 0.5 | not | not | 5.5 s |
| + efficiency 0.80 | not | 23.7 s | 4.1 s |

- **Measured:**
  - The inertia moves the held curve by at most 0.6 kPa (prediction 1 held) and the spool at 2500 by 18 %, not half
    (prediction 1's time, wrong).
  - **The turbine's efficiency is what limits the low end:** 0.80 gives back shipped's 1500 and 1750 within 2 %, and
    from 2000 up within 1 %. Prediction 2 said +8 % at 1750; it is +15 % (42 kPa, 272 N m).
  - **And it is one state at 1750 rpm from both sides** (42.0 / 43.9 kPa), where shipped has two (44.8 and 120.0).
  - At the low points the gate is shut, the compressor is clear of surge (no reversed flow), and the turbine's inlet
    stands at 950 to 1000 K.

**THE TABLE** (the best honest match: one scroll, A/R 0.45, gate 22.3 mm, turbine peak efficiency 0.80):

| | shipped | the best honest match | the source (EA888 gen 3, Mk7 GTI) |
|---|---|---|---|
| 1500 rpm | 226 N m | 224 | **350** |
| 1750 | 277 from below, **380 from above** (two states) | 272 / 276 (one state) | 350 |
| 2000 | 381 | 381 | 350 |
| 3000 | 378 | 381 | 350 |
| 4500 | 356 | 360 | 344 (162 kW) |
| 5500 | 310 | 311 | 281 (162 kW) |
| 6500 | 281 | 282 | |
| on boost (90 % of the target held) | from 1750 (from above) or 2000 | 2000 | 1500 |
| time to boost from rest at 2000 / 2500 | 15.9 / 4.0 s | 23.7 / 4.1 s | not published |
| the base boost at 6700 (no duty) | 67.7 kPa | 75.2 | |
| sound: idle / pull, tee-render's mix | −36.7 / −31.4 dBFS | **−35.1 / −29.0** (+1.6 / +2.3 dB), brighter (high band over low 0.107 against 0.067 at idle, 16.2 against 8.9 in the pull) | |

- **What the person feels:**
  - The same curve from 2000 rpm up, within 1 %.
  - One state at 1750 where shipped gives 380 N m only when the engine comes down from higher.
  - The boost comes on at 2000 rpm, a little later from rest (23.7 s against 15.9 at 2000; the same 4 s at 2500).
  - Louder and brighter: a turbine fed by all four pulses.
- **What it still misses, and what limits it:**
  - **Nothing in the model reaches the source's 350 N m at 1500 rpm,** shipped included (226). At 1500 the gate is
    shut and the compressor is clear of surge, so the shaft is short of the turbine's work there.
  - A smaller nozzle (A/R 0.28) makes 47 kPa at 1500, but costs more in back pressure than it gives (243 N m at 1500,
    230 at 2000).
  - Suspected, not traced: the turbine's efficiency at low flow (the model's parabola in the blade speed ratio) and
    the compressor's efficiency at the low ratio. That is a finding about the turbine's model at low flow, as the lead
    foresaw.
  - From 2000 up the match is 9 % over the source's plateau; the content's 120 kPa target there is judgement (its note
    says so).
- **The 0.80 is judgement, not yet sourced:** a small turbine's peak total-to-static efficiency. Its source is owed
  before landing, with a turbine map of the IS20's class if one is published.
- **The kei and the other three** follow in this form.

## 3e. The feed's patch, written: fed as one, with a warning (docs/handoffs/patches/n2-scroll-feed.patch, and
n2-scroll-feed-ui.patch over it)

- **The simulator's part:** n2-scroll-feed.patch, a `git format-patch` commit (903f29a4), sha256
  24c3b72a7ab60470297f7144f4cdf220c8adf3debbbceb80906d71e1f00e2a7b, base 69d3ff74. Its patch-id is the same as the bare diff 6d555dff's. It holds sim/ and its two cases,
  green by itself on today's content. Reader: VER-G.
- **VER-G's reading (03:34, ver-g.md §24): the simulator's part GO.** Its five claims hold; 20 layouts; a rebuild
  mid-run re-takes it within 5 ms. Open, for the refile after the stage law (none lands before the model):
  - **"Green by itself" is true of its own cases and NOT of the tier.** With the patch alone on today's content the
    default tier is 1049 of 1053. These four are the landing's own reds:
    - `calibration.boost.rest`, by design;
    - `calibration.boost.warn` (GateTest.cpp:239: the turbo four's mismatch reads 256 for 0). It needs the content;
    - `host.sim.bakes`. It needs the bake;
    - `host.sim.cases`: EngineTest.cpp:891 (first.json at 1503 rpm, 24 N m off its 224.7) needs figures measured
      again on the new content. :636 is C's coin, being narrowed by `c-hunt-census`; :637 is beside it.
  - **No case has one turbo** (MEDIUM). With `layout != BOOST_ONE &&` taken out, both cases still pass, and that is
    the default engine's layout. To add: the turbo four, `boost.scrolls` 2 against 1 at a held speed, with the warning.
  - **The re-match and "no shipped build warns" must reach `content/builds/parts`:** eight more files say "Twin
    scroll" (four engines, four turbos). The bit is right from the first block, so that case needs no dyno.
  - **The words:** where `housingOf` gives a turbo one scroll whatever the manifold (two turbos on one bank, or
    four), no manifold divides it. The short wording ("TWIN SCROLL ON ONE COLLECTOR: runs as a single scroll") gives
    no instruction, so it is kept for every layout. There the cure is to choose a single scroll in the build.
  - LOW, breaks that pass: the housing's volume left at half; compound and sequential under the rule; a quad left
    out. Each gets a case, or a line saying why not.
- **The warning's words:** n2-scroll-feed-ui.patch, a format-patch commit (53cd65ab) over the simulator's (903f29a4),
  sha256 9f8433c614a26d28eceab77e01d1d2e41308da5b1113b11ba6a3633a08347184. It carries VER-E's three:
  - the words in the view's style, "TWIN SCROLL ON ONE COLLECTOR: runs as a single scroll";
  - air.mismatch.turbo's bit 256;
  - the header's list of bits;
  - 415 in air.cards.
  - **build.overprint.small stays at 159 and goes to 415 when IE-X's layout patch for AIR's lowest heights is in**
    (the lead's ruling, 03:05: the view gives way; the seventh line does not fit at 640 x 440 to 490, whatever it
    says). It is named in the case's comment too.
  - AIR's and the overprint cases: 21 of 21 on the patched tree.
  - Applied over it (ui/views/air/AirWorkspace.cpp
  alone, the lent branch beside bit 128). Reader: VER-E.
- **"No shipped build warns"** (red on today's content by design) is NOT in either. It goes with the content's patch,
  the four re-matches, so that the feed's patch is green by itself and the landing is still one. Kept, written, in my
  scratch.
- (The earlier filings ec32a645 and f4c24027 carried all three in one file: superseded.)

**What it does** (sim/boost/machine.fm, boost.fm, spec/telemetry.fm):
- Each turbo has its scrolls as the exhaust feeds them: scr[t]. feedScrolls() runs before the turbines' solve each
  sample and acts only when houseSeen has changed, the samples after a configure or a rebuild.
- A twin-scroll turbo of a single, twin or quad layout whose first scroll has a pipe and whose second has none runs as
  one scroll: the whole nozzle, the whole gate, the whole housing's volume on the fed one.
- Compound and sequential pairs keep their scrolls; their second housings are fed by the first turbo, not by pipes.
- Telemetry: mismatch bit 256, "a twin-scroll housing fed by one collector, run as a single scroll".
- A rebuild clears the decision, so it is taken again (the first draft missed this, measured: the rule never acted).

**Measured:**
- **The shipped turbo four on the patched simulator** against the one-scroll content on the shipped simulator: 237.6
  against 237.3 N m at 2000, 390.8 against 390.8 at 3000, 366.8 against 366.9 at 4500, 286.9 against 288.0 at 6500.
  Within 0.4 %, the warning set.
- **Shipped builds by hash** ([.simhash], every shipped build's sound and speed, both trees): **145 of 150 identical.**
  The five that move are the four twin-scroll archetypes and first.json, which carries the default engine's boost.
- **A divided manifold keeps both scrolls bit-identically:** the turbo four with primaryTo 0, 1, 1, 0 gives the same
  audio to the byte on both simulators (combo/pull.json, sha256 cf3253a9…).
- **The cases** (tests/sim/calibration/boost/ScrollTest.cpp):
  - a made build, the V6 pickup asked for twin scrolls on its one collector a bank, warns and runs as its
    single-scroll self: 643.8 against 642.2 N m at 2500, 594.0 against 592.4 at 4500 (within 1 %). The two cases took
    39 s;
  - the divided turbo four keeps two scrolls with no warning (362.7 N m at 4500);
  - "no shipped build warns" (106 s, every archetype; red today on exactly first.json and the four) goes with the
    content's patch, as above.
- **The break, measured:** with feedScrolls' rule undone (an early return), the made V6 does not warn (mismatch 0)
  and runs on half a turbine: 630.1 against 642.2 N m at 2500 (−1.9 %), 573.4 against 592.4 at 4500 (−3.2 %).
  - The case is one deterministic run. 4 of its 15 assertions fail, every run, two at each speed: the warning
    (exact: the bit is set or not), and the torque within 1 %.
  - The other 11 are the ones the break does not touch (the single-scroll build's own warning off, the REQUIREs).
  - The warning's assertion alone catches the break without any per cent.

**THE ORDER INSIDE THE WINDOW (the lead's 01:59 (3)): the patch and the four re-matches are ONE landing.**
- The patch alone on today's content runs the four as one scroll at their shipped match: the default engine 237 N m
  at 2000 against its 389.5.
- The content alone on today's model is also possible (the re-matched four declare one scroll, or divided
  manifolds, and need no new code). But then a person's own twin-scroll-on-one-collector builds stay half-starved
  until the patch.
- So: the content first only if the patch is delayed; best, both in one push, the no-warning case going green with it.

**Where the warning shows:** ui/views/air/AirWorkspace.cpp's warnings(), beside bit 128 ("TURBO WITHOUT GAS"), which
reads telemetry's mismatch bits. It is U1/U3's view (bits 16 and 128 were worded there for N2). **Lent to N2 for that one branch (the lead, 02:28);
in the patch:** "Twin-scroll housing fed by one collector: running as a single scroll (divide the manifold to use
both)". No open patch of that view touches the bit-128 lines. The ui tier on the patched tree: 493 of 493. VER-E
reads it.

## 3f. The low end's gap, one finding at a time (the lead's 02:28; 02:46 UTC)

**The 0.72 itself is a default, not a source.**
- spec.boost.turbEta defaults to 0.72 (sim/spec/boost.fm:44, "The turbine's best efficiency"). It came with card F's
  spec, 38c7e370 on 24 Nov, with no source in its comment.
- **No content file states turbEta:** every turbo build carries the 0.72. So the 0.80 of part 3d, and the 0.72
  under it, are questions for all of them, not this one.
- A reader is looking for a published peak for a turbine of this size and kind.

**Size first** (the IS20's wheels and housing against the content's): a reader's search is out. The content's own
figures: compressor 42.5 / 54.0 mm, turbine "about 50 mm", the A/R matched (none found), per its note. The model's
match is A/R 0.566 in, the gate 31.5 mm (part 3b).

**The blade-speed ratio and the efficiency at 1500 rpm, full pedal, the gate shut, measured** (a scratch
simulator reporting turb[0].bsr and eta each sample, telemetry only; the application's start; held 150 s, the last
0.2 s traced, two cycles and a half):

| | turbine inlet, mean (min to max) kPa abs | U/C0, mean (min to max) | efficiency, mean (min to max) |
|---|---|---|---|
| shipped (twin scroll, half starved; its inlet is the scrolls' mean) | 112.5 (105.6 to 126.1) | 0.52 (0.35 to 0.76) | 0.65 (0.54 to 0.72) |
| one scroll, A/R 0.45 | 121.0 (107.7 to 145.1) | 0.52 (0.33 to 0.81) | 0.64 (0.52 to 0.72) |
| one scroll, A/R 0.45, peak 0.80 | 124.1 (109.8 to 150.1) | 0.56 (0.36 to 0.82) | 0.74 (0.61 to 0.80) |

- **The predictions (written before) said U/C0 about 0.3 to 0.4 and 0.6 to 0.75 of the peak: both wrong.**
  - Measured, the turbine runs at U/C0 0.52 on average, about 0.89 of its peak through the cycle (the model's
    parabola, peak at 0.7). The efficiency is not where the low end is lost.
- **The pulse, measured: the model's turbine sees it.** Its work is taken each sample from the housing's
  instantaneous pressure and flow (turbine.fm:130-146), quasi-steady per sample. Through the cycle the inlet swings
  from 108 to 145 kPa abs about its 121 mean (one scroll at 0.45).
- **So what is short at 1500 is the energy before the turbine:** an inlet of some 121 kPa abs, an expansion ratio near
  1.2, with the gate shut.
  - The source makes 350 N m there, which wants some 100 kPa of boost. The turbine at this nozzle is too large for
    1500 rpm: the lead's "a size too large", by the measure.
  - The size's source is the next reading. A smaller nozzle (A/R 0.28) made 46.6 kPa at 1500 but did not spool above
    it (81 kPa at 2000): that is to be traced with the size, not taken as the answer.
- Why the 0.80 helped (part 3d) is then the energy too: more work from the same gas, the efficiency's own share
  being small.

**The sources, read** (02:47 UTC; a reader's search, the lines verbatim on the pages):
- **The IS20's size: the content's wheels are the source's.**
  - mygolfmk7.com/mk7-gti-turbochargers: "| IS20 / IHI | ... | 42.5/54.0 | 50.5/46.8 | 6+6 blade comp / 8 blade
    turbine |" (the IS38: 45.2/58.0, 54.7/47.4). An aftermarket wheel (mambatek.com) gives 50.4 / 41.8 mm.
  - rwcmotorsport.com/turbo-guide/ea888-gen3.php: "both single-scroll, internally wastegated IHI turbochargers".
  - The content's 42.5 / 54.0 mm compressor and 50 mm turbine match.
  - **Not found:** the turbine housing's A/R or flow, the compressor's map, the shaft's limit.
  - So the size question narrows to the nozzle's area, which no source gives.
- **A small radial turbine's peak efficiency:** Baines and Dubitsky, Concepts NREC 2016, p. 5: "a conventional radial
  turbine for this application ... has a tip radius of about 23 mm ... The efficiency of the radial turbine at full
  load is predicted to be 75% and at part load, 57%". Peak at "U/C0 ≅ 0.7" (p. 2).
  - **So the model's 0.72 stands near the source (0.75); the 0.80 of part 3d is above it and is withdrawn** as a
    content figure. The best honest match is restated at 0.72 to 0.75.
- **The pulse:** Baines 2010 ("Turbocharger turbine pulse flow performance and modelling – 25 years on", p. 348):
  "under pulse flow, the turbine does not operate in a quasi-steady manner", while "the rotor component of the
  turbine is operating in a quasi-steady manner during pulse flow". And p. 358: "the time-average power output varies
  by almost 20%, but the isentropic efficiency ... varies by only two percentage points".
  - The model's turbine is quasi-steady each sample, its housing a volume. Whether that misses the low-speed pulse's
    energy (the volute's filling and emptying) is the next finding, a model one.
- **So the low end's limit, by the sources so far:**
  - not the wheels' size (they are the source's);
  - not the efficiency's level (0.72 to 0.75);
  - left: the nozzle's area, unpublished, and the model's pulse.
  - The source's 350 N m at 1500 rpm stays out of reach on this model; said plainly in the owner's table.

**The best honest match restated at the sourced 0.75** (02:52 UTC; part 3d's set-up; one scroll, A/R 0.45, gate
22.3 mm). N m, from below / from above:

| rpm | shipped | at 0.72 | **at 0.75** | at 0.80 (withdrawn) | source |
|---|---|---|---|---|---|
| 1500 | 226 / 226 | 210 / 211 | **215 / 216** (16 kPa) | 224 / 226 | 350 |
| 1750 | 277 / 380 (two states) | 236 / 238 | **246 / 248** (29 / 30 kPa, one state) | 272 / 276 | 350 |
| 2000 | 381 / 380 | 377 / 378 | **379 / 380** | 381 / 381 | 350 |
| 2500 | 375 / 374 | 370 / 370 | **373 / 373** | 376 / 376 | 350 |

- Time to 90 % from rest: at 2500, 5.3 s at 0.75 (shipped 4.0, 0.72 6.7). At 2000, none within 60 s (shipped 15.9).
- **So, honestly matched, the default engine loses 5 % at 1500 and 11 % at 1750 (from below) against shipped, and the
  upper state at 1750 is gone. It is the same from 2000 up (within 1 %). Its boost comes on between 1750 and 2000.**
- This row replaces part 3d's best match in the owner's table.

## 3g. The model's turbine as a map, beside published ones (02:57 UTC; the lead's 02:48 (b))

**Where A/R becomes an area** (machine.fm:575-581):
- given an A/R: aNoz = turbAR × 0.0254 × rc, with rc = 0.6 × the turbine wheel's diameter;
- left at 0: matched as a choked nozzle passing 0.65 of the design flow at 2.4 bar and 1150 K
  (aNozMatched = 0.65 × m × √(R T) / (p × 0.667)).
- The flow law: an isentropic orifice of that area (gas.fm:184-216), γ 1.333, with no discharge coefficient and no
  rotor's reaction. It chokes at an expansion ratio near 1.85.
- Garrett's definition (Turbo Tech 102, section 2, p. 3): "the inlet ... cross-sectional area divided by the radius
  from the turbo centerline to the centroid of that area". So A = (A/R) × R_centroid. The model's R is 0.6 of the
  wheel's diameter (1.2 × its radius): judgement, no source in the code.
- At the turbo four's 50 mm wheel: 343 mm² at A/R 0.45, 431 mm² at the model's own match (0.566).

**The published maps** (Garrett's turbine flow charts, read by eye, ±0.3 lb/min; the axis "CORRECTED GAS TURBINE
FLOW (LB/MIN)" against "PRESSURE RATIO"; its reference not printed, 288 K and 1.013 bar by a forum's account; the
reader's report, the charts in the scratchpad's dl/):

| turbine (wheel inducer / exducer) | A/R | at 1.2 | 1.5 | 2.0 | 2.5 | plateau |
|---|---|---|---|---|---|---|
| GT2052 (47 / 40 mm) | 0.50 | ~7.1 | ~9.6 | ~11.0 | ~11.3 | ~11.3 |
| GT2554R (53 / 42 mm) | 0.64 | ~9.2 | ~12.1 | ~13.9 | ~13.95 | ~13.9 |
| GT2860R (54 / 47 mm) | 0.57 | ~8.0 | ~11.0 | ~13.3 | ~14.2 | ~14.7 |
| **the model, 50 mm wheel, A/R 0.45 (343 mm²)** | 0.45 | **8.3** | **10.4** | 10.8 | 10.8 | **10.8 from about 1.85** |
| the model at its match (0.566, 431 mm²) | 0.566 | 10.5 | 13.1 | 13.6 | 13.6 | 13.6 |

The model's figures are converted to the same axis on the 288 K and 1.013 bar reference: ṁ √(T/288) / (p/101.3 kPa).

- **Measured, by the sources: the model's nozzle is of a real housing's size, but it swallows too much at the low
  expansion ratios.**
  - Its plateau at A/R 0.45 (10.8 lb/min) sits by the GT2052 at 0.50 (11.3).
  - At 1.2 it passes 77 %% of its plateau, where the published turbines pass 56 to 66 %%. At 1.5 it passes 96 %%,
    where they pass 79 to 87 %%.
  - So at the low speeds' ratios (1.2 to 1.5), the model passes some 10 to 20 %% more gas for the same pressure than a
    real turbine of its capacity. Equally, at the same flow it builds less pressure before the turbine: the low end's
    missing energy.
  - **The cause, by the law:** a single nozzle chokes at a ratio of 1.85. A radial turbine's rotor takes about half
    the expansion (Baines and Dubitsky: a reaction "of about 0.5"), so its flow keeps rising to a ratio of 2.5 to 3.
- **So the mend is in the model, for every turbo build**, as the lead foresaw: the turbine's flow law as a stage
  (stator and rotor, or a flow coefficient fitted to the published curves' shape), not one orifice.
  - Then every turbo build's match is read again, before any content.
  - The 0.6 × diameter for the volute's radius wants its source, or the fitted curve absorbs it.
- **Not done:** no change written. The published reference conditions for Garrett's axis are a forum's account.
  Total-to-static against total-to-total is not printed on the charts.

## 3h. PROPOSAL, written, not coded: the turbine's flow law as a stage (the lead's 02:58 (2); 02:59 UTC)

**The order** (ruled):
1. N3's second hand on §3g's two ratios (asked 02:59);
2. the stage law, in the model;
3. the feed's patch (filed);
4. every match read again;
5. the owner's table;
6. the steady bake.
No content before the model.

**The form:** two nozzles in series, the stator (the volute and its throat) and the rotor's passages, with the
housing's volume before them as today. The rotor takes its share of the expansion by the stage's reaction.
- **The rotor's flow is taken in its own frame:** its upstream total pressure raised by the centrifugal term (the
  rothalpy's ½ U² against the relative velocity), so that a turning wheel passes less at a low ratio than a still
  one. That is what makes a real turbine's swallowing depend on its speed.
- **Sources** (to be read verbatim before a line is written; named from memory here):
  - the CMT-Valencia line of one-dimensional radial-turbine models (Serrano, Arnau, Dolz, Tiseira and others,
    about 2008), stator and rotor as nozzles with the rotor's centrifugal term, built for zero- and one-dimensional
    engine codes;
  - Watson and Janota, *Turbocharging the Internal Combustion Engine*, on the turbine as a nozzle pair and its
    reaction;
  - Baines and Dubitsky (read): "A radial-inflow turbine with radial section blades has a reaction of about 0.5".
- **What fixes its numbers, none of them per build:**
  - the two areas' ratio and the centrifugal term's weight are fitted once to the published maps' SHAPE (the share
    of the plateau at 1.2, 1.5, 2.0 and 2.5, and its rise to about 2.5 to 3, Garrett's GT2052, GT2554R and GT2860R:
    §3g);
  - the stator's area still comes from the build's A/R (or the match) as today;
  - the volute's radius (today 0.6 × the wheel's diameter, unsourced) is read against Garrett's definition, the
    centroid's radius, or absorbed by the fit and said so.
  - No number per build that a person cannot find on a housing's data.

**What the series pair alone does, computed** (isentropic, no centrifugal term, the share of its own choke flow;
scratch arithmetic, to be checked by the fit):

| | at 1.2 | 1.5 | 2.0 | 2.5 | 3.0 |
|---|---|---|---|---|---|
| one nozzle (today) | 77 % | 96 % | 100 % | 100 % | 100 % |
| two in series, rotor area 1.0 of the stator's (reaction about 0.45 at 1.5) | 69 % | 90 % | 99 % | 100 % | 100 % |
| two in series, rotor area 1.5 | 67 % | 88 % | 97 % | 100 % | 100 % |
| published (Garrett, by eye) | 56 to 66 % | 79 to 87 % | 93 to 97 % | 98 to 100 % | |

- So the pair alone gets part of the way. The rotor's centrifugal term is needed for the rest; it is its own
  measured step in the fit.

**Predictions, before any of it is built:**
- the default engine's low end rises toward shipped's without the starved scroll: more pressure before the turbine
  at the same flow, so more work at 1500 to 1750;
- the time to boost from rest at 2000 falls from "not within 60 s" toward shipped's 15.9 s;
- the top unchanged within 2 % (choked flow as today, the gate holding the target);
- the source's 350 N m at 1500 is approached but not promised.

**What it touches beyond the turbo four:**
- **The VGT diesels:** their vanes ARE the stator, so the vanes' area becomes the stator's in the pair. Their
  back-pressure loop (N3's 0.9 s hunt) and the 2.0 diesel's surge at 2014 (the start-chosen states) are read again
  on it.
- **Every turbo build:** the census before any content: the boost's threshold, the time to boost from rest, the
  peak and the base, before and after, against its source where there is one.
- **Identities:** every build without a turbo bit-identical (by hash, as §3e's).
- **The bake:** every turbo build's baked tables move. The steady bake comes after.

## 3i. THE SPLIT, first half: shipped against the scroll fed alone, on the default engine (03:17 UTC; the lead's 03:06)

Same build (turbo-four-20-gdi, as shipped), two sims in one tree: shipped, and `n2-scroll-feed` (903f29a4) on today's
flow law. Held points 290 to 300 s, warm start, no presses, ambient 288.15 K; "from above" steps down from 4500 rpm at
40 s. Times to boost: full pedal from a warm hold, time to 90 % of target. Written first (03:08, scratchpad
split/pred.txt): "fed alone: ~237 N m and ~22 kPa at 2000 rpm, on boost near 2500; 1500/1750 well under shipped; one
state at 1750".

| rpm | shipped, below | shipped, above | fed alone, below | fed alone, above |
|---|---|---|---|---|
| 1500 | 20.0 kPa, 225.8 N m | 20.4 kPa, 226.3 N m | 9.0 kPa, 199.3 N m | 9.2 kPa, 200.3 N m |
| 1750 | 44.8 kPa, 276.9 N m | 120.0 kPa, 380.4 N m | 13.6 kPa, 213.9 N m | 13.9 kPa, 214.9 N m |
| 2000 | 120.0 kPa, 380.9 N m | 120.0 kPa, 380.1 N m | 21.9 kPa, 236.3 N m | 21.9 kPa, 236.0 N m |
| 2500 | 120.0 kPa, 374.7 N m | 120.0 kPa, 374.4 N m | 120.0 kPa, 378.7 N m | 120.0 kPa, 379.4 N m |

- Drift between the window halves: at most 0.13 kPa and 0.77 N m on every held row.
- Time to 90 % of target: shipped 15.9 s at 2000 and 4.0 s at 2500. Fed alone: none within 60 s at either; at 2500 it is
  still climbing at 60 s (50 to 53 kPa across the window), and the held run from below reaches target at 106 s.
- Turbine inlet temperature (housing 0's reading) at 2000: shipped 675 K, fed 1018 K. Shipped's is far below a real
  engine's at full load; that is the starved housing's average (§0), not a measured exhaust.

**Against the prediction:** 2000 rpm met (21.9 kPa, 236 N m against ~22, ~237); 1500 and 1750 well under shipped, met;
one state at 1750, met (13.6 / 13.9). "On boost near 2500" is held-only: the hold gets there at 106 s, a tip-in does not
in 60 s. That half is a miss.

**What this splits (measured, on this engine):** the starved scroll is not why the engine comes on boost late. Feeding
it makes the low end much later: the whole flow through two scrolls' area (today's law) gives far less pressure before
the turbine than the shipped engine's one scroll does. The shipped low end is the starved scroll acting as a half-size
nozzle. So the feed patch cannot land alone on this engine without the low end falling to 22 kPa at 2000; the
order stage law → feed stands, and the stage law alone and both are the remaining two runs (predictions with the law).

## 3j. THE STAGE LAW, fitted, and the split's four runs on one base (03:41 UTC; the lead's 03:06 and 03:18)

**What was read, and where** (the agent's report, 24 Dec; the lines verbatim in the scratchpad's notes):
- The two-nozzle model's FORM is read in a published program, OpenWAM (github.com/CMT-UPV/OpenWAM, commit 25f46f2), in
  Source/ODModels/TIsoSpeedLine.cpp (`EffectiveSection`): the stage's expansion is split between a stator nozzle (from
  the inlet's total pressure to the gap's) and a rotor nozzle (from the gap to the outlet) by a degree of reaction;
  each is an isentropic nozzle; no centrifugal term is in it. No line of its code is copied or translated: the law
  below is written from the two nozzle equations.
- Its origin, as the program and Galindo, Serrano et al. (Frontiers in Mech. Eng. 6:601368, 2021, p.3) cite it:
  Serrano et al. 2008 (ECM 49:3729-3745) and Payri et al. 2012 (ECM 55:149-163): **not read; the form is taken from the
  program that implements them** (both closed access).
- Read, Frontiers 2021 p.18: "the turbine can be modelled as an equivalent nozzle with an effective area which changes
  with respect to the flow conditions in the turbine". The law is written that way: one nozzle, its area times a share.
- Baines and Dubitsky (read earlier): "A radial-inflow turbine with radial section blades has a reaction of about 0.5".
- No speed-line map of a small wheel was found (one open map, TU Berlin's 1-litre turbo, with no two lines at one
  ratio). N3's condition 2 stands: **no centrifugal term.**

**The law:**
- Two isentropic nozzles in series, γ 1.333, the gas's speed lost in the gap. Rotor area = k × stator area.
- The stage's area is the build's nozzle as today, so its choke flow is unchanged: the share is the pair's flow over a
  single nozzle's at the same ratio, each over its own choke flow.
- It is 1 below a ratio (downstream over upstream) of 0.36, falling to 0.853 at rest. A quartic in
  u = (r − 0.36)/0.64 fits it within 0.22 %.
- It is applied to the nozzle's area at the turbine's last ratio, one sample late, wherever the model takes the
  nozzle's flow: the downpipe's solve, the scrolls' split, and the compound's first turbine. The gate stays an orifice
  beside it.
- Built to the choke flow, the match rule (a choked nozzle at 2.4 bar) is unchanged: its ratio 0.42 gives a share of
  0.999.

**THE ONE NUMBER NOT ON A HOUSING's DATA: k, fitted once at 1.5, the same for every build.**
- OpenWAM's clamp of the reaction at 0.5 or more is an implementation's guard, not a source for a value. Baines' "about
  0.5" is a description, not a fit.
- The fit: the pair's share at 1.5, for every k from 0.6 to 3.0. It is LOWEST at k = 1.5 (a reaction of 0.37 at 1.5):
  0.880. No k brings the pair lower at 1.5, so the fit takes k = 1.5.

| share of the plateau | 1.2 | 1.5 | 2.0 | 2.5 |
|---|---|---|---|---|
| today's single nozzle | 0.774 | 0.962 | 1.000 | 1.000 |
| the pair, k = 1.2 (reaction 0.50 at 1.5) | 0.684 | 0.888 | 0.984 | 1.000 |
| **the pair, k = 1.5 (the fit)** | **0.680** | **0.880** | **0.974** | **0.997** |
| GT2052, 47 mm, 0.50 (2023) | 0.628 | 0.841 | 0.973 | 1.000 |
| GT2052 (2005) | none | 0.830 | 0.955 | 0.991 |
| GT2252, 50 mm, 0.67 (2023) | 0.613 | 0.856 | 0.984 | 1.00 |
| GT2252 (2005) | 0.598 | 0.832 | 0.972 | 1.000 |
| GT2554R, 53 mm, 0.64 | 0.652 | 0.867 | 0.996 | 1.000 |
| G25-550, 54 mm, 0.49 | none | 0.748 | 0.894 | 0.968 |
| GT2860R, 54 mm, 0.57 | 0.548 | 0.760 | 0.911 | 0.979 |
| GT2860R, 54 mm, 0.64 | 0.598 | 0.799 | 0.927 | 0.994 |

(The published shares are worked out from N3's readings, n3-boost-edges.md §9, each over its own plateau.)

**What is left over, said plainly:**
- At 1.5, the firm ratio, the pair closes most of the gap for the 47 to 53 mm wheels (today 0.96; the fit 0.88;
  published 0.83 to 0.87). It is still 1 to 5 points high for them.
- At 1.2 (the weaker reading) it is 3 to 8 points high (0.68 against 0.60 to 0.65).
- For the 54 mm wheels (0.75 to 0.80 at 1.5) it is 8 to 13 points high. Their curves still rise past 2.5, where the pair
  is flat.
- **What one k cannot give** (N3's note): the smaller housing of one wheel rises later (GT2860R: 0.76 at 0.57 against
  0.80 at 0.64). The pair's shape is the same at every area, so it cannot show this. That wants the rotor's own size,
  not a ratio of areas, and the centrifugal term, which has no source here.
- So this is a part of the cure, measured, not all of it.

**The split, four runs on one base** (sim from 69d3ff74 in every run, the stage law's two forms beside it). Held 290 to
300 s, warm start, no presses, 288.15 K. Drift between the window halves at most 0.18 kPa on every held row. Predictions
were written first (scratchpad sp/pred.txt, 03:20 and 03:26):

| rpm | shipped | fed alone | stage alone (k 1.2 / **1.5**) | both (k 1.2 / **1.5**) |
|---|---|---|---|---|
| 1500, below / above | 20.0 / 20.4 kPa | 9.0 / 9.2 | 30.2 / 31.2, **30.5 / 31.7** | 11.5 / 11.8, **11.6 / 11.9** |
| 1500, N m (below) | 225.8 | 199.3 | 243.6, **244.3** | 204.8, **204.8** |
| 1750, below / above | 44.8 / 120.0 (two states) | 13.6 / 13.9 | 120 / 120, **120 / 120** (one) | 18.2 / 18.6, **18.5 / 18.8** |
| 2000, below / above | 120 / 120 | 21.9 / 21.9 | 120 / 120 | 32.0 / 32.0, **32.5 / 32.5** |
| 2000, N m (below) | 380.9 | 236.3 | 376.7, **376.5** | 255.8, **256.9** |
| 2500, N m (below; 120 kPa in all) | 374.7 | 378.7 | 369.5, **368.0** | 377.9, **377.1** |
| time to 90 % of target, 2000 | 15.9 s | none in 60 s | 6.9, **6.8** s | none in 60 s (26.6 kPa at 60 s) |
| time to 90 % of target, 2500 | 4.0 s | none in 60 s | 3.8, **3.8** s | 27.6, **23.3** s |

- Shipped on this base equals the first half's shipped (§3i, an older base in the core, exhaust and listen files) to
  every printed digit. The first half stands.
- **Against the predictions:** all met. Stage alone: 1500 ~30 kPa, 1750 one state on boost, t90 at 2000 ~9 s (6 to 13).
  Both: 2000 ~35 kPa (28 to 50), 1750 ~20, 1500 ~13, t90 at 2500 ~25 s, none at 2000. k 1.5 against 1.2: within 2 % on
  every kPa reading. The time at 2500 (both) is 23.3 against 27.6 s, a time and not a pressure.
- The top's two readings fall a little with the stage alone (2000: −1.1 %; 2500: −1.4 to −1.8 %), the back pressure's
  pumping. With both they are within 1 % of shipped.

**What it splits:**
1. The stage law alone moves the low end the way a real turbine's flow does: earlier, one state at 1750, boost in
   6.8 s at 2000. That is on half a turbine still (the starved scroll), so its numbers are not the engine's.
2. The feed alone takes the half-area gift away: late, 22 kPa at 2000.
3. **Both, the honest model of this build's shipped content: 32 kPa at 2000 and 257 N m, boost at 2500 in 23 s.**
   Measured: the stage law gives back about a tenth of what the feed takes at 2000 (21.9 → 32.5 kPa, against shipped's
   120), and at 2500 it brings the time to boost from none in 60 s to 23 s (shipped's 4.0 s).
4. So on the mended model the default engine's low end is set by its MATCH (the content: a 50 mm wheel at A/R 0.566 on a
   2.0 four, with today's twin-scroll housing becoming one scroll), not the law. The next step is the match re-read on
   the mended model (§3b's single scroll at A/R 0.45, and the source's own housing), before the owner's table.
- Not measured here: the top from a step at 4500, any other build, sound.

## 3k. THE STAGE LAW AS A PATCH: identities, the tier, the census, the surge rows, the vane diesels (04:36 UTC; the lead's 03:42 (1))

**The patch:** docs/handoffs/patches/n2-stage-law.patch, a `git format-patch` commit (**98ce32f9**, refiled 04:42 with
its own case; it replaces 1a66f871 / 9b7e0461) on d843aef9 (its sim/ the same as 69d3ff74's). sha256
3e77f73208e879ad180504cf3486e622239e246c9205f6a9ad1308a4b47b0f2d, patch-id 924a8d1271f3. Reader: VER-G (VER for the
diesels' loop if asked).
- `BoostTurbine.stageShare(r)` and `nozzleFlow()` (turbine.fm). The three places the model takes the nozzle's flow
  call `nozzleFlow()` in place of `nozzle()` (machine.fm: the downpipe's solve, the scrolls' split, the compound's
  first turbine). The law's comment and docs/models/boost.md say what was read where, what k is, and what is left open.
- No line of OpenWAM is copied or translated. The share is a quartic fitted (by me, scratchpad stage/fit.py) to the
  two nozzle equations' pair.
- **The `zc` sag (N3, machine.fm:781) is untouched:** the law does not touch those lines, so by N3's condition 4 it is
  named, not mended.
- **Its own case (the lead's condition of the file, 04:37), in the refile:** `boost: the turbine swallows as a stage`
  (tests/sim/boost/TurboTest.cpp, tags [boost][turbo][stage], in ctest's `boost` [turbo] group; 0.6 s).
  - The turbine alone: `SwallowRig` (tests/sim/boost/rig.fm), after N3's §9 rig, in the rig's own code. The housing is
    held at a stiff total pressure and 873 K on both scrolls, the downpipe at the outside's pressure, the wheel locked,
    the gate shut. The housing is 3 L, so its own give does not sag the plateau.
  - It checks the corrected flow's share of the plateau (2.5 to 3.0), at one scroll and at two: under 0.72 at 1.2
    and under 0.92 at 1.5; over 0.60 and 0.80 (not below the published curves); under 0.99 at 2.0 (still rising past
    the orifice's choke); and the plateau within 3 % of one orifice's choke flow of the same area.
  - Predicted (stage/case-pred.txt, 04:39): 0.68 / 0.88 / 0.97. Measured: **0.685 / 0.885 / 0.974**, plateau 1.347e-5
    against the orifice's 1.351e-5.
  - **The break, the lead's named one (the law put back to an orifice: `nozzleFlow()` back to `nozzle()`), turns it
    red:** 0.778 / 0.966 / 1.000, so 6 of 159 checks fail, the three shape bounds at each scroll count. N3's own rig
    read 0.78 / 0.97 on that law: two rigs agree.
  - `boost.*` on the patched tree: 6 of 6.

**Identities, by `[.simhash]`, one binary each tree:** 143 of 167 builds bit-identical. The 24 that move are exactly
the Machine-model turbo builds. The 12 Reference-model turbo builds (the trucks, the marine V12, the combo sixes and
others) do not move: the law is not in that model. No supercharged or natural build moves.

**The null test and the tier, on the patched tree** (`ctest --preset dev`, whole default tier): 1044 of 1047. Every
`ref.null` case passes. The three reds, each the landing's own:
- `host.sim.bakes`: EngineTest.cpp:1422, `knockLimitCurrent` false on five turbo builds. **Needs the bake.**
- `host.sim.cases`: EngineTest.cpp:891, first.json at 1503 rpm 17.0 N m off its 224.7. **Needs the figure measured
  again on the landed model and content** (the same check the feed's patch reds).
- `calibration.boost.rest`: GateTest.cpp:81, the turbo four's exhaust-port to intake-port ratio at 6500 rpm **1.73
  against the bound 1.7** (shipped 1.70; 3500: 1.17, 5000: 1.44). The bound is not loosened. The stage law raises the
  back pressure a starved half-area scroll already pushes to the edge. It is read again with the feed and the re-match
  (the whole area), where it falls. If it does not, it is a finding about the law.
- So, as for the feed: green by its own cases, not by the tier, until the content and the bake come with it.

**The census, every Machine-model turbo build, before and after, one binary** (tee-calib-boost on the engine dyno,
held warm; a full-load sweep from below over 0.15 to 0.95 of the redline, 6 s settle, 1 s window; the threshold the
first speed at 90 % of the sweep's top boost; a take-up at shipped's threshold, 30 windows of 0.5 s, t90 to 90 % of
its last 2 s). Builds with no redline in their content swept to 6000 rpm (petrol) or 3000 (diesel), and said so.
Predictions first (scratchpad stage/census-pred.txt, 03:53):

| build | threshold, rpm | top kPa | peak torque, N m @ rpm | take-up at shipped's threshold: t90 s |
|---|---|---|---|---|
| boxer-four-turbo-unequal | 3500 → 3150 | 100 → 100 | 404 @ 4200 → 398 @ 3500 (-1.6 %) | 4.0 → 3.5 (at 3500) |
| diesel-20-common-rail | 3600 → 3400 | 169 → 169 | 321 @ 2550 → 321 @ 2350 (+0.1 %) | 2.5 → 2.5 (at 3600) |
| flat-plane-v8-39-twin-turbo | 3200 → 3200 | 130 → 130 | 752 @ 3200 → 726 @ 3200 (-3.5 %) | 4.0 → 3.5 (at 3200) |
| inline-five-turbo-rally | 3150 → 3150 | 130 → 130 | 430 @ 3850 → 428 @ 3850 (-0.4 %) | 13.5 → 8.0 (at 3150) |
| kei-660-triple-turbo | 3600 → 3600 | 65 → 65 | 94 @ 3600 → 93 @ 3600 (-0.7 %) | 9.5 → 4.5 (at 3600) |
| pickup-diesel-67-inline-six | 1850 → 1850 | 201 → 200 | 1025 @ 2600 → 1024 @ 2600 (-0.1 %) | 4.0 → 4.0 (at 1850) |
| rotary-twin-13 | 2400 → 2400 | 70 → 70 | 314 @ 2400 → 313 @ 2400 (-0.3 %) | 4.0 → 3.5 (at 2400) |
| straight-six-twin-turbo-30 | 2100 → 2100 | 100 → 100 | 554 @ 2800 → 552 @ 2100 (-0.4 %) | 8.5 → 7.0 (at 2100) |
| three-cylinder-10-turbo | 2900 → 2900 | 100 → 100 | 178 @ 2900 → 176 @ 2900 (-1.0 %) | 9.5 → 5.0 (at 2900) |
| tractor-15-inline-six | 1100 → 1100 | 261 → 261 | 2820 @ 1400 → 2810 @ 1400 (-0.3 %) | 4.0 → 4.0 (at 1100) |
| turbo-four-20-gdi | 2050 → 2050 | 122 → 120 | 391 @ 2400 → 385 @ 2050 (-1.7 %) | 10.0 → 6.5 (at 2050) |
| twin-turbo-hot-vee-v8-40 | 2400 → 2700 | 120 → 120 | 732 @ 3400 → 716 @ 3400 (-2.1 %) | 11.0 → 6.5 (at 2400) |
| v6-35-twin-turbo-pickup | 2400 → 2400 | 101 → 100 | 645 @ 2400 → 640 @ 2400 (-0.7 %) | 7.5 → 5.0 (at 2400) |
| boost/turbo-four | 3600 → 3300 | 70 → 70 | 309 @ 4500 → 308 @ 4500 (-0.5 %) | 4.0 → 3.0 (at 3600) |
| boost/twin-turbo-v8 | 3300 → 3000 | 57 → 59 | 806 @ 3300 → 815 @ 3000 (+1.2 %) | 4.5 → 3.0 (at 3300) |
| combo/findings/x004-six-launch | 1800 → 1800 | 68 → 68 | 426 @ 2700 → 424 @ 2700 (-0.4 %) | 8.0 → 4.5 (at 1800) |
| combo/findings/x021-diesel-boost-vehicle | 1950 → 1800 | 53 → 55 | 874 @ 1950 → 910 @ 1800 (+4.2 %) | 4.0 → 3.5 (at 1950) |
| combo/findings/x024-tiny-engine-huge-inducer | 3900 → 3900 | 6 → 7 | 17 @ 4500 → 17 @ 4500 (+0.1 %) | 14.0 → 13.5 (at 3900) |
| combo/findings/x036-random103 | 900 → 900 | 42 → 45 | -73 @ 3000 → -69 @ 2100 (+0.0 %) | 0.5 → 0.5 (at 900) |
| combo/pack/large-diesel-all | 1500 → 1500 | 53 → 53 | 1595 @ 1500 → 1594 @ 1500 (-0.1 %) | 4.5 → 3.5 (at 1500) |
| combo/pack/turbo-six-all | 1800 → 1800 | 68 → 68 | 426 @ 2700 → 424 @ 2700 (-0.4 %) | 8.0 → 4.5 (at 1800) |
| combo/pack/turbo-six-boost | 1800 → 1800 | 74 → 74 | 427 @ 2100 → 420 @ 1800 (-1.6 %) | 5.0 → 4.0 (at 1800) |
| combo/pack/turbo-v8-dual-all | 1800 → 1800 | 63 → 64 | 884 @ 2100 → 881 @ 2100 (-0.3 %) | 9.0 → 4.5 (at 1800) |
| first | 2050 → 2050 | 122 → 120 | 391 @ 2400 → 385 @ 2050 (-1.7 %) | 10.0 → 6.5 (at 2050) |

- **Against the predictions:**
  - The take-up is shorter or equal everywhere. Most petrol builds shorten by 12 to 53 %; x024 (a tiny engine at 6 kPa)
    by 4 %, and x036 (a random combo) not at all. The vane diesels' (the 2.0, the pickup, the tractor) are unchanged
    (the vanes' loop takes the area up): met.
  - The top boost is unchanged within 2 % wherever a target is reached: met. The combos x021 and x036 sit under their
    targets and rise 2 to 3 kPa.
  - The threshold is the same or earlier on 23 of 24: met there. **The hot vee's moves one step LATER** (2400 → 2700)
    against "none later". At 2400 it reads 104 against shipped's 111 kPa, under the 90 % line; at 2050 it reads 47
    against 30. The crossing moved, not the rise: a knife edge on a starved twin scroll. Prediction MISSED as worded.
  - Peak torque within −2 / +3 %: missed on three. **The flat-plane −3.5 %** and **the hot vee −2.1 %**, both at the
    same 120 to 130 kPa: the stage law's extra back pressure on a half-area starved scroll costs pumping at the top
    (the flat-plane loses 15 to 26 N m from 2800 to 7600 rpm). And x021 +4.2 % (a combo under its target, which rises).
  - So the two starved V8s lose top-end torque with the law alone. Like GateTest:81, that is half a turbine's back
    pressure, read again with the feed.

**The surge rows** (§2b part 5 of n2-the-gate.md: its own set-up, (a)+(b), the settles pressed, held 130 s, read 120
to 130 s; simPHI3 against the same with the stage law). Predictions first (stage/held/pred.txt, 04:26):

| row | swing, mean kPa | least φ/φK (turbo 0 / 1) | share of rows flagged | boost kPa | torque N m |
|---|---|---|---|---|---|
| hot vee 2918 | 24.8 → 28.6 | −0.49 / −0.52 → −0.50 / −0.51 | 0.24 → 0.02 | 119.5 → 119.9 | 692.7 → 676.7 |
| hot vee 2445 | 13.4 → 13.1 | −0.52 / −0.52 → −0.52 / −0.52 | 0.50 → 0.50 | 108.7 → 110.3 | 644.9 → 630.6 |
| flat-plane 2664 | 15.7 → 15.4 | −0.52 / −0.51 → −0.52 / −0.51 | 0.52 → 0.53 | 109.7 → 113.6 | 618.6 → 602.3 |
| straight-six 1991 | 14.0 → 6.8 | −0.48 / −0.52 → −0.36 / −0.37 | 0.72 → 0.81 | 100 → 100 | 538.6 → 534.1 |
| straight-six 2482 | 9.7 → 5.9 | −0.35 / −0.33 → −0.32 / −0.36 | 0.52 → 0.73 | 100 → 100 | 524.7 → 521.2 |
| straight-six 2973 | 10.3 → 9.3 | −0.29 / −0.28 → −0.33 / −0.32 | 0.04 → 0.37 | 100 → 100 | 523.8 → 499.0 |
| V6 3100 | 9.8 → 12.0 | −0.25 / −0.25 → −0.32 / +0.89 | 0.02 → 0.01 | 100 → 100 | 581.9 → 574.8 |

- Drift between the window halves at most 0.6 kPa on every row (torque up to 7 N m, on the six's S1 rows).
- **Against the predictions:** no row goes from deep to none: met, every row still reverses. The swing within a factor
  of 2 either way: met on six of the seven rows, just over on the straight-six's 1991 (14.0 → 6.8). The six's swings differ from part 5's (6.0 and
  5.9 there): today's tree, the same set-up. S1's lost charges make those rows chaotic (part 5); the comparison is the
  pair in one run.
- So the stage law neither cures nor worsens the surge census. The deep rows are still three of the four twin-scroll
  starved builds and the six's S1 rows; they are read again with the feed.

**The three vane diesels** (the application's path: warm start, no presses; held 130 s, read 120 to 130 s; shipped
sim/ against the patched tree; predictions at 04:26 and about 04:33, stage/held/pred.txt):
- **The 2.0's large cycle at 2014 rpm, seven copies** (the ambient nudged by 0, ±0.01, ±0.02, ±0.03 K):
  - shipped: **7 of 7 cycle**, swing 64.5 to 69.5 kPa at 2.3 to 2.6 Hz, boost 133 to 137 (target 140), 306 to 312 N m;
  - with the law: **4 of 7 steady** (swing 2.6 to 5.8 kPa, 140.0 kPa, 320 N m, vanes 0.49) and **3 of 7 cycle** as
    shipped (65.7 to 68.1 kPa, vanes 0.44).
  - So the law makes the steady state reachable at 2014, but which state a start lands in is still chosen by the start.
    It is no cure. My first prediction ("it stays") missed on the first draw; the second ("steady on most") is 4 of 7.
  - First read of the cycle (the vanes' loop against the surge line) stays open (head, item 7).
- **The small cycle** (N3's: the back-pressure limit's integral against the shaft):
  - at full pedal, the 2.0 at 1711 is 1.1 → 1.9 kPa, the pickup at 2000 2.3 → 1.8, the tractor at 1300 1.1 → 1.6.
    Small either way;
  - at N3's 0.15 pedal: **the 2.0 at 1711 is 11.1 kPa shipped (N3's 11.5) → 0.55 with the law**. The pickup at 2000
    (0.37 → 0.42) and the tractor at 1300 (0.42 → 0.54) do not cycle at 0.15 in either, at these speeds.
  - Prediction "within a factor of 2" MISSED on the 2.0: the law takes its small cycle away at that point, one draw.
    Only shown at that one point; not a mend claimed for the loop.
- The pickup's and the tractor's held points move under 0.5 % in boost and torque.

**What is next, as ruled:** the match read again on both (the feed's patch and this one), the default engine first,
with the housing a person would find on the source's turbo, and the owner's table on that model. GateTest:81, the two
V8s' top and the surge rows are read again there.

## 3l. THE DEFAULT ENGINE's MATCH READ AGAIN ON THE MENDED MODEL, and the owner's table (05:04 UTC; the lead's 03:42 (2))

**The model:** the feed's patch (903f29a4) and the stage law (k 1.5), on 69d3ff74's sim (scratchpad sp/simB5). Neither has
landed; this is what the content would meet.

**What is sourced about the source's turbo** (§3f), and so what the content may carry:
- single scroll (rwcmotorsport: "both single-scroll, internally wastegated IHI turbochargers");
- the IS20's wheels, which are the content's (42.5 / 54.0 mm compressor, 50.5 mm turbine);
- a small radial turbine's full-load efficiency, 75 % (Baines and Dubitsky 2016, p. 5).
- **The housing's A/R is NOT published** (not found: its A/R, its flow, the compressor's map). So "the housing a person
  would find on the source's turbo" cannot be read; only candidates can be shown.

**Set-up:**
- Each candidate differs from the shipped content in its turbine only.
- 1500 to 2500 rpm: held 300 s from below and from above (4500 rpm to 40 s), warm start, no presses, read 290 to
  300 s. The window halves agree within 0.5 kPa on every row except A35E at 1750 (0.7 / 1.6).
- 3000 to 6500 rpm: tee-dyno held steps, 20 s settle, 5 s measure. That is §3d's method (shipped 377.5 at 3000 there and
  378 in §3d). tee-calib-boost with 6 s settles read 3000 unsettled and is not used.
- Time to 90 % of target from rest: 60 s runs.
- Predictions first (scratchpad rm/pred.txt, 04:38 and 04:59).

**The candidates** (N m; kPa in brackets at the low speeds; below / above where they differ by over 1 %):

| rpm | shipped (today's model) | M75: one scroll, the model's matched area, η 0.75 | A45E: A/R 0.45, gate 22.3 mm, η 0.75 | **A40E: A/R 0.40, η 0.75** | A35E: A/R 0.35, η 0.75 | source |
|---|---|---|---|---|---|---|
| 1500 | 226 (20) | 209 (13) | 227 (22) | **245 / 247 (33 / 34)** | 273 (53) | 350 |
| 1750 | 277 / 380 (45 / 120: two states) | 230 (21) | 301 / 311 (61 / 67) | **373 (120)** | 300 (92) | 350 |
| 2000 | 381 | 269 (39) | 378 (120) | **372** | 361 | 350 |
| 2500 | 375 | 378 | 369 | **357** | 322 | 350 |
| 3000 | 378 | 389 | 365 | **344** | 322 | 350 |
| 4500 | 357 | 367 | 353 | **344** | 335 | 344 (162 kW) |
| 5500 | 309 | 316 | 306 | **299** | 293 | 281 (162 kW) |
| 6500 | 282 | 286 | 277 | **271** | 263 | |
| on boost (90 % of target, held) | 1750 from above, or 2000 | 2500 | 2000 | **1750** | 2000 (92 kPa at 1750) | 1500 |
| time to boost from rest, 2000 / 2500 | 15.9 / 4.0 s | none in 60 s / 10.6 s | 21.5 / 4.7 s | **8.0 / 4.1 s** | 7.1 / 3.7 s | not published |

- **Against the predictions:**
  - M72 (matched, η 0.72) equals the fed shipped content on this model to every printed digit (11.6 / 18.5 / 32.5 kPa).
    That was predicted within 0.5 %. So the shipped twin scroll, fed as one, IS the single-scroll matched build.
  - M75 at 2000: 38.6 kPa (predicted ~38): met.
  - A45E: 1500 22 (~22), met. 1750 61 / 67 (predicted ~45): more than predicted. Its time to boost at 2000 is 21.5 s
    (predicted ~15).
  - A40E at 1750 on boost (predicted "70 to 120, a knife edge"): one state, 120 from both sides.
  - A35E at 2500: −13 % against A45E (predicted −2 to −4 % at the top): its back pressure costs far more than predicted.
    From 3000 up it is −4 to −12 %.
  - The top's prediction (A40E 2 to 5 % under A45E): 2.2 to 5.8 % under. Met but for 3000.

**What it shows:**
- On the mended model, **one A/R trades the low end against the top**. Shipped's own pairing of 381 N m at 2000 and 378 at
  3000 came from the starved half scroll. No single-scroll housing gives both on this model.
- The model's own match (M75: the area the match rule gives, no number chosen) is close at the top (+7 to +12 % over
  the source from 3000 up) and far short below 2500 (209 / 230 / 269 against 350).
- **A40E is the candidate whose curve lies nearest the source's:** within 7 % from 1750 to 4500; 6 % over at 5500; 30 %
  short at 1500 (245 against 350). It is on boost from 1750 in one state, and the time to boost at 2000 is half
  shipped's.
- **But choosing the A/R by its closeness to the source's curve fits the content to its own target.** The A/R is the one
  number no source gives. So it is the owner's call, and named as such:
  - (i) M75, the model's match: nothing chosen, short below 2500;
  - (ii) A40E: the A/R chosen against the source's curve, said so in the content's note.
- Nothing reaches the source's 350 N m at 1500. That still points at the turbine's work at low flow: the pulse (Baines
  2010: "not ... quasi-steady") and the centrifugal term left open in §3j. It is not a content question.

**THE OWNER's TABLE** (three columns, as ruled; on the mended model, which has not landed):

| | shipped (today) | the honest match on the mended model | the source (EA888 gen 3, Mk7 GTI) |
|---|---|---|---|
| 1500 rpm | 226 N m | 209 (matched) / **245** (A/R 0.40) | **350** |
| 1750 | 277 from below, 380 from above (two states) | 230 / **373** (one state) | 350 |
| 2000 | 381 | 269 / **372** | 350 |
| 3000 | 378 | 389 / **344** | 350 |
| 4500 | 357 | 367 / **344** | 344 (162 kW) |
| 5500 | 309 | 316 / **299** | 281 (162 kW) |
| on boost from | 1750 (from above) or 2000 | 2500 / **1750** | 1500 |
| time to boost at 2000 | 15.9 s | none / **8.0 s** | not published |
| what is sourced in it | wheels; twin scroll (not the source's) | single scroll, wheels, η 0.75; **the A/R: none** (0.40 chosen against the curve) | |

- Not read yet: sound (idle and pull), the kei and the other three engines in this form, and the steady bake.
- §3d's and §3f's tables were read on today's law. They are superseded by this one for the owner.

## 3m. THE FAULT IN THE FILED LAW (N3 and VER-G), mended per scroll, and what stood on it (05:27 UTC; the lead's 04:39, 05:05, 05:06)

**The fault, found by two hands before the verdict** (N3, n3-boost-edges.md §10; VER-G, ver-g.md):
- `stageShare(ratio)` read the turbine's one `ratio`, which `work()` writes for each scroll in turn. Both scrolls so took
  the share of whichever flowed last.
- On the five starved builds (the default engine among them) that was often the scroll no gas reaches, near a ratio
  of 1: its share is 0.853.
- N3: swapping the two scrolls' pressures moved the total flow 9 to 13 % (unpatched: not at all).
- VER-G: most of what §3k laid to "half a turbine's back pressure" was this. Shipped / filed / per scroll: flat-plane at
  7000 658 / 641 / 654 N m; hot vee at 6000 663 / 650 / 661; turbo four at 5000 334 / 327 / 333. And it was heard:
  first.json 2.6 dB quieter at 2380 rpm.
- **My refile at 04:43 (98ce32f9, 3e77f732) did NOT carry the mend.** It was written after N3's message had been sent but
  before I had read it.

**VER-G: GO on 010529dc (05:54).** Its own tier reads 1051 of 1053, with the same two reds. first.json at full load is
−0.1 dB, where the first filing was −2.6. Its five breaks each fail one of the law's two cases. **No older boost case
sees any of them: the law's two new cases are all that holds it.** The LOWs that pass both cases follow in the feed's
refile, each with a case or a line why not:
- each scroll given the other's share (the swap cannot tell: one scroll's own flow would);
- the residual split in halves (`w0 = 0.5f`);
- the compound's first turbine left on `nozzle()`;
- `ratioK` not reset (a rebuild from two scrolls to one leaves `ratioK[1]` behind; `nozzleFlowMean(1)` leaves it
  unread).

**THE MEND, the file to read:** docs/handoffs/patches/n2-stage-law.patch, format-patch commit **3401599e** on d843aef9.
sha256 **010529dcca4e67c78bff0e9e836df79fcbe488420b007af689000628c12cc2e6**, patch-id 66b4f8192e76. It replaces
9b7e0461 and 3e77f732.
- `ratioK[2]` on the turbine: each scroll's own ratio, written where its flow is worked, and reset with the gate's state.
- `nozzleFlow(k)` takes each scroll's share. The downpipe's one solve takes `nozzleFlowMean(n)`, the mean of the two
  scrolls' shares. The split gives each scroll its own area, the residual spread by those areas (equal areas give the
  old 0.5 exactly). The compound's first turbine takes the share per scroll too.
- **N3's swap is a case of the law's own**, beside the shares case: `boost: a twin-scroll turbine's flow does not depend
  on which scroll holds which pressure` (TurboTest.cpp, [boost][turbo][stage]), N3's three pairs within 0.2 %.
  - On the mend: equal to every printed digit (0.06315 / 0.06315, 0.06057 / 0.06057, 0.08592 / 0.08592 kg/s).
  - On 98ce32f9's law: 0.05966 / 0.06664, 0.05685 / 0.06427, 0.08232 / 0.08953. That is 11 to 13 % apart, so 3 of 3
    fail, as N3 found.
  - The shares case is unchanged: 0.685 / 0.885 / 0.974.
- **The vanes** (VER-G, LOW to MEDIUM): with vanes the stator shuts and a real rotor does not, so k should grow as
  1.5 / opening; at 0.3 open the pair passes 0.99 of an orifice where the law gives 0.915. **Said, not mended**: in the
  code's comment and in docs/models/boost.md. The held 2.0 shows little (VER-G: 215.6 / 223.0 / 217.0 kPa before the
  turbine at 1500). It bears on the vane diesels' large cycles, which stay on the list as their own item; it is mended
  there if the law is to be trusted for them.
- **Identities by [.simhash]:** against the filed law, exactly the five twin-scroll builds move (turbo four, first.json,
  straight-six, flat-plane, hot vee). Against main it is still exactly the 24 Machine-model turbos, and the other 143
  are bit-identical.
- **The whole tier on the mended tree** (05:49 UTC): **1045 of 1047**, the ten null tests green, every `boost.*` and
  `calibration.boost.*` green (GateTest:81 among them). The two reds:
  - `host.sim.bakes`: EngineTest.cpp:1422 on five builds. Needs the bake.
  - `host.sim.cases`: :891 (first.json at 1503 rpm, 13.4 N m off its 224.7; needs re-measuring on the landed model
    and content). Also :636 and :637 (the top's boost hunting and its spread), red on this run and green on the
    filed-law run. That is C's coin, being narrowed by `c-hunt-census` (VER-G, 03:34); one run does not attribute it,
    and it is not counted for or against the law.

**What stood on the fault, read again on the mend** (predictions first, scratchpad mend/pred.txt, 05:14):

| | filed law | **mended** | prediction |
|---|---|---|---|
| GateTest:81, turbo four port ratio at 6500 | 1.73 (red) | **1.66 (green)** (shipped 1.70) | ~1.68: met |
| split, STAGE ALONE, 1500 below / above | 30.5 / 31.7 kPa | **29.2 / 29.9** | ~25: missed, it barely moves |
| 1750 | 120 (one state) | **120 (one state)** | "two states or lower": missed |
| 2000; t90 2000 / 2500 | 120; 6.8 / 3.8 s | **120; 7.2 / 3.8 s** | ~10 s: missed |
| split, BOTH, 2000 below; t90 2500 | 32.54 kPa, 256.88 N m; 23.30 s | **32.54, 256.88; 23.30 s** (to the digit) | unchanged: met |
| 3l's A40E at 1750, below | 373.21 N m | **373.21** (to the digit) | unchanged: met |
| census, flat-plane peak | 726 (−3.5 %) | **745 (−0.9 %)** | within 1 %: met |
| census, hot vee peak; threshold | 716 (−2.1 %); 2700 | **725 (−1.0 %); 2700** | within 1 %: met at the edge; back to 2400: missed |
| census, turbo four / first.json peak | 385 (−1.7 %) | **387 (−1.0 %)**, t90 6.5 s | |
| census, straight-six peak | 552 | **551 (−0.5 %)**, t90 6.5 s | |
| surge rows (swing, kPa): hot vee 2918 / 2445, flat-plane 2664, six 1991 / 2482 / 2973 | 28.6 / 13.1 / 15.4 / 6.8 / 5.9 / 9.3 | **27.7 / 13.1 / 15.7 / 6.4 / 6.0 / 10.4**, all still reverse | within the spread: met |

- **So:**
  - §3j's stage-alone row stands within 1.8 kPa and 0.4 s. The lead's "what the law is worth" to the owner does not move
    in substance.
  - §3j's both row and §3l's table are single-scroll on the model (fed as one, or single in content), so they are the
    same to the digit. 3l stands on the mended file.
  - **§3k's "the starved V8s lose top-end torque" was the fault, not the law**: on the mend they are within 1 % of
    shipped. GateTest:81 was the fault too.
  - The hot vee's 90 % crossing is still a step later (101.5 against 111.4 kPa at 2400; 44 against 30 at 2050): a
    knife edge on a starved twin scroll, as said.
- **Which shipped builds the fault touched:** only the five whose twin scroll is fed by one collector (none is truly fed
  on two scrolls). On them it gave the fed scroll the empty one's share. On a divided manifold, which the feed's patch
  keeps as two scrolls, it would act every pulse (VER-G: the turbo four divided, at 3000, 20 s in: 44.9 / 66.6 / 101.8
  kPa). No shipped build has one today.
- **The feed's patch (903f29a4) and the stage law conflict in one hunk** (the scrolls' split). The refile of the feed
  comes after the law, rebased on it; the sims used here (sp/simB5M) carry that hand-merge.

## 3n. P's COLUMN: the time to within 2 % of the settled level, on the mended law, the settles pressed and not (06:24 UTC; the lead's 04:06 and 04:37)

**Set-up:** P's thirteen cells (p-bake-steady.md §3t). Each is held 400 s at full pedal from a warm start (the
application's), on shipped sim/ and on the mended stage law (3401599e), with the heat settles pressed at 3 and 5 s and
without, so 52 runs.
- The probe (local, not filed: scratchpad hunt/n2phi8.patch) writes 1 s means of the boost, the torque, the turbine's
  inlet temperature, the shaft and the exhaust's walls over the whole hold.
- "Settled" is the mean over 380 to 400 s. The time is when every later 1 s mean stays within 2 % of it. A second
  column takes 10 s means, for cells whose 1 s means wander.
- Predictions first (scratchpad slow/pred.txt, 05:07, re-stated 05:52).

| cell | shipped, not pressed | **stage law, not pressed** | shipped, pressed | **stage law, pressed** | the climb (torque, N m: 14-24 s → settled; wall K: 20 s → settled), stage law not pressed |
|---|---|---|---|---|---|
| turbo four 1786 | 205 s (208) | **47 s (49)** | 49 s (55) | **10 s (17)** | 288 → 379 at 120 kPa; 470 → 833 K (shipped: 249 → 381) |
| three-cylinder 2486 | 181 s (177) | **72 s (76)** | 9 s (16) | **8 s (15)** | 139 → 175 at 100 kPa; 486 → 854 K (shipped: 125 → 145 at 55 kPa) |
| hot vee 1786 | 91 s (94) | **133 s (135)** | 7 s (14) | **8 s (15)** | 413 → 446 at 29 kPa; 438 → 748 K |
| hot vee 2571 | 229 s (15) | **326 s (14)** | 22 s (26) | **23 s (26)** | 648 → 647 at 111 kPa: 1 s means wander about 2 % |
| flat-plane 1958 | 56 s (61) | **72 s (76)** | 7 s (14) | **7 s (14)** | 338 → 351 at 17 kPa; 450 → 726 K |
| inline five 2000 | 71 s (66) | **77 s (76)** | 6 s (13) | **6 s (13)** | 201 → 210 at 16 kPa; 444 → 725 K |
| kei 2500 | 71 s (74) | **79 s (77)** | 5 s (12) | **6 s (13)** | 64 → 67 at 21 kPa; 434 → 719 K |
| V6 1673 | 48 s (49) | **71 s (74)** | 6 s (13) | **6 s (14)** | 413 → 430 at 27 kPa; 449 → 750 K |
| V6 2343 | 20 s (20) | **15 s (19)** | 15 s (21) | **15 s (19)** | 629 → 620 at 100 kPa |
| three-cylinder 1743 | 29 s (17) | **40 s (41)** | 5 s (12) | **5 s (12)** | 105 → 108 at 17 kPa |
| boxer 1816 | 7 s (13) | **7 s (14)** | 5 s (12) | **6 s (12)** | 183 → 185 at 8 kPa |
| straight-six 1833 | 400 s (349) | **>400 s (371)** | >400 s (323) | **386 s (344)** | 449 → 527 at 92 kPa, still moving at 400 s |
| straight-six 2623 | 369 s (25) | **399 s (28)** | 392 s (34) | **395 s (305)** | 532 → 521 at 100 kPa, 1 s means wander |

(Times on 1 s means; on 10 s means in brackets.)

**What it answers (the lead's question: is a climb of minutes itself right?):**
- **The minutes are the exhaust's walls warming.** In every slow cell the wall goes from about 430 to 480 K at 20 s
  to 690 to 920 K by the end. With the walls' heat settled (pressed), every cell but the straight-six is within 2 %
  in 5 to 23 s, on either law. C's measure (most of such a climb is the walls) holds for all eleven, on the mended law
  too.
- **The size of the climb is the turbine's, not the walls'.** Where the shaft is clear of its threshold the walls are
  worth 2 to 8 %, the few per cent the lead expected (the hot vee 1786 +8 %, the flat-plane +4 %, the five +4 %, the
  kei +5 %, the V6 +4 %). Where the shaft sits on a knife edge the walls' slow heat tips it across: shipped's turbo four
  at 1786 (+53 %, the starved twin scroll's upper state) and the three-cylinder at 2486 (+16 %, short of its target).
- **On the mended law the two large ones shrink:**
  - the turbo four at 1786 settles in 47 s (205 shipped), and in 10 s pressed (49 shipped);
  - the three-cylinder at 2486 reaches its 100 kPa target in 72 s (shipped never does: 55 kPa), 8 s pressed.
- **Is a minute right?** A real exhaust manifold taken from light load to full load heats over a minute or two; a
  few per cent of torque riding on it is real. A 50 % climb over minutes is not: that was a shaft on a knife edge.
  On the mended law the largest climbs are the turbo four's at 1786 (+32 %, in 47 s) and the three-cylinder's at 2486
  (+26 %, in 72 s), both rising to their targets with the walls; pressed, both are seconds. So the wall is all of the
  minutes, and the knife edge is most of the size.
- **Still minutes, pressed, on the mended law: only the straight-six** (1833: 386 s; 2623: 10 s means at 305 s).
  - Its torque wanders with its walls already warm (783 to 806 K at 1833, pressed), and its boost moves 92 → 93 kPa.
  - That is S1's lost charges (P: "the phase moving, charges missed"; s1-cam-events.md), not the turbine: with S1's
    patch it is read again.
- **Wanderers:** the hot vee 2571's and the six 2623's 1 s means move about ±2 % for the whole hold. Their 10 s means
  are settled in 14 to 28 s (the six pressed on the mended law 305 s: S1 again). So the 1 s criterion overstates
  them, and the 10 s column is the one to read there.

**Against the predictions:**
- Pressed, within 15 s on both laws: met on eleven of thirteen on 1 s means (the hot vee 2571 takes 22 to 23 s; the six
  never), and on every cell but the six on 10 s means (12 to 26 s).
- Not pressed, the slow cells stay slow on the mended law: met (47 to 133 s), except the three-cylinder 2486, which
  falls from 181 to 72 s.
- The turbo four within 60 s not pressed: met (47 s).
- "If a cell still takes minutes pressed, name what moves": the six, S1's phase.

**For the census and the bake:** the stage law's census figures above are read at 6 s settles from below (census.py),
not held: they are early readings in exactly these cells. Read pressed, the same figures are within 2 % in 15 s on the
mended law, so a census or a bake read with the walls' heat settled is honest at these cells. One not pressed is not,
until about 80 s (and on the six, after S1's patch).

## 3o. THE FEED REFILED OVER THE STAGE LAW: a five-patch series, one more fault found on the way (08:12 UTC; the lead's 05:55)

**The series, applied in this order on d843aef9** (each checked to apply in turn on a clean tree, and the result's sim/
equal to the worktree's that was tested):

| order | file | commit | what | sha256 | patch-id |
|---|---|---|---|---|---|
| 1 | n2-stage-law.patch | 3401599e | the stage law (VER-G: GO) | 010529dc…2cc2e6 | 66b4f8192e76 |
| 2 | n2-scroll-feed.patch | da0df28f | the feed, rebased on the law; its cases | a5d419af…aa17609 | 7f7e941af5e2 |
| 3 | n2-stage-split-case.patch | 1efab77e | the law's per-scroll split, held by a case (tests only) | 6b9be387…b848d8 | 119dce7de8e9 |
| 4 | n2-scroll-feed-ui.patch | d6494d3b | AIR's words for bit 256 (ui and tests/ui) | 701b7a6d…22a183 | cda6f536e480 |
| 5 | n2-scroll-feed-apply.patch | fac7ef8f | an apply in place keeps the fed scroll count | b3d36e13…8f58eda | ad6bfbb34ca6 |

The full sums are in the files' own sha256; these columns are their first and last digits. They replace 903f29a4 and
53cd65ab (the feed on 69d3ff74).

**2. The feed, rebased:**
- Its one conflict with the law, the scrolls' split, is taken by hand. Each fed scroll has its own nozzle at its own
  share. The solve uses `nozzleFlowMean(scr[t])`, the fed count.
- When the feed changes a turbo's count, the second scroll's ratio follows the first, so none is left behind (VER-G's
  LOW).
- **VER-G's MEDIUM, a case with one turbo:** the turbo four as shipped (two scrolls on one collector) against itself
  asked for one, at 4500 rpm. It warns 256, and reads 364.3 against 364.3 N m.
  - The break, `layout != BOOST_ONE` taken out of the rule (in its two places), fails this case and only it (two
    checks).
- **VER-G's LOW, a quad:** no build in the content is one, so a made case. The hot vee as four turbos, two a bank,
  asked for twin scrolls, warns and runs within 1 % of its single-scroll self (540.0 / 539.6 N m).
  - The break, `BOOST_QUAD` taken out, fails this case and only it.
- **The other LOWs, a line each:**
  - Compound: no build is compound, and the feed's rule leaves compound out. The law's per-scroll share in the
    compound's first turbine is coded but no case drives it. Owed if a compound build is added.
  - Sequential: three builds, all single scroll. The rule leaves it out, and two scrolls on a sequential pair are not
    expressible in the content.
  - The housing's volume left at half: it moves torque by under 1 % (VER-G), under the cases' 1 %. It is kept by series
    5's identity (an edit in place now equal to before, below). No case of its own.

**3. The law's per-scroll split** (VER-G's LOW: each scroll given the OTHER's share passes the swap):
`boost: each scroll of a twin-scroll turbine takes its own share of the stage`. The two scrolls' split, held apart,
is measured against the ratio of their own flows, each scroll alone.
- First measured: scroll 0's own flow is NOT independent of its fellow's pressure on this model, even on the mend.
  The one solve at the scrolls' mean state spreads its residual by area (machine.fm's twin scroll, older than the
  law): +2 to +15 %. So VER-G's first suggestion would not have held here.
- Measured instead:

| pair (bar over) | the mend | the other's share | one orifice for both | the residual in halves |
|---|---|---|---|---|
| 1.0 and 0.5: split over own-flow ratio | **1.009** | 0.894 | 0.969 | 1.008 |
| 1.0 and 0.1 | **0.885** | 0.671 | 0.852 | 0.872 |

- The case holds the first within 2 % and the second over 0.80. The other's share fails both, and one orifice fails
  the first.
- **The residual in halves moves the split under 1 %**, inside the solve's own spread. No case separates it; it is kept
  by equal areas giving 0.5 exactly. Said in the case's comment.

**5. ONE MORE FAULT, found by the tier on the stack, and mended:**
- An edit in place (`geometry in place: a larger bore at idle makes nothing over its null in the high band`,
  tests/sim/core/GeometryInPlaceTest.cpp:668) runs `apply()`. On the feed, apply put a fed-as-one turbo back on the
  spec's two scrolls and halved its housing. The next sample's feed took it back to one: a hop, a step in the sound.
- first.json's step against its null:

| tree | the step |
|---|---|
| main | 1.18 |
| the law alone | 1.26 |
| the feed alone | 1.32 |
| **the feed with the law: RED, 1.53** (the bound is 1.5) | 1.53 |
| **with series 5** | **1.33** |

- The result repeats to the digit. It is neither my ratio copy nor the law's reset (each taken out: still 1.53).
- The mend: an apply that changes no scroll count, layout or turbo count keeps the fed count, and sizes the housing to it.
- It also moves the dyno's held points, which write in place. The V6 and the turbo four asked for twin scrolls now
  equal their single-scroll selves to the digit (before: 641.6 against 640.2 N m; 364.6 against 364.3).
  **So §3l's tops (tee-dyno, on sp/simB5M without series 5) may each be off by up to about 0.2 %.** The held low points
  (no presses, no edits) are not touched.
- Its case is the existing core case, which caught it.

**Identities by [.simhash]:** the stack against the law moves exactly the five twin-scroll builds (turbo four,
first.json, straight-six, flat-plane, hot vee). Against main it is the same 24 Machine-model turbos as the law alone.

**The whole tier on the stack** (08:08 UTC; a first run was void, because the sim was edited under it): **1044 of 1047**.
The ten null tests are green, every `boost.*` is green, and the bore case is green. The reds are the landing's own:
- `calibration.boost.warn`: GateTest.cpp:239, the turbo four's mismatch 256 for 0. Needs the content (single scroll).
- `host.sim.bakes`: needs the bake.
- `host.sim.cases`: :891, first.json at 1503 rpm, 19.7 N m off; it needs re-measuring with the landing. :636 and :637
  are C's coin.

## 3p. THE OTHER THREE AND THE KEI, in both forms, on the mended model (08:27 UTC; the lead's 05:05 (4))

**Set-up.** The candidates differ from shipped in the turbine only. All are at η 0.75 (sourced, §3f).
- **(i) nothing chosen:** the model's matched area on the source's turbo arrangement.
  - The two V8s are on their sources' divided manifolds, both scrolls fed (§2: AMG's 1+4 / 2+3 for the hot vee; for
    the flat-plane, the pairs §3b used).
  - The six has two mono-scroll turbos (BMW S55 / S58).
  - The kei is as shipped (single scroll).
- **(ii) an A/R swept.**
- Shipped is beside them, on today's model.
- Low speeds: held 300 s from below and from above, warm start, no presses (sp/simB5M, the feed with the law).
- Tops: tee-dyno, 20 s steps, on the fixed stack (feed2wt/sim, series 1 to 5).
- Time to 90 % of target: from rest at an on-boost speed, 60 s runs.
- Predictions first (rm3/pred.txt, 05:54 and 08:18).

N m (kPa in brackets at the low speeds; below / above where they differ by over 1 %).

**Flat-plane twin turbo** (its class, as its note says: 760 to 800 N m from 3000 to 5750 rpm; 450 to 530 kW at 7500
to 8000):

| rpm | shipped | **(i) divided, matched** | A/R 0.40 | 0.50 | 0.60 |
|---|---|---|---|---|---|
| 2000 | 357 (15) | **479 (28)** | 563 / 536 (55 / 49) | 482 (30) | 474 (26) |
| 2500 | 567 (73) | **622 (75)** | 632 (108) | 665 / 613 (94 / 77) | 545 (47) |
| 3000 | 652 (121) | **760 (130)** | 647 | 756 | 766 |
| 4000 | 731 | **793** | 714 | 776 | 804 |
| 5000 | 723 | **751** | 706 | 743 | 771 |
| 6000 | 683 | **714** | 669 | 705 | 732 |
| 7600 | 650 (517 kW) | **684 (544 kW)** | 649 | 677 | 697 |
| t90 at 3000 | 4.4 s | **5.6 s** | 3.8 s | 5.0 s | 12.0 s |

- **(i) lands IN the class with nothing chosen:** 760 at 3000, 793 at 4000, 751 at 5000 (1 % under), and 544 kW at
  7600 (3 % over the class's top). Shipped is 14 % under at 3000.
- So for the flat-plane no A/R needs choosing. (ii) changes nothing worth having: 0.40 costs 15 % at 3000, and 0.60
  is slower to boost.

**Hot vee** (its class: 700 to 850 N m from 2000 to 4500; 350 to 470 kW at 5500 to 6500):

| rpm | shipped | **(i) divided, matched** | A/R 0.35 | 0.40 | 0.45 |
|---|---|---|---|---|---|
| 1750 | 413 (19) | **423 (24)** | 400 (28) | 410 (26) | 422 (26) |
| 2000 | 512 / 523 (43 / 46) | **463 (34)** | 479 / 460 (53 / 48) | 451 / 444 | 454 (35) |
| 2500 | 651 (109) | **582 (76)** | 595 (108) | 600 (101) | 645 (108) |
| 3000 | 730 | **726** | 682 | 699 | 707 |
| 4500 | 715 | **725** | 690 | 704 | 715 |
| 5500 | 690 (397 kW) | **708 (408 kW)** | 663 | 682 | 696 |
| 6500 | 640 (436 kW) | **663 (451 kW)** | 620 | 637 | 651 |
| t90 at 2500 | 7.5 s | **none in 60 s** | 6.8 s | 30.8 s | none |

- (i) is in the class from 3000 to 6500, by torque and by power.
- **At 2000 no candidate reaches the class's 700** (451 to 479). Shipped's 512 to 523 came from the starved half
  scroll, as on the four.
- A smaller A/R brings the boost no earlier at 2000 and costs 5 to 7 % at the top. On this model the hot vee's low end is
  short whatever the housing, like the four's at 1500.
- (ii) has no candidate that is nearer the class overall than (i). Choosing one would trade the top for nothing at
  2000.

**Straight-six** (the source kind: BMW S55, two mono-scroll turbos, 550 N m from 1850 to 5500, 317 kW from 5500 to 7300;
its note's class 450 to 600):

| rpm | shipped (two twin scrolls, starved) | **(i) two mono-scroll, matched** | A/R 0.40 | 0.45 | 0.50 |
|---|---|---|---|---|---|
| 1500 | 377 (25) | **351 / 359 (17 / 18)** | 363 / 372 (21 / 23) | 352 / 359 | 345 / 351 |
| 1850 | 498 (75) | **406 (35)** | 456 / 464 (56 / 58) | 404 (35) | 380 (26) |
| 2500 | 535 (100) | **543 (100)** | 536 | 544 | 550 |
| 3000 | 557 | **578** | 559 | 575 | 576 |
| 4500 | 496 | **523** | 503 | 522 | 537 |
| 5500 | 457 (263 kW) | **479 (276 kW)** | 466 | 478 | 488 |
| 6500 | 445 | **469 (319 kW)** | 458 | 468 | 477 |
| t90 at 2500 | 4.4 s | **6.3 s** | 4.6 s | 6.3 s | 35.3 s |

- (i) is in the note's class from 2500 up, and within about 5 % of the S55's 550 at 2500 to 4500. It is 13 % under at 5500:
  the content's 100 kPa target, judgement, is the limit there, not the turbine.
- (i) reads 26 % under the S55 at 1850. A/R 0.40 gets 456 to 464 there, at a 1 to 3 % cost above 3000.
- **The six's low speeds carry S1's lost charges** (§3n: it never settles at 1833). Its low-end figures are read
  again after S1's patch, before either form is chosen for it.

**Kei** (the K6A kind, its note: 47 kW (the class's 64 PS cap) at 6500 rpm, 103 to 108 N m at 3500):

| rpm | shipped | **(i) matched (as shipped, single scroll)** | A/R 0.30 | 0.35 | 0.40 |
|---|---|---|---|---|---|
| 2500 | 64 (16) | **68 (23)** | 73 (32) | 67 (22) | 64 (16) |
| 3000 | 75 (32) | **90 (58)** | 93 (65) | 84 (48) | 74 (30) |
| 3500 | 93 (65) | **93 (65)** | 92 | 93 | 94 |
| 4500 | 89 (55) | **89** | 87 | 89 | 90 |
| 5500 | 71 | **70** | 69 | 70 | 71 |
| 6500 | 64 (43.6 kW) | **63 (42.9 kW)** | 63 | 64 | 65 |
| t90 at 3500 | 34.9 s | **3.8 s** | 2.9 s | 4.5 s | 57.7 s |

- (i) is the same as shipped from 3500 up and much quicker: 3.8 s to boost at 3500, against 34.9. That is the stage law
  on the kei's small turbine.
- At 3500, every candidate is 10 to 14 % under the source's 103 to 108, at the content's 65 kPa target (its note:
  "0.65 bar"). At 6500 it is 9 % under 47 kW. **The limit is the target and the ECU's taper, content, not the turbine.**

**Against the predictions:**
- The flat-plane: (i) later than shipped, MISSED: it is earlier, because the divided manifold feeds both scrolls. Its
  top is not within 3 % of shipped: (i) is 4 to 9 % OVER.
- The hot vee: "(i) nearer shipped than the four's M75": met at the top; at 2000 it is 10 % under shipped.
- The six: (i) later than shipped below 2500, met; within 3 % above 3000, MISSED: 4 to 5 % over.
- The kei: (i) within 3 % of shipped everywhere, met from 3500 up; its low end earlier, met (3000: 90 against 75).
- Tops, a smaller A/R costing 2 to 6 %: met for the six (1 to 3 %); the hot vee 1 to 7 %. The flat-plane's 0.40
  costs 6 to 15 %.

**The owner's table for these three and the kei, read in one line each** (the choice of principle is the owner's, as
for the four):
- **flat-plane:** (i) is the answer: in its class with nothing chosen.
- **hot vee:** (i): in its class from 3000. The 2000 shortfall is the model's low end, as on the four, and no housing
  fixes it.
- **six:** (i), or (ii) at A/R 0.40 for its low end. Either waits on S1.
- **kei:** (i), as shipped with the law. Its gap to the source is its content's target.

## 3q. A40E's SOUND against shipped (08:29 UTC; the lead's 05:05 (3))

**Set-up:**
- tee-render, the scenarios idle-warm and combo/pull. Shipped is on today's sim; A40E and M75 are on the fixed stack
  (feed2wt/sim).
- The whole file's RMS is taken after its first 0.5 s, with Welch band powers (0.5 s Hann segments) and the band
  ratios by power: mid 500 to 2000 Hz over low 50 to 500; high 2 to 8 kHz over low.
- These are not §3d's bands, so §3d's 0.107 and 16.2 are not comparable. Shipped is re-rendered here beside them.
- Prediction first (scratchpad snd/pred.txt, 08:28).

| | idle rms | idle high/low | pull rms | pull mid/low | pull high/low |
|---|---|---|---|---|---|
| shipped | −36.51 dBFS | 0.000043 | −31.35 dBFS | 0.234 | 0.238 |
| **A40E** (A/R 0.40, η 0.75, the mended model) | **−35.35 (+1.2 dB)** | 0.000069 | **−30.27 (+1.1 dB)** | 0.286 | **0.507 (×2.1)** |
| M75 (the model's match, η 0.75) | −34.97 (+1.5) | 0.000053 | −29.64 (+1.7) | 0.213 | 0.376 (×1.6) |

- **What the person hears with A40E:** about 1 dB louder at idle and in the pull. The pull is clearly brighter: twice the
  power from 2 to 8 kHz against the low band. That is a turbine fed by all four pulses through one scroll, as §3d
  found for the 0.45 match (+1.6 / +2.3 dB, brighter).
- The idle has almost nothing above 500 Hz in any of the three; its brightness figure is not a difference to hear.
- **Against the prediction:** idle within 1 dB, missed by 0.2 (+1.2). The pull 1 to 3 dB louder and brighter: met.
- The files are in the scratchpad (snd/SHIP-*.wav, snd/A40E-*.wav, snd/M75-*.wav; 48 kHz float). They are not in
  the repository; the owner can be sent them on request.
- Not measured: X's meter on these files, and the cut's hardness (item 4).

## 4. What waits on this

- Patch (a) (kFace 0.17 and the springs) waits for the mend, then is measured again with the rule's springs. Its base
  case passes on all ten, or the rule is wrong (the lead, 22:20).
- (b) does not wait.
- Everything measured tonight on these four engines (the turbo four's two states at 1733, its tip-ins, the twins' two
  states at their tops, P's bake and the tail-bore residuals: G) was read on half a turbine.

## 5. The ECU at low speed (one paragraph, the lead's 22:28)

Read in the code, as fact:
- **The target:** the model's ECU asks for the boost from the build's boost map, by speed and gear (ecu1.fm:203). A
  build with the map on its formula gets the build's one level at every speed (maps.fm:66-68). Any low-speed taper
  is therefore the content's map; the ECU has no taper of its own.
- **Over-boost:** a fuel cut once the boost has stood over the over-boost level (ecu1.fm:213-224).
- **Knock:** nothing pulls boost on long knock retard. The retard acts on the spark alone.
- C measured that the shipped table's 14.6 degrees at 1733 rpm is the knock control's own equilibrium, not
  saturation. So no boost pull is needed to explain tonight's finding. An ECU that pulls boost on retard would be a
  question for the owner.
