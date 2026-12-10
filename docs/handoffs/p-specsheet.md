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
