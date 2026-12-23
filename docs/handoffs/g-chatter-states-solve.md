# G: X-051's shipped-builds chatter case states the solve it guards: `g-chatter-states-solve.patch`

Card G, 23 Dec, on the lead's interrupt of 11:17. The patch is `docs/handoffs/patches/g-chatter-states-solve.patch`
(sha256 `5297f5c7c1f43748c8b511000c02c0f7604f43f235a560c3cda129fa06337ff8`): one commit, tests only, on the tip
`f2791b36` (sim `5a71fa80`). After `git am` there: tests `29609359`. File: `tests/sim/exhaust/ValveTest.cpp`.

## What was red, and why

`exhaust.the shipped boosted builds read no valve chatter on a start, a pull and a lug (X-051)` (ValveTest.cpp:451,
`[nightly]`). Its head says it guards the boosted builds "as built ... both valves converged". But
`g-valvesolve-default-0` (83c061ff, the third window) made the passes the default, and this case loads each build as
shipped. `g-valvesolve-default-0` stated `valveSolve 1` in the two cases at :366 and :408 and missed this one. That
miss is mine.

Since the third window landed it has been red on three of its nine builds, all on the passes (IE-X, the lead, VER-F;
reproduced here on the tip):

| build, drive | chatter | unfinished | floored |
|---|---|---|---|
| kei-660-triple-turbo, pull | 2 | 0 | 0 |
| straight-six-twin-turbo-30, pull | 0 | 0 | 20 |
| inline-five-turbo-rally, cold start | 0 | 0 | 10 |
| inline-five-turbo-rally, pull | 24 | 0 | 2354 |

Every other build and drive on the passes reads 0 / 0 / 0.

## The mend

- Each build now states `spec.exhaust.valveSolve 1` (the converged solve the case guards) and is judged as before:
  chatter, unfinished and floored all 0.
- What ships, the passes, is run beside it and PRINTED with its counts, not judged. No bound for the passes has been
  stated from nudged copies, and none is fitted to today's numbers. The case's head says the passes join as a check
  when the converged solve returns as the default.
- On this route the hidden field reaches the engine: `counts()` sets it on a Build attached to the host directly,
  with no save and load. The converged figures differ from the passes', so the field is shown to act.

## Measured on the tip, with the patch (wtS `cbc67965`)

- The case: all nine builds, by name, read chatter 0, unfinished 0, floored 0 converged, on the cold start, the pull
  and the lug (27 runs): turbo-four-20-gdi, kei-660-triple-turbo, straight-six-twin-turbo-30, three-cylinder-10-turbo,
  v6-35-twin-turbo-pickup, boxer-four-turbo-unequal, inline-five-turbo-rally, flat-plane-v8-39-twin-turbo,
  twin-turbo-hot-vee-v8-40. 405 assertions pass, in 3 min 33 s. The passes, printed beside: the four rows above.
- The exhaust's nightly entries on the tip, by name (label `^nightly$`, `-R '^exhaust'`): 11 of 11 pass, 11:34 Z:
  - `exhaust.random exhaust topologies changed while the engine runs, in full`: Passed (10 s)
  - `exhaust.every exhaust build plays, in full`: Passed (14 s)
  - `exhaust.every random topology is passive, in full`: Passed (31 s)
  - `exhaust.the exhaust port's walls cool the gas, in full`: Passed (25 s)
  - `exhaust.random topologies changed while running stay finite and bounded, in full`: Passed (40 s)
  - `exhaust.the dual X with stubs and valves soaks, in full`: Passed (35 s)
  - `exhaust.every packed pipe's pass is at or under unity, the sweep, in full`: Passed (50 s)
  - `exhaust.the turbine's housing: card F's machine on the builder's collectors, in full`: Passed (19 s)
  - `exhaust.the exhaust's heat settles on request, in full`: Passed (31 s)
  - `exhaust.model 1 at its defaults is model 0 in the engine, every layout, in full`: Passed (63 s)
  - `exhaust.the shipped boosted builds read no valve chatter on a start, a pull and a lug (X-051)`: Passed (215 s)
- Lint: ok (710 sources).

## Owed after filing

The inline five's pull on the passes, chatter 24 and floored 2354, is a hundred times the other two builds together.
I'm to look at what that build does under the shipped default and say here whether it is the same fault at a larger
size or something else.
