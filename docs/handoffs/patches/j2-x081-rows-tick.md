# J2: the rows build tests read the page again after a tick (X's five, for X-081)

Written 2026-12-10 22:07 UTC (date -u). Patch: `j2-x081-rows-tick.patch`, one commit (267113e4 here), `git am` on
909f6817 (and it applies on the branch's tip at 0128ca1f: neither file has changed upstream). 6314 bytes, sha256
`5516d06adfc5a6be91b8a946f5deac1ebeb516db3a780bd63ee8f505cee9466f`.

Files: `tests/ui/build/RowsTests.cpp` (J2's) and `tests/ui/build/RowsLaunchTests.cpp` (written by U1's session; the
lead gave its mend to J2; U1 told).

## The five, as read against the code

A tick can remake the inspector: `AppFrame::makeInspector` frees the old pages (from tick's remake, units and
inspectorKey paths). A held `RowsPage*` or `FieldInspector&` is read again after a tick:

1. `build.rows`: after `tick(2)` the refusal is read from `f.inspectorRows()` (null fails the case), never `col`.
2. `build.rows.focus.pictures`: before `valueUpCoarse`, the page again. Null FAILS the case (CHECK, then return), it
   does not skip it: the page must be there.
3. The same case on EXHAUST: after `tick(5)`, the page found is read again (CHECK_MSG if it went).
4. `build.rows.pictures`: each use after a tick (`setFilter("valve")`, `setFilter({})`, `setChangedOnly(true)`,
   `setChangedOnly(false)`) goes through the page shown now; a missing page fails (CHECK_MSG in the helper).
5. `build.rows.launch`: after `tick(5)`, `rows = f.inspectorRows()` and the check is `rows != nullptr && typing()`.

A case's return value is not counted by the runner (`BuildTests.cpp`: failures are `failAt`'s count), so every
`return` after a failed CHECK fails the case; none returns without a CHECK before it.

## The proof that one bites (build.rows, item 1)

Typed `5` (an accepted value: engine.displacement 0.00576 -> 0.005 m3) in place of `999999`, printing the page's
address: `0x5648ecd29b80` before `tick(2)`, `0x5648eba8c750` after, so the tick remade the page.

- OLD line, `valgrind --tool=memcheck --smc-check=all-non-file tee-ui-build-tests build.rows`: exit 99,
  `ERROR SUMMARY: 3 errors from 3 contexts`. The first: `Invalid read of size 8` in `rowsInFrame` at
  RowsTests.cpp:194 (`col.refusal()`), `616 bytes inside a block of size 720 free'd` by
  `AppFrame::Page::~Page` <- `AppFrame::makeInspector` <- `AppFrame::remakeInspectorKeepingPage`
  (AppFrame.cpp:1050) <- `AppFrame::tick` (AppFrame.cpp:1999) <- `HeadlessHost::tick` <- `rowsInFrame`.
- MENDED line, the same command and the same `5`: `ERROR SUMMARY: 0 errors`, the page again a new address
  (`0x8488b60` -> `0x84c6560`). The case fails there only on its logic (no refusal for an accepted value), as it must.
- Then `999999` put back; the proof's prints removed. The patch carries neither.

## tee-ui-build-tests whole, before and after, by test name

Each case run alone by its name (`tee-ui-build-tests <name>`, all 33 of `--list`, the `.pictures` cases included),
its exit code recorded. Tree: preset dev (RelWithDebInfo), TEE_BUILD_APP OFF, libsecret absent, libcurl absent.
Before: 909f6817. After: 909f6817 + this commit.

| case | before | after |
| --- | --- | --- |
| build.frame | exit=0 | exit=0 |
| build.set | exit=0 | exit=0 |
| build.files | exit=0 | exit=0 |
| build.dyno | exit=0 | exit=0 |
| build.bake | exit=0 | exit=0 |
| build.bake.stale | exit=0 | exit=0 |
| build.scope | exit=0 | exit=0 |
| build.bake.pictures | exit=0 | exit=0 |
| build.bake.jump.pictures | exit=0 | exit=0 |
| build.bore.floor | exit=0 | exit=0 |
| build.valves.camdial | exit=0 | exit=0 |
| build.chat | exit=0 | exit=0 |
| build.dyno.unsteady | exit=0 | exit=0 |
| build.dyno.unsteady.pictures | exit=0 | exit=0 |
| build.edit.table | exit=0 | exit=0 |
| build.engine.displacement | exit=0 | exit=0 |
| build.engine.tocustom | exit=0 | exit=0 |
| build.engine.topreset | exit=0 | exit=0 |
| build.engine.untouched | exit=0 | exit=0 |
| build.engine.rows | exit=0 | exit=0 |
| build.engine.replaced | exit=0 | exit=0 |
| build.engine.press | exit=0 | exit=0 |
| build.engine.boreline | exit=0 | exit=0 |
| build.engine.listed | exit=0 | exit=0 |
| build.inspect.pictures | exit=0 | exit=0 |
| build.rows.launch | exit=0 | exit=0 |
| build.rows | exit=0 | exit=0 |
| build.rows.table | exit=0 | exit=0 |
| build.rows.focus.pictures | exit=0 | exit=0 |
| build.rows.pictures | exit=0 | exit=0 |
| build.tune.fuel | exit=0 | exit=0 |
| build.valves.first | exit=0 | exit=0 |
| build.stages.archetype | exit=0 | exit=0 |

Before: 33 cases, 0 failed. After: 33 cases, 0 failed.

memcheck after, each touched case alone: `build.rows.launch`, `build.rows`, `build.rows.focus.pictures`,
`build.rows.pictures`: 0 errors each, exit 0. Lint: ok (581 sources).
