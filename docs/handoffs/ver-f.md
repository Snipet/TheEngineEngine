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
