# The gate's night for B: four local shards (the steward)

Written 31 Dec 2026 by K, on the lead's ruling of 10:15. K wrote the guard and the split, so K runs none of these shards. The lead names the four hands: N4, S1, G and N3.

## Changed at about 11:35 UTC: C's entry placed, the night 277

- C's `host.sim.economy.measure` (`c-economy-measure`, f1df661a) is now in shard 1, by its real name. The check below must now print **277**.
- The car page's `ui.build.carnightly` was already in shard 2.
- Checked on a trial of IE-C's 40 with C's file, the split's v4 and `k-night-logs` (43 commits, built here; v5 differs from v4 in the lists alone): its `ctest --preset nightly -N` is 277 names, and the four lists hold them once each.
- The hands run ebad0742 (below). Run the check on it first.

## The tree (final at 12:25 UTC)

- B's tree is **ebad0742** (ebad0742ae590a7951473fd19bd90cfad5411d12): IE-C's 44 files in 45 commits on 1d41b0ad, in the order and with the sums of `docs/handoffs/iec-round.md`. B's five are rows 40 to 44. A alone (rows 1 to 39) is eb08c432.
- The night is **277** entries: `ctest --preset nightly -N` on ebad0742.
- At 12:26 UTC K built ebad0742 by hand from IE-C's page. Every sum matched, the build passed, the night came to 277 and the four lists hold it once each (69, 70, 70 and 68). The split's check gave 139 and 138.
- Older trees are not B: 109ae231 (v4, 39 files) and 8619332e (v3, 276 entries). Do not run the lists on them.

## The four shards

Dealt longest first, each entry to the shard with the least time so far, by `tests/night-parts/weights.tsv` of the split's v4 (each weight with its source). Each shard is 22,537 s of entry time on the soak's runner.

| Shard | Entries | List | Its longest entry |
|---|---:|---|---|
| 1 | 68 | `docs/handoffs/probes/gate-b-shard-1.txt` | a combo triple shard, 3,417 s on the runner |
| 2 | 70 | `gate-b-shard-2.txt` | a combo triple shard, 3,310 s |
| 3 | 70 | `gate-b-shard-3.txt` | a combo triple shard, 3,226 s |
| 4 | 68 | `gate-b-shard-4.txt` | a combo triple shard, 3,159 s |

**My reckoning of a shard's time on a 4-core session:** about 64 to 70 min of tests, at the two sessions measured (N4's container 1.486 times quicker than the soak's runner; mine 1.354). The build adds about 9 min (N4's) to 12 min (mine, cold, without a cache). So about 1 h 15 to 1 h 25 a shard, and some 10 to 15 min more for the shard that runs the window's nine. These are reckoned, not run; the factors are soft (N4's ranged 0.62 to 2.14 over 27 entries).

## The one check before any shard runs

On the tree, after the build: the four lists together must be the night's entries exactly. `--tests-from-file` runs nothing for a name it does not find, and says nothing.

```
ctest --preset nightly -N | sed -nE 's/^ *Test +#[0-9]+: //p' | sort > /tmp/night.txt
cat docs/handoffs/probes/gate-b-shard-[1-4].txt | sort > /tmp/shards.txt
diff /tmp/night.txt /tmp/shards.txt && echo "the four shards are the night: $(wc -l < /tmp/night.txt)"
```

It must print `the four shards are the night: 277` and no diff lines.

## The command for a shard (N is 1 to 4)

From the tree's top, on 4 cores, with nothing else running:

```
cmake --preset release -DTEE_DEPS_DIR=<your deps dir>
cmake --build --preset release --parallel 4
SDL_AUDIODRIVER=dummy ctest --preset nightly --parallel 4 \
  --tests-from-file "$PWD/docs/handoffs/probes/gate-b-shard-N.txt" \
  --output-log "$PWD/gate-shard-N.log"
cp build-release/Testing/Temporary/LastTest.log "$PWD/gate-shard-N.LastTest.log"
```

- `--tests-from-file` takes the full path: ctest reads a relative one from the build tree.
- **Keep every row:** `LastTest.log` holds each entry's output, passed or not, so the combo rows of the entries that pass are in it too. The soak's console log prints them only for entries that fail.

## The window's nine: shard 4

Shard 4's session also builds the application's tree and runs the window's nine. It needs Xvfb and xvfb-run, which my session has, and nothing else beyond the build.

```
cmake --preset release -B build-app -DTEE_DEPS_DIR=<your deps dir> -DTEE_BUILD_APP=ON -DTEE_BUILD_TOOLS=OFF -DTEE_BUILD_TESTS=ON
cmake --build build-app --target TheEngineEngine tee-headless tee-mcpb tee-shell-window-tests --parallel 4
SDL_AUDIODRIVER=dummy ctest --test-dir build-app -R '^shell\.(window|probe)\.' -L '^nightly$' --no-tests=error --output-on-failure
```

Nine must run: ref, plain, last, edits, stage.cold, twostage, resize.full, detached.beside and detached.minimised. On my session the application's build took 522 s cold and the nine took 252 s. The ui picture entries in the lists run from the release tree; they need a display too, and the ctest entries start their own Xvfb.

## Known before it runs

- **`ui.build.carnightly` was RED here on 8619332e, alone,** on 31 Dec at about 10:20 UTC: `CarRowsTests.cpp:558`, "before > 0.0 && after > 0.0 && after < 0.95 * before: engines/ref-16-rotary-2: not the quicker", 264.37 s. It is in shard 2. FP has it.
- **`host.sim.nightly`** was red in N4's shard on the round's tree: C's timing case, which C mends before the push. If C's mend makes it an entry of its own, it is added to one shard by hand and the check above changes to match.
