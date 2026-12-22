# The diesel at idle: measured levels against petrol, what makes the sound, and the simulator's gap (N2)

Started 22 Dec 2026, 19:3x UTC by `date -u`, on the branch at the base sim 9be9960e. The lead's ask of 19:30: a
research page, no code. Sources are cited only when opened and read, each with what it measured and how. Nothing
here comes from a search's summary. Sections 2 to 6 filled at 19:4x UTC.

## 1. The simulator's 31 idles by source, as they stand (filed first, as asked)

Scenario p-idle-warm, 8-14 s, `tee-validate` with scratch targets. The mix's rms (the validator's level, dB), and each
source at the listener (`sound.srcLevel`, 0.4 s means averaged over the window, dB, before the cabin):
- tail 0 and tail 1: the tailpipes;
- intake: the intake's mouth;
- bay: the engine bay, shaded (valvetrain, block, headers' walls);
- bay open: the engine bay, carrying the turbo or supercharger, the starter and the combustion.

−200 means silent. The pickup reads as built; its other state, which 5 Pa of stated air or 0.1 s of the key's
release decides, is in brackets (docs/handoffs/n2-idle-surge.md).

| archetype | mix rms | tail 0 | tail 1 | intake | bay | bay open |
|---|---|---|---|---|---|---|
| air-cooled-flat-six-36 | −32.6 | −19.0 | −13.6 | −86.3 | −71.8 | −200 |
| big-block-74-pushrod-v8 | −29.8 | −14.5 | −9.1 | −96.9 | −90.0 | −200 |
| big-bore-70-pushrod-v8 | −25.0 | −7.4 | −1.9 | −97.8 | −90.3 | −200 |
| boxer-four-turbo-unequal | −35.1 | −21.5 | | −108.0 | −88.9 | −89.7 |
| **diesel-20-common-rail** | **−43.5** | −42.3 | | −59.3 | −84.4 | **−36.4** |
| economy-four-15 | −37.2 | −24.1 | | −100.3 | −88.6 | −200 |
| flat-plane-v8-39-twin-turbo | −27.7 | −13.0 | −7.6 | −106.6 | −72.3 | −89.6 |
| flat-plane-v8-45 | −25.4 | −8.3 | −2.6 | −92.2 | −70.0 | −200 |
| four-cam-v8-50 | −32.7 | −17.4 | −12.0 | −99.8 | −87.1 | −200 |
| hot-hatch-16-16v | −35.9 | −23.0 | | −100.7 | −88.3 | −200 |
| inline-five-turbo-rally | −30.7 | −13.5 | | −108.0 | −86.0 | −78.4 |
| kei-660-triple-turbo | −44.8 | −34.1 | | −109.5 | −87.5 | −90.6 |
| **pickup-diesel-67-inline-six** | **−42.7** (quiet state −53.1) | −47.6 | | −53.4 | −79.0 | **−32.4** (quiet −45.0) |
| pushrod-v6-38 | −34.0 | −21.7 | −16.4 | −97.6 | −91.7 | −200 |
| rotary-twin-13 | −42.3 | −31.4 | | −110.5 | −77.1 | −91.4 |
| rotary-twin-na-side-port | −30.7 | −12.0 | | −101.0 | −74.9 | −200 |
| small-block-57-carb | −36.3 | −22.8 | | −100.7 | −91.0 | −200 |
| straight-six-32-high-rev | −29.6 | −11.3 | | −86.8 | −87.2 | −200 |
| straight-six-twin-turbo-30 | −36.4 | −26.5 | −21.1 | −107.3 | −88.3 | −88.0 |
| supercharged-v8-62 | −30.7 | −17.0 | −11.6 | −96.0 | −89.2 | −61.1 |
| three-cylinder-10-turbo | −40.4 | −30.3 | | −108.0 | −87.4 | −89.1 |
| **tractor-15-inline-six** | **−44.3** | −35.2 | | −52.0 | −79.2 | **−42.2** |
| turbo-four-20-gdi | −36.8 | −23.6 | | −108.1 | −84.9 | −89.4 |
| twin-cam-roadster-18 | −35.5 | −21.7 | | −100.3 | −87.1 | −200 |
| twin-turbo-hot-vee-v8-40 | −35.6 | −24.2 | −18.1 | −111.6 | −87.6 | −93.1 |
| two-stage-cam-20 | −32.1 | −15.7 | | −99.6 | −85.8 | −200 |
| v10-52 | −28.9 | −19.0 | −13.7 | −94.8 | −71.4 | −200 |
| v12-65 | −22.6 | −3.2 | +2.3 | −103.0 | −81.2 | −200 |
| v6-35-na | −33.3 | −20.8 | −15.5 | −98.5 | −90.0 | −200 |
| v6-35-twin-turbo-pickup | −35.0 | −23.2 | −17.9 | −107.1 | −88.4 | −88.1 |
| vr6-28 | −35.3 | −21.4 | | −100.8 | −89.8 | −200 |

**Read from the table** (measured):
- The bay-open slot is silent (−200) on every naturally aspirated petrol build. On a turbo petrol build it carries the
  turbo (−78 to −93). On the three diesels it is their loudest source at idle (−32.4, −36.4, −42.2), so a diesel's
  combustion noise is modelled there.
- The diesels' mixes (−42.7 to −44.3, the pickup's quiet state −53.1) are under every petrol build of like size:
  - the petrol 2.0-2.0 L fours: −35.9 to −37.2;
  - the petrol sixes: −29.6 to −36.4;
  - only the kei (−44.8) and the rotary twin (−42.3) are as quiet.

## 2. What the sources measured (each opened and read)

**The main gap, said first.** No source I or the reading agent could open in full gives a measured idle level, in
dB(A) at a stated distance, for a diesel car beside a petrol car of like size. So the relation in dB that ask (1) wants
is **not sourced**. What is sourced is the direction (the diesel is louder at idle), the band (0.5-6 kHz), and how much
the injection's choices move it (IDI against DI, pilot injection, rail pressure).

Not counted, because nobody here opened them:
- SAE 790442 (paywalled; its abstract only, which says diesel "idle and low speed noise levels are increased
  significantly").
- The TUM "dieselness" papers (bot-blocked).
- Two ResearchGate figures that came only from a search's summary.

Not counted from the Ricardo/EPA report below: its pp. 4-23 to 4-26 (the 2-5 dBA pilot figure, the IDI 5 dBA, the
30 log N formula). The fetch of those pages returned a summary, not the page text.

| # | source | what it measured and how | what it gives this page |
|---|---|---|---|
| S1 | Busch, Zha, Miles, "Investigations of closely coupled pilot and main injections as a means to reduce combustion noise", THIESEL 2014, Sandia SAND2014-17433C (osti.gov 1315241), full text | single-cylinder optical diesel on a 1.9 L GM head, common-rail solenoid injector; 1500 rpm, IMEPg 9 bar, 800 bar rail. Combustion noise computed in dBA from 50 cycles of cylinder pressure (Shahlari 2013 routine, "similar or identical to the routines used by commercial devices"); scatter under 0.4 dBA | a pilot takes off "approximately 6 dB" (body, p. 8; the abstract says 9) against a single injection for dwells over 200 µs, and a further ~3 dBA at 140 µs dwell. Level about 85 dBA. Moderate load, not idle |
| S2 | Seifriedsberger, Rumplmayr, "Evaluation of the combustion noise of passenger car diesel engines", Automot. Engine Technol. 2016, doi 10.1007/s41104-016-0001-5, full text | three compact and mid-size cars, four-cylinder common-rail diesels of 0.5 L per cylinder (110-130 kW), on a hemi-anechoic roller dyno. Microphones in the bay, at the intake, 1 m before and behind the car, and at the occupants' ears; plus an engine bench. AVL CNL from cylinder pressure; 1250-2250 rpm, 1-10 bar BMEP | the band that "represents best the 'diesel knock'": 0.5-5 kHz. Peak pressure sets the spectrum up to ~10n, dp/dφ up to ~40n, d²p/dφ² above. Premixed fuel burnt at once is the main cause. CNL 80-86 dB(A) over the map; cars differ "partly up to 9 dB(A)" in CNL, much of it lost on the path to air. Higher rail pressure, and at low load higher boost, raise it. Part load, not idle |
| S3 | Narayan, PhD thesis, Univ. Roma Tre, May 2016 (arcadia.sba.uniroma3.it 2307/5932), ch. 1, full text | review chapter; quotes ISVR's empirical overall levels (its ref. 29), eqs. 1.10-1.13; units of N and B not stated there | "The diesel engine knocking refers to noise mainly in 500Hz-6000Hz range and is dominant under low speed idle operational conditions." The speed exponents: petrol 50 log N; IDI diesel 43; turbocharged diesel 40; NA DI diesel 30 |
| S4 | Altinsoy, "Identification of quality attributes of automotive idle sounds and whole-body vibrations", Int. J. Vehicle Noise and Vibration 9(1/2) 2013, author copy | interior cold-idle sound in 32 cars (16 diesel, 16 petrol), artificial head (HEAD HMS) at the co-driver's seat | no overall levels tabulated. Diesel idle: "Diesel impulsiveness at 1.5 kHz" at the firing rate, plus low engine orders (10-300 Hz) that boom; "Engine orders were more obvious in the diesel vehicles"; idle sounds reach 2-5 kHz |
| S5 | Monaghan, French, Freese (Ricardo) for US EPA, "A Study of the Diesel as a Light-Duty Power Plant", EPA-460/3-74-011, 1974; pp. 1-7, 1-8 read verbatim | review and prediction, not new idle measurements | p. 1-7: "Idling noise can be annoying with current diesel engined vehicles"; drive-by "only slightly higher (1 or 2 dBA) than the gasoline powered vehicles". p. 1-8: "The unthrottled, high compression ratio diesel undoubtedly vibrates more than the gasoline engine especially at idle." |
| S6 | Damkevala, Manning, Lyon, "Noise Control Handbook for Diesel-Powered Vehicles", US DOT 1974, full text | truck diesels, at 50 ft | intake noise "generally observed in the low and middle frequencies (up to 1000 Hz)". Unsilenced intake at high idle 70-85 dB(A) at 50 ft; filters take 9-22 dB(A) off. Trucks only |
| S7 | Busch et al., ASME ICEF2015-1004 (abstract page, Sandia) | as S1 | under 200 µs dwell the noise falls ~3 dB by "destructive interference in the frequency range between approximately 1 kHz and 3 kHz" |
| S8 | Priyadarshan et al., SAE 2026-26-0329 (abstract page only) | common-rail diesel at **low idle**, Taguchi L25 | rail pressure moves it ~5 dBA; a pilot ~3 dBA; main timing ~1 dBA; final calibration 5 dBA quieter at low idle |
| S9 | Khan, Johansson, Sundbäck, Int. J. Occup. Safety Ergon. 2(1) 1996, full text | 9 L truck six at 611 rpm idle, hot and cold, B&K 4165 at 1 m from the engine centre | no levels at the source (stimuli replayed at 80 dB(A)); kept only as a method for a later measurement |

S7 and S8 were read only as abstracts. They count for their stated numbers and nothing else.

**The relation, as far as it is sourced:**
- *Direction.* Diesel is louder at idle than petrol: S5 p. 1-7, S3, and the S1/S2 mechanism. Drive-by, the gap is
  small: 1-2 dBA (S5 p. 1-7).
- *Why the idle is where the gap shows.* The ISVR laws in S3 have petrol rising as 50 log N, and diesels as only 30-43
  log N. The constants are not usable here, because S3 gives no units. The differences are unit-free, though. Going
  from 4000 rpm down to 750 rpm, a petrol engine falls 50·log(5.33) = 36.3 dB, an IDI diesel 31.3, a turbo diesel 29.1,
  and an NA DI diesel 21.8. So the diesel's relative excess grows by 5 to 15 dB at idle. These laws are for engines
  under load, so this is a trend, not an idle level.
- *Spread by injection.* IDI is quieter than DI (S5's 5 dBA is unverified). A pilot takes off 3-6 dB (S1, S8). Rail
  pressure moves the level ~5 dBA at low idle (S8). Cars on one recipe still differ up to 9 dB(A) in CNL (S2).

## 3. What the simulator has in the bay-open slot today (base sim 9be9960e)

**The law.**
- *Trigger* (sim/engine.fm:1460-1466, the same as sim/ref): `rise = 0.3·β·qTot/vc · 6·rpm/burnDur`. It is a stand-in
  for the premixed burn's dp/dt, which matches S2's driver. Each firing calls
  `clatterClick((rise·2e-9)^0.55 · clatSize)`, with `clatSize = (swept/0.0005)^(1/3)` (engine.fm:492).
- *Voice* (sim/sound/extras.fm:201-215, 306). Six bandpass modes at 0.9, 1.35, 1.9, 2.6, 3.5 and 4.8 kHz, scaled down
  by (0.0005/swept)^(1/6) for bigger cylinders, plus a noise band at 2.4 kHz:
  `comb += 2.5·(cs + 0.004·cEnv·cnoise)`. That is S2/S3's 0.5-6 kHz band, with a peak near S4's 1.5 kHz.
- *Route* (sim/listen/listen.fm:814, 1075). `sCo = kBk·(0.5 + 1.25·mechK)·1.318`, into the open bay:
  `sTb·turbo + sSt·starter + sCo·comb + sMc·gate`.
- *Petrol builds.* On every naturally aspirated petrol build the slot reads −200, so they have no combustion noise of
  this kind.

**Its level at idle, measured** (p-idle-warm, 8-14 s). The turbo shares the slot, so the three diesels were also run
from a scratch content copy set to Natural, which takes the turbo out. In that run the slot carries only clatter and
starter (the starter is off by 8 s).

| diesel | bay open, as built (turbo + clatter) | clatter alone (NA copy) | mix, as built | mix, NA copy | tailpipe as built → NA |
|---|---|---|---|---|---|
| pickup 6.7 six | −32.4 (quiet state −45.0) | −47.2 | −42.7 (−53.1) | −33.4 | −47.6 → −17.8 |
| 2.0 common rail | −36.4 | −49.4 | −43.5 | −36.8 | −42.3 → −23.3 |
| tractor six | −42.2 | −46.5 | −44.3 | −29.1 | −35.2 → −11.3 |

**The gap, in what can be stated:**
- The model's diesels idle 7 to 24 dB **under** the petrols of like size (§1), where the sources say they are louder
  (§2). So the sign is wrong.
- The size of the gap in dB per build **cannot be given from a measured source** (§2's main gap).
- Two causes are measured, not suspected:
  - (i) The clatter itself sits at −46 to −49 dB at the listener, 12 dB or more under every petrol build's tailpipe (−3.2 to −34.1). So it does not
    carry the diesel's idle, and the turbo's own voice is louder than it in the same slot.
  - (ii) With the turbo fitted, the diesels' tailpipes fall 19-30 dB against the same engine without it. The petrol
    turbo builds' tailpipes stay at −13 to −34, but they were not run without their turbos, so whether the turbine
    takes more off a diesel's idle exhaust than off a petrol's is not yet measured. Why is not yet traced. A suspect, not measured: the diesels' turbines are matched at the rated
    speed (item 20), so at idle they are far below their match point.

## 4. What a mend would be, and whose files

Two separate causes, so two mends, each in its own commit and window:
1. **The clatter's level** (S2 says dp/dφ drives it; S3/S5 say it shows most at idle):
   - the trigger's gain and exponent: sim/engine.fm:1460-1466, sim (engine) owner;
   - the voice's gain `2.5` and the modes: sim/sound/extras.fm:201-215, 306, sound owner;
   - the route `sCo`: sim/listen/listen.fm:814, listen owner.

   Its size cannot be set until §2's gap is filled with a measured idle level. Today only the sign is sourced.
2. **The turbine's take on the idle exhaust**:
   - sim/boost (my files: machine.fm, sound.fm), and the exhaust's path through the turbine.

   Trace first, then decide. It may be right in part: a turbine does muffle the exhaust. But 19-30 dB wants a reason, and the petrol turbo
   builds' same figure is to be measured first.

Neither lands before the lead's ruling (b) on the surge line, which says a diesel must never idle quieter than today.

## 5. The guard "the idle is audible", re-set for diesels

The sources give no absolute dB, so the guard can only be relative and in the sourced direction. Proposed, for the
lead:
- a diesel build's idle mix rms is **no quieter than the median of the petrol builds of like displacement**, taken at
  the same scenario and listener;
- the margin is 0 dB until a measured level is read. Above zero is only the S5 drive-by figure (1-2 dBA), which is
  for drive-by, not idle.

Today all three diesels fail it (§1: −42.7, −43.5, −44.3 against the petrol 2.0 L fours' −35.9 to −37.2 and the petrol
sixes' −29.6 to −36.4). So it can go in only as a marked known failure, beside a mend, never as a loosened bound.

## 6. Open

- A measured idle dB(A) for a diesel and a petrol car at a stated distance. Candidates still to obtain:
  - SAE 790442;
  - the TUM Patsouras/Fastl papers;
  - EPA-460/3-74-011 pp. 4-23 to 4-26 as page text.
- The trace of cause (ii) in §3.
- The clatter's level against rpm and load in the model, measured against S2's map.
