// tests/sim/combo/Filed.h: a switch's measured excess at one row's event, filed with its figures from copies (Combo.h,
// Filed; the lead's ruling, 23 Dec 16:12). Each is a fault with its page, or the model's own sound with who judged it so
// and on what measure. Held while the row's median over its five copies is at or under the ceiling; red when it rises
// over it; stale, and said (not red), when it falls under its floor and the all-off bound. A record is not filed without
// copies; its row always plays 40 (filedEventsFor).
// Included once, by Combo.cpp.

const Filed kFiled[] = {
    // id, date, owner, kind, judged, combo, build, scenario, event, median, ceiling, floor, copies, what
    // X-092: the mild six's boost cut (N2's trace, n2-boost-cut.md: the wastegate's kFace at 0.03, under the sourced
    // bracket of 0.07 to 0.4: the gate held shut, the housing at 4 bar). A fault whose median sits under the all-off bound
    // (about 2.76): filed for its trace, not its rate. Each row's figures over 40 copies (+-0.1 K by 0.005) on 5e579709.
    // Its rows on boosted builds will move when the twin-scroll's feed lands (every twin-scroll turbine shipped runs on
    // one scroll: N2's twin-scroll-feed.md); a record is drawn again after a mend lands, not before.
    {"X-092", "2026-12-23", "N2 (boost.model: the wastegate's kFace)", "fault", "n2-boost-cut.md",
     "boost.model+exhaust.model+voices.model", "turbo-six-mild", "tour", "cut", 2.68, 3.33, 1.68, 40,
     "the cut's click with the wastegate held shut: red in the records count of 23 Dec (3.50 of 2.76, 3 of 5)"},
    {"X-092", "2026-12-23", "N2 (boost.model: the wastegate's kFace)", "fault", "n2-boost-cut.md",
     "boost.model+sound.model+voices.model", "turbo-six-mild", "tour", "cut", 2.43, 3.47, 1.62, 40,
     "the same cut: red in proof (i) of 23 Dec at 0.70 (copies 2.66, 2.84, 3.08, 2.75 against 2.72), green in the count"},
    {"X-092", "2026-12-23", "N2 (boost.model: the wastegate's kFace)", "fault", "n2-boost-cut.md",
     "boost.model+exhaust.model+sound.model", "turbo-six-mild", "tour", "cut", 2.37, 3.49, 1.62, 40,
     "the same cut: red in the A/B of 23 Dec (shard 3, 3 of 5 copies against 2.72)"},
    // X-094: the limiter held by a spinning wheel with car.model on: a COUNT record of the model's own kind (K's measure,
    // 23 Dec 23:16: 135 limiter windows against the reference's 2, every one on a spinning wheel, each cut like the
    // reference's, per cut 0.95 / 1.83 / 2.71 against 1.58 / 1.63 / 1.63; with a tyre that grips, 1 window, 1.71; D's
    // agreement of 10 Dec, docs/handoffs/d-x072-car.md). Not with boost.model: there the limiter is barely reached (0 or 1
    // windows against 2 on the dual's pull, the count list of 24 Dec). Its rows that night: the dual's pull 12 to 142
    // windows against 2 (41 rows); the turbo six's flips 27 and 28 against 1; the V8's limiter targets 78 and 79 against 2.
    {"X-094", "2026-12-24", "I (car.model), the steward copied", "sound",
     "K's measure of 23 Dec 23:16 (the wheel spinning, each cut like the reference's) and D's agreement of 10 Dec",
     "+car.model-boost.model", "turbo-v8-dual", "pull", "limiter", 0.0, 0.0, 0.0, 0,
     "the limiter held by a spinning wheel: many cuts, each like the reference's; the row reads the worst of many", "count"},
    {"X-094", "2026-12-24", "I (car.model), the steward copied", "sound",
     "K's measure of 23 Dec 23:16 and D's agreement of 10 Dec", "flip car.model", "turbo-six", "flip", "limiter", 0.0, 0.0, 0.0, 0,
     "the same: 27 limiter windows against the reference's 1, car.model flipped on", "count"},
    {"X-094", "2026-12-24", "I (car.model), the steward copied", "sound",
     "K's measure of 23 Dec 23:16 and D's agreement of 10 Dec", "flip all at once", "turbo-six", "flip", "limiter", 0.0, 0.0, 0.0, 0,
     "the same: 28 against 1, every switch flipped on at once", "count"},
    {"X-094", "2026-12-24", "I (car.model), the steward copied", "sound",
     "K's measure of 23 Dec 23:16 and D's agreement of 10 Dec", "valve.model+boost.model+car.model", "turbo-v8-dual", "pull", "limiter", 0.0, 0.0, 0.0, 0,
     "the same: 33 against 2 (D, 24 Dec: the spin starts earlier, in the half-throttle second; by second gear the tread is past the Sport tyre's 370 K window, its force drops, so the engine returns to the cut: 7 cuts against the twin's 1 in second)", "count"},
    {"X-094", "2026-12-24", "I (car.model), the steward copied", "sound",
     "K's measure of 23 Dec 23:16 and D's agreement of 10 Dec", "boost.model+ecu.model+car.model", "turbo-v8-dual", "pull", "limiter", 0.0, 0.0, 0.0, 0,
     "the same: 12 against 2 (D, 24 Dec: the twin's wheel; the ECU cuts deeper, 590 against 639 rad/s at the bottom, so fewer re-entries)", "count"},
    {"X-094", "2026-12-24", "I (car.model), the steward copied", "sound",
     "K's measure of 23 Dec 23:16 and D's agreement of 10 Dec", "boost.model+car.model+sound.model", "turbo-v8-dual", "pull", "limiter", 0.0, 0.0, 0.0, 0,
     "the same: 14 against 2: boost.model+car.model itself, the third switch free of physics (D, 24 Dec: its wheel numbers equal to three decimals)", "count"},
    {"X-094", "2026-12-24", "I (car.model), the steward copied", "sound",
     "K's measure of 23 Dec 23:16 and D's agreement of 10 Dec", "boost.model+exhaust.model+car.model", "turbo-v8-dual", "pull", "limiter", 0.0, 0.0, 0.0, 0,
     "the same: 14 against 2: boost.model+car.model itself, the third switch free of physics (D, 24 Dec: its wheel numbers equal to three decimals)", "count"},
    {"X-094", "2026-12-24", "I (car.model), the steward copied", "sound",
     "K's measure of 23 Dec 23:16 and D's agreement of 10 Dec", "boost.model+car.model+voices.model", "turbo-v8-dual", "pull", "limiter", 0.0, 0.0, 0.0, 0,
     "the same: 14 against 2: boost.model+car.model itself, the third switch free of physics (D, 24 Dec: its wheel numbers equal to three decimals)", "count"},
    {"X-094", "2026-12-24", "I (car.model), the steward copied", "sound",
     "K's measure of 23 Dec 23:16 and D's agreement of 10 Dec", "ecu.model+car.model", "v8", "limiter-0", "limiter", 0.0, 0.0,
     0.0, 0, "the same on the V8's limiter target: 79 limiter windows against 2", "count"},
    {"X-094", "2026-12-24", "I (car.model), the steward copied", "sound",
     "K's measure of 23 Dec 23:16 and D's agreement of 10 Dec", "ecu.model+car.model", "v8", "limiter-1", "limiter", 0.0, 0.0,
     0.0, 0, "the same on the V8's limiter target: 78 limiter windows against 2", "count"},
    // X-095: four counts that FALL (a quarter or less of the reference's), each the model's own kind by D's reading of the
    // flags, as built against every switch off (D, 24 Dec, d-x072-car.md, "X's four falling counts"; the side by side:
    // the judge starts a window at each rise of the flag, so as built the flag rises once and holds where the
    // switched-off build's rises many times)
    {"X-095", "2026-12-24", "D (the vehicle), H2 for the ECU's law", "sound",
     "D, 24 Dec: the soft limiter (limiter.fm: active = retard > 0 or a cut) holds in its band, the flag on, never cutting and re-entering",
     "as built", "supercharged-v8-62", "tour", "limiter", 0.0, 0.0, 0.0, 0,
     "1 limiter window against 84: one long hold where the classic limiter cuts and re-enters", "count"},
    {"X-095", "2026-12-24", "D (the vehicle), H2 for the ECU's flags", "sound",
     "D, 24 Dec: a diesel's limiter does not cut (ecu.fm:255-257, :391); the governor's droop holds 2002 rpm, the flag on (a finding for H2 beside it: ecu.flags reads 3, a fuel cut never applied to a diesel)",
     "as built", "tractor-15-inline-six", "pull", "limiter", 0.0, 0.0, 0.0, 0,
     "1 limiter window against 4: the governor holding", "count"},
    {"X-095", "2026-12-24", "D (the vehicle)", "sound",
     "D, 24 Dec: as built the cut rises three times (the 6.55 and 8.55 s shifts' spark cuts, the shifts' windows by the judge's rule, and the overrun from about 11 s)",
     "as built", "boxer-four-turbo-unequal", "pull", "cut", 0.0, 0.0, 0.0, 0,
     "1 cut window against 4: the shifts' cuts are the shifts'", "count"},
    {"X-095", "2026-12-24", "D (the vehicle), H2 for why deeper", "sound",
     "D, 24 Dec: no limiter on the brake; with ecu.model the ECU's fuel-cut limiter after the release, cutting deeper, so fewer re-entries",
     "ecu.model+car.model", "v8", "launch-control", "limiter", 0.0, 0.0, 0.0, 0,
     "14 limiter windows against 62", "count"},
    // X-096: the pickup diesel's key-off cut, a row of TWO HUMPS (the lead's ruling, 24 Dec 13:36): the worst cut window's
    // excess about 2 in 40 % of copies and 5 to 6 in the rest, the same on the tip and on item 17's pair (the step 0.0072 to
    // 0.0079 of full scale over a level of 0.00032 to 0.00034); 40 copies on c4103419: median 5.00 (1.02 to 6.17), 27 of
    // 40 over the bound of 3.33. N2's kind: the meter over a too-quiet idle, the diesel clatter's last clicks (N2, 23 Dec
    // 16:18). Read again after N2's vaneMin mend (the diesels' idle to the sourced back pressure): stale if it then
    // clicks on 1 or fewer of its 15 copies.
    {"X-096", "2026-12-24", "N2 (the diesels' idle level)", "sound",
     "N2, 23 Dec 16:18: a step of under 0.01 of full scale over an idle at rms 0.016, the diesel clatter's last clicks",
     "as built", "pickup-diesel-67-inline-six", "tour", "cut", 5.00, 6.17, 1.02, 40,
     "the key-off cut over a too-quiet idle, two humps: about 2 or 5 to 6", "bimodal"},
    // X-097: the mild six's pull with boost, fuel and car on, a click at the lift that turns on WHEN the 2-3 shift
    // locked (the lead's ruling, 31 Dec 13:58, on N3's red at B's gate and D's sweep). Not the clutch closing's (D: shut
    // 1.8 s before, slip 0); the clutch file moves the 2-3 lock by some 25 ms, and so the phase of the boost's swing and
    // the firings at the lift; 1d41b0ad has the same click at other timings: over its bound 2.4772 at 31 of 144 shift
    // timings without the file and 39 with it (D, docs/handoffs/probes/d-lift-timings.txt; neighbouring timings go
    // together). N3's sweep (24 timings by 3 copies, 31 Dec 14:19) confirms it old, the step in the exhaust's voice
    // alone, and N3's trace (n3-shard-2.md, probes/n3-lift-click/) finds its source: the wastegate opening as the
    // throttle shuts, on a hunting boost, the housing near the top of its swing; with the gate held, 1 of 21 plays is
    // over against 16. N4 owns the boost's model and the
    // gate's hunting (its card on N4's page).
    // ITS FIGURES ARE THE MEDIAN OVER TIMINGS AND TEMPERATURES (the timing nudge, x-timing-nudge.md: a copy's upshifts
    // over +-0.15 s), FROM 200 COPIES (the lead's ruling, 31 Dec 20:57: the record is itself a draw; VER-S's measure):
    // the judge's own nudged copies against the nudged reference on d872f13f, the night's 40 first and then 160 seeds
    // more (X, 31 Dec 21:19 to 21:28; probes/x-known-x097/nudged-200.txt): the lift's bound 2.302, the median of 200
    // 1.966 in excess (0.854 of it), 82 of 200 over. A WATCH (the lead's rulings, 16:09 and 18:48): it holds no click,
    // and its ceiling is a RED ceiling: the row is red when its median over 40 is over it and the 80 pooled with 40
    // fresh draws are too. ITS CEILING IS SET BY THE LAW, not at 1.19 x: resampling the 200 for the record AND the
    // night's 40 and 80, no record gives 1.19 x under 1 in 100 false reds (1.5 % with the record exact, 1.8 % from
    // 200); the least ceiling that does is 1.24 x its median, 2.438: a false red 0.5 to 0.7 % of nights nothing moved,
    // and a click grown 1.19, 1.3 and 1.5 x red on 23, 58 and 93 % of nights (x-timing-nudge.md). The floor is the
    // lowest median of five neighbouring timings in D's sweep with the file (1.19; VER-S, 15:09: not a single draw):
    // stale, and said, under it and the bound, as it would be if `g-pipe-mean` lands (N3's trial of that law: 0 of 72).
    // The way out of the row is N4's card on its source, never a higher ceiling. (Filed at 2.920 / 3.382 / 1.21 by one
    // timing, 6f93cb68; set right in the file after the round, the lead's ruling of 14:44.)
    {"X-097", "2026-12-31", "N4 (boost.model: the wastegate opening as the throttle shuts; N3's trace, n3-shard-2.md)", "fault",
     "d-clutch-closing.md (last section), probes/d-lift-timings.txt, n3-shard-2.md, probes/n3-lift-click/; probes/x-known-x097/ (the record's 40 copies)",
     "boost.model+fuel.model+car.model", "turbo-six-mild", "pull", "lift", 1.966, 2.438, 1.19, 200,
     "the lift's click at about one shift timing in four: over its bound in 82 of 200 nudged copies, their median 0.85 of it",
     "watch"},
    {nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0.0, 0.0, 0.0, 0, nullptr},   // (the end)
};
