# A build opened over a running engine: the duck (HEAT's card, the lead's of 31 Dec 11:52; behind `makeLive`'s file)

## 1. The call, and what it promises (fixed 31 Dec, 11:53 UTC, so that its callers can be written; the code is not)

```cpp
// tee/SimHost.h
void openingBuild() noexcept;   // before a whole build's fields are written; any one thread
```

- **When:** just BEFORE the fields of a build that becomes the engine are written: a file opened whole, a pick on ENGINE's page that makes another engine. Not for a dial, a part, an undo, a slider.
- **What is heard:** the old engine goes down over 20 ms, silence for 0.4 s (0.7 proposed: section 5), up over 0.3 s in a raised cosine. The build's fields wait until it is silent. IE-3's figures; they move here if measure says so, and no caller's line then changes.
- **Only while the engine runs.** On a stopped or cranking engine it does nothing: a launch, and an opening over a stopped engine, stay the same to the bit.
- **A second call while ducked** starts the 0.4 s again from where the level stands; it never jumps up. A person picking fast through a list hears silence, then the last pick.
- **Never armed by itself:** the host cannot tell an opened build from a dial by the commands. Without the call, a build's fields are heard as today.
- **It is a gain on the output alone:** the engine, its clock, its telemetry and the scope go on beneath it, to the bit. The meters see what is heard.
- It moves nothing in `sim/`, no table's key, no golden (no test makes the call).

## 2. Whose lines, by reading

| who opens | where | whose |
|---|---|---|
| the library's LOAD, Ctrl+O, a file dropped, the script's `open` | `BuildFile::open`, `shell/files/BuildFiles.cpp:366`, for `BuildPart::Whole` before `build_.loadFile` | the application's (IE-C to name the session) |
| NEW | `BuildFile::makeNew`, `:358` | the same |
| ENGINE's layout picks, FROM THE LAYOUT LIST and MY OWN ENGINE | the layout page's own | IE-3 |

*Not traced: how those reach the `SimHost` (through `SimAdapter`); A to B and back between two open documents (`Build`'s documents), which makes an engine live too: the application's to say.*

## 3. The bound (the lead's)

The opening's largest step in level is to be no more than the same engine's own largest step from one second to the next, left alone for 30 s. Measured in the case, build by build; each one over it named with what it is.

## 4. The roads traced (31 Dec, 11:54 UTC): ONE PLACE FOR ALL BUT ENGINE's PICKS: `Build`

**There are not two open documents.** There is one, and Undo or Redo across a load brings the other back (`Build::undo`, `redo`: a step that carries a "paper", the document's name and number). That is the road back and forth, and it is ducked (the lead, 11:54).

**Every whole build comes in through `host/src/Build.cpp`,** whoever opens it: `load(..., Whole)`, which `BuildFile::open`, a drop, the script and `--preset` all call; `reset(Whole)`, NEW; and `undo()`/`redo()`. Both of the first take a new document number (`nextDocument()`). `Build` holds the host its fields go to. So instead of a line in each caller:

- in `load` and `reset`, where the whole document becomes another and before the first field is sent: `if (host_ != nullptr) host_->openingBuild();`
- in `undo` and `redo`, before the step is played, when it carries a paper.

Then no caller can forget it, a scratch build (no host) never makes it, a part or a dial never does, and FP's and the application's files need no line for this. **ENGINE's picks are the one road left** (they write fields within the same document): IE-3's line.

`Build` is C's: asked of the lead. The table of section 2 is then only who CALLS `Build`.

## 5. Written, in proof, and measured (31 Dec, 12:39 UTC)

In `Build` as ruled (`nextDocument`, `undo`, `redo`) and `SimHost::process`; `tests/host/OpenDuckTest.cpp`: every road ducked, no edit and no part ever, the engine beneath to the bit, nothing changed on an engine that stands or cranks: green.

**56 builds opened over `first` idling:** the sharpest corner of the 2 s after, over 1 sample (a tick) and 1 ms (a thump), in times of the louder idle's own second. One opening each.

| | tick: middle; 90 %; most | thump: middle; 90 %; most | over 1.5: tick; thump |
|---|---|---|---|
| today | 5.8; ; 474 | 3.9; ; 30 | |
| silent 0.4 s | 1.08; 2.27; 7.5 | 1.23; 2.33; 4.3 | 14; 15 |
| **silent 0.7 s** | **0.95; 1.32; 7.5** | **1.04; 1.69; 3.9** | **5; 8** |

- **First tried, the new build came while the old one was still falling:** a tick in the first 10 ms. The fields wait now.
- **By the lead's bound** (no more than the engine's own largest step from one second to the next, 1.05 to 1.45 for most): at 0.7 s 9 ticks and 24 thumps of 56 are over it, most by a tenth or two. **NOT MET as worded, and no duck will meet it:** what is left is the new engine running up and coming down to its idle (700 rpm taken over, 1000 to 1600 a second later), which goes on for 1 to 4 s. Not ducked, the corners over 1.5 are done within 0.55 s on three builds in four, 1.0 s on nine in ten.
- **The seven that stand out at 0.7 s, and what they are:** `default`, `engines/w16`, `v16-45`, `v4-90`: the run up. The V12 (down to 435 rpm), the big block (256), the supercharged V8 (302): they all but die, and catch, 1 to 2.5 s after the opening. **Both are H2's card (`h2-opened-live`), not a noise to hide.**
- A single and two twins (`engines/ref-00`, `-01`, `-02`) die outright: H2's too.

**Proposed:** 0.7 s, read again over H2's file, then settled. The bound then: over it only what the case names.

## 6. Ruled by the lead (12:39 UTC, 31 Dec; written 31 Dec, 12:40 UTC)

1. The 56 read again over H2's `h2-opened-live`; then the SHORTEST silence that does it, 0.4 s if it will.
2. Over the engine's own largest step: only builds the case names, each with its figure and reason. Still a third of them: back to the lead.
3. The switch's own tick and thump, in the first 100 ms after the duck lets go, measured apart: no named exceptions there. **Not yet measured.**

## 7. Over H2's draft, and the other roads (31 Dec, 14:10 UTC)

**The 56 again, over H2's draft (`wip-h2-opened-live-NOT-FILED` on `h2-starter-back-v2`), one opening each.** None stops, the single and the twins included. The silence and the rise laid over one recording, so the lengths are compared on the same sound:

| silent | the switch: the fall and 100 ms after the silence, most of 56: tick; thump | the 2 s: tick middle; 90 % | thump middle; 90 % | over the engine's own step; by more than a quarter |
|---|---|---|---|---|
| 0.3 s | 1.03; 0.59 | 1.33; 2.76 | 1.24; 2.94 | 41; 26 |
| **0.4 s** | **0.71; 1.12** | **1.13; 2.58** | **1.17; 2.37** | **35; 19** |
| 0.5 s | 0.44; 0.56 | 1.07; 2.33 | 1.08; 2.03 | 32; 15 |
| 0.7 s | 0.44; 0.47 | 0.99; 1.76 | 1.04; 1.72 | 25; 11 |

- **The switch's own is gone at 0.4 s on 54 of 56;** the V16 and the W16 stand at 1.12 and 1.11 of an idle against their own step of 1.10 and 1.08.
- **What is left is the new engine's run up, and the list is a third of the builds (19): the lead's own mark for "the bound is wrong or the engine is".** The yardstick tried: the same 56 started by the key, the 2 s from their catch: tick 12.9, thump 6.4 in the middle. **No opening of the 56, at any of the four lengths, is louder than both its engine's own step and its own start by the key.**
- **Proposed: 0.4 s; the switch's 100 ms within 1.25 of an idle, no names; the 2 s after no louder than the engine's own start by the key, no names.**
- **Left for H2:** three big engines still all but die over `first`: the big block 281 rpm, the supercharged V8 312, the V12 321 at the least.

**The other roads C names, 56 builds, 2 s, not ducked (tick; thump, in the middle; over 1.5 of 56):**

| road | tick | thump | over 1.5 | ruled by the measure |
|---|---|---|---|---|
| nothing done | 0.98 | 0.99 | 1; 0 | |
| `rebind`, the same values | 0.99 | 0.99 | 1; 0 | **not ducked** |
| `attach`, another build, the host playing | 5.8 | 3.9 | 50; 51 | **ducked** (no caller does it today) |
| an ENGINE part | 5.0 | 3.8 | 52; 50 | **ducked**, its undo and redo too: 1.09; 1.05 at 0.4 s |
| a TUNE part | 1.3 | 1.3 | 27; 26 | **not ducked**: below |
| a CAR part | 0.85 | 0.77 | 26; 26 | **not ducked**: below |
| **a quality change, to Economy; back** | **6.5; 9.9** | **6.3; 14.8** | 50 to 53 | **ducked, 0.7 s:** 0.81 and 1.33; 1.05 and 0.95. At 0.4 s it does not do: 41 of 56 over 1.5 on the way back |

- **A quality change thumps harder than an opening:** its engine is a stopped one that is cranked and catches, 0.2 to 0.5 s after the swap. It is no comparison by ear today either way. The better cure is one that keeps it turning; not written.
- **A tune or a car thumps only where it flips the section's MODEL SWITCH** (25 of the 26, cars and tunes alike, are the reference engines' one value: 13.8 and 2.6; 8.3 and 2.1). The same flip by hand, one field, does the same: `ecu.model` 13.2 and 2.9, `boost.model` 9.0 and 2.7, `sound.model` 6.5 and 2.8, `car.model` 8.3 and 2.1. The simulator makes the engine again under its own fade and comes back too soon. A fault of its own, in `sim`; a duck on two parts would hide it on two roads of many.
- **FOUND: `car.truckAir` switched on over a running engine is a blast at full level from its first sample:** peak 0.66 where the idle is 0.03, thump 189 idles, by that one field, or by the tractor's car. D2's.
- **Two or three engine parts put on `first`'s tune run badly or down to nothing after it** (the kart pops, the V12 and the flat-plane 4.5 die away within a second): an engine without its tune, not the switch.

In the proof: the silence, the roads above, the engine's undo by a mark on its step. `[open]` green (80), `[build]` and `[simhost]` green (73 cases) before the last length was set. Not filed: the lead's word on the bound first.

## 8. The bound ruled (14:11 UTC), its cases, its breaks; H2's newer draft (31 Dec, 14:41 UTC)

**Ruled:** 0.4 s at an opening, 0.7 s at a quality change; the switch and 100 ms after its silence within 1.25 of an idle; the 2 s no louder than the engine's own start by the key, tick and thump each; no names. VER-G listens before it lands: the V16's opening, a quality change both ways.

**The 56 over H2's newer draft (8ea89912, on e2e3983a, b2b005b6 and `h2-starter-back-v2`), one opening each:** at 0.4 s the switch 0.54 (tick) and 0.37 (thump) at the most; the 2 s 1.03 and 1.09 in the middle, 1.44 and 1.36 at 90 %; **5 of 56 over their own step by a quarter, 19 before;** the lowest crank of the big three 614 rpm, 281 before.
- **One is over the second bound: the kart, tick 1.35 of an idle where its own start is 1.22** (a two-stroke that catches as softly as it idles). To settle on H2's filed file: the bound wants a floor there, 1.5 of an idle is what I would ask.

**The cases** (`OpenDuckTest.cpp`): four builds by day (55 s with a fifth), every engine and archetype in the nightly; each must run on as well; the count over their own step by a quarter printed. On a `sim` without H2's file the single stops and the case is red: **the duck goes over H2's file.**

**The breaks, on H2's draft, checks red of 16:** the duck out 8; the silence 0.1 s 3; a thump put in 50 ms into the rise 3 for the switch and 1 for the 2 s; the 1.3 s after the rise six times louder 5.

## 9. Any model switch flipped over an idling engine thumps (ruled at 14:41 UTC: ducked by the host; section 10)

The eleven, flipped by hand and flipped back on 16 builds (`first`, `default`, twelve archetypes, the single, the kart), warm, at idle; the 2 s after, in times of the louder idle's own second. One reading each; nothing flipped: 0.97 and 1.02, 1.4 at the most.

| switch | on: tick; thump (middle) | off: tick; thump | builds over 1.5 by a thump, on; off, of 16 | the worst thump |
|---|---|---|---|---|
| `valve.model` | 4.8; 1.5 | 10.1; 3.7 | 8; 14 | `default` 12.5 |
| `intake.model` | 6.9; 2.5 | 6.8; 3.2 | 13; 13 | roadster 11.8 |
| `boost.model` | 5.9; 2.3 | 6.5; 3.2 | 12; 13 | roadster 11.1 |
| `exhaust.model` | 6.5; 2.7 | 6.6; 2.8 | 13; 13 | roadster 9.9 |
| `fuel.model` | 5.4; 3.0 | 7.1; 2.8 | 14; 13 | roadster 7.9 |
| `ecu.model` | 3.4; 2.2 | 6.1; 2.9 | 11; 12 | `default` 10.1 |
| `car.model` | 6.5; 2.7 | 6.6; 2.8 | 13; 13 | roadster 9.9 |
| `voices.model` | 6.5; 2.7 | 6.6; 2.8 | 13; 13 | roadster 9.9 |
| `engine.wallHeat` | 6.8; 3.4 | 6.6; 2.4 | 14; 13 | `default` 10.8 |
| `sound.model` | 3.4; 1.2 | 6.4; 2.8 | 5; 12 | roadster 10.0 |
| `engine.cycle` | 15.1; 6.8 | 0.3; 0.5 | 15; 4 | the single 11.5 |

- **It is the engine made again, not the model:** `car`, `voices` and `exhaust` give the same figures to the second digit, and the first two change nothing of an engine at a stand. The thump is 0.11 to 0.15 s after the flip: the first firings into pipes that were emptied, as the sound comes back over its 80 ms (`engine.fm`, `renderAt`, `cutUp`).
- **Not on:** the common-rail diesel, the single and the kart (1.0 to 1.2).
- **It is every remake:** a quality change, an opening and a layout picked are the same thing, larger. The host's duck covers those; a flip by hand, a tune part and a car part are not covered.
- None stops. The single falls under 200 rpm on `ecu.model` off and on `engine.cycle`.
- X's flip rows (`combo.switch N flipped on and off`) play the same remake while it pulls.

## 10. A switch flipped is ducked, 0.7 s (31 Dec, 15:17 UTC)

By the lead's word: by hand, by a TUNE or a CAR part that flips one, and by undo and redo. **The engine is NOT cranked again at a flip:** it turns on, and is made again under it.

The same 16 builds, eleven switches, both ways, over H2's newer draft, the 2 s after, in times of the louder idle's own second:

| | tick: middle; 90 %; most | thump: middle; 90 %; most | over 1.5, of 330: tick; thump |
|---|---|---|---|
| 0.4 s | 1.11; 1.95; 7.5 | 1.06; 1.72; 12.3 | 70; 52 |
| **0.7 s** | **0.95; 1.16; 2.6** | **1.02; 1.27; 7.9** | **8; 9** |

- **So 0.7 s.** Left over 1.5: `ecu.model` to the reference's on five builds (its idle hunts: 1.8 to 2.9, up to 2 s on), `engine.cycle` on the single (made a two-stroke, 7.9), the rotary and the big block once each. The engine's own running, not the switch.
- **What a person hears:** the engine goes away for 0.7 s and fades back in 0.3 s, at each flip. A comparison by ear of two models has that gap in it.
- An opening that flips switches on its way stays an opening: 0.4 s.
- **The cases:** every road of the page with its own length; the eleven switches read out of `sim/engine.fm`, so a twelfth added there is red until `Build::makesAgain` has it; the V8 with `valve.model` flipped both ways under 1.5 of an idle (1.18). **Breaks:** the switches out of it, 17 checks red (thump 3.96); a quality change out of it, 1 red.

## 11. MUST the engine be made again at a flip? NO, for ten of the eleven (31 Dec, 17:02 UTC; a page, no file)

The lead's question of 16:13. **What a flip throws away today:** `holdModel` asks for `configure()`, the same call another layout gets. The crank's angle and speed, the heat, the plenum's pressure and the turbo go on; **every cylinder's gas is set back to the plenum's or the outside's pressure at the coolant's temperature, and every pipe and runner is emptied (`exh.clear()`, `intk.clear()`)**. The thump is the first firings into still pipes.

**What it has to throw away, by switch** (read, then tried):

| switch | needs | kept, by the trial |
|---|---|---|
| `voices`, `car` | nothing | all |
| `fuel`, `ecu` | nothing: read each cycle | all |
| `engine.wallHeat` | the walls' own set-up | all gas |
| `valve` | the lab's tables, the events | all gas |
| `intake` | the throttle, plenum and air box sized again | the runners' waves, the plenum's pressure |
| `exhaust`, `boost` | the pipes built by the other builder: emptied | the cylinders, the runners |
| `sound` | the listener from rest: its tail cut | the whole engine |
| `engine.cycle` | another engine | nothing: still `configure()` |

**Tried in scratch** (59 lines in `sim/engine.fm` alone: at the fade's quiet `applyModels()` and what the table names, for `configure()`; 12 ms back up, 80 where pipes or valves change; the output's own gain at `sound`). **No duck at all.** The 16 builds, idling, both ways, the 2 s after in times of the idle's own second:

| | tick, middle; 90 %: today | without the remake | thump, middle; 90 %: today | without | over 1.5 by a thump, of 32 |
|---|---|---|---|---|---|
| nothing flipped | 0.97; 1.11 | | 1.02; 1.13 | | 0 |
| `car` | 6.6; 11.2 | **0.97; 1.11** | 2.8; 7.0 | **1.02; 1.15** | 26, 0 |
| `voices` | 6.6; 11.2 | **0.97; 1.11** | 2.8; 7.0 | **1.02; 1.15** | 26, 0 |
| `exhaust` | 6.6; 11.2 | **0.98; 1.25** | 2.8; 6.4 | **1.02; 1.11** | 26, 0 |
| `boost` | 5.9; 11.6 | **1.00; 1.15** | 2.9; 7.4 | **1.00; 1.20** | 25, 1 |
| `intake` | 6.9; 10.1 | **1.01; 1.16** | 2.8; 6.0 | **1.05; 1.19** | 26, 1 |
| `sound` | 4.7; 10.4 | **0.91; 1.05** | 1.9; 4.1 | **0.97; 1.31** | 17, 0 |
| `fuel` | 6.5; 10.2 | **0.98; 1.16** | 2.8; 6.0 | **1.06; 1.46** | 27, 3 |
| `engine.wallHeat` | 6.7; 11.2 | **0.98; 1.18** | 2.8; 6.6 | **1.08; 1.52** | 27, 4 |
| `valve` | 5.7; 18.3 | 1.21; 2.65 | 2.7; 6.1 | 1.02; 2.41 | 22, 8 |
| `ecu` | 4.0; 9.6 | 1.18; 3.21 | 2.6; 6.1 | 1.13; 2.49 | 23, 11 |
| `engine.cycle` | 5.4; 18.3 | the same | 4.1; 7.5 | the same | 19, 19 |

- **Eight are as quiet as no flip, or near it.** What `valve` and `ecu` keep is the engine answering another cam or another tune: its idle moves (the big block falls to 301 rpm and comes back). That is the comparison, not a fault of the switch.
- **It ends as the same engine.** Flipped at half the redline under full load on the dyno, eight builds, ten switches, 4 s later, against today's remake: torque within 0.46 %, level within 0.22 dB, the top band within 0.28 dB (rotary and diesel; most far less).
- **Under that load** the flip itself: the most of 80 a thump of 1.8 (`exhaust`, the diesel), 1.3 for the rest.

**What a person would hear:** a dip of some 20 ms (90 ms at `exhaust`, `boost`, `valve`) for the second of nothing, and the same engine on both sides of it.

**What it would take.** One function in `sim/engine.fm` (the integrator's) and its two fields; half of the intake's part belongs in `intake/intake.fm` and the listener's gain in `listen/listen.fm` (their owners'). Some 80 lines and a case for each switch. In the host, `Build::makesAgain` shrinks from eleven to `engine.cycle`. No golden plays a flip that I know of; X's flip rows do, and should fall.

**Not tried:** driven in gear; two switches in one step (a tune and its car); a flip back within the fade; the sum with `h2-opened-live`; the eleven by ear. One reading each. The scratch simulator left out nothing I know of, but the `wallHeat` and `boost` set-ups were found by trying, not by reading every package.

## 12. A pick on ENGINE's page, and a drag of an angle (31 Dec, 18:27 UTC; the page the lead asked for at 18:03, before the code)

**(i) What a drag sounds like today.** Not a thump a step. `layoutDue` makes the engine again when the fields have stood 0.15 s, or 0.5 s after they first moved: **three remakes in a drag of 2 s and one after it, each a thump.** 60 steps a second, an idling engine, custom; the sharpest corner by tenths of a second, in times of the idle's own second:

| dragged | tick, at the four remakes | thump, at the four |
|---|---|---|
| cross-plane V8, a bank's angle by 15 degrees | 4.6; 2.3; 4.6; 4.5 | 9.5; 4.7; 8.9; 4.6 |
| the same, a pin by 40 | 7.1; 4.8; 5.6; 6.3 | 8.4; 7.1; 6.4; 4.7 |
| V6 90, a pin by 30 | 4.8; 3.0; 3.8; 4.7 | 3.4; 2.6; 2.5; 3.7 |
| V6 60 (`v6-35-na`), a bank by 20 | 5.4; 4.6; 4.3; 2.7 | 4.5; 3.5; 3.5; 2.5 |
| V12, a bank by 15 | 7.4; 6.1; 7.6; 6.3 | 4.1; 3.1; 2.6; 2.5 |
| V-twin 90, a bank by 30; a pin by 60 | 1.6; 1.6 at the most | 2.9; 1.1 at the most |

Between them the engine is heard, half a second behind the hand. `default` and `v8` are not custom: their pins and angles do nothing until custom is on.

**(iii) Without making another engine: WITHIN REACH, tried in scratch.** Only the firing angles move with a pin or a bank's angle. So `lay.fire[c]` glides to where the geometry puts it (at most 360 degrees a second, against 4200 of an idling crank), the masses and the balance follow as they do for a stroke today (`massesInPlace`), and nothing else is touched: 44 lines, `sim/engine.fm` alone. The same seven drags:
- **V6 90, V6 60, V12 and the V8's pin: nothing over 1.1 of an idle, tick or thump, anywhere in the drag** (0 remakes; 9.5 to 2.5 before). The V-twin's pin 1.1.
- **Not cured: the V8's bank angle, up to 4.6 and 6.0** in the second half of its drag, and the V-twin's, 2.1 and 2.8: not read yet; between firings that far from even the engine itself runs rough.
- **A jump is not a drag:** 30 degrees in one write, glided: the V6 60 5.8 and 3.7, the V12 2.7 and 3.0: no better than the remake (3.9 and 3.5; 3.9 and 2.0).
- A two-stroke, a rotary, an engine that does not run, a geometry that cannot run, and any count, bank or revolution moved: as today.

**(ii) So the law I propose, for yours:** a DRAG is not ducked: it is glided, heard under the hand, as the owner wants. A PICK is ducked, 0.4 s: the discrete fields (`layout`, `custom`; and with custom on `cylinders`, `rotors`, `bank`, `fireRev`), and an angle moved by 10 degrees or more in one write (a drag at 60 steps a second moves less than one). Picks one upon the other hold one silence. If the glide does not make the window, an angle's drag thumps twice a second as today, or takes your law (one duck, down at the first step and up 0.4 s after the last): yours to say which.

**FOUND: two more fields make the engine again, on no list:** `boost.kind` and `fuel.kind`. Flipped at idle, six builds: `boost.kind` off up to 11.8 and 10.4, `fuel.kind` back up to 9.3 and 6.3. Picks both. I would duck them as the layout is.

**The kart, on H2's FILED file (b44c210b), and the small two-strokes: the floor is needed, and 1.5 is too low.** The nightly case over 83 engines and archetypes: the switch at 0.4 s under 1.25 on 82; three small two-strokes start by the key as softly as they idle (1.14 to 1.22). Twelve moments each: the 2 s after, the most: `mx125` 1.19, the kart 1.35, `two-stroke-utility` 1.77 (three of twelve over 1.5), whose own idle changes by 1.57 from one second to the next. **A floor of 2 of an idle covers them;** every other engine stands on its own start.
- **`engines/rotary-4` dies after 9 of 12 openings, and stops by itself with no opening at all:** N1's finding, the rotaries' idle, H2's card. The case has to pass over an engine that does not run on after its own start, and say so.

## 13. The switches' file, the duck's list, the glide (31 Dec, 19:34 UTC; none filed yet)

**The switches (section 11 as code):** `Engine::remodel`, 23 lines in `intake/intake.fm` (N1's four points in), 43 in `listen/listen.fm` (L's six in: the fade-in is the listener's own 10 ms, the fade-out beside it, gated by `sounded`; `l-one-intake-voice-v2` applies over it). Without `mechanicsSetup`, which stepped the crank: `fuel`, `wallHeat` and `boost` fell from 2.7 at the most to 1.1.
- Idling, three builds, eleven switches both ways: 0.4 to 1.4 of an idle, `valve` 2.3 on the V12 alone (its idle answers the other cam; held on the dyno 1.2 at the most, in gear 1.0). Four in one step 1.5; one flipped back within the fade leaves nothing waiting.
- The engine left pulls within 0.25 % of one built so, ten switches. **307 of 307 builds the same to the bit with none flipped.**
- Breaks: every flip made a remake again 171 checks red; the listener's fade-out taken away 3 red (a tick of 7.0).
- `car.model` flipped at 100 km/h sets the car at rest, today as before: not this file's.

**The duck's list, by the code and walked** (`OpenDuckTest.cpp`: every field of the document moved on a running engine, 452 on each of four): ducked are `layout`, `custom`, `cycle`, `boost.kind`, `fuel.kind`; with custom on `cylinders`, `rotors`, `bank`, `fireRev`, `pin`, `bankAngle`; on a two-stroke `tsCylinders`, `tsFiring`; on a rotary or a two-stroke `displacement`, `bore`, `stroke`, `rodLength`, `place`, `pistonMass`, `rodMass`, `rodRecip`, `flywheelInertia`. **11 make another engine on the V6, 5 on the Default, 20 on the rotary, 22 on the kart.** Kept: the ten model switches. None other, and none ducked for nothing. Breaks: one forgotten, one too many, each 1 red.
- **STOPGAPS, named in the code:** the nine sizes on a rotary or a two-stroke, and both angles until the glide lands. A drag is one silence, from its first step to 0.4 s after its last: **the engine is not heard under the hand.**

**The glide** (`Engine::anglesInPlace`, over both): a pin or a bank's angle dragged on a running four-stroke. Nine drags on five engines, four seconds there, 0.3 s back, three times to and fro: **no tick or thump over 1.14 of an idle, no engine made;** the firing angles after to the bit those of one built so, the pull within 0.11 %.
- **The two called "not cured" in 12 are cured. They crossed the turn:** a cylinder whose pin stands under its bank is at 0; a hair the other way it is at 359.9 and fires on the other revolution (`LayoutGeom::derive`). That is another engine, one remake, ducked as a pick; the rest of the drag is silent.
- **A fault of the first draft:** an angle stepped backwards further than the crank turns in a sample was taken for the next cycle's: the V8 stalled in 8 of 10 drags. Backwards it goes half as fast as the crank at the most: 0 of 10, as today.
- Remade still, and ducked: 10 degrees or more in one write (the undo of a long drag is one), two cylinders brought to fire together, headers grouped by the firing order.
- **For ENGINE's page (IE-3):** a V8 at 90 dragged below it fires its cylinders in pairs 4 to 15 degrees apart, for `fireRev` is not moved with it.

**Two old cases changed their meaning with the switches' file (19:34 UTC), by the law and not to fit:** `SameEngineTest.cpp`, "a model switched and switched back", and `tests/sim/listen/EngineTest.cpp`, "a model switched or a layout written", counted one engine MADE at each flip, because that was what a flip did and what they were there to judge. A flip makes none now. Both ask it still of what does (`boost.kind` there and back; a pin of 15 degrees), under the same bounds, and of a flip that it makes none.

**A Known:** `valve.model` on the V12 at idle, 2.3 of an idle by a thump: its speed answers the other cam. It waits on the idle (H2), not on the flip.

**The turn crossed under the hand (19:48 UTC; the lead's question of 19:40, for IE-3's rule): SMALL, AND IN.** The glide compares where each cylinder fires in the cycle's two turns, and no field: an angle carried across the turn with that cylinder's `fireRev` moved in the same step is a small step like any other. The V8's bank from 90 to 75 and the V-twin's by 30, dragged so: tick 0.96 and 0.92, thump 1.02 and 0.88 of an idle, no engine made, no silence.
- Its two writes may come a block apart: the engine waits its 0.15 s before it makes another. The host is asked for the duck at the first write and told no at the second; a block that falls between them (a few microseconds of ten milliseconds) is a silence for nothing, once in a long while.
- Some 60 lines, most in `Build`. The angle alone across the turn, as today's page writes it, is another engine and ducked, as it was. Both ways cased.

## 14. FILED: `patches/heat-switch-keeps.patch` (31 Dec, 20:44 UTC)

sha256 `a320bb6fead1402bdd8f5e7f0bcba4fddc0be36e722363affd65cc8abd9681e2`, tree 8e8edf91, over B's 9c851746 with form A, `heat-predict-start` and `heat-one-road` laid on it (to be refiled over B's tree with its case). Readers VER-S and VER3; N1 the intake's part, L the listener's; VER-G's ear on three flips; IE-C's sounds.
- **The whole default tier on that tree: 1122 passed, 1 failed, 0 skipped of 1123:** `host.sim.bakes`, the stale keys. **Its nights not run:** they are in the night over the whole stack.
- **No switch flipped: 307 of 307 builds the same sound to the bit,** 7 s.
- **All eleven on the 16 builds, both ways, idling, no duck, on the code as filed; a thump in times of the idle's own second (middle; 90 %; most), and how many of 32 over 1.5:** `car`, `voices` 1.02; 1.15; 1.4; 0. `exhaust` 1.02; 1.11; 1.1; 0. `boost` 0.99; 1.18; 1.2; 0. `fuel` 1.04; 1.11; 1.2; 0. `sound` 0.97; 1.31; 1.5; 0. `intake` 1.05; 1.19; 1.5; 1. `wallHeat` 1.02; 1.37; 1.6; 1. Nothing flipped: 1.02; 1.13; 1.4; 0.
- **CORRECTED: `valve` is not over on the V12 alone** (that was of the case's three builds). `valve` 1.02; 2.41; 3.7; 8 of 32: the V12, the big block, the rotary, the twin-turbo six. `ecu` 1.13; 2.49; 4.3; 11 of 32: the economy four the most. Held at half the redline on the dyno both are under 1.2 on eight builds, and in gear under 1.1 on five: what is heard is an idle answering another cam or another tune, up to 1.5 s after the flip. It is not the flip, and it is not cured here.
- `engine.cycle` as before: another engine.

## 15. FILED: `patches/heat-open-duck.patch` (31 Dec, 21:17 UTC)

sha256 `07fb10365d616ef36c4ab126d0d57149ab08a2ca4aa00eea3beb20a76f8fae31`, tree ac77662a, one commit, `host/` and one test file; no byte of `sim/`. Readers: C, as `host`'s owner; VER-G by ear (an opening over the V16, a change of quality both ways).

**It stands on, by sum and in this order:** B's 9c851746; form A (`heat-same-engine-v2` d43d7721, on B's tree with its rule the lint's sixteenth, its figures' case and X's `line`: the refile is to come); `heat-predict-start` 9ca729a7; `heat-one-road-v2` 7c598e52 with its case in `FaultStopTest` (the refile too); H2's `h2-starter-back-v2` 1fc8ac2c, `h2-starter-back-cases` 5aa3ce4b, `h2-two-stroke-start` b2b005b6, `h2-redline-at-rest-v2` a87221ba, `h2-opened-live` b44c210b. It does not need the switches' file, nor that file it.
- **The whole default tier on that tree: 1129 passed, 1 failed, 0 skipped of 1130.** The one is `host.sim.bakes`: five of its cases, all at `EngineTest.cpp:1621`, `knockLimitCurrent`, the stale keys the bake clears. Lint ok. **Its nightly case was run by itself, over the 126 whole engines and archetypes, green; the nights are not run:** they are in the night over the whole stack.
- Over those 126: the switch itself at the most 0.52 of an idle; the 2 s after it, over their bound, 0.85 at the most (`two-stroke-utility`); four stand on the floor (1.5, or 1.2 times their own idle's swing); one, `engines/rotary-4`, stops by itself and is passed over and counted.
- **What a person hears as a stopgap:** an angle, or a rotary's or a two-stroke's sizes, dragged is one silence. The glide takes the angles out of it.

## 16. REFILED: `patches/heat-switch-keeps-v2.patch` (1 Jan)

sha256 `94c04a5437ab79c99297b6da916f82aca4dc895524423a3e86df957e7e4a4940`, tree 6b3472a1, `sim` 283084f0; a320bb6f is superseded. **It stands on, in order:** P's coming window with IE-3's two and P's keys (I rebuilt it from P's table by `git am`, all plain, to P's own tree 88ff5605, `sim` faccf7a1; its files by sum on `p-next-sim-window.md`), then `h2-opened-parts-v2` 2f828e73. **Form A, predict-start and one-road are NOT under it:** they come later, and the three cases of form A's own file that speak of a flip go with them.
- **The whole default tier on that tree: 1152 passed, 2 failed, 0 skipped of 1154: `ui.build` and `host.sim.bakes`, the stale keys a `sim` file always leaves for the keys bake. Lint ok. Free disk 20 GB before and after. Its night cases, seven engines at three moments: green, on the glide's tree over this one.**
- **No switch flipped: 307 of 307 builds the same sound to the bit** as on the tree beneath (7 s, two simulators built side by side). **Each cure taken out is red** (the manifold kept: 4 checks; the 10 ms: 2; the ECU's handing over: 1; the step's question: 6).

**WHAT WAS WRONG IN a320bb6f** (VER-G; VER3; my own walk):
- **The cams of a V12 fell to 112 to 169 rpm and came back with a bark; the big block's to 285.** The two cam models idle on another pressure in the manifold (28 kPa and 64), and the file kept the old one. Now, for half a second, each closing of an intake valve brings the manifold toward where the new cams close on the air the old ones did. A pedal moved meanwhile ends that.
- **The ECU given back flared by up to 900 rpm, the one given over fell to 244:** its integral had wound unheard, and its senses had not run. The one that takes over holds the idle with the air the other held it with, and by a speed it has read (`Ecu::handOver`).
- **Builds opened over a running engine died (VER3's HIGH):** opening flips models AND moves sizes in one step. Only a step that is a flip alone keeps the engine now (H2's `stepIs`).
- **`exhaust.model` clicked, up to 3.4 of an idle, on five turbo builds at some moments:** the cleared pipes' first gas. 10 ms more of silence.

**THE LEAD's BOUND, on 16 builds, ten switches, both ways, six moments each:** no flip's lowest speed under today's less 5 % of the idle, none under half the idle, its loudest tenth of a second within 3 dB(A) of the idle's or under what today makes it: **320 of 320**, on the old stack and again on this tree (one reading each).

| | today: lowest of the idle; loudest, dB(A) over it | now |
|---|---|---|
| any switch | 0.35 to 0.41, and two stops (the single); +15 to +16 | 0.59 (the Default's `fuel` given back); `valve` +6.0, else +3.8 |
| V12, `valve` | 735 rpm of 900; +11.0 | 842; +3.3 |
| big block, `valve` | 523 rpm of 650; +14.5 | 575; +5.8 |

- **KNOWNS, over 3 dB(A) and standing because today is louder:** the rotary's cams +6.0 (today +10.2), the big block's +5.8 (+14.5), the twin-turbo six's `car` and `voices` +3.8 and `wallHeat` +3.1 (+13.7), its cams +3.3 (+9.7), the rotary's `intake` +3.3 (+9.2), the V12's cams +3.3 (+11.0), the flat-plane's +3.2 (+8.7).
- **VER-G's LOW is closed:** `ecu` on `twin-turbo-hot-vee-v8-40`, the corner at 20.5 ms is under the idle's own now (VER-G, 03:34 UTC).
- **NOT TO LAND WITHOUT `heat-angle-glide` (section 18),** which mends VER3's two LOWs on it.
- **The readers:** VER-S GO (480 flips more, 84 runs of 40 random ones), VER-G GO by ear (26 of 26 inside the bound, `ver-g.md` 70). VER3 GO with 2 LOW (305 openings as good as the base or better, 200 flips by five roads): what the manifold keeps is to be forgotten when another engine is made, and two lines no case held. The first and a case for the second go in the glide's file, over this one; `gone()` in `listen.fm` stays a safeguard: the engine's own fade outlasts the listener's. Not tried by anyone: a flip in gear.
- **The first 100 ms:** at the most 1.54 of an idle (the Default's `fuel` given back); `sound` 2.0 (another listener). `exhaust.model`: none of 32 over 1.5.
- **Safeguards, and no case holds them (VER-S):** `exh.clear()`, `pipes()`, the throttle's sizes and `readSpec()` in `remodel()`. Each taken out left v1's day cases green (VER-S), and `exh.clear()` these too (the other three not tried again): what they do is done again elsewhere within a few blocks.

**THE 305 OPENINGS, bench and in neutral, on this window (`s1-volume-clock` in it), each build over the one before it: none dies that lived (594 of 612 live with and without this file, the same ones).** Engines made again 337 for 355. Least speed under 0.7 of the idle 27 for 29, over 1.5 of it 81 for 86. VER3's three pairs live 16 of 16 each.

## 17. REFILED: `patches/heat-open-duck-v2.patch` (1 Jan)

sha256 `60d383347ee61ab5769f8fd3594f283dc84421bf5db2d60514dabc672081b0b4`, tree 0273d02b, over 16; 07fb1036 is superseded. No byte of `sim/`. C has read v1 as owner with no fault, VER-G GO 36 of 36, IE-3 over the picks.
- **The whole default tier on that tree: 1157 passed, 2 failed, 0 skipped of 1159: the same two stale keys. Its three night cases on that tree: green. Free disk 20 GB before and after.**
- **The readers:** VER-G GO by ear (36 openings again and 18 others, `ver-g.md` 72; `madeHeard` 0 in all 76 runs). C: no fault in `host/`; one MEDIUM on the pick case, mended in `heat-duck-click`, over the glide.
- **The list has a keeper, and a telltale (the lead's c, some 25 lines):** `HostStats::madeHeard` counts an engine made under a running one while it is heard, with the field last written; `tee` run offline fails on it and names the field. The night walks every field on five kinds of engine now (a V-twin at 90 added: 11 fields make another), 380 s.
- **What the owner SEES:** the level meter falls with the sound at a pick and comes back with it. That is what is heard. The engine's own readings go on. An engine that is stopping is not ducked, nor one of a program that does not say it runs.
- **THE BOUNDS' CASE WITH THE DUCK TAKEN OUT: red 8 of 8,** the switch 1.26 to 3.04 of an idle for a bound of 1.25. IE-3's control over the picks: 58 of 58 over, up to 6.6.
- **Two measures now (the lead, G):** the corner, which tells a click, and **the loudest 20 ms, which is what a person hears:** within 1.25 of an idle's or the engine's own start. Four builds by day: 0.94 to 1.10; the 83 engines and archetypes by night: 82 within their bound, the most 1.36 (`pushrod-v6-38`, under its own start's), and one, `rotary-4`, stops by itself.
- **A POP IS EXCUSED ONLY BY ITS TWIN:** a layout picked, and over the bound: the case takes the same engine alone, lets it fall from a like speed, and asks for as sharp a pop at a like speed. The superbike made an inline four, 12 moments: two with a pop, 3.98 and 2.11 of an idle by a tick; alone 14.1 and 4.3. **By loudness 1.02 and 1.00: it is hardly heard.** (On the older stack one moment, 4.25 and 12.6.) It is a poor burn on the way down to a lean idle, lit in the header (G: `g-card-overrun-pop.md`); I had called it the overrun's.
- **IE-3's four-rotor:** my case found `first` made one stopping 4 of 12, on H2's first draft; mended by H2. On b44c210b I could not repeat IE-3's tick in 24 moments: open.

## 18. FILED: `patches/heat-angle-glide.patch` (1 Jan)

**NOT TO LAND AS FILED (1 Jan, 05:28 UTC).** A pick that writes its counts and then its angles could lose its silence: the V6 at 15 degrees was heard over every engine, up to 5.1 of an idle (IE-3); and an angle moved long after another was taken for its other half (VER3). v2, mended and cased, is in its tier.

sha256 `e0ea07d6469542623e0ae008ead92eb74708304dbdcebe74a3849fff1ab44c1f`, tree 16be38f0, over 17 (and it goes on behind H2's two files): a crank pin or a bank's angle dragged on a running engine is heard as it turns.
- **The whole default tier on that tree: 1158 passed, 2 failed, 0 skipped of 1160: the same two stale keys. Its night cases and the flips': green. `sim` b4435b58 over P's tree 9870ef29, where all three go on plain. Free disk 20 GB before and after.**
- **Eleven drags on five engines, slow, fast, to and fro:** no tick or thump over 1.14 of an idle, no engine made. **THE CRANK DURING THE DRAG (the lead's tenth): 682 to 717 of 700 rpm on the eights and the sixes, 891 to 909 of 900 on the V12, 659 to 735 of 700 on the V-twin,** where the remade one fell to 300 (VER-G).
- **Nothing dragged: 307 of 307 builds the same sound to the bit** as on the tree beneath.
- After it the engine fires to the bit as one built so, and pulls within 0.11 %.
- **THREE EXISTING CASES ARE CHANGED, AND NONE LOOSENED** (`GeometryInPlaceTest.cpp`): "a remake keeps the crank's speed", "a remake on the engine dyno keeps the crank's speed", "a stream of layout writes remakes at most twice a second". Each judges a REMAKE and asked for it by one degree of a crank pin; one degree glides now, by this file's purpose, so nothing was made to judge. They ask by twelve degrees, a pick. Every bound is the one that stood.
- **VER3's two LOWs on `heat-switch-keeps-v2` are mended HERE (the lead, 04:25 UTC): that file is not to land without this one.**
  - `airMean`, `airKept`, `airLeft` are cleared in `configure()`: another engine made within half a second of a flip of the cams' model is not steered toward the last one's air. Cased; red with the lines out.
  - A switch flipped back within the fade leaves the engine as one never touched, to the bit. Cased; red with `flipped &= ~(1 << k)` out.
  - `gone()` in `listen.fm` is kept as a SAFEGUARD, and no case holds it: it matters only where two fades overlap.
- **It asks `stepIs`:** for half a second after an opening it glides nothing. What makes another engine of an angle is where each cylinder fires, not which field moved: an angle carried across the turn with its revolution in the same step (IE-3's rule for the hand, the wheel, a step and a typed number) is a small one.
- **Remade still, and ducked:** a cylinder moved 10 degrees or more in one write; the turn crossed without the revolution; two cylinders brought to fire together; headers grouped by the firing order; a rotary's and a two-stroke's sizes, the stopgap left.

## 19. REFILED: `patches/heat-angle-glide-v2.patch` (1 Jan)

sha256 `35c418d33b38840ce0c2a47e6fa3beb2490945fd509ec5284b661b00aea0ec8b`, tree 92ee896f, `sim` 8b6f1d82; e0ea07d6 IS NOT TO LAND. **It stands on, by sum and in order, the whole window (B):** P's 9870ef29 (the 32 over main's 0e841ee6), `h2-opened-parts-v2` 2f828e73, `heat-switch-keeps-v2` 94c04a54, `h2-air-conditioner-v3` 486bb492, `h2-rotary-idle` 13979ab4, `heat-open-duck-v2` 60d38334. `heat-switch-keeps-v2` is not to land without it.
- **The whole default tier on that tree: 1178 passed, 2 failed, 0 skipped of 1180, `host.sim.bakes`, the stale keys, and `ui.build` (corrected 1 Jan, 09:02 UTC: not the keys alone: stale tables make it bake in full, and on this machine, with other work of mine beside the tier, that ran past the case's 600 s, "baking cam 68 of 70"; on the tree of one-road's v4, more quiet, the same test passed in 351 s). 07:47 to 08:23 UTC, free disk 19 GB at both ends. 307 of 307 builds, nothing dragged: with and without the glide the same to the bit.**
- **The nights that are its own, run on the tree before this one (da1c41b9, the same `sim` and the same host; one number of one night case differs): the flips' green, 1178 s on a loaded machine; the drags' green, 115 s; the openings' three, two green and one red by its count alone: it expected one engine that stops by itself, `engines/rotary-4`, and `h2-rotary-idle` beneath has cured it. The count is 0 now; run again on the tree of the file behind this one (section 20), which has this whole file in it: green. The hidden case over every build (`[.openall]`, in no run) still expects one and was not tried.**

**THREE PARTS, AND WHO READS WHICH:**
| part | files | reader |
|---|---|---|
| the glide, and the host's one judge of it | `sim/engine.fm`; `host/` `Build.h`, `Build.cpp`, `SimHost.h`, `SimHost.cpp`; `AngleDragTest.cpp`, `ModelFlipTest.cpp`, `GeometryInPlaceTest.cpp`, `OpenDuckTest.cpp` | VER3, VER-G by ear, IE-3 |
| the duck's click (C's finding) | `OpenDuckTest.cpp`, the windows of `picked()` and `openings()`; words in `Telemetry.h` and `app/Offline.cpp` | C |
| the flips' night entry (H2's finding) | `tests/sim/core/CMakeLists.txt` | H2, K |

**THE FAULTS OF v1, EACH BY NAME.** The host judged each write alone; the engine judges what has gathered since its last look. Now there is one judge, the engine's question: what will the next block find, against where the cylinders fired at the last one.
- **IE-3: the V6 at 15 degrees was never silenced,** up to 5.1 of an idle: a pick writes its counts, then its angles, and an angle's "not after all" took back the counts' silence. The silence an angle asks for has a mark of its own; only that can be taken back, and only until a block begins it. IE-3's probe: four builds, 360 picks, 0 not silenced, none stops; the switch 0.73 of an idle at the most, the 2 s after it 0.93 of its bound at the most (three of the four play the same engines: two engines' worth).
- **VER3, the class:** any asker before the angles (a blower, a fuel, the layout). Nine steps, in a gesture and with none, each also undone: five of nine wrong on v1, none now. Two more members found on the way: angles alone, one cylinder's small step taking back another's pick; and a cycle with a layout, silent 0.4 s for 0.7.
- **VER3, the memory of a crossing never ended:** a pin by 12 degrees, seconds later its bank by 12: heard. It ends now when the engine has been made again, or after one second; and a step that was no pick is forgotten at the next block.
- **VER-G, a quick hand:** several moves in one frame, each under ten degrees, together ten or more. Four hands on two engines cased, red in 12 rows on v1. VER-G's probe, 120 drags with up to 33 moves a frame: no engine made while heard.
- **Found by that probe, in the engine:** a hand that brought an angle back to where it began before the cylinders had followed it left them up to nine degrees short: the fields read as the engine's own again. Mended, cased.
- **VER-G's three breaks no case saw** (the masses, the longest wait for a firing, headers grouped by the order): each is cased, each red.
- **VER-G's LOW, left and named:** a V10, a V12, a V16 and the Ws are silent for much of a sweep by a bank: on the way two cylinders come to fire within half a degree of one another, which the simulator refuses, so the engine is another each time.
- **What still ticks under a dragged bank** (the V6 to 6.6 of an idle, the V8 to 3.3) is the listener's trim of the exhaust, whole steps in one sample: L's file, before this one. **Every figure here was measured WITHOUT `l-firing-trim`;** with it these ticks under a bank move, and so may the levels after a drag; the engine's own figures (speed, firing, engines made) do not.

**C's MEDIUM on the duck's pick case, and what its break found:** a click in the switch itself could be excused by a pop's control. It has its bound by itself now. And both cases began to listen two samples late, so a fall that was a step was heard by neither: red now, up to 13.6 of an idle; the duck as it is 0.59 at the most.

**The flips' night entry:** `core: the idle's flip, one process`, 3000 s, out of the full forms' filter.

## 20. FILED: `patches/heat-duck-stopped.patch` (1 Jan), behind `heat-angle-glide-v2` in window (B)

sha256 `e8a40b6a6123fe861d243361d424afded28cdd5ebdc205eaf05bc969841cb8e3`, tree c5f4a329, `sim` 92ebd8ef; over `heat-angle-glide-v2` 35c418d3 and all that it names. **The whole default tier on that tree, alone on the machine: 1181 passed, 1 failed, 0 skipped of 1182:** `host.sim.bakes`, the stale keys. 09:11 to 09:37 UTC, free disk 19 GB at both ends. The openings' three night cases and the drags' green on it. Measured without `l-firing-trim`, as 19.

| part | files | reader |
|---|---|---|
| a stopped engine ends the silence | `host/src/SimHost.cpp`; `OpenDuckTest.cpp` | VER-S, VER-G (the start heard) |
| an angle nudged just after an opening glides | `sim/engine.fm`, one condition out; `OpenDuckTest.cpp` | VER3 |
| a small move after a pick is a drag again | a case only, `OpenDuckTest.cpp` | VER-G |
| a machine switched on, calls of 64 and 4096 | a case only, `ModelFlipTest.cpp` | D |

- **The stuck state, found where VER-S asked one-road and the silence to meet:** the fields of an opened build wait for the 20 ms the sound falls. An engine its third fault in a row stops in those 20 ms falls no further, so they waited as long as it stood stopped, with every later edit behind them, and what was left of the silence lay over the next start. Red without the mend: the edit not taken, the start not heard within 0.2 s.
- **VER3's LOW:** for half a second after an opening the engine glided no angle and the host did not know it: a pin nudged by 3 degrees at 0.30 or 0.35 s made the engine again as the sound came back. The condition is out; three builds at 0.30, 0.35, 0.80 s: one engine, none heard.
- **VER-G's LOW on v2** (the memory of a pick ended by its second alone, no case red): cased, red.
- **D's finding** (`d-switch-blocks.md`): 0 of 98,304 samples apart; 80,791 with `remodel()`'s reading of the Spec out. Not run on faccf7a1.

**THE SUPERBIKE MADE AN INLINE FOUR (IE-3: a thump of 6.5 where there was 2.9): no file moved it.** The pick at 30 moments, 20 ms apart, on three simulators under one host (P's 9870ef29; the flips without the glide; the glide's v2): the worst ten the same, figure for figure. 25 of 30 within about one idle; five pop, 6.84, 6.16, 5.35, 3.08, 1.57 by a thump, 0.51 to 0.66 s after the pick, as the sound returns to a crank that falls to a lean idle. By its loudest 20 ms 1.08 of an idle at the most. `bike-i4-600`: 2 of 20 over 1.5, loudest 1.03; `bike-i4-crossplane`: 2 of 20, 1.02; `economy-four-15`: none. The engine's own, and G's ground; a longer silence would only hide it.
- **WIDER THAN WRITTEN ABOVE (VER-S, 1 Jan, 10:00 UTC; GO for its part):** of 245 meetings, the stop at every 5 ms to 0.85 s, 138 were right without the mend and 245 with it. The next start came some 200 ms late for a stop ANYWHERE in the silence, and 35 of the 37 held edits came from a build opened AFTER the stop or between the faults, which a person meets sooner than the 20 ms. The mend covers both. The commoner door has a case too now, red without the mend; it goes in with the card `heat-build-whole`, not in this file.
