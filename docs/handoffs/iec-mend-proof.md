# C's mend of the macOS red, proved against `ce7e9cf2` (IE-C)

*1 Jan 2027, 01:53 UTC; the soak's part 2 added at 02:10. The lead's ruling of 31 Dec, 23:34 and 23:35: the soak of run 53049823445 stands for the mended head only if (a) to (d) hold.*

`c-drop-bound` (50fa4dd6…) over `ce7e9cf2`: tree `ca8cbe6f`. Read by VER3: GO, 1 LOW that does not hold `main`.

- **(a) Held.** Outside `docs/` one file, `tests/host/EngineTest.cpp`, +8/-8. 4346 lines before and after; every changed line is between 3379 and 3405, every other line the same at its own number.
- **(b) Held.** Both trees built from clean in one folder, no compiler cache, exit 0, no warning. Of 65 programs and libraries 64 are the same by sha256; the other is `tee-host-tests`. Of 1149 objects 1148 are the same; the other is `EngineTest.cpp.o`. Sums: `data/iec-mend/`.
- **(c) Held.** Both entries whole, one at a time, nothing beside them, **on IE-C's machine and not on the soak's runner**:

| Entry | `ce7e9cf2` | mended | the soak on `ce7e9cf2` |
|---|---|---|---|
| `host.sim.economy.measure` | green, 120.9 s | green, 126.1 s | green, 123.8 s |
| `host.sim.nightly` (27 cases) | green, 1016 s | green, 977 s | green, 2336 s |

- **(d) Held.** Part 1 green (01:16), 144 entries; part 2 green (02:08), 145; 289 in all.

Free bytes: 27.2 GB before the build, 24.6 GB after the entries (the night's build stands aside beside it).

**Of `host.sim.nightly`'s 27 cases 24 are compiled from the changed object**, 3 are not (`ValidationTest.cpp` two, `PredictTest.cpp` one). `host.sim.economy.measure`'s one case is from it too. So (c) carries nearly the whole of both entries until the scheduled night runs them.

## The two entries' output, line by line

75 lines on each tree, compared as sets, since Catch2 shuffles the cases; 61 are the same to the letter, every torque, table and count of points among them. The 14 that differ:

- **9 differ in seconds or milliseconds alone:** the four builds' 48 against 96 kHz (their per cent of the peak and their engine time the same), the V12's cam bake (its 25 and 50 degrees the same), the verified reuse, the lowered bake, the preparing, the process's lingering.
- **1 is the machine's own:** the player beside busy threads, late blocks (0 in both) and percentiles; its count of blocks beside a bake, 2822 and 2827, is how long the bake took.
- **2 are the count of assertions** (81150 and 77505; 7438 and 8342): the cases assert inside loops that wait, so the count follows the waiting.
- **2 are one figure printed twice, the Economy player beside the bake,** and one part of it is not a plain time: "the compile 24.01 to 29.83 s" on `ce7e9cf2` here, "24.01 to 24.03" on the mended tree. **It is not the mend's: the soak on `ce7e9cf2` itself prints 24.01 to 24.03.** By reading, the case writes the compile's end at its first poll that does not say "preparing" (`playByTurns`), and the second service may not have said it yet at that poll. It asserts that one compile was started, and that held in all three. What it touches: where a late block would be said to have fallen. A finding for C, LOW.

## `host.sim.nightly` against the soak's own log (part 2 of run 53049823445, its kept `LastTest.log`)

62 lines each (the paths' heads, ctest's own lines and the count of assertions left out): **52 the same to the letter**, every torque, table and count of points among them. The 10 that differ:

- **9 in seconds alone:** the same nine as above. The four builds' per cent of the peak and engine time, and the V12's 25 and 50 degrees, are the same.
- **1 is the machine's own,** the player beside busy threads. On the soak's runner, with three entries beside it, 445 of 847 blocks were late beside 8 threads at our own priority, and 1306 of 2837 beside those, a bake and a compile; none were late alone or beside the threads lowered. Here none were late. The case prints these figures and does not judge them; B's soak read 5 late of 938 in the first.

**Where the entry's seconds went** (2336 s, against 1366 s in B's soak 52998804837; K's question). The same pieces took 1.2 to 1.5 times as long: the compile 8.8 for 7.2 s, the V12's cam bake 29.5 for 22.5, the verified reuse 17.9 for 12.0; the lowered bake beside busy processes 118 for 56. So its hour or its runner was slower. And the entry has 27 cases for 25: C's two new ones (one worker against several; the program kept) bake and compile, and the one taken out of it has its own entry. How much falls to each is not measured: the log holds no time a case.
