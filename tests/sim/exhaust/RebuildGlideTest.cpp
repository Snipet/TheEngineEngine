// tests/sim/exhaust/RebuildGlideTest.cpp: a rebuild while a size glides leaves nothing of the moves behind in the builder
// (sim/exhaust/duct.fm Duct::clear, network.fm XNet::open). Card G.
#include "Rig.h"
#include "sim/Twin.h"

#include <catch2/catch_test_macros.hpp>

#include <cstdio>
#include <string>
#include <vector>

using namespace tee;

// VER-G, 24 Dec: a rebuild during a glide (first: the tail's bore 0.05 at 4 s, 0.065 at 5 s, and while it glides the
// muffler's length 0.5 at 5.02 s, a rebuild) left moves' targets and steps behind once their counts had ended them:
// a pipe's junctions' impedance move (zJTo, zJInc; ended by Duct::clear) and a new end's design move (rTo, rInc; ended
// by XNet::open). Measured 24 Dec at 6 s, 504 such fields read: on g-junction-step v6 alone 16 left, with Duct::clear's
// half alone 14 (the end's), with both none; the drive's sound the same to the bit (nothing reads a move's target or
// step once its count is 0). A move under way is in use, and is not counted
TEST_CASE("a rebuild while a size glides leaves nothing of the moves behind", "[exhaust][engine][junction][part-2]")
{
    EnginePlayer* p = test::enginePlayer(48000.0).release();
    EngineBuild b = test::engineBuild(*p, "first");
    p->reset();
    applyBuild(*p, b);
    p->reset(48000.0, true);
    EnginePlayer::Controls& c = p->controls();
    c.mode = EnginePlayer::kModeBench;
    c.throttle = 0.0f;
    std::vector<float> l(16), r(16);
    for (int k = 0; k < static_cast<int>(6.0 * 48000.0 / 16.0); ++k)
    {
        c.ignition = k < 3000 ? EnginePlayer::kIgnitionStart : EnginePlayer::kIgnitionOn;
        std::string error;
        if (k == 12000)
            REQUIRE(p->setSpec("exhaust.tailD", 0.05, error));
        if (k == 15000)
            REQUIRE(p->setSpec("exhaust.tailD", 0.065, error));
        if (k == 15060)
            REQUIRE(p->setSpec("exhaust.mufLen", 0.5, error));
        p->process(l.data(), r.data(), 16);
    }
    // (a move's target and step are left behind once its count says it has ended: zJN 0 for a pipe, rN 0 for an end;
    // under way they are in use)
    int read = 0;
    std::vector<std::string> left;
    const auto value = [&](const std::string& path, double& v) {
        std::string error;
        return p->instance().read(p->schema(), path, v, error);
    };
    for (int i = 0; i < 400; ++i)
    {
        const std::string d = "exh.b.net.d[" + std::to_string(i) + "].";
        double n = 0.0;
        if (!value(d + "zJN", n))
            continue;
        for (const char* f : {"zJTo", "zJInc"})
        {
            double v = 0.0;
            if (!value(d + f, v))
                continue;
            ++read;
            if (n == 0.0 && v != 0.0)
                left.push_back(d + f + " = " + std::to_string(v));
        }
    }
    for (int i = 0; i < 64; ++i)
    {
        const std::string e = "exh.b.net.ends[" + std::to_string(i) + "].";
        double n = 0.0;
        if (!value(e + "rN", n))
            continue;
        for (int j = 0; j < 7; ++j)
            for (const char* f : {"rTo", "rInc"})
            {
                double v = 0.0;
                if (!value(e + f + "[" + std::to_string(j) + "]", v))
                    continue;
                ++read;
                if (n == 0.0 && v != 0.0)
                    left.push_back(e + f + "[" + std::to_string(j) + "] = " + std::to_string(v));
            }
    }
    std::printf("a rebuild while the tail's bore glides: %d of the moves' fields read, %zu not 0\n", read, left.size());
    for (const std::string& s : left)
        std::printf("  %s\n", s.c_str());
    CHECK(read > 300);
    CHECK(left.empty());
}
