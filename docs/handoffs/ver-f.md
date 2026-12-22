# VER-F: an independent reading of the exhaust, cylinder and head patches (22 Dec 2026)

*Reviewer's page: verdicts and findings, no code. Each patch is taken at the sha256 its section gives, applied with `git am`, built, run through
the whole default tier, and broken on purpose in ways its author did not list. MEASURED: run here. READ: in the code. JUDGEMENT: mine.
Linux container, 4 cores, dev build. No window, no macOS, no Windows.*

| Patch | Verdict |
|---|---|
| `iex-silencer-by-hand.patch` | **GO** |

## 1. `iex-silencer-by-hand.patch`: GO

- **Taken:** sha256 `7222d3f65430aae348b46f2b09791ec294b1591808fede9f0a2f0f7b698944c8`, on `76ce208`; clean, no hunk moved. Two files, both IE-X's own.
- **Build:** no warning. **Lint:** ok (636 sources). **Whole default tier: 768 of 768**, no failure (775 s). No golden moved, none new.
- **Nightly, run by me:** `shell.workspace.exhaust`, `ui.build.reverse`, `ui.frame.pictures`, `ui.stages.help.pictures`: 4 of 4.
- **In the real frame (MEASURED),** the mx125 loaded, chamber and straight pipe, silencer on and off: the header's and the stinger's pages have the choice in all four
  states and never the sizes; the silencer's own page has the choice and all three sizes.

| My break | Fails |
|---|---|
| The silencer can be pressed only on a chamber | `ExhaustTests.cpp:768`, `:769` |
| The stinger's page shows the length of a silencer that is not fitted | `:763` |
| The silencer's own page loses the choice (it could not be taken off) | `:769` |
| The silencer's own page loses its packing | **NO TEST FAILS** |

**Findings, none holding it back**
1. LOW, MEASURED: nothing tests that the silencer's page has `tsSilencerPack`. Older than the patch; one word in its new test would cover it.
2. LOW, READ: the test fits the silencer by writing the field, not by turning the page's row. The author did turn the row in the application, once, by hand.
3. LOW, READ: the page states no base and names no `[nightly]` case (the rule of 11:20). Those I judged relevant are above.
