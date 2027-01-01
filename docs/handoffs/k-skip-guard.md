# The guard on the combos' skips, and the long run in two parts (the steward)

Written 31 Dec 2026, about 09:18 UTC by date -u. The base is the round's 33 as IE-C's page lists them (`docs/handoffs/iec-round.md`), each sum checked, by plain `git am` on 1d41b0ad: tree 14492904.

## The files

| File (`docs/handoffs/patches/`) | sha256 | `git patch-id --stable` | Tree after | State |
|---|---|---|---|---|
| k-skip-guard-v2.patch | `6d8598e557df168a40b013304e2a63211fb0f80358fa730b7ffbf37c228e3311` | `b3b879c3dd5ec9bc573a0d5c710157cff98e7f26` | 8b406ee3 | for VER3's word on the difference; replaces v1 |
| k-soak-two-parts-v3.patch | `2888c14cdc1e681ca633ad5f61f0f635d1a083ad37a4ce4e8e5a025037697bb9` | `d4eb3d2142c35fb05caa016ba891b5d44f3a6c94` | 32de1472 | HELD for the owner's word; AFTER the guard's v2 |

The earlier forms are replaced and should not land: k-skip-guard.patch (cb39920c), k-soak-two-parts.patch (c9b19f3b) and k-soak-two-parts-v2.patch (61507afd).

**The order:** the guard first, the split AFTER it. The guard lies on the round's 33 with or without the split: if the owner says no, the tail is v4, the lock and the guard in one job. The split laid on the 33 without the guard does not apply (build.yml:895, soak-summary.py:10). All three checked on a fresh tree from 1d41b0ad: the 33 give 14492904; with the guard, 8b406ee3; with the split after it, 32de1472. (My line of 09:12 said "beneath" the guard; it meant after, as VER3 found.)

The split's v3 (VER3's two lows): the warnings' step names each part's artifact, and `docs/testing.md` has a section on the two parts with the ruling that nobody asks for `[soak-all]` until the Mac's and Windows' long runs are dealt with.

## The guard: what changed in v2

- With `--skips`, a list that is missing, unreadable or names no entry is exit 3 and the job red, never a warning (VER3's low 1, the lead's ruling).
- A red ctest keeps its own exit when the skips are wrong as well: `rc` is set to 1 only when ctest's was 0.
- In the split, `--part <list>` keeps of the written skips those the part's list holds, so each part expects its own share (8 and 6 of the 14 with today's lists). The whole list must still name an entry; a part's list unreadable is exit 3.

## The Test step's own shell, run here

The step's `run:` text was taken out of the YAML as the runner gets it and run under `bash --noprofile --norc -eo pipefail`, as Actions does, in the guard's tree, with `ctest` stubbed to print a log and exit a code.

| Case | The step's exit | What it printed |
|---|---:|---|
| (a) 30 Dec's green log, ctest 0 | 0 | the summary's Skipped section |
| (b) a fifteenth skip, ctest 0 | 1 | the step's ::error:: and the script's, naming the entry |
| (c) the script made to fail otherwise (python3 exits 2), ctest 0 | 0 | "::warning::soak-summary.py did not run" |
| (d) ctest red (31 Dec's log, 8), the script 0 | 8 | the summary's Skipped section |
| (e) the list renamed away, ctest 0 | 1 | the ::error:: naming the list |
| (f) a fifteenth skip with ctest red 8 | 8 | the step's ::error:: and the script's |
| (g) the script failing otherwise with ctest red 8 | 8 | the warning |

## The two-part Test step's own shell, run here (split v3 over the guard's v2)

The same way: the step's `run:` text out of the YAML under `bash --noprofile --norc -eo pipefail`, in the tree 32de1472, with `ctest` stubbed (with `-N` it prints the round's real 275 names; otherwise a log and an exit code, and it notes its arguments). Each part's log is that part's share of my night on 1d41b0ad.

| Case | The step's exit | ctest run with | What it printed |
|---|---:|---|---|
| (a) part 1, ctest 8 | 8 | `--tests-from-file .../part-1.txt` | the check's line (275 = 137 + 138), the Skipped section |
| (b) part 2, ctest 8 | 8 | `.../part-2.txt` | the same |
| (c) part 1, the night with an entry in neither list | 1 | not run | ::error:: naming the entry |
| (d) part 2 with a fifteenth skip of its own, ctest 0 | 1 | `.../part-2.txt` | the script's ::error:: naming it, and the step's |
| (e) part 1, ctest 0 | 0 | `.../part-1.txt` | the check's line, the Skipped section |
| (f) no part (a single soak, the Mac's or Windows'), ctest 0 | 0 | no list | the Skipped section |

No case printed "::warning::soak-summary.py did not run".

## Not run

The workflow itself on GitHub, and the whole day tier on the guard's tree (IE-C's, at the end of the stack). VER3's lows 2 (an entry switched off by ctest's DISABLED) and 3 (the window's own nightly step, and the day's skips) are cards after the round, with the `[!mayfail]` card.
