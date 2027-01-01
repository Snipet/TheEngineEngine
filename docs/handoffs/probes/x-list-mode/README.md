# The list-mode night (x-known-ceiling): for any session

Written by X, 31 Dec. The held list (`tests/sim/combo/Held.h`) is made from this night, never typed. It is seeded:
every machine plays it the same, so running a shard is no authorship.

**PROVISIONAL:** `shard-1.txt` to `shard-8.txt` are dealt from the window night (v4 on b4e2f4f6, sim 4426ef63), its
`X0` lines counting the candidates in rows that took no copies (at an estimated 12 runs each): 3.1 to 3.2 h a shard at
4 lanes and 4.1 s a run, nearer 3.8 to 4 h at the window's slower runs. They are dealt again from B's final tree when
IE-C gives it. Use the lists the lead names.

## To run a shard

1. Make a worktree of the final tree at the sums on IE-C's page.
2. Run `docs/handoffs/probes/x-list-mode/run-shard.sh <k> <that tree> <out dir>`.
   - It builds `tee-tests-combo` (cmake --preset dev).
   - It runs the shard's pieces 4 at a time, by the test binary itself. Each combo entry's ctest TIMEOUT of 7200 s
     would stop a list-mode piece.
   - It leaves ONE log, `x-list-shard-<k>.log`: its head names the tree, its sim, any uncommitted files and the
     binary's sha256.
3. Say in your message: the tree and its sums, and the log's sha256.

About 3 to 4 hours at 4 lanes, by the window night's counts.

## A piece

- Each line is `<case name>\t<environment>`.
- `TEE_COMBO_REFERENCE=<build>/<scenario>` plays only the rows judged against that reference. So a shard draws its
  references, and their steady copies, itself; no other shard draws them.
- `-` means the case whole.
- `TEE_COMBO_LIST=1` is set for every piece.

## The list from the eight logs

`python3 tests/sim/combo/make-held.py <eight logs> --shards docs/handoffs/probes/x-list-mode --tree <tree>`

- It **fails** (exit 3) where:
  - a LIST line or a combo row differs between two logs;
  - a piece is in no log;
  - a piece ended other than exit 0;
  - a piece ran other than one case.
- It **stops** (exit 2) where a held row's card (`<build> / <scenario>`) has no cause and owner in
  `tests/sim/combo/Cards.h`. Those are written by hand first.
- Otherwise it prints the difference against the list in force, and with `--write` writes `Held.h`.
- A refreshed list moves a held row's interval only by the lead's word.

## To deal again

`python3 docs/handoffs/probes/x-list-mode/deal.py <a night's LastTest.log> --candidates-scale <s>`
