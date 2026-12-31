// tests/sim/valvetrain/ValvetrainLabTest.cpp: card E's standalone tests of the valvetrain lab (sim/valvetrain/): the
// cam generator, lift to area, the phaser, the stage change and deactivation, valve float. Each compiles the lab alone
// (valvetrain/lab.fm) and calls its modules' methods by name: no engine.
#include "Lab.h"

#include <catch2/catch_approx.hpp>

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <functional>
#include <fstream>
#include <iterator>
#include <regex>
#include <cmath>
#include <cstdio>
#include <vector>

using tee::test::lab::Obj;

namespace
{
    constexpr double kEventRate = 18.0;   // sim/valvetrain/lobes.fm's: degrees of an event a second
}

namespace
{
    tee::Program& labProgram() { return tee::test::lab::program("valvetrain/lab.fm"); }

    struct CamAsk
    {
        const char* name;
        float durSeat;
        float dur1mm;
        float lift;
        float centre;   // the cycle's degrees
        float fat;
    };

    // What a curve measures, from the generated curve itself (lift01, 0.01 degree steps), not from the solver
    struct CamMeasured
    {
        float durSeat = 0;
        float dur1mm = 0;
        float lift = 0;
        float centre = 0;
        float minLift = 0;
        float accJump = 0;      // the acceleration's largest change between 2 degree steps, over that at 4 degrees
    };

    CamMeasured measure(Obj& cam)
    {
        auto* lift01 = cam.fn<float(void*, float)>("lift01");
        const double span = cam.get("span");
        const double open = cam.get("open");
        const double lift = cam.get("lift");
        const double h = 0.01;
        CamMeasured m;
        int nSeat = 0;
        int n1 = 0;
        double best = -1.0;
        double bestAt = 0.0;
        double minL = 1.0;
        const int n = static_cast<int>(span / h) + 1;
        std::vector<double> l(static_cast<std::size_t>(n) + 2);
        for (int i = 0; i <= n + 1; ++i)
            l[static_cast<std::size_t>(i)] = lift * lift01(cam.data(), static_cast<float>((i - 1) * h));
        for (int i = 1; i <= n; ++i)
        {
            const double x = l[static_cast<std::size_t>(i)];
            nSeat += x >= 0.0001524 ? 1 : 0;
            n1 += x >= 0.001 ? 1 : 0;
            minL = std::min(minL, x);
            if (x > best)
            {
                best = x;
                bestAt = (i - 1) * h;
            }
        }
        m.durSeat = static_cast<float>(nSeat * h);
        m.dur1mm = static_cast<float>(n1 * h);
        m.lift = static_cast<float>(best);
        m.centre = static_cast<float>(std::fmod(open + bestAt, 720.0));
        m.minLift = static_cast<float>(minL);
        // the acceleration's continuity: the most it changes between two steps, at steps of 4 and of 2 degrees (shorter
        // ones measure the float's rounding). A continuous acceleration changes half as much over half the step; a
        // kink in it changes as much whatever the step
        auto jumpAt = [&](int step) {
            std::vector<double> acc;
            for (int i = step; i + step <= n; i += step)
                acc.push_back((l[static_cast<std::size_t>(i + step)] - 2.0 * l[static_cast<std::size_t>(i)] +
                               l[static_cast<std::size_t>(i - step)]) / (double(step) * step));
            double jump = 0.0;
            for (std::size_t i = 1; i < acc.size(); ++i)
                jump = std::max(jump, std::fabs(acc[i] - acc[i - 1]));
            return jump;
        };
        const double big = jumpAt(400);
        const double jump = jumpAt(200);
        m.accJump = static_cast<float>(jump / big);   // about 0.5 when continuous
        return m;
    }

    float wrapNear(float a, float ref)
    {
        float d = a - ref;
        while (d > 360.0f)
            d -= 720.0f;
        while (d < -360.0f)
            d += 720.0f;
        return ref + d;
    }
} // namespace

TEST_CASE("cam generator: what was asked is what the curve measures", "[valvetrain][cam]")
{
    // a mild stock cam, a hot street cam, a race cam (the cycle's degrees: 470 is 110 after the overlap's top)
    const CamAsk asks[] = {
        {"mild", 240.0f, 210.0f, 0.009f, 468.0f, 0.5f},
        {"hot", 280.0f, 245.0f, 0.012f, 466.0f, 0.5f},
        {"race", 310.0f, 270.0f, 0.015f, 464.0f, 0.65f},
        {"reference-like", 231.0f, 212.0f, 0.010f, 470.0f, 0.5f},
    };
    for (const CamAsk& a : asks)
    {
        Obj cam(labProgram(), "CamShape");
        cam.call<void>("request", a.durSeat, a.dur1mm, a.lift, a.centre, a.fat);
        cam.call<void>("build");
        const CamMeasured m = measure(cam);
        INFO(a.name << ": seat " << m.durSeat << " 1mm " << m.dur1mm << " lift " << m.lift << " centre " << m.centre
                    << " p " << cam.get("p") << " k " << cam.get("k") << " span " << cam.get("span"));
        CHECK(cam.get("reached") == 1.0);
        CHECK(std::fabs(m.durSeat - a.durSeat) <= 1.0f);
        CHECK(std::fabs(m.dur1mm - a.dur1mm) <= 1.0f);
        CHECK(std::fabs(m.lift - a.lift) <= 0.01f * a.lift);
        CHECK(std::fabs(wrapNear(m.centre, a.centre) - a.centre) <= 1.0f);
        CHECK(m.minLift >= 0.0f);
        // the acceleration is continuous (a kink would keep its jump whatever the step)
        CHECK(m.accJump < 0.7f);
        // the 129-point table is the curve at its points
        const double span = cam.get("span");
        auto* lift01 = cam.fn<float(void*, float)>("lift01");
        for (int i = 0; i <= 128; i += 8)
            CHECK(cam.get("shape[" + std::to_string(i) + "]") ==
                  Catch::Approx(lift01(cam.data(), static_cast<float>(span * i / 128.0))).margin(1e-6));
    }
}

TEST_CASE("cam generator: a free valve opens and closes where it is told", "[valvetrain][cam]")
{
    Obj cam(labProgram(), "CamShape");
    cam.call<void>("requestFree", 350.0f, 560.0f, 0.009f, 40.0f);     // an early intake closing (Miller)
    cam.call<void>("build");
    CHECK(cam.get("open") == Catch::Approx(350.0).margin(0.01));
    CHECK(cam.get("span") == Catch::Approx(210.0).margin(0.01));
    const CamMeasured m = measure(cam);
    CHECK(m.lift == Catch::Approx(0.009).epsilon(0.001));
    CHECK(m.minLift >= 0.0f);
    CHECK(m.accJump < 0.7f);
}

TEST_CASE("area against lift: the curtain low down, flat past a quarter of the diameter; four valves beat two",
          "[valvetrain][area]")
{
    const float bore = 0.1016f;     // a small-block's 4.00 in
    Obj head(labProgram(), "Head");
    head.call<void>("setup", 2, bore, 0.0f, 0.0f, 1.0f, 1.0f);
    const double d = head.get("dIn");
    CHECK(d == Catch::Approx(0.48 * bore).epsilon(1e-6));
    auto* areaIn = head.fn<float(void*, float)>("areaIn");
    // low down: the curtain, pi d L, times a discharge coefficient near 0.73
    const float l0 = static_cast<float>(0.01 * d);
    const double curtain = 3.14159265 * d * l0;
    CHECK(areaIn(head.data(), l0) / curtain == Catch::Approx(0.727).epsilon(0.01));
    // rises with the lift, never falls
    float last = 0.0f;
    for (int i = 1; i <= 100; ++i)
    {
        const float a = areaIn(head.data(), static_cast<float>(0.005 * i * d));
        CHECK(a > last);
        last = a;
    }
    // flattens: past a quarter of the diameter the slope is under a fifth of the curtain's
    const float q = static_cast<float>(0.25 * d);
    const float dl = static_cast<float>(0.01 * d);
    const double slope0 = (areaIn(head.data(), 2 * dl) - areaIn(head.data(), dl)) / dl;
    const double slopeQ = (areaIn(head.data(), q + dl) - areaIn(head.data(), q)) / dl;
    CHECK(slopeQ < 0.2 * slope0);
    // at a quarter: 0.4 of the valve's area
    CHECK(areaIn(head.data(), q) == Catch::Approx(0.4 * 0.785398 * d * d).epsilon(0.001));
    // four valves (two intakes) beat two at the same bore and lift, on the bench at every lift
    Obj four(labProgram(), "Head");
    four.call<void>("setup", 4, bore, 0.0f, 0.0f, 1.0f, 1.0f);
    auto* areaIn4 = four.fn<float(void*, float)>("areaIn");
    auto* areaEx4 = four.fn<float(void*, float)>("areaEx");
    auto* areaEx2 = head.fn<float(void*, float)>("areaEx");
    for (int i = 1; i <= 16; ++i)
    {
        const float l = 0.00127f * static_cast<float>(i);
        CHECK(areaIn4(four.data(), l) > areaIn(head.data(), l));
        CHECK(areaEx4(four.data(), l) > areaEx2(head.data(), l));
    }
    // the flow bench: a small-block's two-valve head at 0.500 in, in CFM (reported)
    Obj bench(labProgram(), "FlowBench");
    bench.call<void>("measure", head.data());
    const double cfm500 = bench.get("flowIn[9]") * 2118.88;
    Obj bench4(labProgram(), "FlowBench");
    bench4.call<void>("measure", four.data());
    std::printf("[valvetrain] flow bench at 28 in H2O, 0.500 in lift, 4.00 in bore: two valves %.0f CFM intake, "
                "four valves %.0f CFM\n", cfm500, bench4.get("flowIn[9]") * 2118.88);
    CHECK(cfm500 > 120.0);
    CHECK(cfm500 < 300.0);
    // the lab at its defaults (ports 1.35 and 1.5, 10 mm of lift) gives the reference V8's areas: 0.118 and 0.091 of
    // the piston's (sim/ref/engine.fm, valves)
    Obj spec(labProgram(), "ValveSpec");
    spec.defaults();
    Obj lab(labProgram(), "ValveLab");
    lab.call<void>("setup", bore, 8, 720.0f);
    lab.call<void>("reset");
    lab.call<void>("apply", spec.data(), 1);
    const double piston = 0.785398 * bore * bore;
    CHECK(lab.get("tab[0].peak") == Catch::Approx(0.118 * piston).epsilon(0.005));
    CHECK(lab.get("tab[2].peak") == Catch::Approx(0.091 * piston).epsilon(0.005));
}

TEST_CASE("phaser: a step at its slew rate, slower cold, parked colder, never out of its range", "[valvetrain][phaser]")
{
    const float d16 = 16.0f / 96000.0f;
    auto run = [&](float tOil, float pOil, float target, float seconds, std::vector<float>* trace) {
        Obj ph(labProgram(), "Phaser");
        ph.call<void>("reset");
        ph.call<void>("setup", 50.0f, 200.0f);
        auto* control = ph.fn<void(void*, float, float, float, float)>("control");
        const int ticks = static_cast<int>(seconds / d16);
        float lo = 1e9f;
        float hi = -1e9f;
        for (int i = 0; i < ticks; ++i)
        {
            control(ph.data(), d16, target, pOil, tOil);
            const float p = static_cast<float>(ph.get("phase"));
            lo = std::min(lo, p);
            hi = std::max(hi, p);
            if (trace != nullptr)
                trace->push_back(p);
        }
        CHECK(lo >= 0.0f);
        CHECK(hi <= 50.0f);
        return static_cast<float>(ph.get("phase"));
    };
    // warm, full pressure: 40 degrees at 200 a second is 0.2 s
    std::vector<float> warm;
    run(363.0f, 300000.0f, 40.0f, 0.4f, &warm);
    const int at01 = static_cast<int>(0.1f / d16);
    const int at025 = static_cast<int>(0.25f / d16);
    CHECK(warm[static_cast<std::size_t>(at01)] == Catch::Approx(20.0).margin(0.5));
    CHECK(warm[static_cast<std::size_t>(at025)] == Catch::Approx(40.0).margin(1e-3));
    // cold oil (50 C) moves it slower; colder than 40 C it moves at a quarter of its rate, not parked (a phaser is
    // commanded from a cold start, slower in thick oil: US 7,467,611, SAE 2007-01-1640; card N1, the owner's report)
    std::vector<float> cool;
    run(323.0f, 300000.0f, 40.0f, 0.4f, &cool);
    CHECK(cool[static_cast<std::size_t>(at01)] < 0.6f * warm[static_cast<std::size_t>(at01)]);
    CHECK(cool[static_cast<std::size_t>(at01)] > 0.0f);
    CHECK(run(300.0f, 300000.0f, 40.0f, 0.4f, nullptr) == Catch::Approx(20.0).margin(0.5));
    // no oil pressure: parked
    CHECK(run(363.0f, 30000.0f, 40.0f, 0.4f, nullptr) == 0.0f);
    // a target past its stops: held at them
    CHECK(run(363.0f, 300000.0f, 90.0f, 0.6f, nullptr) == 50.0f);
    CHECK(run(363.0f, 300000.0f, -20.0f, 0.4f, nullptr) == 0.0f);
}

namespace
{
    // A V8's lab, its Spec at the defaults (valve.model 1) and what a test changes
    struct V8Lab
    {
        Obj spec{labProgram(), "ValveSpec"};
        Obj lab{labProgram(), "ValveLab"};
        float theta = 0.0f;
        std::vector<float> ang = std::vector<float>(16, 0.0f);
        const float fire[8] = {0.0f, 90.0f, 180.0f, 270.0f, 360.0f, 450.0f, 540.0f, 630.0f};

        V8Lab()
        {
            spec.defaults();
            spec.set("model", 1);
        }

        void start()
        {
            lab.call<void>("setup", 0.1016f, 8, 720.0f);
            lab.call<void>("reset");
            lab.call<void>("apply", spec.data(), 1);
            angles();
        }

        void angles()
        {
            for (int c = 0; c < 8; ++c)
                ang[static_cast<std::size_t>(c)] = std::fmod(theta + fire[c], 720.0f);
        }
    };
} // namespace

TEST_CASE("two stages: every cylinder changes with its valve shut, no lift jumps, once round the engine",
          "[valvetrain][stages]")
{
    V8Lab v;
    v.spec.set("stages", 1);
    v.spec.set("inPhaseRange", 40.0);     // and the intake's phaser moving meanwhile
    v.start();
    auto* areaIn = v.lab.fn<float(void*, int, float)>("areaIn");
    auto* areaEx = v.lab.fn<float(void*, int, float)>("areaEx");
    auto* control = v.lab.fn<void(void*, float, float, float, float, float, float, float, float*, float, float, float)>("control");
    // the most a table's area moves a degree: the step a sample may take at this speed
    auto slope = [&](const std::string& t) {
        double s = 0.0;
        const double k = v.lab.get(t + ".k");
        for (int i = 0; i < 128; ++i)
            s = std::max(s, std::fabs(v.lab.get(t + ".a[" + std::to_string(i + 1) + "]") -
                                      v.lab.get(t + ".a[" + std::to_string(i) + "]")) * k);
        return s;
    };
    const double slopeIn = std::max(slope("tab[0]"), slope("tab[1]"));
    const double slopeEx = std::max(slope("tab[2]"), slope("tab[3]"));
    const float dt = 1.0f / 96000.0f;
    const float redline = 680.0f;
    // up through the stage speed (576 rad/s) at 1500 rad/s^2, held, then down through it
    float omega = 450.0f;
    std::vector<float> lastIn(8, -1.0f);
    std::vector<float> lastEx(8, -1.0f);
    double worstIn = 0.0;
    double worstEx = 0.0;
    int switchedUpAt = -1;
    int allBAt = -1;
    float thetaAtWant = 0.0f;
    float turned = 0.0f;
    const int samples = static_cast<int>(0.5f / dt);
    for (int n = 0; n < samples; ++n)
    {
        const float t = static_cast<float>(n) * dt;
        omega = t < 0.25f ? 450.0f + 1500.0f * t : 825.0f - 1500.0f * (t - 0.25f);
        const float dDeg = omega * dt * 57.2957795f;
        v.theta = std::fmod(v.theta + dDeg, 720.0f);
        turned += dDeg;
        v.angles();
        if (n % 16 == 0)
        {
            control(v.lab.data(), 16.0f * dt, omega, omega, redline, 0.9f, 400000.0f, 363.0f, v.ang.data(), -1.0f, -1.0f, -1.0f);
            if (switchedUpAt < 0 && v.lab.get("stageWant") == 1.0)
            {
                switchedUpAt = n;
                thetaAtWant = turned;
            }
            if (switchedUpAt >= 0 && allBAt < 0)
            {
                bool all = true;
                for (int c = 0; c < 8; ++c)
                    all = all && static_cast<int>(v.lab.get("useIn[" + std::to_string(c) + "]")) % 10 == 1 &&
                          static_cast<int>(v.lab.get("useEx[" + std::to_string(c) + "]")) % 10 == 3;
                if (all)
                    allBAt = n;
            }
        }
        // a phaser moves the events by at most its rate a sample: 200 deg/s
        const double phaseStep = 200.0 * 16.0 * dt;
        for (int c = 0; c < 8; ++c)
        {
            const float a = v.ang[static_cast<std::size_t>(c)];
            const float ai = areaIn(v.lab.data(), c, a);
            const float ae = areaEx(v.lab.data(), c, a);
            if (lastIn[static_cast<std::size_t>(c)] >= 0.0f)
            {
                worstIn = std::max(worstIn, std::fabs(ai - lastIn[static_cast<std::size_t>(c)]) /
                                                (slopeIn * (dDeg + phaseStep)));
                worstEx = std::max(worstEx, std::fabs(ae - lastEx[static_cast<std::size_t>(c)]) / (slopeEx * dDeg));
            }
            lastIn[static_cast<std::size_t>(c)] = ai;
            lastEx[static_cast<std::size_t>(c)] = ae;
        }
    }
    INFO("worst step over the most a table moves: intake " << worstIn << ", exhaust " << worstEx);
    REQUIRE(switchedUpAt >= 0);
    REQUIRE(allBAt >= 0);
    // every step a sample took is one the tables' own slopes allow: no jump at a change
    CHECK(worstIn <= 1.01);
    CHECK(worstEx <= 1.01);
    // the change went round the engine within a cycle and a tick
    float turnedThen = 0.0f;
    {
        // degrees turned between the want and the last cylinder's change, from the speed profile
        double deg = 0.0;
        for (int n = switchedUpAt; n < allBAt; ++n)
        {
            const float t = static_cast<float>(n) * dt;
            const float w = t < 0.25f ? 450.0f + 1500.0f * t : 825.0f - 1500.0f * (t - 0.25f);
            deg += w * dt * 57.2957795;
        }
        turnedThen = static_cast<float>(deg);
    }
    INFO("degrees from the want to the last cylinder's change: " << turnedThen << " (want at " << thetaAtWant << ")");
    CHECK(turnedThen <= 720.0f + 16.0f * 0.6f);
    // and back down: stage A again everywhere
    CHECK(v.lab.get("stageWant") == 0.0);
    for (int c = 0; c < 8; ++c)
        CHECK(static_cast<int>(v.lab.get("useIn[" + std::to_string(c) + "]")) % 10 == 0);
}

// (Until 30 Dec the edited cam was in every cylinder within two turns of the cam, whatever the change. Now one that adds
// overlap, or moves the intake's closing or the exhaust's opening, arrives at a rate, in steps, each still with the valve
// shut, and is in within that time and two turns, either way; any other within the two turns, as before: lobes.fm)
TEST_CASE("a cam edited while the engine runs: each cylinder takes the new one with its valve shut", "[valvetrain][stages]")
{
    V8Lab v;
    v.start();
    auto* areaIn = v.lab.fn<float(void*, int, float)>("areaIn");
    auto* apply = v.lab.fn<void(void*, void*, int)>("apply");
    auto* control = v.lab.fn<void(void*, float, float, float, float, float, float, float, float*, float, float, float)>("control");
    auto slope = [&](const std::string& t) {
        double s = 0.0;
        const double k = v.lab.get(t + ".k");
        for (int i = 0; i < 128; ++i)
            s = std::max(s, std::fabs(v.lab.get(t + ".a[" + std::to_string(i + 1) + "]") -
                                      v.lab.get(t + ".a[" + std::to_string(i) + "]")) * k);
        return s;
    };
    const float dt = 1.0f / 96000.0f;
    const float omega = 500.0f;
    std::vector<float> last(8, -1.0f);
    double worst = 0.0;
    double slopeMost = slope("tab[0]");
    double front = v.lab.get("front[0]");
    const double peak0 = v.lab.get("tab[0].peak");
    // every edit made, and every cylinder on the newest table
    const auto taken = [&] {
        bool all = v.lab.get("dirty") == 0.0 && v.lab.get("lobesMoving") == 0.0;
        for (int c = 0; c < 8; ++c)
            all = all && v.lab.get("useIn[" + std::to_string(c) + "]") == 10.0 * v.lab.get("front[0]");
        return all;
    };
    const int cycle = static_cast<int>(4.0 * 3.14159265 / omega / dt);
    const int law = static_cast<int>(15.5 / kEventRate / dt);     // 31 degrees more at the seat: 15.5 at each end
    const int back = 4000 + law + 4 * cycle;
    int bigIn = -1;
    int backIn = -1;
    for (int n = 0; n < back + law + 4 * cycle; ++n)
    {
        if (n == back)
        {
            // (the big cam is in: the events the cylinder detects are its own, 262 at the seat about the same centreline)
            REQUIRE(bigIn > 0);
            const std::string t = "tab[" + std::to_string(10 * static_cast<int>(v.lab.get("front[0]"))) + "]";
            CHECK(v.lab.get(t + ".peak") > peak0);
            auto* ivo = v.lab.fn<float(void*, int)>("ivo");
            auto* ivc = v.lab.fn<float(void*, int)>("ivc");
            const double span = v.lab.get(t + ".span");
            CHECK(std::fmod(ivc(v.lab.data(), 3) - ivo(v.lab.data(), 3) + 720.0, 720.0) == Catch::Approx(span).margin(1e-3));
            CHECK(span > 262.0);
            v.spec.set("inDurSeat", 231.0);     // and back, as far
            v.spec.set("inDur1mm", 212.0);
            apply(v.lab.data(), v.spec.data(), 0);
        }
        if (n == 4000)
        {
            v.spec.set("inLift", 0.013);        // a bigger cam, asked mid-run
            v.spec.set("inDurSeat", 262.0);
            v.spec.set("inDur1mm", 235.0);
            apply(v.lab.data(), v.spec.data(), 0);
        }
        const float dDeg = omega * dt * 57.2957795f;
        v.theta = std::fmod(v.theta + dDeg, 720.0f);
        v.angles();
        if (n % 16 == 0)
        {
            control(v.lab.data(), 16.0f * dt, omega, omega, 680.0f, 0.9f, 300000.0f, 363.0f, v.ang.data(), -1.0f, -1.0f, -1.0f);
            if (v.lab.get("front[0]") != front)     // (each table made on the way, by its own steepest)
            {
                front = v.lab.get("front[0]");
                slopeMost = std::max(slopeMost, slope(front != 0.0 ? "tab[10]" : "tab[0]"));
            }
            if (n > 4000 && n < back && bigIn < 0 && taken())
                bigIn = n - 4000;
            if (n > back && backIn < 0 && taken())
                backIn = n - back;
        }
        for (int c = 0; c < 8; ++c)
        {
            const float a = areaIn(v.lab.data(), c, v.ang[static_cast<std::size_t>(c)]);
            if (last[static_cast<std::size_t>(c)] >= 0.0f)
                worst = std::max(worst, std::fabs(a - last[static_cast<std::size_t>(c)]) / (slopeMost * dDeg));
            last[static_cast<std::size_t>(c)] = a;
        }
    }
    INFO("worst step over the most a table moves: " << worst);
    CHECK(worst <= 1.01);
    INFO("in after " << bigIn * dt << " s, the law's " << law * dt << "; back after " << backIn * dt << ", a cycle " << cycle * dt);
    CHECK(bigIn >= law - 32);
    CHECK(bigIn <= law + 2 * cycle + 32);
    CHECK(backIn >= law - 32);
    CHECK(backIn <= law + 2 * cycle + 32);
}

TEST_CASE("deactivation: chosen cylinders rest in their power stroke, exhaust shut, and come back", "[valvetrain][deac]")
{
    V8Lab v;
    v.spec.set("deacMask", 0b10010110);     // four of eight
    v.start();
    auto* control = v.lab.fn<void(void*, float, float, float, float, float, float, float, float*, float, float, float)>("control");
    auto* areaIn = v.lab.fn<float(void*, int, float)>("areaIn");
    auto* areaEx = v.lab.fn<float(void*, int, float)>("areaEx");
    auto* active = v.lab.fn<bool(void*, int)>("active");
    const float dt = 1.0f / 96000.0f;
    const float omega = 200.0f;     // 1900 rpm, in the window
    std::vector<float> lastIn(8, -1.0f);
    std::vector<float> lastEx(8, -1.0f);
    bool jumped = false;
    auto runFor = [&](float seconds, float load) {
        const int samples = static_cast<int>(seconds / dt);
        for (int n = 0; n < samples; ++n)
        {
            v.theta = std::fmod(v.theta + omega * dt * 57.2957795f, 720.0f);
            v.angles();
            if (n % 16 == 0)
                control(v.lab.data(), 16.0f * dt, omega, omega, 680.0f, load, 300000.0f, 363.0f, v.ang.data(), -1.0f, -1.0f, -1.0f);
            for (int c = 0; c < 8; ++c)
            {
                const float ai = areaIn(v.lab.data(), c, v.ang[static_cast<std::size_t>(c)]);
                const float ae = areaEx(v.lab.data(), c, v.ang[static_cast<std::size_t>(c)]);
                // a valve that rests or wakes does so shut: its area never jumps from or to an open one
                if (lastIn[static_cast<std::size_t>(c)] >= 0.0f && (ai == 0.0f) != (lastIn[static_cast<std::size_t>(c)] == 0.0f) &&
                    std::max(ai, lastIn[static_cast<std::size_t>(c)]) > 1.0e-5f)
                    jumped = true;
                if (lastEx[static_cast<std::size_t>(c)] >= 0.0f && (ae == 0.0f) != (lastEx[static_cast<std::size_t>(c)] == 0.0f) &&
                    std::max(ae, lastEx[static_cast<std::size_t>(c)]) > 1.0e-5f)
                    jumped = true;
                lastIn[static_cast<std::size_t>(c)] = ai;
                lastEx[static_cast<std::size_t>(c)] = ae;
            }
        }
    };
    runFor(0.1f, 0.2f);     // light load: in the window (a cycle at 1900 rpm is 63 ms)
    CHECK(v.lab.get("activeMask") == static_cast<double>(0xFF & ~0b10010110));
    for (int c = 0; c < 8; ++c)
        CHECK(active(v.lab.data(), c) == ((0b10010110 & (1 << c)) == 0));
    // resting: no valve of theirs opens for a whole cycle
    float most = 0.0f;
    {
        const int samples = static_cast<int>(0.07f / dt);
        for (int n = 0; n < samples; ++n)
        {
            v.theta = std::fmod(v.theta + omega * dt * 57.2957795f, 720.0f);
            v.angles();
            if (n % 16 == 0)
                control(v.lab.data(), 16.0f * dt, omega, omega, 680.0f, 0.2f, 300000.0f, 363.0f, v.ang.data(), -1.0f, -1.0f, -1.0f);
            for (int c : {1, 2, 4, 7})
                most = std::max({most, areaIn(v.lab.data(), c, v.ang[static_cast<std::size_t>(c)]),
                                 areaEx(v.lab.data(), c, v.ang[static_cast<std::size_t>(c)])});
        }
    }
    CHECK(most == 0.0f);
    runFor(0.1f, 0.9f);     // the pedal down: all eight
    CHECK(v.lab.get("activeMask") == 255.0);
    CHECK_FALSE(jumped);
}

TEST_CASE("float: the speed rises with the spring, falls with the mass and with a sharper cam", "[valvetrain][float]")
{
    Obj flt(labProgram(), "ValveFloat");
    auto* speedFor = flt.fn<float(void*, void*, float, float, float, int)>("speedFor");
    auto cam = [&](float durSeat, float dur1mm, float lift) {
        auto c = std::make_unique<Obj>(labProgram(), "CamShape");
        c->call<void>("request", durSeat, dur1mm, lift, 470.0f, 0.5f);
        c->call<void>("build");
        return c;
    };
    // a small-block's street cam: 280 at the seat, 0.48 in lift; a spring of 300 lb/in on 120 lb at the seat; a
    // pushrod train with a 0.12 kg valve
    auto street = cam(280.0f, 245.0f, 0.0122f);
    const float rate = 52540.0f;
    const float preload = 534.0f;
    const float mass = static_cast<float>(flt.call<float>("massOf", 0.049f, 0.12f, 0));
    const float w = speedFor(flt.data(), street->data(), rate, preload, mass, 0);
    std::printf("[valvetrain] float: 280 deg cam, 0.48 in lift, 300 lb/in on 120 lb, pushrod (%.3f kg at the valve): "
                "%.0f rpm\n", mass, w * 9.5492966);
    CHECK(w > 0.0f);
    CHECK(speedFor(flt.data(), street->data(), 1.3f * rate, preload, mass, 0) > w);
    CHECK(speedFor(flt.data(), street->data(), rate, 1.3f * preload, mass, 0) > w);
    CHECK(speedFor(flt.data(), street->data(), rate, preload, 1.3f * mass, 0) < w);
    // the same lift over less duration (and shorter ramps) decelerates harder over the nose
    auto sharp = cam(250.0f, 222.0f, 0.0122f);
    CHECK(speedFor(flt.data(), sharp->data(), rate, preload, mass, 0) < w);
    // a lighter train (a bucket's) floats later; a pneumatic one never
    const float mBucket = flt.call<float>("massOf", 0.049f, 0.12f, 2);
    CHECK(speedFor(flt.data(), street->data(), rate, preload, mBucket, 2) > w);
    CHECK(speedFor(flt.data(), street->data(), rate, preload, mass, 4) == 0.0f);
    // the lab: past it the flag, a clatter, and a tail of area after the event
    V8Lab v;
    v.spec.set("springRate", rate);
    v.spec.set("springPreload", preload);
    v.spec.set("valveMass", 0.12);
    v.start();
    auto* control = v.lab.fn<void(void*, float, float, float, float, float, float, float, float*, float, float, float)>("control");
    for (int i = 0; i < 4; ++i)
        control(v.lab.data(), 16.0f / 96000.0f, 0.8f * v.lab.get("flt.omegaIn"), 0.8f * v.lab.get("flt.omegaIn"), 900.0f, 1.0f, 400000.0f, 363.0f,
                v.ang.data(), -1.0f, -1.0f, -1.0f);
    const double wf = v.lab.get("flt.omegaIn");
    CHECK(wf > 0.0);
    CHECK(v.lab.get("floating") == 0.0);
    CHECK(v.lab.get("tab[0].tailDeg") == 0.0);
    control(v.lab.data(), 16.0f / 96000.0f, static_cast<float>(1.2 * wf), static_cast<float>(1.2 * wf), 900.0f, 1.0f, 400000.0f, 363.0f, v.ang.data(),
            -1.0f, -1.0f, -1.0f);
    CHECK(v.lab.get("floating") == 1.0);
    CHECK(v.lab.get("clatter") > 0.0);
    CHECK(v.lab.get("tab[0].tailDeg") > 10.0);
    // the tail: area after the event's end, and past the tail only the seat's leak (a few percent of the most)
    auto* at = v.lab.fn<float(void*, int, float)>("areaIn");
    const double end = v.lab.get("tab[0].openNow") + v.lab.get("tab[0].span");
    CHECK(at(v.lab.data(), 0, static_cast<float>(std::fmod(end + 5.0, 720.0))) > 0.0f);
    const double leak = v.lab.get("tab[0].leak");
    CHECK(leak > 0.0);
    CHECK(leak <= 0.03 * v.lab.get("tab[0].peak") + 1e-12);
    CHECK(at(v.lab.data(), 0, static_cast<float>(std::fmod(end + 105.0, 720.0))) == Catch::Approx(leak));
}

TEST_CASE("float: with two stages each lobe floats at its own speed, on the cylinders that are on it", "[valvetrain][float][stages]")
{
    // Only stage A's speed was worked out, and both stages bounced by it (docs/handoffs/s1-seat-duration.md, section 6)
    struct Lobe
    {
        double seat, one, lift;
    };
    const Lobe sharp{224.0, 208.0, 0.0100};
    const Lobe gentle{285.0, 247.0, 0.0126};
    const float dt = 1.0f / 96000.0f;
    // held at a speed; the oil's pressure brings stage B in (and out)
    const auto run = [&](V8Lab& v, float omega, float pOil, double degrees, const std::function<void()>& each) {
        auto* control =
            v.lab.fn<void(void*, float, float, float, float, float, float, float, float*, float, float, float)>("control");
        const float step = omega * 16.0f * dt * 57.2957795f;
        for (double turned = 0.0; turned < degrees; turned += step)
        {
            v.theta = std::fmod(v.theta + step, 720.0f);
            v.angles();
            control(v.lab.data(), 16.0f * dt, omega, omega, 900.0f, 1.0f, pOil, 363.0f, v.ang.data(), -1.0f, -1.0f, -1.0f);
            each();
        }
    };
    for (const bool intake : {true, false})
        for (const bool sharpA : {true, false})
        {
            // the valve under test ("in", "useIn", "omegaIn") and the other, which never floats before it: long and low
            const std::string dur = intake ? "in" : "ex";
            const std::string other = intake ? "ex" : "in";
            const std::string use = intake ? "useIn[" : "useEx[";
            const std::string speed = intake ? "flt.omegaIn" : "flt.omegaEx";
            const int lobeB = intake ? 1 : 3;
            const auto onB = [&](V8Lab& v) {
                int n = 0;
                for (int c = 0; c < 8; ++c)
                    n += static_cast<int>(v.lab.get(use + std::to_string(c) + "]")) % 10 == lobeB ? 1 : 0;
                return n;
            };
            V8Lab v;
            v.spec.set("stages", 1);
            v.spec.set("stageSpeed", 200.0);
            v.spec.set("springRate", 60000.0);
            v.spec.set("springPreload", 500.0);
            for (const bool stageB : {false, true})
            {
                const std::string s = stageB ? "B" : "";
                const Lobe& lobe = sharpA != stageB ? sharp : gentle;
                v.spec.set(dur + "DurSeat" + s, lobe.seat);
                v.spec.set(dur + "Dur1mm" + s, lobe.one);
                v.spec.set(dur + "Lift" + s, lobe.lift);
                v.spec.set(other + "DurSeat" + s, 330.0);
                v.spec.set(other + "Dur1mm" + s, 290.0);
                v.spec.set(other + "Lift" + s, 0.0100);
            }
            v.start();
            const auto none = [] {};
            run(v, 300.0f, 0.0f, 100.0, none);     // no oil pressure: stage A
            const double wA = v.lab.get(speed);
            CHECK(onB(v) == 0);
            run(v, 300.0f, 400000.0f, 1440.0, none);
            const double wB = v.lab.get(speed);
            CHECK(onB(v) == 8);
            run(v, 300.0f, 0.0f, 1440.0, none);    // and back on A
            CHECK(v.lab.get(speed) == wA);
            std::printf("[valvetrain] two stages, the %s's %s lobe first: A floats at %.0f rpm, B at %.0f\n",
                        intake ? "intake" : "exhaust", sharpA ? "sharp" : "gentle", wA * 9.5492966, wB * 9.5492966);
            REQUIRE(std::min(wA, wB) > 0.0);
            REQUIRE(std::max(wA, wB) > 1.15 * std::min(wA, wB));
            CHECK((wA < wB) == sharpA);
            // between the two: the flag, and the bounce, are of the lobes the cylinders are on, through the change too
            // (a floating valve that never seals still changes its lobe)
            const float between = static_cast<float>(std::sqrt(wA * wB));
            run(v, between, 0.0f, 1440.0, none);
            CHECK(v.lab.get("floating") == (sharpA ? 1.0 : 0.0));
            int seen = 0;
            run(v, between, 400000.0f, 1440.0, [&] {
                const int n = onB(v);
                seen += n > 0 && n < 8 ? 1 : 0;
                CHECK((v.lab.get("floating") == 1.0) == (sharpA ? n < 8 : n > 0));
            });
            CHECK(seen > 0);
            CHECK(onB(v) == 8);
            for (int c = 0; c < 8; ++c)
            {
                const std::string t = "tab[" + std::to_string(static_cast<int>(v.lab.get(use + std::to_string(c) + "]"))) + "]";
                CHECK((v.lab.get(t + ".tailDeg") > 0.0) == !sharpA);
            }
            // under continuous lift the intake runs stage A's lobe whatever the stage: its speed is A's
            if (intake)
            {
                v.spec.set("liftControl", 1);
                v.lab.call<void>("apply", v.spec.data(), 0);
                run(v, 300.0f, 400000.0f, 1440.0, none);
                CHECK(onB(v) == 8);
                CHECK(v.lab.get(speed) == wA);
            }
        }
}

TEST_CASE("two stages: a free valve stays the free valve it is on the second", "[valvetrain][stages]")
{
    for (const bool intake : {true, false})
    {
        V8Lab v;
        v.spec.set("stages", 1);
        v.spec.set(intake ? "inKind" : "exKind", 1);
        v.start();
        const std::string mine = intake ? "tab[1]" : "tab[3]";      // stage B's of the free valve, and of the cam
        const std::string cams = intake ? "tab[3]" : "tab[1]";
        const double span = 240.0;                                       // the free valve's defaults: 350 to 590, 130 to 370
        INFO((intake ? "a free intake" : "a free exhaust") << ": B opens at " << v.lab.get(mine + ".open") << " for "
                                                           << v.lab.get(mine + ".span"));
        CHECK(v.lab.get(mine + ".open") == Catch::Approx(intake ? 350.0 : 130.0).margin(0.01));
        CHECK(v.lab.get(mine + ".span") == Catch::Approx(span).margin(0.01));
        CHECK(v.lab.get(mine + ".peak") == v.lab.get(intake ? "tab[0].peak" : "tab[2].peak"));
        // the other valve's second lobe is the cam asked for (270 at the seat)
        CHECK(v.lab.get(cams + ".span") > 270.0);
    }
}

TEST_CASE("a cam dragged while the engine floats: each step is taken up within two turns of the cam", "[valvetrain][float][stages]")
{
    // A floating valve leaks where it should be shut, and a cylinder changed its lobe only at no area at all: the first
    // step of the drag was never read, the second waited for the copy the cylinders were left on, and so did all the rest
    V8Lab v;
    v.spec.set("springRate", 52540.0);
    v.spec.set("springPreload", 534.0);
    v.start();
    auto* control = v.lab.fn<void(void*, float, float, float, float, float, float, float, float*, float, float, float)>("control");
    const float dt = 16.0f / 96000.0f;
    const float omega = 1000.0f;
    const double step = omega * dt * 57.2957795;
    const auto tick = [&] {
        v.theta = std::fmod(v.theta + static_cast<float>(step), 720.0f);
        v.angles();
        control(v.lab.data(), dt, omega, omega, 900.0f, 1.0f, 400000.0f, 363.0f, v.ang.data(), -1.0f, -1.0f, -1.0f);
    };
    // every edit in the tables, and every cylinder on the newest of them
    const auto taken = [&] {
        bool all = v.lab.get("dirty") == 0.0;
        for (int c = 0; c < 8; ++c)
        {
            const std::string s = std::to_string(c) + "]";
            all = all && static_cast<int>(v.lab.get("useIn[" + s)) == 10 * static_cast<int>(v.lab.get("front[0]")) &&
                  static_cast<int>(v.lab.get("useEx[" + s)) == 2 + 10 * static_cast<int>(v.lab.get("front[2]"));
        }
        return all;
    };
    for (int i = 0; i < 200; ++i)
        tick();
    REQUIRE(v.lab.get("floating") == 1.0);
    double worst = 0.0;
    for (int edit = 1; edit <= 12; ++edit)
    {
        // a step each 5 ms, under a cycle's 12.6: faster than a cylinder can follow; the last three are waited out
        // (each step makes both lobes fuller between their ends: nothing that comes at a rate since 30 Dec, lobes.fm, which
        // is asked for below. Before, both grew at their ends too, and every step was held to the two turns)
        v.spec.set("inDur1mm", 212.0 + 0.5 * edit);
        v.spec.set("inLift", 0.010 + 0.0001 * edit);
        v.spec.set("exDur1mm", 212.0 + 0.5 * edit);
        v.spec.set("exLift", 0.010 + 0.0001 * edit);
        v.lab.call<void>("apply", v.spec.data(), 0);
        double turned = 0.0;
        for (int i = 0; edit < 10 ? i < 30 : (i < 2000 && !taken()); ++i, turned += step)
            tick();
        if (edit < 10)
            continue;
        INFO("edit " << edit << ": " << turned / 720.0 << " cycles");
        REQUIRE(taken());
        CHECK(v.lab.get("floating") == 1.0);     // (floating all the while: not let go by slowing or by the cam)
        worst = std::max(worst, turned);
    }
    std::printf("[valvetrain] a cam dragged while the engine floats: taken up in %.2f cycles at most\n", worst / 720.0);
    CHECK(worst <= 2.0 * 720.0 + 16.0 * step);
    // the exhaust's centre 12 degrees in: within the rate's time and two turns, floating or not
    v.spec.set("exCentre", 98.0);
    v.lab.call<void>("apply", v.spec.data(), 0);
    const double law = 12.0 / kEventRate * omega * 57.2957795;
    double turned = 0.0;
    for (; turned <= law + 2.0 * 720.0 + 16.0 * step && (v.lab.get("lobesMoving") != 0.0 || !taken()); turned += step)
        tick();
    INFO(turned / 720.0 << " cycles, the law's " << law / 720.0);
    CHECK(taken());
    CHECK(v.lab.get("lobesMoving") == 0.0);
    CHECK(turned >= law - 16.0 * step);
}

namespace
{
    // The float speed (crank rad/s) worked in double precision from a built cam's own p, k and span: the closed form of
    // cam.fm's curve, its second difference as float.fm takes it (720 steps)
    double floatSpeedOf(Obj& cam, double rate, double preload, double mass)
    {
        const double p = cam.get("p");
        const double k = cam.get("k");
        const double span = cam.get("span");
        const double lift = cam.get("lift");
        const double pi = 3.14159265358979323846;
        const auto lift01 = [&](double u) {
            const double s = std::sin(pi * u);
            return s <= 0.0 ? 0.0 : std::pow(s, p) * std::expm1(-k * k * s * s) / std::expm1(-k * k);
        };
        const int n = 720;
        const double h = span / n * pi / 180.0;
        double best = 1.0e12;
        for (int i = 1; i < n; ++i)
        {
            const double l1 = lift01(double(i) / n);
            const double acc = lift * (lift01(double(i + 1) / n) - 2.0 * l1 + lift01(double(i - 1) / n)) / (h * h);
            if (acc < 0.0)
                best = std::min(best, (preload + rate * lift * l1) / (mass * -acc));
        }
        return std::sqrt(best);
    }
} // namespace

TEST_CASE("float: a cam with long ramps floats where its curve says, not where its rounding does", "[valvetrain][float]")
{
    // The 1.8 L roadster's cams, springs and valves (content/builds/archetypes/twin-cam-roadster-18.json), the seat's
    // duration pulled out over the same 1 mm duration, past what the ramp can make (reached 0 from about 253 degrees):
    // the intake's float speed fell from 6321 rpm to 5151 between 253 and 254 degrees and the engine made nothing at
    // 5950 (docs/handoffs/s1-seat-duration.md)
    struct Ask
    {
        const char* name;
        float durSeat, dur1mm, lift, fat, valve;
    };
    const Ask asks[] = {
        {"as shipped", 240.0f, 204.0f, 0.0086f, 0.5f, 0.031f},
        {"a soft ramp", 252.0f, 204.0f, 0.0086f, 0.5f, 0.031f},
        {"the last the ramp makes", 253.0f, 204.0f, 0.0086f, 0.5f, 0.031f},
        {"just past it", 254.0f, 204.0f, 0.0086f, 0.5f, 0.031f},
        {"the seat's x 1.1", 264.0f, 204.0f, 0.0086f, 0.5f, 0.031f},
        {"far past it", 300.0f, 204.0f, 0.0086f, 0.5f, 0.031f},
        {"the exhaust's, past it", 255.0f, 200.0f, 0.0083f, 0.5f, 0.026f},
        {"a pointed lobe", 264.0f, 180.0f, 0.0086f, 0.0f, 0.031f},
        {"a fat lobe", 264.0f, 204.0f, 0.0086f, 1.0f, 0.031f},
        {"a high lift", 264.0f, 204.0f, 0.0140f, 0.5f, 0.031f},
    };
    // the ramp's factor itself, 1 - exp(-k^2 s^2), from the solver's floor up through the change to the exponential
    Obj shape(labProgram(), "CamShape");
    auto* ramp = shape.fn<float(void*, float, float)>("ramp");
    double worst = 0.0;
    for (const float k : {0.0498f, 0.1f, 0.2f, 0.35f, 0.4999f})
        for (int i = 1; i <= 50; ++i)
        {
            const float s = 0.02f * static_cast<float>(i);
            const double should = -std::expm1(-double(k) * k * s * s);
            worst = std::max(worst, std::fabs(ramp(shape.data(), s, k) - should) / should);
        }
    std::printf("[valvetrain] the soft ramp's factor: within %.1e of 1 - exp(-x)\n", worst);
    CHECK(worst < 3e-6);
    Obj flt(labProgram(), "ValveFloat");
    auto* speedFor = flt.fn<float(void*, void*, float, float, float, int)>("speedFor");
    const float rate = 25900.0f;
    const float preload = 162.0f;
    for (const Ask& a : asks)
    {
        Obj cam(labProgram(), "CamShape");
        cam.call<void>("request", a.durSeat, a.dur1mm, a.lift, 470.0f, a.fat);
        cam.call<void>("build");
        const float mass = static_cast<float>(flt.call<float>("massOf", a.valve, 0.0f, 2));
        const double is = speedFor(flt.data(), cam.data(), rate, preload, mass, 2);
        const double should = floatSpeedOf(cam, rate, preload, mass);
        const CamMeasured m = measure(cam);
        std::printf("[valvetrain] %-24s %3.0f/%3.0f: k %.3f reached %.0f, made %.1f/%.1f, floats at %.0f rpm (its curve: %.0f)\n",
                    a.name, a.durSeat, a.dur1mm, cam.get("k"), cam.get("reached"), m.durSeat, m.dur1mm, is * 9.5492966,
                    should * 9.5492966);
        INFO(a.name << ": floats at " << is * 9.5492966 << " rpm, its curve at " << should * 9.5492966);
        CHECK(is == Catch::Approx(should).epsilon(0.02));
        // the lift is sound whether or not the 1 mm duration could be made: the seat's as asked, the peak the lift
        CHECK(std::fabs(m.durSeat - a.durSeat) <= 1.0f);
        CHECK(cam.fn<float(void*, float)>("lift01")(cam.data(), static_cast<float>(0.5 * cam.get("span"))) ==
              Catch::Approx(1.0).margin(3e-6));
        CHECK(m.minLift >= 0.0f);
    }
}

TEST_CASE("cam generator: asked for more than its ramp can make, the lobe is the nearest one, not a step", "[valvetrain][cam]")
{
    // The share of the seat's duration a ramp makes at 1 mm rises to a peak and falls again: the solver ran past it, and
    // the roadster's 240 degree cam went from 222.5 at 1 mm, floating at 5337 rpm, to 218.1 and 2603 when asked for 223
    // (docs/handoffs/s1-seat-duration.md)
    Obj flt(labProgram(), "ValveFloat");
    auto* speedFor = flt.fn<float(void*, void*, float, float, float, int)>("speedFor");
    const float mass = static_cast<float>(flt.call<float>("massOf", 0.031f, 0.0f, 2));
    struct Made
    {
        double dur1mm, floats, k, reached;
    };
    const auto made = [&](float durSeat, float dur1mm, float fat) {
        Obj cam(labProgram(), "CamShape");
        cam.call<void>("request", durSeat, dur1mm, 0.0086f, 470.0f, fat);
        cam.call<void>("build");
        const CamMeasured m = measure(cam);
        CHECK(std::fabs(m.durSeat - durSeat) <= 1.0f);
        return Made{m.dur1mm, 9.5492966 * speedFor(flt.data(), cam.data(), 25900.0f, 162.0f, mass, 2), cam.get("k"),
                    cam.get("reached")};
    };
    // across the edge, a quarter of a degree at a time: the made duration never falls, the float speed never jumps
    Made last = made(240.0f, 221.0f, 0.5f);
    for (int i = 1; i <= 20; ++i)
    {
        const float ask = 221.0f + 0.25f * static_cast<float>(i);
        const Made now = made(240.0f, ask, 0.5f);
        INFO("240/" << ask << ": made " << now.dur1mm << ", k " << now.k << ", floats at " << now.floats);
        CHECK(now.dur1mm >= last.dur1mm - 0.02);
        CHECK(now.dur1mm <= ask + 0.02);
        CHECK(now.floats > 0.93 * last.floats);
        last = now;
    }
    std::printf("[valvetrain] 240 at the seat, 226 asked at 1 mm: made %.2f, k %.2f, floats at %.0f rpm\n", last.dur1mm, last.k,
                last.floats);
    CHECK(last.reached == 0.0);
    CHECK(last.dur1mm > 222.5);
    // under the peak but where the bisection had missed it (a pointed lobe): made as asked
    const Made pointed = made(240.0f, 209.0f, 0.0f);
    CHECK(pointed.reached == 1.0);
    CHECK(pointed.dur1mm == Catch::Approx(209.0).margin(0.1));
}

namespace
{
    // The lab's per-sample work for a V8 (each cylinder's two areas, the control every 16 samples), in a loop of the
    // program's own, beside the reference's (cylinder.fm, areaAt on its table): what the lab adds to a sample. Its
    // run is [[clang::nonblocking]], so FMinus proves the lab's per-sample and control path allocate nothing.
    const char* kBench = R"(
#include "core/cylinder.fm"
module LabBench
{
    ValveLab lab;
    Cylinder cy[8];
    float ang[16];

    float run(int n, float omega) [[clang::nonblocking]]
    {
        float theta = 0.0f;
        float acc = 0.0f;
        const float dDeg = omega / 96000.0f * 57.2957795f;
        for (int i = 0; i < n; ++i)
        {
            theta += dDeg;
            if (theta >= 720.0f)
                theta -= 720.0f;
            for (int c = 0; c < 8; ++c)
            {
                float a = theta + 90.0f * (float)c;
                if (a >= 720.0f)
                    a -= 720.0f;
                ang[c] = a;
                acc += lab.areaIn(c, a) + lab.areaEx(c, a);
            }
            if ((i & 15) == 0)
                lab.control(16.0f / 96000.0f, omega, omega, 680.0f, 0.5f, 300000.0f, 363.0f, ang, -1.0f, -1.0f, -1.0f);
        }
        return acc;
    }

    float runRef(int n, float omega) [[clang::nonblocking]]
    {
        float theta = 0.0f;
        float acc = 0.0f;
        const float dDeg = omega / 96000.0f * 57.2957795f;
        for (int i = 0; i < n; ++i)
        {
            theta += dDeg;
            if (theta >= 720.0f)
                theta -= 720.0f;
            for (int c = 0; c < 8; ++c)
            {
                float a = theta + 90.0f * (float)c;
                if (a >= 720.0f)
                    a -= 720.0f;
                ang[c] = a;
                acc += cy[c].aI * cy[c].areaAt(a, cy[c].ivo, cy[c].idur) + cy[c].aE * cy[c].areaAt(a, cy[c].evo, cy[c].edur);
            }
        }
        return acc;
    }
};
)";
} // namespace

TEST_CASE("cost: what the lab adds to a sample of a V8, against the reference's areas", "[valvetrain][cost]")
{
    tee::Program& prog = tee::test::lab::program("valvetrain/lab.fm", kBench);
    Obj spec(prog, "ValveSpec");
    spec.defaults();
    spec.set("inPhaseRange", 40.0);
    spec.set("exPhaseRange", 30.0);
    spec.set("stages", 1);
    Obj bench(prog, "LabBench");
    for (int c = 0; c < 8; ++c)
    {
        const std::string cy = "cy[" + std::to_string(c) + "].";
        bench.set(cy + "cyc", 720.0);
        bench.set(cy + "ivo", 359.0);
        bench.set(cy + "idur", 250.0);
        bench.set(cy + "evo", 109.0);
        bench.set(cy + "edur", 250.0);
        bench.set(cy + "aI", 0.001);
        bench.set(cy + "aE", 0.001);
    }
    std::string errors;
    auto* labSetup = prog.function<void(void*, float, int, float)>("ValveLab::setup", errors);
    auto* labReset = prog.function<void(void*)>("ValveLab::reset", errors);
    auto* labApply = prog.function<void(void*, void*, int)>("ValveLab::apply", errors);
    REQUIRE(labApply != nullptr);
    tee::Schema::Handle h;
    REQUIRE(bench.schema->find("lab", h, errors));
    void* lab = static_cast<unsigned char*>(bench.data()) + h.offset;
    labSetup(lab, 0.1016f, 8, 720.0f);
    labReset(lab);
    labApply(lab, spec.data(), 1);
    auto* run = bench.fn<float(void*, int, float)>("run");
    auto* runRef = bench.fn<float(void*, int, float)>("runRef");
    const int n = 96000;
    auto time = [&](auto* f) {
        double best = 1e30;
        for (int r = 0; r < 5; ++r)
        {
            const auto t0 = std::chrono::steady_clock::now();
            volatile float sink = f(bench.data(), n, 600.0f);
            (void)sink;
            const auto t1 = std::chrono::steady_clock::now();
            best = std::min(best, std::chrono::duration<double, std::nano>(t1 - t0).count() / n);
        }
        return best;
    };
    const double lab8 = time(run);
    const double ref8 = time(runRef);
    std::printf("[valvetrain] cost a 96 kHz sample, eight cylinders' areas: the lab %.1f ns, the reference's %.1f ns: "
                "%.1f ns more\n", lab8, ref8, lab8 - ref8);
    // card E's share is 0.05 R; R is some 3400 ns here (tee-bench, the V8): 170 ns. A loose bound, the machine shared
    CHECK(lab8 - ref8 < 170.0);
}

TEST_CASE("the cam presets: every field is the lab's, in its range, and every cam they ask for is made", "[valvetrain][content]")
{
    namespace fs = std::filesystem;
    const fs::path dir = fs::path(TEE_SOURCE_DIR) / "content" / "builds" / "cams";
    int files = 0;
    for (const auto& entry : fs::directory_iterator(dir))
    {
        if (entry.path().extension() != ".json")
            continue;
        files += 1;
        std::ifstream in(entry.path());
        const std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        const auto at = text.find("\"valve\"");
        REQUIRE(at != std::string::npos);
        const std::string body = text.substr(at, text.find('}', at) - at);
        V8Lab v;
        const std::regex pair("\"(\\w+)\"\\s*:\\s*(\"[^\"]*\"|[-0-9.eE]+)");
        for (auto it = std::sregex_iterator(body.begin(), body.end(), pair); it != std::sregex_iterator(); ++it)
        {
            const std::string key = (*it)[1];
            std::string value = (*it)[2];
            INFO(entry.path().filename().string() << ": " << key << " = " << value);
            tee::Schema::Handle h;
            std::string error;
            REQUIRE(v.spec.schema->find(key, h, error));
            double x = 0.0;
            if (value.front() == '"')
            {
                value = value.substr(1, value.size() - 2);
                const auto* choices = h.node->attribute("ui::choices");
                REQUIRE(choices != nullptr);
                const auto* range = h.node->attribute("fminus::range");
                int found = -1;
                for (std::size_t i = 0; i < choices->arguments.size(); ++i)
                    if (choices->arguments[i].text == value)
                        found = static_cast<int>(i);
                REQUIRE(found >= 0);
                x = range->arguments[0].number + found;
            }
            else
                x = std::stod(value);
            const auto* range = h.node->attribute("fminus::range");
            REQUIRE(range != nullptr);
            CHECK(x >= range->arguments[0].number);
            CHECK(x <= range->arguments[1].number);
            v.spec.set(key, x);
        }
        v.start();
        INFO(entry.path().filename().string());
        CHECK(v.lab.get("cam[0].reached") == 1.0);
        CHECK(v.lab.get("cam[2].reached") == 1.0);
        if (v.spec.get("stages") == 1.0)
        {
            CHECK(v.lab.get("cam[1].reached") == 1.0);
            CHECK(v.lab.get("cam[3].reached") == 1.0);
        }
    }
    CHECK(files >= 9);
}

TEST_CASE("a cam edited while the engine floats: no cylinder's area jumps", "[valvetrain][float][stages]")
{
    // The new table was judged shut before its bounce was made (47 % of the peak area in one tick), and the bounce took the
    // edited cam's float speed at once (59 %). Each cylinder's area just after a tick against just before it, at one angle
    double moved = 0.0;
    double stayed = 0.0;
    for (int phase = 0; phase < 12; ++phase)
    {
        V8Lab v;
        v.spec.set("springRate", 52540.0);
        v.spec.set("springPreload", 534.0);
        v.start();
        v.theta = 7.0f * static_cast<float>(phase);
        auto* control =
            v.lab.fn<void(void*, float, float, float, float, float, float, float, float*, float, float, float)>("control");
        auto* area = v.lab.fn<float(void*, int, float)>("areaIn");
        const float omega = 620.0f + 20.0f * static_cast<float>(phase);
        const float dt = 16.0f / 96000.0f;
        const double peak = v.lab.get("tab[0].peak");
        const auto uses = [&](int c) { return v.lab.get("useIn[" + std::to_string(c) + "]"); };
        for (const auto& [seat, one] : {std::pair{222.0, 206.0}, std::pair{250.0, 206.0}, std::pair{222.0, 206.0},
                                        std::pair{262.0, 234.0}, std::pair{218.0, 202.0}, std::pair{250.0, 224.0}})
        {
            v.spec.set("inDurSeat", seat);
            v.spec.set("inDur1mm", one);
            v.lab.call<void>("apply", v.spec.data(), 0);
            for (int i = 0; i < 160; ++i)
            {
                v.theta = std::fmod(v.theta + omega * dt * 57.2957795f, 720.0f);
                v.angles();
                double before[8];
                double table[8];
                for (int c = 0; c < 8; ++c)
                {
                    before[c] = area(v.lab.data(), c, v.ang[static_cast<std::size_t>(c)]);
                    table[c] = uses(c);
                }
                control(v.lab.data(), dt, omega, omega, 900.0f, 1.0f, 400000.0f, 363.0f, v.ang.data(), -1.0f, -1.0f, -1.0f);
                for (int c = 0; c < 8; ++c)
                {
                    const double step = std::fabs(area(v.lab.data(), c, v.ang[static_cast<std::size_t>(c)]) - before[c]) / peak;
                    double& worst = uses(c) != table[c] ? moved : stayed;
                    worst = std::max(worst, step);
                }
            }
        }
    }
    std::printf("[valvetrain] a cam edited while floating: a cylinder's area steps %.1f %% of its peak where it changes tables, %.1f %% where it "
                "stays\n", 100.0 * moved, 100.0 * stayed);
    CHECK(moved > 0.0);
    CHECK(moved < 0.035);
    CHECK(stayed < 0.07);
}

TEST_CASE("a floating valve's lift is the one that has its bounce's area", "[valvetrain][float]")
{
    V8Lab v;
    v.spec.set("springRate", 52540.0);
    v.spec.set("springPreload", 534.0);
    v.start();
    auto* control = v.lab.fn<void(void*, float, float, float, float, float, float, float, float*, float, float, float)>("control");
    auto* lift = v.lab.fn<float(void*, int, float)>("liftAt");
    auto* area = v.lab.fn<float(void*, int, float)>("areaIn");
    Obj head(labProgram(), "Head");
    head.call<void>("setup", 2, 0.1016f, 0.0f, 0.0f, static_cast<float>(v.spec.get("portIn")), static_cast<float>(v.spec.get("portEx")));
    auto* headArea = head.fn<float(void*, float)>("areaIn");
    for (int i = 0; i < 4; ++i)
        control(v.lab.data(), 16.0f / 96000.0f, 300.0f, 300.0f, 900.0f, 1.0f, 400000.0f, 363.0f, v.ang.data(), -1.0f, -1.0f, -1.0f);
    const float omega = static_cast<float>(1.1 * v.lab.get("flt.omegaIn"));
    for (int i = 0; i < 100; ++i)
        control(v.lab.data(), 16.0f / 96000.0f, omega, omega, 900.0f, 1.0f, 400000.0f, 363.0f, v.ang.data(), -1.0f, -1.0f, -1.0f);
    REQUIRE(v.lab.get("floating") == 1.0);
    const double end = v.lab.get("tab[0].openNow") + v.lab.get("tab[0].span");
    const double tail = v.lab.get("tab[0].tailDeg");
    REQUIRE(tail > 30.0);
    for (double s = 1.0; s < tail; s += 1.0)
    {
        const float a = static_cast<float>(std::fmod(end + s, 720.0));
        INFO(s << " degrees after the event: " << 1000.0 * lift(v.lab.data(), 0, a) << " mm");
        CHECK(headArea(head.data(), lift(v.lab.data(), 0, a)) ==
              Catch::Approx(area(v.lab.data(), 0, a)).epsilon(0.0005).margin(1e-5 * v.lab.get("tab[0].peak")));
    }
    // after it the valve leaks, and stands on its seat
    const float after = static_cast<float>(std::fmod(end + tail + 5.0, 720.0));
    CHECK(area(v.lab.data(), 0, after) > 0.0f);
    CHECK(lift(v.lab.data(), 0, after) == 0.0f);
}

TEST_CASE("a valve set free, back on its cam, and free again is free the second time", "[valvetrain][cam]")
{
    // The roadster's cam, 240 at the seat about 470, and the free valve's defaults, 350 to 590, are the same lift, length and
    // middle: only the kind tells them apart, and it was written before it was asked
    Obj cam(labProgram(), "CamShape");
    for (int turn = 0; turn < 3; ++turn)
    {
        INFO("turn " << turn);
        cam.call<void>("request", 240.0f, 204.0f, 0.0086f, 470.0f, 0.5f);
        CHECK(cam.get("changed") == 1.0);
        cam.call<void>("build");
        CHECK(cam.get("span") > 270.0);
        cam.call<void>("requestFree", 350.0f, 590.0f, 0.0086f, 40.0f);
        CHECK(cam.get("changed") == 1.0);
        cam.call<void>("build");
        CHECK(cam.get("span") == Catch::Approx(240.0).margin(0.01));
        // asked again for what it is: nothing to build
        cam.call<void>("requestFree", 350.0f, 590.0f, 0.0086f, 40.0f);
        CHECK(cam.get("changed") == 0.0);
    }
}

TEST_CASE("float: the bounce is on the valve that floats, though the other stops as it starts", "[valvetrain][float]")
{
    // The tails were made again when the lobes' severities had moved by their sum: an edit that swaps a floating intake's lobe
    // with the exhaust's (valves of one size) left the bounce on the intake
    V8Lab v;
    const auto lobes = [&](bool intakeFloats) {
        for (const auto& [side, sharp] : {std::pair{std::string("in"), intakeFloats}, std::pair{std::string("ex"), !intakeFloats}})
        {
            v.spec.set(side + "DurSeat", sharp ? 224.0 : 285.0);
            v.spec.set(side + "Dur1mm", sharp ? 208.0 : 247.0);
            v.spec.set(side + "Lift", 0.0100);
        }
    };
    v.spec.set("springRate", 60000.0);
    v.spec.set("springPreload", 500.0);
    v.spec.set("dIn", 0.045);
    v.spec.set("dEx", 0.045);
    lobes(true);
    v.start();
    auto* control = v.lab.fn<void(void*, float, float, float, float, float, float, float, float*, float, float, float)>("control");
    const float omega = 610.0f;
    const auto run = [&] {
        for (int i = 0; i < 400; ++i)
        {
            v.theta = std::fmod(v.theta + omega * 16.0f / 96000.0f * 57.2957795f, 720.0f);
            v.angles();
            control(v.lab.data(), 16.0f / 96000.0f, omega, omega, 900.0f, 1.0f, 400000.0f, 363.0f, v.ang.data(), -1.0f, -1.0f, -1.0f);
        }
    };
    for (const bool intakeFloats : {true, false, true})
    {
        lobes(intakeFloats);
        // (the swap in one step, as an engine standing still takes it: on a running one it comes at a rate since 30 Dec,
        // lobes.fm, for the shorter exhaust opens later and the longer intake closes later. The fault was of one step)
        v.lab.set("haveLobes", 0);
        v.lab.call<void>("apply", v.spec.data(), 0);
        run();
        INFO((intakeFloats ? "the intake" : "the exhaust") << " floats: severities " << v.lab.get("flt.sevIn") << ", " << v.lab.get("flt.sevEx"));
        REQUIRE((v.lab.get("flt.sevIn") > 0.1) == intakeFloats);
        REQUIRE((v.lab.get("flt.sevEx") > 0.1) == !intakeFloats);
        for (int c = 0; c < 8; ++c)
        {
            const auto tail = [&](const char* use) {
                return v.lab.get("tab[" + std::to_string(static_cast<int>(v.lab.get(use + std::to_string(c) + "]"))) + "].tailDeg");
            };
            CHECK((tail("useIn[") > 0.0) == intakeFloats);
            CHECK((tail("useEx[") > 0.0) == !intakeFloats);
        }
    }
}

TEST_CASE("float: a free valve has no cam to leave: the cam's spring does not float it", "[valvetrain][float]")
{
    // On the 1.8 L roadster's spring a free intake was floated from 1894 rpm and the engine made -27 N m at 3000
    for (const bool intake : {true, false})
    {
        V8Lab v;
        v.spec.set("springRate", 25900.0);
        v.spec.set("springPreload", 162.0);
        v.spec.set(intake ? "inKind" : "exKind", 1);
        v.start();
        auto* control =
            v.lab.fn<void(void*, float, float, float, float, float, float, float, float*, float, float, float)>("control");
        for (int i = 0; i < 100; ++i)
            control(v.lab.data(), 16.0f / 96000.0f, 900.0f, 900.0f, 900.0f, 1.0f, 400000.0f, 363.0f, v.ang.data(), -1.0f, -1.0f, -1.0f);
        INFO((intake ? "a free intake" : "a free exhaust"));
        CHECK(v.lab.get(intake ? "flt.omegaIn" : "flt.omegaEx") == 0.0);
        CHECK(v.lab.get(intake ? "tab[0].tailDeg" : "tab[2].tailDeg") == 0.0);
        // the other valve is on its cam, and floats as before
        CHECK(v.lab.get(intake ? "flt.omegaEx" : "flt.omegaIn") > 0.0);
        CHECK(v.lab.get(intake ? "tab[2].tailDeg" : "tab[0].tailDeg") > 0.0);
    }
}

TEST_CASE("cam generator: the greatest 1 mm duration is found however sharp the ramp that makes it", "[valvetrain][cam]")
{
    // Where the share peaks goes with the lobe: k = 9 for the roadster's, 27 for a high fat one. The most each can make,
    // from the law in double precision, a fine look over the solver's whole range
    struct Lobe
    {
        double lift, fat;
    };
    for (const Lobe& lobe : {Lobe{0.0086, 0.5}, Lobe{0.0140, 0.5}, Lobe{0.0086, 0.7}, Lobe{0.0140, 0.7}, Lobe{0.0140, 0.8}})
    {
        const double p = 2.0 - 1.5 * lobe.fat;
        const auto width = [&](double h, double k) {
            double lo = 0.0;
            double hi = 0.5;
            for (int i = 0; i < 50; ++i)
            {
                const double u = 0.5 * (lo + hi);
                const double s = std::sin(3.14159265358979323846 * u);
                (std::pow(s, p) * std::expm1(-k * k * s * s) / std::expm1(-k * k) < h / lobe.lift ? lo : hi) = u;
            }
            return 1.0 - 2.0 * lo;
        };
        double most = 0.0;
        double at = 0.0;
        for (double x = 0.0; x <= 4.0; x += 0.01)
        {
            const double share = width(0.001, std::exp(x)) / width(0.0001524, std::exp(x));
            if (share > most)
            {
                most = share;
                at = std::exp(x);
            }
        }
        Obj cam(labProgram(), "CamShape");
        cam.call<void>("request", 240.0f, 240.0f, static_cast<float>(lobe.lift), 470.0f, static_cast<float>(lobe.fat));
        cam.call<void>("build");
        const CamMeasured m = measure(cam);
        INFO(1000.0 * lobe.lift << " mm, fatness " << lobe.fat << ": made " << m.dur1mm << " at k " << cam.get("k")
                                << ", the most " << 240.0 * most << " at " << at);
        CHECK(m.dur1mm == Catch::Approx(240.0 * most).margin(0.05));
    }
}

TEST_CASE("the 1 mm duration shown under continuous lift: the live event's length by the full lobe's share", "[valvetrain][cam]")
{
    // An estimate, and long: the live lobe is lower too, so less of it is over 1 mm (docs/handoffs/s1-seat-duration.md)
    V8Lab v;
    v.spec.set("liftControl", 1);
    v.start();
    auto* control = v.lab.fn<void(void*, float, float, float, float, float, float, float, float*, float, float, float)>("control");
    auto* live = v.lab.fn<float(void*, float)>("liftLive");
    const auto at = [&](float command) {
        for (int i = 0; i < 50; ++i)
            control(v.lab.data(), 16.0f / 96000.0f, 300.0f, 300.0f, 700.0f, 1.0f, 400000.0f, 363.0f, v.ang.data(), -1.0f, -1.0f, command);
        int over = 0;
        for (int i = 0; i < 7200; ++i)
            over += live(v.lab.data(), 0.1f * static_cast<float>(i)) >= 0.001f ? 1 : 0;
        return 0.1 * over;
    };
    // the default lobe, 231/212: full lift, the lobe itself
    CHECK(at(1.0f) == Catch::Approx(212.0).margin(0.3));
    CHECK(v.lab.get("showIn1mm") == Catch::Approx(212.0).margin(0.1));
    // half the command: its event is 0.745 as long and 5.75 mm high, over 1 mm for 149.9; the figure says 157.9
    CHECK(at(0.5f) == Catch::Approx(149.9).margin(0.3));
    CHECK(v.lab.get("showIn1mm") == Catch::Approx(212.0 * v.lab.get("inLive.span") / v.lab.get("cam[0].span")).margin(0.1));
    CHECK(v.lab.get("showIn1mm") == Catch::Approx(157.9).margin(0.3));
    // the exhaust has no such control: its own lobe's
    CHECK(v.lab.get("showEx1mm") == Catch::Approx(212.0).margin(0.1));
}

namespace
{
    // A lab on the turn: its ticks at a held speed (rad/s), warm, the oil's pressure and the lift command as said
    struct Turning
    {
        V8Lab v;
        float pOil = 400000.0f;     // (stage B in; 0: stage A)
        float lift = -1.0f;

        void run(float omega, int ticks)
        {
            auto* control =
                v.lab.fn<void(void*, float, float, float, float, float, float, float, float*, float, float, float)>("control");
            for (int i = 0; i < ticks; ++i)
            {
                v.theta = std::fmod(v.theta + omega * 16.0f / 96000.0f * 57.2957795f, 720.0f);
                v.angles();
                control(v.lab.data(), 16.0f / 96000.0f, omega, omega, 900.0f, 1.0f, pOil, 363.0f, v.ang.data(), -1.0f, -1.0f, lift);
            }
        }

        void apply() { v.lab.call<void>("apply", v.spec.data(), 0); }

        void lobe(const std::string& side, const std::string& stage, bool sharp)
        {
            v.spec.set(side + "DurSeat" + stage, sharp ? 224.0 : 285.0);
            v.spec.set(side + "Dur1mm" + stage, sharp ? 208.0 : 247.0);
            v.spec.set(side + "Lift" + stage, 0.0100);
        }

        Turning()
        {
            v.spec.set("stages", 1);
            v.spec.set("stageSpeed", 200.0);
            v.spec.set("springRate", 60000.0);
            v.spec.set("springPreload", 500.0);
            for (const char* side : {"in", "ex"})
                for (const char* stage : {"", "B"})
                    lobe(side, stage, false);
        }
    };
} // namespace

TEST_CASE("two stages: the second lobe dragged into float and out while the engine runs on it", "[valvetrain][float][stages]")
{
    for (const std::string side : {"in", "ex"})
    {
        Turning t;
        t.v.start();
        const std::string sev = side == "in" ? "flt.sevIn" : "flt.sevEx";
        t.run(620.0f, 400);
        INFO(side);
        CHECK(t.v.lab.get(sev) == 0.0);
        for (int turn = 0; turn < 2; ++turn)
        {
            // (61 degrees at the seat, 30.5 at each end: until 30 Dec 400 ticks were enough for either way; since, the
            // intake's closing and the exhaust's opening come at a rate, lobes.fm)
            const int law = static_cast<int>(30.5 / kEventRate * 6000.0);
            t.lobe(side, "B", true);
            t.apply();
            t.run(620.0f, 400);
            CHECK(t.v.lab.get("lobesMoving") == 1.0);     // (the second stage's events count as the first's do)
            t.run(620.0f, law);
            CHECK(t.v.lab.get(sev) > 0.1);
            // the clatter is of the valve that floats, whichever it is
            CHECK(t.v.lab.get("clatter") == Catch::Approx(t.v.lab.get(sev)).epsilon(1e-6));
            t.lobe(side, "B", false);
            t.apply();
            t.run(620.0f, 400);
            t.run(620.0f, law);
            CHECK(t.v.lab.get(sev) == 0.0);
        }
    }
}

TEST_CASE("two stages: a valve set free while the engine runs is free on the second lobe too", "[valvetrain][stages]")
{
    Turning t;
    t.v.spec.set("freeFlank", 33.0);
    t.v.start();
    t.run(300.0f, 400);
    CHECK(t.v.lab.get("useIn[0]") == 10.0 * t.v.lab.get("front[1]") + 1.0);
    // (since 30 Dec the valve given another kind begins with the events it had, and they travel at a rate, lobes.fm: 400
    // ticks were enough before. Asked here once they are there, which 6 s are enough for)
    const auto there = [&] {
        for (int i = 0; i < 90 && t.v.lab.get("lobesMoving") != 0.0; ++i)
            t.run(300.0f, 400);
        CHECK(t.v.lab.get("lobesMoving") == 0.0);
        t.run(300.0f, 400);
    };
    for (const char* kind : {"inKind", "exKind"})
    {
        t.v.spec.set(kind, 1);
        t.apply();
        there();
        const std::string mine = std::string(kind) == "inKind" ? "useIn[" : "useEx[";
        const std::string cam = std::string(kind) == "inKind" ? "cam[1]" : "cam[3]";
        for (int c = 0; c < 8; ++c)
            CHECK(t.v.lab.get("tab[" + std::to_string(static_cast<int>(t.v.lab.get(mine + std::to_string(c) + "]"))) + "].span") ==
                  Catch::Approx(240.0).margin(0.01));
        CHECK(t.v.lab.get(cam + ".flank") == 33.0);
        t.v.spec.set(kind, 0);
        t.apply();
        there();
        CHECK(t.v.lab.get(cam + ".kind") == 0.0);
    }
}

TEST_CASE("two stages: one lobe in both floats at one speed in both, each valve by its own mass", "[valvetrain][float][stages]")
{
    Turning t;
    t.v.start();
    t.run(300.0f, 50);
    CHECK(t.v.lab.get("flt.omega[0]") > 0.0);
    CHECK(t.v.lab.get("flt.omega[1]") == t.v.lab.get("flt.omega[0]"));
    CHECK(t.v.lab.get("flt.omega[3]") == t.v.lab.get("flt.omega[2]"));
    CHECK(t.v.lab.get("flt.omega[2]") > t.v.lab.get("flt.omega[0]"));     // (the same lobe on a smaller, lighter valve)
}

TEST_CASE("two stages: the exhaust floats by its own stage under continuous lift", "[valvetrain][float][stages]")
{
    Turning t;
    t.v.spec.set("liftControl", 1);
    t.lift = 1.0f;
    t.lobe("ex", "B", true);
    t.v.start();
    t.run(620.0f, 400);
    CHECK(t.v.lab.get("flt.omegaEx") == t.v.lab.get("flt.omega[3]"));
    CHECK(t.v.lab.get("flt.omega[3]") < t.v.lab.get("flt.omega[2]"));
    CHECK(t.v.lab.get("flt.sevEx") > 0.0);
}

TEST_CASE("float: the flag stands while any one cylinder is on the floating lobe, the last as the first", "[valvetrain][float][stages]")
{
    // The change starts at each eighth of the cycle, so that each cylinder is once the last to leave stage A
    int alone = 0;
    for (int start = 0; start < 8; ++start)
    {
        Turning t;
        t.lobe("in", "", true);
        t.pOil = 0.0f;
        t.v.theta = 90.0f * static_cast<float>(start);
        t.v.start();
        t.run(620.0f, 400);
        REQUIRE(t.v.lab.get("floating") == 1.0);
        t.pOil = 400000.0f;
        for (int i = 0; i < 200; ++i)
        {
            t.run(620.0f, 1);
            int left = 0;
            int last = 0;
            for (int c = 0; c < 8; ++c)
                if (static_cast<int>(t.v.lab.get("useIn[" + std::to_string(c) + "]")) % 10 == 0)
                {
                    left += 1;
                    last = c;
                }
            CHECK((t.v.lab.get("floating") == 1.0) == (left > 0));
            if (left == 1)
                alone |= 1 << last;
        }
    }
    CHECK(alone == 255);
}

TEST_CASE("float: far past its speed a valve comes back to its cam as soon as it may", "[valvetrain][float]")
{
    // The severity counts to 1, where the bounce has long been at its most, so a cure is not waited for: 80 ticks, 13 ms
    V8Lab v;
    v.spec.set("springRate", 52540.0);
    v.spec.set("springPreload", 534.0);
    v.start();
    auto* control = v.lab.fn<void(void*, float, float, float, float, float, float, float, float*, float, float, float)>("control");
    const auto run = [&](float omega, int ticks) {
        for (int i = 0; i < ticks; ++i)
            control(v.lab.data(), 16.0f / 96000.0f, omega, omega, 900.0f, 1.0f, 400000.0f, 363.0f, v.ang.data(), -1.0f, -1.0f, -1.0f);
    };
    run(300.0f, 4);
    run(static_cast<float>(3.0 * v.lab.get("flt.omegaIn")), 1000);
    CHECK(v.lab.get("flt.sevIn") == 1.0);
    run(300.0f, 82);
    CHECK(v.lab.get("floating") == 0.0);
}

TEST_CASE("float: a free valve is not floated whatever train the other valves have", "[valvetrain][float]")
{
    Obj flt(labProgram(), "ValveFloat");
    auto* speedFor = flt.fn<float(void*, void*, float, float, float, int)>("speedFor");
    Obj cam(labProgram(), "CamShape");
    for (int train = 0; train <= 4; ++train)
    {
        INFO("train " << train);
        cam.call<void>("requestFree", 350.0f, 590.0f, 0.0086f, 40.0f);
        cam.call<void>("build");
        CHECK(speedFor(flt.data(), cam.data(), 25900.0f, 162.0f, 0.1f, train) == 0.0f);
        cam.call<void>("request", 240.0f, 204.0f, 0.0086f, 470.0f, 0.5f);
        cam.call<void>("build");
        CHECK((speedFor(flt.data(), cam.data(), 25900.0f, 162.0f, 0.1f, train) > 0.0f) == (train != 4));   // (4: pneumatic)
    }
}

TEST_CASE("a free valve put back on a cam that states the same numbers is a cam", "[valvetrain][cam]")
{
    // The free valve leaves its length in both durations and a fatness of 1: a cam asked for with those differs by its kind alone
    Obj cam(labProgram(), "CamShape");
    cam.call<void>("requestFree", 350.0f, 590.0f, 0.0086f, 40.0f);
    cam.call<void>("build");
    cam.call<void>("request", 240.0f, 240.0f, 0.0086f, 470.0f, 1.0f);
    CHECK(cam.get("changed") == 1.0);
    CHECK(cam.get("kind") == 0.0);
}

TEST_CASE("a floating valve's lift on the second stage is by that stage's own lobe", "[valvetrain][float][stages]")
{
    Turning t;
    t.lobe("in", "B", true);
    t.v.spec.set("inLiftB", 0.0130);
    t.v.start();
    t.run(620.0f, 400);
    REQUIRE(t.v.lab.get("flt.sevIn") > 0.1);
    const int table = static_cast<int>(t.v.lab.get("useIn[0]"));
    REQUIRE(table % 10 == 1);
    Obj head(labProgram(), "Head");
    head.call<void>("setup", 2, 0.1016f, 0.0f, 0.0f, static_cast<float>(t.v.spec.get("portIn")), static_cast<float>(t.v.spec.get("portEx")));
    auto* headArea = head.fn<float(void*, float)>("areaIn");
    auto* lift = t.v.lab.fn<float(void*, int, float)>("liftAt");
    auto* area = t.v.lab.fn<float(void*, int, float)>("areaIn");
    const std::string tab = "tab[" + std::to_string(table) + "]";
    const double end = t.v.lab.get(tab + ".openNow") + t.v.lab.get(tab + ".span");
    const double tail = t.v.lab.get(tab + ".tailDeg");
    REQUIRE(tail > 20.0);
    for (double s = 1.0; s < tail; s += 1.0)
    {
        const float a = static_cast<float>(std::fmod(end + s, 720.0));
        INFO(s << " degrees after the event");
        CHECK(headArea(head.data(), lift(t.v.lab.data(), table, a)) ==
              Catch::Approx(area(t.v.lab.data(), 0, a)).epsilon(0.0005).margin(1e-5 * t.v.lab.get(tab + ".peak")));
    }
}
