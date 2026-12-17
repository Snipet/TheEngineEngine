// ui/kit/gui/ProseFace.cpp: the prose face and its text (ProseFace.h).
#include "kit/gui/ProseFace.h"

#include "TeeProseFont.h"                        // the face's bytes, embedded at build time (ui/CMakeLists.txt)

#include <funkgui/text/BundledFont.h>
#include <funkgui/text/FontService.h>
#include <funkgui/text/Fonts.h>
#include <funkgui/text/TextFit.h>

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <vector>
#include <span>

namespace tee::ui::prose
{
    namespace
    {
        struct State
        {
            uint16_t face = 0;
            uint16_t mono = 0;                   // the bundled face's bytes as a face: Inter's fallback, code's face
            std::string why;
        };

        // What the first word, sentence and paragraph of an answer draw: printable ASCII, Latin-1's letters and signs,
        // and the punctuation a model writes (quotes, dashes, the ellipsis, the bullet, arrows). Rasterised when the
        // face loads, so the first frame that shows the chat does not (Fonts.h: about 0.05 ms a glyph).
        std::string prewarmText()
        {
            std::string s;
            for (char c = 32; c < 127; ++c)
                s += c;
            s += "\u00A0\u00B0\u00B1\u00B5\u00B7\u00D7\u00E0\u00E1\u00E2\u00E4\u00E5\u00E6\u00E7\u00E8\u00E9\u00EA\u00EB\u00EC"
                 "\u00ED\u00EE\u00EF\u00F1\u00F2\u00F3\u00F4\u00F6\u00F8\u00F9\u00FA\u00FB\u00FC\u00C0\u00C1\u00C4\u00C5"
                 "\u00C6\u00C7\u00C8\u00C9\u00D6\u00DC\u00DF\u2013\u2014\u2018\u2019\u201C\u201D\u2026\u2022\u2190\u2192"
                 "\u2191\u2193\u2212\u2264\u2265\u2248\u221E";
            return s;
        }

        State load()
        {
            State st;
            std::string why;
            const auto* bytes = reinterpret_cast<const uint8_t*>(teeprosefont::ProseFace_ttf);
            st.face = funkgui::fonts::load({ bytes, static_cast<std::size_t>(teeprosefont::ProseFace_ttfSize) },
                                           "TeeProse", &why);   // (FontInfo::family stays "Inter")
            if (st.face == 0)
            {
                st.why = "the prose face (Inter) could not be loaded: " + why;
                return st;
            }
            // the bundled face as Inter's fallback: FunkGui cannot fall back on font 0, so its bytes are loaded as a face
            const uint16_t mono = funkgui::fonts::load(
                { static_cast<const uint8_t*>(funkgui::BundledFont::data()), funkgui::BundledFont::size() }, "TeeProseMono",
                &why);
            if (mono != 0)
            {
                const uint16_t toMono[] = { mono }, toProse[] = { st.face };
                funkgui::fonts::setFallbacks(st.face, toMono);
                funkgui::fonts::setFallbacks(mono, toProse);   // code: an accent in a comment from Inter, not dropped
                st.mono = mono;
            }
            else
                st.why = "the bundled face could not be loaded as the chat's fallback: " + why;
            funkgui::fonts::prewarm(st.face, prewarmText());
            return st;
        }

        const State& state()
        {
            static const State s = load();        // once a process, on the first call (a magic static: thread-safe)
            return s;
        }

        // The bundled atlas's codepoints: printable ASCII and FunkGui's extras (text/Glyphs.def).
        bool bundledHas(uint32_t cp)
        {
            if (cp >= 32 && cp < 127)
                return true;
#define FUNKGUI_GLYPH(c, name) if (cp == (c)) return true;
#include <funkgui/text/Glyphs.def>
#undef FUNKGUI_GLYPH
            return false;
        }

        // Unicode's Default_Ignorable_Code_Point (DerivedCoreProperties.txt, Unicode 15.1): characters a renderer that
        // does not support them shows as nothing: variation selectors (an emoji's U+FE0F), zero-width joiners and
        // spaces, the soft hyphen, word joiners, direction marks and isolates (this app sets no right-to-left text),
        // the byte order mark, Hangul fillers, Mongolian free variation selectors, musical formatting, tags (a flag's).
        // Dropped, not marked: a mark says "a character was here that no face draws", and these are not meant to be seen.
        bool ignorable(uint32_t cp)
        {
            return cp == 0x00AD || cp == 0x034F || cp == 0x061C || cp == 0x115F || cp == 0x1160 || cp == 0x17B4
                || cp == 0x17B5 || (cp >= 0x180B && cp <= 0x180F) || (cp >= 0x200B && cp <= 0x200F)
                || (cp >= 0x202A && cp <= 0x202E) || (cp >= 0x2060 && cp <= 0x206F) || cp == 0x3164
                || (cp >= 0xFE00 && cp <= 0xFE0F) || cp == 0xFEFF || cp == 0xFFA0 || (cp >= 0xFFF0 && cp <= 0xFFF8)
                || (cp >= 0x1BCA0 && cp <= 0x1BCA3) || (cp >= 0x1D173 && cp <= 0x1D17A) || (cp >= 0xE0000 && cp <= 0xE0FFF);
        }

        // Where the mark that holds byte `at` of s starts and ends ("[U+" 4 to 6 hex digits "]", or "[?]"), when one does.
        bool markAround(std::string_view s, std::size_t at, std::size_t& from, std::size_t& to)
        {
            const std::size_t lo = at >= 10 ? at - 10 : 0;
            for (std::size_t j = std::min(at, s.size()); j-- > lo;)
            {
                if (s[j] != '[')
                    continue;
                std::size_t k = j + 1;
                if (k + 1 < s.size() && s[k] == '?' && s[k + 1] == ']')
                    k += 2;
                else if (k + 1 < s.size() && s[k] == 'U' && s[k + 1] == '+')
                {
                    k += 2;
                    std::size_t hex = 0;
                    while (k < s.size() && hex < 7 && std::isxdigit(static_cast<unsigned char>(s[k])) != 0)
                        ++k, ++hex;
                    if (hex < 4 || hex > 6 || k >= s.size() || s[k] != ']')
                        return false;
                    ++k;
                }
                else
                    return false;
                if (at > j && at < k)
                {
                    from = j;
                    to = k;
                    return true;
                }
                return false;
            }
            return false;
        }

        // One UTF-8 sequence at s[i]: its codepoint and length, or false for a malformed one (a stray continuation, a
        // short or overlong sequence, a surrogate, past U+10FFFF), which consumes one byte.
        bool decode(std::string_view s, std::size_t i, uint32_t& cp, std::size_t& len)
        {
            const auto c = static_cast<unsigned char>(s[i]);
            if (c < 0x80)
            {
                cp = c;
                len = 1;
                return true;
            }
            const std::size_t n = c >= 0xF8 ? 0 : c >= 0xF0 ? 4 : c >= 0xE0 ? 3 : c >= 0xC0 ? 2 : 0;
            if (n == 0 || i + n > s.size())
                return false;
            uint32_t v = n == 4 ? c & 0x07u : n == 3 ? c & 0x0Fu : c & 0x1Fu;
            for (std::size_t k = 1; k < n; ++k)
            {
                const auto cc = static_cast<unsigned char>(s[i + k]);
                if ((cc & 0xC0u) != 0x80u)
                    return false;
                v = (v << 6) | (cc & 0x3Fu);
            }
            const uint32_t least = n == 2 ? 0x80u : n == 3 ? 0x800u : 0x10000u;
            if (v < least || v > 0x10FFFFu || (v >= 0xD800u && v <= 0xDFFFu))
                return false;
            cp = v;
            len = n;
            return true;
        }
    }

    uint16_t face()
    {
        return state().face;
    }

    bool loadedFirst()
    {
        return state().face == 1 && state().mono == 2;
    }

    uint16_t codeFace()
    {
        return state().mono;
    }

    const std::string& why()
    {
        return state().why;
    }

    bool draws(uint32_t cp)
    {
        const uint16_t f = face();
        return f != 0 ? funkgui::fonts::hasGlyph(f, cp, true) : bundledHas(cp);
    }

    std::string proseText(std::string_view s, Text kind)
    {
        const bool code = kind == Text::code;
        std::string out;
        out.reserve(s.size());
        for (std::size_t i = 0; i < s.size();)
        {
            uint32_t cp = 0;
            std::size_t len = 1;
            if (!decode(s, i, cp, len))
            {
                out += "[?]";
                ++i;
                continue;
            }
            const bool hidden = cp < 32 || cp == 127 || (cp >= 0x80 && cp < 0xA0) || ignorable(cp);
            if (cp == '\n' || cp == '\t')
                out += static_cast<char>(cp);
            else if (hidden && !code)
                ;                                // prose: a control (dropped, as asciiText did), or invisible by Unicode
            else if (!hidden && draws(cp))
                out.append(s.substr(i, len));
            else
            {
                char mark[16];
                std::snprintf(mark, sizeof mark, "[U+%04X]", static_cast<unsigned>(cp));
                out += mark;
            }
            i += len;
        }
        return out;
    }

    std::size_t cutBefore(std::string_view s, std::size_t at)
    {
        at = std::min(at, s.size());
        while (at > 0 && at < s.size() && (static_cast<unsigned char>(s[at]) & 0xC0u) == 0x80u)
            --at;                                // a codepoint's start
        std::size_t from = 0, to = 0;
        return markAround(s, at, from, to) ? from : at;
    }

    std::size_t cutAfter(std::string_view s, std::size_t at)
    {
        at = std::min(at, s.size());
        while (at < s.size() && (static_cast<unsigned char>(s[at]) & 0xC0u) == 0x80u)
            ++at;                                // a codepoint's start
        std::size_t from = 0, to = 0;
        return markAround(s, at, from, to) ? to : at;
    }

    std::string fitEllipsis(const std::string& s, const funkgui::TextStyle& st, float w)
    {
        std::vector<char> buf(s.size() + 8);
        const int kept = funkgui::text::fitEllipsis(funkgui::FontService::get().atlas(), s.c_str(), st, w, buf.data(), buf.size());
        if (kept < 0 || static_cast<std::size_t>(kept) >= s.size())
            return s;
        // FunkGui cuts at a codepoint; a mark is cut whole or not at all
        std::size_t cut = cutBefore(s, static_cast<std::size_t>(kept));
        while (cut > 0 && s[cut - 1] == ' ')
            --cut;
        return cut == 0 ? std::string() : s.substr(0, cut) + "\u2026";
    }
}
