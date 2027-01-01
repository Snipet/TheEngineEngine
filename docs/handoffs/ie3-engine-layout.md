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

The owner's three answers are in: rows; each cylinder kept; counts with no crank not shown. **The form is the owner's: "Fold under LAYOUT" (31 Dec).** It goes over H2's five files and after HEAT's duck, in the next `sim` window, on the lead's word.

| File (`patches/`) | What |
|---|---|
| **`ie3-layout-6.patch` `a924afc6`** | **the window's, whole,** at 20a of [P's order](p-next-sim-window.md), without the air conditioner's file; `git am` |
| `ie3-layout-5.patch` `2d357fcb` | the same over H2's six, `h2-air-conditioner-v2` `df753b30` among them |
| `ie3-layout-4.patch` `1700fc4d` | the same, for a stack without the air conditioner's file |
| `ie3-layout-3.patch` `026ea181` | the one VER-G read last: kept to compare |
| `ie3-layout-2.patch` `16f344da` | the rows open, with VER-G's two mediums: kept to compare |
| `ie3-layout.patch` `81fabfc0` | the one VER-G read ([ver-g.md](ver-g.md), 54), kept to compare |
| `ie3-duck-probe.patch` `75d08da5`, `ie3-duck-probe.py` `35ceca52` | for HEAT, **not to land** |

**Measured:** the interface's default tier 498 of 498, lint 0; nightly 25 of 27, the two (`ui.build.overprint.near.pictures`, `ui.frame.text.over.1.pictures`) red in the same words without the change; the simulator's and the host's tests not run (no line of theirs is touched). 31 choices on four builds: the engine the simulator runs is the one named, each cylinder kept. 115 builds with a four-stroke or rotary crank of their own: all but five read as a choice (`bike-v4-bigbang`, `ref-14-v10-72`, `triple-tplane`, `v4-65`, `v6-90-common`). 20 breaks, all red; two stayed green at first (a rotary turned back to pistons; the kit's search) until their cases were made to try them. **No golden moved, ENGINE's own included:** none went red, and none was made again.

### v6: first in the window, the air conditioner's over it

Ruled 31 Dec, 22:54 UTC: the page has no `sim` of its own and does not wait for the rotaries' bake. v6 is v4's lines, and v5's: every added and removed line the same (sorted, one hash, `54fbb988`), only the lines around them differ. **Laid** by IE-3 over `ce7e9cf2` in P's order, every `sim` hash as P has it: 1 to 20, then v6 plain at 20a (`9ed65767`, unmoved), then `s1-wall-carry` plain (`0f9dbafd`). `h2-starter-back-v2` went on by three-way, as for P. `ui`'s day tier on the whole of it, the wall on top (tree `310381b6`): 506 of 506, lint 0 (23:02 to 23:07 UTC). Its night is below.

**The night, with the wall on top: 29 of 30** (31 Dec, 23:07 to 23:57 UTC, alone; tree `310381b6`; 17,102 MB free before, 15,601 after). Red: `ui.build.exhaustnightly`, one line: `first.json`, the muffler's length typed 960 samples on, its first write's thump 0.659011 of the idle's own, 0.5 allowed. Not run again.

**It is `s1-wall-carry`'s, MEASURED, not this page's.** That one hand alone, in a tree without this page, over the `sim` of each commit: 0.10 to 0.11 on `ce7e9cf2` and on all sixteen of the window's `sim` commits before the wall; 0.659011 with the wall. Over a cycle, 25 moments 240 samples apart: 0.05 to 0.13 without the wall; with it 0.66 at 960 and at most 0.11 at the others. Ruled: the wall leaves the window until S1 has cured it. **The thirtieth** on the window without it: that entry whole, green in 485 s (1 Jan, 00:09 to 00:17 UTC, alone; tree `c8e11f5b`, `sim` `9ed65767`; 15,487 MB free before, 15,415 after), 0.10 at the same place. So v6's night: 29 on `310381b6`, the thirtieth on `c8e11f5b`, by ruling.

**The tool, for the next one: a bisect by the simulator alone, no build between.** The tests compile `sim/` as they start, so one binary can be given any commit's:

1. Apply [probes/ie3-sim-bisect.patch](probes/ie3-sim-bisect.patch) in a scratch tree (never to land) and build `tee-ui-build-tests`.
2. For each commit: `git archive COMMIT sim content | tar x -C DIR/COMMIT`.
3. `PSIM=DIR/COMMIT/sim PFILE=first.json PROW="the muffler's length out, typed" tee-ui-build-tests build.exhaustnightly.listen`. Some 25 s each; four at a time, 18 commits took two minutes. `TEE_LISTEN_EVERY=240` adds the whole cycle.

### v5: over the air conditioner's file

`h2-air-conditioner-v2` (`df753b30`) hides the air conditioner on a motorcycle and a two-stroke, in the page and three cases of mine, so v4 does not apply over it. v5 is v4 with every added and removed line the same (compared); only the lines around them are H2's new ones. Order: `h2-starter-back-v2`, `h2-starter-back-cases`, `h2-two-stroke-start`, `h2-redline-at-rest-v2`, `h2-air-conditioner-v2`, `h2-opened-live`, v5. On that stack the interface's default tier 504 of 504, lint 0. VER-G: v5's added and removed lines are v4's, 1469 of 1469.

- **Its night: 30 of 30** (31 Dec, 20:34 to 20:53 UTC, the machine left alone); `ui.build.bake.pictures` alone before it, 330 s, and 368 s among the thirty.
- **The night before it was spoiled, and stands as it was:** 29 of 30 (to 20:05 UTC). `ui.build.bake.pictures` was cut at its cap of 1500 s, moving still: its last words "baking spark map again 7 of 72". My other tree was building and running tests on the same four cores. **A card:** a case of 330 s with a cap of 1500 is cut at four and a half times slower; its other guard, 120 s with nothing moved, did not trip. The cap or the case wants a look before a slow runner meets it.
- **Picks that stop an idling engine, with the air conditioner's file in:** 0 of 90 on `default`, `rwd-v8-coupe`, `awd-turbo-six` and `large-diesel` (its key held until it runs), with the air conditioner off and with it on; the list's dial 0 of 48 each. It is off by default and no shipped build turns it on; on, its clutch was closed after each of the 90. The lowest idle after a pick: 832 and 786 rpm (the truck), 836 and 949 with it off. To count once more over H2's `h2-recover-means` and `h2-opened-parts` and HEAT's duck.
- **The base is 92a17e73,** the branch's tip of 19:31 UTC. VER-G's was `b523561e`: 498 cases there, 504 here, and `ui.build` red there on tables stale to H2's `sim`. `86160655`, between the two, has the bake cases write the keys themselves; `host.sim.bakes` is where it shows now.

### v4: "By hand, from ..." only where it is so

- **VER-G's MEDIUM, cured:** the line named the list's dial whatever ran, so `triple-tplane` read "By hand, from V8 crossplane", and three more of the five shipped cranks by hand were as false. It now says "from ..." only where that listed layout has the shape and count that run: `ref-14-v10-72` is "By hand, from V10", the other four "By hand". The case names all five; red on `026ea181`; four breaks red. The default tier 504 of 504 over H2's five, its nightly 30 of 30, lint 0. VER-G: GO, nothing owed.
- **LOW, known:** folded rows that a search cannot find. "inline" and "V8" find nothing, "layout" the dial under BY HAND alone: the search knows fields, and the rows are buttons. A card of its own, after this lands: [ie3-search-buttons.md](ie3-search-buttons.md).

### v3: folded under LAYOUT

`ie3-layout-cases` (`a0ed108d`) and `ie3-layout-folded.diff` are in it and withdrawn. Against v2: `EngineSidebar.cpp`, and the cases below.

- **At first:** LAYOUT is folded at the first start and on a build opened from a file.
- **Its state** is kept as the other headings' is: opened, it stays open over a pick and over another build opened; another workspace and back begins every heading anew. That is the kit's rule for all of them.
- **What is chosen is read without opening it,** on the line over the heading: "V6, 60 deg, 3.46 L". No two of the 31 read alike, and the line is in sight at 1100 x 700. A crank by hand is said there too: "By hand, from V6".
- **LAYOUT has no "N CHANGED".** The kit counts fields, and it holds buttons. The fields a pick writes are counted beside BY HAND and SIZE.
- **The cylinder count is one of the rows, so it is folded too,** as on the picture the owner chose from. "Keep cylinder" was their answer on the size: each cylinder kept. How many there are is on the line over the fold.
- **Numbers in sight:** 2 at 1280 x 800 on the launch build, as before. At 1100 x 700, none on the 3.5 V6 before one scrolls (seen).
- **The cases:** `build.engine.choice.folded` (new; five breaks red, one of them in `build.outline.engine`). **Fewer cases are changed than in v2:** `build.rows`, `.stands.keys`, `.roll`, `.other` and `.longroll` are back as they were, BY HAND opened first and nothing else.
- **Measured over H2's five** (`h2-opened-live` `b44c210b` on top): the interface's default tier 504 of 504; **its nightly 30 of 30**, the two that were red on `b523561e` green here; lint 0. v3 has no line of `sim/` or `host/`: they are H2's to the byte on this stack, and H2's tier stands for them (1104 of 1106 on the filed commit, the two being the tables' keys). Of those two I ran `host.sim.bakes` (red here too) and `ui.build` (green here).
- **Pictures** at 1x and 2x, 1280 x 800 and 1100 x 700, folded, open, and by hand: [private](https://claude.ai/artifact/Bb5kNudXHMWTUtPjmfdyYZ).

### v2: what VER-G's reading changed

- **MEDIUM 1, a fault, cured:** a pick wrote Cycle on a listed engine alone. A rotary reads no Cycle, so one that said two-stroke became a two-stroke twin when V and 6 were pressed. Every pick now writes four-stroke. The case tries a two-stroke twin given two rotors by hand, `x025-two-stroke-rotary-silent` and a listed four; it is red on `81fabfc0`.
- **MEDIUM 2, a case:** `exhaust.sides` and `collectorTo` go back to the layout's, and a collector's length stays.
- Four breaks, each red in `build.engine.choice` (24 in all). The default tier 498 of 498 again, lint 0; the nightly not run again.
- **LOW, as it is (ruled):** on a crank set by hand the shape and count that run are lit, and pressing a lit one writes the choice over the crank (`ref-14-v10-72`: 90 degrees for its 72). The button's help does not say so. Undo brings it back.
- **VER-G's six breaks that failed nothing**, held by `build.engine.choice.says` (four breaks red), in v3:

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

  `large-diesel` lets go of the probe's key too soon. With the key held until it runs (some 15 s, from cold): **0 of 90** over `b44c210b`; without H2's files not tried. The stack: H2's five in their order (`starter-back-v2`, `starter-back-cases`, `two-stroke-start`, `redline-at-rest-v2`, `opened-live`) under v2 and the cases; the interface's default tier 504 of 504 on it; the simulator's tests and the nightly not run.
- **The duck's road to a pick (ruled, the lead, 18:03 UTC):** HEAT's `Build` sees a step that moves the layout, count, rotors, banks, pins or firing by itself, and ducks it. My file does not change.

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

### A row a case, for VER-G (v3)

No case passes only in a window taller than the application opens in. `build.outline.room`, `build.rows` and `build.rows.launch` are untouched.

| Case | Held | Changed | Its meaning now |
|---|---|---|---|
| `build.engine.topreset` | back to the list: displacement and custom fields kept, one step | deleted | the action is gone; a person presses Undo. `build.engine.choice`: each pick is undone in one step, the file the same to the byte |
| `build.engine.listed` | "One of the 17 listed layouts", the figure from the field | deleted | the words are gone. `build.engine.choice` holds the line's name and the lit buttons, for a listed build too; `build.engine.choice.files` holds "By hand, from ..." for one that is no choice |
| `build.engine.tocustom`, `.untouched` | the list's 17 made one's own; opening writes nothing | the button's name; the call to the deleted action's words | the same |
| `build.engine.replaced` | an earlier own engine is said before it is replaced | the list set by hand, its button gone | the same for SET THIS CRANK HERE; the rows' own words are held by `build.engine.choice.hand` (new) |
| `build.engine.press` | one press, one step; refused the second time | the button gone from the page afterwards, where it was lit | the same |
| `build.outline.engine` | every section and field of the page | the new sections, LAYOUT among them; a refused engine added | the same |
| `build.outline.holds` | an own engine's four arrays in order | the section's name, CYLINDERS to BY HAND | the same |
| `build.outline.tables` | each table's row opens its own page | BY HAND opened | the same: 26 rows pressed, 15 pages, before and after |
| `build.page.held.wheel`, `build.row.remade` | a notch on Cylinders and others is one step | BY HAND opened | the same |
| `build.page.stands.*` (all) | the wheel writes to no row the hand did not go to | BY HAND opened | the same |
| `.stands.again` | the same, for the list's first value | Cycle, where Layout was | the same |
| `.stands.rows` | the wheel after a search, a fold, the focus moved | the fold is BY HAND's, not the first heading's, which now has too little under it to bring another value to the pointer | the same |
| `.stands.wheel` | a fold is kept while the page is made again | asks it of the first heading: another now starts folded | the same |
| `.stands.typed` | a button keeps the keyboard | LAYOUT opened: the page's buttons are there | the same |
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

### A pick over a playing engine, through the host with HEAT's duck (31 Dec, 21:33 to 22:00 UTC)

Laid in this order: `heat-same-engine-v2`, `heat-predict-start`, `heat-one-road-v2`, H2's six as v5 lays them (the air conditioner's in its place), `heat-open-duck` `07fb1036`, `ie3-layout-5`. The first one's `scripts/lint.sh` did not go on over the tip's rules 14 and 15: the tip's was kept.

**Asked:** each other choice picked at three moments of the idle: does it stop, is it silent in between. Then, at the first moment and for tick and thump, HEAT's bounds: the first 100 ms within 1.25 of an idle; the 2 s after no louder than that engine's own start by the key (nor than 1.5, or 1.2 times its own idle's swing).

| Build | Picks | Stop | Not silent between | Switch over 1.25 (most) | The 2 s over the bound (nearest, 1 is the bound) |
|---|---|---|---|---|---|
| default, `rwd-v8-coupe`, `awd-turbo-six` | 90 each | 0 | 0 | 0 of 60 each (0.73) | 0 of 60 each (0.38) |
| `large-diesel` | 90 | 0 | 0 | 0 of 60 (0.56) | 0 of 60 (0.79) |
| `v10` | 90 | 0 | 0 | 0 of 60 (0.47) | 0 of 60 (0.75) |
| `first` | 90 | 0 | 0 | 0 of 60 (0.54) | **1 of 60** |
| `bike-superbike` | 90 | 0 | 0 | 0 of 60 (0.72) | **1 of 60** |
| `v6-35-na` | 90 | **3** | 0 | 0 of 58 (0.56) | 0 of 58 (0.77) |
| `v6-35-na`, the duck taken out | 90 | 3 | 90 | **58 of 58** (6.62) | 0 of 58 (0.92) |

The four asked for are the first two rows: none stops, none over. **The first three told the same figures to the last digit: they count as one engine, not three.** The last row is the control: the probe hears the thump the duck takes away.

- **The probe:** [probes/ie3-picks.cpp.txt](probes/ie3-picks.cpp.txt). Copy it to `tests/ui/build/ZzPickTests.cpp` in a scratch tree (never to land), build `tee-ui-build-tests`, run `PART=0 tee-ui-build-tests zz.pick`. `PART` 0 to 9 is the engine (the list in the file), `AIR=1` its air conditioner on, `ONLY="V 6 15 deg"` one choice. An engine takes four to eight minutes, four at a time on four cores. It wants a tree with `ie3-layout` and a duck in the host.
- **The three stops ARE the pick's. CORRECTED (1 Jan, 08:30 UTC).** Each is `v6-35-na` made a four-rotor while it idles. This page said that the same engine picked at rest and started by the key stops too, 4 of 4. **That was wrong:** the check called a stop the first reading under 300 rpm and played no further. Played on, it dips to 186 rpm 0.7 s after the key and idles, 797 rpm at 30 s. The four starts were one run besides: the time waited at rest changes nothing. H2 finds the same, 0 stops of 144 by the key, and cures the live pick in `h2-size-alone`.
- **`first` made a four-rotor, tick:** one tick 0.8 to 1.0 s after the pick, 9.0 and 7.0 times its idle in two of four moments, none in the other two; its start by the key 2.2 to 2.7. The duck is over by then. That it is a misfire caught late is judgement.
- **`bike-superbike` made an ordinary inline four, thump:** 1.3 to 3.0 times its idle over four moments, as the sound comes back (0.4 to 0.6 s); its start by the key 2.0. Two of four over.

**Tests on that stack** (tree `37c299c1`): `ui`'s day tier 504 of 504, lint 0 (22:05 to 22:10 UTC).

**Its night is VOID: the disk was full** (22:10 to 22:56 UTC). 23 passed, 3 failed, 4 never finished; stopped by IE-3 at the 27th. The three: `ui.build.inspect.pictures`, `ui.build.rows.focus.pictures`, `ui.build.rows.pictures`, each "no picture written"; IE-3's own old build trees had filled the machine, 0 bytes free when read at 22:55. Neither green nor red. Lines and logs: [probes/ie3-void-night.txt](probes/ie3-void-night.txt). **The three alone, the disk free: 3 of 3** (1 Jan, 02:06 to 02:07 UTC, the same tree): it was the disk, measured.

**Its whole new night: 30 of 30** (1 Jan, 02:07 to 02:58 UTC, alone; tree `37c299c1` before and after; 14,727 MB free before, 14,726 after). `heat-same-engine-v3` and `heat-one-road-v3`, filed since, are not in it.

**A TRIAL over HEAT's glide v2 (1 Jan, 08:28 to 08:43 UTC; not the last count).** The 32, `h2-opened-parts-v2`, `heat-switch-keeps-v2`, `h2-air-conditioner-v3`, `h2-rotary-idle`, `heat-open-duck-v2`, `heat-angle-glide-v2`: tree `92ee896f`, `sim` `8b6f1d82`. Stopped for a red of `main`'s: 8 of 18 runs had ended, all with the air conditioner off.

| Build | Stop | Not silent between | Switch over 1.25 (most) | The 2 s over the bound (nearest) |
|---|---|---|---|---|
| default, `rwd-v8-coupe`, `awd-turbo-six` (one engine) | 0 of 90 each | 0 | 0 of 60 (0.73) | 0 (0.37) |
| `large-diesel` | 0 of 90 | 0 | 0 of 60 (0.56) | 0 (0.93) |
| `v10` | 0 of 90 | 0 | 0 of 60 (0.47) | 0 (0.76) |
| `first` | 0 of 90 | 0 | 0 of 60 (0.62) | 1: the four-rotor, tick, 7.4 of an idle for 2.7 |
| `bike-superbike` | 0 of 90 | 0 | 0 of 60 (0.72) | 2: the ordinary inline four, thump 6.5 for 2.1, tick 16.3 for 14.5 |
| `v6-35-na` | **3 of 90**, the four-rotor | 0 | 0 of 58 (0.48) | 0 (0.93) |

The V6 15 is silenced again, on each. The superbike's is louder than it was on HEAT's first duck (2.9 for 2.1); why, not looked into.

**FOUR-ROTORS PICKED OVER A RUNNING ENGINE, with `h2-size-alone` (1 Jan, 09:45 to 09:49 UTC).** On `a2c92d63` with `ie3-combo-filter` and (B) as it stood: opened-parts-v2, switch-keeps-v2, air-conditioner-v3, rotary-idle, **size-alone** `09c7f21a`, open-duck-v2, L's `l-firing-trim-v2` `21214092`, glide v2, `ie3-bank-glide`; tree `9986af25`, `sim` `44b9681d`.

- **Two, three and four rotors picked at 12 moments over each of ten idling engines: 336 picks, 0 stop, all silenced, none over either bound.** `v6-35-na` with its air conditioner on: 36 more, 0. Before H2's file the V6 made a four-rotor stopped, 3 of 3.
- The same engines as above, and both rotaries. A stop is now one still under 300 rpm ten seconds on, so a dip is not called one.
- **`bike-superbike` made an ordinary inline four: one thump of 6.5 idles 0.6 to 0.8 s after the pick, at one of four moments;** the other three at most 1.0. So it is one event as the sound comes back, not a louder engine.

### THE LAST COUNT of the picks, on the next window (1 Jan, 09:59 to 10:42 UTC)

**The tree:** `6fd0c711` with P's thirteen (`df917924` to the hash) and `heat-duck-stopped` in its place: `e215639d`, `sim` `4719dd24`, no shared port. On top, tests only: `ie3-stage-sides-2` and `ie3-listen-bound`, tree `e6bd69ec`.

**30 choices on ten engines, each with the air conditioner off and on, three moments each: 1800 picks, 0 stop, 0 not silenced.** Off, unless a column says both.

| Build | Stop, both | Switch over 1.25 (most, both) | The 2 s over the bound (nearest, both) | Loudest 50 ms of the 2 s, of an idle's (both) |
|---|---|---|---|---|
| default, `rwd-v8-coupe`, `awd-turbo-six`: one engine | 0 of 180 each | 0 (0.73) | 0 (0.59) | 1.12 |
| `large-diesel` | 0 of 180 | 0 (0.56) | 0 (0.93) | 1.09 |
| `first` | 0 of 180 | 0 (0.62) | 0 (0.69) | 1.23 |
| `v6-35-na` | 0 of 180 | 0 (0.53) | 0 (0.57) | 1.52, the V6 90 |
| `bike-superbike` (a motorcycle has no air conditioner) | 0 of 180 | 0 (0.72) | **one pop**, the ordinary inline four, 6.5 for 2.1 | 1.21; the pop 0.95 |
| `v10` | 0 of 180 | 0 (0.47) | 0 (0.76) | 1.23 |
| `rotary-twin-13` | 0 of 180 | 0 (0.48) | 0 (0.78) | 1.25 |
| `rotary-twin-na-side-port` | 0 of 180 | 0 (0.53) | 0 (0.61) | 1.42 |

- **The pop** is the engine's own: HEAT heard the same pick at 30 moments on three simulators, and the same five pop on each.
- **Loudness** is HEAT's proposal: the loudest 50 ms in the two seconds after the pick, against the louder of the two idles' own; no weighting. No bound is set for it.
- **Two, three and four rotors at 12 moments on each of the ten: 336 picks, 0 stop, 0 not silenced.**

**Rotors picked live, switched off after 1, 2, 4 or 8 s and keyed again, four moments each.** The starter held until the engine runs, three seconds at most; then 15 s.

| | Do not run |
|---|---|
| This tree, without `h2-rotary-key` | **8 of 448**, all `v6-35-na` made a four-rotor and switched off within 4 s (8 of its 12 there) |
| With it (`c45be21d`; tree `fc2edd1a`, `sim` `e2052fca`; 11:34 to 11:45 UTC) | **0 of 448** |

**`ui`'s tests on `e6bd69ec`:** day tier 508 of 508, lint 0 (10:43 to 10:47 UTC); **the night 30 of 30,** alone (10:47 to 11:32 UTC; 25,140 MB free before and after; the tree the same before and after).

### The probe

Apply `ie3-layout.patch`, then `ie3-duck-probe.patch`; build `tee-ui-build-tests`; its first lines say how to run it. It writes 123 recordings (some 240 MB); in four parts on four cores it took under two minutes, its build among them, and `ie3-duck-probe.py` prints the table above from them. The change is at sample 48,128 of each. It drives the engine player: the host's own road is not in it.

Whose file (READ): the host's, `host/src/SimHost.cpp` and `.h`, which already fades a reload and a restart in process(). The simulator's own fade is 6 ms down and 80 up.

### The tables of a 60 degree V6 made a 90, for C

**READ:** `unfitBy` in `host/src/Bake.cpp` compares the count and the listed layout, not the banks, pins or firing. So it keeps the old tables between any two choices that share both: the V6 60 and 90, the inline twin 360 and 180, the V-twin 45 and 60, the V4 even and uneven. The mend is there: `engine.bankAngle`, `bank`, `pin` and `fireRev` among what it compares.

**Measured, `v6-35-na` picked to 90 degrees:** its own knock table baked, beside the 60's that is kept. The largest difference is at 2,540 rpm near full load: the kept one takes out 2.2 to 2.3 degrees more than the 90 needs (3.31 for 1.00, 4.92 for 2.70), and 1.5 more at a lighter load there. Elsewhere they are within 0.25. The baked cam is the same. On the dyno at six speeds the torque differs by 1.1 Nm at most, of 309. **So on this build a person reads a little too much retard near 2,500 rpm for the half minute of the bake, and I would not expect it to be heard.** The other three pairs are not measured; the twins and the V4 change their firing, so theirs may be larger.
