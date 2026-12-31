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
| START held on past `crankMax`, the engine turning the whole time, and it never fires | **the engine is not starting: it turns but never fires: ENGINE shows the fuel and the spark** * | the ENGINE page * | B |
| START pressed and the engine does not turn | **the engine is not starting: the starter does not turn it: a lighter build, or the starter's dial** | the build, or the starter | B |
| a gear in, the clutch up, START held | **No start with a gear in** / **Hold Left Shift, or N** | the clutch or neutral | IE-1 |
| the engine stopped by its own faults | the stop's reason, then **press start** or **restart the application** | START, or a restart | already in the application |

\* A placeholder. What the simulator can tell of *why* it never fired is H2's or D's to say: the fuel, the spark, the
air trapped. If it can tell nothing, the line ends "...it turns but never fires", and points nowhere it cannot back
up.

## Where each is shown, and in what form (the lead, 22:49)

They are two places, in two voices:
- **IE-1's** are in a small box of their own, left of GEAR on the cockpit (its `GearSays`). They are two short lines,
  each starting with a capital: what happened, then what to do. "The engine did not start" / "Hold START until it
  runs".
- **Mine** are in the status line's place, under the frame's title (`FrameServices::engineSaid`). There the engine's
  stops are said already ("...: press start"), as one line without a capital, the parts joined by colons. "the
  engine is not starting: it turns but never fires: ENGINE shows the fuel and the spark".

Only one of the two is ever said, by the split above. But a person who meets both on two different days sees two
voices for one kind of thing. So here are mine in IE-1's form, for you to pick:

| situation | as one status line (as the stops are said now) | as IE-1's two lines (beside GEAR) |
|---|---|---|
| held past `crankMax`, turns, never fires | the engine is not starting: it turns but never fires: ENGINE shows the fuel and the spark | **The engine turns but does not fire** / **ENGINE shows the fuel and the spark** |
| the starter does not turn it | the engine is not starting: the starter does not turn it: a lighter build, or the starter's dial | **The starter cannot turn the engine** / **Try a lighter build, or the starter's dial** |

If you pick IE-1's form, mine are shown in IE-1's box, beside GEAR. The status line keeps the engine's stops
alone. The second line's pointer to ENGINE stays a placeholder either way, until H2 answers.

## When there is less room

Each line has shorter forms for a narrow window. The longest that fits whole is shown:
- "the engine is not starting: it turns but never fires", then "the engine is not starting";
- "the engine is not starting: the starter does not turn it", then "the engine is not starting".

## Not yet said by anyone

An engine that shows "running" at 0 rpm, or stalls just after it catches. H2's two fixes cure most of these. What is
left after them is not measured, so no words are proposed for it yet.

## When it lands

After IE-1's `ie1-gear-says` v3, which holds the case that the two are never both said. That v3 is re-stacked over
its truck work and not filed yet. Then mine, written against IE-1's code as it is then. Your word on these lines comes
first.
