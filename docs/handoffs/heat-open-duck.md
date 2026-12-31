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
