# The SimHost restart policy: the interface (C, 24 Dec)

The lead's ruling of 24 Dec (#69). This page is the interface the host gives, written before the patch so that the
application's part (FP's, over it) can be written against it. The patch is `docs/handoffs/patches/c-restart-policy.patch`
once filed (its sum on the integration queue); this page says nothing it does not do.

## The rule

- **One count over both paths.** A *fault* is either a guard trip (a block whose sample is not finite or beyond
  `LoadOptions::absurdLimit`; a bounds check; the loop budget) or the program's own `FLAG_FAULT` (tel.engine.flags & 4:
  it put a diverged engine at rest).
- A fault with **`quietSeconds` (5) or more of running** since the one before counts from 1 again.
- The **`faultsToStop`-th (3) in a row stops the engine**: no fresh instance made or cranked, the program not run,
  silence (a fade of 64 samples from the last one played), and **a frame that says it is stopped**: every block still
  publishes one, with `tel.engine.state` 0 (off) and `tel.engine.speed`, `torque` and `power` 0 (where the program has
  them); `tel.engine.flags` (FLAG_FAULT among them) and every other field as the last block left them. (Refile of 24 Dec,
  agreed with FP: the last running frame made the Driver take START for a stop, left the revs standing and had the
  assistant say "already running".)
- **Cleared by:**
  - **the driver's press of start**: `SimControls::ignition` rising to 2 (from 0 or 1) in `setControls`. It makes a fresh
    instance, cranked at its handover as after any restart, and ends the stop;
  - **an edit**: any `SimHost::set` or `setBytes` that is queued. It sets the count to 0 and **does not start** a stopped
    engine (the words say "press start");
  - **quietSeconds of running**: the count goes to 0 by itself (not while stopped: nothing runs).
- `faultsToStop = 0`: never stops, every fault restarts as before the policy.
- **One clock:** the quiet seconds and a guard trip's restart limit (4 a second) are both counted in the audio's own
  samples, so an offline run (tee-render, tee-fuzz, tee-validate), faster than real time, stops as the application does.

## What the host reports

| What | Where | Type | Says |
|---|---|---|---|
| stopped by faults | `SimHost::faultStopped()` | `bool` (any thread; an atomic) | true from the stop until the press of start |
| the same, with the telemetry | `HostStats::faultStopped` | `std::uint8_t` 0 / 1 | as above, with each published block |
| the count | `HostStats::faultsInARow` | `std::uint8_t` (at most 255) | the faults in a row now; 0 after an edit, a start, or quietSeconds of running |
| restarting | `HostStats::restarting` (as today) | `std::uint8_t` 0 / 1 | a fresh instance being cranked back to running; always 0 while stopped |
| silent, a fresh instance awaited | `HostStats::faulted` (as today) | `std::uint8_t` 0 / 1 | a guard trip's dead instance, until its fresh one arrives |
| the words | `SimHost::stopReason()` | `std::string` | below |
| the options | `LoadOptions::faultsToStop`, `quietSeconds` | `int` 3, `double` 5.0 | |

The two new `HostStats` bytes take two of its pad bytes: the struct is the same size and the other fields keep their
places.

**The state, in one place:** running (`faultStopped` 0, `restarting` 0, `faulted` 0); restarting (`restarting` 1, or
`faulted` 1 while the fresh instance is made); stopped by faults (`faultStopped` 1, and the frame's `tel.engine.state` 0).

## The words

Set once at the stop (by `service()`, which must be running: the application's worker or its own calls):

    stopped: the engine faulted 3 times in a row (<the last one's reason>): press start

The number is `faultsToStop`. The last one's reason, by its kind:

- a guard trip: `a sample not finite, or beyond 16 times full scale` (the number is `absurdLimit`, `%g`)
- a bounds check: `<module>::process failed a bounds check: <FMinus's message>`
- the loop budget: `<module>::process ran past its loop budget`
- `FLAG_FAULT`: `the simulator put a diverged engine at rest (FLAG_FAULT)`

They stay while stopped, and **are cleared** (stopReason() no longer begins `stopped: the engine faulted`) when the
start's fresh instance is made. Before the stop, a restart's words are as today ("the output guard refused a block: ...",
"the engine diverged and was restarted (N times since load) ..."). `SimAdapter::why()` hides only the latter; the stop's
words begin "stopped:" and are shown by it.

## The cases (`tests/host/SimHostTest.cpp`, tag `[policy]`) and what the application's side must not break

1. A NaN in the Spec (`setBytes` of `spec.sound.level`; every fresh instance trips on it) trips three times and
   stops: `faultStopped`, `faultsInARow == 3`, `guardTrips == 3`, `restarts == 2`, the words exactly as above, and the
   frame's state, speed and torque 0.
2. Stopped: 200 blocks silent, no restart, no crank, the words said once.
3. An edit while stopped clears the count and starts nothing (still stopped, still silent).
4. The driver's press of start: a fresh instance, `restarts + 1`, running (`tel.engine.state == 2`), sound, the words
   gone; the NaN again stops it again, said a second time.
5. Offline with no sleeps: three guard trips stop it, in under 100 blocks.
6. The stand-in made to say `FLAG_FAULT` on a pedal past 0.95 (the fixture below): two faults, then 5 s of running, count
   0; an edit clears the count; three in a row stop it, with `FLAG_FAULT`'s words; `faultsToStop = 0` never stops.

All six are the host's alone (a SimHost and its own `process`/`service`); the application's part breaks none of them
unless it changes `SimHost`, `HostStats` or the words. What it must keep: the start is a *rise* of the driver's ignition
to 2 (a key held at start through the stop does not clear it: the person lets go and presses again), and an edit is any
`set`/`setBytes` (the application's own writes of a build count: a bake's applied fields clear the count too).

## The fixture that makes a fault (for a run on today's tip)

The stand-in (`tests/host/fixtures/standin`, `standinFiles()`), its `engine.fm` with one line changed:

    tel.engine.flags = cut;                                         // as it is
    tel.engine.flags = ctl.throttle > 0.95f ? 4 : cut;              // FLAG_FAULT on a full pedal

compiled with `Sim::compileFiles(files, {}, error)`: a block whose controls have `throttle` 1.0 is one FLAG_FAULT. A
guard trip needs no edit of the program: `setBytes` a NaN into `spec.sound.level`.
