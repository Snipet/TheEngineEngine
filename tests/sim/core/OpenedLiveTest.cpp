// tests/sim/core/OpenedLiveTest.cpp: another engine opened over a running one comes in as one that idles (Engine::comesIn). It took
// over the last one's crank with nothing in its cylinders: opened over a V6 at 700 rpm, the small singles and two-strokes, which
// idle at 1200 rpm and over, stopped in most openings (IE-3's sight, 31 Dec; docs/handoffs/h2.md 23)
#include "Engine.h"
#include "tee/Warm.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <string>

using tee::test::core::Bench;

namespace
{
constexpr const char* kV6 = "archetypes/v6-35-na";      // (idles at 700 rpm)

void warmed(Bench& b)
{
    std::string error;
    for (const tee::HeldValue& h : tee::warmEngine())
        b.player().instance().write(b.player().schema(), h.path, h.value, error);
}

void open(Bench& b, const std::string& build)
{
    tee::EngineBuild next;
    std::string error, warnings;
    const auto file = std::filesystem::path(TEE_SOURCE_DIR) / "content" / "builds" / (build + ".json");
    REQUIRE(tee::loadBuild(b.player(), file, next, error, warnings));
    INFO(warnings);
    tee::applyBuild(b.player(), next);
}

constexpr double kBlockS = double(Bench::kBlock) / Bench::kRate;
}

TEST_CASE("a small engine opened over an idling V6 idles on", "[core][engine][opened]")
{
    for (const char* build : {"engines/bike-single", "engines/two-stroke-mx125", "engines/ref-00-single"})
        for (const double later : {0.0, 0.07})
        {
            INFO(build << ", opened " << later << " s on");
            Bench b(kV6);
            warmed(b);
            b.ctl().mode = 0;
            b.start(2.0 + later);
            open(b, build);
            double least = 1.0e9;
            b.play(3.0, [&] { least = std::min(least, b.field("ecu.rpmAvg")); });
            std::printf("%s opened over the idling V6: least %.0f rpm, then %.0f\n", build, least, b.field("ecu.rpmAvg"));
            CHECK(b.field("ecu.rpmAvg") > 900.0);
        }
}

// The big ones fell as they filled their cylinders, and the hand that caught them, or the last engine's idle valve, sent them to
// twice their idle (default 1533 rpm, the V16 1577) or let them all but stop (V12 418, big block 290) (HEAT)
TEST_CASE("a big engine opened over an idling V8 stands at its idle at once", "[core][engine][opened]")
{
    for (const char* build : {"default", "archetypes/v12-65", "archetypes/big-block-74-pushrod-v8", "archetypes/flat-plane-v8-45"})
    {
        INFO(build);
        Bench b("first");
        warmed(b);
        b.ctl().mode = 0;
        b.start(3.0);
        const double count = b.field("nMade");
        open(b, build);
        for (int i = 0; i < 1000 && b.field("nMade") == count; ++i)
            b.play(kBlockS);
        REQUIRE(b.field("nMade") > count);
        b.play(0.02);       // (its own idle under the Maps ECU, not its layout's: the flat-plane V8's stands 300 rpm over that)
        CHECK(std::fabs(b.field("crank.rpm") - b.field("ecu.idleRpm")) < 30.0);
        double least = 1.0e9, most = 0.0, t = 0.0, last = 0.0;
        b.play(3.0, [&] {
            const double off = b.field("ecu.rpmAvg") - b.field("ecu.idleRpm");
            least = std::min(least, off);
            most = std::max(most, off);
            t += kBlockS;
            if (std::fabs(off) > 100.0)
                last = t;
        });
        const double idle = b.field("ecu.idleRpm");
        std::printf("%s opened over the idling first: idle %.0f rpm, %.0f under to %.0f over it, within 100 after %.2f s\n", build, idle, -least, most, last);
        CHECK(-least < 0.35 * idle);
        CHECK(most < 0.7 * idle);
        CHECK(last < 2.0);
    }
}

TEST_CASE("an engine opened at speed, the pedal down or coasting, keeps the crank's speed", "[core][engine][opened]")
{
    for (const bool coasting : {false, true})
    {
        INFO((coasting ? "coasting" : "the pedal down"));
        Bench b("default");
        warmed(b);
        b.ctl().mode = 0;
        b.start(3.0);
        b.ctl().throttle = 0.15f;
        b.play(1.5);
        b.ctl().throttle = coasting ? 0.0f : 0.15f;
        b.play(0.1);
        double was = b.field("crank.rpm");
        const double count = b.field("nMade");
        REQUIRE(was > 3200.0);
        std::string error;
        REQUIRE(b.player().setSpec("engine.layout", 0.0, error));       // (a single: it idles at 1200)
        for (int i = 0; i < 1000 && b.field("nMade") == count; ++i)
        {
            was = b.field("crank.rpm");
            b.play(kBlockS);
        }
        REQUIRE(b.field("nMade") > count);
        std::printf("opened %s at %.0f rpm: %.0f\n", coasting ? "coasting" : "with the pedal down", was, b.field("crank.rpm"));
        CHECK(std::fabs(b.field("crank.rpm") - was) < 100.0);
        if (coasting)
            continue;
        // it turns there for two turns, no more
        b.play(0.3);
        const double then = b.field("crank.rpm");
        b.ctl().throttle = 1.0f;
        b.play(0.3);
        CHECK(b.field("crank.rpm") > then + 500.0);
    }
}

// Not where the car holds the crank, nor for the same engine made again
TEST_CASE("an engine opened live jumps to no speed that something holds, and an edited one is not another", "[core][engine][opened]")
{
    struct Made
    {
        double step = 0.0, ran = 0.0;       // the crank's step over the block it is made in, rpm; the time since its catch after it
    };
    // the default engine (a V8, 700 rpm at its idle) in a mode, a field written, and what the crank does as it is made again
    const auto made = [](bool rolling, const char* field, double value) {
        INFO(field << (rolling ? ", rolling in first gear" : ", on the bench"));
        Bench b("default");
        warmed(b);
        std::string error;
        b.ctl().mode = rolling ? 1 : 0;
        b.start(3.0);
        if (rolling)
        {
            b.ctl().clutch = 1.0f;
            b.play(0.3);
            b.ctl().lever = 1;
            b.play(0.5);
            b.ctl().throttle = 0.12f;
            for (float c = 1.0f; c > 0.0f; c -= 0.02f)
            {
                b.ctl().clutch = c;
                b.play(0.04);
            }
            b.ctl().clutch = 0.0f;
            b.ctl().throttle = 0.0f;
            b.play(4.0);
            REQUIRE(b.tel("car.gear") == 1.0);
            b.write("comingIn", 12.0);      // (a gear let in before an engine's two turns are over takes its crank)
            b.play(kBlockS);
            CHECK(b.field("comingIn") == 0.0);
        }
        REQUIRE(b.tel("engine.state") == 2.0);
        REQUIRE(b.field("crank.rpm") < 1000.0);
        REQUIRE(b.player().setSpec(field, value, error));
        Made m;
        const double count = b.field("nMade");
        double was = b.field("crank.rpm");
        for (int i = 0; i < 1000 && b.field("nMade") == count; ++i)
        {
            was = b.field("crank.rpm");
            b.play(kBlockS);
        }
        REQUIRE(b.field("nMade") > count);
        m.step = b.field("crank.rpm") - was;
        m.ran = b.field("ecu.ran");
        std::printf("the default engine, %s put to %g, %s: the crank steps %.0f rpm, %.2f s since its catch\n", field, value,
                    rolling ? "rolling in first gear" : "on the bench", m.step, m.ran);
        return m;
    };
    const Made free = made(false, "engine.layout", 0.0);        // (a single: it idles at 1200)
    CHECK(free.step > 300.0);
    CHECK(free.ran < 0.1);
    const Made inGear = made(true, "engine.layout", 0.0);
    CHECK(std::fabs(inGear.step) < 100.0);
    CHECK(inGear.ran < 0.1);
    const Made again = made(false, "boost.kind", 1.0);          // (the same engine given a turbo)
    CHECK(std::fabs(again.step) < 100.0);
    CHECK(again.ran > 2.0);
    // another engine by its cylinders alone, by its fuel, by its size and by its cycle
    CHECK(made(false, "engine.layout", 5.0).ran < 0.1);         // (an inline four of its displacement)
    CHECK(made(false, "fuel.kind", 1.0).ran < 0.1);
    for (const auto& [over, field] : {std::pair<const char*, const char*>{"engines/ref-00-single", ""}, {"", "engine.cycle"}})
    {
        INFO("over the 373 cc single: " << over << field);
        Bench b("engines/bike-single");
        warmed(b);
        b.ctl().mode = 0;
        b.start(3.0);
        const double count = b.field("nMade");
        std::string error;
        if (*over != 0)
            open(b, over);
        else
            REQUIRE(b.player().setSpec(field, 1.0, error));
        for (int i = 0; i < 1000 && b.field("nMade") == count; ++i)
            b.play(kBlockS);
        REQUIRE(b.field("nMade") > count);
        CHECK(b.field("ecu.ran") < 0.1);
    }
}
