# The same engine at another moment through SimHost (C, 30 Dec): `patches/c-after-first.patch`

**Filed:** `patches/c-after-first.patch`, the file sha256
337b9a3af010d140a98f13f6e352f02cb5818be974188cecc803d511b9f84a21, ONE commit **772f1a17** over **8f971225**
(c-prepare-lock-v2, over the round's head 2ad8e81). It applies plainly after c-economy-keys-classes-v2 and
c-prepare-lock-v2, in that order.
- Its tier, run alone: passed 1091, failed 0, skipped 0 of 1091 (1496 s). Lint ok; the build has no warnings.
- tsan clean on its two cases and on the prepare race's case; asan clean on its two cases.

Why: X's ask for the judge, and the lead's order of 17:32. A seed through SimHost could only be written before the
first block (`LoadOptions::initial`), which gives another engine (heat-seeds.md, kind 3). Waiting on this: X's judge,
the gate's fourth form's count by moments, and every SimHost probe.

## What it does

- **`LoadOptions::afterFirst`** is written once into each new instance AFTER ITS FIRST CHUNK: the first call of the
  program's process for that instance. `process()` cuts a call longer than `maxBlock` into chunks; the write lands
  after the first, inside the call.
- Its paths are resolved to handles when the instance is made (`makeLive`, off the audio thread). They are written in
  `runChunk` with no lookup, lock or allocation. A path the program lacks is skipped.
- **`SimHost::readState(path, value)`** reads the live instance's state on the caller's thread. It is for an offline
  host, whose caller is its audio thread too, as cases and tools are.

## VER3's four questions (the lead's 18:10), answered and held

1. **Can the seed land before the configure that draws the biases?** No. The build's commands reach the instance in
   its first chunk, and its configure runs there; the write comes after that chunk.
   - Held at first calls of 512, 1, 300 and 1536 frames (the last cut into three chunks): with the seed after the
     first chunk, the biases of cylinders 1 to 4 are the plain run's to the bit.
   - The plain run's first two are HEAT's figures for `first`: -2.28 % and +0.67 %.
2. **Which instances are written?**
   - A fault's fresh instance is a new instance: it is written again with the same values (held on the stand-in).
     So a seeded run that the guard restarts starts from the same moment again.
   - A swap (a quality or structure change) writes none, as with `initial`. Its instance takes the live one's state
     or heat, so a judge that swaps builds mid-run goes on from wherever the stream stood.
   - The fading instance is an old one and was written long before.
3. **Where are the paths resolved?** Off the audio thread, in `makeLive`, as `hold`'s are.
4. **What does "first block" mean exactly?** The header says "after its first chunk".

## Cases

- **"simhost: afterFirst is written once, after the first block, and the audio thread allocates nothing for it"**
  (default tier, the stand-in):
  - a fresh host's first block is counted for allocations, with `afterFirst` and without: none;
  - the value is read back after it, and the program's own counting goes on from it (written once);
  - after a fault's fresh instance, it is written again.
- **"a seed after the first block keeps the engine's biases and changes its moment; one at load, another engine"**
  (the simulator; `first.json` over the default engine, as the application opens it):
  - with the seed after the first chunk, the biases are the plain run's;
  - `noise.rs` stands at the seed after a first call of one chunk;
  - the next second's sound differs from the plain run's;
  - with the seed in `initial`, the biases differ;
  - a path the program lacks is skipped.

## Broken by hand

| Break | Red at |
|---|---|
| the write moved before the first chunk | SimHostTest.cpp:507, :510; AfterFirstTest.cpp:89 (the biases moved, at all four first calls), :95 |
| written every chunk, not once | SimHostTest.cpp:510 |
| a fault's fresh instance left unwritten | SimHostTest.cpp:526 |

For X: `Scenario::seedAfterFirst(n)` goes over this, lent as before: `load.afterFirst.push_back({"noise.rs", n})`.
