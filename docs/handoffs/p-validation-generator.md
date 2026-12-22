# The validation targets' generator back in step with its files (P, 22 Dec, 00:52 UTC by `date -u`)

The lead ruled this at 00:50: the 31 files in `content/validation/archetypes/` are the truth, and the generator is brought back to them.

This is a set of patches for the host window. They touch content/validation/ only, plus one rule in scripts/lint.sh. Nothing is pushed.

## The patches

**docs/handoffs/patches/p-validation-generator.patch**: four commits on 98bea4bc, in the lead's order.
- sha256 `ba10c55b0f3e4cdb653d9e624bdb38f7492fa457432c1005a3df74ee9caad326`
- It applies with `git am` on the branch's tip (checked at 00:52).

| # | Commit | What changes |
|---|---|---|
| (1) | the generator reproduces its 31 files | generate.py only. Its output equals all 31 files byte for byte, with no file changed |
| (2) | lint rule 13 | `generate.py --check` writes to a scratch directory and compares byte for byte. scripts/lint.sh runs it. 0.05 s |
| (3) | the NA torque rows' sentence | 17 files, each by that sentence alone. Through the generator |
| (4) | pushrod-v6-38's "place": "point" | 1 file: the mark and its note. Through the generator |

**docs/handoffs/patches/p-peak-place-page.patch**: one commit on top of the four, the page side of (c).
- sha256 `005523cf069af6e640c7d33ea26b8419f84f51360591bb9e0f3e108998350510`
- See "(c)" below.

## (1) The hand edits the generator had lost

Running the generator on 98bea4bc rewrites all 31 files. I compared each file target by target. Three rows differ, in every file, and nothing else:

| Row | In the files | The generator wrote | Made by |
|---|---|---|---|
| Sound: a free rev is loud enough | range 0.08 to 1; source: a guard from L's table of 29 Nov | 0.2 to 1; the lead's ruling of 20:11 | **a810e825**, 29 Nov 16:33, session L (`session_01LFAGgSygRoYnUE3ciPH5pw`), "(local, with the X-065 window)" |
| Sound: the idle is audible | range -46 to 0 dB; source: a guard from L's table | -40 to 0 dB; the lead's ruling of 20:11 | **a810e825**, the same commit |
| Sound: the limiter a guard on a floored free rev | the row: sound.limiter's mean over 5 to 9 s, -13.5 to 0 dB | (no row) | **1ece2054**, 29 Nov 16:35, session L, the lead's ruling (a) of 16:32 |

Each commit edited all 31 files by hand and did not touch the generator.

**Found by:** the generator run on a scratch checkout of the tip, each file's targets compared field by field with the committed file.
- Nothing else differs: no other row, field or top-level key, and the order is the same.
- After (1), `git status` is clean after a run.

**The builds' twin (the lead's question):** `content/builds/archetypes/generate.py --no-check` on a scratch checkout of 98bea4bc **reproduces every file it writes.**
- That covers the 31 archetypes, `parts/` (engines, tunes, cars, cams, turbos, exhausts), `first.json` and `docs/manual/builds.md`.
- `git status` was empty afterwards, with the main tree's tee-schema and without one. 6.2 s.
- `--no-check` skips only the idle gate, which writes nothing.
- Nothing there was changed.

## (2) The check

The repository's tests are C++ files gathered by a glob in tests/CMakeLists.txt, so a Python test there needs a CMake edit. A lint step does not, so the check is **scripts/lint.sh rule 13**:
- it runs `python3 content/validation/archetypes/generate.py --check`;
- that writes the 31 files to a temporary directory, compares each byte for byte with the file here, and deletes the directory;
- on a difference it names the files and exits 1;
- `TEE_LINT_GENERATORS=0` skips it.

**Measured:**
- on the generator before (1): **fails**, "31 of 31 differ", and lint exits 1;
- after (1): passes;
- 0.05 s;
- lint ok (628 sources) on each of the four commits.

The builds' generator could take the same check later. It needs 6 s and no tools when run with `--no-check`. That is not done here: the lead said to change nothing there.

## (3) and (4)

- **(3):** the "(a turbocharged engine's plateau: its whole span)" sentence is now written only for boosted builds. The 17 NA files change in that sentence alone, one line each.
- **(4):** `PLACE_POINT` in the generator names pushrod-v6-38's "Speed at peak power" alone.
  - The row gets `"place": "point"` and a note in its source: the plateau spans 4388 to 5263 rpm, 2.2 times the band, and passes only by width.
  - One file changes.
  - Today's tee-validate ignores keys it does not know, so the mark is safe before C's patch.

## (c) The page side (p-peak-place-page.patch)

report.py reads a speed at peak as its place.
- `peak_place` has C's amended shape: the share 0.02 and the bridge 2; every span, the highest point's first, the rest by their own highest.
- `place_passes` is the ruled test.
- The row prints "from to rpm, centre (highest point)", plus "two tops: ..." when there is more than one span.
- A row marked "place": "point" is read as before.
- The preamble says all this.

**Measured:**
- On my 102 curves the rule gives **15 misses and 4 unstable rows of 34**, the ruled counts.
- With pushrod-v6-38's power held to the point, the page will show 16 misses of 34 on the speed rows.
- report.py has not been run end to end here; that needs the built tools and the archetype runs.

**Still to come:** the tee-validate side (Validation.cpp's row, and a test each way). It follows C's amended peakPlace patch.
