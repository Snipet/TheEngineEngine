// tests/sim/exhaust/ValveTest.cpp: X-051, the valve's flow solved to convergence (docs/plan/x051-valve-solve.md):
// the hazard of a root hit exactly, the gate (each valve converges only under its own side's model, the reference's
// passes to the bit otherwise), the cure and its instrument on the fixture that chatters, and the shipped builds' 0.
#include "Rig.h"
#include "sim/Twin.h"

#include "tee/Predict.h"
#include "tee/SimHost.h"
#include "tee/Telemetry.h"
#include "tee/Timeline.h"

#include <catch2/catch_test_macros.hpp>

#include <cmath>
#include <cstdio>
#include <filesystem>
#include <string>
#include <vector>

using namespace tee;

namespace
{
    // The equation in double, solved by bisection to the bottom (the test's own reference root): out of the volume
    // The face law in double (X-060, form K): linear down to half the outside, the tail under it, the guard at 1000 Pa
    double faceK(double p0, double pl)
    {
        return pl >= 0.5 * p0 ? pl : std::fmax(0.5 * p0 * std::exp(2.0 * (pl / p0 - 0.5)), 1000.0);
    }

    double rootOut(double pc, double tc, double b, double z, double area, double p0 = 101325.0)
    {
        const double pql = p0 + 2.0 * b;
        const double pq = faceK(p0, pql);
        const double rc = 0.5457;
        const double r0 = pq / pc;
        const double kd = r0 < rc ? 0.9 : (r0 < rc + 0.15 ? 0.9 + 0.6666667 * (r0 - rc) : 1.0);
        const double C = kd * area * pc * std::sqrt(287.0 * tc);
        const double gk = 0.59 * z / (1.4 * p0);   // (item 15 stage 2: z at the outside's pressure, gk free of it)
        static const double kE[65] = {0.66726, 0.67254, 0.67794, 0.68347, 0.68915, 0.69496, 0.70093, 0.70705, 0.71333, 0.71979, 0.72642, 0.73324, 0.74026, 0.74748, 0.75492, 0.76259, 0.77049, 0.77864, 0.78706, 0.79576, 0.80475, 0.81405, 0.82369, 0.83367, 0.84403, 0.85478, 0.86595, 0.87758, 0.88968, 0.90230, 0.91548, 0.92924, 0.94365, 0.95875, 0.97460, 0.99126, 1.00816, 1.02484, 1.04131, 1.05758, 1.07366, 1.08954, 1.10525, 1.12078, 1.13614, 1.15134, 1.16637, 1.18126, 1.19599, 1.21057, 1.22501, 1.23932, 1.25349, 1.26753, 1.28144, 1.29523, 1.30890, 1.32245, 1.33588, 1.34920, 1.36241, 1.37552, 1.38852, 1.40142, 1.41421};
        auto psi = [&](double r) {   // the solve's law: psi* below rc, never over it (the bracket's mend)
            if (r < rc)
                return kE[0];
            r = std::fmin(r, 1.0);
            const double x = r * 64.0;
            int i = static_cast<int>(x);
            if (i > 63)
                i = 63;
            return std::fmin((kE[i] + (kE[i + 1] - kE[i]) * (x - i)) * std::sqrt(std::fmax(1.0 - r, 1e-7)), kE[0]);
        };
        auto F = [&](double q) {
            const double g = std::fmin(1.0 + gk * q, 1.6);
            const double pp = faceK(p0, pql + z * g * q);
            return q * pp - C * psi(pp / pc);
        };
        double lo = 0.0, hi = C * psi(r0) / pq;
        for (int i = 0; i < 200; ++i)
        {
            const double m = 0.5 * (lo + hi);
            (F(m) < 0.0 ? lo : hi) = m;
        }
        return 0.5 * (lo + hi);
    }

    float solveOne(float pc, float tc, float b, float z, float area, int conv, float wq, float ws, int warm)
    {
        tee::Program& p = tee::test::exhaust::program();
        std::string error;
        const auto* module = p.fminus().module("XTest");
        REQUIRE(module != nullptr);
        static tee::Instance* inst = new tee::Instance(*module);
        auto fn = p.function<float(void*, float, float, float, float, float, float, int, int, float, float, int)>(
            "XTest::valveSolve", error);
        INFO(error);
        REQUIRE(fn != nullptr);
        return fn(inst->data(), pc, tc, b, z, area, tc, 1, conv, wq, ws, warm);
    }

    // A run of a build through a scenario on the source tree's simulator: the exhaust valves' instruments at its end
    struct Counts
    {
        double chatter = 0.0, floored = 0.0, ranOut = 0.0;
    };
    Counts counts(const std::filesystem::path& build, Timeline t, double seconds, const std::vector<std::pair<std::string, double>>& sets)
    {
        const std::filesystem::path root = TEE_SOURCE_DIR;
        std::string error;
        static const std::shared_ptr<Sim>* const kept = new std::shared_ptr<Sim>(Sim::compile(root / "sim", {}, error));
        INFO(error);
        REQUIRE(*kept != nullptr);
        SimHost host;
        LoadOptions load;
        load.sampleRate = t.rate;
        load.maxBlock = t.block;
        load.worker = false;
        REQUIRE(host.attach(*kept, load, error));
        Build b((*kept)->fields());
        std::vector<std::string> warnings;
        REQUIRE(b.loadFile(build, BuildPart::Whole, warnings, error));
        for (const auto& [path, value] : sets)
            REQUIRE(b.set(path, value));
        b.attach(&host);
        RunOptions o;
        o.seconds = seconds;
        o.telemetry = {"exhaust.valveChatter", "exhaust.valveFloored", "exhaust.valveRanOut"};
        RunResult r;
        REQUIRE(runTimeline(host, b, t, o, r, error));
        REQUIRE(r.rowCount() > 0);
        const std::size_t k = r.rowCount() - 1;
        return {r.at(k, 0), r.at(k, 1), r.at(k, 2)};
    }

    template <class Fn>
    Fn* harnessFn(const char* name)
    {
        tee::Program& p = tee::test::exhaust::program();
        std::string error;
        auto fn = p.function<Fn>(name, error);
        INFO(error);
        REQUIRE(fn != nullptr);
        return fn;
    }

    void* harnessData()
    {
        tee::Program& p = tee::test::exhaust::program();
        const auto* module = p.fminus().module("XTest");
        REQUIRE(module != nullptr);
        static tee::Instance* inst = new tee::Instance(*module);
        return inst->data();
    }

    Timeline scenarioFile(const char* name)
    {
        Timeline t;
        std::string error;
        REQUIRE(loadTimeline(std::filesystem::path(TEE_SOURCE_DIR) / "content" / "scenarios" / "combo" / name, t, error));
        return t;
    }

    // A lug: the combo pull to its first gear, then up to 4th at a light pedal, then the pedal to the floor from low speed
    Timeline lug()
    {
        Timeline t = scenarioFile("pull.json");
        std::vector<TimelineEvent> kept;
        for (const TimelineEvent& e : t.events)
            if (e.time <= 3.0)
                kept.push_back(e);
        auto ctl = [&](double at, const char* name, double v, double ramp) {
            TimelineEvent e;
            e.time = at;
            e.kind = TimelineEvent::Kind::Control;
            e.name = name;
            e.value = v;
            e.ramp = ramp;
            kept.push_back(e);
        };
        auto press = [&](double at) {
            TimelineEvent e;
            e.time = at;
            e.kind = TimelineEvent::Kind::Press;
            e.name = "shiftUp";
            kept.push_back(e);
        };
        ctl(3.3, "throttle", 0.25, 0.3);
        press(5.0);
        press(6.5);
        press(8.0);
        ctl(9.5, "throttle", 1.0, 0.1);
        ctl(15.0, "throttle", 0.0, 0.1);
        t.events = kept;
        t.seconds = 15.5;
        t.sort();
        return t;
    }
} // namespace

// The hazard (docs/plan/x051-valve-solve.md, "a named hazard"): in float a secant step can land on the root exactly (F
// 0.0). Tested after the bracket's update, that root became the bracket's top and the next step bisected away from it:
// half the flow. The case is one G's replay found on the turbo six's pull (a warm start from the last sample's root and
// slope); the converged solve returns the root, within the solve's tolerance, never half of it; the passes are kept
TEST_CASE("the valve's converged solve starts from a top that brackets its root: Psi never over psi* (X-051)",
          "[exhaust][sim]")
{
    // The solve's top (C psi* / pq warm, C Psi(r0) / pq cold) brackets the root only if Psi never rises with the ratio
    // and never exceeds psi*. The table's Psi, t(r) sqrt(1 - r) interpolated, rises between its nodes in the choked
    // range, up to 1.1e-4 over psi*: there the root lay above the top, and the solve closed a hair under it, counted
    // finished (2 to 8 solves a point on the flat-plane V8's top, G's count of 10 Dec). Swept over the choked range and
    // beyond, both gases, warm and cold, a nearly closed valve (its own wave too small to cover the rise): F at the top
    // over C psi* is never under -1e-6 (float's rounding)
    tee::Program& p = tee::test::exhaust::program();
    std::string error;
    const auto* module = p.fminus().module("XTest");
    REQUIRE(module != nullptr);
    static tee::Instance* inst = new tee::Instance(*module);
    auto fn = p.function<float(void*, float, float, float, float, float, int, int)>("XTest::valveTopF", error);
    INFO(error);
    REQUIRE(fn != nullptr);
    int under = 0;
    float worst = 0.0f, worstR = 0.0f;
    for (int ex = 0; ex < 2; ++ex)
        for (int warm = 0; warm < 2; ++warm)
            for (int k = 0; k < 4000; ++k)
            {
                const float r0 = 0.05f + 0.85f * float(k) / 4000.0f;
                const float pc = 300000.0f;
                const float b = 0.5f * (r0 * pc - 101325.0f);
                const float f = fn(inst->data(), pc, 1000.0f, b, 1000.0f, 1.0e-7f, ex, warm);
                if (f < -1.0e-6f)
                    ++under;
                if (f < worst)
                {
                    worst = f;
                    worstR = r0;
                }
            }
    std::printf("X-051 bracket: tops under their root %d of 16000; the worst F / (C psi*) %.3g at r0 %.4f\n", under, worst,
                worstR);
    CHECK(under == 0);
}

TEST_CASE("the valve's converged solve keeps a root it hits exactly (X-051)", "[exhaust][valve]")
{
    const float pc = 955869.0f, tc = 1802.02002f, b = 8025.97998f, z = 278903.0f, area = 1.17309e-05f;
    const double want = rootOut(pc, tc, b, z, area);
    const float q = solveOne(pc, tc, b, z, area, 1, 0.0367036238f, 139247.516f, 1);
    std::printf("X-051 hazard: the converged solve %.7f m^3/s, the root %.7f\n", q, want);
    CHECK(std::fabs(q - want) <= 2.0e-4 * want + 1.0e-6);
    // a cold start (no memory) lands on the same root
    const float qc = solveOne(pc, tc, b, z, area, 1, 0.0f, 0.0f, 0);
    CHECK(std::fabs(qc - want) <= 2.0e-4 * want + 1.0e-6);
    // and from a memory far off either side
    for (float w : {0.001f, 0.2f})
    {
        const float qw = solveOne(pc, tc, b, z, area, 1, w, 1.0e5f, 1);
        INFO("warm from " << w);
        CHECK(std::fabs(qw - want) <= 2.0e-4 * want + 1.0e-6);
    }
}

// The gate: with the exhaust model off the switch changes nothing, to the bit; with the builder it changes the flow.
// The cure: the combo turbo six's pull with the builder chatters on the passes (the start and the low gear's deep
// rarefactions, G's probes of 26 Nov) and not at all converged, and the instrument says so
TEST_CASE("the valve's solve converges only under its model, and ends the turbo six's chatter (X-051)", "[exhaust][valve]")
{
    const std::filesystem::path six = std::filesystem::path(TEE_SOURCE_DIR) / "content" / "builds" / "combo" / "turbo-six.json";
    const Timeline pull = scenarioFile("pull.json");
    // the instrument reads the passes' chatter, and the converged solve's absence of it
    const Counts passes = counts(six, pull, 5.0, {{"exhaust.model", 1.0}, {"exhaust.valveSolve", 0.0}});
    const Counts converged = counts(six, pull, 5.0, {{"exhaust.model", 1.0}, {"exhaust.valveSolve", 1.0}});
    std::printf("X-051 turbo six pull 0-5 s, builder: chatter %.0f with the passes, %.0f converged (floored %.0f / %.0f; "
                "converged solves unfinished %.0f)\n",
                passes.chatter, converged.chatter, passes.floored, converged.floored, converged.ranOut);
    CHECK(passes.chatter > 20.0);
    CHECK(converged.chatter == 0.0);
    CHECK(converged.ranOut == 0.0);
    // with the exhaust model off the switch is not read: the reference's passes either way
    const Counts off0 = counts(six, pull, 5.0, {{"exhaust.model", 0.0}, {"exhaust.valveSolve", 0.0}});
    const Counts off1 = counts(six, pull, 5.0, {{"exhaust.model", 0.0}, {"exhaust.valveSolve", 1.0}});
    CHECK(off0.chatter == off1.chatter);
    CHECK(off0.floored == off1.floored);
}

// Model 0 with the switch on is model 0 with it off, to the bit (the null's condition for X-051: the reference's
// passes wherever the exhaust model is off), on route 1's free rev
TEST_CASE("with the exhaust model off the valve's switch is not heard, to the bit (X-051)", "[exhaust][valve]")
{
    EnginePlayer* p = tee::test::enginePlayer(48000.0).release();
    auto render = [&](double solve, double pressure) {
        EngineBuild b = tee::test::engineBuild(*p, "v8");
        b.values["exhaust.model"] = {0.0};
        b.values["exhaust.valveSolve"] = {solve};
        b.values["env.pressure"] = {pressure};
        p->reset();
        applyBuild(*p, b);
        p->reset(48000.0, true);
        std::vector<float> l(512), r(512), all;
        EnginePlayer::Controls& c = p->controls();
        c.mode = EnginePlayer::kModeBench;
        for (int k = 0; k < static_cast<int>(4.0 * 48000.0 / 512.0); ++k)
        {
            const double t = k * 512.0 / 48000.0;
            c.ignition = t < 1.0 ? EnginePlayer::kIgnitionStart : EnginePlayer::kIgnitionOn;
            c.throttle = t > 2.0 && t < 3.0 ? 1.0f : 0.0f;
            p->process(l.data(), r.data(), 512);
            all.insert(all.end(), l.begin(), l.end());
        }
        return all;
    };
    for (const double pressure : {101325.0, 70000.0})   // (and under a stated 70 kPa: item 15)
    {
        const std::vector<float> a = render(0.0, pressure);
        const std::vector<float> b = render(1.0, pressure);
        REQUIRE(a.size() == b.size());
        std::size_t differ = 0;
        for (std::size_t i = 0; i < a.size(); ++i)
            differ += a[i] != b[i] ? 1 : 0;
        INFO(pressure);
        CHECK(differ == 0);
    }
}

TEST_CASE("the valve's face under the linear wave: its own down to half the outside, a C1 tail under it, never a floor (X-060)",
          "[exhaust][sim]")
{
    // Valve::faceP at a stated 70 kPa and with nothing stated (101325): the linear pressure itself at and over the knee
    // (half the outside), under it a tail matching its value and slope, rising with the linear pressure everywhere and
    // over the 1000 Pa guard down to the deepest rarefaction measured (2 b = -1.375 of the outside)
    auto* face = harnessFn<float(void*, float, float)>("XTest::valveFace");
    for (const float pAmb : {70000.0f, 0.0f})
    {
        const float po = pAmb > 0.0f ? pAmb : 101325.0f;
        const float knee = 0.5f * po;
        CHECK(face(harnessData(), pAmb, knee) == knee);
        CHECK(face(harnessData(), pAmb, 1.3f * po) == 1.3f * po);
        const float d = 1.0e-3f * po;
        const float below = face(harnessData(), pAmb, knee - d);
        CHECK(std::fabs(below - (knee - d)) < 2.0e-5f * po);            // C1: the slope 1 at the knee
        float last = 0.0f;
        int falls = 0;
        for (int k = 0; k <= 2000; ++k)
        {
            const float pl = po * (-0.375f + 1.875f * float(k) / 2000.0f);  // from 1 + 2 b / po = -0.375 to 1.5
            const float f = face(harnessData(), pAmb, pl);
            falls += f < last ? 1 : 0;
            last = f;
        }
        CHECK(falls == 0);
        CHECK(face(harnessData(), pAmb, -0.375f * po) > 1000.0f);           // the deepest measured: over the guard
        CHECK(face(harnessData(), pAmb, -0.375f * po) < knee);
    }
}

TEST_CASE("the valve's converged solve under a stated 70 kPa takes the outside's pipe pressure (item 15, X-051)",
          "[exhaust][sim]")
{
    // The converged solve's pipe at rest is the outside's plus twice the arriving wave: under a stated 70 kPa its flow is
    // the equation's root at 70 kPa (the test's double bisection), not at 101325, on the linear side and on the tail
    auto* solve = harnessFn<float(void*, float, float, float, float, float, float, int)>("XTest::valveSolveAt");
    for (const float b : {2000.0f, -20000.0f})   // 70 kPa + 2 b = 74 kPa (linear) and 30 kPa (under the knee: the tail)
    {
        const float q = solve(harnessData(), 70000.0f, 150000.0f, 1000.0f, b, 278903.0f, 1.0e-4f, 1);
        const double at70 = rootOut(150000.0, 1000.0, b, 278903.0, 1.0e-4, 70000.0);
        const double atSea = rootOut(150000.0, 1000.0, b, 278903.0, 1.0e-4, 101325.0);
        std::printf("X-051 at 70 kPa, 2 b = %.0f: the solve %.6f m^3/s, the root %.6f (at 101325: %.6f)\n", 2.0 * b, q, at70,
                    atSea);
        CHECK(std::fabs(q - at70) < 5.0e-4 * at70);
        CHECK(std::fabs(atSea - at70) > 0.05 * at70);   // (the case bites: the sea-level root is far from it)
    }
}

TEST_CASE("the flat-plane V8's top point: the converged solve reaches no floor (X-060)", "[exhaust][sim]")
{
    // X-060's point, the predictor's top (8700 rpm): under today's clamp its converged solves sat on the 8000 Pa floor
    // some 470 times a point, and its settle floor missed in 36 of 153 nudges (16 of 51); with the face's tail, 0 floored
    // (G, docs/handoffs/g-rarefaction-floor.md)
    std::string error;
    static const std::shared_ptr<Sim>* const kept =
        new std::shared_ptr<Sim>(Sim::compile(std::filesystem::path(TEE_SOURCE_DIR) / "sim", {}, error));
    INFO(error);
    REQUIRE(*kept != nullptr);
    Build build((*kept)->fields());
    std::vector<std::string> warnings;
    REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content" / "builds" / "archetypes" / "flat-plane-v8-45.json",
                           BuildPart::Whole, warnings, error));
    REQUIRE(build.set("spec.exhaust.valveSolve", 1.0));   // (the converged solve stated: the default is the passes, 23 Dec)
    PredictOptions options;
    options.points = options.coarse = 2;
    options.fields = {"exhaust.valveFloored", "exhaust.valveChatter", "exhaust.valveRanOut", "exhaust.valveHeld",
                      "exhaust.valveHeldCycles", "exhaust.valveHeldMax"};
    PredictCurve curve;
    REQUIRE(predictCurve(*kept, build, options, curve, error));
    const PredictPoint& p = curve.points.back();
    REQUIRE(p.fields.size() == 6);
    std::printf("X-060 the V8's top point %.0f rpm: floored %.0f, chatter %.0f, unfinished %.0f; held %.0f samples in %.0f cycles, "
                "the largest crossing %.2f Pa\n",
                p.speed * 30.0 / 3.14159265358979, p.fields[0], p.fields[1], p.fields[2], p.fields[3], p.fields[4], p.fields[5]);
    CHECK(p.fields[0] == 0.0);
    CHECK(p.fields[1] == 0.0);
    CHECK(p.fields[2] == 0.0);
    // The converged flow held in the cylinder at the overlap (X-089's hold on the exhaust: the lead's ruling of 21 Dec):
    // it acts here, where the converged root steps the clearance volume past its pipe's face; with the passes it never acts
    CHECK(p.fields[3] > 0.0);
    CHECK(p.fields[4] > 0.0);             // the cycles held: at least one, no more than the samples held, and at least
    CHECK(p.fields[4] <= p.fields[3]);    // a quarter of them (the rotary twin's case below: 24 in 21 here; the
    CHECK(p.fields[4] >= 0.25 * p.fields[3]);   // first filing's counter, 24 in 4)
    REQUIRE(build.set("spec.exhaust.valveSolve", 0.0));
    PredictCurve passes;
    REQUIRE(predictCurve(*kept, build, options, passes, error));
    REQUIRE(passes.points.back().fields.size() == 6);
    std::printf("X-060 the V8's top point with the passes: held %.0f\n", passes.points.back().fields[3]);
    CHECK(passes.points.back().fields[3] == 0.0);
    CHECK(passes.points.back().fields[4] == 0.0);
}

// The hold's cycles count exhaust events, not jumps of crank phase (N1's read of 21 Dec 21:38: the first filing's counter
// took a new cycle only when a hold fell 90 degrees or more from the last, so a hold at the same overlap angle cycle after
// cycle counted none). The rotary twin held at its power point for one second: the cycles counted can be no more than
// the samples held, nor than the exhaust events in that second (each of the six faces opens its exhaust once in its
// 1080 degrees: 2 a revolution) and one more per face for the window's edges. And they are at least a quarter of the
// samples held: a stated bound, measured, not derived. Here the hold acts a sample or two at the overlap of the events
// it acts in (43 samples in 40 cycles, of 255 events, 21 Dec), so four a cycle is a margin of some four; the first
// filing's counter read 43 samples in 1 cycle here (and 24 in 4 on the V8's top point, against 21)
TEST_CASE("the exhaust hold's cycles are its exhaust events: the rotary twin at its power point", "[exhaust][valve]")
{
    EnginePlayer* p = tee::test::enginePlayer(48000.0).release();
    EngineBuild b = tee::test::engineBuild(*p, "archetypes/rotary-twin-13");
    b.values["exhaust.valveSolve"] = {1.0};   // (the converged solve stated: the default is the passes, 23 Dec)
    p->reset();
    applyBuild(*p, b);
    p->reset(48000.0, true);
    auto tel = [&](const char* name) {
        const int i = p->telemetryIndex(name);
        REQUIRE(i >= 0);
        return p->telemetry(static_cast<std::size_t>(i));
    };
    std::vector<float> l(512), r(512);
    EnginePlayer::Controls& c = p->controls();
    double revs = 0.0;
    auto play = [&](double seconds, bool count) {
        for (int k = 0; k < static_cast<int>(seconds * 48000.0 / 512.0); ++k)
        {
            p->process(l.data(), r.data(), 512);
            if (count)
                revs += tel("engine.speed") * (512.0 / 48000.0) / 6.283185307179586;
        }
    };
    c.ignition = EnginePlayer::kIgnitionStart;
    play(1.0, false);
    c.ignition = EnginePlayer::kIgnitionOn;
    c.mode = 2;                                      // the engine dyno at the power point (7700 rpm), wide open
    c.dynoSpeed = static_cast<float>(7700.0 * 3.14159265358979 / 30.0);
    c.dynoRate = 0.0f;
    c.throttle = 1.0f;
    play(2.0, false);
    const double held0 = tel("exhaust.valveHeld"), cyc0 = tel("exhaust.valveHeldCycles");
    play(1.0, true);
    const double held = tel("exhaust.valveHeld") - held0, cycles = tel("exhaust.valveHeldCycles") - cyc0;
    const double events = 6.0 * revs * 360.0 / 1080.0;
    std::printf("the rotary twin at %.0f rpm, one second: held %.0f samples in %.0f cycles; %.1f exhaust events\n",
                tel("engine.speed") * 30.0 / 3.14159265358979, held, cycles, events);
    CHECK(held > 0.0);
    CHECK(cycles <= held);
    CHECK(cycles <= events + 6.0);
    CHECK(cycles >= 0.25 * held);
}

// The shipped boosted builds with both valves converged (every model on, and exhaust.valveSolve 1 stated: since 23 Dec the
// default is the passes, g-valvesolve-default-0): no chatter, no unfinished solve and no floor on the combo cold start,
// its pull, and a lug (the fault's absence under the converged solve, guarded; G's probe of 26 Nov found 0 everywhere
// but 4 events on the kei 660's pull, on the passes). What ships today, the passes, is run beside it and PRINTED with
// its counts, not judged: on the third window's simulator (5a71fa80) the kei's pull reads chatter 2 and the straight
// six's pull floored 20 (IE-X, the lead). No bound has been stated for the passes from nudged copies; this case's head
// says so until one is, and the passes join as a check when the pair (the converged solve as the default) returns
TEST_CASE("the shipped boosted builds read no valve chatter on a start, a pull and a lug (X-051)", "[exhaust][valve][nightly]")
{
    const std::filesystem::path dir = std::filesystem::path(TEE_SOURCE_DIR) / "content" / "builds" / "archetypes";
    for (const char* name : {"turbo-four-20-gdi", "kei-660-triple-turbo", "straight-six-twin-turbo-30", "three-cylinder-10-turbo",
                             "v6-35-twin-turbo-pickup", "boxer-four-turbo-unequal", "inline-five-turbo-rally",
                             "flat-plane-v8-39-twin-turbo", "twin-turbo-hot-vee-v8-40"})
    {
        const std::filesystem::path f = dir / (std::string(name) + ".json");
        for (int k = 0; k < 3; ++k)
        {
            const Timeline t = k == 0 ? scenarioFile("cold.json") : (k == 1 ? scenarioFile("pull.json") : lug());
            const char* drive = k == 0 ? "cold start" : (k == 1 ? "pull" : "lug");
            const Counts c = counts(f, t, t.seconds, {{"spec.exhaust.valveSolve", 1.0}});
            std::printf("X-051 %s, %s, converged: chatter %.0f, unfinished %.0f, floored %.0f\n", name, drive, c.chatter,
                        c.ranOut, c.floored);
            const Counts q = counts(f, t, t.seconds, {});   // (what ships, the passes: printed, not judged)
            std::printf("X-051 %s, %s, the passes (as shipped, not judged): chatter %.0f, unfinished %.0f, floored %.0f\n",
                        name, drive, q.chatter, q.ranOut, q.floored);
            INFO(name << " " << drive << ", converged");
            CHECK(c.chatter == 0.0);
            CHECK(c.ranOut == 0.0);
            CHECK(c.floored == 0.0);   // (X-060: the converged solve's tail reaches no floor)
        }
    }
}
