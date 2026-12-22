# A peak said as its place, in the interface's words (W, first report, 22 Dec 2026)

Documents only: no code is pushed. This is the ruling's point 5 (the queue, "how a speed at peak is read on a flat top").
**Three answers are needed before I build: section 2, (a), (b) and (c).**

What I had: the branch at `ee88d47e`, with C's three host patches, B's `b-absorb-name-notes-029` and `c-peak-place.patch`
applied in a local tree. (C's three and `peakPlace` have since landed: `68d34b28`.) "Measured" means I ran it there. "Read" means the source only. "Judgement" is marked.

## 1. Every place that says or draws a speed at peak

All the interface's places read `DynoTrace::peakTorque()` / `peakPower()` (`ui/app/Workspace.h:206`): the single highest
point, the limiter's points left out. The predicted curve has 16 points from 1000 rpm (or the idle, when higher) to 300 rpm
under the redline, plus one at 100 rpm under it. Its step is 280 to 513 rpm on 28 of the 31 archetypes; the three
slow diesels are 48, 118 and 196. A
DYNO sweep has a point every 10 rad/s (95 rpm); a stepped run has one every 500 rpm.

| # | Place | Says today | Curve | Pinned by |
|---|---|---|---|---|
| 1 | GARAGE's card, `GarageWorkspace.cpp:744` | "at 7421 rpm"; for power still rising at the curve's end, "top of the range" | the card's predicted curve | 9 goldens |
| 2 | GARAGE's pilot card, `GarageView.cpp:530` | the same, but **without** "top of the range" | the same | no golden |
| 3 | GARAGE's card, spoken, `GarageWorkspace.cpp:689` | only ", its peak at the top of the range"; no speed | the same | - |
| 4 | DYNO's header, `DynoWorkspace.cpp:799` | "Nm  at 5250 rpm" beside each big number | the chosen row: a run or predicted | 5 goldens |
| 5 | DYNO's message when a run lands, `:353`, `:731` | "Engine 3 is in: 517 Nm at 5250 rpm, 300 kW at 7000 rpm" | the run | no test found |
| 6 | DYNO's plot, `:1017` | a disc at the highest point, the value over it | every shown row | in 4's goldens |
| 7 | The ribbon, open, `Cockpit.cpp:359`, `:362` | "@ 5250" | predicted; while it is being made, the coarse points | 20 goldens |
| 8 | The ribbon, folded and spoken, `Cockpit.cpp:345` | "517 Nm @ 5250   300 kW @ 7000" | the same | the test reads its ending only |
| 9 | The assistant's `predict_curve`, `assistant/src/Tools.cpp:1256` | `"peakPower": {"kW": 300, "rpm": 7000}` | a private predicted curve | `ToolsTest.cpp:609`, `:961`: the values, not the speeds |

**No change needed:**
- AIR ("PREDICTED PEAK 517 Nm") and DYNO's run list give the value without a speed.
- CAR's "PEAK ... % SLIP" is a tyre's; SCOPE's is a pressure's; VALVES' and ENGINE's are cams'.
- The assistant's `run_dyno` returns points and names no peak.
- `tee-dyno` prints points and names no peak. `tee-validate`'s row is P's patch. `tools/` is frozen in any case.

## 2. What the lead must rule

**(a) The bridge is counted in points, so on the interface's coarse curve it hides the second top.** Measured, straight pipes'
power:

| Grid | Bridge of two points (as ruled) | No bridge |
|---|---|---|
| 48 points, step 111 rpm | "6200 or 5204" | not run |
| the interface's 16, step 347 rpm | **"5150–6400": one top, over a trough 5 % down** | "6200 or 5160" (worked out by hand from the printed points) |

The bridge was ruled on P's validation grids, whose steps are about 145 rpm for the same class of engine, so it spans about 450 rpm there. On the
interface's grid it spans about 1000. On 37 shipped builds (the 31 archetypes and 6 others; 74 curves):

| | one speed | one span | several tops |
|---|---|---|---|
| bridge 2, or 1 | 43 | 28 | 3 |
| bridge 0 | 43 | 22 | 9 |
| **a bridge no wider than 450 rpm** | 43 | 24 | 7 |

Four curves read at both grids, the narrow bridge at 16 points against bridge 2 at 48. The number of tops agrees on three:
straight pipes' power, flat-plane-v8-45's power, rotary-twin-13's torque. It differs on rotary-twin-na-side-port's torque
(two at 16 points, one at 48).
**My recommendation (judgement):** the interface and the assistant pass `peakPlace` a bridge of `450 rpm / the curve's step - 1`,
from 0 to 2. C's function takes `bridge` already, so nothing in it changes. 450 rpm is my reading of P's grid, not a
measured optimum.

**(b) The views cannot call `peakPlace` today.** It lives in `tee_host`, and `tee_ui_app` (the views, the ribbon) does not
link the host; only `tee_ui_build` does. Three ways:
1. **Recommended:** C moves the plain-list `peakPlace` and its structs, unchanged, into a header of their own
   (`host/include/tee/PeakPlace.h`), which `Predict.h` includes. It is arithmetic on two lists. The interface then takes
   that header alone, as it takes `shell/include` today. One definition, no new link. It is C's edit, in `host/`.
2. The host's sources fill the places into `DynoTrace`. Then the demo's curves and the tests have none.
3. Link the host into the views. `ui/` could no longer build alone.

**(c) Where the shared function lives.** I propose two new files, `ui/app/PeakWords.h` and `.cpp`. `ui/app/` is IE-1's.

## 3. The words

- **One speed**, when no point of the curve lies strictly between the span's ends (so the span is no wider than one step):
  "at 4520 rpm", the highest point's own speed, as today.
- **A span**: "at 6600–7850 rpm", its ends to the nearest 50 rpm (P's 6622 to 7847). The points are too far apart for more.
- **Several tops**: "at 6200 or 5160 rpm", the highest first. Each is a speed or a span by the same rule.
- **Power still rising at the curve's end** keeps "top of the range", on the pilot's card too.
- **The peak's value** does not change anywhere. DYNO's disc stays on the highest point, which is the value it labels.
- **Spoken** (accessibility): "6600 to 7850 rpm", with no dash.

Real examples, `tee-dyno --predict` on the interface's own grid:

| | Build | Today | Proposed |
|---|---|---|---|
| Sharp | pushrod-v6-38, power | at 4520 rpm | at 4520 rpm |
| Flat | pushrod-v6-38, torque | at 2760 rpm | at 2450–3050 rpm |
| Flat | straight-six-32-high-rev, torque | at 6360 rpm | at 5900–6800 rpm |
| Two tops | exhausts/straight-pipes, power | at 6200 rpm | at 6200 or 5160 rpm, with (a); at 5150–6400 rpm without it |

**Units.** DYNO follows the chosen unit; the cards and the ribbon always say rpm, whatever is chosen (read), though
`docs/ui/garage.md` says "in the user's units". I would make all of them follow it; at the default nothing moves. In rad/s the
ends round to 5.

**The dash.** The interface has no locale setting (read). The en dash is in the font and is as wide as the hyphen (measured).

**The assistant.** `peakTorque` and `peakPower` keep `Nm`/`kW` and `rpm`, and gain
`"places": [{"from_rpm": 6600, "to_rpm": 7850}]`, the highest first. The note gains: "where `places` is a range or more than
one, the top is flat: give the range, not one speed". **A fault found (read, not run):** its peak does not leave out the
limiter's points, as every other reader does. `peakPlace` on a predicted curve does, so the move cures it.

## 4. How wide, and where it does not fit

Text widths measured with FunkGui's own function. Room worked out from the layout code, not from pictures.

| Place | Room | "at 7700 rpm" | "at 6600–7850 rpm" | "at 6200 or 5160 rpm" |
|---|---|---|---|---|
| GARAGE's card, narrowest (232 px) | 100 px | 64 | 94, fits | **112, does not** |
| The ribbon, open (no "at", no "rpm") | 158 px | fits | 64, fits | 82, fits |
| DYNO's header, smallest window | title 227 px, 277 left today | - | both peaks spans: 217 left, **the title is cut by 10** | worse |
| DYNO's message, smallest window | two lines, 392 px | about 367 | **421, does not** (a run with its fuel's name) | worse |
| The ribbon, folded | **10 px** (30 in a large window) | 156 | 210 | 226 |

- **When it does not fit**, the function tries in order: the whole; without "at" (94 px for two tops, which fits the card);
  each top as its highest point; the first top alone. Never cut in the middle of a number.
- **DYNO's message** drops the run's fuel name first: the row beside it has it.
- **An old fault (worked out from the code, not pictured):** the folded ribbon gives its peaks `rib.w - 330` px, which leaves
  10 to 30, so it can only draw "...". It is not this change's. The line is IE-1's (`AppFrame.cpp:2010`).

## 5. The goldens that will move

Measured with a throwaway prototype in my local tree, since removed: GARAGE and DYNO in one run, the ribbon in another. 179
view tests ran each time; all 179 pass without it. Only the tests that hold these goldens failed. The prototype used a bridge of one point;
the demo's step is 250 rpm, where the 450 rpm rule gives none, so **I will measure the list again on the ruled bridge
before I ask for a push**. The reason is the same for all 34: a peak's speed becomes its place.

- **GARAGE, 9:** `garage.stage`, `garage.large`, `garage.frame.small`, `garage.frame.large` (each with its `.dpi1`), `garage.paper`.
- **DYNO, 5:** `dyno.stage`, `dyno.large` (each with its `.dpi1`), `dyno.paper`.
- **The ribbon, 20:** `frame.` `air`, `car`, `engine`, `exhaust`, `help.dial`, `listen`, `scope`, `tune`, `valves` (each with its
  `.dpi1`), `frame.ribbon`, `frame.ribbon.unsettled`.

A golden is a fingerprint, not text. On the demo's curve the ribbon's power goes from "@ 5000" to "@ 4750–5500" and its
torque stays "@ 4000". I will give each card's old and new words with the patch.

**Not run:** the other `ui` test programs, the picture-only cases, and the whole default tier.

## 6. My file list

| File | Change | Whose |
|---|---|---|
| `ui/app/PeakWords.h`, `.cpp` (new) | the one function | in IE-1's directory: needs the word |
| `ui/CMakeLists.txt` | the include path of the header in (b) 1 | needs the word |
| `ui/views/garage/GarageWorkspace.cpp`, `GarageView.cpp` | 1, 2, 3 | - |
| `ui/views/dyno/DynoWorkspace.cpp` | 4, 5 | - |
| `ui/app/Cockpit.cpp`, lines 337 to 347 and 354 to 362 | 7, 8 | IE-1's: needs the word |
| `assistant/src/Tools.cpp`, lines 1255 to 1272 | 9 | needs the word |
| `tests/ui/views/PeakWordsTests.cpp` (new), `GarageTests.cpp`, `GarageViewTests.cpp`, `DynoTests.cpp`, `FrameTests.cpp`, `tests/assistant/ToolsTest.cpp` | the cases | `FrameTests.cpp` is the frame's: needs the word |
| the 34 goldens above; `docs/ui/garage.md`, `docs/ui/dyno.md` | | - |

Not in it: `ui/views/engine`, `valves`, `exhaust`, `ui/kit`, and everything under `sim/`, `host/`, `tools/`, `content/`.

**Order proposed:** the function and its tests first, moving no golden; then GARAGE, DYNO, the ribbon and the assistant, a commit
each, so each commit moves only its own goldens.
