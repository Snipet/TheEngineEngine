// app/FrameTimes.h: the frame recorder (--frame-times, --frame-rows FILE, TEE_FRAME_TIMES): when each of the window's
// frames began, what each part of it cost, and what reached it from the audio thread, kept in memory taken before the
// loop begins and said at the exit as a page a person can read and paste. It is for a stutter on a machine nobody here
// has: the page says which part of the late frames was late.
//
// The class knows no window, no GPU and no clock: app/Main.cpp gives it the times (nanoseconds, one steady clock), so
// that its sums are tested on made-up frames. Off, there is none: each place that would tell it something tests a null
// pointer and goes on. On, nothing is allocated, written or locked between begin() and the end of the loop.
//
// A turn of the loop (funkgui::desktop::App::pump), as FunkGui's Group::turn runs it, and where each time is read:
//
//   turnBegins    before pump()                           the wait for the frame's time, and the events
//   frameBegins   AppOptions::beforeTick                  (nothing can be read between the wait and the events)
//   tickBegins    the main Panel's tick, on entry         (app/TickHook.h)
//   workEnds      the application's own work is done      the wheel, the document to the engine, the bake, the assistant
//   tickEnds      the Panel's tick returns                the interface's
//   drawBegins, drawEnds                                  the Panel's draw: the recording
//   turnEnds      pump() returned                         the canvas's end, the submission, bgfx::frame()
//   rendered      bgfx's own stamps of its submission     splits the last part: before it, the renderer, after it (the
//                 (bgfx::getStats: cpuTimeBegin, End)     present: where a wait for the display is, on Direct3D 11)
//
// When a picture is on the glass is not among them: no public call of FunkGui, bgfx or SDL says it.
#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace tee::app
{
    class FrameTimes
    {
    public:
        // A turn that ticked the main Panel. Times in ns; 0: not reached.
        struct Row
        {
            std::int64_t turn = 0, frame = 0, tick = 0, work = 0, ticked = 0, draw = 0, drawn = 0;
            std::int64_t render = 0, rendered = 0, end = 0;
            float dt = 0.0f;                    // what the Panel was given, s
            std::uint32_t callbacks = 0;        // the audio device's, since the row before
            std::uint32_t audioFrames = 0;      // the sample frames they asked for
            std::uint32_t emptyTurns = 0;       // turns with no frame since the row before (events, timers)
            bool submitted = false;             // drawn, and given to the GPU
            bool fullRate = false;              // the Panel asked for the next frame at once (something moves)
        };

        // What does not change while it runs, for the page.
        struct Facts
        {
            double displayHz = 0.0;             // the window's display's, as SDL says it (0: not known)
            std::vector<std::string> lines;     // the displays, the renderer, the window, the audio, the machine
        };

        // `capacity`: the rows kept, the newest (some 36 minutes at 60 a second by default).
        explicit FrameTimes(std::size_t capacity = 131072);

        void setFacts(Facts f) { facts_ = std::move(f); }

        void turnBegins(std::int64_t ns) noexcept;
        void frameBegins(std::int64_t ns) noexcept;
        void tickBegins(std::int64_t ns, float dt) noexcept;
        void workEnds(std::int64_t ns) noexcept;
        void tickEnds(std::int64_t ns) noexcept;
        void drawBegins(std::int64_t ns) noexcept;
        void drawEnds(std::int64_t ns) noexcept;
        void askedFullRate(bool on) noexcept;
        // bgfx's stamps of the submission it finished last, on this clock: told after turnEnds. The row they fall in gets them
        // (the turn's before, as bgfx gives them); stamps that fall in none are let go, and that frame has no split.
        void rendered(std::int64_t begin, std::int64_t end) noexcept;
        // `submitted`: the window's count of frames drawn moved. `callbacks`, `audioFrames`: the device's counts so far.
        void turnEnds(std::int64_t ns, bool submitted, std::uint64_t callbacks, std::uint64_t audioFrames) noexcept;

        std::size_t size() const noexcept { return count_; }
        const Row& row(std::size_t i) const noexcept;       // 0 the oldest kept
        std::uint64_t dropped() const noexcept { return dropped_; }

        // The numbers of the page, over the intervals between two frames given to the GPU one after the other, the
        // first of which asked for full rate (an idle window's 12 a second are not a stutter).
        enum Part { kWait, kWork, kTick, kDraw, kSubmit, kRender, kPresent, kParts };
        static const char* partName(int part) noexcept;
        struct Sums
        {
            std::size_t intervals = 0;
            double periodMs = 0.0;              // the display's (0: not known)
            double median = 0.0, p1 = 0.0, p95 = 0.0, p99 = 0.0, longest = 0.0;     // ms, from end to end
            double longestAt = 0.0;             // s into the record
            std::size_t overPeriods = 0;        // over one and a half periods of the display
            std::size_t late = 0;               // over one and a half times the usual (the greater of period and median)
            std::size_t lateBy[kParts] = {};    // each late one by the part that was most over its own median
            double partMedian[kParts] = {}, partP99[kParts] = {}, partLongest[kParts] = {};
            // How long each picture would stand, in refreshes, if each were shown at the first refresh after its frame
            // ended, at the phase of the refresh that makes them most even. [k]: k refreshes, [0]: never shown (two
            // ended before one refresh), [7]: 7 or more. An inference: nothing says when a refresh was.
            std::size_t stood[8] = {};
            double uneven = 0.0;                // the share that stood another number of refreshes than the commonest
            std::size_t blocks[8] = {};         // the audio callbacks between two frames: how many had 0, 1, ... 7 or more
            std::size_t unsplit = 0;            // those whose frame has no stamps of bgfx's: all of its end is kSubmit's
            double blocksMean = 0.0;            // ... on average
            double blockFrames = 0.0;           // the sample frames of one callback, their mean
        };
        Sums sums() const;

        // The page: the facts, the numbers, and what they point to.
        std::string summary() const;
        // Every row kept, a line each, tab-separated, times in ms from the first. False and why.
        bool writeRows(const std::filesystem::path& file, std::string& why) const;

    private:
        bool interval(std::size_t i) const noexcept;        // row i ends one (with the row before it)
        void parts(std::size_t i, double (&ms)[kParts]) const noexcept;

        std::vector<Row> rows_;
        std::size_t head_ = 0, count_ = 0;                  // the next to write; how many are kept
        std::uint64_t dropped_ = 0;
        Row now_{};
        bool open_ = false;                                 // between turnBegins and turnEnds
        std::uint32_t emptyTurns_ = 0;
        std::uint64_t callbacksSeen_ = 0, audioSeen_ = 0;
        Facts facts_{};
    };
}
