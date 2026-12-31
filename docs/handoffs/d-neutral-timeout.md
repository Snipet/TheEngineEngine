# d-neutral-timeout: the nightly neutral case gets the limit it needs (card D, 31 Dec)

**FILED for K (who reads it), P and the lead, for the tables' window before its push. Tests only, one file.**
- The patch: `docs/handoffs/patches/d-neutral-timeout.patch`, sha256
  87f5d890f74a84d1ca4a2c9471ee655c4c62d04fc813f166ec3f894e210c1058, commit 58898055.
- It goes over the window's assembled order, which I built by plain `git am` on b8aa4a4: the 23; `g-rebuild-seeds`
  2c8964b0; `h2-idle-nights` 1dad8e6e; `h2-idle-cold-start` 701f00ce; `g-tail-one-moment` 8249916b;
  `n1-click-day-night` a3aefb07. That gives `tests` cb235855, as the lead gave; `sim` c28f1300.
- With this patch the `tests` tree is 56dd6f7e. `sim/` and everything else are untouched.

## Why

K timed the window's nightly entries by ctest at -j4, as the soak runs them. "vehicle.neutral: a manual's paddle into
neutral, standing, after a stop and at speed, leaves the engine running" took 358.83 s there, some 500 to 720 s on the
slowest runner class. That is at two thirds of its TIMEOUT 900 (600), and 864 s at +20 %.

## What it does, and why it is not one line

- The entry's limit was `catch_discover_tests`' own `PROPERTIES TIMEOUT 900`. That limit is shared by every
  discovered vehicle case.
- One line raising it would have raised every other discovered vehicle entry's limit too. So the case gets an entry
  of its own instead:
  - **the same name**, so the soak's log, K's tables and the nightly's lists read it as before;
  - **the same labels** (`vehicle;neutral;nightly`, as ADD_TAGS_AS_LABELS gave it);
  - **its command `[neutral][nightly]`**: only this case carries both tags, and its name cannot be the spec, since
    Catch2 reads its commas as "or";
  - **TIMEOUT 1500**.
- Discovery's spec now leaves this case out (`…~[neutral],[neutral]~[nightly]…`), and nothing else.
- Read with `ctest --show-only=json-v1` on the built tree:

  | entry | TIMEOUT | labels |
  |---|---|---|
  | the nightly case | 1500 | neutral, nightly, vehicle |
  | the two day cases ("standing …" and "… out of reverse …") | 900, as before | neutral, vehicle |

- The count of `vehicle.` entries is 46: one out of discovery, one in by name.

## Checks

- `tee-tests-vehicle` built on the assembled order with this patch: 235 of 235 steps.
- The entry run by ctest: **passed in 229.38 s against TIMEOUT 1500**, alone (-j1) on my runner, 00:20-00:24 UTC.
- lint: exit 0 on the assembled tree with the patch.
- Not run: the tier. The change is to one entry's limit and its discovery, and no case's code moved.
