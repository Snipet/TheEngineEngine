# d-switch-blocks: does a model switched while the engine runs hang on the host's block? (card D, 1 Jan; LOW): A PAGE, NO FILE. For HEAT and the lead

**One sentence for the owner:** a turbo (`boost.model`) turned on in a running engine plays its first moment, one call of the sound card (10 ms or so), with a turbo that is not yet sized; nobody
hears it, and window (B) ends it.

## MEASURED

Cold start, idle, the switch turned over at 2.05 s, 2 s more; calls of 64 samples against 512 and 4096, left channel, to the bit. Eleven switches (valve, intake, boost, exhaust, fuel, ecu, car,
voices, sound `.model`; `engine.wallHeat`, `engine.cycle`), each way, on twelve builds (first, truck-15l-six, v8, the hot vee, diesel-v8-truck, v6-35-na, the rally five, awd-turbo-six, the
superbike, the common-rail two-litre, the high-rev six, the big block): 528 pairs a tree.

| tree (`sim`, every hash as P's page has it) | pairs that differ |
|---|---|
| the window, faccf7a1 | **12: `boost.model` turned ON, on the six with a turbo fitted,** both block sizes; nothing else |
| window (B) with `heat-switch-keeps-v2` and `heat-angle-glide`, b4435b58 | **0** |

- **The cause, shown by a cure:** the fade makes the switch (`applyModels`, in `configure()`) and moves the section's rev; but the boost machine is sized from the Spec in `readSpec()`, which runs
  once a host's call, before. So for the rest of that call the machine runs as it was. With the boost part of `readSpec()` asked again after the fade's `configure()`: 264 pairs of 264 the same (on my
  stack, c9aec5a3).
- **`remodel()` cures it by itself:** it makes the switches and then reads the Spec again. HEAT's `[flip]` cases play one block size and could not show it.
- **What is heard today:** on the six, warm, at idle and at 0.4 of the pedal, in calls of 512 and 4096, today's against the cured: the level in steps of 50 ms the same within 0.1 dB on 20 runs of 24; on
  `first` and the hot vee at idle up to 2.7 dB in a single step, either way, as the idle's own firings fall elsewhere; the speed within 32 rpm at 6900 and within 3 at idle. No ear.
- **How long it differs:** to the end of the run: an engine's turns are never the same again after one sample's difference. Not a fault that grows.
- On an engine that has died (the rotary-4, 1.2 s after) the last 1e-4 of its tail is cut at a call's end: seen, harmless, not counted here.

**A case that holds it: HEAT's to add in (B),** in its `[flip]` cases: `boost.model` turned on in a running `truck-15l-six`, calls of 64 and 4096, the same to the bit: red on faccf7a1. A lend is not needed:
`probes/d-flip-block.cpp.txt` is the probe. G's third case (below) may be the same one.

## G's draft on window (B): the third call (g-pipe-mean-v2-DRAFT fb28c71d over b4435b58)

| `valveLaws()` asked | pairs of 528 that differ |
|---|---|
| the draft as it is: in `readSpec()` alone | **168**: every one of the six turbo builds: most from the first 32 ms of the START; the two big diesels' at the switch on, and from the start where it is turned off |
| `readSpec()` and the end of `configure()` (my first condition) | **4**: `boost.model` turned on, on truck-15l-six and diesel-v8-truck |
| and the last line of `remodel()` | **0** |

The change over the draft on (B)'s tree: `probes/d-valve-laws-b.diff.txt`; it takes the place of `d-valve-laws.diff.txt`, which is for a tree without `remodel()`.
