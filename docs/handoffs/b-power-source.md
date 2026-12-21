# B: one source for a build's power (the owner's 5.1), and the click-through hint (7.5) — 10 Dec

The lead's ruling (20:12) on docs/handoffs/b-power-figures.md: "this build's power" is the predictor with the default
PredictOptions (1,000 rpm, or idle, to the redline less 300; steady, warm, settled). It is what DYNO shows as
predicted and what Claude's `predict` returns. GARAGE's card shows the same, and every figure says its source.
The lead opened `ui/views/garage/*`, `ui/views/dyno/*` (labels only) and `ui/app/host/HostSources.*` to B for this
change by name; U1 was told.

**THE SEVENTH VERSION (21 Dec, 20:0x UTC), the sixth rebased on the branch's tip cc23135f:
`docs/handoffs/patches/b-power-source-029.patch`** (it replaces the sixth's file), 120341 bytes, sha256 `23b9158be34d25de9beb27527081115150c5aa269df217810f19dc76740c9431`. Ten
commits on cc23135f: 4ebc92ce, 70ed1601, 3a29f4d2, 93c66cb2, af802b98, cbd8a8ca, b6645f5a, 86676476, 7454cd29, e5e72b4f. Plain `git am` applies it there, giving the tier's tree.

Three things changed from the sixth:
1. **The base, context only.** It is rebased with no conflict over C's dyno-limited, U4's restated, dyno-shaft,
   predict-top and abandon, and A's e5f43988. No golden changed: `tee-view-tests all` passes 222 of 222 with the
   fourteen as they were, because predict-top's top point does not reach the views, which draw the demo's curves.
2. **A case's meaning, for VER to read first.** "a 9,000 rpm build runs past 6,207 rpm" is now [nightly] WHOLE: 16.6 s
   here, and 29.6 s on VER's slow runner, at the default tier's 30. Its cost is the predictor's run itself. In its
   default place, "GARAGE's cards are predicted to the redline, as DYNO's predicted curve is" (0.0 s) compares a new
   static app::GarageLibrary::curveOptions() with PredictOptions{}. That is now the one place the library takes its
   options from (folded into commit 1). The old 650 rad/s top put back fails it at :196 and :197.
3. **Line numbers in two commit messages, from that move:** the gate :290, :291, :297; QUALITY :241, :244; the nightly
   ceiling :215, :216.

**WHAT STILL PROVES BY DAY that GARAGE's cards are predicted to the redline** (the lead's question):
- The instant case proves the library's OPTIONS are the predictor's defaults, which predict to the redline: the
  predictor's own host tests hold that the default curve runs to the redline less its margin.
- "GARAGE's card of the current build is DYNO's predicted curve" (default tier) proves ONE card's curve end to end: it
  is DYNO's predicted curve point for point, made with those same defaults. But it asserts the curve's identity with
  DYNO's, not where its top is; its words say "predicted, to N rpm" but the case does not check N against the redline.
- **NOTHING BY DAY RUNS ANOTHER CARD'S CURVE TO THE REDLINE.** No default case waits for a library card's own
  prediction to finish: "made only while GARAGE is shown" asks for the 9,000 rpm card's curve and stops there. That a
  card other than the current build's really reaches its redline (past 6,207 rpm) is proved only at night, by the
  9,000 rpm case.

Tier, first run on exactly cc23135f + the ten (Linux x64, this container). Lint clean (628 sources).
- Dev tree, `ctest --preset dev -j4`: 747 of 747.
- App tree:
  - the window step: 17 of 17;
  - `ctest -R '^shell\.' -LE '^nightly$' -j4`: 28 of 28. shell.app.garage 58.1 s (was 73.9); shell.app.assistant
    66.8 s, the longest;
  - shell.app.cases.nightly: 1 of 1.
- [power]: 6 cases, 83 assertions. Default: current build 9.5 s, only-while-shown 9.9 s, redline options 0.0 s, top
  mark 0.0 s. Nightly: 9,000 rpm 16.6 s, QUALITY 22.2 s.

**THE SIXTH VERSION, on the merged line (21 Dec, the lead's word at 14:41): `docs/handoffs/patches/b-power-source-029.patch`**,
118512 bytes, sha256 `3f66574f2c781f9c86daf49f5127cea58f5cd302cd5076d2126a539cb73a5c64`. Ten commits on 6084b549, which is the window's stack on the merged trial line, in C's order:
- dc68fc63 (the trial branch);
- B's b-trial-drop-utf8 (2);
- c-sources-029 (4);
- c-sources-shell-mark-029 (1);
- c-dyno-limited-029 (1);
- u4-dyno-limiter-restated-029 (3).

Plain `git am` applies it there and gives the tree the tier ran on. The commits are
8d6fe61b, 08cd68d9, 1c5a6b2b, f2681a97, f4bc1e12, ae1ff849, 35974ebf, 4588dd34, c3ea646d, e83c98c7.

What changed from the fifth (99caaf66):
- **Commit 2:** DynoTests.cpp merged three-way (the trial's lines around :625).
- **Commit 3:** tee-shell-app-tests' list of files keeps the trial's WindowStateTest.cpp and DetachedKeysTest.cpp
  beside GarageCurveTest.cpp.
- **Commit 4 (the click-through hint) stays whole.** B's 14:40 note said the trial already had it; that was WRONG (a
  grep made while a trial `git am` was half-applied) and was corrected to the lead before any of this. The hint and
  the --info line are as in the fifth. shell.window.info's pattern is the trial's (settings:, preferences:) with
  "click-through: on" between, in print order.
- **Commit 8:** DYNO's rename types through the trial's TYPE_TEXT; `sourceBefore` is read before it, as in the fifth.
- **Every test frame through TEE_DRAW** (the trial's ui.frames.checked), folded into the commits that add them:
  dyno.stage's and dyno.fuel's cursor checks (DynoTests.cpp :111, :683), and GarageTests.cpp's cardTextOnCurve checks.
- **Commit 10, the goldens, made anew on the merged line:** the same fourteen pictures as the fifth, and no other.
  `tee-view-tests all` on 6084b549 without this change: 0 of 222 failed. Each was blessed after looking at its picture.
  - DYNO's five are byte-identical to the fifth's.
  - GARAGE's nine differ from the fifth's only in the text fingerprint: the trial's prose face is Inter 4.0
    (b1632652, d0f674cb), so the base pictures already differ between the lines. On both lines each picture goes from
    the same geometry to the same geometry, and its counts move by the same amounts (+164 statics and texts; +64 on
    the small frame). The change moves the same thing on both lines; nothing moved for FunkGui's sake.
- The lines the messages cite hold on the trial's files: GarageCurveTest.cpp :195, :196, :221, :224, :270, :271,
  :277; DynoTests.cpp :113, :684.

Tier, first run on exactly 6084b549 + the ten (Linux x64, this container; app off in the dev tree; no libcurl here).
Lint clean (626 sources).
- Dev tree, `ctest --preset dev -j4`: 741 of 741.
- App tree:
  - the window step: 16 of 16;
  - `ctest -R '^shell\.' -LE '^nightly$' -j4`: 27 of 27. The entries: shell.app.cases 48.9 s, .window 56.6 s,
    .assistant 70.2 s, .garage 73.9 s, .pilot 50.9 s;
  - shell.app.cases.nightly: 1 of 1.
- The power cases by `--durations`: made-only-while-shown 10.5 s, the 9,000 rpm build 16.7 s, the current build
  10.2 s, the top-of-range mark 0.0 s; [nightly] the QUALITY change 22.2 s.

**The verifier's re-read is owed, of the sixth.** The parts changed since 8100b73f: the made-only-while-shown case's
form and its three lines; dyno.fuel and :684; the 9,000 rpm case's split; and the merged-line resolutions above.

`docs/handoffs/patches/b-power-source.patch`: ten commits, the FIFTH version (18 Dec, 01:3x UTC), with the lead's
(a) and (b) on the 9,000 rpm case. **The verifier's re-read of the changed parts is still owed.** Those parts are:
- the made-only-while-shown case's new form, and its three failing lines (:270, :271, :277);
- dyno.fuel, and :684;
- the 9,000 rpm case's split.

Its base is the branch at 68cc25e7, with these on top in order:
- c-sources.patch (4);
- c-sources-shell-mark.patch (1);
- c-dyno-limited.patch (1);
- u4-dyno-limiter-restated.patch (3);
- b-bakeundo-seconds.patch (1).

That is baeca207 here. It stacks on b-bakeundo-seconds, whose CMake split puts its nightly case in
shell.app.cases.nightly. The list below keeps the third version's ids; the fifth's are at the foot.

1. 693a2348 app: the card's curves are the predictor's; the current build's is DYNO's own (ServiceDyno::predictedFor);
   other builds on one thread; a new program remakes them.
2. ea597198 ui: the card's "predicted, to N rpm" ("of the unsaved edits") and "top of the range". Its DYNO run names
   with "measured" in them are replaced by commit 8.
3. 429f4712 tests: GarageCurveTest.
4. 1d1b0078 app: the click-through hint (U5's).
5. be60bd61 ui: U5's lines (the source line 3 px over the curve), and GarageTests' check that no card's glyph meets its
   curve.
6. 8ca1f72f ui: DYNO's cursor card says short names ("Predicted", "Before", "Engine 1").
7. 3244bcbe app: curves only while GARAGE is shown, the chosen card first, then those in view, then the rest.
8. a8814bbd ui: a curve's source is its row's, never its name (U4's, ruled).
   - DynoTrace::source (ui/app/Workspace.h, with the words beside DynoRequest; U1 told), filled by ServiceDyno and
     the demo: "measured: sweep 600 rpm/s, 1,500 to 7,000 rpm", "predicted: steady, warm, to 6,500 rpm",
     "predicted, before the last edit".
   - Names are the person's again ("Engine 1, Premium (91)", "Predicted"), cut at a whole word with "...".
   - The list's line 2: the peaks, then the source in dim when it fits whole. Otherwise the selected row's source is
     at the list's foot: on two lines where the rows leave room, else one line cut at a word.
   - The header: the source under the name where the header has room beside its title.
   - The CSV: "# source: ..." first.
   - No host/ change: the source is set on the UI's copy of each trace, from the request ServiceDyno already holds.
9. 319f92ca ui: GarageWorkspace::cardFoot, one place for the source and curve boxes, the drawing's and the test's.
   garage.stage checks source.bottom + 3 <= curve.top on every card.
10. c59e4035 tests: the goldens, regenerated last (the earlier commits fail their own goldens until this one).

## The cases, and the lines each break fails at (each run, then restored)

- **The current build's card is DYNO's predicted curve, and says what it is of:** the same speeds, torque and power;
  "predicted, to"; after an edit, "of the unsaved edits".
  - DYNO's curve not wired to the library: fails at :140.
  - The unsaved words removed: fails at :166.
- **A 9,000 rpm build's card runs past 6,207 rpm; a QUALITY change makes it again** (two-stage-cam-20, its limiter
  942.5 rad/s): the curve's top and its power peak above 650 rad/s; after QUALITY to economy, the card's curve first
  dropped, then made again.
  - The old 650 rad/s ceiling put back: fails at :185, :186 and :200.
  - Curves kept across a new program: fails at :198.
- **The top-of-range mark:** on a curve still rising at its end, and not on one turned over, flat at its end, or
  peaking inside.
  - The rule removed: fails at :209.
- **The hint:** shell.window.info now requires "renderer: Vulkan.*click-through: on" (`--info` prints the hint as
  SDL reads it back after the start).
  - The SDL_SetHint line removed: `--info` says "click-through: off" and the test fails.
  - Not tested: that SDL honours the hint at a click. Only a person's click on a Mac (or Windows) proves that.

## The lead's three asks (22:15), done in this version

**1. The cost, bounded** (the commit "app: GARAGE's cards are made only while GARAGE is shown").
- GarageWorkspace tells the library once a frame, while it is the shown workspace, which cards are in view
  (`Library::wanted`). Only a workspace shown is stepped, which the case confirms.
- The library asks for a curve only within two frames of being told. A request in flight finishes; nothing new
  starts.
- The order: the chosen card's (`Library::prefer`, which gives up one in flight for another card), then the cards in
  view, then the rest.
- A person who never opens GARAGE makes no card curve at all. One who does pays for the cards they look at first.
- The case (GarageCurveTest, "GARAGE's cards are made only while GARAGE is shown, the chosen card's first"):
  - GARAGE shown: the library asks.
  - DYNO shown: once the curve in flight is done, nothing more is asked over some 5 s of frames.
  - A card chosen, then GARAGE again: the chosen card's is the first asked, and it comes.
  - With the gate taken out it fails at :227.

Measured cost per card, `[.cost]`, this container:

| build | the old card (sweep, DynoPlan{}) | the card now (predictor, one thread) |
|---|---|---|
| first.json | 4.1 s, 52 points to 6,191 rpm | 27.2 s, 16 points to 6,500 rpm |
| two-stage-cam-20 | 2.2 s, 52 points to 6,194 rpm | 11.7 s, 16 points to 8,700 rpm |

- The chosen card's came in 12.8 s in the case. The current build's costs nothing more (it is DYNO's own).
- Q's measure (docs/handoffs/q-window-costs.md, item 4) agrees: first.json's card 26.0 s, the two-stage cam's 10.6 s,
  all of it the engine simulated. With C's card-quality request (48 kHz inside, 10 points; a host patch in C's next
  window) a card is 9.2 s and 4.0 s. The library would then ask for that quality, a one-line change in
  GarageLibrary::askNextCurve once C's request exists. At 26 s a card, 30 cards in view is 13 minutes of a core; at
  9 s it is under 5.
- shell.window.first: the first frame 0.45 s after launch. The library asks nothing until GARAGE is shown.

**A disk cache, a design only** (its own patch if the lead rules it):
- Where: a card's predicted curve kept under the app's own cache folder, next to the bakes'
  (`settings::cacheDirectory() / "curves"`).
- The key, one file per key: the build's hash; the program's identity (the hash of the program's source as the bakes'
  cache keys it, `SimHost`'s program key, which a QUALITY change moves); and the predictor's options (PredictOptions'
  own key, the one PredictCurve::key already folds in).
- What is kept: the trace (speeds, torque, power, the per-point flags) as JSON, and the key it was made for.
- Read: GarageLibrary looks a card up there before asking the predictor, so a second launch, or a QUALITY change back,
  costs a read.
- Written: when a refined curve comes in.
- Its own bound: at most some 2,000 entries or 50 MB, the oldest read dropped first.
- A file whose key does not match is never used: the cache is keyed, not trusted.
- The current build stays DYNO's own and is not cached here; DYNO's predictor has its own in-memory cache.
- A case for it: a curve made, the library made again over the same folder, the card's curve present before any ask;
  another program's key gives none.

## The views' owners' findings (ruled 22:47), and their breaks

- **(4) U4's: the source is the row's.**
  - DynoTests (testDynoRun): the run renamed "Base pull" keeps its source exactly, and its CSV's first line is
    "# source: " followed by it.
  - DynoTests (testDynoFuel): the names are exact again, the predicted row's source begins "predicted: steady, warm,
    to", and the before-last-edit row's is "predicted, before the last edit".
  - dyno.walls: the CSV's source line, then its "# exhaust" line.
  - Seen at the narrowest stage (dyno.stage.dpi1, 1100 x 700): the rows fill the list, so the selected row's source
    is one line cut at a whole word ("measured: sweep 573 rpm/s..."). The header has no room there either. At that
    size the whole source is in the CSV and on any wider stage. DYNO's rows have no accessibility items today; that
    is U4's to add if wanted.
- **(5) U5's rule on every card.**
  - With the old layout put back in cardFoot, garage.stage fails at :130 on all ten cards, and the glyph check
    fails at :133 and :136 (card 8, 2x and 1x).
- **DYNO's cursor card:** with the long names put back it fails at DynoTests :111, at both stage sizes.
- **The shown-only rule:** with the gate taken out, GarageCurveTest fails at :227.

## The engine dyno and the limiter (the lead's question, from the code)

- The engine dyno's sweep obeys the limiter.
- The ECU's cut has no dyno exception (sim/ecu/limiter.fm; under ecu.model 1 the redline is the stated limiter's
  speed, sim/ecu/ecu.fm:125-129). The absorber goes on driving the crank's speed past it.
- So a run's points past the limiter read the cut's torque, not power. A run's points carry no "limited" mark; the
  predictor's do (PredictPoint::limited).
- A run set above the limiter shows a false drop at its top, not a false peak.

## Goldens: regenerated in this version (the lead asked for them in the patch, 22:15)

Commit "tests: the goldens GARAGE's and DYNO's words move, regenerated". Text only, plus GARAGE's small curve 4 px
shorter (U5's lines). Fourteen files:
- dyno.stage, dyno.stage.dpi1, dyno.large, dyno.large.dpi1, dyno.paper;
- garage.stage, garage.stage.dpi1, garage.large, garage.large.dpi1, garage.paper;
- garage.frame.small, garage.frame.small.dpi1, garage.frame.large, garage.frame.large.dpi1.

GARAGE's compare pictures did not move.

The pictures for the lead's look: run `ctest -R '^ui\.(dyno|garage)'` in a tree with the patch, then open
out/ui/<name>.png. To compare with before, run the same on the tip without it. The two the lead named:
- garage.stage.dpi1.png: the Tow Diesel card, "predicted, to 4,000 rpm" clear of its curve.
- dyno.stage.dpi1.png: the cursor's card reads "Predicted", "Before", "Engine 1" whole.

**2. The card's line and its curve** (U5's lines, taken whole: the words at r.bottom - 47, the curve's box from
r.bottom - 30 to r.bottom - 10, 3 px clear).
- GarageTests' `cardTextOnCurve`: no glyph's cell in a card meets its curve's areas or segments (their soft edge
  included).
- It runs at garage.stage (2x and 1x) and garage.framestage (both stages, both densities).
- On the layout before U5's lines it fails at card 8 (the Tow Diesel) at every one of them.

**3. DYNO's cursor card** takes each row's short name: the words before the first comma, and "Before" for the curve
before the last edit.
- The list beside the plot keeps the long names.
- `dynoReadoutClipped` says whether a draw cut a name. dyno.stage checks it at both stage sizes; with the long names
  it fails there (:111, at "stage" and at "large").

**U1's u1-bake-applying.patch** (ServiceBake::status's `applying`) is not on the branch yet. When it lands I rebase on
it. The two meet only in ui/app/host/HostSources.{h,cpp}, in different functions (ServiceDyno's here, ServiceBake's
there), so I expect no conflict; I'll say if there is one.

## For the owner

- GARAGE's card shows the same power as DYNO's predicted curve for the build you have open, says "predicted, to N
  rpm" under it, and marks a peak cut off at the top of the range.
- DYNO's runs say what they measured.
- A first click on the window while another app is in front now both brings it forward and presses what is under
  it, START included.

## Read for Windows and macOS

- No platform code. The hint is SDL's, read at each click on every platform.
- The new case holds no pointer across a tick: cards are asked anew each time.
- No statics; no M_PI (a literal pi, as the files around it).

## The fourth version (18 Dec): the verifier's read (the lead, 23:42 and 23:58, 17 Dec)

- **Rebased on U4's restated limiter (202c06e4) over c-dyno-limited (7e2e8617).** Plain `git am` failed at commit 6
  (Dyno.h:18). `-3` merged it without conflict; the file now applies as it is.
- **"GARAGE's cards are made only while GARAGE is shown, the chosen card's first": 36.5 s, now about 10 s.** It is
  made quick in place, not split. It no longer waits for any curve:
  - GARAGE asks.
  - Switch to DYNO and wait four frames, past the library's two-frame grace.
  - Choose a card with no curve. Library::prefer gives up the curve in flight, so nothing but the rule holds the
    library back.
  - 120 frames: nothing asked.
  - Choose the 9,000 rpm card and show GARAGE again: its curve is the first, and only, one asked.

  That its curve then comes is the 9,000 rpm case's to show. The breaks:
  - The GARAGE-shown gate removed (askNextCurve's `everWanted_`/`wantedAt_` line): fails at :247, :248 and :254.
  - The chosen-first order removed: fails at :254.
- **DYNO's cursor card over a fuel-named row and "Engine N, <fuel>" rows.** dyno.stage reaches only "Before last
  edit" (the verifier's read). dyno.fuel now puts the cursor over "Predicted, Regular (87)", "Before, Premium (91)",
  "Engine 1, Premium (91)" and "Engine 2, Regular (87)", and checks dynoReadoutClipped. The breaks:
  - The predicted row given its long name alone: fails at :684.
  - The runs given their long names alone: fails at :684.

## The fifth version (18 Dec): the lead's ruling on the seconds (00:24)

- **(a) and (b):** the 9,000 rpm case is now two cases.
  - Default: "GARAGE's card of a 9,000 rpm build runs past 6,207 rpm". The rig and the chosen card's curve, 18.3 s.
    The old 650 rad/s ceiling put back fails it at :195 and :196.
  - [nightly]: "GARAGE's card: a QUALITY change drops the curves and asks the chosen card's again". It stops at the
    chosen card's curve asked again on the new program, not made: 24.8 s. Curves kept across a new program fail it at
    :221 and :224, quickly: the wait for the switch ends on the switch, not on the ask.
- The made-only-while-shown case moved down the file: its lines are now :270, :271 and :277 (the commit says so).
- The current-build case is unchanged, as ruled.

Seconds, `--durations`, on this tier's run (tee-shell-app-tests alone, after the ctest runs):

| case | seconds |
|---|---|
| made only while GARAGE is shown | 10.9 |
| a 9,000 rpm build runs past 6,207 rpm | 18.3 |
| the current build's card is DYNO's predicted curve | 10.5 |
| the top-of-range mark | 0.0 |
| [nightly] a QUALITY change drops the curves and asks again | 24.8 |

This run's times are about 10% over the fourth version's run for the same cases (the container restarted in between).

ctest's entries on this tree:
- shell.app.cases: 30.7 s
- shell.app.assistant: 66.6 s
- shell.app.garage: 74.6 s, under 90 but the nearest; the two bake-undo cases and the two LOAD cases are in it too
- shell.app.cases.nightly: 62.1 s

## Test time (`--durations`, this container, first run, the fourth version)

| case | before | now | what could go | what cannot |
|---|---|---|---|---|
| made only while GARAGE is shown | 36.5 (verifier), 39.2 (here) | 9.9 | little: the rig, 6.5 | the rig; DYNO's own prediction first (the library waits on it) |
| a 9,000 rpm build runs past 6,207; a QUALITY change makes it again | 26.0 (verifier), 28.0 (here) | 27.6 | see below | the rig, 6.5; the 9,000 rpm build's own curve, 10.8 |
| the current build's card is DYNO's predicted curve | 9.9 (verifier), 10.7 (here) | 10.0 | about 2: the edit's second prediction (the "of the unsaved edits" words without waiting for the edited curve) | the rig; the loaded build's curve against DYNO's |
| the top-of-range mark | 0.0 | 0.0 | — | — |

The 9,000 rpm case's phases, timed once (29.5 s in all that run):

| phase | seconds |
|---|---|
| rig (the simulator ready, DYNO's prediction of the current build) | 6.5 |
| the chosen card's curve | 10.8 |
| the QUALITY switch (economy's compile) | 6.5 |
| the card's curve remade on economy | 5.7 |

What it could shed, any of these, for the lead to rule:
- Stop at the curve asked again for that card, not made: 5.7 s off. The drop and the re-ask are what a QUALITY change
  owes; the remade curve is the same predictor as the first part.
- Move the QUALITY half to a [nightly] case: 12.2 s off the default tier. The default case keeps the 9,000 rpm curve
  (17 s). The nightly case needs its own rig and first curve, about 30 s there.
- Not possible: a cheaper build. The 9,000 rpm redline is the point, and its curve is most of the cost.

Together: the four cases are 47.4 s, against 72.4 s (verifier) and 78 s (here) before. shell.app.cases ran 187.3 s
with them (the cases themselves sum to 181.7 s), so about 140 s without them.

**Found on the way, already on the branch:** "GARAGE: the owner's Undo past a bake: the edit, not the bake's tables"
(tests/shell/app/BakeUndoTest.cpp, 1f0caeac, mine, landed in C's host window) takes 36.1 s. It too is over the 30 s a
default case may take. It is not in this patch. It is the largest single case in shell.app.cases, and B's to shed or
split on the lead's word.

## The patch and its tier

`docs/handoffs/patches/b-power-source.patch` (the fifth version): 117556 bytes, sha256
`99caaf661cc462c422cd06b5e410954a1a5413a014870897d86cc13b12b91259`. Ten commits on baeca207 (the base above):
85914082, 67d2e020, e7937fae, 25115962, 7b60fa13, c49babd0, 0b3fb760, d630686a, d6713907, 40706290.

Tier, first run, on exactly that base + the ten (18 Dec, Linux x64, this container). The container restarted during
an earlier start of this tier, in its dev run, before any result; this is the first run that finished. Both trees
were built whole before any test. Lint clean.
- Plain tree, `ctest --preset dev -j4`: 659 of 659.
- App tree:
  - the window line: 6 of 6;
  - `ctest -R '^shell\.' -LE '^nightly$'`: 14 of 14;
  - shell.app.cases.nightly: 1 of 1;
  - tee-shell-app-tests whole: 25 cases, 451 assertions.

### The fourth version (superseded)

`docs/handoffs/patches/b-power-source.patch`: 116031 bytes, sha256 `0b1aea581d1e3179fa2b906ecdd0326e0b0f867b09605878bd47c44d1fcd4ea4`.
Ten commits on 6472fcf5 (the base above):
919c5b29, 29c67fce, 3bfdd319, 106676cd, a7be3063, c88b134a, 63853f40, 2b3b70a9, 516fa705, 451d2de6.

Tier, first run, on exactly that base + the ten (18 Dec, Linux x64, this container). Both trees were built whole
before any test. Lint clean (591 sources).
- Plain tree, `ctest --preset dev -j4`: 657 of 657.
- App-on tree:
  - the window line (`-R '^shell\.(window|probe)\.' -LE '^nightly$'`): 6 of 6;
  - `ctest -R '^shell\.' -LE nightly`: 12 of 12 (shell.app.cases 187.3 s);
  - tee-shell-app-tests whole: 23 cases, 426 assertions.

### The third version (superseded)

`docs/handoffs/patches/b-power-source.patch`: 114326 bytes, sha256 `8100b73f2cf32eb92ba68e42e4fffd6bf0b7f83fa09d52f78327247dbcdf7798`. Ten commits on 951f2f3b:
693a2348, ea597198, 429f4712, 1d1b0078, be60bd61, 8ca1f72f, 3244bcbe, a8814bbd, 319f92ca, c59e4035.

Tier, first run, on exactly 951f2f3b + the ten (11 Dec, Linux x64, this container); both trees built whole before
any test; lint clean (587 sources):
- Plain tree (dev preset, TEE_BUILD_APP OFF, no libsecret, no libcurl), `ctest -LE nightly -j4`: 634 of 634, the
  regenerated goldens and U4's limiter tests included.
- App-on tree (TEE_BUILD_APP ON, no libsecret, no libcurl): `ctest -R '^shell\\.' -LE nightly` 12 of 12;
  tee-shell-app-tests whole, 23 cases, 425 assertions.

## B's read of FLK's `flk-start-hold-realtime.patch` (sha256 169dd7cb..., 18 Dec, 01:3x UTC): GO

**The rule is right.**
- While the key is down, each frame counts its whole dt.
- The press frame counts nothing: the press was handed in before advance(), so that frame's time is before it.
- The release frame, and frames the latch or the crank hold at start after it, count at most the 0.25 s clamp.

The case fails today: with the clamp, (i) counted 0.75 s and left ignition 1. Its arithmetic holds:
- (i): 0.1 + 0.1 + 0.82 + 0.1 + 0.1, plus 0.1 at the release, is 1.32 s: off.
- (ii): the press frame counts 0. The latch keeps start through the 2 s frame, which counts 0.25 s. Then 0.1: 0.35 s,
  so ignition 1.
- The 4-frames-a-second hold already passed with the clamp; it guards that the change does not lose it.

**Anything else in the shell summing a hold from the clamped dt:**
- Not today's fault, and not needed now, all in Driver::advance:
  - crankLeft_ (crankMax, 2 s): a stall makes the crank run longer in real time than 2 s. Harmless; the engine
    catches or the crank ends.
  - startLatch_ (startLeast): a tap's least length, counted in frames' clamped time. Harmless.
  - seekWait_ (a gear key's interval between shift presses): a stall delays the next press. Harmless.
- Controls::tick sums Claude's press (pressHeld_ against offHold + the tap) from the RAW dt. Before this patch, a stall
  inside Claude's stop press let the key go after offHold of real time while the Driver had counted less, so the line
  said "the engine did not stop". This patch makes the two agree: a second fault it cures.
- Controls' watchFor_ and claudeNoteLeft_ are raw dt, words' times: right as they are.
- There is no bench mode or launch timer in shell/input.

**Windows and macOS:**
- No platform code; float arithmetic only.
- No pointer kept across a tick: the test's lambda takes the Driver by reference within the call.
- No statics, no M_PI.
- The test uses std::initializer_list without its own include. It compiles today through Catch's headers on all three
  platforms' standard libraries, as far as I know; an explicit `#include <initializer_list>` would cost nothing.

**FLK's stated limit:** a release seen at the end of a long stall counts at most 0.25 s of it, so a 1.4 s hold whose
release falls inside a stall over about 0.65 s can still count under 1 s. Acceptable now. It errs toward NOT stopping
the engine: a person holds again, and nothing is lost. The opposite error, a tap stopping the engine after a stall,
would be worse, and the clamp prevents it. The event's own timestamp (SDL's event.timestamp, through Controls::set)
would be exact, but it needs plumbing through the hosts. Not wanted for this fault; a later item if the owner ever
meets it.
