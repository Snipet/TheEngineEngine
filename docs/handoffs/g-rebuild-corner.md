# G: the exhaust's rebuild under its fade: a front and a hole at every edit that rebuilds (predictions, no code)

Card G, 24 Dec 11:13Z. Predictions only, by the lead's ruling of 09:45Z: the code waits for X's word on whether the
corner is heard. Measured so far: `g-leave-layout.md`, "The rebuild's own corner". Scratch: G's `duct/predictions.md`,
`duct/rc-wtGd.txt`.

## What it is today (measured, `first`, a warm idle, `exhaust.crossD` 0.05 on a one-sided build)

A change of the builder's signature (`Exhaust::sig`) is made under the exhaust's fade (`Exhaust::fade`, `apply`): the
fade down (6 ms), the new system built with every pipe at rest (`XBuild::build`), the fade up (12 ms). Two things are
heard, if anything is:

- **A hole:** the loudest sample per millisecond falls to 0.03 to 0.05 of the engine left alone from 10 to 18 ms after
  the write. Over the fade's quiet, and then the fade comes up over a system that has nothing in it yet.
- **A front:** the new system's first wave reaches the open end as a step at 18.8 ms (0.0006 to 0.0096 in two
  samples): the sharpest corner 32 times the engine's own. Its moment follows the pipes' length (2 m main pipe: 879
  samples after the write; 4 m: 1140), so the fade cannot be timed to hide it on every build.

The roadster's front is about 1 times its own corner, the economy four's about 5. It is the newer exhaust only
(model 0 has no rebuild of this kind: its fields are not read).

## The edits that rebuild, and whether the graph is the same

"The same graph": the same pipes in the same junctions and ends, slot for slot, in the system as built (the network's
own structure: `XNet`'s ducts in use, each junction's branches and each end's pipe). `Exhaust::sig` cannot be the
test: it says a rebuild is wanted, not what changes. The test would compare the structure built against the one
playing.

| edit (a field changing what `sig` reads) | the graph |
|---|---|
| a bore leaving or returning to the layout's: `primD colD mainD crossD resD bypassD tailD` | the same: areas only |
| a length leaving or returning to the layout's: `primLen colLen mainLen mufLen tailLen` | the same pipes, other delays |
| `mufSize` leaving -1 | the same pipes, other sizes |
| `crossD` on a one-sided build, `bypassD` with no bypass, `resD` with no resonator | the same, to the bit |
| `primStepAt` across 0.01 (a stepped primary on or off) | another: a pipe more or fewer a port |
| `colVol` across 0 (a log manifold's chamber) | another |
| `primaryTo`, `collectorTo`, `sides`, `exitAt`, `tips` | another (or the same when the value names the layout's own) |
| `converter`, `resonator`, `mufKind`, `bypass`, `crossKind`, `crossAt` | another |
| `exhaust.model` 0 to 1, a turbo implying the builder | another: a model's switch |

## The forms, and what each is predicted to do

1. **Carry the waves (the same graph):** at the quiet, each pipe's travelling waves are copied into the new one, the
   delays resampled where a length changed. Predicted: the front gone (the new system is never empty), the corner
   under 3 times the engine's own; the hole stays (the fade still dips), its least level as today. (The exhaust flap, `flapKind`, is not in the signature: it does not rebuild.)
2. **Fill the new pipes with the running flow (another graph):** the new system settled to the engine's mean flow
   before the fade comes up. Predicted: the front smaller, not gone (the waves still start at the ports); the hole as
   today. I am least sure of this one.
3. **Run the new system ahead, and cross over (either):** the new system built at the edit and played silently beside
   the old one for the longest path's travel time plus its settling (some 30 to 60 ms), then a crossfade from the old
   to the new over 12 ms, with no fade down at all. Predicted: no front (it has passed before the new is heard) and no
   hole (the least level over the 0.1 s after the edit at least 0.7 of the engine left alone); the cost: two systems
   for those 30 to 60 ms, about twice the exhaust's work a sample in them (to be measured: instructions a sample, as
   for `g-junction-step`).

**My recommendation, if X hears it:** form 3. It covers every row of the table with one rule, and the lead's warning
(N1's carry has a hole of its own, 0.07 of the level for a tenth of a second) is the case form 1 does not mend.

## The bounds I would hold (stated now)

- **The front:** the sharpest corner from the edit to 0.5 s after, under 3 times the same start left alone.
- **The hole:** the least level (rms over 5 ms windows) in the 0.1 s after the edit, at least 0.5 of the same windows
  left alone. Today's rebuild fails both on `first` (32; the hole by the loudest sample a millisecond about 0.04, its rms over
  5 ms not yet read).
- On `first`, the roadster and the economy four, for every row of the table that the three can make. At rest to the
  bit (the census), model 0 untouched (`ref.*` whole), the fuzz and `[guard]`.
