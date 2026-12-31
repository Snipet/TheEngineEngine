# The guard on the combos' skips, and the long run in two parts (the steward)

Written 31 Dec 2026, about 09:18 UTC by date -u. The base is the round's 33 as IE-C's page lists them (`docs/handoffs/iec-round.md`), each sum checked, by plain `git am` on 1d41b0ad: tree 14492904.

## The files

| File (`docs/handoffs/patches/`) | sha256 | `git patch-id --stable` | Tree after | State |
|---|---|---|---|---|
| k-skip-guard-v2.patch | `6d8598e557df168a40b013304e2a63211fb0f80358fa730b7ffbf37c228e3311` | `b3b879c3dd5ec9bc573a0d5c710157cff98e7f26` | 8b406ee3 | for VER3's word on the difference; replaces v1 |
| k-soak-two-parts-v2.patch | `61507afd8fe332cd2149536bc11a82627ee3ef2a5b832a8524f9908c70a6e4cc` | `5e4aa4e1e8f6890cf51592bf197f0f0b154a0402` | 62e9ca2d | HELD for the owner's word; over the guard's v2 |

v1 of each (k-skip-guard.patch cb39920c, k-soak-two-parts.patch c9b19f3b) is replaced and should not land.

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

## Not run

The workflow itself on GitHub, and the whole day tier on the guard's tree (IE-C's, at the end of the stack). VER3's lows 2 (an entry switched off by ctest's DISABLED) and 3 (the window's own nightly step, and the day's skips) are cards after the round, with the `[!mayfail]` card.
