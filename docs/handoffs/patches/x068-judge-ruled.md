# X-068 as ruled (29 Nov 00:01 and 00:39): the patch for the lead to read and break

`x068-judge-ruled.patch` holds the whole change to tests/sim/combo; nothing under sim/, host/ or tools/ changes.

- It applies cleanly to 50aa4a1e: `git apply docs/handoffs/patches/x068-judge-ruled.patch`.
- Its docs (docs/testing.md's bound section, restated, and the wall figure) and its Known.h records come in the
  `[soak]` push with the code, once the steward's counts are in.
- Until then this page says what the code does.

## What the patch does, by item of the ruling

1. **Every scenario has a reference of its own script** (`combo::scenarioScript`, Combo.cpp, a table):
   - The generator's and the corpus's tour, pull, launch and cold use their own scenario.
   - X-003 uses the cold scenario.
   - The targets (launch-control, dog-box, wet-traction-on/off, wet-rolling-traction-on/off, limiter-0..3) use their
     own baseline, as before (item 4 below).
   - flip, dyno, short-key, step, boost-extras, X-001 and X-007 each have a new reference: the same timeline, every
     switch off (`combo::ownReference`). The flip's is the flip timeline with no flip written (SwitchTest.cpp
     `flipReference`; flipCase, flipAllCase and `[.flipproof]` all use it).
   - random, corners, soak, load, keyfields and idle are judged against nothing and are named "none".
   - `report()` fails a row judged against a reference of another script, and a label the table lacks, in every
     tier.
2. **The bound's form** (`combo::copyBound`): max(2 x lowest of the copies, the copies' highest), in every window and
   on every basis.
   - The whole-run bound (`excessBound`) is built the same way.
   - The targets' baseline has one run, or the largest of three halved, so its lowest and highest are the same figure
     (`boundFromRuns`). Its bound is twice that figure.
3. **A name the reference lacks** (`combo::windowBound`, `combo::scriptMade`):
   - (a) The reference has the name: by name, basis `event`.
   - (b) The script makes it (start, lift, flip): by time, the same span of the same script, basis `time`.
   - (c) The run makes it (a limiter, a cut, a shift the reference did not make, a change into neutral): the
     reference's worst window over any of its events, basis `any event`.
   - A reference with no events falls to the whole run.
   - The row line says "fallback by time", "fallback to any event" or "fallback to the whole run" for each it used.
4. **The targets' baseline:** unchanged. The twin question is on the next window's list.
   - Copies: one run, or for a bang the largest of three halved.
   - Bound: twice that figure.
5. **Either click name** (`knownHolds`, Combo.cpp): a record whose event begins "shift " holds a `click` or a
   `click-shift-cut` failure at that event, whichever of the two it names. No other record widens.
6. **The default-tier cases** (`tests/sim/combo/BoundRulesTest.cpp`, fast-1, which plays nothing).
   - Each one-line undoing edit below was made and seen red, then restored and seen green.
   - fast-1, fast-2 and fast-3 all pass.

| rule | the undoing edit | red at BoundRulesTest.cpp |
|---|---|---|
| the max form | Combo.cpp:1177 `return std::max(2.0 * lowest, highest);` -> `return (void)highest, 2.0 * lowest;` | :29, :31, :51, :59 |
| the fallback by kind | Combo.cpp:1182 `return event == "start" \|\| ...;` -> `return !event.empty();` | :66, :68, :69 |
| every scenario names its own script | Combo.cpp:1213 `return want != nullptr && ...;` -> `return true;` | :95, :98, :100 to :102, :104 |
| either click name | Combo.cpp:1662 `if (clickName && ...` -> `if (false && clickName && ...` | :118, :119 |

- PerEventBoundTest's 3-2 now asserts the "any event" basis, with the bound at twice the reference's worst per-event
  figure.
- Under your earlier edit (Combo.cpp:1483 `if (rb != nullptr` -> `if (false && rb != nullptr`), it is red at :63, :64,
  :72, :73 and :79.

## The full local nightly under it (item 7)

- 138 cases, 00:55:16 to 01:42:53 UTC 29 Nov, 4 jobs, on a fresh reference store, with Known.h as on the branch.
- 2695 rows. 14 are over that Known.h lacks, on 11 cases. 139 of 241 records are silent.
- Cases that skipped (14): switch slots 11 to 14 of the cases that iterate switch indices. The program has 11 switches
  (0 to 10), so each of those cases has nothing to play and skips.
- Two hidden tools also stopped on their missing environment variable: `[.boundproof]` and `[.flipproof]`. My list
  named every case; ctest never runs those two.
- My prediction (00:55) was 8 to 14 rows, and 0 to 3 new ones. The count is 14, of which 2 are new (two flips).

The 14:

| row | event | basis | nominal of bound | what next |
|---|---|---|---|---|
| boost+ecu+sound / turbo-six / tour | lift | time | 2.24 of 2.19 | sometimes-row (counted, your queue 00:41) |
| boost+ecu+voices / turbo-six / tour | lift | time | 2.25 of 2.19 | sometimes-row (counted) |
| boost+exhaust+ecu / turbo-six / tour | lift | time | 2.28 of 2.19 | sometimes-row (counted) |
| exhaust+sound+voices / turbo-v8-dual / pull | lift | event | 2.47 of 2.47 | finding (counted, 5 v 0) |
| ecu+car / v8 / dog-box | lift | event | 1.22 of 1.15 | the steward measures |
| ecu+car / v8 / limiter-1 | limiter | event | 3.75 of 3.24 | the steward measures |
| ecu+car / v8 / wet-rolling-traction-off | the rest | event | 2.28 of 1.76 | the steward measures |
| ecu+car / v8 / wet-rolling-traction-on | the rest | event | 1.83 of 1.76 | the steward measures |
| flip all at once / turbo-six | flip | time | 2.40 of 2.33 | the steward measures |
| flip engine.custom / turbo-six | cut | event | 2.02 of 2.00 | the steward measures (new) |
| flip engine.wallHeat / v8 | flip | time | 2.27 of 2.24 | the steward measures |
| flip intake.model / turbo-six | flip | time | 2.64 of 2.33 | the steward measures |
| flip valve.model / turbo-six | flip | time | 2.64 of 2.33 | the steward measures |
| flip voices.model / v8 | flip | time | 2.34 of 2.24 | the steward measures (new) |

Gone against the 12:00 soak's 21 (9 rows), each for the reason ruled:
- Held by the either-name rule (the two check-name records): engine.custom+car+sound and boost+fuel+car on the turbo
  V8's pull.
- Against "any event": ecu+car / v8 / wet-traction-on's limiter, and valve+ecu+car / v8 / pull's limiter.
- Against their own references: X-001, the dyno (two rows), flip boost.model on the turbo six, and flip engine.custom
  on the V8.

## The soak's reference wall

The soak's reference wall is 5131 s: 5031 s plus 100 s for the own references.
- The 51 own-reference cases took 1107 process-seconds cold and 799 s on the store the nightly filled.
- Their rows were identical apart from "% core".
- So the own references cost 308 process-seconds, about 100 s at the soak's 3 jobs.
- I predicted 250 to 450 process-seconds before the read; the ruling's estimate was 90 s.

## The soak's prediction

- Once Known.h holds the rows by the steward's counts, it is 0 rows over that Known.h lacks.
- The silent total is 139 of 241 now. The records written from the steward's counts add to "played", and the X-068
  records for the nine gone rows may fall silent. I will restate the figure from a play after Known.h is written, before
  the push.

## This push's default tier (docs only; the tree is 50aa4a1e's)

- A plain worktree at 50aa4a1e: `cmake --preset dev`, then `ctest --preset dev --parallel 4`.
- The first tier, 01:49 to 02:00 UTC, was red in one case of 594. `assistant.sim`'s "a fault during a call from Claude
  Desktop answers that call in words, and the next is served (X-063)" failed at tests/assistant/McpTest.cpp:912:
  `CHECK_FALSE(app.link.view().running)` read true.
  - Alone it passed 10 of 10, so it is a race under the tier's load, not this change: no code differs from the tip.
  - Whoever owns tests/assistant should know (reported to the lead).
- The second tier, 02:01:55 to 02:09:41, was green: 594 of 594.
