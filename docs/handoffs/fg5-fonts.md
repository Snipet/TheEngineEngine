# FG5: a proportional face and UTF-8 for prose (branch `claude/funkgui-029`)

## 1. The plan, for the lead's answer before any screen changes (17 Dec)

*Read against FunkGui `b9690f4` (`include/funkgui/text/Fonts.h`, `TextStyle.h`, `TextFit.h`, `BundledFont.h`,
`fonts/Inter/`, `cmake/FunkGuiTargets.cmake` `funkgui_add_font`, README "Fonts" and "Drawing", `examples/app/`), and
against this repository at `a925cdf` with FG0's pin applied locally and not committed.*

**What goes proportional, in this order.**
1. **The assistant's chat** (`assistant/view/`, mine): Claude's answers (markdown body, bold, headings, lists,
   quotes), the owner's own messages, notices, the thinking summary, Claude's question, the box's draft and hint, the
   empty chat's words, the buttons' words (Send, Stop, New chat, Add a key). Code (inline `code` and fenced blocks)
   stays in the bundled monospaced face: it is code, and the copy-able block keeps its columns.
2. **Help texts** (the hover help: `ui/kit/gui/Tooltip.cpp`, its sentence style `kBody{12, 0.4, 0.03}`; its title in
   capitals and its facts line stay mono). **Not in my paths** (FG5 owns `Style.h` and `Looks.*` of the kit, not
   `Tooltip.*`): question 1.
3. **A build's notes** (the garage's NOTES panel, `ui/views/garage/GarageWorkspace.cpp` 861-869, and its Notes text
   field). **Not in my paths** either: question 1.

**What keeps the bundled face, pixel for pixel:** every figure, gauge, dial, readout, table, map, label in capitals,
menu, tab, the reference panel, the frame's chrome, code. `TextStyle::font` defaults to 0 and nothing here changes a
style that exists: the prose style is a new one beside them (below), so no existing golden can move by my hand. The
proof is FG0's: `tee-ui-tests all` (76), `tee-view-tests all` (176), `tee-ui-build-tests all` with no file under
`tests/ui/**/golden` touched, run again after each of my steps.

**The style.** `ui/kit/gui/Style.h` gains `style::prose(const funkgui::TextStyle& mono)`: the same style in the prose
face, its `px` scaled so that Inter's x-height matches the mono face's at that size (measured with
`text::metrics`, once), and the face id; with no face loaded it returns `mono` unchanged (font 0). The constexpr
styles stay as they are: a loaded face's id is known only at run time.

**The face.** Inter 4.0 Regular, FunkGui's Latin subset (`fonts/Inter/Inter-Regular-Latin.ttf`, 54 kB, SIL OFL 1.1):
Basic Latin, Latin-1, Latin Extended-A, common punctuation, GPOS kerning. One weight: bold is the SDF weight shift
the chat already uses (`kStrong` 0.065), as FunkGui's examples do.
- **How it is loaded (my recommendation): embedded.** The bytes compiled into `tee_assistant_view` by FunkGui's own
  `cmake/FunkGuiEmbed.cmake` (plain CMake, the script that embeds the bundled face), loaded on first use with
  `fonts::load(bytes, "Inter")`. Then the app, `tee-headless`, the Offline frames and every test draw the same face
  by the same code, with no path to search and nothing in `app/` (FG2's) to call. Cost: 54 kB in the binary. The
  licence ships by `funkgui_add_font(TheEngineEngine INTER)` in `app/Window.cmake` (mine): `licences/Inter-LICENSE.txt`
  (it also copies the .ttf to `fonts/`, unused; harmless, or I copy the licence alone: question 2). The other route,
  `fonts::loadFile(App::basePath() + "fonts/...")` as FunkGui documents, needs a call from `app/Main.cpp` and a path
  for tests, and a missing file silently changes the look; I would take it only if you want the face replaceable.
  Either way it needs one line in `assistant/CMakeLists.txt` (the view's `add_library`, outside `assistant/view/**`):
  question 2.
- **Fallbacks.** Inter's subset (356 glyphs) has the arrows, `° ± × – — … • · µ −` and even `✓`, but not `∞ ≤ ≥ ≈ Δ`
  (measured: `fonts::hasGlyph(inter, cp, false)` over the bundled face's 19 extras). The bundled JetBrains Mono subset
  has those five (`Glyphs.def`). FunkGui cannot fall back on font 0 itself; it says to load the bundled bytes
  (`BundledFont::data()`) as a face: I load them once, as "TeeMono", and `setFallbacks(inter, {teeMono})`; with it all
  19 draw. No system face: `loadSystemUi()` would make what draws depend on the machine (a CJK or emoji message
  drawing on one Linux and not on CI), and the tests would not see what the owner sees.
- **A codepoint neither face has** (CJK, emoji, Cyrillic, Greek beyond µ, combining marks): FunkGui draws nothing,
  adds no width and counts it (`PrimList::missingGlyphs`). I do not let that happen silently: before layout, each such
  codepoint is replaced by a named mark, `[U+1F642]` in the small dim style (`fonts::hasGlyph(inter, cp, true)` is the
  test), and the frame's `missingGlyphs` is required 0 in the chat's tests. Malformed UTF-8 becomes U+FFFD's mark
  `[?]`, as `asciiText` gives `?` now. Typographic punctuation (‘ ’ “ ” — – … •), which `asciiText` turns into ASCII
  today, is drawn as itself. Control characters other than newline and tab are dropped as today.
- **What FunkGui does not do, and the chat therefore does not:** shaping (no ligatures, no Arabic or Indic joining,
  no combining marks, no right-to-left). Right-to-left text would draw left to right: with the subset it is all marks
  anyway.

**How a headless test loads it.** The same embedded bytes, through the same first-use load: nothing to set up. A test
of its own proves: the face loads (`fonts::info`: family "Inter", not `kerningOff`), a style with `font != 0` records
text runs, `text::width` of "AVATAR" kerned is less than unkerned (`positions(..., kerning)`), `missingGlyphs == 0`
for a message holding `é°→ “quoted” — ≤ ✔ 漢 🙂`, and the shown text holds `[U+2714]`, `[U+6F22]` and `[U+1F642]`.

**The layout.** `assistant/view/Markdown.cpp` sets text in columns of one measured advance (`Metrics::adv`, ten
zeros / 10), and wraps by counting characters (`cols`, `col`, `text.size()`). That is wrong for a proportional face
and for UTF-8 (bytes are not characters). I rewrite `flow` to measure: a word's width with `text::width` in its
role's style, a space's width likewise, a word longer than the line broken at the last codepoint that fits
(`text::positions`), spans and link and inline-code rectangles placed at measured x. The bubble's width, the code
card's columns (mono, unchanged) and `shownText()` follow. Laid out only when the port's revision or the width
moves, as now.

**What it costs (measured here: this container, Linux x86-64, clang, `--preset dev`, FunkGui `b9690f4`; a scratch
probe, not pushed).** Loading Inter: 0.09 ms. `prewarm` of printable ASCII and Latin-1's letters and the typographic
punctuation: 135 glyphs, 6.1 ms, once a process (I do it when the face loads, before the first frame that shows the
chat). A frame of 40 lines of 86 characters at 12 px, mean of 50: recording 0.105 ms in the bundled face (2,720
primitives) against 0.131 ms in Inter (40 text runs, 0 primitives), +0.026 ms; SoftRaster 22.5 ms against 24.8 ms
(the tests' rasteriser, not the app's GPU). The same sentence is 545 px wide in the mono face and 483 px in Inter at
12 px; Inter's x-height is 5.41 px against 5.00, so the prose style sets Inter at 12 x 5.00 / 5.41 = 11.1 px for
the same x-height (question 4). Kerning applies: "AVATAR" is 37.1 px kerned, 40.2 unkerned.
`relayout` with measuring instead of counting will be measured on the chat itself when built.

**The goldens.** The chat keeps no golden (`tests/assistant/view/ChatViewTest.cpp` writes pictures to
`out/assistant/` only). `tests/ui/build/ChatPlaceTests.cpp` checks where the chat sits, not its pixels. So step 1
regenerates nothing. Steps 2 and 3 would move every golden that shows a hover help or the garage's notes: I will list
them by name before touching them, if you give me those files.

**Questions for the lead.**
1. Help texts and the garage's notes: may FG5 take `ui/kit/gui/Tooltip.{h,cpp}` (the sentence line only) and
   `ui/views/garage/GarageWorkspace.cpp` (the NOTES panel's lines only), with their goldens regenerated a group a
   reason? Or do they wait for another card? Until you answer I do the chat alone.
2. May I add one source and one custom command to `assistant/CMakeLists.txt` (the embedded face for
   `tee_assistant_view`)? Embedded or file (above)? `funkgui_add_font(TheEngineEngine INTER)` as is, or the licence
   alone?
3. The fallback rule: Inter, then the bundled mono as a face, then a `[U+XXXX]` mark; no system face. Agreed?
4. Size: Inter at the mono style's x-height (12 px mono body -> 11.1 px Inter), or at the same `px` (12, reads about
   8 % larger)? I would match the x-height, so a line of prose beside a line of figures looks one size.

### The lead's answers (17 Dec, 11:54 and 12:03 UTC), and what they changed

Plan accepted. (1) Tooltip's help texts and GARAGE's notes are FG5's, as a second step after the chat lands green,
named lines only (`ui/kit/gui/Tooltip.*`; `GarageWorkspace.cpp`'s notes block); FG4's files are not touched. (2) The face
is embedded in the KIT, not the assistant's target: `ui/kit/gui/ProseFace.{h,cpp}` in `tee_ui_kit` (its lines of
`ui/CMakeLists.txt` are FG5's), one face id for chat, help and notes; `FunkGuiEmbed.cmake` used by its documented
command line and filed as finding M-3; the OFL file alone in the package (`app/Window.cmake`). (3) The fallback rule
agreed, with the count and the emphasis below. (4) Inter at the bundled face's x-height: one constant,
`prose::kXHeightRatio` (0.9243, `ProseFace.h`, with where it was measured), applied by `style::prose` only.

### (i) Which code points fall where, counted on text we have (no call to anything)

Counted with `fonts::hasGlyph(inter, cp, false)` (Inter's subset), then with the fallback (the bundled face), else
the mark, over every non-ASCII character of each file (a Python count, classified by a scratch probe in this build):

| Text | Files | Non-ASCII | Inter | to the mono face | to the mark |
| --- | --- | --- | --- | --- | --- |
| `assistant/src`, `assistant/include`, `assistant/mcp` (system prompt, tool descriptions, notices) | 21 | 0 | - | - | - |
| `docs/manual/claude.md` | 1 | 0 | - | - | - |
| `tests/assistant/**` (the chat's fixtures) | 11 | 3 (é) | 3 | 0 | 0 |
| `docs/manual/**`, `sim/**/*.fm`, `content/**` (what Claude reads back to the owner) | 601 | 29 | 17 | 0 | 12 (Japanese, in comments of `content/builds/archetypes/generate.py`, not in a build) |
| `docs/**/*.md` whole (the fleet's prose: a proxy for what a model writes about engines) | 310 | 1,258 (122 distinct) | 977 uses, 26 distinct | 19 uses, 5 distinct (`≈ Δ ≤ ≥ ∞`) | 291 uses, 91 distinct |

So our own texts are plain ASCII: nothing of ours falls to the mark. The common signs the lead named are all drawn:
the bullet, the multiplication sign, `²` and `³` by Inter; the approximately-equal sign by the bundled face. What
falls to the mark in the proxy: **Greek, 130 uses** (`γ φ λ π θ ρ ω τ δ Σ`: physics, and what Claude will write about
a ratio of specific heats or an angle); Japanese and Chinese, 129 uses (one handoff's quotation); other, 32 uses
(`∝ √ ∫ ∛ ∮`, subscripts `₀ ₂`, `ℓ`, `↔`, `✔`, a combining dot).

**What a fuller Inter would cost.** Inter 4.0 Regular whole (`Inter-Regular.otf`, the same family, version and
licence, SIL OFL 1.1, whose subset FunkGui ships; on this container from Ubuntu's `fonts-inter 4.0+ds-1`): 605,092
bytes, 2,926 glyphs, CFF outlines (FunkGui reads them: loaded here, `cff 1`, kerning on). Of the 291 marked uses it
draws 151 (all the Greek, `√ ∫`, the subscripts, `ℓ ↔`); 140 stay marked (CJK, the emoji, `∝ ∛ ∮ ✔ ⟲`). Cost: about
550 kB more in every binary that links `tee_ui_kit`, a pin of our own (rule 4: third-party code only through
`cmake/TeePins.cmake`, by git: `rsms/inter` at the v4.0 tag, whose release files are archives the cloud cannot fetch,
or a subset we cut ourselves with fontTools, not installed here), the same licence line. A Greek-and-maths subset cut
from it would be perhaps 80 to 100 kB (not measured). The lead's ruling; until then Greek is marked.

### (ii) How emphasis is drawn with one Inter weight

Markdown here knows `**bold**` only: a single `*` or `_` stays as typed (as it did; no italic), headings are the
same face larger. Bold is `TextStyle::weight` (the distance field's threshold, `kStrong` 0.065), as it was in the
bundled face. **It does act on a loaded face**, not silently ignored: "Hamburgefonstiv quick" at 12 px, rasterised,
summed ink: Inter 56,854 regular, 76,990 at weight 0.065 (x1.35); the bundled face 58,076 and 80,576 (x1.39). Not a
finding. Italic would need an Inter Italic file (not in FunkGui's tree) or a slant FunkGui does not offer: not done.

## 2. Step 1, the chat in the prose face (17 Dec)

**What landed.** `ui/kit/gui/ProseFace.{h,cpp}` (kit): Inter embedded (`ui/CMakeLists.txt`, FunkGui's
`FunkGuiEmbed.cmake` by its documented command line), registered once as "TeeProse" with the bundled face's bytes as
"TeeProseMono" for its fallback (and Inter as that one's, for code); prewarmed (135 glyphs) on first use; `proseText`
(UTF-8 kept, `[U+XXXX]` for what no face draws, `[?]` for a malformed sequence, controls but `\n` `\t` dropped);
`kXHeightRatio` 0.9243. `ui/kit/gui/Style.h`: `style::prose(mono)` and `style::proseCode(mono)`; the constexpr styles
untouched. `assistant/view/Markdown.*`: every role in the prose face but code (the bundled face's glyphs as a loaded
face), laid out by measure (`text::width`, `text::positions`; a word broken at a codepoint), inline code padded 3 px
inside its box; code blocks in columns of codepoints. `assistant/view/ChatView.cpp`: every text through `proseText`
(was `asciiText`), the bubble's width measured, the thinking summary cut at a codepoint. `app/Window.cmake`:
`licences/Inter-LICENSE.txt` (the OFL alone). A mark is drawn in the style of the text around it (not small and dim
as section 1 said: a mark is inside a span, and a span is one style).

**Tests** (`tests/assistant/view`, `tee-tests-assistant-view`, discovered as `assistant.view.*`): new
`assistant: the prose face loads: Inter, kerned, the bundled face its fallback`, `assistant: prose text keeps UTF-8
whole and marks what no face draws`, `assistant: the chat keeps UTF-8 whole, and marks what no face draws, never
dropping it` (the frame: `missingGlyphs == 0`, `rejected == 0`, prose and code runs, no run in another face; picture
`out/assistant/chat-unicode.png`), `assistant: the chat wraps prose by measure, not by counting characters`; the eight
that were there pass unchanged. Shown failing once: `proseText` dropping instead of marking fails the second and third.

**Goldens: none moved, none regenerated.** The chat keeps no golden; `tee-ui-tests all` 0 of 76 failed,
`tee-view-tests all` 0 of 176, `tee-ui-build-tests all` ok, `git status tests/ui` clean.

**Whole tier** (this container, Linux x86-64, clang, `--preset dev`, FunkGui `b9690f4`, FG0's pin applied locally):
`ctest --preset dev` 644 of 644 passed (740 s wall); `ctest --preset dev -R 'assistant\.view|^ui\.'` 259 of 259;
`scripts/lint.sh` ok. **The application tree** (`-DTEE_BUILD_APP=ON -DTEE_BUILD_TOOLS=OFF -DTEE_BUILD_TESTS=OFF`,
as CI's): `TheEngineEngine` builds, no warning from our sources; `build-app/bin/licences/Inter-LICENSE.txt` is there,
byte for byte FunkGui's `fonts/Inter/LICENSE.txt`, and no `fonts/` folder (no .ttf shipped). Not run: the window, macOS,
Windows (CI's).

**What it costs** (a scratch probe, not pushed; 20 exchanges of a user line and an answer with bold, inline code, a
list and a code block, 420 x 800, mean of 50): `relayout` 0.72 ms against 0.148 ms before (measuring each word in a
proportional face, against counting characters; it runs only when the conversation changed, so once a streamed
delta while Claude answers); recording `draw` 0.039 ms (46 text runs, 28 primitives) against 0.021 ms (798
primitives). No glyph missing.

**A line to break:** `ui/kit/gui/ProseFace.cpp:161` (`out += mark;`): dropping the mark fails
`assistant: prose text keeps UTF-8 whole and marks what no face draws` (ProseTest.cpp:66) and `assistant: the chat
keeps UTF-8 whole, and marks what no face draws, never dropping it` (ChatViewTest.cpp:473 and 474). Or
`ui/kit/gui/Style.h:83` (drop `* prose::kXHeightRatio`): fails the x-height checks of `the prose face loads`.

**FunkGui findings** (kind, commit `b9690f4`, Linux x86-64): **M-3** (the lead's number): a consumer has no public
way to embed a loaded face in its binary; `cmake/FunkGuiEmbed.cmake` is FunkGui's internal script (documented in its
header only), used here at `ui/CMakeLists.txt:121-136`; and `funkgui_add_font` has no licence-only form (INTER ships
the .ttf too, FONTS puts files in `fonts/`, not `licences/`): worked around at `app/Window.cmake:16-32`. Both go when
FunkGui offers a `funkgui_embed_font()` (or a licence-only argument). No R, no D. Checked and not a finding:
`TextStyle::weight` acts on a loaded face.

**Not done:** step 2 (help texts, the garage's notes), the lead's ruling on a fuller Inter (Greek is marked until
then), italic (no face).

## 3. The fuller face: where Inter 4.0 Regular can be pinned from (17 Dec, for the lead's word before any pin)

The lead ruled (12:50 UTC) that prose must draw Greek and the common mathematics; the face becomes Inter 4.0 Regular
whole or a subset holding Latin, Greek, the operators, super- and subscripts and arrows; it comes in only by a pin
(rule 4). The 605,092-byte file measured in section 1 was Ubuntu's `fonts-inter 4.0+ds-1`
(`/usr/share/fonts/opentype/inter/Inter-Regular.otf`), already in this container's image (no apt history; the
bootstrap does not install it). Two git repositories hold the face at a commit (each fetched here as our pins fetch,
`git fetch --depth 1 origin <commit>`, and the file loaded in FunkGui `b9690f4` by a scratch probe):

| | A: Debian's packaging, `https://salsa.debian.org/fonts-team/fonts-inter.git` | B: upstream, `https://github.com/rsms/inter.git` |
| --- | --- | --- |
| commit | `ee6beb4f4086024e3319c1c0afed7e437c922c0d` (tag `debian/4.0+ds-1`, "Import Debian changes 4.0+ds-1") | `2ce9119398be143fa289c3e180824db1b7ed803e` (tag `v4.0`) |
| file | `docs/font-files/Inter-Regular.otf` (static Regular, CFF) | `docs/font-files/InterVariable.ttf` (variable, TrueType; v4.0 has the static faces only as `.woff2`, which FunkGui cannot read) |
| size, sha256 | 605,092 B, `be6d709dcb730ddaf050cbdae6fe89bd56d5d14dc66885639bbf6f06bd03521b` (the Ubuntu file, byte for byte) | 862,936 B, `746431e950fd28d29b0189d708d4a5852a8458edb3184387eadcee9e5e34676c` |
| shallow clone | 14 MB of `.git`, 68 MB checked out | 9.9 MB of `.git`, 49 MB checked out |
| licence | `LICENSE.txt`, SIL OFL 1.1 (and `debian/copyright`: upstream rsms/inter, only `*.woff*` and docs excluded) | `LICENSE.txt`, SIL OFL 1.1 |
| in FunkGui | family "Inter", 2,926 glyphs, kerning on, loads in 0.8 ms | family "Inter Variable", 2,926 glyphs, kerning on, 0.8 ms; drawn at its default instance |

Both draw 56 of Greek's 56 letters (U+0391 to U+03C9), 42 super- and subscripts (U+2070 to U+209F), 28 arrows, √ ∫ ≈
≤ ≥ ∞ Δ × •, and 18 of the 256 mathematical operators; ∝ is in neither (nor in the bundled face): it stays a mark.
With Latin text both are the subset exactly: x-height 5.414 px at 12 px, a test sentence 369.60 px wide, "AVATAR"
37.11 kerned and 40.15 not (so `kXHeightRatio` and step 1's layout do not change). **Recommendation: A**, the static
Regular the lead asked for, 605 kB in each binary that links the kit (B's 863 kB carries variation data never drawn),
with a sha256 check of the file at configure time so that a moved tag or a changed repository fails the build. B is
the upstream itself if a packaging repository is not acceptable as a source. No pin added, no font committed.

## 4. Steps 2 and 3, as built and run (17 Dec)

**Step 2** (local commit `d0f674c`): `ui/kit/gui/Tooltip.cpp`, the hover help's sentence in `style::prose` (set solid:
its 0.4 px of tracking was the mono face's) through `proseText`; title and facts stay mono.
`ui/views/garage/GarageWorkspace.cpp`, the NOTES block in the prose face, wrapped by measure, its last shown line
cut at a codepoint (`text::fitEllipsis`), plus three includes at the top of the file (outside the named block:
needed for it). New case `assistant: the hover help sets its sentence in the prose face, UTF-8 whole`. Goldens, a
group a reason: `frame.help.dial` (.dpi1): the help's sentence in Inter, its box sized from the measured sentence
(geometry moves); `garage.stage`, `.large`, `.paper`, `.frame.small`, `.frame.large` (with .dpi1): the notes in Inter,
text only (geometry unchanged). Eleven files; no other golden moved.

**Step 3** (local commit `b163265`): `tee_pin(inter ... rsms/inter 2ce91193 (v4.0), VERSION 4.0, LICENSE OFL-1.1)` in
`cmake/TeePins.cmake`; `ui/CMakeLists.txt` fetches it by `tee_source` (shallow: 49 MB in the dependency cache),
checks `docs/font-files/InterVariable.ttf`'s sha256 (a wrong one stops the configure: shown once) and embeds it
(ui/ alone keeps FunkGui's subset); `app/Window.cmake` ships the pin's own `LICENSE.txt` as
`licences/Inter-LICENSE.txt` (CI's pack step also copies every pin's licence, so it appears again as
`inter-4.0-LICENSE.txt`). FunkGui PROMISES the default instance: `Fonts.h` ("A variable TrueType face draws its
default instance") and README "Fonts" ("a variable TrueType draws its default instance"): relied on, not a finding;
the new case `assistant: the prose face is the variable face's default instance, Regular, as measured` pins its
numbers (x-height 5.414 px, the sentence 369.60 px, AVATAR 37.11 / 40.15 at 12 px). Greek and the signs now draw
(the chat's and the help's cases say so); marked: `∝`, `✔`, CJK, emoji. Goldens: the same eleven, text hash only
(glyph indices of the full face; geometry and every count unchanged). `TheEngineEngine` 204,327,976 to 205,155,312
bytes (+827,336).

**Run** (this container, Linux x86-64, clang, `--preset dev`, FunkGui `b9690f4` from the branch's pin `cbda352`):
`ctest --preset dev` 646 of 646 passed; `tee-ui-tests all` 0 of 76 failed; `tee-view-tests all` 0 of 176;
`tee-tests-assistant-view` 14 cases, 178 assertions; `scripts/lint.sh` ok; the app tree builds, no warning in our
sources. Not run: the window, macOS, Windows.

## Handoff (rule 6)

FG5, branch `claude/funkgui-029`. Prose (the chat, the hover help's sentence, the garage's notes) is set in Inter 4.0
(pin `inter`, `InterVariable.ttf` at its default instance, embedded in `tee_ui_kit`, sha256 checked) at the bundled
face's x-height (`prose::kXHeightRatio`, `ui/kit/gui/ProseFace.h`); figures, labels, tables and code keep the bundled
face, and no golden of theirs moved. UTF-8 is kept whole; what no face draws shows as `[U+XXXX]`, a malformed byte as
`[?]`, never dropped (`prose::proseText`).
- Done, by test: `assistant: the prose face loads: Inter 4.0, kerned, Greek and the signs, the bundled face its
  fallback`; `... the variable face's default instance, Regular, as measured`; `prose text keeps UTF-8 whole and
  marks what no face draws`; `the hover help sets its sentence in the prose face, UTF-8 whole`; `the chat keeps UTF-8
  whole, and marks what no face draws, never dropping it`; `the chat wraps prose by measure, not by counting
  characters`; the chat's eight earlier cases unchanged.
- Goldens regenerated: eleven (help: `frame.help.dial`; notes: `garage.*`), reasons above, steps 2 and 3.
- Lines to break: `ui/kit/gui/ProseFace.cpp:161` (`out += mark;`); `ui/kit/gui/Style.h:83` (`* kXHeightRatio`);
  the sha256 in `ui/CMakeLists.txt`.
- Measured: the chat's relayout 0.72 ms against 0.148 ms (40 messages; once a streamed delta), its recording 0.039
  against 0.021 ms; the face loads in 0.8 ms, 135 glyphs prewarm once; +827 kB in the app.
- Findings: D-6 (above); M-3 (no public way to embed a face; `funkgui_add_font` has no licence-only form): workarounds at
  `ui/CMakeLists.txt` (the embed block) and `app/Window.cmake:17-32`. No R.
- Not done: italic (no Italic face), a mark in a style of its own, `∝` (in no face).
- Outside my paths, done with the lead's word: `cmake/TeePins.cmake` (the pin), `ui/CMakeLists.txt` (the embed),
  three includes in `GarageWorkspace.cpp`.
- Look at: `out/assistant/chat-unicode.png`, `out/ui/frame.help.dial.png`, `out/ui/garage.stage.png`.
- Pushed (the lead's word, 13:33): `8430bcc..d57ac74` steps 1 to 3 (`1104015`, `d0f674c`, `b163265`); `aabd4a1..51c5c18`
  the D-6 guard (`prose::loadedFirst`, case `assistant: the prose faces are the first this process loads (the
  fingerprint hashes a face's id: D-6)`, shown failing once with a face loaded first). On the pushed trees:
  `tee-ui-tests` 0 of 83, `tee-view-tests` 0 of 180, the assistant's view 15 cases.
- D-6 (the lead's number): FunkGui's fingerprint mixes a face's id, its load order (`src/canvas/Fingerprint.cpp:259`,
  `:269` at `b9690f4`): the same bytes loaded twice (ids 1 and 2) fingerprint one drawing as `293a9db1c004129e` and
  `343990fed63aa68d`. The guard in the golden paths (the lead's exception to my paths, 14:01): one line after
  `TEE_DRAW` in `golden()` of `tests/ui/views/Main.cpp` and of `tests/ui/Tests.cpp` (and the include of
  `kit/gui/ProseFace.h` in each), over FG0's rigs commit `4e866be`. Shown failing once: a face loaded at the top of
  tee-view-tests' `main()` gives `FAIL Main.cpp:94: prose faces not ids 1 and 2: goldens move (D-6)` in `frame.help`
  and `garage.stage`, and their goldens then differ too (D-6 in our own tree: load order alone moves a golden).
- Verified by the lead in its own tree at `340a10b` (14:13): 659 of 659, both lines broken as said.
- What went wrong: "the application tree builds" (sections 2 and 4) was said of `build-app`, a tree that was NOT
  fresh: FunkGui's generated `FunkGuiFonts.h` was already there, so nothing showed that `ProseFace.cpp` (through
  `BundledFont.h`) compiled before it was generated, and CI went red on all three platforms (runs 50070000821,
  50072837386). Mended by the lead (`b70bf23`: `add_dependencies(tee_ui_kit FunkGuiFonts)`); proven here in fresh
  directories: the dev preset's and the application tree's `--target tee_ui_kit` (failing before, passing after), and
  a whole fresh application tree's `TheEngineEngine tee-headless tee-mcpb`. ProseFace needs only the bundled face's
  bytes, not FunkGui's generated header: embedding FunkGui's `fonts/JetBrainsMono-Regular-subset.ttf` (11,004 bytes)
  beside Inter by the same embed command would drop the dependency (not done).
- Done, unless the lead's run finds something.

## 5. The review's findings 13 and 14 (REV, 17 Dec evening)

**13, code columns.** A code block's line is laid out one column a codepoint, but the code face falls back on Inter
for what the bundled face lacks (`ö ß Æ Œ λ`...), at Inter's width, and a tab was kept and counted as a column but
drawn as nothing (no face maps U+0009). Shown first: `assistant: code keeps its columns: a character drawn by the
fallback face, and after it` (the closing quote after `ÆŒÆŒ` drawn 10 px right of its cell, over the Œ) and `...: a
tab goes to the next stop of four, drawn as spaces` (a missing glyph, every run after the tab a column right).
Mend, the grid kept: `drawCode` draws a run of the code face's own glyphs (all one advance) as one text at its first
column, and each codepoint it lacks alone, centred in its cell (`Markdown.cpp`); chosen over placing runs by measured
width because code is read in columns (indentation, aligned comments), and a measured line would leave every later
glyph of the line off the grid the lines above and below keep. `layoutCode` expands a tab to the next stop of four
columns before it highlights and wraps (Copy still copies the tab); a tab in prose, the hover help and the notes is a
space.

**14, marks.** `proseText` marked every codepoint no face draws, the invisible ones included (an emoji's U+FE0F, the
zero-width joiners of a family, a soft hyphen pasted from the web), and three cuts could split a mark (the thinking
summary's tail, a word broken at the line's end, the notes' ellipsis: "[U+6F..."). Shown first: `assistant: what
Unicode makes invisible is dropped, not marked`, `assistant: no cut lands inside a mark: the thinking summary's tail, a
word broken at the line's end`; with the mend, `assistant: a line cut with an ellipsis (the garage's notes) is never
cut inside a mark` (its contrast check shows FunkGui's own `fitEllipsis` cutting inside one). Mend (`ProseFace.cpp`):
Unicode's whole Default_Ignorable_Code_Point list dropped, wider than the review's list (U+00AD, U+034F, U+061C,
U+115F-1160, U+17B4-17B5, U+180B-180F, U+200B-200F, U+202A-202E, U+2060-206F, U+3164, U+FE00-FE0F, U+FEFF, U+FFA0,
U+FFF0-FFF8, U+1BCA0-1BCA3, U+1D173-1D17A, U+E0000-E0FFF) because Unicode defines exactly these as shown as nothing when
not supported; `prose::cutBefore` / `cutAfter` (a codepoint's start, never inside a mark) used by Markdown's in-word
break, the code wrap and the thinking tail; `prose::fitEllipsis` for the notes.

**Lines to break** (each shown failing, then restored): `Markdown.cpp` `(!mine && n == 1)` (a fallback glyph drawn
with its neighbours: the fallback case); the tab expansion's `if (written[i] == '\t')` (the tab case);
`|| ignorable(cp)` in `ProseFace.cpp` (the invisible case); `cutBefore` in Markdown's `fitting` (the cut case and the
thinking case); `cutAfter` in ChatView's thinking tail (the cut case's thinking half). No golden moved.

**The review's check of the mend (21:25): one new fault, in code (CVE-2021-42574, "Trojan Source").** Dropping the
direction controls and the zero-width characters from what a code block shows, while its Copy is the raw line, made
a snippet read one way and copy another. Ruled: in code what is seen accounts for every character copied. Shown first:
`assistant: in code every invisible or direction-changing character is shown as its mark, and Copy is the raw line`
(U+202E, U+2066, U+2069, U+200B and an ESC: five marks missing). Mend: `prose::proseText(s, Text::code)` drops
NOTHING but a malformed sequence's bytes (shown "[?]"): every Default_Ignorable character and every control but the
tab (C0, DEL, C1: an escape makes a terminal act on what follows it, and it was dropped silently even before FG5) is
its mark, on the grid like any character; a code block's lines are taken from the raw lines in that mode
(`Markdown.cpp`), its Copy the raw line as before. In prose the drop stands. **What Copy gives for prose: nothing**:
the chat has no selection and no copy of a message; `Layout::copies` holds code blocks only, and `ChatView` draws no
Copy button for them yet either (the payload is ready for when one is drawn). The accessibility value
(`shownText()`) is what is shown. Breaks: `Markdown.cpp`, the code line from `lines[j]` again (the case fails at its
five marks); `ProseFace.cpp`, `code` forced false (the same five).

**The review's last two (22:09).** (1) Inline code took the prose path (ChatView gave layout() `proseText(item.text)`),
so a span's invisible and control characters were dropped. Now `markdown::proseMarkdown(raw)` runs each inline code
span (a backtick pair on one line, as inlinePieces pairs them) through `Text::code` and the rest as prose, keeping every
line break; ChatView gives it the answer. (Superseded the same evening: see the next paragraph.)
Case: `assistant: inline code shows its invisible and control characters as marks, as a code block does`. (2) A
message's accessible value (`shownText()`) walked spans only, so a code block's lines were missing from it (older than
FG5); now it appends each code line with its marks. Case: `assistant: a message's accessible value holds its code
blocks' lines, with their marks`. Both failed first (CodeMarksTest.cpp:325; 335 and 336). Breaks: ChatView's
`proseMarkdown` back to `proseText` (fails 325); the code lines left out of `shownText` (fails 335, 336).

**One pairing (22:28).** REV found the per-line pairing of `proseMarkdown` wider than said: a span that crossed a line
shifted the pairing of every later span in its paragraph (its example, `use \`a` / `b\` then \`rm<U+202E>x\``, lost the
mark of a span wholly on one line). Mend: `proseMarkdown` is gone; `layout()` reads the raw text (a line's CR LF
ending removed) and `flow()` makes each piece drawable AFTER `inlinePieces` has paired it, a code piece as
`Text::code`, the rest as prose: one pairing, the same for what is shown as code and what is paired as code. Lines and
raw lines are the same lines now. Case: `assistant: inline code is paired once: a span across a line break does not
shift the next span's marks` (failed first at CodeMarksTest.cpp:347). Break: a code piece made drawable as prose
(fails 325 and 347).
