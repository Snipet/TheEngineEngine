// tee::pathText, pathFromText and withSuffix (host/include/tee/PathText.h): a name as UTF-8 that never throws. What
// Linux can show: a file whose name is bytes that are no UTF-8 (Linux allows any), text that is no UTF-8, and the
// UTF-16 conversion Windows uses, on char16_t (a lone surrogate, as NTFS allows).
#include "tee/PathText.h"

#include <catch2/catch_test_macros.hpp>

#include <filesystem>
#include <fstream>
#include <string>

namespace
{
    namespace fs = std::filesystem;
    using tee::pathtext_detail::utf16FromUtf8;
    using tee::pathtext_detail::utf8FromUtf16;
    using tee::pathtext_detail::validUtf8;

    const std::string kReplacement = "\xEF\xBF\xBD";   // U+FFFD in UTF-8
}

TEST_CASE("a name outside every code page: pathText and pathFromText carry it both ways", "[path]")
{
    const std::string text = "bakes/ελληνικά-日本-\xF0\x9F\x98\x80/x.json";   // Greek, Japanese, an emoji (two UTF-16 units)
    const fs::path p = tee::pathFromText(text);
    REQUIRE_FALSE(p.empty());
    CHECK(tee::pathText(p) == text);
    CHECK(tee::pathText(p.filename()) == "x.json");
    CHECK(tee::pathText(tee::withSuffix(p, ".part")) == text + ".part");

    std::u16string units;
    REQUIRE(utf16FromUtf8(text, units));
    CHECK(units == u"bakes/ελληνικά-日本-\U0001F600/x.json");
    CHECK(utf8FromUtf16(std::u16string_view(units)) == text);
}

TEST_CASE("pathText never throws: a name that is no valid text reads with U+FFFD, and is valid UTF-8", "[path]")
{
    SECTION("UTF-16 (Windows' names): a lone surrogate, high or low, alone or at the end")
    {
        CHECK(utf8FromUtf16(std::u16string_view(u"a\xD800" u"b")) == "a" + kReplacement + "b");
        CHECK(utf8FromUtf16(std::u16string_view(u"a\xDC00" u"b")) == "a" + kReplacement + "b");
        CHECK(utf8FromUtf16(std::u16string_view(u"ab\xD83D")) == "ab" + kReplacement);
        CHECK(utf8FromUtf16(std::u16string_view(u"\xD83D\xDE00")) == "\xF0\x9F\x98\x80");   // a pair: one emoji
    }
    // Linux's and macOS's question alone: there a name is bytes, and bytes that are no UTF-8 can reach one. On Windows
    // a name is UTF-16, so they cannot: a narrow string enters a path through the ANSI code page (this test program
    // carries no UTF-8 manifest), where 0xFF is U+00FF, valid text. Windows' twin is the lone-surrogate section above.
#if !defined(_WIN32)
    SECTION("bytes (Linux's names): each byte of an ill-formed sequence")
    {
        const fs::path p = fs::path(std::string("dir/a\xFF" "b.json"));
        const std::string words = tee::pathText(p);
        CHECK(words == "dir/a" + kReplacement + "b.json");
        CHECK(validUtf8(words));
        CHECK(validUtf8(tee::pathTextNative(p)));
    }
    SECTION("a real file whose name is no UTF-8: listed, read as words, opened by its own path")
    {
        const fs::path dir = fs::temp_directory_path() / "tee-pathtext-bytes";
        fs::remove_all(dir);
        fs::create_directories(dir);
        const std::string bytes = "build-\xFF\xFE.json";
        const fs::path file = dir / bytes;
        bool made = false;
        {
            std::ofstream out(file);
            made = static_cast<bool>(out << "{}");
        }
        // Only where the file system took the name: APFS (macOS) refuses a name that is not UTF-8, so nothing is made
        // and the folder lists nothing. Said, and the section stops; a file system that takes the bytes (Linux's, or
        // another on a Mac) runs every check below.
        bool taken = false;
        for (const auto& entry : fs::directory_iterator(dir))
            taken = taken || entry.path().filename().native() == bytes;
        if (!made || !taken)
        {
            WARN("this file system refuses names that are not UTF-8 (APFS): the real-file checks are not run here");
            fs::remove_all(dir);
        }
        else
        {
            int seen = 0;
            for (const auto& entry : fs::directory_iterator(dir))
            {
                ++seen;
                const std::string words = tee::pathText(entry.path().filename());
                CHECK(words == "build-" + kReplacement + kReplacement + ".json");
                CHECK(validUtf8(words));
                CHECK(std::ifstream(entry.path()).good());   // the path itself still opens it
            }
            REQUIRE(seen == 1);
            fs::remove_all(dir);
        }
    }
#endif
}

TEST_CASE("pathFromText never throws: text that is not valid UTF-8 is the empty path", "[path]")
{
    for (const std::string& bad : {std::string("\xFF"), std::string("a\x80" "b"), std::string("\xC0\xAF"),   // stray, overlong
                                  std::string("\xED\xA0\x80"),       // a surrogate written as UTF-8
                                  std::string("ab\xE2\x82"),         // truncated
                                  std::string("\xF4\x90\x80\x80")})  // past U+10FFFF
    {
        CAPTURE(bad);
        CHECK_FALSE(validUtf8(bad));
        CHECK(tee::pathFromText(bad).empty());
        std::u16string units = u"left over";
        CHECK_FALSE(utf16FromUtf8(bad, units));
        CHECK(units.empty());
    }
    // a suffix that is no text appends nothing
    CHECK(tee::pathText(tee::withSuffix(fs::path("x.json"), "\xFF")) == "x.json");
    // and the edges that are text
    CHECK(tee::pathFromText("").empty());
    CHECK(tee::pathText(tee::pathFromText("\xF4\x8F\xBF\xBF")) == "\xF4\x8F\xBF\xBF");   // U+10FFFF, the last
}
