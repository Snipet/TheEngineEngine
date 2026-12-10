# J2: the rows' list help and the pinned heading's press (two kit commits)

Written 2026-12-10 22:32 UTC (date -u). Patch: `j2-listhelp-pinned.patch`, two commits (0bc57949, 9f5205b3
here), `git am` on the branch's tip ed4eed8b (checked); made on ac346731 + J2's X-081 mend (23c12878), touching other
files. 11356 bytes, sha256 `05e9f67724d2258dc31abc3414b307c78b0e19c8ef9687224d98adedea731ee0`.

## 1. The list node's own help (the lead's ruling on U5's 2fb9da60)

`FieldInspector::accessibility`: the "Fields" list node gets a help of its own, the card's its own, so Board's guard
(an item's hover help onto its first node where that node has none) leaves it. Each row keeps its sentence on its node.

- Case `inspect.listhelp`: the list's help, with nothing hovered or focused, then with the pointer on six field rows
  in turn, then with the focus on four rows in turn: the same, not empty.
- On today's tree it fails at InspectTests.inc:1299 (the list's help empty at rest), then at :1307 on each hovered
  row (that row's sentence: "Range 6 choices, default V8.", "Range 1 to 16, default 8.", ...) and at :1317 on each
  focused row.
- The sweep for other per-part helps: `helpPart()` is overridden by FieldInspector only, and by AskDialog's slot
  and ChatSlot, which forward to what they hold (a Widget: one `setHelp` sentence). So this one mend covers Rows
  in the frame's pane, on a RowsPage and as the card; rule (b) is not needed.

## 2. A press on the pinned heading is the heading's (the lead's GO, after U1's 0a62a51e)

`FieldInspector::rowAt` answers `pinnedHeading()`'s row inside its rectangle: the press (it folds), the hover (its
help), the cursor and the double-click, never the row drawn under the pin.

- Case `inspect.pinned`: the rows at 340 x 360 scrolled by the wheel until a heading is pinned (viewRect below
  contentRect's top), a click on the pinned band: a heading folds, fewer rows, nothing typed.
- On today's tree it fails at InspectTests.inc:1353: 25 of 25 rows, nothing folded (the press went to the field row
  under the pin).

## Counted by test name, after the two commits (9f5205b3)

Each case of each binary run alone by its name (all of `--list`, the `.pictures` cases included), its exit code
recorded. Tree: preset dev (RelWithDebInfo), TEE_BUILD_APP OFF, libsecret absent, libcurl absent.

| binary | cases | failed |
| --- | --- | --- |
| tee-ui-tests | 76 | 0 |
| tee-view-tests | 172 | 0 |
| tee-ui-build-tests | 36 | 0 |

No golden and no accessibility dump moves (the list's new help is in no golden: every view case passes as committed).
`ui.inspect*`: 22 of 22. Lint: ok (581 sources).
