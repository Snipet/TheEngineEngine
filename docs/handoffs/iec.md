# IE-C: the cams on the shared handle (22 Dec 2026)

*Package IE-C of the editing pilot ([interactive-editing.md](../plan/interactive-editing.md), sections 3, 4 and 6): `ui/views/valves`
and its tests. Patches only; no code pushed. The handle it will call: [ie2-handle.md](ie2-handle.md).*

## To try the new VALVES stage

1. Quit the application, then start it from a terminal with `--pilot valves` after its name. On macOS, in the folder that holds it: `./TheEngineEngine.app/Contents/MacOS/TheEngineEngine --pilot valves`. Elsewhere: `TheEngineEngine --pilot valves`.
2. Press VALVES on the rail and start the engine. Drag a ring or a small square on either lobe, or press its number and type. Escape takes a drag back; Undo undoes it. Started without `--pilot valves`, the stage is the old one.

*(The switch and the drags were run on Linux, with no window. The macOS line is from docs/checkpoints/M1.md and the switch's code; nobody has tried it there.)*

## The listener does not play the engine alone where no hand plays (30 Dec)

**`iec-listen-idles.patch`** (tests only, `Listen.h` alone; over `ie1-held-by-day`), on the lead's word of 15:01 and IE-1's reading. **Nothing compared is lost:** each playing begins from a reset, and the engine alone at a moment is read by the drags of that moment and by nothing else. Where a case's hands are all played `once`, its other moments have no drag, and the engine alone there is not played; the log names them. Under `TEE_LISTEN_EVERY` every hand plays at every moment, as before.

| Case, here, one at a time | Before | After | Drags | What it prints |
|---|---|---|---|---|
| `build.listen.held` (by day) | 15.4 s | **9.3 s** | 1 | the same, and two lines naming the moments not played |
| `build.enginenightly.held` | 43.6 | 49.6 | 5 | the same, line for line |
| `build.enginenightly.listen` | 94.1 | 86.9 | 22 | the same |
| `build.valvesnightly.listen` | 70.1 | 72.1 | 20 | the same |
| `build.exhaustnightly.listen` | 636.7 | 730.9 | 94 | the same |
| `build.listen.bike` (not on `Listen.h`) | 6.3 | 8.0 | | |

*(Only the first plays less. The others play what they played: their differences, up to a quarter either way, are this machine's.)* The program's start, some 8 s, is not in these.
**Breaks:** nothing sent, and one sample of 0.01 at each write in one ear: every drag of all five fails. The engine alone kept from the first moment, for all: each drag of another moment fails (2 of 2, 17 of 17, 14 of 14; the day's case has one moment, and EXHAUST's was not tried so). IE-1's own break (both mends lost): run by IE-1 over this patch on 30 Dec, red with the same digits as before it, by day, by night and at 15 moments.
**On two more machines, the day's case, same base:** K 9.4 to 6.5 s, IE-1 9.5 to 6.9. So about 0.7 and not this machine's 0.6. K: the nightly entries unchanged within the spread.

**`iec-listen-due.patch`** (d1c01eef, right after it; `Listen.h` alone, tests only), on VER-E's finding: a case that played no hand had no bound to break, and passed. The moments at which each hand is due, worked out from the lists alone, are held against those at which it was heard; no hands or no moments is a failure.
All five cases hear what is due (1, 5, 22, 20, 94 drags; 3 of 3 under `TEE_LISTEN_EVERY=2000`), every other line of theirs the same as before. **Breaks, all red:** VER-E's three (no hand plays: 0 of 1; "any" for "none": 3 of 5 and 12 of 20; `once` kept over the cycle: 1 of 3), `once` not asked (3 for 1), no moments.

## The round of 30 Dec, tried whole (22 patches over `b8aa4a4`)

By plain `git am`, nothing refused, 23 commits, last tree `bdd19a2b`: c-economy-keys-classes-v2, c-prepare-lock-v2, k-tsan-preset, a-fault-stop-cases-v3, a-fault-stop-unread-v3, fp-followup, fp-true-stop-v2, fp-own-keys, k-app-cases-shards, fp-preparing, fp-text-past-v2, fp-gears-chart, fp-gears-road, fp-gears-async-v2, b-simulator-changed-v2, b-headless-not-lowered-v3, b-bake-waits-by-progress-v2, ie1-held-by-day, iec-listen-idles, iec-listen-due, iec-second-event, iec-second-event-2.
**With C's `c-after-first-v2` (81c64539) after c-prepare-lock-v2, twenty-three:** plain, 24 commits, last tree `e849535a`. **The whole default tier on it, by `ctest --preset dev`, the six `soak` entries among them: 1104 of 1104** (1666 s, ended 19:33 UTC), lint ok (763), no warning.
Measured, Linux: the first nineteen (without c-prepare-lock, k-tsan-preset, iec-listen-due), built from empty: the default tier 1102 of 1102 in two runs, seven nightly entries 7 of 7. With c-prepare-lock-v2: ten host and thread entries 10 of 10, the window's 21 of 21. All 22: built, no warning, lint ok (762), the interface's 502 of 502.

**On the tables' window** (over `1d41b0ad`, 31 Dec): the same 23, plain, last tree `b73cfd5d`; `ctest --preset dev` 1119 of 1119, `host.sim.bakes` and `host.sim.cases` among them (C's keys against P's tables), eight nightly entries 8 of 8 (EXHAUST's listening case among them), lint ok (773), no warning.

**Twenty-four:** `heat-ref-staged` (c38c359a, tests only) first, then the 23, plain, last tree `a3506815`; `ctest --preset dev` 1120 of 1120, lint ok, no warning (31 Dec).

## A stopped engine's redline on the dash (31 Dec, 09:17 UTC; HEAT's finding, looked at in the application)

**A person does see it.** `first.json` open and never started, a tune of `content/builds/parts/tunes` opened over it: the dash's red band stays at 6800 rpm until the key is turned, then jumps to the tune's own. **29 of 31** (the other two state 6800). The farthest: `tractor-15-inline-six` 2014, `pickup-diesel-67-inline-six` 3074, `diesel-20-common-rail` 4240, `flat-plane-v8-45` 9000 rpm.
**And with no file at all:** the rev limit (`ecu.limiter.speed`) moved with the engine off: the band does not follow until the start.
**Not so** for a tune given at the launch, nor for a whole engine opened over another (`v12-65`: 8900 at once). *Measured with tee-headless scripts on the round's stack, by `engine.redline`, which is all that the bar draws (`ui/app/AppFrame.cpp:628`, `RpmBar`); one pair of pictures looked at.*
**The cause, read, not tried:** the bar is right to draw what it is told. A stated limit is in `Ecu::redlineFor`, which is asked when the engine is configured (`sim/engine.fm:675`, `:1044`) and by `sense` while it turns (`sim/ecu/ecu.fm:197`); a limiter's change configures nothing, and a stopped engine does not `sense`. So the mend is a line of the simulator, not of the application, which would have to write the rule a second time.

## The second exhaust event that keeps an engine from starting (24 Dec)

The lead's word of 06:11, on V's rule ([v-cams-start.md](v-cams-start.md), section 7). **`iec-second-event.patch`**, filed 24 Dec and refiled the same morning (it replaces fc9a9847): an amber line over the cam editor's plot, on today's stage and the pilot's, before every other.
**ONE GOLDEN MOVES, named here first: `valves.lab`.** Its picture has the event on at its own defaults (680 to 740 degrees), the case the line is for. Its geometry, lines and areas are what they were; it has 44 letters more, "CANNOT START: SECOND EXHAUST EVENT AT THE FIRING TOP". No other golden moves.

| The event (degrees of the cycle, `end` = opens + lasts) | The line, and in fewer words |
|---|---|
| `end >= 720` or opens at 0 | SECOND EXHAUST EVENT LETS THE COMPRESSION OUT AT THE FIRING TOP: THE ENGINE CANNOT START. MOVE IT OR TURN IT OFF / CANNOT START: SECOND EXHAUST EVENT AT THE FIRING TOP |
| else `end > 660` or opens under 60 | ... NEAR THE FIRING TOP: THE ENGINE MAY NOT START. ... / MAY NOT START: SECOND EXHAUST EVENT NEAR THE FIRING TOP |
| else opens by 460 and ends at 460 or later | SECOND EXHAUST EVENT IS OPEN AS THE ENGINE BREATHES IN: IT MAY NOT START OR IDLE. ... / MAY NOT START: SECOND EXHAUST EVENT IN THE INTAKE STROKE |

- **Said only** with the event on and the Lab model running, on a piston four-stroke. Two-strokes and rotaries were not measured by V: nothing is said there.
- **To a screen reader** every amber line of the page is a text, whole and not in capitals, "Check: " before it, those with no room on the stage too. No system's reader has heard it.
- **Measured:** 496 of 496 interface cases, no warning, lint ok (731). Of 114 shipped engines none is spoken of as shipped; with the event on at its defaults the 72 it concerns are. In the application `v10-52` with the event on stands at 0 rpm with the line whole at 1920 x 1080 and in fewer words at 1100 x 700.
- **Refiled 24 Dec on VER-G's GO WITH two things** ([ver-g.md](ver-g.md), section 26). (1) THE EDGE after the firing top is 60 degrees and not 40, V's number, on 2,903 more runs: five engines of the 126 did not start with an event opening at 40 to 59 (the V12 first). (2) THE COST: the lines are made again only when the build, the units or the simulator's float figures move, and the lift's axis only with the build. A tick, measured on `v10-52`:
  today's stage 0.002 ms (0.49 as first filed, 0.24 without the patch), the pilot's 0.27 (0.75; 0.51). And two breaks that passed are held (a two-stroke not asked; a reader's ids from nought), with one of my own (the float's figures moving alone) and `valves.axis.follows` for the axis.
- **VER-G: GO (10:19), both conditions met.** `iec-second-event-2.patch` (after it; one test file): the reader's words follow the units and the redline alone, VER-G's two breaks that passed. It may land with it or later; 71 of 71 VALVES cases, lint ok.
- **This form (62429f7e): the whole tier 1057 of 1057, the nightly VALVES cases 5 of 5 and the listening case** (ended 09:19), lint ok, no warning.
- **Again on 30 Dec, both patches over `b8aa4a4`** (the head of the round before; Linux): 1087 of 1087 of the default tier (1282 s), without the six entries labelled `soak`, which my command left out (earlier whole-tier lines on this page lack them too; run on the round's nineteen: 6 of 6), lint ok (748), no warning. The nightly entries by `ctest`, one at a time: `ui.build.reverse` 209.7 s, `ui.build.valvesnightly` 81.6, `ui.frame.pictures` 17.8, `shell.workspace.engine` 10.4, `shell.workspace.valves` 9.7, `ui.stages.help.pictures` 1.4: all pass.
  They need no patch of V's: with `v-compression-brake-out` before or after, the tree is the same. The golden's own six lines: read by VER-G on 30 Dec ([ver-g.md](ver-g.md), section 28); with the rule silenced the old file is green.
- **Seven breaks**, each fails a case: the edge at 660 moved, the third row out, the model not asked, the rotary not asked, only on the pilot's stage, no fewer words, a reader not told.
- **For another page that has to say why an engine does not start** (H2's stall status, the lead's word of 07:51): `views/valves/ValvesModel.h`, namespace `tee::ui::valves`: `auxFault(doc)` gives `cannotStart`, `mayNotStart`, `breathesExhaust` or `none` from the build alone, and `auxFaultWords(fault)` the words, `.whole` and `.brief`. Nothing of VALVES need be drawn. **`none` is not "all is well"** (V, 08:16): the engine starts there, but 58 of 2455 such runs died after, of the event. Say nothing for it, never that it is fine.
- **The manual's VALVES page** (opened to me for this) says what the line says and when. That the Engine brake is the brake with a switch is V's sentence, in `v-compression-brake-out`, which lands first; I took mine out, so the two do not meet, in either order.
- **Not there:** the line is on VALVES alone; a person who loads such a file and stays on another page is not told (the general case is asked of H2).

## State (23 Dec, 16:11 UTC)

**THE ONE LISTENER IS ON THE BRANCH** (on the lead's word of 11:00; push "d5dbb5b..88031f2"): `iec-listen-first-write` `620aa9a`, `iec-listen-header` `04dad78`, `iec-listen-header-2` `11f26a3`, `iec-listen-room` `8b0b3dc`, `iec-listen-there` `88031f2`. Before the push: 477 of 477 interface cases, both listening cases green, no warning, lint ok (710). The whole tier 996 of 996 and the nightly VALVES cases 5 of 5 on the third window's baked tip `efadf1b`, without the last two. VER-G: GO, each; the lead's own break (the simulator before the pipes' glide) fails ENGINE's case.
**`iec-listen-filed` IS ON THE BRANCH TOO**, `ddf17dc` (16:11, on the lead's word of 15:58; push "0515b34..ddf17dc"): 482 of 482 interface cases and both listening cases before it, lint ok (716); VER-G: GO, with the real whole cycle at 80. **Nothing of mine waits.** To come: the window's check on the fourth simulator window, when the lead calls it (below). Paragraphs further down that say "waiting" or "filed" of these five are older than this.

**ELEVEN MORE ARE ON THE BRANCH** (on the lead's word of 21:01; push "7b54931..4f23504"): `iec-window-cases` `9c59a42`, `iec-valves-overprints` `36739b7`, `iec-overprints-cases` `26d6954`, `ieh-head-below` `2bffe17`, `ieh-head-cases` `001b567`, `ieh-head-derived` `aaf9226`, `iec-valves-head` `87008d0`, `iec-shift-tab` `4bd7311`, `iec-valves-head-2` `64fc01c`, `iec-valves-short-free` `6002705`, `iec-valves-short-free-2` `b03dcae`.
Before the push, with the other sessions' code merged: 440 of 440 interface cases, no warning, lint ok (685). On the baked tip `48b856b`, these with the three below: **the whole tier 956 of 956, the nightly cases 5 of 5** (ended 21:14). The merged tree's own whole tier was not run here. Rows of the table below that still say "Filed" for these eleven are older than this.
**THE LAST THREE TOO** (on the lead's word of 21:49; push "75e957c..82d3ab5", 21:54): `iec-valves-cases` `d24cf7b`, `iec-valves-softest` `355899a`, `iec-valves-softest-2` `12e3ca0`. 440 of 440 interface cases before it, lint ok (685); VER-G: GO, each.
**`iec-listen-case.patch` IS ON THE BRANCH**, `66127fc` (23:59, on the lead's word; push "e7433f7..66127fc"; 461 of 461 interface cases before it, lint ok): `ui.build.valvesnightly.listen`, nightly, 45 s. Six drags of the pilot's handles in the idling roadster and `first.json`, every sample of five seconds against the same engine left alone.
Held: the sound differs from the idle's (the hand was heard); its loudest under twice; its sharpest corner over one sample (a tick) under three times, or a fiftieth of the idle's loudest where that is more (0.0008 on `first.json`); its sharpest corner over a millisecond (a thump) under 1.7 times; rpm within 15 %. The drags read 0.79 to 1.95 and 0.69 to 1.30.
**`tests/ui/CMakeLists.txt`, outside my paths:** the nightly group's name in two lists and a comment; granted by the lead at 22:10.
Its breaks: the writes not sent (all twelve fail); a 2 ms bump of 0.01 at each write (all twelve; it reads 1.9 to 2.4); one sample of 0.0006 at each (`first.json`'s six; on the roadster's rougher idle 0.0012 passes too); the sound's stores emptied when the intakes' size changes (that size's two drags on both engines, no other). In its first form, a bore written beside the drag without N1's glide, and the model switched (all twelve, each).
**Not held, measured:** a cylinder taking a valve's new table while the valve is open (`lab.fm`'s shut test taken out). Nothing is heard of it **at idle, the only speeds I tried: 1080 to 1138 rpm on the roadster, 968 to 1038 on `first.json`**.
Its first form (aac39392): **the whole tier 964 of 964, the nightly VALVES cases 5 of 5** on `82d3ab5`. This form (efa7cc0d): it and `ui.build` pass, lint ok (695), no warning. **VER-G: GO (22:55), whole tier 986 of 986, nightly 7 of 7.** 
M3's `m3-ui-entries` follows on its line in `tests/ui/CMakeLists.txt`.
**Waiting for the end of the hold and the lead's word:** `iec-listen-first-write.patch` (9ecab982; tests only, `ValvesListenTests.cpp` alone; 23 Dec, third form). **VER-G: GO (01:45):** green at its twelve moments, thirteen breaks all red. One 2 ms bump at a single write hid under the idle's beat here too: 0.006 at the first write failed none of the twelve drags. What the first write sets going, less the engine left alone, is now held over 10 ms (tick under 0.3 and thump under 0.1 of the idle's own) and over 50 ms (1.5 and 1.0). The hand must be heard in both ears (VER-G).
**My first bounds were wrong** (20 ms at 0.3 and 0.1, 50 ms at 1.0 and 0.4): taken at one moment of the engine's cycle. VER-G started the engine a little later and the case was red at 10 of 12 moments with nothing planted. I had also written that a valve's write is not in the sound for 20 ms: at some moments it is.
**Measured at 57 moments, 3.3 ms apart, over a cycle and a half** (the starter held longer), the most of the twelve drags, of the idle's own, tick and thump: 10 ms 0.03 and 0.00; 20 ms 0.85 and 0.59; 30 ms 1.11 and 0.74; 50 ms 1.11 and 0.77; 100 ms 1.11 and 0.77.
The whole case is green at 17 moments of 17. Bumps in one ear, at four moments, the same at each: 0.001 and 0.005 at the write fail all twelve; 33 ms after it 0.01 fails all twelve, 0.006 six. A third of a second after it (one moment) 0.006 passes and 0.02 fails all twelve. No warning, lint ok (700); whole tier not run (one nightly case's file).
**Filed, for reading:** `iec-listen-header.patch` (23 Dec, pushed 07:28; tests only; **after `iec-listen-first-write` and `ie3-listen-first-write`**): `tests/ui/build/Listen.h`, the one listener, with ENGINE's and VALVES' cases on it. `ie3-listen-bound` changes the same lines of ENGINE's case and is to be refiled over it: three lines (`bounds.tick`, `bounds.tickOfPeak`, the stage's `end`).
- **The same figures (measured):** ENGINE's 22 sounds and VALVES' first twelve read to the last digit printed what they read before.
- **75 moments over a cycle, 1,650 drags, all green.** The most of its bound: VALVES' thump 0.80, tick 0.43, the first write's 50 ms 0.77; ENGINE's thump 0.74, tick 0.68, 50 ms 0.72. Heard after 208 samples at the soonest on VALVES, 191 on ENGINE; held at 96.
- **Breaks, all 20 and all 22 sounds fail under each:** nothing sent; a lasting step of 0.0005 in one ear; one 2 ms bump of 0.001 in one ear at the first write. A bump of 0.01 at each write was tried before the last changes. A case with two moments fails.
- **On `twin-turbo-hot-vee-v8-40`** ENGINE's case is green. VALVES' is red there on one drag, the exhaust's seat duration longer: a thump of 1.89 times the old idle's. It is the new cam's idle, not the drag: against the engine stated so from the start (`Bounds::there`) it reads 0.95. Neither case uses `there`; EXHAUST's is to.
- No warning, lint ok; the two cases, `ui.build` and `ui.build.entries` pass. They take some 60 and 75 s. **The whole tier 994 of 994, the nightly VALVES cases 5 of 5 and the two listening cases** (`bd709f3` with the two first-write patches under it, ended 07:59). **IE-3: GO. VER-G: GO on it and on its second part (09:18, 23 Dec).**

**THE LEAD'S ORDER (07:28):** `iec-listen-first-write`, `ie3-listen-first-write`, `iec-listen-header`, with the tests-only patches behind the third window's bake; `ie3-listen-bound` is refiled on the header; then EXHAUST's case and the held page's move onto it.
**`iec-listen-header-2.patch`** (after the header; `Listen.h` alone): what those two need. `Stage::open` (a page the case opens itself), `Hand::write` (a row's value written by the case), `Stage::prepare` (sizes stated before the key), an array's element by its number, and the engine read back for every field the hand moved. ENGINE's and VALVES' cases print the same, line for line; the read-back fails with one pipe of a row sent. Both ways tried: [the trial](probes/iec-listen-trial.cpp.txt), some 25 lines, is the example to begin from. No warning, lint ok. Refiled 08:09 on IE-3's reading: a moment that is no multiple of 80 samples is refused, in a case and in `TEE_LISTEN_EVERY`. The tier above is without this second patch.

**On the third window's simulator (measured, ended 09:00, 23 Dec):** the tip, `g-valvesolve-default-0` and `n1-shape-returned` (sim tree `5a71fa80`), `main`'s `content/builds` of `56280731`, and the four listening patches. 75 moments over a cycle, 1,650 drags, **none red**. The most of its bound:

| | VALVES (900 sounds) | ENGINE (750) |
|---|---|---|
| The loudest sample | 0.64 | 0.59 |
| Tick | 0.40 | 0.71 |
| Thump | 0.82 | 0.65 |
| The first write, 10 ms: tick, thump | 0.07, 0.02 | 0.11, 0.01 |
| The first write, 50 ms: tick, thump | 0.71, 0.45 | 0.61, 0.66 |
| Heard after, at the soonest (held at 96 samples) | 193 | 191 |

No warning; both cases green at their own moments as well. `host.sim.bakes` is red there, by the tables' key alone, until the bake.

### The check of a simulator window: the room left in every listening case

**The lead's ruling (09:15, 23 Dec):** the room and not a share of the three moments; no nightly entry (its cost is below); a check of every simulator window, run on purpose at every 80 on the window's own simulator and tables, before the bake, its line in the window's record.
```
TEE_LISTEN_EVERY=80 TEE_LISTEN_ROOM=0.9 build-dev/bin/tee-ui-build-tests build.valvesnightly.listen
TEE_LISTEN_EVERY=80 TEE_LISTEN_ROOM=0.9 build-dev/bin/tee-ui-build-tests build.enginenightly.listen
```
Some 40 minutes each, side by side. Red when any moment of the cycle reaches 0.9 of any bound; the last lines say the most of each bound and where it is. **The tables of the window's bake must be in `content/builds`**, for the idle is theirs too; `host.sim.bakes` need not be green.
**`iec-listen-room.patch`** (after `iec-listen-header-2`; `Listen.h` alone; filed 23 Dec): the second switch. Without the switches both cases print what they printed, line for line. At 0.75 VALVES' fails at its two readings over it (0.76, 0.77) and ENGINE's (0.71 at the most there) passes; 0, 1.5 and a word are refused. No warning, lint ok; whole tier not run.
**`iec-listen-there.patch`** (after it; `Listen.h` alone; filed 23 Dec, on VER-G's LOW): with `Bounds::there` the idle taken as a measure is printed and held itself, so a fault of the size cannot lift its own bound: its tick to twice the old idle's, its loudest sample to twice, its thump to 2.5 times (the hot-vee with a longer exhaust duration idles at 1.99 with nothing wrong). **Refiled on VER-G's second reading**, for the thump. No case uses it yet; EXHAUST's is to. Tried with the trial's rows; a sample of 0.004, or one 2 ms bump of 0.02, planted in that idle alone fails every sound; a bump of 0.01 passes.

**A row filed over the room (`iec-listen-filed`).** A case names it, as data beside its moments, and the check reads it against what was filed (red at 0.03 of the bound over it, or at the bound) and prints it each time; every other row is held to the room. A name that fits no row of the case fails it.
```
bounds.filed = { { "archetypes/twin-turbo-hot-vee-v8-40.json", "the runners' bore out, typed", "thump", 0.92, 5440 } };
```
(the engine, the hand's name as the case gives it, the meter: "sample", "tick", "thump", "speed", "tick in 50 ms", "thump in 50 ms"; its share of the bound; the moment.) Tried on VALVES' lobe's top (0.79 now): named at 0.77 with a room of 0.70 it passes, named at 0.74 it fails, unnamed it fails. Whole tier not run.
**Refiled under its name on the lead's ruling of 14:01** (it replaces 4673f4c5, which had VER-G's GO, and `iec-listen-filed-2`, taken away): over a whole cycle at every 80 a named row that reads within the room is red, "this filing is no longer needed, take it out"; a row named twice is refused; a named row is printed at night too. VER-G confirms the two; it lands when `main` has moved, ahead of `iex-listen-moved`.

**The record.** Third window (sim tree `5a71fa80`, `main`'s tables of `56280731`), 23 Dec: `TEE_LISTEN_EVERY=80 TEE_LISTEN_ROOM=0.9`, VALVES' 900 sounds and ENGINE's 750, **none red**; the nearest VALVES' thump 0.82 (the roadster, the intake lobe's top, 5760 samples on), ENGINE's tick 0.71 (the roadster, the bore written at once, 5120 on). The other bounds are in the table above.
**The tables' window** (`1d41b0ad`: sim `4426ef63`, content `d18d2a50`, nothing of the application's round on it), 31 Dec, ended 03:28 UTC: the same two commands. VALVES' 900 sounds and ENGINE's 750 at 75 moments, **none red**. Run AFTER the window's bake and push, not before: nobody had been asked. Of each bound, the most, and the third window's in brackets:

| | VALVES | ENGINE |
|---|---|---|
| The loudest sample | 0.63 (0.64) | 0.63 (0.59) |
| Tick | 0.44 (0.40) | 0.24 (0.71) |
| Thump | 0.79 (0.82) | 0.75 (0.65) |
| The first write, 10 ms: tick, thump | 0.09, 0.01 (0.07, 0.02) | 0.14, 0.02 (0.11, 0.01) |
| The first write, 50 ms: tick, thump | 0.67, 0.53 (0.71, 0.45) | 0.61, 0.73 (0.61, 0.66) |
| The idle's speed | 0.14 | 0.22 |
| Heard after, at the soonest (held at 96 samples) | 200 (193) | 191 (191) |

The nearest: VALVES' thump, the roadster, the intake lobe's top, 4960 samples on; ENGINE's thump, `first.json`, the compression dragged, 3280 on. EXHAUST's case is not part of this check; on this window the lead asked for it as well.
**EXHAUST on the same tree** (`build.exhaustnightly.listen`, `TEE_LISTEN_EVERY=800 TEE_LISTEN_ROOM=0.9`, ended 04:28 UTC): 22 hands at 8 moments of three engines, 528 sounds, **none red**. Of each bound, the most: the roadster, `first.json`, the V8 (`twin-turbo-hot-vee-v8-40`):

| | Roadster | `first.json` | V8 |
|---|---|---|---|
| The loudest sample | 0.52 | 0.58 | 0.56 |
| Tick | 0.39 | 0.38 | 0.57 |
| Thump | 0.62 | 0.67 | 0.65 |
| The first write, 20 ms: tick, thump | 0.24, **0.86** | 0.56, 0.75 | 0.61, 0.25 |
| The idle's speed | 0.05 | 0.05 | 0.08 |
| Heard after, at the soonest (held at 96) | 182 | 182 | 181 |

The nearest: the roadster, the muffler's length out, typed, the first write's thump, 5600 samples on: 0.43 of the idle's own for a bound of 0.5. On the simulator of 23 Dec the same row read 0.41 at the most, over all 75 starts. Eight moments of 75, so **that one row was played at all 75 on the roadster** (a scratch edit, not kept): green against its bound, and **ONE MOMENT OVER THE ROOM**: 1760 samples on, 0.4523 of the idle's own for a bound of 0.5, 0.9045 of it. Next 5600 (0.43), 1840 and 1680 (0.42). The others under the room.
**Between the starts** (the lead's condition for `main`, set before it was read: under the bound itself): the same row from 1680 to 1840 at every 8 samples, 21 starts: a smooth hill, its top 0.4532 at 1776 samples on, 0.906 of the bound; none over it. (The listener takes multiples of 80 only; a scratch edit let the starter's last block be the remainder.) At the whole cycle's starts a row is held to its bound; the room is for the moments a coarser check does not play (the lead, 31 Dec).
**The case's own moment for it is no longer the worst:** it plays 2160, chosen on the simulator of 23 Dec (0.41 there), which reads 0.26 now. For EXHAUST's owner (IE-X): 1760 in 2160's place, and the row filed over the room (`bounds.filed`) or its bound looked at. The other rows at the cycle's other 67 moments: not played.
**Not measured: which patch moved ENGINE's figures** (its tick from 0.71 to 0.24; its thump from 0.65 to 0.75 and the first write's from 0.66 to 0.73, on `first.json`, the compression dragged and the bore written at once). A card for N1 and S1, by the lead.
**`iec-listen-room`: VER-G: GO** (09:42); **`iec-listen-there`: VER-G: GO** (09:55).

### A nightly that sweeps the cycle by itself (the lead, 09:06): its cost, before it is written

**Measured** here, one program on a machine to itself: 2.2 s a drag on VALVES, 2.9 on ENGINE, the engines left alone counted in. What a coarser sweep finds is read off the 3,300 drags already played (75 moments on each of two simulators): the share of the whole cycle's worst it finds, at the worst place of its grid.

| Every | Moments | VALVES | ENGINE | Together | Tick and thump, at the least | The first write's 50 ms, at the least |
|---|---|---|---|---|---|---|
| 80 | 75 | 39 min | 43 min | 82 min | 1.00 | 1.00 |
| **160** | 38 | 20 min | 22 min | **42 min** | 0.94 | 0.88 |
| 320 | 19 | 10 min | 11 min | 21 min | 0.89 | 0.57 |
| 640 | 10 | 5 min | 6 min | 11 min | 0.78 | 0.41 |
| The cases' own three | 3 | 1.2 min | 1.2 min | 2.5 min | 0.93 | 0.49 |

*(The minutes of 160, 320 and 640 are reckoned from the seconds a drag; CI's machines are not measured.)* Playing only the hands a case plays at all three moments would save some VALVES minutes and miss its worst thump by up to 0.23: not worth it.

**A share of the three would be red today, with nothing wrong.** The cycle's worst is 1.5 to 2.0 times the three's in the 50 ms window (ENGINE on `first.json`), and was 1.3 to 1.6 on the simulator the three were chosen on, for they were chosen by tick and thump. **What I would hold instead (JUDGEMENT): the room.** Fail when any moment of the cycle reaches 0.9 of a bound; the nearest is 0.82 today, 0.80 before. A window that moves the worst moment and leaves the room says so in the last lines; one that eats the room is red.

**No drag in VALVES ticks** (VER-G's measure, 21:22, on [my scripts](probes/iec-drags/README.md)): the sharpest corner of the sound is 0.99 to 1.43 times the second before the hand, where a bore dragged the same way is 953; of 2,704 trials of the 44 continuous fields on four engines five passed 1.5, at most 2.3. One switch ticks at idle, low: the model from LAB to the cam dial, 7 ms after the press, at the end of the engine's fade.

**THE SIMULATOR WINDOW IS ON THE BRANCH** with my four: `iec-lobe-short-ramp` `080d2b1`, `-pilot` `7f38b4c`, `iec-free-valve-stage` `2c532ad`, `iec-free-valve-float` `bc401c7` (the integrator's push).
**On its tip (`56f5bc3`), my whole next wave:** `iec-window-cases`, `iec-valves-overprints`, `iec-overprints-cases`, IE-H's three, `iec-valves-head`, `iec-shift-tab`, `iec-valves-head-2`, `iec-valves-short-free`, `iec-valves-short-free-2`, `iec-valves-cases` apply in that order as filed; no warning, lint ok (675), 321 of 321 view cases, `build.lobe.free`, `build.lobe.law` and `build.valves.overprint` pass;
the application's three drags pass every check (9, 5 and 9). **No golden or case of VALVES moved by the window beyond `valves.lab`,** as declared. **The whole tier 955 of 956, the nightly cases 5 of 5** (ended 20:50). The one red is `host.sim.bakes` (`knockLimitCurrent`, `EngineTest.cpp:1399`): that tip is before the bake `ba279ff`. Next: the same wave and the two `iec-valves-softest` on the baked tip.


| Patch (`patches/`) | State |
|---|---|
| `iec-valves-handles-pinned.patch` | **ON THE BRANCH**, `f04ec12d` (12:35, on the lead's word) |
| `iec-valves-today.patch`: faults 1 to 3 mended in today's stage, and what the hand has not moved left untouched | **ON THE BRANCH**, `e46ecb64` |
| `iec-valves-bench-cap.patch`: the flow bench holds a stated valve at the bore | **ON THE BRANCH**, `8f9242d0`. The three together: the whole tier 772 of 772, the nightly cases below pass |
| `iec-valves-corners.patch`: the reviewer's LOW corners held; a free valve closing at 720 keeps its 720 | **ON THE BRANCH**, `51c3f40e` (13:30, on the lead's word). The whole tier 780 of 780, the nightly cases pass |
| `iec-valves-pilot.patch`: the cam lobes on the shared handle, behind `--pilot valves` | **ON THE BRANCH**, `ff273c5` (17:11, on the lead's word; the four in one push, "feb1df3..9906449"). Whole tier 828 of 828, nightly 5 of 5; VER-G: GO. **Outside my usual paths:** one line of `app/Options.cpp`, the `--help` text's "(phase 2: garage)" to "(garage, valves)". I did not say so in the push's report |
| `iec-valves-band.patch`: the ramps a lobe can have | **ON THE BRANCH**, `992ab31`. Whole tier 839 of 839, nightly 5 of 5; VER-G: GO |
| `iec-lobe-short-ramp.patch` (on today's stage, and as it is after the pilot and the band) | Filed, **not to land alone**: in the same step as S1's `s1-short-ramp`, on the lead's word. 232 of 232 view cases on today's stage, no golden moved |
| `iec-lobe-short-ramp-pilot.patch` (after the one above, only where the band is on the branch) | Filed: one case's figures, S1's own |
| `iec-second-lobe.patch`: the second exhaust lobe drawn as the free valve it is | **ON THE BRANCH**, `6a64d14` (15:50, on the lead's word; push "9722339..9a06187"). The whole tier 789 of 789, the nightly cases 5 of 5; VER-G: GO |
| `iec-never-float.patch`: valves that never float say "never" | **ON THE BRANCH**, `7172db8` (16:59, on the lead's word; push "3b14c4c..02b0a29", the second try: the first was refused because another push came first). The whole tier 833 of 833, the nightly cases 5 of 5; VER-G: GO |
| `iec-shift-tab.patch` (after the second lobe; needs IE-1's `ie1-shift-tab` and `ie1-gesture-closed` and IE-2's `ie2-shift-tab-in`) | **Refiled 15:19**: IE-2's patch mends it in the shared set, so my loop is gone and one argument stands in its place, `focusByKey(..., step)`. Without it `valves.edit.keys` fails. The case, and IE-1's watch in my rigs, stay |
| `iec-valves-head-2.patch` (after that) | Filed 15:19. VER-G's three LOWs on the head: a branch that did nothing is dropped, two breaks held by cases |
| `iec-valves-short-free.patch` (after that) | Filed 14:41. Amber, no stop: "FREE INTAKE RUNS 81 DEG, NOT 60: ITS FLANKS NEED 40 EACH", for a free valve shorter than its two flanks and a degree, on S1's suggestion |
| `iec-valves-band-2.patch`, tests only: VER-G's breaks that failed no test, held | **ON THE BRANCH**, `1d12150` |
| `iec-valves-inks.patch`, tests only: what is amber, strong and faint | **ON THE BRANCH**, `98ff4f3` |
| `iec-never-float-2.patch`: the reviewer's seven breaks held; "THE CAM DIAL: NO FLOAT" | **ON THE BRANCH**, `a9c7db4` (18:42, on the lead's word; both in one push, "51195d5..c26b7a3"). Whole tier 835 of 835, nightly 5 of 5; VER-G: GO |
| `iec-valves-overprints.patch` (on the branch's tip, today's stage and the pilot's) | Filed 17:31, on the lead's word of 17:16; it replaces `iec-words-apart` (the same code, and the case the lead asked for). VER-G's T2 and T13 (below). 292 of 292 view cases, `build.valves.overprint` passes, no golden moved, lint ok, no warning. **Whole tier 860 of 861, the nightly cases 5 of 5.** The one red is `assistant.sim` (`tests/assistant/ToolsTest.cpp:588`, `:590`: a load answered where it should have been refused; a case on the real clock). That program holds no file of VALVES (asked of the build), and VER-G had the same case's program red on its stack; not run again. It applies before or after everything else of mine |
| `iec-overprints-cases.patch` (after it; tests only) | Filed 18:53. VER-G's six breaks of it that failed no case, each held by `valves.wordsapart.which`: which words, whole or short, a line lower and no more, clear space, and out from under the other phaser's band. 300 of 300 view cases, lint ok. Whole tier not run |
| `iec-bench-words.patch`: the flow bench's two "D/4" words stand apart | **ON THE BRANCH**, `3b24d36` (16:06, on the lead's word; push "53f3c84..f1cba44"). The whole tier 803 of 803, the nightly cases 5 of 5; VER-G: GO. **The marks do not move with their words**: measured with and without the patch, five pairs of sizes, the same places |
| `iec-bench-words-2.patch`: the bench's marks held, a dead guard gone | **ON THE BRANCH**, `17d265b` |
| `iec-valves-cases.patch` (after `iec-bench-words-2`; tests only) | Filed 18:18. VER-G's LOW: the pair of words pushed aside fails `valves.benchwords` now, at 30 px and at 4. View cases pass, lint ok. Whole tier not run |
| `iec-window-cases.patch` (after `iec-free-valve-float`, WITH or after the simulator window's push; tests only) | Filed 18:36. VER-G's three breaks of the window's four that failed no case: each fails one now. 294 of 294 view cases and `build.lobe.law` pass on the window's step, lint ok (665). **The window's push does not need it** |
| `iec-valves-short-free-2.patch` (after `iec-valves-short-free`; tests only) | Filed 16:11. VER-G's third: one degree over is said |
| `iec-valves-softest.patch` (after `iec-valves-cases`, the last of the wave) | Filed 22 Dec, on the lead's word of 20:25. The band's margin (`RampBand::kSoftest`) is gone, now that the simulator's rounding is cured: 240 over 204 stops at 186, not 187. Measured below. 432 of 432 interface cases, no golden moved, lint ok (675), no warning; three breaks, each fails a case; whole tier and nightly to come. Low |
| `iec-valves-softest-2.patch` (after it; tests only) | Filed 22 Dec, on VER-G's word that `valves.band`'s bound was loose. The lobe at the band's least is made as asked to 0.01 degree: a band 0.0002 off either way fails. The table's own bound stays wide (one entry differs from it by 0.0010, so 0.0015 would fail a right band). View cases pass, lint ok; whole tier not run |
| **The whole stack** | On `327926c`, to the bench's words: **the whole tier 878 of 878, the nightly cases 5 of 5**. Applied again on `9a06187` with `iec-never-float` last |
| `iec-free-valve-float.patch` (after `iec-free-valve-stage`; needs `iec-never-float`) | Filed 16:01. In one step with S1's `s1-free-valve-float`. **The simulator window's step, on S1's ten: the whole tier 899 of 900** (`host.sim.bakes`, as it must until the tables are baked again), **the nightly cases 5 of 5**, lint ok (670), no warning |
| `iec-free-valve-stage.patch` (last of mine, after the short-ramp two) | **Refiled 15:10** (it replaces 37ea2fd6): stage A's fields that do nothing are out too, on the lead's word of 14:40. **Not to land alone**: in one step with S1's `s1-free-valve-stage`. On the whole stack with S1's five: 301 of 301 view cases, `build.lobe.free` and `build.lobe.law` pass. **Whole tier and nightly cases queued** |
| `iec-valves-head.patch` (after the band and IE-H's THREE): the head from below on the pilot's stage | **Refiled 14:17** (it replaces 14525b2c) on `ieh-head-derived`, with the eight pictures blessed once, on the lead's word of 14:01 (below); under 10 mm is amber now, no stop. **The whole tier 852 of 852 (with IE-1's eighth in the stack), the nightly cases 5 of 5.** A run in the application: below |

**The pilot's order** (`git am`, on the branch's tip): `iec-valves-corners`; IE-1's seven in IE-1's order; `ie2-handle`, `ie2-handle-2`, `ie2-rows-press`, `ie2-burst` (5132f1ad); then `iec-valves-pilot`; then `iec-valves-band`. It needs
`ie1-f6` and `ie1-card-on-handle` of IE-1's. `ie1-shift-in-a-drag` and `ie1-card-on-handle` as refiled at `ac8a6f5f` (a1ce298b, 527815e7); the pilot's tier ran on them as
filed before, which differ by a line in `app/` only; the VALVES, handle, card and F6 cases (52 of 52) and the application's runs are on the new ones.

**What waits now, in order** (tried at 18:47 on `c26b7a3`: they apply, 313 of 313 view cases, lint ok, the application's three drags pass every check; **the whole tier 886 of 886, the nightly cases 5 of 5**, all but the last of them on): IE-H's three, `iec-valves-head`, `iec-shift-tab`, `iec-valves-head-2`, `iec-valves-short-free`, `iec-valves-short-free-2`, `iec-valves-cases`, `iec-valves-overprints`, `iec-overprints-cases` (the last filed after that try; it applies there). The window's list applies on `c26b7a3` with these or without. **For the integrator: the pilot and the band ARE on the branch, the head and what follows it are not. THE SECOND LIST HOLDS on exactly that state** (`99064493`, then the list, then S1's ten): applies as filed, builds, no warning, lint ok (665), **the whole tier 880 of 881** (the one red `host.sim.bakes`, `EngineTest.cpp:1344`, `knockLimitCurrent`: the tables' key, until they are baked again), **the nightly cases 5 of 5**. It also applies with the head's five on, and with the two follow-ups. The first list (the two `-today` files) is no longer needed.

**With IE-1's eighth** (`ie1-table-left`, 1022e911): checked at 14:07 on `c36f9af`. IE-1's eight, IE-2's four, the pilot, the band, the second lobe, IE-H's two, the head's stage and the two for short ramps apply in that order with `git am`, and build.
284 of the 286 view cases pass; the two others are the head's, for the pilot's own pictures (below). `build.lobe.law` fails there, as it must on today's simulator. The whole tier has not been run with the eighth.

**FOR THE INTEGRATOR, the simulator window's one push: my files in it.** `iec-never-float` (4b4519fc) is on the branch (`7172db8`). `iec-never-float-2` and `iec-bench-words-2` may be there or not: both lists apply either way. Then ONE of these two lists, by whether `iec-valves-pilot` is on the branch. All lines are patch files under `docs/handoffs/patches/`, applied with `git am` in this order; they touch only `ui/views/valves/` and `tests/ui/`, so they may go before or after S1's ten.

| | THE PILOT IS NOT ON THE BRANCH | THE PILOT, THE BAND AND THE REST OF ITS ORDER ARE |
|---|---|---|
| 1 | `iec-lobe-short-ramp` | `iec-lobe-short-ramp` |
| 2 | | `iec-lobe-short-ramp-pilot` |
| 3 | `iec-free-valve-stage-today` | `iec-free-valve-stage` |
| 4 | `iec-free-valve-float-today` | `iec-free-valve-float` |
| Tried on | `e16117e9` and S1's ten after them: builds, no warning, lint ok (661), 268 of 268 view cases, `build.lobe.free` passes; whole tier not run | `9a061871`, S1's ten between 2 and 3: builds, no warning, lint ok (670). **Whole tier 899 of 900, the nightly cases 5 of 5.** The one red is `host.sim.bakes` (`knockLimitCurrent`: the baked tables are keyed to the simulator, which this step changes): the integrator's bake cures it, not mine |

The sums:
```
4b4519fc98e67fbc075486aca0dc53feb0f40a4ba8118f89dbb8c3f2a84a984d  iec-never-float.patch
299adc00dcb710b0d973e1c5908795863acd1d57b234adb0faf66e4cefffd8ff  iec-lobe-short-ramp.patch
b3ca770718d0a3ed0a89b1b914074c383eeedafc18dfc28dc6a5cf00e94b891f  iec-lobe-short-ramp-pilot.patch
624e7b4618e1ee5b87e442a8de3757fec3b7eb5a8070da930b814d7a7453bfc0  iec-free-valve-stage.patch
b90dac7f0bea286baf5aa20b7337d045b580009607aeb362a986f2c098e8a4f2  iec-free-valve-float.patch
cae4f4a9be1ccd908f69bea6e4de44d58045ed64dccf9bc3b12f16f10d647523  iec-free-valve-stage-today.patch
4ef22c77543c80677a5a1f7c24137213abd9e0411557e1a36ca0441efb98afd7  iec-free-valve-float-today.patch
```
**Tried again at 16:51 on `865935b6`** (IE-1's four landed): both lists still apply, with the two follow-ups and without. The pilot's whole order applies there too, 307 of 307 view cases.
**VER-G, 18:31: GO on the four of the second list**, with S1's in one push and the bake after (884 of 885, `host.sim.bakes` the one red; 17 window tests; nightly 5 of 5).
**What needs what of S1's:** `iec-lobe-short-ramp` goes with `s1-short-ramp`; the free valve's stage with `s1-free-valve-stage`; the free valve's float with `s1-free-valve-float` and `s1-valve-telemetry`. One without its partner fails `ui.build` (`build.lobe.law`, `build.lobe.free`).
**The golden that moves:** `valves.lab`, once, in the free valve's stage; the same file by either list. No other.
**Mind:** `RampBand::kSoftest` (the band's margin) may go once `s1-soft-ramp` is on the branch; it is harmless until then and is not in this push. If the first list lands, my pilot and all after it are refiled on it: tell me. Mixed states (the pilot without the band) I have not tried.

**What the pilot cannot show yet** (faults of today's simulator, found by others and being mended for that window):
- **An engine that floats does not take up a cam dragged under it until it slows** (S1, measured on the roadster at 6000 rpm: the hand ends on a sound cam and the engine still floats). So a person dragging against the amber float line may hear nothing change (16 N m where the cam makes 176). One typed value is taken up, which hides it. `s1-two-stage-float` cures it.
- (An entry here said that every write of a cam drag costs a cycle of spark and burn. **That was wrong**, and the lead has taken it back: N1 measured that the Lab cam's fields do not do it; the reference's cam dial and the bore and stroke do.)

**The nightly cases that open or drive VALVES** (the lead's rule of 11:20; found by searching the tests for the stage, its model and its files):

| | pinned | today | all three | the pilot |
|---|---|---|---|---|
| `ui.build.reverse` (the stage over the real Spec, handles dragged) | passes | passes | passes | passes |
| `shell.workspace.valves` (the application opens VALVES) | passes | passes | passes | passes |
| `shell.workspace.engine` (ENGINE reads VALVES' model) | passes | passes | passes | passes |
| `ui.frame.pictures` (pictures; checks nothing) | runs | runs | runs | runs |

No nightly case covers the flow bench by name; `valves.benchcap`, in the default tier, does.

The filed patches' sha256 (a refiled one changes its line here):

```
1ef239903c74b6dc78a3f4ba055f0b0e853aefd2245646cd095ca37be5101695  iec-valves-handles-pinned.patch   (refiled 11:58 UTC; it replaces fe99bf21)
a8d34771db7fdada86b8a7c978fcbfa0b6657f80daf9077b859e18e73bd5153c  iec-valves-today.patch   (refiled 11:58 UTC; it replaces 94e601b7)
40a4bc077bbaa69ecf38d22a95613f716e5137ca2a364520d620bb74084652bc  iec-valves-bench-cap.patch   (refiled 11:58 UTC; it replaces 43033276)
d85129915f7de7b731b9dadbca14ab2e61799af6675e1393c5fb7f06d1c922b2  iec-valves-pilot.patch   (refiled 12:56 UTC; it replaces 5f27a744 and 1374a59a)
41b4e40a87b3767c22c440d2142351f175c6b1300b5ad71fa493eaf25347ecf9  iec-valves-corners.patch
cf63fdb1eb4ec0422d0a1dfaf7868329449d7dd0736d3c422c1dd679665e536f  iec-valves-band.patch   (refiled 13:39 UTC; it replaces 5b931fbe)
299adc00dcb710b0d973e1c5908795863acd1d57b234adb0faf66e4cefffd8ff  iec-lobe-short-ramp.patch
b3ca770718d0a3ed0a89b1b914074c383eeedafc18dfc28dc6a5cf00e94b891f  iec-lobe-short-ramp-pilot.patch
dda7b92819eb656285579b996a4d2d4c753928f9a1d479fb65237caa027e2d35  iec-valves-head.patch   (refiled 14:17 UTC; it replaces 14525b2c)
960f8e3da4d2240d836a87608e7d80c35cd9ad047b34b5c159779b9b2b6bf8a1  iec-second-lobe.patch
624e7b4618e1ee5b87e442a8de3757fec3b7eb5a8070da930b814d7a7453bfc0  iec-free-valve-stage.patch   (refiled 15:10 UTC)
aa42219c22620a2bc641291dc9f239ad7076673b1462968df0d241822b9e5bc3  iec-shift-tab.patch   (refiled 15:19 UTC; it replaces 38d936a3)
14b527bc61398e2fad39b20003b6ab6e66c422980fb2671219b1b56f683e17c8  iec-valves-short-free.patch   (refiled 15:10 UTC)
023da6db9ec363385817765b9a10837230a538daddb15116dd363278641186f0  iec-valves-band-2.patch
7b7b4b9393485ef5b90f0e06781865aa7fdf9bd54839e9bd5936d6736479ac66  iec-valves-inks.patch
6f64b2adb74a949b7250bef29507709fc63aa7dc55d0f93937f9cfae3ca78059  iec-bench-words.patch
3654380136713b56c19825df9791f55fff680b9ff46a4f685637cfd4e5b27f3f  iec-valves-head-2.patch
4b4519fc98e67fbc075486aca0dc53feb0f40a4ba8118f89dbb8c3f2a84a984d  iec-never-float.patch
41063d64594896335cb58bd7a1c68d042852c3344ff30353a8cf50dbae057c0a  iec-never-float-2.patch   (its message only: it replaces 6df6c889)
a974fe1043229881365961758cced4715a674db405503c7789ab0d88051bb567  iec-valves-overprints.patch   (it replaces iec-words-apart, f473b9b8)
f6d08536689f7498e123ed3bb2a2e4198381e2c677559cb300c77614e27e4f1c  iec-overprints-cases.patch
b90dac7f0bea286baf5aa20b7337d045b580009607aeb362a986f2c098e8a4f2  iec-free-valve-float.patch
89d5187e3c37e0c07faf33af2ee7d985b3867f3dee7a6f5581dd2477a1b2d98e  iec-bench-words-2.patch
bb6987b2d613a83cfbeb68939c1991a858c385561ffe1fea7d778caef0e06a1a  iec-valves-cases.patch
00f53638dbb7c9478dbdf95d0a77268e25252cf404a1a95afb6b638c02634f06  iec-window-cases.patch
640a748c9e2222c0a00e2b27f43f7ed8bcd52d377617f22d4169db29a2db1896  iec-valves-short-free-2.patch
cae4f4a9be1ccd908f69bea6e4de44d58045ed64dccf9bc3b12f16f10d647523  iec-free-valve-stage-today.patch
4ef22c77543c80677a5a1f7c24137213abd9e0411557e1a36ca0441efb98afd7  iec-free-valve-float-today.patch
```

## The reviewer's survivors, and what fails now (the lead's word, 11:52)

Each was made again in my tree against the refiled patches. The line numbers in the older tables below are the first filings'.

| Broken | Now fails |
|---|---|
| `moved_ = false` out of `take()`: a press after a drag writes | `valves.handles.press`, "a press after a drag wrote" (a drag, then a press whose hand shakes, on one stage) |
| `closeGestures()` not ending the gesture | `valves.handles.closed`: the next edit joined the drag's step |
| the same, the drag not let go of | `valves.handles.closed`: the hand still writes after the window took the pointer |
| a two-stroke's port marks jumping to the hand | `valves.handles.ports`: all four, on the middle and 6 px off; press, travel, and back |
| the bore's cap from 1.1 times the bore | `valves.benchcap`: 1.0001, 1.01, 1.05 and 1.3 times it |
| the lift not dragged down | `valves.handles.moves`, now both ways |
| a reach of 13.5 px (and of 9.5) | `valves.handles.reach`: 10 px takes, 12 does not, above and to either side |
| Left and Right taken by the stage | `valves.handles.pedals`, all four arrows |

**The fault it measured: a peak dragged straight across wrote the lift too**, a rounding away (0.0124 came back from the pixel as 0.012400000004768), and `Build::change` then drops the lift's noted source. Mended: a drag
now writes the fields as they were when it began plus the hand's travel, so an axis the hand has not moved is written to the bit as it was, and the build returns before it touches the source (`Build.cpp:420`, read). A drag
out and back gives back every bit. `valves.handles.axis` holds both, for either cam, either stage and free valves; it fails when the lift, or the centreline, goes by the pixel again. MemoryDoc can show it: the value differs or it does not.

The first form of that mend moved a golden (`valves.lab`, drawn after a drag) by the drag's last digits. The degrees are now worked through the same pixels as before, and no golden moves.

**Seen by the same reading, not mine:** on the real document a drag that goes out and comes back leaves an undo step (the lead has passed it to the host's sessions).

## What today's handles do (`tests/ui/views/ValvesHandleTests.cpp`)

Six handles: a ring at each peak, a mark at each seat event. Dragged through `HeadlessHost`, on stage A, on stage B and on free valves.

| Handle | Moves |
|---|---|
| Peak, across | The centreline, a degree a degree (the exhaust's counts the other way) |
| Peak, up and down | The lift |
| Seat mark | The seat duration, two degrees a degree, about the centreline; the 1 mm duration by the same amount |
| A free valve's peak | Its opening and closing together, and the lift |
| A free valve's seat mark | That event alone |

No other field moves. The build is written at every move of the hand (so the sound follows; that a cam is heard at once is the plan's
own measurement, not repeated here). One drag is one undo step, and undo puts every value back.

`valves.handles.moves`, `.scale`, `.reach`, `.pedals`. Each runs over a list of stages: the new one joins the list and the checks stay as they are.
Amounts are held to half a step (0.5 degree, 0.05 mm), because the shared handle lands on round steps and today's writes whatever the pixel gives.

### Each check broken once in `ValvesWorkspace.cpp`

| Broken (line in the unbroken file) | Fails (line in the test) |
|---|---|
| 553, a value written 0.6 too far on one handle | `moves`, 154 |
| 601, the 1 mm duration not written | `moves`, 154 and 158 |
| 258, nothing written until the release | `moves`, 136 |
| 258, a gesture a move | `moves`, 137 |
| 370, the lift's axis refitted during a drag | `scale`, 183; `moves`, 143 |
| 535, a reach of 16 px | `reach`, 204 and 206 |
| 540, the last handle in reach and not the nearest | `reach`, 220 |
| the workspace takes keys while it is dragged (`key()` added) | `pedals`, 247 |

## Faults in today's handles (measured in a scratch case, 1100 x 700, not kept)

1. **A click changes the engine.** Pressing a ring 7 px off its centre and letting go moved the centreline from 108 to 115.6 degrees and the
   lift from 12.4 to 12.05 mm. Even a click dead on the ring leaves an undo step that changes nothing you can see (107.99998). The shared handle's relative drag ends both.
2. **Past the end of the range the ramps are lost.** A seat mark pulled out past 360 degrees and back to where it was taken
   leaves 268 and 248 degrees where it was 268 and 244; pulled in past 140 and back, 268 and 228. The two durations hit their limits separately.
3. **The stage can change under the hand.** If stage B engages during a drag, the drag goes on in stage B's fields: B's centreline
   jumped from 106 to 118.9 degrees and its lift from 13.8 to 12.4 mm.
4. **Escape does nothing in a drag** (the plan says so; confirmed).
5. **A free valve with stage B engaged is drawn wrongly, and its ring is dead up and down.** The stage draws B as a free valve. The simulator
   always runs B as a cam (`sim/valvetrain/lab.fm:170`). The ring stands at B's lift and writes A's.

### Faults 1 to 3 mended in today's stage: `iec-valves-today.patch`

- **A press writes nothing until the hand has gone 3 px**, the distance the panel's rows use (`FieldInspector.cpp:1240`) and the shared handle will (`kTakes`). A drag then goes by the
  hand's whole travel, those 3 px too, so taking a ring off its middle no longer makes it jump. The two-stroke's port
  marks share this code (read; the new cases drive the cams only).
- **The release is written**: where the hand let go is the last value, in the same step, even when no move reported that place. Today's stage did this already; no case held it.
- **The duration stops at its range**, and the 1 mm duration keeps the distance it had when the mark was taken.
- **A drag stays in the stage it began in**, both ways, and its mark with it: a few lines, so it is in.

No existing case pinned a fault, so **no line of the filed cases changes**. New: `valves.handles.press`, `.range`, `.stage`, each of which fails on the unmended code, and
`.release`, which holds what was already so.

| Broken in `ValvesWorkspace.cpp` (line with the patch) | Fails in `ValvesHandleTests.cpp` |
|---|---|
| 579, every movement a drag, however small | `press`, 263 and 265 |
| 563, 3.5 px needed and not 3 | `press`, 269 and 271 |
| 579, a drag back within 3 px no longer one | `press`, 271 |
| 570, the mark 3 px off the hand | `press`, 249 |
| 267, the release not written (the lead's break) | `release`, 301 |
| the duration not held in its range (*) | `range`, "the ramps squeezed at the end" |
| the ramps read again at each move (*) | `range`, "the ramps not given back" (with ramps of 8 and 60 degrees only; the demo's 24 alone let this one through) |
| the stage not kept, or always A (*) | `stage`, "the drag moved ..." |

(*) Broken on the first filing; that code and those cases are the same in the refiled one, some lines further down.

### The flow bench without the bore's cap: `iec-valves-bench-cap.patch`

Found by IE-H. A valve stated wider than the bore is used at the bore by the simulator (`sim/valvetrain/area.fm:72-73`); VALVES' own bench used the stated diameter. On a
60 mm bore, a 75 mm intake valve was drawn flowing 0.261 m^3/s at the top lift where one at the bore flows 0.172 (measured), and the mark at a quarter of the diameter stood too far
out, even where the curves are the simulator's. `valves.benchcap` holds the flow, each valve by itself, and the stage's drawing.

| Broken in `ValvesModel.cpp` | Fails in `ValvesTests.cpp` |
|---|---|
| neither valve held (the code before) | `valves.benchcap`, 654, 655, 661, 662 and 674 |
| 210, the exhaust alone not held | `valves.benchcap`, 655 and 662 |

### Fault 4, its own item: today's stage draws stage B as a free valve

- **What I read.** `sim/valvetrain/lab.fm`, `apply()`: with free valves, stage A's profile is made from the free events (`requestFree`, lines 163 and 167), while stage B's two
  (lines 170 and 171) are always made from the cam fields. So with stage B engaged the simulator runs B as a cam, whatever the actuation says. Whether that is meant or the
  simulator's own fault is the valvetrain owner's to say; the lead puts the question.
- **In the pilot** B is drawn and edited as that cam.
- **In today's stage** it is left as it is. Tried in a scratch tree (stage B's lobes never free, two words in `ValvesModel.cpp`): of the VALVES and frame picture cases one golden moves, **`valves.lab`**, because its picture has a free intake with stage B's
  curve ghosted behind it. The line for the ruling: "stage B's ghost becomes the cam lobe the simulator runs".
- **If the owner says B should be a free valve too**, the picture was right and the pilot's line goes back; the ring writing the wrong lift would still need mending.

## What the plan has slightly wrong about VALVES

- **"Steps: none" also means no fine control:** one pixel is 1.06 to 1.22 degrees of crank at the frame's two sizes, so 2.1 to 2.4 degrees of duration,
  and 0.03 to 0.11 mm of lift. Whole degrees suit a drag; a step of 1 mm of lift (the handle's default) does not. I will give the lift 0.1 mm, and 0.01 with Shift.
- **"The scale is refitted at every change"** is not so here: VALVES already keeps its lift axis during a drag.
- **The rings stand on the parked lobe, not on the one that runs.** With a phaser 40 degrees out the ring is 37 px from the peak of the solid
  curve. I would leave it: the parked lobe is what the fields say, and it does not move under the hand.

## How the new handles go behind `--pilot valves`

One class, two factories. `makeValvesWorkspace` stays as it is; `makeValvesPilotWorkspace`, named in a new one-line `ui/views/valves/pilot.h`,
makes the same `ValvesWorkspace` with a `HandleSet` in it.

The switch, line by line (built, and tested in the frame through `slot.make`, and in the application itself):

```cpp
// ui/views/valves/pilot.h, the whole file; CMake finds it when it configures (ui/CMakeLists.txt:191), nothing to add there
TEE_UI_PILOT(valves, makeValvesPilotWorkspace)
// ValvesWorkspace.h, beside today's factory
std::unique_ptr<Workspace> makeValvesPilotWorkspace(WorkspaceContext& c);
// ValvesWorkspace.cpp: one class, a second argument that is off by default
explicit ValvesWorkspace(WorkspaceContext& c, bool pilot = false) : Workspace(c) { ...; if (pilot) makeHandles(); }
std::unique_ptr<Workspace> makeValvesPilotWorkspace(WorkspaceContext& c) { return std::make_unique<ValvesWorkspace>(c, true); }
```

`register.h` is not touched, so the rail's VALVES stays today's. `makeHandles()` makes the set last, after the stage's other items, so it lies on top of them and
comes after them in Tab's order. Everything else asks `handles_ != nullptr`. In a test the frame gets it as `slot.make = makeValvesPilotWorkspace`.

- **Without the set** every line that runs today still runs, so the default's drawing is the same by construction, and today's 15 `valves.*` goldens
  and 2 `frame.valves` ones prove it.
- **With it** the editor's own rings and marks are not drawn and its hit test answers nothing on a four-stroke; the set does both. The curves, bands,
  numbers, ring, bench and lower panels are the same code.
- **The duplication** is the old hit test, drag and marks, about 90 lines, which go when the pilot becomes the default.
- **A handle for each thing it edits:** six for stage A, six for stage B, six for free valves, of which six show. Each then has its own fields, range and default,
  and fault 3 cannot happen: a held handle keeps its stage.
- **A two-stroke's ports** keep today's marks in the pilot (phase 1's remainder).
- **New goldens**, density 1, at the frame's two stages: `valves.edit.small`, `.large` (at rest, the numbers at their marks), `.small.b`, `.large.b` (stage B engaged: the numbers beside a
  ring too near the phaser's band), `.small.held`, `.large.held` (a peak in the hand: the ghost and the words).

### What the pilot does, and the case that holds it (`ValvesHandleTests.cpp`)

The filed cases `valves.handles.*` run on the pilot too. Their checks are the same but for one: a mark's reach. The shared handle takes a press up to 11 px from a mark's edge,
some 16 px from its middle, where today's takes 11 from the middle; so the press that must miss is 24 px away on the pilot and 14 on today's, and both now to the left, because a number stands above.

| | |
|---|---|
| `valves.edit.press` | A press without a move changes nothing and opens the typing |
| `.typed` | Every mark typed; "110 x 12.8" on a peak, one step; 200 degrees refused with the range |
| `.shift` | Whole degrees and tenths of a millimetre; tenths and hundredths with Shift |
| `.escape` | All six: every value back, no step, redo kept, the rest of the press dead. In the frame made as `--pilot valves` makes it, Escape in a drag is the drag's before it is the open card's |
| `.keys` | No pointer at all: Tab, arrows, Shift, Enter, digits, Delete; in the frame, the arrows are the handle's until Escape |
| `.wheel` | A turn of the wheel over a ring steps it; the lift's scale stands still until it rests |
| `.limits` | Both ends said, the ramps kept; the 1 mm duration's end said when it comes first; the piston said in amber and passed |
| `.stage`, `.ghost`, `.a11y`, `.rest`, `.look` | The stage changing in a drag; the old lobe; eight sliders; no frame at rest; the pictures, no text over text |

Twenty-two breaks of `ValvesWorkspace.cpp`, each failing its case: the stops, the lift's step, a held mark kept shown, the ghost, the doubt (its words and its threshold), the ramp written, the
scale held, the selection, the focus let go, stage B as a cam, a free valve's two ends, the redraw, the number hidden while held, Delete's second duration, the scale kept through the wheel; and `onHandle`, the handles first in Tab's order, the part selected as Tab comes in, and the three of a change of stage. Two of them got through at first
(the lift's step, the redraw) until the cases were sharpened.

### The application itself, a drag with the engine running

`tee-headless --workspace valves --pilot valves --preset content/builds/first.json --size 1600x1000 --script ...` (Linux, no window; the 2.0 L turbo four). The same run twice, idling from 0.5 s: once with no hand, once with
the intake's peak dragged from 4.0 to 5.5 s, 20 px to the left and 26 down, in ninety moves.

| | No hand | The drag |
|---|---|---|
| What the simulator had been sent | | at 4.75 s, half way, a centreline between 114 and 124 degrees; after it 109 (from 130), the lift 10.0 mm (from 10.7), the duration and stage B's centreline as they were |
| Lowest and highest rpm, 4.0 to 5.55 s | 744 to 774 | 726 to 774 |
| 5.55 to 9 s | 743 to 758 | 725 to 778 |
| Level, each quarter-second from 3.5 to 7.5 s | -37.2 to -36.3 dB | -37.2 to -36.3 dB |

All nine checks of the script held; no fault, no stop. The two sounds are the same to the sample until 4.214 s, 0.2 s into the drag, and differ from there: the sound follows the hand. Nobody has listened to it.

**Run again on the final stack** (13:15 UTC, the branch's tip with all fourteen patches): the same nine checks held, the same rpm, the sounds apart from the same sample.

**A drag past what the lobe can make**, the same way, on the 1.8 L roadster (240 over 204 at 8.6 mm): the intake's closing mark pulled 60 px in over a second at idle, where the hand asks for some 113 degrees. The simulator was sent 186 and 150
(187 and 151 with the band as refiled: run again at 13:58, five of five checks, 827 to 894 rpm in the drag, 833 to 857 after it) and nothing past it; the handle stood at its hatched edge with "the gentlest ramps this lobe can have: 186 deg at the seat for 150 deg at 1 mm" (seen in the picture). The engine ran on: 828 to 894 rpm in the drag, 831 to 858 after it, 869 to
892 before. The page also said in amber that the intake's valves float from 4663 rpm there. **Mostly the cam's own**: S1 gives 4718 with its cure (the lead's word, 13:31).

### Two marks close together

On the shared handle a seat mark takes a press up to 15 px either side of its middle (4 of its own, and 11), a ring up to 17. So **two seat marks' reaches overlap when they stand less than 30 px apart**: on the smallest stage (1.22 degrees a pixel)
when the parked overlap at the seat is under some 37 degrees. That is common: on `first.json` they stand 12 px apart there (read off the picture). **The nearer mark wins**, held by `valves.handles.reach` on both
stages at 8 px. Exactly one on the other, the intake's opening wins; Tab reaches the exhaust's closing all the same.

### The reviewer's three reads (the lead's word, 12:08)

1. **The reach.** Today's figures stay today's: 10 px takes, 12 does not, above and to either side. The pilot's are its own, in the same case: 14 takes, 19 does not. One direction is left out for the pilot, straight up from a ring,
   because its number stands there and a press on it is the handle's too.
2. **The order in `pointerMove`.** On today's stage the board is told last again, as it was; first only on the pilot, whose handles learn there where the pointer is.
3. **A drag held through a change of stage.** Its amber words, its overlap and its lobe separation are now of the lobe in the hand and the other cam on that stage; the simulator's own overlap is used only for the stage it runs.
   `valves.edit.stage`, broken three ways. The figures over the plot still say the engine's stage, as they should.

### The corners (the reviewer's verdict of 12:24), `valves.handles.corners`

| Broken | Now |
|---|---|
| A mark may be dragged off the plot's end | fails: a free valve's closing pulled past the end stops there |
| A seat mark past the lobe's middle stops at the shortest | fails on today's stage, where the duration grows again; the pilot's stops hold it at the shortest, said in the same case |
| An event not carried over the cycle's end | fails: 460 to 700 degrees moved on, its 240 kept |
| A free valve's ring with stage B engaged writes B's lift | **no case, on purpose**: today's stage draws that state wrongly (fault 5), and a case would hold the fault. The pilot's `valves.handles.moves` holds the right one |
| A free valve closing at 720 written as 0 by a drag straight up (read by the reviewer) | a fault, small; mended, and fails without the mend |

### The ramps a lobe can have (`iec-valves-band.patch`)

From [s1-seat-duration.md](s1-seat-duration.md): for a lift and a fatness a lobe's 1 mm duration can be only a least to a greatest **share** of its seat duration; asked for another, the simulator runs another cam.

- **A hand on a seat mark does leave the band**, because the mark keeps the two durations' *difference*. 240/204 at 8.6 mm keeps 36 degrees, too gentle under a seat of 185.05; 240/222 keeps 18, too steep over 248.7
  (from `rampBand`; the drag was run to both). So the mark stops at `r / (1 - least)` and `r / (1 - most)`, in whole degrees inside: 187 and 248.
- **Dragged, stepped or typed** it stops there: "the gentlest ramps this lobe can have: 187 deg at the seat for 151 deg at 1 mm".
- **A cam from outside the band** (a file's, or one the lift or the fatness carried out) is not taken further out, can be moved in, and is given back as it was.
- **Amber on the page**, over the plot: "INTAKE A RUNS 213 DEG AT 1 MM, NOT 204", for each lobe; "INTAKE VALVES FLOAT FROM 5350 rpm, UNDER THE REDLINE", and the exhaust's when `tel.valve.floatSpeedEx` is there. What does not fit is counted ("+2 MORE"). Beside the
  handle: "runs 213 deg at 1 mm, not 204". Until S1's cure lands the float line also shows the false float: it says what the engine does.
- **`Lobe::build` against the simulator** (`valves.band`): S1's sixteen cams within 0.02 degree, its fifteen bands within 0.0012 at the most, and 0.002 to 0.005 inside the table's at the least, by the margin and the flag's tolerance.
- **My own cases that change with it**, on the pilot only: where a mark pulled in stopped at the field's 140 degrees it stops at 146 on the intake, in `range`, `corners` and `edit.limits`; the case of the 1 mm duration's own end uses a full lobe, the only kind that can have ramps so steep.
- **Not covered:** the 1 mm duration has no mark on the stage; typed in the panel it is not stopped, only said in amber.

### The soft end, and the float figure near it (the lead's question, 13:31)

**My stop at 186 was on the good side by luck.** The stop was the first whole degree inside the band, so it stood anywhere from nothing to a degree inside, and within some tenths of a degree of the edge today's simulator takes the valves to float far too low (S1's
rounding, `s1-soft-ramp`). Measured with the simulator's own `CamShape` and `ValveFloat`, today's and with S1's cure, at 8.6 mm, a fatness of 0.5 and the roadster's spring, for ramps of 28 to 60 degrees in halves: of the 65 stops, 50 stood
where the float speed was over 100 rpm too low, the worst by 1341 (ramps of 53.5: 5597 for 6938).

**So the band has a margin now.** What decides it is the ramp's k: the worst error over five lifts from 6 to 18 mm, three fatnesses and five durations was 22 % at the solver's floor (0.05), 9 % at 0.1, 3.2 % at 0.15, 2.2 % at 0.2, **1.5 % at 0.25** and 1.1 % at 0.3.
The band's least is the share made at k = 0.25: 0.0011 to 0.0022 inside the floor's. 240/204 now stops at **187** degrees, not 186. It costs a degree or two of travel that the simulator would still have made; when `s1-soft-ramp` is on the branch the margin can go
(`RampBand::kSoftest`).

**The margin measured again on the cured simulator, and taken out (`iec-valves-softest`).** The simulator's own `CamShape` and `ValveFloat` against the same law in double, 150 cams for each ramp (six lifts from 4 to 18 mm, five fatnesses, five durations): the float speed is at
most 0.38 % out at k 0.05 (the solver's floor), 0.55 % at 0.06, 0.50 % at 0.1, 0.42 % at 0.2, 0.41 % at 0.25, 0.51 % at 0.4. It is 0.51 % just over 0.5, where the old expression takes over, 0.71 % at 1 and 1.1 % at 1.5: so the soft end is no worse than the rest, and the margin bought nothing.
The band's least is now the share the solver's softest ramp makes. `build.lobe.soft` (new) holds the simulator to it: made as asked, and the float speed within 1 % of the law's. It fails with S1's cure taken out (16 % out) and with a band 0.003 softer. In the application the roadster's mark, pulled far in, stops at 186 over 150
and the engine idles on (5 of 5 checks). Three of my cases name the new stop: `valves.edit.limits` and `valves.handles.corners` (146 to 145 on the demo's intake) and `valves.band`.

**What the amber says at 186.5 over 150**, if the panel takes a cam there: nothing about the ramps (the lobe is made as asked), and "INTAKE VALVES FLOAT FROM 3779 rpm, UNDER THE REDLINE", S1's figure for today's simulator, some 900 too low. **The float figure is the simulator's of today, not the page's, and near the soft end it moves with
S1's cure.** The page does not say which part of it is the fault.

### The lobe for ramps too short (`iec-lobe-short-ramp.patch`)

S1's second patch makes 240 over 223 at 222.65 degrees where today's makes 218.1. `Lobe::build` takes the same branch. **`build.lobe.law`** (`tests/ui/build/LobeLawTests.cpp`, a new file, by the lead's word for the case; it needs the compiled simulator) calls the simulator's own `CamShape` and holds the drawn lobe to it: the span
within 0.1 degree and the lift within 0.005 mm through the event, for fourteen cams. On S1's three it passes; with the drawing alone changed, or the simulator alone, it fails at six of them: that is what makes the two land in one step.
My first form moved `valves.lab`: its small second exhaust lobe states no 1 mm duration, so the branch now answers only a duration that is stated.
**Seen by it:** that second lobe is drawn by the cam's law and the simulator makes it a free valve. Measured and ruled on: the next section.

### The second exhaust lobe is a free valve (the lead's ruling, 13:50: the drawing shows what the simulator runs)

**Measured** before any mend, by a new case `build.lobe.free`: the simulator's own `ValveLab::apply` and `CamShape`, compiled and called, against `trainOf`'s lobes.

| The second event | Event at rest on the seat, run and drawn | The lift, worst difference |
|---|---|---|
| 60 degrees, 2 mm (the defaults; the flanks run are 24) | 60 run, 65.3 drawn | 0.44 mm of 2 |
| 20 degrees, 2 mm | 20 run, 21.8 drawn | 0.44 mm of 2 |
| 200 degrees, 4 mm | 200 run, 209.8 drawn | 2.70 mm of 4 |
| 120 degrees, 10 mm, flanks 60 | 120 run, 130.1 drawn | 1.95 mm of 10 |

S1 measured the same at the defaults (65.3 for 60) on its own.

**A neighbour, found by the same case:** a free intake or exhaust whose event is shorter than its two flanks and a degree is run at that length, not at the one asked (20 degrees with flanks of 25 is run as 51), and is drawn as asked. The same ruling covers it, in the same patch.

**THE GOLDEN THAT WILL MOVE, named before it moves:** `valves.lab`, which is on the branch. It draws the demo's build with a free intake and the second event on (680, 60 degrees, 2 mm). **Reason:** its small lobe is drawn by a cam's law, 5.3 degrees
too long and up to 0.44 mm wrong, and the simulator runs a free valve there. An intended change of a picture that was wrong. No other golden is expected to move; if one does, the patch stops.

**Mended** in `iec-second-lobe.patch`, both. On the default build's settings the drawing now has the simulator's event to 0.01 degree and its lift to 0.005 mm, as in five other settings within the fields' ranges. `valves.lab` was looked at before and after, by this session: only the
small lobe at the cycle's two ends differs, steeper, flat at its top and shorter; the texts are the same.

### The head from below on the stage (`iec-valves-head.patch`)

IE-H's drawing (`ieh-head-below`, `ieh-head-cases`, `ieh-head-derived`), called by the pilot's stage; each kind of valve is taken by its rim.
Order: the pilot, the band, IE-H's three, this.

| Stage | Where | The drawing's rect in the window |
|---|---|---|
| Smallest window (1100 x 700) | A fourth tab, HEAD, beside BENCH, PHASERS, SPRINGS | 363 x 189 px at 369, 405 |
| Large (1600 x 1000) | Its own panel between the ring and a shorter bench | 304 x 180 px at 908, 438 |
| Wide and lower than 760 px | Two tabs, BENCH and HEAD, in the bench's panel | 300 x 254 px at 772, 358 (a stage of 1100 x 640) |

- **Drag:** the rim follows the hand, to half a millimetre's step, for two to five valves, both kinds, both ways, on both frame sizes. One field, one step of undo.
- **Stops:** the bore ("a valve is used at the bore, ..., at most"; the owner's ruling of 21 Dec); the field's range on a bigger bore; and 1 mm, one step above 0, because 0 asks for the simulator's own size, which Delete gives.
- **Amber, no stop:** "valves touch, seen flat"; and "under 10 mm, very small: run as it is". The simulator uses any stated size above 0 as it is, up to the bore (`sim/valvetrain/area.fm:72-73`, `Head::setup`; read), so a floor at 10 mm would
  have been my own and not the engine's. The 10 mm is still my judgement: the smallest valve stated in the builds is 21 mm (all 168 stated sizes read).
- **Keys:** after the six cam marks Tab comes to the two rims; Right is wider for both, as for every handle.
- **Tests:** `ValvesHeadTests.cpp`, `valves.edit.head.*`. Fifteen breaks in `ValvesWorkspace.cpp` tried in all; one did not build and was written again, two got through until the cases were sharpened (a two-stroke
  after the HEAD tab; a grip left over the bench), and each fails now.
- **Looked at by this session, an agent, not by a person:** the three new pictures. At first the sizes stood on the valves with the word DERIVED and hid the grips; now the sizes stand only beside the bore.

**The eight pictures of the pilot's own stage, blessed again once** (the lead's word, 14:01; none was on the branch): each has HEAD's tab (small) or HEAD's panel, a smaller ring and a shorter bench (large), and that is the reason for every one.
`valves.edit.small`, `.small.b` (stage B), `.small.held` (a drag), `.small.amber` (the amber lines); `valves.edit.large`, `.large.b`, `.large.held`, `.large.amber`. In the large ones the head's sizes are dim, the simulator's own. I looked at all eight and the three new ones.

**The application, with the engine running** (`tee-headless --workspace valves --pilot valves --size 1600x1000`, `first.json`, idle): the intakes' rim pulled 20 px in over 1.5 s. The simulator was sent the intake's diameter on the way and at the end (33.8 to 24.0 mm), the exhaust's and the
cam as they were; nine of nine checks; no fault. 740 to 774 rpm in the drag (744 to 774 with no hand), 739 to 758 after it (743 to 758). The two sounds first differ about 0.26 s into the drag. The flow bench, the simulator's own, followed. Nobody has listened to it.

**Seen on that picture, today's stage too, not mended:** the bench's two "D/4" words lie over one another when the two valves are nearly of a size.

### A free valve with two stages (`iec-free-valve-stage.patch`; for the simulator window's step with S1's `s1-free-valve-stage`)

**THE GOLDEN THAT WILL MOVE, named before it moves:** `valves.lab`, a second time, after `iec-second-lobe`. **Reason:** its free intake's stage B is drawn faint at stage B's lift, 13.8 mm, and with S1's fifth patch the simulator runs the same free valve on both stages, at 12.4 mm; the
lift's scale, which fits the taller, follows. No other golden moves (every view case run).

- **The drawing:** a free valve is the same on both stages, at stage A's lift, on the pilot and on today's stage alike. The pilot's exception (stage B as a cam) is gone, and with it fault 4 below.
- **The panel** leaves out, on the parts' pages and the generated one, stage B's durations, lift and centreline of a valve that is free, and TWO STAGES, CHANGE AT and HYSTERESIS when both are. They come back with a cam; the page is made again at once.
- **Not touched, for the lead:** on stage A a free valve's two durations, centreline and fatness do nothing either, today (S1, read), and the panel offers them.
- **Tests:** `valves.free.page` (new), `valves.handles.moves` (free valves with stage B engaged, now on both stages of the view), `build.lobe.free` (both stages against the simulator; it fails without S1's fifth patch). Five breaks, each fails.
- `valves.lab` was looked at after: only the faint free intake and the lift's scale differ.

### Shift+Tab, and a short free valve (`iec-shift-tab.patch`, `iec-valves-short-free.patch`)

- **Shift+Tab** (`valves.edit.keys`, in the frame): tried on IE-1's patch; from BENCH the keys came to the first handle, since the set gives any focus to its first, and the next Shift+Tab left the stage past five handles. Without the mend the case fails.
- **The watch** was tried with a leak put in: `pointerUp` without `endGesture()` fails `valves.handles.scale` with the watch's own words.
- **The short free valve** (`valves.edit.short`): S1 measured that it keeps its middle (400 to 460 with flanks of 40 is open from 389.5 to 470.5). Three breaks, each fails.

### VER-G's breaks that failed no test (`iec-valves-band-2.patch`): each a case now

The code was right; the cases are new. Each break was made again as VER-G lists it, and fails.

| VER-G's break | Now held by |
|---|---|
| MEDIUM: stage B's marks stopped by stage A's lobe | `valves.edit.band.more`: two stages of 16 and 6 mm of lift, both cams |
| MEDIUM: the band kept by the lift alone, so a new fatness gets the old one | the same: fatness 0.5, 0, 1 in turn, the mark dragged after each |
| MEDIUM: stage B's lobes never said to be made otherwise | the same: "INTAKE B RUNS", "EXHAUST B RUNS" |
| LOW: float said only well under the redline; the redline and the exhaust's float out of the draw key; the lobe's doubt lost beside the piston's; the stop's sentence with a wrong 1 mm figure | the same |
| LOW: Delete on a free valve's peak; the ghost of a free valve with its ends swapped; the ghost with the new ramps | `valves.edit.ghost.was`: every piece of the ghost lies on the lobe that was, for all six handles, cams and free valves |

**The inks** (`iec-valves-inks.patch`, `valves.edit.inks`): the letters in amber are counted, on both themes. None on a calm build; every letter of the page's line, and of "+2 MORE"; one room under 1 mm and not the other; the margin to float. The lobes that run are strong,
stage B's faint, the ghost in the ink of the cam in the hand and none in the other's. Seven breaks, each fails.

### What a free valve offers (`iec-free-valve-stage.patch`, refiled)

- **Out of the panel:** the two durations, centreline and fatness of a free valve, stage A's and B's, and B's lift; TWO STAGES' three when both are free. **In their place** on its page: OPENS, CLOSES, FLANKS, which only the generated page had (my addition; the lead did not ask for it).
- **The line under what remains**, not amber: "A free valve has its events, not a lobe: the cam's durations, centreline and fatness, on either stage, are kept in the build and do nothing."
- **The search** answers for each by its name with the reason, on the part's page and with nothing selected (`valves.free.search`, in the frame).
- **The assistant is silent about it:** its field list finds these fields by name and does not say that they do nothing (read: `assistant/src/Tools.cpp` lists the build's own fields and knows nothing of what a workspace leaves out). The rule belongs in the host, where both can call it: on the lead's list for the next host window.
- **Read on the way, `host/src/Bake.cpp:242-253, 333`:** the bake of the intake phaser's curve moves `valve.inCentre`. On a free intake that field does nothing, so I would expect it to sweep nothing there. Not run.

### VER-G's three on the head (`iec-valves-head-2.patch`), and S1's two on the free valve

- **A rim under the pointer** lights the head and no cam: `valves.edit.head.place`. **The hatched edge's side**, right of an intake's rim and left of an exhaust's at the most: `valves.edit.head.stops`. **The branch for the field's range on a big bore** was dead, as VER-G measured: the handle stops there by itself, with its own words. Dropped.
- **Not changed:** while a rim is held its words cover much of the other kind's valves (VER-G saw it too). On the other side they would cover the valve in the hand.
- **The flank is in crank degrees** (S1), 1.1 ms at 6000 rpm for the default 40. The panel shows "deg" beside it already.
- **A free valve no longer floats by the cam's spring** (ruled; S1's ninth patch): the next section but one.

### Valves that never float (`iec-never-float.patch`), a fault in today's stage

The simulator gives a float speed of 0 for valves that never float: no spring stated, or air springs. The springs' panel read it as a speed. **Seen in the application**, `bike-adventure-twin.json` at idle: "FLOATS AT 0 rpm", "NEAR FLOAT -1257 rpm" in amber, and
the line that says why ("SPRING RATE 0: NO FLOAT") lying over "CYLINDERS". I counted 123 of 169 whole builds without a spring rate, by text and roughly; **VER-G's count is the one to use:** 195 four-strokes that state none, all read 0 on the running simulator, and 97 that state one, all a speed. Now "never", and why, in the margin's place; nothing amber. Seen again in the application after.
`valves.neverfloat`, on both frame sizes; three breaks fail it. If the simulator says the valves float all the same, the page says so.

**Where the simulator says 0** (`sim/valvetrain/float.fm:56-81`, `speedFor`; read and measured by calling it):

| | Given | The page |
|---|---|---|
| No spring rate, air springs | 0, line 59 | "never", and why |
| The roadster's cam and spring (25,900 N/m) | 7651 rpm | the speed |
| The same cam, the stiffest the fields allow (400,000 N/m, 2000 N) | 28,739 rpm | the speed, though no engine reaches it |
| A spring that would float only past 95,493 rpm | 0, line 80 (`best < 1.0e8f`) | "never", with no reason beside it: 10 of 180,000 settings tried, all at the fields' far ends |
| The reference's cam dial (`valve.model` 0), "THE CAM DIAL: NO FLOAT" since `iec-never-float-2` | nothing: the telemetry returns before it is written (`valvetrain.fm:306-318`) | "never" from the start. **Read, not run:** an engine switched from Lab to the reference while it runs may keep the Lab's last speed. The simulator's, for its owner |

### The cam editor's words over one another (`iec-valves-overprints.patch`): VER-G's T2 and T13

- **T2:** with two phasers and cold oil, on the smallest stage, "INTAKE PHASER SLOWED: COLD OIL" and the exhaust's lay over one another. Where a line does not fit on its side of its band it is said short: "INTAKE: COLD OIL", "EXHAUST: NO OIL PRESSURE". The PHASERS panel has it whole.
  **Seen first in the application**, `v10-52` from a cold start (`tee-headless --cold`) at 1100 x 700, before and after.
- **T13:** two lobes' names at one place: the second goes a line lower. Seen in the application on `x036-random103.json`.
- **`build.valves.overprint`** (`tests/ui/build/ValvesOverprintTests.cpp`): the two builds in the application's frame, by VER-G's rule (no more than a texel each of ink over another word's), at five sizes and eighteen between. On the branch as it is it reads **3.475 px on `v10-52` at 1100 x 700 and 3.333 px on `x036-random103` at 1600 x 1000**,
  VER-G's 3.48 and 3.33; with the patch none at any size. **Swept wider once, not kept:** widths 1100 to 2600 by 6 px at five heights (700, 760, 900, 1080, 1300), the four states: 5,020 frames, none. **More than VER-G's row said:** with no oil pressure the two lines met at most widths up to 1724.
- **Found on the way:** the exhaust's band and its ring stood on the intake's words. The words keep clear of both bands now.
- **`valves.wordsapart`:** by whole letters, on today's stage and the pilot's, both frame sizes: cold oil, no oil pressure, neither; a free intake's middle at four places by the exhaust's. Without the line lower it fails on the names, without the short words on the lines' height, without both on the letters and the bands.

### Float with a free valve (`iec-free-valve-float.patch`)

- **The springs' panel** shows the kind that floats first, and says "EXHAUST FLOATS AT" when it is the exhaust's (S1's third patch gives that speed; until it lands the panel shows the intake's alone, as today). With both free: "never", "FREE VALVES: NO CAM TO LEAVE".
- **The page's amber lines** needed no change: a speed of 0 was never said.
- **"Its flanks are in crank degrees, not a time"** is in the words on a free valve's page.
- **Seen in the application** on S1's ten: the roadster with a free intake idles at 884 rpm, "EXHAUST FLOATS AT 8092 rpm", nothing amber about float. `valves.free.float`; four breaks fail it.

### For whoever changes the drag's arithmetic

- `valves.lab` is drawn after a drag, so it holds the drag's last digits. The degrees go through the pixels the marks are drawn at (`angleAt(X(mark) + travel) - mark`); worked straight from the travel they differ in the seventh figure and the golden moves.
- An axis the hand has not moved must come out as the value itself, not as the value worked out again: the build drops a field's source on any difference. `valves.handles.axis` holds it.

### Found on the way

1. **The shared handle did not write the release**: let go at a place no move reported, the mark stayed where the last move was. IE-2 has mended it (`ie2-handle-2.patch`), and `valves.handles.release` passes on the pilot unchanged.
2. **The keyboard alone cannot reach any stage in the frame** (measured on the pilot: 200 Tabs and 200 Shift-Tabs from the start, none on a handle). The frame's Tab begins in the inspector and goes round its own
   stops. After any press on the stage, Tab goes to the handles. This is the frame's (IE-1's), and older than the pilot: I read it as true of today's stages too. **Mended by IE-1 (F6)**: my keyboard case now goes that way, with no pointer: F6, Tab, and the
   intake's peak has the keys. The handles come before the small stage's buttons in Tab's order.
3. **The frame's card covered the stage under a drag** (seen in the application at 1100 x 700, over the other lobe and half of the handle's words). **Ruled and mended**: the frame asks the workspace (`onHandle`, IE-1's), and
   a press on a handle opens no card and closes one that is open; the part is still selected. `valves.edit.card`, and seen gone in the same picture of the application. A press on the lobe itself still opens it.
4. **Two faults of my own, mended**: the part under the pointer was not lit on the first move (a case caught it); the words over a drag said the overlap at the seat (72 degrees) where the editor's
   head says it as it runs (112; seen in the picture).
5. **Shift+Tab leaves the stage in the frame** (measured: from BENCH it goes to the frame's own bars and not back to the handles). `Board::key` asks its own items first for Shift+Tab and the inner panel first for Tab (`Board.cpp`, read). The stage answers rightly when it is
   asked. IE-1's to weigh; older than the pilot.

Outside my paths: IE-2's own line in `ui/CMakeLists.txt`, and `--pilot`'s help text (`app/Options.cpp:364`, the lead's word), which will name VALVES beside GARAGE. No
test holds that text (searched).
