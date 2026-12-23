// tests/sim/exhaust/RadiateTest.cpp: the sound out of the open end, the flow's change (sim/exhaust/network.fm solveOpen,
// exhaust.fm's tail), while a size moves. Card G.
#include "Rig.h"
#include "sim/Twin.h"

#include <catch2/catch_test_macros.hpp>

#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

using namespace tee;

namespace
{
    // The sharpest corner of the output (the largest |x - 2 x1 + x2|, either channel) from 4 s to 9 s of an idle, the tail's
    // bore stated at `from` from the start and, if typed, written `to` at 4 s
    double cornerAfter(EnginePlayer& p, double from, double to, bool typed)
    {
        EngineBuild b = test::engineBuild(p, "first");
        b.values["exhaust.tailD"] = {from};
        p.reset();
        applyBuild(p, b);
        p.reset(48000.0, true);
        std::vector<float> l(512), r(512);
        EnginePlayer::Controls& c = p.controls();
        c.mode = EnginePlayer::kModeBench;
        double last[2][2] = {{0, 0}, {0, 0}}, most = 0.0;
        long n = 0;
        for (int k = 0; k < static_cast<int>(9.0 * 48000.0 / 512.0); ++k)
        {
            const double t = k * 512.0 / 48000.0;
            c.ignition = t < 1.0 ? EnginePlayer::kIgnitionStart : EnginePlayer::kIgnitionOn;
            c.throttle = 0.0f;
            if (typed && k == static_cast<int>(4.0 * 48000.0 / 512.0))
            {
                std::string error;
                REQUIRE(p.setSpec("exhaust.tailD", to, error));
            }
            p.process(l.data(), r.data(), 512);
            for (int i = 0; i < 512; ++i, ++n)
                for (int s = 0; s < 2; ++s)
                {
                    const double x = s == 0 ? l[static_cast<std::size_t>(i)] : r[static_cast<std::size_t>(i)];
                    if (n >= 2 && t >= 4.0)
                        most = std::fmax(most, std::fabs(x - 2.0 * last[s][0] + last[s][1]));
                    last[s][1] = last[s][0];
                    last[s][0] = x;
                }
        }
        return most;
    }
}

// A tail bore typed while the engine idles glides there, and the pipe's impedance moves with it once in 16 samples: the flow
// out of the same wave stepped, and its change, which is the sound, was a spike each time (IE-X, 22 Dec: 23 and 28 times the
// listening case's limit on first.json and the twin-turbo V8). Now the last flow is read again at the new impedance while the
// area moves, and at rest nothing of it is taken (306 of 306 shipped builds' samples the same to the bit, G's page). Measured
// 23 Dec on this case: before, the corner after the typing 23.2 times the engine's own; with it, 3.0 (IE-X's control, the
// impedance moved every sample: 5.9). The bound is that control's
TEST_CASE("a tail bore typed while idling is not heard as a tick", "[exhaust][engine][radiate][part-2]")
{
    EnginePlayer* p = test::enginePlayer(48000.0).release();
    const double alone = cornerAfter(*p, 0.045, 0.045, false);
    const double typed = cornerAfter(*p, 0.045, 0.060, true);
    std::printf("first.json, the tail's bore typed 45 to 60 mm at 4 s: the sharpest corner after it %.6f, left alone %.6f (%.2f times)\n",
                typed, alone, typed / alone);
    CHECK(alone > 0.0);
    CHECK(typed < 6.0 * alone);
}
