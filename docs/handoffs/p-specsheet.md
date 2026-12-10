# specsheet/: apply_spec's rules as a C++ library (P), a patch for the steward's read

**What is done and what is not:**
1. **Done:** `docs/handoffs/patches/p-specsheet.patch` (`git apply`). It holds the static library `tee_specsheet`
   (`specsheet/`, no I/O; it links `tee/Build.h`, `tee/Fields.h` and nlohmann/json only) and its tests
   (`tests/specsheet/`). It adds one CMake line in the root `CMakeLists.txt` and nothing under `sim/`, `host/` or
   `tools/`.
2. **Done: the acceptance.** For each of the 31 archetypes, the library is given that archetype's sheet, with the other
   30 as its candidates (never itself). Every one of the 1138 placed values equals the value the generator wrote. No
   key is unplaced and no value clamped.
3. **Done: the four-part answer** (placed, unplaced, estimated, start), plus `clamped` (a clamp is reported, never
   passed on silently) and `massTaken` (the kerb mass by its own key, `mass_kerb_kg` / `_lb`, + 75 kg). **Card A's
   seam, as the lead ruled it (22:36):**
   - (a) `apply(sheet, candidates, cancel)` returns `proposed` (path to its values, in the stored unit; a choice's name
     beside its index) and changes no Build it is given. It works on a scratch copy of its own, and the test checks
     a candidate's hash before and after.
   - (b) every entry carries the sheet's key and a one-line reason, with no newline (checked).
   - (c) the start is named by the candidate's name.
   - (d) a cancel flag is read between the rule families. A raised flag proposes nothing (tested). Cost: 2.6 ms for
     the Fit's sheet against 31 candidates.
   - (e) `fit_to_targets` is not in the library. Its evaluation will be passed in.
4. **Not done: the generator's deeper rules.** These are the cam card's second duration (`card()`, the train's
   flank), the geometry presets (`geometry()`: banks, pins, firing order), the runner and header classes, the springs,
   the turbo's intercooler and charge volume, a diesel's governor and fuel curve, and the boost taper. A sheet stating
   these has them answered unplaced or estimated, never guessed. Each is a rule of its own to port with a fixture.
5. **Not done: the tool's wiring** (card A's) and the sheet keys of the deeper rules. The fixtures are each
   archetype's generated file read back into keys (`tests/specsheet/make_sheets.py`), so a rule that is not ported
   has no key in them yet.

## The tests, by name (the default tier's new entries, 3)

| ctest name | What it checks |
|---|---|
| `specsheet.a tyre's size gives its loaded rolling radius` | 175/65R15 is 0.2951 m; 225/40ZR18 is 0.3090; a non-size is refused |
| `specsheet.a layout's word gives the program's name and its cylinders` | I4, flat six, V10, W16 (unknown) |
| `specsheet.sim` (one compile, 7 cases) | the 31 archetypes' acceptance (the candidates unchanged); the Fit's answer and its cost; the kerb mass; a clamp; the starting build's choice (a petrol turbo four of the diesel's bore and stroke starts on `turbo-four-20-gdi`); a key with no unit answered unplaced; the cancel flag |

All three pass: 3450 assertions in 9 test cases (the proposals applied to a copy of the start, as the tool will),
`specsheet.sim` in 7.4 s. Lint ok. The whole default tier was not
run, because this is a patch and does not land.

## One break per rule family, and the line that fails

| Break (in `specsheet/src/SpecSheet.cpp`) | Fails |
|---|---|
| a unit conversion: the rod's mm / 100, not / 1000 | `SpecSheetTest.cpp:151` (`a.clamped.empty()`, 29 archetypes: 1.4 m clamped to 0.6) and `:156` (the generator's value, 29 archetypes); `:194`, `:223` (the Fit's clamp checks) |
| the starting build's choice: the fuel weighed 0 | `:242` (the petrol four starts on the diesel) |
| the tyre's radius: the 0.97 dropped | `:113`, `:115`, `:200` |

## The Fit's sheet (the report's), answered

- **Start:** `two-stage-cam-20` (petrol, natural, 4 cylinders, a two-stage cam, the layout, displacement).
- **Placed: 30 field writes from 14 keys.** That is 2 more than the Python prototype's 28: `valve.train` is set to
  Rocker for "SOHC" even where the start already has it, and `fuel.kind` is written beside the grade.
- **Unplaced: 1,** `valvetrain`'s camshaft count. Its "roller" and "SOHC" were placed.
- **Estimated: 26.** The prototype named 13. The library also names the A profiles (8 fields), the valve diameters,
  the geometry's four arrays, the turbo's size and gate spring, and the drag. Every field the start supplies that the
  sheet did not state is named.
- **Clamped: 0.** The mass is the field's, with the driver and the fuel, as `mass_lb` says.

## Two rules the tests changed

The petrol-four case first started on `boxer-four-turbo-unequal`. Two rules changed to fix it:
- **The layout's name is now a criterion** after the cylinders, weighted 5.
- **A two-stage cam counts only when the sheet states one.** Before, `turbo-four-20-gdi`'s two-stage exhaust lift
  counted against it for a sheet that said nothing of stages.

docs/plan/spec-to-build.md's order of choice gains the layout. The Python prototype has neither change.

## The second patch: the generator's deeper rules (`docs/handoffs/patches/p-specsheet-2.patch`, on top of the first)

The lead asked for this at 22:47, in the order an enthusiast's sheet most often states things. Apply the first patch,
then this one (`git apply` each, in order). It touches only `specsheet/` and `tests/specsheet/`.

| Rule | Sheet keys | What it writes, and its source | Break | Fails |
|---|---|---|---|---|
| 1. the cam card | `cam.train`; `cam.in` and `cam.ex` (`seat_deg` or `at_1mm_deg` or both, `lift_mm`, `centre_deg`); `cam.tappet` (a pushrod's advertised and 0.050 in durations, `rocker_ratio`); `cam.park_deg`; `cam.stage_b` (the second stage, `switch_rpm`) | the stated duration kept, the other by the train's flank (18 bucket, 19 finger and rocker, 20 pushrod: Kelford's, Kent's, the pushrod catalogues; the seat step JUDGEMENT, judgement sources section 8); a tappet card solved in the sim's lift curve (`tappet_card`, ported to the bit); the intake's centreline plus half its phaser, at most 20 deg, or the stated park | the finger and rocker flank 18 | `:156`, 34 values (two-stage-cam-20, turbo-four-20-gdi, vr6-28, ...) |
| 2. the runner and the headers | `intake.manifold_class` (carburettor, long-runner, modern, sports), `intake.switched`, or `intake.runner_mm`, `runner2_mm`, `runner_switch_rpm`; `plenum_l`; `throttle`; `exhaust.header_class` (log, tubular, tuned), `exhaust.sports` | a class's length, marked JUDGEMENT in its reason (the generator's `RUNNER`, `HEADER`); a switched runner at 0.65 of the long one, switched at 0.65 of the redline; a sports exhaust's converters and mufflers | the modern class 0.40 m, not 0.38 | `:156` (v6-35-na, four-cam-v8-50, economy-four-15) |
| 3. boost | `boost.layout`, `scrolls`, `blow_off`, `variable_vanes`, `sequential_rpm`, `anti_lag`, `gate_spring_bar`, `intercooler`, `charger`, `charger_l`, `charger_bypass`, the wheels in mm, `taper_rpm_kpa` | the names; the gate's spring in Pa; the intercooler at 0.75 (JUDGEMENT); `boost.size` 1.0 (matched: the generator has no size class, so none is invented); the intercooler's flow and the charge's volume by the generator's formulas; the taper as `ecu.maps.boost` by speed and gear | the gate's spring bar x 1000 | `:151` (clamped, 13) and `:156` (12) |
| 4. the diesel's governor | `governor.rated_rpm`, `fuel_boost_pa`, `torque_max_nm`, `full_load_rpm_mg` | the governor electronic; the rated speed; the limit and the redline at 1.06 x the rated speed; the ceiling; the full-load fuel curve padded to its 8 points | the limit at the rated speed | `:156` (all three diesels) |
| 4b. a diesel with no curve | `governor.peak_torque_nm`, `plateau_rpm`, `rated_power_kw`, `power_band_rpm` (and `nm_per_mg`) | D2's class shape (`docs/handoffs/d2-x059-sources.md`): 0.75 and 0.88 of the peak at 700 and 800 rpm, the peak across the plateau, the power constant over the band; mg by the tractor's 8.34 N m a mg; ESTIMATED, so named. On the tractor's own figures it gives its curve within 2.5 % (the generator's plateau was trimmed by hand from 333 to 326 mg) | 0.70 at 700 rpm | `:295` (point 0) |
| 5. springs, heads, a rotary's ports | `spring.rate_n_mm`, `spring.preload_n`; `head_class` (wedge, high, race, cnc) or `head_flow` [in, ex]; `rotary` (`cam_dial`, the four port timings in degrees) | a spring as stated, half again for a two-stage cam and floored at a road spring (25 kN/m, 150 N), the generator's rule (`SPRINGS` holds measured figures, so a sheet's own spring is the input); a head's flow by class (`PORTS`: N1's and N3's bench) or as stated; a rotary's ports as free valves | no half again for a two-stage cam; the wedge's intake at 1.20; the rotary's ports not free valves | `:156` (two-stage-cam-20, turbo-four-20-gdi); `:156` (5 values); `:160` (both rotaries: the choice answered unplaced) |

**The acceptance is still exact:** 2328 placed values on the 31, each equal to the generator's (it was 1138). The
tests have 11 cases and 5625 assertions, all passing, and `specsheet.sim` takes 7.4 s.

**A rotary starts on a rotary.** Each rotary's sheet had started on a piston engine, because aspiration outweighed
the layout, and the other rotary differs in aspiration. A rotary layout is now the first criterion, ahead of the fuel,
and it is tested.

**Two things this changed:**
- **The switch speed is converted without rounding.** The generator wrote two-stage-cam-20's 5850 rpm unrounded and
  the turbo four's rounded to one place, so the sheet states the switch in rpm and the library converts it exactly.
- **A diesel sheet's `redline_rpm` is the card's.** The governor sets the limit, and the intercooler's flow uses the
  card's redline, as the generator does.

**Not yet:**
- D2's marine and classic shapes (only the truck's is a rule so far);
- a turbo size class.
A sheet stating these is answered unplaced or estimated, never guessed.

## B2's read against two bikes (docs/handoffs/b2-dec10.md, section 3): what the second patch takes, and what it leaves

**Taken:**
- **A rotary never starts a piston engine**, and a piston sheet never starts on a rotary. This was already the first
  criterion of the choice.
- **The layout is copied.** It is placed from the sheet (a 45-degree twin's uneven firing is the layout's, not a fit
  field).
- **The bike rows:**
  - `vehicle: motorcycle` sets `car.kind` Motorcycle and `car.model` Vehicle;
  - `primary_ratio`, `front_sprocket`, `rear_sprocket`;
  - `rider_kg` sets `car.riderMass`. A motorcycle's kerb mass is the bike's alone, with no +75 kg, because the rider
    has his own field;
  - `tyre_rear` gives the driven radius. `tyre_front` is answered unplaced (no field);
  - a stated final drive is answered unplaced on a bike: its final drive is its sprockets.
  Tested ("a motorcycle's rows"). The break, a bike's kerb + 75 kg, fails `:314`.

**Left, with why:**
- **The cam's bounds for a sport four (262 deg, 10.5 mm out of a car class's reach), the coupled runner and inlet
  closing, the predictor's 900 rpm grid at 14,000, crank or wheel power.** These are `fit_to_targets`' concerns
  (part 2 of docs/plan/spec-to-build.md), not `apply_spec`'s. A bike sheet that states its cam gets it placed exactly;
  the fit's class bounds need a bike class (B2's: inDur1mm 250 to 270, lift 9 to 11 mm, ITB 0.20 to 0.30 m) and a
  joint two-field step. These are for the fit's design, with B2's numbers.
- **A bike as a starting build.** The candidates are the caller's. Passing `content/builds/bike-*.json` beside the 31
  lets a bike sheet start on a bike, and the vehicle kind should then weigh first, as the rotary does. That is not
  done here, because no fixture exists for it yet.
- **ITB, trumpets, airbox, 4-2-1:** no class in the generator, so none is invented.
