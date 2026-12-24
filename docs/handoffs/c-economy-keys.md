# Economy without a bake (C, 24 Dec): `patches/c-economy-keys.patch`, NOT LANDED

**Refiled 24 Dec over the application's round** (FP's order: its 28, B's b-quality-reason-v4, a-fault-stop-cases-v2,
fp-followup, fp-true-stop-v2), off the gate: host and tests only. With FP's guard on `preparing`, the made define's
case, tsan and asan; B's small patch over it takes the QUALITY reason out (its case at QualityBakeTest.cpp:183 is red
by this patch until then).

The lead's ruling of 09:13 and form of 09:28, on N3's measures (`n3-economy.md`): a table is a function of the build,
not of the quality it is played at.

**For the owner:** choosing Economy no longer bakes anything. The first bake after an edit while on Economy starts 5 to
8 s later than on Full, while the bake prepares the engine's full-rate program, and the application takes about 65 MB
more while that bake runs. Both were measured on this container only, not on a slower machine.

## What it does

- **Keys.** `Sim::bakeHash`: the program's hash (sources, entry, module, defines) with only the engine's rate's define
  (`TEE_ENGINE_RATE_<rate>`) left out. The bake keys hold it. With no rate define it is `sourceHash`, so no shipped key
  moves and no bake window is needed. Any other define still moves the keys (a case).
- **A bake at Economy measures at Full.** The service compiles the same program without the rate's define when a job
  starts (`BakeStatus::preparing` meanwhile), bakes on one worker, and frees the program when idle. If it does not
  compile, the bake fails with its words and never bakes at 48 kHz instead. The tables are equal to the bit to a Full
  service's (a nightly case).

## Measured (this container; the 48 kHz player paced as an audio device, 512 frames, 10.67 ms a block)

| Player | Cores | Bake | Late blocks | Worst block | Preparing |
|---|---|---|---|---|---|
| V12, 0.3 throttle, 8,224 rpm, 120 s | 1 | none | 0 | 2.86 ms | - |
| the same | 1 | its bake | 0 | 2.98 ms | 8.0 s |
| the same | 2 | its bake | 0 | 3.09 ms | 6.4 s |
| economy four at idle, 120 s | 1 | its first bake (ready at 54 s) | 0 | 6.28 ms | 6.9 s |

Memory: one compiled program is about 84 MB; the bake beside an Economy player took the process from 133 to 198 MB at
peak. Not measured: a machine on which the player's own block nears its period (here it is 18 % of it).

## Words

`preparing`: "Preparing to bake" (U1's line, after this lands; FP owns the status line's forms). The QUALITY reason:
B's patch takes it out; a service made for a new program says "restarted: the simulator changed".
