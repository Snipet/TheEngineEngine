# What each place calls the engine (IE-X, 22 Dec 2026)

*Asked by the lead: every reader of `engine.layout`, `engine.cylinders` and `engine.displacement` under `ui/`, `app/` and `assistant/`, what each says, and one
function for all. No code is changed. Read at 13:12 UTC on the tree of `iex-title-by-firing`; AIR as `iex-air-custom-engine.patch` leaves it.*

## In short

1. **Worse than the names: SCOPE, TUNE and the engine brake's lamp count 8 cylinders on listed engines that are not eights.** `engine.cylinders` is the *custom* engine's field, 8 by default, and is in every
   document. All three take it whatever `engine.custom` says. A listed engine is right only where its file happens to state the count. **Eight shipped builds a person opens are wrong**:

   | Build | Is | SCOPE and TUNE say |
   |---|---|---|
   | `v10` | 10 | 8 |
   | `diesel-marine-v12` | 12 | 8: TUNE has no bar for four of its cylinders |
   | `truck-15l-six`, `truck-15l-six-bobtail`, `large-diesel`, `diesel-pickup-tuned`, `diesel-mechanical-classic` | 6 | 8: two bars for cylinders that are not there |
   | `boost/turbo-four` | 4 | 8 |

   SCOPE's firing frequency and its order marks follow: a six's a third too high, the four's twice, the V10's a fifth too low.
2. **The truck's engine brake at HIGH reads MEDIUM.** The lamp works out `3 x braking cylinders / engine.cylinders`. In the running simulator `truck-15l-six` brakes on 2, 4 and 6 cylinders at the switch's three places; over 8 that is LOW, MEDIUM, **MEDIUM**. The marine V12 brakes on 4, 8, 12: **MEDIUM, HIGH**, HIGH.
3. **The names:** the top bar names 32 of the 306 builds by the dial and not by the engine, all custom, and gives 9 the wrong litres. GARAGE says "16 cylinders" on the V16's card until it is opened, then "5.8 L V8 crossplane".

## Every reader, on the three asked for

What is right: `v16-45` 16 cylinders, 5.76 L, 8 firings a turn; `w12` 12, 5.76 L, 6; `rotary-3` 3 rotors, 3 firings a turn, 8.64 L the makers' way (three chambers of 2.88) and 5.76 L on the dial.

| Reader | V16 | W12 | Three rotors | Right? |
|---|---|---|---|---|
| **Top bar**, `AppFrame::engineSentence()` `ui/app/AppFrame.cpp:2018` | V8 crossplane, 5.8 L | V8 crossplane, 5.8 L | V8 crossplane, 5.8 L | **No**, none; the rotary's litres neither |
| **Engine brake's lamp**, `ui/app/Cockpit.cpp:183` | 16 | 12 | 3 | Here yes; **no on listed engines** (above) |
| **SCOPE**, `layout::cylinders()` `ui/views/scope/Layout.h:66`, from `ScopeWorkspace.cpp:421` | 16, 8 a turn | 12, 6 a turn | 3, **1.5 a turn** | Count yes. The rotary's firing is half: `isRotary` asks the dial's name. **No on listed engines** |
| **TUNE**, knock by cylinder, `TuneWorkspace.cpp:474` | 16 | 12 | 3 | Here yes; **no on listed engines** |
| **GARAGE**, a card not open, `sentence()` `Describe.cpp:103` | 16 cylinders | 12 cylinders | 3 cylinders | Count yes; no litres (the file does not say them); "cylinders" for rotors |
| **GARAGE**, the build that is open | 5.8 L V8 crossplane | 5.8 L V8 crossplane | 5.8 L V8 crossplane | **No** |
| **GARAGE**, sort by layout, `Listing.cpp:81` | last, no number | last | last | **No** when not open; as an eight when open |
| **GARAGE**, sort by size, `displacement()` `Describe.cpp:91` | last, no number | last | last | **No**: 5.76 is the default the build runs with |
| **AIR**, `resolveAir()` | 16 cylinders 5.8 L | 12 cylinders 5.8 L | 3 rotors 5.8 L | Yes; the rotary's litres are the simulator's `vTotal`, ENGINE says 8.6 (see the question) |
| **EXHAUST**, `resolveExhaust()` | 16 cylinders | 12 cylinders | 3 rotors | Yes |
| **ENGINE**, `layoutOf()`, `sizeOf()` | 16, 5.76 L | 12, 5.76 L | 3 rotors, 8.64 L | Yes: the source of the "right" column's sizes |
| **VALVES**, `layoutOf()` `ValvesWorkspace.cpp:686`, 999, 1169, 1229 | 16 | 12 | ports | Yes (read) |
| **DYNO, CAR, TUNE's redline**, `revLimitOf()` | by ENGINE's one rule | the same | the same | Yes (read) |
| **Assistant**, `list_builds` `assistant/src/Tools.cpp:640`, from `shell/files/BuildFiles.cpp:393` | says nothing | nothing | nothing | Silent, not wrong. **Wrong where the file states a layout and is custom**: `bike-supersport-600` "Crossplane I4" fires evenly |
| **Assistant**, `get_build` with `engine` | layout "V8 crossplane", custom on, cylinders 16 | the same, 12 | the same, rotors 3 | Each value true; nothing says that `custom` overrules `layout`, or that `cylinders` 8 means nothing on a listed engine |

The demo's readers (`ui/app/Demo.cpp`, `DemoLibrary.cpp`, `AirDemo.cpp`) set their own fields and are no part of this. No `.gui` panel binds any of the three.

## Over all 306 builds (132 custom, 174 listed)

| | Custom, wrong | Listed, wrong |
|---|---|---|
| SCOPE's count; TUNE's count | 3 | 11 |
| SCOPE's firings a turn | 5 | 11 |
| Top bar's name | 32 (two are two-strokes: question 2) | 0 |
| Top bar's litres | 6 | 3 |
| GARAGE's litres on a card | 0; 36 say none | 3; 136 say none |
| Assistant's layout | 14; 37 say none | 0; 143 say none |
| Assistant's litres | 0; 37 say none | 3; 136 say none |

**How measured:** `layoutOf`, `sizeOf`, `resolveExhaust`, `resolveAir`, `layout::cylinders`, `garage::sentence`, `garage::displacement` and `files::readSummary` themselves, run on every build through the application's own
document. The top bar's, TUNE's and the lamp's lines are private to their classes: their expressions, copied. The braking cylinders are from the running simulator. The counts and litres called right were checked against it for `iex-air-custom-engine`. The litres wrong on listed engines
are three fixtures (`x026`) with 0.05 L in eight cylinders: the simulator holds a cylinder to 30 cc at least.

## One function

```cpp
// ui/views/engine/EngineName.h
struct EngineNamed
{
    std::string name;            // "V8 crossplane", "16 cylinders", "3 rotors": by how it fires
    int count = 0, rotors = 0;   // cylinders that run (a rotary: 0), or rotors (pistons: 0)
    double litres = kNaN;        // m^3, ENGINE's headline: sizeOf().total
    double firingsPerTurn = 0;   // count / 2; a two-stroke's count; a rotary's rotors
    bool twoStroke = false, custom = false;
};
EngineNamed engineNamed(const FieldDoc& doc);
```

- **Where:** beside ENGINE's model. `ui/app` and all views are one library (`tee_ui_app`), so the top bar can call it. It is `layoutOf()` and `sizeOf()`, with the naming by firing that EXHAUST's title has (`nameOf()` in `ExhaustModel.cpp`)
  moved there; EXHAUST and AIR then ask it too.
  The name must compare the banks as they stand: `nameOf()` folds them by two, as the pipes need, and calls an even-firing V4 on banks 0 and 2 "Inline 4" (VER-F; no shipped build).
- **GARAGE** has no document for a card, only the values its file states. `app/GarageLibrary.cpp:115` already loads every file into a whole build with its defaults: ask there and keep the answer on `BuildSummary`. The card then says the same open and closed.
- **The assistant** does not link `ui/`. `app/` can hand it the answer by a function in its host, as it does for the engine's state; `list_builds` then says the engine that runs, and `get_build` gets one line, "this build runs as: 16 cylinders, 5.8 L".

## Files, by owner

| Owner | Files | Change |
|---|---|---|
| IE-3 (ENGINE) | `ui/views/engine/EngineName.{h,cpp}`, new, and its test | The function. First: all else waits for it |
| IE-X | `ui/views/exhaust/ExhaustModel.cpp`, `ui/views/air/AirModel.cpp` | Ask it; `nameOf()` goes |
| IE-1 (the frame) | `ui/app/AppFrame.cpp:2038`; `ui/app/Cockpit.cpp:183` | The top bar; the brake's lamp |
| SCOPE's | `ui/views/scope/Layout.h:66`, `ScopeWorkspace.cpp:421` | Count and firings |
| TUNE's | `ui/views/tune/TuneWorkspace.cpp:474` | Count |
| W (GARAGE) | `ui/views/garage/{Describe,Listing}.cpp`, `Library.h`; `app/GarageLibrary.cpp` | The card, the two sorts, the search's words |
| The assistant's | `assistant/src/Tools.cpp:640` and its host's header | One line each in `list_builds` and `get_build` |

**If one goes first:** the counts (item 1) and the lamp need no new function: `engine::sizeOf(doc).count` is there today and is right on all 306. Three lines in three files, and they mend what a person sees on eight shipped builds.

## Ruled by the lead, 13:17, and what follows

1. **The counts first:** `iex-cylinder-count.patch` ([iex.md](iex.md)). The lamp is now seen: MEDIUM at High on the truck, HIGH with the patch.
2. **A three-rotor is 8.64 L, ruled 13:30:** chamber by rotors, as makers count. It is how the shipped rotaries are worded ("2 x 654 cc", stated as 1.308 L), and what the simulator's chambers are: nine faces of 2.88 L.
   **A finding for the simulator (X-079): its total volume stops at two rotors.** `sim/engine.fm:458` takes two chambers whatever the count. Read from the running simulator, all four on a dial of 5.76 L:

   | Rotors | Faces, `lay.n` | `vTotal` | Plenum | Throttle | BMEP's volume | Makers' litres |
   |---|---|---|---|---|---|---|
   | 1 (`x029`) | 3 | 5.76 L | 4.61 L | 47.5 cm2 | 5.76 L | 2.88 |
   | 2 (`ref-16-rotary-2`) | 6 | 5.76 L | 4.61 L | 47.5 cm2 | 11.52 L | 5.76 |
   | 3 (`rotary-3`) | 9 | 5.76 L | 4.61 L | 47.5 cm2 | 17.28 L | 8.64 |
   | 4 (`rotary-4`) | 12 | 5.76 L | 4.61 L | 47.5 cm2 | 23.04 L | 11.52 |

   So four rotors breathe through a two-rotor's throttle and plenum. The friction and the reference turbo take `vTotal` too (read). **Two shipped builds have three rotors or more:** `engines/rotary-3` "Rotary, three rotors" and
   `engines/rotary-4` "Rotary, four rotors", both of the layout references, neither a car or an archetype. The two fixtures with one rotor (`x025`, `x029`) have it the other way: twice their size.
3. **A custom two-stroke triple keeps "Inline 3".**
4. **Whose:** the function, SCOPE, TUNE, AIR and EXHAUST are mine; the top bar's line after IE-1's seven; GARAGE's after W's patch; the assistant's readers (the two in the table above) last, on the lead's word.

## Every build whose words change, for the lead to read before the function lands

32 of the 306; the other 274 are named as they are today. The new name is how the engine stands and fires: the listed engine's that it is (the dial's first), else how many stand how. A bare count is only for a document with no
layout at all; no shipped build is one.

| Build | It calls itself | Top bar and AIR on the branch today | EXHAUST today | New name | New litres |
|---|---|---|---|---|---|
| `archetypes/vr6-28` | Narrow-angle VR6 2.8 L | Inline 6 2.8 L | 6 cylinders | VR6 | 2.8 L |
| `bike-adventure-twin` | Adventure twin (boxer) | Twin 360 1.3 L | 2 cylinders | Flat twin | 1.3 L |
| `bike-supersport-600` | Supersport 600 | Crossplane I4 0.6 L | Inline 4 | Inline 4 | 0.6 L |
| `combo/findings/x025-two-stroke-rotary-silent` | X-025: a two-stroke rotary | V8 crossplane 5.8 L | 1 rotor | 1 rotor | 2.9 L |
| `combo/findings/x029-rotary-tiny-primary` | X-029 | V8 crossplane 5.8 L | 1 rotor | 1 rotor | 2.9 L |
| `engines/bike-boxer-twin` | Boxer twin, 360 degrees | Twin 360 1.3 L | 2 cylinders | Flat twin | 1.3 L |
| `engines/bike-i4-600` | Inline four, 600 cc, 180-degree crank | Crossplane I4 0.6 L | Inline 4 | Inline 4 | 0.6 L |
| `engines/bike-i4-screamer` | Inline four, 180-degree crank (a screamer) | Crossplane I4 1.0 L | Inline 4 | Inline 4 | 1.0 L |
| `engines/bike-triple` | Inline three, 120-degree crank | Crossplane I4 0.8 L | Inline 3 | Inline 3 | 0.8 L |
| `engines/bike-twin-180` | Parallel twin, 180-degree crank | Twin 270 0.7 L | 2 cylinders | Parallel twin | 0.7 L |
| `engines/bike-v4-bigbang` | V4, 90 degrees, big bang (twin pulse) | Crossplane I4 1.1 L | 4 cylinders | V4 | 1.1 L |
| `engines/bike-v4-screamer` | V4, 90 degrees, even firing (a screamer) | Crossplane I4 1.0 L | 4 cylinders | V4 | 1.0 L |
| `engines/bike-vtwin-90` | V-twin, 90 degrees, one pin | Twin 270 1.1 L | 2 cylinders | V-twin | 1.1 L |
| `engines/inline-8` | Straight eight | V8 crossplane 5.8 L | 8 cylinders | Inline 8 | 5.8 L |
| `engines/rotary-3` | Rotary, three rotors | V8 crossplane 5.8 L | 3 rotors | 3 rotors | 8.6 L |
| `engines/rotary-4` | Rotary, four rotors | V8 crossplane 5.8 L | 4 rotors | 4 rotors | 11.5 L |
| `engines/triple-tplane` | Inline three, T-plane crank | V8 crossplane 5.8 L | 3 cylinders | Inline 3 | 5.8 L |
| `engines/twin-180` | Parallel twin, 180-degree crank | V8 crossplane 5.8 L | 2 cylinders | Parallel twin | 5.8 L |
| `engines/two-stroke-road-twin` | Two-stroke twin, 250 cc road bike | Twin 270 0.2 L | 2 cylinders | Parallel twin | 0.2 L |
| `engines/two-stroke-triple` | Two-stroke triple, 500 cc, piston ports | Inline 3 0.5 L | 3 cylinders | Inline 3 | 0.5 L |
| `engines/v10-90` | V10, 90 degrees, 18-degree split pins | V8 crossplane 5.8 L | 10 cylinders | V10 | 5.8 L |
| `engines/v16-45` | V16, 45 degrees | V8 crossplane 5.8 L | 16 cylinders | V16 | 5.8 L |
| `engines/v4-65` | V4, 65 degrees, 180-degree crank | V8 crossplane 5.8 L | 4 cylinders | V4 | 5.8 L |
| `engines/v4-90` | V4, 90 degrees, 180-degree crank | V8 crossplane 5.8 L | 4 cylinders | V4 | 5.8 L |
| `engines/v6-90-common` | V6, 90 degrees, common pins | V8 crossplane 5.8 L | 6 cylinders | V6 | 5.8 L |
| `engines/v6-90-split` | V6, 90 degrees, 30-degree split pins | V8 crossplane 5.8 L | 6 cylinders | V6 | 5.8 L |
| `engines/vr6` | VR6, 15 degrees | V8 crossplane 5.8 L | 6 cylinders | VR6 | 5.8 L |
| `engines/vtwin-60` | V-twin, 60 degrees, one pin | V8 crossplane 5.8 L | 2 cylinders | V-twin | 5.8 L |
| `engines/vtwin-90` | V-twin, 90 degrees, one pin | V8 crossplane 5.8 L | 2 cylinders | V-twin | 5.8 L |
| `engines/w12` | W12, two VR6s at 72 degrees | V8 crossplane 5.8 L | 12 cylinders | W12 | 5.8 L |
| `engines/w16` | W16, two VR8s at 90 degrees | V8 crossplane 5.8 L | 16 cylinders | W16 | 5.8 L |
| `parts/engines/vr6-28` | Narrow-angle VR6 2.8 L (engine) | Inline 6 2.8 L | 6 cylinders | VR6 | 2.8 L |

## As built (`iex-engine-named.patch`)

`ui/views/engine/EngineName.h`: `tee::engineNamed(EngineValues)`, **the standard library alone, plain values in, a small struct out**, ready to move to `host/include/tee/` unchanged. `EngineOf.{h,cpp}` beside it reads a document into those values.
`EngineModel` is untouched. SCOPE, TUNE, AIR, EXHAUST and the brake's lamp ask it; the top bar, GARAGE and the assistant stay by the dial until the lead gives those lines.

- **Three numbers apart**, each with its readers named in the header: `count` (what a person counts: SCOPE's facts, AIR's runners), `chambers` (what burns and knocks: TUNE's bars, SCOPE's knock figures, the lamp), `firingsPerTurn` (SCOPE's frequency and orders).
- **It works the engine out by itself**, so it could part from ENGINE's own reading: `ui.build.engine.named.every` holds the two together on every shipped build, and its list of names to the Spec's. `ui.build.engine.named` holds seventeen builds of every kind beside the running simulator's own count
  and cycle, and three V4s and an in-line four of odd banks; `ui.engine.values` and `ui.engine.values.demo` the plain values and a document with no custom switch.
- **My cases that change their words with it:** `ui.exhaust.custom` (V16, W12, VR6 for 16, 12 and 6 cylinders), `ui.exhaust.custom.title` (eight of its twenty: Parallel twin, V-twin, V8 crossplane, V8 flat-plane, Inline 4, V6, VR6, V16), `ui.air.custom` (V16; 3 rotors 8.6 L; a two-stroke has its own cylinders' runners).
  `ui.build.cylinders.scope` gains the three-rotor's firing rate. No golden moves (244 view cases).
- **Refiled on VER-F's reading:** the first filing stood on the count's second filing and did not apply over its third; now it does. A refused geometry over the listed Rotary with the cycle at two-stroke was said to be both a rotary and a two-stroke: a
  rotary only, as the simulator runs it (`ui.engine.values`). The brake's lamp has a rotary in its case, by the simulator's rule (no shipped rotary has the brake). VER-F ran all 306 beside the running simulator: none wrong.
- **24 breaks**, each failing a case. Four failed none at first and have cases now: how the cylinders stand not asked (a V4 that fires as the Flat 4), a bank there is not, a document with no custom switch, a refused geometry run as a two-stroke.
