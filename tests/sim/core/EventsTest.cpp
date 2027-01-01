// EventsTest.cpp: each event of a cylinder's cycle comes once a cycle while the angle it stands at moves: a cam's phaser
// follows its map at full pace even at a held speed, a two-stroke's power valve lifts. Before core/event.fm the crank
// and the angle could pass each other between two samples: a shipped V6 lost one charge in 85 at 3014 rpm, a turbo four
// was given one in 125 twice.
#include "sim/core/Engine.h"

#include <algorithm>
#include <cmath>
#include <functional>
#include <string>
#include <vector>

using tee::EnginePlayer;
using tee::test::core::Bench;

namespace
{
    constexpr double kEngineRate = 96000.0;
    constexpr double kRpm = 0.10471975512;

    struct Counted
    {
        double cycles = 0.0;
        int lost[3] = {0, 0, 0};    // the exhaust's opening, its closing, the intake's closing
        int twice[3] = {0, 0, 0};
        double moved = 0.0;         // the intake's phase, degrees in all
        double movedEx = 0.0;
    };

    // `seconds` on the dyno, a sample a call at the engine's own rate (each event's flag stands for one sample); set(s)
    // at each call, s from 0 to 1
    Counted count(const std::string& build, double rpm, float throttle, double seconds,
                  const std::function<void(EnginePlayer&, double)>& set)
    {
        Bench b(build);
        EnginePlayer& p = b.player();
        p.reset(kEngineRate);
        tee::EngineBuild file;
        std::string error;
        std::string warnings;
        REQUIRE(tee::loadBuild(p, std::string(TEE_SOURCE_DIR) + "/content/builds/" + build + ".json", file, error, warnings));
        tee::applyBuild(p, file);
        std::vector<float> l(9600);
        std::vector<float> r(9600);
        const auto run = [&](double s)
        {
            for (int i = 0; i < int(s * 10.0 + 0.5); ++i)
                p.process(l.data(), r.data(), 9600);
        };
        p.controls().ignition = EnginePlayer::kIgnitionStart;
        run(1.0);
        p.controls().ignition = EnginePlayer::kIgnitionOn;
        run(0.5);
        b.warm();
        p.controls().mode = 2;
        p.controls().dynoSpeed = float(rpm * kRpm);
        p.controls().throttle = throttle;
        run(2.0);

        const auto handle = [&](const std::string& path)
        {
            tee::Schema::Handle h;
            const bool ok = p.schema().find(path, h, error);
            INFO(error);
            REQUIRE(ok);
            return h;
        };
        const char* names[3] = {"evoNow", "evcNow", "ivcNow"};
        const int n = int(b.field("lay.n"));
        const double cycle = b.field("lay.cyc");
        std::vector<tee::Schema::Handle> flags;
        for (int c = 0; c < n; ++c)
            for (const char* name : names)
                flags.push_back(handle("cyl[" + std::to_string(c) + "]." + name));
        const auto theta = handle("crank.theta");
        const auto in = handle("vt.lab.phIn.phase");
        const auto ex = handle("vt.lab.phEx.phase");
        std::vector<double> last(flags.size(), -1.0);
        Counted out;
        const auto& at = p.instance();
        double turned = 0.0;
        double th = at.read(theta);
        double phIn = at.read(in);
        double phEx = at.read(ex);
        const long calls = long(seconds * kEngineRate);
        for (long i = 0; i < calls; ++i)
        {
            set(p, double(i) / double(calls));
            p.process(l.data(), r.data(), 1);
            const double now = at.read(theta);
            turned += now < th ? now - th + 2160.0 : now - th;
            th = now;
            out.moved += std::fabs(at.read(in) - phIn);
            out.movedEx += std::fabs(at.read(ex) - phEx);
            phIn = at.read(in);
            phEx = at.read(ex);
            for (std::size_t k = 0; k < flags.size(); ++k)
            {
                if (at.read(flags[k]) == 0.0)
                    continue;
                if (last[k] >= 0.0)
                {
                    const double gap = (turned - last[k]) / cycle;
                    if (gap < 0.5)
                        out.twice[k % 3] += 1;
                    else
                        out.lost[k % 3] += int(gap + 0.5) - 1;
                }
                last[k] = turned;
            }
        }
        out.cycles = turned / cycle * n;
        return out;
    }

    // Both phases half a degree to and fro at a phaser's pace, 200 degrees a second, as the maps moved them when they were
    // read at the crank's speed of the moment (now they leave them at rest)
    std::function<void(EnginePlayer&, double)> dither()
    {
        return [k = 0](EnginePlayer& p, double) mutable
        {
            const int i = k++ % 480;
            const double at = 0.5 * (i < 240 ? i : 480 - i) / 240.0;
            std::string error;
            p.instance().write(p.schema(), "vt.lab.phIn.phase", 30.0 + at, error);
            p.instance().write(p.schema(), "vt.lab.phEx.phase", 10.0 + at, error);
        };
    }

    void once(const char* what, const Counted& c)
    {
        INFO(what << ": " << c.cycles << " cycles, the intake's phase moved " << c.moved << " degrees, the exhaust's " << c.movedEx
                  << "; lost " << c.lost[0] << " " << c.lost[1] << " " << c.lost[2] << ", twice " << c.twice[0] << " "
                  << c.twice[1] << " " << c.twice[2] << " (exhaust opens, closes, intake closes)");
        for (int k = 0; k < 3; ++k)
        {
            CHECK(c.lost[k] == 0);
            CHECK(c.twice[k] == 0);
        }
        CHECK(c.cycles > 100.0);
        CHECK(c.moved + c.movedEx > 50.0);      // (phases that stand still would tell nothing)
    }
}

TEST_CASE("each valve event comes once a cycle at a held speed, its phase going to and fro", "[core][engine][events]")
{
    once("the V6 pickup at 3014 rpm", count("archetypes/v6-35-twin-turbo-pickup", 3014.0, 1.0f, 3.0, dither()));
    once("the turbo four at 3356 rpm", count("archetypes/turbo-four-20-gdi", 3356.0, 1.0f, 3.0, dither()));
}

TEST_CASE("a cam's phase rests at a held speed, from its map and from the valvetrain's own schedule", "[core][engine][events]")
{
    // (read at the crank's speed and the manifold's pressure of the moment, the maps had it follow every firing, half a
    // degree to two, at the phaser's full pace)
    struct Point
    {
        const char* build;
        double rpm;
        float pedal;
        double most;    // degrees the phase may travel in 2 s
    };
    // (a map steep in speed; maps steep in load, which a part pedal stands on; no map, the valvetrain's schedule: these
    // rest, 4 to 20 degrees, from 110 to 345. The last two do not: their manifold swings some 4 and 8 % with each firing,
    // more than 35 ms flattens. Twelve holds each, the speed 6 rpm either way: 306 to 332 on the four, from 374, and 111
    // to 113 on the V6, from 360: held to no worse)
    for (const Point& at : {Point{"archetypes/v6-35-twin-turbo-pickup", 3014.0, 1.0f, 40.0}, Point{"archetypes/straight-six-32-high-rev", 2000.0, 0.15f, 40.0},
                            Point{"archetypes/v12-65", 2086.0, 0.3f, 40.0}, Point{"cams/dohc-vvt", 2275.0, 1.0f, 40.0}, Point{"cams/dohc-vvt", 2275.0, 0.2f, 40.0},
                            Point{"archetypes/turbo-four-20-gdi", 2900.0, 0.15f, 350.0}, Point{"archetypes/v6-35-twin-turbo-pickup", 3014.0, 0.2f, 130.0}})
    {
        Bench b(at.build);
        b.start(0.3);
        b.warm();
        b.ctl().mode = 2;
        b.ctl().dynoSpeed = float(at.rpm * kRpm);
        b.ctl().throttle = at.pedal;
        b.play(6.0);
        double moved = 0.0;
        double was = b.field("vt.lab.phIn.phase");
        REQUIRE(was > 1.0);
        std::vector<float> l(32);
        std::vector<float> r(32);
        for (int i = 0; i < 3000; ++i)
        {
            b.player().process(l.data(), r.data(), 32);
            const double now = b.field("vt.lab.phIn.phase");
            moved += std::fabs(now - was);
            was = now;
        }
        INFO(at.build << " at " << at.rpm << " rpm, pedal " << at.pedal << ": the phase at " << was << " degrees, moved " << moved << " in 2 s");
        CHECK(moved < at.most);
    }
}

TEST_CASE("each valve event comes once a cycle at part pedal, both cams' phases moving", "[core][engine][events]")
{
    // (at full pedal the exhaust's phaser stands still. N3's cell: 27 intake closings and 21 exhaust openings lost, 17
    // exhaust closings twice, in 10 s)
    const Counted c = count("archetypes/v12-65", 2086.0, 0.3f, 4.0, dither());
    once("the V12 at 2086 rpm, a third of the pedal", c);
    CHECK(c.movedEx > 50.0);
}

TEST_CASE("each valve event comes once a cycle through a pull and as the throttle opens and shuts", "[core][engine][events]")
{
    once("the flat-plane V8, 1500 to 7500 rpm", count("archetypes/flat-plane-v8-45", 1500.0, 1.0f, 3.0,
         [](EnginePlayer& p, double s) { p.controls().dynoSpeed = float((1500.0 + 6000.0 * s) * kRpm); }));
    const Counted tip = count("archetypes/straight-six-twin-turbo-30", 2500.0, 0.15f, 4.0,
         [](EnginePlayer& p, double s) { p.controls().throttle = int(s * 8.0) % 2 == 1 ? 1.0f : 0.15f; });
    once("the straight six at 2500 rpm, tipped in and out", tip);
    CHECK(tip.movedEx > 50.0);
}

TEST_CASE("each valve event comes once a cycle though its angle steps by degrees at a time, either way", "[core][engine][events]")
{
    // (both phases written, 6 degrees back and forth every 7 samples, many times a crank's step: the angle passes the
    // crank and is passed again within one closing)
    int k = 0;
    once("the straight six at 3000 rpm, its phases thrown about", count("archetypes/straight-six-twin-turbo-30", 3000.0, 1.0f, 2.0,
         [&k](EnginePlayer& p, double)
         {
             std::string error;
             const double at = (k++ / 7) % 2 == 0 ? 10.0 : 16.0;
             p.instance().write(p.schema(), "vt.lab.phIn.phase", at, error);
             p.instance().write(p.schema(), "vt.lab.phEx.phase", at, error);
         }));
}

TEST_CASE("a two-stroke's exhaust port closes once a turn while its power valve moves", "[core][engine][events]")
{
    Bench b("engines/two-stroke-mx125");
    EnginePlayer& p = b.player();
    b.start(0.3);
    b.ctl().mode = 2;
    b.ctl().throttle = 1.0f;
    const double lo = b.field("spec.engine.tsValveFrom");
    const double hi = b.field("spec.engine.tsValveTo");
    b.ctl().dynoSpeed = float(0.95 * lo);
    b.play(1.0);
    // (a charge trapped is a new number each time: a turn's two samples of the host's rate see each)
    double turned = 0.0;
    double th = b.field("crank.theta");
    double was = b.field("two.cy[0].trapped");
    double last = -1.0;
    int lost = 0;
    int twice = 0;
    // the port's opening: the gas out of the last event is forgotten
    double out = b.field("two.cy[0].exOut");
    double lastOpen = -1.0;
    int lostOpen = 0;
    int twiceOpen = 0;
    double least = 1.0;
    double most = 0.0;
    float l = 0.0f;
    float r = 0.0f;
    const int calls = int(6.0 * Bench::kRate);
    for (int i = 0; i < calls; ++i)
    {
        const double s = double(i) / calls;
        b.ctl().dynoSpeed = float(0.95 * lo + (1.05 * hi - 0.95 * lo) * (s < 0.5 ? 2.0 * s : 2.0 - 2.0 * s));
        p.process(&l, &r, 1);
        const double now = b.field("crank.theta");
        turned += now < th ? now - th + 2160.0 : now - th;
        th = now;
        least = std::min(least, b.field("two.valve"));
        most = std::max(most, b.field("two.valve"));
        const double gone = b.field("two.cy[0].exOut");
        if (gone < 0.5 * out)
        {
            if (lastOpen >= 0.0)
            {
                const double gap = (turned - lastOpen) / 360.0;
                if (gap < 0.5)
                    twiceOpen += 1;
                else
                    lostOpen += int(gap + 0.5) - 1;
            }
            lastOpen = turned;
        }
        out = gone;
        const double x = b.field("two.cy[0].trapped");
        if (x == was)
            continue;
        was = x;
        if (last >= 0.0)
        {
            const double gap = (turned - last) / 360.0;
            if (gap < 0.5)
                twice += 1;
            else
                lost += int(gap + 0.5) - 1;
        }
        last = turned;
    }
    INFO(turned / 360.0 << " turns, the valve from " << least << " to " << most << ": lost " << lost << ", twice " << twice << "; its opening lost "
                          << lostOpen << ", twice " << twiceOpen);
    CHECK(most - least > 0.5);
    CHECK(lost == 0);
    CHECK(twice == 0);
    CHECK(lostOpen == 0);
    CHECK(twiceOpen == 0);
}
