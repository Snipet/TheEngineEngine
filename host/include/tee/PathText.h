// host/include/tee/PathText.h: a path as text, in UTF-8, on every platform; and never a throw.
//
// On Windows a path's narrow forms (`string()`, `generic_string()`) convert to the ANSI code page and THROW for a name
// outside it (A's finding, 18 Dec: a user profile, a folder or a build named in Greek or Japanese). Its u8 forms
// (`u8string()`) throw too, for a name that is not valid UTF-16 (NTFS allows a lone surrogate), and a path made from a
// u8string throws for text that is not valid UTF-8. A path made from such text, or written into a message, a cache key
// or a file, goes through these instead, which do their own conversions and NEVER THROW (but for memory):
//
//   tee::pathText(file)          the path, '/'-separated, as valid UTF-8 (a message, a key: "C:/Users/Κώστας/bakes/x.json").
//                                A name that is no valid text (a lone surrogate on Windows, bytes that are no UTF-8 on
//                                Linux) is written with U+FFFD (the replacement character, "�") for each unit that is
//                                not: the words still say which file, and they are always valid UTF-8 (JSON takes them).
//                                Such words name the file to a person; made into a path again, they name another.
//   tee::pathTextNative(file)    the same in the platform's own separators (for a person on Windows: backslashes)
//   tee::pathFromText(text)      a path from UTF-8 text (the inverse: a name read from a file or a setting). Text that
//                                is not valid UTF-8 is no path: the EMPTY path, on every platform, which opens nothing
//                                and which a caller can test (`empty()`).
//   tee::withSuffix(file, ".part")   the path with text appended to its last part, built as a path, never via text;
//                                a suffix that is not valid UTF-8 appends nothing.
//
// shell/ and app/ call these too (B's direct u8string() calls fold onto them).
#pragma once

#include <cstdint>
#include <filesystem>
#include <string>
#include <string_view>

namespace tee
{
    namespace pathtext_detail
    {
        inline constexpr char32_t kReplacement = 0xFFFD;

        inline void appendUtf8(std::string& out, char32_t c)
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

        // The code point that starts at text[i], and how many bytes it takes; false for an ill-formed sequence (a
        // stray continuation byte, a truncated sequence, an overlong form, a surrogate, past U+10FFFF), of which the
        // first byte alone is then taken (`length` 1).
        inline bool decodeUtf8(std::string_view text, std::size_t i, char32_t& c, std::size_t& length)
        {
            const auto byte = [&](std::size_t k) { return static_cast<std::uint8_t>(text[k]); };
            const std::uint8_t b0 = byte(i);
            length = 1;
            if (b0 < 0x80)
            {
                c = b0;
                return true;
            }
            std::size_t n = 0;
            char32_t min = 0;
            if ((b0 & 0xE0) == 0xC0) { n = 1; c = b0 & 0x1F; min = 0x80; }
            else if ((b0 & 0xF0) == 0xE0) { n = 2; c = b0 & 0x0F; min = 0x800; }
            else if ((b0 & 0xF8) == 0xF0) { n = 3; c = b0 & 0x07; min = 0x10000; }
            else
                return false;
            if (i + n >= text.size())   // (truncated: the sequence runs past the end)
                return false;
            for (std::size_t k = 1; k <= n; ++k)
            {
                const std::uint8_t b = byte(i + k);
                if ((b & 0xC0) != 0x80)
                    return false;
                c = (c << 6) | (b & 0x3F);
            }
            if (c < min || c > 0x10FFFF || (c >= 0xD800 && c <= 0xDFFF))
                return false;
            length = n + 1;
            return true;
        }

        inline bool validUtf8(std::string_view text)
        {
            char32_t c = 0;
            std::size_t length = 0;
            for (std::size_t i = 0; i < text.size(); i += length)
                if (!decodeUtf8(text, i, c, length))
                    return false;
            return true;
        }

        // The bytes as valid UTF-8: each byte of an ill-formed sequence as U+FFFD.
        inline std::string toValidUtf8(std::string_view text)
        {
            std::string out;
            out.reserve(text.size());
            char32_t c = 0;
            std::size_t length = 0;
            for (std::size_t i = 0; i < text.size(); i += length)
                appendUtf8(out, decodeUtf8(text, i, c, length) ? c : kReplacement);
            return out;
        }

        // UTF-16 (Windows' wchar_t, or char16_t) as UTF-8: a lone surrogate as U+FFFD.
        template <typename Unit> std::string utf8FromUtf16(std::basic_string_view<Unit> text)
        {
            std::string out;
            out.reserve(text.size());
            for (std::size_t i = 0; i < text.size(); ++i)
            {
                const char32_t u = static_cast<char32_t>(static_cast<std::uint16_t>(text[i]));
                if (u >= 0xD800 && u <= 0xDBFF && i + 1 < text.size())
                {
                    const char32_t v = static_cast<char32_t>(static_cast<std::uint16_t>(text[i + 1]));
                    if (v >= 0xDC00 && v <= 0xDFFF)
                    {
                        appendUtf8(out, 0x10000 + ((u - 0xD800) << 10) + (v - 0xDC00));
                        ++i;
                        continue;
                    }
                }
                appendUtf8(out, (u >= 0xD800 && u <= 0xDFFF) ? kReplacement : u);
            }
            return out;
        }

        // UTF-8 as UTF-16; false (and `out` left empty) for text that is not valid UTF-8.
        template <typename Unit> bool utf16FromUtf8(std::string_view text, std::basic_string<Unit>& out)
        {
            out.clear();
            char32_t c = 0;
            std::size_t length = 0;
            for (std::size_t i = 0; i < text.size(); i += length)
            {
                if (!decodeUtf8(text, i, c, length))
                {
                    out.clear();
                    return false;
                }
                if (c >= 0x10000)
                {
                    out += static_cast<Unit>(0xD800 + ((c - 0x10000) >> 10));
                    out += static_cast<Unit>(0xDC00 + ((c - 0x10000) & 0x3FF));
                }
                else
                    out += static_cast<Unit>(c);
            }
            return true;
        }
    } // namespace pathtext_detail

    inline std::string pathText(const std::filesystem::path& p)
    {
#if defined(_WIN32)
        const std::wstring w = p.generic_wstring();   // (UTF-16 as stored: no conversion, no throw)
        return pathtext_detail::utf8FromUtf16(std::wstring_view(w));
#else
        return pathtext_detail::toValidUtf8(p.generic_string());
#endif
    }

    inline std::string pathTextNative(const std::filesystem::path& p)
    {
#if defined(_WIN32)
        return pathtext_detail::utf8FromUtf16(std::wstring_view(p.native()));
#else
        return pathtext_detail::toValidUtf8(p.native());
#endif
    }

    inline std::filesystem::path pathFromText(std::string_view utf8)
    {
#if defined(_WIN32)
        std::wstring w;
        if (!pathtext_detail::utf16FromUtf8(utf8, w))
            return {};
        return std::filesystem::path(std::move(w));
#else
        if (!pathtext_detail::validUtf8(utf8))
            return {};
        return std::filesystem::path(std::string(utf8));
#endif
    }

    inline std::filesystem::path withSuffix(std::filesystem::path p, std::string_view suffix)
    {
        p += pathFromText(suffix).native();
        return p;
    }
} // namespace tee
