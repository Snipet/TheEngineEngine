# X-068 as ruled (29 Nov 00:01, 00:39 and 02:55): the patch for the lead to read and break

`x068-judge-ruled.patch` holds the whole change to tests/sim/combo; nothing under sim/, host/ or tools/ changes.

- It applies cleanly to 4f82c78f (and ee4a4c5b): `git apply docs/handoffs/patches/x068-judge-ruled.patch`.
- What changed since c58a6215 is A, B and the targets' baselines, below; the sections after "The full local nightly"
  are restated with night3's play and the targets' play.
- Its docs (docs/testing.md's bound section, restated, and the wall figure) and its Known.h records come in the
  `[soak]` push with the code, once the steward's counts are in.
- Until then this page says what the code does.

## This version (29 Nov, after the lead's go of 03:55, 03:58 and 04:00)

- The patch now holds the whole [soak] change: the tests, Known.h's records and docs/testing.md, plus this handoff's
  entry. It applies cleanly to 658d68bf.
- It is on the branch ahead of the push because the container restarted at about 04:15 and stopped the final play.
  The disk survived and the work was not lost; the lead asked that it never be at that risk twice.
- Since b2b0f320 it adds:
  - referenceBound()'s line says "(from N copies)" where a bound was drawn from fewer than all its copies. A copy with
    none measured has no say (the lead's note, 04:00). This is print only.
  - Known.h: 10 new records, and b2's class restated by its control (4 v 0, p 0.10: a sometimes-row).
    - X-048 (N2): the three boost+ecu tour lifts, sometimes-rows.
    - X-077, new: exhaust+sound+voices / turbo-v8-dual / pull's lift, a finding (5 v 0, p 0.044). Its family is the
      lift on the pull with none of boost.model, ecu.model and car.model.
    - X-053 (the integrator), the flip window:
      - flip intake.model / turbo-six, a finding (6 v 0, p 0.018);
      - valve.model, all at once, wallHeat (v8) and voices (v8), sometimes-rows.
    - X-078, new: flip engine.custom / turbo-six's cut, a sometimes-row. Its family is a cut on the flip timeline.
    - The targets have no record: dog-box, limiter-1 and wet-traction-on are under at nominal under the new baseline,
      and the bang floors are in docs/testing.md.
  - The play of the 8 cases that failed in night3 (04:08): all 8 pass, their failures held.

## What the patch does, by item of the ruling

1. **Every scenario has a reference of its own script** (`combo::scenarioScript`, Combo.cpp, a table):
   - The generator's and the corpus's tour, pull, launch and cold use their own scenario.
   - X-003 uses the cold scenario.
   - The targets (launch-control, dog-box, wet-traction-on/off, wet-rolling-traction-on/off, limiter-0..3) use their
     own baseline (item 4 below).
   - flip, dyno, short-key, step, boost-extras, X-001 and X-007 each have a new reference: the same timeline, every
     switch off (`combo::ownReference`). The flip's is the flip timeline with no flip written (SwitchTest.cpp
     `flipReference`; flipCase, flipAllCase and `[.flipproof]` all use it).
   - random, corners, soak, load, keyfields and idle are judged against nothing and are named "none".
   - `report()` fails a row judged against a reference of another script, and a label the table lacks, in every
     tier.
2. **The bound's form** (`combo::copyBound`): max(2 x lowest of the copies, the copies' highest), in every window and
   on every basis.
   - The whole-run bound (`excessBound`) is built the same way.
   - The targets' baselines are built the same way, since the ruling of 02:55 (item 4).
3. **A name the reference lacks** (`combo::windowBound`, `combo::scriptMade`):
   - (a) The reference has the name: by name, basis `event`.
   - (b) The script makes it (start, lift, flip): by time, the same span of the same script, basis `time`.
   - (c) The run makes it (a limiter, a cut, a shift the reference did not make, a change into neutral): the
     reference's worst window over any of its events, basis `any event`.
   - A reference with no events falls to the whole run.
   - The row line says "fallback by time", "fallback to any event" or "fallback to the whole run" for each it used.
4. **The targets' baseline: one construction for every reference** (your ruling of 02:55; `combo::baselineCopy`,
   TargetsTest's `baseline()` and `bangBaseline()` through `ownReference`).
   - Copies: the case's own timeline with the switches under test off, `make(false)`, with ecu.pops 0.3 for a bang.
     There are five copies, at dT 0, -0.07, -0.03, +0.03 and +0.07 (the 293.15 K copy alone in the default tier), each
     writing env.temperature 293.15 + dT at 0.
   - Bound: copyBound per event, by time and for any event, as every reference.
   - It replaces one run, and for a bang the largest of three copies 0.01 K apart halved (`boundFromRuns`, removed).
   - The steward measured that its own script nudged by 0.15 K went over those in 9 and 10 of 17.
   - The step bound, twice the reference's step, is now the 293.15 K copy's. Before it was the one run's, or the
     largest of the three halved.
   - The twin question (a baseline with the case's car) stays on the next window's list.
5. **Either click name** (`knownHolds`, Combo.cpp): a record whose event begins "shift " holds a `click` or a
   `click-shift-cut` failure at that event, whichever of the two it names. No other record widens.
6. **The default-tier cases** (`tests/sim/combo/BoundRulesTest.cpp`, fast-1, which plays nothing).
   - Each one-line undoing edit below was made and seen red, then restored and seen green.
   - fast-1, fast-2 and fast-3 all pass.

Every undoing edit was re-run on the patch as it stands now, after your reads of 02:24 and 02:55 (below):

| rule | the undoing edit | red at BoundRulesTest.cpp |
|---|---|---|
| the max form | Combo.cpp:1154 `return std::max(2.0 * lowest, highest);` -> `return (void)highest, 2.0 * lowest;` | :32, :34, :54, :62 |
| the fallback by kind | Combo.cpp:1159 `return event == "start" \|\| ...;` -> `return !event.empty();` | :69, :71, :72 |
| every scenario names its own script (a borrowed one) | Combo.cpp:1202 `return script == want \|\| script == kReferenceItself;` -> `return true;` | :101, :103 to :105, :107 |
| strict: a real label with no reference (your B) | Combo.cpp:1201 `return std::string(want) == "none";` -> `return true;` | :111, :112, :113 |
| either click name | Combo.cpp:1654 `if (clickName && ...` -> `if (false && clickName && ...` | :129, :130 |
| a targets baseline's copies: the five nudges (02:55) | Combo.cpp:1110 `return std::vector<double>(std::begin(kBoundNudges), ...);` -> `return {0.0, 0.01, 0.02};` | :145 |
| a targets baseline's copies: pops for a bang (02:55) | Combo.cpp:1118 `if (pops)` -> `if (pops && false)` | :172 |

- An unnamed label, :98, is refused at Combo.cpp:1198 to :1199 (`if (want == nullptr) return false;`). A one-line edit
  there reads a null pointer instead, so the line is not in the table.
- PerEventBoundTest's 3-2 now asserts the "any event" basis, with the bound at twice the reference's worst per-event
  figure.
- Under your earlier edit (now Combo.cpp:1473, `if (rb != nullptr` -> `if (false && rb != nullptr`), it is red at
  PerEventBoundTest.cpp:63, :64, :72, :73 and :79 (fast-3).

## After the lead's read (29 Nov 02:24): A and B

**A. The printed lines state the bound as ruled.** Each figure printed is copyBound()'s, and "(raised)" or "raised"
marks where the reference's highest copy, not twice its lowest, set it (WindowBound::raised, Verdict::Window::raised).
- referenceBound()'s line in every nightly log names the reference's script (it printed the kind, "tour", for every own
  reference), then: "the whole-run bound max(2 x lowest, highest copy), B[ (raised)]; per event, the same of each
  copy's worst: e B[ (raised)], ...".
- [.boundproof]'s reference line: `reference | <build> | <script> | the whole-run bound max(2 x lowest, highest copy)[
  (raised)], B`. The figure stays the last comma field.
- The window line of [.boundproof] and [.flipproof]: `window | dT | event | excess | at | over/under | bound | basis |
  check | raised`. f[1] to f[7] are unchanged; [.flipproof]'s check is "-".
- A failure's detail: "(bound 2.19, by time[, raised by the reference's highest copy], which decides)".
- scripts/combo-spread.sh is the steward's. The new form was sent to the steward at 02:40, so they can change the
  script's match (:121) and header (:10) in the same push.

**B. report() is strict on the reference's script** (referenceFits()):
- A label the table names "none" passes with no reference.
- A real label passes only with a reference of its own script, or as the reference's own row.
- The reference's own row (every switch off, judged on its own step and excess; ComboTest.cpp's play()) says so:
  `combo::kReferenceItself`.
- SilentKnownTest's made verdicts name their scenario's script.
- The case is extended:
  - `pull`, `flip` and `dog-box` with no reference do not fit.
  - `pull` and `tour` as the reference itself fit.
  - An unnamed label as the reference itself does not fit.
- Any other kind of row the full play shows judged with no reference under a real label is listed below, not forced.

## The full local nightly under it (item 7)

- 138 cases, 00:55:16 to 01:42:53 UTC 29 Nov, 4 jobs, on a fresh reference store, with Known.h as on the branch.
- 2695 rows. 14 are over that Known.h lacks, on 11 cases. 139 of 241 records are silent.
- Cases that skipped (14): switch slots 11 to 14 of the cases that iterate switch indices. The program has 11 switches
  (0 to 10), so each of those cases has nothing to play and skips.
- Two hidden tools also stopped on their missing environment variable: `[.boundproof]` and `[.flipproof]`. My list
  named every case; ctest never runs those two.
- My prediction (00:55) was 8 to 14 rows, and 0 to 3 new ones. The count is 14, of which 2 are new (two flips).

The 14, with the steward's 17-copy counts against controls (02:41 and 02:54; the flips' controls 0 of 17):

| row | event | basis | nominal of bound | what next |
|---|---|---|---|---|
| boost+ecu+sound / turbo-six / tour | lift | time | 2.24 of 2.19 | sometimes-row (counted, your queue 00:41) |
| boost+ecu+voices / turbo-six / tour | lift | time | 2.25 of 2.19 | sometimes-row (counted) |
| boost+exhaust+ecu / turbo-six / tour | lift | time | 2.28 of 2.19 | sometimes-row (counted) |
| exhaust+sound+voices / turbo-v8-dual / pull | lift | event | 2.47 of 2.47 | finding (counted, 5 v 0) |
| ecu+car / v8 / dog-box | lift | event | 1.22 of 1.15 | control over (9 v 10); passes under the new baseline, 1.22 of 1.83 |
| ecu+car / v8 / limiter-1 | limiter | event | 3.75 of 3.24 | finding on the old bound (12 v 3); passes under the new, 3.75 of 3.99 |
| ecu+car / v8 / wet-rolling-traction-off | the rest | event | 2.28 of 1.76 | control over (11 v 9); passes under the new baseline |
| ecu+car / v8 / wet-rolling-traction-on | the rest | event | 1.83 of 1.76 | control over (11 v 9); passes under the new baseline |
| flip all at once / turbo-six | flip | time | 2.40 of 2.33 | sometimes-row (2 v 0, p 0.49) |
| flip engine.custom / turbo-six | cut | event | 2.02 of 2.00 | sometimes-row (1 v 0; its flip window 4 v 0, p 0.10) |
| flip engine.wallHeat / v8 | flip | time | 2.27 of 2.24 | sometimes-row (2 v 0, p 0.49) |
| flip intake.model / turbo-six | flip | time | 2.64 of 2.33 | FINDING (6 v 0, p 0.018) |
| flip valve.model / turbo-six | flip | time | 2.64 of 2.33 | sometimes-row (4 v 0, p 0.10) |
| flip voices.model / v8 | flip | time | 2.34 of 2.24 | sometimes-row (2 v 0, p 0.49) |

Gone against the 12:00 soak's 21 (9 rows), each for the reason ruled:
- Held by the either-name rule (the two check-name records): engine.custom+car+sound and boost+fuel+car on the turbo
  V8's pull.
- Against "any event": ecu+car / v8 / wet-traction-on's limiter, and valve+ecu+car / v8 / pull's limiter.
- Against their own references: X-001, the dyno (two rows), flip boost.model on the turbo six, and flip engine.custom
  on the V8.

## The targets under the new baseline (your step 2; 03:06:39 to 03:09:52, Release, fresh store)

None of the 10 cases is over that Known.h lacks: all 10 pass. My prediction (03:06) was 0 to 2, on non-bang baselines.
Which rows the new bound moves, and by how much (the window nearest its bound):

| row | baseline | excess | bound before | bound now |
|---|---|---|---|---|
| dog-box | bang | 1.22 | 1.15 (over) | 1.83 |
| limiter-1 | bang | 3.75 | 3.24 (over) | 3.99 |
| wet-traction-on | bang | 2.22 | 2.24 | 3.25 |
| wet-rolling-traction-off | bang | 3.59 (the 1-2, held) | 1.55 | 2.71 |
| wet-rolling-traction-on | bang | 4.03 (the 1-2, held) | 1.55 | 2.71 |
| launch-control | plain | 3.04, now 2.76 | 3.53 | 3.19 |
| limiter-0 | plain | 2.54 | 3.99 | 3.30 |
| limiter-2 | plain | 2.25, now 1.93 | 3.99 | 2.72 |
| limiter-3 | plain | 1.97 | 3.44 | 2.72 |
| wet-traction-off | plain | 2.22 | 2.91 | 2.67 |

- The bang bounds rose, by between 0.68 and 1.16, and the plain ones fell, by between 0.24 and 1.27, as you cautioned. A
  bang row's bound was the largest of three copies; it is now twice the lowest of five. A plain row's bound was twice
  one run; it is now twice the lowest of five.
- Two rows that were over now pass: dog-box's lift (1.22 of 1.83) and limiter-1 (3.75 of 3.99).
  - limiter-1 was a finding against the old bound (12 of 17 against a control of 3).
  - Under the new bound, the steward's 17 copies read 1 over (5.03 at +0.05) against P0's 0. That is my arithmetic on
    the steward's table, not a measurement; the steward's controls decide.
- The wet rolling start's 1-2 still reads over (3.59 and 4.03 against 2.71) and Known.h still holds it. I predicted it
  would fall silent; that was wrong.
- The steward's step 3 is the six baselines' own scripts at 17 dTs against the new bound. If any control is over in
  more than 1 of 17, it goes to you, and Known.h waits.

## night3: the whole nightly again, with A and B (02:43:33 to 03:34:38, Release, fresh store)

- night3's binary is the patch before the 02:55 change, so its targets rows are the old ones (the targets' play above
  replaces them).
- Every one of the 138 cases reads the same rows as night2, digit for digit apart from "% core". Night2 was on
  RelWithDebInfo, night3 on Release, so the two builds give the same figures, and the steward's counts (on the dev
  build) carry to the soak's Release build.
- B, the strict check: no row failed for want of a reference of its own script (I predicted 0 to 3 kinds). No other
  kind of row is judged with no reference under a real label.
- A, the printing:
  - 50 reference lines mark "(raised)", where the highest copy set a bound.
  - No failure was judged against a raised bound.
  - The own references print their scripts (flip, step, dyno...) where they printed "tour".
- Silent records: 139 of 241, as night2.

## The soak's reference wall

The soak's reference wall is 5154 s: 5031 s, plus 100 s for the own references, plus 23 s for the targets' five
copies.
- The own references:
  - The 51 own-reference cases took 1107 process-seconds cold and 799 s on the store the nightly filled, with
    identical rows.
  - So they cost 308 process-seconds, about 100 s at 3 jobs. I predicted 250 to 450; the ruling's estimate was 90 s.
- The targets' copies:
  - The 10 targets cases took 263 process-seconds on the old baselines and 332 on the new, quietly, each on a fresh
    store.
  - So the copies cost 69 process-seconds, about 23 s. I predicted 150 to 400 process-seconds, which was wrong: the
    targets' runs are short.

## The soak's prediction

- Once Known.h holds the rows by the steward's counts and the control rule, it is 0 rows over that Known.h lacks.
- The silent total is restated from a play after Known.h is written, before the [soak] push.

## This push's default tier (docs only; the tree is ee4a4c5b's)

- A plain worktree at ee4a4c5b: `cmake --preset dev`, then `ctest --preset dev --parallel 4`, 03:39:46 to 03:48:15
  UTC: 594 of 594.
- The earlier push's tier (c58a6215, on 50aa4a1e) went red once in assistant.sim at McpTest.cpp:912, the race card A
  has since fixed (ee4a4c5b); its second tier was green.
