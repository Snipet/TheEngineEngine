# IE-X: the exhaust drawn to scale (22 Dec 2026)

*Groundwork at risk for the phase after the editing pilot ([interactive-editing.md](../plan/interactive-editing.md)): `ui/views/exhaust`
and its tests. Sixteen patches; the first four, the custom cases and AIR are on the branch. What names an engine by the dial: [iex-engine-named.md](iex-engine-named.md).
State at 18:50 UTC, 22 Dec. The pictures are on a private page; the lead has its link.*

## Patches (`patches/`)

Apply in this order with `git am`; each also stands on its own base. The reviewer is VER-F.

| Patch | Base | sha256 |
|---|---|---|
| `iex-silencer-by-hand.patch` | `7cd7f10` | `7222d3f65430aae348b46f2b09791ec294b1591808fede9f0a2f0f7b698944c8` |
| `iex-custom-engine.patch` | `055176c` | `42cc622964e859e8c8b5a7ece7b53b752b7293a1abb69d5c5a0be46f9fc9385c` |
| `iex-crossover-turbo.patch` | `iex-custom-engine` on `055176c` | `3a5a2c464ca6e25b90dca58b420d51b43ac6e214c5f319747ef63d82b432a8f1` |
| `iex-title-by-firing.patch` | the three above | `9ef6fc5951ba81e659f3901874c46241627ab6f71046946fd2d4029054604270` |
| `iex-cylinder-count.patch` | `f47c2a0` (the branch with W's five); stands alone | `8b387d7e80df0baa6d54b51cebe611ccbbd21e3fa5a75b8ae50805d5ee8e40db` |
| `iex-custom-cases.patch` | the four above | `aaabacea56989b36d72a27695982e37253c7be1260a4ba0ac2db608cfea2eb17` |
| `iex-air-custom-engine.patch` | the five above | `9dacee1cb7b379aa2c827b0d67bebcde183eb848c8b373f802ddc99b7abd83cb` |
| `iex-air-two-strokes.patch` (tests only) | cylinder count, custom cases, AIR, in that order | `b87befa09796af2eb74fb1ae331be3777f5e9796c41c9646808191b5a3901bec` |
| `iex-engine-named.patch` | the four above it: count, cases, AIR, two-strokes | `30077127ef17641a3a7be16f044b6618895d3c45bb9be7e71d9e04ee04e992d3` |
| `iex-overprints.patch` (two commits) | the branch (`b9a4ab6`); applies over the five waiting too | `5d15ed24bd7ffb0e2356257fd477f9bf6337bfb68a627166858acc60c846e6ba` |
| `iex-scope-events.patch` | the branch (`80b24cf`); lands with S1's `s1-scope-lift` | `6ca5ac7a9129f18b779b03823a547a46ee5cd9908806d34ad9bcea0e870793af` |
| `iex-pilot-to-scale.patch` | **On the branch: `f5ed150`,** 11:09, 23 Dec; made on `iex-custom-engine` on `055176c` | `a5bf4606d457a7c5148154d3c2a777e5faf8c2db198128476a95ce843f017db8` |
| `iex-pilot-second.patch` | **On the branch: `f033698`,** 11:09, 23 Dec; made on the pilot (made over the seven above) | `8c54ea7b649225ad0e6c8a97209333436f4342286db91844f08ef134a83b02bb` |
| `iex-pilot-third.patch` | **On the branch: `8c6a25f`,** 11:09, 23 Dec; made on the pilot's second | `a8fc3d8e9700c1a909feab787fed71f8674ada56162ab56c5f9ed0d034cb9b5e` |
| `iex-pilot-gesture.patch` (tests only) | **On the branch: `a396d48`,** 11:09, 23 Dec; made on the pilot's third, and `ie1-gesture-closed` (which has the watch) | `0b4dab48a64127d46cfa41051540ba82ce71d3011d9f3129ac4ff46824924a4e` |
| `iex-pilot-names.patch` | **On the branch: `949bec3`,** 11:09, 23 Dec; made on the pilot's gesture **and** `iex-engine-named` | `7aa14934649927b1ea1e47954222edb5989d73caeeb75899b5397ba7f2c27823` |
| `iex-listen-moved.patch` (tests only, and one line in `tests/ui/CMakeLists.txt`, granted): the listening case on the shared `Listen.h`, `ui.build.exhauststill` with it | **On the branch: `97a0d1e`,** 18:52, 23 Dec; VER-F's GO, the lead's build | `fee4233fcbc2c8c05a6539989d7715eb367f09d2d4ffc8be0aa5ba5d8fa72e19` |
| `iex-listen-tail-bore.patch` (one row in that case, the head's lines on it; the V8's filed row taken out, VER-F's change) | **On the branch: `66eb372`,** 00:13, 24 Dec, with the fourth window; `iex-listen-moved.patch`; in the same push as `g-solve-open`: with it 94 listenings, none over; without it 7 are red | `9ad422aa24b566087a83b66d5e47daea7d63bf0373075c71fa75b9c1fb07f5df` |
| `iex-listen-tail-length.patch` (one row more: the tail's length) | `iex-listen-tail-bore.patch`; **only in the same push as `g-wall-switch`**, over N1's 2 s pipes and `g-solve-open`: with it 107 listenings, none over; without it 13 are red; VER-F's GO; waits for the window that carries the steady bake | `210ee5b895609c731384b1939fdb41d7ce2b4a7fbcfca7f26b6ca7c9e09e24c3` |
| `iex-listen-bottle.patch` (`ui.build.exhaustnightly.bottle`: a packed resonator's length) | `iex-listen-tail-length.patch`; **only in the same push as `g-filter-order`**: with it 12 listenings, none over, and 450 over the whole cycle, 0.60 of a bound at the most; without it 12 of 12 are red; VER-F's GO; waits for the window that carries the steady bake | `8a3bca0fb519ce190b045fe92761e31d3f3b316e578b94ab6c2f48f1961d8061` |
| `iex-air-small.patch` | `iex-overprints`; last in the queue, over all nine before it | `5ed88890ddc804b2656aa788b1ac12c59a5cb6e54bb3e722ec1ee1e9f485f89e` |
| `iex-air-small-2.patch` | `iex-air-small`; last of all | `1b79cf0fc03e1c1e65189813b3b0caa6e7d3f7f6d3ff3e6e1b78fa932df2cc98` |
| `iex-overprint-group.patch` (`tests/ui/CMakeLists.txt`, granted) | `iex-air-small-2`; in the same push as the overprints and the two small ones | `b0fbe177cfeebf57618e0632d8f64f326796abdfbf7931d0a91cae3e0bc86a47` |
| `iex-overprint-foot.patch` (tests only) | `iex-air-small-2`; in the same push | `8ffb737b3e266f05b8e7bb6b308c3671af037b27b38f9cfd0ba01aacaeec9c61` |
| `iex-air-mismatch.patch` | `iex-air-small-2`, or after the pilot's | `b168e84b09588c3bc4d93e47985efff7a755d073e490c9dacab8d5a0fe2b2b24` |
| `iex-air-vanes.patch` | `iex-air-mismatch`, over the whole queue; last of all | `d3dabf398c7e27b2bbb1e7ac59db770d44d8cad0326742d92f53df9da35da5d4` |
| `iex-air-warnings.patch` | **On the branch: `79ef44e`,** 11:55, 30 Dec; made on the branch (`fa5d852`), and applies on the tip of 03:35, 24 Dec; stands alone; **before** `n2-scroll-feed-ui`, which goes over it with `git am -3`; for VER-E | `445292733dee870d5608f4af3256ce3f47d5a6b08c29e791873d852c1287e447` |
| `iex-air-warnings-2.patch` (one word of code, the rest cases: VER-E's LOWs on the one before) | **On the branch: `6d145a5`,** 11:55, 30 Dec; made on `iex-air-warnings`; before N2's two; VER-E's GO | `91f856386896aa4978266552d7170ea2668c19308bd8087d7d3da4999758a81e` |
| `iex-air-warnings-3.patch` (the warnings on the stage heard; SURGING on its card) | **On the branch: `7a6ffef`,** 11:55, 30 Dec; made on `iex-air-warnings-2`; before N2's two, which go over it; VER-E's GO | `5d19d313e1f67b62f1938874397fc61777f58e3c04df6449c6303574f54e82d9` |
| `iex-air-named.patch` | the branch (`1d41b0ad`); stands alone, no golden moved; for the round after the soak of 31 Dec | `bda796a98d38a483e322936b12b080d466eb001876aee10c1c71486728cd3371` |
| `iex-air-named-2.patch` (VER-G's LOWs 1 and 3 on the one before) | `iex-air-named`; no golden moved; for VER-G | `b4c6b462b93ce75b8db6f30f4fe6bef6ff8353b29911c576b3624f63b02bc687` |
| `iex-near-on-map-v3.patch` (tests only): `ui.build.overprint.near` restated, and a sweep more in `.named`. It replaces 91def7ff and v2 b18a860d, which do not land | the branch (`3ce9cb6a`), the two `iex-air-named` under it; **for the turbo window**, which is red without it; for VER-F | `42b1a3fac2bba52a172ee12a69cdab2ddd993538cc330f2255a6a52001ba70e2` |
| `iex-listen-first.patch` (tests only): `ui.build.exhaustnightly.first`, nightly | **lands with the turbo window (n4.md, section 40) or after it, never before**; made on `1d41b0ad`, applies over the stack too; for VER-G | `e9733149d85766134d089beb8ad15402171df58f579aae52d8d2f529e0763317` |
| `iex-air-warnings-n2.patch` (tests only, two lines: 415 for every warning at once) | `iex-air-warnings`, then `n2-scroll-feed-ui`; **lands with N2's line, over it**, not with `iex-air-warnings` | `4e40e0240b6cfa00f3b12bbbe153fdf0a321bff905542c2895a111b01e99ddb1` |

| Patch | What a person sees | Whole default tier | Nightly |
|---|---|---|---|
| silencer | A two-stroke's silencer can be fitted by hand. **On the branch: `413ce13`, 12:36 UTC** | **761 of 761**, its one test among them | **8 of 8** |
| custom engine | 28 builds drawn as the engine they are: an intended correction. **On the branch: `3faa3d4`, 13:17 UTC** (fault 1) | **762 of 762**, its two among them | **8 of 8** |
| crossover | 24 turbo builds have their crossover after the main pipes: an intended correction. **On the branch: `4628e6f`, 13:17 UTC** | **763 of 763**, its own and the custom engine's among them | **8 of 8** |
| title | Four bikes named as the engine that fires ("Inline 4", "2 cylinders"): an intended correction. **On the branch: `d018347`, 13:17 UTC** | **765 of 765** | **8 of 8** |
| custom cases | **On the branch: `7599239`, 18:50 UTC.** Nothing: the reviewer's breaks, each held; two questions the title asked for nothing are gone | with AIR's: **768 of 768** | **10 of 10** |
| cylinder count | **On the branch: `d1a7c7a`, 21:03 UTC.** SCOPE, TUNE and the engine brake's lamp right on eight shipped builds: an intended correction | **787 of 787** alone; with the one function's | **15 of 15** |
| AIR | **On the branch: `e435dd0`, 18:50 UTC.** 18 builds with their own engine's runners; RAM NEAR by the cylinder's own bore on 48: an intended correction | **768 of 768**, the custom cases under it | **10 of 10** |
| AIR's two-strokes | **On the branch: `bed4059`, 21:03 UTC.** Nothing: the five held beside the simulator | with the one function's | with the one function's |
| the one function | **On the branch: `73bed25`, 21:03 UTC.** 32 builds' words ([the list](iex-engine-named.md)); SCOPE's firing rate on a custom rotary: intended corrections | **837 of 837** on `67e76cf` (816 of 816 on `f47c2a0`): the five waiting patches as filed (count, cases, AIR, two-strokes, this) | **18 of 18** |
| overprints | **On the branch: `2f992be`, `7cc78d9`.** No word over another at VER-G's T4, T5 and T14: an intended correction | the first filing with the five waiting, on `c5f14d1`: **864 of 865**; the red is `assistant.sim`, below. This one with the five, on `7c67c08`: **864 of 865**, the same red. The filing as it stands, with the five, on `1479e36`: **876 of 876** | **19 of 19** |
| SCOPE's valve marks | Nothing today; right marks once the Scope records a second event | over S1's six: **839 of 840**, the red is `host.sim.bakes`, five cases at `EngineTest.cpp:1344`: S1's own, expected until the tables are baked again (same without this patch: s1-seat-duration.md, ver-s.md) | **5 of 5** |
| pilot | Nothing without `--pilot exhaust` | **768 of 768**, its six among them (without the crossover's patch under it) | **8 of 8** |
| pilot, second | Nothing without the switch. A default length is faint; the older boost model's narrowing is said | **796 of 796**, all eight of the first filing together | **10 of 10** |
| pilot, third | Nothing without the switch. The drawing's scale in the unit chosen | its exhaust cases only | not run |
| pilot, gesture | Nothing: a case fails that leaves a gesture open | the pilot's four on the tip of 14:45, over IE-1's three: **816 of 816** | **10 of 10** |
| pilot, names | Nothing without the switch: the pilot's golden of the V16 with its new name | the pilot's five over the five waiting patches and IE-1's three, on `c7e9839`: **851 of 851** | **10 of 10** |
| AIR, small | **On the branch: `d3f85a8`.** In a small window of its own, the map's words no longer over one another: an intended correction | the whole queue of ten on `3294ec2`: **914 of 914** | **19 of 19** |
| AIR, small, second | **On the branch: `c3f8ef7`.** In a window lower than the frame allows, AIR's numbers stay on their cards; a temperature no longer under the blow-off valve: an intended correction | over the ten, on the same tip, with this patch's first filing (the same drawing): **914 of 914** | **19 of 19** |
| AIR, mismatch | **On the branch: `0025594`.** In the frame at 1100 x 700 with four warnings, the nitrous bottle back on its card: an intended correction, one golden made again | the whole queue on the baked tip: **952 of 952** | **18 of 19**: the red was mine, `ui.build.overprint.near.pictures`, mended by `iex-overprint-foot`, below |
| AIR, vanes | **On the branch: `db05c43`, 23 Dec.** VANES and its opening said at the frame's smallest size: an intended correction, four goldens made again | the whole queue on the baked tip: **952 of 952** | **18 of 19**: the red is the same case and frame, without `iex-overprint-foot` in that tree |
| AIR, warnings | Nothing in the frame. In a window of AIR's own at its lowest heights, "and N more" in place of the warnings with no room: an intended correction, no golden moved | on `fa5d852`: **1054 of 1054**, and **short by one**: `ui.air.mismatch.keys` was not in that run's list (why, not found; the same commit configured again lists 1055 with it). The case passed by itself, and in the second patch's run, **1055 of 1055** | `ui.build.overprint.near.pictures`, `shell.workspace.air`: **2 of 2**; the rest not run |

The queue without `iex-air-small`, nine patches on `83f504a`: **885 of 885**; nightly **19 of 19**.

No existing golden moved in the five with a count. Silencer, custom engine, crossover and pilot as one stack on `5e0b83a`: no warning, **777 of 777**, nightly 8 of 8 (before the title's patch, and before the cams' and the silencer's pushes). The nightly cases that open EXHAUST: `shell.workspace.exhaust`, `ui.frame.pictures`, `ui.exhaust.sheet.pictures`, `ui.build.reverse`,
`ui.build.inspect.pictures`, `ui.build.rows.pictures`, `ui.build.rows.focus.pictures`; `shell.pilot.none` with them for the switch.

All build with no warning; lint ok.

## For the handles' step: the first grab must switch the builder on

On 186 of the 300 four-stroke builds the builder is off (`exhaust.model` 0 and `boost.model` 0). There the simulator reads only the four dials, and **a stated length or bore does
nothing**. So the first grab of any pipe says so and sets `exhaust.model` to Builder, with the size, in one undo step. At its defaults that is the same sound to
the bit (read, `docs/models/exhaust.md`). Almost nothing is stated today: no shipped build states a primary's or a main pipe's length, so nearly every number starts faint.

**What ALL FOUR shows** (the rule for that step): the stated length where all have the same one ("600, built 564 to 636"); where the stated ones differ, the range ("550 to 620"), a drag moving
each by the same amount and a typed number setting all. The 6 % is `exhaust.primSpread`'s default (`sim/spec/exhaust.fm`, "Primary differences"), applied at `slots.fm:1088`:
in the ports' order -6, 0, +6, -3, +3 %, and again.

## In short

1. **Today nothing on the stage shares a scale.** On the 1.8 L four in the large window a metre is 109 px of main pipe and 368 px of tail.
   Every bore is a fixed width in pixels, whatever the build says.
2. **One scale for lengths and bores works for the whole system.** It gives 100 to 220 px a metre, so a 52 mm pipe is 5 to 11 px wide. That is
   enough to see and too little to pull. **I propose two drawings:** the whole system to one scale, and the header again, closer.
3. **Every size can be worked out in the interface.** My derivation was checked against the simulator's own pipes on all 300 four-stroke builds.
4. **Two faults in today's stage** came out of the check, and both matter more than the scale:
   - **28 of the 300 four-stroke builds are drawn as another engine's exhaust** (a V16 as a V8). The stage reads the layout dial and never `engine.custom`.
   - **An H-pipe is drawn that is as good as closed.** On 208 of the 211 builds with an H its bore is 1.4 to 3.8 mm (measured); the stage draws it 8 px thick.

## What is drawn today, and at what scale

Px a metre, measured by running `layoutExhaust()` on four builds; the small stage is 696 x 574 (a 1100 x 700 window), the large 1128 x 874.

| Part | Roadster 1.8, small / large | V8 (NA), small / large | 600 cc bike, small / large | Bore drawn |
|---|---|---|---|---|
| Primary, straight run | 171 / 337 | 163 / 320 | 263 / 517 | 6 px |
| Primary 1 with its bend | 344 / 535 | 303 / 508 | 527 / 820 | 6 px |
| Collector's pipe | 121 / 195 | 125 / 203 | 183 / 296 | 8 px |
| Main pipe | 56 / 109 | 31 / 63 | 465 / 911 | 10 px |
| Muffler | 79 / 128 | 69 / 112 | 133 / 215 | 28 to 36 px by kind |
| Tail | 188 / 368 | 147 / 302 | 752 / 1473 | 9 px |

- **To scale with each other only:** the primaries' straight runs. The bend after them adds a different length to each, so the whole primary is not.
- **Schematic, because each chain part has a column of fixed width** (`ExhaustStage.cpp`, "the chain's columns"): converter, crossover, resonator,
  muffler. Main and tail share what is left, 62 to 38, whatever their lengths. Both sides share the columns so that a crossover lies straight across.
- **Schematic, with nothing behind them to scale:** the heads, the ports' spacing, the turbine housings (the simulator gives a volume), the exits (a position
  word), the collector's cone and an X (joints without length).
- **A two-stroke's pipe is to scale already**, lengths and bores. Only its silencer is not wholly so: its length is, its can's width is a guess (2.2 times the
  core, 5 px at least), and a can's 80 mm outlet tube is not drawn.
- **The pressure trace is placed on a path with two wrong lengths** (read): after the main pipe it counts 0.4 m a part whatever `linkLen`, `postLen` and
  `resLen` say, and a muffler as twice its first chamber (1.0 m for a V8's chambered can, which happens to be right; 0.84 for the roadster's 0.87; 1.25 for a V8's three-pass).

## The sizes the simulator uses

Read in `sim/exhaust/slots.fm` (`shape()`) unless said. L is the layout's table (`sim/core/layouts.fm:93` on). "Stated" wins when above 0; a bore stated under
10 mm is raised to it (`slots.fm:50`, `2203`), and refused at a person's input.

| Size | When not stated | Where |
|---|---|---|
| Primary length | L's header x e^(0.98 (Headers - 0.5)), a flat four's second bank x 1.75 | 1090 |
| ...as built | every primary, stated or not, x (1 + spread x -1, -0.5, 0, 0.5 or 1): 600 mm stated is built 564 to 636 at the default 6 % | 1088 |
| Primary bore | 0.46 of the cylinder's bore; after a step x `primStepD` | 1072, 1100 |
| Collector's pipe | 0.38 m (a bike 0.25); the main pipe's area, x 0.85 with more than one collector | 1150, 1156 |
| ...under a turbo of the older boost model | narrowed again by the turbo's level and size: it stands for a turbine | 1141, 1154 |
| Main pipe | L's length x e^(1.39 (Pipe - 0.5)); L's bore | 1186, 1196 |
| Tail | 0.40 m (a bike 0.10); L's bore; two tips 0.15 m each at 0.71 of it | 1188, 1319, 1550 |
| L's bores | x (cylinder's volume / the layout's)^0.45, never under 1 | `engine.fm:462` |
| Chambered muffler | m, then a tube 0.20 m (a bike 0.12), then 0.6 m; bores: pipe x sqrt(1 + 15 mu), pipe, pipe x sqrt(1 + 9 mu). m: L's; mu: the Muffler dial | 1357 on |
| Straight-through | one tube 1.6 m + 0.20; **its shell has no size** | 1422 |
| Three-pass | 0.45 m, 0.8 m, 0.45 m, 0.8 m: 2.5 m of path; **how it folds in the can is not said** | 1455 on |
| With a bypass | the can gains a 0.25 m tube each side; the bypass is 0.5 m longer than the can | 1334, 1530 |
| H | `crossLen`, 0.25 m by default; bore: the pipe's x sqrt(Crossover dial, 0.001 at least) | 1577 |
| Quarter-wave stub, Helmholtz neck | from the note and **the speed of sound in the main pipe now**: they grow as the pipe warms | 1271, 1286 |
| Converter, flap, X, collectors, merges | **no length at all**: a resistance or a junction | 1207, 1225, 1251 |
| Two-stroke | all stated, never derived | `twostroke/chamber.fm`, `build()` |

**Measured:** the program run on every shipped build (306, of them 300 four-strokes; the builder switched on where a build has it off) and each pipe's length and
bore read out, against this table worked in a script. Within 0.2 % (primaries, collectors' pipes, main, tail, the muffler's path) on 283. The other 17: 12 have the older boost model's
narrowed collector pipe; three state a bore under 10 mm, which the loader refused in my probe; two are custom geometries the simulator refuses, so the
layout dial's engine runs. (Four builds agree only with the engine started: the dials' smoothing does not run while it is stopped.) The stub, the neck, tips and steps were checked later, with the pilot.

**The range on shipped builds** (computed): port 1 to the tail 1.5 m (superbike) to 7.3 m (a truck's stack), the median 5.1 m; primaries 0.21 to 1.21 m;
main pipes 0.23 to 4.85 m and 45 to 124 mm.

## Two faults in today's stage

1. **The wrong engine.** `resolveExhaust()` takes the ports, banks and collectors from `engine.layout` alone. With `engine.custom` on, the simulator takes them from the
   custom geometry (`engine.fm:656`, `customLayout()`). 126 of the 300 are
   custom; on 28 the drawing is another engine's, among them `v16-45`, `w12`, `rotary-3`, `bike-triple` and the V-twins. Computed from both rules;
   seen in the application on `v16-45`, which shows eight primaries and "V8 crossplane, 8 into 2". It also reads `engine.cycle` without
   `engine.custom`, where the simulator needs both.
2. **The H-pipe**: the next section.

**Fault 1's cure** (`iex-custom-engine.patch`, ruled by the lead): `resolveExhaust()` now follows `customLayout()`: the custom engine's ports, banks and firing; the table's header split kept, or made
anew for a bank of cylinders with twin turbos; a refused geometry left to the dial's engine. The line under the title says "16 cylinders" where the layout's name does not fit.
- **Checked on all 300 four-stroke builds:** the interface's own code joins every primary to the collector the running simulator joins it to, and has as many sides.
- **Tests:** `ui.exhaust.custom`, `ui.exhaust.custom.stage` (the V16's sixteen primaries pressed at both stages). Broken once each, in `ExhaustModel.cpp`, failing in `ExhaustCustomTests.cpp`:
  the call at 369 (:115, :117, :165), the refusal at 99 (:134), the kept split at 108 (:116), twins at 119 (:124) and 122 (:126), the topology at 125 (:116), the name at 211 (:117).

## Two more faults in today's stage: the first mended, the second not

1. **The crossover behind turbines.** Where a side's collectors end in turbine housings the simulator puts the crossover after the main pipes, whatever `crossAt` says (`slots.fm:543` and `:544`:
   "a crossover there sits after the main pipes"). Today's stage draws it at the head.
   - **24 of the 300 four-stroke builds** (measured: the running simulator has a pipe after the crossover, the field says Head), all with an H of about 2 mm: the flat-plane, hot-vee and pickup twin-turbo
     engines, the twin-turbo straight six, `boost/twin-turbo-v8`, `combo/pack/turbo-v8-dual-all`, a fixture, their parts and every part in `parts/turbos`.
   - **The cure** (`iex-crossover-turbo.patch`, on the lead's word): two lines in `resolveExhaust()` (`ExhaustModel.cpp:462`): after the main pipes where `boost.model` is the machine's and there are turbines.
     The interface's own code then agrees with the running simulator on all 300 builds.
   - **The test:** `ui.exhaust.crossover.turbo`, on `boost/twin-turbo-v8`'s fields; the same V8 unboosted keeps its crossover at the head, as it does under the older boost model. The rule taken out, the model not asked
     and the turbines not asked each fail `ExhaustCustomTests.cpp:183`.
2. **A rotary with `engine.cycle` at two-stroke** gets a two-stroke's pipe. The simulator runs a rotary as itself, and takes the cycle only from a custom engine (`twoStrokeRuns()` in `ui/views/engine/EngineModel.cpp` has the rule).
   One shipped build, a test fixture: `combo/findings/x025-two-stroke-rotary-silent`.

**The title** (`iex-title-by-firing.patch`; VER-F found the four builds). `bike-i4-600`, `bike-i4-screamer` and `bike-supersport-600` fire evenly and were titled "Crossplane I4"; `bike-twin-180` was "Twin 270".
The line under the title now compares how the engine fires, gaps and banks in order: the dial's name where they agree, else the listed one-bank engine it fires as, else its count.
- **Read on all 126 custom four-strokes:** 29 have a title other than the dial's, none a wrong one. A V whose dial is another V's is "6 cylinders": the list has no name for it.
- **Tests, with `iex-custom-cases`:** `ui.exhaust.custom.title`, twenty engines, none of them one the simulator refuses (the title patch's own crossplane eight was, so it proved nothing: replaced). Each of
  these fails at `ExhaustCustomTests.cpp:151`: another first cylinder; the banks named the other way round; a gap 40 degrees off taken as the same; the banks not compared; a custom twin rotor called "2 rotors"; the
  crossplane four not looked for; the straight six's table banks taken for its own.
- **Two questions of the title's are taken out,** which way round the engine runs and whether it has one bank. The first can change no name: every listed layout backwards is itself (VER-F worked all sixteen).
  The second can, for the better (VER-F's find): an in-line four with every cylinder on bank 1 was "4 cylinders" and is "Inline 4". Its "dual" is the simulator's too (read: any odd bank makes two pipes,
  `sim/engine.fm:678` and 705). The titles of all 126 custom four-strokes are as they were.
- **What `iex-custom-cases` changes in the program** is that and no more, all in `ExhaustModel.cpp`: `Firing::same()` (now lines 114 to 132: the loop over "backwards" gone) and `nameOf()` (150 to 164: `oneBank` gone).
  **No line of `customPorts()` changed.** Measured: today's stage drawn for each of the 306 builds at 1128 x 660, before the patch and after: geometry and text the same on all 306 (91 different drawings among them), and every title.
- **As it happened:** the title patch's test had a crossplane V8 whose geometry the simulator refuses, so it carried the dial's name for free and proved nothing. The reviewer's breaks showed it. It is on the branch with that patch;
  `iex-custom-cases` replaces it, and asserts that no engine of the case is refused.
- **Left, LOW (VER-F), before and after the same:** a 90-degree V4 on banks 0 and 2 is titled "Inline 4". The name folds the banks by two as the pipes do, and there two real banks become one. No shipped
  build shows it (only `w12` and `w16` use banks 2 and 3). It is for the one function of [iex-engine-named.md](iex-engine-named.md): banks as they stand for the name, folded for the pipes.
- **With it, for the silencer** (VER-F's two LOW items): the packing on the silencer's own page (`ExhaustTests.cpp:799`), and its row turned by the wheel and not the field written (`:800`).

**What the reviewer's eight breaks of `customPorts()` fail now** (`iex-custom-cases.patch`, `ExhaustCustomTests.cpp`; what is expected was read out of the running simulator):

| Break (line of `ExhaustModel.cpp`) | Case | Fails at |
|---|---|---|
| Two banks on a one-pipe layout stay one pipe (197) | `ui.exhaust.custom`, `bike-cruiser` | :211, :212 |
| Banks 2 and 3 not folded (189) | the same, `w12` | :211, :213 |
| An unevenly firing even count splits (87) | the same, an uneven four with twin turbos | :228 |
| Four turbos do not split (194) | the same, a four with four turbos | :224 |
| An odd count splits (195) | the same, a five with twin turbos | :231 |
| The firing left mirrored (191) | `ui.exhaust.custom.firing`, a four | :183 |
| A rotor by its cylinder's index (190) | the same, `rotary-3` | :183 |
| A rotary's cycle left at 720 (184) | the same, `rotary-3` | :181 |

The crossover's two: "only a turbo a bank counts" and "a supercharger counts too" each fail `ui.exhaust.crossover.turbo` at :288.

## SCOPE, TUNE and the engine brake: eight cylinders on engines that are not eights (`iex-cylinder-count.patch`)

On the lead's word, for three lines: `ui/views/scope/Layout.h:68`, `ui/views/tune/TuneWorkspace.cpp:476`, `ui/app/Cockpit.cpp:186`. Each read `engine.cylinders`, a custom engine's field that stands at 8 in every other
build; each now asks `engine::sizeOf(doc).count`. Seen in the application first, then with the patch, beside the running simulator:

| Build | Page | Before | After | The simulator |
|---|---|---|---|---|
| `v10`, 8,440 rpm | SCOPE | Firing 563 Hz, 8 knock figures | 703 Hz, 10 | `engine.firing` 703.2 Hz |
| `diesel-marine-v12` | TUNE | 8 knock bars | 12 | 12 |
| `truck-15l-six`, switch at High | DRIVE and the bar at the foot | MEDIUM, two of three | HIGH, three | `ecu.brakeCylinders` 6 of 6 |

- **Rebased at 15:00 over W's five** (`w-peak-words` adds an include at the same place of `Cockpit.cpp`). In this patch and in `iex-engine-named` only the include's place changed; every other changed line is the same (compared line by line). The five as they
  stand (count, cases, AIR, two-strokes, the one function) on `f47c2a0`: **816 of 816, nightly 18 of 18**.
- **Refiled twice: a rotary's knock is by face, not by rotor (VER-F).** The first filing gave TUNE two bars on a twin rotor. Seen in TUNE beside the simulator, with 70 octane and 14 degrees more spark:

  | Build | Bars before | Bars now | The simulator, at the same moment |
  |---|---|---|---|
  | `archetypes/rotary-twin-13` | 2 | 6 | `engine.cylinders` 6; retard 11.8 to 14.9 degrees on chambers 1 to 6, none after |
  | `engines/rotary-3` | 3 | 9 | `engine.cylinders` 9; retard 14.5 to 14.9 degrees on 1 to 9, none after |

  TUNE's bars, SCOPE's knock figures and the lamp count those (`layout::chambers()`, `Layout.h:72`; one line more than the three, `ScopeWorkspace.cpp:345`). SCOPE's firing rate stays by rotors. Both rotaries are in the cases.
- **Tests** (`tests/ui/build/CylinderCountTests.cpp`, on the real Spec and the shipped builds): `ui.build.cylinders.scope`, `.tune`, `.brake`. Each old line put back fails its own case and no other; the faces counted as rotors fails `.scope` (:79) and `.tune` (:106).
- **Goldens:** none moves (239 view cases). Nightly cases that open the three: `ui.scope.pictures`, `ui.frame.pictures`, `ui.stages.help.pictures`, `ui.build.tunenightly`, `ui.build.reverse`,
  `ui.build.inspect.pictures`, `ui.build.rows.pictures`, `shell.workspace.scope`, `.tune`, `.drive`, `shell.headless.drive`.
- **Left:** a custom rotary's firing in SCOPE is still half (it asks the dial's name whether it is a rotary): with the one function. `Cockpit.h:114`'s comment still names the old field: its owner's file.

## Three overprints (`iex-overprints.patch`, VER-G's [T4, T5 and T14](ver-g.md))

Each seen in the application first, then with the patch, at the builds and the smallest size named there.

| | Before | Now |
|---|---|---|
| T4, EXHAUST, 14 twin-turbo builds | TURBINES over CONVERTER or HIGH-FLOW: both over the upper lane | TURBINES under its housing where the two, measured, would meet; elsewhere where it was |
| T5, AIR, 11 builds | The two compressors' 1 and 2 over one another where they work at one place | Each at the first free place round its point: to the right as before, else one of the seven others round it |
| T14, AIR, `rotary-twin-13` | 1 over a speed line's number or CHOKE | the same rule: clear of every word on the card, its titles and its numbers, and of both points |

- **No golden moves** (94 cases of the two stages and the frame). A first form of the rule moved seven; it asked for more room than a digit has.
- **Found on the way:** at a high pressure ratio a name could stand on the card's title. Mended by the same rule. A point off the card now has no name on it.
- **Tests,** by VER-G's rule for ink (a glyph's quad less seven texels a side; one texel each may be shared), stricter in that it asks no two glyphs' word: `ui.build.overprint.exhaust`, two builds at 54 widths and two heights;
  `ui.build.overprint.air`, two builds at three sizes with the two points swept over the whole map, together, side by side and apart. **As it happened:** the check's first form read the wrong atlas's size, saw no ink at all and passed on everything; the breaks showed it. It fails now when it
  sees fewer than a hundred inked glyphs.
- **Refiled: the names jumped (VER-G's question).** The first filing chose each place anew every frame. Ten seconds of the running simulator replayed into the page: steady at idle, but at full throttle, where the two points slide past each other, about **100
  jumps** on `twin-turbo-hot-vee-v8-40`, 65 on `straight-six-twin-turbo-30`. A name keeps its place now while that is free, and one driven from it goes over its point (the second's: under): **one move** each. (That replay was made with one rule more in it, which
  decided nothing and is out.) Held by `ui.build.overprint.steady`: past each other along the flow, along the ratio, and apart. VER-G's sweep of all 306 builds at five sizes, over both filings: the three gone, no new row; and its 47 "twin" builds at full throttle, none. (At first, before a point drives a name out, two points side by side have 1 to the left and 2 to the right.)
- **Refiled again: no name far from its point (VER-F).** The second filing looked further and further out for a free place, and kept a far one as long as it was free: 125 px off on `rotary-twin-13`. Both of us then measured it on the simulator's own map: **there no name went over 17 px**; it was on the page's
  own small sketch of a map, shown while the simulator gives none, whose edge the point runs off. So nobody would have met it; the rule is mended all the same, and is shorter: eight places, 8 px off the point, or no name. In 24 s of the running simulator (two archetypes) a point on the map is never without its name;
  with two or four places it would be. Held by `ui.build.overprint.near`, which runs the simulator into the page: within 20 px, never missing, at most a hundred moves.
- **Cost here,** each beside the 6 s that compiling the simulator takes for all of them: `.exhaust` 0.1 s, `.air` 3.6, `.steady` 0.4, `.near` some 6 (7.5 s of two drives). The whole of `.near`, three drives of 24 s, is nightly, `ui.build.overprint.near.pictures`, some 24 s; it makes no picture: the ending is what CMake
  goes by. **The quick form fails under the second filing's rule,** put back whole: 118.7 px from its point.
- **Broken once each,** thirteen ways, all failing: the places 28 px off; four places only; two; the place not kept; no step aside; TURBINES as it was; the names as they were; the words, the other name, the titles, the column of numbers or the points not asked; a point off the card named.
- **The one red, in both whole runs, is not these patches':** `assistant.sim`, "a load's two jobs wait two jobs and one gesture at most, whatever the frames do", `ToolsTest.cpp:588` and `:590`: the load went through where the case wants it to run out of time.
  A control on `7c67c08` with none of my patches: alone the case passes, 5 of 5, with them 5 of 5; with five busy loops beside it, **it fails 5 of 14 without them and 4 of 14 with them.** Why (read, `assistant/src/Inbox.cpp:149`): one frame's `drain()` serves jobs until the queue is empty, so when the
  worker is quick to queue the second job, the frame that put the question serves that too, and there is nothing left to wait for. The case's own race, not a fault a person would meet, as I read it. Its owner's to mend.
- **Left, seen on the pictures, not on VER-G's list:** a point's dot covers the digits of a speed line's number under it, and CHOKE stands close against the lowest speed line's number.

## AIR in a small window of its own (`iex-air-small.patch`)

A detached window goes down to 640 x 440. The compressor map's card is then 356 px wide and some 110 high. Seen in the detached window's own panel, before and after, at 640 x 440, 640 x 700 and 1000 x 440 (drawn offline by the application, with a hook of mine that is not in the patch; not on a desktop's screen).

| Met before | Now |
|---|---|
| The title and "A SKETCH, NOT THE SIMULATOR'S" | "A SKETCH" where the sentence has no room |
| The flow's numbers read as one ("0.000.050.10"); the ratio's over one another | every second, third ... number where they would run together; every grid line stays |
| SURGE, CHOKE, the speed lines' numbers and the efficiency, over one another and the axis | each at the first of its places clear of the words before it; a speed line's number or the efficiency with none is left out |
| "no operating point yet" over the efficiency, at most sizes | lower, where it is clear |

- **No golden moves:** the view cases 313 of 313. A first form moved one, `air.mismatch`: it asked for 1 px between two lines of words where CHOKE stands 0.5 px over the axis. The rule is now that they do not touch.
- **Test:** `ui.build.overprint.small`, 6.5 s with the simulator's compiling: five builds in the detached window from 640 x 440 to 1300 x 700, with no operating point, with two, and with every mismatch warning; then the simulator's map. It also asks that SURGE stands on every map, so that hiding words does not pass.
- **Swept once, not kept:** the 31 archetypes with the simulator running, at three moments and 72 sizes, 6,696 frames: none meet. All 52 builds of the first two folders on the page's sketch: none.
- **Broken once each,** nine ways, all failing (`OverprintTests.cpp:237`, `:238` and `:395` as they stood). The flow's numbers were not caught at first: unthinned they stand 2.4 px apart, so no ink meets, yet they read as one. The case now counts the signs in one run: 28 without the cure, 4 with it.
- **Left, not words over words:** at 440 high the map's column of numbers runs off its card and the window after EFFICIENCY, as do BOOST and TARGET, and a blower's POWER IT TAKES; at 640 wide the blow-off valve's stub covers the first digit of the temperature beside it.

### The second (`iex-air-small-2.patch`)

The two left above, ruled in by the lead. Seen before and after at 640 x 440 with a twin turbo, one turbo with anti-lag, a blower and a natural engine, the same way as the first.

- **Not only there (VER-F, measured):** the column goes by lines wherever it does not fit its card, so in the main window at 1100 x 700 with all six warnings too, where the old one ran off its card and under the cockpit's bar. With no warning at 574 high it changes on two of 90 frames, a huge-inducer build. (The message is refiled to say so; the change itself is the same, byte for byte.)
- **On a stage lower than the frame's lowest (574):** the row of parts gives the cards up to 20 px; the map's column is a line each, what the simulator flags first; the valves' card keeps its valves drawn with a line for each of the rest, or is lines alone; the drive's and the manifold's numbers stand side by side.
  What a card still has no room for, with several mismatch warnings at once, is left out whole. With all six at 640 x 440 the map's card is its titles alone.
- **The temperature** moves beside the stub where it would be covered. **Found on the way:** with the row at its lowest, as warnings already made it, a blower's TWIN-SCREW stood against its pressure; clear now.
- **No golden moves** (313 of 313). A first form moved five; one of them shows a fault of the frame's own, left for the lead's ruling: **in `air.mismatch` (the frame at 1100 x 700, four warnings) the nitrous bottle's line runs off its card.** The same lines would cure it, and would move that golden.
- **The cases ask by name now.** `ui.build.overprint.small`, `.exhaust` and `.air` asked only that nothing meets, which leaving a word out would satisfy (CHOKE left out, for one). They read the frame's glyphs back into words. `.small` has the engine running, and also asks that no word stands off its card, is cut by a clip, or is under the stub: some 8 to 9 s here with the simulator's compiling; `.air` some 10 to 11 beside other work (3.6 s of its own before).
- **Refiled, the test only, for VER-F's list** of words that could go from the first patch and the overprints with no case failing. CHOKE, "A SKETCH", kg/s and TURBINES were held by the first filing of this one; the refiling adds the speed lines' numbers, the efficiency and "no operating point yet" (from 600 high, where there is room), and the ratio's numbers wherever they are thinned. Each taken out once: each fails.
- **Not held:** from 600 high up, with warnings, words off their cards are not asked about: that is the frame's fault above.

### The frame's own (`iex-air-mismatch.patch`)

- **The fault, measured:** at 1100 x 700 with four warnings, anti-lag and nitrous, the bottle's line stood **12.6 px off its card** (its ink), and the golden `air.mismatch` held it so.
- **The cure:** the two lamps' lines close up and the bottle stands beside its lamp; the bars and the valves stay. A card lower still takes the low window's plainer forms.
- **The golden `air.mismatch` is made again,** for this alone. Old picture beside new: they differ on that card only. No other golden moves (318 view cases of 318).
- **Tests:** `ui.air.mismatch` asks that no word is off its card; `ui.air.cards`, 0.2 s, asks it at 41 heights, four widths and none to six warnings, and that no words meet and the valves' card keeps its words. This also covers what the second small patch left out (from 600 high up, with warnings).
- **Broken nine ways, all failing.** One was not caught at first: the bottle beside a lamp that says ON meets nothing, beside ARMED it does; the sweep has both now.
- **Seen here, mended next:** the frame's smallest size did not say VANES at all on a turbo that has them: the map's column has no room for the drawing and leaves it out.

### The nightly red on the baked tip (`iex-overprint-foot.patch`)

`ui.build.overprint.near.pictures`: `rotary-twin-13` had one frame of 1,290 with "a point on the map and no name". The case passed before the simulator window and not after: the engine takes another path. In that frame, in a throttle's blip, the first compressor's ratio is 0.81: its point is some 19 px **under** the map's foot, among the axis's numbers. The drawing did as its rule says; the case knew only of points off the map's left. Now a ratio of 0.9 or less is off the map to it. It still fails with four of a name's eight places, and its nightly form with two. **So one case of mine did move by the window,** a nightly one; the statement above is of the default tier.

### The overprint cases' own entry (`iex-overprint-group.patch`)

| Here, one at a time, a nightly run beside | Before | After |
|---|---|---|
| `ui.build` | 64 s, 37 cases | 48 s, 32 cases |
| `ui.build.overprint` | none | 23 s, 5 cases |

**Pushed together, `782c6d8..0025594`, 22 Dec, 22:04 UTC** (overprints, small, small-2, the group `aea0610`, the foot `0b83dc2`, mismatch), on the lead's word and VER-F's. Before it, on that tip's code: lint 0, no warning; view cases 350 of 350; `ui.build` 58 s, `.engine` 24, `.tune` 41, `.overprint` 25, `.overprint.near.pictures` 47, three at a time: all pass.

### VANES said (`iex-air-vanes.patch`)

- Where the map's column has no room for the ring of vanes, VANES and its opening stand beside DRIVE, on its line. Where it has room, the ring is drawn as before.
- **Four goldens made again,** for that one line: `air.frame.small.dpi1`, `air.mismatch`, `air.scopemap`, `air.scopemap.none.dpi1`. Old picture against new, pixel by pixel: that line only, in each. (`air.frame.small` does not move: its build has no vanes.)
- **Test:** `ui.build.overprint.small` asks for it by name on `tractor-15-inline-six`, now at the frame's lowest stage too. Broken three ways, all failing: not said; over DRIVE's number; a line lower.

### On the simulator window's tip (`5f798bb`, the tables baked)

The queue applies in the lead's order, and with the three overprint patches together before the pilot's; lint 0. **No case and no golden of EXHAUST's or AIR's moves by the window:** 317 of 317 view cases, 22 of 22 build cases of the two stages and the engine's name.

- **Broken once each,** fourteen ways of this patch and four of the first again, all failing. Three were not caught at first, each a blindness of the case, mended: the engine gave no temperatures, so there was no digit to cover; touching is not meeting; a glyph cut at its foot read as whole.


## AIR's warnings on a low stage (`iex-air-warnings.patch`)

Each warning takes a line under AIR's row, and past a point each line came off the cards, with no least. Under 86 px the compressor map loses the 1.00 on its ratio's axis; lower, words stand off their cards. **It is on the branch today:** four, five and six warnings meet it in a window of AIR's own (six at 480 px), at heights `build.overprint.small` did not try. Card N2's seventh line made it show at heights it did.

- **Now:** the cards keep 86 px. Where a line each has no room, the lines that fit stand, two at the least, and the last says "and N more: press for the next". A press turns to the next of them, through all and back. Every part concerned keeps its outline, its line shown or not. The frame has room for thirteen lines, so nothing changes there.
- **By the keyboard:** Tab comes to the line; Enter and Space press it. Hidden, it takes no key.
- **To a screen reader:** a button whose title is those words and whose value is the hidden warnings in full; it is told when they change. Read from the item's own report, not heard through a screen reader.
- **Cases:** `build.overprint.heights` (new, 4.9 s): every height 440 to 599, two widths, none of the warnings to all, five builds. `build.overprint.small`: 480 px and six heights beside it. `air.mismatch.more`, `air.mismatch.keys` (new). The entry `ui.build.overprint` takes some 22 s in all.

| Broken once | Fails |
|---|---|
| the cards' least 85 px for 86 | `overprint.heights`, 9 checks |
| Space does nothing | `mismatch.keys`, 4 |
| the hidden warnings not in the value | `mismatch.keys`, 4 |
| a screen reader's press does nothing | `mismatch.keys`, 3 |
| the reader not told of a turn | `mismatch.keys`, 3 |
| the value always the first turn's | `mismatch.keys`, 2 |
| it takes keys while hidden | `mismatch.keys`, 1 |

**The second patch** (`iex-air-warnings-2.patch`), for what VER-E found no case to hold. The hidden warnings are joined by ". ", not "; ", which one of them has in its own words. `mismatch.keys` also asks that a held key is one press, the menu's button none, and that the focus ring shows. Broken once each: 4, 5, 4 and 1 failures. Whole default tier **1055 of 1055**, `mismatch.keys` among them; no golden moved; nightly not run.

**The third** (`iex-air-warnings-3.patch`), two faults older than the first:

- **The warnings on the stage were in no accessibility item:** a screen reader had the hidden ones alone, none at all where all have room. Each line is a text now ("Check: " and its words), in the order they stand and where they are drawn, then the button with the rest. New case `air.mismatch.spoken`.
- **SURGING, CHOKED or OVER-SPEED stood up to 2.5 px off the map's card** at three heights each: 558 to 560 (inline-five, tractor) and 593 to 595 (hot-vee) with no warning, from 586 with four. It comes up from the card's foot there. `overprint.heights` now surges too, with none, four and all of the warnings: 7.2 s, and 9.1 s with N2's 415 in it.
- **Broken once each:** SURGING as before, `overprint.heights` 5; and in `mismatch.spoken`: the button first, 14; a turn's texts always the first two, 2; the texts a line too high, 2; one id for all, 7.
- **Run:** no warning, lint ok, whole default tier **1056 of 1056**, no golden moved; nightly `ui.build.overprint.near.pictures` and `shell.workspace.air`, 2 of 2, the rest not run.
- **Reviewed:** VER-E's GO for all three ([24, 25, 26](ver-e.md)). VER-E read them as `1886e0f5`, `ec4404bc` and `68580f6a`; filed again since with **the messages alone** changed (no reader hears the application yet; the fault is met in AIR's own window). The code is the same: `git patch-id --stable` before and after, `4f45aee4`, `ef05de40`, `821e1510`.
- **Only a real reader can settle:** seven questions, below. **None can be asked today.**

**With card N2's line over it** (`n2-scroll-feed-ui`, `9f8433c6`, `git am -3`) and 415, every warning at once, in all three cases: the overprint cases and every view case pass, no golden moves. The two lines for it are `iex-air-warnings-n2.patch`: without the cards' least, 4 of the 13 failures in `overprint.heights` are 415's.

### With a real screen reader: not yet possible, and what to try when it is

**A person with a screen reader hears nothing of the application today**, these patches in or out. The items are made and tested in our code, but nothing hands them to macOS or Windows: FunkGui 0.29.0 says of its desktop window "this release has no accessibility mirror" (`desktop/DesktopHost.h:60`, `App.h:231`). VoiceOver or Narrator finds a window with a title. The way to mend it waits on the owner's choice ([accessibility.md](../plan/accessibility.md)). Where this page says a reader "has", "hears" or "is told" something, read: its item says so.

**And who meets the button:** in the main window every warning has room, so there are texts and no button. The button needs AIR in a window of its own at its lowest heights, and only the command line opens that (`--detach air`); OWN WINDOW is SCOPE's alone. That holds for `iex-air-small` and the heights' cure too.

**To try, once there is a mirror; some five minutes.** The keys are the systems' usual ones, not tried here.

1. Start the application from a terminal, in its folder, with a build whose turbo parts do not match (seen in the main window, offline: four warnings; the button and "and 2 more" in the page's own test at that size):
   `--detach air --preset content/builds/archetypes/inline-five-turbo-rally.json --set boost.icFlow=0.05 --set boost.gateSpring=10000 --set boost.chargeVolume=0.0005 --set boost.turbAR=2`
2. Make the AIR window as small as it goes (640 x 440). Under the row of parts: two lines, CHECK INTERCOOLER and CHECK GATE SPRING, then "and 2 more: press for the next".
3. Turn the reader on. macOS: Cmd+F5; next item Ctrl+Option+Right; press Ctrl+Option+Space. Windows: Win+Ctrl+Enter; next item Caps Lock+Right; press Caps Lock+Enter.

| | Do | Hoped for | If not, I would first try |
|---|---|---|---|
| 1 | Next item, until the warnings | "Check: INTERCOOLER rated 50.0 g/s, this engine's match ...", then GATE SPRING, then the button. **Can they be come to at all?** Tab goes to the button alone | the lines as a list's rows |
| 2 | Listen to the words | "Check" helps and does not tire; "g/s", "kPa", "cm2", "A/R" and "-" (a value not known) make sense | the units and "not known" in full in the text for the reader alone |
| 3 | Stand on the button | "and 2 more, press for the next, button", then both hidden warnings to their end (CHARGE PIPES, TURBINE) | the hidden words as the item's description, not its value |
| 4 | Press it, by the reader's keys, then by Enter | it says that something changed, and stays on the button | an announcement of the new lines; the focus set again |
| 5 | Stand on the first warning, then press the button with the mouse | the new words: the item is the PLACE, so its words change under the reader | an id for each warning, not each line |
| 6 | Stand elsewhere; in the main window set the gate spring back to 80 kPa | the change said by itself, or only when come to: which is wanted? | an announcement for a new warning only |

## The pipes' sizes, listened to (`iex-exhaust-listen.patch`)

**The pilot writes nothing into the engine,** nor do EXHAUST and AIR: a press selects a part, no more. Held by `ui.build.exhauststill`. The pipes' and runners' sizes are written by the inspector's rows beside them, on the branch and on `main`. **Three of those rows tick.**

**A gap, for the record (23 Dec):** the pilot landed before the listening patch, so until that one is refiled and in, no case on the branch holds that EXHAUST, its pilot and AIR write no field: `ui.build.exhauststill` comes with it. Judged enough for the while, the lead agreeing: the pilot is off by default, it has no handles, and its nine cases' rig fails on a gesture left open. **Closed at 18:52: `97a0d1e`.**

An idling engine, every size stated at the start, one moved from 4 s: over a second as a row is dragged / at once as a number is typed. The sharpest corner of the sound over the same engine's left alone; * is a tick (3 times, or a twentieth of the loudest sample in a very smooth idle). By the meter, not by ear. `sim/` tree `67b78c96`; with N1's `n1-pipes-glide` the first set of rows was the same to every figure. VER has confirmed both of the tail's on another bench.

| Row | roadster | `first.json` | twin-turbo V8 |
|---|---|---|---|
| tail length, 0.40 to 0.70 m | 74* / 76* | 332* / 725* | 935* / 55* |
| packed resonator's length, 0.40 to 0.80 m, kind 3 fitted | 59* / 66* | 77* / 115* | 65* / 79* |
| tail bore, 45 to 60 mm | 1.5 / 3.7* | 4.9 / 23* | 7.3* / 28* |

On `main` (`56280731`): the tail's length 82* / 50*, 499* / 580*; its bore 1.3 / 3.7*, 4.6 / 20* (roadster, `first.json`).

The V8's 7.3 is a tick by the finer limit the reviewers use, a fiftieth of the loudest sample: 4.5 times the louder of its idles at the old and the new bore.

**Quiet:** the primaries' bore, length, spread and step; the collectors' length, bore and volume; the main pipe's bore and length; the muffler's length and dial; the resonators' note and bore; the post and link lengths; the crossover's and the bypass's; the runners' bore and length. The muffler made smaller passes the limit on the roadster (6 times), seconds after the change: the sound is brighter, not a tick. `v12-65` idles too roughly to show any of this.

**Three causes,** each tested by changing that one thing in a copy of `sim/`, never here:

1. **The walls' filters come on, and go off, in one sample** (the tail's length; a cold start; the engine's bore) (`sim/exhaust/duct.fm:329`, `wallOn`): a pipe that loses under half a dB has none; one lengthened past it (the tail) gets them with the state they were left in, and one that falls under it loses them at once. With them always on, the two lengths fall to 3.2 times at most.
2. **The tail's impedance steps once in 16 samples** as its bore glides, and the sound that leaves the tail is its flow's change from sample to sample (`network.fm`, `solveOpen`). With it moved every sample: 5.9 times at most, no tick.
3. **A pipe's order of filtering turns in one sample** (`filtFirst`; `slots.fm:1599`, `filterFirst`; `duct.fm:470`, `:518`): the packed resonator's length. **G's find that it was no wall switch; I had put it down to one, twice, and wrongly.** Counted by frame on `3c625e09`, all three engines: no wall goes off in that row; the order turns in the click's frame or the one before.
   With the order held and the walls left as they are, dragged / typed: roadster 0.89 / 0.89, `first.json` 4.0 / 3.4, the V8 2.0 / 2.9, all under the limit. With the walls always on the pipe loses more a pass, so its order never turns: that is why the controls cured it. Holding the order is a test and no mend: it is there to keep the pipe passive.
   Elsewhere it is not heard: the bore +12 % moves only the three-cylinder and the kei by it, and the cold starts have 68 turns in 26 files, none over 1.1 times its surroundings. Heard on: the bore at idle and the cold start; not under a pull with a size moving.

Ruled out on the way, for the tail's two rows: `slots.fm`'s `filtFirst`; the open end's filter.

**The first cause needs no edit.** The half dB moves with the gas's temperature. 306 of the 308 shipped files, a cold start, 6 s idling, four blips, a pull and letting go: 64 engines switch, 273 times, and **two click, once each, as they catch,** on `main` too:

| File | When | Sharpest corner, today / `main` | With the filters always on |
|---|---|---|---|
| `parts/engines/three-cylinder-10-turbo` | 0.475 s | 0.247 / 0.237 | 0.0013 / 0.0010 |
| `parts/engines/kei-660-triple-turbo` | 0.556 s | 0.156 / 0.152 | 0.0010 / 0.0011 |

One start each, throttle shut. Their archetypes have the same exhaust and are quiet by the moment's luck. Two jolts were looked at and taken out: the 2.0 common-rail diesel's own knock, and the modelled pop (`Pop::fire`) in `parts/cams/kei-660-triple-turbo`. **As it happened:** my first count said none; it had read the builder's pipes alone, and most files use the older exhaust.

**The same switch on an edit of the bore** (asked by the lead, 23 Dec; `sim/` `3c625e09`, the third window's). The engine idling, 0.5 s on the starter, the first write at 4.0 s, the bore +12 %, each switch held against the engine left alone and the filters always on.

| | Archetypes | Engine parts |
|---|---|---|
| Files | 31, two rotaries without a bore | 31, two of them rotaries |
| A pipe's filters switch | 7 | 8 |
| **The switch clicks** | **1: `three-cylinder-10-turbo`** | **1: the same engine** |
| dragged out over 3 s and left | 12 moments of 12, 0.42 to 10.6 times the idle's loudest; always on 0.02 | 9 of 12, 0.08 to 0.20 |
| held 1.5 s and given back | 12 of 12, 0.13 to 6.3; always on 0.06 | 12 of 12, 0.20 to 1.3; always on 0.04 |

- **VER-G's drive,** out over a second and back at once, with `n1-shape-returned`'s line: the same two files and no other, 6.7 and 2.1 (VER-G's count over every file; the control mine). Its other five rows are the same with the filters always on: the bore's own jump. Given back one frame later that drive does not click at all.
- **A floor, not a total:** +12 %, the bore, at idle. With a second on the starter and the first write at 5.0 s the same drag of the same engine reached 0.28.
- **Another jump, no switch:** some half a second after a held bore is given back, up to 0.62 of the loudest on `small-block-57-carb`: the sizes landing, by the reading; not tested.

**The second measure of G's mend** (`g-wall-switch.patch` `41fe1bba…`, over `g-valvesolve-default-0`; `sim/` `60b4cacd`; 07:17 to 08:24, 23 Dec). **What comes on is cured. What goes off is not touched, and still clicks on an edit.** The mended tree against the same with `exhaust.wallSeed` 0.

| | Seed 0 | Seed 1 |
|---|---|---|
| Cold starts, 306 files (2 not loaded): switches over 3 times their surroundings | 3: 22.08, 8.86, 7.87 | 1: 8.86, the common-rail diesel's knock. 36 files move, as G has it |
| Tail length, dragged / typed: roadster; `first.json`; V8 | 82* / 50*; 499* / 580*; 986* / 97* | 1.1 / 1.0; 2.2 / 2.7; 3.6 / 4.8 |
| Packed resonator's length (**not this cause:** the third, above) | 55* / 61*; 74* / 93*; 68* / 114* | the same to every figure |
| Tail bore typed (the other cause) | 3.7*; 20*; 30* | the same |
| **The bore +12 %, `three-cylinder-10-turbo`,** twelve moments, the worst corner over the idle's loudest: dragged | 10.6 | **0.40** (12 of 12 over 0.03) |
| held 1.5 s and given back | 6.3 | **0.40** (11 of 12) |
| the engine part, dragged; held | 0.20; 1.3 | **0.20; 0.19** (10 and 9 of 12) |

- **It is the switch off.** Counted by direction over all 62 files at four moments: none that comes on is over 0.03 of the loudest and twice its surroundings, but where another goes off a block later. Of those that go off, the three-cylinder's are, up to 47 times their surroundings, and 0.38 of the loudest where the filters held on throughout give 0.03.
- **Tested:** the seed kept and no filter let go off again (`iex-click-control-neveroff.diff`): the three-cylinder dragged, at most 0.07 (the part 0.035). A trial, not a proposal: it keeps a cooled pipe's losses on. That it is not the order (the third cause) was tried too: with the seed and the order held, 0.39 and 0.40 as before (the part 0.20 and 0.21).
- **The resonator's row** went silent in that trial for another reason (the third cause, above). It cannot judge a mend of the walls.
- **No other engine:** of the seven archetypes and eight parts that switch, `v6-35-twin-turbo-pickup` and `pushrod-v6-38` have a sharp corner at a switch, and the same one with the filters held on. `boxer-four-turbo-unequal`, one moment of four, 0.034 for 0.015: at the limit.
- **The field:** with the seed at 0 all 496 runs of the bore are the figures of before the patch, to the last digit.
- `iex-click-counter-2.diff` is the counter over G's patch, the two directions apart; `EACH=1` prints every switch. `iex-click-counter-order.diff`, over the simulator as it is, counts the turns of the order too; `SW=1` prints them by frame in `build.zrows`.

**The second measure of G's open end** (`g-solve-open.patch` `1751a3c3…`, over `g-valvesolve-default-0`; `sim/` `04bfb68e`; 08:53 to 09:12, 23 Dec). **The tail's bore is quiet.**

| The tail's bore, by the listening case's meter, the tick over its limit | Without, four moments | With, twelve moments |
|---|---|---|
| 45 to 60 mm typed: roadster; `first.json`; V8 | 0.78-0.86; **2.36-2.59; 2.87-4.28** | 0.32-0.34; 0.29-0.32; 0.38-0.49 |
| dragged | 0.32-0.35; 0.48; 0.79-0.81 | 0.32-0.35; 0.15-0.17; 0.19-0.23 |
| 60 to 45 mm typed | 0.62-0.69; **1.68-1.90; 2.19-3.20** | 0.26-0.32; 0.30-0.35; 0.41-0.55 |
| dragged | 0.30; 0.49-0.51; 0.83-0.84 | 0.28-0.29; 0.14-0.15; 0.18-0.21 |

- **0 of 144 fail** with it, by any check. `build.zrows`: the bore's six figures move and the other 48 are the same to the digit; typed 1.4, 2.8 and 4.5 times the idle's own (3.7, 19.9 and 30.5). G's 3.15 on `first.json` is under the case's limit, for the case holds the sound to the louder of the two idles and to 0.03 of its loudest sample.
- **The row is in the listening case,** `iex-listen-tail-bore.patch`: the whole case, 66 listenings, at moments 0, 2000 and 3680: none fails, the most 0.51. Without the mend two fail and no other.
- **Not measured:** other engines, a bore moved with the engine pulling, and the two mends together.

**Under load** (23 Dec; `sim/` `3c625e09`, G's seed off, and on as `41fe1bba` has it; the engine dyno holding the speed, `build.zload` and `build.zsteady` in the harness).

- **As shipped, nothing clicks under load.** Every file as it is: idle, 2000 and 3000 rpm at a quarter throttle, 2000 at full, idle. 300 of 306 ran (12 of them needed 2 s of starter; 6 do not start on that either and are not judged: `large-diesel` and its combo, `cams/compression-brake`, three findings of `combo/`). Four click as they catch, a wall coming on: the three-cylinder and the kei, archetype and part each. With the seed none does.
- **With other sizes on the pipes an engine clicks as it warms, at a steady speed, nobody touching it.** Three builds with `build.zrows`' sizes, with and without a packed resonator (`probes/iex-steady-*.json`, to be loaded as they are), each held for a minute at 1500, 2000, 2500 and 3000 rpm and 0.15, 0.25 and full throttle; every line in `probes/iex-steady.txt`.

| Build | Clicks in a minute, seed 0 | Seed 1 | Worst, seed 0 / 1, over its surroundings |
|---|---|---|---|
| `first.json`, no resonator | 1 in each of 12 runs | none | 45 / - |
| roadster | 1 in 8 runs of 12 | none | 12 / - |
| twin-turbo V8 | 1 in each of 12 | none | 99 / - |
| `first.json`, packed resonator | 1 or 2 | 0 or 1 | 184 / 86 |
| roadster, packed resonator | 2 | 1 | 37 / 24 |
| V8, packed resonator | 0 to 2 | 0 or 1 | 192 / 70 |

  Each once, as that pipe's gas passes the half dB (3 to 52 s after the start, sooner the harder it pulls), and not again: not a ticking. **What the seed leaves is the third cause:** every click left lies within 2 ms of an order's turn, which the wall's coming on brings about.
- **A size moved under load,** the nine rows at 2000, 3000 and 4500 rpm, full and a quarter throttle, two moments: what clicks is the wall coming on, the order turning (the resonator's row), and the open end (the tail's bore typed: 9 times the V8's own corner at 4500 rpm, a quarter throttle). With the seed, at 2000 rpm: the order's, and four of a wall going off on `first.json`, 3 to 17 times their surroundings.
- **Put right:** the cold sweep's pull "with the speed held from 1500 rpm" was none: `holdSpeed` is a driver on the same throttle, and at full throttle the engine ran up to its limiter (the roadster 6,900 rpm). The clicks it found come in the first second, before that.


**G's wall switch as refiled, the seed and the 2 ms fade: CURED** (`g-wall-switch.patch` `e8a9d9a4…`, over the fourth window's stack as filed that day: N1's 2 s pipes and `g-solve-open` `1fd397ae…`; `sim/` `9f3b4980`; 14:53 to 16:28, 23 Dec). `exhaust.wallSeed` 1, beside 0, which takes both away.

| | Off (0) | On (1) |
|---|---|---|
| The bore +12 % on the 62 engine files, four moments: a wall's switch over 0.03 of the loudest and twice its surroundings | 21 of 430, all the three-cylinder's | **none of 428** |
| The three-cylinder, twelve moments, the worst at a switch over the idle's loudest: archetype, dragged; held and given back | 0.35; 10.2 | **0.009; 0.011** |
| its engine part | 0.21; 2.0 | **0.008; 0.009** |
| Cold starts, 306 files: switches over 3 times their surroundings | 3 | 1, the common-rail diesel's knock |
| The tail's length, dragged / typed: roadster; `first.json`; V8 | 76* / 73*; 696* / 438*; 901* / 122* | **1.0 / 1.0; 2.4 / 2.6; 3.7 / 4.2** |
| Every shipped file under load, 288 running of 306, 334 switches and turns | not run on this stack | **no click** |
| A minute at a steady speed, three builds with other pipes, no resonator, 36 runs | not run on this stack (32 clicks on `3c625e09`) | **none** |

- **Not its business, and as before:** the packed resonator's length, 44 to 100 times, the same to every figure with it on and off; and with a resonator fitted, 34 clicks in 36 steady minutes (I first wrote 63: a click was counted at the wall's switch and again at the order's turn 2 ms after it; `probes/iex-steady.txt` has both lines), each within 50 ms of an order's turn. Both are the third cause, `g-filter-order`'s.
- **36 files move** on a cold start, as many as with the seed alone. What they sound like was not judged here but for their clicks.


**G's filter order: CURED** (`g-filter-order.patch` `2293c66e…`; refiled since as `5d132f50…`, a case more, the same `sim/` `96d0993b`; over the wall switch; 17:53 to 18:45, 23 Dec). Beside the same runs without it, on `9f3b4980`.

| | Without | With |
|---|---|---|
| The packed resonator's length, dragged / typed: roadster; `first.json`; V8 | 44* / 49*; 44* / 100*; 67* / 82* | **0.75 / 0.73; 0.57 / 0.88; 1.0 / 1.0**; at three moments more 0.55 to 1.22 |
| A minute at a steady speed, six builds, 72 runs | 34 clicks, all with a resonator | **none**, 252 switches and turns |
| Every shipped file under load | no click | no click of 333 |
| The bore +12 % on 62 files | none of 428 | none of 428 |
| Cold starts | the diesel's knock | the same |

- The other eight of the nine rows are the same to every figure.
- **More than 18 files move:** G's hash has 18; over my cold start and my loads 32 do, 14 of them not on that list. A longer drive meets the order's turn in more files. None clicks; how they sound otherwise was not judged here.
- **So all three causes have a mend that measures good:** the walls (`g-wall-switch`), the open end (`g-solve-open`), the order (`g-filter-order`).

- **The harness, to measure a mend with** (`patches/`, `git apply`, not for landing): `iex-click-harness.diff`, one test file: `build.zstart`, the cold start over every shipped file; `build.zbore`, the bore written in place; and `build.zrows`, nine rows dragged and typed. How each is made is in its head. `iex-click-counter.diff`, in `sim/`: the filters' switches counted, in the telemetry's `latched` and `hysteresis`. The two controls: `iex-click-control-walls.diff`, `iex-click-control-z.diff`. Over the fourth window's stack with `g-wall-switch` (`sim/` `9f3b4980`): `iex-click-counter-stack.diff`, walls and orders counted, and `iex-click-control-order-held.diff` (`patch -p1`), the order held.
- **The case as it is now** (`iex-listen-moved.patch`, in place of `iex-exhaust-listen` and `iex-listen-limit`; what follows this line is of the older form): on `Listen.h`, three moments of each engine, 78 listenings, some 9 minutes. Read at 13 moments of the cycle on `sim/` `5a71fa80`, 780 listenings, none over; the most of a tick's bound 0.66, of a thump's 0.75, of the first write's 0.62 and 0.65. Broken, of 78: one sample of 0.0035 in one ear 76; a half sine 0.01 high, 2 ms, at the first write 78; a jump of 0.0005 78; nothing sent 78; a row's first pipe only 60; the glide taken away 33. A press that writes: `exhauststill` red, on EXHAUST with its pilot and on AIR. The whole default tier on it, over 7aa2c50: **1006 of 1006**.
- **Refiled for VER-F's and the lead's change:** a grid between mine read the V8's runners' bore, typed, at 0.92 of the thump's bound, 5440 samples on. My own run of the runners' rows at every 80 samples, 75 starts an engine, has the same 0.92 and nothing else over 0.80. That moment is played now (81 listenings, some 10 minutes), the row is filed by name with its figure, and the bound stays 1.7. With `TEE_LISTEN_ROOM=0.9`, which a simulator window asks, the moments of the case are green.
- **What a bump at the first write must be to be heard:** VER-F found 0.005 passing on all three engines. The first write's thump has a bound for each engine now (0.5, 0.5 and 1.0 for 1.2). My first try, 0.35 on `first.json`, was drawn from three moments and was wrong: VER-F read 0.43 there with nothing wrong. **Read again with every row typed at all 75 starts on the three engines, 2250 writes:** 0.41, 0.43 and 0.78 at the most, VER-F's two figures the same to the digit; each engine's worst moment is played. A half sine 2 ms long, 300 samples after the write, red of 26, 26 and 29 on the roadster, `first.json` and the V8: 0.0025: 0, 26, 0; 0.0035: 3, 26, 0; 0.005 and 0.0075: 26, 26, 0; 0.01: all. On the V8 an eighth of its loudest sample passes.
- **The case,** `ui.build.exhaustnightly.listen`, some 5 minutes: ten quiet sizes on three engines, dragged and typed, 60 listenings. The three rows that tick are named in its head and come in with their mend. `ui.build.exhauststill` takes under 0.1 s.
- **Refiled after VER-F's NO GO, which was right:** the first form passed with nothing sent to the engine, and with a bump of 2 ms louder than the idle at every write. Now every pipe of a row is read back out of the engine; each ear must differ; the corner is taken over a millisecond too; the reference is the louder idle of the old size and the new;
  and what the first write sets going, against the engine left alone, must begin smoothly. That last one is what sees a single bump: a meter over the whole sound saw it in 2 of the 30 typed rows.
- **Refiled once more for VER-F:** a jump on the write's own first sample was not heard, for the recording began with that sample. It keeps the frame before the write now.
- **Where in the engine's cycle the hand goes down matters** (IE-C, VER-G). Twelve moments, the starter held 0 to 8800 samples longer, 720 listenings with nothing planted: one failed, by a hair. The thump's limit is 1.7 now (the rows reach 1.41) and that of the first 20 ms a third of the idle's loudest (they reach 0.22). VER-F's own twelve agree.
- **What the wider limit let through, a lasting jump, a sharper question catches:** a pipe's change takes over 4 ms to reach the tail, so until then the two engines must sound the same to the last bit. They did in all 720. The case asks it of the first 2 ms.
- **Broken, of 60 listenings:** a lasting jump at the first write, of 0.01 or of 0.0005, 60 fail; a half sine 0.01 high and 2 ms long at each write, at the first only, or 6 ms late, 60; one sample of 0.01 in one ear, 60; nothing sent, 60; a row's first pipe only, 48 (the runners' rows are one value each); the exhaust's own glide taken away, 21. As it is: none. (Nothing sent, and the first pipe only, were run on forms before this one, by checks that have not changed.) A press that writes a field: `ui.build.exhauststill` fails, on EXHAUST and on AIR.
- **The tick's limit, 0.03 of a very smooth idle's loudest sample for 0.02** (`iex-listen-limit.patch`). VER-F heard every row at 41 moments of a whole cycle on the third window's simulator (`sim/` tree `3c625e09`): 3 of 2460 over, all the V8's main pipe's bore typed, 0.0216 at most. My own six moments, 3440 to 3840 samples: 1.00 to 1.08 of the old limit, 0.67 to 0.72 of the new. The case starts at one moment, where the row reads 0.70: as filed it is green. Broken there, of 60, old number and new: one sample of 0.0035 in the left ear 58 and 58; of 0.01, 60 and 60; the exhaust's own glide taken away 20 and 19 (lost: the V8's main pipe's length typed, 0.024). No row is heard sooner than 190 samples, 3.96 ms.
- **What it does not hear for certain:** a bump of 0.01 half a second after the last write: 28 of 60 (VER-F, at the narrower limits).
- **The whole tier,** over the pilot's five, on the tip of 00:24, an earlier form of the case: **1002 of 1002**, nightly **20 of 20**.

## SCOPE's valve marks: the longest stretch open (`iex-scope-events.patch`)

For the simulator window's step, with S1's `s1-scope-lift`. SCOPE's `events()` kept the last opening and the last closing in the cycle. On S1's curves ([s1-scope-lift-curves.csv](s1-scope-lift-curves.csv)):

| Curve | Stretches open | Marks, old rule | Marks now |
|---|---|---|---|
| A V8's exhaust with the shipped compression brake | 136 to 365; 696 to 25, over the cycle's end | 696, 365: the one's opening with the other's closing | 136, 365 |
| A V8's exhaust with a second event | 136 to 365; 567 to 654 | 567, 654 | 136, 365 |
| A four's floating intake | 356 to 585; the bounce 596 to 627 | 596, 627 | 356, 585 |

- **Today's simulator:** 96 curves (both valves, 48 shipped builds, at full throttle): one stretch each, and both rules give the same marks. No golden moves. 
- **Over S1's six as filed at 15:33** (`s1-scope-lift` 8bd5c3de…): 96 curves of the same builds, one stretch each and the same marks. In the running engine, a V8's second event at 560: old marks 567/654, now 136/365; a four at 1.08 of its float
  speed: old 596/626, now 356/585. The shipped brake's event, switched on at 2,000 rpm (with it on an engine does not start; S1's way): old 696/365, now 136/365.
- **Test:** `ui.scope.events`, S1's degrees, a bounce in two parts, an event before the lobe and a lobe over the cycle's end. Broken once each (`ScopeWorkspace.cpp:93`, 93, 91): the last stretch taken, the first taken, the cycle's end not crossed: each fails it.

## AIR: a custom engine drawn with another's runners (`iex-air-custom-engine.patch`)

Found by VER-F; mine by the lead's word, for this cure alone. `resolveAir()` read `engine.layout` and never `engine.custom`.

- **Seen:** `v16-45` in the application with eight runners, "V8 crossplane 5.8 L"; with the patch sixteen, "16 cylinders 5.8 L" (on the private page).
- **Measured on all 306 builds, the interface's own code against the running simulator:** before, the count of runners differs on 18 (17 four-strokes and `x025`), a runner's area on 51, the litres on 6. After: none
  differs, in count, area, length or litres.
- **The second half of the fault:** the area came from a share of the dial's litres and the dial's bore over stroke, not from the cylinder. It is what RAM NEAR is worked out from. RAM NEAR moves by 50 rpm or more on
  48 builds: a rotary's from 8,828 to 5,066, a sports bike's by some 6 %. **The three listed rotaries and a few listed engines at the simulator's size limits change too**, custom or not: the same line cures both.
- **Left:** a two-stroke keeps the dial's count (it breathes through its ports, and agrees on all five shipped). The compressor's map follows the litres, so it moves only where they did.
- **The five two-strokes** (the reviewer's probe skipped them): right today and with the patch, beside the running simulator. `kart`, `mx125` and `utility` 1 runner, `road-twin` 2, `triple` 3; area, length and volume within 0.2 %.
  Held on the five files against the running engine by `ui.build.air.twostrokes` (`iex-air-two-strokes.patch`).
- **Tests:** `ui.air.custom`, `ui.air.custom.stage` (the lines counted at the head, at both stages). Taken out one at a time in `AirModel.cpp`, each failing in `AirCustomTests.cpp`: the count at 240 (:127, :177), a refused
  geometry at 240 (:137 on), rotors at 241, the name at 242 (:130), the litres at 244 (:129), a rotary's bore at 236 and the cylinder's own at 303 (:128), a two-stroke at 237 (:143).
- **Goldens:** no `air`, `exhaust` or `frame` one moves (the demo has no `engine.custom`). The nightly cases that open AIR: `shell.workspace.air`, `ui.stages.help.pictures`, `ui.frame.pictures`, `ui.exhaust.sheet.pictures`.

## AIR: a point on the map keeps its name (`iex-air-named.patch`)

The soak's red of 31 Dec: `ui.build.overprint.near.pictures`, `rotary-twin-13`, frame 1210 (IE-C's finding). In a blip the first point passes between CHOKE and
the axis's 0.15; the eight places round it were all taken and its "1" was left out for that frame. A name that goes for a frame is a flicker, so the page is mended and the case keeps its "never".

- **The page:** the eight places are tried first, as they were. Where all are taken, a point on the map takes the place with the most room on three rings round it (13, 16 and 19 px; the case allows 20), clear of the words' ink. A point past the map's edge keeps the old rule: with the rings there its name came and went more often than before (60 times for 22).
- **What a person sees change:** that frame. Of the nightly's three drives, 1290 frames each, nothing else differs in its figures: the names' moves, the frames with both names.
- **How rare it was:** over 128 cards drawn by the overprint cases (23 of them with a map 200 px high or more), some point of the map lost its name on 127. On a card too low for its words one still can.
- **The test:** `ui.build.overprint.named`, new, in `ui.build.overprint` (default tier, 1.6 s): 18,020 places of the point on the narrowest card with a map 200 px high; every one has both names, and a name past the eight is over no word.

| Broken | Fails |
|---|---|
| no rings (the page as it was) | `.named`, `OverprintTests.cpp:674`: 134 places with a name missing; and `:673` |
| the rings blind to the words | `.named`, `:666` |
| the rings used past the map's edge too | `.near.pictures`, the moves over their bound: 113 for 100 |

**State:** no warning, lint ok (756), dangling check clean, the whole default tier **1104 of 1104**; nightly, only `ui.build.overprint.near.pictures`, passed.

**VER-G's GO on it, with three LOWs ([ver-g.md](ver-g.md), section 50). `iex-air-named-2.patch`, over it:**

| VER-G's LOW, by VER-G's own probe at 640 x 700 | `iex-air-named` | with the second patch |
|---|---|---|
| 1. A name slid into the open still past 17.6 px | 7 of 11 slides | **0 of 11** |
| 3. A name nearer the other point than its own, of 106,482 places | 860 (549 before either) | **639** |
| 2. A name missing, the second point close by | 8 | **8, left so** |

- **1:** a place on the rings is kept only while the eight stay taken. **3:** on the rings, a place nearer the name's own point comes first; what is left is mostly among the eight, whose order is as it was.
- **2 is not cured:** the second name choosing first in those cases saved 2 of the 8 for thirty lines. At 900 x 700 none is missing.
- **`ui.build.overprint.named` holds both,** each broken once: a ring place held like the eight, 1376 names past the eight for 200 at the most (`OverprintTests.cpp:683`; 118 now); its own point not asked for, 55 of them nearer the other for 20 (13 now).
- **State:** no warning, lint ok (756), dangling check clean, the default tier **1104 of 1104**, `ui.build.overprint.near.pictures` green with the same moves as before.

## AIR's names in a running engine: what the case holds (`iex-near-on-map-v3.patch`)

N4's tier of the turbo window (`n4.md`, 1 Jan): `ui.build.overprint` red at `seen > (frames - 150) / 4`: the twin rotary's two names in 73 frames of 300, for over 75.

**The count was a poor guard.** Most of its frames had a point past the edge of AIR's own small map, where a name may go. On N4's order (`sim` 6cbeda86) the displacement moved by -4 to 4 hundred-thousandths reads 73 to 80. And an engine that only idles passed it.

**What `.near` holds now,** of each point by itself, whoever's map is drawn: on the map its name is there in every frame; it is on the map in 20 frames at the least; it goes 100 px along it. Over the nine nudges, on N4's order and on the branch's tip, no name is lost in any of the three drives, and the least of the rest are:

| Drive | Frames on the map, point 1 and point 2 | Along the map, px |
|---|---|---|
| the hot vee, the simulator's map | 298, 298 | 388, 395 |
| the rotary, AIR's own map | 47, 294 | 431, 335 |
| the hot vee let go at frame 255 (new) | 244, 244 | 392, 399 |

**What `.named` holds more:** each point in turn off the map, the other at every fourth px of it keeps its name. Past the right edge (VER-F's LOW on v1: no drive has the first on the map and the second past it); and over the card's left edge, its disc cut in half.

**A cut disc (VER-F's LOW on v2).** v2 took a disc cut by the card's edge for none, and the other point's name for lost, where the page was right. Reproduced on the tip with the hot vee let go at 255: at frame 266 the second's disc is 11.8 px wide for 13, and the "1" is drawn in its place. A point is now known by its own radius and its own middle, which a cut leaves as they were.
VER-F's own short pull (let go at 240) was not red here, on the tip nor on N4's order; VER-F ran another tree.

**One older line is gone:** it asked both names wherever both flows were 0 or more, so also of a point past the right edge: a false red of the same kind, though I have not seen it red. Each point's own line has all its frames but those with a ratio under 1, where no name is promised: 14 at the most in a drive, and every one had its names.

| Broken | Fails (`OverprintTests.cpp`) |
|---|---|
| a cut disc not taken for a point (v2's fault) | `.named`, the sweep's two lines; `.near`, 1 frame of 244 |
| the first's name goes when the second is past the right edge | `.named` 727: 2378 places; `.near` green |
| the second's, when the first is | `.named` 727: 2378; `.near` 845: 228 of 298 |
| the first's, when the second is left of the map | `.named` 727: 2378; `.near` 845: 54 of 244 |
| the second's name left out at some places on the map | `.named` 706; `.near` 845 |
| the engine never started | `.near` 846 |
| no pedal and no speed held | `.near` 847 |

**State:** no warning, lint ok (784), dangling check clean, the default tier on the branch's tip **1127 of 1127**, the nightly `.near.pictures` green there. `.near` takes 6.5 s for 4.
**Not run:** the whole tier on N4's order. It does not apply on N4's own tree over `1d41b0ad`, which has not the `.named` case.

## The first write, listened to at every moment (`iex-listen-first.patch`)

**The rule (the lead's, 31 Dec): the fine scan is the nightly; no moment is picked by hand for the first write. The same case with `TEE_LISTEN_ROOM=0.9` runs before each `sim` window's bake.**

**Why.** What a typed size leaves in the engine's next pulse can be there for writes in some 60 samples of a cycle of 6000 and gone 8 samples on, and it moves with every `sim` window. The nightly
played most rows at one moment. A scan at every 80 is no answer: at 2ad8e81 it read 0.382 at 4320 where 4328 reads 0.566.

**What the cases' moments missed:** the first write's thump in 20 ms, of the idle's own; the bound 0.5 (the V8's was 1.0). Every row typed. The 14 rows under 0.1 everywhere are left out.

| Engine | Row | At the case's moments, `1d41b0ad` | Worst of 75 (every 80) | Worst of 750 (every 8) | Worst of 750 on the turbo stack |
|---|---|---|---|---|---|
| roadster | the primaries' length out | 0.058 at 2160 | 0.193 at 1680 | 0.193 at 1680 | 0.193 at 1680 |
| roadster | the collectors' length out | 0.023 at 2160 | 0.108 at 2960 | 0.117 at 2896 | 0.117 at 2896 |
| roadster | the main pipe's length in | 0.083 at 2160 | 0.309 at 320 | 0.335 at 352 | 0.335 at 352 |
| roadster | the muffler's length out | 0.259 at 2160 | 0.452 at 1760 | 0.453 at 1776 | 0.453 at 1776 |
| first.json | the primaries' bore out | 0.003 at 5600 | **0.688** at 1040 | **0.688** at 1048 | 0.017 at 2448 |
| first.json | the primaries' bore in | 0.002 at 5600 | 0.241 at 960 | **0.548** at 2264 | 0.013 at 5296 |
| first.json | the primaries' length out | 0.015 at 5600 | **0.596** at 1040 | **0.690** at 1048 | 0.062 at 4576 |
| first.json | the collectors' length out | 0.008 at 5600 | 0.374 at 2400 | **0.690** at 1088 | 0.054 at 4632 |
| first.json | the main pipe's bore out | 0.013 at 5600 | 0.147 at 2240 | 0.247 at 2232 | 0.021 at 2688 |
| first.json | the main pipe's length in | 0.025 at 5600 | 0.063 at 1520 | 0.076 at 1456 | 0.120 at 2448 |
| first.json | the muffler's length out | 0.109 at 960 | 0.120 at 1520 | 0.123 at 1464 | 0.205 at 2448 |
| V8 | the primaries' bore out | 0.005 at 3840 | **0.537** at 5200 | **0.541** at 5336 | 0.016 at 2720 |
| V8 | the primaries' bore in | 0.004 at 3840 | **0.569** at 5200 | **0.571** at 5264 | 0.012 at 2912 |
| V8 | the primaries' length out | 0.012 at 3840 | **0.543** at 5200 | **0.563** at 5240 | 0.082 at 1744 |
| V8 | the collectors' bore out | 0.003 at 3840 | **0.557** at 5200 | **0.558** at 5208 | 0.012 at 5992 |
| V8 | the collectors' length out | 0.010 at 3840 | **0.548** at 5200 | **0.548** at 5200 | 0.051 at 512 |
| V8 | the main pipe's bore out | 0.026 at 3360 | **0.543** at 5360 | **0.543** at 5376 | 0.051 at 3408 |
| V8 | the main pipe's length in | 0.030 at 3840 | **0.556** at 5200 | **0.560** at 5176 | 0.143 at 1744 |
| V8 | the muffler's length out | 0.234 at 5440 | 0.251 at 5600 | 0.263 at 5576 | 0.332 at 5672 |

**The cause was the turbine, not the pipes and not the meter.** Left alone, `first.json` on `1d41b0ad` gives a pulse up to a third deeper than the rest now and then (5 of 66 in 2 s over 1.15 of the
median), and a write at the right moment tips one onto the next firing: the same height whatever was typed. G found the maker ([g-typed-primaries.md](g-typed-primaries.md)): the second scroll of a
twin-scroll housing on one collector, which N2's `n2-scroll-feed` mends. On the stack (`sim` 5cba88a8, its own builds) the four rows of `first.json` and the V8's seven are quiet.

**The roadster's muffler, 0.91 of its bound, is named in the case, not cured.** A longer muffler is heard later: its next pulse is the idle's own, 1 sample late growing to 5. The idle against itself 4 samples later reads 0.455, the row 0.453.

**The case, `ui.build.exhaustnightly.first`:** one idle is played through one cycle; at every 8 samples the process is copied for each of the eleven sizes, writes it and plays 20 ms. Windows cannot copy a process: nothing is played there, and it says so.

- **Cost:** 4.4 minutes here, all of it more than today. The older case takes as long as before: 9.7 minutes on `1d41b0ad`, 9.6 on the stack, the two run side by side.
- **On the stack:** green; green at 0.9 of the bounds. **On `1d41b0ad`:** red on exactly those eleven rows. The older case is green on both, its V8 at 0.5 too.

| Broken | Fails |
|---|---|
| the pipes' glide out of the simulator (`slots.fm`, `kGlide` 1: sizes that step) | `Listen.h:584`: all nine exhaust rows of all three engines, 1.1 to 122 times the idle's own thump |
| the roadster's row not named, at 0.9 | `Listen.h:584`: 0.453 for 0.450 |
| a hand that writes nothing | `Listen.h:543`, `:571` |

**State:** no warning, lint ok (756), dangling check clean, the whole default tier on `1d41b0ad` **1104 of 1104** (before one figure in a comment was put right). The other listening cases, whose listener this touches, green.

**On the window's chosen content, with N4's trial bake (tree 183ba04e), 31 Dec, 10:34 UTC:**

- **The new case:** green. The most of the bound: the roadster's muffler 0.91 (the row named), the V8's muffler 0.355 of the idle's own thump, 0.71 of the bound, `first.json`'s muffler 0.213, 0.43.
- **The dragged rows on the V8:** all eleven at all 75 moments, 825 listenings, none over. The most of a bound: a thump, the runners' length in, 0.75 at 5120; then the runners' bore out, 0.71 at 4480. A sample 0.52, a tick 0.37, the speed 0.07, the first write 0.01.
- **Within a fifth of a bound, so to be played again on P's own bake:** the roadster's muffler alone.
- **Not played on this tree:** the 5 s meters of the typed rows at all 75 moments, and the dragged rows of the roadster and `first.json`. Those scans were on `1d41b0ad`, and nothing in them was over 0.69 of a bound but the first write's thumps above.
- The patch's comment gives 0.205 and 0.332 for `first.json` and the V8, read on the stack before the choices; put right when it lands, from the landed bake.

**A card, not filed:** `patches/wip-iex-meter-nearest-NOT-FILED.patch`: a meter that holds the first write against the nearest stretch of 20 s of the idle, for an engine whose idle is uneven by right.
On `1d41b0ad` it reads `first.json` 0.128 at the most, the roadster 0.239, the V8 0.283. With bounds of 0.20, 0.30 and 0.40, of 275 added bumps an engine, at 0.002, 0.003 and 0.005 high, it caught every one
today's meter did (today's bounds then), and more. At 0.004 on the roadster it missed 21 that today's caught.

## What a colour says, and the case that holds it

A golden here records no colour (VER-F). What the pilot says by ink, and what holds it:

| Said by ink | Also in words | Held by |
|---|---|---|
| Strong: stated; faint: derived, or a default nobody changed | The line at the header says which is which | `ui.exhaust.scale.numbers` and `.layouts` (which is which, for each size); `ui.exhaust.scale.ink`: the drawn glyphs' own ink, every text, both themes |
| A primary built otherwise than stated | "built 564" | `ui.exhaust.scale.numbers` (the words) |
| Heat, by tint | The temperatures as numbers | nothing holds the tint, as on today's stage |

The pilot uses no amber.

**The reviewer's three MEDIUMs and seven silent breaks on the pilot** (`iex-pilot-second.patch`). The H's 250 mm, and the post pipe's, the link's and the packed bottle's 400 mm, are the fields' defaults: faint now
until another length is stated. The 24 collectors' pipes of the 12 builds with an older-model turbo: the notes say "The collectors' pipes run narrower than drawn: this boost model's turbine.", there only.
A golden of the pilot's own (`exhaust.scale.tt-v8-x`, on no branch yet) has that line. Each break taken once, failing in `ExhaustScaleTests.cpp`:

| Break | Case | Fails at |
|---|---|---|
| A stated bore under 10 mm not raised (`ExhaustSizes.cpp:27`) | `.layouts` | :312 |
| A rotary's bore 0.06 for 0.09 (80); a V6's pipe for the table's (19); no motorcycles (23) | `.layouts`: the seventeen against the simulator's own sizes | :295 |
| A default called stated, or a stated one a default (36); each of the four lengths alone (130, 147, 149, 191) | `.layouts`, `.numbers` | :330, :332, :465, :467 |
| The narrowing never said; said for the machine's model; said with no turbo (114) | `.numbers` | :472, :477, :479 |
| The gas always 700 K (`ExhaustWorkspace.cpp:426`) | `.live`: a stub longer on a hotter pipe | :374 |
| A change of units not seen while open (160) | `.live` | :353 |
| Strong and faint swapped (`ExhaustScale.cpp:793`) | `.ink`; no golden | :539 |

**VER-F's two LOWs on it** (`iex-pilot-third.patch`): with inches chosen the scale still said "1 px = 1.2 mm" (now "1 px = 0.047 in"; in millimetres as it was, no golden moves), and the narrowing was held for a turbo a bank only.
Each put back fails `ui.exhaust.scale.numbers`, at `ExhaustScaleTests.cpp:478` and :486. Left: the ruler under the whole system is in metres whatever the unit.

**One golden of the pilot's moves with the one function (VER-F; this page did not name it):** `exhaust.scale.v16`, whose title says "V16" for "16 cylinders". Its text alone; the geometry is the same. On no branch yet.
`iex-pilot-names.patch` makes it again, so it goes last, over both; without it `ui.exhaust.scale.goldens` fails wherever the two are together. It also holds the scale in inches to its three places
(`ExhaustScaleTests.cpp:487`; to one place it failed nothing).

**IE-1's gesture watch** is in the pilot's rig (`iex-pilot-gesture.patch`): a press made to open a gesture and not close it fails `ui.exhaust.scale.live` and `.select` (`ExhaustScaleTests.cpp:160`).
The pilot's four apply in order on the branch's tip of 14:45, over `ie1-bursts-chat-window`, `ie1-frame-cases` and `ie1-gesture-closed`; the exhaust and gesture cases pass there.

## The H-pipe nobody opened: a question for the exhaust's owner and content's

- **Measured:** 211 of the 300 builds have an H. On 208 its bore is 1.4 to 3.8 mm; on the other three 61 and 66 mm.
- **Why (read):** `crossKind` is H by default and `crossover`, the dial, 0 (`sim/spec/exhaust.fm`). With no `crossD` the H's area is the dial's share of the pipe's, 0.001 at least
  (`slots.fm:1577`): 3 % of the pipe's bore. The 10 mm floor is for stated bores only.
- **Today's stage** draws it 8 px wide, as wide as the collector's pipe, and calls it H-PIPE. The pilot draws it at its bore with its number ("H-PIPE 250 x 2.0").
- **To decide, by its owners:** no crossover as the default, an open H, or a closed one drawn as closed. Nothing is changed here.

## What a to-scale drawing has to solve, and what I would do

| Problem | Proposal (judgement) |
|---|---|
| **3 m beside 40 mm** | Not a problem to see, only to pull. In the whole system 1 px is 5 to 10 mm. In the closer header 1 px is 1 to 3.5 mm of length and 2 to 7 mm of bore |
| **Bends** | None. Each pipe lies straight along the gas's way: its length is its length, a ruler in metres is true, and its end can be pulled |
| **Joints without length** | A fixed gap of 16 px with thin lines; the ruler breaks there. A primary shorter than the longest reaches the joint by a dotted line |
| **Sixteen primaries** | They fit on the smallest stage (295 px a metre, 14 px a row). There a pixel of wall is 7 mm of bore: it is typed, or pulled with a geared drag |
| **Duals** | Two lanes. A crossover starts at the longer side's end; the shorter reaches it by a dotted line. An H's tube is drawn at its length between them, not stretched to the lanes |
| **4 into 2 into 1** | One more step along the same line; no rule of its own |
| **The car's length** | There is none in the Spec: only `car.wheelbase`, and an exit is a position word. I would draw no car, only the ruler |
| **Cans** | Chambers at their own bores. A straight-through's shell dashed, because it has no size. A three-pass unrolled, and said to be |
| **Stub, neck** | Laid beside the pipe, their length worked at the gas's temperature now, or at a stated 700 K when there is none |
| **Turbines** | A mark at the joint, as today. The narrowed pipe of the older boost model is drawn at its own bore, not the narrowed one |

**One drawing or two: two.** The whole system below, the header above it, both always there. One drawing alone fails the wall: at 150 px a metre a pixel is 13 mm of bore.
Pipes after the header are pulled for length in the whole system, and their bore by the number (`GripShape::none` in the shared handle: press to type, drag to change).

**Behind the switch.** As the cams' package: the same `ExhaustWorkspace`, a second factory named in `ui/views/exhaust/pilot.h`, and a new layout and drawing in files of
their own. The heat tints, temperatures, pressure traces, selection and pages are shared. Without the pilot no line that runs today changes.

## The pilot, as built (`iex-pilot-to-scale.patch`)

One class, two factories, as the cams' package has it. `ExhaustSizes` works out the sizes, `ExhaustScale` lays the two drawings out and draws them; the workspace adds what is live.

- **Shared with today's stage:** the build's reading, the tints, the temperatures, SLOW, the parts to press and their pages, the ends with their levels, the bypass's valve, the pressures.
- **Numbers:** strong where stated, faint where derived, in the person's unit. "600 x 38  built 564" where the spread makes a stated length another.
- **Said in words at the foot:** bends and the car are not drawn; joints, turbines and converters have no length; a packed shell's size is not known; a three-pass is shown unfolded; an external wastegate's pipe is left out.
- **Not to scale, by need:** an H longer than the lanes are apart is drawn at their distance (its number is right). A pipe under one px is drawn one px wide.
- **Not in it:** the heads (a layout is chosen in ENGINE) and the glow and flame. A two-stroke's stage is today's.
- **Behind turbines** its crossover stands after the main pipes, as the simulator's does.

**Checked against the simulator with the interface's own code:** 5,342 pipes on the 300 builds. All agree within 0.2 % but the collectors' pipes of the 12 builds with the older boost model,
which the lead ruled are drawn unnarrowed. (Five builds agree only with the engine started.) The stub, the neck and its chamber, tips, a step, a bottle, a bypass and a log manifold are compared in a test,
over three systems made to have them. **Not checked:** the external wastegate's pipe, which is not drawn.

**Tests** (`ExhaustScaleTests.cpp`): `ui.exhaust.scale.sizes`, `.true`, `.numbers`, `.select`, `.goldens`, `.pilot`. Each break fails:

| Broken (line) | Fails |
|---|---|
| `ExhaustSizes.cpp` 83 the primary's bore; 73 the pipes' growth with the engine; 126 the stub | `.sizes` |
| 105 the crossover behind turbines | `.numbers` |
| `ExhaustScale.cpp` 135 a bore off its scale; 191 room for a short pipe's number; 204 drawn as stated and not as built | `.true` |
| 160 "built"; 31 strong and faint | `.numbers` |
| `ExhaustWorkspace.cpp` 443 a two-stroke's stage; 1531 the switch | `.pilot` |

**New goldens, `exhaust.scale.*`:** `na4-421` (a 4-2-1), `tt-v8-x` (turbines, an X, valves; small stage), `sc-v8-180` (crossed headers, an H), `single-stack` (no chain), `everything`, `stubs`, `merges` (every
part between them), `v16` (the tightest stage), `dpi2`, `paper`.

**`--pilot exhaust` works unlisted:** the help's line (`app/Options.cpp:364`) names GARAGE. EXHAUST is added on top of IE-3's line when this pilot's turn comes (the lead's ruling).

## Not run, not known

No window, no macOS or Windows. The pictures of today's stage are `tee-headless`'s, the software rasteriser's.

## The two-stroke's silencer, for today's stage

`patches/iex-silencer-by-hand.patch` ([v-drag-defects.md](v-drag-defects.md), item 3). The silencer's choice is now on the stinger's page and on the header's: a straight
pipe is all header and has no stinger to press. The sizes stay on the silencer's own page, which appears once it is fitted.

- **The test:** `ui.exhaust.twostroke.silencer`, new, presses only what the stage has, on a chamber and on a straight pipe. It failed before the cure.
- **Each line taken out once:** `ExhaustWorkspace.cpp:286` (the header's) and `:307` (the stinger's); each fails `ExhaustTests.cpp:762`.
- **In the application** (`tee-headless`, the mx125 with its silencer taken off in a scratch copy): the stinger pressed, the row turned to Packed by the wheel, and the
  simulator had `engine.tsSilencer` 1. The row's menu was not tried: the headless application does not show a host's menus.
- **What a person sees change:** one more row on those two pages and on their cards.
- **State:** builds with no warning, lint ok (636), the whole default tier 761 of 761.
