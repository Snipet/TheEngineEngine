# The owner's report from a Claude Desktop session, 29 Nov: what it found, who has each item

The owner sent the lead a report written by a Claude agent (a cloud session linked to the owner's Mac) that built a
stock 2010 Honda Fit in the running app. The app's own tools never reached that agent, so it worked by screen control
alone: 20 minutes and about 45 round trips for what the tools do in five calls. The report is at the end of this
page as sent (the owner's name taken out). This page is the intake: what the lead checked in the code, the owner of
each item, and the order. Nothing here is ruled as a design; an owner proposes, the lead rules.

## What the lead read in the code (tip 3648490a; read, not run)

1. **The empty tool list (report 3.1).** `assistant/mcp/Main.cpp` answers `tools/list` with an empty list whenever the
   app is not reachable at that moment (the app closed, or Allow Claude Desktop off), and announces
   `notifications/tools/list_changed` once it connects. The app said "Connected", so `tee-mcp` had connected; the
   likeliest sequence is: listed empty first, connected later, announced, and the client did not list again. That is
   not proved without the Mac's `~/Library/Logs/Claude/mcp*.log`. Two more paths answer an empty list and never
   announce afterwards (`listedEmpty_` is not set): the 10 s limit on the app's answer (`tick()`), and the app closing
   the link while a list waits (`dropApp`).
   The app's tools exist and are a fixed table (`assistant/src/Tools.cpp:387` on): `get_status`, `describe_field`,
   `get_build`, `list_builds`, `set_fields`, `load_build`, `save_build_as`, `predict_curve`, `run_dyno`. So most of
   the report's P0 list is built; it did not arrive.
2. **Driving keys while typing (report 4.2).** `app/Main.cpp:508-512` gives every SDL event to
   `SdlInput::handle` before the host sees it, and `Controls::key` takes any bound key unless `typing_`
   (`shell/input/Controls.cpp:75`). `Controls::setTyping` has no caller but its test
   (`tests/shell/ControlsTest.cpp:314`). The default bindings (`shell/input/Keys.cpp`) are Return and keypad Enter
   (start), Space (handbrake), W, S, E, Q, N, J, X, Z, 1 to 6, the arrows, Page Up and Down, left Shift. So with a
   text field open, each of those keys still drives the car and never reaches the field as a key; the letters appear
   because text arrives as SDL's text event. Why a typed space is lost is not found yet.
3. **"Baking the cam 58 of 40" (report 5.6).** `ui/app/BakeStatus.cpp` shows the count it is given; the count over its
   total comes from whoever reports the progress.
4. **A double-click returns a value to its default (report 4.3):** by design in the kit (`ui/kit/gui/GuiItems.h:8`).
   The report's case is a double-click on the value box, meant as "select".
5. Not read: the load without a prompt (the tool path asks; whether GARAGE's own LOAD does is for its owner), the
   three power figures, the late axle picture, the scroll step, Tab's focus, the SETTINGS toggle.

## Who has what, in order

| # | Item (report section) | Owner | State (as of 10 Dec, 23:27 UTC) |
|---|---|---|---|
| 1 | The tool list is never empty: `tee-mcp` lists the tools itself whatever the app's state; a call with the app closed or Allow off says what the owner must do; the two silent paths closed (3.1, 6 last bullet) | card A | **in main** (a13b2c9a, extension 0.2.4) |
| 2 | The report's tool list beside ours: what exists, what is cheap (bake state and "settled" in `get_status`, a wait, units on `set_fields`, the notes, engine start and stop, the derived figures), what is a card of its own (`apply_spec`, `fit_to_targets`) (6) | card A | the table done; units, arrays and the Fit case **in main** (d408fc02); wait, notes and words as a patch (0.2.6, one unexplained failure being run down); `apply_spec` and `fit_to_targets`: P's method page started 10 Dec (`docs/plan/spec-to-build.md`) |
| 3 | No key drives the car while a text field has the keyboard; Return in Save As saves; a space types a space; Cmd/Ctrl+A, Home, End (4.2) | B (the app's loop, the controls) with U1 (the frame says when a field has the keyboard) | **in main** (a13b2c9a, d408fc02); "a text entry not shown holds no keys" on the branch (98251809) |
| 4 | Loading a build over unsaved changes asks first, in GARAGE as in the File menu (4.6) | B (the library) with U5 (GARAGE) | **in main** (a13b2c9a) |
| 5 | One figure for a build's power: which sweep the GARAGE card, the DYNO prediction and a run each show, each named; the card's peak under the redline explained or mended (5.1) | U4 (DYNO) with U5 (the card) and B (the library's curves) | no code yet: B's pages and `b-power-source.patch` (a revision owed on five required changes, 10 Dec), with U5's source-line patch to go into it; needs C's sources window (host + tools) first |
| 6 | The rev limits said together: the layout's redline, the trim, the own engine's redline, the tune's limiter (5.2) | U2 (ENGINE) with U4 (TUNE) | **in main** (0a62a51e: `revLimitOf`, ENGINE, TUNE and CAR quote one redline). Still to come: the governed diesels' redline before the cap (item 19 + (B), the next sim window) |
| 7 | The engine's size one way at a time (5.3) | U2, J2, U1 | **in main** (cf1a87eb) |
| 8 | The kit: a double-click on a value box edits it (the reset moves or stays elsewhere); the stored figure shown while editing; a unit typed after a value ("73 mm"); the wheel's step in a long page (4.3, 4.5, 5.4, 5.8) | J2 | **in main** (d408fc02) |
| 9 | Tab's focus after a value, the help that stays up, SETTINGS closing, the bake line's count over its total, a "settled" mark (4.4, 4.7, 5.6, 7.9) | U1 (the count's source with whoever reports it) | **in main** (d408fc02, 232204df); the "applying" phase **in main** (0a62a51e, BakeStatus.h); the count said phase by phase in C's host window (GO 10 Dec) |
| 10 | The axle picture and the bore x stroke line late after an edit (5.5) | U4 (CAR), U2 | U2's followups **in main** (the bore line's case, 0552913); the axle picture's own lateness not re-checked (R, 10 Dec) |
| 11 | Names for a screen reader and for screen control; a click taken while the window is not the key window (4.1, 7.4, 7.5) | FunkGui's desktop host: the lead plans it | U5's page, 10 Dec (`docs/plan/accessibility.md`): the named tree exists (FunkGui's A11yItem, 48 items a workspace), only the system's mirror is missing. Ruled: tools by name over the tree (card A, a proposal first); the click while not key ON (B, `docs/plan/accessibility/b-clickthrough.patch`); the help text's two holes (U5). **The mirror for a screen reader waits on the owner's choice**: AccessKit (a Rust toolchain in three CI systems) or Objective-C of our own for the Mac alone |
| 12 | A cam stage that opens one of two intake valves (5.7) | the next sim window's list | **closed for the Fit**, 10 Dec: the 2009 to 2013 1.5 L is high-output VTEC on both intake valves (N1, `docs/plan/one-valve-stage.md`, from Honda R&D Technical Review 20-1), so the two-stage cam is the right model. The one-valve stage (L13A, VTEC-E) is designed and not asked for |
| 13 | The build file's format in the manual (3.2) | P | done: `docs/manual/build-files.md` (ce8cf538) |
| 14 | `engine(start\|stop)` for Claude (6, P1). **The owner, 29 Nov: "Yes, allow Claude to start and stop the engine."** | card A (the tool) with B (the controls) | **in main** (ac35eb4 the tool, 20fc1ce B's press, 36e8eec the case; extension 0.2.5). DYNO's Start run / Stop will be pressable too (card A's 0.2.7, ruled 10 Dec; the lead says it to the owner in its next report) |

The report's appendix (the Fit's values) is a ready end-to-end case for item 1's owner: the same build made through
the tools, in a test that leaves the machine nowhere.

## The report, as sent

## TheEngineEngine × Claude Desktop: Integration Report

**Session:** 2026-11-29. A Claude agent (cloud session linked to the owner's Mac) built a stock 2010 Honda Fit 5MT / L15A7 in a running TheEngineEngine instance.
**Result:** Saved as `2010-Honda-Fit-5MT-L15A7`. Measured dyno: 101 lb-ft @ 3,506 rpm and 114 hp @ 6,854 rpm. Honda's published figures are 106 lb-ft @ 4,800 and 117 hp @ 6,600.
**How it was done:** Entirely by screen control (screenshots, clicks and keystrokes). The app's own MCP server gave the agent no tools to use.
**Cost:** About 20 minutes and about 45 tool round trips, roughly 15 of them screenshots or zooms just to read values. With a working MCP API this would be about 5 calls and well under a minute, apart from bake time.

---

### 1. Summary for the implementing agent

The most valuable fix is to **make the `TheEngineEngine` MCP server actually serve tools.** The desktop app reported it as `state: "no_tools"`, which means it started and connected but `tools/list` returned nothing. TheEngineEngine's own Settings page also said "Claude Desktop: Connected, 0 changes made" with **Allow** selected. So the plumbing exists but no tools come through it.

The sibling servers `TestingPlayground` and `TestingPlaygroundSynth` were `announced` and worked. Use them as the reference.

Everything in sections 3–5 explains why the GUI path was slow and fragile. Section 6 proposes a tool surface. Section 7 lists GUI fixes that would still help when an agent has to fall back to screen control.

---

### 2. What went well

| Area | Detail |
|---|---|
| **Garage templates** | The shipped "1.5 L economy four" build was a great starting point: same displacement, I4, NA, economy-car defaults. Load → modify → save is the right workflow. |
| **Field search** ("Find a field") | This was the single most useful UI feature. Typing `bore`, `rod`, `red`, `final` or `stage` jumped straight to fields in a panel of 50–115 fields. It even found a feature I didn't know existed: **Two-stage cams**, which let me model VTEC. |
| **"CHANGED n" filter** | Showed which fields the template had changed from defaults, which is a good audit of what a build actually customises. |
| **Tooltips** | They give the range and default, e.g. "Range -400 to 800 rpm, default 0 rpm". Exactly what an agent needs. |
| **Two-stage cams** | Separate B-stage intake and exhaust profiles plus a switch rpm and hysteresis. This modelled intake-only VTEC well. |
| **Dyno page** | Shows the predicted curve and the "before last edit" ghost, and keeps named runs overlaid. Running a real sweep and comparing it with the prediction was quick and clear. |
| **Live feedback** | The mini dyno on every page, the gearing chart on Car (speed per gear at the limiter) and the axle-load diagram all helped sanity-check edits right away. |
| **Commit with Tab** | Single-click selects a numeric field, you type, and Tab commits. This was reliable once I found it. |
| **Dropdowns** | They have clear option sets: gearbox Manual/Sequential/DCT/Auto/CVT, and valvetrain friction Flat tappet/Roller/Finger follower/None. |

---

### 3. Difficulties: MCP / integration layer

1. **`TheEngineEngine` MCP server: `no_tools`.**
   - `get_device_info → localMcpServers` showed `{"name":"TheEngineEngine","state":"no_tools"}`.
   - The app was running from a **dev path** (`isRunningFromDevPath: true`, bundle `com.snipet.theengineengine`).
   - The Settings page claims "Connected".
   - **Likely causes to check:**
     - Tools may be registered after `initialize` without sending `notifications/tools/list_changed`. A late registration is invisible to the client unless you announce it.
     - `tools/list` may be gated on the Allow toggle, the app state, or a loaded build, and return `[]` when that check fails at connect time.
     - The `capabilities.tools` declaration may be missing or wrong in the `initialize` response.
     - The dev build may use a different stdio entry point or config than the installed one.
   - **Agent-side note:** I did not call `RefreshMcpTools` to re-query the list. If the cause is late registration, a refresh might have surfaced the tools. Even so, the server should announce `list_changed` itself.
2. **No other programmatic path.** There was no connected folder and no documented build-file format, so I couldn't write a build file directly. The header showed `the simulator (sim/engine.fm)`, which suggests FMinus like TestingPlayground, but there was no API to reach it.

---

### 4. Difficulties: screen-control fallback

1. **Background clicks don't register.**
   - The background `app_click` / `app_batch` reported "delivered via raw input… unverified", but nothing changed on screen.
   - The accessibility tree is effectively empty: `1 elements total, 0 actionable`. The UI looks custom-rendered (GPU/canvas), and there are no AX roles or labels.
   - I had to request **full-screen control**, which takes the user's screen away and hides Terminal, Activity Monitor and Chrome for the duration.
2. **Global hotkeys fire while a text field has focus.** This was the worst problem.
   - **Return:**
     - It is bound to "start (hold: stop)". Pressing Return in the Save As field to save, as the field's own hint tells you to, **started the engine** (audio out through the user's Scarlett 8i6).
     - It's unclear whether it saved. One Return seems to have saved after a delay, which led to an accidental extra build ("…copy") when I clicked Duplicate.
     - Keypad Enter also didn't save.
   - **Space:** it is **swallowed** in text fields, including Save As, field search and Notes. "2010 Honda Fit 5MT (L15A7)" became "2010HondaFit5MT(L15A7)". Searching "exhaust b" became "exhaustb" (no matches).
     - Space is probably bound to something global (handbrake or shift?). That also means typing a space could trigger a vehicle action.
     - The **Notes field couldn't be edited usefully**, so the build still carries the economy-four template's description.
   - **Cmd+A** doesn't select all in text fields. Text was appended instead, and I had to clear fields with about 60 Backspaces.
3. **Double-click resets a value to its default.** I double-clicked to select a value and it silently reset Bore/stroke 0.89 → 1.00. That's a dangerous gesture to overload, because double-click means "select" everywhere else.
4. **Tab moves focus to the top-bar SETTINGS button.** After committing a value, a stuck Settings tooltip covered the field panel header for several steps.
5. **Panel scrolling is very slow.** 15 wheel ticks moved only about 3–4 rows, so a 115-field panel needs dozens of scrolls. Search made up for it, but only when I already knew a field's name.
6. **Loading a build discards unsaved changes with no prompt.** The user's previous session (a V8 with a custom-layout edit) was replaced without warning.
7. **Settings panel toggle.** Clicking SETTINGS didn't reliably close the right-hand Settings panel. It stayed open across Garage and Dyno.

---

### 5. Difficulties: model and data semantics

1. **Three different power numbers for the same build:**
   - Dyno *Predicted*: 104 lb-ft / 119 hp
   - Dyno *measured sweep*: 101 / 114 @ 6,854
   - Garage *card*: 101 / 108 hp @ **6,197**

   The card's power peak at 6,197 rpm, below redline, suggests it uses a different sweep ceiling or stale data. An agent tuning to published specs can't tell which number is authoritative. → Label each source, and expose the same canonical measurement everywhere.
2. **Several rev-limit concepts with unclear precedence:**
   - Engine → Redline trim
   - Custom engine → Redline (6,800)
   - Tune → Limiter speed (6,600, which the Car gearing chart kept showing until I changed it separately)

   → Show how they relate (redline vs fuel cut), or derive one from another.
3. **Duplicated geometry inputs.** Engine → Displacement plus Bore/stroke *ratio* coexist with Custom engine → Bore and Stroke in inches. It isn't stated which wins when Custom engine is on. → Mark overridden fields as inactive or derived.
4. **Display precision hides typed precision.** Gear ratio 3.308 displays as `3.31`, so I can't tell whether 3.308 was stored.
5. **Stale derived displays.** After changing mass and weight distribution, the axle diagram kept showing 69% front / 7.60 kN while the field said 62%. Similarly, the Bore × Stroke readout updated late.
6. **Bake latency and status text.**
   - Edits take about 25–50 s to "bake". During that time the dyno shows "on the old tables until baked".
   - Status strings like "Baking the cam 58 of 40" are confusing.
   - There's no explicit "settled" signal an agent can wait on, so I used fixed `wait` calls.
7. **VTEC detail.** The L15A7's low-speed mode barely opens one of the two intake valves. Two-stage cams apply one profile to all intake valves, so this can't be represented.
8. **Units.** The UI is in imperial (in, lb, lb·ft²), but most published engine specs are metric. I hand-converted bore, stroke and rod length from mm to in. → Accept a unit suffix in fields (`73mm`), or take any unit through the API.

---

### 6. Proposed MCP tool surface (priority order)

Design goals:
- Batch operations, and atomic edits that each count as a single undo step.
- SI units accepted (or units given explicitly), independent of display units.
- Every response returns what actually took effect, including clamping and derived side effects.

#### P0: unblock basic work
| Tool | Purpose |
|---|---|
| `get_state()` | Current build name, dirty flag, engine running?, bake status `{baking, progress, settled}`, display units. |
| `list_builds(filter?)` / `load_build(id, discard_unsaved=false)` / `save_build(name?, notes?)` / `duplicate_build(name)` / `delete_build(id)` | Garage operations. `load_build` must refuse when the current build has unsaved changes unless `discard_unsaved=true`. `save_build` must allow spaces in names and notes. |
| `list_fields(page?, query?, changed_only?)` | For each field: `{id, label, page, section, value, unit, si_value, min, max, default, options[], changed, description, overridden_by?}`. This is the schema the agent needs; it could also be an MCP **resource**. |
| `set_fields([{id, value, unit?}], dry_run=false)` | Batch edit. Returns `[{id, requested, applied, clamped, warnings}]` plus `derived_changes` (e.g. displacement recomputed from bore and stroke). Counts as one undo step. |
| `wait_until_settled(timeout_s)` | Blocks until baking finishes. Replaces guessing with sleep calls. |

#### P1: verification
| Tool | Purpose |
|---|---|
| `get_predicted_curve()` | Returns `[{rpm, torque, power, knock_limited}]` plus the peaks. |
| `run_dyno({mode: engine\|chassis, from_rpm, to_rpm, rate, pedal, warm: true})` | Runs a sweep and returns the curve. The `warm` option matters: my run was cold (coolant ~98 °F). |
| `get_derived()` | Gearing table (speed per gear at the limiter), top speed, axle loads, CdA, ram-tuning rpm, and the effective limiter. |
| `engine(start\|stop)` | Explicit control, so nothing starts by accident. |

#### P2: higher-level convenience
- **`apply_spec(spec)`.** Takes a structured real-world spec and maps it onto fields, returning anything it couldn't map. Example:
  ```json
  {"layout":"I4","bore_mm":73,"stroke_mm":89.4,"rod_mm":149,"cr":10.4,
   "redline_rpm":6800,"valvetrain":"SOHC roller","vtec":{"side":"intake","switch_rpm":4400},
   "gearbox":{"type":"manual","ratios":[3.308,1.870,1.303,0.949,0.727],"reverse":3.308,"final":4.62},
   "tire":"175/65R15","mass_lb":2489,"front_weight_pct":62,"wheelbase_in":98.4,"fuel":"87"}
  ```
  It should parse tyre strings into rolling radius. I computed 11.75 in by hand.
- **`fit_to_targets({peak_torque, peak_torque_rpm, peak_power, peak_power_rpm}, free_fields[])`.** The app already has the simulator in the loop. I did three manual iterations over runner length, cam B lift and switch rpm; the app could do this search internally.
- **Field provenance.** Store a `source` / `confidence` per field, e.g. `"honda spec"` or `"estimate"`. Every build I make mixes published values with guesses, and the notes field is the only place to record which is which.
- Respect the existing **Claude Desktop Allow/Deny** toggle and increment the "n changes made" counter per tool call. If Deny is selected, return a clear error rather than an empty tool list.

---

### 7. GUI fixes that would still help (for screen-control fallback and for humans)

1. **Never handle global hotkeys while a text input has focus.** This covers Return, Space and W/S/Shift. Make Return in Save As actually save, and allow spaces in names and notes.
2. Standard text editing: **Cmd+A**, Cmd+V, Home/End.
3. **Move reset-to-default off double-click.** Use a ⟲ button or Alt-click instead, and show an undo toast.
4. Add **accessibility labels** (NSAccessibility roles and titles) on nav buttons, fields, dropdowns and dyno readouts. That makes background control and element targeting possible, and helps screen-reader users.
5. **Accept synthesized input when the window isn't key** (background clicks), or at least don't drop it silently.
6. **Prompt before discarding unsaved changes** when loading a build.
7. Faster panel scroll, plus keyboard jump between sections.
8. Show stored precision (e.g. 3.308), or show the full value on focus.
9. A visible "Settled ✓" indicator after baking, with saner progress text.

---

### 8. What I'd prioritise

1. Fix `no_tools`: check the `initialize` capabilities, send `tools/list_changed` after late registration, and check Allow gating. Then ship the P0 tools.
2. Stop text fields from triggering global hotkeys (Return, Space).
3. `wait_until_settled`, plus an authoritative dyno result shared between the card, the prediction and the run.
4. Accessibility labels.
5. `apply_spec` / `fit_to_targets` for one-shot "build me car X" requests.

### Appendix: final build values (for regression testing)

| Area | Values |
|---|---|
| Engine | I4; bore 2.874 in (73 mm), stroke 3.520 in (89.4 mm), rod 5.866 in (149 mm); CR 10.4; redline 6,800; limiter 7,000 (fuel cut); valvetrain friction Roller |
| Two-stage cams | On. Intake B: 252° seat / 214° @1 mm / 0.365 in lift / 110° centreline. Exhaust B = Exhaust A: 234 / 196 / 0.307 / 112. Switch at 4,400 rpm, hysteresis 300 |
| Air | Runner length 14.0 in (from 14.961) |
| Tune | 87 octane; pops 0% |
| Car | Mass 2,489 lb; 62% front; wheelbase 98.4 in; track 58.7 in; CdA 7,600 cm²; rolling radius 11.75 in; FWD |
| Gearbox | Manual, 5 forward gears: 3.308 / 1.870 / 1.303 / 0.949 / 0.727; reverse 3.308; final drive 4.62 |
| Leftover | `2010-Honda-Fit-5MT-L15A7 copy` (unmodified template duplicate, safe to delete) |
