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
