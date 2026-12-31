# B: "The engine is not starting": what is said already, what is left, the words proposed (a page first; no code)

*31 Dec 2026, 22:31 UTC by `date -u` (22:31:09). The lead's card, last of the application's round: an engine that
never catches says nothing. The words go in `FrameServices::engineSaid` (`app/Offline.cpp`, one lambda), after the
faults' stop (`stopForms`), which goes first (FP's `fp-stop.md`, sections 5 and 9). Each form is longest first and
ends with what to do or where to look; at 1100 px that is two lines of some 40 characters. Read first, as the lead
asked: `heat-one-road-v2`, IE-1's `ie1-gear-says(-v2)`, H2's `h2-starter-back-v2` and `h2-two-stroke-start`, and
D's `d-starter-own-clutch`. None of the five has landed (READ: their names are not in the tree).*

## HEAT's `heat-one-road-v2`, read first: it has no words

The patch changes `host/src/SimHost.cpp` alone, with a new `tests/host/OneRoadTest.cpp`. `makeLive` and the quality's
swap now start on the program's defaults and lay the build's Spec in after, so a build is one engine whichever way it
is opened. Its message says nothing of a bounds check, of "press start" or of a restart. It does not touch
`stopForms`, `why()`, `stopOf` or `engineSaid` (READ).

The lead's description is that a value that failed the bounds check no longer needs the application's restart: a
fresh instance starts on the defaults, the screen says "press start", and START runs it once the value is put right.
That may be what follows from the patch:
- `init` no longer meets the bad value, so the fresh instance is made;
- the value then fails in `process`;
- the restart policy's "stopped: the engine faulted N times in a row (...): press start" comes;
- `stopForms` words that already, and ends "press start".

That chain is INFERRED, not read in the patch, and no case in it shows START running the engine once the value is
put right. **For my words it changes nothing:** every road a bad value takes ends in a stop, and a stop is
`stopForms`'s, said before mine. Mine are only for an engine that has no stop to tell and still does not run.
`stopForms`'s "restart the application" forms stay in the code for the `--checks` road (`fp-true-stop`).

## What is said already, so not again

| where | the words | when |
|---|---|---|
| `stopForms` (`app/Offline.cpp`) | the stop's reason, then "...: press start" or "...: restart the application" | a fault stop (landed) |
| `Controls.cpp:294` (status line, 10 s) | "the engine did not start (Claude pressed start)" | Claude's press only (landed) |
| the valves page (`ValvesModel.cpp:261-265`) | "...THE ENGINE CANNOT START...", "...MAY NOT START...", "...MAY NOT START OR IDLE..." | a second exhaust event (IE-C's, landed) |
| IE-1's `GearSays` beside GEAR | "No start with a gear in" with "Hold Left Shift, or N" (or "Clutch down, or N"; "Press N, then START") | START held, engine off 0.5 s, a gear in, clutch up (filed, not landed) |
| IE-1's `GearSays` | "The engine did not start" with "Hold START until it runs" | START let go with the engine never running, the crank over 2 rad/s, nothing else said (filed, not landed) |
| the placeholder panel's lamp | "CRANKING" | while it cranks |

## What is left: what nobody says

1. **START held to the end, the crank turning, and it never catches**: no fuel, no spark, a build that cannot run.
   Today nothing is said. After IE-1, "Hold START until it runs" is said, which is wrong advice for an engine that
   was held and turned the whole time.
2. **START pressed and the crank does not turn** (under 2 rad/s: the starter too weak for the build, or its dial
   off). Nothing is said, even after IE-1.
3. **"Running" at 0 rpm, or a stall straight after the catch.** H2's two patches cure most of these (light twins, the
   kart). What is left of it is not named.

## The words proposed (for the lead and the owner; nothing written yet)

Each is only when no stop is said, and after IE-1's words where IE-1 speaks. The forms go longest first:

- **(1) held, turned, never caught:**
  - "the engine is not starting: it turns but never fires: ENGINE shows the fuel and the spark"
  - "the engine is not starting: it turns but never fires"
  - "the engine is not starting"
- **(2) does not turn:**
  - "the engine is not starting: the starter does not turn it: a lighter build, or the starter's dial"
  - "the engine is not starting: the starter does not turn it"
  - "the engine is not starting"
- **(3):** not proposed. H2's cures come first, and what is left after them is not yet measured.

"Where to look" is the open part. I do not yet know what the simulator can tell of why it never fired: fuel cut,
no spark, a valve. The ENGINE pointer is a placeholder until H2 or D says what telemetry tells it. If nothing can tell
it, the form ends "...never fires" and points nowhere false.

## Two things to settle before code

1. **With IE-1: which of us speaks when a start ended without a catch.** IE-1's "notCaught" fires for any start let
   go without running with the crank over 2 rad/s, my case (1) included. Proposed split:
   - IE-1's "Hold START until it runs" when START was let go before the starter's own end (the person let go early);
   - mine when the starter ran to its end, or START was held some seconds, and the crank turned without a catch.

   One of us must hold the other's condition out, and a case must hold that only one of the two is ever said.
   IE-1 has no address I can reach: through the lead.
2. **Its place in the order.** The queue (`integration-queue.md` 4497-4503, 4674) puts it last, after `fp-true-stop`
   (landed) and IE-C's line (landed). IE-1's words are in the next `sim` window, GO'd, not landed. Mine should come
   after IE-1's, so that the split above is written against code that is there.

## The cases it will have (when written)

Over the application's own panel (`tests/shell/app/`), with a build made not to run (its fuel cut, or no spark) and
one whose starter cannot turn it:
- the form that fits at 1100;
- nothing of mine while a stop is said;
- nothing of mine once it runs;
- never both IE-1's "Hold START until it runs" and mine;
- the assistant's `waitingOn` or `get_status` saying the same.

Each with its break.
