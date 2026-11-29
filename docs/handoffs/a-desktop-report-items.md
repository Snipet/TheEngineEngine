# Card A: the owner's Claude Desktop report, items 1 and 2 (29 Nov)

The intake page is docs/handoffs/owner-desktop-link-report.md. This page answers its items 1 and 2: item 1 as code
(the patch below, for the lead to read and break before any push), item 2 as a table, with no code. Nobody here has
run Claude Desktop, and no agent runs anything against it or calls the API. Everything below was run in this container
only, as said in each line.

## Item 1: the tool list is never empty

**The cause, as read and confirmed.** The lead's reading of `assistant/mcp/Main.cpp` at 6135f464 holds on all three
paths:
- `tools/list` answered `[]` while the app was not reachable and set `listedEmpty_` (Main.cpp:235-243). Then
  `tick()` sent `notifications/tools/list_changed` once the app was found (Main.cpp:349-356).
- `dropApp` answered a list waiting on the app with `[]` and did not set `listedEmpty_` (Main.cpp:176-177). So did
  `tick()` when the app's answer passed its 10 s (Main.cpp:334-335). Neither path announced anything afterwards.

That fits the report: Claude Desktop listed once, got none, and showed the extension as `no_tools` while the app said
"Connected". That the client did not list again on `list_changed` is the likeliest reading. It is not proved without
the Mac's `~/Library/Logs/Claude/mcp*.log`.

**The change (commit 240d8a8, local, not pushed):**
- The tools' table moves to `assistant/include/tee/assistant/ToolTable.h` and `assistant/src/ToolTable.cpp`. It holds
  `ToolInfo`, `toolTable()` and `mcpToolList()`, and needs nothing of the app. It is built into the app's library and
  into tee-mcp: one source.
- `Tools` is made from it (`Tools::Tools`). The app's end of the link lists through it (`McpLink::toolList`).
- tee-mcp answers `tools/list` itself from the same table, whatever the app's state. The list is never empty and never
  changes, so the capability is `listChanged: false`. The list is no longer asked of the app, so the two silent paths
  are gone, not patched. `listedEmpty_`, the list's pending flag, and the announcement are removed.
- A call while the app is closed or Allow is off answers as before: "TheEngineEngine is not open, or "Allow Claude
  Desktop" is off in it: ask the owner to open it and turn that on".
- tee-mcp and the extension go to 0.2.4. docs/manual/claude.md says that 0.2.4 always lists the tools. It also says
  what an owner with an older extension does: install 0.2.4, or until then open the app with Allow on first, then quit
  and reopen Claude Desktop.

**The lead's ask: "Connected" in the app before any call (commit 2ab976b, on 240d8a8).**
- With the list answered by tee-mcp itself, tee-mcp connected to the app only at the first call. An owner who opened
  both saw no sign of the link in the app until Claude was asked something.
- Now, once the client has sent `notifications/initialized`, tee-mcp tries the app every 2 s while not connected
  (after a dropped link too), and says nothing to the client.
- A failed try is logged once per change of reason, as before.
- Holding the connection open while idle is safe. An open connection does not depend on the socket file:
  - macOS clearing old files from the temporary folder (the manual's "An idle link") can stop only a new connection,
    after a drop, exactly as before;
  - the manual's cure (Allow off and on) still applies;
  - an idle bridge costs the app one file descriptor and nothing on the frame.

**The cases** (tests/assistant/McpTest.cpp). Each break is a one-line edit to assistant/mcp/Main.cpp, run on 29 Nov
between 17:50:33 and 17:51:31 UTC: each reported (Catch's exit 42) at the line given, then the code was restored.

| Case (line) | The break | Fails at |
|---|---|---|
| tee-mcp with no app lists all nine tools, each equal field for field to the app's own list as its end of the link answers the `tools` request; a call with no app says "not open" and "ask the owner" (1084) | the list empty while the app is not reachable | :1093 |
| (the same) | the table drifting: tee-mcp's made with `toolTable(32)` | :1110 |
| (the same) | the call's words reduced to "unreachable" | :1099, :1100 |
| The app arriving after the list changes nothing in it, and nothing is announced: no line comes unasked within 4 s of the app starting, and none among the replies (1114) | the list empty while the app is not reachable | :1121 |
| (the same) | `list_changed` sent on connecting | :1134 |
| (the same, as extended for the ask: no call made, the app's view counts the bridge within 8 s and no line comes unasked; the switch off and on, found again, still silent) | the 2 s look removed | :1131, :1141 |

Three older cases read the empty list as "not reached yet". Now they read a call's answer instead, and expect the list
to be whole:
- the switch case (:457);
- the bare-environment case;
- the initialize case, which now expects `listChanged` false.

**Run here** (tree: build-dev, plain `dev` preset from /home/user/TheEngineEngine, TEE_DEPS_DIR=~/.tee-deps,
TEE_BUILD_APP OFF, libsecret found, libcurl found):
- the assistant's cases: 80 of 80, 10,907 assertions;
- lint 0;
- the whole default tier on 240d8a8: "100% tests passed, 0 tests failed out of 601" (first run, 694 s, 17:52:23 to 18:03:57 UTC).
- after the ask (2ab976b) and the merge of J2's Engine sidebar tip cf1a87eb (merge c51a9d2): reconfigured, everything
  built, the whole default tier first run: "100% tests passed, 0 tests failed out of 609" (682 s, 18:21:48 to
  18:33:10 UTC).

Not run: Claude Desktop (nobody here can), macOS, Windows (tee-mcp is not built there).

**For the owner, on the Mac (nobody here can run Claude Desktop):**
1. Install the 0.2.4 extension: build `tee-mcpb` and double-click the new `TheEngineEngine.mcpb`.
2. Open Claude Desktop FIRST, with TheEngineEngine closed. The extension should show nine tools, not "no_tools". Asked
   "What engine is open?", Claude should say the app is not open and ask you to open it.
3. Then open TheEngineEngine with Allow on. Within a few seconds its SETTINGS should say "Claude Desktop connected"
   before you ask anything. Ask again, and Claude should answer from the app.

If any step differs, send `~/Library/Logs/Claude/mcp*.log`.

The patch is docs/handoffs/patches/a-tee-mcp-lists.patch: both commits (240d8a8 and 2ab976b), 47272 bytes, sha256
931337844e3adc6afc7de18305c9e7a94fcc9b524a843bd5730f2ac6f052c17c. It replaces the first version (afaccbe6..., 240d8a8 alone).

## Item 2: the report's section 6 beside the tools

Today's nine tools are get_status, describe_field, get_build, list_builds, set_fields, load_build, save_build_as,
predict_curve and run_dyno (ToolTable.cpp). In the table:
- "Have" names the tool that already does it.
- "Cheap" says what it takes, all in assistant/ unless an owner is named.
- "Card" means a piece of work of its own.

| The report asks | Here | What it takes |
|---|---|---|
| `get_state`: the build's name, unsaved or not | **have**: get_status (`build`, `unsavedChanges`) | |
| `get_state`: the engine running | **have**, in part: get_status `engine` "playing" or "not playing yet", with gauges | |
| `get_state`: the bake's state {baking, progress, settled} | **cheap**, with the app's wiring (B) | The service has it: `CalibrationBakeService::state()` (`KnockBakeState`: NoTable, Current, Waiting, Baking, Checking, Ready, Failed) and `progress()` {done, total}. It lives in the app, not in the assistant. Host gains one function the app fills (a few lines in app/Offline.cpp, B's). get_status then says `bake`: its state, done, total, and `settled` (Current or NoTable, nothing waiting). The report's "58 of 40" is `total` as an estimate made at the stage's start (Bake.h): the count is U1's item 9. |
| `get_state`: the display units | **cheap**, with the app's wiring | `Settings::units` (metric or imperial) is the app's. Host gains it, and get_status says it. The tools never use it: they stay SI. |
| `wait_until_settled(timeout)` | **cheap** | A tenth tool that polls the bake's state above, real time, up to 40 s (item 3's limit). It answers settled, or still baking and where, or failed. |
| `list_builds(filter?)` | **have**, without the filter (the whole list; the client filters) | The filter is cheap, if wanted. |
| `load_build(id, discard_unsaved=false)` | **have**, differently | Over unsaved changes the owner is asked in the app (Load or Keep), and a question the tool stops waiting for leaves the screen (item 3). No flag lets Claude discard the owner's work without them, on purpose. |
| `save_build(name?, notes?)` | **have** `save_build_as(name)`, never over a build | Notes: **cheap**. The notes live beside the name in the build file (`BuildFile`'s `notes`; `"notes"` in the file, docs/formats.md), not in the Spec, so set_fields cannot reach them. save_build_as gains an optional `notes`, or a small `set_notes`. |
| Spaces in a build's name | **have**: `save_build_as` takes "2010 Honda Fit 5MT (L15A7)" | `BuildLibrary::validName` refuses only `/ \ : * ? " < > |`, control characters, and a space or a period at either end. The tool adds no rule on spaces. The lost spaces in the report are the GUI's (item 3, B with U1), not the tools'. |
| `duplicate_build`, `delete_build` | **not offered**, on purpose | A duplicate is load_build then save_build_as. Deleting, or saving over a build, is the owner's alone (the manual's "It cannot"). |
| `list_fields(page?, query?, changed_only?)`: id, label, section, value, unit, min, max, default, options, description | **have**, in two calls: get_build(section) for paths, labels and values; describe_field for unit, range, choices, default and help | `changed` and `changed_only`: **cheap** (the value against the field's default). A `query` over labels: **cheap**. `si_value` beside a display value: not wanted (the tools speak SI only). |
| `list_fields`: `overridden_by` | **card** | Which field wins depends on the model's switches (the custom engine over displacement and bore-to-stroke, and others). U2's ENGINE sidebar now says it for a person (`EngineSidebar.h`: toCustom, toPreset). The tool should say the same from the same source, with the `engine.custom` item already owed. |
| `set_fields([{id, value, unit?}])`: units | **have**: SI whatever the app shows; the description says "Numbers in SI" | **Cheap, and worth doing:** the description says it loudly, with examples an agent cannot misread: "SI base units whatever the app shows: metres (73 mm is 0.073), kilograms, pascals, kelvin, rad/s (6800 rpm is 712.1); never inches or millimetres". No `unit` member: one convention, stated, rather than a converter that can be fed a wrong unit. |
| `set_fields`: what was applied, clamping | **have**: each change's `before` and `after` (read back as stored); a value out of range is refused, never clamped; the batch is all or none, one undo step | |
| `set_fields`: derived changes | **cheap** | Read the Spec's fields before and after the batch, inside the same job. Report every field that moved and was not asked for (`alsoChanged`). |
| `set_fields(dry_run)` | **cheap** | The batch is checked whole before anything is set already. A dry run stops there and answers what it would set. |
| `set_fields`: arrays (the gear ratios) | **not today**: arrays and tables are refused ("not set in this version") | **Cheap for arrays of numbers.** `spec.car.ratio` is the Fit's five ratios: each element in the field's range and the length within the field's bounds, all or none. Tables (the cam maps, the knock table) stay out: they are made by the bake and the editor. |
| `get_predicted_curve()` | **have**: predict_curve, points {rpm, torqueNm, powerKW, settled} and the peaks | `knock_limited` per point: **cheap** if the predictor gives it per point (to check in Predict.h). |
| `run_dyno({mode, from_rpm, to_rpm, rate, pedal, warm})` | **have**: from_rpm and to_rpm; the run is warm already (`DynoPlan::warm` defaults true, the engine held at its working temperatures). The report's cold run was the GUI's dyno. | `rate`, `pedal`, and engine against chassis (`DynoPlan::chassis`): **cheap**, inside the 40 s limit. |
| `get_derived()`: the gearing table, top speed, the effective limiter | **card**, after item 6 | The car view's sum (`carTopSpeed`, ui/views/car) is UI code, which the assistant does not link. The gearing table is simple from the fields (ratio, final drive, tyre radius, the limiter's speed). But "the effective limiter" is what the report's 5.2 says nobody can tell: U2 with U4 (item 6) say first which limit wins. Then one function in shell/ serves the view and the tool. Axle loads, CdA: fields already (get_build). |
| `engine(start\|stop)` | **card** (B, the controls) | The ignition is the controls' (`ctl.ignition` 0, 1, 2), written each frame from the keys and the wheel. A tool that writes it would fight the driver. It needs B to give the assistant a say in the controls, and the owner's rule on when Claude may start the engine (the report started it by accident, through Return). |
| `apply_spec(spec)` | **card** | See below. |
| `fit_to_targets(targets, free_fields)` | **card** | See below. |
| Field provenance (source and confidence per field) | **card**, with P (the file format) | It is a new member of the build file, beside `notes`, so the format's owner rules it. |
| Respect Allow and count the changes | **have**: Allow off, a call answers in words. The status line counts the batches of changes ("N changes made"). | With item 1 the list is whole either way, and only calls are refused. |
| The appendix: the Fit made end to end | **cheap**, once arrays are settable | A case in tests/assistant: load the 1.5 L economy four, then set every value of the appendix through set_fields (all scalars, choices and switches, except the gear ratios, an array), then save as "2010 Honda Fit 5MT (L15A7)". Run predict_curve, and check the build is saved with each value as asked. The fields are all there in `spec.valve` (inDurSeatB, inDur1mmB, inLiftB, inCentreB, stageSpeed, stageHyst, stages), `spec.intake.runnerLength`, `spec.fuel.grade`, and `spec.car` (mass, frontWeight, wheelbase, track, cdA, tyreRadius, drive, gears, finalDrive, ratio). Off the machine: nothing. |

**`apply_spec`, a card.** It takes a car's published figures and maps them onto fields:
- bore and stroke in millimetres;
- a cam's duration at seat and at 1 mm;
- a gearbox's ratios;
- a tyre string ("175/65R15") into a rolling radius;
- a fuel's octane onto the fuel's grade.

It returns what it could not map. What it would take:
- a mapping table, one per spec key, with each unit's conversion;
- the tyre-string parser;
- rules for the fields a spec does not give (the archetype to start from, then only the differences);
- a decision on who owns the mapping. The field names are the model's, so the sim's owners should bless the table,
  or it drifts as fields change.

Its tests would be published cars made through it, checked against the fields set by hand. It is a card of its own,
after arrays are settable.

**`fit_to_targets`, a card.** It searches free fields until the predicted curve meets the targets (peak torque and its
rpm, peak power and its rpm). What it would take:
- a search over a few fields, each in its range (runner length, a cam's lift and switch speed, as the report did by
  hand), on private copies as predict_curve already makes;
- a cost and a stopping rule;
- a time limit far past one call's 55 s. So it cannot be one tool call: it is a job that runs in the app, reports its
  progress, and is read back (a start, a status, a result), or it runs in the client as a loop of predict_curve calls.

The second needs nothing new from us but speed. It is a card of its own, and the first step is to measure how many
predict_curve calls a three-field search takes on one build.

## What the lead rules from item 2

- **The cheap ones, and their order.** My proposal:
  1. the units' words;
  2. arrays of numbers;
  3. the Fit end to end;
  4. the bake's state and the wait (with B's wiring);
  5. what a batch moved besides;
  6. the notes;
  7. dry run, changed, and the dyno's options.
- **The cards' owners**, for `overridden_by`, `get_derived`, the engine's start and stop, `apply_spec`,
  `fit_to_targets`, and provenance.
