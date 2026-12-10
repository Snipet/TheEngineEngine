# J2: the search's absent answers in the accessibility tree (one kit commit)

Written 2026-12-10 23:25 UTC (date -u). Patch: `j2-absent-a11y.patch`, one commit (8bc8a1ba here), on b46e9922;
applies on the tip fedf4817 (checked). 7330 bytes, sha256 `4de56a6a60d8dfaf7397c72f5fbb48c3bdb0035587fba168eb19cf7d8f4b4761`.
U1's find; the lead's order.

## What changes

`FieldInspector::accessibility` reported field, result and action rows, not the search's answers for a field left out
here (the NOT SHOWN rows), so a screen reader searching for a left-out field heard nothing. Each answer is now a static
text node, as the screen shows it: title the field's label (a path the document lacks: the path), value
"Not shown here: " and the reason, description the path. With no search there is none.

## What a reader gets (the real frame, a throwaway probe not in the patch)

TUNE, page 0, the search "Limiter" (a generated page's `absent` lines, "Not read by this build."), `a11yDumpLine` of
the list node and each answer node (the dump line does not print the description, which holds the path):

```
11 Fields                   940,112,340,400      value=0 fields help=Every field of this page, grouped under its headings. A click on a value types it; Cmd or Ctrl+F finds a field by name.
7 Limiter                  940,202,340,21       value=Not shown here: Not read by this build.
7 Limiter speed            940,223,340,21       value=Not shown here: Not read by this build.
7 Soft band                940,244,340,21       value=Not shown here: Not read by this build.
7 Soft retard              940,265,340,21       value=Not shown here: Not read by this build.
7 Pit limiter              940,286,340,21       value=Not shown here: Not read by this build.
7 Smoke limiter            940,307,340,21       value=Not shown here: Not read by this build.
```

## Case and counts

- `inspect.absent.a11y`: on today's tree it fails at InspectTests.inc:984 (0 answers) and :997 (a path the document
  lacks: none).
- Counted by test name after the commit, each case alone, `.pictures` included: tee-ui-tests 77 of 77,
  tee-view-tests 172 of 172, tee-ui-build-tests 40 of 40. No golden and no accessibility dump moves.
- Lint: ok. Tree: preset dev (RelWithDebInfo), TEE_BUILD_APP OFF, libsecret absent, libcurl absent.
