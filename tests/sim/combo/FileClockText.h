// tests/sim/combo/FileClockText.h: a file's age, printable by Catch where the standard library is LLVM's (macOS). Its
// file clock counts nanoseconds in __int128, which no stream prints, so a CHECK that compares one does not compile
// there (run 53013481408, 31 Dec 2026). Nothing at all for the other two libraries.
#pragma once

#include <chrono>

#if defined(_LIBCPP_VERSION)
#include <catch2/catch_tostring.hpp>
#include <string>

template <> struct Catch::StringMaker<std::chrono::duration<__int128, std::nano>>
{
    static std::string convert(const std::chrono::duration<__int128, std::nano>& d)
    {
        return StringMaker<std::chrono::duration<double>>::convert(std::chrono::duration<double>(d));
    }
};
#endif
