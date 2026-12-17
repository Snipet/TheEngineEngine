// ui/kit/gui/ProseFace.h: the face prose is set in, and how its text is made safe to draw (FG5,
// docs/handoffs/fg5-fonts.md).
//
// Prose (the chat's words, the hover help's sentences, a build's notes) is set in a proportional face, Inter 4.0 (the
// pin `inter` of cmake/TeePins.cmake: InterVariable.ttf drawn at its default instance, Regular; SIL OFL 1.1; embedded
// in this library at build time: ui/CMakeLists.txt; configured alone, ui/ embeds FunkGui's Latin subset instead),
// registered once a process in FunkGui's font registry (funkgui/text/Fonts.h) under "TeeProse", with the bundled
// monospaced face's bytes loaded as its fallback ("TeeProseMono": with Inter whole it adds nothing today; it keeps the
// bundled face's signs drawn should the face ever be a subset again). Latin, Greek, the common mathematical signs,
// super- and subscripts and arrows draw. Figures, labels, readouts, tables and code stay in the bundled face (font 0):
// a style is prose only through style::prose (Style.h), never by default.
//
// Text stays UTF-8, whole. A codepoint that neither face draws is never dropped silently: proseText() replaces it with
// a named mark, "[U+1F642]", so the owner sees that something was there and what. A malformed sequence is "[?]"; a
// control other than a line break or a tab is dropped (as asciiText does). With no face (it could not be loaded:
// why()), prose is set in the bundled face, and what that lacks is marked the same way.
//
//   const funkgui::TextStyle st = tee::ui::style::prose(tee::ui::style::kBody);
//   const std::string shown = tee::ui::prose::proseText(utf8);
//   canvas.text(shown.c_str(), x, y, st, ink);
//
// Threads: any (FunkGui's registry locks; the first call loads, once).
#pragma once

#include <funkgui/text/TextStyle.h>

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>

namespace tee::ui::prose
{
    // Prose px per bundled-face px, so that Inter's x-height equals the bundled face's (a line of prose beside a line
    // of figures reads one size). Measured with funkgui::text::metrics at 12 px on FunkGui b9690f4: the bundled face's
    // x-height 5.00 px, Inter's 5.41 px. ProseTest's "the prose face loads" holds it to the faces within 0.5 %.
    inline constexpr float kXHeightRatio = 0.9243f;

    // The face's id in FunkGui's registry, loaded and prewarmed on the first call; 0 when it could not be loaded
    // (why() says why), and then prose is set in the bundled face.
    uint16_t face();
    const std::string& why();
    // The bundled face's bytes loaded as a face, with the prose face as its fallback: code among prose (the chat's
    // inline code and code blocks) is set in it, so that the same codepoints draw in code as in prose. Its glyphs are
    // the bundled face's; it is a text run, not the bundled atlas. 0 with no prose face.
    uint16_t codeFace();

    // Whether the prose face and the code face were the first two faces this process loaded (ids 1 and 2). FunkGui's
    // fingerprint hashes a loaded face's id, which is its load order (finding D-6), so the goldens of prose hold only
    // while nothing loads a face before these: a test process checks this (ProseTest).
    bool loadedFirst();

    // Whether the face (with its fallback) draws the codepoint; with no face, whether the bundled atlas holds it.
    bool draws(uint32_t codepoint);

    // utf8 made safe to draw in the prose face: each codepoint it draws kept as is, each other one replaced by
    // "[U+XXXX]" (4 to 6 upper-case hex digits), a malformed sequence by "[?]", controls but '\n' and '\t' dropped.
    // Characters Unicode makes invisible (Default_Ignorable_Code_Point: variation selectors, zero-width joiners and
    // spaces, the soft hyphen, direction marks, tags...) are dropped from prose, not marked.
    //
    // Code (Text::code: a code block's line) is shown otherwise, because what a person sees there must account for
    // every character a Copy gives (CVE-2021-42574, "Trojan Source": a right-to-left override, an isolate or a
    // zero-width space makes an editor or a terminal show or run a snippet otherwise than it reads): every invisible
    // character, and every control but the tab (C0, DEL and C1: an escape makes a terminal act on what follows it), is
    // shown as its mark, whether a face draws it or not. Nothing is dropped from code but a malformed sequence's bytes,
    // shown as "[?]".
    enum class Text : uint8_t { prose, code };
    std::string proseText(std::string_view utf8, Text kind = Text::prose);

    // Where text made by proseText may be cut: the largest place <= at (cutBefore) or the smallest >= at (cutAfter)
    // that is a codepoint's start and not inside a mark, so that no cut leaves "[U+6F" on one side and "22]" on the other.
    std::size_t cutBefore(std::string_view s, std::size_t at);
    std::size_t cutAfter(std::string_view s, std::size_t at);

    // s cut to fit w in st with an ellipsis (funkgui::text::fitEllipsis), the cut never inside a mark.
    std::string fitEllipsis(const std::string& s, const funkgui::TextStyle& st, float w);
}
