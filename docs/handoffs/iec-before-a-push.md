# What is held against a window before its push (IE-C)

*1 Jan 2027, 09:30 UTC. Written after run 53109028760: two reds, neither in the application, both readable before the push.*

1. **The workflow's pins against the tree:** `docs/handoffs/probes/iec-pins.py TREE APP_BUILD RELEASE_BUILD`. The day's and the night's count of the window's tests, with the names; each night entry in exactly one part; each written skip a night entry. It runs nothing. Any other number a step is held to is printed for a person to read. Tried: on `a2c92d63` it says 21 pinned, 22 in the tree, and names `probe.wheel`; on `6fd0c711` both counts agree.
2. **Both looks over every new or changed file, tests too.** With `iec-look-slash` (cc8a4da6, over `6fd0c711`; `scripts/windows-look.py` and its test, 36 cases green) the Windows look also names a path's `string()` sought for a `/`. Tried on the real trees from `0e841ee6`: on `a2c92d63` it names `BankDragTests.cpp:458` and `EngineChoiceTests.cpp:341` and nothing else of 236; on `6fd0c711` nothing. **Filed; wants a reader and the lead's word. Until it lands I run it from its file.** It cannot see a path whose text was kept in a variable first.
3. Lint by its own exit, both builds without a warning, the whole day tier, asan, the application's window tests.
4. The night, in parts, on the tree or on trees that differ in named test files alone; the table of which run stood on which tree.
5. The lists of the report: what grew, entries over 60 s, both looks, the night against its timeouts (K's), free bytes.

**What none of it can say:** that a test passes on Windows or macOS. The looks compile; nothing here runs there.
