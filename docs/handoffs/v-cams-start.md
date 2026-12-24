# The cam that never lets its engine start, and every other shipped part tried (V, 24 Dec 2026)

Asked by the lead (05:43), found by H2 (`h2.md`, section 14). **No patch: a proposal to be ruled.** The valves' stage is IE-C's; nothing here changes it.
MEASURED unless marked READ or JUDGEMENT.

## In short

- **Confirmed, by a run each way.** `content/builds/cams/compression-brake.json` never starts. The same file with `auxOn` 0 starts in half a second and idles at 700 rpm.
- **The simulator is right, the content is wrong.** It is a compression brake that acts on every cycle.
- **The switch its note waits for exists**, for diesels, since D2: TUNE's *Engine brake* and its switch, and the J key. Three shipped trucks have it fitted, ready to use.
- **No other shipped build or part fails to start.** One more dies after it has run: the four-rotor, which H2 has.
- **I propose:** take the file out of what is shipped, correct three texts, and give VALVES one amber line. The line matters most: a person can make the same dead engine with one
  click, without this file.

## How it was measured

`probes/v-cams-start.cpp.txt`, on the branch's `sim` 108c8099 (the fourth simulator window's), `content` 58040c4a. Each file loaded over the defaults, as the application loads a whole build (READ:
`Build::load`; a field the file lacks takes its default). Warm, as the application starts (`Warm.h`), on the bench, no pedal. The key is held until the engine has been over 500 rpm for 0.3 s, or for
10 s. The idle is the last third of the run: 60 s for the cams, 20 s for the rest. One run each.

**`ecu.state` says nothing here:** it reads 0 on the healthy default V8 as well, whose ECU model does not fill it. H2's 0 is no sign of a fault; its 0 rpm is.

## 1. The cause

| The file | Result |
|---|---|
| as shipped, warm | never; the starter turns it at 186 rpm at most; 0 rpm once the key is let go |
| as shipped, pedal at 0.3 and at 1 while cranking | never |
| as shipped, cold | never |
| **`auxOn` 0** | **runs after 0.5 s, 700 rpm (642 to 756)**; cold 786 |
| started with `auxOn` 0, the event switched on at 15 s | stands within half a second |
| the least lift there is, 0.5 mm | never |
| the event moved: opens at 640, 650, 690 or 0 degrees | never |
| opens at 580 to 630, or at 30 | idles at 700 |
| opens at 360 or 560 | runs, then dies |
| opens at 450 | hunts, 298 to 1182 rpm |
| put on `first.json`, and on the V8 truck diesel | never |
| **the default build, only *Second exhaust event* turned On** (its own defaults: 680 degrees, 60 long, 2 mm), with the Lab valvetrain | **never** |

So it is where the event lies and not how large it is: open near the firing top, it lets the compression out.

## 2. What a person sees

- **The file is a whole build, not a part** (READ): it has no `"part"`, so GARAGE offers *LOAD THIS BUILD*. It does not put a cam into your engine: **it replaces engine, car and tune by the
  defaults**, a 5.8 L V8. The same holds for all ten files in `content/builds/cams`. (I found no button "USE THIS CAM".)
- **In the application** (seen, headless): the starter turns at 111 rpm for good. DYNO gives a peak power of **-22 kW** and an empty plot. VALVES draws the small lobe at the firing top and
  says what it is, and nothing amber says that the engine cannot run.
- **The one place that says so** is the help of *Second exhaust event*: "an engine with a compression brake on does not start".

## 3. The brake that works

- *Engine brake*: *Compression release*, *Engine brake switch* Low, Medium, High (TUNE), or J (`docs/controls.md`). It opens this same lobe (`auxOpen`, `auxDur`, `auxLift`), only with the
  pedal up and the clutch in, above its least speed, with `auxOn` left Off (READ: `sim/combustion/heavy.fm`).
- **It brakes and lets the engine start.** `diesel-v8-truck.json` with the switch at High starts and idles at 750. The diesel suite's own case, run again: 66 kW of retarding at 2000 rpm without it, 276 kW at High.
- **Only on a diesel.** On this file's gasoline V8 the same two settings change nothing (the idle is the same to the digit).
- Fitted already, switch Off: `diesel-v8-truck`, `truck-15l-six`, `truck-15l-six-bobtail`.

## 4. The proposal

1. **Take `cams/compression-brake.json` out of the shipped builds.** With the event Off it is the default V8 under another name; tied to the brake it would have to be a diesel, and the three trucks are
   that. No test, script or screen names the file (searched); `docs/manual/builds.md` lists it.
2. **Correct three texts.** `docs/manual/workspaces/valves.md:68` says "The compression brake has no switch": it has, on a diesel, and the line should say where. The help of *Second exhaust event* should
   point there too. `docs/manual/builds.md` loses its row.
3. **One amber line in VALVES** when the event is On and the simulator's Lab valvetrain runs it near the firing top: "THE SECOND EXHAUST EVENT LETS THE COMPRESSION OUT: THE ENGINE CANNOT START". Measured
   on this V8 only: dead from 640 degrees on, alive at 630 and at 30. Where the line begins on other engines needs a few runs first. It is IE-C's file.

**If you would rather keep the file:** give it `"auxOn": 0` and a note saying what it shows and that On stops the engine. It is honest, but a person who loads it finds nothing to hear.

## 5. Every other shipped build and part, started

266 files outside `combo/`, which GARAGE does not show: the ten cams, the 29 of `parts/cams`, and 227 others.

| | Files |
|---|---|
| **Never start** | **1:** this one |
| **Run, then stand at 0 rpm** | **1:** `engines/rotary-4.json` (H2's, known) |
| Start and are still running at the end | 264 |

In `combo/` (40 fixtures, the fuzzer's findings among them) four never start: `x026-seed298-leak-back`, `x026-single-big-blower`, `x036-random103`, `x039-single-blower-blowoff`. No person opens them.

**The cams' idles**, asked 700 rpm:

| Cam | Last 20 s: mean, range | sd |
|---|---|---|
| continuous-lift | 1380, 679 to 2029 | 377 |
| hot-street | 918, 299 to 1603 | 323 |
| race | 1253, 829 to 1699 | 236 |
| early-intake-closing | 699, 492 to 928 | 138 |
| **`parts/cams/big-block-74-pushrod-v8`**, on the default V8 | 732, 481 to 940 | **137** |
| two-stage | 700, 641 to 757 | 29 |
| cylinder-deactivation | 700, 646 to 755 | 18 |
| stock-v8 | 700, 666 to 733 | 14 |
| late-intake-closing | 700, 678 to 725 | 9 |
| dohc-vvt | 700, 681 to 721 | 7 |

- The first four are H2's already. **The big block's is new to H2's list of cams:** a cam of the parts folder, on an engine it was not made for. The archetype it comes from idles steadily (650 rpm, 637 to 662).
- The other 28 of `parts/cams` hold 700 or 701. Three swing more than the rest, all diesels' cams on this gasoline V8: `diesel-20-common-rail` (sd 78), `pickup-diesel-67-inline-six` (76), `tractor-15-inline-six` (37).
- Hot street swings wider here than in H2's run (299 to 1603 against 678 to 1012). The runs differ in length and drive; I did not trace it.
- Of the 227 others I looked only for engines that stand still; the hunting ones there are the rotaries, two-strokes, twins and singles of H2's page.

## Not done

A start in the window with a hand on the key; `main`'s simulator (the file is the same there); where the amber line begins on other engines; any listening.
