// tests/sim/NullTest.cpp: the null test (docs/plan/p0-split.md): for each of the reference's presets (as builds) and
// each scenario that drives it by pedals, the simulator's output and the reference's, rendered in this process from the
// same inputs (Twin.h), differ by nothing, or by less than -100 dB under the signal. The reference is sim/ref with its
// stated departures (tests/support/Ref.h lists them, each a file in tests/sim/ saying what it is and why); a row that
// no departure reaches is the same either way.
#include "Twin.h"

#include <catch2/catch_test_macros.hpp>

#include <cstdio>

namespace
{
    using namespace tee;

    struct Players
    {
        std::unique_ptr<EnginePlayer> engine;
        std::unique_ptr<RefPlayer> ref;
    };

    Players& players(double rate)
    {
        // never destroyed: the players own compiled programs, which must outlive no JIT at exit (macOS)
        static auto& made = *new std::map<double, Players>();
        Players& p = made[rate];
        if (!p.engine)
        {
            p.engine = test::enginePlayer(rate);
            p.ref = test::refPlayerMended(rate);   // (sim/ref with its stated departures: tests/support/Ref.h)
        }
        return p;
    }

    // Plays one pair, prints its depth, and checks it (with `over`: these Spec values over the build's)
    void nullOf(const std::string& build, const std::string& scenario, double rate, int block, double seconds = 0.0,
                const std::map<std::string, double>& over = {})
    {
        Players& p = players(rate);
        EngineBuild b = test::engineBuild(*p.engine, build);
        for (const auto& [path, value] : over)
            b.values[path] = {value};
        const test::Null r = test::twin(*p.engine, *p.ref, b, test::engineScenario(scenario), block, seconds);
        std::printf("null %-13s %-10s %6.0f Hz /%4d: depth L %s R %s dB, worst difference %.3g, peak %.3f, %d start(s)\n",
                    build.c_str(), scenario.c_str(), rate, block,
                    std::isinf(r.depthLeft) ? "inf" : std::to_string(r.depthLeft).c_str(),
                    std::isinf(r.depthRight) ? "inf" : std::to_string(r.depthRight).c_str(), r.worst, r.peak, r.twin.keyDowns);
        INFO(build << " / " << scenario << " at " << rate << " Hz in blocks of " << block << ": depth " << r.depthLeft
                   << " and " << r.depthRight << " dB, worst " << r.worst);
        CHECK(r.peak > 0.05);          // it made a sound, so the comparison means something
        CHECK(r.twin.keyDowns >= 1);
        CHECK(r.depthLeft >= 100.0);
        CHECK(r.depthRight >= 100.0);
    }
} // namespace

TEST_CASE("null: every preset: free revs in neutral", "[sim][null]")
{
    for (const char* build : {"default", "v8", "v10", "large-diesel"})
        nullOf(build, "free-revs", 48000.0, 512);
}

TEST_CASE("null: every preset: a car through the gears on the paddles", "[sim][null]")
{
    for (const char* build : {"default", "v8", "v10", "large-diesel"})
        nullOf(build, "drive-car", 48000.0, 512);
}

TEST_CASE("null: every preset: a truck pulling away", "[sim][null]")
{
    for (const char* build : {"default", "v8", "v10", "large-diesel"})
        nullOf(build, "truck", 48000.0, 512);
}

TEST_CASE("null: a car switched off in gear and started again, on the paddles and by the shifter", "[sim][null]")
{
    for (const char* build : {"default", "v8"})
        for (const char* scenario : {"restart-paddles", "restart-lever"})
            nullOf(build, scenario, 48000.0, 512);
}

TEST_CASE("null: a car backed up on the paddles", "[sim][null]")
{
    for (const char* build : {"default", "v8"})
        nullOf(build, "reverse-paddles", 48000.0, 512);
}

// The record of tests/sim/ref-reverse-paddles.patch: the original falls out of reverse at 5 km/h, the simulator backs up
TEST_CASE("the record: the original falls out of reverse on the paddles past 5 km/h", "[sim][null][record]")
{
    static auto& original = *new std::unique_ptr<RefPlayer>(test::refPlayer(48000.0));
    Players& p = players(48000.0);
    EngineScenario s = test::engineScenario("reverse-paddles");
    s.seconds = 8.0;    // (the throttle still on)
    EngineBuild b = test::engineBuild(*p.engine, "v8");
    test::twin(*p.engine, *original, b, s, 512, 0.0);
    std::string e;
    double gear = 0.0, kmh = 0.0;
    REQUIRE(original->shared().read(original->sharedSchema(), "showGear", gear, e));
    REQUIRE(original->shared().read(original->sharedSchema(), "showKmh", kmh, e));
    const int at = p.engine->telemetryIndex("car.gear"), speed = p.engine->telemetryIndex("car.speed");
    REQUIRE(at >= 0);
    REQUIRE(speed >= 0);
    const double ours = p.engine->telemetry(std::size_t(at)), oursKmh = p.engine->telemetry(std::size_t(speed)) * 3.6;
    std::printf("record: reverse-paddles, 4.5 s of throttle: the original in gear %.0f at %.1f km/h, the simulator in %.0f at %.1f\n",
                gear, kmh, ours, oursKmh);
    CHECK(gear == 0.0);
    CHECK(kmh < 8.0);
    CHECK(ours == -1.0);
    CHECK(oursKmh > 10.0);
}

// The record of tests/sim/ref-starter-paddles.patch: where the simulator departs from the original, and that it does
// nowhere else. Switched off in gear on the paddles, the original stays dead at the key and the simulator starts; by the
// shifter both keep the switch, and start with the pedal down
TEST_CASE("the record: the original's starter stays off in gear on the paddles, where there is no pedal to press", "[sim][null][record]")
{
    static auto& original = *new std::unique_ptr<RefPlayer>(test::refPlayer(48000.0));
    Players& p = players(48000.0);
    for (const char* scenario : {"restart-paddles", "restart-lever"})
    {
        EngineBuild b = test::engineBuild(*p.engine, "v8");
        test::twin(*p.engine, *original, b, test::engineScenario(scenario), 512, 0.0);
        std::string e;
        double rpm = 0.0;
        REQUIRE(original->shared().read(original->sharedSchema(), "rpm", rpm, e));
        const int at = p.engine->telemetryIndex("engine.speed");
        REQUIRE(at >= 0);
        const double ours = p.engine->telemetry(std::size_t(at)) * 9.5492966;
        std::printf("record: %s: at the end the original at %.0f rpm, the simulator at %.0f\n", scenario, rpm, ours);
        INFO(scenario);
        if (std::string(scenario) == "restart-paddles")
        {
            CHECK(rpm < 1.0);
            CHECK(ours > 400.0);
        }
        else
        {
            CHECK(rpm > 400.0);     // (both, once the pedal is down; to the bit by the null's row above: this original
            CHECK(ours > 400.0);    // has not the other stated departures)
        }
    }
}

TEST_CASE("null: every preset: on the bench by the throttle", "[sim][null]")
{
    for (const char* build : {"default", "v8", "v10", "large-diesel"})
        nullOf(build, "bench", 48000.0, 512);
}

TEST_CASE("null: every preset: the five views", "[sim][null]")
{
    for (const char* build : {"default", "v8", "v10", "large-diesel"})
        nullOf(build, "views", 48000.0, 512);
}

TEST_CASE("null: every preset: a start in its own air", "[sim][null]")
{
    for (const char* build : {"default", "v8", "v10", "large-diesel"})
        nullOf(build, "cold-start", 48000.0, 512);
}

TEST_CASE("null: every preset: forced induction", "[sim][null]")
{
    for (const char* build : {"default", "v8", "v10", "large-diesel"})
    {
        nullOf(build, "supercharged", 48000.0, 512);
        nullOf(build, "quad-turbo", 48000.0, 512);
    }
}

TEST_CASE("null: every layout, a wild cam, free revs", "[sim][null][layouts]")
{
    for (int layout = 0; layout <= 16; ++layout)
    {
        std::printf("layout %d: ", layout);
        nullOf("default", "free-revs", 48000.0, 512, 8.0,
               {{"engine.layout", layout}, {"valve.cam", 0.9}, {"engine.displacement", 0.002 + 0.0005 * layout}});
    }
}

TEST_CASE("null: other rates and blocks", "[sim][null]")
{
    nullOf("v8", "free-revs", 44100.0, 333, 8.0);
    nullOf("default", "drive-car", 96000.0, 64, 8.0);
}

TEST_CASE("null: quick, a pair of each kind", "[sim][null][quick]")
{
    nullOf("default", "free-revs", 48000.0, 512, 8.0);
    nullOf("large-diesel", "truck", 48000.0, 512, 8.0);
    nullOf("v10", "drive-car", 48000.0, 512, 8.0);
    nullOf("v8", "bench", 48000.0, 512, 8.0);
    nullOf("default", "views", 48000.0, 512);
    nullOf("v8", "cold-start", 48000.0, 512);
    nullOf("default", "supercharged", 48000.0, 512);
    nullOf("v10", "quad-turbo", 48000.0, 512);
}
