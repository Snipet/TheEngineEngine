# U2: the ENGINE sidebar, redesigned (design for the lead's ruling)

Written 2026-11-29 16:08 UTC (date -u), on claude/awesome-gates-ntdb58 at 55619e2b. Docs only: no code moves until the
lead rules. Pictures: `out/ui/u2-engine-sidebar/` (not committed: 01-rules.md section 2 keeps pictures out of git),
made by a scratch case through the real frame and Spec (tests/ui/build, the frame at 1100 x 700, density 2), tree
`build-dev` (preset dev, RelWithDebInfo, TEE_BUILD_APP OFF, libsecret not found, libcurl not found
(TEE_ASSISTANT_CURL ON but no library)).

## The owner's ask

"The Engine vs Custom Engine modes are confusing for new users, and the duplicate parameters for engine size
(Displacement vs bore/stroke, num cylinders, etc) is confusing. There should be better controls for this, and there
should be a way to see the engine displacement size."

## 1. What the simulator does (read from sim/, not from the labels)

| what | where | what it means for the sidebar |
| --- | --- | --- |
| `engine.custom` off: none of card D's fields is read | spec/engine.fm header; engine.fm `customUse` | in preset mode, Cylinders, Rotors, banks, pins, Bore, Stroke, Rod, the masses, Flywheel inertia, Redline, the balance shafts and the rotary ports are dead rows |
| custom on: the layout is the cylinders' fields, but the **layout dial is still read** | engine.fm `configure`: `lay.load(set.layout)` then `customLayout()` | the dial gives a custom engine its idle, its redline base, its inertia base and its exhaust headers' split (`keepSplit`, `tableTopo`); only its cylinders, firing and ports are replaced |
| a custom geometry that cannot run is refused: the dial's table runs | `customLayout`, X-001 | already shown (the refused-layout warning, 24 Nov) |
| custom size: `bore` and `stroke` when **both** are above 0, else the dials | engine.fm 407-413 | a custom build has two sizing states; shipped builds use both (the 31 archetypes set bore and stroke; `engines/ref-*`, `combo/pack/*` leave them 0) |
| size from the dials: each cylinder `displacement / n`, clamped to 30 cc..5 L | engine.fm 409-410 | the figure shown must apply the same clamp |
| bore from the dials: `cbrt(4/pi x swept x bs)`, stroke `bore / bs`, `bs` the Bore / stroke dial clamped 0.5..2 | `boreStroke()`, `bsOf()` | as EngineModel's `cylinderOf` does today |
| a custom bore / stroke ratio is clamped 0.3..3 (the dial's 0.5..2) | `bsOf()` | a custom engine past 0.5..2 cannot be said by the dials: section 4 |
| rotary: no bore, no stroke; each chamber `displacement / 2` whatever the rotors; `vTotal` = 2 chambers | engine.fm 410, 414 | the Bore / stroke dial and Bore, Stroke are dead for a rotary |
| rotary BMEP volume: 2 chambers a rotor (a face fires once in three turns: a rotor's three faces do two cylinders' work) | core/work.fm `vBmep` | the "counted as a four-stroke" figure: section 5 |
| two-stroke: `cycle` 1 counts only custom with no rotors; its cylinders are `tsCylinders`, its firing `tsFiring`; the custom cylinders, banks and pins are not read; its cylinder is `bore`, `stroke` ("must be set") | engine.fm 520-522, 538-546; spec/engine.fm card T's header | the two-stroke has its own cylinder rows and needs bore and stroke |
| custom redline: `redlineSpeed`, or 0: what keeps the pistons under 25 m/s (a diesel's 13.5); the preset's: its table's `redRpm` | `boreStroke()` 786-793; core/layouts.fm `rl[k]` | switching preset to custom with redlineSpeed 0 changes the redline: section 4 writes the table's |
| friction by part: custom on, or fuel.model 1 | engine.fm `physicalFriction()` | the friction rows are live in a preset build with fuel.model 1 too |
| the moving masses, flywheel inertia: custom only | engine.fm 708, core/inertia.fm | custom-only rows |

Two oddities of the model, for D2 (the lead's call; the design shows what the model does either way):

- A custom rotary's chamber is `displacement / 2` whatever the rotors: `engines/rotary-3.json` and `rotary-4.json`
  leave Displacement at its 5.76 L default, so each chamber is 2.88 L and the three-rotor's chambers total 8.6 L.
- A two-stroke with bore and stroke 0 is sized from the dials over the **custom** Cylinders (`lay.n` before
  `two.configure`), not over `tsCylinders`.

## 2. Today, in pictures (`out/ui/u2-engine-sidebar/before.*.png`)

- `before.preset.none.1` (boost/turbo-four.json, custom off, nothing selected): 7 tabs (ENGINE 1, ENGINE 2, VOICES,
  BANK, CRANK PIN, FIRES ON REVOLUTION, PLACE ALONG THE CRANK), 115 fields: Layout, Displacement, Bore / stroke ... and
  every one of card D's dead rows under "Custom engine".
- `before.custom.none.1`, `.2` (archetypes/turbo-four-20-gdi.json, custom on): the same 115 rows; Displacement and
  Bore / stroke shown live though the engine sizes itself by Bore and Stroke; ENGINE 2 opens on the two-stroke's
  crankcase, which a four-stroke never reads.
- `before.*.engine_layout.1` (the block clicked): LAYOUT (Layout, Custom engine, Cycle side by side), CUSTOM LAYOUT,
  the note "THE PRESETS ARE THE LAYOUT MENU; CUSTOM PLACES EACH CYLINDER", in amber. Flipping the switch writes
  `custom` alone: a preset Inline 4 becomes a custom engine of the Spec's default 8 cylinders, all pins 0, which is
  refused (X-001) and runs the dial's table under a warning.
- `before.*.engine_bore.1` (the section clicked): CYLINDER lists Displacement, Bore / stroke, Bore, Stroke, Rod,
  Compression together in either mode.
- `before.preset.engine_cylinder_1_.1` (a cylinder clicked, preset): its bank, pin and revolution rows, none of them
  read.
- `before.rotary.*` (archetypes/rotary-twin-13.json): Layout "Rotary", Custom on, Cylinders 2 and Rotors 2 both.
- `before.twostroke.*` (engines/two-stroke-road-twin.json): Layout "Twin 270" (still read for the exhaust split and
  idle), Custom on, Cycle Two-stroke, TWO-STROKE's Cylinders beside CUSTOM LAYOUT's.

No row anywhere says what the displacement is; the stage's DERIVED tab has a figure (`derive()`), which is wrong for a
rotary (none), for a two-stroke (it uses the layout's count), and in a preset build that carries a stale bore and
stroke (`cylinderOf` takes them whatever `custom` says).

## 3. The new sidebar

One page of the workspace's own (`inspectorPage()` with nothing selected, as it already is for a selection), its
sections as Rows headings (collapsible, searchable, as today), every row in it one the engine reads in this state.
What the engine does not read is not shown; one line under the heading says what is hidden and why. What is not an
input is shown as a result: a read-only line, never a second control.

### 3.1 The engine's kind, first, in every state

```
THE ENGINE
  [ FROM THE LAYOUT LIST ]  [ MY OWN ENGINE ]          two buttons, the one in force lit
  From the layout list: one of 17 tested layouts,      (a note, the lit one's words)
  sized by its displacement.
```

- FROM THE LAYOUT LIST lit (custom 0): "One of the 17 layouts the reference has, each with its firing order, headers
  and redline. You set its size; the rest is the layout's."
- MY OWN ENGINE lit (custom 1): "Your own cylinders, banks and crank. The layout below is what it is based on: its
  headers, idle and flywheel."
- Pressing the other button is an action (one edit, one undo step): section 4. Under the buttons, while not lit, one
  line says what pressing it will do ("Starts from this Inline 4: 4 cylinders, 82.5 x 92.8 mm, its firing and
  redline. Friction is then worked out part by part.").

### 3.2 Preset (custom off)

```
LAYOUT
  Layout              [Inline 4 v]                      engine.layout
SIZE
  Displacement        [2.00 L]                          engine.displacement   (the input)
  Bore / stroke       [1.00]                            engine.boreStroke     (hidden for the Rotary)
  = 1.98 L  .  1984 cc  .  496 cc a cylinder            result
  = bore 86.0 x stroke 86.0 mm, rod 141.9 mm            result
CYLINDER
  Compression         [10.0]                            engine.compression
RUNNING
  Flywheel, Idle trim, Redline trim, Rough, Bench load  as today
  (fuel.model 1: FRICTION BY PART, its rows, and the line "read because the burn is the physical one")
  Wall heat, Alternator, Air conditioner                (where read: section 1)
hidden, one line: "Cylinders, banks, bore and stroke, masses and friction by part are your own engine's: press MY OWN
ENGINE to set them."
```

### 3.3 Custom, sized by bore and stroke (bore > 0 and stroke > 0; 31 shipped archetypes)

```
BASED ON
  Layout              [Inline 4 v]                      engine.layout (help: its headers, idle and flywheel;
                                                        your cylinders replace its own)
CYLINDERS
  Cylinders           [4]                               engine.cylinders
  Cycle               [Four-stroke v]                   engine.cycle (pistons only)
  Rotors              [0]                               engine.rotors (help: above 0 a rotary)
  Cylinders one by one  OPEN                            the per-cylinder table (banks, pins, revolution, place);
                                                        clicking a cylinder on the block opens its own page, as today
  Bank angles         (two banks or more)               engine.bankAngle[b] for the banks in use
SIZE
  Bore                [82.5 mm]                         engine.bore   (the input)
  Stroke              [92.8 mm]                         engine.stroke (the input)
  Rod length          [144.0 mm]                        engine.rodLength (0: 3.3 crank radii, said)
  = 1.98 L  .  1984 cc  .  496 cc a cylinder            result
  [ SIZE BY DISPLACEMENT INSTEAD ]                      action: section 4
CYLINDER
  Compression
MOVING PARTS, FLYWHEEL, REDLINE, BALANCE, FRICTION BY PART, ACCESSORIES, WALL HEAT
  as today's rows, all read in this state
```

Displacement and Bore / stroke are not shown: the line under SIZE says "The displacement is worked out from the bore,
stroke and cylinders."

### 3.4 Custom, sized by the dials (bore or stroke 0: `engines/ref-*`, `combo/pack/*`)

As 3.3 with SIZE as:

```
  Displacement        [6.21 L]                          engine.displacement (the input)
  Bore / stroke       [0.88]                            engine.boreStroke
  = 6.21 L  .  6210 cc  .  776 cc a cylinder            result
  = bore 95.5 x stroke 108.5 mm                         result
  [ SET BORE AND STROKE INSTEAD ]                       action: section 4
```

Bore and Stroke are not shown: "Bore and stroke are 0 in this build: the dials size each cylinder."

### 3.5 A rotary (custom, rotors > 0, or the Rotary preset)

No bore, stroke, rod or Bore / stroke anywhere. Custom: Rotors is the count (Cylinders is not shown: layout.fm's
`derive` does not read it for a rotary); the rotors one by one (each one's pin and place: `pin[r]`, `place[r]`, and
`bankAngle[0]`, the only fields layout.fm reads for a rotary) behind OPEN; SIZE is Displacement alone with the result
"= 1.31 L (2 rotors x 654 cc a chamber), counted as a four-stroke 2.62 L"; ROTARY PORTS (custom only) as today. Cycle
is not shown (a rotary stays four-stroke).

### 3.6 A two-stroke (custom, cycle 1, no rotors)

CYLINDERS shows the two-stroke's own: Cylinders (`tsCylinders`), Firing (`tsFiring`); the custom Cylinders, banks
and pins are not shown ("A two-stroke's cylinders stand in a row: these two say how many and how they fire.").
SIZE is Bore and Stroke (with an amber line while either is 0: "A two-stroke needs its bore and stroke set");
the result "= 247 cc . 124 cc a cylinder". The two-stroke's sections (ports, power valve, crankcase, scavenging, burn,
expansion chamber, silencer) follow, read in this state only.

### 3.7 A selection (unchanged in kind)

The block, a cylinder, the section keep their pages, each made by the same rule: only what is read, results as
results. A cylinder clicked in a preset build: its page says "In a layout from the list the cylinders are the
layout's: press MY OWN ENGINE to place them one by one" and shows no dead rows.

## 4. Switching, and the size actions: what each writes, keeps, drops

Each is one edit (one undo step, one entry in the journal), written only when the person presses it. Nothing is
written on load or on opening the sidebar.

**FROM THE LAYOUT LIST -> MY OWN ENGINE** (the layout dial's preset P; EngineModel's `presetLayout` mirrors
core/layouts.fm):

| writes | value | so that |
| --- | --- | --- |
| `custom` | 1 | |
| `rotors` | 2 for the Rotary, else 0 | |
| `cylinders` | P's n (a rotary: 2) | the Spec's default 8 never appears |
| `bankAngle[b]`, `bank[i]`, `pin[i]`, `fireRev[i]` | P's, as `presetLayout` gives them: pin = bank angle - fire, the second revolution where fire >= 360 | the custom derivation (layout.fm) gives P's firing order and intervals (case C3) |
| `place[i]` | left 0 | equal places are placed by rank, as P's |
| `bore`, `stroke` | the dials' (`cylinderOf`'s, with the 30 cc..5 L clamp) | the same cylinder, the same displacement |
| `redlineSpeed` | P's table redline `rl[k]` (a diesel: min(0.6 rl, 405 / stroke)) | the redline does not move to the 25 m/s rule |
| `rodLength`, masses, `flywheelInertia` | left 0 | 0 means the reference's: the same rod; the crank's inertia from the masses (below) |

What cannot match, said under the button in these words: "Your own engine's friction is worked out part by part
(bearings, rings, valvetrain), not from the layout's one curve, and its pistons' and rods' weight now shakes and
loads the crank. Expect a few percent off the torque." (The same as fuel.model 1 already does for friction.)

**MY OWN ENGINE -> FROM THE LAYOUT LIST**: writes `custom` 0; `displacement` = the custom total (clamped 0.05..30 L);
`boreStroke` = bore / stroke clamped to 0.5..2. Keeps every custom field in the build (they are not read, and come
back if the person presses MY OWN ENGINE with no layout change: the action then writes only `custom` 1 when the
custom fields already describe an engine, i.e. cylinders above 0 and the geometry not refused). Says first, under the
button: "The engine becomes the Inline 4 from the list: your 6 cylinders, their banks and crank, the rod, the
weights, the redline and the friction by part are kept in the build but not used. Its size stays 3.00 L (750 cc a
cylinder instead of 500)." A two-stroke or a rotary of more than two rotors adds "It stops being a two-stroke" /
"The list's rotary has two rotors".

**SIZE BY DISPLACEMENT INSTEAD** (custom, by bore and stroke): writes `bore` 0, `stroke` 0, `displacement` = the
total, `boreStroke` = bore / stroke (refused, with the reason, when it is outside 0.5..2, the dial's range).
**SET BORE AND STROKE INSTEAD** (custom, by the dials): writes `bore`, `stroke` = the dials' (the same engine).

## 5. The displacement, in sight

Shown in the sidebar (SIZE's result, sections 3.2 to 3.6) and on the stage: the block's title line becomes
"Inline 4, 4 cylinders . 1.98 L (1984 cc)" and DERIVED's Displacement row takes the same figure (today's `derive()` is
replaced by one function, below, so the three cannot disagree).

| engine | figure | from |
| --- | --- | --- |
| preset, piston | n x clamp(displacement / n, 30 cc, 5 L) | engine.fm 409-414 |
| custom, bore and stroke set | n x clamp(pi/4 bore^2 stroke, 30 cc, 5 L), n = `cylinders` | 411-414 |
| custom, dials | n x clamp(displacement / n, ...), n = `cylinders` | 409-414 |
| rotary (preset or custom) | headline: rotors x chamber, chamber = clamp(displacement / 2, ...); also "counted as a four-stroke" 2 x rotors x chamber | 410, 414; core/work.fm `vBmep` |
| two-stroke | tsCylinders x pi/4 bore^2 stroke (bore, stroke 0: the dials over the custom Cylinders, as the model does) | 538-546; core/twostroke `vd` |

The rotary's headline is the makers' way (13B: 2 x 654 cc = 1.3 L); the model's own volume (`vTotal`) is 2 chambers
whatever the rotors, equal to it only for two rotors. **The lead to rule** whether the headline is the makers' figure
(my proposal) or `vTotal`.

Units: litres and cc always (the owner's "engine displacement size"); cubic inches as well when the person's volume
unit is `ci` (Units already has L, cc, ci): "5.73 L . 5733 cc . 350 ci".

## 6. What I need from others

| need | exists? | whose |
| --- | --- | --- |
| a result row on a page: a label and a value, read-only, neutral ink (Rows draws every note in amber today: `before.custom.engine_layout.1`) | no: Outline has heading, field, table, note | J2 (Outline, Rows, the .gui `label`/a new element) |
| an action row: a button on a page that calls the workspace (`action "toCustom" "MY OWN ENGINE"` -> `Workspace::inspectorAction(id)`), lit when told | no | J2 (the element, Rows) and U1 (the frame calls the workspace) |
| ui.build.frame's "every field on some page" to count a field the workspace says is not read in this build (card D's in a preset build): e.g. `Workspace::notRead()` beside `sectionOmits` | no (sectionOmits only thins generated pages) | U1 (the frame) and J2 (BuildTests) |
| the model's displacement in telemetry (`tel.engine.displacement` = vTotal, `tel.engine.swept` = a cylinder's or chamber's) for case C2 | no; until then 4 pi torque / BMEP from a run (`tel.engine.bmep` is defined so) | D2, in a sim window, the lead's call |
| the two oddities of section 1 | | D2, the lead's call |
| rulings: the rotary's headline; whether MY OWN ENGINE writes `redlineSpeed` (my proposal: yes) | | the lead |

Without the first two the design still stands on what exists: results as amber notes, and the two actions as the
stage's own buttons over the block (the workspace's widgets), with the sidebar's line pointing at them. I would ask
rather than do that.

## 7. The cases (tests), each with the one-line edit it fails under

| case | what it checks | fails under |
| --- | --- | --- |
| C1 `ui.engine.sidebar.rows` | for each state (preset, custom by bore and stroke, custom by dials, rotary preset, custom rotary, two-stroke, preset with fuel.model 1) the page's fields are exactly the set the model reads (a table in the test, from section 1) | adding `engine.bore` to the preset page's SIZE |
| C2 `ui.build.engine.displacement` | the shown total against the model's own on shipped builds: first.json (custom, bore and stroke), boost/turbo-four.json (preset), engines/ref-12-v8-cross.json (custom, dials), archetypes/rotary-twin-13.json, engines/rotary-3.json, engines/two-stroke-road-twin.json; within 0.5 % | dropping the 30 cc..5 L clamp, or using the layout's count for a two-stroke |
| C3 `ui.engine.sidebar.tocustom` | for all 17 presets: MY OWN ENGINE keeps the cylinder count, the firing order and intervals (layoutOf before and after) and the displacement (C2's function), in one undo step; undo restores every field | writing `pin[i]` = fire instead of bank angle - fire |
| C4 `ui.engine.sidebar.topreset` | back to the list keeps the displacement, keeps every custom field's value, says what is dropped | writing `bore` 0 on the way back |
| C5 `ui.build.engine.sidebar.untouched` | every shipped build (content/builds/**, 308): open ENGINE, every state's page, select the block, a cylinder, the section, close: every field equal to the file's (Build::diff empty) | a page that sets `cylinders` when shown |
| C6 `ui.engine.sidebar.text` | each state's page at the frame's two sizes, both densities: no glyph out of place, no note over 46 characters (the kit's rule) | a result line longer than the inspector |

Pictures for the owner (before and after, density 2, the same states as section 2): `out/ui/u2-engine-sidebar/`,
after.* once the code is in.

## 8. Rulings (the lead, 2026-11-29 16:10) and progress

Rulings: a rotary's headline is the makers' figure, rotors x chamber, then "counted as a four-stroke"; MY OWN ENGINE
writes `redlineSpeed`; the oddities are X-079 and X-080, for D2's next window; J2 builds the result row and the action
row, U1 the frame's call into the workspace and the every-field check; search answers a hidden row with its reason.

Done (not pushed: code goes on the lead's word), on the tree `build-dev` (preset dev, RelWithDebInfo, TEE_BUILD_APP
OFF, libsecret and libcurl not found):

- **The one size function**: `engine::sizeOf(doc)` in ui/views/engine/EngineModel.h (with `cylinderOf` now taken from
  it): the kind, the count, a cylinder's or a chamber's swept volume, the headline total, a rotary's four-stroke volume,
  the bore and stroke, all as engine.fm works them (the 30 cc..5 L hold, the ratio's two ranges, the rod's 2.2..6 crank
  radii, a refused custom geometry running the dial's table's count, X-079 and X-080 as they are).
- **Fault found and fixed: DERIVED's displacement** (and the bore and stroke the section drew) disagreed with the model
  on three shipped builds: archetypes/rotary-twin-13.json and engines/rotary-3.json showed no displacement at all (now
  1.31 L, 2 x 654 cc, and 8.64 L, 3 x 2.88 L by X-079), and combo/findings/x007-heavy-piston.json showed 1.34 L where
  the model runs 0.1675 L (its custom geometry is refused, so the model runs the dial's Single with the custom bore and
  stroke). The other two kinds in section 2 (a two-stroke sized by the dials, a preset carrying a stale bore and stroke)
  are in no shipped build; they are a person's edit away, and sizeOf has them right.
- **The stage**: the block's title line carries the displacement ("V8, 8 cylinders . 5.73 L (5733 cc)"), shorter
  where it would reach FIRING; DERIVED's DISPLACEMENT and SWEPT A CYLINDER (A CHAMBER for a rotary) are sizeOf's.
- **The page's logic and the actions**: ui/views/engine/EngineSidebar.h. `liveFields(doc)` (the rows of each state),
  `hiddenReason(doc, path)` (the line a search for a hidden row answers), and the four actions with their words:
  `toCustom` / `toCustomWords`, `toPreset` / `toPresetWords`, `sizeByDisplacement`, `sizeByBoreStroke`. **Card A**:
  these are the functions the assistant's set_fields can call or mirror, so that a switch made there meets the same
  engine (the lead's point 10).
- Two choices made in the code, against section 4's text, both accepted by the lead (16:31): MY OWN ENGINE always
  starts from the dial's layout, not from custom fields a person left in the build; and it writes `cycle` 0, since a
  cycle of 1 a preset build carries is not read, and the engine must stay the four-stroke it was. The lead's condition:
  when the build holds an own engine the press would replace, the line under the button says so in figures before the
  press ("Your earlier own engine, 6 cylinders, 87.0 x 91.0 mm, will be replaced by this Inline 4's (Undo brings it
  back)"), and says when the build held a two-stroke. Case ui.build.engine.replaced (forced: the line left out:
  "words.find(six)" fails on the straight six made an Inline 4).
- **Cases** (tests/ui/build/EngineSidebarTests.cpp), each failing under its edit, each forced once and seen to fail:
  - C1 ui.build.engine.rows: forced `add("engine.bore")` on a preset's page: "boost/turbo-four.json: engine.bore should
    not be shown".
  - C2 ui.build.engine.displacement (ten shipped builds and two edited states, against the running model's vTotal,
    chamber, work.vBmep, two.vd): forced no 30 cc..5 L hold: "boost/turbo-four.json: 0.030000 against 0.005000"; forced
    a two-stroke by the layout's count: "engines/two-stroke-road-twin.json: 0.000124 against 0.000247"; and, before the
    fix, x007 "0.001340 against 0.000167" (the refusal).
  - C3 ui.build.engine.tocustom (all 17 layouts: cylinders, firing order and intervals, displacement, the model's
    vTotal, cylinders and redline, the model not refusing it, one undo step): failed before the fix on the V8 flat-plane
    and the V12 ("1-5-3-7-4-8-2-6 became 1-8-2-6-4-5-3-7": a firing revolution taken from the firing angle alone, where
    the pins are laid from cylinder 1's bank).
  - C4 ui.build.engine.topreset: forced `bore` 0 on the way back: "first.json: engine.bore written".
  - C5 ui.build.engine.untouched (306 shipped builds): forced the LAYOUT page writing `cylinders`:
    "air-cooled-flat-six-36.json: engine.cylinders: 6 to 8", "the build's file would change".
  - C6 (the page's text) waits for the page itself (J2's rows, U1's call).
- **Budget**: the cases cost about 5 s of `ui.build` (C5, 306 builds, about 3 of them); `ui.build` measured 29.4 s
  here against the 30 s a default test may take. The lead's ruling: split; the cases go to a ctest of their own
  (J2's CMake). D2's `tel.engine.displacement` and `swept`: withdrawn for the tests (C2 reads the model's own); X-079 and
  X-080 stand.

Waiting on: J2's result row and action row, U1's frame call and every-field check; then the page itself, the
search's reasons, C6, and the after pictures (first.json among them).
