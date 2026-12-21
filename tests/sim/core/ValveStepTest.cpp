// tests/sim/core/ValveStepTest.cpp: X-089, a valve whose cylinder fills faster than a sample (card N1, 21 Dec;
// docs/handoffs/x089-air-box-loop.md, "N1's correction, in my own words"). A small cylinder with a big valve open, against a runner: its fill time
// V / (Cd A c) is shorter than the sample, and stepped explicitly the valve's flow carried the cylinder past the pipe's
// pressure in one sample, the other way in the next, growing, until the engine diverged. Bounded at the flow that brings
// the cylinder to the pipe's pressure within the step (Cylinder::heldFlow), the cylinder settles onto the pipe's pressure
// without crossing it. The geometry is set here directly, so neither the bore cap nor anything in a build can hide it:
// it fails without the bound with or without the cap. A big cylinder with the same valve (its fill time over a sample)
// is unchanged by the bound to the bit.
#include "Engine.h"
#include "sim/ecu/FmHarness.h"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

using tee::test::h::Fm;

namespace
{
const float kDt = 1.0f / 48000.0f;
}

TEST_CASE("valve step: a cylinder that fills faster than a sample settles onto its runner's pressure, never across it",
          "[core][valve][x089]")
{
    Fm fm = Fm::load("core/valvestep.fm", "ValveStep");
    // a 30 cc cylinder at CR 10 held at the top (3.3 cc), 30 kPa, its intake open on 2e-3 m^2 (an 80 mm valve at 20 mm
    // lift), an 80 mm runner (z 8.2e4) at the outside's pressure: fill time 3.3e-6 / (2e-3 x 347) = 4.8 us, a sample 20.8
    const float vc = 30.0e-6f / 9.0f;
    REQUIRE(vc / (2.0e-3f * 347.0f) < kDt);
    for (int conserve = 0; conserve <= 1; ++conserve)
    {
        fm.call<void>("ValveStep::run", 30.0e-6f, 10.0f, 0.0f, 30000.0f, 2.0e-3f, 0.0f, 8.2e4f, conserve, 200, kDt);
        INFO("conserve " << conserve << ": flips " << fm.get("flips") << ", grew " << fm.get("grew") << ", first "
                         << fm.get("dpFirst") << " Pa, largest after " << fm.get("dpMost") << " Pa, end "
                         << fm.get("pEnd") << " Pa against " << fm.get("pPipe"));
        CHECK(fm.get("flips") == 0.0);
        CHECK(fm.get("grew") == 0.0);
        CHECK(std::isfinite(fm.get("pEnd")));
        CHECK(std::fabs(fm.get("pEnd") - fm.get("pPipe")) < 0.01 * fm.get("pPipe"));
    }
}

TEST_CASE("valve step: a cylinder that fills slower than a sample is unchanged by the bound", "[core][valve][x089]")
{
    Fm fm = Fm::load("core/valvestep.fm", "ValveStep");
    // a 500 cc cylinder at the same valve, half down its stroke: its fill time far over a sample; the bound never binds
    fm.call<void>("ValveStep::run", 500.0e-6f, 10.0f, 90.0f, 30000.0f, 2.0e-3f, 0.0f, 8.2e4f, 1, 200, kDt);
    INFO("flips " << fm.get("flips") << ", grew " << fm.get("grew") << ", held " << fm.get("c.nHeldI"));
    CHECK(fm.get("c.nHeldI") == 0.0);
    CHECK(fm.get("flips") == 0.0);
}

// The exhaust's hold (item 17's pair, the lead's ruling of 21 Dec 20:05; docs/handoffs/n1-exhaust-bound.md): the same
// cylinder at the overlap's clearance with its exhaust open on 1e-3 m^2, 150 kPa at 900 K, against a header whose arriving
// wave is -20 kPa (the face at 61 kPa, above the faceP tail's knee): fill time 3.3e-6 / (1e-3 x 600) = 5.6 us, under a
// sample. Converged, the valve's root carried it past the pipe within a sample; held, it settles onto the pipe's pressure
// without crossing. The three passes are not asked (valveSolve 0 unchanged to the bit)
TEST_CASE("valve step: the converged exhaust settles a small cylinder onto its pipe's pressure, never across it",
          "[core][valve][x089]")
{
    Fm fm = Fm::load("core/valvestep.fm", "ValveStep");
    const float vc = 30.0e-6f / 9.0f;
    REQUIRE(vc / (1.0e-3f * 600.0f) < kDt);
    fm.call<void>("ValveStep::runE", 30.0e-6f, 10.0f, 0.0f, 150000.0f, 900.0f, 1.0e-3f, -20000.0f, 8.2e4f, 800.0f, 1, 200,
                  kDt);
    INFO("converged: flips " << fm.get("flips") << ", grew " << fm.get("grew") << ", first " << fm.get("dpFirst")
                             << " Pa, largest after " << fm.get("dpMost") << " Pa, end " << fm.get("pEnd")
                             << " Pa against " << fm.get("pPipe") << ", held " << fm.get("c.nHeldE"));
    CHECK(fm.get("c.nHeldE") > 0.0);
    CHECK(fm.get("flips") == 0.0);
    CHECK(fm.get("grew") == 0.0);
    CHECK(std::isfinite(fm.get("pEnd")));
    CHECK(std::fabs(fm.get("pEnd") - fm.get("pPipe")) < 0.01 * fm.get("pPipe"));
}

TEST_CASE("valve step: the three passes are never held at the exhaust", "[core][valve][x089]")
{
    Fm fm = Fm::load("core/valvestep.fm", "ValveStep");
    fm.call<void>("ValveStep::runE", 30.0e-6f, 10.0f, 0.0f, 150000.0f, 900.0f, 1.0e-3f, -20000.0f, 8.2e4f, 800.0f, 0, 200,
                  kDt);
    INFO("passes: flips " << fm.get("flips") << ", first " << fm.get("dpFirst") << " Pa, end " << fm.get("pEnd")
                          << " Pa against " << fm.get("pPipe"));
    CHECK(fm.get("c.nHeldE") == 0.0);
}

// The shipped engines never meet the bound (the lead's ruling of 17:26: its counter, asserted zero). Of the 306, the six
// whose valves moved the most of their cylinder's own mass in one sample (card N1's scan, 21 Dec: the intake's largest
// 0.063; the exhaust's 0.172, the rotaries' ports): started, 0.7 s at full throttle, the lift
TEST_CASE("valve step: the shipped builds nearest the line never meet the bound", "[core][engine][x089]")
{
    for (const char* name : {"engines/bike-v4-screamer", "archetypes/flat-plane-v8-45", "archetypes/v12-65", "engines/rotary-4",
                             "engines/rotary-3", "engines/ref-16-rotary-2"})
    {
        tee::test::core::Bench b(name);
        b.start(0.3);
        b.ctl().throttle = 1.0f;
        b.play(0.7);
        b.ctl().throttle = 0.0f;
        b.play(0.5);
        double held = 0.0;
        for (int c = 0; c < int(b.field("lay.n")) && c < 16; ++c)
            held += b.field("cyl[" + std::to_string(c) + "].nHeldI");
        INFO(name);
        CHECK(held == 0.0);
    }
}

// The one content build that meets the bound: X-026's reduction (combo/findings/x026-seed298-leak-back: a 50 cc engine at
// CR 25, its clearance some 1.4 cc a cylinder). On the drive above the intake is held some hundreds of samples (365 on
// 21 Dec); held, it runs as before and finishes clean. Pinned loosely, so that a change that makes it stop binding, or
// bind on a scale that breaks it, is seen, and the case above, so that one that makes a shipped engine bind fails
TEST_CASE("valve step: X-026's reduction is the one content build the bound holds, and it runs clean", "[core][engine][x089]")
{
    tee::test::core::Bench b("combo/findings/x026-seed298-leak-back");
    b.start(0.3);
    b.ctl().throttle = 1.0f;
    b.play(0.7);
    b.ctl().throttle = 0.0f;
    b.play(0.5);
    double held = 0.0;
    for (int c = 0; c < int(b.field("lay.n")) && c < 16; ++c)
        held += b.field("cyl[" + std::to_string(c) + "].nHeldI");
    INFO("held " << held);
    CHECK(held > 0.0);
    CHECK(held < 5000.0);
    CHECK(std::isfinite(b.tel("engine.speed")));
    CHECK(b.field("faults") == 0.0);   // (Engine::recover's count: never put at rest afresh)
}

// (hidden, run-only: every build's counts, the evidence behind the case above)
TEST_CASE("valve step: every build's bound counts", "[.n1held]")
{
    std::vector<std::string> names;
    const auto root = std::filesystem::path(TEE_SOURCE_DIR) / "content" / "builds";
    for (const auto& e : std::filesystem::recursive_directory_iterator(root))
    {
        if (!e.is_regular_file() || e.path().extension() != ".json")
            continue;
        std::ifstream in(e.path());
        std::stringstream ss;
        ss << in.rdbuf();
        if (ss.str().find("\"format\": \"tee-build\"") == std::string::npos)
            continue;
        names.push_back(std::filesystem::relative(e.path(), root).replace_extension("").generic_string());
    }
    std::sort(names.begin(), names.end());
    int total = 0;
    for (const std::string& name : names)
    {
        tee::test::core::Bench b(name);
        b.start(0.3);
        b.ctl().throttle = 1.0f;
        b.play(0.7);
        b.ctl().throttle = 0.0f;
        b.play(0.5);
        double i = 0.0;
        double e = 0.0;
        for (int c = 0; c < int(b.field("lay.n")) && c < 16; ++c)
        {
            i += b.field("cyl[" + std::to_string(c) + "].nHeldI");
            e += b.field("cyl[" + std::to_string(c) + "].nHeldE");
        }
        if (i > 0.0 || e > 0.0)
            std::printf("HELD %s intake %g exhaust %g\n", name.c_str(), i, e);
        total += 1;
    }
    std::printf("HELD builds read %d\n", total);
}
