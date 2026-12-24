# The cam that never lets its engine start, and every other shipped part tried (V, 24 Dec 2026)

Asked by the lead (05:43), found by H2 (`h2.md`, section 14). **Ruled by the lead (06:11): the file goes, the texts are mended, the amber line is wanted.**
The patch is section 6, the rule for the line section 7 (for IE-C), the default values section 8. Sections 1 to 5 are the study as first written.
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

## 6. The patch: `patches/v-compression-brake-out.patch`

sha256 `2353d772c2f51a035b1b6edf46479748dc908e30cc4d167c1c5b300630ec8577`, one commit (bc6d13d1) on 1dcba232. **It replaces ca6ab562**: the manual's line on cylinder deactivation, mended on the branch since, stands next to a line of this patch, and the first
file no longer applied. The change itself is the same. Not pushed as code: the lead put it in the window "the tables' faults", before P's bake.

**It will fail one test until the window's bake is made.** Shipped calibrations are keyed by the simulator's source text, so one changed sentence of help in `valve.fm` makes every shipped table read
stale, and `host.sim.bakes` fails (5 of its 17 cases). With the old sentence put back, all else in the patch kept, it passes. The sound does not change: the 31 builds of `archetypes/` and the 9 left in
`cams/` hash the same with either sentence.

What moves:

| | |
|---|---|
| `content/builds/cams/compression-brake.json` | removed |
| `docs/manual/builds.md` | its row, by `generate.py`'s own `manual()`, which gives the committed page exactly before the removal |
| `ValvetrainLabTest.cpp`, "the cam presets" | at least 9 files, was 10. Found by the tier |
| Help of *Second exhaust event*: `valve.fm`, `help.tsv`, both `parameters.md` | says what it does near the firing top, and points to TUNE's *Engine brake* |
| `valves.md`, `valvetrain.md`, `models/README.md` | no longer say that the brake has no switch. The last two were not in my proposal: they said the same |

- **No other shipped file refers to it.** `git grep -n compression-brake -- . ':!docs/handoffs'` finds nothing in the patch's tree; before it, only the row in
  `builds.md`. On today's tip the lead's queue mentions it too, as history.
- The `[.simhash]` census walks the folder: one build fewer, no number to edit. P's `bake-maps.json` does not hold the file, so P's tooling is untouched.
- **The whole default tier on the file as filed: 1052 of 1053** (commit bc6d13d1, preset `dev`, Linux, read 08:15 UTC). The one red is `host.sim.bakes`, five cases at `EngineTest.cpp:1422`, by design until the bake. No
  compiler warning; lint is clean.
- *My first run counted 787 of 789, and that was my fault.* The preset was the right one, but the tree had not been configured again since the branch moved, so ctest's list was old and some 260 cases were never listed. Lint
  had warned of it.

The two manual errors I had left alone are mended on the branch (1dcba232, documents only): `valves.md` names the two builds, and the manual's `controls.md` lists J, and Z and X, which it lacked too.

## 7. The amber line: where it begins (for IE-C)

**The rule, on the event alone.** With `end = auxOpen + auxDur`, in degrees of the cycle, whatever the lift:

| | Test | What the engine does |
|---|---|---|
| **CANNOT START** | `end >= 720` or `auxOpen <= 0`: open at the firing top itself | never started in 521 of 525 runs |
| **MAY NOT START** | else `end > 660` or `auxOpen < 60`: open within 60 degrees of the top, before it or after it | 300 of 2667 never started, 62 more died |
| **MAY NOT START** | else `auxOpen <= 460` and `end >= 460`: open late in the intake stroke | 101 of 1034 never started, 336 more died after starting |
| silent | none of these | **none of 3266 failed to start**; 56 started and died later |

Speak only while `auxOn` is 1 and the Lab valvetrain is the one running (`valve.model` 1); with the reference valvetrain the event does nothing. The exhaust phaser does not move this event (READ: `lab.fm`, `shiftOf`),
so no phase enters.

**If one line only is wanted,** the first two rows as one, "MAY NOT START". They catch every dead start whose cause is lost compression. My advice is to have both words: the field's own defaults (680 to 740) are
in the first row, and there "may not" would be too mild.

**The edge after the top was 40 until 24 Dec; it is 60 now, on VER-G's finding** (`ver-g.md`: `v12-65` never started with short events opening 40 to 50 degrees after the top, where my rule was silent). The first sets had only events of 60 and 200 degrees there on the 126 builds, and
short ones on the seven. 2903 further runs, short events (20 to 60 degrees) on all 126 builds, and in steps of 2 on the five that failed:

| Opens after the top | Runs | Never started | Started, then died |
|---|---:|---:|---:|
| 40 to 59 | 2092 | 26 | 57 |
| 60 to 80 | 1033 | 0 | 0 |

- **It is not the V12 alone.** `straight-six-twin-turbo-30`, `supercharged-v8-62`, `v16-45` and `w16` fail to start there too; the other 121 did not. The latest opening that stopped a start was 48 degrees here and 50 in VER-G's runs; the V12 still dies at 56; from 58 on nothing failed.
- **60 and not 55:** 55 would cover the starts; 60 covers the deaths as well, leaves a margin, and is the same number on both sides of the top. The price: it speaks on some 2000 runs between 40 and 59 that were fine, hence "may".
- **The edge before the top holds for short events:** 252 of 252 closing at 60 before it ran.
- Why these five I did not trace. A neighbour's firing 60 degrees away does not explain it: the V8 and the six fire further apart.

**How the rest was measured.** 4589 runs with the event On: seven engines on a full grid (the V8, a four, a six, a turbo four, a single, a 600 bike, the V8 truck diesel), then wider sets, and four events tried on all 126 whole builds outside
`combo/`. Lifts 0.5 to 10 mm, lengths 20 to 200 degrees. Warm, no pedal, the key held 4 s, 9 s in all; "died" is under 60 rpm in the last 3 s. Probe: `probes/v-cams-rule.cpp.txt`.

- **Lift hardly matters.** 0.5 mm is enough. The four that ran with the event open at the top are all the V8 truck diesel at that least lift.
- **Compression ratio moves the edge a little.** Events that close 20 to 30 degrees before the top are the earliest that kill the V8, the four, the six, the turbo four and the truck; on the single and the 600 it is 50 to 55. The window is
  set by those two, so on a mild engine it speaks somewhat early.
- **The third row is another fault, and the 126 builds found it.** My first rule was the window at the top alone, and it had no miss on the seven engines. A 200-degree event that closes 60 before the top then stopped 15 builds, 13 of them
  outside the seven and nearly all bikes, because it is open while the piston draws in: the cylinder breathes exhaust. Which engines suffer is a matter of the engine: the truck diesel never did. A real engine may use such an event on purpose, small and
  short, so the word there must be "may".
- **The 56 that started and died in the silent region: it is the event, not those engines' own idle.** They are 14 builds: the default V8 (15 runs), `bike-v4-bigbang` and `bike-twin-180` (6 each), `straight-six-32-high-rev` (6), `bike-supersport-600` (5), `bike-superbike` (4), `v12-65`, `bike-small-single` and `large-diesel` (3 each), and one each of `bike-naked-twin`, `bike-triple`, `bike-single`, `bike-twin-270` and `bike-vtwin-90`. With the event off all of them hold their idle
  for 60 s, and none is one of H2's four cams or the rotary. With it on, all 56 stood within 10 s when run again. 37 of them open between 470 and 500 degrees, just past the third row.
  **So silence means "it will start", not "it will idle":** the line must not say that all is well. If IE-C wants fewer such misses, `auxOpen <= 480` in the third row leaves 22 in place of 56, and speaks on 213 more runs that were fine. I would keep 460.
- **Not covered:** a cold start; a pedal held (it did not help this file, section 1); engines that die for other reasons. What the event does on two-strokes and rotaries I did not look at.

## 8. Should the default values move to where the event does no harm? No

**The driver's brake uses the same three fields,** and any diesel that does not set them runs on the defaults. Retarding power at 2000 rpm, pedal up, switch High, a lobe of 60 degrees and 2 mm:

| Opens at | truck-15l-six | diesel-v8-truck | pickup-diesel-67 (sets none: on the defaults) |
|---|---:|---:|---:|
| brake off | 46 kW | 46 kW | 60 kW |
| 580 | 46 | 44 | 65 |
| 600 | 46 | 47 | 64 |
| 630 | 61 | 64 | 65 |
| **680, the default** | **220** | **256** | **94** |
| 695 | 246 | 297 | 97 |
| the build's own lobe | 268 | 311 | 94 |

- **From 580 to 600 the engine would start, and the brake would do almost nothing.** It would only move the fault: a person who fits *Engine brake* to a diesel would get a switch without a brake.
- **What else it would change:** no shipped build has `auxOn` 1 once this file is gone, and every shipped whole build with the brake fitted sets its own lobe (READ, by a script over all files), so no shipped sound should
  move. The tune part `parts/tunes/tractor-15-inline-six` fits the brake and carries no lobe, so on another diesel it does lean on the defaults. Every bake's key would move. A person's saved build that is silent on the fields would change.
- **So: leave the defaults, and let the line speak.**

## Not done

A start in the window with a hand on the key; `main`'s simulator (the file is the same there); any listening. The patch has not been on a window's bake.
