# Every field of a build, written while the engine runs: does a block run over its time? (S1, 31 Dec)

**A tool, for anyone whose patch writes into a running engine: run it before you file** (the lead's word). It writes each number and switch of a build once, by itself and in the same moment as a size 30 % larger, and reads what a block costs. It found the cam dial's fault again in `s1-valves-in-place`'s first filing, and one nobody had seen in `v-cam-write` 9f57e7d4.

**How to run it** (some 3 minutes on four cores a simulator):

1. Copy `probes/s1-every-field-beside-a-size.cpp.txt` to a `.cpp`, and `probes/s1-build-a-probe.sh.txt` to a `.sh`, outside the tree.
2. From the root, with `build-dev` built: `bash s1-build-a-probe.sh /abs/probe.cpp /abs/out`.
3. Four at once, one a quarter: `for s in 0 1 2 3; do SH=$s TEE_CORE_SIM=/abs/your/sim /abs/out "[.pr]" > out.$s & done; wait`.

| Setting | What it does |
|---|---|
| `SH` | which quarter of the fields, 0 to 3 (needed) |
| `TEE_CORE_SIM` | the simulator to read; without it the tree's own |
| `B` | the build: `first` if not given; `cams/two-stage` is the other I ran |
| `ONLY` | one field, as `valve.inCentreB` (run all four quarters: one has it) |
| `SW=1` | the switches alone |

**How to read a line:** `over`: blocks of 512 samples, of 110, whose CPU time passed the 10.67 ms they last. `most`: the dearest. `built`: blocks in which a cam table nothing reads was built, that is, every table. First the field alone, then beside the size. **Any `over` but 0 is a finding.** A count of `built` far above the field's own is one, too.

**What it does not cover:** the tables and curves (the ECU's maps); each field takes one step, 15 % of its range or the next choice; the warm engine idles; the time is this machine's, so repeat a finding with the machine quiet. A pair of two fields without a size is not in it.

**Read so far** (459 fields, two engines): `s1-valves-in-place` over 1d41b0ad: none over. The same with the whole order over it: only `valve.inCentreB`, `exCentreB`, `inDurSeatB` and `exDurSeatB`, from `v-cam-write`.
