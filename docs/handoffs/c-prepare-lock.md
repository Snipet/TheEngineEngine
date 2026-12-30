# SimHost::prepare and the host's own worker (C, 30 Dec): `patches/c-prepare-lock.patch`

**Filed:** `patches/c-prepare-lock.patch`, the file sha256 b12d02de42d83caacadc68770b12df8a8d23be40be8e3488f05795fa16a58c03 (commit e9fbd744), ONE commit over the round's head
**2ad8e81**. It is independent of the classes refile: it touches `host/src/SimHost.cpp`, `host/include/tee/SimHost.h`
and `tests/host/SimHostTest.cpp` alone, and applies before or after it. The lead's ruling of 12:27: its own small
patch with a case, before the gate's third form. Its tier, run alone: passed 1090, failed 0, skipped 0 of 1090 (1588 s). Lint ok; the build has no warnings.

## What was wrong

`SimHost::prepare` (a new rate or a longest block: the instance made afresh) ran outside `serviceMutex_`, while the
host's own worker ran `service()` under it every 4 ms. The worker reads `rate_` (the load verdict, the restart limit)
and the restart policy's counts, and it can hand in a fresh instance. At the same time, `prepare` wrote those and
swapped the live one. tsan found it on the read-back case: `SimHost.cpp:872` (`rate_` in prepare) against `:565`
(`service()`).

## The lead's three questions

1. **Does the application's own road call `prepare` on an attached host? YES, so a person meets it.**
   - `shell/player/SimAdapter.cpp:278–284`: when a compile lands, the adapter attaches the host and then prepares it,
     at each load.
   - `SimAdapter::prepare` (`:514`): at each opening of the audio device, on a host that is ready (attached).
   Both call it with the audio stopped, and with the host's worker running.
2. **Which cure, and why: `serviceMutex_` held over `prepare`'s whole body.** `service()`'s body is now
   `serviceLocked()`, called under the lock by both `service()` and `prepare()`.
   - It puts no lock where the audio can wait. The audio's thread never takes `serviceMutex_`: `process()` calls
     nothing that does (the only callers of `service()` are the worker, `takeLog()` and `prepare()`).
   - The one thread that now waits is the worker, for the length of a prepare. `prepare` is never run beside the
     audio (its contract: the audio stopped).
   - The lock order is unchanged: `serviceMutex_`, then `reasonMutex_` or `logMutex_`.
   - Not the other cure (the worker paused across `prepare`): that is a stop and a restart of the host's thread at
     every device opening, for the same exclusion.
3. **Its case, red under the tsan preset on today's code.** "prepare on a host whose worker runs: each rate taken,
   nothing raced" (SimHostTest.cpp, `[simhost]`, default tier, the stand-in program). A host with its worker on is
   prepared forty times at 96 and 48 kHz, with blocks played and the worker's `service()` between each.
   - Without the fix, tsan preset (`halt_on_error=1`): **RED**, exit 66, "data race": `prepare` at `SimHost.cpp:872`
     against `service()` at `:565`.
   - With it: green in three runs of three (45 assertions each).
   - The 28 `[simhost]` cases under tsan report no race. The one red there is
     "nothing on the audio thread allocates, and the host's own work in a block is small" (`[timing]`, host.timing's
     entry): its wall-time bound (the stand-in's mean 28.3 µs a block against 20) is broken by tsan's own slowness,
     not by a race.
   - In the plain build the case checks that every prepare leaves an instance at its rate and the engine running.
