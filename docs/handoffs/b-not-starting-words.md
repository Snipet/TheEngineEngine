# When the engine does not start: what the window will say (for the owner, before any code)

*31 Dec 2026, 22:48 UTC by `date -u` (22:48:43). B's words, with IE-1's beside them, so that you see which is said
when. Nothing here is built yet. The reading behind it is `b-not-starting.md`.*

## The three situations, and who speaks

How long START was held decides between IE-1's words and mine. The measure is how long the starter turned the engine
(`crankedFor_`) against the most it turns for one press (`DriverSettings::crankMax`, 2 s). One field says which, so
the two are never both said.

| what happened | what the window says | where it points | whose |
|---|---|---|---|
| START tapped or let go, the engine turned up to `crankMax`, and it did not start | **The engine did not start** / **Hold START until it runs** | hold START | IE-1 (`StartSays::notCaught`) |
| START held on past `crankMax`, the engine turning well, but no air in its cylinders (`engine.trappedMass` near nothing) | **the engine is not starting: it turns but gets no air: the throttle, or the valves' lift** | the throttle and VALVES | B |
| a diesel held on past `crankMax`, turning, cold (`engine.coolant`, `engine.oilTemperature`) | **the engine is not starting: too cold for a diesel: hold START longer** | hold START | B |
| START held on past `crankMax`, turning, with air, and it never fires (`engine.imep` nil), none of the above | **the engine is not starting: it turns but does not fire** | nowhere (nothing can say why today) | B |
| START pressed and the engine does not turn | **the engine is not starting: the starter does not turn it: a lighter build, or the starter's dial** | the build, or the starter | B |
| a gear in, the clutch up, START held | **No start with a gear in** / **Hold Left Shift, or N** | the clutch or neutral | IE-1 |
| the engine stopped by its own faults (a value out of bounds, say) | the stop's reason, then **press start** | START, once the value is put right | already in the application; true as of HEAT's `heat-one-road` refile ** |
| a program that cannot start even on its own defaults (a broken `sim` folder, no memory; only with `--checks`) | the reason, then **restart the application** | a restart | already in the application |

\*\* **HEAT's refile (00:09 UTC, 1 Jan, by the lead)**, about a value that failed the bounds check:
- START with the value still in place: it is tried, stopped again, and the window says why and "press start".
- START with the value put right: it runs, over half its idle within 3 s.
- Writing the case found that, before the refile, START with the bad value left ended 6 times of 8 in "a fresh
  instance failed too ... restart the application", and then nothing started again. The cause: the bounds check's flag
  belongs to the program, not to an instance. Mended: a fresh instance is tried eight times, a quarter of a second
  apart.
- So this row is true as of HEAT's refile (for the values bake's push) and NOT before it.
- "restart the application" stays only for a program whose start fails eight times on its own defaults, which no
  value of a document can cause, and only in a build with checks.

**H2's answer (23:18 UTC)**, on what a frame can read of *why*:
- The simulator has no empty tank, no dead pump and no failed coil. So "no fuel" or "no spark" is never the cause,
  and the earlier pointer ("ENGINE shows the fuel and the spark") is gone: it would send you to look for something
  that cannot be there.
- Three groups can be backed up today: it hardly turns; it turns and gets no air; it is a cold diesel.
- Anything else is said as "it turns but does not fire", and nothing further. Too rich against too lean, burned gas
  crowding out the charge, and the spark's timing cannot be told apart before the first firing.
- A card of H2's, not built: one field with the last charge's reason. It would one day turn "does not fire" into a
  reason.
- H2's own count: of 166 builds, given a tap of START, only four extreme builds and a large diesel at -40 °C did not
  start.

## Where each is shown, and in what form (the lead, 22:49)

They are two places, in two voices:
- **IE-1's** are in a small box of their own, left of GEAR on the cockpit (its `GearSays`). They are two short lines,
  each starting with a capital: what happened, then what to do. "The engine did not start" / "Hold START until it
  runs".
- **Mine** are in the status line's place, under the frame's title (`FrameServices::engineSaid`). There the engine's
  stops are said already ("...: press start"), as one line without a capital, the parts joined by colons. "the
  engine is not starting: it turns but gets no air: the throttle, or the valves' lift".

Only one of the two is ever said, by the split above. But a person who meets both on two different days sees two
voices for one kind of thing. So here are mine in IE-1's form, for you to pick:

| situation | as one status line (as the stops are said now) | as IE-1's two lines (beside GEAR) |
|---|---|---|
| held past `crankMax`, turns, no air | the engine is not starting: it turns but gets no air: the throttle, or the valves' lift | **The engine turns but gets no air** / **Look at the throttle and the valves' lift** |
| a cold diesel, held past `crankMax` | the engine is not starting: too cold for a diesel: hold START longer | **Too cold for a diesel** / **Hold START longer** |
| held past `crankMax`, turns, never fires | the engine is not starting: it turns but does not fire | **The engine turns but does not fire** (one line: nothing can say why) |
| the starter does not turn it | the engine is not starting: the starter does not turn it: a lighter build, or the starter's dial | **The starter cannot turn the engine** / **Try a lighter build, or the starter's dial** |

If you pick IE-1's form, mine are shown in IE-1's box, beside GEAR. The status line keeps the engine's stops
alone.

## When there is less room

Each line has shorter forms for a narrow window. The longest that fits whole is shown:
- "the engine is not starting: it turns but gets no air", then "the engine is not starting";
- "the engine is not starting: too cold for a diesel", then "the engine is not starting";
- "the engine is not starting: it turns but does not fire", then "the engine is not starting";
- "the engine is not starting: the starter does not turn it", then "the engine is not starting".

## Not yet said by anyone

An engine that shows "running" at 0 rpm, or stalls just after it catches. H2's two fixes cure most of these. What is
left after them is not measured, so no words are proposed for it yet.

## When it lands

After IE-1's `ie1-gear-says` v3, which holds the case that the two are never both said. That v3 is re-stacked over
its truck work and not filed yet. Then mine, written against IE-1's code as it is then. Your word on these lines comes
first.
