// ui/views/garage/Listing.cpp: see Listing.h. Moved out of GarageWorkspace.cpp (refilter, drawCard's line) unchanged.
#include "views/garage/Listing.h"

#include "views/scope/Layout.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <limits>

namespace tee::ui::garage
{
    const char* const kSortWords[4] = { "NAME", "POWER", "DISPLACEMENT", "LAYOUT" };
    const char* const kSortHelp[4] = {
        "Order the builds by name, A to Z",
        "Order the builds by peak power, the most first",
        "Order the builds by displacement, the largest first",
        "Order the builds by their number of cylinders, the fewest first",
    };
    const char* const kFilterWords[5] = { "ALL", "BUILDS", "ENGINES", "CARS", "TUNES" };
    const char* const kFilterHelp[5] = {
        "Show every file: whole builds, engines, cars and tunes",
        "Show only whole builds: an engine in a car with its tune",
        "Show only engines, to put in this car",
        "Show only cars, to put this engine in",
        "Show only tunes, to try on this engine",
    };

    float wordsWidth(const std::string& s) noexcept { return 24.0f + 8.0f * static_cast<float>(s.size()); }

    std::string lower(std::string s)
    {
        for (char& c : s)
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        return s;
    }

    std::vector<std::string> haystacks(const std::vector<BuildSummary>& all, const FieldDoc& doc)
    {
        std::vector<std::string> out;
        out.reserve(all.size());
        for (const BuildSummary& b : all)
            out.push_back(lower(b.name + " " + sentence(b, doc) + " " + b.notes));
        return out;
    }

    std::vector<int> listing(const std::vector<BuildSummary>& all, const FieldDoc& doc, const std::string& query,
                             Filter filter, Sort sort, const std::vector<std::string>* hay)
    {
        if (hay != nullptr && hay->size() != all.size())
            hay = nullptr;
        constexpr double kNaN = std::numeric_limits<double>::quiet_NaN();
        std::vector<int> shown;
        const std::string q = lower(query);
        for (int i = 0; i < static_cast<int>(all.size()); ++i)
        {
            const BuildSummary& b = all[static_cast<std::size_t>(i)];
            const bool part = filter == Filter::all || (filter == Filter::whole && b.part == Part::whole)
                           || (filter == Filter::engine && b.part == Part::engine) || (filter == Filter::car && b.part == Part::car)
                           || (filter == Filter::tune && b.part == Part::tune);
            if (!part)
                continue;
            if (!q.empty())
            {
                const bool found = hay != nullptr ? (*hay)[static_cast<std::size_t>(i)].find(q) != std::string::npos
                                                  : lower(b.name + " " + sentence(b, doc) + " " + b.notes).find(q)
                                                        != std::string::npos;
                if (!found)
                    continue;
            }
            shown.push_back(i);
        }
        const auto key = [&](int i) -> double {
            const BuildSummary& b = all[static_cast<std::size_t>(i)];
            switch (sort)
            {
                case Sort::power: return -b.curve.peakPower().value;
                case Sort::displacement: return -displacement(b, doc);
                case Sort::layout:
                {
                    const double n = layout::cylindersOf(choiceOf(b, doc, "engine.layout"));
                    return n > 0 ? n : kNaN;
                }
                case Sort::name: break;
            }
            return 0.0;
        };
        std::stable_sort(shown.begin(), shown.end(), [&](int a, int b) {
            if (sort == Sort::name)
                return lower(all[static_cast<std::size_t>(a)].name) < lower(all[static_cast<std::size_t>(b)].name);
            const double ka = key(a), kb = key(b);
            if (std::isfinite(ka) != std::isfinite(kb))
                return std::isfinite(ka);   // what has no number goes last
            if (ka != kb && std::isfinite(ka))
                return ka < kb;
            return lower(all[static_cast<std::size_t>(a)].name) < lower(all[static_cast<std::size_t>(b)].name);
        });
        return shown;
    }

    std::string cardLine(const BuildSummary& b, const FieldDoc& doc, const Units& units)
    {
        std::string line = sentence(b, doc);
        if (!line.empty())
            return line;
        int n = 0;
        for (const FieldValue& v : b.values)
        {
            const int f = doc.find(v.path);
            if (f < 0 || doc.info(f).quantity == Quantity::none)
                continue;
            line += (n++ ? ", " : "") + lower(doc.info(f).label) + " " + valueText(&v, doc, v.path, units);
            if (n == 2)
                break;
        }
        return line;
    }

    const char* loadWords(Part part) noexcept
    {
        return part == Part::engine ? "Put the engine in"
             : part == Part::car    ? "Put the engine in the car"
             : part == Part::tune   ? "Tried the tune"
                                    : "Loaded";
    }

    const char* loadButtonWords(Part part) noexcept
    {
        return part == Part::engine ? "PUT THIS ENGINE IN"
             : part == Part::car    ? "USE THIS CAR"
             : part == Part::tune   ? "TRY THIS TUNE"
                                    : "LOAD THIS BUILD";
    }

    const char* loadButtonHelp(Part part) noexcept
    {
        return part == Part::engine ? "Put the chosen engine in this car, keeping this car and its tune"
             : part == Part::car    ? "Put this engine in the chosen car, keeping this engine and its tune"
             : part == Part::tune   ? "Try the chosen tune on this engine, keeping this engine and car"
                                    : "Load the chosen build: its engine, car and tune replace this one's";
    }

    std::string cardTag(const BuildSummary& b, bool unsaved)
    {
        return b.current ? (unsaved ? "CURRENT  * UNSAVED" : "CURRENT") : b.user ? "YOURS" : "SHIPPED";
    }
}
