// shell/audio/WriteFile.h: a file opened for writing by its path, whatever letters are in it, and its name in words. On
// Windows std::fopen takes a narrow name in the ANSI code page, so a name kept as UTF-8 text opens another file and one
// made by path::string() throws on a letter the page does not hold: here the path is opened wide, as the system keeps
// it. For the core's writers (audio/Wav, files/Png), which stand below the files library and its files::utf8.
#pragma once

#include <cstdio>
#include <exception>
#include <filesystem>
#include <string>

namespace tee::audio
{
    inline std::FILE* openToWrite(const std::filesystem::path& file)
    {
       #if defined(_WIN32)
        return ::_wfopen(file.c_str(), L"wb");
       #else
        return std::fopen(file.c_str(), "wb");
       #endif
    }

    // The path as UTF-8 for a message, never a throw (Windows: u8string() throws on a name that is not UTF-16).
    inline std::string inWords(const std::filesystem::path& file)
    {
        try
        {
            const std::u8string u = file.u8string();
            return std::string(u.begin(), u.end());
        }
        catch (const std::exception&)
        {
            return "(a name that is not text)";
        }
    }
}
