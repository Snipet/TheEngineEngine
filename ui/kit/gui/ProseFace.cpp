// ui/kit/gui/ProseFace.cpp: the prose face and its text (ProseFace.h).
#include "kit/gui/ProseFace.h"

#include "TeeProseFont.h"                        // the face's bytes, embedded at build time (ui/CMakeLists.txt)

#include <funkgui/text/BundledFont.h>
#include <funkgui/text/FontService.h>
#include <funkgui/text/Fonts.h>

#include <cstdio>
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

    std::string proseText(std::string_view s)
    {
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
            if (cp == '\n' || cp == '\t')
                out += static_cast<char>(cp);
            else if (cp < 32 || cp == 127 || (cp >= 0x80 && cp < 0xA0))
                ;                                // a control: dropped, as asciiText did
            else if (draws(cp))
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
}
