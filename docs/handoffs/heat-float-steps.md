# Slow states that stuck in `float` (HEAT, 24 Dec 2026, from 20:55 UTC; the lead's card, on VER's sweep)

VER's page: `ver-float-steps.md`. A `float` stepped by less than half its own step does not move. This page: the mend, its cases, what it moves, what is left, and a proposal on a stopped engine.

**Two commits, because one can land and one must wait:**

| commit | what | state |
|---|---|---|
| 1 | the nitrous bottle, the intercooler's core, the tyre's tread | **FILED:** `patches/heat-slow-states.patch`, sha256 45c99905a909838e05543c0b7e9b62b1894dbbbb452d55d92c5f7d55a46309c3 |
| 2 | the exhaust pipes' walls, both exhausts | made, not filed: goes over `d-car-speed.patch`, whose way of making the nulls' reference it needs as a list |

## The mend: a `double`, each time

The arithmetic of every step is as it was; only the sum is kept in double. Why not a slower pace with the heat gathered between (as `core/heat.fm` does at 20 ms): that moves the dead band and does not close it, and changes when the state is read. The cost is one double add:

| state | stepped | where |
|---|---|---|
| the walls (7 and 5) | every 16 samples | `exhaust/heat2.fm`, `exhaust/exhaust.fm` |
| the core | every 16 | `boost/machine.fm` |
| the tread | every 16 | `vehicle/tyre.fm` (its `u`, one line up, was a double already for this reason) |
| the bottle | every sample, only while it flows | `boost/machine.fm` |

**The audio's cost:** none seen. Five runs a tree of 30 s at 3000 rpm: the runs of one tree differ by up to half, the fastest of each tree by at most 3 %, in no order.

## The cases, bounds stated before the run

| case | bound | tip | mend |
|---|---|---|---|
| walls set 5 K under their rest, a minute at the control's step against steps of 0.1 s | 0.05 K, where 0.2 K and more is due | 0.000 of 0.75 to 1.47 K | within 0.001 |
| bottle against what flowed, 4 s | 1 % | 30 kW: 0 of 0.056 kg; 60 kW: 163 %; 112 kW: 87 % | exact |
| core 2 K warm in still air, 20 s | 0.04 K | 2.000 K, 0.822 due | 0.822 |
| tread 8 K warm at rest, a minute, ten compounds | 0.08 K | nine stay 8.000, one 6.103 for 3.253 | all as due |

## The walls: how far, and what it does to the sound

A cold start and 25 minutes of idle, `float` short of double at the end, K (one run each):

| build | header | collector | main | muffler | tail | the tail's gas, cents flat |
|---|---|---|---|---|---|---|
| economy four | 19.1 | 13.9 | 32.8 | 18.4 | 18.7 | 51 |
| V12 | 19.7 | 13.9 | 29.3 | 28.8 | 20.4 | 59 |
| 5.7 V8 | 17.9 | 10.4 | 24.4 | 29.9 | 18.3 | 46 |
| older exhaust, `v8.json` | 10.8 | 6.9 | 22.1 | 27.7 | 17.7 | 43 |
| older exhaust, `combo/small-four` | 10.2 | 7.1 | 22.1 | 28.1 | 18.5 | 49 |

- The economy four's are VER's figures to 0.1 K, by another probe.
- The cents are from the gas's temperature (the speed of sound goes as its root), not from a recording. The header's gas is 3 to 15 cents flat.
- **In the first ten seconds** the walls differ by 0.7 K at most, and the gas by 1 cent on the new exhaust, 8 on the older small four, whose idle itself wandered.

## Why the walls wait

- **`exhaust.engine-1`**: the new exhaust laid out as the reference is the older one's sound to the bit. The new walls alone break it. Both together: identical again.
- **`exhaust.harness`**: the builder against `refexhaust.fm`, the tests' copy of the reference's exhaust. With commit 2: 28 of 29 cases; five readings at -48 to -60 dB for a bound of -60. With the same three lines in a scratch copy of `refexhaust.fm`: **identical in all 26**. That copy was put back and is in no commit.
- The nulls of the older exhaust against `sim/ref`: not run yet with commit 2.
- **What `refexhaust.fm` is: ours, so it is edited, with the reason in its head.** It is "a test's copy, card G" of a part of the original's `engine.fm`, in no `SEED.tsv`, and it already differs on purpose (the carved ducts, `settle()`, the parts left out). G's word is wanted on that too.
- **`sim/ref` is not touched:** its change is `tests/sim/ref-exhaust-walls.patch`, applied to D's copy in the build tree.

## Commit 1's own checks (581080b5 over `s1-guard-bounds` 04e6dd49; `sim/` 300f5170, `tests/` 822ce8af)

- Build: no warning. Lint: ok, 731 sources.
- **The whole tier: 1053 passed, 1 failed, 0 skipped of 1054.** The one: `host.sim.bakes`, the tables' keys, by design.
- Nightly fuzz and guard entries 8 of 8; the core package's `[guard]` 11 of 11.
- Applies after `heat-coolant`, `d-neutral-paddle`, `h2-idle-law` and `d-car-speed`, in that order, without a conflict (not built so).

**An earlier red, not this patch's:** without the guard's patch the nightly fuzz fails shards 100 to 149 and 200 to 249, on the untouched tip as with mine.

## What moves

All four states together: **111 of 306** builds in the census: the 83 on the new exhaust and 28 more with an intercooler. **Commit 1 alone: 58**, each with an intercooler, 14 of them archetypes.

**The tables, for P:** a bake settles the walls and the core by the heat's own large steps (`heatSettle`, 3 s a step), which never stuck. So I expect little from this; not measured.

## Left, on purpose

- **The exhaust port's wall** (`exhaust.fm:874`): 0.4 to 0.8 K, on gas hundreds of kelvin hotter.
- **The rattle filters** (`gears.fm:264`, `bike.fm:140`): some 0.1 rad/s, by VER's reading and mine.
- **My own coolant** (`core/heat.fm`), gathered over 20 ms: it stands within some 0.7 K of its rest, and 1.7 K with `heat-coolant`'s larger block. By reading; only near the air's temperature, where nobody runs.
- `vehicle.fm:1060` (`float won`), the rotor and the long ledgers: VER's page, not mine here.

## A stopped engine: a proposal, nothing built

**Now:** seconds after the key, once the room is quiet, nothing is stepped (`Engine::audible()`, `engine.fm:2317`). Every temperature stands. An engine stopped for an hour starts as hot as it stopped.

**What a restart should find:** each temperature moved by the time that passed, in one step as it wakes. The laws are there already, and all are plain decays once nothing burns:

| state | towards | in |
|---|---|---|
| coolant | the air | 5.7 V8: some 21 minutes, 52 with `heat-coolant` |
| oil, chamber walls | the coolant | 4 and 2 minutes |
| pipes | the air | 3 to 8 minutes |
| core, tread | the air | 22 s; 2 minutes |

By these laws a warm 5.7 V8 in 15 C air restarts, after ten minutes, at some 338 K (354 with `heat-coolant`); after an hour at 293 (313): with its cold idle, as it should. Whether 21 or 52 minutes is right for a real car standing is not sourced here.

**What it would take:**
1. A count of the samples asked for while silent, in `Engine::process` (it is called then, and returns silence). One whole number.
2. At the wake, one function a package: `rest(seconds)`. The coolant first, since the oil and walls follow it. The pipes by their own `soak()` with no flow, in large steps, as a configure does today inside the same call.
3. Three rulings: whether time with the application closed counts (I would say no: it starts warm by its own setting); whether a held warm engine (the dyno, the bakes) is left alone (yes); and that a test which stops, waits in silence and starts again will move.

**Its worth:** a hot restart after a pause sounds hot for a pause of any length now. Small beside the walls, and it can wait.
