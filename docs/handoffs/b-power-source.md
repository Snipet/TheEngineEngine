# B: one source for a build's power (the owner's 5.1), and the click-through hint (7.5) — 10 Dec

The lead's ruling (20:12) on docs/handoffs/b-power-figures.md: "this build's power" is the predictor with the default
PredictOptions (1,000 rpm, or idle, to the redline less 300; steady, warm, settled). It is what DYNO shows as
predicted and what Claude's `predict` returns. GARAGE's card shows the same, and every figure says its source.
The lead opened `ui/views/garage/*`, `ui/views/dyno/*` (labels only) and `ui/app/host/HostSources.*` to B for this
change by name; U1 was told.

`docs/handoffs/patches/b-power-source.patch`: ten commits on 951f2f3b, the third version: the second (after the
lead's 22:15 and the views' owners' findings, ruled 22:47) rebased by hand on U4's limiter patch. Two adjacent
additions in ui/views/dyno/Dyno.h and DynoWorkspace.cpp, both sides kept; U1's u1-bake-applying is under it too. The
size and sha256 are at the foot.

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

## The patch and its tier

`docs/handoffs/patches/b-power-source.patch`: 114326 bytes, sha256 `8100b73f2cf32eb92ba68e42e4fffd6bf0b7f83fa09d52f78327247dbcdf7798`. Ten commits on 951f2f3b:
693a2348, ea597198, 429f4712, 1d1b0078, be60bd61, 8ca1f72f, 3244bcbe, a8814bbd, 319f92ca, c59e4035.

Tier, first run, on exactly 951f2f3b + the ten (11 Dec, Linux x64, this container); both trees built whole before
any test; lint clean (587 sources):
- Plain tree (dev preset, TEE_BUILD_APP OFF, no libsecret, no libcurl), `ctest -LE nightly -j4`: 634 of 634, the
  regenerated goldens and U4's limiter tests included.
- App-on tree (TEE_BUILD_APP ON, no libsecret, no libcurl): `ctest -R '^shell\\.' -LE nightly` 12 of 12;
  tee-shell-app-tests whole, 23 cases, 425 assertions.
