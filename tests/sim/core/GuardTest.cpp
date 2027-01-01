// GuardTest.cpp: a value that is not a number, or is absurd, planted for one sample in a store that carries the engine's
// state while it idles. Engine::guard reads a few such stores once a call: the fault is told once, the output silent from
// there, and the key starts the engine again. Before this most of them changed the sound for good with nobody told, and
// some faulted again on every call after.
#include "sim/core/Engine.h"
#include "tee/Schema.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <limits>
#include <string>
#include <vector>

using tee::test::core::Bench;

namespace
{
    struct Plant
    {
        const char* path;
        double value;
    };

    // mode: as Controls has it (0 the bench, 1 the car)
    void each(const char* build, const std::vector<Plant>& plants, int mode = 0)
    {
        Bench b(build);
        b.ctl().mode = mode;
        b.start(0.3);
        double loudest = 0.0;
        const auto hear = [&]
        {
            for (std::size_t i = 0; i < b.left().size(); ++i)
                loudest = std::max({loudest, double(std::fabs(b.left()[i])), double(std::fabs(b.right()[i]))});
        };
        const auto peak = [&](double seconds)
        {
            loudest = 0.0;
            b.play(seconds, hear);
            return loudest;
        };
        double idle = peak(0.3);
        for (const Plant& p : plants)
        {
            INFO(build << ": " << p.path << " = " << p.value << ", idling at " << idle);
            const double before = b.field("faults");
            b.write(p.path, p.value);
            const double after = peak(0.15);
            CHECK(after < 1.5 * idle);                     // nothing louder than the engine was,
            CHECK(peak(0.4) < 0.1 * idle);                 // then nothing,
            CHECK(b.field("faults") - before == 1.0);      // told once,
            b.start(0.3);
            const double again = peak(0.3);
            CHECK(again > 0.3 * idle);                     // and it starts, as loud as it was, and stays well
            CHECK(again < 3.0 * idle);
            CHECK(b.field("faults") - before == 1.0);
            idle = again;
        }
    }
}

TEST_CASE("the guard: a value that is not a number, or absurd, in what carries the engine is told once and gone", "[core][engine][guard]")
{
    const double nan = std::nan("");
    each("first", {{"cyl[0].p", nan}, {"cyl[1].t", 1e18}, {"cyl[0].p", 1e18}, {"heat.tSurf", nan}, {"vt.lab.dpOverlap", nan},
                   {"boost.turbo", nan}, {"boost.mach.telIcOut", nan}, {"exh.prim[0].mInF", 1e18}, {"exh.mdotSlow", nan},
                   {"ecu.one.speed.avg", nan}, {"ecu.one.loadAvg", nan}, {"listen.hall.lpS[3]", 1e18}, {"exh.shellHp[0].s", nan},
                   {"boost.mach.mIc", nan}, {"heat.heatT", nan}, {"listen.sc.sz[0]", nan},
                   {"boost.mach.shaft[0].omega", nan}, {"exh.b.net.d[0].mInF", nan}, {"wall.tr[0]", nan}, {"boost.mach.seqXfer", nan}, {"ex.vres[0].z1", nan},
                   {"cyl[0].rvMass", nan}, {"cyl[0].m", nan}});
}

TEST_CASE("the guard: the default V8's fault is not told again on every call", "[core][engine][guard]")
{
    const double nan = std::nan("");
    each("default", {{"cyl[0].p", nan}, {"cyl[0].t", nan}, {"intk.run[0].qAbs", nan}, {"exh.shellHp[0].s", nan},
                     {"exh.smPipe", nan}, {"cyl[0].idur", nan}});
}

TEST_CASE("the guard: a crank's step that is not a number is told, not taken for a standing crank", "[core][engine][guard]")
{
    // (the crank's inertia: it reaches the crank's step and nothing else, as a torque that is not a number does)
    Bench b("default");
    b.start(0.3);
    REQUIRE(b.field("crank.omega") > 30.0);
    b.write("mech.jBase", std::nan(""));
    b.play(0.1);
    CHECK(b.field("faults") == 1.0);
    CHECK(b.field("ecu.state") == 0.0);
    b.start(0.3);
    CHECK(b.field("crank.omega") > 30.0);
    CHECK(b.field("faults") == 1.0);
}

TEST_CASE("the guard: after a fault the stopped engine's breath is not heard", "[core][engine][guard]")
{
    // (cold air put in hot cylinders: up to twice the idle in Places, 0.6 of full scale in the Reference listener)
    for (const char* build : {"first", "default"})
    {
        Bench b(build);
        b.start(0.3);
        b.write("crank.omega", std::nan(""));
        double loudest = 0.0;
        b.play(0.09, [&]
        {
            for (std::size_t i = 0; i < b.left().size(); ++i)
                loudest = std::max({loudest, double(std::fabs(b.left()[i])), double(std::fabs(b.right()[i]))});
        });
        INFO(build);
        CHECK(b.field("faults") == 1.0);
        CHECK(loudest == 0.0);
    }
}

TEST_CASE("the guard: a car's own stores and a two-stroke's are put back too", "[core][engine][guard]")
{
    const double nan = std::nan("");
    each("archetypes/v6-35-twin-turbo-pickup", {{"car.m1.snd.rdHp.z", nan}, {"car.m1.wt", nan}, {"boost.mach.bpOpen[0]", nan}}, 1);
    each("engines/two-stroke-mx125", {{"two.cy[0].pc", nan}, {"two.cy[0].reed", nan}, {"two.valve", nan}, {"two.ch[0].rate", nan}});
}

TEST_CASE("the guard: a custom crank's step that is not a number is told, not taken for a standing crank", "[core][engine][guard]")
{
    // (the inertia it was last given: the crank's energy is not a number at the next step, and nothing else is)
    Bench b("first");
    b.start(0.3);
    REQUIRE(b.field("crank.omega") > 30.0);
    b.write("mm.jNow", std::nan(""));
    b.play(0.05);
    CHECK(b.field("faults") == 1.0);
    CHECK(b.field("ecu.state") == 0.0);
}

TEST_CASE("the guard: after a fault the engine is the Spec's, and as warm as it was", "[core][engine][guard]")
{
    Bench b("first");
    b.start(0.3);
    b.warm();
    b.play(0.05);
    const double open = b.field("cyl[0].idur");      // (the build's cam: the simulator's own, before a Spec, is 250.6)
    REQUIRE(open > 280.0);
    const double cool = b.field("heat.tCool");
    REQUIRE(cool > 360.0);
    b.write("crank.omega", std::nan(""));
    b.play(0.05);
    REQUIRE(b.field("faults") == 1.0);
    CHECK(std::fabs(b.field("heat.tCool") - cool) < 1.0);
    CHECK(std::fabs(b.field("cyl[0].idur") - open) < 1.0);
}

TEST_CASE("the guard: one bad sample of a source is left out, not told as a fault", "[core][engine][guard]")
{
    Bench b("first");
    b.start(0.3);
    b.write("listen.extraIn[0]", std::nan(""));
    b.play(0.1);
    CHECK(b.tel("sound.dropped") == 1.0);
    CHECK(b.field("faults") == 0.0);
    CHECK(b.field("ecu.state") == 2.0);
}

TEST_CASE("the guard: full throttle is no fault, whose waves pass 1e5 Pa", "[core][engine][guard]")
{
    Bench b("engines/rotary-3");
    b.start(0.5);
    b.ctl().throttle = 1.0f;
    double most = 0.0;
    b.play(1.0, [&] { most = std::max(most, std::fabs(b.field("exh.prim[0].mInF"))); });
    INFO("the largest wave seen " << most << " Pa");
    CHECK(most > 1.0e5);
    CHECK(b.field("faults") == 0.0);
}

// The long run's six fuzz rows of 24 Dec: the tally of what the intake pushed back was held to a cylinder's 1 kg, and an
// engine standing with gas leaking through it was put at rest again and again, silent
TEST_CASE("the guard: the tally of the gas pushed back into the runner may climb, and is no fault", "[core][engine][guard]")
{
    Bench b("first");
    b.start(0.5);
    for (const double kg : {2.0, 200.0, 2.0e5})
    {
        b.write("cyl[0].rvMass", kg);
        b.play(0.1);
        INFO("a tally of " << kg << " kg");
        CHECK(b.field("faults") == 0.0);
    }
}

// Not by their names: every number the running engine writes is made not a number at once, wherever it is kept, and the engine
// that recovers has none left: a store that recover() forgets is found here by its name. (What stands still as the engine runs
// was worked out once, when it was made: no fault gets there. The Spec, the controls and the dials set from them are the host's.)
TEST_CASE("the guard: after a recovery nothing the engine keeps is still not a number", "[core][engine][guard]")
{
    struct Store
    {
        std::string path;
        std::size_t at, count;
        bool twice;     // a double
    };
    for (const char* build : {"first", "truck-15l-six", "engines/two-stroke-mx125"})
    {
        INFO(build);
        Bench b(build);
        b.start(1.0);
        char* const base = reinterpret_cast<char*>(b.player().instance().data());
        std::vector<Store> all, moves;
        b.player().schema().forEach([&](const std::string& path, const tee::Schema::Node& node, std::size_t at) {
            if (node.parameter || (node.scalar != tee::Scalar::Float && node.scalar != tee::Scalar::Double))
                return;
            for (const char* hosts : {"spec.", "ctl.", "set.", "scope.", "tel."})
                if (path.rfind(hosts, 0) == 0)
                    return;
            all.push_back({path, at, node.count(), node.scalar == tee::Scalar::Double});
        });
        const std::vector<char> was(base, base + b.player().schema().size());
        b.ctl().throttle = 0.5f;
        b.play(0.4);
        b.ctl().throttle = 0.0f;
        b.play(0.6);
        for (const Store& s : all)
            if (std::memcmp(was.data() + s.at, base + s.at, s.count * (s.twice ? sizeof(double) : sizeof(float))) != 0)
                moves.push_back(s);
        CHECK(moves.size() > 500);
        for (const Store& s : moves)
            for (std::size_t i = 0; i < s.count; ++i)
                if (s.twice)
                    reinterpret_cast<double*>(base + s.at)[i] = std::numeric_limits<double>::quiet_NaN();
                else
                    reinterpret_cast<float*>(base + s.at)[i] = std::numeric_limits<float>::quiet_NaN();
        const double faults = b.field("faults");
        b.play(0.05);
        CHECK(b.field("faults") - faults == 1.0);
        const auto none = [&](const char* when) {
            INFO(when);
            for (const Store& s : moves)
                for (std::size_t i = 0; i < s.count; ++i)
                {
                    INFO(s.path << "[" << i << "]");
                    REQUIRE(std::isfinite(s.twice ? reinterpret_cast<const double*>(base + s.at)[i] : double(reinterpret_cast<const float*>(base + s.at)[i])));
                }
        };
        b.play(1.0);
        none("a second after");
        b.start(1.0);
        none("started again");
        b.player().schema().forEach([&](const std::string& path, const tee::Schema::Node& node, std::size_t at) {
            if (path.rfind("tel.", 0) != 0 || node.scalar != tee::Scalar::Float)
                return;
            for (std::size_t i = 0; i < node.count(); ++i)
            {
                INFO(path << "[" << i << "]");
                REQUIRE(std::isfinite(reinterpret_cast<const float*>(base + at)[i]));
            }
        });
        std::printf("%s: %zu stores move as it runs; all planted, one fault, none left; %.0f rpm again\n", build, moves.size(), b.field("ecu.rpmAvg"));
    }
}

// (the way a person met it: a build that faults, opened over a running one, then a diesel with a governor)
TEST_CASE("the guard: a governed diesel opened after a fault runs", "[core][engine][guard]")
{
    Bench b("first");
    const auto open = [&](const char* build) {
        tee::EngineBuild next;
        std::string error, warnings;
        REQUIRE(tee::loadBuild(b.player(), std::filesystem::path(TEE_SOURCE_DIR) / "content" / "builds" / (std::string(build) + ".json"), next, error, warnings));
        tee::applyBuild(b.player(), next);
    };
    b.start(1.0);
    b.write("crank.omega", std::numeric_limits<double>::quiet_NaN());
    b.write("tqBrake", std::numeric_limits<double>::quiet_NaN());
    b.play(0.2);
    REQUIRE(b.field("faults") == 1.0);
    b.start(2.0);
    CHECK(std::isfinite(b.tel("engine.torque")));
    open("archetypes/diesel-20-common-rail");
    b.play(5.0);
    std::printf("after a fault, the common-rail diesel opened over first: %.0f rpm\n", b.field("ecu.rpmAvg"));
    CHECK(b.field("ecu.rpmAvg") > 600.0);
}
