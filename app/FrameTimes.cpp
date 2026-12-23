// app/FrameTimes.cpp: FrameTimes.h.
#include "FrameTimes.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <fstream>

namespace tee::app
{
    namespace
    {
        double ms(std::int64_t ns) { return static_cast<double>(ns) * 1e-6; }

        // The value a share `q` of the sorted list is at or under.
        double at(const std::vector<double>& sorted, double q)
        {
            if (sorted.empty())
                return 0.0;
            const double k = std::ceil(q * static_cast<double>(sorted.size())) - 1.0;
            return sorted[static_cast<std::size_t>(std::clamp(k, 0.0, static_cast<double>(sorted.size() - 1)))];
        }

        double share(std::size_t n, std::size_t of)
        {
            return of == 0 ? 0.0 : 100.0 * static_cast<double>(n) / static_cast<double>(of);
        }

        template <class... A>
        void line(std::string& out, const char* format, A... a)
        {
            char text[400];
            std::snprintf(text, sizeof text, format, a...);
            out += text;
            out += '\n';
        }
    }

    FrameTimes::FrameTimes(std::size_t capacity) : rows_(std::max<std::size_t>(capacity, 2)) {}

    const char* FrameTimes::partName(int part) noexcept
    {
        switch (part)
        {
            case kWait: return "waiting, events";
            case kWork: return "the app's work";
            case kTick: return "interface tick";
            case kDraw: return "interface draw";
            case kSubmit: return "submission";
            case kRender: return "renderer";
            case kPresent: return "present";
            default: return "";
        }
    }

    const FrameTimes::Row& FrameTimes::row(std::size_t i) const noexcept
    {
        return rows_[(head_ + rows_.size() - count_ + i) % rows_.size()];
    }

    void FrameTimes::turnBegins(std::int64_t ns) noexcept
    {
        now_ = {};
        now_.turn = ns;
        open_ = true;
    }

    void FrameTimes::frameBegins(std::int64_t ns) noexcept
    {
        now_.frame = ns;
    }

    void FrameTimes::tickBegins(std::int64_t ns, float dt) noexcept
    {
        // (a tick with no frame begun is FunkGui's event watch's, during a resize: a frame of its own inside the turn's
        // events, not one of the loop's)
        if (!open_ || now_.frame == 0)
            return;
        now_.tick = ns;
        now_.dt = dt;
    }

    void FrameTimes::workEnds(std::int64_t ns) noexcept
    {
        if (now_.tick != 0)
            now_.work = ns;
    }

    void FrameTimes::tickEnds(std::int64_t ns) noexcept
    {
        if (now_.tick != 0)
            now_.ticked = ns;
    }

    void FrameTimes::drawBegins(std::int64_t ns) noexcept
    {
        if (now_.tick != 0)
            now_.draw = ns;
    }

    void FrameTimes::drawEnds(std::int64_t ns) noexcept
    {
        if (now_.tick != 0)
            now_.drawn = ns;
    }

    void FrameTimes::askedFullRate(bool on) noexcept
    {
        now_.fullRate = on;
    }

    void FrameTimes::rendered(std::int64_t begin, std::int64_t end) noexcept
    {
        // (the stamps are to the microsecond and the clocks are read one after the other: a few of play)
        constexpr std::int64_t kPlay = 5000;
        if (end < begin)
            return;
        // (the last four given to the GPU, however many frames were ticked and drew nothing between them)
        for (std::size_t back = 1, given = 0; given < 4 && back <= count_; ++back)
        {
            Row& r = rows_[(head_ + rows_.size() - back) % rows_.size()];
            given += r.submitted ? 1 : 0;
            if (r.drawn != 0 && begin >= r.drawn - kPlay && end <= r.end + kPlay)
            {
                r.render = std::clamp(begin, r.drawn, r.end);
                r.rendered = std::clamp(end, r.render, r.end);
                return;
            }
        }
    }

    void FrameTimes::turnEnds(std::int64_t ns, bool submitted, std::uint64_t callbacks, std::uint64_t audioFrames) noexcept
    {
        open_ = false;
        if (now_.tick == 0)
        {
            ++emptyTurns_;
            return;
        }
        now_.end = ns;
        now_.submitted = submitted && now_.drawn != 0;
        // (a device opened again counts on: its counters are the object's, never set back)
        now_.callbacks = static_cast<std::uint32_t>(callbacks - callbacksSeen_);
        now_.audioFrames = static_cast<std::uint32_t>(audioFrames - audioSeen_);
        callbacksSeen_ = callbacks;
        audioSeen_ = audioFrames;
        now_.emptyTurns = emptyTurns_;
        emptyTurns_ = 0;
        rows_[head_] = now_;
        head_ = (head_ + 1) % rows_.size();
        if (count_ < rows_.size())
            ++count_;
        else
            ++dropped_;
    }

    bool FrameTimes::interval(std::size_t i) const noexcept
    {
        return i > 0 && row(i).submitted && row(i - 1).submitted && row(i - 1).fullRate;
    }

    void FrameTimes::parts(std::size_t i, double (&out)[kParts]) const noexcept
    {
        const Row& r = row(i);
        const bool split = r.render != 0;
        out[kWait] = ms(r.tick - row(i - 1).end);
        out[kWork] = ms(r.work - r.tick);
        out[kTick] = ms(r.ticked - r.work);
        out[kDraw] = ms(r.drawn - r.ticked);
        out[kSubmit] = ms((split ? r.render : r.end) - r.drawn);
        out[kRender] = split ? ms(r.rendered - r.render) : 0.0;
        out[kPresent] = split ? ms(r.end - r.rendered) : 0.0;
    }

    FrameTimes::Sums FrameTimes::sums() const
    {
        Sums s;
        s.periodMs = facts_.displayHz > 0.0 ? 1000.0 / facts_.displayHz : 0.0;
        std::size_t lastDrawn = count_;
        while (lastDrawn > 0 && !row(--lastDrawn).submitted)
        {
        }
        std::vector<double> spans, part[kParts];
        double callbacks = 0.0, audio = 0.0;
        for (std::size_t i = 1; i < count_; ++i)
        {
            if (!interval(i))
                continue;
            const double span = ms(row(i).end - row(i - 1).end);
            spans.push_back(span);
            if (span > s.longest)
            {
                s.longest = span;
                s.longestAt = static_cast<double>(row(i).end - row(0).turn) * 1e-9;
            }
            double p[kParts];
            parts(i, p);
            for (int k = 0; k < kParts; ++k)
                part[k].push_back(p[k]);
            // (the last drawn frame's stamps would have come with the next one drawn)
            s.unsplit += row(i).render == 0 && i != lastDrawn ? 1 : 0;
            ++s.blocks[std::min<std::uint32_t>(row(i).callbacks, 7)];
            callbacks += row(i).callbacks;
            audio += row(i).audioFrames;
        }
        s.intervals = spans.size();
        s.blockFrames = callbacks > 0.0 ? audio / callbacks : 0.0;
        s.blocksMean = spans.empty() ? 0.0 : callbacks / static_cast<double>(spans.size());
        if (spans.empty())
            return s;
        std::vector<double> sorted = spans;
        std::sort(sorted.begin(), sorted.end());
        s.median = at(sorted, 0.5);
        s.p1 = at(sorted, 0.01);
        s.p95 = at(sorted, 0.95);
        s.p99 = at(sorted, 0.99);
        for (int k = 0; k < kParts; ++k)
        {
            std::vector<double> v = part[k];
            std::sort(v.begin(), v.end());
            s.partMedian[k] = at(v, 0.5);
            s.partP99[k] = at(v, 0.99);
            s.partLongest[k] = v.back();
        }
        const double usual = std::max(s.periodMs, s.median);
        for (std::size_t n = 0; n < spans.size(); ++n)
        {
            if (s.periodMs > 0.0 && spans[n] > 1.5 * s.periodMs)
                ++s.overPeriods;
            if (spans[n] <= 1.5 * usual)
                continue;
            ++s.late;
            int worst = 0;
            for (int k = 1; k < kParts; ++k)
                if (part[k][n] - s.partMedian[k] > part[worst][n] - s.partMedian[worst])
                    worst = k;
            ++s.lateBy[worst];
        }
        // how long each would stand, at the phase that makes them most even
        if (s.periodMs > 0.0)
        {
            constexpr int kPhases = 32;
            double best = 2.0;
            for (int phase = 0; phase < kPhases; ++phase)
            {
                const double shift = s.periodMs * phase / kPhases;
                const auto refresh = [&](std::size_t i) {
                    return static_cast<std::int64_t>(std::floor((ms(row(i).end - row(0).turn) + shift) / s.periodMs));
                };
                std::size_t stood[8] = {};
                for (std::size_t i = 1; i < count_; ++i)
                    if (interval(i))
                        ++stood[std::clamp<std::int64_t>(refresh(i) - refresh(i - 1), 0, 7)];
                const std::size_t most = *std::max_element(std::begin(stood), std::end(stood));
                const double uneven = 1.0 - static_cast<double>(most) / static_cast<double>(spans.size());
                if (uneven < best)
                {
                    best = uneven;
                    std::copy(std::begin(stood), std::end(stood), std::begin(s.stood));
                }
            }
            s.uneven = best;
        }
        return s;
    }

    std::string FrameTimes::summary() const
    {
        std::string out = "---- frame times (copy from here to the end) ----\n";
        for (const std::string& l : facts_.lines)
            out += l + '\n';
        const Sums s = sums();
        std::size_t submitted = 0;
        for (std::size_t i = 0; i < count_; ++i)
            submitted += row(i).submitted ? 1 : 0;
        line(out, "recorded: %.1f s, %zu frames ticked, %zu drawn%s",
             count_ == 0 ? 0.0 : static_cast<double>(row(count_ - 1).end - row(0).turn) * 1e-9, count_, submitted,
             dropped_ != 0 ? " (the newest; older ones were let go)" : "");
        if (s.intervals == 0)
        {
            out += "nothing moved: no two frames were drawn one after the other at full rate\n---- end ----\n";
            return out;
        }
        line(out, "while something moved: %zu intervals from one drawn frame to the next", s.intervals);
        line(out, "  usual %.2f ms (%.1f a second); 1 %% under %.2f, 5 %% over %.2f, 1 %% over %.2f; longest %.1f at %.1f s",
             s.median, 1000.0 / std::max(s.median, 1e-3), s.p1, s.p95, s.p99, s.longest, s.longestAt);
        if (s.periodMs > 0.0)
            line(out, "  the display's period is %.2f ms: %zu (%.1f %%) were over one and a half of it", s.periodMs,
                 s.overPeriods, share(s.overPeriods, s.intervals));
        else
            out += "  the display's period is not known\n";
        {
            static constexpr double kEdges[] = { 6, 8, 10, 12, 14, 16, 18, 21, 25, 34, 50, 100 };
            constexpr std::size_t kBins = std::size(kEdges) + 1;
            std::size_t bins[kBins] = {};
            for (std::size_t i = 1; i < count_; ++i)
                if (interval(i))
                    ++bins[std::upper_bound(std::begin(kEdges), std::end(kEdges), ms(row(i).end - row(i - 1).end))
                           - std::begin(kEdges)];
            out += "  by length, ms:";
            for (std::size_t b = 0; b < kBins; ++b)
                if (bins[b] != 0)
                {
                    char text[64];
                    if (b == 0)
                        std::snprintf(text, sizeof text, " under %g: %zu;", kEdges[0], bins[b]);
                    else if (b == kBins - 1)
                        std::snprintf(text, sizeof text, " over %g: %zu;", kEdges[b - 1], bins[b]);
                    else
                        std::snprintf(text, sizeof text, " %g-%g: %zu;", kEdges[b - 1], kEdges[b], bins[b]);
                    out += text;
                }
            out.back() = '\n';
        }
        if (s.periodMs > 0.0)
        {
            out += "  refreshes each would stand for, at best (worked out, not seen):";
            for (int k = 0; k < 8; ++k)
                if (s.stood[k] != 0)
                {
                    char text[48];
                    std::snprintf(text, sizeof text, " %d%s: %.1f %%;", k, k == 7 ? " or more" : "",
                                  share(s.stood[k], s.intervals));
                    out += text;
                }
            out.back() = '\n';
        }
        out += "where the time went, ms (usual / 1 % over / longest), and the late frames each made late:\n";
        for (int k = 0; k < kParts; ++k)
            line(out, "  %-16s %7.2f / %7.2f / %7.2f   %zu", partName(k), s.partMedian[k], s.partP99[k], s.partLongest[k],
                 s.lateBy[k]);
        line(out, "  late: %zu (%.1f %%), over one and a half times the usual", s.late, share(s.late, s.intervals));
        if (s.unsplit != 0)
            line(out, "  %zu frames have no split of their end (the system's clock was set, or bgfx gave no times): their renderer "
                      "and present are counted under submission", s.unsplit);
        out += "audio callbacks from one frame to the next:";
        for (int k = 0; k < 8; ++k)
            if (s.blocks[k] != 0)
            {
                char text[48];
                std::snprintf(text, sizeof text, " %d%s: %.1f %%;", k, k == 7 ? " or more" : "",
                              share(s.blocks[k], s.intervals));
                out += text;
            }
        out.pop_back();
        line(out, "; %.0f sample frames each", s.blockFrames);

        // What it points to: the bounds are said with each
        out += "what this points to:\n";
        bool any = false;
        if (s.uneven > 0.05 && s.partMedian[kPresent] + s.partMedian[kRender] < 0.25 * s.periodMs
            && share(s.late, s.intervals) < s.uneven * 100.0)
        {
            any = true;
            line(out, "  PACE: %.0f %% of the pictures would stand another number of refreshes than the rest (over 5 %%), and "
                      "the display holds no frame back: the loop's own clock paces them, not the display.", s.uneven * 100.0);
        }
        if (s.late * 200 > s.intervals)
        {
            any = true;
            const int worst = static_cast<int>(std::max_element(std::begin(s.lateBy), std::end(s.lateBy)) - std::begin(s.lateBy));
            line(out, "  LATE FRAMES: %.1f %% (over 0.5 %%), %zu of %zu of them for: %s.", share(s.late, s.intervals),
                 s.lateBy[worst], s.late, partName(worst));
        }
        const double busy = s.partP99[kWork] + s.partP99[kTick] + s.partP99[kDraw];
        if (const double room = std::max(s.periodMs, s.median); busy > 0.5 * room)
        {
            any = true;
            line(out, "  HEAVY FRAMES: the interface's thread is at %.1f ms of a frame's %.1f on 1 %% of them (over half).",
                 busy, room);
        }
        {
            const std::size_t most = *std::max_element(std::begin(s.blocks), std::end(s.blocks));
            // (small blocks come three or four to a frame whatever anyone does; the step is seen when it is a large part)
            if (s.blocksMean > 0.0 && s.blocksMean < 2.5 && share(most, s.intervals) < 90.0)
            {
                any = true;
                line(out, "  AUDIO BLOCKS: the engine's picture moves by a different number of blocks from frame to frame "
                          "(%.1f on average, the commonest number in %.0f %%: under 2.5, and under 90 %%).",
                     s.blocksMean, share(most, s.intervals));
            }
        }
        if (!any)
            out += "  none of the four it can tell (pace, late frames, heavy frames, audio blocks).\n";
        out += "---- end ----\n";
        return out;
    }

    bool FrameTimes::writeRows(const std::filesystem::path& file, std::string& why) const
    {
        std::ofstream f(file, std::ios::binary | std::ios::trunc);
        if (!f)
        {
            why = "the file cannot be written";
            return false;
        }
        f << "turn\tframe\ttick\twork\tticked\tdraw\tdrawn\trender\trendered\tend\tdt\tcallbacks\taudioFrames\temptyTurns\t"
             "submitted\tfullRate\n";
        const std::int64_t zero = count_ != 0 ? row(0).turn : 0;
        for (std::size_t i = 0; i < count_; ++i)
        {
            const Row& r = row(i);
            std::string text;
            char number[48];
            for (const std::int64_t t : { r.turn, r.frame, r.tick, r.work, r.ticked, r.draw, r.drawn, r.render, r.rendered, r.end })
            {
                if (t != 0)
                {
                    std::snprintf(number, sizeof number, "%.4f", ms(t - zero));
                    text += number;
                }
                text += '\t';           // (not reached: empty)
            }
            std::snprintf(number, sizeof number, "%.4f", static_cast<double>(r.dt) * 1000.0);
            f << text << number << '\t' << r.callbacks << '\t' << r.audioFrames << '\t' << r.emptyTurns << '\t'
              << (r.submitted ? 1 : 0) << '\t' << (r.fullRate ? 1 : 0) << '\n';
        }
        f.flush();
        if (!f)
        {
            why = "the file was not written whole";
            return false;
        }
        return true;
    }
}
