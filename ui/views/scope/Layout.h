// ui/views/scope/Layout.h: what a listed layout's name says (engine.layout's choices, sim/spec/engine.fm): how many
// cylinders (or rotors), whether it is a rotary. GARAGE says the engine in a sentence with it. The engine a document runs
// is another question: ui/views/engine/EngineOf.h. Plain C++.
#pragma once

#include "kit/bind/Fields.h"

#include <cctype>
#include <cmath>
#include <string>
#include <string_view>

namespace tee::ui::layout
{
    inline bool hasWord(std::string_view s, std::string_view w) noexcept
    {
        if (w.empty() || s.size() < w.size())
            return false;
        for (std::size_t i = 0; i + w.size() <= s.size(); ++i)
        {
            bool same = true;
            for (std::size_t k = 0; k < w.size() && same; ++k)
                same = std::tolower(static_cast<unsigned char>(s[i + k])) == std::tolower(static_cast<unsigned char>(w[k]));
            if (same)
                return true;
        }
        return false;
    }

    // Cylinders (a rotary's rotors) from a layout's name: "V8 crossplane" 8, "Inline 4" 4, "Single" 1, "V-twin 45" 2,
    // "Rotary" 2. 0: no number in it.
    inline int cylindersOf(std::string_view name) noexcept
    {
        if (hasWord(name, "single"))
            return 1;
        if (hasWord(name, "twin"))
            return 2;
        if (hasWord(name, "rotary"))
            return 2;
        for (std::size_t i = 0; i < name.size(); ++i)
            if (std::isdigit(static_cast<unsigned char>(name[i])))
            {
                int v = 0;
                while (i < name.size() && std::isdigit(static_cast<unsigned char>(name[i])))
                    v = v * 10 + (name[i++] - '0');
                // "V-twin 45" is caught above; a number after the cylinders' (an angle) is not the count.
                return v;
            }
        return 0;
    }

    inline bool isRotary(std::string_view name) noexcept { return hasWord(name, "rotary"); }
}
