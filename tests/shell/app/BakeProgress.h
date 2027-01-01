// tests/shell/app/BakeProgress.h: a case of the application's road waits BY THE BAKE's OWN PROGRESS, not a fixed span
// (C's rule, the lead's ruling of 30 Dec, c-economy-keys.md). The application's bakes run lowered (ThreadPriority.h), so
// a busy machine (the tier itself) may take its time: a wait is red only when what the frame waits on has not moved
// for kBakeStallSeconds. ctest's TIMEOUT is the outer wall.
#pragma once

#include <chrono>
#include <cstdint>
#include <cstdio>
#include <functional>
#include <string>
#include <thread>

namespace tee::test
{
    // C's number (EngineTest.cpp's kBakeStallSeconds), stated before any run against it: 300 s, the longest still span
    // measured (an Economy compile and the first point together, 188.6 s, lowered beside 2 x nproc busy threads) and
    // three fifths again
    inline constexpr double kBakeStallSeconds = 300.0;

    // Frames (`tick`) until nothing is waited on (`waitingOn`: AppFrame::waitingOn, the bake's phase and its points done
    // and asked, or the dyno's prediction) and the build (`hash`) has not changed, both for `quiet` seconds together:
    // true when settled; false when what is waited on has not moved for kBakeStallSeconds (a stall, not a slow machine),
    // and the words it stopped on are printed (stderr, in ctest's log).
    // Anything waited on restarts the stillness: a bake that has finished waits a tick to be taken in, with the build
    // still through the whole bake (C's run, 10 Dec, settled in that tick 2 runs in 5 without it).
    inline bool settleByProgress(const std::function<void()>& tick, const std::function<std::string()>& waitingOn,
                                 const std::function<std::uint64_t()>& hash, double quiet = 3.0)
    {
        using C = std::chrono::steady_clock;
        auto since = C::now();
        auto moved = since;
        std::uint64_t h = hash();
        std::string waited = waitingOn();
        for (;;)
        {
            tick();
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
            const auto now = C::now();
            if (const std::uint64_t now_h = hash(); now_h != h)
            {
                h = now_h;
                since = now;
                moved = now;
            }
            const std::string w = waitingOn();
            if (w != waited)
            {
                waited = w;
                moved = now;
            }
            if (!w.empty())
            {
                since = now;
                if (std::chrono::duration<double>(now - moved).count() > kBakeStallSeconds)
                {
                    // the phase it stopped in, said (VER-S, 30 Dec): the case's REQUIRE says only that it did not settle
                    std::fprintf(stderr, "settleByProgress: what the frame waits on has not moved for %.0f s: \"%s\"\n",
                                 kBakeStallSeconds, w.c_str());
                    return false;
                }
            }
            else if (std::chrono::duration<double>(now - since).count() > quiet)
                return true;
        }
    }
}
