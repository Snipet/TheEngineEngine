# A red on Windows alone: a walk that took the combo builds in (IE-3, 1 Jan 2027)

**`patches/ie3-combo-filter.patch` `ce4ab246`**, tests only, `git am` over `a2c92d63`; tree `8f3a7846`. Reader: VER-E.

**The red:** `main`'s run of `a2c92d63`, Windows, `ui.build.engine`: ten lines of `ui.build.engine.choice.files` on four builds (`x001`, `x007`, `x025`, `x029`), and "127 builds with a crank of their own". Linux and macOS green. Not a fault of the product.

**The cause:** two of IE-3's cases left the combo builds out by searching a path's text for `"/combo"`. Windows writes `\combo`. So the walk took in `content/builds/combo`, where X keeps builds for their faults.

| Shown, all on Linux | |
|---|---|
| The line broken so that the combo builds come in | **the same ten lines as the Windows job's log, in the same order, and 127** |
| The mend | 115 builds, as before; 267 shipped builds walked and 40 left out, as `find` counts them |
| The new case, `build.engine.choice.combo`: paths written with either slash, and every file against its folder's own name | green |
| The mend without its backslashes | red, four lines; the walk itself stays green on Linux, as it did |
| The mend taking combo in | red, in the new case and in the old |
| `ui`'s day tier; lint | 508 of 508; 0 |

**The twin,** `build.bank.says`, had the same search and took the same builds in on Windows: green there, for it asks less of them (seen here with the combo builds in). It uses the same mend now.

**Searched, and no third:** no other case under `tests/` looks for a slash in a path's text.

**Not shown:** Windows itself. Its next run is the first.
