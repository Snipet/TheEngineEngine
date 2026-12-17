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
