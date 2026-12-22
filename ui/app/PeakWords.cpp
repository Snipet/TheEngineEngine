// ui/app/PeakWords.cpp: see PeakWords.h.
#include "app/PeakWords.h"

#include <tee/PeakPlace.h>

#include <algorithm>
#include <cmath>
#include <string_view>

namespace tee::ui
{
    namespace
    {
        constexpr const char* kEnDash = "\xE2\x80\x93";   // U+2013
    }

    std::vector<std::string> peakSpeedWords(const DynoTrace& trace, const std::vector<double>& values, const Units& units,
                                            PeakStyle style)
    {
        std::vector<double> speeds, heights;
        for (std::size_t i = 0; i < trace.speed.size() && i < values.size(); ++i)
            if (!trace.limitedAt(i) && std::isfinite(trace.speed[i]) && std::isfinite(values[i]))
            {
                speeds.push_back(trace.speed[i]);
                heights.push_back(values[i]);
            }
        const tee::PeakPlace place = tee::peakPlace(speeds, heights, tee::kPeakShare, tee::peakBridge(speeds));
        if (!place.found)
            return {};

        const std::string_view unit = units.unit(Quantity::rotation).name;
        const bool rpm = unit == "rpm";
        const auto one = [&](double si) { return units.number(Quantity::rotation, si, 0); };
        const auto rounded = [&](double si) {
            const double step = rpm ? 50.0 : 5.0;
            return formatNumber(std::round(units.toUser(Quantity::rotation, si) / step) * step, 0);
        };
        // a top: its ends where a point of the curve lies between them (wider than one step), else its highest point
        const auto top = [&](const tee::PeakSpan& s) {
            const bool wide = std::any_of(speeds.begin(), speeds.end(), [&](double w) { return w > s.from && w < s.to; });
            const std::string from = rounded(s.from), to = rounded(s.to);
            return wide && from != to ? from + kEnDash + to : one(s.speed);
        };
        const auto said = [&](const std::string& speed, bool several) {
            const char* at = several ? "" : style == PeakStyle::plot ? "@ " : "at ";
            return at + speed + (style == PeakStyle::plot && rpm ? std::string() : " " + std::string(unit));
        };
        std::string tops, points;
        for (const tee::PeakSpan& s : place.spans)
        {
            const char* sep = tops.empty() ? "" : " or ";
            tops += sep + top(s);
            points += sep + one(s.speed);
        }
        const bool several = place.spans.size() > 1;
        std::vector<std::string> out;
        for (const std::string& w : { said(tops, several), said(points, several), said(top(place.spans[0]), false),
                                      said(one(place.speed), false) })
            if (std::find(out.begin(), out.end(), w) == out.end())
                out.push_back(w);
        return out;
    }

    std::string peakPhrase(const std::string& value, const std::string& words)
    {
        if (words.empty())
            return value;
        return value + (words[0] >= '0' && words[0] <= '9' ? ", " : " ") + words;
    }

    std::string peakWordsWithin(const std::vector<std::string>& words, float room,
                                const std::function<float(const std::string&)>& width)
    {
        for (const std::string& w : words)
            if (width(w) <= room)
                return w;
        return words.empty() ? std::string() : words.back();
    }
}
