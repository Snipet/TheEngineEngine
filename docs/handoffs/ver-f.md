# VER-F: an independent reading of the exhaust, cylinder and head patches (22 Dec 2026)

*Reviewer's page: verdicts and findings, no code. Each patch is taken at the sha256 its section gives, applied with `git am`, built, run through
the whole default tier, and broken on purpose in ways its author did not list. MEASURED: run here. READ: in the code. JUDGEMENT: mine.
Linux container, 4 cores, dev build. No window, no macOS, no Windows.*

| Patch | Verdict |
|---|---|
| `iex-silencer-by-hand.patch` | **GO** (landed since: `413ce13`) |
| `iex-custom-engine.patch` | **GO**; two cases to add to its test, which may follow |
| `iex-crossover-turbo.patch` | **GO** |
| `iex-title-by-firing.patch` | **GO** |
| `ie3-derived-redline.patch` (as refiled) | **GO** |
| `ieh-head-below.patch` | **GO** |
| `iex-custom-cases.patch` (`aaabacea…`) | **GO** |
| `iex-air-custom-engine.patch` (`9dacee1c…`) | **GO** |
| `iex-pilot-to-scale.patch` with `iex-pilot-second.patch` | **GO for the two together**; not the first alone |
| `m3-parameters-doc.patch`, `m3-script-drop.patch`, `m3-recording-names.patch` (refiled `ea159c85…`, the same tree) | **GO** for each |
| `w-peak-words.patch` (run as `d4a67ce5…`; now `028495f1…`, tests added) | **GO** |
| `ieh-head-cases.patch` (`fa3f7576…`) | **GO** |
| `iex-cylinder-count.patch` | first filing (`7a3eabcf…`): **NO-GO**. As `5e942291…`, and as rebased `8b387d7e…`: **GO** (sections 14, 15) |
| `ieh-head-derived.patch` (`a1f609ce…`) | **GO** |
| `iex-air-two-strokes.patch` (`b87befa0…`) | **GO** |
| `iex-engine-named.patch` (as refiled, `30077127…`) | **GO** |
| `m3-names-rest.patch` (`ac4f00ba…`) | **GO** |
| `m3-review-held.patch` (refiled `2ee794d8…`, three commits) | **GO** |
| `m3-edits-hold.patch` (`f1b22ca9…`) | **GO** (section 20) |
| `m3-entries-90s.patch` | first filing (`0a4dbad3…`): **NO-GO**, red on CI's CMake. As refiled, `eee7b943…`: **GO** |
| `iex-scope-events.patch` (`6ca5ac7a…`) | **GO**, with S1's change as its author asks |
| `iex-pilot-third`, `-gesture`, `-names` (`a8fc3d8e…`, `0b4dab48…`, `7aa14934…`) | **GO**; `-names` whenever the pilot and `iex-engine-named` are both in |
| `m3-script-whole.patch` (`40a0ffb9…`) with `m3-script-held.patch` (`78214d18…`) | **GO** for the two together; `-held` after `m3-names-rest` |
| `m3-testing-doc.patch` (refiled `ad206ed9…`) | **GO** |
| `h2-load-waits-3.patch` (`7b7e74f1…`; run as `7cd4c0b4…`, one comment apart) | **GO** |
| `h2-load-waits-2.patch` (`5ecde629…`) and `c-dyno-wait.patch` (`6c647132…`), landed before I read them | nothing wrong in either (section 27) |
| `h2-assistant-waits.patch` (`53ef9910…`) | **GO** |
| `h2-assistant-waits-2.patch` | `e4564c0e…`: held back, it lost two checks. As refiled, `625f8adf…`: **GO** |
| `m3-clock-waits.patch` (`583c61df…`) | **GO** |
| `iex-overprints.patch` | first filing (`03c3e3ea…`): GO withdrawn. As it is now, `5d15ed24…`: **GO** (section 26) |
| `iex-air-small.patch` (`5ed88890…`) with `iex-air-small-2.patch` (`1b79cf0f…`) | **GO** for the two together |
| `iex-air-mismatch.patch` (`b168e84b…`), `iex-air-vanes.patch` (`d3dabf39…`) | **GO**; their goldens move rightly |
| `iex-overprint-foot.patch` (`8ffb737b…`), `iex-overprint-group.patch` (`b0fbe177…`) | **GO** |
| `ie1-over-cases.patch` (`21cc9b6e…`), `ie1-over-cases-2.patch` (`59956773…`) | **GO** |
| `ie1-listen-bike.patch`, first filing (`2f66626e…`) | my GO was **wrong**: VER-E found a source's name lost (section 30) |
| `m3-script-says.patch` (`243fc09c…`), `m3-window-inert.patch` (`8957ee58…`) | **GO** |
| `m3-ui-entries.patch` (`32461db6…`; refiled `072d10a9…` for one line more) | **GO** |
| `ie3-window-edit.patch` as refiled (`f42f89e0…`), with `ie3-window-count.diff` | **GO** |
| `m3-ui-entries-2.patch` (`613dab74…`), `m3-ui-entries-3.patch` (`ebe1371e…`) | **GO** |
| `iex-exhaust-listen.patch`, `aa93c458…` and `4ad9f240…` | **NO GO**, both; my GO on the second stood for minutes and was **wrong** (section 37) |
| the same as `f24e7efe…`, **with** `iex-listen-limit.patch` (`d653b00f…`) | **GO** for the two together (sections 38 to 40) |
| `iex-listen-tail-bore.patch` (`98c6cbbe…`) | was GO (section 41); **void**, the file it named was replaced |
| `g-solve-open.patch` (`384095ae…`, `861ac21f…`, then `1fd397ae…`), the older exhaust's case only | **GO** (sections 43 to 45) |
| `iex-listen-moved.patch`, in place of `iex-exhaust-listen` and `iex-listen-limit` | `f48c87e4…`: GO WITH one change (section 46). `b1bd0864…`: not to land, withdrawn. As it is now, `fee4233f…`: **GO** (section 48); landed since on the working branch, `97a0d1ef` |
| `iex-listen-tail-bore.patch` refiled (`35b989d6…`), over `iex-listen-moved` | was GO (section 47); over `fee4233f…` **GO WITH** one change, in one push with `g-solve-open` and never before it (section 49) |
| `iex-listen-tail-bore.patch` refiled again (`9ad422aa…`) | **GO**, in one push with `g-solve-open` `1fd397ae…`, never before it (section 50); read again on the fourth window's own stack (section 53) |
| `iex-listen-tail-length.patch` (`210ee5b8…`) | **GO**, in one push with `g-wall-switch` `e8a9d9a4…`, with or without `g-wall-rise` over it (section 51) |
| `iex-listen-bottle.patch` (`8a3bca0f…`) | **GO**, in one push with `g-filter-order` `ff47b355…` (section 52) |
| `h2-two-stroke-idle.patch` | `c71a6964…`, `2a85871d…`: **NO-GO** (section 54). As refiled, `6d52f022…`: **GO WITH** two sentences of H2's page put right, in one push after the next (section 55) |
| `h2-chamber-waves.patch` (`77b77d36…`) | **GO WITH** its words narrowed: a header's length still clicks, though far less often (section 55) |
| `h2-idle-law.patch` (`9d4a4305…`) | withdrawn by H2 on my early reads, no verdict; what I measured, and what the next form has to answer (section 56) |
| `h2-idle-law.patch` refiled (`86e949b1…`) | **GO**, with D's `d-neutral-paddle` (section 58) |
| `h2-continuous-lift.patch` (`fe85b868…`) | **GO WITH** its cold idle named (section 58) |
| `h2-continuous-lift.patch` refiled (`1cd44211…`) | **GO**: its cold is named; note and message alone changed |
| `h2-chamber-waves.patch` (`2b8817c4…`) with `h2-two-stroke-idle.patch` (`b272f283…`) | **GO** for the two together, over `h2-idle-law` (section 59) |
| `heat-slow-states.patch` (`45c99905…`), the two boost hunks alone | **GO** for those two; the tyre's is D's, the whole VER's (sections 60, 62) |
| `n1-pipes-ramp.patch` (`e69dbddb…`) | not to land: 0.25 s for every change ticks on a warm engine (section 57) |
| `n1-pipes-ramp-law.patch` (`19da62b5…`, `sim` `f3a509ba`) | **GO** for the simulator; **GO WITH** one change to its nightly rows, which may follow (section 61) |
| *(measured, no patch)* the 2.0 diesel at 1800 rpm, "two states" | one end state: the compressor surges. **HIGH: the compressor's matching**; the hot vee too (section 63) |
| *(measured, no patch)* the ramp law's thirteen rows | hold them to the **third worst of twenty**, the worst as a looser second line; rows 5 and 6 have room under none (section 64) |
| `h2-idle-cases.patch` (`ca175be2…`), `h2-idle-let-go.patch` (`538acf6c…`), on the tables' window | **GO** for both; **the window without the let-go kills the V12 let go at about 800 rpm** (section 65) |
| `h2-idle-let-go-held.patch` (`5f09fd12…`), over the two | **GO**, a short read (section 66) |
| `n4-surge-margin`, `n4-diesel-peak`, `n4-vanes-loop`; `n4-housing-give` | **GO; GO;** the loop as filed (25e5dd34) had GO WITH, and **N4 has withdrawn it** (the lead, 17:02); **NO-GO** for the give (section 67) |
| `n1-pipes-ramp-law.patch` (`40d9d7c8…`, the rate 0.30), `n1-pipes-ramp-law-rows.patch` (`9303d706…`, replacing 47a2e195) | **GO** for both (sections 68, 69) |
| `h2-idle-cold-start.patch` (`768b081d…`) | no verdict; superseded. **I looked no further than 140 s of idle; after 300 s and more the window's tree does lose cranks (N3)** (section 71) |
| `h2-idle-nights.patch` (`1dad8e6e…`, the same as the 22c4ef8e I ran but for three TIMEOUTs, 2400 for 2100, and their comment), tests only | **GO** (section 73) |
| `h2-idle-cold-start.patch` (`701f00ce…`), over the window's 23 and `h2-idle-nights` `1dad8e6e…` | **GO** (section 77) |
| N4's three together over the window's 23: `n4-surge-margin` `2991773a…`, `n4-diesel-peak` `0743e562…`, `n4-vanes-loop-2` `78d6a151…` | **GO** for the three (section 78) |
| `h2-starter-back-NOT-FILED.patch` (`3edabab1…`), over the window's assembled head | **GO WITH** one clause (section 79) |
| N2's five for the twin scroll: `n2-stage-law` `010529dc…`, `n2-scroll-feed` `a5d419af…`, `n2-stage-split-case` `6b9be387…`, `n2-scroll-feed-ui` `701b7a6d…`, `n2-scroll-feed-apply` `b3d36e13…`, over the window's 23 | **GO WITH** one line and N2's own two landing steps (section 80) |
| `n4-feed-second-house.patch` (`1a062b1e…`), over N2's five | **GO** (section 81); with it section 80's one line is done |
| `h2-starter-back-v2.patch` (`1fc8ac2c…`), over 1d41b0ad | **GO** (section 82) |
| `h2-starter-back-cases.patch` (`5aa3ce4b…`), over it | **GO** (section 83) |
| `m3-valve-waits.patch` (`c742e921…`, for e2efc1ff), over the application's round | **GO** (section 84) |
| `m3-stage-speed.patch` (`639be684…`), over it | **GO** (section 85) |
| The turbo window's landing edition, N4's fourteen files (`n4.md` section 40), over 1d41b0ad; run on A/R 0.45 with the vee at 0.80 | **GO WITH** three conditions; the first is met on N4's 0.47 (section 86, its end) |
| `n4-marks-off.patch` (`7dd79824…`), over 1d41b0ad or the turbo window | **GO** (section 87) |
| N4's three for the turbo window: `n4-vee-one-scroll` `c4e52cc4…`, `n4-over-boost-gate` `b205ca1e…`, `n4-twin-scroll-case` `c1cd0c64…`, on the owner's edition | **GO** for the three; the window's third condition still open (section 88) |
| `n4-inlet-pulse.patch` (`b975b915…`), over 1d41b0ad or the turbo window | **GO** (section 89) |
| `n4-predict-settled.patch` (`40c09cd3…`, for e98fd8ca), over the turbo window's 17, with a bake of its own | **GO** (section 90); with it the turbo window's three conditions are met |
| `n4-gate-stroke.patch` (`fda2beba…`), over the turbo window's 17 and `n4-predict-settled` | **GO WITH** the four's spring beside it, `n4-four-spring-45`, not yet filed (section 91) |
| `n4-three-breaks.patch` (`412c2335…`), tests only, over it | **GO** (section 92) |
| `ie3-bank-drag.patch` (`75d89375…`), the kit's part and the law of `stands.roll`, after `ie3-layout-5` | **GO WITH** the table's pins carried, or the page's words narrowed to say they are not (section 93) |
| `n4-four-spring-45.patch` (`9ab458f8…`), with `n4-gate-stroke` and one bake | **GO**: section 91's condition met (section 94) |
| `ie3-bank-drag-2.patch` (`9ef4ccc1…`), then `ie3-pin-table-carry.patch` (`bbd9a367…`), the kit's part | **GO** each: section 93's one thing is mended (section 95) |
| `iex-near-on-map.patch` (`91def7ff…`), tests only | **GO**, one LOW (section 96) |
| `iex-near-on-map-v2.patch` (`b18a860d…`), in its place | **GO**: that LOW is cured; another, a false red no shipped drive meets (section 98) |
| `iex-near-on-map-v3.patch` (`42b1a3fa…`), in its place | **GO**, nothing open (section 100) |
| `n4-outlet-heat.patch` (`bccda863…`) and `n4-parts-agree.patch` (`c202155e…`), over the 17, the stroke and the four's spring | **GO** each (section 99) |
| `n4-diesel-110-kw-v2.patch` (`3fec63d8…`), for the window after the turbo's | **GO WITH** its words on the pull narrowed to what holds, and the coin near 1250 rpm a Known (section 101) |
| `n4-diesel-110-kw-v3.patch` (`48ff01bb…`), in its place | **GO**: section 101's one thing is mended (section 106) |
| `n4-rotary-join.patch` (`27165a82…`), turbo window; `n4-low-cases.patch` (`34e6b0f1…`), tests only | **GO** each; the rotary's knock marks are met with C's rule on top, not before (section 106) |
| The knock bake, before C's file: the V12's lost step at 1456 rpm | no verdict: **the mend is the row's and belongs in the file**; a bar on single steps is added to section 104's bounds (section 107) |
| The knock bake: my own cap on a false cell | **WITHDRAWN by me: it knocks at part pedal where today's table does not.** The headroom goes, and no cap is needed; ramp width and a count of knocks ruled (section 108) |
| The knock bake: how hard the knocks are (S1's question) | The bar takes strength beside the count. **On the V12 at 1000 rpm and pedal 0.15 nearly every cycle lights before the spark, with today's table too** (section 109) |
| S1's trial cam bound under C's form, the V12's slow pulls (scratch, no file) | no verdict: **the bound cures pedal 0.15 and not 0.25 to 0.35; C owes a row near 1800 rpm, and a halfway row makes it worse** (section 110) |
| The proposal's shape (C's third points; my middle) | no verdict: **the table does not give back what its own bake measured, and that is the larger fault**; a row alone, where the bake would put it, does not mend the V12 (section 111) |
| S1's ruled bound (0.65 + pedal), and the raise on nine builds (scratch, no file) | no verdict: the bound cures the light pedal; with the raise the V12 passes the lead's rule with room; **C's form without the raise knocks 50 for 2 on the high-revving six** (section 112) |
| For the one proposal: the cam's part load, single steps at full pedal, the rotary's crest (scratch, no file) | no verdict: **raise, bound, and the cam's own row and column put the V12 inside my bar at every pedal; a knock row added on top takes it out again**; the raise breaks my step bar on the high-revving six (section 113) |
| `s1-cam-light-pedal` (`7a7b59e4…`) with `s1-tune-loads` (`62fbb326…`); `n4-vee-two-scrolls` (`303d5130…`); `g-converter-stated` | **PAUSED, no verdict on any yet**; `s1-tune-loads` `b005c34f…` was a NO-GO and is void (section 114) |
| `b-garage-unsettled-v2.patch` (`f3c6da96…`), over `n4-predict-settled` | **GO**; its cases hold less than they say (section 97) |
| `b-garage-unsettled-v3.patch` (`3e8c76d9…`), in its place | **GO**: section 97's MEDIUM is closed (section 102) |
| `b-garage-unsettled-v4.patch` (`d2faf7c6…`), v3 laid over the next window | **GO**: the two files the same to the blob, one line of `CMakeLists.txt` read |
| `g-pipe-mean-v2-DRAFT.patch` (`fb28c71d…`), a draft | no verdict: **one HIGH** (an exhaust flap counts the pressure twice), one MEDIUM (section 105) |
| C's knock rule (`kKnockBakeVersion` 9), before it is filed | no verdict: what I will hold it to (section 104, which takes the place of 103's part 4) |

**Across all of them: a golden here does not see colour** (MEASURED). `funkgui::fingerprint` hashes the geometry and the glyphs and leaves every colour out. So what these
drawings say by ink alone (strong for stated and faint for derived, amber for a doubt) is held by no golden. It needs a check of its own.

**For whoever owns AIR: 17 shipped builds are drawn with another engine's cylinders** (MEASURED, not these patches' doing). `resolveAir()` (`ui/views/air/AirModel.cpp`) reads
`engine.layout` and never `engine.custom`, the fault `iex-custom-engine` cures in EXHAUST: `v16-45`, `w12`, `w16`, `v10-90`, `rotary-3`, `rotary-4`, `vr6`, both `v6-90`, both `v4`, both
`vtwin`, `twin-180`, `triple-tplane` and a fixture are "V8 crossplane 5.8 L" with 8 runners; `bike-triple` has 4 for 3.

## 1. `iex-silencer-by-hand.patch`: GO

- **Taken:** sha256 `7222d3f65430aae348b46f2b09791ec294b1591808fede9f0a2f0f7b698944c8`, on `76ce208`; clean, no hunk moved. Two files, both IE-X's own.
- **Build:** no warning. **Lint:** ok (636 sources). **Whole default tier: 768 of 768**, no failure (775 s). No golden moved, none new.
- **Nightly, run by me:** `shell.workspace.exhaust`, `ui.build.reverse`, `ui.frame.pictures`, `ui.stages.help.pictures`: 4 of 4.
- **In the real frame (MEASURED),** the mx125 loaded, chamber and straight pipe, silencer on and off: the header's and the stinger's pages have the choice in all four
  states and never the sizes; the silencer's own page has the choice and all three sizes.

| My break | Fails |
|---|---|
| The silencer can be pressed only on a chamber | `ExhaustTests.cpp:768`, `:769` |
| The stinger's page shows the length of a silencer that is not fitted | `:763` |
| The silencer's own page loses the choice (it could not be taken off) | `:769` |
| The silencer's own page loses its packing | **NO TEST FAILS** |

**Findings, none holding it back**
1. LOW, MEASURED: nothing tests that the silencer's page has `tsSilencerPack`. Older than the patch; one word in its new test would cover it.
2. LOW, READ: the test fits the silencer by writing the field, not by turning the page's row. The author did turn the row in the application, once, by hand.
3. The page I first read stated no base and no `[nightly]` case; its author had added both by 12:10.

Findings 1 and 2 are answered in `iex-title-by-firing.patch`: the packing is asked for, and the row itself is turned.

## 2. `iex-custom-engine.patch`: GO

- **Taken:** sha256 `42cc622964e859e8c8b5a7ece7b53b752b7293a1abb69d5c5a0be46f9fc9385c`. Clean on its base `055176c`, and clean over the silencer's on `76ce208`, where it was built and run.
- **Build:** no warning. **Lint:** ok (637). **Whole default tier: 770 of 770**, no failure. No golden moved.
- **Nightly:** `shell.workspace.exhaust`, `ui.frame.pictures`, `ui.build.reverse`: 3 of 3.
- **Against the running simulator, by a probe of my own (MEASURED):** each shipped build loaded in the interface and in the engine, started, and compared port by port. **300 of 300 four-strokes agree** in
  the ports, each port's collector, the sides and the firing. 28 get a new name, as its page says.
- **Seen:** the V16 at both stages: sixteen primaries in two banks of eight, "16 cylinders, 16 into 2".

| My break | Fails | Shipped builds it would draw wrongly |
|---|---|---|
| Two banks on a one-pipe layout stay one pipe | **NO TEST FAILS** | 8: the V-twins, the boxer twin and the V4 bikes |
| Banks 2 and 3 not folded onto 0 and 1 | **NO TEST FAILS** | 2: `w12`, `w16` |
| Any even count splits, evenly firing or not | **NO TEST FAILS** | none |
| Four turbos, two a bank, do not split the header | **NO TEST FAILS** | none |
| An odd count may split | **NO TEST FAILS** | none |
| The firing left mirrored; a rotor by its cylinder's index; a rotary's cycle left at 720 | **NO TEST FAILS** (each) | none: only the demo reads them |

**Findings**
1. MEDIUM, MEASURED: the first two breaks change ten shipped builds and pass every test. The code is right today. **Asked for:** a V-twin listed as a one-pipe twin (`bike-cruiser`: "01", 2 sides) and
   `w12` ("010101010101") in `ui.exhaust.custom`. It may follow the landing.
2. MEDIUM, MEASURED: four builds kept the wrong listed name (three even-firing fours "Crossplane I4", a 180-degree twin "Twin 270"). Older than the patch; cured by `iex-title-by-firing.patch`.
3. LOW, READ: `ExhaustBuild::fire` and `cycle` are worked out for a custom engine and read by nothing but the demo.

## 3. `iex-crossover-turbo.patch`: GO

- **Taken:** sha256 `3a5a2c464ca6e25b90dca58b420d51b43ac6e214c5f319747ef63d82b432a8f1`, over the two above on `76ce208`; clean. `ui/views/exhaust` and its test: the dev tree compiles both.
- **Built and run as one stack with section 4's patch, not alone:** no warning, lint ok (637), **the whole default tier 772 of 772**, no golden moved. Nightly, the eight the page names and
  `ui.stages.help.pictures`: 9 of 9.
- **Against the running simulator (MEASURED):** a crossover drawn after the main pipes exactly where the engine has a pipe there: **300 of 300**.
- **Breaks:** the field ignored fails `ExhaustCustomTests.cpp:183` and older cases. **NO TEST FAILS** for "only a turbo a bank counts" or for "a supercharger counts too". LOW: the author has both and is adding cases.
- **Colour:** it says nothing by colour alone.

## 4. `iex-title-by-firing.patch`: GO

- **Taken:** sha256 `9ef6fc5951ba81e659f3901874c46241627ab6f71046946fd2d4029054604270`. Same stack, tier and nightly cases as section 3.
- **Read (MEASURED):** the names it gives all 124 custom engines that run, beside their firing and banks: **every one right**. The four wrong names of section 2 are gone; two refused geometries keep the dial's.
- **It also answers section 1:** the silencer's packing is asked for, and the test turns the row to fit it and to take it off.

| My break | Result |
|---|---|
| The banks not compared | `ExhaustCustomTests.cpp:117`, `:145` |
| A gap 40 degrees off taken as the same; only one way round; the first cylinder fixed | **NO TEST FAILS** (each). MEASURED: none changes a shipped name |
| A custom twin rotor called "2 rotors"; a crossplane four not found under another layout's dial | **NO TEST FAILS** (each) |

- LOW: those five. The author has the list and is adding cases.

## Seen on the way: more places that name a custom engine by the dial

MEASURED: the frame's top bar calls the V16 "V8 crossplane, 5.8 L". `AppFrame::engineSentence()` (`ui/app/AppFrame.cpp:2038`) reads `engine.layout` and `engine.displacement` whatever
`engine.custom` says, so the litres may be another engine's as well. READ, not run: GARAGE's sentence and its sort by layout take the same field (`Describe.cpp:99` and `:115`, `Listing.cpp:81`).

## 5. `ie3-derived-redline.patch`: GO

- **Taken:** sha256 `83793c55231b9208bf5aaacfb1fe1063f509e5b45eac5ca8c521f420b3c45f97`, the REFILING. The first filing (`68774a10…`) I read and broke only.
- **Applied** clean over sections 1 to 4 on `76ce208`, and run as one stack with section 6's patch: no warning, lint ok (640), **the whole default tier 779 of 779**, no golden moved.
- **Nightly:** `shell.workspace.engine`, `shell.workspace.valves`, `ui.frame.pictures`, `ui.build.reverse`, `ui.build.inspect.pictures`, `ui.stages.help.pictures`: 6 of 6.
- **Compiled by the dev tree:** all three files. **Colour:** it adds nothing said by colour.

| My break | First filing | Refiled (`EngineTests.cpp`) |
|---|---|---|
| Only a higher redline followed (a longer stroke lowers it) | no test failed | `:800`, `:804` |
| Telemetry that arrives late not waited for | no test failed | `:805` |
| The numbers worked out again at every look | no test failed | `:813` |
| Telemetry followed though the document has a limiter of its own | no test failed | `:822` |
| Only the first redline remembered | - | `:813` |
| The drawing key moves with telemetry though the document has its own limiter | - | `:822` |

No finding left.

## 6. `ieh-head-below.patch`: GO

- **Taken:** sha256 `fed244b1b49df9333776a55822f61cb7d47cc35b0d28013efdc4451fd965f0cb`; clean; the same stack, tier and nightly cases as section 5. New files only, and nothing calls them, so no nightly case runs the drawing.
- **Against the running simulator (MEASURED):** the count, the split and both diameters agree on **all 130 shipped builds that have a head**; the drawing would call none of them touching.
- **VER-E's part,** by its own script and not repeated here: no wider gap accepted after a refused one, and no rim that goes backwards, by sampling.
- **Seen, all seven new goldens:** four, two and five valves evenly spaced inside the bore; the touching four amber and whole where they cross; on paper the 60 mm intake filling the bore, with "Intake stated
  78.0 mm, used at the bore."; the ghost's thin rims; the cam dial's sentence alone. Each is what its page says.

| My break | Result |
|---|---|
| 20 m a metre past the bore, not 2 | `HeadBelowTests.cpp:251` |
| The exhausts' range read from the intake's field; the bore's cap dropped | `:111`; `:115`, `:116` |
| What is left over put between the intakes; the wall's gap doubled | `:171` and more; `:162` and more |
| A ghost of another bore drawn | **NO TEST FAILS** |
| A two-valve head's grips turned upside down | **NO TEST FAILS** |
| Three intakes gripped by the first and not the middle one | **NO TEST FAILS** |
| INTAKE and EXHAUST in each other's ink | **NO TEST FAILS** |
| The doubt's sentence not amber | **NO TEST FAILS** |

- LOW, MEASURED: those five. None is reachable by a person until a stage calls the drawing; they should be held before one does.
- **Colour:** the amber rims are held by a fact (`rims()`, the pictures' case). The amber words and the two kinds' inks beside the sizes are held by nothing.

## 7. `iex-custom-cases.patch`: GO

- **Taken:** sha256 `aaabacea56989b36d72a27695982e37253c7be1260a4ba0ac2db608cfea2eb17`; clean. Sections 7, 8 and 9 were built and run as one stack over sections 1 to 6 on `76ce208`: no warning, lint ok (647),
  **the whole default tier 791 of 791**. No golden that was there before moved; ten new ones, the pilot's.
- **Nightly for the stack:** `shell.workspace.exhaust`, `shell.workspace.air`, `shell.pilot.none`, `ui.frame.pictures`, `ui.exhaust.sheet.pictures`, `ui.build.reverse`, `ui.build.inspect.pictures`,
  `ui.build.rows.pictures`, `ui.build.rows.focus.pictures`, `ui.stages.help.pictures`: 10 of 10. The dev tree compiles every file.
- **Every break that failed no test in sections 2, 3 and 4 fails one now,** each run again. The one exception is the direction of running, which the patch takes out of the code.
- **Its two claims, tried (MEASURED):** the direction of running can never change a name: right, all 16 listed piston layouts run backwards are themselves. "One bank" cannot either: not so, an in-line four
  all on bank 1 goes from "4 cylinders" to "Inline 4". The new name is the better one; the author has corrected the words.
- LOW, MEASURED, as before the patch: a V4 on banks 0 and 2 is titled "Inline 4". No shipped build is like it.

## 8. `iex-air-custom-engine.patch`: GO

- **Taken:** sha256 `9dacee1cb7b379aa2c827b0d67bebcde183eb848c8b373f802ddc99b7abd83cb`; clean; section 7's stack, tier and nightly cases.
- **Against the running simulator (MEASURED):** the runners, a runner's area and the litres are right on **all 301 builds that do not run as two-strokes**. Before it, 17 had another engine's runners.
  **The 5 two-strokes I did not check;** their author since has, against the running simulator, and gives all five as right.
- **Seen in the application:** the V16 with sixteen runners, "16 cylinders 5.8 L".

| My break | Fails (`AirCustomTests.cpp`) |
|---|---|
| A rotary's bore; a rotary's litres by its rotors | `:128`; `:129`, `:130` |
| A refused geometry drawn; the name not taken; the litres left the dial's | `:137`; `:130`; `:137` |
| A runner sized by the dial's share when the cylinder has no bore; a listed engine sized the old way | **NO TEST FAILS** (each); READ: neither changes a number, the same bore comes out either way |

- **Colour:** it says nothing by colour alone. No finding.

## 9. `iex-pilot-to-scale.patch` and `iex-pilot-second.patch`: GO, the two together

- **Taken:** `a5bf4606d457a7c5148154d3c2a777e5faf8c2db198128476a95ce843f017db8`, clean on its base `055176c` over the custom engine's; and `8c54ea7b649225ad0e6c8a97209333436f4342286db91844f08ef134a83b02bb`.
- **Without the switch** no golden moved, and a two-stroke's stage is today's to the primitive (its own case).
- **Against the running simulator (MEASURED):** 5,131 pipes on the 300 four-strokes, length and bore, within 0.2 %, and none in use left undrawn, **but the 24 collector pipes of 12 builds** with the older boost
  model, drawn up to 1.49 times the engine's bore.
- **Seen:** the ten goldens, and the application with the V16, the tuned pickup and the default V8. Lengths, bores and the ruler agree; the numbers stand clear of one another at both stages.

| Found on the first patch | In the second |
|---|---|
| MEDIUM: an H's 250 mm drawn strong, "stated", which no shipped build states | faint until the build says another; held, `exhaust.scale.numbers` and `.layouts` |
| MEDIUM: nothing on the stage said the 24 pipes are not to scale | "The collectors' pipes run narrower than drawn: this boost model's turbine."; held, `.numbers` |
| MEDIUM: strong against faint held by no case where it is drawn | held by the glyphs' own ink in both themes, `exhaust.scale.ink` |
| Seven of my twelve breaks failed no test | each fails one now |

- LOW, MEASURED: the narrowing said for twins and not for one turbo fails no test, and most of the 12 builds have one turbo. LOW, READ: "1 px = 1.2 mm" stays in millimetres when a person has chosen inches.
- **Colour:** strong and faint are held (above). The pipes' heat tints are held by nothing here, as on today's stage; the temperatures are also written.

## 10. `iex-cylinder-count.patch`, first filing: NO-GO

- **Read only, not built.** sha256 `7a3eabcf30b30183e8ae210d2da276230b061ddf74711d186ba63cc47f72b4b9`.
- MEDIUM, READ: the simulator keeps knock per combustion face, three a rotor (`sim/engine.fm:2053`, `sim/ecu/knockctl.fm`, `sim/ecu/ecu.fm:415`). The patch gives TUNE a bar a rotor: 2 of a twin rotor's 6, where
  today shows all six and two empty. Its test has no rotary. The piston engines and the brake's lamp read right. Held by the lead; its author refiles.

## 11. M3's three: GO for each

- **Taken:** `m3-parameters-doc` `1b90604f835fa8872d7111f05bd363da098b9713136b4f6e82648b588c0ed5be`, `m3-script-drop` `f72892542f857bd743453ac6424ccc4015c8ca47427d798561352d138e61ad71`,
  `m3-recording-names` `e57c57b51d8a0993b3ecad5e632ae0132184750ded3891b96ca9cca084d2928c`; clean.
- **The recording patch was refiled while I ran it** (`ea159c85d5d62cca63a647c29018ccd52e2aa3a78851369fddf35827b3435f9e`). MEASURED: applied in the same place it gives the identical tree; only its first message differs.
  The GO is for the refiling too. (From 14:10 until this correction the page gave the new sum as the one I had run. It was not.)
- **The stack of sections 11 to 13,** built and run together, not each alone: the branch as it was at 13:24 with `ie3-derived-redline`, `iex-custom-cases`, `iex-air-custom-engine`, `ieh-head-below`, `ieh-head-cases`,
  these three and `w-peak-words`. No warning, lint ok (648), **the whole default tier 807 of 807**. Nightly: the garage library's curves, `shell.app.cases.nightly`, `shell.app.pilot.bake`,
  `shell.workspace.garage` and `.dyno`, `ui.frame.pictures`, `ui.build.reverse`: 7 of 7.
- **Only the application's tree compiles `app/Main.cpp` and `app/WindowCommands.cpp`.** Built as CI configures it, with M3's three and without `w-peak-words`: no warning of ours. The window tests: **17 of 17**, and `shell.app.window`.
  *Said plainly:* the first run had 16; `shell.window.wake` failed because I had not built `tee-mcp`, the program it starts ("No such file" in its log). Built, it ran for the first time and passed.

| My break | Fails |
|---|---|
| `drop app` keeps the word "app" as a file; or is taken for a drop on the window | `FilesTest.cpp:240`, `:245` (each) |
| A file opened to append | `RecorderTest.cpp:84`, `:132`; `FilesTest.cpp:142`, `:176` |
| The words name the file without its folder | `RecorderTest.cpp:139` |
| `docs/parameters.md` with a line too many; with one letter wrong | `docs.parameters` (each) |
| GARAGE's last card asked for kept by its bare file name | **NO TEST FAILS** in the shell's two programs; the application's own cases not run against it |

- LOW: that last one, which its page says has no case. LOW, READ: a script's path with a space in it reads as two files; only a `--script` file meets it.
- **Not run: Windows,** where alone mend 1 changes anything. Its two cases there have to be read from CI's Windows job on the push.
- **For the lead:** from this landing a push that adds a Spec field without `docs/parameters.md` made again is red. That is the intent; packages with a field waiting should know.

## 12. `w-peak-words.patch`: GO

- **Run:** sha256 `d4a67ce5054892679a02a93a456655f445b3aec99365f89b8964443d3fe08fa9`, five commits; clean. Section 11's stack, tier and nightly cases.
- **Refiled meanwhile** as `b9605bb462cef51141a704a00f1926628121f6acdf4579706ac0dc7e8fecb122`. MEASURED: over the same tree it differs by 18 added lines of `PeakWordsTests.cpp` and nothing else. I built it, ran its six cases and a
  DYNO, a GARAGE and a ribbon golden case, and six of my breaks again: the same result. I did not run the whole tier on it; its author gives 788 of 788. The GO is for the refiling.
- **Refiled again** as `028495f1582f64783aeee66bb759407a100b2b8b00d77a8a7575fd9a5764144e`. MEASURED, the same way: 37 added lines of that test file over what I ran, and nothing else. The 88 view cases of the
  peaks, GARAGE, DYNO and the frame pass on it. **The GO covers this filing.** The whole tier on it I did not run.
- The dev tree compiles every file; the application's tree was not built with it.
- **Goldens: 34 moved, and they are exactly the 34 the page names,** compared name by name; no other.
- **Seen, all 34 or their moved part:** the ribbon in its twenty frames says "@ 4750–5500" for power and "@ 4000" for torque; GARAGE's cards say the ranges of the page's table, the V12 still "top of the range"; DYNO's header
  and its message say the same place. Nothing is cut and nothing overlaps.

| My break | Fails |
|---|---|
| Power given torque's place: the ribbon; the folded ribbon; GARAGE; the pilot's card; DYNO's header | goldens; `PeakWordsTests.cpp:259`; `:208`; `:208`; `:226` |
| Ends to the nearest 100 rpm; to the nearest 50 rad/s | goldens; `:161` |
| No comma before two tops; one top said as two | `:149`, `:259`; `:178`, `:181` |
| The ribbon's words, or the pilot card's, given more room than they have | no test on the first two filings; `:296`, and `:228` with `:229`, on the third |

- No finding left.
- **Colour:** it says nothing by colour.

## 13. `ieh-head-cases.patch`: GO

- **Taken:** sha256 `fa3f7576ef3d06ed051382e7324e1c1e990e718e02314ad476e998e3f8736379`; clean; tests only; section 11's stack.
- The five breaks of section 6 that failed no test each fail one now, run again: `HeadBelowTests.cpp:389`, `:255`, `:259`, `:359`, `:363`. The amber words and both kinds' inks are held by the drawn glyphs.

## 14. `iex-cylinder-count.patch`, as last refiled: GO

- **Taken:** sha256 `5e9422912e5d3c32ba28a0d3934c2502d4502607b59a68fb96bb72c60cb81d9a`; clean over `iex-custom-cases` and `iex-air-custom-engine` on the branch as it was at 14:10. No warning, lint ok (642), **the whole default tier
  792 of 792**, no golden moved. The dev tree compiles every file.
- **Nightly:** `shell.workspace.` `scope`, `tune`, `engine`, `air` and `exhaust`, `ui.scope.pictures`, `ui.frame.pictures`, `ui.build.reverse`, `ui.build.tunenightly`: 9 of 9.
- **Against the running simulator (MEASURED):** the chambers it counts are the engine's on **all 306 shipped builds**, two-strokes included. `engine.cylinders` by itself was wrong on 21.

| My break | Fails (`CylinderCountTests.cpp`) |
|---|---|
| Two faces a rotor | `:80`, `:107` |
| TUNE held to twelve bars; SCOPE's knock figures to eight | `:107`; `:80` |
| The firing rate by chambers | `:79`, `:81` |
| The engine brake's lamp by rotors | **NO TEST FAILS** |

- LOW: that last one. It needs an engine brake on a rotary, which no shipped build has.
- LOW, known to its author: SCOPE's firing rate is half on a custom rotary; `iex-engine-named` mends it.
- **Colour:** the patch says nothing by colour.

## 15. The next stack, and what ran on it

- **Taken, in this order:** `ieh-head-below`, `ieh-head-cases`, `ieh-head-derived`, `iex-cylinder-count`, `iex-custom-cases`, `iex-air-custom-engine`, `iex-air-two-strokes`, `iex-engine-named`, then M3's five, on `3f901634`.
- **The count and the one function stopped `git am` there** on one include line of `ui/app/Cockpit.cpp`, W's having landed first; I kept both includes. Both were rebased while I ran (`8b387d7e…`, `30077127…`). The filings of now apply
  clean on `b2621c64`, and MEASURED: outside `docs/handoffs` and `docs/plan` that tree is, file for file, the one I ran. So the results below are of the filings as they stand.
- No warning, lint ok (662 sources), **the whole default tier 829 of 829**, no golden moved but the two that `ieh-head-derived` names.
- **Nightly, 14 of 14:** `shell.workspace.` `scope`, `tune`, `air`, `exhaust`, `valves`, `garage`; `shell.app.cases.nightly`; the garage library's curves; `ui.scope.pictures`, `ui.frame.pictures`, `ui.exhaust.sheet.pictures`,
  `ui.stages.help.pictures`, `ui.build.reverse`, `ui.build.tunenightly`.
- **The application's tree** (alone compiles `app/Main.cpp`), built with no warning. Window tests, the nightly ones among them, with `shell.app.window` and `shell.app.commands`: **25 of 26. ONE FAILED: `shell.window.edits`.**
  - It failed at line 49 of `valve-edits.txt`: the key held to stop, and the engine still running after 4.07 s where the script allows 4.
  - It ran beside my own whole tier, four at a time on four cores, at 4 frames a second. That was my doing: a test in real time wants the machine to itself.
  - Run once more on the idle machine, to read the margin: the same line held after **0.08 s**, 46 checks, none failed. None of these patches touches `sim/`, `host/` or `shell/player`.
  - JUDGEMENT: the load, and no patch here. Not proved: I did not run the branch without the patches under the same load. The first run stays a failure.

## 16. `ieh-head-derived.patch`: GO

- **Taken:** sha256 `a1f609ced8e8e7e4…`. The dev tree compiles every file. Two goldens move, `valves.head.two` and `.five`, its own patch's and both named; looked at: sizes given are bright, "Drawn evenly spaced" whole, nothing cut.

| My break | Fails (`HeadBelowTests.cpp`) |
|---|---|
| A stated size in dim ink | `:384`, `:405` |
| The words about dim lost where one size alone is the simulator's | `:301` |
| The other kind not said beside a held one; the wrong kind said | `:302`, `:303` (each) |

- **Colour:** dim against bright is held by those glyph checks, not by the goldens. No finding.

## 17. `iex-air-two-strokes.patch`: GO

- **Taken:** sha256 `b87befa09796af2e…`, tests only. It reads the running simulator, not a copied number.

| My break in `AirModel.cpp` | Fails (`AirRunnersTests.cpp`) |
|---|---|
| Runners a tenth wider; the bore not the cylinder's own | `:45` (each) |
| An unstated runner on a bike as long as a car's | `:46` |
| A two-stroke's runners counted by the layout dial | **NO TEST FAILS** |
| A stated runner drawn 1 % long | **NO TEST FAILS** |

- LOW: those two. In all five builds the dial has as many cylinders as the engine, and none states its runner, so this case cannot tell. One build with `tsCylinders` changed and a runner stated would hold both.

## 18. `iex-engine-named.patch`, as refiled: GO

- **Taken:** sha256 `30077127…`. The dev tree compiles every file.
- **Against the running simulator (MEASURED, on this code):** chambers, firings a turn, litres and kind are the engine's on **all 306 shipped builds**, and on 12 corners: a refused geometry or not, a two-stroke or not, over the
  Rotary, the V8 and the Single. The fault I found in the first filing (a refused engine over the Rotary said to be a two-stroke) is mended and held. I read every custom build's name: each is sensible.
- The gap in section 14 (the lamp by rotors) has its case now, by the simulator's rule and not by a measure, as its author says.

| My break | Fails |
|---|---|
| A VR up to 50 degrees; flat only from 185 | `EngineNameTests.cpp:82`; `:125` |
| How the cylinders stand not compared | `EngineNameTests.cpp:125` |
| A three-rotor's litres not by its rotors; a cylinder not held to 5 L | `EngineNameTests.cpp:83`; `:153` |
| A two-stroke firing every other turn; a refused engine called custom | `EngineNameTests.cpp:87`; `:82` |
| AIR's title with the simulator's litres | `AirCustomTests.cpp:130` |
| Three banks no W | **NO TEST FAILS** |
| One wrong angle in the copied firing table (the V10's) | **NO TEST FAILS** |
| Two firings under 40 degrees apart taken as together | **NO TEST FAILS** |

- *Said plainly:* I made these breaks on the first filing (`b901f87d…`), and the last three and the refused engine's again on this one, with the same result. Its code differs by one line.
- LOW: those three. **The table is the one that matters:** `EngineName.h` holds a second copy of `sim/core/layouts.fm`'s firing angles, and only its names are compared. I compared all sixteen by eye and they are right today.
  A case that reads each listed layout's angles from the simulator would hold it.
- The dial asked first is dead code (MEASURED: no two listed engines are alike by its rule). Harmless.
- **Colour:** it says nothing by colour.

## 19. M3's `m3-names-rest.patch` and `m3-review-held.patch`: GO

- **Taken:** sha256 `ac4f00ba…` and `39a7dfc9…`. `app/Main.cpp` is compiled by the application's tree alone; `WindowCommands.cpp` now by the dev tree too.

| My break | Fails |
|---|---|
| A script's `open` in the narrow page | `LaunchTest.cpp:157` |
| A workspace's picture out of its folder; with another ending | `FilesTest.cpp:405`; `:405`, `:406` |
| A quote left open taken as a word; a word going on after its quote; the refusal ignored | `FilesTest.cpp:254`; `:256`; `:256` |
| The recording beside its folder; the folder not made; the stop not stopping; the start not said | `WindowStateTest.cpp:457`; `:445`; `:451`; `:460` |
| A letter wrong in either `parameters.md` | `docs.parameters`, naming that file's command (each) |
| The command line's text not made UTF-8 | none here; only Windows can show it, as the page says |
| A `#` or a tab inside a script's row no longer parting words; the settings' note without the new name | **NO TEST FAILS** (each) |
| A recording at half the device's rate | **NO TEST FAILS** |

- LOW: the last two rows.
- LOW, READ, there before: a recording is named to the second and opened to overwrite, so one stopped and begun again within a second takes the first one's place.
- **Not run: Windows and macOS.** What the names mend shows on Windows alone, and the menu's cases have never run on either. Read them from CI on the push.
- `m3-review-held` will get a third commit (its author, 15:11). This GO is for the two commits I ran.
- **Colour:** neither says anything by colour.

## 20. `shell.window.edits` under load: two controls, and `m3-edits-hold.patch`: GO

The lead's question, from section 15's failure: the load, or the patches? `shell.window.edits` run by turns from two builds, at a lower priority beside a whole tier, as in the run that failed.

| Control | The tip, without the five patches | With them |
|---|---|---|
| First, the script as it was | failed, passed, failed | failed, failed (a third run passed, but the tier ended during it) |
| Second, both with `m3-edits-hold` | **5 of 5 passed** | **5 of 5 passed** |

- In the second every run made all its 46 checks. The engine stopped within 0.07 to 0.70 s, 4 allowed, at 2.2 to 8.0 frames a second. **So the five patches are clear.** Runs 5 and 6 crossed the seconds between two tiers.
- **Why it failed (READ):** the driver does not count the frame that sees the key go down, and counts at most 0.25 s of the one that sees it come up. On slow frames the script's 1.4 s was less than the driver's one second, or no time at all.
- **I had two things wrong on the way.** I first gave the script's lateness as the only cause. And I told the lead to await the stop before letting the key go: that can never pass, since the driver stops the engine at the release. M3's
  cure is neither: four prints in the hold, each of which makes the next line wait for a new frame.

## 21. `m3-review-held.patch`'s third commit, and `m3-entries-90s.patch`: GO

- **`dropEvents` (`2ee794d8…`):** the first two commits are those of section 19. `app/Main.cpp` is compiled by the application's tree alone. Built there with no warning; window tests on the idle machine, nightly ones too, 25 of 25.

| My break | Fails (`WindowStateTest.cpp`) |
|---|---|
| A drop completed before its files | `:434` |
| Only the first event on the window | `:438` |

- **`m3-entries-90s`, first filing: NO-GO.** HIGH, MEASURED: `tests/shell/EntriesOnce.cmake` used `if(IN_LIST)` in a `-P` script with no policy set. CMake 3.31.10 refuses it. CI's Linux job runs **3.31.6** (its log; macOS 4.5.1), so two
  tests would have been red there at every push, and green on this container's 4.1.3. Refiled with `cmake_minimum_required(VERSION 3.30)`: the same answers on 3.31.10 and 4.1.3.
- A check of coverage has to fail when coverage is lost, so I broke that most, on both versions:

| My break | Says |
|---|---|
| An entry left out: Undo's; the nightly one's | `in no entry` (each) |
| A group's tag no longer left out of the rest | `again in` |
| The shard's number worked out wrongly; a shard too few | cases lost, and cases twice; 16 lost |
| The order not declared | `a shard of a shuffled list` |
| More shards than cases; a misspelt tag | `has no case` |

- It lists 56 cases of the application's program in 25 entries and 83 of the assistant's in 5. One case is outside it, being hidden: `[.][cost]`, GARAGE's.
- Its longest entries here, beside my own builds: `assistant.sim.4` 77 s, `shell.app.cases.3` 65 s, `.2` 63 s. LOW: on a slower runner those two come near the 90 s.

## 22. `iex-scope-events.patch`: GO

- **Taken:** sha256 `6ca5ac7a…`. The dev tree compiles it. It changes nothing drawn today: no golden moves.

| My break in `events()` | Fails |
|---|---|
| The shortest stretch taken; a stretch cut at the cycle's end; the closing a degree early | `ScopeTests.cpp:226`, `:227`; `:226`; both |
| Off the seat only above a tenth of the lift | a SCOPE golden |

- **Colour:** it says nothing by colour.

## 23. The exhaust pilot's last three: GO

- **Found in the stack (MEASURED):** with `iex-engine-named` and the pilot both in, `ui.exhaust.scale.goldens` failed on `exhaust.scale.v16` alone: the title is "V16", the golden had "16 cylinders". Each patch is green without the other.
  `iex-pilot-names` makes that golden again: it is the fingerprint I measured, and I looked at the picture. With it the exhaust, SCOPE, gesture and frame cases are 99 of 99.
- `iex-pilot-gesture` needs `ie1-gesture-closed`, on the branch since.

| My break | Fails (`ExhaustScaleTests.cpp`) |
|---|---|
| The scale's inches to one place | none on `-third`; `:487` with `-names` |
| The scale said half as big; "mm" whatever the unit | all ten goldens; `:483` |
| A click, or a hover, that opens a gesture and leaves it | `:161` (each) |

- **Nightly** on the stack of sections 21 to 23, 9 of 9: `ui.scope.pictures`, `ui.frame.pictures`, `ui.exhaust.sheet.pictures`, `ui.stages.help.pictures`, `ui.build.reverse`, `shell.workspace.scope` and `.exhaust`,
  `shell.app.cases.nightly`, `shell.app.pilot.bake`.
- **Colour:** none of the three says anything by colour.

## 24. `m3-script-whole.patch` with `m3-script-held.patch`, and `m3-testing-doc.patch`: GO

- **Taken:** sha256 `40a0ffb9…`, `78214d18…`, `ad206ed9…`, on the tip `5f55224f` with every patch that waited, 21 in all. `m3-script-held` applies only after `m3-names-rest`; M3's order has it so.
- No warning, lint ok (678 sources), **the whole default tier 892 of 892**. (Run with the testing page as first filed; only its words changed since.)
- **The application's tree** (alone compiles `app/Main.cpp`): `shell.window`, `shell.headless`, `shell.probe`, `shell.app.window` and `.commands`, nightly ones too, on the idle machine: **42 of 42**. **Nightly in the dev tree,**
  every one that runs a script: 20 of 20.
- **Does a run ever go on for ever? Not that I found (MEASURED):** the window closed in mid-script, or on an open await of 30 s; 40 checks a millisecond apart; the same with the window minimised (ended after 21 s). Each run that
  left lines unrun failed and named them. `tee-headless` whose `end` falls between two frames makes that end's checks.

| My break | With `-whole` alone | With `-held` |
|---|---|---|
| The window counts no failure for lines never run | **NO TEST FAILS** | `shell.window.await.minimised` |
| The same in `tee-headless` | **NO TEST FAILS** | `shell.headless.short` |
| No two frames after the last line | **NO TEST FAILS** | `shell.window.open` |
| The window ends at its `end` | `shell.window.fullscreen` | that, and `shell.window.open` |
| The end's own checks not waited for, or dropped, in `tee-headless` | `shell.headless.tone` (each) | not run again |
| A check not made is no failure; an await not counted | `FilesTest.cpp:276`; `:268` | not run again |
| The 10 s not put off by a line read; the 10 s made 0.1 s | **NO TEST FAILS** (each) | not held, as its page says |

- The first two were MEDIUM, that being the patch's promise. The last is LOW and stays.
- LOW, mended by `-held`: a line written after `end` was dropped in silence, and the run said "0 of 0 lines run … ok". It is refused now.
- **What changes for others:** `tee-headless` with `--frames` or `--seconds` shorter than its script now fails. Nothing in the repository does that but the new test.
- `m3-testing-doc` says what I measured. Its new rule, that a pass pattern must end with the verdict, is right: ctest reads no exit code beside a pattern.
- **Not run:** Windows, macOS. **Colour:** nothing here is drawn.

## 25. H2's load's waits, as filed `7cd4c0b4…`: GO

- **Taken:** sha256 `7cd4c0b4…`, over the 21 of section 24 and `iex-overprints`. No warning, lint ok (681 sources), **the whole default tier 911 of 911**. The dev tree compiles every file.
- **Not tests only by its files:** five lines of `Tools.cpp` and a hook in `Tools.h`, `Host::jobGiven`, empty in the app. No behaviour changes (READ).
- **The cause is as its page says.** The old case failed here at `:588` and `:590`: with the drain 20 ms slower after a job; once with no pause, four cases side by side; and in 1 run of 5 beside my tier.

| The two new cases, with | Passed |
|---|---|
| 20 ms in the drain after each job | 4 of 4 |
| The worker 20 ms late to post | 2 of 2 |
| 60 ms and 30 ms, both | 2 of 2 |
| My whole tier beside them, at a lower priority | 7 of 7 |

| My break in `Tools.cpp` | Fails (`ToolsTest.cpp`) |
|---|---|
| **The second job given a full job and gesture**; the first's time half counted | `:637` (each) |
| The first job given no gesture | `:633`, `:634` |
| The first wait forgotten; the wait begun again each frame; the hand not looked at after the answer; never refused | `:510` (each) |
| Refused in other words | `:552`, `:595` |
| The second given less than it may have; the first's wait not cancellable | **NO TEST FAILS** (each) |

- LOW: the last row.
- **Which other cases count on the machine's pace?** I ran all 117 of the assistant's under three pauses: 20 ms in the drain, 20 ms before each post, and 60 with 30. Beside the case above, two fail:
  - MEDIUM: "get_status waits for the app to settle …, and not while minimised", at `waited < 0.1` (`:1444` before this patch). The figure is rounded to a tenth, so under three of the rig's frames may pass between the call and its
    job. **A worker 4 ms late fails it in 2 runs of 3, 8 ms in 3 of 3.** It is the next likely red on Windows.
  - LOW: "a turn's limits hold, and one driver at a time" (`:748`, `:751`): three calls within 1 s of the rig's clock. 30 ms late a call fails it in 2 of 3.
  - A margin that only a pause somewhere else would cross is not found by this.
- LOW, READ: in the rig, `get_status` reads the frame's plain `clock` on the worker while the frame's thread writes it. The app's clock is real.

## 26. `iex-overprints.patch`: the first filing's GO withdrawn; GO for `5d15ed24…`

- **A fault I missed:** each compressor's name took its place anew every frame, so at full throttle it jumped, about 100 times in ten seconds (the lead's figure). I swept still points and never a moving one.
- **Then a finding of mine that was wrong.** On the second filing (`b3997f07…`) I reported names standing up to 125 px from their points. My rig had given the page no map from the simulator, so it drew its own sketch, which the application shows only
  while the engine gives none. On the simulator's map no name was over 17 px off. Withdrawn the same hour; IE-X's question found it.
- **The filing of now, `5d15ed24…`:** a name takes one of the eight places by its point, or is not shown. MEASURED: all ten two-compressor builds that are no part file, driven 24 s each by the running simulator on its own map: never a point
  on the map without its name, never over 20 px off. Ink over ink: none that was not there before the patch, on 73 boosted builds and 11826 frames.

| My break of `5d15ed24…` | Fails (`OverprintTests.cpp`) |
|---|---|
| A place never kept; both driven the same way | `:234` (each) |
| Four places for eight; the right alone | `:375`; `:172`, `:233`, `:234`, `:373`, `:375` |
| A name 24 px off | `:372` |

**What follows is of the first filing;** what it says of EXHAUST, and of AIR in small windows, holds for this one.


- **Taken:** sha256 `03c3e3ea…`, two commits, clean over the 21. The tier of section 25. Nightly 7 of 7: `shell.workspace.air`, `.exhaust` and `.garage`, `ui.frame.pictures`, `ui.exhaust.sheet.pictures`, `ui.stages.help.pictures`,
  `ui.build.reverse`. No golden moves.
- **Its tests try two builds a stage. I swept all 73 boosted ones** by the same rule for ink, at 54 sizes from the smallest detached window's (640 x 440) up, each with three operating points:

| | Frames with ink over ink, before | After |
|---|---|---|
| EXHAUST (at 27 sizes from 640 x 520, no point set) | 168 of 1971, on 14 builds | **0**; and 0 of 11826 in the larger sweep |
| AIR | 5159 of 11826 | 1833, none of them new |

- **AIR's 1833 are older than the patch** and only in a detached window: at 440 px high, or 640 wide. Seen there: the card's title run into "A SKETCH, NOT THE SIMULATOR'S". And with no flow yet, "no operating point yet" lies over SURGE in a stage
  up to 600 px high. LOW, for whoever takes AIR next.
- LOW, JUDGEMENT: **a name can stand far from its point.** Over the patch's own sweep of the map 86 % stand at 8 px, but 2.5 % beyond 60 px, and 223 of 16410 at 116 px, with no line to the point. There the number names nothing. Nearer the
  map's edge than most engines work; a shorter reach, or a thin line, would do.

| My break | Fails (`OverprintTests.cpp`) |
|---|---|
| Less room asked for the word; the converter's word measured as a shorter one | `:135` (each) |
| Names kept to the first ring; the points not kept clear | `:168`; `:162` |
| The second not told of the first; the column of numbers not kept clear | `:159` (each) |
| Left before right; 1 and 2 exchanged | AIR's goldens (each) |

- **Colour:** neither commit changes an ink.

## 27. The waits a machine's pace could turn: H2's, C's and M3's

- **`h2-load-waits-2` as landed (after the fact):** 9 of 9 under the pauses of section 25 and beside my tier. The second job given everything again fails `:589`. LOW: it no longer asks that the owner was asked.
- **`c-dyno-wait` as landed (after the fact):** 12 of 12 beside my tier. An older curve handed back fails `DynoTest.cpp:211`, `:212`; a cache that never answers, `:174`, `:204`.
- **`h2-assistant-waits`:** the two cases I found and the rig's clock. All 117 of the assistant's cases, each in a process of its own beside a whole tier: **0 failed** with 20 ms in the drain, 0 with 20 ms before each post, 0 with 60 and 30.

| My break in `Tools.cpp` | Fails (`ToolsTest.cpp`) |
|---|---|
| A minimised window waited on like any other; the wait never ended by its seconds; `waited` said a tenth long | `:1530`; `:1521` to `:1523`; `:1509`, `:1523`, `:1532` |
| The load's second job given less than it may have; its first wait not cancellable (my two LOWs) | `:653`; `:510` |

- **`h2-assistant-waits-2`, first filing `e4564c0e…`: held back.** MEDIUM, MEASURED: with minutes given to its tickets, no case saw a `get_status` or a `set_fields` given a plain job's 2 s. In the application a wait of 10 s would then end as a
  timeout after 2. The cases before it did see it. **Refiled `625f8adf…`:** the seconds given are asked for, and the two breaks fail `:1894`, `:1906`; and `:482`. GO.
  - Its socket case fails when a call is answered before it is ended (`McpTest.cpp:1027`), and the wake called under the inbox's lock fails `InboxTest.cpp:168`.
- **`m3-clock-waits`:** beside my tier and the sweep the wake's case failed 0 of 40, the audio's 0 of 10. `settle()` I only read; it is right.

| My break | Fails |
|---|---|
| A timer each time it is asked; at once; after 40 ms; never | `AssistantWakeTest.cpp:122`; `:116`, `:119`; `:119`; `:117` |
| The frames counted 500 times | `AudioDeviceTest.cpp:76` |

## 28. The whole tier over all of it

- On the tip `b225fe10` with the 24 patches of my queue that had not landed, as they are filed now (`iex-overprints` `5d15ed24…` and `h2-assistant-waits-2` `625f8adf…` among them): all clean, no warning, lint ok (682 sources),
  **the whole default tier 922 of 922** (19:23 to 19:39 UTC, 22 Dec).
- **Nightly, 13 of 13:** `shell.workspace.` `scope`, `tune`, `air`, `exhaust`, `valves` and `garage`; `shell.app.cases.nightly`; `ui.scope.pictures`, `ui.frame.pictures`, `ui.exhaust.sheet.pictures`, `ui.stages.help.pictures`,
  `ui.build.reverse`, and the new `ui.build.overprint.near.pictures`.
- **Not run on this tree:** the application's tree and its window tests (last run in section 24, on M3's seven as they are now), Windows, macOS.

## 29. AIR in a small window, and the overprints' group: GO

- **Run:** `iex-air-small`, `-small-2`, `-mismatch`, IE-1's five and `m3-script-says` as first filed, over what waited on `b225fe10` (before the simulator's window): **the whole default tier 930 of 930**, nightly 12 of 12, no warning, lint ok.
  `iex-overprint-foot`, `-group`, `iex-air-vanes`, `ie1-over-cases-2` and M3's two as filed now: their own cases and goldens on `33199514`, and the whole tier in section 32.
- **Words over words, MEASURED:** 45 boosted builds, the page's sketch and the simulator's map, 64 sizes, 5760 frames: 1069 before, **0** after `iex-air-small`. With `-small-2`, and with no, two and all six warnings: 0 of 7560.
- **It changes the main window too,** which its first message did not say: at 1100 x 700 with all six warnings the map's column of numbers is short lines. Better: the old one ran under the cockpit's bar. The message says it now.
- **A case that asks only that nothing meets is satisfied by deleting the word** (the lead's question, after VER-E). In `iex-overprints` and `iex-air-small` seven of my eight deletions failed nothing: CHOKE, the speeds' numbers, the
  efficiency, "A SKETCH", kg/s, the ratio's numbers, TURBINES. With `-small-2` **all eight fail** (`OverprintTests.cpp:255`, `:503`, `:536`, `:538`).
- **`iex-air-mismatch`: the old golden held the fault.** "NITROUS ON" cut by the card's edge, the bottle's line outside it. The two pictures differ on that card's lower part alone. One shipped build is touched, `inline-five-turbo-rally`.
- **`iex-air-vanes`:** the four goldens differ, pixel for pixel, in one box each: VANES and its number beside DRIVE. `air.frame.small` does not change at all.
- **`iex-overprint-foot`:** 0.9 hides nothing I could make: a name lost low on the map, between 0.9 and 1, or high, fails (`:623`, `:625`), and so do four places for eight.
- **`iex-overprint-group`, counted:** 59 default cases, each in exactly one default entry; none dropped, none twice. Why it was asked for: `ui.build` took 68 s alone here, near 100 s at CI's pace.

| My break that **NO TEST FAILS** | |
|---|---|
| A press on NITROUS answered where its lamp used to be (`-mismatch`) | LOW |
| A name lost on a point that is on the map while the other point is under its foot (`-foot`) | LOW, so before |

- Caught, among others: VANES not said, its closing said for its opening, said of every turbo, or on the wrong line; the sketch's sentence never shortened; every number of an axis kept; NITROUS ON said ARMED; the bottle left where it was.

## 30. IE-1's words: GO for the cases; a miss of mine on LISTEN

- **`ie1-over-cases`** asks for its words by name. Caught: LIMITER not said, or SHIFT said for it, where the scale's unit leaves no room (`TextOverTests.cpp:98`); the split without its star (`:144`); an axle's titles gone; one wall alone with its
  word (`:190`); PEAK by its first place only (`:224`). Two gaps I found are held by **`ie1-over-cases-2`**: the axles' titles exchanged (`:142`), and a stated split starred, in the gearbox or in its own box (`:203`).
- **My GO on `ie1-listen-bike` as `2f66626e…` was wrong.** It lost a source's name on `bike-naked-twin`, and VER-E found it. I had broken its cases and never compared which names stand on the page before and after, as I had for AIR. IE-1 has
  refiled it (`c7c17295…`); VER-E reads that one. From here that comparison is part of every drawing patch I read.

## 31. `m3-script-says.patch` and `m3-window-inert.patch`: GO

- **`m3-script-says`:** the application's tree, window, headless, probe and `shell.app.window` and `.commands`, nightly ones too: 43 of 43 (as first filed; the code is the same). Nothing that CI, ctest or `docs/controls.md` runs relied on a
  silent line, and every key that page names is known. After a failed line the later checks read the true state.
- In its first filing no test held the window's `quality` with no simulator, nor its `open` that fails. Refiled: each of the three breaks fails `shell.window.await.minimised`. Caught already: a parameter nothing has and `pointer` in the window; a
  `windowkey` one off (`shell.window.fullscreen`); `open` in `tee-headless` (`shell.headless.says`).
- **`m3-window-inert`,** tests only: F9 taken and nothing done fails `WindowStateTest.cpp:552`; F12 writing a field `:556`, `:557`; F4 showing SCOPE `:560`. Its case passed 3 of 3 idle and 3 of 3 with the process stopped 0.35 s in every 0.47;
  **but the old case passed that too, so my stall shows nothing.** That the old one fails under a stall rests on M3's and VER-G's measures.

## 32. The independent count with the simulator's window and its bake

- **On `33199514`** (the branch's tip at 21:44 UTC, 22 December; nothing waiting on it): **the whole default tier 964 of 964**, none failed, no warning, lint ok (685 sources).
- The application's tree on the same commit: window, headless, probe, `shell.app.window` and `shell.app.commands`, the nightly ones too: **42 of 42**. The window's cases ran after the tier had ended, on a quiet machine.
- **On `5a5aeb83`** (ENGINE's pilot and section and IE-X's six landed) **with `iex-air-vanes`, `ie1-over-cases-2`, `m3-window-inert` and `m3-script-says`: 986 of 986**, none failed, no warning, lint ok (695 sources); the same cases of the
  application's tree **43 of 43**. This is those four's whole tier, which sections 29 to 31 did not have. `ui.build` took 62 s in it, for a limit of 90.
- **Not in either count:** `ie1-listen-bike` as refiled, which landed after; the rest of the nightly tier; Windows and macOS.

## 33. `m3-ui-entries.patch` (`32461db6…`): GO

- **Run** on `e6766f04`'s code: **the whole default tier 991 of 991**, no warning, lint ok (697 sources); the nightly `ui.build*` 10 of 10, the reverse run with the same 63 cases (229 s).
- **My count is M3's:** the program lists the same 72 names before and after; each is in exactly one of 17 entries, 63 of them by day. The check says the same under CMake 4.1.3 and 3.31.10. No script of ours reads `--list`.
- **Alone here:** `ui.build` 25.5 s (51 in the tier), `tune.rows` 28.7 s, the others 14.8 to 22.3 s. What Windows will take is M3's estimate; I measured none.
- **Caught by `ui.build.entries`, by the case's name:** `--group` that ignores `--except`; a whole name read as a prefix; the pictures run by "all"; the entry of `tune.rows` gone.
- **NO TEST FAILED, all LOW:** a group misspelt in the list (its cases fall back into `ui.build` in silence); a default group labelled nightly; the reverse run's own list; `tune.rows` without a builds folder of its own. M3's `m3-ui-entries-2` answers them.
  A case that the program lists and does not run would not be seen either.
- As first filed it did not apply after `iec-listen-case`, nor that after it: one line. The refile is the same patch over it.

## 34. `ie3-window-edit.patch` as refiled (`f42f89e0…`), with `ie3-window-count.diff`: GO

- **Run** on `f29081c5`, the application's tree, on a quiet machine: window, headless, probe, `shell.app.window` and `.commands`, the nightly ones too: **44 of 44**, no warning. Eighteen window tests by day, as `build.yml` now counts. No whole default tier: it changes `app/`, `tests/shell/`, documents and `build.yml`.
- **A `pointer` line in the window does what it says.** With scripts of my own: a knob dragged 50 px goes to 1.0 to 1.3 L, as in `tee-headless`; at a display scale of 2 `engine-edit.txt` passes 7 of 7; a click at 5000 5000 and one at -1 5 fail by their lines' numbers,
  one on the last pixel does not. `wheel` and `shot` still fail there. In the first filing the first three did nothing in silence (M3's finding).

| Break | |
|---|---|
| A move does not say how far it went; a press has no frame of its own | `shell.window.ref`, **nightly only** |
| A press outside is silent; `wheel` and `shot` are silent | `shell.window.await.minimised` |
| The button never let go | `shell.window.edit` |
| The display's scale ignored | **NO TEST FAILS** (LOW: I ran a scale of 2 by hand) |
| `pointer click` only presses | **NO TEST FAILS** (LOW) |

- **Not run:** macOS and Windows: no test sends the window's pointer lines there. It asks for `[soak]`.

## 35. `iex-exhaust-listen.patch` (`aa93c458…`): NO GO as filed

- **Run** on `36dab8a1` with the pilot's five: as filed, no failure in 66 listenings (63 with a hand). `ui.build.exhauststill` passes, some 2.5 s inside `ui.build`.
- Each break is put into what the case hears, at the write; the failures are of 63:

| Break | Fail |
|---|---|
| **HIGH: nothing is sent to the engine** | **0** |
| Only the first pipe of each row is sent | **0** |
| **HIGH: a bump of 2 ms in both ears, 0.01, 0.02 or 0.05 high** (the idles' loudest samples are 0.032 to 0.046) | **0** each |
| One sample of 0.0035 or 0.01 in the right ear alone; 0.01 in the left | 63 each |
| The right ear silent from the write on | 63 |

- **The cures are in `ie3-listen-case`:** the sound differs from the engine left alone, in each ear; and the corner over 48 samples. **The eleven rows are quiet by that meter too:** at most 1.40 times the idle's own (the tail's bore dragged), for a limit of 1.7,
  and all 63 differ in both ears. Measured before N1's glide landed.
- **What the meter would not hear:** at 1.7, my bump of 0.01 is heard at every write on `first.json` and at none on the other two, whose idles are rougher. "Only the first pipe sent" passes both checks.
- LOW: the second limit lets a tick reach 13 times the idle's own on `first.json` and 10 on the V8. `exhauststill` presses each 36 px; a smaller handle can slip between (READ).
- **The three rows that tick** are named in the file's head with their figures. Enough, I think: nobody can read green there as "EXHAUST is quiet" (JUDGEMENT).

## 36. `m3-ui-entries-2.patch` (`613dab74…`) and `-3` (`ebe1371e…`): GO

- **`-2`** over `iec-listen-case` and the split, on `0dd241d1`: **the whole default tier 994 of 994**, no warning, lint ok (698 sources); the reverse run and two nightly listening entries 3 of 3. CMake 3.31.10 configures it and writes the same two lists to the byte as 4.1.3.
  A group misspelt, and a nightly group without its label, stop the configure. A group without its last dot and an `--except` that no case has: exit 2.
- Two breaks passed `-2`, both LOW, and `-3` answers them: the reverse run's check read a copy of its arguments; nothing held that each entry has a folder of its own.
- **`-3`** on `b177677f`, with the pilot's five of IE-X and `iex-exhaust-listen` as `4ad9f240…`: **the whole default tier 1003 of 1003**, no warning, lint ok (706 sources). A first run of it was cut off by my machine's restart after 51 tests, none failed; this is a new whole run.
  The reverse run without the default groups fails `ui.build.entries.reverse`; every folder shared, or `tune.rows` in `ui.build`'s, fails `ui.build.entries`. A program that says one folder and uses another passes; contrived.

## 37. `iex-exhaust-listen.patch` again, and a gap in ENGINE's case

- **`4ad9f240…`** hears a hand that sends nothing, and the thump. **I gave it a GO before I had read all my own counts, and withdrew it minutes later:** one of them, an ear silent from the first write on, failed 20 listenings of 60.
  The sound was kept from the first write's frame on, so a jump between the last sample before the write and the first after it was in no measure.
- **HIGH, measured:** both ears shifted by 0.01 or 0.03 from that sample on: 0 of 60 fail; the same 0.01 from 300 samples later: 60.
- **ENGINE's case on the branch had it too** (`82eed94c`), for the typed bore alone: 0 failures, and 10 of 10 hands from 300 samples later. With one frame more kept, today's engine passes, so **no click was hiding there**. IE-3's `ie3-listen-first-write` closes it; VER-G reads that.
- **`af9aa5ba…`** keeps the frame before the write; nothing else differs. **Twelve starts of the engine** (VER-G's way: the starter held 0 to 5600 samples longer), 720 listenings: none fails.
  The nearest, all on the V8, as a share of the limit: a thump 0.96, a tick 0.94, the first 20 ms 0.88, the loudest sample 0.60.
- At one later moment IE-X found a quiet row over its thump limit (1.413 for 1.4), and is refiling with **1.7** for the thump and **0.33** for the first 20 ms. My breaks at those two limits, listenings that fail of 60:

| Break | At 1.7 and 0.33 | As `4ad9f240…` |
|---|---|---|
| Nothing sent | 60 | 60 |
| The first pipe of each row alone (12 have one value) | 48 | 48 |
| A shift of 0.01 from the write's first sample; 0.005 | 58; 40 | **0**; not run |
| One ear silent from the first write on | 60 | **20** |
| A bump of 2 ms, 0.01, at the first write | 60 | 60 |
| One sample of 0.0035 in the left ear, at each write | 57 | 57 |
| A bump of 2 ms half a second after the last write: 0.01; 0.02 | 19; 50 | 28; 57 |

- **What it will not hear well:** the late bump of 0.01, which is heard on `first.json` and on one row of the roadster, on none of the V8's. The case is red all the same.
- **One oddity:** on the V8, at the start held 5600 longer, three different pipes' rows all reach 0.88 of the 20 ms limit, within a thousandth, two of them by a sixtieth of their way. At the start as filed those drags are under 0.01 of it. I take it for one event of the engine's own that any small
  change tips (JUDGEMENT; IE-X's own run has the same 0.22). It is the limit most likely to need another look.
- **Not run:** Windows and macOS; `ui.build.exhauststill`'s grid is still 36 px.

## 38. `iex-exhaust-listen.patch` as `f24e7efe…`: GO

- **Against `af9aa5ba…`:** the thump's limit 1.7, the first 20 ms' 0.33, and one new check: for the first 96 samples after the first write the two engines sound the same to the last bit. Nothing else.
- **Twelve starts, 720 listenings: none fails.** The nearest to a limit: a tick 0.94 of it, a thump 0.79, the first 20 ms 0.67, the loudest sample 0.60. The soonest that any row is heard is **190 samples** after the write, twice the check's 96.
- **Ten breaks, listenings that fail of 60:** nothing sent 60; the first pipe of each row alone 48 (the other 12 have one value); a shift of the sound from the write's first sample of 0.01, 60, and of 0.0005, 60; the same of 0.01 from 300 samples later, 58; a 2 ms bump of 0.01 at
  the first write 60; one ear silent 60; one sample of 0.0035 in the left ear at each write 57; a 2 ms bump half a second after the last write, 0.01: 19, 0.02: 50. Each turns the case red.
- LOW, a comment: "more than 4 ms at every moment tried" is 3.96 ms at one of mine.
- **On what it stands:** the case on `0cd1f40e`'s simulator, on Linux; the whole default tier of section 36 had its second filing, whose default case is the same. The new check needs two runs that are alike to the last bit until the write. Both come from one program,
  so I expect it to hold on Windows and macOS (JUDGEMENT); nobody has run it there. **It should be run once more on the simulator of the third window before it lands.**

## 39. The same case on the third window's simulator: the tick's limit has too little room

- **On** `7dcd069b` with `g-valvesolve-default-0` (`ff04e7a1…`; `sim/` is `3c625e09`) and the pilot's five; the bake is not in it. The twelve starts of section 38: 0 of 720 fail, but the tick reads 0.98 of its limit, where it read 0.94.
- **My twelve starts stepped over the place.** That row alone (the V8's main pipe's bore out, typed), each 80 samples from 0 to 8000: **over at 6 of 101**, from 3440 to 3840, at most 1.08 of the limit: 0.00144, 3.6 times the idle's own, some 6 ms after the write.
  It climbs smoothly to that and falls, so I take it for what the pipe does and not for a fault (JUDGEMENT). The same is likely on the simulator before it; not measured, so "none of 720" in section 38 says less than it seems to.
- **Every row, three engines, 41 starts 160 samples apart, a whole cycle: 3 of 2460 listenings fail,** that row each time. No other limit is near: a thump 0.75 of its own, the first 20 ms 0.63. No row is heard sooner than 190 samples.
- **The figure:** the limit in force there is 0.02 of the idle's loudest sample; the row reaches 0.0216. 0.03 would leave it at 0.72 of the limit, and a single sample of 0.0035 is still over it more than three times on that engine (by arithmetic: not run).
  What must be read again at a new number: the exhaust's own glide taken away, which stood at 21 of 60.
- **As filed the case is green and does not waver:** it starts at 0 only, where the row reads 0.70.

## 40. `iex-listen-limit.patch` (`d653b00f…`), over the case: GO for the two together

- One number, the tick's second limit 0.03 for 0.02, and comments. They name the worst figure, the 41 moments and the simulator (`3c625e09`), and ask for a new reading when the idle moves. Read and run as `5c5a8a9d…`; the refile differs in a comment alone, builds without a warning, lint ok (707 sources).
- **On the third window's simulator, of 60 listenings:** clean 0 fail, at the start as filed and at 3440, 3600, 3680 and 3840, where the row went over. Its worst, 0.0216, is now 0.72 of the limit. The whole cycle was not run again: the change only loosens, and those three were all that failed of 2460.
- **Breaks:** one sample of 0.0035 in the left ear 58; the exhaust's own glide taken away 19 (20 at the old number, by IE-X); a shift of 0.01 from 300 samples after the write 58; a 2 ms bump of 0.02 half a second after the last write 57. IE-X's two counts are mine.
- **Not run:** Windows, macOS, a whole tier with these two (section 36's had the case's second filing); the simulator with its bake.

## 41. `iex-listen-tail-bore.patch` (`98c6cbbe…`): GO, in one push with `g-solve-open`

- One row more in the pipes' listening case, the tail's bore 45 to 60 mm, and the head's words. Run as `389ff0a5…`; the refile differs in comments alone, builds without a warning, lint ok (708 sources).
- **On what:** `0950240d`, `g-valvesolve-default-0`, `g-solve-open` (`1751a3c3…`), the pilot's five, the case, its limit: all clean, `sim/` is `04bfb68e`. The bake is not in it.
- **42 starts over a whole cycle, 66 listenings each: none of 2772 fails.** Asked again for every row, since the new one states the tail at 45 mm in all their runs. The nearest: a tick 0.52 of its limit, a thump 0.71, the first 20 ms 0.52. The new row: 0.50, 0.66, 0.07.
- **Breaks, of 66:** one sample of 0.0035 in the left ear 63; the mend's half for the builder taken away 2, the bore typed on `first.json` and on the V8, as its author says (so without the mend the row is red); the loss left out of the flow read again 6, that row each time.
- **A gap, in `g-solve-open` and not in this patch, MEASURED: its half for the older exhaust (`exhaust.fm`) taken away, nothing here fails.** The case's three engines use the builder, and so does `first.json`, the mend's own case. `sim/engine.fm` glides the older exhaust's tail bore while the
  engine runs (READ), so it is live code that no test has heard at work.
- LOW, a comment: a row is heard 181 samples after the write at the soonest now, not 190; the check asks 96.
- **Not run:** a whole tier with these, Windows, macOS, `g-solve-open`'s own cases: I have not reviewed that patch.

## 42. The nightly entries on the third window's baked tip: one red, the one known

- **On `72d04bea`** (`sim/` `5a71fa80`, `content/builds` `1c0dab3f`), Linux, 23 December, 11:09 to 11:39 UTC. Each entry once, no red run again; no warning in the build.
- **Every nightly entry that is no combination and no `ui.build`: 100 of the 249. 99 passed, 1 failed,** none skipped, 25 min 42 s at three together. `host.sim.nightly` took 685 s.
- **The application's tree, its nine nightly window tests: 9 of 9,** one at a time on a quiet machine, 3 min 19 s. No other nightly entry stands in that tree alone.
- **The red: `exhaust.the shipped boosted builds read no valve chatter on a start, a pull and a lug (X-051)`,** `ValveTest.cpp`, five checks on three of its nine engines:

| Engine | Run | Read, for 0 | Line |
|---|---|---|---|
| `kei-660-triple-turbo` | pull | chatter 2 | `:466` |
| `straight-six-twin-turbo-30` | pull | floored 20 | `:468` |
| `inline-five-turbo-rally` | cold start | floored 10 | `:468` |
| `inline-five-turbo-rally` | pull | chatter 24, floored 2354 | `:466`, `:468` |

- The cause, READ: the case guards the converged solve and does not state it, and the default is the passes since this window. No other entry of the 109 fails for that. The rally five's 2354 is what that build does under the default that ships: a figure for G, whatever the case comes to state.
- **Not run here:** the 138 combinations (X's), the 11 `ui.build` ones, Windows, macOS; what landed after `72d04bea`.

## 43. `g-solve-open.patch` as refiled (`fd920df4…`): the older exhaust's case, GO WITH one check

- **What I read:** the new case, and that the mend's code is the filing before's. Not a review of the mend. On `7c2da4b4`: applies clean, `sim/` `9e3a0d34`, no warning, lint ok (711 sources); `[radiate]` 2 of 2. No tier run.
- **The gap of section 41 is closed.** Breaks, the dragged corner over the engine's own, bound 6 (2.28 as filed):

| Break | Dragged | |
|---|---|---|
| The older exhaust's half taken away | 23.99 | fails, `RadiateTest.cpp:145` (the commit and G's page say `:143`) |
| Its area never remembered; the half kept for side 1 only | 23.99 | fails |
| The loss left out of its flow read again | 882 | fails |
| The builder's half taken away | - | the first case fails, `:121`, 26.92 |
| **Nothing written: the hand's `setSpec` gone** | 1.00 | **NO TEST FAILS** |
| **The tail's bore never glides (`engine.fm`, `pipesGlide`)** | 2.54 | **NO TEST FAILS** |

- **MEDIUM:** so the case is green when the tail it is about does not move. It checks that the engine has the older exhaust, not that the bore arrived. The cure is small: read `engine.bore` back at the end, and ask that the dragged sound differs from the one left alone.
  The first catches a hand that sends nothing; a tail that stands still needs its own bore read, if anything says it.
- **Twenty-four starts,** 320 samples apart, a whole cycle and more: dragged 1.40 to 2.70, typed 2.44 to 5.73. The bound has room for the dragged one at all of them.
- **The typed row, printed and not judged:** its line says so in those words, and gives the figure: it does not mislead whoever reads it (JUDGEMENT). ctest shows it only when the case fails or is asked to talk. The case's title says more than it holds, "is not heard as a tick": only the drag is judged, and 6 times is twice
  what the listening cases call a tick. LOW.
- **What is left of the typed row is not the tail's:** with the tail's bore held still it reads 4.89, for 5.31. That agrees with G's reading, the pipe before it.
- **`iex-listen-tail-bore`'s head (`98c6cbbe…`) does not say what is left.** It takes the tail's bore out of the known ticks and adds no word. The V8's typed row is over three times its old idle at every start by G's meter, and passes for the case's other limit, 0.03 of the loudest sample. It wants a line
  with G's figures (`first` 2.91, 22 of 75 starts at 3 or over; the V8 4.61, every start). IE-X is refiling it on `Listen.h` as it is; the GO of section 41 is for the file it names, and the refile is to be read again.

## 44. `g-solve-open.patch` refiled again (`384095ae…`): the older exhaust's case, GO

- **What changed:** the case alone; `sim/` is `9e3a0d34` as before. The bore is read back, the dragged sound's energy must be over 1 % from the engine left alone, and the title says what is held. No warning, lint ok (711 sources), `[radiate]` 2 of 2. No tier run; the mend itself is not reviewed by me.
- **Breaks:** nothing written fails at `RadiateTest.cpp:161`; the older half taken away at `:165` (23.99 for 6); the bore written in the last block, too late to be heard, at `:163`.
- **NO TEST FAILS, LOW, and its page says so:** the tail's bore held still in `engine.fm`. **It can be caught with no new field:** the drag moves the energy by 21.2 to 21.7 % at 24 starts, and by 11.0 to 11.6 % at 12 starts with the tail still. A floor of 16 % in place of 1 % lies between.
- A break of mine that did not compile ran the old program and passed; I made it again before counting it.

## 45. `g-solve-open.patch`, third and fourth filings (`861ac21f…`, `1fd397ae…`): the older exhaust's case, GO

- **What changed:** a telemetry field, `tel.exhaust.tailD`, and the case reads the tail's bore from it; `sim/` is `afc2e329` in both, the fourth changes tests only. No warning, lint ok, `[radiate]` 2 of 2. No tier run; the mend itself is not reviewed by me.
- **Breaks, all caught:** the field left at 0 under the builder `RadiateTest.cpp:144`; the builder's half away `:149`; the tail held still `:186`; the older half away `:191` (23.99 for 6). In the third filing: nothing written `:171`; the tail jumping with no glide `:180` (705).
- So the tail that stands still, green in sections 43 and 44, now fails. **Whether a field is worth that is the lead's:** `384095ae…` with a floor of 16 % does it with none.
- The tail lands at 1.1035 where the formula says 1.1074. G gives the clamp of the swept volume as the cause, by reading; I did not trace it.
- Two of my breaks first ran a stale program, having not compiled; I made both again before counting them.

## 46. `iex-listen-moved.patch` (`f48c87e4…`): GO WITH one change

- **What it is:** tests only; the pipes' and runners' sizes listened to through the shared `Listen.h`. `sim/` `5a71fa80`. Lint ok (711 sources). `build.exhaustnightly.listen` as filed: 0 of 78 fail (383 s, four at a time). `ui.build.entries`, its reverse and the still case pass. I ran no whole tier; IE-X reports 1006 of 1006.
- **More starts:** 26 for each engine (160 and 320 on from each 480, to 6400), 1560 listenings: none fails.
- **MEDIUM: the V8 has a start the case does not name, at 0.92 of a bound.** The runners' bore out, typed, 5440 samples on: the thump. Its neighbours read 0.71 (5280), 0.56 (5360), 0.66 (5520) and 0.80 (5600). It passes, but it is over the 0.9 `Listen.h` keeps as room, and the comment says 0.75 at most. The change: name that start or a worse one, give the thump's bound its room, and correct the comment.

| Break, as the engine is heard | Fails, of 78 |
|---|---|
| A tick of 0.0035 in the left ear alone | 76 |
| A step of 0.01, 300 samples after the write | 78 |
| The left ear deaf | 78 |
| The write heard late, 0.01 / 0.02 | 25 / 78 |
| **A 2 ms bump of 0.005 on the first write alone, 300 samples on** | **0** |

- **The last row, LOW:** only the first write's own thump meter can hear it. It reads 1.02 to 1.05 on `first`, 0.71 to 0.76 on the roadster and 0.55 to 0.77 on the V8, for a bound of 1.2; the V8 as filed already reads up to 0.77. No one bound catches that bump on all three. 0.9 would catch it on `first`.

## 47. `iex-listen-tail-bore.patch` refiled (`35b989d6…`): GO with `g-solve-open`

- **Run on:** `aa059567` with `g-solve-open` `1fd397ae…` and `iex-listen-moved` `f48c87e4…` under it, `sim/` `afc2e329`. Clean, no warning, lint ok (716 sources). No whole tier on this stack.
- **What I read:** the tail's bore, typed, joins the rows at every moment, and the head now gives what is left of its tick with G's figures. That was the finding of section 43; it is answered.
- **As filed:** 0 of 90 fail; the most of any bound is 0.63.

| Break | Fails, of 90 |
|---|---|
| **The builder's half of the mend taken away** | **6**: the tail's bore, typed, on `first` and the V8 at each of three moments, and nothing else |
| A tick of 0.0035 in the left ear alone | 88 (the two that pass: the roadster at 0, the primaries' bore in, dragged and typed) |
| A bump of 0.01 | 90 |

- The six are why it must never land before the mend. The roadster's row passes without the mend, so it guards nothing there.
- **More starts:** 27 for each engine (80 and 320 on from each 480, to 6400), 1782 listenings: none fails; the most of any bound is 0.69.
- **The V8's 5440 reads 0.72 on this stack, for 0.92 on `iex-listen-moved` alone.** I first gave the mend as the cause: **wrong**, it is this patch's own (section 49). One reading, beside 5920. The rest of the 160 line, and the lines at 240, 400 and 0, were not read on this stack. Section 46's change is still wanted: `iex-listen-moved` may land first.

## 48. `iex-listen-moved.patch`, second and third filings: `b1bd0864…` not to land, `fee4233f…` GO

- **`b1bd0864…`:** the V8's 5440 is played and filed by name, as I asked. But its new bound on the first write's thump for `first.json`, 0.35, is under what that engine reads with nothing wrong: 0.4306 at 5600 and 0.3952 at 1280, red at `Listen.h:418`. The night would pass, a whole cycle would not. IE-X withdrew it. Part of the cause was mine: I had given 0.09 without saying it was of the named moments only.
- **`fee4233f…`:** the bounds are 0.5, 0.5 and 1.0, drawn by IE-X from every row typed at 75 starts. On `ed64e417`: clean, no warning, lint ok (717 sources), `ui.build.entries` and its reverse pass, `build.exhauststill` passes. No whole tier run by me.
- **As filed:** 0 of 81, and 0 of 81 with the room at 0.9.
- **More starts, the room at 0.9:** every row at 80, 240 and 400 on from each 480, 2400 listenings, none over. With section 46's 1560 at 160 and 320, set against the new bounds, the most is the filed 0.92, then 0.86 (`first`, 5600). The multiples of 480 are IE-X's reading.

| Break | Fails, of 81 |
|---|---|
| A tick of 0.0035 in the left ear alone | 79 |
| The left ear deaf | 81 |
| A 2 ms bump on the first write: 0.003 / 0.005 / 0.0075 | 26 / 52 / 52; **none on the V8**, LOW, and its comment says so |
| A bump of 0.01 after the hand has stopped | 19; none on the V8 |

## 49. `iex-listen-tail-bore.patch` (`35b989d6…`) over `fee4233f…`: GO WITH one change

- **Run on:** the tip of 17:49 UTC with `iex-listen-moved` `fee4233f…`, `g-solve-open` `1fd397ae…` and this, `sim/` `afc2e329`. Clean, no warning, lint ok (720 sources), `[radiate]` 2 of 2. No whole tier.
- **As filed, the room at 0.9:** 0 of 94. **The builder's half of the mend taken away:** 7 of 94, the tail's bore typed at every named moment of `first` (3) and the V8 (4), nothing else. The roadster's reads 0.91 of its bound there and passes.
- **The tail's row over a whole cycle,** 75 starts on each engine, dragged and typed, 450 listenings: none over the room; the most 0.70.
- **MEDIUM: the V8's filed row must lose its name in this patch.** At all 75 starts it reads 0.72 at the most, so the check over a whole cycle is red at `Listen.h:474`, "no longer needed, take it out". The night is green and only says it.
- **The cause is this patch, not the mend.** It states the tail's bore at the start of every run, so the V8 that is listened to is another one. MEASURED at 5440: with the mend and without this row 0.92; with neither 0.92; with this row, the mend's half taken away or not, 0.72. So `g-solve-open` with `iex-listen-moved` and without this patch still needs the name.

## 50. `iex-listen-tail-bore.patch` refiled (`9ad422aa…`): GO, in one push with `g-solve-open`

- **The change of section 49 is made:** the V8's filed row is out, and its comment gives the cause rightly (this patch's own row, not the mend).
- **Run on:** `68e828e3` with `iex-listen-moved`, `g-solve-open` `1fd397ae…` and this, `sim/` `afc2e329`: neither N1's pipes nor the wall switch. (This line first said N1's pipes were in: wrong, mine.) Clean, no warning, lint ok (720 sources). 0 of 94 with the room at 0.9; the most 0.79.
- **Read on the filing before it, `35b989d6…`, and not again:** the 75 starts, and the mend taken away (7 of 94). **Not run:** the whole tier.

## 51. `iex-listen-tail-length.patch` (`210ee5b8…`): GO, in one push with `g-wall-switch`

- **Run on:** `68e828e3` with N1's two pipes patches, `g-solve-open`, `g-wall-switch` `e8a9d9a4…`, `iex-listen-moved`, `iex-listen-tail-bore` `9ad422aa…` and this, `sim/` `9f3b4980`. Clean, no warning, lint ok (721 sources). No whole tier.
- **As filed, the room at 0.9:** 0 of 107.
- **Over a whole cycle, the room at 0.9:** every row at 75 starts on each of the three engines, 5400 listenings: none over but the one the patch files.

| Engine | The most of a bound |
|---|---|
| `twin-cam-roadster-18` | 0.85, the first write's thump, 5920, the tail's length out, typed |
| `first` | 0.77, a thump, 5280, the tail's length out, typed |
| `twin-turbo-hot-vee-v8-40` | **0.93**, a tick, 4320, the tail's length out, typed: the filed one |

- **How that was run:** each engine by itself, the V8 in three overlapping pieces. So the roadster's and `first`'s runs each end red at `Listen.h:474`: the V8's filed row is not in them. That is my cutting, not the patch: in the V8's own piece the row reads 0.93 at 4320. I stopped the V8's first piece at 3120, where the second had taken over. The check over a whole cycle has therefore not been run in one piece.
- **Over `g-wall-rise` `251f60f3…` as well** (`sim/` `cc252526`): 0 of 107, and the most of every bound is the same to two decimals. I ran its simulator files under this case; I have not reviewed that patch.

| Break of the mend | This case's 13 rows of the tail's length | `WallSwitchTest.cpp` |
|---|---|---|
| The wall's take-up away, both ways | 13 red | not run |
| The take-up away as the wall comes on, alone | 13 red | not run |
| **The slide as the wall goes off, away** | **0** | red at `:179` (0.354) and `:188` (0.271, 0.247, 0.258), for 0.2 |

- **LOW:** the row only lengthens the tail, so it hears a wall come on and never go off. The mend's own test holds the other half, and holds it well.
- **JUDGEMENT:** the V8's filed tick is 5.9 times the sharpest corner of its idle, and passes on the case's other limit, 0.03 of the loudest sample. It is said by name, which is right; nobody has said by ear that it is not heard.

## 52. `iex-listen-bottle.patch` (`8a3bca0f…`): GO, in one push with `g-filter-order`

- **Run on:** `d2f7c7b2` with the patches of section 51 and `g-filter-order` `ff47b355…`, `sim/` `50500f23`. Clean, no warning, lint ok (729 sources), `ui.build.entries` and its reverse pass, `[order]` 3 of 3. No whole tier.
- **As filed, the room at 0.9:** 0 of 12; the most 0.60. The 75 starts are IE-X's reading, not mine.

| Break | Fails, of 12 |
|---|---|
| The mend away | 12 |
| Its packing step away, alone | 12; `FilterOrderTest.cpp:116` (79.3), `:126` (54.6) and `:173` too |
| **Its wall step away, alone** | **0**; held by `FilterOrderTest.cpp:173` |
| A tick of 0.0035 in the left ear alone | 12 |
| The left ear deaf | 12 |
| A 2 ms bump of 0.0025 on the first write | 12 |
| A bump of 0.01 after the hand has stopped | 8 |

- **The other direction, which no case plays:** the resonator from 0.80 to 0.40, 0 of 12, the most 0.63; the tail from 0.70 to 0.40, 0 of 13, the most 0.91 (the roadster, 960, typed, the first write's thump). A row for the shorter tail would need that one filed.
- **LOW:** its comment names the simulator as `96d0993b`; it is `50500f23` now. READ: only comments lie between.

## 53. The fourth window's stack, without the wall switch: `iex-listen-tail-bore` `9ad422aa…` stands, GO

The lead asked (21:40, 23 Dec) whether this patch leans on `g-wall-switch`, which now waits. **It does not.**

- **Run on:** `efe1551c` with, in this order, `s1-listen-notanumber` `7eb10097…`, `s1-guard-carriers` `13b3de83…`, `s1-reset-paths` `100df788…`, `n1-pipes-smooth-v2` `cdffd11c…`, its 2 s `257acbd7…`, `n1-remake-speed` `72e4fb01…`, `g-solve-open` `1fd397ae…` and this; `sim/` `108c8099`. All apply clean, no warning, `[radiate]` 2 of 2. Lint ok (729 sources), its first-block telemetry check skipped, `tee-tests-combo` not being built. No whole tier.
- Until then I had heard this row with N1's pipes only where the wall switch was in too.

| Read, the room at 0.9 | Fails | The most of a bound |
|---|---|---|
| As filed | 0 of 94 | 0.79 (the roadster, 960, the muffler's length out, typed, the first write's thump) |
| The tail's bore, typed and dragged, 75 starts on each engine | 0 of 450 | roadster 0.59, `first` 0.62, V8 0.70 |
| The V8's runners' bore out, typed, 75 starts: the row whose name came out | 0 of 75 | 0.72, a thump, at 5440 |
| **The builder's half of `g-solve-open` away** (the room at 1) | **7 of 94** | the tail's bore, typed, at every named moment of `first` (3) and the V8 (4), nothing else |

- **Not run on this stack:** the other rows at the starts the case does not name. With the wall switch in they were all under the room (section 51).

## 54. `h2-two-stroke-idle.patch` (`c71a6964…`, refiled `2a85871d…`): NO-GO as filed; the way is right

- **Run on:** `c4103419` (`sim/` `94ada067`) and, refiled, on `8dceadbc` (`a799b253`); the old simulator beside it, `108c8099`. Clean, no warning in the two-strokes' target. A minute's idle of each of the five is the same to the bit in both filings, so the figures below are of both. **Not run by me:** the whole tier and `[.simhash]`, both stopped as H2 withdrew the file.
- **I measure; I do not hear.** Whether it is a two-stroke's idle, and whether it tires, is for a person: a before and after of the five has gone to the owner.

**What is right**
- **The old idle was a hunt, the new one fires turn by turn, unevenly.** One cylinder, `#` a charge that lit:

| | Before | After |
|---|---|---|
| kart | `###...............##............###....` | `#..#...#..#....#....#...#..##...#..#...` |
| utility | `##.#................##.#...............` | `#....#....#....#....#...#....#......#..` |

- The gaps between firings vary by 0.24 to 0.35 of their mean on the singles; the longest silence is 0.20 s, where it was 0.31 to 0.39. The cylinders of the twin and the triple fire independently (correlation -0.01 to 0.11; before, 0.59 to 0.80).
- **Nothing clicks at idle that is not a firing:** the 60 sharpest corners of each engine's minute fall 5 to 12 ms after one, all of them.
- **A full pedal is the same to the bit** on the rig: 15 of 15, three inlets at five speeds.
- **The old ceiling of `idleTrim`:** of 5955 numbers in the shipped content set against 302 ranges, only the kart's and the utility's were over.

**Findings (all MEASURED; H2 takes them all, 04:30)**
1. **MEDIUM: the utility does not hold its idle.** Warm: 3050, 2735, and after 35 to 40 s 2370, for the five minutes run, on 2800 asked; the same from three starts. It has steps, and its screw of 0.9 stands on an edge: 0.8 gives 2230, 0.92 2740, 0.94 3060, 1.0 3090. The nightly case listens for 30 s and passes at 2824.
2. **MEDIUM: at a low idle a screw of 1 stalls.** At `idleTrim` 0, the field's default, the kart, the mx125 and the utility stall, and the triple on its own 1.7; at -400, all five. The old simulator idles the five at -400. The help says that 1 "leaves the opening an engine of this size and idle takes".
3. **MEDIUM: thin air.** The triple stalls at 80 kPa, the road twin at 70; at 70 both idle in the old one. Edits that stall one engine: the triple at a mixture of 16 or with one cylinder, the road twin on a piston port.
4. **MEDIUM, the page: the light pedal's fall is not the slide's leak alone.** The old idle valve stands at 0.35 at any pedal once over idle (`ecu.fm:252`), 4.2 % of the bore more:

| Brake torque, N m | Before | Before, no valve | The patch |
|---|---|---|---|
| utility, 7000 rpm, 10 % | 1.303 | 0.899 | 0.740 |
| road twin, 7000, 5 % | 8.444 | 5.935 | 3.900 |
| mx125, 9000, 5 % (every charge lit) | 5.552 | 4.244 | 3.278 |

   So the new figures are right in kind, a carburettor having no such valve, and not a hole; the odds take 2 % at the utility's cell, 10 % at the road twin's.
5. **LOW: no test holds the full pedal** (the break below).
6. **LOW, older than the patch: `AirTest.cpp:97`** reads the reed's flow at one instant, and is red when it is shut then: on four breaks that change nothing it checks.

| Break | What fails |
|---|---|
| **The stop's opening added at a full pedal too** | **NO TEST FAILS** (`[idle]`, `[fourstroke]`, `[engine]`, nightly ones among them) |
| **Every engine taken for a carburetted one** | none of the same; those hold two-strokes only, and I did not run the rest |
| The idle valve back | `EngineTest:29`, `IdleTest:94` |
| The stop blind to the idle asked | `IdleTest:93`, `:94`, `:136`, `:194` |
| The choke left on when warm | `:94` |
| The draws under odds of 0.6 only | `:223` |
| The draws by a clock | `:102`, `:136`, `:223`, `:247` |

- **JUDGEMENT:** a slower overrun is right with no fuel cut: from high speed the mx125 is at 4240 rpm after 3 s for 3000, the utility at 4830 for 2970. Its first second is nearly silent of firings, then lone pops ten to twenty turns apart.
- **JUDGEMENT:** free, ours miss 64 to 80 % of charges and nobody has a figure to set beside it. H2's own reading under load (2000 rpm, 1.5 bar: 25 to 37 % for a published 22 %) says the law is near. If an ear finds it ragged, H2 names the constant.

## 55. `h2-chamber-waves.patch` (`77b77d36…`) and `h2-two-stroke-idle.patch` (`6d52f022…`), the third file: GO WITH, for words; no figure of the simulator need change

- **Run on:** `31fa7838`, the two in their order, clean, no hunk moved; both shas the same on the branch at 08:41 UTC. **Whole tier 1058 of 1059**, the one red `host.sim.bakes` (`EngineTest.cpp:1422`, five cases, the tables' keys). No compiler warning; lint ok (732 sources).
  `[.simhash]` against the tip without them, of 167 builds (the parts left out): 162 the same, the five two-strokes move. (I first wrote 301 of 306 here: that is H2's count, with the parts; mine was of 167.) The two-strokes' own suite with its nightly cases: 32 of 32. **Not run by me:** a loaded idle and the dyno's light-pedal tables on this file (H2 says they are the second file's); no window.
- **I measure; I do not hear.** A new before and after has gone to the owner.

**The six findings of section 54:** 2 (a slower idle) and 3 (thin air) are better and what is left is named; 4 (the page's reason), 5 (the full pedal) and 6 (`AirTest`) are done; **1 (the utility) is not gone.**

**What is right (MEASURED)**
- **Ten minutes each, warm:** kart 2141 to 2195 rpm a minute (2100 asked), mx125 2292 to 2389 (2100), road twin 1635 to 1652 (1500), triple 1178 to 1192 (1100). None stalls. The utility is finding 1.
- **From cold, two minutes at 233, 253 and 273 K:** all five catch and hold. **At 80, 70 and 60 kPa,** three minutes: all five hold; at 105 kPa and at 315 K too.
- **Every one of the 60 sharpest corners of each engine's idle minute falls 5 to 12 ms after a firing.** Gaps between firings vary by 0.24 to 0.33 of their mean on the singles; the longest silence is 0.17 to 0.19 s, where it was 0.31 to 0.39.
- **A full pedal is the same to the bit** as before both patches, on the rig: 15 of 15.
- **The triple's screw stands clear of its edge:** 1.4 shipped; 1.35 and 1.3 hold for five minutes, 1.2 dies in the second. The triple at a mixture of 16 now lives.

**Findings on the idle**
1. **MEDIUM (MEASURED): the utility still falls to 2370 rpm.** Started warm: 2740 for six minutes, then 2370 from the seventh, on to 2345 in the fourteenth, on 2800 asked; the same from three settling times (5, 11, 20 s). It goes as its coolant falls through some 348 K. Started at 288 K it stands at 2280 for the whole fourteen.
   H2's page says that it has two steps and "no longer" a third at 2370, and H2's own run did not show it. It is 15 % under what is asked, inside the nightly case's 25 %, and that case ends at 90 s. **The words are to change.** A cure, if the lead wants one: a screw of 1.05 held 3040 to 3075 for twelve minutes; 1.02 falls to 2720 and stays there.
2. **LOW (MEASURED): the utility at `idleTrim` -400 does not live**: it dies in the third minute. So all five die there, as the page says of four. At 0 the kart dies in the second minute, as named; the triple held my three.
3. **LOW (MEASURED): two edits still stall one engine,** the triple with one cylinder and the road twin on a piston port. The page names them as not run again: this is their run.

**Findings on the pipe**
4. **MEDIUM, the words (MEASURED): a header's length still clicks as it is dragged, with as many sections as before.** The mx125, each length dragged over 1.5 s, eight points of the turn each at idle, 0.3 of the pedal and full, 5730 rpm. A step over 1.15 of the engine's own largest:

| Dragged | Cleared, as before | The patch | Its worst |
|---|---|---|---|
| header's length, both ways | 39 of 48 | **7 of 48** | **2.34** (idle), 1.71 (full) |
| stinger's length | 20 of 24 | **1 of 24** | 2.08 (full) |
| diffuser's length | 13 of 24 | 0 of 24 | 1.00 |
| baffle's length | 9 of 24 | 0 of 24 | 1.00 |

   So the patch is a plain gain, 81 of 120 down to 8, and no drag is worse in kind. But "the waves go on" is not "nothing steps", and the new case drags the belly alone. READ: `Duct::set` moves the place the kept line is read from at once, so the wave that arrives jumps.
   The bores (header, belly, stinger) and the belly's length: none in 90. **Wanted:** the comment at `chamber.fm:117`, the commit's words and the page to say so; the glide of the length may be a card of its own.
5. **LOW, as H2 said: what changes the number of sections clears them still.** At idle, a worst step of 3.5 (the belly to nothing), 3.9 (cone steps 8 to 2), 2.7 (the silencer off), 4.0 (the chamber to a straight pipe); under load up to 1.3. A silencer's bore dragged through twice the stinger's: 1.55 at full.

| My break | What fails |
|---|---|
| Every engine taken for a carburetted one | 26 cases of `tee-tests-core`, `EngineTest:95` among them |
| The stop's opening added at a full pedal | `IdleTest:246`, which section 54 found missing |
| Thin air the wrong way round | `:224` (nightly) |
| The choke never quite let go | `:94` |
| The second figure 2000 rpm for 1000 | `EngineTest:29`, `:31`, `IdleTest:94`, `:138` |
| The lighting curve twice as wide | `:198`, `:224` (nightly both) |
| Draws under odds of 0.6 only | `:275` |
| The draws by a clock | `:102`, `:139`, `:299` |
| The pipe's outflow alone cleared at a rebuild | `GeometryInPlaceTest:84`, `:871` |
| Cleared at every rebuild | the same two |
| **The stop not held to the carburettor's bore** | **NO TEST FAILS**: only a small bore with the screw far out would reach it |
| **The waves kept though the number of sections changed** | **NO TEST FAILS** in `[geometry]`: old waves would stand in sections that are now another part |
| **The waves kept over the engine's reset** | **NO TEST FAILS** in the two-strokes' suite; I did not run the others |

Thirteen breaks: ten caught, three not (LOW, all three).

**To land:** the two in one push, the pipe's first, with a bake. The words of 1, 2 and 4 are wanted with them; the ones in `chamber.fm` move the tables' key, so they go in before the bake, not after.

## 56. `h2-idle-law.patch` (`9d4a4305…`): withdrawn on the early reads; the figures, for the form that follows

- **Run on:** `1bd45250`, clean. Whole tier 1052 of 1053 (`host.sim.bakes`, the tables' keys), no compiler warning, lint ok. Hashes, 167 builds without the parts: 96 move, no diesel archetype and no two-stroke. **Not run:** my own breaks, the nightly cases, P's idle gates. 288 K, warm, one run a cell unless said. "The tip" is the branch without the patch, on the same test program.

**What held**
- **Restarts:** all 31 archetypes, driving, after 5 s off, within 100 rpm of their first idle in 4.0 s at most. Six unlike builds (first, twin-180, the big-bang V4, the flat-plane 4.5, the kei triple, W16) after 1, 5 and 60 s, and after a stall in DRIVE.
- **Blips of 0.5, 0.7 and 1.5 s on the eleven worst:** all settle at their idle; all but the V-twin 60 and 90 sooner than the tip (those two within 0.1 s of it). The dip is less in 27 of 33, at most 28 rpm deeper (the boxer).
- **The key flicked** (0.15, 0.3, 0.4 s) on the 30 petrol builds, bench and driving, and 0.3 s on 44 own geometries: none dies in this round. One did in another, below.
- **Pulling away in first:** as many stall as on the tip (at 0.1 of the pedal 38 of 46 for 39; at 0.2, 6 for 7).

**What did not**
1. **HIGH (MEASURED): an engine on its own geometry gives up under a load the tip carries.** The gain of 0.125 cures the hunt and leaves the valve slow when the speed is really going. Builds that stall for good:

| At idle | Tip | The patch | Of |
|---|---|---|---|
| air conditioner switched on | 15 | **19** | 46 |
| bench load to 1 | 2 | 3 (W16 and V16 new) | 46 |
| `valve.cam` dragged 0.9 to 0.1 in 1 s | 4 | **16** | 44 |
| the same in 3 s | 3 | **8** | 44 |
| the same in one step | 5 | **26** | 46 |
| `valve.cam` 0.6 to 0.35 in one step | 1 | 3 | 44 |

   A V8, a six and a twelve are among them, not twins alone. READ: the Maps ECU's law raises its gain when the speed stands far under the target (`idle.fm`, `off`); the own geometry's has one gain everywhere. **The next form keeps the 0.125 by what H2 writes, so these rows are to be run on it.**
   Two builds the tip loses, or leaves off its idle, are right with the patch: the reference's rotary 2, and the rotary 3 with the air conditioner on.
2. **HIGH: the learnt air learnt a wound valve.** The engine dyno holding 20 to 45 rpm under the idle for 60 s, then BENCH: twin-180 stood at 1301 rpm on 700, `first.json` at 1344 on 750, the bike twin 270 at 1792 on 1200; twin-180 held at 655 stopped. The tip came back from the first two and the last. It latches on others (`first.json` held at 720 for 60 s: 1439).
3. **LOW, seen once: a key flicked 0.3 s on the bench, `v12-65` stalls for good.** The integral went to 0 with the crank still turning. Not again 2 s earlier in the run, so it is the point in the turn.
4. **MEDIUM: twin-180 in first, the clutch 0.4 home against 0.3 of the brake,** stalls; the tip holds 670 rpm for 30 s.

**Older than the patch, for whoever owns it (MEASURED on the tip): the air conditioner switched on at idle stalls 15 of the 46 shipped own geometries.** I have not looked for the cause.

**The load rows at four instants (MEASURED, 24 Dec, 12:30 to 13:05 UTC), the baseline for the next form.** N3 found one of my survivors, `bike-v4-screamer`, stalling 4 of 4: mine had been the lucky moment (it stalls in 14 of 16). So one run a cell is not enough for a load that is switched on, and the
table under finding 1 is replaced by this one: the 46 builds, each at 9, 9.3, 10.17 and 11 s of idle, 184 runs a cell.

| At idle | Tip: runs that stall | Withdrawn patch | Builds never stalled by the tip, four of four by the patch |
|---|---|---|---|
| air conditioner on | 64 | 71 | `bike-vtwin-45`, `v10-90` |
| bench load to 1 | 7 | 13 | `v16-45`, `w16` |
| `valve.cam` 0.9 to 0.1 in 1 s | 25 | 71 | `inline-8`, `ref-10-inline-6`, `ref-12-v8-cross`, `ref-15-v12-60`, `triple-tplane`, `twin-180`, both `v4`, `v6-90-common`, `vtwin-90` |
| the same in 3 s | 25 | 40 | `inline-8`, `ref-10-inline-6`, `ref-12-v8-cross`, `ref-15-v12-60` |

- **Finding 1 stands, and its first row is weaker than I wrote:** of the five builds I called new under the air conditioner, two are; `bike-v4-screamer` and `w12` stall on the tip as well at another instant, and `ref-10-inline-6` stalled in none of these four on either. The cam's rows are firmer than before.
- **The tip's own fault is larger than I said:** 18 of the 46 stall under the air conditioner at some instant, 13 at all four. The cause is N3's (`n3-air-conditioner.md`).
- The rotaries go the other way: the reference's 2 and the 3 stall less with the patch.

## 57. The pipes' ramp: `n1-pipes-ramp.patch` (`e69dbddb…`), and the rate law that took its place (`7973a32f…`, not filed): figures

- **The scene (MEASURED throughout):** `first.json`, the build the application opens with; warm, idling, 288 K or as the build has it; the bore typed in one write, dragged over a second, by the wheel (eight equal notches, ten a second), or typed back; moments 211 samples apart. Read: the sharpest corner over 2.6 s, over the louder of the
  engine left alone and the engine it becomes. The older exhaust is `exhaust.model` 0 with `boost.model` 0. **Not run by me:** the whole tier on either form; any build but `first` over +12 %.
- **A fault of mine, mended before any figure was used:** my probe spliced two pieces of sound and read the joint as the corner.

**A constant 0.25 s, as first filed: not to land.** +12 % typed on the older reads 4.56 at worst, 1.22 at 2 s; N1's case was cold and read 1.76, under its bound of 2.5. +30 % typed: 5.71 on the older, 4.50 on the newer. Of fourteen other builds at +12 %, none moves with the ramp in a way that matters.

**What ticks is the rate** (the lead's hypothesis; five sizes by four constant lengths; the medians go with the rate at 0.95 on the older, 0.85 on the newer, on log scales; with the length alone 0.55 and 0.57):

| Pipes' change a second | 0.10 | 0.17 | 0.21 | 0.35 | 0.42 | 0.52 | 0.61 | 0.70 | 1.05 | 2.4 |
|---|---|---|---|---|---|---|---|---|---|---|
| newer, worst (bound 2.06) | 1.15 | 1.23 | 1.36 | 1.40 | 1.62 | 1.96 | 1.85 | 2.87 | 4.50 | 8.24 |
| older, worst (bound 1.85) | 1.47 | 1.68 | 2.35 | 3.21 | 4.56 | 2.90 | 4.72 | 5.65 | 5.71 | 10.62 |

**The law** (0.43 a second and at least 0.25 s on the newer, 0.107 and 1 s on the older, at most 2 s), worst, the law / the tip's 2 s:

| | newer +12 % | newer +30 % | older +12 % | older +30 % |
|---|---|---|---|---|
| typed | 1.62 / 1.16 | 1.60 / 1.18 | 1.47 / 1.22 | 1.66 / 1.66 |
| dragged | 1.10 / 1.04 | 1.71 / 1.22 | 1.13 / 1.25 | 1.18 / 1.25 |
| wheel | 1.40 / 1.12 | 1.76 / 1.16 | 1.20 / 1.15 | 1.40 / 1.45 |
| typed back | - | 2.04 / 1.35 | - | 1.32 / 1.47 |

- **Beyond the law, the tip's own:** +70 % typed on the older, 2.62 at the 2 s cap; three times the bore, 6.5 to 6.9 at every length from 0.5 s to 2 s, not the ramp's (S1 traces it).
- **The older's least stays 1 s.** At 0.25, 0.5, 0.7 and 1 s: +6 % typed 2.38, 2.30, 1.86, 1.22 (36 moments); +12 % dragged 2.02, 1.64, 1.34, 1.26 (30). The medians hardly move: a few moments do it, and eight moments missed them.
- **LOW:** `Ramp::step` reads the old cubic's rate at the new target's length. Kept at its own, one row of eighteen is better by more than a hair, 1.43 to 1.30.

| My break on `e69dbddb` | What fails |
|---|---|
| The ramp at 0.12 s | `RadiateTest:321` |
| The tail's alone at 0.08 s | `:321`, `GeometryInPlaceTest:662`, `:668` |
| The pipe's alone at 0.08 s | `:296`, `:321` |
| The intake's own sizes not taken again as the sizes glide | `GeometryInPlaceTest:233`, `:239` |
| The intake's mend absent (the tip's `sim/`) | `IntakeZeroTest:42` to `:44` |
| **The ramp back at 2 s** | **NO TEST FAILS**: nothing holds that the pipes follow the hand sooner |
| **The idle valve's area not following a stated throttle** | **NO TEST FAILS** |
| **The plenum's gas not following its volume** | **NO TEST FAILS** |

N1 takes all three. **For a GO I look for:** the pipes' arrival held; the cases warm, and on the older at twenty moments or more with a +6 % row; the whole tier; the words that still say 2 s.

## 58. `h2-idle-law.patch` (`86e949b1…`): GO; `h2-continuous-lift.patch` (`fe85b868…`): GO WITH its cold named

- **Run on:** `b7c42321`, over C's `c-hunt-census` (`d1a03170…`), clean, no hunk moved; both shas the same on the branch as I write. **Whole tier 1053 of 1054,** the one red `host.sim.bakes` (five cases, the tables' keys). No compiler warning; lint ok (732 sources). Hashes, 167 builds without the parts: 96 move, no diesel archetype, no two-stroke.
  The nightly idle and own-geometry cases of the core package, by me: 7 of 7. **Not run by me:** P's idle gates, the fuzz, D's and HEAT's roads (theirs are on their pages).
- **All MEASURED at 288 K and warm unless said, the tip without the patch beside it on one program.**

**Against the rule, "no more stalls than the tip", on the table of section 56** (46 builds, four instants, runs of 184):

| At idle | Tip | Withdrawn | This | Builds the tip never lost that die here |
|---|---|---|---|---|
| air conditioner on | 64 | 71 | **54** | none |
| bench load to 1 | 7 | 13 | **2** | none |
| `valve.cam` 0.9 to 0.1 in 1 s | 25 | 71 | **22** | none |
| the same in 3 s | 25 | 40 | **23** | none |

- **At other instants four are a little worse, as H2's page says of two:** under the air conditioner `bike-vtwin-45` dies 2 of 12 for 0, and `bike-i4-crossplane`, `bike-superbike` and the big-bang V4 12 of 12 for 10, 10 and 11: the compressor's own cure is ruled. `v10-90` under the drag 4 of 4 for 2; the T-plane triple, H2's 1 of 4, none of 4 by me.
- **The rule is met on its rows. I hold these for coins that fell the other way, and not for a reason to wait** (JUDGEMENT).

**What else holds**
- **Restarts, driving:** all 31 archetypes after 1 s, seven unlike builds after 60 s and after a stall: back within 100 rpm in 4.1 s at most.
- **The dyno's holds** of section 56, 60 s at 100, 70, 45 and 20 under and 60 and 450 over, seven builds: 42 of 42 come back, in 3.6 s at most. Those that felled `9d4a4305` are among them.
- **A dragging clutch in first, five ways, seven builds:** none dies. The tip's V12 dies in all five.
- **The air conditioner on the 31 archetypes:** 5 stall, the same 5 as on the tip.
- **Small twins and singles started again** are a gamble on both: on the bench 23 of 48 die for the tip's 17, driving 0 for 9. The bikes' own five: none.

**Findings**
1. **MEDIUM: the V12 let go by the dyno just under its idle.** 50 to 90 rpm under, `v12-65` often dies; over 60 holds at 17 distances, 10 for the tip's 11. The tip loses it elsewhere: at 100 and 200 over, 8 of 8, where this never does. So no worse in the sum, another place; `h2-dyno-hold` takes the speed at the click, near the idle, where 30 to 90 under is rarer than on it (JUDGEMENT). **The page says it dips and comes back: it is to say that it may die.**
2. **LOW, N3's:** a race cam at 253 K, started again after a key-on stall, fails its first crank 9 of 32 for the tip's 0. A first start is as the tip's. H2 has it; a start's opening by the coolant is another patch, and if it goes into this one I read it again.
3. **LOW: four things no test holds,** by day or, for the three I ran there, by night, below.

| My break | Default tier |
|---|---|
| The shortest gap between firings for the longest | `OwnIdleTest:74`, `:77` |
| The gap not scaled by the idle asked | `:272`, `:273` |
| The catch only at 60 % under | `:272`, `:273` |
| The second hand over the idle as well as under it | `:272`, `:273` |
| The Maps ECU never told what holds the speed | `:212`, `:243`, `:273` |
| A wound valve shut twelve times slower | `:190`, `EcuTest:250` |
| **The start's three seconds gone** | **NO TEST FAILS**, nor by night; P's warm idle gate may hold it, not run |
| **The clutch's pedal not told, the gear alone** | **NO TEST FAILS**, nor by night |
| **The tenth of a second hand the twins keep, gone** | **NO TEST FAILS**, nor by night |
| **A diesel on its own geometry given the petrol loop** | **NO TEST FAILS** |
| The own integral not reset at a stand | no test fails; near inert: it is kept from the last idle |

**It lands with D's `d-neutral-paddle`,** by HEAT's stops (theirs): each cures what the other does not.

**`h2-continuous-lift.patch`,** read and run on the law. Warm it is what it says: 710 rpm for 700, back from six blips in 1.5 s, restarts, the air conditioner and the full bench load all lived; the old least lift put back fails its case at three lines. No whole tier by me (H2: 1053 of 1054).
- **MEDIUM (MEASURED): cold it has too little air.** Its valve stands full open: 606 rpm for 1160 at 253 K, 658 for 1096 at 263, 699 for 1030 at 273, 727 for 931 at 288; at 253 K a crank of one second does not start it, one of three does; at 243 neither does. The old lift started in all of these but one, and idled 400 to 600 high.
  No single figure serves both: 0.04 idles 828 warm and still does not start at 253; 0.06 idles 1195 warm. A real one lifts more when cold (JUDGEMENT). **The note and the page are to say it; a lift by the coolant is a card of its own.**

## 59. The two-strokes' pair refiled (`2b8817c4…`, `b272f283…`), over the idle's law: GO

- **Run on:** `h2-idle-law` `86e949b1…` over `c-hunt-census` `d1a03170…`, clean, no hunk moved. **Whole tier 1061 of 1062,** `host.sim.bakes` alone (five cases, the tables' keys); no compiler warning; lint ok (733 sources). Hashes of 167 builds against the law alone: the five two-strokes move and nothing else; four of them hash as the file of section 55, the utility does not (its screw).
  A full pedal on the rig: 15 of 15 as before, and the 30 at part pedal as section 55's. **Not run by me:** the two-strokes' nightly cases on this file (H2: 6 of 6), the light-pedal dyno table.
- **What changed since section 55, compared line by line:** the utility's `tsIdleStop` 1.05 and its note, the words the lead ruled in `chamber.fm`, the commit and the page, three cases. The merge with the law keeps a carburetted engine off the own geometry's loop and off the idle valve (READ).
- **Its three open breaks are caught now:** the stop not held to the bore, `IdleTest:270`; the waves kept though the number of sections changed, `PipeTest:168`; kept over a reset, `PipeTest:171`. The idle valve put back: `EngineTest:29`, `IdleTest:94`. The own geometry's loop asked for on a two-stroke changes nothing, for its valve is zeroed: not counted.
- **The utility (MEASURED):** warm, 3075 falling to 3039 for thirteen minutes, and in the fourteenth it steps down (2888 over that minute); 3040 at the twelfth from another settling time. 9 % over what is asked, and no screw does better, as its note says. From cold at 288 K it stands at 2340 for the twelve minutes run. At 80 kPa it is at 2715 from the second minute, at 70 kPa at 2690.
  **LOW, a word:** its note says a quarter of an hour; I had it for thirteen minutes.
- The other four are section 55's to the figure: ten minutes held, all caught at 233 K, all held at 80 and 70 kPa; the kart dies at `idleTrim` 0 as named.

**Closed with N3 (theirs, `n3-idle-law.md` section 3):** the V12 let go by the dyno on the BENCH dies by N3's hand too, 10 of 39 on the law, all 60 to 100 rpm under, and 8 of 39 on today's code, seven of them 30 or more over; in driving mode none on the law.

## 60. `heat-slow-states.patch` (`45c99905…`), the two boost hunks: right as far as run; the verdict is in section 62

- **Run on:** `s1-guard-bounds` `04e6dd49…` over `baaff309`, clean; the same tree without the patch beside it. **Not run by me:** any tier, any break, the tyre's hunk (D's), surge.
- **The bottle (MEASURED, the boost rig, 4000 rpm, full throttle, 10 s; lost over flowed):**

| Shot, kW | 5 | 10 | 30 | 48 | 49 | 60 | 150 | 300 |
|---|---|---|---|---|---|---|---|---|
| before | 0 | 0 | 0 | 0 | 0.57 | 1.64 | 1.17 | 1.00 |
| with it | 1.0000 | 1.0000 | 1.0000 | 1.0000 | 1.0000 | 1.0000 | 1.0000 | 1.0000 |

- **It empties when it should and then stops:** a bottle of 0.5 kg at 30, 48, 60 and 150 kW in 39.4, 24.6, 19.7 and 7.9 s, for 39.3, 24.6, 19.7 and 7.9 by the law written out; nothing flows after; it ends under 2e-7 kg below nothing, which no line reads as a charge.
- **The purge** takes what it is due at every shot (0.00281 kg at 30 kW); before, nothing at 60 kW and under.
- **The core:** let cool from 30, 5, 2 and 0.5 K over the air and 3 K under it, it follows the exponential to 0.0001 K at 20, 60 and 120 s; before, it stood at 2.06 K for good, or where it began.
- **In the whole engine (MEASURED, one run a build: seven intercooled builds, idle, 3000, 5000, half a minute's idle, 5000, 1800 rpm full):** the charge's temperature, pressure and torque agree within 0.2 K, 0.3 kPa and 1.5 % on most rows, and after the idle the core stands 0.04 to 0.8 K cooler, as it should.
- **Three rows move by more, and I have not shown why:** `diesel-20-common-rail` at 1800 rpm after all the rest, 263.5 to 239.2 N m, its boost 201 to 183 kPa; the hot vee's first second at 3000, 716.7 to 701.5 N m; the kei's charge after the idle, 300.4 to 301.1 K. The cores stand alike there, at the air's 288.15 K.
  My guess is a turbo not yet settled, sensitive to the last bit, as HEAT reads its census; a nudge that changes nothing physical would show it. Not done: the pause.

## 61. `n1-pipes-ramp-law.patch`, the final file (`19da62b5…`): GO; its nightly rows play ten moments, not twenty

- **Run on:** the window's thirteen and `g-solve-open-older-held-v2` over `6c784f52`, clean; the trees are N1's own, `a892f255` without it and `f3a509ba` with it. (`h2-continuous-lift` is `1cd44211…`, nothing under `sim/` apart.) No compiler warning; lint ok (736 sources). Hashes of 166 builds: none moves.
- **Whole tier: 1057 of 1059.** Red: `host.sim.bakes` (the keys), and **`core: the engine's cases, one process`, timed out at its 900 s** while I ran three renders of my own beside the tier. I ran it by itself afterwards to know which it was: passed in 412 s. The time is my load's; N1 met the same on the 24th. **LOW, whoever owns that entry: 412 s of 900 on a quiet machine leaves little.**
- **The simulator (READ):** since `c1a6a59c…`, one line, `len` put to 0 at a ramp's end. The law, its rates and the kept length are as section 57 measured them.

**MEDIUM, tests only: the twenty moments are ten, each played twice (READ, then MEASURED).** A write lands at a block of 512 samples, 10.7 ms; the case's moments are 5.3 ms apart, so `at * 48000 / 512` gives blocks 375 to 384 and no other. They span 0.10 s, and an idle turn-pair at 750 rpm is 0.16 s.
**The grid moved by a third and by two thirds of its step gives the same ten blocks,** so N1's rows 4 and 7 (14.3a) could not have moved: that check shows nothing. The wheel's did, for its notches land one by one.

**So I drew forty (MEASURED): the write at each block from 375 to 414, all thirteen rows, both trees.** The first ten give N1's figures, to 0.01 on all rows but the law's rows 3 and 10 and 13 by the wheel (1.16, 1.05, 1.60 for 1.13, 1.12, 1.66), my notches being placed from the write's block. The worst of each ten, then of all:

| Row | The tip's 2 s, by tens | All | The law, by tens | All | Its bound |
|---|---|---|---|---|---|
| 1 newer +12 % typed | 1.15 1.12 1.11 1.13 | 1.15 | 1.31 1.37 1.34 **1.66** | **1.66** | 1.72 |
| 2 dragged | 1.10 1.11 1.06 1.11 | 1.11 | 1.15 1.13 1.06 1.12 | 1.15 | 1.65 |
| 3 wheel | 1.12 1.11 1.08 1.08 | 1.12 | 1.16 1.18 1.10 1.12 | 1.18 | 1.69 |
| 4 newer +30 % typed | 1.18 1.25 1.25 1.12 | 1.25 | 1.44 **1.67** 1.42 1.43 | 1.67 | 1.77 |
| 5 dragged | 1.04 1.13 1.05 1.16 | 1.16 | 1.67 1.72 1.47 1.81 | 1.81 | 1.93 held |
| 6 wheel | 1.01 0.99 1.14 1.09 | 1.14 | 1.81 1.55 1.62 1.56 | 1.81 | 1.93 held |
| 7 older +6 % typed | 1.01 0.99 0.98 1.01 | 1.01 | 1.00 1.00 1.00 1.02 | 1.02 | 1.52 |
| 8 older +12 % typed | 1.16 1.10 1.16 1.11 | 1.16 | 1.24 1.16 1.21 1.47 | 1.47 | 1.72 |
| 9 dragged | 1.12 1.04 1.05 1.00 | 1.12 | 1.27 1.14 1.12 1.14 | 1.27 | 1.68 |
| 10 wheel | 1.10 1.21 1.08 1.06 | 1.21 | 1.05 1.22 1.20 1.18 | 1.22 | 1.71 |
| 11 older +30 % typed | 1.74 1.59 1.62 1.71 | 1.74 | the same renders | 1.74 | 2.59 |
| 12 dragged | 1.35 1.25 1.36 1.33 | 1.36 | 1.27 1.26 1.28 1.35 | 1.35 | 2.03 |
| 13 wheel | 1.37 1.40 1.34 1.34 | 1.40 | 1.60 1.32 1.28 1.29 | 1.60 | 2.06 |

- **The law is under every bound at all forty.** So the simulator has my GO without waiting for the rows.
- **The lead's question, is a 0.14 move a row's own scatter:** the tip's worst of ten scatters by 0.03 on row 7 and by up to 0.15 on the others. **Row 7's 0.14 is the tree's; row 4's 0.11 is inside its scatter (0.13), and so I would not call it either way; row 13's 0.11 is about twice what I see (0.06), and near N1's own (0.08).** A bound from one draw of ten can be off by some 0.1 to 0.2 of itself. None of these is thin enough for that to matter today but **row 1: 1.66 at one of the other thirty moments, for 1.72.** On one tree the case is no coin, for it always plays the same ten; the next tree draws again.
- **Wanted:** moments a whole block apart, sixteen or more, to cover the turn-pair; both columns from the same moments. Twenty distinct ones cost what the ten doubled cost now. Its words (`twenty moments`, `254 samples`) and page 14.3a with it. Tests only: it may come with the restated case the lead names.

| My break | What fails |
|---|---|
| Both leasts at 2 s, today's pace | `RadiateTest:506`, eight times (section 57 found nothing holding it) |
| `len` left at a ramp's end | `GeometryInPlaceTest:239`, `:245` |
| The old cubic read at the new length | `RadiateTest:582` |
| The carried rate dropped at a re-aim | `:582` |
| The two exhausts' figures swapped | `:506`, `:507` |
| The tail's change taken in metres, not as a share | `:507` |
| The idle valve's area not following a stated throttle | `IntakeZeroTest:56` |
| The plenum's gas not following its volume | `IntakeZeroTest:51` |
| **The pipes shrinking at the least whatever the change** | **NO TEST FAILS** by day: every size in the arrival's case grows. LOW: one row back from +30 % would hold it |

- **LOW, words:** `RadiateTest.cpp:76` and `:303` still name `kPipesSettleOlder` and `kPipesSettle`, which are gone.
- **Not run by me:** the thirteen nightly rows as filed, the fuzz, X's judge (no click on rows 5 and 6, warm and cold, by X).

## 62. `heat-slow-states.patch` (`45c99905…`), the two boost hunks: GO; the three rows of section 60 are the turbo's own two states

- **Run on:** the branch at `424385ef`, the guard landed in it, clean. The scene of section 60, eight runs a build and a tree: the core's temperature moved once after the start by 0, 1, -1, 3, -5, 8, 12 and -20 steps of a float (3e-5 K each), which is nothing physical.

| Row | Without the patch, eight nudges | With it, the same eight |
|---|---|---|
| `diesel-20-common-rail`, 1800 rpm full, N m | 238.7 to 263.5 | 239.2 to 263.2 |
| the hot vee, the ninth second at 3000 full, N m | 699.0 to 717.4 | 695.8 to 717.9 |
| the kei, its charge at 5000 after the idle, K | 300.2 to 301.1 | 300.0 to 301.1 |

- **So none of the three is the patch's.** The diesel's is two states and not a spread: near 240 N m at 183 kPa, or near 260 at 197 to 202, by the last bit of a temperature: six near the lower (one of them 246) to two on the tip, four to four with the patch. My guess of section 60 holds.
  **For whoever owns a held point: this diesel at 1800 rpm full throttle has two answers 9 % apart, on the tip as well.** One run there says nothing.
- **Everything else of section 60 stands:** the bottle loses what flows, by any shot; it stops when empty; the core cools all the way.

| My break | The boost package by day |
|---|---|
| The shot taken off as a float again | `ChargerTest:261`, three times |
| The core stepped as a float again | `:283` |
| **The purge taken off as a float again; the purge taking nothing** | **NO TEST FAILS**, either |
| **An empty bottle flows on** | **NO TEST FAILS** |
| **The flow not falling as the bottle empties** | **NO TEST FAILS** |

- **LOW:** the last four were so before the patch. One case, a small bottle purged and then run dry, would hold them all.
- **A fault of mine, mended before it was counted:** my first round ran a test program built before the patch was on the tree, and every break passed in it. Built again, and run again.
- **Not run by me:** the whole tier, the census (HEAT's, VER's), surge.

## 63. The 2.0 diesel at 1800 rpm full pedal: not two states but one. It surges, in bursts first and then without a stop

*30 December, asked by the lead 10:57 UTC, measured 11:00 to 11:41 (`date -u`). Measuring only: no file proposed. Tree: the branch with the
s1-guard-bounds patch in, `sim/` 45adf5c7, `/content` as shipped. The core bench, 48 kHz, held by the engine dyno, 288 K, warm. MEASURED unless
marked. Torque in N m, boost as the charge pipe's absolute kPa. "The line" is the simulator's own surge flag line, 0.9 of the map's knee.*

**Section 62 called these two states. That was wrong, and is corrected here:** I read them in the ninth second. Held longer, every start at
1800 ends in the same one. The verdict of section 62 does not change.

### (a) What differs
| at 1800, full pedal | upper (first 5 to 20 s) | lower (where it ends) |
|---|---|---|
| torque, boost | 253 to 256, 192 to 195 | 240 to 241, 183; creeps up to 249, 190 by 120 s |
| the compressor | **bursts**: some ten surge cycles, then 0.5 to 0.6 s of quiet | **surges without a stop** |
| surge cycle | 83 ms | 83 to 84 ms: 12.0 Hz, one in every five firings |
| time with the flow reversed | 15 to 20 % | 35 to 36 % |
| boost's swing | 165 to 208 | 170 to 200 |
| shaft, rad/s | 11,940 to 12,130 | 11,800, creeping to 12,300 |
| vanes; back-pressure limit's opening | 0.37; 0.17 | 0.37; 0.18 |
| boost loop's integral | 0.52 | 0.52, frozen (the back-pressure limit holds the vanes) |
| fuel | N m a kPa: 1.31 | 1.31 |

- **The memory is the oscillation itself**, in the compressor's flow and the charge pipe's pressure. It is not the integral, the vanes or the
  shaft: these stand at the same places in both.
- **Fuel (READ, and the ratio above):** the torque ceiling is wide open under 320 N m, so the fuel follows the air through the smoke limit. The
  torque follows the boost, it does not cause it. **EGR:** I found no EGR valve in the boost or diesel code (READ, a search).

### (b) Where: a coin in time, not a hysteresis
**At 1800, 16 starts of 16** (eight nudges of the shaft's speed by 1 to 20 float steps, straight from idle; the same eight after
3000, 5000, idle, 5000) end in the lower one. From idle they leave the upper one between 15 and 25 s, after the pull between 0 and 15 s. None
came back in 60 s, nor in 120 s on the one start held that long.

Three nudges a cell, 40 s, from below (idle) and from above (3000 full). What the last 5 s read (torque; share of time flagged):

| rpm | pedal 0.7 | pedal 0.85 | pedal 1 |
|---|---|---|---|
| 1500, 1600 | 203 to 215; 0.36 to 0.49 | 203 to 221; 0.45 to 0.49 | 202 to 221; 0.40 to 0.49 |
| 1700 | 217 to 218; 0.40 | 228 to 232; 0.41 to 0.43 | 227 to 231; 0.42 to 0.43 |
| 1750 | 218; 0.10 to 0.42 | **232 to 250**; 0.30 to 0.43 | **238 to 248**; 0.34 to 0.43 |
| 1800 | 220; 0 below, 0.15 above | 244 to 247; 0.43 | 243 to 246; 0.43 |
| 1850 | 221; 0 | 258 to 264; 0.24 to 0.36 | **253 to 269**; 0.29 to 0.43 |
| 1900 | 222; 0 | 269; 0.17 to 0.21 | 286 to 292; 0.20 to 0.25 |
| 2000 | 223; 0 | 272; 0 to 0.07 | 305 to 308; 0.16 to 0.21 |
| 2100 | 224; 0 | 274; 0.04 to 0.07 | 320; 0 |
| 2300 | 226; 0 | 279; 0 | 320; 0 |

- From below and from above agree within 2 % at every cell but 1750 and 1850, where the bursts last longest and the nudges differ among
  themselves as much as the approaches do. So it is chance, at a few speeds, and not a hysteresis.
- **The larger finding: at full pedal this engine surges at every speed tried up to 2000 rpm.** The real one makes its 320 N m from 1750 rpm
  (VW, quoted in the build's own notes). This one makes 243 at 1800 and reaches 320 between 2000 and 2100.

### (c) Who else (full pedal, 40 s, eight nudges at the middle speed, two at the others)
| build | |
|---|---|
| pickup diesel | 1000: 648, flag 0.53. **1300: the same two, 870 then 826 to 840** (3 of 8 nudges show the upper one, all gone by 15 s), flag 0.48. 1600: 992, none |
| tractor | 900: 2400, flag 0.18, bursts. 1000: bursts for 5 to 20 s, then **none**, torque the same (2580). 1300: none |
| 2.0 petrol four | 1500, 1800, 2200: none, nudges within 1 % |
| **twin-turbo hot vee V8** | 1500: flag 0.77. **2000: quiet for 35 to 50 s, then deep surge for good, 4 starts of 4 held 120 s**, torque 448 to 456 across it. **2500: deep surge from the first 10 s**, flow reversed 40 % of the time in both compressors, 648 N m |

### Why it starts
The average flow is **not** past the line when surge begins: in this diesel's quiet spells it falls from 1.31 to 1.19 of the line. The firing pulses
swing it by about a fifth either way, so its troughs cross the line (0.90 to 0.99), and then it goes. At 2100 the troughs stay at 1.05 or more and it never does.
The hot vee stands quiet for a time with an average of 1.6 and troughs near 0.8, and goes in the end.

**The sizing rule (READ, `machine.fm`, apply):** a diesel's wheel is held 10 % right of the line at the torque peak, on the average flow, "no pulse
term". And this build states no torque peak, so the rule takes 0.6 of rated, 2400 rpm. On scratch copies of the build:

| copy | 1800 | 1500 | 4000 |
|---|---|---|---|
| as shipped | 243, surging | 202, surging | 303 |
| torque peak stated, 1750 | 248 to 265, still bursts | 206, surging | 303 |
| torque peak stated, 2000 | as shipped to the digit (the rated end sizes it) | 202 | 303 |
| turbo size 0.9 | 305, bursts | | |
| **turbo size 0.8** | **320, no surge after 10 s** | 231, surging | 296 |
| turbo size 0.7 | 320, none | 293, bursts | 286 |
| target 120, 100, 80, 60 kPa in place of 140 | 259 to 279, 255, 232, 220: **bursts at every one** | | |
| charge volume halved | 247, surging | | |

- My first guess, the unstated torque peak, is **not** the cure: it buys 5 % at 1800 and the surge stays.
- A lower target is not one either: at 60 kPa the vanes hunt from 0.25 to 0.76 once a second and the boost swings 137 to 200.
- The wheel is. 0.8 of the size costs 2 % at 4000 rpm. (The size dial scales the turbo as the rules do from it; I did not part compressor from turbine.)

### (d) Does a person meet it?
A real drive-off through the gears on the clutch, then full pedal from 1300 rpm, eight starts a gear:

| gear | torque through 1800 | |
|---|---|---|
| 3rd | 196 to 198 | one branch, no surge from 1600 up (flagged at 1400 only) |
| 4th | 228 to 240 | one branch, no surge from 1600 up |
| **6th** | **238 to 270** | **surges near 1600 (8 of 8), comes and goes to 1800**; gone by 2000 |

- **So: not in 3rd or 4th**, where the boost arrives after the engine has left the speeds. **Yes in 6th**, a hard pull from low
  speed on the motorway: some 4 s of it. It is a 12 Hz flutter of the boost and a torque that wanders 12 %, not one step.
- **And yes on the engine dyno**, where the speed is held: a power curve's points from 1500 to 2000 rpm carry it, and those near 1800 depend on how long the
  point is held. I did not listen to it, and did not run the 5th gear, a hill, or the car's own dyno sweep.

### (e) Is either real?
**Neither** (JUDGEMENT, on these). Surge is real, and the simulator's cycle has the shape of it. An engine calibrated to run in it at full
load is not: matching keeps the compressor to the right of the line, "10 percent or more" (BorgWarner, quoted in `machine.fm`, not re-read by
me), 10 to 25 % in a Chalmers thesis on a diesel's matching (Master's Thesis 2011:50, read). A variable turbine's hysteresis is
real too, from friction in the vane's actuator, but it cannot be cited here: the vanes stand at the same place in both. I found no source for a 17 kPa pair.

### What I would name to be mended (JUDGEMENT)
1. **HIGH: the compressor's matching, not the boost loop.** The 10 % margin has to cover the firing pulses: here an average of 1.22 of the line is
   steady at 2100 and 1.19 is not at 1800. The place is the rule in `machine.fm`, apply; the owner whoever holds the boost's sizing.
   Its price is at the rated end (2 % here at 0.8).
2. **HIGH: the hot vee at 2000 and 2500 rpm full pedal.** The rule is for diesels only; a petrol wheel has no margin at its low end at all. N3's
   census has this build surging at half pedal; full pedal is new here.
3. **MEDIUM:** state the 2.0's torque peak (1750) in the build whatever else is done: it is known, and the rule reads 2400 now.
4. **For every row held at a surging speed:** a single read is a throw of dice. Until 1 lands, hold the 2.0 for 30 s at 1800, or test it at 2100.

**Not run:** other builds than these five; other air; a build of 60 or 96 kHz; a nudge other than the shaft's speed. **Mine that went wrong:** a first nudge, of
the intercooler's core, changed nothing (eight identical runs, counted as one); a first pull stalled the engine and its figures are thrown away.

### Added at the lead's word (11:00 and 11:02 UTC): three petrol points, and the shaft in double

Full pedal, eight nudges from below, three from above, then one of each held 300 s where the two differ.

| Point | From below | From above | What it is |
|---|---|---|---|
| **turbo four, 1786** | 203 at 5 s, 243 at 10 s, 264 at 60 s; **jumps to 381 (221 kPa) after 200 to 220 s and stays** | 308 at 5 s, 260 at 15 s, 280 at 60 s; to 381 after 140 to 160 s | **One end state, reached in minutes.** Eight nudges agree within 1 %. No surge |
| **hot vee, 2571** | 460 to 467 at 5 s, 664 at 10 s, 652 at 40 s | 641 to 649 | One state, **deep surge**, from both. No memory; every reading is taken inside the surge |
| **flat-plane 3.9, 2310** | **425 (131 kPa), no surge, at 300 s** | **442 (135 kPa), surging, at 300 s** | **Two true branches, 4 % apart, by the approach**: a hysteresis. Nudges change nothing |

- **P's +55 % on the turbo four is this creep:** 243 at 10 s and 381 at the end are 57 % apart. A run read before the jump writes the wrong cell whichever way it came. It is not chance: it needs a hold until the boost is
  still, or a start near the end state. Something slow carries it (heat in the exhaust, JUDGEMENT; not traced).
- **The hot vee's knock retard** is read in a flutter with the flow reversed two fifths of the time. More seconds would steady the reading; they would not make it the engine's.
- **The rotor's speed in double (a scratch tree, `boost/shaft.fm`):** the diesel at 1800, eight nudges: the same bursts, the same end (240 to 243, flag 0.42) at the same 15 to 25 s. The three petrol points: the same figures within 1 %.
  **So single precision holds nothing here.** The spool filter of `boost/boost.fm:171` I did not change: it is model 0's, and these five are on the Machine model.
- **Approach or chance, for each:** the diesel's 1800, chance in time and one end; the hot vee, neither; the turbo four, time; the flat-plane, the approach.

### Added 12:27 to 12:28 UTC (`date -u`): does one trough flip it, or does it grow? (the lead's 11:48; N4's 12:13)

The 2.0 as shipped, full pedal, read every 16 samples (0.33 ms), firing by firing, each figure over the flag's line at that instant's shaft speed. Divide by 1.11 for N4's
"of the knee".

| | 2100, steady (418 firings) | 1800, a quiet spell's middle | 1800, the last twelve firings before the flow reverses |
|---|---|---|---|
| mean | 1.18 to 1.26 | 1.19 to 1.21 | 1.20, then every second one lower: 1.18, 1.15, 1.08, 0.79 |
| least | 1.04 to 1.12 | 0.98 to 1.00 | 0.97, 0.96, 0.94, 0.90, 0.79, then reversed |
| least of the firings between | | | 1.00, 1.02, 1.05, 1.09 |
| most | 1.30 to 1.38 | 1.41 | 1.41 |
| swing, half of it over the mean | 11 % | 18 % | |
| under the line, a firing | 0 ms | 0 to 3 ms of 16.7 | 3, 4, 5, 8 ms, every second one |
| under the knee, a firing | 2.5 ms (4.9 at most) of 14.3 | 6 ms | 7 to 10 ms, every second one |

- **One trough does not flip it.** Troughs of 2 to 3 ms under the line come and go for a dozen firings and more.
- **It grows, over some ten firings (0.15 to 0.2 s), at HALF the firing rate:** one trough deeper, the next shallower, further apart each time, in three onsets of three. The last goes
  under the line and reverses 6 to 7 ms later. This is on the engine what N4 suspected from the stand: a surge at 30 Hz under a pulse at 60, the charge path's own being about 31 (N4's figure).
- **The law has no time in it (READ, `compressor.fm`, step):** the map answers the flow of the same sample. What time there is, is the duct's and the volumes'.
- **Sizing or model? Both (JUDGEMENT).** The wheel is too large for the point; but the model also lets go at an average 8 % right of the knee, because a pulse at twice the path's own rate
  feeds it, where N4's one source with a direction says pulses add margin. A sizing rule alone moves the point away from this. It does not remove it, and at some speed each four with a charge path near 30 Hz will meet it.
- **For P, the bake's boosted cells at full pedal:** the hot vee at 2571: **in surge**, from below and above. The flat-plane 3.9 at 2310: **in surge if come to from above, not from below**. The turbo four at 1786: **not in surge**; its fault is the minutes it takes.

## 64. The ramp law's thirteen rows: which statistic to hold them to

*30 December, the lead's question of 11:25 UTC. From the forty blocks of section 61 (375 to 414, both trees), and, new, two breaks on the first twenty.
A bound is 1.5 times the tip's own by the same statistic at the same blocks. "Least room" and "scatter" are over four twenties: the first, the last, the even and the odd
blocks. **Bold: the least room is no larger than its own scatter.***

| Row | worst: law / bound; least room, its scatter | third worst | median | four times too fast, third worst of 20 / bound |
|---|---|---|---|---|
| 1 newer +12 % typed | **1.66 / 1.72; 0.03, 0.32** | **1.47 / 1.69; 0.19, 0.20** | **1.27 / 1.46; 0.13, 0.16** | 4.09 / 1.69 |
| 2 dragged | 1.15 / 1.66; 0.51, 0.03 | 1.13 / 1.65; 0.46, 0.06 | 1.03 / 1.40; 0.37, 0.05 | 2.33 / 1.64 |
| 3 wheel | 1.18 / 1.68; 0.49, 0.04 | 1.14 / 1.67; 0.47, 0.09 | 1.06 / 1.43; 0.33, 0.16 | 2.81 / 1.67 |
| 4 newer +30 % typed | **1.67 / 1.88; 0.20, 0.25** | 1.48 / 1.83; 0.27, 0.08 | 1.32 / 1.58; 0.21, 0.11 | 4.33 / 1.77 |
| 5 dragged | **1.81 / 1.73; -0.07, 0.05** | **1.67 / 1.69; 0.03, 0.08** | **1.45 / 1.49; 0.01, 0.08** | 4.54 / 1.68 |
| 6 wheel | **1.81 / 1.70; -0.30, 0.38** | **1.62 / 1.64; -0.12, 0.24** | **1.38 / 1.44; 0.02, 0.10** | 4.45 / 1.49 |
| 7 older +6 % typed | 1.02 / 1.51; 0.49, 0.02 | 1.00 / 1.51; 0.48, 0.01 | 0.95 / 1.41; 0.42, 0.05 | 1.52 / 1.48 |
| 8 older +12 % typed | 1.47 / 1.74; 0.27, 0.22 | 1.21 / 1.66; 0.41, 0.05 | 1.10 / 1.47; 0.36, 0.05 | 3.40 / 1.60 |
| 9 dragged | 1.27 / 1.68; 0.38, 0.05 | 1.18 / 1.60; 0.41, 0.03 | 1.02 / 1.47; 0.42, 0.09 | 2.00 / 1.60 |
| 10 wheel | 1.22 / 1.81; 0.42, 0.18 | 1.21 / 1.65; 0.40, 0.04 | 1.01 / 1.50; 0.38, 0.21 | 1.71 / 1.65 |
| 11 older +30 % typed | 1.74 / 2.60; 0.85, 0.01 | 1.62 / 2.43; 0.80, 0.01 | 1.48 / 2.22; 0.70, 0.06 | 2.61 / 2.39 |
| 12 dragged | 1.35 / 2.04; 0.69, 0.07 | 1.28 / 2.03; 0.67, 0.08 | 1.19 / 1.86; 0.65, 0.04 | 2.85 / 1.91 |
| 13 wheel | 1.60 / 2.10; 0.45, 0.28 | 1.32 / 2.02; 0.59, 0.08 | 1.22 / 1.86; 0.63, 0.01 | 2.57 / 1.97 |

- **Recommended: the THIRD WORST of twenty.** One or two odd moments no longer decide a row. With it ten rows have several times more room than scatter, and row 1 as much as its scatter (0.19 for 0.20: it no longer turns red, in none of a thousand random twenties). Row 1 goes from 0.07 of room over all forty to 0.23, row 4 from 0.21 to
  0.35, row 8 from 0.27 to 0.45, row 13 from 0.50 to 0.69. It is the 90th percentile, nearly; the third worst is easier to say and to check.
- **It still catches.** The law at four times its pace fails all thirteen rows, snapped at once all thirteen by seven times or more. Rows 7 and 10 are the thinnest: 1.52 for 1.48, 1.71 for 1.65.
- **Not the median:** it is the steadiest, and it lets the pace of four pass on rows 7 and 9 (1.23 for 1.41; 1.37 for 1.53).
- **Keep the worst as a second, looser line: twice the tip's own worst.** A single loud click must not hide behind the third. The law's largest is 1.59 times (row 6), so it has room.
- **Rows 5 and 6 have room under no statistic** (the law 1.62 to 1.67 against 1.64 to 1.69; over random twenties of the forty the third worst fails in 11 % and 43 %). They are not coins to be steadied: the law is about 1.5 to 1.6 times
  the tip there. Either those two get a stated bound of their own, twice the tip's by the third worst (2.2; four times the pace reads 4.5), if X's ear and VER-G agree, or the law changes. That is the lead's.
- **Tens are too few:** split in four tens, row 1's room by the third worst falls to 0.02. Twenty is the least I would hold a row to.
- **One limit:** my forty lie side by side and cover 0.43 s; N1's twenty, 16 blocks apart, cover 3.4 s and read rows 5 and 6 higher (2.01, 2.00) than any of mine. So the scatter over a longer time may be larger than
  this table's. N1 has the twenty figures in hand: the third worst should be read from them before the rows are restated.

### Corrected 30 December, 14:07 UTC, by HEAT's seeds (heat-seeds.md): twenty moments of ONE run are worth about two

Five rows, the first twenty blocks, both trees, four more seeds of `noise.rs` (1 + 1000003 k, k 1 to 4) beside the shipped one. The law is `f3a509ba`'s, at its old rate.

| Row | the law's third worst, five seeds | its bound, the same seeds | room, seed by seed | twenty moments are worth (law, tip) |
|---|---|---|---|---|
| 1 | 1.31 1.46 1.50 1.56 1.64 | 1.69 1.51 1.50 1.72 1.63 | 0.38 0.05 **0.00** 0.16 **-0.02** | 1.7, 2.0 |
| 4 | 1.48 1.47 1.36 1.28 1.38 | 1.77 1.57 1.59 1.60 1.51 | 0.28 0.10 0.23 0.32 0.13 | 1.9, 2.4 |
| 5 | 1.65 1.55 1.63 1.39 1.50 | 1.68 1.46 1.58 1.27 1.35 | 0.03 and **four under 0** | 2.1, 1.4 |
| 6 | 1.61 1.56 1.48 1.55 1.77 | 1.49 1.49 1.51 1.25 1.34 | 0.03 and **four under 0** | 3.4, 1.2 |
| 13 | 1.32 1.31 1.21 1.17 1.18 | 1.96 1.83 1.79 1.80 1.91 | 0.64 0.52 0.58 0.63 0.72 | 2.4, 2.6 |

- **The moments of one run are not independent draws for this.** Side by side they hardly follow one another (0.12 to 0.26), but a run as a whole sits high or low: its mean moves 1.25 to 1.54 on row 1 from seed to seed. That is a draw the whole
  run shares (the cylinders' bias among it, by HEAT). So "red in none of a thousand random twenties", above, was said of one draw, and is withdrawn. **Row 1 would be red at two seeds of five.**
- **The statistic stands, the moments do not: third worst of twenty, as FIVE SEEDS BY FOUR MOMENTS,** the same seeds in both columns. It costs five starts for one. From these five seeds, four moments drawn from
  each: row 1's room is 0.12 with a scatter of 0.06, row 4's 0.21 with 0.05, row 13's 0.59 with 0.05. (Too kind: it redraws the moments and not the seeds; with the seeds about 0.07 to 0.08 on row 1.)
- **Rows 5 and 6 are now shown to lose, not suspected:** no room at eight seed-rows of ten. A slower rate is the right answer to them (N1's 0.30).
- **The breaks are far off either way:** four times the pace read 4.1 for 1.7 on row 1. Rows 7 and 10, the thinnest (1.52 for 1.48; 1.71 for 1.65), were not read over seeds: their catch may turn on one.
- The other eight rows were not read over seeds.

## 65. `h2-idle-cases.patch` (`ca175be2…`) and `h2-idle-let-go.patch` (`538acf6c…`), on the tables' window: GO for both

*30 December, 12:31 to 13:47 UTC. Both sums read again before this verdict.*

- **Tree:** the round's head `2ad8e81` with P's twenty in P's order: `sim` e09e5bbe, `content` f5b5c6ac, `tests` 7b308591, P's own sums. With the two after `h2-continuous-lift`: 22 of 22 go on plain, no hunk
  moved: **`sim` 9fb1a4f7, `content` f5b5c6ac, `tests` f57970c9.** The two add `idle.fm`, `OwnIdleTest.cpp` and `EcuTest.cpp`, nothing else.
- **Built with no warning; lint ok (755). The whole default tier, by itself, 13:04:39 to 13:31:52: 1098 of 1100.** Red: `host.sim.bakes` (`EngineTest.cpp:1606`, five times) and `ui.build` (`BakeTablesTests.cpp:90`, `:156`, `:157`): both the keys
  of tables not yet baked on this simulator.
- **An engine not let go by a dyno (the lead's question): nothing moves.** READ: the one branch changed is reached only with the engine's own dyno holding a running engine. MEASURED: my
  hashes of 167 shipped builds, 0 differ from the twenty's tree. (H2's and P's census counts 306; I ran mine.)

**The V12 let go by the dyno** (`archetypes/v12-65`, idle asked 900):

| holds | tree | dead | least speed, median; lowest | back within |
|---|---|---|---|---|
| 60: -120 to +30 rpm, 3 and 20 s, three idles before | the tip | 4 | 573; 0 | (6 s: several latched high) |
| | the law alone on the tip | **27** | 179; 0 | |
| | and the let-go, on the tip | 1 | 464; 0 | |
| | **the window's twenty (the law in it)** | **0** | 301; 165 | 3.4 s |
| | **the twenty-two** | **0** | 514; 303 | 2.8 s |
| 24: -400 to +1100 rpm, 6 s, four idles | the tip | 10 | 524; 0 | |
| | the twenty; the twenty-two | 0; 0 | 495; 493 | 3.3; 3.1 s |

- **So the fault H2 mends is not one of the window's:** some other patch in the twenty takes it away (not parted; the V12's cam at idle would be my guess). The let-go makes the dips shallower (the median least speed 514 for 301), and guards the V12 against the next change to that cam.
- **Six other engines, eight holds each, on the tip's tree:** held 60 s under their idle the tip lets the petrol ones come back 100 to 540 rpm high; the let-go brings them back in 2.5 s or less. One engine dies with the law and with the let-go: `engines/twin-180` held 250 under
  its 700 (on the tip for 3 s, not for 60). LOW: 450 rpm is no speed to hold it at.

| My break (none in H2's list) | What fails |
|---|---|
| The let-go taken out (the twenty's tree) | `EcuTest:256`; the nightly row, `OwnIdleTest:285` three times, `:286`: so the row holds the patch in this window too, by the dip |
| Opening no further than 0.12 | `EcuTest:256`; the nightly row four times |
| Opening only from 60 rpm under | `EcuTest:256` |
| Pulled down to 0.2 from above, and over the target | `EcuTest:255`, `:257`; `OwnIdleTest:225`, `:286` |
| The dyno not seen by the engines' own-geometry loop | `OwnIdleTest:225` twice, `:286`; nightly `:285` four times |
| **Opening at a tenth of the pace** | **NO TEST FAILS** |
| The start's three seconds made six | `EcuTest:288` |
| **Made 2.2** | **NO TEST FAILS** (the case looks at 2 s) |
| The big twin's hand at 0.3, not 0.1 | `OwnIdleTest:551` |
| The hand's slope 1.0, not 2.5 | `OwnIdleTest:551`, `:285`, `:286` |
| **The clutch seen as down from 0.2, not 0.75** | **NO TEST FAILS** |
| **The own-geometry valve emptied as the engine runs down, not at the stand** | **NO TEST FAILS** (the comment says a flicked key needs it) |

- **LOW, the four that pass:** none hides a fault; a later file may take them.
- **LOW, to be named on H2's page: a dyno sweep that starts under the idle carries the valve up with it.** After 10 s at 650 rpm, 1400 rpm at 0.15 pedal reads 263.8 for 260.2 N m on `ref-12-v8-cross` (+1.4 %), 0.3 % or less on three others.
  Bounded at 0.2; the tip winds it to its end. At points from 1000 rpm up without that, equal to 0.1 %, full pedal too. **H2's own question, a hold right at the idle:** 5 rpm over for 20 s the valve creeps from 0.132 to 0.133. Nothing.
- **Do the findings stop it landing in this window? No.** Does the window need it? **I said no, for none of 84 holds dies without it. That was wrong: my distances stepped over the place. See the correction below.**
- **Not run:** the other nightly cases, the fuzz, the two on the application's side, a listen. One run a hold, all on the one random stream (heat-seeds.md); the seeds follow.

### Corrected 30 December, 14:35 UTC: in the window's twenty the V12 does die, let go at 800 rpm

N3 found 2 of its 39 holds dead on the window's tree, both 100 rpm under. Mine went from 90 under to 120 and further (400), as long as 20 s, and had no 100. In my own drive, on the same tree:

| let go, rpm under 900 | the twenty: least speed, or dead | the twenty-two |
|---|---|---|
| 95 | 195 to 233, four seeds | 440 to 534 |
| 98 | 152 to 177 and **1 dead of 4 seeds** | 443 to 498 |
| **100** | **13 dead of 22** (6 and 20 s; five idles before, one seed; one idle, six seeds) | the 13 again: **none dead**, 412 to 583 |
| 102 | **2 dead of 4 seeds**, 359, 413 | 443 to 539 |
| 105, 108 | 273 to 524, eight | 431 to 557 |
| 110, 140, 160 | none of 30, the lowest 213 | not run |

- **A hole some 5 rpm wide, at about 800 rpm, and there more than half die.** Narrow, but 800 is a round number to type on a dyno. The let-go closes it.
- **Today's tip at the same 22 rows: 0 dead,** least speed 493 to 688, though after 20 s it takes 5.7 s to come back. So at 800 rpm the twenty without the let-go are WORSE than today. Elsewhere today is worse: at 100 and 200 OVER the
  idle (1000 and 1100 rpm) it dies at 8 of 8, where the twenty and the twenty-two die at none of 8.
- **At distances I had (80, 60, 30 under), over eight more seeds:** the twenty 0 of 46 dead (lowest 165), the twenty-two 0 of 48 (lowest 277) (four of the twenty's runs were cut off by me and are not counted). **The law alone on the tip dies at 80 and at 60 under at every one of eight seeds.**
- **What I owe the method:** a hole of 5 rpm is not found by steps of 10 to 30, however many runs. The nightly row steps by 10 from 90 to 60 under: with the let-go in, 100 belongs in it.

### My counts of this week, by HEAT's rule (heat-seeds.md)

| count | what it is |
|---|---|
| the diesel at 1800, "16 starts of 16" end in the lower state | a nudge's own question, and a yes. **The times (15 to 25 s) are one draw's: too narrow, no rate** |
| the hot vee at 2000, "4 of 4" go into deep surge | a yes. The 35 to 50 s, the same caution |
| "eight nudges agree within 1 %" (turbo four), the flat-plane's two branches | the spread is too narrow as given; the two branches are 4 % apart by the approach, one seed: they stand as "it can" |
| section 62's 240 to 260 N m over eight nudges | the same caution; its verdict rests on the two trees reading alike, not on the spread |
| "27 of 60 dead" on the law | not a rate: sixty distances and times, one draw. At two of those distances every one of eight seeds dies |
| "10 of 60" (section 58), the load rows' "7 of 184", "2", "0" | not rates: distances and builds, one draw each. "Can" and "did not here" |
| the forty blocks, "none of 1000 random twenties" | withdrawn (section 64) |

No bound in a case I have passed was set by me from such runs. N1's rows were the one whose bound I read closely, and they are being restated.

## 66. `h2-idle-let-go-held.patch` (`5f09fd12…`) over the twenty-two: GO, a short read ahead of the rest

*30 December, read to 15:54 UTC. `sim` 42261eba over P's twenty with H2's cases and let-go. The tier and my breaks: not run by me.*

- **READ:** held is the dyno's own mode on a running engine; any tick that is not held gives what waited, once (the larger of the valve and it), and empties it; a stand in the same tick empties the valve after it.
- **My 22 rows at 800 rpm (section 65): 0 dead.** Least speed 349 to 516, under 500 rpm for 0.29 s at the most, back in 2.3 to 2.8 s after a rise to some 1150.
- **A held point is the law's to the bit:** crank speed, valve, torque, plenum pressure and both ECUs' integrals, hashed each block over 6 s on the V12, at 0, 5, 60, 100 and 250 under the idle, pedal 0 or 0.15: eight holds of eight equal
  to the twenty's; the let-go as filed first differs at each.
- **At 60 under** it dips to 579 to 591 (three seeds), the first let-go to 424 to 526, the twenty to 236 to 265. Let go into driving or onto the rollers: 802 at the least.
- **LOW, READ:** what waited stays through a sweep and is given wherever the dyno lets go; never over 0.2.

## 67. N4's four boost patches, together and one by one

*30 December, 14:26 to 15:55 UTC. `n4-surge-margin` 2991773a, `n4-diesel-peak` 0743e562, `n4-housing-give` 8103647a, `n4-vanes-loop` 25e5dd34, over `e4faaab`: all plain, in that order; `sim` e10086a7 with all four, `content` 0f61d5ce, `tests` e8dd4fa4.*

| Patch | Verdict (none lands before the owner's table) |
|---|---|
| `n4-surge-margin` | **GO** |
| `n4-diesel-peak` | **GO**, with the first; alone it does little (section 63) |
| `n4-vanes-loop` | **My GO WITH does not stand (17:27 UTC): withdrawn by N4.** It hunts on a 15 L truck (below) |
| `n4-housing-give` | **NO-GO as it stands**, though its arithmetic is right: it takes 5 to 7 % from petrol engines at their spool |

- **The four together:** no warning, lint ok, **1087 of 1089** (red: `host.sim.bakes`, `ui.build`, the keys). Nightlies: diesel 8 cases (the truck's brakes among them), boost, back-flow, the boost calibration's: all pass. The first two with the loop and without the housing's give (`sim` e65248c7): **1087 of 1089, the same two, by itself, 16:02 to 16:32.**
- **READ, the first's premise:** the fit's own table bears it out: the map's knee over the published surge flow averages 0.92 to 0.95 at ratios under 2.3 and 1.02 above.

**The gain, four seeds each, full pedal, 40 s, least to most N m; share of time flagged:**

| | shipped | the four |
|---|---|---|
| 2.0 at 1500 | 201 to 206; 0.49 | 221 to 226; 0.36 |
| 1600 | 217 to 223; 0.42 | 234 to 250; 0.35 |
| **1800** | 240 to 247; 0.43 | **315 to 320; 0** |
| 2000 | 310 to 312; 0.17 | 320; 0 |
| 4000 | 300 to 307; 0 | 300 to 306; 0 |
| pickup at 1000 | 640 to 657; 0.53 | 664 to 676; 0.53 |
| **pickup at 1300** | 828 to 848; 0.49 | 862 to 881; **0.47: still surges** |
| pickup at 1700 | 989 to 1003; 0 | 989 to 1004; 0 |
| tractor at 900 | 2379 to 2411; 0.18 | 2380 to 2419; 0.07 |
| tractor at 1300 | 2760 to 2810; 0 | 2774 to 2820; 0 |

In sixth gear from 1300 rpm, full pedal, three starts: through 1800 at 246 to 254 N m, surging, then at 302 to 315 without, 1.5 s sooner. In fourth: 234 to 239, then 257.

**Which patch does what** (one seed; the 2.0 with its peak stated unless said):

| at 1800, 60 s, N m; flagged | |
|---|---|
| shipped; the housing's give alone; the loop alone | 245, 0.42; 245, 0.42; 246, 0.43 |
| the margin (with the peak) | 300, 0.19, bursts |
| the margin and the housing's give | 300, 0.19 |
| **the margin and the loop** | **320, none** |

**So the margin and the loop carry the gain, each needed; the housing's give adds nothing to it.**

- **The overshoot is the loop's.** Floored at a held 2200 rpm the 2.0 peaks, over a target of 140 kPa, at 148 with the margin alone, **163 with the loop**; at 3000, 158 to 159 shipped, 168 to 170 with the four. **Corrected 16:55 UTC: it does not settle within 2 s, as I wrote.** At 2200 it is back under 150 after some 2 s; at 3000 it stands at 160 to 169 for 5 s and is still 146 ten seconds after the pedal, where the shipped one is at 140 after 2 s. The shipped one rings at 2200, 131 to 148; at 3000 it does not.
- **The petrols' loss is the housing's give's, alone** (the other three touch no petrol build). One seed, held until flat:

| full pedal, N m / kPa | shipped | with the give |
|---|---|---|
| boxer at 3000, 300 s, from below; 200 s, from above | 300 / 55; 300 / 55 | **285 / 48; 283 / 47** |
| three-cylinder at 2500 | 147 / 58; 147 / 58 | **137 / 45; 137 / 45** |
| V6 pickup at 2200, 200 s, still climbing | 626 / 100 | 587 / 85 |
| kei at 3000 | 75 / 31 | 73 / 28 |
| inline five at 3000 | on target after 80 s | after 100 s |
| turbo four at 2200, flat-plane 3.9 at 3000, six at 2000 (each on its target) | | the same |

  N4 read 400 for 327 on the boxer and 171 for 147 on the three, over shorter or other holds; the sign and the size agree. **Its arithmetic is right:** a sample's length should not show in a pressure. **But the shipped turbines were matched with
  that fault in them, and at a spool knee a hundredth in the pressure before the turbine is a tenth in the boost.** It wants the petrol builds' match read again with it, or the owner's yes to the loss.
- **The engine runs at 96 kHz inside whatever the host's rate** (READ, `engine.fm:231`), so all of these are 96 kHz figures; N4's "engines at 48 kHz" are too. The prediction service's copy runs at 48 (READ): the fault is twice as large there, so the predicted curve and
  the engine part at a spool point. Worth one reading by whoever holds the predictor.

**Is 40 s settled (the lead's question)?** Yes for the diesels at 1800, 2000 and 4000 (flat from 40 to 60 s, to 200 s where I looked) and for any engine on its target. The pickup at 1300 still gains 2 % from 60 to 200 s. **No for a petrol short of its target:** the boxer and the
three want 220 to 260 s, the V6 pickup over 200. My "within 0.2 %" set (turbo four 2500, hot vee 4000, rotary 4500, kei 4000) was all on target, so it could not have shown the give's loss.

**Seen on the way, shipped, full pedal, flagged: the straight six at 2000 rpm 0.75, the flat-plane 3.9 at 3000 0.49.** With the hot vee that is three petrol builds in surge at full load.

| My break | What fails |
|---|---|
| The margin 1.05, not 1.10 | `MapTest:93`; `GovernorTest:285` |
| **The efficiency read at 0.7 of the knee, not 1.1** | **NO TEST FAILS** |
| `gone` left out | `RestTest:102`, `:103`; `SafetyTest:226`, `:227` |
| **The forecast left out (`pn - ps`)** | **NO TEST FAILS** |
| The gate still from `p` | `SafetyTest:226`, `:227` |
| **A twin scroll's sum still from `p`** | **NO TEST FAILS** (the case has one scroll) |
| The loop's gain doubled; halved | `GateTest:322`, `:323`, `GovernorTest:285`, `TurboTest:89`, `:109`, `:190`; `GateTest:322` |
| Its delay without the volumes' filling | `GateTest:322`, `:323`; `GovernorTest:283` |
| **Its integral doubled** | **NO TEST FAILS** |
| **Its torque peak taken as the rated speed** | **NO TEST FAILS** |

- **MEDIUM: nothing holds the overshoot.** No case reads the peak after a floored pedal on a vaned diesel at 2200 or 3000 as shipped; it could grow unseen. Wanted with the loop, with a bound the owner accepts.
- **What I missed, found by N4 after:** the loop hunts on `BrakeTest.cpp`'s 15 L with 5 L of pipes, 140 to 275 kPa at 1500 rpm, and passed that nightly case, which I ran and counted as a pass, by where in the hunt the brake came (0.93 to 0.996 of the shaft's limit at eight moments). I drove the
  three shipped diesels and took a green nightly for the rest: a case that reads one moment of a loop says nothing of a hunt.
- **LOW: the five breaks that pass.**
- **`GovernorTest:285` stands near its bound:** 9.6 N m of swing allowed at 3000 rpm, and a small change of wheel turned it (10.1). It is one draw on one seed.
- **Not run:** the build generator's idle check on the stated peak, P's tables, a listen, 5th gear, a hill, another air.

## 68. N1's ramp law refiled at 0.30 (`40d9d7c8…`) and its rows (`47a2e195…`): GO for both

**The rows' file was withdrawn by N1 at 15:20 (the lead, 16:02) and comes again as five seeds by four moments: my GO for it is for a file that will not land. The law's stands.**

*30 December, to 16:01 UTC. Over the branch at f48b5c70 with the click case and the window's twelve: plain; `sim` 0a16b4c6, N1's figure.*

- **READ, the law:** against 19da62b5 the one constant (`kPipesRate` 0.43 to 0.30), its comment, and the arrival case's rate. My GO of sections 57 and 61 carries over.
- **The rows as filed, run by me:** the day's `[radiate]` cases pass. Nightly, third worst for its bound: row 1 1.232 for 1.653; 5 1.289 for 1.611; 6 1.363 for 1.615; 7 1.237 for 1.656; 8 1.428 for 1.787; 10 1.160 for 1.707. Every worst is under its line by 0.8 or more. Rows 2, 3, 4, 9, 11, 12 and 13 of the law: not run by me.
- **My break, four times the pace on both exhausts: caught on all seven rows tried** (2, 7, 9, 10, 11, 12, 13). I had feared row 7 would let it by, for its bound rose to 1.656: it reads 1.971. Row 9 is the thinnest, 1.678 for 1.669, and there the
  second line catches it well (3.118 for 2.340): the two lines earn their keep. Rows 1, 3, 4, 5, 6 and 8 with the break: not run on this file.
- **My earlier break that nothing held, the pipes shrinking at the least whatever the change: now caught** (`RadiateTest:527`, twice).
- **LOW, for the lead: the rows are twenty moments of ONE seed,** not five seeds by four as ruled at 14:14. N1 read rows 5 and 6 over five seeds beside the file: the law's third worst never above 1.42, and by the same seed's tip under its bound at each. With room of 0.25 to 0.55 on
  the rows I ran, against a scatter of about 0.1 from seed to seed, I would not hold the file for it.
- **Not run:** the whole tier (N1's: 1058 of 1059), X's judge, a listen.

## 69. N1's rows as five seeds by four moments (`9303d706…`): GO

*30 December, 16:05 to 16:19 UTC. Over the law `40d9d7c8` on the window's order: plain, `sim` 0a16b4c6, no warning. A short read; the whole tier not run by me.*

- **READ, the form:** as ruled: seeds 1 + 1000003 k, k 1 to 5, written after the reset and before the first block; four distinct blocks each; the same in all three renders. N1's data file says the tip's column is the same twenty.
- **Row 6, which N1 marks as short of room (0.207 for a scatter of 0.222): it has enough.** That scatter is of ONE seed's worst of four; what the row is held by is the third worst of five seeds, and that is steadier. Read on ten seeds nobody
  had read, five at a time: 1.283 (N1's, the same to the digit), **1.312, 1.273**, for a bound of 1.490. The tip on five of the fresh ones: 1.108, so its own bound would be 1.66.
- Fresh seeds, rows 2 and 5: 1.135 for 1.513; 1.292 for 1.551.
- **LOW: row 7 (+6 %, typed, older) does not hold the law against four times its pace.** On N1's seeds only the second line catches it; on five fresh ones NOTHING does (1.539 for 1.564; worst 1.854 for 2.168). Row 9, 1.700 for 1.695 on N1's, reads 2.678 on mine: caught. The day's arrival case
  holds the pace to a control step, so nothing is open. The row's words should not claim it.

## 70. Which engine my figures of 30 December are (the lead's correction, 16:22 UTC)

A seed written before the first block redraws each cylinder's fixed bias too: another engine off the line. The application always plays the default one. **Every seed of mine was of that kind;** none was written after the first block.

- **The V12 let go at 800 rpm on the window's twenty (section 65), 13 of 22, parted:** the default engine, after 6 s: **dead 5 of 5** (five idles before); after 20 s: 0 of 5, least 303 to 410. Seeded engines: 8 of 12, four of six for either hold.
  Today's tip, default: 0 of 10. With the let-go held (section 66), default: 0 of 10, least 349.
- **Default engine:** the 60 and 24 holds; section 63's holds, grid, traces and pulls; the 200 to 300 s holds; section 67's table of which patch does what and the petrols' loss; every tier, case and hash of the shipped builds.
- **Seeded engines alone:** section 67's gain table and its overshoot at 3000 (four each); section 66's equal hashes (which do not hang on the engine); section 69's rows, as filed. The gain table is being read on the default engine now.
- **Both:** section 64's five rows (one default, four seeded).
- **"Default" here is the application's, as HEAT defines it (16:28 UTC): a build opened fresh.** My drive makes the player (or resets it to its rate) and then applies the build. MEASURED: the first four cylinders' biases read -2.28 +0.67 -2.19 -0.25 % on the V12, the boxer and the V6, HEAT's figures for
  the application. **Heat FREE throughout:** the warm state is written once.
- **Except the ramp rows (sections 57, 61, 64, 68, 69):** the case's own order (`reset()`, the build, `reset(rate, true)`) gives another engine even unseeded, by HEAT's table. The tip and the law were read on the same one.

## 71. N4's table on the engine a person plays; and is H2's cold start needed on the window's tree?

*30 December, to 16:55 UTC. The application's fresh-open engine, no seed, heat free.*

**The three without the housing's give** (`sim` e65248c7, the 2.0's peak stated), full pedal, 60 s held, the last 20 s: N m, kPa, share of time flagged:

| | shipped | the three |
|---|---|---|
| 2.0 at 1500 | 203, 58, 0.48 | 224, 75, 0.37 |
| 1600 | 219, 69, 0.45 | 234, 80, 0.43 |
| **1800** | 245, 85, 0.42 | **319, 140, none** |
| 2000 | 307, 134, 0.20 | 320, 140, none |
| 4000 | 304, 169, none | 303, 169, none |
| pickup at 1000 | 653, 51, 0.54 | 675, 56, 0.52 |
| 1300 | 842, 85, 0.48 | 877, 93, 0.47 |
| 1700 | 996, 182, none | 997, 190, none |
| tractor at 900 | 2396, 162, 0.17 | 2401, 206, none |
| 1300 | 2794, 260, none | 2802, 260, none |

- The seeded engines' table (section 67) agrees within its spread at every point. **Section 67's verdicts stand.**
- **The overshoot, floored after 10 s at a tenth pedal, target 140:** at 2200, most 150 shipped, 163 with the three. At 3000, 160, then **169, and over 160 for 5 s** (section 67 corrected).

**H2's cold start (`768b081d…`, over the twenty-two, `sim` dc4ee0c4). No verdict: I found nothing for it to mend there.** The race-cam V6, stone cold, idled, stalled with the key on, cranked again; five engines (the default and four seeded):

| air, idle before, at a stand | the twenty-two: dead; least rpm | with the patch |
|---|---|---|
| 253 K, 60, 100, 140 s, 3 s | 0 of 15; 427 to 539 | 0 of 15; 439 to 544 |
| 253 K, 120 s, 0.5 and 15 s | 0 of 10; 441 to 513 | 0 of 10; 411 to 559 |
| 243 K, 120 s, 3 s | 0 of 5; 379 to 484 | 0 of 5; 465 to 500 |
| 283 K, 40 s, 3 s | 0 of 5; 463 to 513 | 0 of 5; 455 to 516 |

- N3 found the same there (0 of 24, by the lead). At 243 K the patch lifts the least speed (default engine 465 for 379); at 253 K it does nothing I can tell from chance.
- **It moves 38 of my 167 shipped builds' start hashes** (they start at 293 K; the catch is whole at 298 K and under). So it is not free: a bake's keys, and every start in the ordinary cold.
- READ, no fault found in the code. **Not run: the tier, my breaks.** I would leave it until something on the landed tree needs it (JUDGEMENT). **WITHDRAWN, 17:46 UTC: none of my 35 had idled longer than 140 s. N3: after 400 and 500 s at 253 K, 6 and 9 first cranks of 32 die on the twenty-three, none today.**

## 72. An early drive of N4's draft for the vanes' loop (`wip-n4-vanes-spool-NOT-FILED`, 97c3665d): it keeps the gain and mends the overshoot

*30 December, 17:03 to 17:07 UTC. No verdict: a draft, over the margin, the peak and the withdrawn loop (`sim` 0d08e6a5). The engine a person plays, heat free, one run each. No tier, no breaks, the code read once.*

Floored from a tenth pedal at a held speed, 15 s; kPa over the outside. "Back" is the last time more than 5 % off the settled boost, from the first crossing of it. The lead's bar: 16 %, 3 s.

| | shipped: peak; 90 % at; back | the draft |
|---|---|---|
| 2.0 at 1800 (target 140) | surges at 94; peak 106 | 141, no peak over it; 6.9 s; at once |
| 2200 | 151 (+7 %); 3.9; 4.6 s | 142 (+1 %); 3.7; at once |
| 2600 | 149 (+6 %); 2.7; 0.3 | 149 (+6 %); 2.7; 1.0 |
| 3000 | 164 (+17 %); 2.2; 1.2 | **156 (+11 %); 2.5; 1.8** |
| 3600 (it settles over its target, 151) | 167 (+10 %); 2.2; 4.4 | 162 (+7 %); 2.5; **3.5: over the bar, less than shipped** |
| pickup at 2200 | 217 (+8 %); 3.2; 2.5 | 201; 3.2; 2.2 |
| tractor at 1500 | 282 (+8 %); 3.4; 1.0 | 260; 3.2; at once |

**The gain is kept:** 60 s held, N m: 1500 224 (203 shipped), 1800 319 with no surge (245), 2000 320 with none (307), 4000 303 (304).

### The second draft (`wip-n4-vanes-loop-2-NOT-FILED`, f1f3ef28, over the margin and the peak, `sim` 7e8d0b74), 17:28 to 17:37 UTC. Still no verdict

- **In my drive, as above:** every point inside the bar, 3600 too. Peak over the settled boost, and back: 1800 none (90 % at 7.6 s); 2200 +1 %, at once; 2600 +6 %, 1.5 s; 3000 +12 %, 2.0; **3600 +8 %, 1.5**; the pickup at 2200 +1 %, 2.7; the tractor at 1500 none.
- **The gain kept:** 1500 224, 1800 319 without surge, 2000 320, 4000 303.
- **The vanes' four cases and the diesels' turbo and governor cases, nightlies with them: pass.** The 15 L I did not drive by hand; its new case does.

| My break | What fails |
|---|---|
| The plenum out of the delay (what hunted) | `GateTest:351`; `BrakeTest:275` |
| No place by the engine's speed | `GateTest:322`, `:323`, `:453`, `:454`, `:458`; `BrakeTest`, `GovernorTest`, `TurboTest` |
| That place 20 % off | `GateTest:454`, `:458` |
| The integral not drained in a spool | `GateTest:454`, `:458` |
| A stalled spool never ended | `GateTest:323` |
| **The integral doubled** | **NO TEST FAILS** (4 cases and 14) |
| **The torque peak taken as the rated speed** | **NO TEST FAILS.** READ: the engine's speed cancels out of the slope (the flow goes up with it, the vanes' share down); only the filling time in the delay keeps it, and little of that. LOW: the words "taken at the torque peak, where the slope is steepest" say more than the rule does |

**How my breaks reach the program (VER3's trap, 17:42 UTC: `build-dev/bin/sim` is a copy).** A mutated `sim/` is mounted over the tree's own, and the program reads that path. MEASURED at 17:45 on the six programs used on 30 December (calibration boost, diesel, boost, ecu, core, exhaust): with `build-dev/bin/sim` emptied they run
as before; with the tree's `sim/` emptied all fail. No green break of that day met the copy.

## 73. `h2-idle-nights.patch` (`22c4ef8e…`): the idle's long rows in entries of their own: GO

*30 December, 18:09 to 18:37 UTC. Tests only, over the twenty-three (`sim` 42261eba, `tests` 99c8fac7): plain, no warning.*

- **None dropped, none twice (MEASURED by the program's listing):** nightly 4 + 1 + 1 + 2 + 3 + 2 + 1 = 14 of 14, no name in two entries; by day 76 + 14 = 90 of 90. No bound moved (READ).
- **All green as filed,** four programs side by side: feet 62 rows, 574 s; held 18, 423; heldtwin 15, 197; jolts 54, 314; moves 29, 306; restarts 62, 490; the idle's by day 17, 168. Each under half its limit, on a loaded machine.
- **The table of latest deaths** agrees with what I have: my six holds die by 0.8 s. The lead's rule holds in the code for every kind it names: the longer of 1.5 s past the bound and half again the latest death (the air conditioner 11 s for 7.2).

**My break: a death made to come late** (the crank stopped from a set second after the event on, in every row; a scratch program):

| the engine stopped at | entry | rows that go red |
|---|---|---|
| 4 s | the V12 let go, 7 rows | all 7 |
| **8 s, 5 s after a hold's bound** | holds, 33 rows in two entries | **one: the V12 at 100 under, the sentinel** |
| 8 s | feet, 62 | all 62 (they listen 9.5 s) |
| 8 s | jolts, 54 | 31: the four air conditioners, the 25 key rows, and the two cam sentinels; the other cam rows and the big-bang's blips do not see it |
| 12 s | the V12; jolts | the V12's sentinel; the four sentinels and nothing else |
| 14 s | moves, 29 | the 16 braked cars; the 13 blips do not see it |

- **A dead engine is caught by the comeback's bound, never by the state:** it reads to the last block over 100 rpm off, so its "back in" is the whole listening, which is past the bound by 1.5 s in every kind.
- **Does the key's row need a least speed? Not to be a row.** All 25 key rows went red on a death at 8 s by the comeback alone. What it cannot see is an engine that falls to a hundred rpm and climbs back within 7 s; that is a stall's neighbour and not a stall. LOW: a share would hold it, if wanted.
- **LOW: two kinds have no sentinel:** the restarts (8 s, as before) and the blips. Neither was shortened, so nothing is lost by this file. The page's table could say it.
- **The entries as `ctest` holds them (READ from its listing):** six new ones by night, labelled nightly, 2100, 2100, 2100, 1500, 1500 and 1200 s, COST 1000; one new by day, 900 s.
- **Not run by me:** the entries through `ctest` itself, the day's whole tier, the slow class.

## 74. The race-cam V6 cranked again after a long cold idle: the marks for H2's next cure

*30 December, 18:41 to 19:30 UTC. `archetypes/v6-35-na`, the race cam and 253 K in the build, opened fresh, heat free. Idled 280, 287, 295 or 302 s, stalled 3 s with the key on, cranked, 22 s of idle, 28 times over: 112 cranks a tree, the coolant 292 to 368 K. One engine, one random stream: a "can", not a rate.*

| tree | first cranks dead | by the coolant | least speed of one that lived |
|---|---|---|---|
| today's tip | 0 of 112 | | **663 rpm** |
| the twenty-three (`sim` 42261eba) | **6 of 112** | 303 to 320 K; none of 76 above | 281 |
| `h2-idle-cold-start` over it, 3248b5af (`sim` 96e0e146), held by the lead | 0 of 56 | | **192, at 320 to 330 K** |
| candidate 3, 00d3168e (`sim` 83267ec4), dropped | 0 of 56 | | 211 |

- All six started on the second crank.
- Neither help mends the cause: they keep the engine alive at 200 rpm where today's never goes under 663.

## 75. H2's E7 (`h2-idle-cold-start-E7-NOT-FILED`, 1ef7c00c, `sim` 1e91eb52): the memory of the last idle. A candidate, no verdict

***Corrected at 22:33 UTC.*** *Every start in this section, for every tree, was read for 8 s after START, so "lives" means "alive at 8 s". The V12 on this cam idles on no tree, today's included: it dies 11 to 15 s after START (N3). Its rows are
no mark, and "E7 mends one of the two" falls with them. All V6 rows were in bench mode; in drive mode, in neutral, the 23 lives (section 76).*

*30 December, 20:01 to 20:34 UTC. Over the twenty-three. The engine a person opens fresh, heat free, one stream: a "can", not a rate. No tier, no break of its code.*

**1. The long cold idle (section 74's four rounds): mended.** 0 of 112 dead, least living **508** (the 23: 6 dead, 281; today: 0, 663), and 555 or more from 300 K up.

**2. Stop, fit the race cam, start, warm. The 23 fails it; E7 mends one of the two.** The idle's integral as the engine catches, then the least speed or its death:

| | the 23 | E7 | today |
|---|---|---|---|
| V6, first crank after the change | 0.07, **dead 5 of 5** | 0.09, lives 3 of 3, 286 to 369 | 0.61, lives 5 of 5, 618 or more |
| V6, second | 0.06, **dead** | 0.41, 608 | 0.91, 730 |
| **V12, first** | 0.10, **dead 5 of 5** | 0.13, **dead 3 of 3** | 0.82, lives 5 of 5, 933 or more |
| V12, second | 0.17, **dead** | 0.13, 575 | 1.00, 1003 |
| V6 opened fresh and warm with the cam in | 0.06, 327 | the same | 0.06, 335 |
| V12 the same | 0.09, **dead** | the same | 0.09, **dead** |
| V12, its second crank | 0.16, 576; its third never catches | the same | 1.00, 934 |

- Of these starts every one that caught at 0.39 or more lived at 576 rpm or better; of the sixteen that caught under 0.22, eight died. (I told the lead five of ten: miscounted.)
- Four milder engines on the same cam live on the 23, 100 to 280 rpm lower than today (0 of 20 dead).
- **So E7 is a part:** it has nothing to give an engine that never idled on this cam, and a crank that dies leaves the next one no better off. Today it does, for its valve stays wound.

**3. Teaching it something false: fifteen ways, seven engines, two starts each, 210 starts: none latches, none dies.** A bench load, the air conditioner, a foot at 2, 5 and 8 %, air at 70 kPa, holds by the dyno 30 to 90 under and 30 over with 0.3 to 2 s of idle after, the idle trimmed. The most it did was to start the high-rev six some 50 rpm higher,
which is its own idle's air and better. H2's sentence stands against these.

**4. A true memory used on another engine is where it costs,** in flare; it never kills. Over the idle, and for how long over 200 rpm:

| | the 23 | E7 | today |
|---|---|---|---|
| made cold, used hot (30 s of idle at 253 K, then warm), the worst of nine | +398, 0.4 s | **+445, 1.8 s** | +909, 7.9 s |
| the race cam's memory, the engine's own cam put back, warm | +260, 0.4 | **+450, 4.4** | +873, 7.8 |
| **another build applied over it at the stand** (the race-cam V6's memory, cold), the worst of seven | +243, 0.4 | **+703, 5.2 (the economy four)** | +844, 7.8 |

- **So the memory does cross from one build to the next** when a build is applied over the player at a stand. Never as bad as today's. Whether the application ever opens a build that way I did not trace.
- **5. A first start is the 23's:** nine engines at 253 and 288 K, every printed figure the same; and my start hashes of 167 shipped builds: 0 differ from the twenty-three.

## 76. The candidates after E7, F8 to F14: driven, not yet filed, no verdict

*30 December, 20:40 to 22:33 UTC. The engine a person opens fresh, warm written once, heat free, START let go as the engine catches; the least speed from 1 s after that. One start each unless said: a "can", not a rate. Patches over the twenty-three:
F8 01911670, F9 60c22acd, F11 3f473341, F13 c8d3b146 (`sim` 6468f900).*

**1. The marks hold.** The V6, the pickup's turbo V6 and the hot-vee V8 each idle a full minute at their asked speed on the race cam, on today's code.

**2. Why N3 and I disagreed on the V6: the mode.** One thing changed at a time on the 23: bench, dead whatever the key does (START held 0 to 2 s, key on first, 2 s after the edit, 4 s off); drive, in neutral, alive, least 442. N3's whole act on my rig gives N3's figure, 502; N3 finds the same from their side. Marks are read in both.

**3. The race cam fitted at a stand, warm, first crank, bench, eight idle lengths a build (read 15 s):**

| | V6 | pickup V6 | hot-vee V8 |
|---|---|---|---|
| today | 0 of 8 dead, least 614 | 0 of 8, 641 | 0 of 8, 749 |
| the 23 | **8 of 8 dead** | **8 of 8** | **2 of 8** |
| F8 and F9 (alike to the rpm) | 0 of 8, 371 | 0 of 8, **190** | 0 of 8, **186** |
| F13, drive mode | 0 of 8, 484 | 0 of 8, 468 | 0 of 8, 397 |

**F13, every start read 60 s, bench and drive, three in a row, the cam fitted at a stand and the file opened fresh on it: 36 starts, none dead.** The lowest is the fresh pickup's first crank, 341; second and third cranks 524 or more. The fresh pickup's first crank dies in bench mode on today's code, the 23 and F9.

**4. What the quick winding does to a start under a load.** Twelve kinds of start (the air conditioner, a bench load before, at 0.6 s and as a pulse, a foot during START, a stab, first gear, 253 K, 253 K with the air conditioner, 70 kPa, a raised idle, plain) on nine builds, 108 starts, 30 s.
F9: 96 as the 23, 12 moved. F13: 101 as the 23, 7 moved, none with a lower least, the largest extra top 75 rpm. None dies that lives on the 23, none hunts.

**The harm is in gear.** Kei 660, first gear, the clutch let up from 0.7 s over 1 s, no pedal; the top over an idle of 850, and how long 200 over:

| the clutch down again at | today | the 23 | F9 | F11 | F13 | F13 with my four lines |
|---|---|---|---|---|---|---|
| 2.3 s, recovered | 1182, 2.2 s | 1184, 2.2 | 1508, 4.0 | **1564, 6.9** | 1184, 2.2 | not run |
| 1.4 s, still bogged | 1132, 2.4 s | 1133, 2.4 | not run | not run | **1565, 6.8** | 1133, 2.4 |

- F11 took a clutch's sag for the engine's own. F13 asks that nothing holds the engine (`held == IDLE_FREE`): the 28 starts in gear I had are then the 23's.
- **MEDIUM, open on F13:** the clutch put down while the engine is still bogged frees it, and the winding starts. Also the supercharged V8, down at 1.2 s: 3.0 s for 0.4. Remembering that something has held it since it caught cures it on my copy (20 starts the 23's; the six first cranks of the cam keep their least to the rpm):
  `pulled = !stands && sinceStart > 0.0f && (pulled || held != IDLE_FREE);` and `sags = !pulled && ...`, `pulled` false in `reset()`.

**5. The forgetting.** F9 forgot at anything `dialsMoved()` sees: 0.1 mm of bore, or the air by over 0.25 K (I read `learned` go from 0.486 to 0). The race-cam V6 idled cold, stalled, its bore moved 0.1 mm, cranked, 56 times at 297 to 321 K, drive mode in neutral: none dead on F9, F8 or the 23; least 486, 645, 407.
The 23 does not die in this row, so it proves neither safe. F11 and after forget only with another layout, fuel or aspiration, or a tenth of the size.
**LOW:** an engine alike in those and 9 % off in size inherits it: the pushrod V6 3.8 opened over the race-cam V6 3.5 idled cold: +709 rpm, 5.3 s over 200 (the 23 +424, 0.6; today +870, 7.9). Four other builds over it: the 23's within 5 rpm.

**6. The race cam with a load (F13 against the 23).** At 70 kPa the V6 lives, least 517; the 23 and today die. With the air conditioner the V6 and the first build die on every tree. LOW: the economy four with both lopes more after 10 s, spread 68 rpm for 35 (today 44). My bench load on the race cam read as no load at all: not tested.

**7. For a card, on `main`, not this patch's.** With the air conditioner on before START the kei 660 never runs on any tree, START let go at the catch or held 1 s. The supercharged V8 never does with START let go at once (held: not tried); the small block the same at 253 K.
The one-litre turbo three starts, but on today's code dies at 22 s; the 23 and after idle on.

**8. F14 (099dc334, `sim` c28f1300): F13 and my four lines; its code is my copy's to the byte. Driven on the file itself, to 23:07 UTC.**

- In gear: 48 starts (four acts on seven builds; the clutch down again at 1.2, 1.4, 1.6 and 1.8 s on five), all 48 the 23's to every printed figure. **The MEDIUM of part 4 is cured.**
- The race cam on the three builds, 36 starts of 60 s as in part 3: none dead, all within 10 rpm of their idle at the end. First cranks, bench / drive, the cam fitted at a stand: V6 610 / 488, pickup 439 / 499, hot vee 539 / 495; opened fresh on it: 568 / 530, 486 / 341, 410 / 456. The rest 524 or more.
- Bench, eight idle lengths: 0 of 24 dead, least 589, 400, 364.
- **An automatic put into drive on the brake, and back:** 30 starts, five shipped automatics and five engines given one: 27 as the 23, three moved with the same least and top. In drive on the brake it counts as in gear.
- **LOW: a bench load is not something that "holds" it.** Thrown from none to full at 0.7 s and off at 1.4 s, all five builds feel the winding: least speeds higher, tops higher (supercharged V8 1815 rpm for 1532, 2.6 s over 200 for 0.7). At half load only the supercharged V8. The 23 itself flares by 800 rpm there. Part 6's bench load was held steady on a race cam.

**9. The cold column at 60 s:** the race-cam V6 at 253 K, idled 280 to 302 s, stalled 3 s, cranked, 60 s, twelve times over: 48 cranks a tree, the coolant 297 to 365 K. F13, whose memory is F14's: 0 dead, least 522. F9: 0, 537. The 23: **2 dead**, both alive on the second crank, least 219. Today: 0, 543.

## 77. `h2-idle-cold-start.patch` (`701f00ce…`), as filed: GO

*30 December, 23:32 to 31 December, 00:34 UTC. Over the twenty-three and `h2-idle-nights` `1dad8e6e…`, plain `git am`, no hunk moved. `sim` c28f1300: file for file the F14 of section 76, so every row there marked F14 is this patch's. Every line read, the tests and H2's page 13e too.*

- **Build** without a warning, lint ok. **The whole default tier: 1101 of 1103.** `host.sim.bakes` and `ui.build` fail, both on the stored tables' keys (`EngineTest.cpp:1606`, `knockLimitCurrent`; "waiting to bake"), as after any `sim/` edit until P bakes.
- **The nightlies of `core`, by ctest: 13 of 13**, the new cold entry in 251 s of its 1800. Its row is red on the 23: 2 of 9 cranks die, at 308 and 317 K.
- **The lead's marks:** none dead with the cam fitted at a stand, bench and drive, 60 s; nothing under 341 rpm; in gear the 23's figures; the cold column clean. Section 76, parts 8 and 9.

**My breaks, none on H2's list:**

| Break | What fails |
|---|---|
| The memory only ever goes up | `EcuTest:351`, `:354`, `:355` |
| It learns ten times as fast | the same three |
| The help 5 times for 8 | `EcuTest:385` |
| The help from 0.9 s for 0.5 | `OwnIdleTest:740`, `:741` |
| The crank winds on top of the memory | `EcuTest:347`, `OwnIdleTest:159` |
| **`pulled` never cleared:** after the first gear engaged, no help until a reset | **NO TEST FAILS** |
| **The forgetting without the size; without the fuel and aspiration** | **NO TEST FAILS**, either |
| **Learned within 90 rpm for 50** | **NO TEST FAILS** |
| **The valve at once from 200 rpm for 300** | **NO TEST FAILS** (from 100 it kicked ordinary cold starts, VER3) |

**Findings, all LOW, none to hold it:**

1. **No case holds `pulled`'s clearing.** It does clear: driven in first for 4 s, stopped, the race cam fitted, started: the kei, the V6, the pickup and the hot vee run, least 830, 482, 480, 437 rpm. Worth a case, for a car that has been driven is the ordinary one.
2. **The nightly cold row passes without the memory** (9 of 9, least 461), the quick winding alone carrying its nine cranks. The memory is held by the ECU's own unit case, which is red without it (H2's break). H2's count is that the winding alone lost 1 crank of 32; nine are too few to see that. The row's words credit neither, so nothing is wrong in it.
3. From section 76: an engine alike and within a tenth of the size inherits the memory; a bench load thrown on and off within 1.4 s of the catch sets the winding off; the economy four with the race cam and the air conditioner lopes more.

**Not run:** a two-stroke, a rotary or a diesel by hand; the reference's ECU, whose fault on `ref-01-twin-360` the lead has with H2 and N3 (it is on `main` too, and this patch does not reach that ECU: READ); the application's window.

## 78. N4's three for the diesels, over the window's 23: GO

*30 December, 23:08 to 31 December, 01:22 UTC. `n4-surge-margin` 2991773a, `n4-diesel-peak` 0743e562, `n4-vanes-loop-2` 78d6a151, plain `git am` in that order over the 23 (`sim` 42261eba): `sim` c5be97f7, as N4 says. Not run over `h2-idle-cold-start`. The loop's lines are the draft's of section 72.
The engine a person opens fresh, warm written once, heat free, one run each.*

- **Build** without a warning, lint ok. **The whole default tier: 1098 of 1100**, `host.sim.bakes` and `ui.build`: the pair any `sim/` edit fails until P bakes. **21 nightlies pass**: the diesel ones, the boost's, the large diesel's and the 2.0's in `combo`.
- **It reaches the diesels alone:** of 167 shipped builds' first starts, hashed, three differ from the 23's: the 2.0, the pickup, the tractor.

**The owner's rows by a second hand.** Full pedal 80 s, the last 20: N m, kPa, share of the time the air runs back.

| | the 23 | the three | N4, the three |
|---|---|---|---|
| 2.0 at 1500 | 204, 59, 42 % | 224, 75, 33 % | 231, 79, 35 % |
| 1750 | 242, 84, 36 % | **309, 131, 7 %** | 311, 132, 8 % |
| 1800 | 247, 87, 36 % | **320, 140, none** | 320, 140, none |
| 2000 | 307, 134, 14 % | 320, 140, none | 320, 140, none |
| pickup 1300 | 854, 87, 38 % | 892, 95, 36 % | 909, 99, 38 % |
| tractor 900 | 2402, 164, 12 % | 2406, 193, 5 % | 2407, 198, 5 % |
| tractor 1900 | 2381, 228, none | 2416, 205, none | 2416, 207, none |

**Floored from a tenth pedal at a held speed** (0.5 s readings; the bar 16 % and 3 s): peak over the settled boost, and seconds from first reaching it until within 5 % for good.

| | the 23 | the three |
|---|---|---|
| 2.0 at 1800 | surges at 91 kPa | none, at once |
| 2200 | +5 %, at once | none, at once |
| 2600 | +4 %, at once | +6 %, 1.5 |
| 3000 | +14 %, 0.9 | +11 %, 1.5 |
| 3600 | +9 %, 3.9 | +9 %, 1.0 |
| pickup 2200 | +8 %, 2.0 | +1 %, 2.5 (N4's finer reading: 3.7, over the bar, and said) |
| tractor 1500 | +7 %, 2.5 | +1 %, at once |

**My breaks** (the vanes' four cases, the brakes' cases with their nightlies, the diesel default cases). Section 72's five stand.

| Break | What fails |
|---|---|
| The loop's gain doubled | `GateTest:322`, `:323`, `:351`; `BrakeTest:275`, `:286` |
| The gain halved | **NO TEST FAILS** |
| The integral doubled | **NO TEST FAILS** |
| The torque peak taken as the rated speed | **NO TEST FAILS** |
| The integral not let under 0 | **NO TEST FAILS** |
| The integral gathering against the vanes' stops | **NO TEST FAILS** |
| The integral running while an engine brake owns the vanes | **NO TEST FAILS** |

- **Does the integral doubled, or the peak as rated, hold the patch? No: LOW, a card.** With either the loop still does its work, by the cases' own printed figures: the 2.0 holds 140 kPa within 2.1, its peak at 3000 is 11.0 and 9.8 % (11.9 as filed), the pickup's dip 6.5 and 6.4 % (7.9), the truck within 3 kPa. The case that would catch them would hold a number, not a behaviour.
- **LOW, a card:** the last two lose a guard, not a number: the stops' and the brake's rule (`vgt-windup.md`, D2). Both rules are older than this patch, which keeps them; I did not measure the harm, nor whether a case on the 23 held them.
- **LOW, known to N4 and the lead:** on shorter manifolds the loop breaks the bar (N4: 22 % over for 7 s, the 2.0 at 3000). This GO is for the pipes as shipped.
- **LOW, found by N4 afterwards (`n4.md` section 39, told me 04:17 UTC, 31 December; not run by me):** the pickup floored from a shut pedal at 1600 rpm is outside 5 % until 3.4 s, over the bar of 3; without the three it is 3.7. It is the edge of its flutter. **The GO stands:** no worse than today, its peak inside the bar.
- **By design, and said:** the tractor at 1900 settles at 205 kPa for 228, on 1 % more torque.

**Not run:** the three over `h2-idle-cold-start` or N2's five; the vehicles off the line; other moments than the one a person opens.

## 79. `h2-starter-back` (`3edabab1…`): the starter helps again for half a second: GO WITH one clause

*31 December, 01:50 to 02:19 UTC. Over the assembled head (the 23, `g-rebuild-seeds`, `h2-idle-nights`, `h2-idle-cold-start`, `d-clutch-hold-v2`, `g-tail-one-moment`, `n1-click-day-night`, `d-neutral-timeout-v2`: `sim` 4426ef63); with it 84da7308. Read whole. The two test programs of `ecu` and `core`; not the whole tier.*

- **Its cases** are green, and red on the window: 6 of 12 rests, 9 of 12 flicks of the V-twin.
- **Reach (READ):** petrol, own geometry, the reference's ECU. Of 167 builds' first starts, hashed, one moves, inside that reach: `combo/findings/x025-two-stroke-rotary-silent`, to the same speed.
- **The cure,** the 51 builds of `engines/`, warm; dead, the window and then the patch:

| | bench | driving, neutral |
|---|---|---|
| stopped 4 s and started, 204 starts | 14, then 5 | 2, 2 |
| a key flicked for 0.2 s, 204 | 19, then 11 | 10, 10 |

- **The door, MEDIUM: in gear with the clutch up the starter now helps.** While it cranks, this ECU stops the starter there; the help does not ask. First gear, the clutch dropped as the engine is taken as running: 44 of 51 builds get the starter under load, up to 0.27 s, on and off up to 7 times, each a strike in its sound. Five live that stall on the window.
- **The clause,** measured on my copy: `(drive == 0 || gear == 0 || clutch > 0.75f) &&` before `ran < STARTER_BACK`. The two cases pass; on six builds the neutral starts are as filed and the dropped clutches end as the window's.
- **My breaks:** the half second at 0.15 is caught (`OwnIdleTest:699`), so is the help at a stand (`:822`). **NO TEST of the two programs FAILS** with the half second never ending, the help over 550 rpm, on the Maps ECU, or without own geometry (the last is the null tests' to catch; not run). LOW.
- LOW, READ: with the starter dial off, a flicked key can still get the starter.
- **H2's second form (8eb5461a, `sim` 74984ee2), 02:41 UTC:** my clause in, as `heldBy(...) == IDLE_FREE`; on six builds it reads as my copy to the figure. Its new case catches the half second never ending (`:704`), the help over 550 (`:703`), on the Maps ECU (`:707`) and in gear (`:706`). No verdict on it until it is filed.
- **Who still dies on the first form:** on the bench `rotary-4` (4 of 8), `two-stroke-kart` (7 of 8), `two-stroke-mx125` (1), `v16-45` and `w16` (2 each, flicked, START held 0.3 s only). The starter helped none of these: they stop for reasons of their own.

## 80. N2's five: the turbine as a stage, and each scroll its own gas: GO WITH

*31 December, 01:23 to 02:38 UTC. Over the window's 23, plain `git am`: `sim` 3ad8c481. Every line of `sim/` and of the tests read; the tables played are the ones shipped, not P's bake.*

- **Build** without a warning, lint ok. **The whole tier 1096 of 1100.** `host.sim.bakes` and `ui.build`, the tables' keys. `host.sim.cases` (`EngineTest:1075`, `first` at 1503 rpm, 19 N m off 224.7) and `calibration.boost.warn` (`GateTest:239`, the turbo four's 256): N2 named both, with their answers: the figure measured again, and the four's content.
- **Nightlies: 9 of 9** (the boost's, the vane brake's, the loads over another, the valve chatter's).
- **No unblown build is reached:** 24 of 167 first starts move, every one a turbo build.
- **The law checked by my own arithmetic** (two nozzles in series, the second 1.5 times the first): N2's quartic is within 0.22 % of it, 0.855 at rest, 0.915 at a ratio of 1.5, as the comment says.

**What the single-scroll builds get.** At small pressure ratios the nozzle passes 9 to 15 % less than before, for the same choke. That is a smaller turbine low down and the same one at the top: the shaft turns faster for the same engine, so there is more boost.

### The lead's two questions: the kei's new flutter, the V6's second state

**Neither is a fault of the law. The extra boost carries today's flutter some 200 to 300 rpm further up on the kei; the V6 has its second state today.** Full pedal, held 30 s or more after 4000 rpm. In brackets: the starts, nudged by a few float steps, that flutter.

| | today (the 23) | N2's five |
|---|---|---|
| kei 2000, 2200 | 6, 8 % of the time (1 start) | 7, 11 % (1) |
| kei 2400 | **none (0 of 4)** | **12 % (4 of 4)** |
| kei 2500 | none (0 of 4) | 33 % on one, none on three |
| kei 2600 and up | none | none |
| V6 1500, 1600 | 33 % (1 start each) | 35 % (1) |
| V6 1750 | 2 of 4 | 3 of 4 |
| V6 1850 | **4 of 4** | 2 of 4 |
| V6 1950 | 1 of 4 | 0 of 4 |
| V6 2000 | **1 of 4** | 3 of 4 |
| V6 2050 | **3 of 3** | 3 of 3 |

- **So "from 1673 today to 2000 then" is a throw of the dice:** come down to from above, the V6 flutters today anywhere from 1500 to 2050 rpm on some starts. VER-E finds the same by chance (its page).
- **The cause, by four turbines on the kei at 2400,** all else alike:

| the nozzle | shaft, rad/s | flutter |
|---|---|---|
| N2's law, 17 % larger | 6494 | none |
| today's | 6580 | none |
| today's law, 10 % smaller | 7266 | 8 % |
| N2's | 7436 | 12 % |
| today's law, 15 % smaller | 7598 | 12 % |

  N2's shape without the extra speed does not flutter; today's shape with it does. The flutter follows the shaft, not the law. The gate is shut at these points and has no part.
- **What the flutter is:** the compressor's flow reversing in step with the firing pulses, once established (section 63), while its mean flow stands at 1.5 to 2.1 times the surge line. JUDGEMENT: a real one that far right of its line would not. The fault is in the compressor and its charge path, it is on `main`, and the owner of it is not this series. Mending the law would only hide it again on the kei.
- **The six:** as shipped here, held at 1800 from above, no flutter on either tree. N4's 28 % is on their shorter pipes and another housing; I did not run those.

### HEAT's question: three engines 6 to 8 dB louder (02:43 UTC)

**HEAT is right: today is too quiet, and nothing is counted twice when fed.** Held floored at 2500 rpm, turbo 1; the mass and temperatures are means over 2 s.

| | turbo four: today, fed | vee | six | V6 (one scroll) |
|---|---|---|---|---|
| gas through, kg/s | 0.103, 0.108 | 0.084, 0.060 | 0.073, 0.076 | 0.079, 0.079 |
| of it from the second house | none, none | none, none | none, none | none, none |
| the houses, K | 1109 and **272**; 1078 | 1152 and **264**; 1055 | 1080 and **266**; 1045 | 1167; 1172 |
| leaving the wheel, by the energy, K | 1012; 984 | 1030; 1010 | 988; 959 | 1083; 1088 |
| volume to the pipe, m³/s | **0.173; 0.257** | 0.155; 0.163 | **0.128; 0.198** | 0.219; 0.219 |

- **Where it goes wrong today (READ, `downpipe()`):** the mass and the energy are right: each house's own flow at its own temperature, less the wheel's work, and the empty house gives nothing. Only the VOLUME handed to the pipe is reckoned at the mean of the two houses, 690 K on the four for gas that leaves at 1012: two thirds of it.
- **With the series** a house nobody feeds is out of the mean, so the volume is at the fed house's temperature. Mass and energy are each counted once.
- **The turbine takes its heat out on both trees:** 84 to 122 K today, 45 to 94 fed.
- **The single-scroll builds** go by the same lines as before with one house; the V6 stands within 1 %. What moves in them is the law's.
- **One older fault beside it, on both trees, every turbo build. LOW to MEDIUM, a card:** the volume is reckoned at the temperature BEFORE the wheel, not after it. So a healthy engine's pipe gets 4 to 10 % too much: 1167 for 1083 K on the V6. The flow's noise goes by a high power of the speed, so by my reckoning some 1 to 3 dB too loud (JUDGEMENT, not rendered). It is no part of this series; a mend moves the sound and the tables of every turbo build.
- The vee as shipped passes less gas with the series at 2500 (517 N m for 676): its nozzle was sized with half of it blocked. N4's smaller turbo answers that.

### One fault to mend, LOW, one line

**The second housing can be left at twice its size** (`feedScrolls`, `machine.fm`). It resizes the first housing alone. MEASURED on `first`: fed as one, a small boost edit sizes both housings whole; then the manifold divided: 0.080 and **0.160 L**, where the same engine opened so has 0.080 and 0.080. The next boost edit puts it right. The line: `house[h + 1].resize(vhTurb[t] / (float)n);` after the first. Not run with it.

### My breaks (`boost` and `calibration.boost`, by day)

| Break | What fails |
|---|---|
| The law switched off; or its ratio never read | `TurboTest:300`, `:301`, `:304` |
| Both scrolls take the first one's share | `TurboTest:402` |
| The two scrolls' remainder given twice | `TurboTest:350`, `:402` |
| The feed never decided | `ScrollTest`, six checks |
| **The law at 0.7 of its depth** | **NO TEST FAILS** |
| **The housing not resized as it is fed as one** | **NO TEST FAILS** |
| **An edit putting a fed-as-one turbo back on two scrolls (what the fifth patch mends)** | **NO TEST FAILS** |
| **A compound pair's ratio not kept** | **NO TEST FAILS** |

LOW, all four. The third is worth a case: it is a whole patch that nothing holds.

**Not run:** the five on the shorter pipes, or with N4's loop on them; the application's AIR view (its line of words is read only); the sound; P's bake.

## 81. `n4-feed-second-house` (`1a062b1e…`): section 80's line, and cases for my four breaks: GO

*31 December, 03:03 to 03:29 UTC. Over N2's five over the 23, plain `git am`: `sim` e79fb3c3. Every line read. Not run on the pushed tree.*

- **Build** without a warning, lint ok. **The whole tier 1096 of 1100: the same four as without it** (section 80), no other.
- **The fault is gone on the engine itself:** my act on `first` (fed as one, a small edit, divided) now gives 0.080 and 0.080 L for 0.080 and 0.160.
- **No first start moves** against N2's five: 167 hashes alike.

| Break | What fails |
|---|---|
| The first housing alone sized; the second alone; both left whole | `TurboTest:443`; `:441`; both |
| The fifth patch undone | `TurboTest:440`, `:441` |
| The law at 0.7 of its depth | `TurboTest:307`, `:308`, `:494` |
| A compound pair's ratio not kept | `TurboTest:494` |
| **The law at 1.15 of its depth** | **NO TEST FAILS.** LOW: the bounds are 0.012 either way, and that is inside them; a figure to its fit is held well enough |

**N2's five and this one: what is left before they land is N2's two steps,** the figure at 1503 rpm measured again and the four's content.

## 82. `h2-starter-back-v2` (`1fc8ac2c…`), as filed: GO

*31 December, 03:56 to 05:44 UTC. On 1d41b0ad, plain `git am`, no hunk moved: `sim` 76751c98. Section 79's clause is in. All of `sim/` read, the tests in most part.*

- **Build** without a warning, lint ok (756 sources). **The whole default tier: 1103 of 1105**, `host.sim.bakes` and `ui.build`: the pair any `sim/` edit fails until P bakes. **The nine nightlies of the idle pass.** My first go at them in one process was cut by my own limit of ten minutes, and Catch2 prints that as a failure; every case then ran to its end in seven processes.
- **167 first starts, hashed: none moves.** The first form moved one, `x025`, whose starter is off; the dial is asked now.
- **The 51 builds of `engines/`,** warm, the default moment, START held 1 s, for the flicks 0.3 s; dead, without the patch and with it:

| | bench | driving, neutral |
|---|---|---|
| first start, 51 | 1, 1 | 0, 0 |
| stopped 4 s and started, 204 | 14, **5** | 2, 2 |
| a key flicked for 0.2 s, 204 | 19, **11** | 10, 9 |
| first gear, clutch up as it catches, 51 | - | 41, 41; **the starter back on none** |

- **No start that lived without it dies with it,** place for place in the row. The dead left: `rotary-4`, `two-stroke-kart`, `two-stroke-mx125`, `v16-45`, `w16`, and driving `ref-00-single` flicked (3, then 2). The help comes at most twice in a start, 0.33 s in all.
- **The stall's clock waiting (new here):** READ, it can reach no other ECU, for the starter is on in state 2 only by the help. I did not look for an engine kept from stalling that should have.

| Break | What fails |
|---|---|
| The stall's clock not waiting | `OwnIdleTest:705` |
| The help never ending; the half second at 2 s | `:708` |
| The half second at 0.3 s | `:704`, `:705` |
| The starter's dial not asked; own geometry not asked | `:713`; `:712` |
| The help strikes anew, in `starter.fm` | `EngineBayTest:209` |
| **The same, by `engine.fm` passing `true` for the key** | **NO TEST FAILS** |
| **The solenoid falling back after the help too (`struck` not asked)** | **NO TEST FAILS** |
| **No stall seen for 3 s after a start** | **NO TEST FAILS** |

- Run for these: `core` `[engine][idle]` and `ecu` without their nightlies, `sound` `[starter]`; not the whole tier.
- **LOW, a card:** those three. The voice's rule is held in its own rig, not where the engine calls it.
- **LOW:** `sim/README.md:164` and `:421` still give `tickStarter` two arguments; it takes a third, the key.

**Not run:** heat held against free; other moments; half warm (N3 has it, 153 of 154); no one has listened.

## 83. `h2-starter-back-cases` (`5aa3ce4b…`): a case for each of section 82's three breaks: GO

*31 December, 06:12 to 06:47 UTC. Over 1d41b0ad and `h2-starter-back-v2` `1fc8ac2c…`, plain. Tests and `sim/README.md`; no line of the simulator's code. Every line read.*

- **My three breaks are caught:** the key told as always on, in `engine.fm` (`OwnIdleTest:772`); the solenoid back after the help (`EngineBayTest:229`); no stall for 3 s (`OwnIdleTest:741`). `sim/README.md` gives the third argument in both places.
- **Of my own:** the key told as never on, `:757`; the stall's clock waiting its half second on every ECU, `:741` (the kei); the stall seen after 1 s, `:741`.
- **NO TEST FAILS** for two, both LOW and nothing to do: the stall seen after 0.2 s for 0.08; and the other `tickStarter` call, the two-stroke's, told always or never on (no two-stroke gets the help).
- Run: `core` `[engine][idle]` without its nightlies, `sound` `[starter]`; lint ok (756). **Not run by me:** the whole tier (H2: 1103 of 1105, the keys' pair).

## 84. `m3-valve-waits` (`c742e921…`): the window's valve scripts, each wait able to fail: GO

*31 December, 06:36 to 08:10 UTC. Over 1d41b0ad and the round's 24 (tree a3506815); scripts and `docs/testing.md`, no program line. The application built with its window, run under Xvfb, one run a row. The first form, e2efc1ff, was red on IE-C's machine at 17.60 s; I read it and did not run it.*

- **As filed: all four scripts green:** `valve-edits` 67 checks, `first-launch` 11, `first-stage` cold 9, `two-stage-cams` 28.
- **The lead's question, can each mended wait fail: YES.** I took away the edit or the key and every "sent" and "held" check of it, so that only what the ENGINE shows could answer. Each is red at the line meant for it:

| Taken away | Red at |
|---|---|
| `valve-edits`: the limiter | 40, 41 (6,739 rpm, no phase) |
| the first start; the first floor | 32, 36; 36, 37 |
| range 0; back to 60 | 45, 49 (10 degrees); 53 |
| stages off; on again | 58; 61 |
| range 3 | 97 (9.6 degrees) |
| on Economy: stages off; range 0 | 119; 120 |
| back on Full: stages on; range 60 | 138; 142 |
| `first-launch`: the range at 0 (put in); the limiter; the floor; stages off | 25; 21, 22; 19, 20; 21 |
| `first-stage`: the range at 0; the limiter | 24; 20, 21 |
| `two-stage-cams`: each of the four floors | 19; 36; 46; 62 |

- **LOW, two edits only "sent" answers for: the stage's change at 300 and at 350 rad/s.** Without either the scripts are green: the file's own 324.6 changes on the same floors. `two-stage-cams` and the pages' own cases hold the field elsewhere; a line for whoever next opens the script, not for this patch.
- **M3's question, does another `expect` read a thing that moves: none that I found.** Each stands after a wait for the same thing, or at the held speed, or at rest.
- **On a stale cam map (both keys broken): green.** MEASURED, M3's word holds.
- **On the turbo window's cam map** (my own bake, A/R 0.45, laid in today's `first.json`): green. READ: at the held speed that map asks 5 degrees where today's asks 10, and the script wants over 3.5: less room, enough.

**Not run:** the round's 25th, the whole tier on it, macOS, Windows; more than one run a row (IE-C: `valve-edits` three of three).

## 85. `m3-stage-speed` (`639be684…`): section 84's LOW mended, and the wait for the stop at 30 s: GO

*31 December, 08:29 to 08:50 UTC. One commit over `m3-valve-waits`, on the round's 24; three scripts and `docs/testing.md`. Every line read. The application in its window under Xvfb, one run a row, the machine's other cores busy.*

- **As filed, green:** `valve-edits` 78 checks, twice; `first-launch` 15; `first-stage` cold 13. Green on a stale cam map and on the turbo window's (`valve-edits`).
- **Each new wait can fail,** the edit taken away with its own "sent" and "held" checks:

| Taken away | Red at |
|---|---|
| `valve-edits`: the change to 400; to 250; both | 43; 106, 111; 43, 104 |
| the limiter at 370; at 290 | 42, 43; 110 |
| the limiter raised to 440, first; second | 47, 48; 114, 116 |
| **the stop itself (the key never held)** | **87, 91: "engine.state == 0 within 30 s, and it is 2 after 30.02 s"** |
| `first-launch`: the change to 400; the raise | 23; 27, 28 |
| `first-stage` cold: the change to 400 | 22 |

- **The 30 s hides nothing:** it is a wait on the state, it ends when the state comes, and an engine that never stops is red twice.
- **M3's two places to look:** the raise stands at a later time than its checks in all three scripts, both times. The narrow margin (3,621 rpm cold for a change at 3,820) held in my cold run; I have one.
- **LOW, a thing to know:** the bands stand on the file's own change, 324.6 rad/s, lying between 290 and 370. Moved outside them (N4 may move it for the turbo four), one of the two rows would pass without its edit again, and silently. A check of the file's figure at the script's head (`expect param valve.stageSpeed > 300`, `< 360`) would say so. Not for the round.

**Not run:** the round's later patches under it, `two-stage-cams` (unchanged), the whole window set, macOS, Windows.

## 86. The turbo window's landing edition, the whole stack: GO WITH three conditions

*31 December, 05:46 to 08:53 UTC. N4's files of `n4.md` section 40 by plain `git am` over 1d41b0ad: the diesels' three, N2's five (the fifth as `n2-scroll-feed-apply-on-n4` 80233037), `n4-feed-second-house`, `n4-one-collector-case` 3e3a5a03, `n4-turbo-builds` f9d2077f, `n4-four-housing-45` ee405322, `n4-vee-size-80` 408e44db, `n4-first-held-figures-45` aea680c0; then the values bake by `cams.py`, my own. READ AS CODE AND LANDING STEPS: the four's housing, its stage's speed and the three's turbo are still moving.*

**The code: GO. The conditions:**

1. **The four on 0.45 breaks `calibration.boost.rest` (`GateTest:82`):** back pressure over boost at 6500 rpm 1.71 for a bound of 1.70 (today 1.65; N2's five on today's content 1.62; A/R 0.50 1.64). Not the bake's doing. The lead has ruled that the bound stays; N4 has it.
2. **`calibration.boost.gate` fails unheard, on 0.45 and on 0.50 (`GateTest:130` to `:132`):** it is marked `[!mayfail]`. Its 18 mm gate, too small today (219 kPa, 173 with the cut), holds 106 kPa under N2's law, and the over-boost cut never acts. No fault of the law; the case has lost its subject. At 12 mm, on 0.45: 255 kPa without the cut, 223 with it, all green, and the mark can go. **I missed this in sections 80 and 81: it is red with N2's five alone.**
3. **A nightly case fails, on both housings (`EngineTest:1019`): the predicted point against a 90 s hold,** the four at 6000 rpm, bound 1.5 %: **+2.1 % on 0.45 (286.9 for 281.0), +2.9 % on 0.50;** today -0.1, N2's five on today's content -0.1. So it is the four's new content. The hold is the steady one: 280 to 281 N m from 10 s to 140 s, no knock, the boost held. **It is the prediction that is off, not the engine;** the cause is below, found after this verdict was sent. Not to be loosened. N4 had not run it.

**The landing steps**
- **All four choices go on plainly. Diesels first or N2's five first: one tree** (e054f2e9). `sim` 5cba88a8 in all.
- **`n2-scroll-feed-apply-on-n4` is N2's fifth to the character** in every changed line, and N4's loop is whole beside it.
- **The content is what the page names and nothing else,** by every field of every changed file: the pipes of seven builds, the scrolls, A/R and efficiency of the four and the six, the four's gate, the vee's size, the flat-plane's pairs and efficiency. `generate.py` gives the files back exactly, all four choices.
- **Bake:** 31 of 31 idle before and after. `host.sim.bakes` and `ui.build` green on it. "Try first" held at 1503 and 1796 rpm (375.8 for 374.8) holds on my bake as on N4's: two bakes.
- **The default tier, 1102 of 1104:** condition 1, and G's stated lengths (`EngineTest:867`, `:934`), whose mend stands in the next `sim` window. Nightlies: boost, the boost calibration's, nine diesel: green; the engine dyno's, four of five.

**The pickup floored near 1600 rpm: A NAMED PRICE, NOT A NO-GO.** Three moments a speed, floored from a shut pedal, 0.1 s means; over its settled boost:

| rpm | today | N2's five | the stack |
|---|---|---|---|
| 1550 | 4 to 5 % | 3 to 4 % | **12 to 13 %** |
| 1600 | 5 % | 4 to 5 % | **11 %; the air turns back once, 0.06 s, at 8 s; today never** |
| 1650; 1700 | 5 to 6; 6 to 7 | 5; 6 | **8; 7 to 8** |
| 1800 | 6 to 7 | 6 to 7 | 4 to 5 |

- It is wider than the one speed N4 names, and is the three's, with or without N2's. Inside the 16 % bar; later inside 5 %. My peaks are above N4's 7.1 % at 1600; how the engine is warmed and what counts as settled differ, and I have not taken it apart.
- For it: at 1600 2 % more torque from 2 to 5 s and the same after; at 1500, where today flutters as long as I held it, the stack is quiet after one short burst in two moments of three; the 2.0 at 3000 10 % over for 19.

**The automatics' lock-up,** own box, from 70, 100 and 140 km/h, pedal 0.8, 0.89 and 1 (0.05 s means): **none makes more than `lockCap` holds.** V6 pickup 640 N m of 648 (today 633), in ninth at 0.8 it slips 3.8 rad/s, over 2 for 4.2 s (today 3.3 and 2.9 s). Hot vee 724 of 808, either size. Pickup diesel 1065 of 1463. D's line is wanted for the V6, this window or not.

**The five `[!mayfail]` cases, each run by itself:**

| | 1d41b0ad | the stack |
|---|---|---|
| `GateTest:107`, the over-boost cut | passes | **fails** |
| `LayoutTest:142`, the vanes' back-pressure limit | passes | passes |
| `RedlineTest:130`, the diesels' redlines | passes | passes |
| `IntegratedTest:91`, H6 (5.78 degrees for 6 to 12) | fails | fails, the same |
| `IntegratedTest:131`, H7 | fails | fails, the same |

**My breaks** (`boost`, `calib-boost`, `diesel`, the host's dyno cases, all without nightlies, on the baked stack):

| Break | What fails |
|---|---|
| N2's line lost where the two files meet | `TurboTest:440`, `:441` |
| N4's place for the vanes lost (`base` 0) | nine lines more in `GateTest`, `GovernorTest`, `TurboTest` |
| One turbo never fed as one | `ScrollTest:80`, `:81`; `TurboTest:440`, `:441` |
| The four at A/R 0.9 | `EngineTest:1078` |
| **The flat-plane's two scrolls on one collector again; its cylinders paired wrongly** | **NO TEST FAILS** |
| **The vee's turbos at 1.0 again; the six at A/R 0.9** | **NO TEST FAILS** |
| **The four on its old long pipes; the V6's at a tenth** | **NO TEST FAILS** |

- **MEDIUM, a card, worth having with the content:** the half turbine N2 found stood in four shipped builds unseen, and the first of these puts it back in one, unseen. A case that opens every shipped build with twin scrolls and asks that bit 256 is not set would hold it. The others are figures of choice: LOW.
- **LOW:** M3's window scripts stand on the four's stage changing between 290 and 370 rad/s. If `valve.stageSpeed` moves out of that, one of their checks goes quiet (section 85).

**Not run:** the tier on 0.50 or on the vee at 0.75 (N4 ran 0.50 with 0.80); the census; the sound, and nobody has listened; the flutter's rows on the petrols (N4's and VER-E's); the stack on the next `sim` window's patches; macOS, Windows.

### After the verdict: the content that replaced mine, and condition 3's cause (to 09:07 UTC)

- **I read `n4-turbo-builds` f9d2077f; it had been replaced at 06:28 by `n4-turbo-builds-2` 615c8e38,** and the four's housing by `n4-four-housing-47` 46f2a0f9; I saw it only when I filed. Applied since, with the vee at 0.80 and `n4-first-held-figures-47` 4e125ed6: plain, `sim` 5cba88a8, `content` 887a7f2b, `generate.py` gives the files back. Against what I ran, only this moved: the three on today's pipes with its turbine at A/R 0.41, the four at 0.47. **Condition 1 is met at 0.47: 1.68** (tables not baked). The tier on it is N4's, not mine.
- **Condition 3 on it: +4.5 %** (296.5 predicted, 283.7 held). By taking the four's changes back one at a time: with today's gate for the 22.3 mm one, +0.2 %; the pipes, the A/R and the scroll leave it at 3.4 to 5.0 %; the efficiency at 2.4.
- **But the gate only turns a coin that is there today.** The predictor takes a point as settled after some 17 to 20 cycles, with the boost still away from where a hold leaves it, 85 kPa at 5982 rpm. Its fourteen points from 5781 to 6303 rpm, today: 78 to 95 kPa and up to 3 % from one point to the next (287.8 at 6062 rpm, 279.9 at 6102, 283.8 at 6142). On the stack: the same, 80 to 99 kPa. Held 15 s the same engine draws a smooth line, 295.9 falling to 276.8. The case reads ONE point, and today's happens to fall right.
- **So it is the predictor's, older than this window, and neither N2's nor N4's fault.** On the stack its points stand up to 3 % over the hold, most of them over. What a person sees: a ripple of 2 to 3 % on the four's curve near its top, today too. JUDGEMENT: the mend is the predictor's test of "settled" asking the boost as well, or the case reading several points; a ruling is wanted, for the red stands in the night until then.

## 87. `n4-marks-off` (`7dd79824…`): two `[!mayfail]` marks come off: GO

*31 December, 10:55 to 10:59 UTC. Tests and their comments only; every line read. Plain over 1d41b0ad and over the turbo window's 17. The two cases run; not the whole tier.*

- **Green** on 1d41b0ad and on the turbo stack, unmarked. No warning, lint ok (756).
- **They speak now, each break red:** the vanes' limit gone, `LayoutTest:180`, on both trees; the limit 15 % loose, `:180`; the limit always in, `:179`; a governed engine's redline not held to its high idle, `RedlineTest:145`.
- **LOW:** the new comment's "without it 3.23 for its 1.5" is today's; on the turbo window it is **1.92**. Still over the 1.5, with much less room, and the comment is then stale.
- **Not run:** the twenty runs (N4's; I have four of the redline's and five of the vanes', all alike), H6 and H7, whose marks and code are untouched, macOS, Windows.

## 88. N4's three for the turbo window, and the whole tier on the owner's edition: GO for the three

*31 December, 10:42 to 12:25 UTC. `n4-vee-one-scroll` c4e52cc4, `n4-over-boost-gate` b205ca1e, `n4-twin-scroll-case` c1cd0c64, plain over the 14 with the four at 0.47, the vee at 0.80 and the three at 0.41 (615c8e38): `sim` 5cba88a8, `content` 2c648b96, `tests` b569a697. Every line read. Then my own bake.*

**The edition:** no warning, lint ok (757); 31 of 31 idle before and after the bake. **The whole default tier: 1103 of 1104,** red G's stated lengths alone (`EngineTest:867`, `:934`). So section 86's conditions 1 and 2 are met on the baked tree: the back pressure's case and the over-boost cut's green, the second unmarked. Nightlies: boost, the boost calibration's, nine diesel: green.

**The vee said as a single scroll: the engine is the same.** On my baked file, twin asked against single, floored at 2500 and at 5500 rpm for 12 s and at idle for 8: torque, boost, shaft and the turbo's state equal in every printed figure and in 3 s of trace a block of 64 samples. The sound's files I did not compare; N4 did.

| Break | What fails |
|---|---|
| The flat-plane's scrolls on one collector, both banks; one bank | `ScrollTest:142`, each |
| The vee asked for twin scrolls again | `ScrollTest:142` |
| No build asks for them any more | `ScrollTest:144` |
| The over-boost cut never cutting | `GateTest:130`, `:131` |
| **The flat-plane's cylinders paired wrongly, both scrolls fed** | **NO TEST FAILS** |
| **The cut after 2.9 s for 1 s** | **NO TEST FAILS** (230 kPa, 374 N m for 213 and 336) |
| **The cut once in never let go** | **NO TEST FAILS** (57 kPa and -48 N m: the engine dead at full pedal) |

- The case guards ONE build today, the flat-plane, the last that asks for twin scrolls. It finds its builds, so the next is held too.
- **LOW, a card:** the cut that never lets go. One line would hold it: that with the cut the engine still pulls (torque over 0). Older than this patch. The pairing and the second's delay: LOW, nothing to do.

**CONDITION 3 STANDS, AND A SECOND NIGHTLY CASE IS RED WITH IT ON THIS EDITION: `EngineTest:731`,** the predicted points against the settled steps, the four at 5184 rpm: 330.1 N m predicted, 319.2 held (+3.4 %, for 3 % of the peak). Red on 0.47 baked and unbaked; green on 0.45, on N2's five and on 1d41b0ad. `EngineTest:1019` with it: +3.1 % (293.0 for 284.2). Both are the predicted curve over the held one on the same engine near its top. JUDGEMENT: the one cause of section 86's end, the predictor settled before the boost is; I have not traced this second point. **N4's mend of the predictor is to turn both green, neither bound moved.**

**Not run:** the census; the sound, and no one has listened; the stack on the next `sim` window's patches; macOS, Windows.

## 89. `n4-inlet-pulse` (`b975b915…`): the inlet's pulsing handed out apart: GO

*31 December, 12:26 to 12:34 UTC. Four lines in `sim/boost/machine.fm`, all read, with `sound.fm` and what calls them. Plain over 1d41b0ad (`sim` fcc0fedd) and over the turbo window's 17 (`sim` f9a0f75d).*

- **It changes no sound: 166 builds hashed, none moves, on either tree** (the turbo window's on my baked content). The hash can see it: the inlet's pulsing made 1 % louder in `sound.fm` moves 30.
- **What it hands out is the pulsing alone (READ):** `snd.inLp2`, the inlet's flow by its rate of change through the two low-passes, taken before the rush and the recirculating valve's hiss are added to `inlet`; the whistle is added after, in `outInlet`; the open valve's and the purge's hiss are `vent`, the bang its own. It is set and cleared wherever `outInlet` is, all three places.
- **LOW, for L's reader:** it is the FLOW through the filter, whatever moves it. A recirculating valve that opens, and a compressor that surges, change that flow, and their thump is in it, as it is in `outInlet` today. The noise of the valve is not.
- **No case holds it:** nothing reads the field yet. L's file over it should bring one (that `outInlet` with the rush and the whistle at nothing is the pulse).
- `n4.md` section 49 says by a ruling of 12:23 that it does not land in this window but waits for N1's box; my GO is for the file, whenever it lands.

**Not run:** the whole tier (lint ok, 757); `l-one-intake-voice` over it, VER-G's.

## 90. `n4-predict-settled` (`40c09cd3…`): a turbo's point waits for its boost: GO, and section 86's third condition met

*31 December, 17:04 to 19:03 UTC. Over the turbo window's 17 on the owner's edition, plain: `host` be6db1cf, `ui` ffc27123, `tests` 40e5b4a6. Every line read, in both forms; the second (40c09cd3) differs in the two bake versions, a helper and words. Then my own bake with it.*

- **Built** without a warning, lint ok (757); 31 of 31 idle. **The whole default tier on my bake: 1103 of 1104,** G's stated lengths alone. **The engine's nightlies of the host: 19 of 19, `EngineTest:1019` and `:731` green, no bound moved.** The four at 6000 rpm +0.24 % (+3.1 without), the twin rotor at 7700 -0.70 % (-1.75).
- **A second hand on the rule, at 30 speeds of my own choosing on six petrol turbos, against a 90 s hold:** called settled and more than 1.5 % off: **3 without it, 0 with it.** The three are the rotary's, 4600, 6900 and 7500 rpm: 1.6 to 3.6 % low, now 0.6. No point that was right is now wrong; the most any lost is 0.2 %. The one-litre three at 2700 stays 3 % over, and is said not to have settled, before and after.
- **The cells it moves, on my bake as on N4's:** nine builds, the same nine; 19 are the same to the digit. The four's knock limit by up to 4.1 degrees, the vee's 2.9, the flat-plane's 1.0, the rest under 0.4; the cam maps in 2 to 6 cells by up to 10 degrees. So it lands with P's bake and not without, as N4 says.

| Break (on the first form; the rule is the same) | What fails |
|---|---|
| The rule off | `EngineTest:731`, `:1022` |
| Ten times as loose; a rising boost alone asked | `:1022`, each |
| No longer time for a boost that drifts | `:1021`, `:1022` |
| The drift's sign turned; never given | `:1051`, each, by day |
| The trace's flags turned | `DynoUnsteadyTests:52`, `:53`, by day |
| A supercharger asked too | NO TEST FAILS: time alone, LOW |
| The two new options out of the curve's key | NO TEST FAILS: nobody changes them in a run, LOW |

- **LOW:** by day nothing holds the rule itself: only its sign. The nights do.
- READ: the price is N4's own table, a quarter more engine time over the shipped turbo curves; I did not time it. C reads it as the predictor's owner.

**Not run:** the diesels against a hold (N4: two states and surges stay), macOS, Windows.

## 91. `n4-gate-stroke` (`fda2beba…`): a wastegate wide open 45 kPa over its spring, for 30: GO WITH one thing

*31 December, 20:29 to 22:09 UTC. Over the 17 on the owner's edition and `n4-predict-settled`: plain, `sim` f58b3404. Every line read. Then my own bake with it.*

**The one thing: it lands with the four's spring softened.** At 45 the four stops following its own boost target above some 6,200 rpm: the duty is 0 there and the spring alone holds more than the taper asks. Held 25 s, kPa:

| rpm | asked | 30, today's | 45 | 35 | 40 | **45, the four's spring at 45 for 60** |
|---|---|---|---|---|---|---|
| 6000 | 85 | 85 | 85 | - | - | **85** |
| 6300 | 79 | 79 | 84 | 79 | 81 | **79** |
| 6500 | 75 | 75 | 85 | 77 | 81 | **75** |
| 6700 | 73 | 74 | 85 | 78 | 82 | **73** |

- So the four's 5 % of torque at the top was boost nobody asked for. N4 agrees and has the cure in trial (`wip-n4-four-spring-45-NOT-FILED` 9ab458f8, content and a case). Read and run here: the case passes; at 1700, 1900, 2500 and 4000 rpm nothing moves by more than 0.7 N m; back pressure at 6500 1.67. **When it is filed as it stands my GO is for the two together;** the tables want the bake once more.
- **The kei: THE LEAD'S.** It stands 5 kPa higher at the top (19 to 24); N4: over its target before and more so now, its spring already the least the field takes. The rotary 3 to 4 kPa higher, up to 3.9 % of torque, under its target (N4's word for the target).
- The six, the five, the V6, the boxer, the flat-plane, the three and the vee: as they were within 0.2 kPa and 0.3 N m, at four speeds each from 0.62 of the limiter up.

**What it is for, it does:** the vee at 0.75 swings by 38 and 39 kPa at 5500 and 5800 rpm on my tables at 30, by 1 at 45; the owner's 0.80 at 6500 by 9, then 1.
- **The width is not singled out by the case:** 35, 40 and 60 cure the hunt as well (100 breaks the four's back pressure, `GateTest:82`). So 45 rests on its sources. By extracts of a search, as N4's: 9 to 15 psi (a Mustang), 7 to 14 or 15 (a K03), 7 to 12 (a maker's 8 psi spring), 4 to 14 (a guide to BorgWarner's EFR): 34 to 69 kPa. 45 is inside, and no page of any was read.

**The whole default tier on my bake: 1103 of 1104,** G's stated lengths alone; 31 of 31 idle; nightlies: boost, the boost calibration's, nine diesel, the host engine's 19 of 19 (`:1019`: the four +0.1 %, the rotary -0.7).

## 92. `n4-three-breaks` (`412c2335…`): section 88's three unseen breaks: GO

*31 December, 21:11 to 22:09 UTC. Tests only, plain over section 91's tree; every line read. The two cases and their neighbours run, not the whole tier (N4's: 1101 of 1104, the unbaked three).*

| Break | What fails |
|---|---|
| The over-boost cut never let go | `GateTest:183`, `:184`, `:187` |
| It comes after 2.9 s; after 0.5 | `:186`, and `:130`; `:185` |
| The flat-plane's cylinders paired 1-2 and 3-4; 1-3 and 2-4 | `ScrollTest:188`, each |
| The cut let go at 60 % of its level, or at 98, for 85 | **NO TEST FAILS:** LOW, the boost falls through all three within a block of the reading |

- **LOW:** the pairs' bound is 240 degrees and a straight six's threes fire exactly 240 apart: a build that ships so stands on the bound to the last digit. None does today.

## 93. `ie3-bank-drag` (`75d89375…`): a bank's angle moved carries its cylinders' revolutions: GO WITH one thing

*31 December, 21:40 to 22:42 UTC. On main `0429792f` with H2's six and `ie3-layout-5` under it; it lies plain. Every line read. Built whole, 0 warnings; lint 0; `ui`'s day tier 505 of 505. Not run: its 30 nightlies (IE-3's: 30 of 30), the page by eye (VER-G's).*

**The one thing. MEDIUM, MEASURED: a pin moved in the page's TABLE carries nothing.** IE-3's page says "a bank's angle or a pin moved (dragged, wheeled, stepped by the keys or a controller)". The whole page has the pins in a table (`MapEdit`), which writes by itself and not through the inspector's new call. V8 crossplane, pin 1 from 45:

| Pin 1 moved | Its revolution | It fires at | Least gap |
|---|---|---|---|
| In the table, dragged to 52.2 | 0, not carried | 352.8 (should be 712.8) | **7.2** |
| In the table, a controller's step to 48.6 | 0, not carried | 356.4 | **3.6** |
| As a row on one cylinder's page, dragged to 105, and wheeled to 48.6 | 1, carried | 660.0; 716.4 | right |

It is no worse than before the patch, and the new amber line would speak. So: the table told too, or the words narrowed and it stands a Known. The lead's.

**What was asked**

- **(1) Who hears it, and the other pages.** Two inspectors are listened to: every page of rows, and the part card's list. Both hand it to the workspace shown; the engine's alone does anything. The eight pages of two builds, their visible values wheeled, dragged, and dragged out and home, before and after: document, steps of undo, redo, to the bit the same (16 hashes of 16; the banks and pins left out).
- **(2) The law of `stands.roll`.** Read: every field compared exactly, the companions' values too, asked of the document as it was. For any field but an angle it is as strict as it was. Both ways, by my hand: a bank's move also writing a place: `PageStandsTests:705`; any other field's doing it: `:705`, `:151`, `:161`, `:724`; the revolution not carried: `:705`; carried to the wrong value: `:705`. It asks the product's own function what should go along; that function is held by `BankDragTests:102`.
- **(3) Undo and redo.** Both banks, 20 ways of the hand each: always one undo to the saved bytes and the same step, redo right, no empty step left.
- **(4) Faster than the frames.** 40 moves with no frame between, one jump, nine times there and back, twelve notches with and without frames: the same revolutions for the same angle, each time.
- **The rule itself:** 42,000 random moves over every layout with revolutions set by hand between: 8,503 carried, 0 wrong, worst 0.0001 degrees.

| Break | What fails |
|---|---|
| Rows not listened to | `BankDragTests:149`, `:167`, `:180`; `PageStandsTests:705` |
| A value typed carries too | `BankDragTests:195`; `InspectTests:1736` |
| Told of a move that moved nothing | `InspectTests:1723` |
| A drag written round the call | `BankDragTests:180` |
| The turn crossed once at most | `BankDragTests:102`, `:107`, `:113` and four more |
| Pins carry nothing | `BankDragTests:102` alone: the function; no case moves a pin through a page |
| The part card's list not listened to | **NO TEST FAILS:** LOW |

*Two of my first breaks showed nothing and were my own fault: one wrote a revolution there and back over eight notches, the other sat on a value no roll starts from. Made again, both are red (above).*

## 94. `n4-four-spring-45` (`9ab458f8…`): the turbo four's spring at 45 kPa for 60: GO, and section 91's condition met

*31 December, 22:42, to 1 January 2027, 00:04 UTC. Over the window's 17 and `n4-gate-stroke`; the filed file is the trial's, line for line. Every line read. Baked whole by me, then the whole default tier: **1103 of 1104**, G's stated lengths alone; idle 31 of 31; lint 0.*

Held 30 s, then 6 s read, each side on its own bake:

| rpm | Asked, kPa | Spring 60: kPa, N m | **Spring 45: kPa, N m** |
|---|---|---|---|
| 1800 | | 68.0, 305 | 68.7, 305 |
| 2571, 3357, 4500 | 120 | 120, 383 / 346 / 353 | 120, 385 / 348 / 355 |
| 6000 | | 85.1, 284 | 85.1, 284 |
| 6300 | 79 | 83.8, 282 | **79.0, 276** |
| 6500 | 75 | 84.4, 287 | **75.1, 276** |
| 6700 | 73 | 85.0, 287 | **73.1, 273** |

Before the turbine at 6700 stand 292 kPa for 313.

**The bake moves the four alone.** Its cam's 5 degrees from 3131 rpm up at the two upper loads go to 0, and its knock limit at 3357 from some 3 degrees to 0 at middle loads: the tie N4 told of (its section 51), fallen the other way; worth 2 to 3 N m, upwards.

| Break | What fails |
|---|---|
| The spring at 52 | `GateTest:598` (6700) |
| The spring at 10 | `:239` |
| The spring at 35 | **NO TEST FAILS,** and nothing is wrong: 79 / 75 / 73 |
| The stroke back at 30 under it | `:579`, `:580`, twice each: the vee's |
| `first.json` or the turbo part left at 60 | **NO TEST FAILS** of the 25 I chose by name: LOW. `generate.py` writes them; nothing holds them to it. Here all five agree |

- **Seen beside it, LOW, old:** the four's boost moves by 14 kPa at 5600 and 9 at 5714 within 6 s of a hold, the same at a stroke of 30 and at either spring. Not this patch's and not the stroke's cure. For N4.

## 95. `ie3-bank-drag-2` (`9ef4ccc1…`) and `ie3-pin-table-carry` (`bbd9a367…`): GO each; section 93's one thing is mended

*1 January 2027, 01:15 to 01:57 UTC. Laid by plain `git am` over P's window to 20a (its 24 files, `sim` `9ed65767`, as P's). Every line read. Built whole, 0 warnings; lint 0; `ui`'s day tier 508 of 508. Its night is IE-3's (30 of 30); the simulator's own tests not run, no line of theirs is touched.*

**My own V8, pin 1 in the TABLE from 45** (section 93's hand, the same program):

| Pin 1 moved | Before | **Now** |
|---|---|---|
| Dragged to 52.2 | revolution 0; least gap 7.2 | **1; fires at 712.8; least gap 82.8** |
| A controller's step to 48.6 | 0; 3.6 | **1; 716.4; 86.4** |

One undo each to the saved bytes and the same step. Every cell of the table dragged over the page, all sixteen: each cylinder's firing moved by the drag alone; the cells past the eighth move no cylinder.

**Every other table, with the word unset or set** (the lead's question: is there a case? `page.array.moved` holds one made-up table, with and without). By my hand, before against after, every page of cells of every workspace, three builds, each dragged up and down, typed, stepped, dragged out and home: 135 hands, 69 of which moved something: 130 the same to the bit, steps of undo too. The five that differ are the pins' table, by design. The rows: 16 hashes of 16 the same.

**Read.** The kit learns nothing of cranks: a function of a field's index and the value it had. `fieldWidget()`'s new argument is last, with a default; the frame now gives the same widget the page gave itself (`Binding.cpp:807`), and the word. A row's `move()` now always opens its own gesture, and a typed number and the accessibility go through it; a default does not.

| Break | What fails |
|---|---|
| The table tells the value it has, not the one it had; or the cell's number for the field's | `BankDragTests:385`, `BindTests:405`, `:422` |
| It tells of the first cell only | `BindTests:422` |
| Typed in the table without its gesture | `BankDragTests:387`, `BindTests:424` |
| The accessibility past the one road | `InspectTests:1709`, `:1739` |
| A number typed on a row past it | `BankDragTests:194`, `:211`, `:305`; `InspectTests:1728`; `PageStandsTests:691` |
| A companion moved unasked, on any other field | `PageStandsTests:691`, `:743`; `BankDragTests:247` |
| A pin carries nothing | `BankDragTests:106`, `:309`, `:347`, `:385` (only `:102` before) |

Section 93's two LOWs (the part card, a pin moved through a page) have their cases.

## 96. `iex-near-on-map` (`91def7ff…`): AIR's two names in a running engine: GO, one LOW

*1 January 2027, 02:18 to 02:32 UTC. Tests only, one file; every line read; plain by `git am` over P's window to 20c, whose `main` has both `iex-air-named`. The case and its nightly sister run; the whole tier not (IE-X's: 1127 of 1127).*

**Is it stricter than the count it replaces?** The same break under the old form and the new, by my hand:

| Break | The old count | **Now** |
|---|---|---|
| A name lost within 12 px of the map's right edge, the point on the map | green | **`:796`, 6 frames of 62** |
| The engine only idles | green | **`:802`** |
| A third of the pedal: the rotary's second turbo never moves | green | **`:802`, 1.6 px** |
| No name past the map's edge | `:770`, 64 frames; `:772` | `:804`, the vee's one frame |
| The first point's name lost, IT on the map, while the second is past the edge | `:770`, 72 frames for over 75 | **NO TEST FAILS** |
| Held at 1500 or at 4000 rpm, or the pull 1.5 s long | green | green: the blips carry the points along |

- **Yes, for what it says:** both points on the map, both names, every frame. The old form let a name go there in some frames (the first row).
- **LOW: one point on the map and the other past its edge is now held by nothing.** The old form caught it by luck, 3 frames under its bound. The page is right there today. The same line said of each point by itself would hold it. For IE-X's next touch; it need not hold the window.
- **The floors have room and bite.** On P's window 62 frames for 20. Green over the turbo window's `sim` and baked content (17, the stroke, the four's spring), as shipped and the displacement moved by -3, 2 and 4 hundred-thousandths. 100 px lies between an idle (55 at the most, the vee) and a drive (297 at the least, IE-X's).
- IE-X's caution stands: without the two `iex-air-named` a red at `:796` is the page's. Both are in `main`.

## 97. `b-garage-unsettled` v2 (`f3c6da96…`): GARAGE rings a point not settled: GO; its cases hold less than they say

*1 January 2027, 01:02 to 02:54 UTC; v1 (`a4809740…`) read and run first. Plain by `git am` over `n4-predict-settled` on `fd9b542a`, B's tree to the hash. Every line read, `GarageWorkspace.cpp`'s too. Built whole with the application, 0 warnings; lint 0; the garage's and the frames' 37 entries 37 of 37; its own cases. The whole tier is B's (1121 of 1122, the bake's key).*

**v1's fault, MEDIUM, found here and mended:** the words ran out of the plot and over WHAT DIFFERS with shipped names (the turbo four and the kei, at 1440; the four's line alone at 1100). Now a line a build, the name cut, the phrase whole. Looked at, at 900 and 1100, with four pairs of names: inside the plot each time.

**What was asked**

- **The ring and the words.** There is ONE compare plot, torque and power on it, both builds: the ring goes on the torque curve alone, as DYNO's does. The pictures, made by me: three rings where the three flags are, the curve running on through; each phrase right at its point, beside the ring, no figure.
- **A curve with nothing unsettled, to the pixel:** three widths, the cursor off and at five places, with no flag, with a ripple, with a forced point: 54 frames the same as before. (That is the old drawing beside the new, not a golden.)
- **The accessibility** says the whole names and phrases, and nothing at a settled point.
- **Can it show early? READ:** it does not compile without N4's file. With it, it needs no bake: it reads the predictor's flags, so rings show as soon as both are in. Nothing wrong in that; but the bake is not what holds it back.
- A limiter's point is silent. A forced point has DYNO's ring and none here: meant, B says, and its page now does.

| Break (on v2) | What fails |
|---|---|
| The words kept from the accessibility (v1) | `GarageUnsettledTest:152` to `:156` |
| The wrong build's name (v1) | `:154` |
| **The words not drawn at all** | **NO TEST FAILS:** the new case counts any text the cursor brings |
| Both lines at one height, one over the other | **NO TEST FAILS** |
| The ring on the power curve; at the next point; not dashed | **NO TEST FAILS**, each: rings are counted, not placed |
| The limiter's point marked; a forced one marked | **NO TEST FAILS**, each |
| The cursor's reach three steps for 0.6 | **NO TEST FAILS** |

- **MEDIUM, for the cases and not the page:** what a person sees here (the words drawn, where the ring stands) is held by nothing but these pictures. For B's next touch.
- **LOW:** a build beside its own copy reads the same in both lines at 1100, for the names are cut alike. Each line in its curve's ink would tell them apart.
- **LOW, old, not B's:** the plot's readout lies over its own title at 1100, and COMPARING's second name runs out of its bar.

## 98. `iex-near-on-map-v2` (`b18a860d…`), in the place of section 96's: GO; one LOW

*1 January 2027, 03:00 to 03:11 UTC. Tests only, one file; every line read; plain by `git am` over P's window to 20c. The two cases run, not the whole tier (IE-X's: 1127 of 1127).*

**Section 96's LOW is cured.** Each point is held by itself, and `.named` has a sweep: one point past the edge, the other at every fourth px of the map.

| Break | Before (v1) | **Now** |
|---|---|---|
| The first's name lost while the second is past the edge; the second's while the first is | nothing | **`:712`, 2378 places; and `:837`, 228 frames of 298** |
| No name in the map's top third | nothing | **`:696`, `:712`** |
| The rings round a point less the last | not tried | `:691`, `:696`, `:712` |
| Within 12 px of the right edge; idling; a third of the pedal | red | red: `:837`; `:839`; `:839` |
| The two names changed over | not tried | `:830`, `:837`, `:843` |

**LOW, MEASURED: it can be red where the page is right.** I ended the pull after 1.5 s: the hot vee surges, its second point goes back over the card's left edge, and for one frame its disc is cut there, 6 px wide for 13. The case takes that for no point, stops reading, and says the first has no name. The name is drawn, where it should be.
- **Not in the drives as they ship:** no cut disc in any frame over eight nudges, on P's window and on the turbo window's `sim` and bake: 16 runs, all green.
- It is a coin of the sort this file was written to end, if a later engine surges there. A cut disc let by would mend it. Nothing to wait for.

## 99. `n4-outlet-heat` (`bccda863…`) and `n4-parts-agree` (`c202155e…`): GO each

*1 January 2027, 01:57 to 03:45 UTC. Plain over the 17, `n4-gate-stroke` and `n4-four-spring-45`. Every line read. Baked whole by me (idle 31 of 31), then the whole default tier: **1103 of 1105**: G's stated lengths, and `ui.build.overprint` `:674`, 75 frames for over 75: the coin `iex-near-on-map` ends (green there on this window's `sim`, section 98). Lint 0. NOT listened to; nightlies not run.*

**`n4-outlet-heat`.** READ: the temperature that gas drawn back has is now that of what last blew out, by mass over the outflow alone; what the pipe takes is the net, as before, and the one use of the temperature is the density of the gas drawn back. Right, and the least change that is.

- **Who moves.** 165 builds started, idled and floored, the sound hashed, before and after on one content: 160 the same to the bit. The five: the flat-plane, the rotary, and three of the combination tests with two turbos on one side. A twin with a turbo a bank (the six) does not: its held figures are the same to the last digit too.
- **Held, each side on its own bake,** 1000 to 7000: the flat-plane's boost within 0.1 kPa, torque within 0.4 % (743 to 740 at 5000, the most); the rotary's within 0.3 kPa and 0.5 % (299 to 297 at 6000).
- **The bake moves those two alone:** the flat-plane's knock limit 22 cells by 0.41 degrees at the most and four cells of its cam by 5; the rotary's 15 cells, one by 7.2 (N4's section 51 found a cell of its that is a tie). Every other table the same, its key apart.

| Break | What fails |
|---|---|
| The temperature never written; the outside's for it | `TurboTest:539`, each |
| The wheel's work left in the gas that blew out | **NO TEST FAILS:** LOW, the case's bound has room for it |
| The side's net mass counted over the outflow alone | **NO TEST FAILS** in the default tier's boost cases: LOW; it feeds a count and no gas |

**`n4-parts-agree`.** It closes section 94's LOW.

| Break | What fails |
|---|---|
| A supercharger part's target; a turbo part's kind gone; a field more in an engine part | `PartsTest:38`, each |
| One cell of `first.json`'s knock table | `:43` |
| The four's engine part with another bore; its tune part with another knock cell | **NO TEST FAILS:** it holds the boost alone, as it says |

## 100. `iex-near-on-map-v3` (`42b1a3fa…`), in the place of section 98's: GO, nothing open

*1 January 2027, 03:49 to 03:58 UTC. Tests only, one file; every line read; plain by `git am` over P's window to 20c. The two cases run, not the whole tier (IE-X's: 1127 of 1127).*

**The false red is gone.** A point is known by its own radius and middle, which the card's edge leaves alone. My pull ended at frame 240, red under v2 (`:837`), is green.

**Looked for another, by my hand:** the pull let go at every eighth frame from 160 to 440, for the hot vee, the rotary on its own map and the flat-plane, on P's window and on the turbo window's `sim` and bake (with `n4-outlet-heat`): 216 drives. Not one name said to be left out. The only reds are the rotary's let go by 200 (208 on the turbo window), its second point under 100 px along: a drive that shows nothing, as the line is there to say.

**The line taken out, `nameless == 0`: rightly.** Each point's own line says more, but for a ratio from 0.9 to 1, just under the map's foot, where a name may go.

Breaks made again on v3: the first's name alone lost with the second past the edge `:727`; the second's with the first `:727`, `:845`; the names changed over `:838`, `:845`, `:849`; none in the top third `:706`, `:727`; none within 12 px of the right edge `:706`, `:727`, `:845`.

## 101. `n4-diesel-110-kw-v2` (`3fec63d8…`): the 2.0 diesel at its maker's power: GO WITH its words on the pull narrowed

*1 January 2027, 03:40 to 04:29 UTC; the first form read and run before it (`4e7e2013…`, tier 1103 of 1104). Over the 17, the stroke, the four's spring, `n4-outlet-heat` and `n4-parts-agree`, on my bake of those. Every line read. The whole default tier: **1103 of 1105**: G's stated lengths and the old `ui.build.overprint` coin, as without it. Lint 0; both generators write the files as they stand. NOT run on the second form: the nightlies (the first's: the diesel's nine and the boost calibration's green). NOT listened to.*

**The one thing. MEDIUM, MEASURED: the pull is still a coin, from another start.** `generate.py` says that at a stop of 0.225 to 0.235 "it goes one way at every rate from 150 to 800", and the case is named "pulls the same way every time". That holds floored at 1200 and below. Floored 12 s, drawn up at 150 rpm a second, seven strokes within 5e-5; boost and torque at 1400 to 1600, and how many surge there:

| Floored at | Today | **With it** |
|---|---|---|
| 1200 | 56.1 to 57.5 kPa; 7 of 7 | **59.0 to 59.2; 0** |
| 1225 | 60.4 to 62.1; 7 | **62.8 to 63.2; 0** |
| 1240 | 60.8 to 61.7; 7 | **58.2 to 64.3, 195 to 202 N m; 2** |
| 1250 | 59.2 to 60.0; 7 | **56.3 to 62.9, 197 to 205 N m; 3** |
| 1260 | 60.2 to 60.8; 7 | **57.3 to 64.2, 194 to 202 N m; 5** |
| 1275, 1300, 1350 | 58.4 to 60.2; 7 | **56.6 to 59.6; 7** |

- The stop moves the surge's edge from under 1200 to some 1250 rpm. It does not take it away, and the case stands on one side of it.
- Today's has coins as wide, elsewhere: from 1240 at 225 rpm a second, from 1200 at 300 and 450 (floored 30 s). With it I found none from 1200 and below (150 to 600; from 1000 too; floored 4, 12 and 30 s), nor at 225 and over from any start: **better than today where it was mended for, not free.** VER-G's LOW is then mended for that pull and could come back from 1250.
- So: the words say from where; the coin a Known. The root is the map left of its knee (N4's third road). I would not hold the power for it.

**What it is for, it does**

- **The source, read by me:** Volkswagen's SSP 820433, page 3: 110 kW from 3500 to 4000 rpm, 320 N m from 1750 to 3000, 1968 cc, 81.0 by 95.5.
- **Held:** 110.0 kW at 3500, 3750 and 3950; 140.5 to 141.9 kPa from 2000 to 3950 for 140 asked (168.9 at 3950 before).
- **The cost low down, held:** 138 N m for 146 at 1000 (-6 %), 178 for 184 at 1250 (-3 %), the same from 1500.
- **The drag run, by me:** from the green to 100 km/h 8.12 to 8.33 s, the quarter 15.62 to 15.77, each on its own best shifts within 0.07. The run that shipped for the old engine was 0.6 s slow of its best; the new one is not.

| Break | What fails |
|---|---|
| No A/R nor stop (v1's case) | `GateTest:616`, three times |
| 107 kW for 110 (v1's case) | `:617`, three times |
| The stop at 0.20; at 0.25 | `:666`; `:664`, twice |
| The A/R at 0.62; at 0.72 | `:663`, `:666`; `:664`, twice |
| The target at 136 | `:616` |
| The vanes gone | `:616`, `:664` |
| The stop another in the engine's or the turbo's part | `PartsTest:38` |
| The power another in its tune part; 300 N m for 320 (v1) | **NO TEST FAILS,** each: LOW |

## 102. `b-garage-unsettled-v3` (`3e8c76d9…`), in the place of section 97's: GO

*1 January 2027, 05:12 to 05:14 UTC. Against v2 it changes one file of tests, read whole; B's tree to the hash (`c01e6081`). The application's tests built, its seven cases run. Not the whole tier (B's: 1121 of 1122, the bake's key; 43 of 43).*

| Break | v2 | **Now** (`GarageUnsettledTest`) |
|---|---|---|
| The words not drawn; both lines at one height | nothing | **`:325`**, each |
| The ring on the power curve; at the next point | nothing | **`:352`; `:396`** |
| The cursor's reach three steps for 0.6 | nothing | **`:392`, `:396`** |
| A limiter's point marked | nothing | **`:404`, `:406`** |
| The phrase cut and not the name; a forced point marked too | nothing | **NO TEST FAILS,** each: LOW |

## 103. The knock bake's cells under a change that means nothing, and what C's new rule will be held to

*1 January 2027, 04:30 to 05:32 UTC, before C's file is filed. The turbo window with `n4-outlet-heat` and my bake of it (`verf-tb7`), the spark stage alone on the shipped cam maps. My nudge: the gas-speed factor of the cylinder's wall heat, 3.24e-3 in `sim/core/wallheat.fm` (:100, :136), by 1 and 2 parts in 100,000 either way: five bakes a build. CONTROL: 0.00324 for 3.24e-3: the same to the bit, five builds of five. "Every step": a copy of the tool that also measures the steps the cascade leaves out. C's rule is mine from its words, worked on the reads; steady loads are my stand-in for its mean over the windows (the five bakes' mean).*

### 1. It stands on a second hand; and it is four causes, not two

The most a cell of 64 moves over the five bakes, degrees (cells by over 0.5):

| Build | Today | C's ramp, bar 0.25 | **And steady loads** |
|---|---|---|---|
| Flat-plane twin turbo | 1.5 (1) | 0.7 (2) | **0.7 (2)** |
| The mild six | 1.8 (6) | 0.6 (4) | **0.6 (3)** |
| The five | 2.2 (1) | 1.0 (3) | **1.0 (3)** |
| The turbo four | 3.6 (9) | 3.6 (11) | **1.2 (3)** |
| The rotary | 9.7 (12) as shipped; 3.0 (7) every step | 1.8 (7) | **1.8 (6)** |
| V6 3.5, unblown | 2.7 (4) | 2.7 (4) | **2.7 (4)** |
| V12, unblown | 2.3 (7) | 3.9 (10) | **3.9 (9)** |

1. **The two cliffs, P's:** the flat-plane, the six and the five. The ramp mends them.
2. **Two steps at one load, reading apart.** The four at 4143 rpm: pedals 0.75 and 0.50 stand at 1.55 to 1.68 atm by their last sample and read 1.4 to 1.7, and 0. Whichever sorts first gives the rows between. The rotary at 4829: 7.7 and 0 at 1.45; when the 0 sorts above, the whole row below takes 9.7. The last sample moves by up to 0.19 atm on the four, its table's top from 2.18 to 2.27. **So of C's three changes the steady load is worth most on the four, and the ramp alone nothing there.**
3. **The read itself moves, no cliff near.** The V6 at 3314 rpm, a quarter pedal: 5.1, 3.1, 1.8, 1.8, 2.2. The V12 at 4257, full: 2.5, 1.5, 0.8, 3.1, 2.4. Nothing in C's three touches it, and the ramp, at its steepest near 0.9, makes the V12's worse.
4. **A point with two answers.** The rotary at 4829 rpm and 57 kPa reads 0.1 or 7.1 by which speeds were run before it; held 30 s from fresh it reads 0. Of 705 points run both ways two differ by over 0.5 (the other: the V10, 0.2 and 1.2).

### 2. The reads C's ramp moves: 0.25 to 1.5

**123 of 733 points** of the 28 petrol builds (the three diesels have no table); 20 of them under 0.5, where today writes 0. **105 stand in the top quarter of their build's load,** 18 below.

- None: the two big pushrod V8s, the 4.5 flat-plane, the hot hatch, the pushrod V6.
- Most: the 1.8 roadster 12 of 25 (1814 to 3443 rpm), the air-cooled six 10 of 23 (1771 to 3314), the supercharged V8 9 of 23 (1700 to 3100), the flat-plane turbo 8, the mild six 8, the five, the kei and the V10 7, the economy four 6, the turbo four 5.
- On the table: over 0.5 degree of cover goes from 62 cells of 1792, on 19 builds; the most 2.2 (the VR6 at 3229, full load). The five gains in two.

### 3. What that cover costs in a pull

Each of the 28 on today's table and on the ramp's, same reads: floored from 1000 rpm to the top at 300 and at 1000 rpm a second, and at half pedal. One run each.

- **A step of knock control, 1.3 to 1.5 degrees, where there was none,** for some 120 to 1000 rpm: the economy four, the flat-plane, the six, the V10, the four-cam V8, the five.
- The most retard in a pull: up by 1.4 at the most, never two steps on each other (the five, 1.5 to 2.8). The mean over a pull: up by 0.36 at the most (the five). Knocks: 0 to 7 in the worst (the V10, half pedal). Torque: -0.16 to +0.13 %.
- No rise at all on the roadster, the air-cooled six or the supercharged V8, which lose the most cells.

### 4. What I will hold C's file to

*Written before it is filed. The same four nudges and control, the same seven builds, the same pulls.*

**Scatter**
- The flat-plane, the six, the five, the four: no cell by over **1.5** degrees, none of them more than **4 of 64** by over 0.5. The axis's top within 1 %. (P's 0.2 on the four: I expect 1.2.)
- The rotary: no row that goes whole from nothing to its top cell's limit. Else it is named.
- The V6 and the V12: **no worse than today, 2.7 and 2.3.** By my reckoning the V12 fails this. That is for C to know now: a wider ramp, or a longer read where the read stands on it.
- The control the same to the bit.

**Cover: I would refuse**
- a pull whose most retard rises by over **1.5** degrees (more than one step);
- a mean over a pull up by over **0.5**;
- torque down by over **0.5 %** in any pull;
- a cell that still knocks after the corrections and did not before;
- a boosted build losing cover at a read of 1.5 or more.

**What must not move:** the five builds with no read in the band, but for what the steady load does to them; any cell whose read is 1.5 or more, at its load.

**Its cost:** the bar at 0.25 asks 734 points for 710 by my reads: 3 %.

**Not done:** the cam stage and the second spark bake on it (a cam cell that flips moves them too); the ear; the steady load itself, which only C's code can make.

## 104. The retard the point before left: what taking it away gives, and the one engine it uncovers

*1 January 2027, 05:33 to 06:15 UTC. S1 found it ([its page](s1-knock-read.md)): a point of the bake begins with the knock retard the last one left, shed at 2 degrees a second, and reads it. It explains section 103's causes 3 and 4. S1's cure by hand, written by me from the code and the same as S1's: every cylinder's retard to 0 after `approach()`. Same tree, same nudges. Knocks counted in the read's own two windows (`ecu.one.knock.count`). The spark stage alone, the cam maps as shipped.*

### 1. How much of the shipped tables is false

**94 of the 487 reads of 0.5 or more (19 %) had no knock in them.** Of 1792 cells 378 take spark off today; cured, 296.

| Build | Reads that knock; that do not | Cells over 0, today; cured | The most a cell gives back |
|---|---|---|---|
| Economy four | 9; **11** | 18; 6 | 6.0 at 3271 rpm |
| High-rev six 3.2 | 8; **9** | 8; 3 | 6.2 at 3871 |
| 1.8 roadster | 8; **9** | 13; 5 | 3.3 at 3443 |
| V6 3.5 | 9; **8** | 14; 7 | 6.0 at 3314 |
| V10; V12 | 5; **7** and 13; **7** | 10; 4 and 17; 5 | 3.1; 6.5 at 2086 |
| Air-cooled six | 8; **7** | 13; 6 | 3.1 at 3314 |
| Supercharged V8 | 10; **6** | 21; 9 | 3.0 at 3100 |
| **Rotary twin turbo** | 18; **6** | 17; 12 | **9.4 at 4829** |
| Four-cam V8; VR6 | 13; **4** and 5; **1** | 14; 10 and 6; 5 | 4.0; 2.5 |
| The turbo six, three, four, hot vee, V6 | 211; **19** | 174; 172 | 0.8 to 2.9 |
| The other 12 | 76; **0** | 53; 52 | 1.4, and under 0.1 |

Where the engine does knock the cure keeps the read, but 26 of 393 come down by over 0.5: a true retard had the leftover on top.

### 2. What the cells do under my nudge with it (most a cell moves, degrees; over 0.5)

| Build | Cure alone | **Cure, C's ramp and steady loads** | Today |
|---|---|---|---|
| V6 3.5; V12 | **0.2; 0.1** | 0.2; 0.1 | 2.7; 2.3 |
| Turbo four | 3.6 (9) | 1.3 (3) | 3.6 |
| Mild six | 7.7 (7) | 1.2 (5) | 1.8 |
| The five; flat-plane; rotary | 2.2; 1.6; 3.9 | 1.1; 0.7; 0.7 | 2.2; 1.5; 9.7 |

- **The unblown builds want the cure and nothing else. The blown want C's changes as well.** The six is worse by the cure alone: its quarter pedal at 1814 rpm reads 0.3 to 0.9 across the cascade's bar and the next step 5; the bar at 0.25 mends it.
- On the four, steady loads and the cure with today's rule do best of all: 0.4.

### 3. What it gives in a pull (28 builds, three pulls each, one run each; two runs alike differ by up to some 0.7 % over half a second; the retard is the worst cylinder's)

- **Torque back:** the V12 up to 2.7 % (0.3 to 0.5 over the pull; 3500 to 5000 rpm); the high-rev six 2.3 % (0.3 to 0.5; 3000 to 4500); the economy four 1.7; the V6 3.5 1.3; the V10 1.1; the four-cam V8 1.1. The rest inside the noise.
- **True knock uncovered, small:** the economy four, the V10 and the V12 had none in their pulls and now have 2 to 11 knocks, the most retard 1.3 to 2.3 degrees, the mean over the pull 0.3 at most. The control does its work.
- **THE ROTARY, HIGH, MEASURED.** Floored up at 1000 rpm a second: knocks 3 to **26**, the most retard 1.4 to **6.9**, and it carries it to the redline. From 4800 to 5200 rpm. The pull stands at **1.62 atm** there, the boost over its target; the bake holds the point at 1.52, reads 1.7 (today 7.7, which is leftover) and the table runs on flat above 1.53. Held 40 s from fresh with no table its worse rotor has 2.6 taken, and it knocks all the while. **The false 9.7 was the only thing that kept this engine quiet.** With C's ramp besides: 27 and 5.6.

### 4. What I will hold C's file to, in place of section 103's

*The lead's rule: no cell carries retard the point did not earn; the table holds under two meaningless nudges on a blown and an unblown build. Written before C's file is filed, after the runs above. 103's bound of 1.5 degrees on the most retard is let out to 3, what one hard knock takes at the most: three sound builds pass it by once the false cover goes. The rotary fails either.*

1. **No read of 0.25 or more without a knock in its own windows.** None, over the 28.
2. **Scatter,** my four nudges: the V6 and the V12 no cell by over **0.5**; the flat-plane, the six, the five, the four, the rotary no cell by over **1.5**, and at most **5 of 64** by over 0.5. The axis's top within 1 %.
3. **True reads stay true:** against a 40 s hold, within **0.5** degree on the V6 at 1771, the V12 at 2086, the four at 2571 and the rotary at 4829. S1's remark stands beside it: a point begun at 0 knocks on entering.
4. **In a pull I refuse** a most retard over **3** degrees where today's is under, a mean up by over **0.5**, or torque down by over **0.5 %** over the pull. **The rotary must pass this:** by more margin where the table runs on flat, by its loads taken to what a pull reaches, or otherwise; that is C's.
5. The corrected cells: none still knocking that was not (today four builds have such cells; cured, the same four).

**Not done:** the cam maps, which were baked on false tables and will move; the ear; manual gear pulls in a car.

**The rotary's pull, as a case** *(06:40 UTC; N4 asks; its cause is N4's: the second turbo joins a second late, so a fast pull runs on one turbo to some 5600).* Floored and held at 1000 rpm on the cell for 10 s, warm; the speed then stepped every 0.1 s, by 100 rpm (1000 a second) or 30 (300), to 7700. Five runs, the sim as it is and under my four nudges:

| | Knocks | Most retard, worst rotor |
|---|---|---|
| 1000 rpm/s, shipped table | 1 to 3 | 1.4 to 2.3 |
| 1000, cured table | 21 to 27 | 5.6 to 6.9 |
| 300, shipped | 12 to 17 | 2.8 to 3.2 |
| 300, cured | 26 to 31 | 3.1 to 3.7 |

Held to, on a cured bake made on the tree it lands with: at 1000, at most **8** knocks and **3.0** degrees in every one of five nudged runs; at 300, at most **20** and **3.5**.

## 105. G's draft `g-pipe-mean` v2 (`fb28c71d…`): read and run as a draft; no verdict

*1 January 2027, 06:42 to 07:07 UTC. Laid on `sim` `faccf7a1` (`sim` `a16c10cd`, `tests` `bdbfe5f0`, as G's). The sim's lines all read; the tests' not all. Built whole, 0 warnings; the exhaust's 56 default cases and the diesel's 36 green. Not run: the whole tier, the nightlies, the ear.*

**HIGH, MEASURED: an exhaust flap counts the pipe's pressure twice.** `slots.fm:1302` carries the main pipe's density from the outside's pressure to the flap's (`mp->rho * pB / outside()`). With the draft `mp->rho` stands at the side's mean already. A flap shut (a diesel's exhaust brake), no fuel, held:

| | Before | **The draft** | That line mended |
|---|---|---|---|
| Pickup 6.7, 1000 rpm | 123 kPa before it, 170 N m | **352, 294** | 123.5, 173 |
| Pickup, 1500 | 228, 235 | **359, 314** | 244, 252 |
| Tractor 15, 1000 | 131, 700 | **280, 789** | 128, 699 |
| Tractor, shut to 0.10 only, 2000 | 75, 783 | **163, 860** | 76, 805 |

- Mended by me as `pB / (mp->pMean > 0 ? mp->pMean : outside())`.
- The brake's own case cannot see it: `truck-15l-six` has no turbine in the builder's exhaust, so the key is off; and near rated speed the flap's relief at 350 kPa holds both.
- No shipped build has a flap. A person may fit one.
- Beside it, READ: the main pipe behind the flap takes the pressure before it. Given the one after it instead, nothing here moves by over 2 %: LOW.

**MEDIUM, MEASURED: "torque within 1.5 %" does not hold for the flat-plane.** Floored and held: 713 to 746 N m at 5000 (+4.6 %), 674 to 713 at 5900 (**+5.8 %**), 657 to 672 at 6800 (+2.3 %), the boost the same, no knock. The predicted curve: +3 to +7 % from 4570 to 7250. G read at 0.85 of the redline. The four within 2.8 %, the pickup 2.7, the three 2.6 but for one unsettled point. It may be true gas; it is not what the page says, and its tables and the owner's figures move with it.

**LOW, MEASURED: the pipes' wall loss stays at the outside's pressure,** which G's own list (section 0, 3) had down to follow the mean. Followed (a wall made again at each 2 kPa): 1 to 4 kHz up by 0.7 dB and 8 to 16 kHz by 1.1 on the flat-plane at 3000 rpm, the four 0.3 to 0.5 at 2000, the vee 0.3 to 0.4, the pickup nothing.

**What holds**
- **The key and the bit, by my own census:** 305 files' sound hashed on both sims: **50 differ, 255 the same to the bit,** and the 50 are the builds with a turbine; the supercharged are among the 255.
- **N4's law:** its figures right for a gamma of 1.35 (0.1296; 7.714), and it meets the line and its slope at the mean.
- **`ui.build`'s ten minutes: load, not the form.** Alone on four turbo builds a refined curve takes 12 to 22 % longer on three and 12 % less on the pickup; the four 10 % more time a second of engine. That is no fourfold.

## 106. N4's three: `n4-rotary-join` (`27165a82…`), `n4-low-cases` (`34e6b0f1…`), `n4-diesel-110-kw-v3` (`48ff01bb…`): GO each

*1 January 2027, 07:17 to 07:41 UTC. Plain, in that order, over the 17, the stroke, the four's spring, `n4-outlet-heat` and `n4-parts-agree`. Every line read. Built with no warning, lint 0, both generators write the files as they stand; the boost calibration's 24 default cases, the boost's 43 and the host's `[content]` green. The whole default tier on the three together (07:41 to 08:04): 1102 of 1105: G's lengths and the two that ask for tables baked on the tree (`host.sim.bakes`, `ui.build`), as N4's. NOT done: the values bake, the nightlies, the ear.*

### `n4-rotary-join`: the second turbo joins 0.2 s past 4500 rpm, not 1 s

**The rotary's pull, held to section 104's marks.** The knock table baked by me on this tree with the false retard cured; five runs each, the sim and my four nudges:

| Table | 1000 rpm/s: knocks, most retard (marks 8; 3.0) | 300 rpm/s (marks 20; 3.5) |
|---|---|---|
| Cured, the old join | 21 to 27; 5.6 to 6.9 | 26 to 31; 3.1 to 3.7 |
| Cured, this join, today's cell rule | 13 to 16; 3.6 to 4.0 | 29 to 31; 3.2 to 4.1 |
| **Cured, this join, C's rule worked by me** | **3 to 6; 1.4 to 2.8** | 13 to 18; 2.9 to 3.3, **once 4.8** |
| C's rule, the old join (one run) | 27; 5.6 | 26; 3.2 |

- **It takes both files.** What the join leaves is the bake's: at 4829 rpm the top step truly reads 1.3, but by its last sample its load sorts under the next step's, and the row is written 0. C's steady load keeps it at 3.1.
- At 1000 the marks are met. At 300 the knocks are; the most retard goes over 3.5 in one run of five. To be read again on C's own bake.
- **A gear change through the join, which N4 had not run:** the rotary's car on its drag run, and the same with each shift 1.3 s early, and with two shifts down and up across 4500 to 6000 rpm. Nothing worse: 120 km/h within 0.02 s, the boost over 5300 rpm 1 kPa less in the mean, the second shaft comes and goes once less.

| Break | What fails |
|---|---|
| The wait 0.4 s; 0.6; never by the wait | `GateTest:295`, 2, 5 and 5 times |
| It leaves at half the join speed | `:315` |
| The wait 0.05 s | nothing, and nothing is wrong that I can show |
| It leaves at 1.02 of the join speed | **NO TEST FAILS:** LOW, N4 says so itself |

### `n4-low-cases`

Each of my four LOWs is red now: the wheel's work left in the gas `TurboTest:538`; the net mass over the outflow alone `:539`; the tune part's power, and its torque, `PartsTest:55`.

### `n4-diesel-110-kw-v3`

Against v2 no figure moves. Read: the words in `generate.py`, the case's name and its comments claim one way floored at 1175 and below "at nearly every rate", and the coin from 1200 to 1260 as KNOWN. That is what N4's map and my runs show. The case stands at 1150 and is green; 320 N m is held at 2500 rpm.
- **LOW, words:** the brief surge on the quickest pulls (600 rpm a second) from 1000 to 1125, which today's engine has not, is on N4's page and not beside the figure.

## 107. The knock bake's V12 at 1456 rpm: whose loss it is, and a bar on single steps; no verdict

*Groundwork before C's file, which I have not had. The tables are mine: S1's cure, 28 petrol builds, 224 rows. Held runs on the joined rotary sim. C's own 7.2 % in the stepped dyno I have not run.*

**Answer: the row's, and it goes in the file.** The cell that does it is a false one, and the 10 % of headroom carries it under full pedal's load.

### How many rows have it (MEASURED)

9 rows of 224 have two cells within 0.05 atm whose limits differ by more than 2.5°. Two are bad, both at 1000 rpm, both a LOWER pedal's cell which still knocks after its correction, beside full pedal's:

| Build | Low pedal's cell | Its neighbour above | What the low pedal's extra retard buys, held |
|---|---|---|---|
| `v12-65` | 40.6° at 0.963 atm (pedal 0.25) | 14.2° at 0.994 | nothing: 301 knocks with it, 301 with the row held to 14.2° |
| `turbo-four-20-gdi` | 26.6° at 0.970 (0.15) | 10.2° at 1.006 | nothing: 102 knocks against 100 |

The next worst is the high-revving six at 1000 rpm, 12.5° beside 4.6°; the other six are 3.7° or less.

### What the headroom does with it (MEASURED, one row worked by hand)

The V12's 1000 rpm row ends at 0.99 atm. With the axis drawn to 1.095 its last two points are 0.967 and 1.095: the first takes the false 30°, and full pedal at 0.99 reads between them, some 25°, where its own cell says 14.2°. Torque in N m, and **no knock in any of these runs**:

| Held | Axis as it is | Axis 10 % on, false cell kept at 30° | Axis 10 % on, row held to the cell above |
|---|---|---|---|
| 1000, full pedal | 564.4 | **506.9 (-10.2 %)** | 565.1 |
| 1250, full | 590.8 | **547.5 (-7.3 %)** | 592.7 |
| 1456, full | 604.4 | **579.7 (-4.1 %)** | 606.4 |
| 1456, quarter pedal | 369.0 | 377.7 | **394.0 (+6.8 %)** |

- So it is not one step: it is everything from 1000 to about 1500 rpm, as a driver holding full pedal there would have it.
- The quarter-pedal loss is in today's table too (360.4). The mend gives it back.
- On the turbo four the same mend changes nothing held at 1000 and 1300 rpm: torque within 0.1 N m, knocks within 2.

*(WITHDRAWN at 09:00, section 108: this mend, measured in a pull, knocks.)*

**The mend I would pass (JUDGEMENT):** a cell that still knocks after its correction may not stand above the next cell up in load. The correction has not worked there, so its degrees are no reading. A cell whose correction DID stop the knock stays as it is, even above its neighbour: that one is a reading.

### A mean is not enough: bars on single steps, set before C's file

Section 104's bar, torque down 0.5 % over a pull, passed a table with 7 % gone at one step. Added to it:

1. At full pedal, no step of the stepped dyno, and no held speed, more than **1.5 %** under today's where today's table does not knock there.
2. At part pedal (0.25 and 0.5) the same, at **3 %**.
3. A step that loses more must show the knocks it saves. If it cannot, it is a finding, whatever the mean says.

### Not read yet

The top rows, which the headroom and the slope raise by up to 11.0° on the turbo four and `first` sixteen: to be read on C's own tables in a pull, as retard taken and torque against today's, with the headroom alone and the slope alone.

## 108. My cap withdrawn; the slope and the headroom; the ramp's width; a count of knocks; no verdict

*Asked by the lead on C's figures. Mine are on my own tables (S1's cure, today's cell rule), not C's.*

### The cap is wrong, and I proposed it

In section 107 I held the V12 at 1000 rpm only, saw that the false cell's degrees save nothing there, and proposed to cut the cell down. **The row's degrees are also what the table gives between 1000 and 2086 rpm, and there they are needed.** MEASURED, pulls at 100 rpm a second from 1000 to 2700, each from five starting speeds (985 to 1015):

| V12 | Quarter pedal: knocks; torque | Pedal 0.35: knocks; torque | Full: knocks; torque |
|---|---|---|---|
| Today | 4 to 5; 323 to 324 | 0; 439 | 0; 557.5 |
| Cured, **no cap, no headroom** | 21 to 28; 328 to 330 | 8 to 13; 444 | **0; 559.8 (+0.4 %)** |
| Cured, my cap | **61 to 67**; 332 to 334 | **34 to 39**; 449 | 0; 560.4 |
| Cured, headroom, false cell kept | 15 to 16; 328 | 0 to 1; 432 | 0; **546 (-2.0 %)** |

Full-pedal pulls are from four starts. Held at a quarter pedal the cap knocks from 1600 to 1800 rpm (93 to 301 in the hold), and today's table not once from 1500 to 1800. With no table at all knock control takes 8 to 10° there, which neither neighbouring row's own reading says: **the row between is missing**, and the false 30° at 1000 happens to cover for it.

### The four answers

1. **Slope and headroom: both out. I see no reason to keep either.** With the headroom out the false cell is no longer under full pedal: held, full pedal is within 0.3 % of today's at 1000, 1250 and 1456 or above it, with no cap. So **the V12's lost step should be gone in C's file with the headroom alone.** C to show it in the stepped dyno; I have not run that.
2. **The ramp stays 0.25 to 1.5. The bound is mine to move, and I move it.** READ from the formula: 0.25 to 2.5 writes 0.99° for a true read of 1.1, and less than the read itself for every read under 1.2. A cell below what the engine was seen to need is wrong, not steady. Nor is it steadier everywhere: it is halved at a read of 1, and two to three times worse from 1.5 to 2. At its steepest today's ramp turns a draw of 0.13 into 0.52°. *(Taken back at 09:01, see the end of this section.)* New bound, for the V6 and the V12: **no cell over 0.5°, save at most 2 of 64 up to 0.75° where the true read is between 0.5 and 1.5.** I set this after seeing C's 0.63 to 0.66, and it is loosened to admit them; the reason is the formula's, not the result's.
3. **My bar takes a count of knocks, beside the torque. The cap does not pass it.** In a pull, at pedals 0.15, 0.25, 0.35, 0.5 and full: no more knocks than today's by a quarter or by 10, whichever is larger. Over that, the file says the count beside the torque it earns, and the lead rules. C's 82 to 91 against 44 fails; C's 20 against 44 passes. My own cured table (21 to 28 against 4 to 5) would have to be said.
4. **S1's root question** has one more fact: the need at 1600 to 1800 rpm and a quarter pedal is real in the engine as it stands, retard does cure it there, and no row is measured there.

- **KNOWN, in today's table too:** the false 30° stays at 0.96 atm. Anything that brings full pedal's load from 0.99 down to there at 1000 rpm (thin air, a dirty filter) would meet it. READ, not run.
- On the turbo four the cap changes little: 17 knocks for 14 at pedal 0.15, 5 for 6 at a quarter (one run each).

### Added at 09:01: the looser bound taken back

C's message of 09:00 crossed mine. The V6's 0.63 to 0.66 came from a copy its test had stripped of its cam table; on the shipped build, in the form without slope or headroom, C reads 0.17 at most, and the turbo four 0.65 with 3 of 64 over 0.5. **So section 104's bounds stand as first written**: V6 and V12 no cell over 0.5°, the others none over 1.5° and at most 5 of 64 over 0.5°. The ramp stays 0.25 to 1.5.

C's "before the cap" figures have the headroom and the slope in them (-13.7, -10.5 and -8.0 % at 1050, 1250 and 1456). **The form I ask for, no cap AND no headroom AND no slope, C has not shown yet.**

## 109. How hard the knocks are: S1's point taken; no verdict

*S1 (`s1-knock-no-retard.md`) found that a knock of 0.03 and one of 0.97 of full strength were the same "1" in my count. Measured again on my tables with the counter changed in scratch copies of `sim/` to count only knocks of 0.01, 0.02, 0.05, 0.1 or 0.2 and over, and to sum the strength. The runs are otherwise the same: retard and torque equal to the last figure printed. MEASURED, one run each.*

| V12 | Today | Cured, no cap | Cured, my cap |
|---|---|---|---|
| Pull, quarter pedal: all; 0.05 and over; 0.2 and over | 5; not read; 0 | 24; 0; 0 | 67; 3; 0 |
| Pull, pedal 0.35: the same | 0; -; 0 | 8; 0; 0 | 35; 0; 0 |
| Pull, pedal 0.15: all; 0.2 and over | 138; **112** | 140; **114** | 180; **140** |
| Held 30 s at 1000 rpm, pedal 0.15: all; 0.2 and over | 2880; **2880** | 2880; **2880** | 2880; **2880** |

1. **S1 is right.** With every cell at 40.2° the V12 held at a quarter pedal makes 193 N m and 1206 of its 1228 knocks are of 0.2 or over (S1: 189 N m, 0.97). That also shows that my counter does count hard ones.
2. **Section 107's "301 against 301" compared tables whose read at that load was under 40°.** Neither had a hard knock: light taps, all of them, and the torque was the same.
3. **The knocks that failed my cap in section 108 are light ones,** 0.02 to 0.05 of the charge, bar three: knock control at work. That makes the cap's fault smaller than I wrote, not none: at pedal 0.15 it adds 28 hard ones to 112 in the pull. **It stays withdrawn:** with the headroom out nothing needs it.
4. **The bar, restated:** section 108's count stays. Beside it, **hard knocks (0.2 of the charge and over) no more than today's**, by more than a tenth or by 3, whichever is larger. An overrun of light ones only is said with its torque, and is the lead's to rule.

### The one that matters more: pedal 0.15 at 1000 rpm

Held there, the V12 takes knock control to its stop (15.0°), and **every knock is a charge that lights before the spark at full strength: 2880 in 30 s, where 12 cylinders make some 3000 cycles.** Today's table, the cured one and the capped one do the same, within 2 N m. So no form of C's file mends it, and none makes it. The turbo four has none there: its 147 to 149 knocks are of 0.025.

- S1's cause (the baked cam asks full pedal's 50° at a light pedal) is the only one on the table that reaches it. S1's trial says +62 % of torque there. I have not run S1's trial.
- JUDGEMENT: HIGH for S1's card, not for C's file. It is a foot resting on the pedal at low speed, a place drivers go.

## 110. S1's cam bound under C's form, and where a new row must stand; no verdict

*Asked by the lead at 09:05. S1's line (the cams' maps read at no more than 0.6 + 1.2 x pedal) put by me into a scratch copy of the turbo window's `sim/`, which has not `s1-cam-rest`: nothing here has the pedal shut. Each table baked again over its own cam, with S1's cure, C's ramp and bar, no cap, slope or headroom; the loads are mine, not C's steady ones. Pulls at 100 rpm a second, 1000 to 2700. MEASURED.*

### The V12: knocks in the pull; mean torque, N m

| | Pedal 0.15 | 0.25 | 0.35 | 0.5 | Full |
|---|---|---|---|---|---|
| Today | 132 to 153; 162 | 4 to 5; 324 | 0; 439 | 0; 515 | 0; 557 |
| C's form, 8 speeds | 127 to 151; 165 | 19 to 26; 329 | 10 to 11; 444 | 0; 518 | 0; 560 |
| C's form, 15 speeds (a row at 1543) | 135 to 163; 172 | **79 to 83**; 333 | **54 to 57**; 447 | - | - |
| C's form, a row at 1800 set by hand | 133 to 146; 165 | **9 to 11**; 328 | **1 to 4**; 443 | 0; 517 | 0; 559 |
| The bound, 8 speeds | **0; 196** | 66 to 75; 348 | 61 to 66; 450 | 9; 521 | 0; 561 |
| The bound, a row at 1800 by hand | **0; 196** | 13 to 16; 347 | 26 to 30; 450 | 2 to 3; 521 | 0; 560 |

Five starting speeds (985 to 1015) for the first three rows and the bound's 8 at 0.15 to 0.35; three for the hand rows; one where a single figure stands at 0.5 and full. Hard knocks (0.2 and over) read on one start, rows 1, 3 and 5: none at 0.25 or 0.35.

1. **Do the counts come inside my bar with the bound alone? No.** Pedal 0.15 is cured outright: no knock, +21 % torque. At 0.25 and 0.35 there are MORE than without the bound, because the false cells at 1000 rpm, which covered the speeds above by accident, are gone.
2. **Is the need at 1600 to 1800 still there with the cam bounded? Yes, a third smaller.** No table, held at a quarter pedal, the degrees that knock control takes:

| rpm | 1000 | 1250 | 1500 | 1650 | 1800 | 1900 | 2000 | 2100 | 2300 |
|---|---|---|---|---|---|---|---|---|---|
| As it is | 15.0 | 13.8 | 7.7 | 9.4 | **10.0** | 8.9 | 5.3 | 1.8 | 0 |
| With the bound | 15.0 | 10.6 | 6.2 | 6.4 | **6.7** | 6.5 | 4.2 | 1.5 | 0 |
| Full pedal, as it is | 13.1 | 9.8 | 7.2 | 6.4 | 4.8 | 4.5 | 4.4 | 2.8 | 1.4 |

   It is a hump of its own, where the torque dips (285 N m at 1800 against 388 at 1500), gone by 2300.
3. **So C owes a row, and WHERE it stands decides everything. My point 4 of section 108 was too simple.** A row halfway, at 1543, falls in the gap before the hump: it reads 6 to 8°, the table then runs straight down to 4° at 2086, and the V12 knocks three times as often as with no row. 16 speeds, the most the table holds evenly spaced, put rows at 1507 and 2013: the hump is between them again. A row at 1800 brings every pedal inside the bar without the bound.
4. **With the bound AND the row** two places are left: pedal 0.35 (26 to 30 for 0), and a quarter pedal by 12 in one start of three, where the bar is 10. Some ten of each are under 1200 rpm. My row's numbers are by hand; a baked one may do better.

**What I would do (JUDGEMENT):** C's file asks each pair of neighbouring speeds, at part pedal, whether the middle knocks more than the straight line between them says, and puts a row there if so. Evenly spaced rows, more of them, is not the mend.

### The bound itself

| Pull, knocks; N m: today > with the bound and its own table | Pedal 0.15 | 0.25 | 0.35 |
|---|---|---|---|
| `turbo-four-20-gdi` | 15; 89.9 > **0; 106.4** | 3; 202.9 > 9; 201.6 | 9; 261.7 > 9; 261.8 |
| `straight-six-twin-turbo-30` | 13; 102.6 > **0; 137.5** | 0; 302.2 > 8; 299.0 | 0; 405.2 > 8; 404.4 |

One run each. **The form is right and the gain at a light pedal is large** (+18 to +34 %). The lesser of two readings is also Ford's own form (N3, `n3-cam-phasing.md`). At a quarter pedal the two blown engines lose 0.6 and 1.1 %, inside my 3 %. **Not run:** the high-revving six, which S1 found loses 3 to 8 %; idle, launch, the fall to idle; anything above 2700 rpm. Those are where I would break it when it is filed.

- N3: our knock leaves out that burned gas slows the lighting, so counts at a light pedal are overstated, by how much nobody knows. READ. It argues against buying more retard at 0.15 to 0.25, and for the cam's mend first.
- My own slip: the first two bakes "with the bound" had not the line in them (the text to replace was not there). Seen from the count of 0 and the equal output; thrown away and made again.

### Added at 09:41: the charges that light before the spark, with the cam bounded; and the lead's restated rule

**The bound cures them, all of them.** `v12-65` held at 1000 rpm, 20 s read (12 cylinders make some 2000 cycles). "Before the spark": strength 1, which `knock.fm` gives to nothing else but a knock at a wholly unburned charge.

| Pedal | Today: knocks; before the spark; retard; N m | With the bound and its own table |
|---|---|---|
| 0.10 | 1930; **1930**; 15.0; 94 | 0; **0**; 0; **154** |
| 0.15 | 1930; **1930**; 15.0; 173 | 0; **0**; 0; **236** |
| 0.20 | 875; **796**; 15.0; 188 | 302 light; **0**; 2.9; **289** |
| 0.25 | 304 light; 0; 7.9; 306 | 301 light; **0**; 5.0; **355** |

So today's fault runs from a tenth of the pedal to a fifth at least, wider than section 109 says.

**The lead's rule of 09:14** passes an overrun of light knocks alone if the pull's torque is not down, its mean retard is not up by more than 0.5°, and VER-G's measure finds them unheard. On my V12 pulls, mean retard at pedals 0.25 and 0.35 against today's 0.8 to 1.5 and 0:

| | 0.25 | 0.35 | Torque and retard |
|---|---|---|---|
| C's form, 8 speeds | 0.9 to 1.6 | 0.1 to 0.2 | pass |
| The bound, 8 speeds | 1.3 to 1.5 | **0.8 to 1.0** | **fails at 0.35** |
| The bound and the row at 1800 | 0.5 to 0.7 | 0.48 to 0.49 | passes, by a hair at 0.35 |

What is heard is VER-G's and not read here. The rule as it stands keeps C's row needed once the bound is in.

## 111. The table does not give back what the bake measured; no verdict

*Asked by C at 09:41 to break its shape for the new row (probes at a third and two thirds of an interval whose ends knock at part pedal) before it measures. Same tables, sims and pulls as section 110; two starts (993, 1007) unless said.*

**C is right that my midpoint fails.** With the 1000 rpm row's read still high, the straight line at 1543 stands over what 1543 needs, so the middle adds nothing. Two thirds of the V12's first interval is 1724 rpm, in the hump.

**But a row there, baked and not set by hand, does not mend it either.** I baked rows at 1691 and at 1760 rpm (three starts), and put each in C's form:

| V12, knocks in the pull | 0.25 | 0.35 |
|---|---|---|
| Today | 4 to 5 | 0 |
| C's form, 8 speeds | 19 to 26 | 10 to 11 |
| and a baked row at 1691 | **60 to 66** | **37 to 41** |
| and a baked row at 1760 | **52 to 55** | **32 to 35** |
| With S1's bound, and 1691 or 1760 | 67 to 77 | 75 to 79 |

My hand row at 1800 in section 110 worked because I had written it high, 12° and 8°.

**Why: the load axis.** At 1760 rpm the bake needs 9.6° at 0.940 atm (a quarter pedal) and 6.5° at 0.993 (full). The table's loads near there are 0.88 and 1.00. The bake reads its own points at those two loads, 6.3 and 6.5, and so at 0.94 the table answers **6.4 where 9.6 was measured**. The same at 2086: about 2.7 for 4.2. Any need that peaks between two loads is lost, on every row, and no row added on the speed axis can bring it back.

**The mend, tried:** after the row is written, raise its two neighbouring loads by the least that makes the table answer every measured point with at least what was measured there. Cells still knocking after their correction are left out. **It costs no measurement.**

| V12, knocks; mean retard; N m | 0.15 | 0.25 | 0.35 | Full |
|---|---|---|---|---|
| Today | 132 to 153; 5.2; 162 | 4 to 5; 0.8 to 1.5; 324 | 0; 0; 439 | 0; 0; 557 |
| **C's form, 8 speeds, so raised** | 132 to 147; 5.2; 165 | **5 to 7**; 0.8 to 1.1; 328 | **0 to 1**; 0; 442 | 0; 0; **558** |
| With a row at 1760 too | 135 to 143; 5.2; 167 | 10 to 15; 1.1 to 1.3; 329 | 0; 0; 442 | 0; 0; 557 |
| S1's bound, 8 speeds, so raised | **0; 0; 196** | 33 to 37; 0.8 to 0.9; 348 | 25 to 27; 0.4 to 0.5; 449 | 0; 0; 558 |
| S1's bound, a row at 1760, so raised | **0; 0; 196** | 19 to 21; 0.7; 347 | 14 to 16; 0.3; 449 | 0; 0; 558 |

- **Without the bound, C's form so raised is inside my bar at every pedal read, with no new row.**
- **With the bound** both forms pass the lead's rule of 09:14 on torque and retard; by my count alone both are over, the one with the row by 4 to 7.
- 16 loads crowded near the top, which give back every cell without raising any, are worse: they also give back the false 40° at 1000 rpm, and pedal 0.35 loses 5 % of its torque without the bound (0.3 % with it).

**My order for the proposal (JUDGEMENT):** (1) the table answers its own measured points; (2) S1's bound; (3) C's probes at the thirds, kept where the need is over the RAISED table, and not before it. Without (1), C's pass would measure rows and find them of no use.

**Not read:** any build but the V12; single steps at full pedal; the nudge's scatter over the raised form (a raise takes a cell's own scatter with it, divided between two loads, and can come out larger than it at a load); the rotary's crest.

## 112. The ruled bound (0.65 + pedal) on the V12, and the raise on nine builds; no verdict

*Asked by the lead at 09:47: section 110 was on S1's first trial numbers. S1's line as it will file it, in the same scratch copy of `sim/`; tables baked again over it. The raise is section 111's. Two starts for the V12 (993, 1007), one for the others. MEASURED.*

### The V12

Held at 1000 rpm, 20 s, the raised table:

| Pedal | Knocks, today > bound | Hard (0.2 and over), bound | N m, today > bound |
|---|---|---|---|
| 0.10 | 1930 > 0 | **0** | 94 > 154 |
| 0.15 | 1930 > 0 | **0** | 173 > 228 |
| 0.20 | 875 > 282 | **0** | 188 > 285 |
| 0.25 | 304 > 300 | **0** | 306 > 355 |

Pull, 1000 to 2700 at 100 rpm a second: knocks; mean retard; N m

| | 0.15 | 0.25 | 0.35 | Full |
|---|---|---|---|---|
| Today | 132 to 153; 5.2; 162 | 4 to 5; 0.8 to 1.5; 324 | 0; 0; 439 | 0; 0; 557 |
| Bound, C's 8 speeds | 0; 0; 195 | 37 to 38; 0.7; 347 | 45 to 47; **0.7**; 450 | 0; 0; 560 |
| **Bound, 8 speeds, raised** | 0; 0; 195 | 13 to 17; **0.45**; 347 | 20 to 21; **0.29 to 0.34**; 449 | 0; 0; 558 |
| Bound, a row at 1760, raised | 0; 0; 195 | 11 to 12; 0.4; 347 | 14 to 15; 0.31; 449 | 0; 0; 558 |

- The ruled bound cures the light pedal as the trial did, and knocks less than it at 0.25 and 0.35.
- **With the raise it passes the lead's rule with room** (0.3 for 0.5), where section 110's hand row passed by a hair. A row at 1760 on top gains some 5 knocks.
- By the bare count 0.35 is still over (10 allowed). S1 and the lead say the cam's own missing row does the rest. That I have not tried.

### The raise on other builds, no bound: knocks in the pull

| | 0.25: today; C's form; raised | 0.35: the same | Full at 300 rpm a second to 6000: the same |
|---|---|---|---|
| `four-cam-v8-50` | 52; 52; **38** | 42; 44; **25** | 3; 3; 0 |
| `straight-six-32-high-rev` | 3; 4; 0 | 2; **50**; 0 | 0; 2; 0 |
| `turbo-four-20-gdi` | 3; 12; 2 | 9; 10; 6 | 3; 2; 0 |
| three-cylinder turbo | 0; 0; 0 | 2; 0; 0 | 0; 0; 0 |
| five, flat-plane twin turbo, `straight-six-twin-turbo-30`, `v6-35-na` | 0 | 0 | 0 |

- **C's form without the raise fails my bar on the high-revving six: 50 for 2 at pedal 0.35.** The same lost peak, at 1957 rpm.
- What the raise costs in torque against today's: 0.6 % at most (`four-cam-v8-50` at 0.35), 0.2 % at full.
- How much it writes: most 3.6° on any load (rotary), 3.1 (turbo four, high-revving six); the other 25 builds 2.5 or less.
- **Scatter under my four nudges, plain > raised, loads over 0.5° and the most:** V12 0 > 0 (0.14); six 5 > 6 (1.22); flat-plane 3 > 2 (0.75); five 3 > 4 (1.15); turbo four 10 > 15 (3.59); rotary 5 > 7, its most **3.92 > 0.65**. These have my own loads and not C's steady ones, so the turbo four's 3.6 is in the plain form too. To be read again on C's: the raise adds loads to the count, and C's turbo four had 3 of the 5 allowed.

### On C's candidate (its 09:50: one speed axis for both maps, probes at the thirds, a part-load cam column)

I stand behind it with the order changed: **the raise first, in the same file;** then the cam's row and its part-load column, which takes the need away where it is made; then knock rows, only where a need stands over the raised table. What would make me say no: a row kept because of a need that the raise already gives back; or a part-load cam column taken at one load only, for the cam's table has the same eight-point trouble in small: it has four loads, and the whole change from rest to full advance falls between 0.75 and 0.95.

## 113. For the one proposal: the cam at part load, the steps at full pedal, the rotary; no verdict

*The lead's order of 09:53: with the raise in, how much of the rest is the cam asking what the engine does not want. Same scratch sims, S1's ruled bound, my own tables. MEASURED; holds one run, pulls two starts (993, 1007).*

### What the V12's intake cam should ask: torque, N m, and knock control's degrees with no table

| rpm | 0.25: cam at 0; 10; 20; 30 | 0.35: the same |
|---|---|---|
| 1200 | 326, 0; 357, 4.3; 379, 7.6; **388**, 10.6 | 374, 0.2; 429, 4.0; 474, 6.5; **507**, 8.5 |
| 1400 | 350, 0; 390, 2.1; **414**, 5.0; 411, 8.1 | 398, 0; 458, 2.5; 501, 4.9; **526**, 7.0 |
| 1600 | 378, 0; **396**, 0.2; 388, 4.5; 350, 9.5 | 438, 0; 475, 1.0; **489**, 4.0; 464, 7.3 |
| 1800 | **330**, 0; 320, 0.7; 304, 6.4; 274, 12.3 | **409**, 0; 408, 0.3; 394, 4.7; 363, 9.2 |
| 2000 | 294, 0; 303, 1.2; 307, 5.7; **309**, 10.1 | 354, 0; 373, 1.3; 387, 4.7; **399**, 7.7 |
| 2200 | 316, 0; 338, 0; **348**, 2.4; 345, 5.2 | 381, 0; 421, 0; 451, 2.5; **466**, 4.5 |

Full pedal at 1800: 476, 517, **533**, 518; the map's straight line asks 28 there. So S1 is right at 1600 and 1800, and the hump is a narrow place, 1600 to 1800, where the cam's best falls and comes back.

### The cam's map mended by hand from these, tables baked again over it: knocks; N m

Form A: a column at 0.90 (a quarter pedal under the bound) with rows each 200 rpm from 1000 to 2200. Form C: the same, and the full column given its own best at 1600 and 1800 (33 and 20 for 33 and 28).

| V12 | 0.15 | 0.25 | 0.35 | 0.5 | Full |
|---|---|---|---|---|---|
| Today | 132 to 153; 162 | 4 to 5; 324 | 0; 439 | 0; 515 | 0; 557 |
| Bound and raise (section 112) | 0; 195 | 13 to 17; 347 | 20 to 21; 449 | - | 0; 558 |
| A, no raise | 0; 196 | 2 to 4; 355 | 53; 450 | - | 0; 561 |
| A, raise | 0; 196 | 1; 355 | 20 to 25; 449 | - | 0; 559 |
| C, no raise | 0; 196 | 2 to 4; 355 | 14 to 18; 454 | 0; 523 | 0; 561 |
| **C, raise** | **0; 196** | **0; 355** | **6 to 9; 452** | **0; 521** | **0; 559** |
| C, raise, and a knock row at 1760 | 0; 196 | 0 to 1; 355 | **42 to 46**; 453 | 0; 522 | 0; 561 |

1. **The lead's prediction holds:** with the cam right there is no hair. Everything is inside my bar, by the bare count too, and torque is up at every pedal (+21, +10, +3, +1.3, +0.3 %).
2. **The part-load column alone mends 0.25 and not 0.35**, for from 0.35 the bound is open and the cam reads its full column. The row in the FULL column does that, and the full-load bake can find it: some 3 % of torque at 1800.
3. **A knock row on top does harm:** at 1760 the bake reads pedals 0.25 and 0.5 and sees little need at either; what 0.35 needs between them is not read, and the old straight line had covered it. So the probe's knock rows are not wanted here, and where they are kept the pull at 0.35 must be read.
4. By hand I also tried the full column at 5 for 1800: 0.35 falls to 7 to 9 and full pedal loses 1.1 %. Refused.

### Single steps at full pedal, and the rotary (no bound; pulls at 300 rpm a second, 1000 to 7000, one each)

Against today's table, five reads together (150 rpm); "step" is the worst where today does not knock:

| | C's form: worst step; mean | Raised: worst step; mean | Knocks today; C's form; raised |
|---|---|---|---|
| `v12-65` | -0.7 %; +0.4 | -0.4; +0.3 | 0; 5; 3 |
| `straight-six-32-high-rev` | -0.4; +0.4 | **-2.0 at 1210; +0.2** | 0; 2; 0 |
| `turbo-four-20-gdi` | -0.7; +0.1 | -1.0; -0.2 | 3; 2; 0 |
| `straight-six-twin-turbo-30` | -0.8; -0.1 | -1.1; -0.2 | 0; 0; 0 |
| `rotary-twin-13` | -0.9; -0.1 | -0.8; 0.0 | 13; **23; 4** |
| `four-cam-v8-50` | (today knocks there) | -2.0 at 1210, where today knocks | 3; 3; 0 |
| five; flat-plane twin turbo | -0.3; -0.4 | -0.8; -0.5 | 0 |

- **The raise breaks my own step bar (1.5 %) on the high-revving six,** by 0.5 % on four reads near 1210 to 1300 rpm. It saves 50 knocks at pedal 0.35 for that. I would say it and let it pass; the lead rules.
- **The rotary's crest is better raised:** 4 knocks for today's 13, most retard 1.4° for 3.2.

**My order, final for 11:30:** the raise; the bound; the cam's row in the full column and its column at part load; knock rows off, unless a build shows a need that the first three leave.

**Not read:** the mended cam on any build but the V12; 300 rpm a second and quicker through the hump (a cam that goes 30, 20, 10, 0, 10 in 800 rpm asks the phaser to move); the sound there.

## 114. WHERE I STAND AT THE PAUSE (1 Jan, 12:03 UTC): S1's pair, N4's vee, G's converter; no verdict yet

### S1's pair: `s1-cam-light-pedal` `7a7b59e4…`, `s1-tune-loads` `62fbb326…`

Both by plain `git am` on the window's tree (my tag `verf-wd`; the pair is `verf-stl`, tree `c4571a1e`). No warning, lint ok. **Every line read.**

**Done, green (MEASURED):**
- The whole tier on the FIRST filing of the cam file (`68009054…`): 1151 of 1152, red `host.sim.bakes` (the keys, known). The 11 night cases of the ECU and the idle on `e59c91df…`: all green. S1 says the shipped builds read the same to the last digit since; I have not checked that myself.
- The pair's own cases: green. The spark stage baked on the V12 and the turbo four with and without `s1-tune-loads`: every value the same, only the key moves.

**Findings:**
- **MEDIUM, mended in `7a7b59e4`:** the bound went by the pedal. With a steep pedal map (0.1 opens the plate to 0.35) five builds lost up to 33 % of torque at a light pedal. By the plate asked, the high-revving six, the three-cylinder and the V12 get it all back (my try at 1000 and 1500 rpm; S1's own runs agree).
- **HIGH, in `b005c34f`, void since:** it took out the line that reads the pedal's map; no throttle opened. 42 checks red. FP and S1 had it before my word reached them. My messages of this said 11:42; the clock read 11:41 after them.
- **LOW, no test fails:** the raw load for the averaged in the bound; the plate after the limiter's and traction's hands for the plate before them; the lift map read at the cams' load; the exhaust cam's dot on TUNE put back to `ecu.load` (`ui.tune.camlive` reads the intake's alone); `knockLoad` filled once and never again; `knockLoad` not reset at opening.
- **LOW:** `ecu.knockLoad` is 0 on both diesels read (2.0 and 6.7), where its help says "at the last charge". It must not be drawn there.
- Red as they should be: the exhaust's cam left free, the slope halved, 0.60 and 0.70 for 0.65, the release at 3 for 10, V's late line on the bounded load, the pedal map's read lost, `camLoad` told as the spark's.

**Running at the pause:** the whole tier over the pair, begun 11:52. It may end by itself; its output is in my scratch and nobody is waked by it. **It is not a result until it is written here.** S1's own tier over the pair was not reported to me.
**Next step:** read that tier, or run it again from the start if the container is gone; then the verdict, which on what stands above would be GO for both, the LOWs said.

### `n4-vee-two-scrolls` `303d5130…` (HELD, for the owner's question)

- Applies plainly on my turbo stack (`verf-rj`; now `verf-v2s`). Read. The engine part's exhaust is the build's.
- **The pairs are right,** worked out from the build's own pins, banks and turns: scroll 0 fires at 0 and 450, 1 at 270 and 540 (bank one); 2 at 90 and 360, 3 at 180 and 630 (bank two).
- **The maker's book says more than the page does.** Audi's 920493 (the NHTSA's copy, READ, pages 7 and 73): 86.0 x 86.0 mm, 3996 cc, a twin-scroll turbo on each bank, two cylinders to a channel, and it keeps apart those with a 180 degree firing interval. In our bank only N4's pairs do that. So they are not merely "chosen": they follow from the book's stated reason.
- **LOW, words:** the page's "what to expect of a real one: 655 N m and 419 kW" is our model with a leak which is not in the file, and not a real engine's figure. The book gives 660 N m from 1850 to 4500 rpm and 338 kW, at 11.0:1 for our 10.5.
- **NOT RUN:** build, tier, `ScrollTest`, `generate.py` to its end (I stopped it, it was taking the other tier's time), my breaks (first: a pair 90 degrees apart, which I expect no test to see).

### `g-converter-stated` `413e5d48…`

Not begun. The lead holds it for G's second filing with N3's law; I read whichever G files, against N3's curve at a quarter, a half, the whole and one and a half of the stated flow.

### C's knock file

Not filed. It is judged by sections 104, 108 (with the cap withdrawn), 109 and 113, and the lead's ruling of 11:32, with the cam's part in. First look: does the cam's probe put a row between 1600 and 1900 rpm on the V12.

### Owed to others

Nothing that stops anyone: S1 and N4 wait on the verdicts above.
