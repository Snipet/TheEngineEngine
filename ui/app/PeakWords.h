// ui/app/PeakWords.h: the speed a curve's peak is at, in words: the one place that words it, for every card (the lead's
// ruling, 22 Dec, docs/handoffs/w-peak-words.md). Where the peak is, is the host's peakPlace (tee/PeakPlace.h); this only
// says it:
//   one top no wider than the curve's step   "at 4520 rpm"          its highest point's speed
//   a flat top                               "at 5900-6800 rpm"     (an en dash) its ends to the nearest 50 rpm, 5 rad/s
//   several tops, the highest first          "6200 or 5160 rpm"     without "at" everywhere, so that the narrowest card
//                                                                   says them as every other place does
// in the person's unit of rotation.
#pragma once

#include "app/Workspace.h"

#include <functional>
#include <string>
#include <vector>

namespace tee::ui
{
    enum class PeakStyle
    {
        sentence,   // "at 4520 rpm"
        plot,       // the ribbon's: "@ 4520", its scale already in rpm; another unit is named, "@ 473 rad/s"
    };

    // How the peak of `values` (the trace's torque or its power) is said, the fullest first, then shorter ones for a
    // place without the room: each top as its highest point's speed; the first top alone; its highest point alone. The
    // limiter's points are no part of the curve. Empty: no peak.
    std::vector<std::string> peakSpeedWords(const DynoTrace& trace, const std::vector<double>& values, const Units& units,
                                            PeakStyle style = PeakStyle::sentence);
    // A value and its place in one phrase: "300 kW at 7000 rpm", "251 kW, 6200 or 5160 rpm"; the value alone without one.
    std::string peakPhrase(const std::string& value, const std::string& words);
    // The fullest of them no wider than `room`, whole; the shortest when none is. "" for none.
    std::string peakWordsWithin(const std::vector<std::string>& words, float room,
                                const std::function<float(const std::string&)>& width);
}
