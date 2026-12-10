# X-081: the frame-keeping sweep and the memcheck read (X, 10 Dec)

X-081 is the one crash of `tee-ui-build-tests`, seen once on U2's early tree and never reproduced. It is probably a
third case of the X-082 and X-083 family: a test keeps something of the frame across a tick that remakes it, and the
test crashes only when the freed block is reused. The lead asked for this on 10 Dec at 20:55: a static sweep of
every test that drives the frame, then each frame-driving program whole under valgrind's memcheck.

Tree: 3605efe7 (the tip at 20:45 UTC). Nothing here changes code.

## Why a kept page is freed: what frees what (ui/app/AppFrame.cpp, at 3605efe7)

- **Only `makeInspector()` frees** (:750, `pages_.clear()` at :768). Each `Page` owns its `FieldPage` and `RowsPage`
  (AppFrame.h:294-299), so everything inside a page goes with it:
  - `inspector()`, `inspectorRows()`, `inspectorPane()`, `tableItem()`;
  - a page's FieldInspector and its rows, `tables()`, a table page's MapEdit, the page's tooltips.
- **`AppFrame::tick` (:1964) reaches it four ways:**
  - an action row was pressed: `actionRemake_` -> `remakeInspectorKeepingPage()` (:1972, body :1046-1059);
  - the units changed (:1990-1994);
  - the shown workspace's `inspectorKey()` moved (:1998-1999). ENGINE's key is `sidebarKey(doc)` with the refusal
    folded in (EngineWorkspace.cpp:206-210), so it moves with the build's kind, size, cylinders, banks, displacement,
    bore, stroke, layout, cycle, fuel model and the pins. VALVES' key is its dial. Every other workspace's is 0;
  - the selection's path moved (:2001-2010).
- **Inside a call:** `show(i)` to another workspace (:717-737), `showUnits()` (:1346-1362), the Settings button
  (:270-279), `edit(back)` on the settings page, `edit(workspacePrev/Next)` (:2318-2327), and
  `fieldsShown()`/`fieldsNotRead()` (:2375-2430).
- **Not a remake:**
  - `showInspectorPage`, `openTable`, `openChat`, `inspectorAction` (it only sets the flag), an edit to the document
    (its remake waits for the next tick), and `arrange`/`resize`;
  - HeadlessHost input, which does not tick the panel.
- **Stable for the frame's life:** the workspaces (made in the constructor at :289, freed in the destructor at :539),
  every Board item (a Board only grows), the key and ask dialogs, the chat slot, the part card and the cockpit.
- **Rebuilt inside a living FieldInspector:** its Row vector. `layout()` clears it (FieldInspector.cpp:380): on
  setFilter, setChangedOnly, fold, setOutline and typing in the filter, and at a tick while CHANGED-only is on.

So the rule since X-083 stands, with its reason: **any tick may remake the inspector; a test never keeps the page, or
anything inside it, across a tick.**

## Step 1: the static sweep

The files read, about 18,000 lines:
- tests/ui/views/FrameTests.cpp;
- the other tests/ui/views/*.cpp with ViewKit.h;
- tests/ui/BuildTests.cpp, tests/ui/build/*.cpp and BuildKit.h (`tee-ui-build-tests`);
- tests/ui/Tests.cpp and its .inc files (`tee-ui-tests`);
- tests/shell/app/*.cpp, tests/shell/frame/*.cpp and tests/shell/*.cpp;
- tests/assistant/view/ChatViewTest.cpp.

**CERTAIN** (a traced path frees the kept object): **none**, in all seven programs.

**POSSIBLE** (the lead's rule broken; safe today only because no remake fires at that tick): five, all in
`tee-ui-build-tests`, all J2's commits.

| # | file:line (kept -> used) | case | kept across | why it does not fire today |
|---|---|---|---|---|
| 1 | tests/ui/build/RowsTests.cpp:179/183 -> 192 | build.rows (in `all`) | keys("9,9,9,9,9,9,return") + tick(2) | 999999 is refused (engine.displacement's range 0.00005 to 0.03 m³); accepted, it moves sidebarKey |
| 2 | RowsTests.cpp:303 -> 314 | build.rows.focus.pictures (nightly, by name) | tick(30) | focus only, nothing written |
| 3 | RowsTests.cpp:324 -> 333-339 | build.rows.focus.pictures | tick(5) | EXHAUST's key is 0 |
| 4 | RowsTests.cpp:369/372 -> 391-398 | build.rows.pictures (nightly, by name) | refused keys + tick(5), tick(20), tick(20) | as 1 |
| 5 | tests/ui/build/RowsLaunchTests.cpp:13 -> 34 | build.rows.launch (in `all`) | a click + tick(5) | the click only starts typing |

**The mends, for J2** (X-083's: ask the frame again after each tick):
1. RowsTests.cpp:191-192. After `rig.host->tick(2);`, read the refusal from the page asked afresh, in place of
   `col.refusal()` (both uses):
   `const tee::ui::RowsPage* after = f.inspectorRows(); CHECK(after != nullptr); const std::string refused = after != nullptr ? after->rows().refusal() : std::string(); CHECK_MSG(refused.find("Out of range: ") == 0, refused);`
2. RowsTests.cpp:314. Before `rows->edit(tee::ui::EditCommand::valueUpCoarse, false);`:
   `rows = rig.frame->inspectorRows(); if (rows == nullptr) return 0;`
3. RowsTests.cpp:328-329. After `rig.host->tick(5);`: `if (rows != nullptr) rows = rig.frame->inspectorRows();`. The
   page-finding loop leaves the frame on that page.
4. RowsTests.cpp:391-398. Each `col.` after a tick becomes a fresh `rig.frame->inspectorRows()->rows()`, null-checked:
   `setFilter("valve")`, `setFilter({})`, `setChangedOnly(true)`, `setChangedOnly(false)`.
5. RowsLaunchTests.cpp:33-34. After `rig.host->tick(5);`: `rows = f.inspectorRows();`, and the CHECK becomes
   `rows != nullptr && rows->rows().typing()`.

**The proof that it bites (the lead's recipe, for J2 to run):**
1. In case 1, type a displacement inside the range in place of 999999, so that it is accepted.
2. That moves ENGINE's sidebarKey, so the `tick(2)` remakes the page (AppFrame::tick :1998-1999 ->
   remakeInspectorKeepingPage -> makeInspector -> `pages_.clear()` :768).
3. Under `valgrind --tool=memcheck ./build-dev/bin/tee-ui-build-tests build.rows`, the old line's `col.refusal()` reads
   freed memory; the mended line does not.
4. Then put the input back.

X's own attempt to make these edits was refused on X's side: X's owner's standing rule is never to edit another
package's code. The lead then sent them to J2 (10 Dec 21:02).

**Safe today, outside the family, for their owners' notes:**
- tests/ui/build/InspectTests.cpp, the Shot (:156, :296, :336, :353). `Overlay::attached()` reattaches `rig.frame` to
  the Shot's host, so the frame keeps a pointer to each Shot's freed host until `rig.reset()`. Nothing ticks or draws
  the frame before the reset.
- tests/ui/build/EngineSidebarTests.cpp:476-477. `doc` and `f` dangle after `rig.reset()` at :488, but are unused.
- tests/ui/views/DriveTests.cpp:202-204 (`rig` at :202, `fs` at :204). `fs` is destroyed before `rig` while `ctx.services` still points at it; no
  tick follows.
- tests/ui/views/GarageTests.cpp:302. `given` is destroyed before `rig`, leaving the workspace's `lib_` dangling while
  the rig is torn down; `~GarageWorkspace` reads nothing.
- tests/ui/views/FrameTests.cpp:1554, 1808, 1857, 2202 and 2205. `f.inspectorRows()->` with no null check: a null
  dereference if the page shown is not Rows, not a use after free. FrameTests is under U1's hand tonight; nothing of it
  is touched.

## Step 2: memcheck, each program whole (filled in as the runs end)

`valgrind --tool=memcheck --error-exitcode=99 --num-callers=40 --leak-check=no --smc-check=all-non-file ./build-dev/bin/<program> [all]`,
from the repository root, on the dev build (RelWithDebInfo) of 3605efe7.

`tee-ui-build-tests`, `tee-view-tests` and `tee-ui-tests` are not Catch2. Their own runner takes `all`, `--reverse`,
`--group`, `--except` or one name, and has no `--order rand`. For seeded orders, X made a LOCAL measurement variant
of `tests/ui/BuildTests.cpp`, never pushed: when `X081_SEED` is set, it shuffles the same case list with
`std::mt19937(seed)` before running `all`.

| program | how run | cases | invalid reads/writes | time under memcheck |
|---|---|---|---|---|
| tee-tests-assistant-view | whole | 8 of 8 passed | 0 | 20:53:00 to 20:53:06 |
| tee-ui-tests | all | 74 of 74 ok | 0 | 20:53:00 to 20:57:25 |
| tee-ui-build-tests | all | 27 of 27 ok (the 6 `.pictures` run only by name) | 0 | 20:53:00 to 21:13:31 |
| tee-view-tests | all | 168 of 168 ok | 0 | 20:53:00 to 21:17:53 |
| tee-ui-build-tests | --reverse | 27 of 27 ok (stages.archetype first) | 0 | 21:13:50 to 21:34:04 |
| tee-ui-build-tests | local variant, X081_SEED=1 | 27 of 27 ok (engine.boreline first) | 0 | 21:34:04 to 21:52:49 |
| tee-ui-build-tests | local variant, X081_SEED=2 | 27 of 27 ok (bake.stale first) | 0 | 21:52:49 to 22:11:29 |
| tee-ui-build-tests | local variant, X081_SEED=3 | 27 of 27 ok (engine.listed first) | 0 | 21:28:16 to 21:47:24 |
| tee-ui-build-tests | local variant, X081_SEED=4 | 27 of 27 ok (files first) | 0 | 21:47:24 to 22:06:18 |
| tee-shell-frame-tests | whole | 4 of 4 passed (1016 assertions) | 0 | 21:18:03 to 21:28:16 |
| tee-shell-tests | whole | 64 cases, 63 passed; 1 CHECK failed, by valgrind (below) | 0 | 20:57:42 to 22:01:10 |
| tee-shell-app-tests | whole | 18 cases: 10 passed, 8 failed, every one on a time limit (below) | 0 | 20:55:16 to 23:01:54 |

**Two things valgrind cannot judge, said as such (not "clean"):**
- **tee-shell-tests, AudioDeviceTest.cpp:50, `CHECK(device.flushToZeroSeen())`.** Valgrind does not model the CPU's
  flush-to-zero and denormals-are-zero bits, so the audio callback's FTZ is never seen under memcheck. It passes
  natively. Its memory read is unaffected: 0 invalid reads or writes over the whole program.
- **tee-shell-app-tests' timed cases.** Under memcheck the program runs tens of times slower, so its real-time limits
  expire:
  - AskChainTest.cpp:186: "timed out before the app took it".
  - AssistantWakeTest.cpp:143: the sim not compiled in time.
  - AssistantWakeTest.cpp:137 (`waitReady(120.0)`) and :143 (`sim->compiled()`), 3 cases: the sim's compile not done
    within 120 s.
  - EngineChatTest.cpp:129, 130, 138, 171 and 176: "the app's window is minimised", the frame not ticked within its
    limit (`ticksUntil`).
  - The code after each of these timeouts does NOT run under memcheck, so those cases are not read by it. The
    paths up to the timeout are, with 0 invalid reads or writes.

**X-081 is not reproduced.** Every order tried of tee-ui-build-tests reads 0 invalid reads or writes: `all`,
`--reverse`, and four seeded shuffles. So do the other programs. The static sweep found no kept page used after a
remake, only the five rule breaks above, which are safe today. What is left for X-081 is the early tree it was seen on (U2's);
this read, on 3605efe7, cannot speak for that tree, and it was not run.
