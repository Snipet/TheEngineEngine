# INSP-1: the inspector builds its page directly (23 Dec 2026)

**State, 23 Dec, 20:20 UTC: STEPS 1 TO 5 ARE ON THE BRANCH**, each on the lead's word by name, the same patches by patch-id: 1 since 15:29
(`f1c2a2d6`); 2 and its case since 17:25 (`cc28ec4a`, `5fe35cf5`); 3 and its case since 18:54 (`b80c5ae6`, `3840ec75`); 4 and its case since 19:26
(`bddc3f3a`, `73929084`); 5 and its two cases right after it (`785cd4eb`, `07f178f3`, `b3323aa5`). Every page's rows are now built directly; the
hidden panel and its text are still made, until step 6. That tip is the lead's candidate for `main`: nothing of mine under `ui/` goes above it
before the lead's word. Step 6, the cases that go before it, and step 7 are filed for the next round.

The task is [fg-phase2-proposal.md](../plan/fg-phase2-proposal.md) section 9 item 2: the right-hand parameter page stops writing `.gui`
text at run time only to read it back. What a person sees and can do does not change.

Base of every patch: `bca3e6a5` with IE-1's `ie1-page-keys` (e9d02157) and `ie1-wheel-rest` (dd4404e1) applied on top. Both are on the
branch since; steps 1 to 7 apply in order on the tip of 14:11 (applied there, not built). The line numbers in the plan are of that tree. Every figure is MEASURED (Linux container, 4 cores, dev preset), READ (in the
code) or JUDGEMENT.

## Filed

| # | `patches/` | sha256 | Whole dev tier | Nightly run | Breaks |
|---|---|---|---|---|---|
| 1 | `insp1-page-outline.patch` | `57dabd15b8114bf6d396aadec239a1efdf3a23ac6ba93d47f78ddbdfe0b5a1d2` | 1007 of 1007, 1552 s | none: nothing calls it | eleven, below |
| 2 | `insp1-generated.patch` | `b705b939a7494b03f2c2d55b89e7fcaa71977823a7a4081e770a341dbc54ae80` | 1007 of 1007, 1850 s | none yet: with step 6 | three, below |
| 2b | `insp1-tables-case.patch` | `d1bb14a63dcb3c14c4eb2dc1632a0ecf21a93bb8024a8983a10ecd55de2a6503` | 1035 of 1035, 2859 s (with 2) | none | two, below |
| 3 | `insp1-four-pages.patch` | `408f3e37ebc997e1b89e6d5c18da50cc3efa931810c1d4042006405470ee8180` | 1008 of 1008, 1890 s | none | two, below |
| 3b | `insp1-four-pages-case.patch` | `9ab0fc3bcfcc20c3e6c8b5473ce5280e8389274cc51cfd781d20eeb25e3d6c9e` | 1036 of 1036, 1603 s (with 3) | none | five, below |
| 4 | `insp1-sections.patch` | `068b27c01217853a46467af79e95e13f9e7bb4ec8194624bedb9b08fa3e2a685` | 1008 of 1008, 1022 s | none | five, below |
| 4b | `insp1-sections-case.patch` | `d70787030c47d8390c92e179ee6d7ff52713fb2c4508b83f4c3e9ce7f95870a4` | 1036 of 1036, 917 s (with 4) | none | five, below |
| 5 | `insp1-engine.patch` | `dcd9e6a2745dbd78d332f37f1476da684708397ab5dae47dfacce8e9997af6bc` | 1008 of 1008, 1051 s | none | three, below |
| 5c | `insp1-own-cases.patch` | `b9e2b12003b38fcc05e0d6774aa0db625ba470d825efe608a1e9a23a52e2b648` | with 5d | none | two, below |
| 5d | `insp1-engine-case.patch` | `2795c8530104bd972a6b8f243fab4c000e5ecbabcfbf4a31f081ac46b78d5256` | 1036 of 1036, 921 s (with 5 and 5c) | none | four, below |
| 6a | `insp1-rows-cases.patch` | `184988cad8b7ea7e4ae16b96d3314068be211e78a5ecc13fdf799a2af015a7ba` | 1041 of 1041, 1340 s | with 6 | with 6 |
| 6 | `insp1-no-text.patch` | `759472eaa58a5a4fcdb3a3a13a940c506609df987b5835af6c1d615e5c35a5b4` (was 18bcf0e6, 78e22f08; see below) | 1043 of 1043, 1799 s | 26 of 26 `ui` | below |
| 7 | `insp1-five-rows.patch` | `e74e9d0c4b8b8edefa45ec85a3e2059fe1e1718a5f423edf002c829adcabfeaf` (was 6b66f88f, 836380c8; see below) | 1043 of 1043, 1022 s | none | below |
| 8a | `insp1-one-closer.patch` | `9f3a682100c9e29b45995afd984e0beedd6e1318aced875c439bb4770384d066` | 1044 of 1044, 1014 s | 26 of 26 `ui`; window 18 of 18 | below |

### 1, `insp1-page-outline`

The builder for generated pages, `outline::ofFields` and `outline::page`, in `ui/kit/inspect/Outline.*`. Nothing calls it. Three cases in an
entry of their own, `ui.build.outline`, compare it entry for entry, every member, with the page read back from today's text:

- `build.outline.selections`: all 686 paths of the Spec that select something, with a title and without: 1,380 pages.
- `build.outline.generated`: the generated pages of all 306 shipped builds, their notes and absent lines among them. The fields are the
  Spec's whatever the build, so a page already met is not read again: 109 different of 2,749.
- `build.outline.corners`: each length at its limit, one over it, and a two-byte letter across the cut; double quotes, a new line, a
  backslash, no words, no labels, a field twice, two headings alike once cut.

**What the two sides share, where a fault would not show:** `cutText`, `upper`, `arrayElements`, `arrayAsTable`, and the reader's limits.

**Broken once each, all caught:** tables left in their places; a heading at each section; an array at each element; no cut; a cut inside a
letter; a double quote kept; a field twice; an empty heading kept; an absent line of a shown field; absent lines in their places; entries of
no words kept. **The first form of the case missed one:** the cut inside a letter, because my string put the letter elsewhere; mended.

**VER-E's read (GO):** 14 of its 15 breaks caught. The rule no case held, that a field a table has shown is not shown again after it, is held
from step 4 on (its three pages are in `build.outline.corners`; broken once and caught).

**Where the two differ, by reading; no page has either:** a text that ends in a backslash; a note or a reason with a double quote or a new line,
which today's text takes in raw.

**Not run:** macOS, Windows, the application's tree.

### 2, `insp1-generated`

The frame's generated pages (a section's, a selection's, each table's) carry their outline, and their rows are made over it. The panel hidden
under them is still made, and a workspace's own page is still read back. `build.outline.generated` now compares the frame's own pages, all of
them, and the pages of every path selected (706). **Broken on step 5's tree, whose generated pages are made by the same lines, all caught:** the
notes left out; the absent lines left out; a selection's page with a title.

### 2b, `insp1-tables-case` (tests only; lands in one push with 2, the lead's ruling)

`openTable()` picks a table's page and `makeInspector()` makes it; no case held either.

- `build.outline.tables`: the row of every table on every page of rows, with one's own engine and with TUNE at four selections: 26 rows, 15
  pages. The page that comes has that table's fields and title, and back returns. **VER-E's break** (any table's page taken) fails 23 checks.
- `frame.table.own`: a page made for the case, with two arrays of five. Both breaks fail it.

**The lead's break** (a table's page made from its first field alone) fails nothing on the real Spec, because it changes nothing there: over the
306 builds' pages, 3,392 tables, the page is the same either way (measured). A map or a curve has one field, and a long array is told whole by any
of its elements. Only a short array shown as a table is not, and no shipped page has one: hence the made page.

### ASan (the `asan` preset, from 23 Dec on every step)

Steps 1, 2 and 2b on 94d1a34d: **483 of 483, no `ERROR: AddressSanitizer` line.** My first runs, 2 and 3 on e11d1921, each had one: IE-1's settings case,
mended since by 028a81d9. Step 3 on 94d1a34d: 484 of 484, no such line; step 4: 484 of 484, none; step 5: 484 of 484, none. With their cases: 3 and 3b, 484 of 484, none; 4 and 4b, 484 of 484, none; 5, 5c and 5d, 484 of 484, none; 6a, 489 of 489, none; 6 and 7 as first filed, 490 of 490, none; as they are now, 491 of 491, none; 8a, 492 of 492, none. The new cases read for the same shape (a reference to the frame kept over a rig's reset): none.

### 3, `insp1-four-pages`; 4, `insp1-sections`; 5, `insp1-engine`

The workspaces' own pages: EXHAUST, CAR, AIR and TUNE; then LISTEN and VALVES; then ENGINE. Each gives its outline and its text from one
description. In 4, `PageText.h` holds that description (`pages::Page`), and results, actions and words are entries, no longer pieces of text.
In 5, `asTheTextHadRoom` is the one line that keeps the five rows out until step 7.

- `build.outline.own`: all 306 builds, all that each stage can select; TUNE's maps pressed on its stage.
- `build.outline.edited`: each choice, switch and count of four builds (a car's, a two-stroke, a diesel, a bike) at up to three values, then
  the units. Fields of the exhaust, the boost, the intake and the surroundings are not tried: the pages met are the same 256 with them and without.
- `frame.outline.demo`: the demo's document, with a map alone on its page; from 5 on, ENGINE's amber lines and a refused layout.
- `build.outline.room` (5): the five two-strokes name 69 fields and lack exactly the five.

**Broken once each, all caught.** 3: a page without its title; TUNE's page with the map's field for the switch. 4: LISTEN's page as a generated
one; VALVES' without its absent lines; an action's help cut as a label; a result of no value kept; a table's fields not counted as shown. 5: ENGINE's
without its amber lines; room for 63; room for all.

### 5c, `insp1-own-cases` (tests only, over 5)

**VER-E's find on 3 to 5:** a page's outline and its text are made from one description, so what that loses they lose together, and the comparison
agrees. Two breaks failed nothing: ENGINE's page of one's own engine keeping one of its four arrays, and every cylinder chosen showing the first
one's fields. `build.outline.holds` says by path what the pages hold: those four arrays, three of the cylinders, and one page each of VALVES,
EXHAUST, CAR, AIR and LISTEN. Both breaks fail it. Its head lists the pages it does not state. (Filed again 17:19 for that list alone; 69ee9e3a before.) The dump of old and new pages (24,943, the same) says the code is right; it guards nothing later.

### 3b, `insp1-four-pages-case`; 4b, `insp1-sections-case`; 5d, `insp1-engine-case` (tests only, the lead's rulings of 17:50 and 17:58)

**The lead's break:** VALVES' two cams exchanged on its timing page failed nothing, for the reason above. So the pages made from a shared
description are said by path, whole: their sections in order, fields, notes, results, actions, absent lines (`PagesSaid.h`, a line a section).

- `build.outline.parts` (3b): EXHAUST, CAR, AIR and TUNE, every part their stages can select, 65 pages: a two-stroke's pipe, a motorcycle's parts and
  TUNE's maps among them. **Broken, all caught:** a field dropped from AIR's list, and from CAR's; a motorcycle shown a car's parts; a tail given the
  other side's length; TUNE's page without its switch.
- `build.outline.valves`: every page, 29 states: the lab, two stages with either running, free valves, the Reference model, a rotary, a
  two-stroke. **Broken, all caught:** the lead's; the running stage not first; a two-stroke's sections exchanged; the rotary's note lost.
- `build.outline.listen`: LISTEN's page under both models. **Broken, caught:** ROOM moved first.
- `build.outline.engine`: every page for the list's engine (and with the physical burn), one's own sized either way, a two-stroke and both rotaries;
  and on the whole page each of ENGINE's fields shown or said absent, once. **Broken, all caught:** a section moved; the wrong button lit; an absent
  line lost; an action lost.

Written out in the test, no golden file: a page is one short line a section, and a change to it is then read in the same patch that makes it.
**Not said by path:** ENGINE's amber lines (`engine.refused` and `engine.warnings` read them in the text), the words of a result or of an absent
field's reason, and the frame's generated pages (`build.outline.generated`). 4b and 5d were filed again for 3b, which brings `PagesSaid.h` first
(e823e6f9 and fadf71e8 before: void).

**VER-E: GO on the three** (18:18; every expected line held against the source; its own breaks all caught). **Its LOW, older than this package:** seven names
in the workspaces' lists are in no Spec: `intake.filter`, `intake.throttle`, `intake.plenum`, `intake.runner`, `boost.wastegateSpring`,
`car.tractionControl`, `exhaust.cat`. All seven are fields of the demo's document (`ui/app/Demo.cpp`), which the views' tests run on, and a page skips
a name its document lacks. So they show nothing in the application, and taking them out would change the demo's pages. Left as they are.

**The time of `ui.build.outline`:** 46 s with steps 1 to 7 and all its cases (the rule: 90), its longest case 23 s (30); beside one light run.

### 6a, `insp1-rows-cases`; 6, `insp1-no-text`

6a is tests only and goes first: a case for each thing the frame did by the panel hidden under the rows, green while that panel is still made. 6 stops
making it. In the application (the tree of 6 on 94d1a34d): it builds, window tests 18 of 18, all 26 nightly `ui` entries.

**The hidden panel's users, each broken on step 6 itself:**

| User | Broken how | What fails |
|---|---|---|
| `showInspectorPage()`, `openChat()` (`letGo()`) | not letting go of the page, no burst closed, and `Panes::set()` closing nothing: all three together | `frame.rows.left`, 21 checks. Any one or two of them: nothing, since each closes the gesture; `letGo()` goes in 8a |
| `frameKey()` | the rows' own key out | `frame.rows.drawn` |
| `frameKey()`, `showInspectorPage()` | asking `inspector()` under rows, which would make the panel | `frame.rows.notext` |
| `setKeyReleases()` | passing no panel; a panel made again without them | `frame.rows.keys` |
| `inspectorValueRect()` | falling through to a panel under the rows | `frame.rows.rect` |
| `placeInspector()` | a panel not laid out again | `frame.rows.table` |
| `attached()` | a panel made before the host left without it | `frame.rows.table` |
| `keysLost()` | its loop over the panels was a second teller: taken out of step 6 (the lead's word, 20:21). What tells the page now, `Panes::keysLost()`: out, or going past a panel | `frame.rows.tablekeys` |

**Refiled at 20:23, the loop out.** `Panes::keysLost()` tells the page shown. A page not shown holds nothing, since three places let go of it as it is
left. `frame.rows.tablekeys` is new and states both: a table's burst from the controller, closed when the keyboard goes, with the pointer down too
(there `closeBursts()` does nothing, so the pane alone does it), and closed when the page is left (fails with the three closers of leaving out together).

**Refiled at 22:18, one case more** (VER-E's find). `makePanel()` gives the panel the window's host; without that a table's page made after the host takes no drag,
and no `ui.` entry failed. `frame.rows.table` now drags on such a page too, and fails with the line out. `ui/` is unchanged.

`frame.rows.table` is new since the plan: the breaks of `placeInspector()` and `attached()` passed the whole view suite before it.

**That no text is written for rows:** `frame.rows.notext`: a workspace's own page made, shown, remade, searched, wheeled, turned and covered, its text asked for 0
times; over the whole rail 13 pages of rows without a panel, 6 pages without rows each with one. Broken: a panel made under rows; the text asked for
beside an outline; the constructor asking for it. All caught. "No text" is said of pages shown as rows only: the three kinds still shown as a panel (ruling 3) are listed below. From here on a generated page's text is written from its outline, so
`build.outline.generated` also holds its notes and absent lines to what the workspace says (broken three ways, caught).

### 7, `insp1-five-rows`

The line that kept the five out goes. `build.outline.room` holds that every field the page names has a row, that the five come into view, take the keyboard
and are found by the search, on the five two-strokes; `build.outline.engine` states them in their places. Broken: the 64 kept. No golden moves.

**Refiled at 22:18** (VER-E's find). A two-stroke of one's own with no bore and stroke set has 71 fields and lacked seven, not five: `tsConeSteps` and
`tsChamber` too. They come back as well; `build.outline.engine` states that page and counts its 71. Broken: the 64 kept for that page alone; caught.

### 8a, `insp1-one-closer`

After 7, on the lead's ruling and VER-E's measure (3,000 page turns). `letGo()`, of step 6, made the two calls `Panes::set()` makes on the same page a moment
later: it goes. `closeInspectorBursts()` stays in `showInspectorPage()` and `openChat()`: the part's card is over the stage and no pane, so nothing else
closes a burst on it. `frame.rows.card`, new, shows both: a part's card open, its value wheeled, the page turned, and the chat opened.

| Out | What fails |
|---|---|
| `Panes::set()`'s `closeGestures()` | `frame.rows.left` |
| `closeInspectorBursts()` in `showInspectorPage()` | `frame.rows.card`, the page turned (`frame.rows.left` stays green: `Panes::set()` has the rows) |
| `closeInspectorBursts()` in `openChat()` | `frame.rows.card`, the chat |

## Pages that will still go through text after step 6

"No text at run time" means: none for a page shown as **rows**. These are shown as a panel and are still made from `.gui` text:

- a table alone: each map and curve, and each array of 9 to 16 elements (BANK, CRANK PIN and the like), on its own page;
- TUNE's chosen map where it has no formula switch;
- a page that is only a note that there is nothing to set;
- the page of a workspace that gives a text and no outline: none of ours, one of the tests'.

## The three rulings (asked 12:31, given 12:37: all as recommended)

1. **Five rows are missing from ENGINE's page on a two-stroke today, because of the text.** MEASURED: the page names 69 fields and a
   `.gui` panel takes 64 (`kMaxControls`), so `engine.wallHeat` and the four of the silencer (`engine.tsSilencer`, `...Len`, `...Diam`,
   `...Pack`) have no row, and a search does not find them there. It is so on the five shipped two-stroke engines and on no other of 306
   builds. An outline built directly has no such limit, so the rows would appear.
   **Ruled:** they stay out exactly as today through step 6 (one named line, with a case), and
   step 7, `insp1-five-rows`, shows them. The five builds: `engines/two-stroke-kart`, `-mx125`, `-road-twin`, `-triple`, `-utility`.
2. **The tests read the text.** READ: 11 test files call `inspectorPage()` as a string or write one of their own, and the
   frame's cases use `inspector()`, the panel hidden under the rows. "Every existing test passes unchanged" and "the text is deleted" cannot
   both hold. **Ruled:** the application stops calling the text functions; they stay for the tests, from the same description of
   the page as the outline. Step 8, ordered: the tests move onto the outline and the text functions go, after step 6 has stood through one
   long run. Two cases go with it: `frame.rows.rect` to hold that the rectangle is the value's box and not its row's (the lead's break of 6a passed it;
   twelve other cases caught it), and one for `Panes::set()`'s `pointerExit()`: a page left with the pointer over a row and come back to shows no hover
   (VER-E).
3. **A page shown as a panel keeps its text:** a map or a curve alone, and a page that is only a note. The proposal says so of the
   table page ("stays a `FieldPage` for now"). So "no text at run time" means: none for a page shown as rows. **Ruled:** yes.

## What writes the text today, and who reads it (READ)

| Writer | Where | What it adds |
|---|---|---|
| `pageGui()` | `ui/kit/bind/Binding.cpp`; called from `AppFrame::makeInspector` for a section's pages, a selection's pages, each table's page, and a table found inside a workspace's own page | headings, controls, tables |
| `withNotes()` | `ui/app/AppFrame.cpp`, top of the file | a section's notes, in lines of 46 characters |
| the `absent` lines | the `generated` lambda in `makeInspector` | fields this build does not read, with the reason |
| EXHAUST, CAR, AIR | their `inspectorPage()`; pick fields, call `pageGui()` | a title |
| TUNE | `TuneWorkspace.cpp:297` | its own text: a switch and a map |
| LISTEN, VALVES | through `pages::page()`, `ui/views/engine/PageText.h` | sections, notes, warnings, words, absent lines |
| ENGINE | `sidebarPage()`, `EngineSidebar.cpp:655`, and amber lines put in by `EngineWorkspace.cpp` | the above, results and actions |

**Who reads it back:** a `FieldPage` is made from the text for every page (`AppFrame.cpp:930`), and `outlineOf(page, doc)` reads its
parse for `RowsPage::over`, `heldAlone`, `openTable` and `fieldsNotRead()`. `fieldsShown()` reads the hidden panel's parameters. The
frame's constructor also searches each workspace's text for the word `auto`; no workspace writes it.

## What `outlineOf(doc, fields)` lacks

| Difference from the page today | Which pages |
|---|---|
| A title given by the caller; a heading per group only (it also makes one when the section changes) | EXHAUST, CAR, AIR |
| Tables after a group's other fields (it leaves them in place) | generated, AIR |
| Notes, `absent` lines (last, once each, never for a field that is shown) | generated |
| Results, actions, words, amber lines | ENGINE, VALVES |
| Sections in the page's own order; a field named twice shown once; an empty section left out | LISTEN, VALVES, ENGINE |
| The reader's cuts: a heading at 24 characters, a label 48, a reason 160, a help 240; a double quote read as a single one | all |
| A missing array title's stand-in | generated |

The split at 60 is `splitPages()`, which works on fields and stays as it is. `outlineOf(doc, fields)` also orders the search's answers, so I
do not change it: the page's builder is a new function beside it.

## The steps: each its own patch, in this order

| # | Patch | What | Its own test |
|---|---|---|---|
| 1 | `insp1-page-outline` | The builder for generated pages, in `ui/kit/inspect/Outline.*`. Nothing calls it yet | New `build.page.outline`: for every shipped build, the direct outline equals the one read back from today's text, entry for entry; the full list of selections as a nightly |
| 2 | `insp1-generated` | The frame makes its generated pages' rows from it. The hidden panel is still made | The same case, now over the frame's pages |
| 3 | `insp1-four-pages` | `Workspace::inspectorOutline()`; EXHAUST, CAR, AIR and TUNE give one | The case covers their selections |
| 4 | `insp1-sections` | `PageText.h`'s sections give an outline as well as text: LISTEN, VALVES | The same, with the valve models, free valves and a two-stroke |
| 5 | `insp1-engine` | ENGINE's results and actions become entries, not strings; the limit of 64 kept by name | The same, listed, own, rotary and two-stroke; the five rows held out |
| 6 | `insp1-no-text` | The hidden panel is no longer made; `inspector()` makes it when a test asks. The text stops here | A workspace that counts calls of its `inspectorPage()`: 0 while its rows are shown, remade, searched and wheeled |
| 7 | `insp1-five-rows` | The five rows shown (ruling 1) | The five have rows and the search finds them |
| 8 | not named yet | The tests on the outline, the text functions deleted (ruling 2); after step 6 has stood through a long run | |

Until step 6 both routes run side by side, so each step can be taken back alone. Steps 1 to 5 change what makes the page and nothing
a person could see.

## What stands guard

- **Every step:** the comparison above; all of `ui.*`; the whole dev tier; lint. A break of each new case, seen to fail.
- **Goldens, none remade:** the whole-frame ones (`frame.<workspace>`, `<workspace>.frame.*`, `frame.help.dial`, and the rest that draw
  the inspector).
- **2:** `frame.workspaces`, `frame.select`, `frame.inspector.omitreason`, `.notread`, `build.frame`, `build.rows`, `build.rows.table`,
  `build.tune.rows.page`.
- **3, 4:** `exhaust.inspector`, `car.select`, `tune.inspector`, `valves.inspector`, `build.valves.camdial`; AIR's and LISTEN's cases.
- **5:** `build.engine.*`, `engine.inspector`, `engine.refused`, `frame.inspector.action`, `.press`.
- **6, the wheel, the keys and a gesture:** IE-1's nine `build.page.stands.*`, `build.page.held*`, `build.burst.table`,
  `build.table.left`, `build.row.remade`, `frame.idle`, `frame.f6`, `frame.keys.*`, `frame.undo.*`; the application's window tests.
- **Nightly, on purpose:** `build.rows.pictures`, `build.rows.focus.pictures`, `build.inspect.pictures`, `ui.build.reverse`.

## What is deleted, and when

- **Step 6:** `withNotes()`, the `absent` text and the `auto` search in the frame.
- **Later, on your word (ruling 2):** the seven `inspectorPage()`s, `sidebarPage()`, `pages::page()`, the made-on-demand `inspector()`.
- **Not deleted:** `pageGui()` and `outlineOf(page, doc)`, while the table page and the tests use them.

## What could go wrong

- **A page differs in a corner no build shows.** The comparison cannot see it, so I take the cuts and the quotes from the reader's
  code and give each a case made for it.
- **A row, a fold or a page is not found again after a remake.** They are found by field, heading text and page title, so those stay
  the same to the letter.
- **Corrected, 23 Dec, by measuring:** the gesture half of the next point is not so by itself. `Panes::set()` also closes a pane that leaves,
  so three things close a gesture when a page is turned and any one is enough; `frame.rows.left` fails only with all three gone.
- **Step 6 is the risky one.** `showInspectorPage()` closes the rows' gestures only inside "if there is a hidden panel"
  (`AppFrame.cpp:1267`): dropping the panel without mending that would leave a gesture open. The frame's draw key also mixes the
  hidden panel's items, so a needed redraw could be lost. Both get a case.
- **A test's workspace that gives only text** (`frame.inspector.action`'s) must still work: with no outline, the frame takes the text
  route as now.
- **A returned temporary looped over** (this morning's Windows lesson): every returned page is kept in a name; I look for the shape
  before each filing.

## What IE-1 relies on (its answer, 12:04 UTC, READ by it)

- The old rows live until `makeInspector()`: their place, focus and keys are taken before it. The bursts are closed first, which keeps a
  roll of the wheel one step of undo.
- `inspectorMade_` moves whenever the `RowsPage`s are other ones, and `arrange()` follows with the rows placed.
- Titles, field indexes, action ids and heading texts as they are; a field on one row of a page only.
- `inspectorPageCount()`, `inspectorTitle(p)`, and `inspectorRows() == nullptr` for a table's page, stay.
- Its cases do not need the hidden panel. Besides the places named above, `setKeyReleases()`, `keysLost()`, `openChat()` and
  `inspectorValueRect()` use it: step 6 goes through each.
- It files nothing more in `makeInspector()` or `RowsPage.*` today. **My check for its part at every step:** the group `build.page.` and
  `ui.inspect.wheel`.

## What I do not touch

`FieldInspector.*`; how a page stands again, waits for the pointer or is held under a gesture (IE-1's); the handles and the wheel's
rule (IE-2's); the table page; the look; `ui/kit/gui`; any screen's conversion; FunkGui, `host/`, `app/`, `shell/`, `sim/`. The page
gains nothing new: the owner means to move away from it.

## Measured for this plan

A scratch case (not in the repository) walked the frame's pages: 306 builds with nothing selected, and 972 selections on each of five
of them (both `v8.json`, `first`, `diesel-v8-truck`, `bike-small-single`): 78,580 pages, 57,108 shown as rows and 21,472 as panels. The
reader had something to say of 5: the kart, the mx125, the road twin, the triple and the utility two-strokes. No field's path passes the reader's 31 characters and no group's name its 24. **Not covered:**
selections on a rotary, a two-stroke or an own engine; the demo's document; macOS; Windows.

**The base is green:** `ui.*` without the nightly entries, 477 entries: 476 passed in one run; `ui.pilot.smoke` had no program to run, since
I had not built `tee-pilot`, and passed once it was built. Not run on this base: the rest of the dev tier, the application, the window tests.
