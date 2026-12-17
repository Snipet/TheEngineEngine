// assistant/view/Markdown.cpp: from TestingPlayground, Source/editor/Markdown.cpp at 47bac40327ed9e8e59928500de9f3beb63fe8636 (assistant/view/SEED.tsv); what was changed: as Markdown.h says, code blocks drawn plain (no FMinus highlighting rules), and draw() in the owner's palette.
// Source/editor/Markdown.cpp: see Markdown.h. Moved out of ChatView.cpp as it was (the links aside); FG5: set in the
// prose face and laid out by measure (Markdown.h).
#include "Markdown.h"

#include "kit/gui/Items.h"
#include "kit/gui/ProseFace.h"

#include <funkgui/text/FontService.h>
#include <funkgui/text/Fonts.h>
#include <funkgui/text/TextFit.h>
#include <funkgui/widgets/TextEditor.h>

#include <algorithm>
#include <cctype>
#include <cmath>
#include <optional>

namespace tee::assistant::view::markdown
{
    funkgui::TextStyle styleOf(Role r)
    {
        using R = Role;
        namespace st = tee::ui::style;
        switch (r)
        {
            case R::strong: return st::prose(st::kStrong);
            case R::h1: return st::prose(st::kH1);
            case R::h2: return st::prose(st::kH2);
            case R::h3: return st::prose(st::kH3);
            case R::smallCode: return st::proseCode(st::kSmall);
            case R::code: return st::proseCode(st::kBody);
            case R::small:
            case R::faint:
            case R::quote: return st::prose(st::kSmall);
            case R::smallStrong:
            case R::accent: return st::prose(st::kSmallStrong);
            case R::body:
            case R::dim:
            case R::danger: break;
        }
        return st::prose(st::kBody);
    }

    funkgui::Col colourOf(Role r, const tee::ui::style::Palette& p)
    {
        using R = Role;
        switch (r)
        {
            case R::dim:
            case R::small:
            case R::quote: return p.dim;
            case R::faint: return p.faint;
            case R::danger: return p.danger;
            case R::accent: return p.accent;
            case R::body:
            case R::strong:
            case R::code:
            case R::smallCode:
            case R::h1:
            case R::h2:
            case R::h3:
            case R::smallStrong: break;
        }
        return p.text;
    }

    std::string proseMarkdown(std::string_view raw)
    {
        using tee::ui::prose::Text;
        std::string out;
        out.reserve(raw.size());
        std::size_t lineStart = 0;
        while (lineStart <= raw.size())
        {
            const std::size_t lineEnd = std::min(raw.find('\n', lineStart), raw.size());
            const std::string_view line = raw.substr(lineStart, lineEnd - lineStart);
            // inline code as inlinePieces pairs it: a backtick, and the next one not just after it
            std::size_t from = 0;
            for (std::size_t i = 0; i < line.size(); ++i)
            {
                if (line[i] != '`')
                    continue;
                const std::size_t j = line.find('`', i + 1);
                if (j == std::string_view::npos || j <= i + 1)
                    continue;
                out += tee::ui::prose::proseText(line.substr(from, i + 1 - from));
                out += tee::ui::prose::proseText(line.substr(i + 1, j - i - 1), Text::code);
                out += '`';
                from = j + 1;
                i = j;
            }
            out += tee::ui::prose::proseText(line.substr(from));
            if (lineEnd == raw.size())
                break;
            out += '\n';
            lineStart = lineEnd + 1;
        }
        return out;
    }

    std::vector<std::string> splitLines(const std::string& s)
    {
        std::vector<std::string> out;
        std::size_t start = 0;
        while (true)
        {
            const std::size_t end = s.find('\n', start);
            out.push_back(s.substr(start, end == std::string::npos ? std::string::npos : end - start));
            if (end == std::string::npos)
                break;
            start = end + 1;
        }
        return out;
    }

    std::string trimLeft(const std::string& s)
    {
        std::size_t i = 0;
        while (i < s.size() && (s[i] == ' ' || s[i] == '\t'))
            ++i;
        return s.substr(i);
    }

    namespace
    {
        int leadingSpaces(const std::string& s)
        {
            int n = 0;
            for (const char c : s)
            {
                if (c == ' ')
                    ++n;
                else if (c == '\t')
                    n += 4;
                else
                    break;
            }
            return n;
        }

        // "- item", "* item", "+ item": the item's text; else nullopt.
        std::optional<std::string> bulletItem(const std::string& trimmed)
        {
            if (trimmed.size() >= 2 && (trimmed[0] == '-' || trimmed[0] == '*' || trimmed[0] == '+') && trimmed[1] == ' ')
                return trimmed.substr(2);
            return std::nullopt;
        }

        // "12. item" or "12) item": the number and the text; else nullopt.
        std::optional<std::pair<std::string, std::string>> numberedItem(const std::string& trimmed)
        {
            std::size_t i = 0;
            while (i < trimmed.size() && i < 3 && std::isdigit(static_cast<unsigned char>(trimmed[i])) != 0)
                ++i;
            if (i == 0 || i + 1 >= trimmed.size() || (trimmed[i] != '.' && trimmed[i] != ')') || trimmed[i + 1] != ' ')
                return std::nullopt;
            return std::make_pair(trimmed.substr(0, i + 1), trimmed.substr(i + 2));
        }

        int headingLevel(const std::string& trimmed)
        {
            int n = 0;
            while (n < static_cast<int>(trimmed.size()) && trimmed[static_cast<std::size_t>(n)] == '#')
                ++n;
            return n >= 1 && n <= 6 && static_cast<int>(trimmed.size()) > n && trimmed[static_cast<std::size_t>(n)] == ' ' ? n : 0;
        }

        bool isRule(const std::string& trimmed)
        {
            if (trimmed.size() < 3)
                return false;
            const char c = trimmed[0];
            if (c != '-' && c != '*' && c != '_')
                return false;
            return std::all_of(trimmed.begin(), trimmed.end(), [c](char x) { return x == c || x == ' '; });
        }

        // A piece of a paragraph in one role.
        struct Piece
        {
            std::string text;
            Role role;
            std::string url;                         // a link's (Options::links)
        };

        Role strongOf(Role base)
        {
            using R = Role;
            switch (base)
            {
                case R::small:
                case R::faint:
                case R::quote: return R::smallStrong;
                case R::h1:
                case R::h2:
                case R::h3:
                case R::accent: return base;
                case R::body:
                case R::strong:
                case R::code:
                case R::smallCode:
                case R::dim:
                case R::smallStrong:
                case R::danger: break;
            }
            return R::strong;
        }

        // Inline code in a paragraph of `base`: set at the base's size (a small one's at the small size), so that it
        // fills the cells it is laid out in.
        Role codeOf(Role base)
        {
            using R = Role;
            switch (base)
            {
                case R::small:
                case R::smallStrong:
                case R::faint:
                case R::quote:
                case R::accent:
                case R::smallCode: return R::smallCode;
                case R::body:
                case R::strong:
                case R::code:
                case R::h1:
                case R::h2:
                case R::h3:
                case R::dim:
                case R::danger: break;
            }
            return R::code;
        }

        bool isCode(Role r) { return r == Role::code || r == Role::smallCode; }

        // Inline markdown: `code` and **strong** (other marks stay as typed); with links, [text](url) too.
        std::vector<Piece> inlinePieces(const std::string& s, Role base, bool links)
        {
            std::vector<Piece> out;
            std::string cur;
            bool strong = false;
            const auto flush = [&] {
                if (!cur.empty())
                    out.push_back({ cur, strong ? strongOf(base) : base, {} });
                cur.clear();
            };
            for (std::size_t i = 0; i < s.size(); ++i)
            {
                if (s[i] == '`')
                {
                    const std::size_t j = s.find('`', i + 1);
                    if (j != std::string::npos && j > i + 1)
                    {
                        flush();
                        out.push_back({ s.substr(i + 1, j - i - 1), codeOf(base), {} });
                        i = j;
                        continue;
                    }
                }
                if (links && s[i] == '[')
                {
                    // [text](url): a text with no ] and an address with no space or ) (the changelog's own links).
                    const std::size_t j = s.find(']', i + 1);
                    const std::size_t k = j != std::string::npos && j + 1 < s.size() && s[j + 1] == '(' ? s.find(')', j + 2)
                                                                                                       : std::string::npos;
                    if (k != std::string::npos && j > i + 1 && k > j + 2 && s.find(' ', j + 2) > k)
                    {
                        flush();
                        out.push_back({ s.substr(i + 1, j - i - 1), strong ? strongOf(base) : base, s.substr(j + 2, k - j - 2) });
                        i = k;
                        continue;
                    }
                }
                if (s[i] == '*' && i + 1 < s.size() && s[i + 1] == '*')
                {
                    flush();
                    strong = !strong;
                    ++i;
                    continue;
                }
                cur += s[i];
            }
            flush();
            return out;
        }
    }

    float Metrics::width(std::string_view utf8, Role r) const
    {
        const std::string z(utf8);                // (text::width takes a C string)
        return funkgui::text::width(funkgui::FontService::get().atlas(), z.c_str(), styleOf(r));
    }

    float Metrics::codeAdv() const
    {
        if (code_ <= 0.0f)
            code_ = funkgui::text::width(funkgui::FontService::get().atlas(), "0000000000",
                                         tee::ui::style::proseCode(tee::ui::style::kCodeText)) / 10.0f;
        return code_;
    }

    namespace
    {
        constexpr float kInlineCodePad = 3.0f;    // inline code's box past its text, either side

        // The byte length of the UTF-8 sequence that starts with c (1 for a stray byte: proseText leaves none).
        std::size_t seqLen(unsigned char c)
        {
            return c >= 0xF0 ? 4 : c >= 0xE0 ? 3 : c >= 0xC0 ? 2 : 1;
        }

        // The bytes of s's first `n` codepoints.
        std::size_t bytesOf(const std::string& s, std::size_t from, std::size_t n)
        {
            std::size_t i = from;
            for (std::size_t k = 0; k < n && i < s.size(); ++k)
                i += seqLen(static_cast<unsigned char>(s[i]));
            return std::min(i, s.size()) - from;
        }

        std::size_t codepoints(const std::string& s)
        {
            std::size_t n = 0;
            for (std::size_t i = 0; i < s.size(); i += seqLen(static_cast<unsigned char>(s[i])))
                ++n;
            return n;
        }

        // The longest prefix of whole codepoints of s whose width in r's style is at most room (its bytes).
        std::size_t fitting(const std::string& s, Role r, float room)
        {
            const funkgui::TextStyle st = styleOf(r);
            const std::size_t n = codepoints(s);
            std::vector<float> xs(n);
            funkgui::text::positions(funkgui::FontService::get().atlas(), s.c_str(), st, xs.data(), n);
            std::size_t k = 0;
            while (k < n && xs[k] - st.tracking <= room)   // the first k + 1 codepoints' width (TextFit.h)
                ++k;
            return tee::ui::prose::cutBefore(s, bytesOf(s, 0, k));   // never inside a mark "[U+XXXX]"
        }
    }

    // ---- layout ---------------------------------------------------------------------------------------------------
    float flow(Layout& out, const Metrics& m, const std::string& paragraph, Role base, float x0, float w, float y,
               float lineH, bool markdown, const Options& options)
    {
        // a tab in prose is a space (no face draws U+0009; code blocks expand theirs: layoutCode)
        std::string text = paragraph;
        std::replace(text.begin(), text.end(), '\t', ' ');
        const std::vector<Piece> pieces = markdown ? inlinePieces(text, base, options.links)
                                                   : std::vector<Piece>{ { text, base, {} } };
        // Words: runs of pieces between spaces.
        struct Word
        {
            std::vector<Piece> parts;
        };
        std::vector<Word> words;
        Word cur;
        for (const Piece& p : pieces)
        {
            std::string run;
            for (const char ch : p.text)
            {
                if (ch == ' ')
                {
                    if (!run.empty())
                    {
                        cur.parts.push_back({ run, p.role, p.url });
                        run.clear();
                    }
                    if (!cur.parts.empty())
                    {
                        words.push_back(cur);
                        cur = Word{};
                    }
                }
                else
                    run += ch;
            }
            if (!run.empty())
            {
                cur.parts.push_back({ run, p.role, p.url });
            }
        }
        if (!cur.parts.empty())
            words.push_back(cur);
        if (words.empty())
            return y;

        const float sp = m.width(" ", base);      // a space between words, in the paragraph's style
        float x = 0.0f;                           // the pen on the current line, from x0
        bool lineHasText = false;
        const auto newLine = [&] {
            y += lineH;
            x = 0.0f;
            lineHasText = false;
        };
        const auto place = [&](const std::string& text, Role role, bool spaceBefore, const std::string& url) {
            const bool link = !url.empty();
            const bool codeRun = isCode(role);
            // where the text starts, from x0: inline code's own run inset by its box's pad (a prose space is narrower
            // than the box's edge)
            const bool merge = spaceBefore && !out.spans.empty() && out.spans.back().y == y && out.spans.back().role == role
                            && out.spans.back().link == link
                            && (!link || (!out.links.empty() && out.links.back().url == url && out.links.back().r.y == y));
            const float from = (spaceBefore ? x + sp : x) + (codeRun && !merge ? kInlineCodePad : 0.0f);
            float to = 0.0f;
            if (merge)
            {
                Span& last = out.spans.back();     // one span for a run of one role on a line, measured whole
                last.text += " " + text;
                to = last.x + m.width(last.text, role) - x0;
            }
            else
            {
                out.spans.push_back({ x0 + from, y, lineH, text, role, link });
                to = from + m.width(text, role);
            }
            if (link)
            {
                // Its place on this line, for the owner's hit: one rect a link a line.
                if (merge)
                    out.links.back().r.w = x0 + to - out.links.back().r.x;
                else
                    out.links.push_back({ { x0 + from, y, to - from, lineH }, url });
            }
            if (codeRun)
            {
                // Inline code's ground: one rounded box over the run, spaces included, its pad either side.
                if (merge && !out.shapes.empty() && out.shapes.back().kind == ShapeKind::inlineCode)
                    out.shapes.back().r.w = x0 + to + kInlineCodePad - out.shapes.back().r.x;
                else
                    out.shapes.push_back({ { x0 + from - kInlineCodePad, y + 2.0f, to - from + 2.0f * kInlineCodePad,
                                             lineH - 4.0f }, ShapeKind::inlineCode });
                to += kInlineCodePad;              // what follows starts past the box
            }
            x = to;
            lineHasText = true;
        };
        for (const Word& word : words)
        {
            const bool needSpace = lineHasText;
            float ww = 0.0f;
            for (const Piece& part : word.parts)
                ww += m.width(part.text, part.role) + (isCode(part.role) ? 2.0f * kInlineCodePad : 0.0f);
            if (lineHasText && x + sp + ww > w)
                newLine();
            bool first = true;
            for (const Piece& part : word.parts)
            {
                std::string rest = part.text;
                while (!rest.empty())
                {
                    const bool space = first && needSpace && lineHasText;
                    const float room = w - (space ? x + sp : x);
                    std::size_t take = room > 0.0f ? fitting(rest, part.role, room) : 0;
                    if (take == 0)
                    {
                        if (lineHasText)
                        {
                            newLine();
                            continue;
                        }
                        // not even one codepoint fits an empty line: it goes alone (a mark whole)
                        take = tee::ui::prose::cutAfter(rest, bytesOf(rest, 0, 1));
                    }
                    const std::string chunk = rest.substr(0, take);
                    rest.erase(0, take);
                    // A space goes before the word's first part when the line has text already.
                    place(chunk, part.role, space, part.url);
                    first = false;
                    if (!rest.empty())
                        newLine();
                }
            }
        }
        return y + lineH;
    }

    void layoutCode(Layout& out, const Metrics& m, const std::string& lang, const std::vector<std::string>& lines,
                    const std::string& copied, float w, float& y)
    {
        const float top = y;
        const float a = m.codeAdv();
        out.spans.push_back({ kCodePad, top + 3.0f, 18.0f, lang.empty() ? std::string("code") : lang, Role::faint });
        out.copies.push_back({ { w - 64.0f, top + 3.0f, 58.0f, 18.0f }, copied });
        y = top + kCodeHeader;
        const funkgui::text::KeywordHighlighter hl(funkgui::text::KeywordRules{});   // (this app's code blocks are plain: no FMinus rules)
        uint32_t state = 0;
        const auto cols = static_cast<std::size_t>(std::max(8.0f, std::floor((w - 2.0f * kCodePad) / a)));
        for (const std::string& written : lines)
        {
            // a tab to the next stop of four columns (one column a codepoint: drawCode keeps the grid); no face draws one
            std::string line;
            std::size_t col = 0;
            for (std::size_t i = 0; i < written.size(); i += seqLen(static_cast<unsigned char>(written[i])))
            {
                if (written[i] == '\t')
                {
                    const std::size_t to = (col / 4 + 1) * 4;
                    line.append(to - col, ' ');
                    col = to;
                    continue;
                }
                line.append(written, i, seqLen(static_cast<unsigned char>(written[i])));
                ++col;
            }
            std::vector<funkgui::text::Span> spans;
            state = hl.line(line, state, spans);
            std::size_t from = 0;
            do
            {
                // cols codepoints, the cut never inside a mark (a mark longer than the line goes whole)
                std::size_t len = tee::ui::prose::cutBefore(line, from + bytesOf(line, from, cols)) - from;
                if (len == 0 || len > line.size() - from)
                    len = tee::ui::prose::cutAfter(line, from + bytesOf(line, from, 1)) - from;
                CodeLine cl{ kCodePad, y, line.substr(from, len), {} };
                for (const funkgui::text::Span& s : spans)
                {
                    const int s0 = std::max(s.start, static_cast<int>(from));
                    const int s1 = std::min(s.end, static_cast<int>(from + len));
                    if (s1 > s0)
                        cl.spans.push_back({ s0 - static_cast<int>(from), s1 - static_cast<int>(from), s.style });
                }
                out.code.push_back(std::move(cl));
                y += tee::ui::style::kCodeLine;
                from += len;
            } while (from < line.size());
        }
        y += kCodePad - 4.0f;
        out.shapes.push_back({ { 0.0f, top, w, y - top }, ShapeKind::codeCard });
    }

    void layout(Layout& out, const Metrics& m, const std::string& text, const std::string& raw, float w, float& y,
                const Options& options)
    {
        const std::vector<std::string> lines = splitLines(text);
        // The entry's own lines, line for line (proseText keeps every line break and makes none): a code block's Copy
        // copies them, not what is drawn.
        const std::vector<std::string> rawLines = splitLines(raw);
        std::string para;
        bool first = true;
        const auto space = [&](float gap) {
            if (!first)
                y += gap;
            first = false;
        };
        const auto flushPara = [&] {
            if (para.empty())
                return;
            space(8.0f);
            y = flow(out, m, para, Role::body, 0.0f, w, y, tee::ui::style::kBodyLine, true, options);
            para.clear();
        };
        for (std::size_t i = 0; i < lines.size(); ++i)
        {
            const std::string& line = lines[i];
            const std::string t = trimLeft(line);
            if (t.rfind("```", 0) == 0)
            {
                flushPara();
                std::string lang = t.substr(3);
                while (!lang.empty() && lang.back() == ' ')
                    lang.pop_back();
                std::vector<std::string> code;
                std::string copied;
                std::size_t j = i + 1;
                for (; j < lines.size() && trimLeft(lines[j]).rfind("```", 0) != 0; ++j)
                {
                    // a code block's line is shown from the raw line, as code (prose::Text::code): every invisible or
                    // control character its Copy gives is shown as its mark, never dropped (Trojan Source)
                    code.push_back(j < rawLines.size() ? tee::ui::prose::proseText(rawLines[j], tee::ui::prose::Text::code)
                                                       : lines[j]);
                    copied += (j < rawLines.size() ? rawLines[j] : lines[j]) + "\n";
                }
                space(10.0f);
                layoutCode(out, m, lang, code, copied, w, y);
                i = j;                               // past the closing fence (or the end)
                continue;
            }
            if (t.empty())
            {
                flushPara();
                continue;
            }
            if (const int level = headingLevel(t); level > 0)
            {
                flushPara();
                space(12.0f);
                const Role r = level == 1 ? Role::h1 : (level == 2 ? Role::h2 : Role::h3);
                y = flow(out, m, t.substr(static_cast<std::size_t>(level) + 1), r, 0.0f, w, y, level <= 2 ? 22.0f : 20.0f, true,
                         options);
                continue;
            }
            if (isRule(t))
            {
                flushPara();
                space(8.0f);
                out.shapes.push_back({ { 0.0f, y + 4.0f, w, 1.0f }, ShapeKind::rule });
                y += 9.0f;
                continue;
            }
            const auto bullet = bulletItem(t);
            const auto numbered = bullet ? std::nullopt : numberedItem(t);
            if (bullet || numbered)
            {
                flushPara();
                const float indent = 14.0f * static_cast<float>(std::min(3, leadingSpaces(line) / 2));
                // The item's lines: those after it that are indented and are no item of their own.
                std::string item = bullet ? *bullet : numbered->second;
                while (i + 1 < lines.size())
                {
                    const std::string& nx = lines[i + 1];
                    const std::string nt = trimLeft(nx);
                    if (nt.empty() || leadingSpaces(nx) < 2 || bulletItem(nt) || numberedItem(nt) || nt.rfind("```", 0) == 0)
                        break;
                    item += " " + nt;
                    ++i;
                }
                space(first ? 0.0f : 4.0f);
                if (bullet)
                    out.shapes.push_back({ { indent + 4.0f, y + tee::ui::style::kBodyLine * 0.5f - 2.0f, 4.0f, 4.0f }, ShapeKind::bullet });
                else
                    out.spans.push_back({ indent, y, tee::ui::style::kBodyLine, numbered->first, Role::dim });
                const float textX = indent + (bullet ? 16.0f : m.width(numbered->first + " ", Role::body));
                y = flow(out, m, item, Role::body, textX, w - textX, y, tee::ui::style::kBodyLine, true, options);
                continue;
            }
            if (t.rfind("> ", 0) == 0 || t == ">")
            {
                flushPara();
                std::string quote = t.size() > 2 ? t.substr(2) : std::string();
                while (i + 1 < lines.size())
                {
                    const std::string nt = trimLeft(lines[i + 1]);
                    if (nt.rfind(">", 0) != 0)
                        break;
                    quote += " " + (nt.size() > 2 ? nt.substr(2) : std::string());
                    ++i;
                }
                space(8.0f);
                const float top = y;
                y = flow(out, m, quote, Role::quote, 12.0f, w - 12.0f, y, tee::ui::style::kSmallLine + 2.0f, true, options);
                out.shapes.push_back({ { 0.0f, top + 2.0f, 2.0f, y - top - 4.0f }, ShapeKind::quoteBar });
                continue;
            }
            para += (para.empty() ? "" : " ") + t;
        }
        flushPara();
    }

    // ---- drawing ---------------------------------------------------------------------------------------------------

    void drawText(funkgui::Canvas& c, const std::string& s, float x, float lineTop, float lineH, Role r, funkgui::Col col)
    {
        const funkgui::TextStyle st = styleOf(r);
        c.text(s.c_str(), x, c.capCentreTop(lineTop + lineH * 0.5f, st), st, col);
    }

    void drawShape(funkgui::Canvas& c, const tee::ui::style::Palette& p, ShapeKind kind, const funkgui::Rect& r)
    {
        switch (kind)
        {
            case ShapeKind::inlineCode:
                c.rrect(r.x, r.y, r.w, r.h, 4.0f, p.code, 1.0f, p.codeEdge);
                break;
            case ShapeKind::codeCard:
                c.rrect(r.x, r.y, r.w, r.h, 9.0f, p.code, 1.0f, p.codeEdge);
                c.hairlineH(r.x + 1.0f, r.y + kCodeHeader - 2.0f, r.w - 2.0f, p.codeEdge);
                break;
            case ShapeKind::bullet:
                c.disc(r.centreX(), r.centreY(), 2.0f, p.dim);
                break;
            case ShapeKind::quoteBar:
                c.rrect(r.x, r.y, r.w, std::max(0.0f, r.h), 1.0f, p.cardEdge);
                break;
            case ShapeKind::rule:
                c.hairlineH(r.x, r.y, r.w, p.cardEdge);
                break;
        }
    }

    void drawCode(funkgui::Canvas& c, const funkgui::Theme& th, const tee::ui::style::Palette& p,
                  const std::vector<funkgui::text::HighlightStyle>& codePalette, const CodeLine& cl, float x0, float top,
                  float codeAdv)
    {
        const float ly = top + cl.y;
        const float ca = codeAdv;
        const funkgui::TextStyle code = tee::ui::style::proseCode(tee::ui::style::kCodeText);
        const float tt = c.capCentreTop(ly + tee::ui::style::kCodeLine * 0.5f, code);
        int at = 0;
        // One column a codepoint, as the layout wrapped them: a run of the code face's own glyphs (all one advance) is
        // drawn as one text at its first column; a codepoint it lacks (drawn by its fallback, the prose face, at that
        // face's width) is drawn alone, centred in its cell, so that nothing after it leaves its column.
        const uint16_t mono = tee::ui::prose::codeFace();
        const auto own = [&](uint32_t cp) { return mono == 0 || funkgui::fonts::hasGlyph(mono, cp, false); };
        const auto run = [&](int from, int to, funkgui::Col col, float weight) {
            if (to <= from)
                return;
            funkgui::TextStyle st = code;
            st.weight = weight;
            std::size_t column = codepoints(cl.text.substr(0, static_cast<std::size_t>(from)));
            std::size_t i = static_cast<std::size_t>(from);
            const auto end = static_cast<std::size_t>(to);
            while (i < end)
            {
                std::size_t j = i, n = 0;
                const char* p = cl.text.c_str() + i;
                const uint32_t first = funkgui::text::decodeUtf8(p);
                const bool mine = own(first);
                while (j < end)
                {
                    const char* q = cl.text.c_str() + j;
                    const uint32_t cp = funkgui::text::decodeUtf8(q);
                    if (own(cp) != mine || (!mine && n == 1))
                        break;
                    j += seqLen(static_cast<unsigned char>(cl.text[j]));
                    ++n;
                }
                const std::string piece = cl.text.substr(i, j - i);
                float x = x0 + cl.x + static_cast<float>(column) * ca;
                if (!mine)                         // centred in its cell
                    x += 0.5f * (ca - funkgui::text::width(funkgui::FontService::get().atlas(), piece.c_str(), st));
                c.text(piece.c_str(), x, tt, st, col);
                column += n;
                i = j;
            }
        };
        for (const funkgui::text::Span& sp : cl.spans)
        {
            run(at, sp.start, p.text, 0.0f);
            const funkgui::text::HighlightStyle& hs = codePalette[std::min<std::size_t>(sp.style, codePalette.size() - 1)];
            run(sp.start, sp.end, hs.resolve(th), hs.weight);
            at = sp.end;
        }
        run(at, static_cast<int>(cl.text.size()), p.text, 0.0f);
    }

    void draw(funkgui::Canvas& c, const funkgui::Theme& th, const Layout& l, const Metrics& m, float x0, float top,
              const funkgui::Rect& clip, int hover)
    {
        draw(c, th, tee::ui::style::palette(th), l, m, x0, top, clip, hover);
    }

    void draw(funkgui::Canvas& c, const funkgui::Theme& th, const tee::ui::style::Palette& p, const Layout& l,
              const Metrics& m, float x0, float top, const funkgui::Rect& clip, int hover)
    {
        const auto visible = [&](float y, float h) { return y + h >= clip.y && y <= clip.bottom(); };
        for (const Shape& s : l.shapes)
            if (visible(top + s.r.y, s.r.h))
                drawShape(c, p, s.kind, { x0 + s.r.x, top + s.r.y, s.r.w, s.r.h });
        for (const Span& s : l.spans)
            if (visible(top + s.y, s.lineH))
                drawText(c, s.text, x0 + s.x, top + s.y, s.lineH, s.role, s.link ? p.accent : colourOf(s.role, p));
        if (hover >= 0 && hover < static_cast<int>(l.links.size()))
        {
            // The hovered link underlined, every line of it.
            const std::string& url = l.links[static_cast<std::size_t>(hover)].url;
            for (const Link& k : l.links)
                if (k.url == url && visible(top + k.r.y, k.r.h))
                    c.hairlineH(x0 + k.r.x, top + k.r.y + k.r.h - 3.0f, k.r.w, p.accent);
        }
        if (!l.code.empty())
        {
            const std::vector<funkgui::text::HighlightStyle> codePalette = funkgui::TextEditor::defaultPalette();
            const float ca = m.codeAdv();
            for (const CodeLine& cl : l.code)
                if (visible(top + cl.y, tee::ui::style::kCodeLine))
                    drawCode(c, th, p, codePalette, cl, x0, top, ca);
        }
    }
}
