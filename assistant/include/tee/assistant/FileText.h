// A file's text on its way to Claude: the one filter every string from a build file, a file's name or a folder's name
// passes before it enters a tool's result (the lead's ruling, 17 Dec 20:35, on R's reads).
//
// It allows rather than refuses: a code point is kept only if it is a letter, a number, punctuation, a symbol, the
// plain space (U+0020), a mark that follows one of those (at most three after one), or (where the text may hold lines) a newline. Everything
// else goes: controls, format characters (the bidirectional ones among them), surrogates, private use, unassigned
// code points, the other spaces and separators, and every default-ignorable code point (the variation selectors, the
// Hangul fillers, the tag block). The categories are Unicode 15.1's (assistant/gen/file_text_table.py writes the
// table), less a short list beside it of kept code points that draw as nothing (U+2800 BRAILLE PATTERN BLANK, U+FFFC
// and others: FileText.cpp, each with its reason). Each byte that is not part of a whole, shortest, valid UTF-8 sequence becomes U+FFFD, which is shown.
#pragma once

#include <cstdint>
#include <string>
#include <string_view>

namespace tee::assistant
{
    struct FileTextRange
    {
        char32_t first;
        char32_t last;
        std::uint8_t kind;   // 1 kept, 2 a mark (kept after a base)
    };

    // `s` with only the code points Claude may be shown; `lines`: newlines kept too.
    std::string fileText(std::string_view s, bool lines = false);

    // Whether fileText would change `s` (a name so changed is listed with a note saying characters were removed).
    inline bool fileTextChanges(std::string_view s, bool lines = false)
    {
        return fileText(s, lines) != s;
    }

    // The Unicode version of the table.
    const char* fileTextUnicode();
}
