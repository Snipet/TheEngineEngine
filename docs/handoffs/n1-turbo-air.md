# N1: "with a turbo the engine is much quieter, overpowered by an air sound" (the owner's report, 31 Dec)

Asked by the lead at 09:51 UTC: measure it before anyone mends it, and write the predictions first. Measured 09:54 to
10:46 UTC (by `date -u`). **No mend is proposed here: the lead rules first.**

## In short

**THE CAUSE IS FOUND (N3, 31 Dec, `n3-turbine-loss.md` sections 6 to 8), and it is neither the air nor the turbine:** the exhaust's
pipes are reckoned at the outside's pressure also before the turbine, where the gas is over twice as dense, so the
pulse is born 5 to 6 dB too weak. N3 confirms the 14 dB below by another road. G writes the mend; this page's table is
to be read again on it.


- **The air voices are not loud. The engine got quiet.** In the driver's seat, floored, the turbo's air voices on
  first.json are each −48 to −50 dB(A). That is some 10 dB under the same engine's own intake without its turbo
  (−38.8). What changed is the exhaust: its firing tone (the 125 Hz band) falls 14 dB under full load and 8 dB at
  part pedal. The cabin passes mostly that band, so the engine heard in the seat falls 9 to 13 dB, and the air voices
  are left standing over it.
- **Where an air voice stands over the exhaust, on main:** in the driver's seat, floored, on the one-turbo small
  engines. On first.json the compressor inlet is +5.4 dB(A), the intake +4.3 and the whistle +3.3. On the three
  they are +6.6, +5.9 and +6.5. In the engine bay the whistle stands +7.4 to +11.4 over the exhaust on four builds. At
  the Tailpipe (the default camera) no air voice comes within 9 dB of the exhaust on any build.
- **N4's turbo stack, as the owner chose it, takes back 5 to 6 dB at the driver** on the four, the six and the vee:
  - The four's air voices then tie its exhaust rather than stand over it.
  - The three, on today's pipes, does not move: its whistle is still 4.5 over.
  - At the Tailpipe the stack raises the four's exhaust hiss (1 to 8 kHz) by 4 to 7 dB.
- **1d41b0ad's balance is main's when floored** (within 0.6 dB). At part pedal and at the lift its turbo sources
  differ by build, mostly quieter (section 4).

## How it was measured

- **The tree:** `main` b8aa4a4a, with a scratch switch, never filed: `spec.sound.solo` plays one source into the
  listener and silences the rest (`probes/n1-turbo-air/solo-switch.diff.txt`). The sources:
  - 1, the exhaust (its tails and the headers' walls);
  - 2, the intake (and its mouth);
  - 3, the mechanics (valvetrain, block, combustion);
  - 4, the compressor inlet: Boost's `outInlet` less the whistle, which is the inlet's flow pulsing and its rush;
  - 5, the whistle and the blades' passing;
  - 6, a blow-off valve to the air;
  - 7, anti-lag's bangs and a blower's case;
  - 8, the voices but the gate;
  - 9, the gate;
  - 11, nothing. In the driver's seat this leaves the cabin's boom, which rides every take and is subtracted out
    (read "<bm" where a source is not 1 dB over it).
  - In sim/boost/machine.fm one line keeps the whistle apart (`outWhistle`).
- **The scenario** is one take of 28.5 s, warm, on the engine dyno. The levels are read in four windows:
  - idle, 5 to 8 s;
  - 3000 rpm at pedal 0.3, 12 to 15 s;
  - floored from 2500 to 5500 rpm, 19 to 25 s;
  - the lift at 5500 rpm, 25.6 to 27.5 s.
- **The builds** as shipped: Places, true levels, the Field. The places are the Tailpipe camera, the Engine bay and
  the Driver's seat.
- **Levels:** dB(A) re full scale, by the power over the window, both channels (IEC 61672 A-weighting, 0 dB at 1 kHz).
  The bands are octaves, unweighted.
- **"The same engine without its turbo":** first.json with `boost.kind` 0, its pipes as they are. At pedal 0.3 it
  makes 117 N m to the turbo's 215, so **first.json at pedal 0.21 (118 N m) is the same-load pair.**
- **Renders:** `tee-render --build`, 512 takes kept. Rendered audio stays in the scratch directory and is never
  committed. Scripts: `probes/n1-turbo-air/`. One draw a cell: no spread was measured.
- **The output's limiter acted in 15 takes,** all of the flat-plane (Tailpipe and Engine bay, up to 3.9 dB) and the
  hot vee (Engine bay, the mix and the inlet alone, up to 4.0 dB). Those cells read low by up to that much. It never
  acted on first.json, the six or the three, nor in any Driver's seat take.
- **Data:** `data/n1-turbo-air/`, one table a tree, and the bands.

## (1) Each source alone, floored and at part pedal (main)

dB(A) re full scale. "Air over exh" is the loudest of the intake and the turbo's own sources, less the exhaust alone.

| build | place | part: exhaust / loudest air | floored: exhaust / inlet / whistle / intake | floored: air over exh |
|---|---|---|---|---|
| first.json | Tailpipe | −45.8 / whistle −55.7 | −33.8 / −55.9 / −50.1 / −66.7 | −16.3 |
| first.json | Engine bay | −46.0 / whistle −37.5 | −41.5 / −39.2 / −34.2 / −39.7 | **+7.4** |
| first.json | **Driver** | −53.5 / whistle −53.1 | **−53.0 / −47.6 / −49.7 / −48.7** | **+5.4** |
| twin-turbo six | Driver | −43.1 / rush −55.3 | −44.3 / −53.0 / −50.5 / −57.2 | −6.2 |
| hot vee | Driver | −46.8 / rush −51.5 | −45.4 / −58.9 / −48.7 / −55.0 | −3.3 |
| flat-plane 3.9 | Driver | −29.6 / whistle −54.5 | −28.0 / −52.4 / −42.7 / −43.2 | −14.8 |
| the three | **Driver** | −56.5 / whistle −57.6 | **−58.9 / −52.3 / −52.4 / −53.0** | **+6.6** |
| the three | Engine bay | −45.8 / whistle −43.2 | −41.2 / −41.1 / −32.3 / −43.9 | **+8.9** |

- **At idle** the turbo's sources stay 14 dB or more under the exhaust (the six's inlet in the engine bay is the
  nearest). In the seat they are under the boom and not read. In the engine bay the mechanics lead the exhaust.
- **At the lift** the exhaust leads everywhere but the vee's and the three's engine bay (whistle +4.3 and +2.2).
- **The blow-off valve** is never heard: first.json's recirculates (`blowOffKind` Recirculating), and its breath is in
  the inlet's voice.
- **The voices** (gearbox, front, head, tank) and the gate stay 26 dB and more under the exhaust, but for the voices in
  the engine bay at idle, where they stand up to 8.9 dB over it.
- **What the "inlet" voice is:** most of its A-weighted level in the seat is the 125 to 250 Hz bands (−35.2 and
  −42.8 unweighted). That is the engine's pulsing come out of the compressor's inlet, not a hiss. The whistle's is
  its 2 kHz band.

## (2) How much quieter the engine is with its turbo (first.json, main)

The exhaust alone, dB(A); and the whole mix.

| | Tailpipe | Engine bay | Driver |
|---|---|---|---|
| 3000 rpm, **the same load** (118 against 117 N m): the exhaust, turbo / without | −47.2 / −40.4: **6.8 quieter** | −48.6 / −46.2: 2.4 | −53.1 / −44.1: **9.0** |
| 3000 rpm, the same pedal (215 against 117 N m) | −45.8 / −40.4: 5.4 | −46.0 / −46.2: 0 | −53.5 / −44.1: 9.4 |
| floored, the same speeds (some 330 against 155 N m) | −33.8 / −35.2: **1.4 louder** | −41.5 / −40.4: 1.1 | −53.0 / −40.1: **12.9 quieter** |
| the whole mix floored, turbo / without | −33.8 / −35.2 | −33.2 / −32.6 | −42.1 / −38.5: 3.6 quieter |

**By band** (the exhaust alone, floored, at the Tailpipe, `data/n1-turbo-air/bands-exhaust-alone.txt`):
- The 125 Hz band, where a four's firing sits at these speeds, is −41.0 with the turbo and −27.0 without: **14 dB
  less.**
- The 1 to 8 kHz bands are 2 to 4 dB MORE with the turbo: the flow's noise, at twice the air.
- At part pedal the 125 Hz band is 8 dB less.
- The cabin passes the low bands and stops the high (in the seat the exhaust's 2 kHz band lies 36 dB under the
  Tailpipe's, its 125 Hz band within 1). So the seat hears the firing tone's loss and not the hiss's gain.

## (3) Against the world (what I read, and what only as an extract)

- **The turbine as a silencer, overall:** the US Army Corps of Engineers' criteria (UFC 3-450-02, its engine-exhaust
  section) count an engine's turbocharger as about 6 dB off its unmuffled exhaust. That is a design convention, not a
  measurement. I saw only a search engine's extract of the page.
- **The turbine's measured transmission loss:** Rämmal and Åbom (SAE 2010-01-1424; N3's
  correction: I had it as Peat's) measured it on a passenger car's turbine, both ways, across operating points. Ruppert et al. (SAE 2019-01-1488) put the low
  frequencies' loss on impedance changes that grow with the mass flow and the pressure ratio. **I saw only their
  abstracts, and no figures.** So the direction of our full-load result (more loss at more flow) has a source of the
  kind; its size, 14 dB at the firing tone, has none yet.
- **A turbo's own noise in the cabin:** the whoosh is broadband, mainly at tip-in near surge (SAE 2009-01-2053,
  abstract). A 2024 service bulletin published by NHTSA (MC-11011242-0001) calls a turbo heard in the interior normal
  "in rare cases". Both are extracts only. Neither gives a level against the engine's orders.
- **L's census method** (`l-gain-census.md`) was not needed for levels: these are true levels at one staging, read
  the same way for every take. **The voices' levels as set:**
  - F's `sim/boost/sound.fm` sets them beside the reference's (whistle 0.09, rush 0.15, blow-off 0.35), and says
    "nobody here has heard them".
  - L's listener weakens a turbo engine's intake by 0.35 (−9 dB), and fits the turbo's strength at +2 dB.
  - `d-vehsound-level.md` is the vehicle's own noises, not the turbo's.

**So against the convention:**
- At the same load at the Tailpipe our turbine takes 6.8 dB, in line with the 6.
- At full load it takes nothing overall at the Tailpipe, but 14 dB from the firing tone. That is the one figure here
  with no source, and it is the one the owner hears.

## (4) 1d41b0ad and N4's turbo stack

- **1d41b0ad** (`data/n1-turbo-air/1d41b0ad.txt`, the same switch applied):
  - **floored** it reads as main within 0.6 dB in every cell of the mix, the exhaust, the intake, the inlet and the
    whistle;
  - **at part pedal** first.json's turbo sources are 1.5 to 4.4 dB louder, and its exhaust at the Tailpipe 2.9 (−42.9
    against −45.8). The six's inlet is 5 to 6 dB quieter and the vee's 9 to 15;
  - **at the lift** the inlet and the whistle are quieter on every build, by up to 16 dB (the six's whistle).
- **N4's stack as the owner chose it:** the four and "Try first" at A/R 0.47, the vee 0.80, the three on today's
  pipes at 0.41. That is §40's files over 1d41b0ad by `git am`, with N4's trial bake (`wip-n4-trial-bake-47-80-41`),
  giving tree 183ba04e, `sim` 5cba88a8, `content` f180abb5 (N4's own figures). It was played by 1d41b0ad's
  tee-render, `--sim` and `--content` on that tree; the stack touches no host code.

| the exhaust alone, floored | main | the stack | without its turbo, the stack |
|---|---|---|---|
| first.json, Driver | −53.0 | **−47.7 (+5.3)** | −38.0 |
| first.json, Tailpipe | −33.8 | −29.2 (+4.6) | −35.0 |
| twin-turbo six, Driver | −44.3 | −38.0 (+6.3) | |
| hot vee, Driver | −45.4 | −39.6 (+5.8) | |
| the three, Driver | −58.9 | −57.0 (+1.9) | |

- **On the stack the four's air voices tie its exhaust in the seat** (the inlet −47.8, the exhaust −47.7), where on
  main they stood 5.4 over. The six and the vee lead their air by 12 and 9.5 dB. **The three is as it was:** its
  whistle 4.5 over in the seat, 8.6 over in the bay.
- **The turbine's cut of the four's firing tone, floored, is still 12 dB on the stack at the Tailpipe** (125 Hz:
  −37.5 against −25.5 without). What the stack adds at the Tailpipe is mostly the high bands: 2 to 8 kHz are 4 to 7
  dB over main's. So at the default camera the stack's four is louder by its hiss more than by its tone. That may be
  the owner's "air sound" there, and it is the exhaust's, not the turbo's voices.
- **The three's variant "louder in the engine bay by 10.7 dB(A)"** (the lead's 09:51): I did not find that figure on
  N4's page and did not play `n4-three-size-70`, which the owner did not choose.

## (5) The clips

Three clips went to the owner in N1's session as files, not committed. All are "Try first" in the driver's seat,
2500 rpm at 0.5 s, floored up to 5500 by 10.5 s, then a lift:
1. as shipped;
2. the same engine with its turbo taken off;
3. clip 1's exhaust alone.

## Predictions (09:54 UTC, before any run) against the results

- **P1, right.**
  - Driver: the inlet within 6 dB of the exhaust or over it: over, by 5.4.
  - Tailpipe: the exhaust leads by 6 or more: by 16.3.
  - Engine bay: the inlet voice leads the exhaust: the whistle by 7.4, the inlet by 2.3.
- **P2, half wrong.**
  - "No air voice within 10 dB of the exhaust at idle anywhere" holds for the turbo's own sources (14 dB and more
    under).
  - It does not hold for the intake in the engine bay (8.5 under on first.json, 6.8 on the three).
- **P3, right at part, wrong floored.** "3 to 8 dB louder without the turbine, at the Tailpipe":
  - at part pedal 5.4, and 6.8 at the same load;
  - floored it is 1.4 LOUDER with the turbine. Its hiss gains what its tone loses.
- **P4, right.** The voices and the gate stay 10 dB and more under everywhere but the engine bay.

## Proposal (N1's; the lead rules; no mend before)

1. **The figure to settle is the turbine's cut of the firing tone at full load: 12 to 14 dB** (the 125 Hz band,
   first.json, main and stack). Against it there is only the convention's 6 dB overall. Before anyone moves a level,
   the measured turbine transmission loss at the firing orders (Rämmal and Åbom's, SAE 2010-01-1424) should be
   read whole. If it is materially under 12 dB at full load, the housing's passage of the pulses is the law to mend,
   by the difference.
   - Whose file: N4's boost, `sim/boost/machine.fm` `housing()`, with G's exhaust where the pulses meet it.
   - The order: after N4's stack, which already gives back 5 to 6 dB of it.
2. **No air voice's level is shown wrong by these measures.**
   - With the inlet at ×0.35 (scratch), the four's whole mix in the seat floored moves only 1.9 dB, because the
     whistle and the intake stay.
   - The air voices sit 10 dB under the same engine's own intake without its turbo.
   - Lowering them would only make the turbo engine quieter still.
   - F's levels stay "not heard", as their file says.
3. **The three** (its pipes unchanged in the owner's choice) stays the case where the air leads in the seat (4.5 to
   6.6 dB): the same reading as item 1, once it is made.
4. **The stack's hiss at the Tailpipe** (+4 to 7 dB at 2 to 8 kHz on the four) is G's exhaust flow noise. Since the
   owner's words fit it at the default camera, it should be read before the stack lands. I have not read why it
   rises.
