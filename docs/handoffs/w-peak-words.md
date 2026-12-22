# A peak said as its place, in the interface's words (W, 22 Dec 2026)

The ruling's point 5 (the queue, "how a speed at peak is read on a flat top"), on the lead's word of 11:26 and 11:28 UTC.
"Measured" means I ran it, "read" means the source only, "judgement" is marked.

**State (14:47 UTC by `date -u`):** filed as `patches/w-peak-words.patch`, five commits over C's `f58bfcf4` (`tee/PeakPlace.h`), by `git am`; sha256
`028495f1582f64783aeee66bb759407a100b2b8b00d77a8a7575fd9a5764144e`. **On the branch, on the lead's word: `0fce6a23..d7eb2ebc`** (`fb90e987` the function, `17503ecd` GARAGE, `aa813373` DYNO, `2bc57446` the ribbon, `d7eb2ebc` the assistant); its code is the tree of the 809 below. CI is not read yet.

| Filing (sha256) | What it is | Read by |
|---|---|---|
| `d4a67ce5…` | the first, before C's header landed | VER-F: GO, 807 of 807 in a stack, exactly the 34 goldens |
| `b9605bb4…` | over C's `f58bfcf4`; two cases more (the open ribbon's drawn words; a card in rad/s) | the runs in the table below |
| **`028495f1…`** | the same code; the cases for VER-F's two breaks that failed no test (the ribbon's words, or a card's, given more room than they have) | VER-F: the GO covers it (88 view cases run on it). Each commit alone: no warning, the 198 view tests, its own cases. **The whole default tier over IE-1's eight as filed: "100% tests passed, 0 tests failed out of 809"**, no warning, lint ok (650 sources) |


| Measured, on `b9605bb4…` | Result |
|---|---|
| The whole default tier over C's real header, on the branch's code of `a2c8a9a2` | "100% tests passed, 0 tests failed out of 788"; build no warning, lint ok (642 sources) |
| The nightly cases that cover a curve's peak: `GarageLibraryTest.cpp:216`; `shell.app.cases.nightly` (with `GarageCurveTest.cpp:209`, `:223`); `shell.app.pilot.bake` | 3 entries of 3 pass over the real header |
| The application's tree (`TEE_BUILD_APP=ON`, release, Linux) | builds, 1,609 steps; 71 warnings, all bgfx's, none in our code. Not started in a window |
| The patch on the branch's newest tip: the interface's, the assistant's and the peak's cases | on `25ab839f`: applies with no conflict, build no warning, lint ok (643 sources), 398 of 398. The whole tier was not run again there |
| Over IE-1's eight patches as filed (they land first) | no file in both sets, no conflict, no warning, lint ok (650 sources), the same cases 411 of 411 |

Earlier, over a local copy of the header: 773 of 773 at 530 rpm, 774 of 774 at 540; nothing differs between the two widths, neither the 84 curves' words nor
the 34 goldens; before the refiling each of the five commits alone builds with no warning and passes its own cases.

The commits: the shared function; GARAGE; DYNO; the ribbon; the assistant. Each moves only its own goldens.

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

## 2. The rule

**Where a peak is** is the host's `peakPlace`, for every reader. The interface and the assistant pass it these:
- **The share:** 2 %, as ruled.
- **The bridge is a width, 540 rpm**, not a count of points: `peakBridge(speeds)` is 540 rpm over the curve's median step, less one,
  held to 0 to 2.

**Why a width.** The ruling's "two points" was measured on the validation's fine grids, 144 to 176 rpm a step. On the interface's
16 points it spans about 1000 rpm and hides a second top. Measured, straight pipes' power: "6200 or 5204" at 48 points;
at 16 points one top, 5150 to 6400, over a trough 5 % down.

**Why 540** (C's caution, the lead's ruling of 11:53). It is three steps of 180 rpm, and the widest fine grid's step is 176, so it is a bridge of two on all
of them. 450 gave one on any step over 150; 530 gives two at 176, but by 2 rpm only. On the interface's grid 450, 530 and 540 read
the same on all 84 curves measured (42 shipped builds).

| 84 curves at the interface's 16 points | curves given this bridge |
|---|---|
| none | 70 |
| one (the seven diesels have all the steps under 200 rpm) | 2 |
| two | 12 |

**Read at both grids** (16 points against 48):

| Curve | 16 points | 48 points | The number of tops |
|---|---|---|---|
| straight pipes, power | 6200 or 5160 | 6200 or 5204 | agrees |
| flat-plane-v8-45, power | 8700 or 7673 | 8550–8900 or 7553 | agrees |
| rotary-twin-13, torque | 2340 or 3680 | 3400–5000 or 2150–2850 | agrees; the order swaps |
| **rotary-twin-na-side-port, torque** | 6650–8700 or 5107 | 5260 | **still differs** |

The side-port rotary's torque is flat within about 2.3 % from 5100 to 8700 rpm, so which points are inside 2 % is each grid's choice.

**The validation's count and this width are the same rule on its fine grids.** They differ on its nine-step boosted rows, 600 to 700 rpm
apart: there the width would bridge nothing, while the validation keeps the two points it was ruled and measured on, because
a boosted engine's plateau is read whole there. That is P's page, and this work does not change it.

## 3. The words

| The top | Said | Real example (the interface's own grid) | Before |
|---|---|---|---|
| no wider than the curve's step | "at 4520 rpm" | pushrod-v6-38, power | at 4520 rpm |
| flat | "at 5900–6800 rpm", ends to the nearest 50 | straight-six-32-high-rev, torque | at 6360 rpm |
| two tops, the highest first | "6200 or 5160 rpm" | exhausts/straight-pipes, power | at 6200 rpm |
| power still rising at the curve's end | "top of the range" | GARAGE's card only, as before | the same |

"No wider than the step" means no point of the curve lies strictly between the top's ends.

**Two tops: one form everywhere. The two candidates, in the narrowest card** (100 px for the words; the narrowest a real window gives is 101,
at 2560 px wide; 111 at 1280 and at 1600):

| Candidate | In GARAGE's card | In DYNO's sentence | Width |
|---|---|---|---|
| with a stroke | POWER 250 kW / at 6200 / 5160 rpm | "Engine 1 is in: 498 Nm at 2050–4100 rpm; 250 kW at 6200 / 5160 rpm" | **106 px: does not fit** |
| **without "at"** | POWER 250 kW / 6200 or 5160 rpm | "Engine 1 is in: 498 Nm at 2050–4100 rpm; 250 kW, 6200 or 5160 rpm" | **94 px: fits** |

**Ruled (the lead, 11:41): the second, in every place**, as built. The owner is shown it as a choice (`ie2-handle.md`'s list). It fits, and "or" cannot be read as a ratio. In a sentence a comma takes the
place of "at", so the two peaks are parted by a semicolon.

**Less room:** each top as its highest point; then the first top alone; then its highest point. Always whole, never cut. Two tops
that are ranges (153 px) take the second form on a narrow card, and so does a superbike's "at 13250–14500 rpm" (106 px).

**The unit** is the person's own for rotation, everywhere: the cards and the ribbon said rpm whatever was chosen. In rad/s the ends
go to the nearest 5. The ribbon still leaves "rpm" out, as before, and names any other unit.

**Two words of DYNO's that are not a peak's** change too, because the places are wider. Both are part of the intended change:

| | Before | Now | When | Which golden shows it |
|---|---|---|---|---|
| The stage's title | cut through a letter where the room ran out | "TORQUE AND POWER", whole | only in the smallest window (1100 x 700), and only when both places are long, as straight pipes' are. Whole at 1280 x 800, 1366 x 768, 1440 x 900, 1600 x 1000, 1920 x 1080 and 2560 x 1440 (measured, straight pipes' curve, with the longest run name "Engine 1, Regular (87)" too) | none: `dyno.stage` is that window, but the demo's torque is one speed, so its title stays whole. The case `ui.peak.dyno` holds it |
| The message when a run lands | "Engine 1, Regular (87) is in: ..." | "Engine 1 is in: ..." | every window, when the run is named with its fuel | none: the goldens' run has no fuel in its name. `ui.peak.dyno` holds it |

- **Nothing is lost with the fuel.** The landed run is the selected one, so its whole name with the fuel is in the header, left of the peaks, and in its row
  under CURVES AND RUNS. A stepped run's row also says "walls settled" and may then cut the name at a word; the header does not.
- The message parts its two peaks with a semicolon, not a comma; DYNO's five goldens show that.
- Where two lines hold no more, the message says each place by its highest point alone; the header has the places whole.

**The assistant's `predict_curve`:** `peakTorque` and `peakPower` keep their value and `rpm`, and gain `places`, the highest first:
`{"from_rpm": 5900, "to_rpm": 6800}` or `{"rpm": 4520}`. The note tells Claude to give a range, or both tops, and not one speed.
**Its fault is cured:** the limiter's points are no longer read as the engine's peak.

## 4. The goldens: 34, no other moved

Measured again on the ruled bridge: the same 34 as in the first report. The reason for all: a peak's speed becomes its place. In each, the text's
fingerprint and count move; in DYNO's five the geometry does too, because the row's line sample sits left of the wider words.

- **DYNO, 5** (`dyno.stage`, `dyno.large`, each with `.dpi1`; `dyno.paper`): PEAK POWER "at 5000 rpm" to "at 4750–5500 rpm". Torque
  stays "at 4000 rpm".
- **The ribbon, 20** (`frame.` `air`, `car`, `engine`, `exhaust`, `help.dial`, `listen`, `scope`, `tune`, `valves`, each with `.dpi1`;
  `frame.ribbon`, `frame.ribbon.unsettled`): power "@ 5000" to "@ 4750–5500". Torque stays "@ 4000".
- **GARAGE, 9** (`garage.stage`, `garage.large`, `garage.frame.small`, `garage.frame.large`, each with `.dpi1`; `garage.paper`): the cards
  in view, of these:

| Card | Torque, old to new (rpm) | Power, old to new (rpm) |
|---|---|---|
| Street V8 | at 3750, stays | at 5500 to 5000–6000 |
| Hot Six | at 3750 to 3750–4250 | at 5750 to 5250–6250 |
| Rally Four | at 3750 to 3750–4250 | at 5750 to 5500–6250 |
| Big Block | at 4500 to 3750–5000 | at 6250 to 5750–6500 |
| Grand Tourer V12 | at 4500 to 4000–5250 | "top of the range", stays |
| Supercharged V6 | at 3500 to 2750–4250 | at 5750 to 5250–6000 |
| Tow Diesel | at 3000 to 2500–3250 | at 3500, stays |
| My V10 | at 4500 to 4000–5250 | at 6500 to 6000–6750 |

`FrameTests.cpp` needs no change: no golden's name moves, and what it reads of the ribbon's text is its ending.

## 5. The tests, and each cure broken once

`tests/ui/views/PeakWordsTests.cpp` (`ui.peak.words`, `.units`, `.fit`, `.garage`, `.dyno`, `.ribbon`) and one case in
`tests/assistant/ToolsTest.cpp`. The stage cases read the words from the glyphs drawn.

| Broken | Fails (`PeakWordsTests.cpp`, or `ToolsTest.cpp` where named) |
|---|---|
| the limiter's points read | :145 |
| the bridge a count of two | :136, :141 and eleven more |
| the ends not rounded | :132, :140 and five more |
| two neighbouring points a range | :129, :136 and six more |
| "at" kept for two tops | :136, :141 and seven more |
| the room ignored | :180, :181, :182 |
| the ribbon drops "rad/s" | :163 |
| GARAGE's card says the point | :208, :209, :210 |
| GARAGE's card, or the pilot's, always in rpm | :214 |
| the pilot's card says the point | :208, :209, :210 |
| DYNO's title whole where it does not fit | :258 |
| the fuel left in DYNO's message | :252, :253, :268 |
| DYNO's shorter message never used | :268 |
| the open ribbon says the point | :290, :292 |
| the ribbon's words given more room than they have (VER-F's) | :296 |
| the pilot's card, or today's, given more room (VER-F's, and today's beside it) | :228, :229 |
| the assistant's bridge a count of two | `ToolsTest.cpp:631` |
| the assistant's ends not rounded | `ToolsTest.cpp:627` |
| `peakPlace` reads the limiter's points on a predicted curve (C's function) | `ToolsTest.cpp:620`, `:621`, `:622` |

## 6. Which build compiles each file, and what holds each change

**The dev preset compiles every file of the patch.** None is built only with `TEE_BUILD_APP=ON`:
- `ui/app/PeakWords.*`, `ui/app/Cockpit.cpp`, `ui/views/garage/*`, `ui/views/dyno/*`: in `tee_ui_app`, so in the dev build and in the application's.
- `assistant/src/Tools.cpp` and its header: in `tee_assistant`, in both.
- `ui/CMakeLists.txt`: its include path reaches the application's targets too, so the application's tree was built with the patch as well: no warning in our code.
- The tests: the dev build only.

| Change | Held by a fact (a case) | Held by a picture alone |
|---|---|---|
| the words, their rounding, order, unit and shorter forms | `ui.peak.words`, `.units`, `.fit` | - |
| both of GARAGE's cards draw them, in the chosen unit | `ui.peak.garage` | - |
| DYNO's header, short title and landing message | `ui.peak.dyno` | where the title and the line sample stand beside wider words |
| the ribbon, open and folded | `ui.peak.ribbon` | - |
| the assistant's `places`; the limiter left out | `ToolsTest.cpp` | - |

No colour changes: every word keeps the ink it had, and nothing here is said by an amber or by a strong ink against a faint one. "Top of the range"
is as before, held by `GarageCurveTest.cpp`'s case on `peakAtTop`.

**C's header against the local copy I had measured on** (`f58bfcf4`): `peakPlace` is the same code. `peakBridge` differs in three things: it skips speeds that
are not finite; a width that is an exact number of steps counts them all (180 rpm gives two); the constant is `kPeakBridgeRpm`, in rpm. So the whole tier
was run again over the real header.

## 7. For other owners

- **IE-1, `ui/app/AppFrame.cpp:2010`:** the folded ribbon gives its peaks `rib.w - 330` px, which leaves 10 to 30, so it can only draw
  "..." (read and worked out, not pictured).
- **The pilot's owner, `ui/views/garage/GarageView.cpp`:** its card has no "top of the range" for a power still rising at the curve's end;
  today's card has.
