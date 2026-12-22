// host/include/tee/PeakPlace.h: where a curve's peak is, said by its spans: the one function that decides it for every
// reader (the predictor's curve in tee/Predict.h, the validation, the interface's cards and DYNO, the assistant). Nothing
// but the standard library, so a reader that does not link the host includes this alone (W's finding, 22 Dec: the
// interface's views do not link tee_host). Moved here unchanged from Predict.h/.cpp; the lead's ruling, 22 Dec.
#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <vector>

namespace tee
{
    // Where a curve's peak is: the one place that decides it, for every reader (the lead's ruling, 22 Dec, on P's
    // p-peak-place-measure.md and C's c-peak-place-predictor.md, amended twice on P's measures). A point is measured to
    // its settle tolerance (and, near a top, sometimes a few per cent off where it was still moving), so on a top
    // flatter than that the highest point is the grid's choice: the six's place of peak power moved 7081 / 7840 / 7241
    // rpm with the grid shifted 8 rpm. So the peak is said by its spans: the points within `share` of its value, each
    // span contiguous but for gaps of up to `bridge` points under the share (one rough point, N1's 7388 some 4 % under
    // both neighbours, does not split a flat top: contiguous alone left 6 of P's 68 rows unstable, bridging two 4),
    // and a separate hump past such a gap a span of its own (three shipped torque curves have two humps within 2 %: on
    // the hot hatch the highest point is in the upper on two grids, the lower on the third). The highest point's span
    // first; the others by their own highest, the higher first.
    struct PeakSpan
    {
        double from = 0.0;      // rad/s: its first point within the share
        double to = 0.0;        // ... and its last (from == to: one point)
        double centre = 0.0;    // rad/s: (from + to) / 2
        double value = 0.0;     // its highest point's: N m, or W
        double speed = 0.0;     // rad/s, that point's
        int points = 0;         // its points within the share (a bridged gap's are not counted)
        bool openBelow = false; // it reaches the curve's first point read: the plateau may go on below it
        bool openAbove = false; // ... its last: the plateau cut by the curve's end
    };

    struct PeakPlace
    {
        bool found = false;     // false: no point to read (none valid and clear of the limiter)
        double value = 0.0;     // the highest point's: N m, or W
        double speed = 0.0;     // rad/s, the highest point's (the first of equals): what the readers print today
        std::vector<PeakSpan> spans;   // every span within the share, the highest point's first (spans[0])
    };

    // The share's default: twice the settle tolerance (PredictOptions::tolerance, 0.01), P's M3 at 2 %. The bridge's:
    // gaps of up to two points under the share inside one span. The count stands for a WIDTH, kPeakBridgeRpm (W, 22 Dec,
    // docs/handoffs/w-peak-words.md): two points on the validation's grids. A curve on another step takes the count that
    // width gives on it, peakBridge (the interface's 16-point curve: 0 to 2), so the rule is written once. The width is
    // three steps of 180 rpm (the lead, 22 Dec): a grid of 176.67 rpm, which 530 would have given one, gives two.
    constexpr double kPeakShare = 0.02;
    constexpr int kPeakBridge = 2;
    constexpr double kPeakBridgeRpm = 540.0;   // three steps of 180 rpm: two points on every fine grid to 180 (176.67 too)

    // On any curve, `values` at `speeds` (rad/s), in rising speed: a stepped dyno's points, the DYNO's trace. A value
    // that is not finite is no point.
    inline PeakPlace peakPlace(const std::vector<double>& speeds, const std::vector<double>& values,
                               double share = kPeakShare, int bridge = kPeakBridge)
    {
        PeakPlace place;
        std::vector<std::size_t> read;   // the points that are points
        for (std::size_t i = 0; i < speeds.size() && i < values.size(); ++i)
            if (std::isfinite(speeds[i]) && std::isfinite(values[i]))
                read.push_back(i);
        if (read.empty())
            return place;
        std::size_t top = 0;   // into `read`
        for (std::size_t k = 1; k < read.size(); ++k)
            if (values[read[k]] > values[read[top]])
                top = k;
        place.found = true;
        place.value = values[read[top]];
        place.speed = speeds[read[top]];
        const double floor = place.value - std::fabs(place.value) * std::max(0.0, share);
        const std::size_t gap = static_cast<std::size_t>(std::max(0, bridge));
        // the points within the share, in turn; a span ends where more than `bridge` points in a row are under it
        std::size_t topSpan = 0;
        bool open = false;
        std::size_t last = 0;   // into `read`: the span's last point within the share so far
        for (std::size_t k = 0; k < read.size(); ++k)
        {
            const double v = values[read[k]];
            if (v < floor)
                continue;
            if (!open || k - last - 1 > gap)
            {
                place.spans.push_back(PeakSpan{});
                PeakSpan& s = place.spans.back();
                s.from = speeds[read[k]];
                s.value = v;
                s.speed = speeds[read[k]];
                s.openBelow = k == 0;
                open = true;
            }
            PeakSpan& s = place.spans.back();
            s.to = speeds[read[k]];
            ++s.points;
            if (v > s.value)
            {
                s.value = v;
                s.speed = speeds[read[k]];
            }
            if (k == top)
                topSpan = place.spans.size() - 1;
            s.openAbove = k + 1 == read.size();
            last = k;
        }
        for (PeakSpan& s : place.spans)
            s.centre = 0.5 * (s.from + s.to);
        // the highest point's first; the others by their own highest, the higher first
        std::rotate(place.spans.begin(), place.spans.begin() + static_cast<std::ptrdiff_t>(topSpan),
                    place.spans.begin() + static_cast<std::ptrdiff_t>(topSpan) + 1);
        std::stable_sort(place.spans.begin() + 1, place.spans.end(),
                         [](const PeakSpan& a, const PeakSpan& b) { return a.value > b.value; });
        return place;
    }

    // The bridge's count for a curve's own step: kPeakBridgeRpm over the median step between its speeds (rad/s, in
    // rising speed), less one, held to 0..2: steps of 145, 176, 176.67 and 180 rpm give 2; 181 gives 1; 333 and 650 give
    // 0. Fewer than two speeds: 0, nothing to bridge.
    inline int peakBridge(const std::vector<double>& speeds)
    {
        std::vector<double> steps;
        for (std::size_t i = 1; i < speeds.size(); ++i)
            if (std::isfinite(speeds[i]) && std::isfinite(speeds[i - 1]) && speeds[i] > speeds[i - 1])
                steps.push_back(speeds[i] - speeds[i - 1]);
        if (steps.empty())
            return 0;
        std::nth_element(steps.begin(), steps.begin() + static_cast<std::ptrdiff_t>(steps.size() / 2), steps.end());
        const double step = steps[steps.size() / 2] * 30.0 / 3.14159265358979323846;   // rpm
        // (+1e-9: a width that is exactly a whole number of steps counts them all, not one fewer by rounding)
        const int count = static_cast<int>(std::floor(kPeakBridgeRpm / step + 1e-9)) - 1;
        return std::clamp(count, 0, kPeakBridge);
    }
} // namespace tee
