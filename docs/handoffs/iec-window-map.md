# The next `sim` window laid by trial over `ce7e9cf2` (IE-C)

*Rewritten 31 Dec 2026, 23:28 UTC; the map of 22:48 (18 files) is in this file's history. A trial: nothing here is laid for a push. The order and the files are P's page's ([p-next-sim-window.md](p-next-sim-window.md)).*

P's 22 files lie by plain `git am` in the page's order, but for `h2-starter-back-v2`, which lies by a three-way merge until its `-v3` is filed. Tree `94fc8413`, `sim` `0f9dbafd`, each of P's `sim` hashes met on the way. With `ie3-layout-6` (a924afc6) at P's 20a, before the wall: tree `310381b6`, IE-3's own; `sim` the same.

## Measured on the 22 (tree `94fc8413`)

- Build exit 0, no warning. Lint ok, 796 sources.
- Day tier: 1149 of 1150 in 1792 s. The one red is `host.sim.bakes`, for want of P's keys.
- Night: 322 entries, 289 before; 33 new, none gone. **Not run.**
- Not run: asan. The looks run on the tree with `ie3-layout-6`.
- Disk: 12.4 GB free at 23:19:55 (during the run), 27.4 GB at its end.

### What grew (against `54919a92`'s tier here; the median entry 1.05)

| Entry | s before | s now | Why |
|---|---|---|---|
| `ui.build` | 28.8 | 191.6 | **The missing keys.** Its case `ui.build.bake.stale` says "baked here in 158 s" and took 157.6 s of the entry; without it the entry is 34.0 s. With P's keys the bake should be read, not made |
| `exhaust.engine-1` | 40.1 | 73.9 | A new case of G's stated lengths, "every stated exhaust length is heard the same loaded alone and loaded after another build": 30.0 s. The rest is 43.9 s |
| valvetrain.integrated-5 |  | 56.5 | new |
| valvetrain.integrated-4 |  | 56.2 | new |
| core: engines opened live, one process |  | 32.0 | new |
| vehicle.clutch.reverse |  | 27.8 | new |
| vehicle.clutch.word |  | 27.2 | new |
| ref.null: a car switched off in gear and started again, on the paddles and by the shifter |  | 22.9 | new |
| ui.build.car.slip |  | 20.1 | new |

P measured the same on round A's tree: `ui.build` 38.2 s with keys that match, 159.8 s with stale ones (P's page, b3fdb065). On this window's own tree it is timed when P's keys are baked.

## With `ie3-layout-6` (the 23, tree `310381b6`)

- Build exit 0, no warning. Lint ok, 799 sources. Night: the same 322 names.
- `ui.` day entries: 506 of 506 in 190 s. The rest of the day tier was not run again (`sim` is the same).
- Windows look from `ce7e9cf2`: 221 sources read, 0 found, 2 passed over (Linux's by their own word), 0 not read. Not seen: Microsoft's headers, clang-cl's flags, the link, the running.
- Mac look: 221 read, 0 found, 0 not read; `tests/host/EngineTest.cpp` read but for its `__APPLE__` branch. Not seen: Apple's SDK and clang, arm64, Objective-C++, the link, the running.

## With `d-truck-sounds-words` too (the 24, tree `0c8c40ac`)

fdbd7a77, plain at P's 5a; `sim` the same as without it at each of the 19 commits after it. It differs from the 23 in a comment of `TruckSoundsTest.cpp`. Not built yet: with the next file that joins.

### The night's 33 new entries, for K's deal (names as ctest prints them; no weights yet)

```
core: geometry in place: a bore typed to the field's largest: the older exhaust, 170 mm and the roadster
core: geometry in place: a larger bore at idle steps no more than its null, at twenty moments
core: geometry in place: a size written with any field of a build, the even ones
core: geometry in place: a size written with any field of a build, the odd ones
core: geometry in place: any moment: first's bore typed to 170 mm
core: geometry in place: any moment: first's bore typed to 170 mm on the older exhaust
core: geometry in place: any moment: first's bore typed to 250 mm
core: geometry in place: any moment: first's bore typed to 250 mm on the older exhaust
core: geometry in place: any moment: first's stroke typed to 250 mm
core: geometry in place: any moment: the default V8 typed to 20 litres
core: geometry in place: any moment: the hot vee's bore typed to 250 mm
core: geometry in place: any moment: the small four typed to 20 litres
core: geometry in place: each size a build states stays as stated while its bore moves
exhaust.an idling engine does not tick as its exhaust's gas drifts
exhaust.nightly: a bore moved on a warm engine is not heard as a tick, row 1 of 13
exhaust.nightly: a bore moved on a warm engine is not heard as a tick, row 10 of 13
exhaust.nightly: a bore moved on a warm engine is not heard as a tick, row 11 of 13
exhaust.nightly: a bore moved on a warm engine is not heard as a tick, row 12 of 13
exhaust.nightly: a bore moved on a warm engine is not heard as a tick, row 13 of 13
exhaust.nightly: a bore moved on a warm engine is not heard as a tick, row 2 of 13
exhaust.nightly: a bore moved on a warm engine is not heard as a tick, row 3 of 13
exhaust.nightly: a bore moved on a warm engine is not heard as a tick, row 4 of 13
exhaust.nightly: a bore moved on a warm engine is not heard as a tick, row 5 of 13
exhaust.nightly: a bore moved on a warm engine is not heard as a tick, row 6 of 13
exhaust.nightly: a bore moved on a warm engine is not heard as a tick, row 7 of 13
exhaust.nightly: a bore moved on a warm engine is not heard as a tick, row 8 of 13
exhaust.nightly: a bore moved on a warm engine is not heard as a tick, row 9 of 13
exhaust.nightly: a bore moved on a warm engine is not heard as a tick, the train (+70 % by the wheel)
exhaust.nightly: after a typed bore the pipes arrive at the law's length, the cap's and the older exhaust's
vehicle.clutch.reverse.nightly
vehicle.clutch.trucks.nightly
vehicle.clutch.word.nightly
vehicle.clutch.word.reference.nightly
```

## The commits, in order

```
4ee04f45 vehicle: the clutch in a word for the frame, and why a shift was refused
1206c47b vehicle: a box that works its own clutch starts with a gear in, and the frame is told when the starter is held off
6e9f2d45 listen: a truck's own sounds are heard by the older listener too, and its brakes are taken as they stand
780fa130 vehicle: reverse stays in until another gear is asked for, on every box
d5f5d9e0 tests: vehicle: the clutch's entries cut to seconds by day and to under ten minutes by night; the word on warm engines
dd6572df ecu: the starter helps a light engine again for half a second after it lets go
bc4b6ad9 tests: the starter's help: three breaks no case held, and the README's call
e32b133d ecu: the starter's help after the catch reaches a two-stroke too
ec1d699b valvetrain: a size on its way in the running engine refills the valves' areas; the cams and their tables are built where it lands
73567c99 ecu: with the pedal up near the idle the cams' maps are read at no more than a throttled engine's load
ff1557f0 valvetrain: a cam written far in one step no longer stops an idling engine
385a9fa2 engine: the pipes' ramps bounded in rate, not time; an intake size set back to 0 is the derived one again
dc728212 tests: exhaust: the law's rows on the application's engine and four of its moments, held by the third worst of twenty; the way back's rate; the train; each row's own break
90d6d505 exhaust: a build that states a pipe's length starts its steepening lines for a new pipe's 4 samples
26148a7f tests: exhaust: a stated muffler or tail length loaded after the single is heard as loaded alone
2521c3e9 tests: the second lobe's case reads nine speeds about 4500 rpm and bounds each check's mean by its own spread
43b8c8ae engine: a size typed on a running engine grows by its rate, its throttle and plenum with it
d7e272c5 ecu: a stopped engine's redline and idle are what its limiter and dials say
3aa7ef19 engine: another engine opened over a running one comes in as one that idles
4ad2499f engine: after a fault none of the engine's own means and totals stays not a number
bc8f4790 ui: the rev bar shows a slipping clutch: the revs it loses, hatched, with the words
6b39a130 tests: ui: the slipping clutch on the rev bar with a warm engine, with the V8 and the V12
aae29908 exhaust: a pipe's wall remade as its gas drifts carries the wave on (no tick at the idle)
```
