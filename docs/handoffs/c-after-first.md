# The same engine at another moment through SimHost (C, 30 Dec): `patches/c-after-first-v2.patch`

**Filed (v2, VER3's MEDIUM and LOW cured by words):** `patches/c-after-first-v2.patch`, the file sha256
81c6453958a35f350464544caf754b57be355a8a3875572bbe66c908aafee840, ONE commit **a54173e3** over **8f971225**
(c-prepare-lock-v2, over the round's head 2ad8e81). It applies plainly after c-economy-keys-classes-v2 and
c-prepare-lock-v2, in that order. v1 (`c-after-first.patch`, 337b9a3a…, 772f1a17) is superseded.
- v2 against v1: comment lines in `SimHost.h` only (8 in, 5 out; no code line moved). Lint ok; its two cases green
  again (28 and 133 assertions). v1's tier (passed 1091, failed 0, skipped 0 of 1091) and sanitizers stand for it.
- VER3's MEDIUM: a quality change carries the heat alone (`warmEngine()`'s paths), so its instance starts from the
  program's own stream: the seed is gone and the biases are drawn again. A reload that carries the state goes on
  from where the stream stood. Said in the header and below; nothing is written on a swap.
- VER3's LOW: a build sent BEFORE the first `process()` configures in the first chunk, under the seed. One sent
  after the first block configures after the seed and draws its biases from it: another engine (kind 3).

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
   its first chunk, and its configure runs there; the write comes after that chunk. This holds for a build sent
   before the first `process()`; one sent after the first block configures after the seed (VER3's LOW).
   - Held at first calls of 512, 1, 300 and 1536 frames (the last cut into three chunks): with the seed after the
     first chunk, the biases of cylinders 1 to 4 are the plain run's to the bit.
   - The plain run's first two are HEAT's figures for `first`: -2.28 % and +0.67 %.
2. **Which instances are written?**
   - A fault's fresh instance is a new instance: it is written again with the same values (held on the stand-in).
     So a seeded run that the guard restarts starts from the same moment again.
   - A swap writes none, as with `initial`. A reload that carries the state goes on from wherever the stream
     stood. A quality change carries the heat alone, so its instance starts from the program's own stream: the
     seed is gone after it (VER3's MEDIUM).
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
