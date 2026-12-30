// tests/shell/app/CaseName.h: the running case's own name, for the files and folders it makes under out/. ctest runs the
// entries of tee-shell-app-tests side by side, and which case is in which moves as cases are added: two cases with one
// folder can delete it under each other (VER-S, 24 Dec: "'car.fm' file not found"). The same name every run, so nothing
// gathers on a disk, and what a red case left can be looked at.
#pragma once

#include <catch2/interfaces/catch_interfaces_capture.hpp>

#include <string>

namespace tee::test
{
    // "the owner's own START lifts it" as "the-owner-s-own-START-lifts-it": letters and digits, 80 at the most
    inline std::string caseName()
    {
        std::string out;
        for (const char c : Catch::getResultCapture().getCurrentTestName())
        {
            if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9'))
                out += c;
            else if (!out.empty() && out.back() != '-')
                out += '-';
            if (out.size() == 80)
                break;
        }
        return out;
    }
}
