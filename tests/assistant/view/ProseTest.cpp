// tests/assistant/view/ProseTest.cpp: the prose face the chat is set in (ui/kit/gui/ProseFace.h, style::prose in
// Style.h): Inter loads from the embedded bytes with the bundled face as its fallback, draws proportionally and kerned
// at the bundled face's x-height, keeps UTF-8 whole, and marks what no face draws instead of dropping it.
#include "kit/gui/ProseFace.h"
#include "kit/gui/Style.h"

#include <funkgui/canvas/Canvas.h>
#include <funkgui/core/Theme.h>
#include <funkgui/text/FontService.h>
#include <funkgui/text/Fonts.h>
#include <funkgui/text/TextFit.h>

#include <catch2/catch_test_macros.hpp>

#include <cmath>
#include <string>

namespace prose = tee::ui::prose;

TEST_CASE("assistant: the prose face loads: Inter 4.0, kerned, Greek and the signs, the bundled face its fallback",
          "[assistant][view][prose]")
{
    INFO(prose::why());
    const uint16_t f = prose::face();
    REQUIRE(f != 0);
    REQUIRE(prose::face() == f);                                    // once a process
    funkgui::fonts::FontInfo fi;
    REQUIRE(funkgui::fonts::info(f, fi));
    CHECK(fi.family == "Inter Variable");                      // the pin's InterVariable.ttf (cmake/TeePins.cmake)
    CHECK_FALSE(fi.kerningOff);

    const auto& atlas = funkgui::FontService::get().atlas();
    const funkgui::TextStyle mono{ 12.0f, 0.0f, 0.0f, false };
    const funkgui::TextStyle st = tee::ui::style::prose(mono);
    CHECK(st.font == f);
    CHECK(st.weight == mono.weight);
    // the same x-height as the bundled face's at that px: kXHeightRatio holds to the faces within 0.5 %
    const float xm = funkgui::text::metrics(mono).xHeight;
    funkgui::TextStyle unscaled = mono;
    unscaled.font = f;
    CHECK(std::abs(prose::kXHeightRatio - xm / funkgui::text::metrics(unscaled).xHeight) < 0.005f * prose::kXHeightRatio);
    CHECK(std::abs(funkgui::text::metrics(st).xHeight - xm) < 0.025f);
    CHECK(st.px == mono.px * prose::kXHeightRatio);
    // proportional: "iiii" narrower than "MMMM" (in the bundled face they are equal)
    CHECK(funkgui::text::width(atlas, "iiii", st) < 0.5f * funkgui::text::width(atlas, "MMMM", st));
    CHECK(funkgui::text::width(atlas, "iiii", mono) == funkgui::text::width(atlas, "MMMM", mono));
    // kerned
    float kerned[6], plain[6];
    funkgui::text::positions(atlas, "AVATAR", st, kerned, 6, true);
    funkgui::text::positions(atlas, "AVATAR", st, plain, 6, false);
    CHECK(kerned[5] < plain[5] - 1.0f);
    // what an answer about an engine is written with, in the face itself: Greek, the common signs, sub- and superscripts
    for (const uint32_t cp : { 0x03BBu, 0x03B3u, 0x03B7u, 0x03B8u, 0x03C1u, 0x03BCu, 0x03C9u, 0x03C6u, 0x0394u, 0x03A3u,
                               0x221Au, 0x222Bu, 0x2248u, 0x2264u, 0x2265u, 0x221Eu, 0x00B2u, 0x2082u, 0x2192u, 0x2022u })
        CHECK(funkgui::fonts::hasGlyph(f, cp, false));
    // every sign the bundled face draws past ASCII draws in prose too (the fallback keeps it so)
#define FUNKGUI_GLYPH(c, name) CHECK(prose::draws(c));
#include <funkgui/text/Glyphs.def>
#undef FUNKGUI_GLYPH
}

TEST_CASE("assistant: the prose face is the variable face's default instance, Regular, as measured", "[assistant][view][prose]")
{
    // The pin is a variable face (InterVariable.ttf) and FunkGui draws its default instance (funkgui/text/Fonts.h). These
    // are that instance's numbers at 12 px as measured on FunkGui b9690f4 (docs/handoffs/fg5-fonts.md, section 3): the
    // same as the static Inter 4.0 Regular and FunkGui's own Latin subset of it. A FunkGui that read the face's
    // variations otherwise (another instance, another weight) fails here.
    const uint16_t f = prose::face();
    REQUIRE(f != 0);
    const auto& atlas = funkgui::FontService::get().atlas();
    funkgui::TextStyle st{ 12.0f, 0.0f, 0.0f, false };
    st.font = f;
    CHECK(std::abs(funkgui::text::metrics(st).xHeight - 5.414f) < 0.002f);
    CHECK(std::abs(funkgui::text::width(atlas, "The idle is set by the throttle stop; raise it a little and the engine holds 850 rpm.",
                                        st) - 369.60f) < 0.01f);
    float kerned[6], plain[6];
    funkgui::text::positions(atlas, "AVATAR", st, kerned, 6, true);
    funkgui::text::positions(atlas, "AVATAR", st, plain, 6, false);
    CHECK(std::abs(kerned[5] - 37.11f) < 0.01f);
    CHECK(std::abs(plain[5] - 40.15f) < 0.01f);
}

TEST_CASE("assistant: prose text keeps UTF-8 whole and marks what no face draws", "[assistant][view][prose]")
{
    REQUIRE(prose::face() != 0);
    // kept as itself: accents, typographic punctuation, the signs of the fallback
    const std::string kept = "Caf\u00E9 \u2018a\u2019 \u201Cb\u201D \u2014 1\u2026 \u2022 85\u00B0C \u2192 \u2264 \u221E "
                             "\u03BB \u03B3 \u03B7 \u221A\u222B x\u2082 m\u00B2";
    CHECK(prose::proseText(kept) == kept);
    // marked: what neither face has (a heavy check mark, the proportional-to sign, CJK, an emoji)
    CHECK(prose::proseText("ok \u2714 \u221D \u6F22 \U0001F642!") == "ok [U+2714] [U+221D] [U+6F22] [U+1F642]!");
    // malformed: a stray continuation, a short sequence, an overlong slash, a surrogate
    CHECK(prose::proseText("a\x80z") == "a[?]z");
    CHECK(prose::proseText("a\xE2\x82") == "a[?][?]");
    CHECK(prose::proseText("\xC0\xAF") == "[?][?]");
    CHECK(prose::proseText("\xED\xA0\x80") == "[?][?][?]");
    // controls: line breaks and tabs kept, the rest dropped
    CHECK(prose::proseText("a\nb\tc\x01\x7F\u0085d") == "a\nb\tcd");

    // drawn, nothing is missing: every codepoint of what proseText gives has a glyph
    const auto& atlas = funkgui::FontService::get().atlas();
    funkgui::Canvas c(atlas);
    funkgui::FrameInfo info;
    info.logicalW = 600;
    info.logicalH = 40;
    c.begin(info);
    const std::string shown = prose::proseText(kept + " ok \u2714 \u6F22 \U0001F642 \xFF");
    c.text(shown.c_str(), 4.0f, 4.0f, tee::ui::style::prose({ 12.0f, 0.0f, 0.0f, false }), funkgui::Theme::graphite().ink100);
    const funkgui::PrimList& pl = c.end();
    CHECK(pl.missingGlyphs == 0);
    CHECK(pl.rejected == 0);
    CHECK_FALSE(pl.textRuns.empty());
}

#include "kit/gui/Tooltip.h"

TEST_CASE("assistant: the hover help sets its sentence in the prose face, UTF-8 whole", "[assistant][view][prose]")
{
    REQUIRE(prose::face() != 0);
    tee::ui::Tooltip tip;
    tip.show("Coolant", "Its temperature at the head, in \u00B0C \u2014 \u2264 120 is safe; \u03BB is drawn, \u221D and \u6F22 are marked.",
             "C, 20 to 130", { 100.0f, 100.0f, 40.0f, 20.0f }, 800.0f, 600.0f);
    REQUIRE(tip.shown());
    const std::string t = tip.text();
    INFO(t);
    CHECK(t.find("\u00B0C \u2014 \u2264 120") != std::string::npos);
    CHECK(t.find("\u03BB is drawn") != std::string::npos);
    CHECK(t.find("[U+221D]") != std::string::npos);
    CHECK(t.find("[U+6F22]") != std::string::npos);
    CHECK(tip.box().w <= tee::ui::Tooltip::kMaxWidth + 0.5f);
    // drawn: the sentence in the prose face, the title and the facts in the bundled one, nothing missing
    funkgui::Canvas c(funkgui::FontService::get().atlas());
    funkgui::FrameInfo info;
    info.logicalW = 800;
    info.logicalH = 600;
    c.begin(info);
    tip.draw(c, funkgui::Theme::graphite());
    const funkgui::PrimList& pl = c.end();
    CHECK(pl.missingGlyphs == 0);
    CHECK(pl.rejected == 0);
    REQUIRE_FALSE(pl.textRuns.empty());
    for (const funkgui::TextRun& r : pl.textRuns)
        CHECK(r.font == prose::face());
    CHECK(pl.textRuns.front().bounds.right() <= tip.box().right());
}

TEST_CASE("assistant: the prose faces are the first this process loads (the fingerprint hashes a face's id: D-6)",
          "[assistant][view][prose]")
{
    // FunkGui's fingerprint mixes a loaded face's id (its load order in the process) into the text hash
    // (src/canvas/Fingerprint.cpp:259 and 269 at b9690f4), so the goldens of prose hold only while the prose face and
    // the code face are ids 1 and 2. Anything that loads a face before ProseFace in this process fails here.
    INFO(prose::why());
    CHECK(prose::loadedFirst());
    CHECK(prose::face() == 1);
    CHECK(prose::codeFace() == 2);
}
