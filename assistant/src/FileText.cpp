#include "tee/assistant/FileText.h"

#include <algorithm>
#include <iterator>

namespace tee::assistant
{
    namespace
    {
#include "FileTextTable.inc"

        // Code points of a kept category that draw as nothing (or as a bare blank) in the faces a person reads them in,
        // so that a name holding one reads like another to a person while Claude sees a different one (R, 17 Dec).
        // Found by scanning every kept code point's name for BLANK, NULL, FILLER, INVISIBLE, OBJECT REPLACEMENT, SPACE
        // and EMPTY, and keeping those whose glyph is blank by design.
        constexpr char32_t kDrawnAsNothing[] = {
            0x2800,    // BRAILLE PATTERN BLANK (So): the empty cell, reads as a space
            0x303F,    // IDEOGRAPHIC HALF FILL SPACE (So): a space by name, blank in most faces
            0xFFFC,    // OBJECT REPLACEMENT CHARACTER (So): stands for an object that is not there; often drawn as nothing
            0x13441,   // EGYPTIAN HIEROGLYPH FULL BLANK (Lo): a blank square by design
            0x13442,   // EGYPTIAN HIEROGLYPH HALF BLANK (Lo): a blank half square by design
            0x16FE4,   // KHITAN SMALL SCRIPT FILLER (Mn): a filler with no glyph
            0x1D159,   // MUSICAL SYMBOL NULL NOTEHEAD (So): a notehead drawn as nothing
        };

        int kindOf(char32_t c)
        {
            for (const char32_t n : kDrawnAsNothing)
                if (c == n)
                    return 0;
            const auto* end = std::end(kFileTextRanges);
            const auto* at = std::upper_bound(std::begin(kFileTextRanges), end, c,
                                              [](char32_t v, const FileTextRange& r) { return v < r.first; });
            if (at == std::begin(kFileTextRanges))
                return 0;
            --at;
            return c <= at->last ? at->kind : 0;
        }

        // One code point from s at i (advancing i): U+FFFD for a byte that does not begin a whole, shortest, valid
        // UTF-8 sequence.
        char32_t next(std::string_view s, std::size_t& i)
        {
            const auto b = static_cast<unsigned char>(s[i]);
            std::size_t n = 0;
            char32_t c = 0;
            char32_t least = 0;
            if (b < 0x80)
            {
                ++i;
                return b;
            }
            if ((b & 0xE0) == 0xC0)
                n = 2, c = b & 0x1F, least = 0x80;
            else if ((b & 0xF0) == 0xE0)
                n = 3, c = b & 0x0F, least = 0x800;
            else if ((b & 0xF8) == 0xF0)
                n = 4, c = b & 0x07, least = 0x10000;
            else
            {
                ++i;
                return 0xFFFD;
            }
            if (i + n > s.size())
            {
                ++i;
                return 0xFFFD;
            }
            for (std::size_t k = 1; k < n; ++k)
            {
                const auto t = static_cast<unsigned char>(s[i + k]);
                if ((t & 0xC0) != 0x80)
                {
                    ++i;
                    return 0xFFFD;
                }
                c = (c << 6) | (t & 0x3F);
            }
            if (c < least || c > 0x10FFFF || (c >= 0xD800 && c <= 0xDFFF))
            {
                ++i;
                return 0xFFFD;
            }
            i += n;
            return c;
        }

        void put(std::string& out, char32_t c)
        {
            if (c < 0x80)
                out += static_cast<char>(c);
            else if (c < 0x800)
            {
                out += static_cast<char>(0xC0 | (c >> 6));
                out += static_cast<char>(0x80 | (c & 0x3F));
            }
            else if (c < 0x10000)
            {
                out += static_cast<char>(0xE0 | (c >> 12));
                out += static_cast<char>(0x80 | ((c >> 6) & 0x3F));
                out += static_cast<char>(0x80 | (c & 0x3F));
            }
            else
            {
                out += static_cast<char>(0xF0 | (c >> 18));
                out += static_cast<char>(0x80 | ((c >> 12) & 0x3F));
                out += static_cast<char>(0x80 | ((c >> 6) & 0x3F));
                out += static_cast<char>(0x80 | (c & 0x3F));
            }
        }
    }

    std::string fileText(std::string_view s, bool lines)
    {
        std::string out;
        out.reserve(s.size());
        bool base = false;   // the last code point kept is one a mark may follow
        int marks = 0;       // marks kept after it: at most kMarksAfterBase (R, 17 Dec: unlimited marks stack into a smear)
        constexpr int kMarksAfterBase = 3;
        for (std::size_t i = 0; i < s.size();)
        {
            const char32_t c = next(s, i);
            if (lines && c == '\n')
            {
                out += '\n';
                base = false;
                continue;
            }
            const int k = kindOf(c);
            if (k == 1)
            {
                put(out, c);
                base = c != ' ';
                marks = 0;
            }
            else if (k == 2 && base && marks < kMarksAfterBase)
            {
                put(out, c);
                ++marks;
            }
        }
        return out;
    }

    const char* fileTextUnicode()
    {
        return kFileTextUnicode;
    }
}
