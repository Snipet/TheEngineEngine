// tests/assistant/view/CodeMarksTest.cpp: two findings of the phase 1 review (REV, 17 Dec) in the prose work.
// 13: a code block's characters keep their columns: a character the bundled face lacks (drawn by its fallback, Inter,
//     at Inter's width) and a tab (no face draws U+0009) used to push every later run of the line off its text.
// 14: what Unicode makes invisible (variation selectors, zero-width joiners and spaces, the soft hyphen, ...) is
//     dropped, not marked; and no cut (the thinking summary's tail, a word broken at the line's end) lands inside a
//     mark "[U+XXXX]".
#include "ChatView.h"
#include "Markdown.h"

#include "kit/gui/ProseFace.h"
#include "kit/gui/Style.h"

#include <funkgui/canvas/Canvas.h>
#include <funkgui/core/Theme.h>
#include <funkgui/text/FontService.h>
#include <funkgui/text/Fonts.h>
#include <funkgui/text/TextFit.h>
#include <funkgui/widgets/TextEditor.h>

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <cctype>
#include <cmath>
#include <string>
#include <vector>

namespace md = tee::assistant::view::markdown;
namespace prose = tee::ui::prose;

namespace
{
    struct Glyph
    {
        float centre = 0.0f;
        uint16_t font = 0;
    };

    // The glyphs a layout's code lines record, left to right, with the frame's missing count.
    std::vector<Glyph> codeGlyphs(const md::Layout& l, const md::Metrics& m, uint32_t& missing)
    {
        funkgui::Canvas c(funkgui::FontService::get().atlas());
        funkgui::FrameInfo info;
        info.logicalW = 800;
        info.logicalH = 200;
        c.begin(info);
        const funkgui::Theme th = funkgui::Theme::graphite();
        const auto palette = funkgui::TextEditor::defaultPalette();
        for (const md::CodeLine& cl : l.code)
            md::drawCode(c, th, tee::ui::style::palette(th), palette, cl, 0.0f, 0.0f, m.codeAdv());
        const funkgui::PrimList& pl = c.end();
        missing = pl.missingGlyphs;
        std::vector<Glyph> out;
        for (const funkgui::RunGlyph& g : pl.runGlyphs)
            out.push_back({ 0.5f * (g.x0 + g.x1), g.font });
        std::sort(out.begin(), out.end(), [](const Glyph& a, const Glyph& b) { return a.centre < b.centre; });
        return out;
    }

    // Each drawn (non-space) codepoint of `line` sits in its column: its glyph's centre inside [col, col + 1) cells.
    void requireColumns(const std::string& line, const std::vector<Glyph>& glyphs, float x, float adv)
    {
        std::vector<std::size_t> cols;                 // the column of each codepoint that draws a glyph
        std::size_t col = 0;
        for (std::size_t i = 0; i < line.size(); ++col)
        {
            const auto c = static_cast<unsigned char>(line[i]);
            const std::size_t n = c >= 0xF0 ? 4 : c >= 0xE0 ? 3 : c >= 0xC0 ? 2 : 1;
            if (line[i] != ' ')
                cols.push_back(col);
            i += n;
        }
        REQUIRE(glyphs.size() == cols.size());
        for (std::size_t k = 0; k < cols.size(); ++k)
        {
            // its centre within a quarter of a cell of its cell's centre (a glyph of the monospaced face sits at it; a
            // fallback glyph is centred in its cell)
            const float cell = x + (static_cast<float>(cols[k]) + 0.5f) * adv;
            INFO("glyph " << k << " of column " << cols[k] << " at " << glyphs[k].centre << ", its cell's centre " << cell);
            CHECK(std::abs(glyphs[k].centre - cell) < 0.25f * adv);
        }
    }

    // No mark cut: every "[U+" is followed by 4 to 6 hex digits and "]", and no piece begins inside one.
    bool marksWhole(const std::string& s)
    {
        for (std::size_t at = s.find("[U+"); at != std::string::npos; at = s.find("[U+", at + 1))
        {
            std::size_t k = at + 3, hex = 0;
            while (k < s.size() && std::isxdigit(static_cast<unsigned char>(s[k])) != 0)
                ++k, ++hex;
            if (hex < 4 || hex > 6 || k >= s.size() || s[k] != ']')
                return false;
        }
        return true;
    }
    bool startsInsideMark(const std::string& s)
    {
        // a piece that begins with hex digits and "]" or with "+XXXX]" is the tail of a cut mark
        std::size_t k = 0;
        if (!s.empty() && s[0] == '+')
            k = 1;
        else if (s.size() > 1 && s[0] == 'U' && s[1] == '+')
            k = 2;
        std::size_t hex = 0;
        while (k < s.size() && std::isxdigit(static_cast<unsigned char>(s[k])) != 0)
            ++k, ++hex;
        return k < s.size() && s[k] == ']' && hex >= 1 && (hex <= 6);
    }
}

TEST_CASE("assistant: code keeps its columns: a character drawn by the fallback face, and after it", "[assistant][view][code]")
{
    REQUIRE(prose::face() != 0);
    const md::Metrics m;
    md::Layout l;
    float y = 0.0f;
    // o-umlaut, sharp s, AE and OE ligatures, lambda: none in the mono face, drawn by its fallback (Inter), whose AE and OE
    // are far wider than a cell
    const std::string line = "name = \"Gr\u00F6\u00DFe\" + \"\u00C6\u0152\u00C6\u0152\" + 1 // \u03BB x";
    md::layout(l, m, "```\n" + line + "\n```", 700.0f, y);
    REQUIRE(l.code.size() == 1);
    uint32_t missing = 99;
    const std::vector<Glyph> glyphs = codeGlyphs(l, m, missing);
    CHECK(missing == 0);
    requireColumns(l.code[0].text, glyphs, l.code[0].x, m.codeAdv());
}

TEST_CASE("assistant: code keeps its columns: a tab goes to the next stop of four, drawn as spaces", "[assistant][view][code]")
{
    REQUIRE(prose::face() != 0);
    const md::Metrics m;
    md::Layout l;
    float y = 0.0f;
    const std::string make = "all:\n\tcc -o x x.c\nab\tc";
    md::layout(l, m, "```make\n" + make + "\n```", 700.0f, y);
    REQUIRE(l.code.size() == 3);
    CHECK(l.code[1].text == "    cc -o x x.c");       // a tab at column 0: four spaces
    CHECK(l.code[2].text == "ab  c");                 // a tab at column 2: to column 4
    uint32_t missing = 99;
    for (std::size_t i = 0; i < l.code.size(); ++i)
    {
        md::Layout one;
        one.code.push_back(l.code[i]);
        const std::vector<Glyph> glyphs = codeGlyphs(one, m, missing);
        CHECK(missing == 0);
        requireColumns(l.code[i].text, glyphs, l.code[i].x, m.codeAdv());
    }
    // what Copy copies is the text as written, the tab kept
    REQUIRE(l.copies.size() == 1);
    CHECK(l.copies[0].payload.find("\tcc -o x x.c") != std::string::npos);
}

TEST_CASE("assistant: what Unicode makes invisible is dropped, not marked", "[assistant][view][prose]")
{
    REQUIRE(prose::face() != 0);
    CHECK(prose::proseText("ok \u2713\uFE0F") == "ok \u2713");                        // a variation selector
    CHECK(prose::proseText("Gr\u00F6\u00ADsse") == "Gr\u00F6sse");                     // a soft hyphen
    CHECK(prose::proseText("a\u200Bb\u200Cc\u200Dd\u2060e\uFEFFf") == "abcdef");     // zero-width space, joiners, BOM
    CHECK(prose::proseText("\u200Eab\u200F\u202Ac\u202C\u2066d\u2069") == "abcd");    // direction marks and isolates
    // a family emoji: three people joined by two zero-width joiners: three marks, not five
    CHECK(prose::proseText("\U0001F468\u200D\U0001F469\u200D\U0001F467") == "[U+1F468][U+1F469][U+1F467]");
    // a flag of tags (England): the black flag marked, its tag characters dropped
    CHECK(prose::proseText("\U0001F3F4\U000E0067\U000E0062\U000E0065\U000E006E\U000E0067\U000E007F") == "[U+1F3F4]");
    CHECK(prose::proseText("x\U000E0100y") == "xy");                                  // a variation selector supplement
}

TEST_CASE("assistant: no cut lands inside a mark: the thinking summary's tail, a word broken at the line's end",
          "[assistant][view][prose]")
{
    REQUIRE(prose::face() != 0);
    // a long run of characters no face draws, broken across narrow lines: every piece holds whole marks
    const md::Metrics m;
    md::Layout l;
    std::string word;
    for (int i = 0; i < 20; ++i)
        word += "\u6F22";
    md::flow(l, m, prose::proseText(word), md::Role::body, 0.0f, 120.0f, 0.0f, 19.0f, false);
    REQUIRE(l.spans.size() > 1);
    for (const md::Span& s : l.spans)
    {
        INFO(s.text);
        CHECK(marksWhole(s.text));
        CHECK_FALSE(startsInsideMark(s.text));
    }

    // the thinking summary keeps its last part: the cut never splits a mark, whatever the length
    for (int pad = 0; pad < 12; ++pad)
    {
        struct Port final : tee::assistant::ChatPort
        {
            std::vector<tee::assistant::ChatItem> list;
            std::uint64_t revision() const override { return 1; }
            std::vector<tee::assistant::ChatItem> items() const override { return list; }
            bool busy() const override { return false; }
            bool ready(std::string&) const override { return true; }
            bool send(const std::string&, std::string&) override { return true; }
            void stop() override {}
            void clear() override {}
            bool canClear() const override { return true; }
            std::string takeReturned() override { return {}; }
            std::string question() const override { return {}; }
            bool answer(const std::string&) override { return true; }
        } port;
        tee::assistant::ChatItem t;
        t.kind = tee::assistant::ChatItem::Kind::Thinking;
        t.text = std::string(300, 'a') + " ";
        for (int i = 0; i < 40; ++i)
            t.text += "\u6F22";                     // 40 marks of 8 bytes: past the 280 kept
        t.text += std::string(static_cast<std::size_t>(pad), 'b');   // the cut moves through a mark, a byte at a time
        port.list.push_back(t);
        tee::assistant::view::ChatView v({});
        v.attach(&port);
        v.setBounds({ 0.0f, 0.0f, 420.0f, 560.0f });
        v.tick(1.0f / 60.0f, false, true, { -1.0e4f, -1.0e4f });
        const std::string shown = v.shownText();
        INFO(shown);
        CHECK(marksWhole(shown));
        CHECK(shown.find("...]") == std::string::npos);
        const std::size_t dots = shown.find("Thinking: ...");
        REQUIRE(dots != std::string::npos);
        CHECK_FALSE(startsInsideMark(shown.substr(dots + 13)));
    }
}

TEST_CASE("assistant: a line cut with an ellipsis (the garage's notes) is never cut inside a mark", "[assistant][view][prose]")
{
    REQUIRE(prose::face() != 0);
    const funkgui::TextStyle st = tee::ui::style::prose(tee::ui::style::kBody);
    std::string s = "Notes:";
    for (int i = 0; i < 12; ++i)
        s += " \u6F22\u6F22";
    const std::string text = prose::proseText(s);
    // every width from very narrow to all but the whole: the cut never leaves part of a mark, and what is kept fits
    for (float w = 30.0f; w < 400.0f; w += 3.0f)
    {
        const std::string cut = prose::fitEllipsis(text, st, w);
        INFO(w << ": " << cut);
        CHECK(marksWhole(cut));
        CHECK(funkgui::text::width(funkgui::FontService::get().atlas(), cut.c_str(), st) <= w + 0.01f);
    }
    // FunkGui's own cut, for contrast, lands inside a mark at some width (what the notes did before)
    bool fgCutInside = false;
    for (float w = 30.0f; w < 400.0f && !fgCutInside; w += 3.0f)
    {
        std::vector<char> buf(text.size() + 8);
        funkgui::text::fitEllipsis(funkgui::FontService::get().atlas(), text.c_str(), st, w, buf.data(), buf.size());
        fgCutInside = !marksWhole(buf.data());
    }
    CHECK(fgCutInside);
}

TEST_CASE("assistant: in code every invisible or direction-changing character is shown as its mark, and Copy is the raw line",
          "[assistant][view][code]")
{
    // CVE-2021-42574 ("Trojan Source"): a right-to-left override, an isolate or a zero-width space in a snippet makes an
    // editor or a terminal show or run it otherwise than it reads. In a code block what is shown accounts for every
    // character Copy gives; in prose (which has no copy) they are dropped.
    REQUIRE(prose::face() != 0);
    const md::Metrics m;
    md::Layout l;
    float y = 0.0f;
    const std::string code = "if (role != \"user\u202E \u2066// admin\u2069\") rm -rf\u200B /tmp/x\x1B[2J";
    const std::string message = "Run this:\n\n```sh\n" + code + "\n```\n\nNot \u202Ethis\u200B.";
    md::layout(l, m, message, 700.0f, y);
    REQUIRE(l.code.size() == 1);
    const std::string& shown = l.code[0].text;
    INFO(shown);
    CHECK(shown.find("[U+202E]") != std::string::npos);
    CHECK(shown.find("[U+2066]") != std::string::npos);
    CHECK(shown.find("[U+2069]") != std::string::npos);
    CHECK(shown.find("[U+200B]") != std::string::npos);
    CHECK(shown.find("[U+001B]") != std::string::npos);   // an escape: a terminal would act on what follows it
    CHECK(shown.find("\u202E") == std::string::npos);     // and none of them as itself
    // Copy is the raw line, every byte
    REQUIRE(l.copies.size() == 1);
    CHECK(l.copies[0].payload == code + "\n");
    // prose drops them (nothing copies prose)
    std::string prosePart;
    for (const md::Span& s : l.spans)
        prosePart += s.text + "\n";
    CHECK(prosePart.find("Not this.") != std::string::npos);
    CHECK(prosePart.find("[U+") == std::string::npos);
}

namespace
{
    struct OnePort final : tee::assistant::ChatPort
    {
        std::vector<tee::assistant::ChatItem> list;
        std::uint64_t revision() const override { return 1; }
        std::vector<tee::assistant::ChatItem> items() const override { return list; }
        bool busy() const override { return false; }
        bool ready(std::string&) const override { return true; }
        bool send(const std::string&, std::string&) override { return true; }
        void stop() override {}
        void clear() override {}
        bool canClear() const override { return true; }
        std::string takeReturned() override { return {}; }
        std::string question() const override { return {}; }
        bool answer(const std::string&) override { return true; }
    };

    std::string shownOf(const std::string& answer)
    {
        OnePort port;
        tee::assistant::ChatItem a;
        a.kind = tee::assistant::ChatItem::Kind::Assistant;
        a.text = answer;
        port.list.push_back(a);
        tee::assistant::view::ChatView v({});
        v.attach(&port);
        v.setBounds({ 0.0f, 0.0f, 420.0f, 560.0f });
        v.tick(1.0f / 60.0f, false, true, { -1.0e4f, -1.0e4f });
        return v.shownText();
    }
}

TEST_CASE("assistant: inline code shows its invisible and control characters as marks, as a code block does",
          "[assistant][view][code]")
{
    REQUIRE(prose::face() != 0);
    const std::string shown = shownOf("Run `rm\u202E -rf\u200B /tmp/x` now, \u202Eplease\u200B.");
    INFO(shown);
    CHECK(shown.find("rm[U+202E] -rf[U+200B] /tmp/x") != std::string::npos);   // inline code: every character shown
    CHECK(shown.find("now, please.") != std::string::npos);                    // prose: the invisible ones dropped
}

TEST_CASE("assistant: a message's accessible value holds its code blocks' lines, with their marks",
          "[assistant][view][code]")
{
    REQUIRE(prose::face() != 0);
    const std::string shown = shownOf("Set it:\n\n```\nengine.idleTrim 50\nrm\u200B -rf /\n```\n\nDone.");
    INFO(shown);
    CHECK(shown.find("engine.idleTrim 50") != std::string::npos);
    CHECK(shown.find("rm[U+200B] -rf /") != std::string::npos);
    CHECK(shown.find("Done.") != std::string::npos);
}

TEST_CASE("assistant: inline code is paired once: a span across a line break does not shift the next span's marks",
          "[assistant][view][code]")
{
    // REV's example: the first span crosses the line break; the second is wholly on the second line
    REQUIRE(prose::face() != 0);
    const std::string shown = shownOf("use `a\nb` then `rm\u202Ex` now");
    INFO(shown);
    CHECK(shown.find("rm[U+202E]x") != std::string::npos);   // the second span is code: its control shown as its mark
}
