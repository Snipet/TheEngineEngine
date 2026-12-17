// tests/sim/combo/Known.h: the known failures (Combo.h, Known): each is reported by the test that meets it, and does
// not turn the shared branch red. A finding goes here the day it is reported to its owner (with that date and the
// owner), and leaves the day it is fixed: its test then passes and holds the fix. Included once, by Combo.cpp.

const Known kKnown[] = {
    // id, date, owner, combo, build, scenario, check, what
    {"X-016", "2026-11-24", "Q (cost; the heavy case of 02-contracts section 9)", "random 1", "fuzz", "random", "cost",
     "random Spec seed 1 is a four-rotor rotary (engine.custom, rotors 4: 12 faces on 4 shared ports, each solved twice "
     "a sample): 3.2 to 4.6 R; reported, not required in real time (Q: Economy or TEE_FAST)"},
    {"X-016", "2026-11-24", "Q (cost)", "corners 1", "fuzz", "corners", "cost",
     "the ranges' corners seed 1: 2.1 to 4.9 R (Q measured 2.1 to 2.4 on a quieter host); reported as the heavy case"},
    // The soak's reds of 25 Nov (e37feb24's run; bisected over sim trees with TEE_SIM_DIR). None is a pop: each reads
    // the same with ecu.pops 0 (tee-fuzz --play ... --set ecu.pops=0). Closed by the click check's restatement (the
    // lead's ruling, 17:24: a click is a step its neighbouring firing periods lack; Combo.cpp, judge), as a firing
    // train, not a click: X-033 (the large diesel's custom engine on boost: excess 1.35 to 2.59 against 3.19), X-034
    // (every switch on the large diesel: 1.17 against 3.19 and 3.22), X-035 (its custom engine without boost: 1.86 to
    // 2.29 against 3.19). Not a loosened bound: the restated check still sees X-014 and X-015 on their old tree.
    {"X-030", "2026-11-25", "the steward (the ECU's shift cut)", "+fuel.model+ecu.model", "*", "pull", "click-shift-cut",
     "a firing unlike its neighbours as the spark returns after an upshift's cut, ecu.model 1 under fuel.model 1: excess "
     "3.21 to 3.80 against 2.85 (small four), 4.32 against 4.03 (V8); since c035fe75; a sometimes row (the lead, 26 Nov 07:30): 12 of 17 copies over at 293.15 +- 0.15 K on fb32d4fc (lowest 2.25, median 3.20, highest 7.09); the over draws fall at the upshift's return, the first burning firing back about one revolution after the cut ends (8.52 to 8.78 s, 6.73 s; one plain click at 8.73 s); under the nightly bound (twice the reference's lowest of its 5 copies) 2.82: 13 of 17"},
    {"X-031", "2026-11-25", "the steward (the ECU's downshift)", "+fuel.model+ecu.model", "v8", "pull", "click",
     "a firing unlike its neighbours as the spark returns after the V8's downshift at 11.0 s, ecu.model and fuel.model "
     "on: excess 4.73 to 5.17 against 4.03 (13.4 step before c035fe75); back with 98d0dc4d's revert for the bake (the "
     "lead's ruling, 26 Nov 03:18), re-read on the reverted tree: fuel+ecu 4.73, custom+fuel+ecu 5.17 at 11.02 s; a sometimes row (the lead, 26 Nov 07:30): the downshift click, 1 of 17 copies over at 293.15 +- 0.15 K on fb32d4fc (lowest 1.83, median 3.66, highest 4.78 over the whole pull); the pull's upshift cuts over in 5 more, which are X-030's check; in the downshift's own window (10.95 to 11.20 s) 2 of 15 over on the steward's nudges; under the nightly bound (twice the reference's lowest of its 5 copies) 3.92: 7 of 17"},
    {"X-036", "2026-11-25", "D (engine.custom) and the steward (car.model)", "+engine.custom+car.model", "turbo-v8-dual",
     "pull", "dc", "the turbo V8 dual's pull with a custom engine and car.model: the running mean 0.0057 to 0.0069 of "
     "full scale against 0.005, since the first soak (never green)"},
    {"X-036", "2026-11-25", "D (engine.custom) and the steward (car.model)", "random 103", "fuzz", "random", "dc",
     "a free-valve turbo with electric assist, car.model on a 28 % downhill: the running mean 0.0062 against 0.005; "
     "each of its 11 fields is needed; the turbo V8 dual's kind as far as shown (car.model and a turbo), the same "
     "mechanism not shown (findings/x036-random103.json)"},
    {"X-039", "2026-11-25", "N2 (the supercharger)", "corners 205", "fuzz", "corners", "*",
     "a supercharged 50 cc single, blow-off kind 2, diverges at 0.27 s (findings/x039-single-blower-blowoff.json)"},
    {"X-089", "2026-12-17", "N1 (intake.model 1: the trumpets' air box and its plates, an explicit loop; the next sim window)",
     "corners 200", "fuzz", "corners", "*",
     "X-039's family, on main already: a 50 cc single with individual throttle plates, an 80 mm runner and an 80 mm intake "
     "valve, coasting with the plates shut: the air box runs away (+20 to -2364 Pa in a block), then the manifold and the "
     "port; non-finite at 5.73 s. Under the nightly's drive only since item 15 made the corner's 110 kPa outside real "
     "(b7616e7b; 102 kPa ok, 105 kPa 7.05 s). On sim c9681433 as on 1ff0fce0: its eight-field reduction (displacement "
     "5e-05, wallHeat 1, valve.model 1 with dIn 0.08 and inLift 0.02, intake.model 1 with throttleKind 1 and runnerBore "
     "0.08) diverges at 2.64 s under the seed's drive, and the whole build at 101325 Pa under drives 203, 204 and 215 at "
     "11.44 s (the integrator's telemetry: the same sequence; docs/handoffs/patches/x-089-reduced-build.json)"},
    {"X-036", "2026-11-25", "the steward and the integrator (the steward's word, 25 Nov)", "all", "large-diesel", "dyno",
     "dc", "the large diesel on the engine dyno with every switch on: the running mean 0.0051 against 0.005 (the bake's "
     "soak, 223f4301); X-036's kind by the steward"},
    // The bake's soak (223f4301, job 139542192123), bisected over sim trees with tee-fuzz --play and TEE_SIM_DIR. Retired
    // by it: X-029 (G's bore floor), X-032 (the turbo six's lift: excess 1.84 against 2.97), X-037 (N1's b07522fc),
    // X-038 (random 167 and 298 run clean), X-040 (random 251 runs clean).
    // X-041's first three rows (the turbo six's tour lift, the rally five's lift and its dpWave on the limiter) retired on
    // G's 5941904e (the housing books the burns' gas hot), which moves the turbo six's lift onto the pull:
    {"X-041", "2026-11-26", "N2 (the blow-off and the gate loop; the lead's ruling, 26 Nov 02:22: the next window)",
     "valve.model+boost.model+ecu.model", "turbo-six", "pull", "click",
     "the blow-off valve opening on the lift at 10.588 s (0.006 to 0.93 in 20 ms) against a compressor ratio of 1.94 "
     "(1.81 before 5941904e), the turbo spooled about 10 % harder by the burns' drive (G's measurement): excess 3.69 "
     "against 3.37; nothing burning, the housing's gas unchanged"},
    // With 98d0dc4d reverted for the bake (the lead's ruling, 26 Nov 03:18), re-read on that tree (sim f23337cc): the rally
    // five's row back, which the idle cure had ended; the pull row above is not met there. (The turbo six's tour lift,
    // valve+boost+ecu, left on 26 Nov: 0 of 17 with the combo builds' lab cams stated equal to their dials; it measured the
    // lab's default cam against the dial's.)
    // X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound): limiter finding (15, 1.10), this family 15 of 17; the rest finding (15, 1.10), this family 2 of 17
    {"X-041", "2026-11-26", "the steward (the idle valve) and G (the limiter's bangs)", "as built",
     "inline-five-turbo-rally", "tour", "click",
     "an X-041 row on main (b557c4a1) already: 3.92 at 8.74 s there, and its dpWave -350 kPa on the limiter; on the "
     "bake's tree (sim f23337cc) 3.08 against 3.00 at 6.48 s, the spark-cut limiter at full throttle (733 rad/s, "
     "ecu.flags 1029), bangs burning near (1.9 MW within 50 ms); 2.14 at 6.51 s with 98d0dc4d: the idle valve's rate "
     "term acting far off idle (the lead's note to the steward); a sometimes row (the lead, 26 Nov 07:30): 1 of 17 copies over at 293.15 +- 0.15 K on fb32d4fc (lowest 1.72, median 2.15, highest 3.08); the over draw is the 293.15 K one itself, at 6.48 s; under the nightly bound (twice the reference's lowest of its 5 copies) 2.48: 5 of 17"},
    {"X-042", "2026-11-25", "N2 with the integrator (the turbine's match under engine.custom; the window's item 3)",
     "+engine.custom+valve.model+boost.model", "large-diesel", "tour", "tel-range:valve.dpWave",
     "the exhaust 337 to 350 kPa over the intake at full throttle, 2480 rpm, the charge at 111.7 kPa (every switch on; "
     "engine.custom+valve.model+boost.model): N2, engine.custom's one collector leaves the rear turbo unfed and the "
     "front's compressor chokes; shown from 9aa2acac (the map's lower choke flow), valve+boost or custom+boost pass"},
    // X-043 stays for good (the lead's ruling, 26 Nov 00:34): a pairing nothing ships.
    // X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound): start finding (13, 1.14), this family 13 of 17; cut finding (13, 1.14), this family 5 of 17
    {"X-043", "2026-11-25", "none: kept (the lead's ruling; N1 diagnosed it, the steward worded it)",
     "intake.model+exhaust.model+car.model", "turbo-six", "tour", "click",
     "the reference idle valve's look-ahead on the speed's rate, over intake.model's plenum and the reference turbo's "
     "spool at a shut throttle, on the fixture's cam-0.9999 lope; with ecu.model on it falls to the lope's own size "
     "(316 against 299 rpm sd), and with ecu.model a near stall at the catch, 13 rpm at 0.96 s after a 2030 rpm flare; "
     "no shipped build runs the reference idle, none carries such a cam. The start's catch at 3.39 s: excess 3.27 "
     "against 2.97 (c40f0411 moved the hunt's phase onto it); a sometimes row (the lead, 26 Nov 07:30): 11 of 17 copies over at 293.15 +- 0.15 K on fb32d4fc (lowest 2.26, median 3.13, highest 4.15); the over draws fall at the start and its catches, 2.71 to 4.79 s; under the nightly bound (twice the reference's lowest of its 5 copies) 2.96: 11 of 17"},
    // X-044 (the lead's ruling, 26 Nov 01:08; with 98d0dc4d reverted for the bake, as it was before it: 1 phase in 6)
    // X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound): shift 3-2 finding (12, 1.17), this family 11 of 17; shift 1-2 finding (12, 1.17), this family 2 of 17; shift 2-3 finding (12, 1.17), this family 2 of 17
    {"X-044", "2026-11-26", "the steward (the ECU's overrun cut)", "engine.custom+fuel.model+ecu.model", "small-four",
     "pull", "click",
     "engine.custom + fuel.model + ecu.model without exhaust.model, the small four's pull at the downshift (11.02 s): the "
     "fuel returning whole on the blip's first firings after the overrun cut; 1 phase in 6 without 98d0dc4d (reverted "
     "for the bake: phase 0 reads 1.75 against 2.85, the triple's phase), 3 in 6 with it (3.48 at phase 0); green with "
     "every switch on; a sometimes row (the lead, 26 Nov 07:30): 11 of 17 copies over at 293.15 +- 0.15 K on fb32d4fc (lowest 1.53, median 3.35, highest 4.57); the over draws fall at the 11.02 s downshift (10) and one upshift cut (8.63 s); its phase-0 pass (1.75 at 293.15 K) was a draw; in the downshift's own window 14 of 15 over on the steward's nudges; under the nightly bound (twice the reference's lowest of its 5 copies) 2.82: 11 of 17"},
    {"X-045", "2026-11-26", "the integrator (engine.fm; the next window, the lead's ruling)", "boost.model", "default",
     "keyfields", "keyfields-exhaust",
     "boost.model or exhaust.model written while stopped, and the application's own load, keep tel.exhaust.model 0 and "
     "the model-0 exhaust configured until the key (the exhaust is built at the key; holdModel() takes the switch with "
     "no configure); they agree after it: nothing keys an engine without it, only what a stopped engine reports"},
    {"X-045", "2026-11-26", "the integrator (engine.fm; the next window, the lead's ruling)", "exhaust.model", "default",
     "keyfields", "keyfields-exhaust", "as boost.model's: the stopped engine reports the last exhaust until the key"},
    // The nightly bound's newly red rows (the lead's ruling, 26 Nov 09:30): 17 copies at 293.15 +- 0.15 K on 207c1a62's
    // tree, against the nightly bound (twice the turbo six pull reference's lowest of its 5 copies, 1.34: 2.67) and
    // today's single draw (3.37); exact combinations, no "+" pattern. With per-event windows (part B) the rows at "its
    // shifts" become per-event and may split.
    // X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound): start finding (7, 0.75), this family 7 of 17
    {"X-043", "2026-11-26", "none: kept (the lead's ruling; N1 diagnosed it, the steward worded it)", "intake.model+exhaust.model+car.model", "turbo-six", "pull",
     "click", "X-043 on the pull, the start's catch at 2.72 s: under the nightly bound 2.67, 7 of 17 copies over; under 3.37, "
     "4 of 17; lowest 1.24, median 2.01, highest 4.15"},
    // X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound): start finding (3, 0.68), this family 3 of 17
    {"X-043", "2026-11-26", "none: kept (the lead's ruling; N1 diagnosed it, the steward worded it)", "engine.custom+intake.model+exhaust.model", "turbo-six",
     "pull", "click", "X-043's pairing with a custom engine, the start at 3.37 s: under the nightly bound 2.67, 3 of 17 over; "
     "under 3.37, 0 of 17; lowest 1.38, median 1.67, highest 2.84"},
    // X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound): shift 2-3 sometimes (1, 0.84), this family 1 of 17
    {"X-048", "2026-11-26", "N2 (boost.model)", "boost.model", "turbo-six", "pull", "click",
     "the turbo six's pull at its shifts with boost.model on, the mechanism not read yet (the reference's lowest copy on "
     "this scenario 1.34): under the nightly bound 2.67, 2 of 17; under 3.37, 0 of 17; lowest 1.55, median 1.90, highest 2.72; at 8.75 and 11.31 s"},
    // X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound): shift 2-3 sometimes (1, 0.84), this family 1 of 17
    {"X-048", "2026-11-26", "N2 (boost.model)", "boost.model+exhaust.model", "turbo-six", "pull", "click",
     "the turbo six's pull at its shifts with boost.model on, the mechanism not read yet (the reference's lowest copy on "
     "this scenario 1.34): under the nightly bound 2.67, as boost.model alone, the same figures: 2 of 17; under 3.37, 0 of 17"},
    // X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound): shift 3-2 sometimes (1, 0.87), this family 1 of 17
    {"X-048", "2026-11-26", "N2 (boost.model), N1 named (the valve)", "valve.model+boost.model", "turbo-six", "pull", "click",
     "the turbo six's pull at its shifts with boost.model on, the mechanism not read yet: 2 of 17 copies over the nightly bound 2.68 on the turbo six with its lab cams stated equal to its dial (26 Nov, N1's lift-matched law); lowest 1.56, median 2.23, highest 2.86; under 3.37, 0 of 17; the model's, not the cam's (4 of 17 on the dial build, the lab's default cam)"},
    // X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound): shift 3-2 sometimes (1, 0.87), this family 1 of 17
    {"X-048", "2026-11-26", "N2 (boost.model), N1 named (the valve)", "valve.model+boost.model+voices.model", "turbo-six", "pull", "click",
     "the turbo six's pull at its shifts with boost.model on, the mechanism not read yet: as valve.model+boost.model, on the lift-matched turbo six: 2 of 17 over 2.68; lowest 1.56, median 2.23, highest 2.85"},
    // X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound): shift 3-2 sometimes (1, 0.87), this family 1 of 17
    {"X-048", "2026-11-26", "N2 (boost.model), N1 named (the valve)", "valve.model+boost.model+exhaust.model", "turbo-six", "pull", "click",
     "the turbo six's pull at its shifts with boost.model on, the mechanism not read yet: as valve.model+boost.model, on the lift-matched turbo six: 2 of 17 over 2.68; lowest 1.56, median 2.23, highest 2.86"},
    // X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound): shift 3-2 finding (9, 1.01), this family 8 of 17; shift 1-2 finding (9, 1.01), this family 1 of 17; lift finding (9, 1.01), this family 1 of 17
    {"X-048", "2026-11-26", "N2 (boost.model), N1 named (the valve)", "engine.wallHeat+valve.model+boost.model", "turbo-six-mild", "pull", "click",
     "the turbo six's pull at its shifts with boost.model on, the mechanism not read yet: on the mild twin (a 231 degree cam, its lab cams equal to its dial): 2 of 17 copies over its nightly bound 3.04; lowest 1.47, median 1.86, highest 3.64; on the turbo six's own wild cam, lift-matched, 0 of 17 (14 of 17 on the dial build: the lab's default cam against the dial's)"},
    {"X-048", "2026-11-26", "N2 (boost.model), N1 named (the valve)", "valve.model+boost.model+fuel.model", "turbo-six-mild", "pull", "click",
     "the turbo six's pull at its shifts with boost.model on, the mechanism not read yet: on the mild twin: 3 of 17 over 3.04; lowest 1.64, median 2.15, highest 4.06; on the turbo six's wild cam, lift-matched, 0 of 17 (8 of 17 on the dial build)"},
    // Part B's newly red rows (the lead's ruling, 26 Nov 11:11): 17 copies at 293.15 +- 0.15 K per EVENT (the worst window
    // of that event in each copy), on the merged tip of 26 Nov 10:15, against the nightly bound; exact combinations, each
    // with its event
    {"X-044", "2026-11-26", "the steward (the ECU's overrun cut)", "engine.wallHeat+fuel.model+ecu.model", "small-four", "pull", "click",
     "the fuel's return after an overrun cut with ecu.model on (the steward's item 8; the lead's ruling, 26 Nov 11:11), a row part B's per-event judge brought in: the small four's 3-2 downshift: 5 of 17 copies over the nightly bound 2.82; lowest 1.56, median 2.15, highest 3.91", "shift 3-2"},
    {"X-044", "2026-11-26", "the steward (the ECU's overrun cut)", "fuel.model+ecu.model+car.model", "small-four", "pull", "click",
     "the fuel's return after an overrun cut with ecu.model on (the steward's item 8; the lead's ruling, 26 Nov 11:11), a row part B's per-event judge brought in: the small four's 3-2 downshift: 2 of 17 over 2.82; lowest 1.60, median 2.27, highest 4.74", "shift 3-2"},
    {"X-044", "2026-11-26", "the steward (the ECU's overrun cut)", "fuel.model+ecu.model+voices.model", "small-four", "pull", "click",
     "the fuel's return after an overrun cut with ecu.model on (the steward's item 8; the lead's ruling, 26 Nov 11:11), a row part B's per-event judge brought in: the small four's 3-2 downshift: 5 of 17 over 2.82; lowest 1.56, median 2.14, highest 3.93", "shift 3-2"},
    {"X-044", "2026-11-26", "the steward (the ECU's overrun cut)", "valve.model+fuel.model+ecu.model", "v8", "tour", "click",
     "the fuel's return after an overrun cut with ecu.model on (the steward's item 8; the lead's ruling, 26 Nov 11:11), a row part B's per-event judge brought in: the V8's tour, the overrun cut ending at 9.46 s: 2 of 17 over the nightly bound 3.94; lowest 1.55, median 2.16, highest 4.13", "cut"},
    {"X-044", "2026-11-26", "the steward (the ECU's overrun cut), N2 named (boost)", "engine.custom+boost.model+ecu.model", "turbo-six", "pull", "click",
     "the fuel's return after an overrun cut with ecu.model on (the steward's item 8; the lead's ruling, 26 Nov 11:11), a row part B's per-event judge brought in: the turbo six's 3-2 downshift: 8 of 17 over the nightly bound 2.67; lowest 1.63, median 2.53, highest 3.53", "shift 3-2"},
    {"X-052", "2026-11-26", "the steward (ecu.model's limiter)", "valve.model+fuel.model+ecu.model", "v8", "tour", "click",
     "at the limiter, a row part B's per-event judge brought in; the mechanism not read; X-051's stand-in (the exhaust valve's flow solve run to convergence) to be read on it (the lead's ruling, 26 Nov 11:11): 6 of 17 copies over the nightly bound 3.94; lowest 2.84, median 3.82, highest 5.85", "limiter"},
    {"X-053", "2026-11-26", "the integrator (a switch taken while running)", "flip engine.wallHeat", "turbo-six", "flip", "click",
     "a model switched while running, the click in the 0.3 s after the switch is thrown (part B's flip window; the lead's ruling, 26 Nov 11:11), the turbo six's pull, flips at 5.0, 6.5, 8.0, 9.5 s: 3 of 17 copies over the nightly bound 2.67; lowest 1.65, median 2.08, highest 3.27", "flip"},
    {"X-053", "2026-11-26", "the integrator (a switch taken while running)", "flip exhaust.model", "turbo-six", "flip", "click",
     "a model switched while running, the click in the 0.3 s after the switch is thrown (part B's flip window; the lead's ruling, 26 Nov 11:11), the turbo six's pull, flips at 5.0, 6.5, 8.0, 9.5 s: 10 of 17 over 2.67; lowest 2.05, median 2.84, highest 3.89", "flip"},
    // The mild twin's new rows (the corrected corpus's nightly, 26 Nov; the lead's ruling, 14:25): 17 copies at 293.15 +-
    // 0.15 K per event against the twin's nightly bound 3.04; exact rows with their events. Most are 1 of 17 on one build,
    // the weakest kind of entry there is, kept because none is waved off
    {"X-044", "2026-11-26", "the steward (the ECU's overrun cut)", "engine.wallHeat+fuel.model+ecu.model", "turbo-six-mild", "pull", "click",
     "the fuel's return after an overrun cut with ecu.model on, on the mild twin's 3-2 downshift: 1 of 17 over 3.04; lowest 1.65, median 2.26, highest 3.47", "shift 3-2"},
    {"X-044", "2026-11-26", "the steward (the ECU's overrun cut)", "fuel.model+ecu.model+voices.model", "turbo-six-mild", "pull", "click",
     "the fuel's return after an overrun cut with ecu.model on, on the mild twin's 3-2 downshift: 1 of 17 over 3.04; lowest 1.66, median 2.38, highest 3.70", "shift 3-2"},
    {"X-030", "2026-11-26", "the steward (the ECU's shift cut)", "engine.wallHeat+fuel.model+ecu.model", "turbo-six-mild", "pull", "click",
     "the first firing back after the new ECU's shift cut, on the mild twin's 1-2 upshift, a plain click there: 1 of 17 over 3.04; lowest 1.81, median 2.30, highest 3.56; without car.model the cut there is the 110 ms one (X-047), so item 16 is expected to move it", "shift 1-2"},
    {"X-030", "2026-11-26", "the steward (the ECU's shift cut)", "fuel.model+ecu.model+voices.model", "turbo-six-mild", "pull", "click",
     "the first firing back after the new ECU's shift cut, on the mild twin's 1-2 upshift, a plain click there: 1 of 17 over 3.04; lowest 1.82, median 2.31, highest 3.59; without car.model the cut there is the 110 ms one (X-047), so item 16 is expected to move it", "shift 1-2"},
    // X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound): shift 1-2 finding (8, 0.99), this family 5 of 17
    {"X-048", "2026-11-26", "N2 (boost.model)", "intake.model+boost.model+fuel.model", "turbo-six-mild", "pull", "click",
     "boost.model at the shifts, on the mild twin's 1-2 upshift: 4 of 17 over 3.04; lowest 1.69, median 2.27, highest 3.94", "shift 1-2"},
    // X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound): shift 2-3 finding (13, 1.07), this family 11 of 17
    {"X-048", "2026-11-26", "N2 (boost.model)", "boost.model+sound.model+voices.model", "turbo-six-mild", "pull", "click",
     "boost.model at the shifts, on the mild twin's 2-3 upshift: 1 of 17 over 3.04; lowest 1.34, median 1.64, highest 3.18", "shift 2-3"},
    // X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound): shift 2-3 finding (13, 1.06), this family 11 of 17
    {"X-048", "2026-11-26", "N2 (boost.model)", "boost.model+exhaust.model+sound.model", "turbo-six-mild", "pull", "click",
     "boost.model at the shifts, on the mild twin's 2-3 upshift: 1 of 17 over 3.04; lowest 1.34, median 1.66, highest 3.14", "shift 2-3"},
    // X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound): shift 2-3 finding (8, 1.00), this family 6 of 17
    {"X-048", "2026-11-26", "N2 (boost.model)", "boost.model+exhaust.model+voices.model", "turbo-six-mild", "pull", "click",
     "boost.model at the shifts, on the mild twin's 2-3 upshift: 3 of 17 over 3.04; lowest 1.86, median 2.42, highest 3.60", "shift 2-3"},
    // Shipped builds as built on the pull (the lead's ruling, 26 Nov 15:00): they run the map ECU, so the upshift's cut is
    // X-047's over-long one and the steward's item 16 is expected to move them; 17 copies at 293.15 +- 0.15 K per event
    // against each build's own reference's nightly bound; each event twice, as a click and as a click-shift-cut (the same
    // window's worst step, named by whether it lies at the cut: a copy reads either), on 8ec06fd1 (the tip of 26 Nov afternoon).
    // EACH PAIR IS ONE ROW, NOT TWO FINDINGS (the lead's ruling, 26 Nov 15:26): one build, one scenario, one named event,
    // the same excess against the same bound under either name, and the spread counted a copy over under either; a cure
    // (item 16 on the real code) is 0 of 17 under BOTH names, and the pair leaves together
    // LEFT, 27 Nov (the lead's ruling, 19:03): the three-cylinder 1.0 turbo's 1-2 and 2-3 and the kei 660's 1-2, each
    // pair together, CURED by item 16 (d28b3412): 0 of 17 under both names on the real code, the steward's 17 draws on
    // the merged tree (the three-cylinder 6 and 8 of 17 before, 0 and 0 after; the kei 2 before, 0 after), and the
    // lead's own on frozen copies of both trees for the three-cylinder (6 and 8 of 17 before, 0 and 0 after). A row that
    // leaves is a red again if it returns. Nothing of the kind stays here for those three: the V8's 1-2 (fuel+ecu, 1 of
    // 17 after) is X-031's and X-030's, not cured
    // X-055, the flat-plane twin-turbo V8 as built on the pull (the lead's ruling, 26 Nov 18:11; the shipped survey,
    // docs/measurements/combo/2026-11-26-shipped-pull.md): 17 copies at 293.15 +- 0.15 K per event against its own
    // reference's nightly bound 2.33 (that reference's lowest copy 1.17), the same on the tip and on item 16's cut probe
    // X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound): limiter finding (17, 1.30), this family 16 of 17
    {"X-055", "2026-11-26", "the steward (as built it runs the map ECU: its limiter)", "as built", "flat-plane-v8-39-twin-turbo", "pull", "click",
     "the flat-plane twin-turbo V8 as built on the pull, at its limiter: 7 of 17 over its nightly bound 2.33; lowest 1.87, median 2.17, highest 2.63. A TAIL: the limiter is a hard all-cylinder fuel cut bouncing near 25 Hz, about forty episodes a run, each with its own first firing back (mostly 1.0 to 1.5, about one in ten near 2; the steward's read), and the row is the worst of those forty a copy, at a different episode each copy (5.70, 6.30, 7.55, 8.11, 9.92 s), against a reference whose lowest copy is 1.17", "limiter"},
    // X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound): shift 1-2 finding (17, 1.30), this family 13 of 17
    {"X-055", "2026-11-26", "the integrator (the dual clutch's shift; N2 named for the boost)", "as built", "flat-plane-v8-39-twin-turbo", "pull", "click",
     "the flat-plane twin-turbo V8 as built on the pull, its 1-2 upshift on the dual clutch (no shift cut: item 16 does not reach it): 1 of 17 over 2.33 (2.66 at +0.01 K, 6.882 s); lowest 1.23, median 1.61", "shift 1-2"},
    {"X-055", "2026-11-26", "the integrator (the dual clutch's shift; N2 named for the boost)", "as built", "flat-plane-v8-39-twin-turbo", "pull", "click-shift-cut",
     "as its click row (one row under two names, as the shipped pairs): the 1-2 upshift, 1 of 17 over 2.33", "shift 1-2"},
    // The baked commit's soak (3ba103f4, 27 Nov): nine rows red in its one draw; on the tree before them they passed.
    // Their rates by [.boundproof] through scripts/combo-spread.sh, 28 Nov, L: 17 copies at 293.15 +- 0.15 K per event, the judge's own measure, the tree just before 2f6bbbeb (item 20) against 3ba103f4 (L's rerun, 28 Nov, docs/plan/x065-limiter.md at 516d66b1). "Per event" is now true: the rates first
    // entered here on 27 Nov were spread.sh's (the excess at a run's single largest step, the old judge's measure), and
    // this comment called them "per event" wrongly (the steward's words; corrected 28 Nov).
    // Three are sometimes rows of the shift's click (X-048), not made by item 20. Four were ruled "not made by item 20"
    // on 27 Nov: WRONG in the judge's measure (the lead, 28 Nov); they are X-065b, made by item 20's near spot. Two are
    // X-065a, the output limiter under true levels. A soak copy runs at the nominal 293.15 K, so on one sim tree a row
    // reads the same value every night: these rows are red each night on this tree and pass only as known.
    // LEFT 28 Nov (X-068, the judge like for like; 17 nudges on main's sim 22314cde against the restated bound):
    // X-065b is WITHDRAWN, made by the mismatched bound: its four rows (engine.custom+exhaust+sound,
    // engine.wallHeat+sound+voices, fuel+ecu+sound, intake+exhaust+sound / turbo six / tour) read 0 of 17; the owner (L)
    // told. X-065a's supercharged V8 as built / tour reads 0 of 17 and leaves; the rotary's stays, restated (4 of 17).
    // X-052's engine.wallHeat+ecu.model+car.model / turbo six / tour reads 0 of 17 and leaves, as does X-052's limiter on
    // intake+exhaust+voices / turbo six / tour (the row stays a sometimes-row in "the rest", under X-071) and X-055's
    // "the rest" on the flat-plane V8's pull (its limiter and its 1-2 stay).
    // X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound): shift 3-2 sometimes (2, 0.90), this family 1 of 17
    {"X-048", "2026-11-27", "N2 (boost.model), N1 named (the valve)", "valve.model+boost.model+sound.model", "turbo-six", "pull", "click",
     "a sometimes row, the same rate on both trees: 2 of 17 over before item 20, 2 of 17 after (median 2.18 -> 2.32, against the nightly bound 2.67), by [.boundproof] through scripts/combo-spread.sh, 28 Nov, L: 17 copies at 293.15 +- 0.15 K per event, the judge's own measure, the tree just before 2f6bbbeb (item 20) against 3ba103f4; not made by item 20", "shift 3-2"},
    // X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound): shift 2-3 finding (4, 0.87), this family 4 of 17
    {"X-048", "2026-11-27", "N2 (boost.model)", "intake.model+boost.model+sound.model", "turbo-six", "pull", "click",
     "a sometimes row, the same rate on both trees: 1 of 17 over before item 20, 3 of 17 after (median 2.02 -> 2.07, against the nightly bound 2.67), by [.boundproof] through scripts/combo-spread.sh, 28 Nov, L: 17 copies at 293.15 +- 0.15 K per event, the judge's own measure, the tree just before 2f6bbbeb (item 20) against 3ba103f4; not made by item 20", "shift 2-3"},
    // X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound): shift 3-2 finding (10, 1.09), this family 8 of 17
    {"X-048", "2026-11-27", "N2 (boost.model)", "boost.model+fuel.model+sound.model", "turbo-six-mild", "pull", "click",
     "a sometimes row, the same rate on both trees: 1 of 17 over before item 20, 5 of 17 after (median 2.13 -> 2.43, against the nightly bound 3.04), Fisher p 0.18, by [.boundproof] through scripts/combo-spread.sh, 28 Nov, L: 17 copies at 293.15 +- 0.15 K per event, the judge's own measure, the tree just before 2f6bbbeb (item 20) against 3ba103f4; not made by item 20", "shift 3-2"},
    // LEFT 29 Nov (X-065a, the rotary's limiter as built on the tour): CURED by L's look-ahead limiter and the Tailpipe
    // camera's staging (the owner's choice B; sim/listen/listen.fm, model 1): 4 of 17 over on sim 22314cde, 0 of 17 on
    // L's patch (the steward, 18:17, scripts/combo-spread.sh; L's and the lead's spreads 0 of 17); 2.62 -> 1.60 at nominal.
    {nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr},   // the end (an array is never empty)
    // X-068 (the lead's ruling, 28 Nov 19:15; the numbers by the lead's rulings of 20:23): the rows the judge restated
    // like for like puts over, from the steward's table (docs/plan/x068-like-for-like-bound.md section 8, ef2fc6ab and as
    // regenerated at 5aa3c1e9, every event of it held here; plus one row its printed digits read as a tie), read on
    // main's sim 22314cde (content d17e3b18) with [.boundproof] / [.flipproof] at the 17 nudges 293.15 +- 0.15 K against the
    // restated bound (each event against twice the reference's excess at the same event, by name; by time where the
    // reference lacks the name). A row is a finding where 3 or more of 17 are over or its median is over its bound, a
    // sometimes-row where 1 or 2 are over with the median under; numbered once per event family it is over in (Known.h
    // matches per event). Windows the shift-cut ruling accepts (ecu.model without fuel.model, a step of at most 42 at an
    // upshift's cut) are not here. "Two fit, not separated": filed by the lead's fixed order (boost.model in the set: X-048;
    // else a downshift on the V8's pull with fuel+ecu: X-031; else X-044), naming the other. New numbers X-069 to X-074.
    // Rows an existing entry already matches are that entry's (left as they were, their class noted above them).
    {"X-069", "2026-11-28", "none: the integrator's list", "boost.model+fuel.model+car.model", "small-four", "tour", "click",
     "the lift on the pull: lift on the tour, a sometimes: 1 of 17 over, median 0.78; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "lift"},
    {"X-044", "2026-11-26", "the steward (the ECU's overrun cut)", "intake.model+fuel.model+ecu.model", "small-four", "tour", "click",
     "cut on the tour, a finding: 3 of 17 over, median 0.78; this family 2 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "cut"},
    {"X-071", "2026-11-28", "none: the integrator's list", "intake.model+fuel.model+ecu.model", "small-four", "tour", "click",
     "\"the rest\", the steady running between events: the rest on the tour, a finding: 3 of 17 over, median 0.78; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "the rest"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "boost.model+exhaust.model+voices.model", "turbo-six", "pull", "click",
     "upshift on the pull, a sometimes: 1 of 17 over, median 0.84; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 2-3"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "boost.model+fuel.model+ecu.model", "turbo-six", "pull", "click",
     "upshift on the pull, a sometimes: 1 of 17 over, median 0.71; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound)); two fit, not separated: also X-030 (the steward (the ECU's shift cut)); filed X-048 (N2 (boost.model))", "shift 2-3"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "boost.model+voices.model", "turbo-six", "pull", "click",
     "upshift on the pull, a sometimes: 1 of 17 over, median 0.84; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 2-3"},
    {"X-070", "2026-11-28", "none: the integrator's list", "intake.model+exhaust.model+ecu.model", "turbo-six", "pull", "click",
     "the start: start on the pull, a sometimes: 1 of 17 over, median 0.67; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "start"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "valve.model+boost.model+sound.model", "turbo-six", "pull", "click",
     "upshift on the pull, a sometimes: 2 of 17 over, median 0.90; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 2-3"},
    {"X-071", "2026-11-28", "none: the integrator's list", "exhaust.model+ecu.model+sound.model", "turbo-six", "tour", "click",
     "\"the rest\", the steady running between events: the rest on the tour, a finding: 3 of 17 over, median 0.74; this family 3 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "the rest"},
    {"X-071", "2026-11-28", "none: the integrator's list", "intake.model+exhaust.model+voices.model", "turbo-six", "tour", "click",
     "\"the rest\", the steady running between events: the rest on the tour, a sometimes: 1 of 17 over, median 0.85; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "the rest"},
    {"X-069", "2026-11-28", "N2 (boost.model on the mild six's pull)", "boost.model+ecu.model+sound.model", "turbo-six-mild", "pull", "click",
     "the lift on the pull: lift on the pull, a finding: 7 of 17 over, median 0.90; this family 4 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "lift"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "boost.model+ecu.model+sound.model", "turbo-six-mild", "pull", "click",
     "downshift on the pull, a finding: 7 of 17 over, median 0.90; this family 4 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound)); two fit, not separated: also X-044 (the steward (the ECU's overrun cut)); filed X-048 (N2 (boost.model))", "shift 3-2"},
    {"X-069", "2026-11-28", "N2 (boost.model on the mild six's pull)", "boost.model+ecu.model+voices.model", "turbo-six-mild", "pull", "click",
     "the lift on the pull: lift on the pull, a finding: 5 of 17 over, median 0.77; this family 4 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "lift"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "boost.model+ecu.model+voices.model", "turbo-six-mild", "pull", "click",
     "downshift on the pull, a finding: 5 of 17 over, median 0.77; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound)); two fit, not separated: also X-044 (the steward (the ECU's overrun cut)); filed X-048 (N2 (boost.model))", "shift 3-2"},
    {"X-069", "2026-11-28", "N2 (boost.model on the mild six's pull)", "boost.model+exhaust.model+ecu.model", "turbo-six-mild", "pull", "click",
     "the lift on the pull: lift on the pull, a finding: 5 of 17 over, median 0.77; this family 4 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "lift"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "boost.model+exhaust.model+ecu.model", "turbo-six-mild", "pull", "click",
     "downshift on the pull, a finding: 5 of 17 over, median 0.77; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound)); two fit, not separated: also X-044 (the steward (the ECU's overrun cut)); filed X-048 (N2 (boost.model))", "shift 3-2"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "boost.model+exhaust.model+sound.model", "turbo-six-mild", "pull", "click",
     "upshift on the pull, a finding: 13 of 17 over, median 1.06; this family 11 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound)); already matched today by X-048's event-less entry", "shift 1-2"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "boost.model+exhaust.model+sound.model", "turbo-six-mild", "pull", "click",
     "downshift on the pull, a finding: 13 of 17 over, median 1.06; this family 6 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 3-2"},
    {"X-071", "2026-11-28", "none: the integrator's list", "boost.model+exhaust.model+sound.model", "turbo-six-mild", "pull", "click",
     "\"the rest\", the steady running between events: the rest on the pull, a finding: 13 of 17 over, median 1.06; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "the rest"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "boost.model+exhaust.model+voices.model", "turbo-six-mild", "pull", "click",
     "upshift on the pull, a finding: 8 of 17 over, median 1.00; this family 6 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound)); already matched today by X-048's event-less entry", "shift 1-2"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "boost.model+exhaust.model+voices.model", "turbo-six-mild", "pull", "click",
     "downshift on the pull, a finding: 8 of 17 over, median 1.00; this family 3 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 3-2"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "boost.model+fuel.model+ecu.model", "turbo-six-mild", "pull", "click",
     "downshift on the pull, a finding: 11 of 17 over, median 1.18; this family 8 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound)); two fit, not separated: also X-044 (the steward (the ECU's overrun cut)); filed X-048 (N2 (boost.model))", "shift 3-2"},
    {"X-069", "2026-11-28", "N2 (boost.model on the mild six's pull)", "boost.model+fuel.model+ecu.model", "turbo-six-mild", "pull", "click",
     "the lift on the pull: lift on the pull, a finding: 11 of 17 over, median 1.18; this family 7 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "lift"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "boost.model+fuel.model+sound.model", "turbo-six-mild", "pull", "click",
     "upshift on the pull, a finding: 10 of 17 over, median 1.09; this family 3 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 1-2"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "boost.model+fuel.model+sound.model", "turbo-six-mild", "pull", "click",
     "upshift on the pull, a finding: 10 of 17 over, median 1.09; this family 3 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 2-3"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "boost.model+sound.model+voices.model", "turbo-six-mild", "pull", "click",
     "upshift on the pull, a finding: 13 of 17 over, median 1.07; this family 11 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound)); already matched today by X-048's event-less entry", "shift 1-2"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "boost.model+sound.model+voices.model", "turbo-six-mild", "pull", "click",
     "downshift on the pull, a finding: 13 of 17 over, median 1.07; this family 5 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 3-2"},
    {"X-071", "2026-11-28", "none: the integrator's list", "boost.model+sound.model+voices.model", "turbo-six-mild", "pull", "click",
     "\"the rest\", the steady running between events: the rest on the pull, a finding: 13 of 17 over, median 1.07; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "the rest"},
    {"X-069", "2026-11-28", "N2 (boost.model on the mild six's pull)", "engine.custom+boost.model+exhaust.model", "turbo-six-mild", "pull", "click",
     "the lift on the pull: lift on the pull, a finding: 5 of 17 over, median 0.97; this family 4 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "lift"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "engine.custom+boost.model+exhaust.model", "turbo-six-mild", "pull", "click",
     "upshift on the pull, a finding: 5 of 17 over, median 0.97; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 1-2"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "engine.custom+boost.model+fuel.model", "turbo-six-mild", "pull", "click",
     "downshift on the pull, a finding: 5 of 17 over, median 0.99; this family 4 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 3-2"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "engine.custom+boost.model+fuel.model", "turbo-six-mild", "pull", "click",
     "upshift on the pull, a finding: 5 of 17 over, median 0.99; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 2-3"},
    {"X-069", "2026-11-28", "N2 (boost.model on the mild six's pull)", "engine.custom+boost.model+sound.model", "turbo-six-mild", "pull", "click",
     "the lift on the pull: lift on the pull, a finding: 8 of 17 over, median 1.00; this family 5 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "lift"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "engine.custom+boost.model+sound.model", "turbo-six-mild", "pull", "click",
     "downshift on the pull, a finding: 8 of 17 over, median 1.00; this family 4 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 3-2"},
    {"X-069", "2026-11-28", "N2 (boost.model on the mild six's pull)", "engine.custom+boost.model+voices.model", "turbo-six-mild", "pull", "click",
     "the lift on the pull: lift on the pull, a finding: 7 of 17 over, median 0.95; this family 5 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "lift"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "engine.custom+boost.model+voices.model", "turbo-six-mild", "pull", "click",
     "upshift on the pull, a finding: 7 of 17 over, median 0.95; this family 2 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 1-2"},
    {"X-070", "2026-11-28", "none: the integrator's list", "engine.custom+exhaust.model+car.model", "turbo-six-mild", "pull", "click",
     "the start: start on the pull, a sometimes: 2 of 17 over, median 0.70; this family 2 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "start"},
    {"X-069", "2026-11-28", "N2 (boost.model on the mild six's pull)", "engine.wallHeat+boost.model+ecu.model", "turbo-six-mild", "pull", "click",
     "the lift on the pull: lift on the pull, a finding: 13 of 17 over, median 1.19; this family 11 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "lift"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "engine.wallHeat+boost.model+ecu.model", "turbo-six-mild", "pull", "click",
     "downshift on the pull, a finding: 13 of 17 over, median 1.19; this family 9 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound)); two fit, not separated: also X-044 (the steward (the ECU's overrun cut)); filed X-048 (N2 (boost.model))", "shift 3-2"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "engine.wallHeat+boost.model+exhaust.model", "turbo-six-mild", "pull", "click",
     "downshift on the pull, a finding: 9 of 17 over, median 1.01; this family 5 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 3-2"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "engine.wallHeat+boost.model+exhaust.model", "turbo-six-mild", "pull", "click",
     "upshift on the pull, a finding: 9 of 17 over, median 1.01; this family 4 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 1-2"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "engine.wallHeat+boost.model+exhaust.model", "turbo-six-mild", "pull", "click",
     "upshift on the pull, a finding: 9 of 17 over, median 1.01; this family 4 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 2-3"},
    {"X-069", "2026-11-28", "N2 (boost.model on the mild six's pull)", "engine.wallHeat+boost.model+exhaust.model", "turbo-six-mild", "pull", "click",
     "the lift on the pull: lift on the pull, a finding: 9 of 17 over, median 1.01; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "lift"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "engine.wallHeat+boost.model+voices.model", "turbo-six-mild", "pull", "click",
     "downshift on the pull, a finding: 9 of 17 over, median 1.02; this family 5 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 3-2"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "engine.wallHeat+boost.model+voices.model", "turbo-six-mild", "pull", "click",
     "upshift on the pull, a finding: 9 of 17 over, median 1.02; this family 4 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 1-2"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "engine.wallHeat+boost.model+voices.model", "turbo-six-mild", "pull", "click",
     "upshift on the pull, a finding: 9 of 17 over, median 1.02; this family 4 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 2-3"},
    {"X-069", "2026-11-28", "N2 (boost.model on the mild six's pull)", "engine.wallHeat+boost.model+voices.model", "turbo-six-mild", "pull", "click",
     "the lift on the pull: lift on the pull, a finding: 9 of 17 over, median 1.02; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "lift"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "intake.model+boost.model+fuel.model", "turbo-six-mild", "pull", "click",
     "downshift on the pull, a finding: 8 of 17 over, median 0.99; this family 3 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 3-2"},
    {"X-071", "2026-11-28", "none: the integrator's list", "intake.model+boost.model+fuel.model", "turbo-six-mild", "pull", "click",
     "\"the rest\", the steady running between events: the rest on the pull, a finding: 8 of 17 over, median 0.99; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "the rest"},
    {"X-069", "2026-11-28", "N2 (boost.model on the mild six's pull)", "valve.model+boost.model+ecu.model", "turbo-six-mild", "pull", "click",
     "the lift on the pull: lift on the pull, a finding: 5 of 17 over, median 0.88; this family 4 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "lift"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "valve.model+boost.model+ecu.model", "turbo-six-mild", "pull", "click",
     "downshift on the pull, a finding: 5 of 17 over, median 0.88; this family 2 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound)); two fit, not separated: also X-044 (the steward (the ECU's overrun cut)); filed X-048 (N2 (boost.model))", "shift 3-2"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "valve.model+boost.model+sound.model", "turbo-six-mild", "pull", "click",
     "downshift on the pull, a finding: 9 of 17 over, median 1.01; this family 6 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 3-2"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "valve.model+boost.model+sound.model", "turbo-six-mild", "pull", "click",
     "upshift on the pull, a finding: 9 of 17 over, median 1.01; this family 5 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 1-2"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "valve.model+boost.model+sound.model", "turbo-six-mild", "pull", "click",
     "upshift on the pull, a finding: 9 of 17 over, median 1.01; this family 5 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 2-3"},
    {"X-074", "2026-11-28", "N2 (boost.model on the mild six's tour)", "boost.model+car.model+sound.model", "turbo-six-mild", "tour", "click",
     "a cut without ecu.model: cut on the tour, a finding: 7 of 17 over, median 0.95; this family 7 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "cut"},
    {"X-074", "2026-11-28", "N2 (boost.model on the mild six's tour)", "engine.custom+boost.model+exhaust.model", "turbo-six-mild", "tour", "click",
     "a cut without ecu.model: cut on the tour, a finding: 4 of 17 over, median 0.92; this family 4 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "cut"},
    {"X-074", "2026-11-28", "N2 (boost.model on the mild six's tour)", "engine.custom+boost.model+sound.model", "turbo-six-mild", "tour", "click",
     "a cut without ecu.model: cut on the tour, a finding: 6 of 17 over, median 0.90; this family 6 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "cut"},
    {"X-074", "2026-11-28", "N2 (boost.model on the mild six's tour)", "engine.custom+boost.model+voices.model", "turbo-six-mild", "tour", "click",
     "a cut without ecu.model: cut on the tour, a finding: 4 of 17 over, median 0.93; this family 4 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "cut"},
    {"X-074", "2026-11-28", "none: the integrator's list", "engine.wallHeat+car.model+voices.model", "turbo-six-mild", "tour", "click",
     "a cut without ecu.model: cut on the tour, a sometimes: 1 of 17 over, median 0.74; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "cut"},
    // (all / turbo-v8-dual / pull's upshift, 3 of 17: its over windows are click-shift-cuts at the 2-3, held by X-030's
    // family entry, +fuel.model+ecu.model / * / pull, since "all" holds fuel.model; no record of its own: the steward's
    // re-read on 7c9f9b44, 28 Nov)
    {"X-048", "2026-11-26", "N2 (boost.model)", "boost.model+fuel.model+car.model", "turbo-v8-dual", "pull", "click",
     "upshift on the pull: 4 of 17 over, median 0.84 (X-068, 28 Nov); against its control (nothing switched on, the same 17 nudges) 4 v 0, Fisher p 0.10: a sometimes-row by the control rule (29 Nov), not a finding; held under either click name (the lead's ruling, 29 Nov 00:39)", "shift 2-3"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "boost.model+fuel.model+ecu.model", "turbo-v8-dual", "pull", "click",
     "upshift on the pull, a finding: 4 of 17 over, median 0.96; this family 4 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound)); two fit, not separated: also X-030 (the steward (the ECU's shift cut)); filed X-048 (N2 (boost.model))", "shift 2-3"},
    {"X-072", "2026-11-28", "X (car.model)", "car.model+sound.model+voices.model", "turbo-v8-dual", "pull", "click",
     "car.model in the set with neither boost.model nor ecu.model, on a pull: upshift on the pull, a finding: 11 of 17 over, median 1.07; this family 9 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 2-3"},
    {"X-072", "2026-11-28", "X (car.model)", "car.model+sound.model+voices.model", "turbo-v8-dual", "pull", "click",
     "car.model in the set with neither boost.model nor ecu.model, on a pull: limiter on the pull, a finding: 11 of 17 over, median 1.07; this family 3 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "limiter"},
    {"X-030", "2026-11-25", "the steward (the ECU's shift cut)", "ecu.model+car.model+voices.model", "turbo-v8-dual", "pull", "click",
     "upshift on the pull, a finding: 8 of 17 over, median 1.00; this family 8 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound)); X's binary: every over copy at the 2-3 a click (9 of 17 there; the steward's variant 8, one copy at 1.000 of its bound), none at the ruled cut", "shift 2-3"},
    {"X-052", "2026-11-26", "the steward (ecu.model's limiter)", "ecu.model+car.model+voices.model", "turbo-v8-dual", "pull", "click",
     "limiter on the pull, a finding: 8 of 17 over, median 1.00; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "limiter"},
    {"X-072", "2026-11-28", "X (car.model)", "engine.custom+car.model+sound.model", "turbo-v8-dual", "pull", "click",
     "car.model in the set with neither boost.model nor ecu.model, on a pull: limiter on the pull, a finding: 10 of 17 over, median 1.02; this family 6 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "limiter"},
    {"X-072", "2026-11-28", "X (car.model)", "engine.custom+car.model+sound.model", "turbo-v8-dual", "pull", "click",
     "car.model in the set with neither boost.model nor ecu.model, on a pull: upshift on the pull, a finding: 10 of 17 over, median 1.02; this family 6 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 1-2"},
    {"X-072", "2026-11-28", "X (car.model)", "engine.custom+car.model+sound.model", "turbo-v8-dual", "pull", "click",
     "car.model in the set with neither boost.model nor ecu.model, on a pull: upshift on the pull, a finding: 10 of 17 over, median 1.02; this family 6 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 2-3"},
    {"X-030", "2026-11-25", "the steward (the ECU's shift cut)", "engine.custom+ecu.model+car.model", "turbo-v8-dual", "pull", "click",
     "upshift on the pull, a finding: 3 of 17 over, median 0.93; this family 2 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound)); X's binary: 2 of 17 copies over as a click; its 5 others over only at the ruled cut (no fuel.model: the shift-cut ruling accepts them)", "shift 2-3"},
    {"X-052", "2026-11-26", "the steward (ecu.model's limiter)", "engine.custom+ecu.model+car.model", "turbo-v8-dual", "pull", "click",
     "limiter on the pull, a finding: 3 of 17 over, median 0.93; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "limiter"},
    {"X-072", "2026-11-28", "X (car.model)", "engine.custom+engine.wallHeat+car.model", "turbo-v8-dual", "pull", "click",
     "car.model in the set with neither boost.model nor ecu.model, on a pull: upshift on the pull, a finding: 10 of 17 over, median 1.02; this family 7 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 1-2"},
    {"X-072", "2026-11-28", "X (car.model)", "engine.custom+engine.wallHeat+car.model", "turbo-v8-dual", "pull", "click",
     "car.model in the set with neither boost.model nor ecu.model, on a pull: upshift on the pull, a finding: 10 of 17 over, median 1.02; this family 7 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 2-3"},
    {"X-072", "2026-11-28", "X (car.model)", "engine.custom+engine.wallHeat+car.model", "turbo-v8-dual", "pull", "click",
     "car.model in the set with neither boost.model nor ecu.model, on a pull: limiter on the pull, a finding: 10 of 17 over, median 1.02; this family 5 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "limiter"},
    {"X-073", "2026-11-28", "none: the integrator's list", "engine.custom+engine.wallHeat+fuel.model", "turbo-v8-dual", "pull", "click",
     "an upshift with none of boost.model, ecu.model and car.model: upshift on the pull, a finding: 3 of 17 over, median 0.87; this family 3 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 1-2"},
    {"X-073", "2026-11-28", "none: the integrator's list", "engine.custom+engine.wallHeat+fuel.model", "turbo-v8-dual", "pull", "click",
     "an upshift with none of boost.model, ecu.model and car.model: upshift on the pull, a finding: 3 of 17 over, median 0.87; this family 3 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 2-3"},
    {"X-072", "2026-11-28", "X (car.model)", "engine.custom+fuel.model+car.model", "turbo-v8-dual", "pull", "click",
     "car.model in the set with neither boost.model nor ecu.model, on a pull: upshift on the pull, a finding: 9 of 17 over, median 1.01; this family 6 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 2-3"},
    {"X-072", "2026-11-28", "X (car.model)", "engine.custom+fuel.model+car.model", "turbo-v8-dual", "pull", "click",
     "car.model in the set with neither boost.model nor ecu.model, on a pull: limiter on the pull, a finding: 9 of 17 over, median 1.01; this family 6 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "limiter"},
    {"X-073", "2026-11-28", "none: the integrator's list", "engine.custom+fuel.model+voices.model", "turbo-v8-dual", "pull", "click",
     "an upshift with none of boost.model, ecu.model and car.model: upshift on the pull, a finding: 3 of 17 over, median 0.86; this family 3 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 1-2"},
    {"X-073", "2026-11-28", "none: the integrator's list", "engine.custom+fuel.model+voices.model", "turbo-v8-dual", "pull", "click",
     "an upshift with none of boost.model, ecu.model and car.model: upshift on the pull, a finding: 3 of 17 over, median 0.86; this family 3 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 2-3"},
    {"X-072", "2026-11-28", "X (car.model)", "engine.wallHeat+car.model+sound.model", "turbo-v8-dual", "pull", "click",
     "car.model in the set with neither boost.model nor ecu.model, on a pull: limiter on the pull, a finding: 16 of 17 over, median 1.07; this family 12 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "limiter"},
    {"X-072", "2026-11-28", "X (car.model)", "engine.wallHeat+car.model+sound.model", "turbo-v8-dual", "pull", "click",
     "car.model in the set with neither boost.model nor ecu.model, on a pull: upshift on the pull, a finding: 16 of 17 over, median 1.07; this family 10 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 1-2"},
    {"X-072", "2026-11-28", "X (car.model)", "engine.wallHeat+car.model+sound.model", "turbo-v8-dual", "pull", "click",
     "car.model in the set with neither boost.model nor ecu.model, on a pull: upshift on the pull, a finding: 16 of 17 over, median 1.07; this family 10 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 2-3"},
    {"X-072", "2026-11-28", "X (car.model)", "engine.wallHeat+car.model+voices.model", "turbo-v8-dual", "pull", "click",
     "car.model in the set with neither boost.model nor ecu.model, on a pull: upshift on the pull, a finding: 7 of 17 over, median 0.98; this family 5 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 1-2"},
    {"X-072", "2026-11-28", "X (car.model)", "engine.wallHeat+car.model+voices.model", "turbo-v8-dual", "pull", "click",
     "car.model in the set with neither boost.model nor ecu.model, on a pull: upshift on the pull, a finding: 7 of 17 over, median 0.98; this family 5 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 2-3"},
    {"X-072", "2026-11-28", "X (car.model)", "engine.wallHeat+car.model+voices.model", "turbo-v8-dual", "pull", "click",
     "car.model in the set with neither boost.model nor ecu.model, on a pull: limiter on the pull, a finding: 7 of 17 over, median 0.98; this family 3 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "limiter"},
    {"X-073", "2026-11-28", "none: the integrator's list", "engine.wallHeat+exhaust.model+voices.model", "turbo-v8-dual", "pull", "click",
     "an upshift with none of boost.model, ecu.model and car.model: upshift on the pull, a finding: 3 of 17 over, median 0.87; this family 3 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 2-3"},
    {"X-044", "2026-11-26", "the steward (the ECU's overrun cut)", "fuel.model+ecu.model+car.model", "turbo-v8-dual", "pull", "click",
     "downshift on the pull, a finding: 9 of 17 over, median 1.02; this family 8 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound)); two fit, not separated: also X-031 (the steward (the ECU's downshift)); filed X-044 (the steward (the ECU's overrun cut)); bounded by time / by the whole run in 8 over windows: not proved like for like", "shift 3-2"},
    {"X-052", "2026-11-26", "the steward (ecu.model's limiter)", "fuel.model+ecu.model+car.model", "turbo-v8-dual", "pull", "click",
     "limiter on the pull, a finding: 9 of 17 over, median 1.02; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "limiter"},
    {"X-030", "2026-11-25", "the steward (the ECU's shift cut)", "fuel.model+ecu.model+car.model", "turbo-v8-dual", "pull", "click",
     "upshift on the pull, a finding: 9 of 17 over, median 1.02; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound)); X's binary: its 1 over copy a click, not at the cut", "shift 2-3"},
    {"X-072", "2026-11-28", "X (car.model)", "intake.model+car.model+sound.model", "turbo-v8-dual", "pull", "click",
     "car.model in the set with neither boost.model nor ecu.model, on a pull: upshift on the pull, a finding: 12 of 17 over, median 1.04; this family 9 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 2-3"},
    {"X-072", "2026-11-28", "X (car.model)", "intake.model+car.model+sound.model", "turbo-v8-dual", "pull", "click",
     "car.model in the set with neither boost.model nor ecu.model, on a pull: limiter on the pull, a finding: 12 of 17 over, median 1.04; this family 6 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "limiter"},
    {"X-072", "2026-11-28", "X (car.model)", "intake.model+exhaust.model+car.model", "turbo-v8-dual", "pull", "click",
     "car.model in the set with neither boost.model nor ecu.model, on a pull: upshift on the pull, a sometimes: 2 of 17 over, median 0.89; this family 2 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 2-3"},
    {"X-071", "2026-11-28", "none: the integrator's list", "engine.custom+exhaust.model+fuel.model", "turbo-v8-dual", "tour", "click",
     "\"the rest\", the steady running between events: the rest on the tour, a finding: 3 of 17 over, median 0.83; this family 3 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "the rest"},
    {"X-071", "2026-11-28", "none: the integrator's list", "engine.custom+fuel.model+car.model", "turbo-v8-dual", "tour", "click",
     "\"the rest\", the steady running between events: the rest on the tour, a finding: 4 of 17 over, median 0.88; this family 4 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "the rest"},
    {"X-044", "2026-11-26", "the steward (the ECU's overrun cut)", "valve.model+fuel.model+ecu.model", "turbo-v8-dual", "tour", "click",
     "cut on the tour, a finding: 4 of 17 over, median 0.86; this family 4 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "cut"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "boost.model+ecu.model+sound.model", "v8", "pull", "click",
     "downshift on the pull, a sometimes: 1 of 17 over, median 0.83; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound)); two fit, not separated: also X-044 (the steward (the ECU's overrun cut)); filed X-048 (N2 (boost.model))", "shift 3-2"},
    {"X-069", "2026-11-28", "none: the integrator's list", "boost.model+exhaust.model+fuel.model", "v8", "pull", "click",
     "the lift on the pull: lift on the pull, a sometimes: 1 of 17 over, median 0.84; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "lift"},
    {"X-069", "2026-11-28", "none: the integrator's list", "boost.model+fuel.model+voices.model", "v8", "pull", "click",
     "the lift on the pull: lift on the pull, a sometimes: 1 of 17 over, median 0.85; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "lift"},
    {"X-069", "2026-11-28", "none: the integrator's list", "ecu.model+sound.model+voices.model", "v8", "pull", "click",
     "the lift on the pull: lift on the pull, a sometimes: 1 of 17 over, median 0.67; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "lift"},
    {"X-069", "2026-11-28", "none: the integrator's list", "engine.custom+exhaust.model+fuel.model", "v8", "pull", "click",
     "the lift on the pull: lift on the pull, a sometimes: 2 of 17 over, median 0.77; this family 2 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "lift"},
    {"X-069", "2026-11-28", "none: the integrator's list", "engine.custom+valve.model+ecu.model", "v8", "pull", "click",
     "the lift on the pull: lift on the pull, a sometimes: 1 of 17 over, median 0.70; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "lift"},
    {"X-069", "2026-11-28", "none: the integrator's list", "engine.custom+valve.model+intake.model", "v8", "pull", "click",
     "the lift on the pull: lift on the pull, a sometimes: 1 of 17 over, median 0.73; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "lift"},
    {"X-069", "2026-11-28", "none: the integrator's list", "engine.wallHeat+boost.model+ecu.model", "v8", "pull", "click",
     "the lift on the pull: lift on the pull, a finding: 3 of 17 over, median 0.83; this family 2 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "lift"},
    {"X-048", "2026-11-26", "N2 (boost.model)", "engine.wallHeat+boost.model+ecu.model", "v8", "pull", "click",
     "downshift on the pull, a finding: 3 of 17 over, median 0.83; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound)); two fit, not separated: also X-044 (the steward (the ECU's overrun cut)); filed X-048 (N2 (boost.model))", "shift 3-2"},
    {"X-069", "2026-11-28", "none: the integrator's list", "engine.wallHeat+boost.model+fuel.model", "v8", "pull", "click",
     "the lift on the pull: lift on the pull, a sometimes: 1 of 17 over, median 0.84; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "lift"},
    {"X-073", "2026-11-28", "none: the integrator's list", "engine.wallHeat+exhaust.model+voices.model", "v8", "pull", "click",
     "an upshift with none of boost.model, ecu.model and car.model: upshift on the pull, a sometimes: 1 of 17 over, median 0.85; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 2-3"},
    {"X-069", "2026-11-28", "none: the integrator's list", "engine.wallHeat+valve.model+ecu.model", "v8", "pull", "click",
     "the lift on the pull: lift on the pull, a sometimes: 1 of 17 over, median 0.72; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "lift"},
    {"X-072", "2026-11-28", "X (car.model)", "exhaust.model+fuel.model+car.model", "v8", "pull", "click",
     "car.model in the set with neither boost.model nor ecu.model, on a pull: downshift on the pull, a finding: 6 of 17 over, median 0.86; this family 4 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "shift 3-2"},
    {"X-072", "2026-11-28", "X (car.model)", "exhaust.model+fuel.model+car.model", "v8", "pull", "click",
     "car.model in the set with neither boost.model nor ecu.model, on a pull: limiter on the pull, a finding: 6 of 17 over, median 0.86; this family 2 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound)); bounded by time / by the whole run in 2 over windows: not proved like for like", "limiter"},
    {"X-069", "2026-11-28", "none: the integrator's list", "valve.model+boost.model+fuel.model", "v8", "pull", "click",
     "the lift on the pull: lift on the pull, a finding: 3 of 17 over, median 0.80; this family 3 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "lift"},
    {"X-044", "2026-11-26", "the steward (the ECU's overrun cut)", "engine.wallHeat+fuel.model+ecu.model", "v8", "tour", "click",
     "cut on the tour, a sometimes: 1 of 17 over, median 0.75; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "cut"},
    {"X-044", "2026-11-26", "the steward (the ECU's overrun cut)", "fuel.model+ecu.model+voices.model", "v8", "tour", "click",
     "cut on the tour, a sometimes: 1 of 17 over, median 0.75; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "cut"},
    {"X-044", "2026-11-26", "the steward (the ECU's overrun cut)", "fuel.model+ecu.model", "v8", "tour", "click",
     "cut on the tour, a sometimes: 1 of 17 over, median 0.75; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound))", "cut"},
    {"X-069", "2026-11-28", "none: the integrator's list", "engine.wallHeat+ecu.model+voices.model", "v8", "pull", "click",
     "the lift on the pull: lift on the pull, a sometimes: 1 of 17 over, median 0.82; this family 1 of 17 (X-068 (28 Nov; main's sim 22314cde; [.boundproof]/[.flipproof] at 17 nudges against the restated bound)); not in the steward's table, whose printed two decimals read its one over copy as a tie (1.96 against 1.96 at -0.11 K, 10.570 s): over unrounded on X's binary; its shift windows over only at the ruled cut (ecu.model without fuel.model)", "lift"},
    // X-068 as ruled (29 Nov 00:01, 00:39 and 02:55: own references, the max form, the fallback by kind of event, one
    // construction for every reference): the rows the whole local nightly put over that no record held (X's page
    // docs/handoffs/patches/x068-judge-ruled.md), each judged by the control rule (docs/testing.md, item 7): a finding is
    // separable from its control (Fisher p under 0.05) or has its median over the bound; a sometimes-row is over at the
    // nominal draw and not separable. Numbered by the 28 Nov rule: an existing number where the event family and its
    // switch match; else one new number for the family (X-077: the lift on the pull with none of boost.model, ecu.model
    // and car.model, cured the same day by L's X-065 B, 3 of 17 -> 0, and left; X-078: a cut on the flip timeline).
    {"X-048", "2026-11-29", "N2 (boost.model)", "boost.model+ecu.model+sound.model", "turbo-six", "tour", "click",
     "the lift on the tour, by time (the reference's lift samples belong to its limiter and cut), 2.24 of 2.19 at 9.65 s: 3 of 17 over against its control's 0 (none / turbo-six / tour, median 0.67), Fisher p 0.23: a sometimes-row (the steward's 17 copies with controls, 28 Nov (the queue, 23:07), main's sim 22314cde; the nominal unchanged on X's patch, 29 Nov)", "lift"},
    {"X-048", "2026-11-29", "N2 (boost.model)", "boost.model+ecu.model+voices.model", "turbo-six", "tour", "click",
     "the lift on the tour, by time, 2.25 of 2.19 at 9.65 s: 1 of 17 over against its control's 0: a sometimes-row (the steward's 17 copies with controls, 28 Nov (the queue, 23:07), main's sim 22314cde; the nominal unchanged on X's patch, 29 Nov)", "lift"},
    {"X-048", "2026-11-29", "N2 (boost.model)", "boost.model+exhaust.model+ecu.model", "turbo-six", "tour", "click",
     "the lift on the tour, by time, 2.28 of 2.19 at 9.65 s: 1 of 17 over against its control's 0: a sometimes-row (the steward's 17 copies with controls, 28 Nov (the queue, 23:07), main's sim 22314cde; the nominal unchanged on X's patch, 29 Nov)", "lift"},
    {"X-053", "2026-11-29", "the integrator (a switch taken while running)", "flip intake.model", "turbo-six", "flip", "click",
     "the flip window against the flip timeline's own reference (no flip, every switch off), by time, 2.64 of 2.33 at 5.04 s: 6 of 17 over against the no-flip control's 0 (median 0.88 of the bound), Fisher p 0.018: a finding (the steward's 17 copies with controls, 29 Nov 02:16 to 02:54, the dev build of X's patch (c58a6215) on 50aa4a1e, main's sim 22314cde)", "flip"},
    {"X-053", "2026-11-29", "the integrator (a switch taken while running)", "flip valve.model", "turbo-six", "flip", "click",
     "the flip window, by time, 2.64 of 2.33 at 5.04 s: 4 of 17 over against the no-flip control's 0, Fisher p 0.10: a sometimes-row (the steward's 17 copies with controls, 29 Nov 02:16 to 02:54, the dev build of X's patch (c58a6215) on 50aa4a1e, main's sim 22314cde)", "flip"},
    {"X-053", "2026-11-29", "the integrator (a switch taken while running)", "flip all at once", "turbo-six", "flip", "click",
     "the flip window with every switch flipped in one block, by time, 2.40 of 2.33 at 5.04 s: 2 of 17 over against the no-flip control's 0, Fisher p 0.49: a sometimes-row; also over in 1 copy each at the limiter and a cut (the steward's 17 copies with controls, 29 Nov 02:16 to 02:54, the dev build of X's patch (c58a6215) on 50aa4a1e, main's sim 22314cde)", "flip"},
    {"X-053", "2026-11-29", "the integrator (a switch taken while running)", "flip engine.wallHeat", "v8", "flip", "click",
     "the flip window on the V8's pull, by time, 2.27 of 2.24 at 6.64 s: 2 of 17 over against the no-flip control's 0, Fisher p 0.49: a sometimes-row (the steward's 17 copies with controls, 29 Nov 02:16 to 02:54, the dev build of X's patch (c58a6215) on 50aa4a1e, main's sim 22314cde)", "flip"},
    {"X-053", "2026-11-29", "the integrator (a switch taken while running)", "flip voices.model", "v8", "flip", "click",
     "the flip window on the V8's pull, by time, 2.34 of 2.24 at 6.56 s: 2 of 17 over against the no-flip control's 0, Fisher p 0.49: a sometimes-row (the steward's 17 copies with controls, 29 Nov 02:16 to 02:54, the dev build of X's patch (c58a6215) on 50aa4a1e, main's sim 22314cde)", "flip"},
    {"X-078", "2026-11-29", "none: the integrator's list", "flip engine.custom", "turbo-six", "flip", "click",
     "a cut on the flip timeline (engine.custom flipped moves the redline, and the limiter's cut with it), by name, 2.02 of 2.00 at 11.16 s: 1 of 17 over against the no-flip control's 0: a sometimes-row; its flip window is over in 4 of 17 too (p 0.10 against 0), not separable (the steward's 17 copies with controls, 29 Nov 02:16 to 02:54, the dev build of X's patch (c58a6215) on 50aa4a1e, main's sim 22314cde)", "cut"},
    // L's X-065 B (29 Nov; the owner's choice B and the look-ahead limiter in model 1): the rows the whole nightly put over
    // at nominal on it that no record held (X's play, 17:14 to 18:05), each at the same rate on both trees by rules 2
    // and 3 (docs/testing.md): sometimes-rows, not made by the change. Also cured by it, 0 of 17 on the new tree:
    // X-074's diesel cut (1 -> 0) and X-077 (3 -> 0), which leave; X-030's family record stays (silent on all /
    // turbo-v8-dual / pull, 3 -> 0, it holds other rows); X-065a, above.
    {"X-030", "2026-11-29", "the steward (the ECU's shift cut)", "ecu.model+car.model+sound.model", "turbo-v8-dual", "pull", "click",
     "the 2-3 upshift on the pull, by name, 2.69 of 2.58 at 8.35 s on L's X-065 B (2.53 of 2.58 before it, at nominal): 5 of 17 over before, 7 of 17 after, Fisher p 0.72: a sometimes-row, the same rate on both trees, not made by the change (the steward's 17 copies on two trees, 29 Nov 18:17: main's sim 22314cde against L's X-065 B (sim/listen/listen.fm), scripts/combo-spread.sh; L's second patch reads the same window lines to the digit)", "shift 2-3"},
    {"X-073", "2026-11-29", "none: the integrator's list", "engine.custom+fuel.model+sound.model", "turbo-v8-dual", "pull", "click",
     "an upshift with none of boost.model, ecu.model and car.model: the 2-3 on the pull, by name, 2.78 of 2.58 at 8.59 s on L's X-065 B: 1 of 17 over before, 2 of 17 after, Fisher p 1.00: a sometimes-row, the same rate on both trees, not made by the change (the steward's 17 copies on two trees, 29 Nov 18:17: main's sim 22314cde against L's X-065 B (sim/listen/listen.fm), scripts/combo-spread.sh; L's second patch reads the same window lines to the digit)", "shift 2-3"},
    {"X-048", "2026-11-29", "N2 (boost.model)", "engine.wallHeat+boost.model+sound.model", "turbo-six-mild", "pull", "click",
     "the 3-2 downshift on the pull, by name, 2.62 of 2.53 at 11.31 s on L's X-065 B: 6 of 17 over before, 9 of 17 after, Fisher p 0.49: a sometimes-row, the same rate on both trees, not made by the change (the steward's 17 copies on two trees, 29 Nov 18:17: main's sim 22314cde against L's X-065 B (sim/listen/listen.fm), scripts/combo-spread.sh; L's second patch reads the same window lines to the digit)", "shift 3-2"},
};
