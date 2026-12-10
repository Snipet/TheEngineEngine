# B: one source for a build's power (the owner's 5.1), and the click-through hint (7.5) — 10 Dec

The lead's ruling (20:12) on docs/handoffs/b-power-figures.md: "this build's power" is the predictor with the default
PredictOptions (1,000 rpm, or idle, to the redline less 300; steady, warm, settled). It is what DYNO shows as
predicted and what Claude's `predict` returns. GARAGE's card shows the same, and every figure says its source.
The lead opened `ui/views/garage/*`, `ui/views/dyno/*` (labels only) and `ui/app/host/HostSources.*` to B for this
change by name; U1 was told.

`docs/handoffs/patches/b-power-source.patch`: four commits on the branch tip (9b42cdfa). The size and sha256 are in
the lead's message and at the foot of this page.

1. 6c2cd952 app: the card's curves are the predictor's.
   - GarageLibrary drops its `DynoService(DynoPlan{})`. That was a sweep cut at 650 rad/s (6,207 rpm) for every
     build, called "predicted", keyed by the build's hash alone, made from the file.
   - The current build's card is DYNO's predicted curve itself. `ServiceDyno::predictedFor()` (new) says which build
     hash that curve is of. The card follows the document as it stands, unsaved edits and the bake's tables included.
   - Every other build's card is the same predictor on its file, from a `PredictService` of the library's own. It
     runs on one thread (Predict.h: the curve is the same whatever the threads), never while DYNO's own prediction
     runs, and the chosen card's first: `Library::prefer` gives up the one being made.
   - A new program (a QUALITY change) drops every curve and makes them again.
   - A run's default name in ServiceDyno says what it measured.
   - `Shown::dynoPredicted` lets a test read DYNO's curve.
2. 64bd208f ui: the words (labels only: no layout moved).
   - The card: under the peaks, "predicted, to 6,500 rpm", with ", of the unsaved edits" for the current build
     while unsaved. A power peak at the end of a curve still rising there reads "top of the range" in place of a
     speed; half a card holds no more, and the accessibility text says "its peak at the top of the range" whole.
   - DYNO: the predicted row is "Predicted, to 6,500 rpm". A run is "Engine 1, Premium (91), measured: sweep 600
     rpm/s, 1,500 to 7,000 rpm", or "..., measured: steps, A to B rpm". The fuel comes before the plan, so the narrow
     rows list clips the plan and keeps the fuel.
   - U4's name checks in tests/ui/views/DynoTests.cpp (testDynoFuel) follow the new words: a head and a tail are
     checked, not the plan's figures.
3. 0e221031 tests: tests/shell/app/GarageCurveTest.cpp, over the app's own frame and the sim.
4. 871b74ae app: the click-through hint, U5's patch (docs/plan/accessibility/b-clickthrough.patch), taken as the lead
   asked.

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

## Cost

Measured with the hidden case `[.cost]` (tee-shell-app-tests "[.cost]"), one build at a time, this container:

| build | today's card (sweep, DynoPlan{}) | the card now (predictor, one thread) |
|---|---|---|
| first.json | 4.1 s, 52 points to 6,191 rpm | 27.2 s, 16 points to 6,500 rpm |
| two-stage-cam-20 | 2.2 s, 52 points to 6,194 rpm | 11.7 s, 16 points to 8,700 rpm |

- A card's curve costs some 5 times today's, on one core, in the background.
- The chosen card's came in 12.8 s in the case.
- The current build's costs nothing more, since it is DYNO's own.
- Never while DYNO predicts: the library waits for DYNO's predictor to be idle before asking.
- A whole library (267 entries here, the parts with no curve among them) takes a core for many minutes after a
  launch or a QUALITY change. The chosen card goes first, and the frame is never held.
- The launch: shell.window.first, the first frame 0.45 s after launch in this container (the 0.42 s quoted was
  another day's run here). The library asks nothing until the program is in, about 7 s after launch.

## The engine dyno and the limiter (the lead's question, from the code)

- The engine dyno's sweep obeys the limiter.
- The ECU's cut has no dyno exception (sim/ecu/limiter.fm; under ecu.model 1 the redline is the stated limiter's
  speed, sim/ecu/ecu.fm:125-129). The absorber goes on driving the crank's speed past it.
- So a run's points past the limiter read the cut's torque, not power. A run's points carry no "limited" mark; the
  predictor's do (PredictPoint::limited).
- A run set above the limiter shows a false drop at its top, not a false peak.

## Goldens that move: NOT blessed (for the lead's before and after)

Text only: in each file the text hash and the text counts moved, and geometry, rrects, segments and areas are the
same. Run in an app-on or plain tree:

    ctest -R '^ui\.(dyno|garage)' --output-on-failure      (the pictures land in out/ui/*.png)

- ui.dyno.stage: tests/ui/views/golden/dyno.stage.txt, dyno.stage.dpi1.txt, dyno.large.txt, dyno.large.dpi1.txt,
  dyno.paper.txt
- ui.garage.stage: garage.stage.txt, garage.stage.dpi1.txt
- ui.garage.large: garage.large.txt, garage.large.dpi1.txt, garage.paper.txt
- ui.garage.framestage: garage.frame.small.txt, garage.frame.small.dpi1.txt, garage.frame.large.txt,
  garage.frame.large.dpi1.txt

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

`docs/handoffs/patches/b-power-source.patch`: 49433 bytes, sha256 `c44c62c61351b6b39b77a870545c720833ce1b55fbbf57eedefa5d505dc681b1`. Four commits on 9b42cdfa:
6c2cd952, 64bd208f, 0e221031, 871b74ae.

Tier, first run, on exactly 9b42cdfa + the four (10 Dec, Linux x64, this container); both trees built whole before
any test; lint clean (582 sources):
- Plain tree (dev preset, TEE_BUILD_APP OFF, no libsecret, no libcurl), `ctest -LE nightly -j4`: 622 of 626. The
  four that fail are the golden tests above (ui.dyno.stage, ui.garage.stage, ui.garage.large, ui.garage.framestage),
  text only, left for the lead to draw and bless.
- App-on tree (TEE_BUILD_APP ON, no libsecret, no libcurl): `ctest -R '^shell\.' -LE nightly` 12 of 12;
  tee-shell-app-tests whole, 22 cases, 407 assertions.
