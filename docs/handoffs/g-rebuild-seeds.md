# G: a rebuild's switches held over four engines, not one run; the load's flags read settled (`patches/g-rebuild-seeds.patch`)

**Status: FILED; VER-G GO, no condition (17:24Z); IN THE WINDOW AS FILED; THE LAST RUN READ** (30 Dec). The window's 24th: tests only, `tests/sim/exhaust/RebuildKindTest.cpp`
alone, one commit `fb16e2b2` over `g-three-pass-packed` (`3ac12a32`). The patch's sha256 is
`2c8964b0e651fb885b883763f30bebb5e7cd9872ab1b0fb1febc2402153e20dd`. It applies plainly on the window's 23 (head
`3f6dc183`; `sim` 42261eba as P's, `tests` 07a1898a with it). The last run on that tree (the day's tier, `[part-2]`,
the walk, the 45 switches) is going; its line comes here.

## Why

With HEAT's walls in double, three rows of `RebuildKindTest.cpp` went red with no history in them (HEAT's traces,
30 Dec 13:00Z; mine where I measured).
- **(a) The load case** read one flag while its pipe warmed through `Duct::wall()`'s threshold. `d[4]` of `v6-35-na`
  had `kap * 100` of 0.4997 alone against 0.5008 after the default, taken on a cached sound speed.
- **(b) and (c), the switch case's sound:** its floor was one run with the walls 0.3 K warmer. That understated the
  sound's own spread. A nudge of the walls is not an independent run either (HEAT: one random stream, the sharpest
  step on the same block).

## What it does

- **The load case** reads its flags with the heat settled, 0.2 s after a settle. There `d[4]` is at 0.534 on both
  routes, 6.8 % clear of the threshold.
- **The switch case, 45 switches:** each typed and built on four engines. The first is the application's
  (`reset(rate)`, then the build, as a fresh open draws it). The other three are other engines off the line (seeds
  `1 + 1000003k` written before the first block, HEAT's recipe, `docs/handoffs/heat-seeds.md`).
- **The bound:** the mean of typed over built within max(10 %, 4 sd / sqrt N) on rms and max(30 %, 4 sd / sqrt N) on
  the sharpest step. The sds are the engines' own spread on the tree before the walls, stated in the case. With N = 4
  every bound is 10 % and 30 %.
- **The one-run floor is gone.**
- **The hot vee runs with the dyno held at 1500 rpm.** At its idle it fails the bound against itself (built against
  built, 45 to 58 % of pairs: HEAT).
- **Three named transients, held ONE-SIDED at their own figures** (until now `first`'s two were printed and not held):
  - `first` mufKind 0 to 2: rms floor 0.861.
  - `first` bypass 0 to 1: the sharpest step's floor 0.195. That holds little: its own sd is 0.26, said so.
  - The switches into crossKind 2 (an X), from 0 and from 1, one transient for the kind of switch:
    - the hot vee, held: floor 0.82;
    - the four-cam V8 at idle: floor 0.891.

    Each floor lies under every one of its 24 engines on both trees, and the application's engine sits inside each
    (0.880 to 0.914). The cause is open (card below). The other 64 two-sided builds on `exhaust.model` 1 are not tried
    for it, and the case says so.

## What a green means, and what passes it (in the case's comment)

**A green means:** half a second after a rebuild, the heard level is within a tenth of the engine built so, some
0.9 dB, about the smallest step a person hears. The exceptions:

| row | within |
|---|---|
| the hot vee's switches into an X | 18 % |
| the four-cam's switches into an X | 11 % |
| `first` mufKind 0 to 2 | 14 % |

Settled, every row is within a tenth.

**What passes it, and what does not** (measured on the walls tree, the final form):

| break | what it does | reads |
|---|---|---|
| b9 | the exhaust's output 0.85 for a second | 15 rows red, 30 green (0.900 to 0.921): the heard sound carries the engine's other voices, so 15 % of the exhaust is 8 to 10 % at the listener |
| **b10, the filed break** | the exhaust's output 0.75 for a second | **red on 45 of 45** (0.687 to 0.858) |
| b8 | the fade's rise some 0.75 s for some 6 ms | red on 45 of 45 (0.488 to 0.714): a gross break of the whole rebuild |

My first b9 lasted half a second, not one: `fade()` runs twice a sample. That was my fault, found by a probe of
`exh.fadeG`. The figures above are b9 run again.

**The pack's breaks**, one mend out of the walls tree's `sim/` each, on the final binary:

| break | caught by |
|---|---|
| b2, the three-pass's chambers not packed by their law | `[part-2]` (2 of 252 flags), the load case (4 loads breaking the rule), the switches (flags in 2 rows), the walk (76 of 300), the rule (1 of 306) |
| b3, the main pipe's reset out | the load case (5 loads, 53 breaking the rule), the walk (36 of 300) |
| b4, the post pipe's reset out | the switches (flags in 2 rows). The walk is green: a miss of my prediction |
| b5, the link's unpack out | the switches (flags 3, settled 2, early 2), the walk (4 of 300) |
| b1, the tubes not unpacked | none, as predicted: no kind packs those slots. `[part-2]`, load, rule, walk and the 45 switches all green (read 18:08Z) |

## Measured on the walls tree (663d0269 with it), the final form

- The 45 switches: flags 0, settled 0, half a second on 0; 1341 s. The into-X rows: the hot vee 0.896 and 0.884, the
  four-cam 0.908 and 0.908.
- The load case: 0 of 306 and 0 of 12 pairs. The rule: 0 of 306. `[part-2]` and the walk: green (as the cases'
  earlier form; their code is unedited).
- **Cost:** the switch case is 360 runs, 1341 s here (five jobs on the machine), 928 s on a quieter one. Nightly only,
  as before; K has the figure for its budget.

## The application's engine by itself (the lead, 16:27Z and 16:29Z)

`first` mufKind 1 to 0 at twelve moments of the application's engine (the seed written after the first block, the
biases kept). The sharpest step half a second on has mean 1.022, sd 0.083, and 0 of 12 over 1.30; the application's
own draw is 0.930. So it is chance, not the played engine's step. The 1.344 I first gave was my harness's other
engine.

## Cards (on `g-rebuild-corner.md`), after the window

- **A switch into an X is a tenth quieter for half a second.** Its cause is open. It is not cold added parts (HEAT,
  by the code) and not the walls (HEAT, 36 engines paired). HEAT's lead: the engine still settling to its new exhaust.
- **The case could read the exhaust's own output,** where 15 % is 15 %.
- **A fade's rise twenty times too long passes every case:** nothing holds the rise.
- **The wall's shelves come in at a line as a pipe warms.** 26 to 28 ducts in 24 to 26 of the 306 builds stand
  within 1 % of the threshold.

## The window's tier with it

- On 2ad8e81 with P's twenty (14:53Z): 1097 passed, 2 failed, 0 skipped of 1099. The two are the keys
  (`host.sim.bakes`, `ui.build`), as on every `sim/` patch before its bake.
- **On the 23, with it (read 18:02Z; head 3f6dc183, `sim` 42261eba, `tests` 07a1898a):** 1098 passed, 2 failed, 0
  skipped of 1100. The two are the keys, the same pair (`host.sim.bakes`; `ui.build`'s `BakeTablesTests.cpp:90` and
  `:156`, "waiting to bake"), green with P's bake commit. Run 17:01Z to 17:43Z.
- On the same tree:
  - `[part-2]`: 57028 assertions in 14 cases, green;
  - the walk: 0 of 300, green;
  - the 45 switches: flags 0, settled 0, half a second on 0, green, 1102 s.

## VER-G's read (17:24Z, measured by VER-G on the 23, cited as VER-G's)

- GO, no condition. Unbroken: 45 of 45 green (0.875 to 1.009 half a second on). VER-G's own 0.75 break for a second:
  red on the 9 rows run (0.674 to 0.842). The link's unpack out: the walk and the switches red.
- The application's engine by itself, 13 draws a sense: the hot vee's least 0.849 for its 0.82, the four-cam's 0.902
  for its 0.891. None under.
- **LOW, for a next change: the case starts COLD** (no warm start written), where the application starts warm. Warm,
  the four-cam's least of 26 is 0.891, its floor itself, and the hot vee's dip is smaller (mean 0.95 to 0.97). So
  warm, the four-cam's floor would be a coin. Said here; a card (17:24Z): the case's runs warm, and its floors set again
  on a warm start.
