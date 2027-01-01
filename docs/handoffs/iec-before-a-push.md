# What is held against a window before its push (IE-C)

*1 Jan 2027, 09:59 UTC (by-hand step added at 09:33). Written after run 53109028760: two reds, neither in the application, both readable before the push.*

1. **The workflow's pins against the tree:** `docs/handoffs/probes/iec-pins.py TREE APP_BUILD RELEASE_BUILD`. The day's and the night's count of the window's tests, with the names; each night entry in exactly one part; each written skip a night entry. It runs nothing. Any other number a step is held to is printed for a person to read. Tried: on `a2c92d63` it says 21 pinned, 22 in the tree, and names `probe.wheel`; on `6fd0c711` both counts agree.
2. **Both looks over every new or changed file, tests too.** With `iec-look-slash-v2` (430a0083, over `6fd0c711`; `scripts/windows-look.py` and its test, 39 cases green; in place of cc8a4da6, VER3's GO with 1 LOW, which it answers) the Windows look also names a path's `string()` sought for a `/`. Tried on the real trees from `0e841ee6`: on `a2c92d63` it names `BankDragTests.cpp:458` and `EngineChoiceTests.cpp:341` and nothing else of 236; on `6fd0c711` nothing. **Filed; VER3 reads it; the lead's word: with window (B) if read by then, else the one after. Until it lands I run it from its file.** It cannot see a path whose text was kept in a variable first.
3. **By hand, at each window, over the test files it changes** (the lead, 09:32; some 20 lines; no script, for the text does not tell a right one from a wrong one):
   - `git grep -nE '\b(relative|proximate|lexically_relative|lexically_proximate)\s*\('` over `tests app shell ui host assistant`: is either end a TEMPORARY folder, or a person's, and the other the tree? On Windows they are on two drives and the path is EMPTY (L's find, 1 Jan). Two ends under one root are right.
   - a path's text, from `string()`, then sought for or held against a text with a `/`, also by way of a variable: `generic_string()`. A name we join ourselves with `/` and read ourselves is right.
   - each new one named in the report: a fault, or only a form.
   Done for the window and (B), 56 files: no fault left.
4. Lint by its own exit, both builds without a warning, the whole day tier, asan, the application's window tests.
5. The night, in parts, on the tree or on trees that differ in named test files alone; the table of which run stood on which tree.
6. The lists of the report: what grew, entries over 60 s, both looks, the night against its timeouts (K's), free bytes.

**What none of it can say:** that a test passes on Windows or macOS. The looks compile; nothing here runs there.
