# ENGINE: one choice for the layout and the cylinder count, a proposal (IE-3, 31 Dec 2026, 10:10 UTC)

*For the owner's report of 31 Dec. What the page does today is [iec-engine-layout.md](iec-engine-layout.md)'s. The drawings are on a private page, its link with the lead. Nothing is built: it waits for the owner's three answers.*

## The three questions

1. **Which form?** (1) Rows at the page's top: the shape (inline, V, flat, W, rotary), then only the counts that shape has, then a third row where there is a real difference (a V8's crank, a V6's angle, a twin's). (2) Every engine as a small picture, over the page. (3) On the drawing: the shape above the block, plus and minus at its end. **My pick: (1).** (3) can call the same choice later.
2. **The size on a new count?** Keep each cylinder (the 3.5 L V6 made a V8 is 4.61 L) or keep the litres (85.4 x 75.4 mm for 94 x 83). **My pick: each cylinder:** the bore, stroke, valves and cams stay right.
3. **Counts we have no crank for** (a V5, a V7)? Not shown, or shown and refused with the reason. **My pick, and the lead's lean: not shown.** They stay possible by hand.

## What would hold in any form (my recommendation)

- One press writes the cylinders, banks, pins, turns, places **and** the list's dial, one step of undo. The count has no row of its own beside it.
- FROM THE LAYOUT LIST / MY OWN ENGINE goes. A listed build stays as it is until another layout is picked.
- The count, angles, pins and turns by hand stay, folded; the choice then says "By hand, from a V6". A crank set there that cannot run: the choice names the engine that runs, so no row says 8 over a six. A build that matches no choice says so too, and opening one changes nothing.
- The line under the name says the engine's own layout, not the list's.

## Measured (Linux, the branch at 49bb4c52)

- **The counts we have a crank for:** 31 choices, each taken from a build already in `content/builds/engines`: inline 1, 2 (360, 270, 180), 3, 4 (and crossplane), 5, 6, 8; V 2 (45, 60, 90), 4 (even, uneven), 6 (60, 90, narrow), 8 (crossplane, flat-plane), 10, 12, 16; flat 2, 4, 6; W 12, 16; rotary 2, 3, 4. No crank is invented. The list has 17 of them.
- **They run:** the 28 piston ones written into `v6-35-na`, each cylinder kept and the litres kept: 56 of 56 start, idle at 4 s (669 to 885 rpm), take full throttle and none has `layoutRefused`. (My check of 3000 rpm in two seconds failed on the single alone, both ways: 2857 and 2630.) So no line of the simulator.
- **Builds that open:** of the 120 files outside `combo/` with a layout of their own (parts counted beside their engines), 114 are one of the 31 exactly, by bank angles and firing. The six: `bike-v4-bigbang`, `ref-14-v10-72`, `triple-tplane`, `two-stroke-triple`, `v4-65`, `v6-90-common`.

# The four things not looked at: predictions, then measures (the lead's ask of 31 Dec, 10:10)

## Predictions, written before any run (10:12 UTC; from reading `sim/engine.fm`'s `customLayout`, `layoutDue`, `sim/exhaust/`)

1. **Headers and pipes.**
   - A build that states no wiring of its own (`primaryTo`, `collectorTo`) follows the count by itself: `customLayout` groups the ports by each cylinder's bank, two banks two pipes, one bank one collector or two that fire evenly. So a V6 made a V8 gets four into each of its two collectors. A build that states them keeps them for the cylinders that had them, and the new ones take the layout's.
   - Picked on a running engine: the layout is remade once, under the fade, some 0.15 to 0.5 s after the press. It does not stall for any of the 28; no tick or thump above the listening case's bounds (3 and 1.7) against the louder of the two idles.
2. **Maps.** Each pick is a new key, so both baked tables are stale. The engine plays on at once (unbaked or on the old tables); the bake takes minutes, more for more cylinders. An undo takes the old tables back from the cache at once.
3. **Rotary and two-strokes.** Piston to rotary runs if the size is written for it (its chambers), and back needs a bore and a stroke, which a rotary build does not state: so the choice must write them. Two-strokes take 1 to 4 cylinders by another field: the choice does not reach them.
4. **Sound.** None of the 28 silent, none clipped, at idle or floored. With each cylinder kept the level rises with the count: some 10 to 15 dB from the single to the sixteen at idle.

## Measured (31 Dec, 10:35 UTC; Linux, four cores, the branch at 49bb4c52)

**The answer: it can be built without a line of `sim/`.** Four of the predictions' parts were wrong; each is marked.

### 1. Headers and pipes

- **A new count joins up by itself** on a build that states no wiring: the V6 made a V8 has four headers into each of its two collectors, the pipes, the H and the mufflers as they were (seen on EXHAUST).
- **MISSED BY MY PREDICTION: two things a build can state come out wrong,** and the choice must hand them back to the layout in the same press (tried, both cured):
  - `primaryTo`, `collectorTo` (one shipped build, `straight-six-twin-turbo-30`): made a V8, its cylinders 1 to 3 go to one turbine and the rest across the banks to the other.
  - `sides` (32 of the 104 shipped builds): a dual V6 made an inline four keeps a second pipe with nothing in it (its tail 59 dB under the other).
  - The lengths, bores, converters, mufflers and tails stay the person's.
- **Six engines to six layouts** (the V6, the twin-turbo six and V8, the diesel pickup, the big block, the turbo boxer; to 1, 4, V6, V8, V12, W16): 36 of 36 start, idle, rev, none refused.
- **Picked on the running V6**, each of the 28 at three moments: never stalls (the lowest 722 rpm), none refused, settled at its own idle.
- **WRONG: it is heard.** Some 0.1 s after the press the new engine comes in under the fade: a thump of up to 7.3 times the louder idle's own and a tick of up to 8.7, against the 1.7 and 3 I gave. **It is what the Layout list does today** on a listed engine, by the same measure: up to 5.9 and 6.4 (eight layouts, three moments). Its loudest sample is 0.31 of full scale (0.26 is the V6 at full throttle). The listening case's bounds are for a size changed in place, and do not fit an engine swapped for another.

### 2. The maps

- **WRONG: not minutes.** Intake cam, then spark, one after the other as the application bakes them: inline four 28 + 7 s, V8 35 + 10, V16 46 + 9. The owner's machine is not measured.
- **Meanwhile:** the old tables are set aside at once (`unfitBy`, host/src/Bake.cpp: `engine.cylinders` or `engine.layout` moved), so the engine plays on the built-in schedules and never on another engine's tables. READ; the page says "Bakes in a moment".
- **One gap, READ:** a V6 at 60 degrees made one at 90 moves neither field, so the old tables play until the bake is in. It is a small one: the same cylinders, fired as evenly.

### 3. Rotary and two-strokes

- **Pistons to a rotary: offered.** The V6 as two and three rotors starts, idles, revs, with 1.3 L and with its own 3.46 L kept. **By the same rule as the pistons,** each chamber takes the old cylinder's volume (two rotors of 576 cc: 1.15 L); that size itself I have not run.
- **WRONG: back to pistons needs no bore and stroke.** `rotary-twin-13` made an inline four runs on the size dials alone, and with 86 x 86 written. The choice should write them all the same, so that the rows say something.
- **Two-strokes: not offered.** Their count is `engine.tsCylinders`, 1 to 4; with an inline four written into its layout `two-stroke-road-twin` still runs as a two-cylinder two-stroke (ENGINE's drawing; the line under the name says "Inline 4"), and its idle falls from 1874 to 1488 rpm, for the list still sets what is left over. On a two-stroke the page shows its own count, 1 to 4, and no shape.

### 4. The sound

Each of the 28 for five seconds at idle and five at full throttle, held at 4775 rpm: **none silent, none clipped.**

| | Quietest | Loudest | Its loudest sample |
|---|---|---|---|
| Idle | single, -54.9 dB | W12, -30.7 dB | 0.10 of full scale |
| Full throttle | twin 180, -34.3; single, -34.8 dB | V4 even firing, -14.7 dB | 0.66 (V16) |

**WRONG: the range at idle is 24 dB, not 10 to 15,** and it does not follow the count alone: a two-bank engine is louder than a one-bank one (an even V4 at full throttle 16 dB over the inline four). Nobody has listened.

**What it costs to play:** 45 to 52 % of a core at idle from the inline four to the W16, one run each: no layout is out of reach for its count.

### 5. The switch FROM THE LAYOUT LIST / MY OWN ENGINE, and saved builds

- The field (`engine.custom`) stays in the file and in the simulator; only the page's switch goes. No saved build is rewritten.
- 15 shipped builds come from the list (`default`, `v8`, `v10`, the 15 L trucks among them). They read as their choice ("V8, crossplane") and run as today. Picking another layout makes them engines of one's own, with a bore and a stroke; the page says what it says now, that friction is then worked out part by part. One undo brings the old one back.

## What the choice writes, then

`engine.custom`, `layout` (the nearest of the 17), `cylinders`, `rotors`, `bankAngle`, `bank`, `pin`, `fireRev`, `place`; the bore, stroke and `displacement` by the size rule; `exhaust.sides`, `primaryTo` and `collectorTo` back to the layout's. One gesture, one step.

## Built, filed to be read (12:42, 31 Dec UTC)

The owner's three answers are in: rows; each cylinder kept; counts with no crank not shown. **It lands after HEAT's duck and on the lead's word, not before.** One choice is open with the owner: the rows always open, or folded under a heading ([the pictures](https://claude.ai/artifact/5Uh8aq9Q1ByHm12MQTkrtv), private to them).

| File (`patches/`) | What |
|---|---|
| **`ie3-layout-2.patch` `16f344da`** | the page, the kit's flag, the cases: whole, in place of the next. Made on `b523561e` |
| `ie3-layout.patch` `81fabfc0` | the one VER-G read ([ver-g.md](ver-g.md), 54), kept to compare |
| `ie3-layout-cases.patch` `a0ed108d` | tests only, over v2: what VER-G's breaks found held by nothing |
| `ie3-layout-folded.diff` `caf87a3d` | over it: the rows under LAYOUT, a heading that starts folded. For the owner's choice: its cases are not made. The heading says LAYOUT alone (its words are what its fold goes by); the line over it says what is chosen, with the angle or the crank where the name lacks it ("V6, 60 deg, 3.46 L"), and "By hand, from ..." stands under that, out of the fold (seen on five builds) |
| `ie3-duck-probe.patch` `75d08da5`, `ie3-duck-probe.py` `35ceca52` | for HEAT, **not to land** |

**Measured:** the interface's default tier 498 of 498, lint 0; nightly 25 of 27, the two (`ui.build.overprint.near.pictures`, `ui.frame.text.over.1.pictures`) red in the same words without the change; the simulator's and the host's tests not run (no line of theirs is touched). 31 choices on four builds: the engine the simulator runs is the one named, each cylinder kept. 115 builds with a four-stroke or rotary crank of their own: all but five read as a choice (`bike-v4-bigbang`, `ref-14-v10-72`, `triple-tplane`, `v4-65`, `v6-90-common`). 20 breaks, all red; two stayed green at first (a rotary turned back to pistons; the kit's search) until their cases were made to try them. **No golden moved, ENGINE's own included:** none went red, and none was made again.

### v2: what VER-G's reading changed

- **MEDIUM 1, a fault, cured:** a pick wrote Cycle on a listed engine alone. A rotary reads no Cycle, so one that said two-stroke became a two-stroke twin when V and 6 were pressed. Every pick now writes four-stroke. The case tries a two-stroke twin given two rotors by hand, `x025-two-stroke-rotary-silent` and a listed four; it is red on `81fabfc0`.
- **MEDIUM 2, a case:** `exhaust.sides` and `collectorTo` go back to the layout's, and a collector's length stays.
- Four breaks, each red in `build.engine.choice` (24 in all). The default tier 498 of 498 again, lint 0; the nightly not run again.
- **LOW, as it is (ruled):** on a crank set by hand the shape and count that run are lit, and pressing a lit one writes the choice over the crank (`ref-14-v10-72`: 90 degrees for its 72). The button's help does not say so. Undo brings it back.
- **VER-G's six breaks that failed nothing**, held by `ie3-layout-cases.patch` `a0ed108d` (tests only, over v2, not holding it up; case `build.engine.choice.says`; four breaks red; 498 of 498):

| Break | Held now by |
|---|---|
| the cycle of a listed engine not written | v2's own case, `build.engine.choice` |
| the place along the crank not written | `.says`: every cylinder of the 31, and none left of a longer engine |
| a shape's nearest count the smaller | `.says`: an inline five made a V is a six, an inline three made flat a four |
| the help silent of the headers | `.says`: every button of the rows |
| the refusal always "two fire together" | **no behaviour:** the other wording, "one has no bank", cannot be reached. A bank of 9 is held to 3 when it is set and when a file is opened (both tried). The words that can be reached are held by `.says` |
| the page's key blind to the choice | **no behaviour (READ):** the choice is worked out from the layout, count, rotors, bank angles, banks, pins and firing, each of which is in the key by itself. The word is spare; the bank angles' part is held by `.hand` |

- **Picks that stop an idling engine: none left (31 Dec, 17:56 UTC).** VER-G's probe (`vg.stall`), 31 layouts at three moments:

| | Without H2's files | Over `h2-opened-live` `b44c210b` |
|---|---|---|
| `default`, `rwd-v8-coupe`, `awd-turbo-six` | 7 of 90 each, the same seven VER-G named | **0 of 90 each** |
| twelve other builds | 0 of 90 each | 0 of 90 each |
| the list's dial of today, on the listed builds | 9 of 48 on those three, 2 of 48 on `boost/turbo-four` | 0 of 48 each |

  `large-diesel` does not start by the probe's key, with or without: not tried. The stack: H2's five in their order (`starter-back-v2`, `starter-back-cases`, `two-stroke-start`, `redline-at-rest-v2`, `opened-live`) under v2 and the cases; the interface's default tier 504 of 504 on it; the simulator's tests and the nightly not run.
- **The duck does not reach a pick yet.** [HEAT's page](heat-open-duck.md) ducks whole builds, parts and switches inside `Build`, and leaves ENGINE's picks to a line of mine: `SimHost::openingBuild()`. My page cannot make that call: it has the document (`FieldDoc`) and not the host (READ).

### The kit's flag

`OutlineEntry::folded`: a heading that starts folded until a person opens it. BY HAND is one, the only one. Off by default, and no golden of another page moved. Its case is `inspect.startsfolded`. As with any fold: a search finds what is under it, the page made again keeps it open, another workspace and back folds it again. A page's `.gui` text has no word for it and reads back open.

"cylinders", "layout", "bank angle" and "pin" find their rows with BY HAND folded (`build.engine.choice.hand`). For a time they did not: BY HAND was first a button that took its rows off the page.

### Values in sight when the window opens (1280 x 800, ENGINE's list at its top)

| Build | Before | Rows open | Rows folded |
|---|---|---|---|
| `first.json`, the launch build; `v6-35-na` | 2 numbers (rotors, cylinders), 2 menus | **0**, 1 menu | 2 (bore, stroke), 1 menu |
| `boost/turbo-four` | 2, 1 menu | 1 | 2 |
| `rotary-3` | 2, 1 menu | 1 | 2 |
| `two-stroke-road-twin` | 1, 2 menus | 1, 2 menus | the same |

### A row a case, for VER-G

No case passes only in a window taller than the application opens in. `build.outline.room` and `build.rows.launch` are untouched.

| Case | Held | Changed | Its meaning now |
|---|---|---|---|
| `build.engine.topreset` | back to the list: displacement and custom fields kept, one step | deleted | the action is gone; a person presses Undo. `build.engine.choice`: each pick is undone in one step, the file the same to the byte |
| `build.engine.listed` | "One of the 17 listed layouts", the figure from the field | deleted | the words are gone. `build.engine.choice` holds the line's name and the lit buttons, for a listed build too; `build.engine.choice.files` holds "By hand, from ..." for one that is no choice |
| `build.engine.tocustom`, `.untouched` | the list's 17 made one's own; opening writes nothing | the button's name; the call to the deleted action's words | the same |
| `build.engine.replaced` | an earlier own engine is said before it is replaced | the list set by hand, its button gone | the same for SET THIS CRANK HERE; the rows' own words are held by `build.engine.choice.hand` (new) |
| `build.engine.press` | one press, one step; refused the second time | the button gone from the page afterwards, where it was lit | the same |
| `build.outline.engine` | every section and field of the page | the new sections; a refused engine added | the same |
| `build.outline.holds` | an own engine's four arrays in order | the section's name, CYLINDERS to BY HAND | the same |
| `build.outline.tables` | each table's row opens its own page | BY HAND opened | the same: 26 rows pressed, 15 pages, before and after |
| `build.page.held.wheel`, `build.row.remade` | a notch on Cylinders and others is one step | BY HAND opened | the same |
| `build.page.stands.*` (all) | the wheel writes to no row the hand did not go to | BY HAND opened | the same |
| `.stands.keys`, `.roll`, `.rows`, `.other`'s units | the same, with values at the list's top | another build, `two-stroke-road-twin`: three values in sight there. `.rows` tries that page's fields | the same rule, on a two-stroke's page |
| `.stands.again`, `.longroll` | the same, for the list's first value | Cycle, where Layout was | the same |
| `build.rows` | a click on the first number types it, 1100 x 700 | the list wheeled down to it first | **a little less: none is in sight there before a scroll.** `build.rows.launch` still holds it at launch with no scroll, on the case's own default build |
| `engine.inspector`, `engine.refused` | the page's words | the line that names the engine; the refusal names it too, and wraps elsewhere | the same |

### A pick on a running engine

93 picks (31 at three moments) and 30 whole builds opened over the idling V6, through the engine player and not the application's host. The duck is an envelope put on the recordings, not code. Each figure is times the louder idle's own; the bound, stated first, was 1.0.

| | Pick: tick, thump | Over 1.0 | Build opened: tick, thump | Over 1.0 |
|---|---|---|---|---|
| Today | 11.5, 7.5 | 93 of 93 | 5.4, 7.7 | 27 of 27 |
| Silent 0.2 s, up 0.2 | 1.9, 2.1 | 66 | 1.2, 1.8 | 10 |
| Silent 0.4 s, up 0.3 | 1.2, 1.6 | 40 | 1.2, 1.6 | 11 |
| Silent 0.6 s, up 0.4 | 1.3, 1.6 | 30 | 1.1, 1.3 | 12 |

**No duck tried meets 1.0.** But neither does an engine left alone: a settled one's second against its next is over 1.0 in 73 of 93, up to 1.36 (tick) and 1.31 (thump). Over 1.36 with 0.4 s silent: 5 of 93; with 0.6 s: 2. That second line was drawn after the figures were seen, so it is a proposal and not a bound met. The three openings of `two-stroke-mx125` are left out of the table: it stopped in two of them.

**Ruled (lead, 31 Dec):** the duck is HEAT's, for openings and picks alike: silent 0.4 s, up 0.3. The bound: not louder than that engine's own largest step from one second to the next, left alone for 30 s.

**The openings and picks over 1.36 under that duck** (times the louder idle's thump, and when after the change): the V6 at 90 degrees, 1.43 to 1.52 at 0.64 s; the four-rotor in two of three, 1.47 and 1.59 at 1.2 s; `boost/turbo-four` opened, 1.50 to 1.57 at 0.8 s. Each is after the sound is back or while it rises. That they are the new engine settling is judgement: nothing was changed to test it.

### The probe

Apply `ie3-layout.patch`, then `ie3-duck-probe.patch`; build `tee-ui-build-tests`; its first lines say how to run it. It writes 123 recordings (some 240 MB); in four parts on four cores it took under two minutes, its build among them, and `ie3-duck-probe.py` prints the table above from them. The change is at sample 48,128 of each. It drives the engine player: the host's own road is not in it.

Whose file (READ): the host's, `host/src/SimHost.cpp` and `.h`, which already fades a reload and a restart in process(). The simulator's own fade is 6 ms down and 80 up.

### The tables of a 60 degree V6 made a 90, for C

**READ:** `unfitBy` in `host/src/Bake.cpp` compares the count and the listed layout, not the banks, pins or firing. So it keeps the old tables between any two choices that share both: the V6 60 and 90, the inline twin 360 and 180, the V-twin 45 and 60, the V4 even and uneven. The mend is there: `engine.bankAngle`, `bank`, `pin` and `fireRev` among what it compares.

**Measured, `v6-35-na` picked to 90 degrees:** its own knock table baked, beside the 60's that is kept. The largest difference is at 2,540 rpm near full load: the kept one takes out 2.2 to 2.3 degrees more than the 90 needs (3.31 for 1.00, 4.92 for 2.70), and 1.5 more at a lighter load there. Elsewhere they are within 0.25. The baked cam is the same. On the dyno at six speeds the torque differs by 1.1 Nm at most, of 309. **So on this build a person reads a little too much retard near 2,500 rpm for the half minute of the bake, and I would not expect it to be heard.** The other three pairs are not measured; the twins and the V4 change their firing, so theirs may be larger.
