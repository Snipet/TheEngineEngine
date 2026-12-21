// tests/sim/core/AirTest.cpp: item 15 stage 1, the outside air's pressure (spec.env.pressure) handed to every part
// that reads it (Engine::airToParts, sim/engine.fm). At a stated 70 kPa, the engine running, each part holds the
// stated value. A part handed 0 reads the reference's 101325 through its guard (outside()), so each
// check below fails, by name, when that part's line in airToParts hands it 0. Whole-engine cases ([engine]): one
// process, the kept player (Engine.h).
#include "Engine.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>
#include <vector>
#include <string>

using tee::test::core::Bench;

namespace
{
constexpr double kThin = 70000.0;   // a stated outside, about 3000 m
}

TEST_CASE("item 15: every part that reads the outside air holds the stated pressure", "[core][engine][air]")
{
    Bench b("default");
    b.write("spec.env.pressure", kThin);
    b.start(0.5);   // (a stopped engine takes a pressure written while stopped only at the key: its 16-sample steps
                    // and their hand-off run once it turns)
    // the hand-off, one line of airToParts each: a part handed 0 fails here, the part named
    for (const char* part : {"cyl[0].pAmb", "cyl[0].vE.pAmb", "cyl[0].vI.pAmb", "wall.pAmb", "intk.pAmb", "exh.pAmb",
                             "exh.b.pAmb", "exh.b.vLaw.pAmb", "ecu.pAmb", "hd.pAmb", "air.pAmb", "comb.pAmb"})
    {
        INFO(part);
        CHECK(b.field(part) == kThin);
    }
    // what Engine sets every 16 samples: the air box of a build with the reference's boost at zero is the outside
    std::printf("item 15 at %.0f Pa, running: the box %.1f Pa, the plenum %.1f Pa\n", kThin, b.field("intk.pBox"), b.field("intk.pPlenum"));
    CHECK(b.field("intk.pBox") == kThin);
}

// Every field named pAmb anywhere in the program (the schema walked, not a list kept by hand), on a running four-stroke
// and a running two-stroke at a stated 70 kPa, holds the stated air: a part that holds the outside and is never handed
// it reads 0 (its guard then reads 101325) and fails here by its path. Parts past what the engine has in use are left
// out: the two-stroke's parts on a four-stroke (cycleUse 0), and its cylinders past two.n (never stepped).
namespace
{
void pAmbPaths(const std::vector<tee::Schema::Node>& nodes, const std::string& prefix, std::vector<std::string>& out)
{
    for (const auto& n : nodes)
        for (std::size_t i = 0; i < n.count(); ++i)
        {
            const std::string path = prefix + n.name + (n.extents.empty() ? "" : "[" + std::to_string(i) + "]");
            if (!n.children.empty())
                pAmbPaths(n.children, path + ".", out);
            else if (n.name == "pAmb")
                out.push_back(path);
        }
}
} // namespace

TEST_CASE("item 15: every pAmb in the program holds the stated air, the schema walked", "[core][engine][air]")
{
    for (const char* build : {"default", "engines/two-stroke-mx125"})
    {
        Bench b(build);
        b.write("spec.env.pressure", kThin);
        b.start(0.5);
        std::vector<std::string> paths;
        pAmbPaths(b.player().schema().fields(), "", paths);
        const bool two = b.field("cycleUse") != 0.0;
        const int twoN = two ? (int)b.field("two.n") : 0;
        int read = 0;
        for (const std::string& p : paths)
        {
            int k = 0;
            if (p.rfind("two.", 0) == 0 && (!two || (p.rfind("two.cy[", 0) == 0 && (k = std::atoi(p.c_str() + 7)) >= twoN)))
                continue;   // (the two-stroke's parts on a four-stroke, or its cylinders past those it has: never stepped)
            ++read;
            INFO(build << ": " << p << " = " << b.field(p));
            CHECK(b.field(p) == kThin);
        }
        std::printf("item 15: %s at %.0f Pa: %d fields named pAmb read (of %zu in the program)\n", build, kThin, read, paths.size());
        CHECK(read > 0);
    }
}

// A pressure written while the engine RUNS reaches every part at the next 16-sample step, with no configure (a
// running engine's dialsMoved() is not read: a configure would redraw every cylinder's bias, engine.fm, so an
// unchanged bias says none ran) and the engine still running
TEST_CASE("item 15: a pressure written while running reaches every part within a block, no configure", "[core][engine][air]")
{
    Bench b("default");
    b.start(0.5);
    REQUIRE(b.field("ecu.state") == 2.0);
    const double bias = b.field("cyl[0].bias");
    b.write("spec.env.pressure", kThin);
    b.play(2.0 * 512.0 / 48000.0);   // two blocks
    std::vector<std::string> paths;
    pAmbPaths(b.player().schema().fields(), "", paths);
    int read = 0;
    for (const std::string& p : paths)
    {
        if (p.rfind("two.", 0) == 0)
            continue;   // (a four-stroke: the two-stroke's parts are never stepped)
        ++read;
        INFO(p << " = " << b.field(p));
        CHECK(b.field(p) == kThin);
    }
    std::printf("item 15: written while running, two blocks on: %d fields named pAmb at %.0f Pa; state %g; cylinder 1's bias %.9g "
                "against %.9g before\n", read, kThin, b.field("ecu.state"), b.field("cyl[0].bias"), bias);
    CHECK(b.field("ecu.state") == 2.0);
    CHECK(b.field("cyl[0].bias") == bias);
    // The pipes' gas follows too (item 15 stage 2; the lead's ruling of 10 Dec, the case extended): Duct::set, run on every
    // 16-sample step (Engine::control16's pipes()), takes the impedance and density at the outside, and the wall's
    // viscosity is re-made at it (pWall): a header and an intake runner, two blocks after the write
    for (const char* d : {"exh.prim[0]", "intk.run[0]"})
    {
        const std::string s(d);
        const double c = b.field(s + ".c"), a = b.field(s + ".area");
        const double pz = b.field(s + ".z") * c * a / 1.4, pr = b.field(s + ".rho") * c * c / 1.35;
        std::printf("item 15 stage 2: %s at %.0f Pa: z says %.1f Pa, rho %.1f Pa, the wall's %.1f Pa\n", d, kThin, pz, pr,
                    b.field(s + ".pWall"));
        CHECK(std::fabs(pz - kThin) < 1.0e-4 * kThin);
        CHECK(std::fabs(pr - kThin) < 1.0e-4 * kThin);
        CHECK(b.field(s + ".pWall") == kThin);
    }
}

TEST_CASE("item 15: a two-stroke's cylinders are handed the stated pressure", "[core][engine][air]")
{
    Bench b("engines/two-stroke-mx125");
    b.write("spec.env.pressure", kThin);
    b.start(0.5);
    std::printf("item 15 at %.0f Pa, the two-stroke running: the pressure its last step was handed %.1f Pa\n", kThin,
                b.field("two.pAirSeen"));
    CHECK(b.field("two.pAirSeen") == kThin);
}

// Item 15 (c), card D2: a diesel's start fuel is a pump's stroke, a mass, the same cranked at 3000 m as at sea level
// (Combustion::chargeDiesel's kStart; docs/handoffs/d2-item15-large-diesel.md). Its fuel as a share of the air (the
// 1-atmosphere calibration) gives 0.69 of it at 70 kPa, and this case fails by the build's name
TEST_CASE("item 15: a diesel's fuel while it cranks is a mass, the same at a stated 70 kPa", "[core][engine][air]")
{
    using tee::EnginePlayer;
    // (each build's window: from 0.1 s to its catch (the first block running) or `until`, its fuel each 512 samples
    // averaged while it cranks; at least five blocks of it at each pressure)
    struct Crank
    {
        const char* build;
        double until;
    };
    for (const Crank& c : {Crank{"large-diesel", 1.5}, Crank{"diesel-v8-truck", 0.5}})
    {
        double fuel[2] = {0.0, 0.0};
        int k = 0;
        for (double pa : {101325.0, kThin})
        {
            Bench b(c.build);
            b.write("spec.env.pressure", pa);
            b.ctl().ignition = EnginePlayer::kIgnitionStart;
            double t = 0.0, sum = 0.0;
            bool caught = false;
            int n = 0;
            b.play(c.until, [&] {
                t += 512.0 / 48000.0;
                caught = caught || b.field("ecu.state") != 1.0;
                if (t >= 0.1 && !caught)
                {
                    sum += b.field("comb.diesel.fuelLast");
                    ++n;
                }
            });
            INFO(c.build << " at " << pa << " Pa");
            REQUIRE(n >= 5);   // (enough of the crank read)
            fuel[k++] = sum / n;
        }
        std::printf("item 15 (c): %s cranking: %.4g mg a stroke at 101325 Pa, %.4g mg at %.0f Pa (%.3f)\n", c.build, fuel[0] * 1e6,
                    fuel[1] * 1e6, kThin, fuel[1] / fuel[0]);
        INFO(c.build);
        REQUIRE(fuel[0] > 0.0);
        CHECK(fuel[1] / fuel[0] > 0.93);
        CHECK(fuel[1] / fuel[0] < 1.07);
    }
}

// The reference walls' share of the fuel's heat reads the load as the manifold over the outside (combustion.fm, the q
// and share lines; the lead's ruling of 10 Dec): wide open at a stated 80 kPa is still full load. SAE J1349 takes the
// indicated work per unit of air as the same at any pressure, so a build without wallHeat keeps its IMEP per unit of
// trapped charge within 2 % of its sea-level figure (0.938 with the load read over 101325, B2's balance), and its brake
// torque falls within 0.02 of the same build's with Woschni's walls
namespace
{
struct WideOpen
{
    double imep = 0.0, trapped = 0.0, torque = 0.0;
};

WideOpen wideOpenAt(double pressure, bool woschni, double rpm)
{
    Bench b("default");
    b.write("spec.env.pressure", pressure);
    if (woschni)
    {
        b.write("spec.engine.wallHeat", 1.0);
        b.write("spec.engine.rev", b.field("spec.engine.rev") + 1.0);
    }
    b.start();
    b.ctl().mode = 2;
    b.ctl().throttle = 1.0f;
    b.ctl().dynoRate = 0.0f;
    b.ctl().dynoSpeed = float(rpm / 9.5492966);
    b.play(2.0);
    WideOpen w;
    double n = 0.0;
    b.play(1.0, [&] {
        w.imep += b.tel("engine.imep");
        w.trapped += b.tel("engine.trappedMass");
        w.torque += b.tel("engine.dynoTorque");
        n += 1.0;
    });
    w.imep /= n;
    w.trapped /= n;
    w.torque /= n;
    return w;
}
} // namespace

TEST_CASE("item 15: wide open in a thinner air is full load to the reference walls", "[core][engine][air]")
{
    constexpr double kAir = 80000.0;
    constexpr double kRpmAt = 3000.0;
    const WideOpen sea = wideOpenAt(101325.0, false, kRpmAt);
    const WideOpen thin = wideOpenAt(kAir, false, kRpmAt);
    const WideOpen seaW = wideOpenAt(101325.0, true, kRpmAt);
    const WideOpen thinW = wideOpenAt(kAir, true, kRpmAt);
    const double perAir = (thin.imep / thin.trapped) / (sea.imep / sea.trapped);
    const double ratio = thin.torque / sea.torque;
    const double ratioW = thinW.torque / seaW.torque;
    std::printf("default, wide open at %.0f rpm, %.0f Pa against 101325: trapped %.4f, IMEP per unit of charge %.4f, brake torque "
                "%.4f (%.1f against %.1f N m); with Woschni's walls %.4f\n",
                kRpmAt, kAir, thin.trapped / sea.trapped, perAir, ratio, thin.torque, sea.torque, ratioW);
    CHECK(perAir > 0.98);
    CHECK(perAir < 1.02);
    CHECK(ratio - ratioW < 0.02);
    CHECK(ratioW - ratio < 0.02);
}

// A pressure written while the engine is STOPPED reaches the parts and what they hold at rest at once (the lead's ruling
// of 10 Dec: a stopped engine holds what was written; dialsMoved() counts the outside's pressure, so the stopped engine
// configures). Every pressure held at rest reads the stated air: the cylinders, the plenum, the air box, the runners'
// ends, the walls, the exhaust's port (its pipes with nothing flowing) and the crankcase's telemetry. (What only a running engine computes, the plenum's gauge in the runners' waves, the valves' pipe
// pressure, the barometer, the back pressure's density: scripts/lint-air.py holds those to outside().)
TEST_CASE("item 15: a stopped engine holds the stated air at rest, written while stopped", "[core][engine][air]")
{
    Bench b("default");
    b.write("spec.env.pressure", kThin);
    b.play(0.2);   // stopped, no key
    REQUIRE(b.field("ecu.state") == 0.0);
    struct R { const char* what; double value; };
    // every cylinder (at rest its pressure is reset()'s, cylinder.fm)
    const int nc = (int)b.tel("engine.cylinders");
    for (int c = 0; c < nc; ++c)
    {
        const std::string path = "cyl[" + std::to_string(c) + "].p";
        INFO(path << " (cylinder.fm, reset at rest; engine.fm:501 sets it only under the fade, running): " << b.field(path));
        CHECK(b.field(path) == kThin);
    }
    for (const R& r : {
                       R{"intk.pPlenum (engine.fm, configure at rest)", b.field("intk.pPlenum")},
                       R{"intk.pBox (engine.fm, configure at rest)", b.field("intk.pBox")},
                       R{"intk.pEnds (intake.fm, clear)", b.field("intk.pEnds")},
                       R{"wall.pr[0] (wallheat.fm, setup)", b.field("wall.pr[0]")},
                       R{"tel.exhaust.portPressure (exhaust.fm, writeTelemetry)", b.tel("exhaust.portPressure")},
                       R{"tel.engine.tsCrankcase (engine.fm, a four-stroke's: the air's)", b.tel("engine.tsCrankcase")}})
    {
        INFO(r.what << ": " << r.value);
        CHECK(r.value == kThin);
    }
    // (the manifold's gauge, showMap, is worked out only while the engine runs: at rest it is not read here)
}

// X-085 (card D2): a diesel's light/no-light gate reads the end pressure with the end temperature (Combustion::
// chargeDiesel's tEq; docs/handoffs/d2-x085-gate.md). The large diesel stated at 258 K, cranked at 101325 and at 70 kPa:
// its top's temperature is all but the same (721 against 718 K), and the gate's share of charges that light must be
// well below at 70 kPa. Without X-085 it reads the temperature alone (0.69 against 0.64) and this case fails. No start
// is needed: the gate is read while it cranks
TEST_CASE("X-085: a diesel's gate at a stated 70 kPa lights fewer charges than at 101325 for the same top", "[core][engine][air]")
{
    using tee::EnginePlayer;
    double gate[2] = {0.0, 0.0}, top[2] = {0.0, 0.0};
    int k = 0;
    for (double pa : {101325.0, kThin})
    {
        Bench b("large-diesel");
        b.write("spec.env.pressure", pa);
        b.write("spec.env.temperature", 258.0);
        b.ctl().ignition = EnginePlayer::kIgnitionStart;
        double t = 0.0, sumG = 0.0, sumT = 0.0, state = 1.0;
        int n = 0;
        b.play(0.5, [&] {
            t += 512.0 / 48000.0;
            state = std::max(state, b.field("ecu.state"));
            if (t >= 0.1)
            {
                sumG += b.field("comb.diesel.gateT");
                sumT += b.field("comb.diesel.tTopLast");
                ++n;
            }
        });
        INFO("at " << pa << " Pa");
        REQUIRE(state == 1.0);   // (cranking throughout)
        gate[k] = sumG / std::max(n, 1);
        top[k++] = sumT / std::max(n, 1);
    }
    std::printf("X-085: large-diesel at 258 K cranking: top %.1f K, gate %.3f at 101325 Pa; top %.1f K, gate %.3f at %.0f Pa\n",
                top[0], gate[0], top[1], gate[1], kThin);
    CHECK(std::abs(top[1] - top[0]) < 8.0);   // (the same top, near enough)
    REQUIRE(gate[0] > 0.3);
    CHECK(gate[1] < 0.75 * gate[0]);
}

// X-085 with item 15 (c): what is safe to assert at 70 kPa: the large diesel stated at 273 K starts within 15 s (below it
// the start is the noise's, at either pressure; nothing is asserted there)
TEST_CASE("X-085: the large diesel at a stated 70 kPa and 273 K starts", "[core][engine][air]")
{
    using tee::EnginePlayer;
    Bench b("large-diesel");
    b.write("spec.env.pressure", kThin);
    b.write("spec.env.temperature", 273.0);
    b.ctl().ignition = EnginePlayer::kIgnitionStart;
    double t = 0.0, at = -1.0;
    b.play(15.0, [&] {
        t += 512.0 / 48000.0;
        if (at < 0.0 && b.field("ecu.state") == 2.0)
            at = t;
    });
    std::printf("X-085: large-diesel at 273 K, %.0f Pa: running after %.3f s (-1: not in 15 s)\n", kThin, at);
    CHECK(at > 0.0);
}
