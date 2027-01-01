// tests/host/EngineTest.cpp: SimHost on the simulator itself (sim/engine.fm), once it is there: it plays a build and a
// scenario to the bit as K3a's single-threaded EnginePlayer does, and the test library drives it.
#include "Support.h"

#include "EngineTwin.h"
#include "tee/Bake.h"
#include "tee/Dyno.h"
#include "tee/FullRateProgram.h"
#include "tee/ThreadPriority.h"
#include "tee/Timeline.h"
#include "tee/EnginePlayer.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <limits>
#include <map>
#include <memory>
#include <mutex>
#include <set>
#include <sstream>
#include <thread>
#include <tuple>
#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include <cstring>
#if defined(__linux__) && !defined(_WIN32)   // the other-sessions case (setsid): Linux only, skipped elsewhere
#include <csignal>
#include <sys/prctl.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

using namespace tee;
using namespace tee::test;

namespace
{
    std::filesystem::path simDir()
    {
        return std::filesystem::path(TEE_SOURCE_DIR) / "sim";
    }

    bool haveSim()
    {
        return std::filesystem::exists(simDir() / "engine.fm");
    }

    // A content build as it was before the bake shipped its tables: the knock-limit table and the intake cam map at
    // their defaults (Auto on, no key). A case that bakes, or asks whether a table is current, starts here, so it does
    // not depend on whether the content it loads happens to be baked.
    void unbaked(Build& build)
    {
        const Build fresh(build.fields());
        const auto& all = build.fields().all();
        for (std::size_t i = 0; i < all.size(); ++i)
            if (all[i].block == "spec"
                && (all[i].path.find("ecu.maps.knockLimit") != std::string::npos
                    || all[i].path.find("ecu.maps.camIn") != std::string::npos))
                REQUIRE(build.setValues(static_cast<int>(i), fresh.values(static_cast<int>(i))));
    }
} // namespace

namespace
{
    // SimHost against K3's EnginePlayer, through the same files, to the bit (each build and scenario named)
    void playsToTheBit(const std::vector<std::pair<const char*, const char*>>& cases, double seconds)
    {
        const std::filesystem::path root = TEE_SOURCE_DIR;
        for (const auto& [buildName, scenarioName] : cases)
            {
                CAPTURE(buildName, scenarioName);
                const std::string buildFile = (root / "content" / "builds" / (std::string(buildName) + ".json")).string();
                const std::string scenarioFile =
                    (root / "tests" / "sim" / "scenarios" / (std::string(scenarioName) + ".json")).string();
                std::string error;
                std::vector<float> theirsL, theirsR;
                REQUIRE(enginePlayerRender(buildFile, scenarioFile, seconds, 512, theirsL, theirsR, error));

                // SimHost, through the same files
                Timeline t;
                REQUIRE(loadTimeline(root / "tests" / "sim" / "scenarios" / (std::string(scenarioName) + ".json"), t, error));
                SimHost host;
                REQUIRE(host.attach(compiled(simDir(), {}, error), offline(48000.0, 512), error));
                Build build(host.fields());
                std::vector<std::string> buildWarnings;
                REQUIRE(build.loadFile(root / "content" / "builds" / (std::string(buildName) + ".json"), BuildPart::Whole,
                                       buildWarnings, error));
                build.attach(&host);
                SimControls start;
                start.ignition = 1;   // EnginePlayer's Controls start with the key on
                host.setControls(start);
                RunOptions options;
                options.seconds = seconds;
                RunResult ours;
                REQUIRE(runTimeline(host, build, t, options, ours, error));

                REQUIRE(ours.left.size() == theirsL.size());
                const double depth = measure::nullDepth(theirsL, ours.left);
                CAPTURE(depth, measure::peak(ours.left));
                CHECK(std::memcmp(ours.left.data(), theirsL.data(), ours.left.size() * sizeof(float)) == 0);
                CHECK(std::memcmp(ours.right.data(), theirsR.data(), ours.right.size() * sizeof(float)) == 0);
                CHECK(measure::peak(ours.left) > 0.01);
            }
    }
} // namespace

TEST_CASE("SimHost plays the simulator to the bit as EnginePlayer does", "[engine][sim]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    playsToTheBit({{"v8", "free-revs"}}, 3.0);   // the quick form; every build and scenario: [nightly] below
}

TEST_CASE("SimHost plays the simulator to the bit as EnginePlayer does: both builds, both scenarios, 6 s",
          "[engine][sim][nightly]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    playsToTheBit({{"v8", "free-revs"}, {"v8", "drive-car"}, {"large-diesel", "free-revs"}, {"large-diesel", "drive-car"}},
                  6.0);
}

TEST_CASE("the test library drives the simulator: a start, an idle, a rev to the limiter", "[engine][sim][scenario]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    const Run r = tee::test::Scenario("v8")
                      .at(0.0).mode(1).ignition(tee::On)
                      .at(0.25).ignition(tee::Start).until(2.0).ignition(tee::On)
                      .at(4.0).throttle(1.0).ramp(0.3)
                      .run(9.0);
    INFO(r.error());
    REQUIRE(r.ok());
    CHECK(r.tel("engine.state").at(3.5) == 2);
    CHECK(r.tel("engine.speed").during(3.0, 3.9).mean() > 0.5 * r.tel("engine.idle").last());
    CHECK(r.tel("engine.speed").during(7.0, 9.0).max() > 0.95 * r.tel("engine.redline").last());
    CHECK(r.audio().finite());
    CHECK(r.audio().peak() <= 1.0f);
    CHECK(r.host().guardTrips == 0);
    const Signal held = r.audio().during(7.0, 9.0);
    WARN("v8 on the limiter: firing " << r.firingHz(7.0, 9.0) << " Hz, its line " << held.line(r.firingHz(7.0, 9.0)).db
                                      << " dB over a floor of " << held.floor().db << " dB; largest step "
                                      << r.audio().largestStep() << "; " << r.speed() << " times real time; the host's own"
                                      << " work a block " << r.host().hostMicrosMean << " us mean, "
                                      << r.host().hostMicrosPeak << " us peak; load mean "
                                      << r.host().loadMean);
    CHECK(held.line(r.firingHz(7.0, 9.0)).above(held.floor(), 12));
    std::string steps;
    for (double t = 0.0; t < 9.0; t += 1.0)
        steps += std::to_string(static_cast<int>(t)) + " s: " + std::to_string(r.audio().during(t, t + 1.0).largestStep()) + "  ";
    WARN("the largest step each second: " << steps);
}

TEST_CASE("a telemetry array's elements are columns, assertions and dyno fields by name; a wrong index is said",
          "[engine][sim][scenario]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    const FieldInfo* f = nullptr;
    std::size_t index = 0;
    CHECK(telemetryElement(sim->fields(), "engine.cylPeak[3]", f, index, error));
    CHECK(index == 3);
    CHECK(telemetryElement(sim->fields(), "tel.engine.speed", f, index, error));
    CHECK_FALSE(telemetryElement(sim->fields(), "engine.cylPeak[16]", f, index, error));
    CHECK(error.find("has 16 elements, 0 to 15") != std::string::npos);
    CHECK_FALSE(telemetryElement(sim->fields(), "engine.cylPeak", f, index, error));
    CHECK(error.find("name one") != std::string::npos);
    CHECK_FALSE(telemetryElement(sim->fields(), "engine.speed[0]", f, index, error));
    CHECK(error.find("no array") != std::string::npos);

    const Run r = tee::test::Scenario("v8")
                      .at(0.0).mode(1).ignition(tee::On)
                      .at(0.25).ignition(tee::Start).until(2.0).ignition(tee::On)
                      .run(3.0);
    INFO(r.error());
    REQUIRE(r.ok());
    // a running V8: each of its eight cylinders peaks well above the air, the ninth slot is empty
    for (int c = 0; c < 8; ++c)
        CHECK(r.tel("engine.cylPeak[" + std::to_string(c) + "]").during(2.5, 3.0).max() > 5.0e5);
    CHECK(r.tel("engine.cylPeak[8]").during(2.5, 3.0).max() == 0.0);
}

TEST_CASE("SimControls carries every field of the program's Controls, and nothing it lacks", "[engine][sim][simhost]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    std::set<std::string> carried;
    for (const ControlField& c : controlFields())
        carried.insert(c.name);
    std::set<std::string> program;
    for (const FieldInfo& f : sim->fields().all())
        if (f.block == "ctl")
            program.insert(f.path.substr(4));
    // a field added to sim/spec/controls.fm must be added to SimControls and controlFields() (SimHost.h)
    for (const std::string& name : program)
    {
        CAPTURE(name);
        CHECK(carried.count(name) == 1);
    }
    for (const std::string& name : carried)
    {
        CAPTURE(name);
        CHECK(program.count(name) == 1);
    }
    SimControls c;
    CHECK(setControl(c, "bakeMaps", 3));
    CHECK(c.bakeMaps == 3);
}

TEST_CASE("an engine the simulator found diverged (FLAG_FAULT) is counted, said in words, and cranked back",
          "[engine][sim][simhost][guard]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    SimHost host;
    LoadOptions load = offline(48000.0, 512);
    REQUIRE(host.attach(sim, load, error));
    SimControls c;
    c.mode = 1;
    c.ignition = 2;
    host.setControls(c);
    std::vector<float> l(512), r(512);
    const auto play = [&](int blocks) {
        for (int i = 0; i < blocks; ++i)
        {
            host.process(l.data(), r.data(), 512);
            host.service();
        }
    };
    play(200);   // some 2 s: started
    c.ignition = 1;
    host.setControls(c);
    play(50);
    TelemetryFrame t;
    REQUIRE(host.telemetry(t));
    REQUIRE(tel(host, t, "tel.engine.state") == 2);
    CHECK(t.host.engineFaults == 0);

    // a crank speed past five times the redline, held before every call (LoadOptions::hold): the simulator puts the
    // engine at rest each time, and says so
    SimHost broken;
    LoadOptions held = offline(48000.0, 512);
    held.hold = {{"crank.omega", 1.0e7}};
    REQUIRE(broken.attach(sim, held, error));
    broken.setControls(c);
    for (int i = 0; i < 20; ++i)
    {
        broken.process(l.data(), r.data(), 512);
        broken.service();
    }
    REQUIRE(broken.telemetry(t));
    // (the restart policy, LoadOptions::faultsToStop: the third in a row stops it, and the words say so)
    CHECK(t.host.engineFaults == 3);
    CHECK(t.host.faultStopped == 1);
    CHECK(broken.stopReason().rfind("stopped: the engine faulted 3 times in a row (the simulator put a diverged engine "
                                    "at rest (FLAG_FAULT))", 0) == 0);
    for (const float v : l)
        CHECK(std::isfinite(v));
}

TEST_CASE("a quality change swaps the engine at 48 kHz inside under a crossfade, and the key left on runs it again",
          "[engine][sim][simhost][nightly]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    SimHost host;
    REQUIRE(host.attach(sim, offline(48000.0, 512), error));
    SimControls c;
    c.mode = 1;
    c.ignition = 2;
    host.setControls(c);
    std::vector<float> l(512), r(512);
    double peak = 0.0;
    bool finite = true;
    const auto play = [&](int blocks) {
        peak = 0.0;
        for (int i = 0; i < blocks; ++i)
        {
            host.process(l.data(), r.data(), 512);
            host.service();
            for (int k = 0; k < 512; ++k)
            {
                finite = finite && std::isfinite(l[k]) && std::isfinite(r[k]);
                peak = std::max(peak, static_cast<double>(std::fabs(l[k])));
            }
        }
    };
    play(200);
    c.ignition = 1;
    host.setControls(c);
    play(50);
    CHECK(host.quality() == SimHost::Quality::Full);

    if (!host.setQuality(SimHost::Quality::Economy, error))
        SKIP("the program does not take TEE_ENGINE_RATE_48000: " << error);
    CHECK(host.quality() == SimHost::Quality::Economy);
    CHECK(host.innerRate() == 48000.0);
    play(250);   // the crossfade, the crank (some 0.3 s), then running
    TelemetryFrame t;
    REQUIRE(host.telemetry(t));
    CHECK(tel(host, t, "tel.engine.state") == 2);
    CHECK(t.host.reloads >= 1);
    CHECK(finite);
    CHECK(peak > 0.01);
    CHECK(host.controls().ignition == 1);   // the person's key untouched

    REQUIRE(host.setQuality(SimHost::Quality::Full, error));
    CHECK(host.innerRate() == 96000.0);
    play(250);
    REQUIRE(host.telemetry(t));
    CHECK(tel(host, t, "tel.engine.state") == 2);
    CHECK(finite);
}

TEST_CASE("the dyno runner starts a common-rail diesel and holds a twin turbo's boost on steps",
          "[engine][sim][dyno][nightly]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    const auto run = [&](const char* name, std::vector<double> steps) {
        Build build(sim->fields());
        std::vector<std::string> warnings;
        REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes" / name, BuildPart::Whole,
                               warnings, error));
        DynoPlan plan;
        plan.steps = std::move(steps);
        plan.settle = 3.0;
        plan.measure = 0.5;
        plan.fields = {"engine.state", "boost.pressure"};
        DynoCurve curve;
        REQUIRE(runDyno(sim, build, plan, curve, error));
        INFO(error);
        return curve;
    };
    // P's two: from the key off straight to start, the diesel never cranked, and the twin turbo's boost wandered
    const DynoCurve diesel = run("diesel-20-common-rail.json", {300.0});
    REQUIRE(diesel.points.size() == 1);
    CHECK(diesel.points[0].fields[0] == 2.0);
    CHECK(diesel.points[0].torque > 50.0);
    const DynoCurve six = run("straight-six-twin-turbo-30.json", {300.0, 450.0});
    REQUIRE(six.points.size() == 2);
    for (const DynoPoint& p : six.points)
    {
        CHECK(p.fields[0] == 2.0);
        // no runaway (P measured 2.99 bar at 4297 rpm when the key went from off to start); how much boost the build
        // makes is its own (the content's maps and springs), not the runner's
        CHECK(p.fields[1] > 30000.0);
        CHECK(p.fields[1] < 130000.0);
    }
}

namespace
{
    // The intake cam baked by a sweep of the fast dyno, cells `step` apart from 0 to 50 deg over `speeds` speeds from
    // 2000 to 6000 rpm, applied into ecu.maps.camIn: the machine, the map, its key (card N1)
    void camSweep(double step, int speeds)
    {
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    Build build(sim->fields());
    std::vector<std::string> warnings;
    REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/v12-65.json",
                           BuildPart::Whole, warnings, error));
    unbaked(build);   // as before the content's tables were baked
    CamBakeOptions options;
    options.step = step;
    options.predict.from = 209.44;
    options.predict.to = 628.32;
    options.predict.points = options.predict.coarse = speeds;
    // its count against its plan (onPlan, said before each phase: the grid, the rows between rows, the half steps, the
    // acceptance): a point never over what was said (the owner's app read "the cam 58 of 40")
    std::atomic<int> done{0}, planned{0}, overs{0}, plans{0};
    options.onPlan = [&](int more) {
        planned = done.load() + more;
        ++plans;
    };
    options.predict.onPoint = [&] {
        if (++done > planned.load())
            ++overs;
    };
    CamBakeResult r;
    REQUIRE(bakeIntakeCam(sim, build, options, r, error));
    INFO(error);
    REQUIRE(r.speeds.size() >= static_cast<std::size_t>(speeds));   // (the rows between rows may add; never a top point)
    CHECK(overs.load() == 0);
    CHECK(plans.load() >= 3);   // the grid, the half steps, the acceptance at least
    CHECK(planned.load() == done.load());   // said at the end: nothing more
    const int cells = static_cast<int>(std::lround(50.0 / step)) + 1;
    REQUIRE(r.advances.size() >= static_cast<std::size_t>(cells));   // the grid's cells, and the half steps beside each best
    for (int k = 0; k < cells; ++k)
        CHECK(std::find(r.advances.begin(), r.advances.end(), k * step) != r.advances.end());
    CHECK((r.halfSteps > 0) == (r.advances.size() > static_cast<std::size_t>(cells)));
    CHECK(std::is_sorted(r.advances.begin(), r.advances.end()));
    REQUIRE(r.speeds.size() == static_cast<std::size_t>(speeds));
    for (std::size_t s = 0; s < r.speeds.size(); ++s)
    {
        CHECK(std::find(r.advances.begin(), r.advances.end(), r.best[s]) != r.advances.end());
        CHECK(r.bestTorque[s] >= r.torque.front()[s] - 1e-9);   // never worse than parked
    }
    REQUIRE(applyIntakeCam(build, r, error));
    CHECK(build.get("ecu.maps.camInAuto") == 0.0);
    // Map16's values in its fields' order: x[16], y[16], z[16][16], nx, ny
    const std::vector<double>& map = build.values(build.fieldOf("ecu.maps.camIn"));
    REQUIRE(map.size() == 16 + 16 + 256 + 2);
    CHECK(std::fabs(map[0] - r.speeds[0]) < 1e-3 * r.speeds[0]);
    CHECK(map[16 + 16 + 256] == static_cast<double>(speeds));   // nx
    CHECK(map[16 + 16 + 256 + 1] == 4.0);   // ny: the load axis 0, 0.75, 0.95, 3
    CHECK(map[16 + 16 + 0 * 16 + 0] == 0.0);   // parked at light load (idle)
    CHECK(map[16 + 16 + 0 * 16 + 1] == 0.0);
    CHECK(map[16 + 16 + 0 * 16 + 2] == r.best[0]);   // the bake's advance from 0.95 up
    CHECK(map[16 + 16 + 0 * 16 + 3] == r.best[0]);
    CHECK(build.canUndo());
    // its key: current as applied; stale after an edit that moves the cam; current again when undone; never moved by a
    // dyno's heat-settle counter (hidden) nor by the cam map it wrote
    CHECK(r.key == intakeCamKey(build, *sim));
    CHECK(build.get("ecu.maps.camInKey") == static_cast<double>(r.key));
    CHECK(intakeCamCurrent(build, *sim));
    const double centre = build.get("valve.exCentre");
    build.set("valve.exCentre", centre + 4.0);
    CHECK_FALSE(intakeCamCurrent(build, *sim));
    build.set("valve.exCentre", centre);
    CHECK(intakeCamCurrent(build, *sim));
    build.set("exhaust.heatSettle", build.get("exhaust.heatSettle") + 1.0);
    CHECK(intakeCamCurrent(build, *sim));
    WARN("v12-65's intake cam baked in " << r.wallSeconds << " s over " << speeds << " speeds: " << r.best.front()
                                         << " deg at 2000 rpm, " << r.best.back() << " at 6000");
    }
} // namespace

// (the fast tier's form: two cells, 0 and 50 deg with the half steps beside each best, at two speeds, 2000 and 6000
// rpm: every check of the full form's (the grid, the half steps, never worse than parked, the map's axes and rows, its
// undo, its key current, stale and current again) on half its points; the steward's budget for host.sim.cases, 26 Nov)
TEST_CASE("the intake cam baked by a sweep of the fast dyno: the best advance by speed, into ecu.maps.camIn",
          "[engine][sim][predict]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    camSweep(50.0, 2);

    // the knock bake's grid is its own speeds on the V12, whose ribbon keeps a top point at the redline less 100 rpm
    // (PredictOptions::topPointRpm, which the bakes set to 0): two speeds, two rows
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    Build build(sim->fields());
    std::vector<std::string> warnings;
    REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/v12-65.json",
                           BuildPart::Whole, warnings, error));
    unbaked(build);
    KnockBakeOptions k;
    k.speeds = 2;
    k.pedals = {1.0};
    k.corrections = 0;
    KnockBakeResult kr;
    REQUIRE(bakeKnockLimit(sim, build, k, kr, error));
    CHECK(kr.speeds.size() == 2);
}

// The knock bake measures with no table, whatever table the build carries (P and VER, 24 Dec: the calibration's "spark
// map again" baked on the build the first stage left, its table on and knockLimitAuto off, so knock control read 0
// wherever that table covered and the bake wrote 0 there: the hot vee's full-boost cells 19.6 / 15.0 at 2571 / 3357
// rpm shipped 0.0 / 0.0). The V12's small bake, then the same bake on the build carrying the first one's table: the same
// table, to the bit, and some of its cells not 0 (the case means nothing on a table of zeros).
TEST_CASE("the knock bake measures with no table: baked again on a build carrying its own first table, the same table",
          "[engine][sim][bake]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    Build build(sim->fields());
    std::vector<std::string> warnings;
    REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/v12-65.json",
                           BuildPart::Whole, warnings, error));
    unbaked(build);
    KnockBakeOptions k;
    k.speeds = 2;
    k.pedals = {1.0};
    k.corrections = 0;
    KnockBakeResult first;
    REQUIRE(bakeKnockLimit(sim, build, k, first, error));
    REQUIRE(applyKnockLimit(build, first, error));
    REQUIRE(build.get("ecu.maps.knockLimitAuto") == 0.0);   // the table on, as the first stage leaves it
    KnockBakeResult again;
    REQUIRE(bakeKnockLimit(sim, build, k, again, error));
    double most = 0.0;
    for (const auto& row : first.limit)
        for (const double v : row)
            most = std::max(most, v);
    CAPTURE(most);
    REQUIRE(most > 2.0);
    CHECK(again.limit == first.limit);

    // and the corrections measure over the bake's own table (VER, 24 Dec: a corrections step that applied its table and
    // then set knockLimitAuto on measured with the table ignored, and nothing failed): the same bake with its floor for
    // a correction just under the largest cell's mean, so that cell is measured again with the table applied: its residual under
    // the knock floor, where without the table it reads its own mean again
    KnockBakeOptions c = k;
    c.corrections = 1;
    double hottest = 0.0;   // the largest cell's mean retard (its limit is that and the margin)
    for (const auto& column : first.measured)
        for (const KnockBakeCell& cell : column)
            if (cell.valid)
                hottest = std::max(hottest, cell.retardMean);
    CAPTURE(hottest);
    REQUIRE(hottest > c.knockLimit);
    c.correctAbove = hottest - 0.25;
    KnockBakeResult corrected;
    REQUIRE(bakeKnockLimit(sim, build, c, corrected, error));
    int checked = 0;
    for (const auto& column : corrected.measured)
        for (const KnockBakeCell& cell : column)
            if (cell.corrections > 0)
            {
                ++checked;
                CAPTURE(cell.step, cell.retardMean, cell.residual);
                CHECK(cell.residual < c.knockLimit);
            }
    CHECK(checked > 0);
}

// (the full form: three cells and three speeds, a middle speed and a middle cell the fast form leaves out)
TEST_CASE("the intake cam baked by a sweep of the fast dyno: the best advance by speed over three cells and three speeds",
          "[engine][sim][predict][nightly]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    camSweep(25.0, 3);
}

// A cam bake cancelled inside a curve (the CalibrationBakeService cancels the bake in progress on any edit of the build:
// the owner's app on 25 and 26 Nov, and the nightly's ui.build.bake.pictures on 26 Nov). predictCurve returned true on a
// cancel with only the points it had finished, and bakeIntakeCam checked the flag only between curves: a cancel in a
// sweep's last curve left that advance's row short (or empty), read at the best-advance search as if whole (a read
// from address 0). Cancelled on the first point of the sweep's last curve, the bake must say "cancelled", not crash.
namespace
{
    // the flag raised on point number `cancelAt` (1 the first) of the whole bake, its points in a known order (one
    // thread, one share, two points a curve: the sweep's curves 2 points each, a stage row's curve one point a row)
    void camBakeCancelledAt(const char* archetype, int cancelAt)
    {
        std::string error;
        const auto sim = compiled(simDir(), {}, error);
        REQUIRE(sim != nullptr);
        Build build(sim->fields());
        std::vector<std::string> warnings;
        REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes" / archetype,
                               BuildPart::Whole, warnings, error));
        unbaked(build);
        std::atomic<bool> cancel{false};
        std::atomic<int> points{0};
        CamBakeOptions options;
        options.step = 50.0;        // two cells (0 and the range's end)
        options.halfSteps = false;
        options.accept = false;
        options.predict.points = options.predict.coarse = 2;
        options.predict.threads = 1;    // the points in a known order
        options.predict.shares = 1;
        options.predict.onPoint = [&] {
            if (points.fetch_add(1) + 1 == cancelAt)
                cancel = true;
        };
        CamBakeResult r;
        const bool ok = bakeIntakeCam(sim, build, options, r, error, &cancel);
        INFO(archetype << ": " << error << ", " << points.load() << " points measured");
        REQUIRE(cancel.load());   // the cancel was met inside the curve it was meant for
        CHECK_FALSE(ok);
        CHECK(error == "cancelled");
    }
    // (the stage rows ran: a build with spec.valve.stages and a phaser to sweep; the archetype two-stage-cam-20 has no
    // phaser range, so its cam bake sweeps nothing)
} // namespace

TEST_CASE("a cam bake cancelled inside its sweep's last curve says cancelled: the V12 (an intake phaser)",
          "[engine][sim][bake]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    camBakeCancelledAt("v12-65.json", 3);   // the sweep's two cells of two points: the second curve's first point
}

// The same in the stage rows (a two-stage build: insertRows, a row just under and one just over the change, measured at
// each advance): a cancel in the second advance's rows left its row empty while the first's was whole, and insertRows
// read both by the first's size (the owner's crash at 15:21 on 26 Nov)
TEST_CASE("a cam bake cancelled inside its stage rows says cancelled: the turbo four (two-stage cams and an intake phaser)",
          "[engine][sim][bake]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    // the sweep: 2 curves of 2 points (1 to 4); the stage rows at the first advance: 2 points (5, 6); the second
    // advance's first: 7
    camBakeCancelledAt("turbo-four-20-gdi.json", 7);
}

// The phaser turns the whole camshaft (valvetrain/lab.fm: shiftOf, both intake lobes by -phase), so the cam bake moves a
// two-stage cam's second intake lobe with the first (C, 23 Dec: it moved the first lobe's centreline alone, and above the
// turbo four's stage speed, 3100 rpm, every row measured the same second lobe: flat to 0.5 %, the map's choice a coin,
// and the map then moved the second lobe for real: P's held steps at 6500 rpm 284 / 240 / 207 N m at 6 / 36.7 / 50
// degrees). At 4500 rpm, above the stage: the first lobe moved alone changes nothing (the control), and the bake's row
// is not flat.
TEST_CASE("the cam bake moves both intake lobes: above a two-stage cam's stage speed the first lobe's centreline alone "
          "changes nothing, and the bake's row there is not flat (the turbo four)",
          "[engine][sim][bake]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    Build build(sim->fields());
    std::vector<std::string> warnings;
    REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/turbo-four-20-gdi.json",
                           BuildPart::Whole, warnings, error));
    unbaked(build);
    const double w = 4500.0 * 3.14159265358979 / 30.0;
    REQUIRE(build.get("valve.stages") != 0.0);
    REQUIRE(w > build.get("valve.stageSpeed") + build.get("valve.stageHyst"));   // the second lobe's, beyond doubt

    // Each check below reads nine speeds 0.4 % apart about 4500 rpm, all above the stage, and bounds the MEAN of its
    // difference (HEAT and the lead, 31 Dec: one reading there is a short knock-limited one, a coin of some 0.4 to 0.6 %
    // sd: the old 0.5 % on one point at 4500 was over itself at 2 of these 9 speeds on today's code, and with
    // heat-same-engine's cylinders 4500 itself read -1.26 %). The control's bound is set by how far the nine's mean moves
    // from one simulator to the next (the lead, 31 Dec, 06:35): five times that spread, rounded up to a tenth of a per
    // cent, not under 0.5 % nor over 1.0 %. Measured on six simulators that differ (2ad8e81, four of the tables'
    // window's commits, 1d41b0ad, heat-same-engine's form A): the mean -0.10 to +0.04 %, its spread 0.047 %: so 0.5 %.
    // (The nine points of one curve move together, each approached from the one before: the scatter inside a run,
    // its standard error 0.03 %, is not the scatter between simulators.) Each check says its own standard error.
    PredictOptions around;
    for (int k = -4; k <= 4; ++k)
        around.speeds.push_back(w * (1.0 + 0.004 * k));
    around.topPointRpm = 0.0;
    REQUIRE(around.speeds.front() > build.get("valve.stageSpeed") + build.get("valve.stageHyst"));
    // the mean of (a - b) / b over the nine, and its standard error
    const auto meanAndError = [](const std::vector<double>& a, const std::vector<double>& b) {
        REQUIRE(a.size() == b.size());
        const double n = static_cast<double>(a.size());
        double mean = 0.0, square = 0.0;
        for (std::size_t i = 0; i < a.size(); ++i)
            mean += (a[i] - b[i]) / b[i] / n;
        for (std::size_t i = 0; i < a.size(); ++i)
            square += std::pow((a[i] - b[i]) / b[i] - mean, 2.0);
        return std::pair<double, double>{mean, std::sqrt(square / (n - 1.0) / n)};
    };
    const auto torques = [](const PredictCurve& c) {
        std::vector<double> t;
        for (const PredictPoint& p : c.points)
            t.push_back(p.torque);
        return t;
    };

    // the control: the phaser held, the first lobe's centreline moved 40 degrees: the torque as it was (a mean within
    // 0.5 %). Its break: the nine below the stage (about 2500 rpm), where the first lobe is the cam in use: +18.3 %.
    const auto torquesOf = [&](double firstLobeAdvance) {
        Build b(sim->fields());
        std::vector<std::string> said;
        REQUIRE(b.load(build.save(), BuildPart::Whole, said, error));
        REQUIRE(b.set("valve.inPhaseRange", 0.0));
        REQUIRE(b.set("valve.inCentre", build.get("valve.inCentre") - firstLobeAdvance));
        PredictCurve c;
        REQUIRE(predictCurve(sim, b, around, c, error));
        REQUIRE(c.points.size() == around.speeds.size());
        return torques(c);
    };
    const std::vector<double> parked = torquesOf(0.0), firstAlone = torquesOf(40.0);
    const auto [control, controlError] = meanAndError(firstAlone, parked);
    CAPTURE(parked, firstAlone, control, controlError);
    UNSCOPED_INFO("the control's mean " << control << ", its standard error " << controlError);
    CHECK(std::fabs(control) < 0.005);

    // the bake, two cells (0 and 40 degrees) at the nine: the second lobe moves with the first, and 40 degrees there
    // costs what it does on the engine (some 11 % at 4143 rpm, 18 % at 6500): at 4500 more than 5 %
    CamBakeOptions o;
    o.step = 40.0;
    o.halfSteps = false;
    o.accept = false;
    o.predict = around;
    CamBakeResult r;
    REQUIRE(bakeIntakeCam(sim, build, o, r, error));
    INFO(error);
    const auto at = [&](double advance) {
        return static_cast<std::size_t>(std::find(r.advances.begin(), r.advances.end(), advance) - r.advances.begin());
    };
    REQUIRE(at(0.0) < r.advances.size());
    REQUIRE(at(40.0) < r.advances.size());
    REQUIRE(r.speeds.size() == around.speeds.size());
    std::vector<double> cell0, cell40;
    for (std::size_t i = 0; i < around.speeds.size(); ++i)
    {
        REQUIRE(std::fabs(r.speeds[i] - around.speeds[i]) < 1e-6);
        cell0.push_back(r.torque[at(0.0)][i]);
        cell40.push_back(r.torque[at(40.0)][i]);
    }
    CAPTURE(cell0, cell40);
    CHECK(cell40[4] < 0.95 * cell0[4]);

    // and it moves as the phaser does (VER, 24 Dec: the second lobe moved the wrong way passed the check above): the
    // bake's 40 degree cells against the engine with its own phaser, the range as built, held at 40 by the cam map (the
    // ECU's own way): the mean within P's meter (the nudges' 95th percentile, 0.77 %: p-bake-steady.md 3j)
    CamBakeResult forty = r;
    for (double& a : forty.best)
        a = 40.0;
    Build phased(sim->fields());
    REQUIRE(phased.load(build.save(), BuildPart::Whole, warnings, error));
    REQUIRE(applyIntakeCam(phased, forty, error));
    PredictCurve c;
    REQUIRE(predictCurve(sim, phased, around, c, error));
    REQUIRE(c.points.size() == around.speeds.size());
    const auto [phaser, phaserError] = meanAndError(torques(c), cell40);
    CAPTURE(torques(c), phaser, phaserError);
    UNSCOPED_INFO("the phaser check's mean " << phaser << ", its standard error " << phaserError);
    CHECK(std::fabs(phaser) < 0.0077);
}

namespace
{
    // The predicted curve against the stepped dyno with the exhaust's heat settled (both the steady state) at the
    // speeds given, on an archetype: within `bound` of the steps' largest torque. With `skipFlagged`, a predicted
    // point the predictor flags as not settled may be outside it (said, not failed): the count within it comes back.
    int predictedMatchesSteps(const char* archetype, const std::vector<double>& speeds, double bound,
                              double settle = 4.0, bool skipFlagged = false)
    {
        std::string error;
        const auto sim = compiled(simDir(), {}, error);
        REQUIRE(sim != nullptr);
        Build build(sim->fields());
        std::vector<std::string> warnings;
        REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes" / archetype,
                               BuildPart::Whole, warnings, error));
        DynoPlan plan;
        plan.steps = speeds;
        plan.settle = settle;
        plan.measure = 2.0;   // whole teeth of knock control's sawtooth, where it acts
        DynoCurve steps;
        REQUIRE(runDyno(sim, build, plan, steps, error));
        INFO(error);
        REQUIRE(steps.settled);
        REQUIRE(steps.points.size() == speeds.size());
        PredictOptions options;
        options.from = speeds.front();
        options.to = speeds.back();
        options.points = options.coarse = std::max(2, static_cast<int>(speeds.size()));   // (two at one speed)
        PredictCurve predicted;
        REQUIRE(predictCurve(sim, build, options, predicted, error));
        REQUIRE(predicted.points.size() >= speeds.size());
        double peak = 0.0;
        for (const DynoPoint& p : steps.points)
            peak = std::max(peak, std::fabs(p.torque));
        int within = 0;
        for (std::size_t i = 0; i < speeds.size(); ++i)
        {
            const PredictPoint& p = predicted.points[i];
            const bool inside = std::fabs(p.torque - steps.points[i].torque) <= bound * peak;
            within += inside ? 1 : 0;
            if (skipFlagged && !p.settled)
            {
                std::printf("%s at %.0f rpm: predicted %.1f N m, not settled%s, held %.1f: %s\n", archetype,
                            speeds[i] * 30.0 / 3.14159265358979, p.torque, p.boostHunting ? " (boost hunting)" : "",
                            steps.points[i].torque, inside ? "within" : "outside, as flagged");
                continue;
            }
            CAPTURE(archetype, speeds[i], p.torque, steps.points[i].torque);
            CHECK(inside);   // a point the predictor calls settled is the steps' within the bound
        }
        return within;
    }
} // namespace

// A hunting point's size beside its mean (P's fit runs, 10 Dec: "a mean over windows" with no size), on the real
// build: the turbo four at 2100 rpm and its top point. Each carries its size as it is said: flagged, its counted
// cycles' least and most torque about its mean and its boost's swing; not, none. Whether either hunts is the
// simulator's and is printed, not judged (the lead's ruling, 24 Dec: a case that stands on a coin is red the day a
// simulator change tips it). OPEN, the predictor's, until c-predict-hunt's span rule lands: THE PREDICTOR MAY CALL
// A HUNTING POINT SETTLED: the turbo four's 6700 rpm top point hunts on every simulator S1 tried, and was called
// settled at some 90 cycles on 3 to 4 of 6 rod-nudged copies (S1, 24 Dec; C's made hunt in c-hunt-made-series shows
// the same at two phases of five): the first cycle after the hunt's window, near the swing's top, barely moves. So a
// person may see that point drawn steady one day and hunting another; the census line says which way it fell, for the
// nightly's count.
// History: restated from 1000 rpm (22 Dec, G's item17-pair page, section 7.1); 2100 swung 2.0 kPa then. Some 28 s.
TEST_CASE("a predicted point carries its size as it is said: flagged hunting, its cycles' least and most torque about "
          "its mean and its boost's swing; not, none (the turbo four at 2100 rpm and its top point)",
          "[engine][sim][predict]")
{
    if (!haveSim())
        SKIP("no simulator");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    Build build(sim->fields());
    std::vector<std::string> warnings;
    REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/turbo-four-20-gdi.json",
                           BuildPart::Whole, warnings, error));
    PredictOptions options;
    options.speeds = {2100.0 * 3.14159265358979 / 30.0};
    PredictCurve curve;
    REQUIRE(predictCurve(sim, build, options, curve, error));
    REQUIRE(curve.points.size() == 1);
    const PredictPoint& p = curve.points[0];
    CAPTURE(p.torque, p.torqueMin, p.torqueMax, p.boostSpread);
    // whether it hunts is the simulator's (22 Dec 2.0 kPa: near the flag's band), not judged here (above); what is
    // judged is that a point carries its size as it is said: flagged, the cycles' least and most about its own mean;
    // not, unset
    CAPTURE(p.boostHunting);
    if (p.boostHunting)
    {
        CHECK(p.torqueMin <= p.torque);
        CHECK(p.torqueMax >= p.torque);
        CHECK(p.torqueMax > p.torqueMin);
        // the cycles about the mean, not 0 (unset) nor another point's: within a quarter of it each way
        CHECK(p.torqueMin > 0.75 * p.torque);
        CHECK(p.torqueMax < 1.25 * p.torque);
        CHECK(p.boostSpread > 0.0);   // and its boost's swing (VER's LOW, 23 Dec: as the top point's branch)
    }
    else
    {
        CHECK(p.torqueMin == 0.0);
        CHECK(p.torqueMax == 0.0);
        CHECK(p.boostSpread == 0.0);
    }
    std::printf("census: the turbo four at 2100 rpm %s, %.1f N m (%.1f to %.1f), boost swing %.2f kPa\n",
                p.boostHunting ? "said hunting" : "settled", p.torque, p.torqueMin, p.torqueMax, p.boostSpread / 1000.0);

    // the curve's top point (the redline less 100 rpm) is kept, and said as it was measured: a hunting point carries its
    // size beside its mean, a settled one none (VER, 17 Dec: it settled in 29 cycles, 0.5 s, and held longer it was the
    // curve's worst hunter). Whether it is said hunting is a coin today (above: OPEN), and not judged: the census
    // printed, and that the flag and its size agree.
    {
        PredictOptions t;   // the ribbon's own curve: on it the top point, coming after its share's grid points,
                            // settled early (with two points it starts its share and settles late either way)
        PredictCurve tc;
        REQUIRE(predictCurve(sim, build, t, tc, error));
        REQUIRE(tc.points.size() == static_cast<std::size_t>(t.points) + 1);
        const PredictPoint& top = tc.points.back();
        CAPTURE(top.speed * 30.0 / 3.14159265358979, top.boostHunting, top.torque, top.torqueMin, top.torqueMax,
                top.boostSpread);
        CHECK(std::fabs(top.speed * 30.0 / 3.14159265358979 - 6700.0) < 1.0);
        CHECK_FALSE(top.limited);
        if (top.boostHunting)
        {
            CHECK(top.torqueMin < top.torque);
            CHECK(top.torqueMax > top.torque);
            CHECK(top.boostSpread > 0.0);
        }
        else
        {
            CHECK(top.settled);
            CHECK(top.boostSpread == 0.0);   // a settled point carries no size (Predict.h)
            CHECK(top.torqueMin == 0.0);
            CHECK(top.torqueMax == 0.0);
        }
        std::printf("census: the turbo four's top point %.0f rpm %s, %.1f N m (%.1f to %.1f), boost swing %.1f kPa\n",
                    top.speed * 30.0 / 3.14159265358979, top.boostHunting ? "said hunting" : "settled", top.torque,
                    top.torqueMin, top.torqueMax, top.boostSpread / 1000.0);
    }

    // the grid's points as without the top point, to the bit, on an engine whose points carry their history (three
    // shares over four points: a point's share runs the one before it): the top point measured last of all, the coarse
    // speeds the grid's own
    Build four(sim->fields());
    REQUIRE(four.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/economy-four-15.json",
                          BuildPart::Whole, warnings, error));
    PredictOptions g;
    g.points = 4;
    g.coarse = 2;
    g.topPointRpm = 0.0;
    PredictCurve grid, topped;
    REQUIRE(predictCurve(sim, four, g, grid, error));
    g.topPointRpm = 100.0;
    REQUIRE(predictCurve(sim, four, g, topped, error));
    REQUIRE(grid.points.size() == 4);
    REQUIRE(topped.points.size() >= 4);
    for (std::size_t i = 0; i < 4; ++i)
    {
        CAPTURE(i);
        CHECK(topped.points[i].torque == grid.points[i].torque);
        CHECK(topped.points[i].cycles == grid.points[i].cycles);
    }
}

TEST_CASE("a default predicted curve ends clear of the rev limiter: no point limited, the top point's torque positive",
          "[engine][sim][predict]")
{
    if (!haveSim())
        SKIP("no simulator");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    // at the old margin (100 rpm) these three's top points sat on the limiter: -36, -81 and -155 N m
    for (const char* archetype : {"economy-four-15.json", "v6-35-na.json", "flat-plane-v8-45.json"})
    {
        Build build(sim->fields());
        std::vector<std::string> warnings;
        REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes" / archetype,
                               BuildPart::Whole, warnings, error));
        PredictOptions options;   // the default from and to: the bottom and the top of the ribbon
        options.points = options.coarse = 2;
        PredictCurve curve;
        REQUIRE(predictCurve(sim, build, options, curve, error));
        // the grid's two, and the top point at the redline less 100 rpm where the limiter did not act there (left off
        // where it did: no limited point either way)
        REQUIRE(curve.points.size() >= 2);
        REQUIRE(curve.points.size() <= 3);
        for (const PredictPoint& p : curve.points)
        {
            CAPTURE(archetype, p.speed * 30.0 / 3.14159265358979, p.torque);
            CHECK(p.valid);
            CHECK_FALSE(p.limited);
            CHECK(p.torque > 0.0);
            // a settled point is the mean of its settled cycles, six at least, its standard error inside the floor
            if (p.settled && !p.knockLimited && !p.boostHunting)
            {
                CAPTURE(p.settledCycles, p.torqueSe);
                CHECK(p.settledCycles >= 6);
                // X-060: the flat-plane V8's grid top (its second point, 8700 rpm: the redline less 300) is over the
                // floor in a share of draws (11.8 % of 153 nudges with item 17 and its hold, 18.3 % without: X, 21
                // Dec), so one draw cannot hold it: its rate is the nightly case below's. Here it is printed, not
                // judged. (A third point, the top at the redline less 100, is judged as any other.)
                if (std::strcmp(archetype, "flat-plane-v8-45.json") == 0 && &p == &curve.points[1])
                {
                    std::printf("X-060 the V8's 8700 rpm point at this draw: standard error %.3f N m against its floor %.3f "
                                "(the rate is the nightly case's)\n",
                                p.torqueSe, 0.005 * p.torque);
                    continue;
                }
                CHECK(p.torqueSe < 0.005 * p.torque);
            }
        }
    }
}

// X-060's own row (X, the lead's ruling of 21 Dec): the flat-plane V8's grid top (8700 rpm) over the predictor's settle
// floor (its standard error at 0.005 of its torque or more) is a rate, not a draw. Counted over 153 fixed nudges of the
// outside's temperature (evenly from -0.16 to +0.16 K about the archetype's own), it is 18 of 153 with item 17 and its
// exhaust hold and 28 of 153 on the stack without them (X, 21 Dec; G's own nudges: 13 and 19). The bound is G's line
// between a cure and none (g-rarefaction-floor.md 6.1: the midpoint of the tip's and unhealed item 17's rates, 33 of
// 153): 34 or more fails. A tree at the pair's rate fails it with a chance under 1 in 5000, at the base's about 1 in 8,
// at unhealed item 17's (16 of 51) about 199 in 200.
TEST_CASE("X-060: the flat-plane V8's 8700 rpm point is over the settle floor in at most 33 of 153 nudges",
          "[engine][sim][predict][nightly]")
{
    if (!haveSim())
        SKIP("no simulator");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    int over = 0, settled = 0;
    for (int k = 0; k < 153; ++k)
    {
        Build build(sim->fields());
        std::vector<std::string> warnings;
        REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/flat-plane-v8-45.json",
                               BuildPart::Whole, warnings, error));
        REQUIRE(build.set("env.temperature", build.get("env.temperature") - 0.16 + 0.32 * k / 152.0));
        PredictOptions options;   // as the case above: the default from and to, two points (and the top, if clear)
        options.points = options.coarse = 2;
        PredictCurve curve;
        REQUIRE(predictCurve(sim, build, options, curve, error));
        REQUIRE(curve.points.size() >= 2);
        REQUIRE(curve.points.size() <= 3);
        const PredictPoint& p = curve.points[1];   // the grid's top, the redline less 300 rpm
        CAPTURE(k, p.speed * 30.0 / 3.14159265358979, p.torque, p.torqueSe);
        CHECK(p.valid);
        CHECK_FALSE(p.limited);
        if (p.settled && !p.knockLimited && !p.boostHunting)
        {
            ++settled;
            over += p.torqueSe < 0.005 * p.torque ? 0 : 1;
        }
    }
    std::printf("X-060 the V8's 8700 rpm point: over the settle floor in %d of 153 nudges (%d settled)\n", over, settled);
    CHECK(settled == 153);
    CHECK(over <= 33);
}

TEST_CASE("a predicted point is the stepped dyno's settled torque within 3 %: the economy four at 5439 rpm",
          "[engine][sim][predict][dyno]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    predictedMatchesSteps("economy-four-15.json", {569.6}, 0.03);   // P saw 186 N m between steps of about 160
}

TEST_CASE("predicted points are the stepped dyno's settled torque within 3 %: the V12 by its resonance, the economy four, the turbo four",
          "[engine][sim][predict][dyno][nightly]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    predictedMatchesSteps("v12-65.json", {680.68, 698.79, 717.33}, 0.03);   // 6500, 6673, 6850 rpm (D's)
    predictedMatchesSteps("economy-four-15.json", {560.0, 569.6, 579.0}, 0.03);
    // knock-limited (its retard a sawtooth): each side's mean over whole teeth of it. Not 2910 rpm: there the turbo's
    // spool follows the exhaust's heat over minutes, and neither dyno has one answer within a minute (the stepped
    // dyno 220 to 281 N m by its settle's timing, 235 and 247 after 60 s without and with the settles)
    predictedMatchesSteps("turbo-four-20-gdi.json", {423.8, 542.9}, 0.03);
}

// A predicted point lands where a long hold lands: the stepped dyno held 90 s at the point without any heat settle (the
// running path's own steady state, nothing raised by the host), against the predictor's default point. The cases above
// read the stepped dyno at its 4 s settle, itself the settle's landing: on the tip of 26 Nov 897d111d the settle
// overshot the port heat some 5 % at the two-stage's 5879 rpm, and both landed low together (185.4 and 189.1 against 190.5
// held). Measured on f7b94c73 (G's settle weighted by time, e6ae3a8b), predicted against held, N m: the two-stage at 5879
// rpm 189.9 / 190.0 (-0.08 %); the turbo four at 6000 rpm 288.9 / 289.9 (-0.34 %; its boost hunting, a mean over
// windows). At tee-dyno's 96 kHz the held points read 190.5 and 290.5 (-0.3 %, -0.55 %).
// The bounds: 1 % on the two-stage and 1.5 % on the turbo four (its boost's hunt adds a window mean's scatter; at 5500
// rpm, at knock control's edge, 1.4 % is seen, and that point is not taken). Shown to bite: run on this tip with only
// e6ae3a8b reverted (the settle weighing the ports' gas by mass), the two-stage reads 187.0 against 190.0 (-1.55 %) and
// fails its 1 %; the turbo four reads 289.2 against 289.9 (-0.24 %) and passes either way (its port heat lands within
// 0.1 % by mass or by time, G's read). So only the two-stage row guards the settle's weighting; the turbo four's guards
// the predictor's point on a boosted build against a long hold. The default run's guard beside it: "a predicted point is
// the stepped dyno's settled torque within 3 %: the economy four at 5439 rpm"
TEST_CASE("a predicted point lands where a 90 s hold without a settle lands: the two-stage at 5879 rpm, the turbo four at "
          "6000 rpm",
          "[engine][sim][predict][dyno][nightly]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    struct Case
    {
        const char* archetype;
        double rpm, bound;
    };
    for (const Case c : {Case{"two-stage-cam-20.json", 5879.0, 0.01}, Case{"turbo-four-20-gdi.json", 6000.0, 0.015}})
    {
        Build build(sim->fields());
        std::vector<std::string> warnings;
        REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes" / c.archetype,
                               BuildPart::Whole, warnings, error));
        const double speed = c.rpm * 3.14159265358979 / 30.0;
        DynoPlan plan;
        plan.steps = {speed};
        plan.settle = 90.0;
        plan.measure = 2.0;   // whole windows of the boost's hunt
        plan.settleExhaust = false;
        DynoCurve held;
        REQUIRE(runDyno(sim, build, plan, held, error));
        INFO(error);
        REQUIRE(held.points.size() == 1);
        PredictOptions options;
        options.speeds = {speed};
        PredictCurve predicted;
        REQUIRE(predictCurve(sim, build, options, predicted, error));
        REQUIRE(predicted.points.size() == 1);
        const PredictPoint& p = predicted.points[0];
        const double h = held.points[0].torque;
        std::printf("%s at %.0f rpm: predicted %.1f N m, held 90 s without a settle %.1f (%+.2f %%)\n", c.archetype, c.rpm,
                    p.torque, h, 100.0 * (p.torque - h) / h);
        CAPTURE(c.archetype, c.rpm, p.torque, h);
        CHECK(p.settled);
        CHECK(std::fabs(p.torque - h) <= c.bound * std::fabs(h));
    }
}

// The stepped dyno on a build with a turbine holds a step until the turbo's shaft settles, the heat settled again on it
// (Dyno.h, DynoPlan::shaftDrift). first.json's boost comes in between 1500 and 1800 rpm, the shaft and the exhaust's heat
// feeding each other there: held by the default 0.6 s, 1796 rpm read 239 N m at 27 kPa where a 20 s hold reads 384 at
// 120 (card N1, tip 3a403d19). Measured here on d586682c's program: 1503 rpm 224.6 N m after 6.1 s held, 1796 rpm 383.4
// after 31.6 s; N1's long holds 224.0 / 225.4 (20 s / 40 s) and 384.2 (20 s).
namespace
{
    // limiterRpm above 0: the Maps ECU with its rev limiter there (U4's setup, 10 Dec)
    // dT: the outside's temperature nudged (K), for a case judged over copies (the 1796 rpm case below)
    DynoPoint heldTurboStep(double rpm, double limiterRpm = 0.0, double dT = 0.0)
    {
        std::string error;
        const auto sim = compiled(simDir(), {}, error);
        REQUIRE(sim != nullptr);
        Build build(sim->fields());
        std::vector<std::string> warnings;
        REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/first.json", BuildPart::Whole,
                               warnings, error));
        REQUIRE(build.get("boost.kind") >= 1.0);
        if (dT != 0.0)
            REQUIRE(build.set("env.temperature", build.get("env.temperature") + dT));
        if (limiterRpm > 0.0)
        {
            REQUIRE(build.fieldOf("ecu.model") >= 0);
            REQUIRE(build.fieldOf("ecu.limiter.speed") >= 0);
            build.set("ecu.model", 1.0);   // Maps
            build.set("ecu.limiter.speed", limiterRpm * 3.14159265358979 / 30.0);
        }
        DynoPlan plan;   // the defaults: a 0.6 s settle, a 0.25 s measure
        plan.steps = {rpm * 3.14159265358979 / 30.0};
        DynoCurve curve;
        REQUIRE(runDyno(sim, build, plan, curve, error));
        INFO(error);
        REQUIRE(curve.points.size() == 1);
        const DynoPoint& p = curve.points[0];
        std::printf("first.json stepped at %.0f rpm: %.1f N m after %.1f s held%s\n", rpm, p.torque, p.heldSeconds,
                    p.spooling ? " (still spooling)" : "");
        return p;
    }
} // namespace

TEST_CASE("the stepped dyno holds a turbo's step until its shaft settles: first.json at 1503 rpm, already steady",
          "[engine][sim][dyno]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    const DynoPoint p = heldTurboStep(1503.0);
    CHECK_FALSE(p.spooling);
    CHECK_FALSE(p.limited);   // far under the limiter: no cut in its measure
    CHECK(p.heldSeconds >= 2.0);    // two seconds of the shaft at least, where a planned step holds 0.6
    CHECK(p.heldSeconds < 20.0);    // and no more than its rounds need: a step already steady is not held to the most
    // N1's 20 s and 40 s holds, 224.0 and 225.4: within 2 % of their mean
    CHECK(std::fabs(p.torque - 224.7) <= 0.02 * 224.7);
}

// A held turbo step the rev limiter holds is marked limited, as a planned step's and a sweep's (DynoPoint::limited,
// U4's host half; VER, 17 Dec: the held loop fills its own sums): first.json on Maps with its limiter at 5,000 rpm, a step
// held at 5,300.
// A turbine on the reference boost model (0) has no shaft (tel.boost.shaftSpeed reads 0): its steps take the planned
// steps' path, not held on a shaft that is not there (VER's finding, 17 Dec: combo/turbo-six at 3000 rpm was "held
// 4.0 s", 555.87 N m against the planned path's 555.29, 12.3 s simulated against 8.8). Bit for bit the planned path: the
// same step run with the build's boost kind reported Turbo and again with its turbine taken out of the rule's sight
// cannot be had in one program, so the step's own marks say it: no hold, no spool, and the planned path's simulated time.
TEST_CASE("the stepped dyno holds no step of a turbine on the reference boost model, which has no shaft",
          "[engine][sim][dyno]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    Build build(sim->fields());
    std::vector<std::string> warnings;
    REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/combo/turbo-six.json",
                           BuildPart::Whole, warnings, error));
    REQUIRE(build.get("boost.kind") >= 1.0);
    REQUIRE(build.get("boost.model") == 0.0);   // the reference model: no shaft
    DynoPlan plan;
    plan.steps = {3000.0 * 3.14159265358979 / 30.0};
    DynoCurve curve;
    REQUIRE(runDyno(sim, build, plan, curve, error));
    INFO(error);
    REQUIRE(curve.points.size() == 1);
    CAPTURE(curve.points[0].torque, curve.points[0].heldSeconds, curve.simulatedSeconds);
    CHECK(curve.points[0].heldSeconds == 0.0);   // the planned path: no rounds
    CHECK_FALSE(curve.points[0].spooling);
    CHECK(curve.simulatedSeconds < 10.0);       // the planned path's some 8.8 s, not the held path's 12.3
}

TEST_CASE("the stepped dyno's held turbo step past the rev limiter is marked limited", "[engine][sim][dyno]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    const DynoPoint p = heldTurboStep(5300.0, 5000.0);
    CHECK(p.limited);
}

// A step near the cut is approached as the predictor's top point is, from close below (VER, 21 Dec: at the redline less
// 100 rpm a step reached by a big step up overshot into the cut and was held there by the limiter's hysteresis, on three
// of five builds, where a rising sweep and the predictor's top point read it unlimited): the V12 at 8800 rpm, stepped
// from the plan's `from` (the warm-up's 150 rad/s: the big step the overshoot needs), its redline 8900. The mark stays right where the cut holds a step (the turbo step past it, above).
TEST_CASE("the stepped dyno's step near the cut, reached from far below, reads it unlimited as the predictor's top point "
          "does: the V12 at 8800 rpm",
          "[engine][sim][dyno]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    Build build(sim->fields());
    std::vector<std::string> warnings;
    REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/v12-65.json",
                           BuildPart::Whole, warnings, error));
    constexpr double kRpm = 3.14159265358979 / 30.0;
    DynoPlan plan;
    plan.steps = {8800.0 * kRpm};
    DynoCurve curve;
    REQUIRE(runDyno(sim, build, plan, curve, error));
    INFO(error);
    REQUIRE(curve.points.size() == 1);
    const DynoPoint& top = curve.points[0];
    PredictOptions options;
    options.speeds = {8800.0 * kRpm};
    PredictCurve predicted;
    REQUIRE(predictCurve(sim, build, options, predicted, error));
    REQUIRE(predicted.points.size() == 1);
    const PredictPoint& p = predicted.points[0];
    CAPTURE(top.speed / kRpm, top.torque, top.limited, p.torque, p.limited);
    REQUIRE_FALSE(p.limited);
    CHECK_FALSE(top.limited);
    CHECK(std::fabs(top.torque - p.torque) < 0.03 * p.torque);

    // a step far from the cut is set as before the rule, bit for bit: 6000 rpm with the rule on and off
    DynoPlan far;
    far.steps = {6000.0 * kRpm};
    DynoCurve on, off;
    REQUIRE(runDyno(sim, build, far, on, error));
    far.cutApproachRpm = 0.0;
    REQUIRE(runDyno(sim, build, far, off, error));
    REQUIRE(on.points.size() == 1);
    REQUIRE(off.points.size() == 1);
    CHECK(on.points[0].torque == off.points[0].torque);
    CHECK(on.points[0].speed == off.points[0].speed);
    CHECK(on.simulatedSeconds == off.simulatedSeconds);
}

// first.json at 1796 rpm, inside the boost's threshold, is a draw: a hundredth of a kelvin moves it by 1 to 3 N m (G and
// N2, 23 Dec: nine copies nudged 0, +-0.01, +-0.03, +-0.05, +-0.07 K), so it is judged as the median of five copies
// (0, +-0.02, +-0.04 K), not one.
// The pin, 384.2, is N1's 20 s hold on main's sim (26 Nov, d586682c): the simulator's own reading, not a sourced figure.
// It follows first.json's baked tables (its knock-limit table and intake cam map): with main's tables it reads
// 385.3 +- 1.2 over the nine copies, on the pin's trees and on the third window's alike (sim 5a71fa80, N2 23 Dec). The
// first window's bake ba279ff6, made with item 17's converged valve solve on, moved it to 390.5 +- 1.3 (its knock-limit
// table +4.3 N m alone, its cam map +0.6), 1.9 % of the 2 % bound, and no case said so. The pin is made again, by name,
// the day that pair returns with its bake.
TEST_CASE("the stepped dyno holds a turbo's step until its shaft settles: first.json at 1796 rpm, inside the boost's "
          "threshold, reads the long hold's 384 N m as the median of five copies",
          "[engine][sim][dyno][nightly]")
{
    // the default run's guard beside it: "... first.json at 1503 rpm, already steady" (the rounds and the shaft's rule)
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    const double nudges[5] = {0.0, 0.02, -0.02, 0.04, -0.04};
    std::vector<double> torques;
    for (const double dT : nudges)
    {
        const DynoPoint p = heldTurboStep(1796.0, 0.0, dT);
        CAPTURE(dT, p.torque, p.heldSeconds);
        CHECK_FALSE(p.spooling);
        torques.push_back(p.torque);
    }
    std::sort(torques.begin(), torques.end());
    const double median = torques[2];
    std::printf("first.json held at 1796 rpm: median of five copies %.1f N m (%.1f to %.1f)\n", median, torques.front(),
                torques.back());
    // N1's 20 s hold, 384.2 N m: within 2 % (the default 0.6 s read 239, 38 % under)
    CHECK(std::fabs(median - 384.2) <= 0.02 * 384.2);
}

// A part with hysteresis holds its state across a band of speed (the two-stage cam: up over 612.6 rad/s, down under
// 581.2), so a predicted point in the band read the state of the way the rig came to it: on the tip of 25 Nov the 5740 rpm
// point, reached from 6827 rpm or stepped up from 4110 with the absorber's loop carrying it over the switch, read stage B
// at 181.3 N m between 194.5 and 202.5 (P's 13 N m notch; card N1's find and cure). Read as an upward sweep reaches it:
// stage A (the stepped dyno, upward: 190.3). Every point under the switch reads A and every one over it B, whatever the
// order the rigs take them in, and none needed forcing
TEST_CASE("a part with hysteresis: the predicted points read the state an upward sweep reaches them in",
          "[engine][sim][predict]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    if (sim->fields().find("tel.engine.latched") == nullptr || sim->fields().find("tel.engine.hysteresis") == nullptr)
        SKIP("the program does not say yet when a part with hysteresis is latched");
    Build build(sim->fields());
    std::vector<std::string> warnings;
    REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/two-stage-cam-20.json",
                           BuildPart::Whole, warnings, error));
    const double up = build.get("valve.stageSpeed");
    PredictOptions options;
    options.from = 89.0;      // P's rows' range
    options.to = 942.5;
    options.fields = {"tel.valve.stage"};
    PredictCurve curve;
    REQUIRE(predictCurve(sim, build, options, curve, error));
    int band = 0;
    for (const PredictPoint& p : curve.points)
    {
        if (!p.valid || p.limited)
            continue;
        REQUIRE(p.fields.size() == 1);
        CAPTURE(p.speed * 30.0 / 3.14159265358979, p.torque, p.fields[0]);
        CHECK(p.fields[0] == (p.speed > up ? 1.0 : 0.0));
        CHECK_FALSE(p.approachForced);
        band += p.speed < up && p.speed > up - build.get("valve.stageHyst") ? 1 : 0;
    }
    CHECK(band >= 1);   // a point in the band, where the way it came decides

    // a point in the band reached from above (one share: the coarse ends first, so the band point comes after the
    // point over the switch, its stage latched): let down, it reads A all the same
    const double hyst = build.get("valve.stageHyst");
    PredictOptions above;
    above.threads = 1;
    above.shares = 1;
    above.coarse = 2;
    above.speeds = {up - 150.0, up - 0.3 * hyst, up + 20.0};   // a small step down: its undershoot stays in the band
    above.fields = {"tel.valve.stage"};
    REQUIRE(predictCurve(sim, build, above, curve, error));
    REQUIRE(curve.points.size() == 3);
    const PredictPoint& inBand = curve.points[1];
    CAPTURE(inBand.speed, inBand.torque);
    REQUIRE(inBand.fields.size() == 1);
    CHECK(inBand.fields[0] == 0.0);
    CHECK_FALSE(inBand.approachForced);
    CHECK(curve.points[2].fields[0] == 1.0);
}

// The stepped dyno, where a part with hysteresis is (tel.engine.hysteresis): each held step reached as an upward sweep
// reaches it, as the predictor's points are. Card N1's case: the two-stage held at 597 rad/s (in the band under its up
// switch, 612.6) read stage B, 191.6 N m from the default `from` (the absorber's overshoot of the jump carried it over
// the switch), 184.7 when started at 590. Now stage A both from below and after a step over the switch
TEST_CASE("the stepped dyno reads a step in a hysteresis band as an upward sweep reaches it", "[engine][sim][dyno]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    if (sim->fields().find("tel.engine.hysteresis") == nullptr)
        SKIP("the program does not say yet when a part has hysteresis");
    Build build(sim->fields());
    std::vector<std::string> warnings;
    REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/two-stage-cam-20.json",
                           BuildPart::Whole, warnings, error));
    const double up = build.get("valve.stageSpeed");
    const double inBand = up - 0.5 * build.get("valve.stageHyst");   // 597 rad/s
    DynoPlan plan;
    plan.fields = {"valve.stage"};
    plan.steps = {inBand};   // from the default `from` (150): the jump whose overshoot crossed the switch
    DynoCurve fromBelow;
    REQUIRE(runDyno(sim, build, plan, fromBelow, error));
    INFO(error);
    REQUIRE(fromBelow.points.size() == 1);
    CAPTURE(fromBelow.points[0].torque);
    CHECK(fromBelow.points[0].fields[0] == 0.0);

    plan.upward = false;     // over the switch first, then the band: the stage left latched by the step above
    plan.steps = {up + 40.0, inBand};
    DynoCurve fromAbove;
    REQUIRE(runDyno(sim, build, plan, fromAbove, error));
    REQUIRE(fromAbove.points.size() == 2);
    CHECK(fromAbove.points[0].fields[0] == 1.0);   // over the switch: B
    CHECK(fromAbove.points[1].fields[0] == 0.0);   // the band, let down and brought up: A
    CAPTURE(fromAbove.points[1].torque);
    // the same quantity both ways (the step's own scatter: some 1 %)
    CHECK(std::fabs(fromAbove.points[1].torque - fromBelow.points[0].torque) <= 0.02 * fromBelow.points[0].torque);
}

TEST_CASE("the knock limit's key moves with what moves the knock limit, and not with the air or the person's timing",
          "[engine][sim][bake]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    Build build(sim->fields());
    std::vector<std::string> warnings;
    REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/turbo-four-20-gdi.json",
                           BuildPart::Whole, warnings, error));
    unbaked(build);   // as before the content's tables were baked
    const std::int64_t key = knockLimitKey(build, *sim);
    CHECK(key >= 0);
    CHECK(key <= 0x7fffffff);
    CHECK(knockLimitKey(build, *sim) == key);   // the same build, the same key
    CHECK(sim->sourceHash() != 0);
    // not the air's temperature (baked at 300 K), nor ecu.timing (the person's offset on top)
    if (build.fieldOf("env.temperature") >= 0)
    {
        build.set("env.temperature", build.get("env.temperature") + 20.0);
        CHECK(knockLimitKey(build, *sim) == key);
    }
    if (build.fieldOf("ecu.timing") >= 0)
    {
        build.set("ecu.timing", build.get("ecu.timing") + 3.0);
        CHECK(knockLimitKey(build, *sim) == key);
    }
    // the base key (the cam bake's): the cam maps move the key and not the base
    const std::int64_t base = knockLimitBaseKey(build, *sim);
    if (build.fieldOf("ecu.maps.camInAuto") >= 0)
    {
        const double was = build.get("ecu.maps.camInAuto");
        build.set("ecu.maps.camInAuto", was == 0.0 ? 1.0 : 0.0);
        CHECK(knockLimitKey(build, *sim) != key);
        CHECK(knockLimitBaseKey(build, *sim) == base);
        build.set("ecu.maps.camInAuto", was);
    }
    // the hidden counters (a dyno's heatSettle presses) move neither
    if (build.fieldOf("boost.heatSettle") >= 0)
    {
        build.set("boost.heatSettle", build.get("boost.heatSettle") + 1.0);
        CHECK(knockLimitKey(build, *sim) == key);
        CHECK(knockLimitBaseKey(build, *sim) == base);
    }
    // the compression, the fuel and the boost's section do
    const double compression = build.get("engine.compression");
    build.set("engine.compression", compression - 0.5);
    CHECK(knockLimitKey(build, *sim) != key);
    CHECK(knockLimitBaseKey(build, *sim) != base);
    build.set("engine.compression", compression);
    CHECK(knockLimitKey(build, *sim) == key);
    for (const FieldInfo& f : build.fields().all())
        if (f.path.rfind("spec.boost.", 0) == 0 && !f.hidden && f.kind == FieldKind::Number && f.maximum && f.minimum
            && build.get(f.path) < *f.maximum)
        {
            INFO(f.path);
            const double was = build.get(f.path);
            build.set(f.path, std::min(was + 0.25 * (*f.maximum - *f.minimum), *f.maximum));
            CHECK(knockLimitKey(build, *sim) != key);
            build.set(f.path, was);
            break;
        }
    // a program without the table is never current
    if (build.fieldOf("ecu.maps.knockLimitAuto") < 0)
    {
        CHECK_FALSE(knockLimitCurrent(build, *sim));
        return;
    }
    // a bake applied is current; saved and loaded it still is (its key, a hidden fingerprint, is in the file); a
    // change to what moves the knock limit makes it stale
    CHECK_FALSE(knockLimitCurrent(build, *sim));
    KnockBakeResult r;
    r.speeds = {200.0, 400.0, 600.0};
    r.loads = {0.5, 1.0, 2.0};
    r.limit = {{0.0, 0.0, 3.0}, {0.0, 1.0, 6.0}, {0.0, 0.0, 2.5}};
    r.key = knockLimitKey(build, *sim);
    REQUIRE(applyKnockLimit(build, r, error));
    CHECK(knockLimitCurrent(build, *sim));
    Build again(sim->fields());
    REQUIRE(again.load(build.save(), BuildPart::Whole, warnings, error));
    CHECK(static_cast<std::int64_t>(again.get("ecu.maps.knockLimitKey")) == r.key);
    CHECK(knockLimitCurrent(again, *sim));
    again.set("engine.compression", again.get("engine.compression") - 0.5);
    CHECK_FALSE(knockLimitCurrent(again, *sim));
}

// A bake's count against what it said before each phase (onPlan): no point over the points said, and at its end the
// last said is the count (the soak's read of the spark's count through its lower steps and a corrections pass; the
// owner's app read "the cam 58 of 40" when later phases were counted against the first plan)
namespace
{
    struct PlanCount
    {
        std::atomic<int> done{0}, planned{0}, overs{0}, plans{0};
        void attach(KnockBakeOptions& o)
        {
            o.onPlan = [this](int more) {
                planned = done.load() + more;
                ++plans;
            };
            o.predict.onPoint = [this] {
                if (++done > planned.load())
                    ++overs;
            };
        }
        void check() const
        {
            INFO(done.load() << " points against " << plans.load() << " plans");
            CHECK(overs.load() == 0);
            CHECK(plans.load() >= 2);   // the first, and the last (0) at the end
            CHECK(planned.load() == done.load());
        }
    };
} // namespace

TEST_CASE("the knock limit baked on the turbo four: a knocking point's cell its mean retard and 2, none 0, lower "
          "pedals run only where it knocks",
          "[engine][sim][bake][nightly]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    Build build(sim->fields());
    std::vector<std::string> warnings;
    REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/turbo-four-20-gdi.json",
                           BuildPart::Whole, warnings, error));
    unbaked(build);   // as before the content's tables were baked
    KnockBakeOptions options;
    options.speeds = 5;
    options.pedals = {1.0, 0.5};
    options.boostSteps = 0;   // the pedals' rules here; the boost targets' below
    PlanCount count;   // through the lower pedal's speeds still knocking, and the corrections
    count.attach(options);
    KnockBakeResult r;
    REQUIRE(bakeKnockLimit(sim, build, options, r, error));
    count.check();
    REQUIRE(r.speeds.size() == 5);
    REQUIRE(r.limit.size() == 5);
    CHECK(r.key == knockLimitKey(build, *sim));
    bool someKnock = false;
    for (std::size_t s = 0; s < r.speeds.size(); ++s)
    {
        INFO(s);
        REQUIRE_FALSE(r.measured[s].empty());
        const KnockBakeCell& full = r.measured[s].front();
        CHECK(full.pedal == 1.0);
        // the second pedal only where full throttle knocked
        CHECK((r.measured[s].size() == 2) == (full.valid && full.retardMean >= options.knockLimit));
        someKnock = someKnock || full.retardMean >= options.knockLimit;
        // at the load full throttle gave, the table is its cell (by straight lines between the measured loads)
        double want = full.retardMean >= options.knockLimit ? full.retardMean + options.margin : 0.0;
        for (std::size_t j = 0; j < r.loads.size(); ++j)
        {
            CHECK(r.limit[s][j] >= 0.0);
            if (std::fabs(r.loads[j] - full.load) < 1e-9)
                CHECK(r.limit[s][j] == want);
        }
    }
    CHECK(someKnock);   // a turbo four on its archetype's boost knocks somewhere at full throttle
}

TEST_CASE("the knock limit's loads on a turbo: boost targets from its level down to its spring, spreading the loads",
          "[engine][sim][bake][nightly]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    Build build(sim->fields());
    std::vector<std::string> warnings;
    REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/turbo-four-20-gdi.json",
                           BuildPart::Whole, warnings, error));
    unbaked(build);   // as before the content's tables were baked
    KnockBakeOptions options;
    options.speeds = 3;
    options.pedals = {1.0};
    options.boostSteps = 3;
    KnockBakeResult r;
    REQUIRE(bakeKnockLimit(sim, build, options, r, error));
    CHECK(r.notes.find("boost targets") != std::string::npos);
    const double spring = build.get("boost.gateSpring");
    bool spread = false;
    for (const auto& column : r.measured)
    {
        REQUIRE_FALSE(column.empty());
        CHECK(column.front().boostTarget >= spring);   // the build's level first
        for (std::size_t i = 1; i < column.size(); ++i)
        {
            CHECK(column[i].boostTarget < column[i - 1].boostTarget);   // down to the spring
            CHECK(column[i].boostTarget >= spring - 1.0);
            if (column[i].valid && column[i - 1].valid && column[i - 1].load - column[i].load > 0.1)
                spread = true;   // a lower target, a lower load
        }
    }
    CHECK(spread);
}

TEST_CASE("the background bake: a stale table not seen current here set aside at once, baked when the edits rest, "
          "taken, current; an edit of what moves the knock limit makes it stale: it plays on, and is replaced when the "
          "new one lands",
          "[engine][sim][bake]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    Build build(sim->fields());
    std::vector<std::string> warnings;
    REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/turbo-four-20-gdi.json",
                           BuildPart::Whole, warnings, error));
    unbaked(build);   // as before the content's tables were baked
    if (build.fieldOf("ecu.maps.knockLimitAuto") < 0)
        SKIP("the program has no knock-limit table yet");
    KnockBakeOptions options;   // small, for the test: two speeds at full throttle and one boost step
    options.speeds = 2;
    options.pedals = {1.0};
    options.boostSteps = 1;
    options.predict.threads = 2;
    KnockBakeService bakes(sim, options, 0.05, false);   // what a bake computes: at our priority (Bake.h)

    // a table of another build (a key not this one's), in use: set aside at once, a bake asked
    build.set("ecu.maps.knockLimitAuto", 0.0);
    build.set("ecu.maps.knockLimitKey", 12345.0);
    const KnockBakeState asked = bakes.consider(build);
    CHECK((asked == KnockBakeState::Waiting || asked == KnockBakeState::Baking));
    CHECK(build.get("ecu.maps.knockLimitAuto") == 1.0);   // the engine on its knock control alone meanwhile
    CHECK(bakes.consider(build) != KnockBakeState::Current);   // asked once: a second consider asks nothing new

    // taken and applied (the UI's each frame); its progress counted in points while it baked
    int mostDone = 0, total = 0;
    bool applied = false;
    const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(120);
    while (!applied && std::chrono::steady_clock::now() < until)
    {
        REQUIRE(bakes.state() != KnockBakeState::Failed);
        const CalibrationBakeService::Progress p = bakes.progress();
        mostDone = std::max(mostDone, p.done);
        total = std::max(total, p.total);
        CHECK(p.done <= p.total);
        applied = bakes.takeAndApply(build, error);
        INFO(error);
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
    REQUIRE(applied);
    CHECK(total >= 2);   // two speeds at full throttle: about two points
    CHECK(knockLimitCurrent(build, *sim));
    CHECK(bakes.state() == KnockBakeState::Current);   // so it says once applied, without a consider()
    CHECK(std::string(knockBakeStateName(bakes.state())) == "baked");
    BakedFields r;
    REQUIRE(bakes.lastSpark(r));   // the table applied, kept for TUNE
    CHECK(r.key == knockLimitKey(build, *sim));
    CHECK(bakes.stillKnockingCells() >= 0);
    CHECK(bakes.consider(build) == KnockBakeState::Current);

    // a control is not an edit of the build: nothing to consider. The compression is: stale, and (the owner's choice,
    // 27 Nov, docs/plan/bake-across-edits.md option 1) the table this service saw current plays on while the new one
    // bakes, its values in place, said so; when the new one lands it replaces it
    const std::vector<double> before = build.values(build.fieldOf("ecu.maps.knockLimit"));
    build.set("engine.compression", build.get("engine.compression") - 0.5);
    CHECK(bakes.consider(build) != KnockBakeState::Current);
    CHECK(build.get("ecu.maps.knockLimitAuto") == 0.0);
    CHECK(build.values(build.fieldOf("ecu.maps.knockLimit")) == before);
    CHECK(bakes.status().sparkStale);
    CHECK(bakes.status().sparkSetAsideBy.empty());
    CHECK_FALSE(knockLimitCurrent(build, *sim));
    applied = false;
    const auto again = std::chrono::steady_clock::now() + std::chrono::seconds(120);
    while (!applied && std::chrono::steady_clock::now() < again)
    {
        REQUIRE(bakes.state() != KnockBakeState::Failed);
        CHECK(build.get("ecu.maps.knockLimitAuto") == 0.0);   // playing on the old one until the new one lands
        applied = bakes.takeAndApply(build, error);
        INFO(error);
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
    REQUIRE(applied);
    CHECK(knockLimitCurrent(build, *sim));
    CHECK_FALSE(bakes.status().sparkStale);
    CHECK(build.values(build.fieldOf("ecu.maps.knockLimit")) != before);   // the new table, not the old one kept
}

// The bake across an owner's edits (the owner's choice 27 Nov, docs/plan/bake-across-edits.md options 1 and 2), on the
// V12 as shipped (its tables current on this program): no bake runs in these (the wait is long, or the edit undone), so
// each is a consider() or a few: what plays, what is set aside and why, how long the wait is, what a cancel or the
// service's end does to it.
namespace
{
    struct ShippedV12
    {
        std::shared_ptr<Sim> sim;
        Build build;
        explicit ShippedV12(std::shared_ptr<Sim> s) : sim(std::move(s)), build(sim->fields())
        {
            std::vector<std::string> warnings;
            std::string error;
            REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/v12-65.json",
                                   BuildPart::Whole, warnings, error));
            REQUIRE(knockLimitCurrent(build, *sim));   // as shipped: baked on this program
            REQUIRE(intakeCamCurrent(build, *sim));
        }
    };

    CalibrationBakeOptions slowToStart(double floor = 600.0)
    {
        CalibrationBakeOptions o;
        o.lowered = false;   // what a bake computes, not the application's road: at our priority (Bake.h)
        o.debounceSeconds = floor;   // no bake starts within the case
        return o;
    }

    // The cases of the application's road bake as shipped, LOWERED (ThreadPriority.h), so a busy machine (the tier
    // itself: ctest's children share one session's autogroup) may take their time. They wait BY THE BAKE's OWN
    // PROGRESS, not a fixed span: red when nothing the service shows (its state, its points done and asked, its
    // "Preparing") has moved for kBakeStallSeconds; ctest's own TIMEOUT is the outer wall. THE NUMBER, stated before
    // any run against it: 300 s. ITS REASON: the longest still span measured is the Economy compile and the first
    // point together, 188.6 s, for an economy-four bake lowered (nice +10) beside 2 x nproc busy threads of our
    // priority in the same session (c-economy-keys.md); 300 s is that and three fifths again.
    constexpr double kBakeStallSeconds = 300.0;

    template <class Done>
    bool untilByProgress(const CalibrationBakeService& service, Done done)
    {
        const auto mark = [&service] {
            const CalibrationBakeService::Progress p = service.progress();
            return std::tuple<int, int, int, bool>(static_cast<int>(service.state()), p.done, p.total,
                                                   service.status().preparing);
        };
        auto last = mark();
        auto moved = std::chrono::steady_clock::now();
        while (!done())
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
            const auto now = std::chrono::steady_clock::now();
            const auto m = mark();
            if (m != last)
            {
                last = m;
                moved = now;
            }
            else if (std::chrono::duration<double>(now - moved).count() > kBakeStallSeconds)
                return false;   // unmoved for the stated span: a stall, not a slow machine
        }
        return true;
    }
} // namespace

TEST_CASE("an edit keeps the stale tables playing and undone is current at once", "[engine][sim][bake]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    ShippedV12 v(compiled(simDir(), {}, error));
    CalibrationBakeService bakes(v.sim, slowToStart());
    REQUIRE(bakes.consider(v.build) == KnockBakeState::Current);   // seen current here
    const std::vector<double> spark = v.build.values(v.build.fieldOf("ecu.maps.knockLimit"));
    const std::vector<double> cam = v.build.values(v.build.fieldOf("ecu.maps.camIn"));
    const double compression = v.build.get("engine.compression");
    v.build.set("engine.compression", compression - 0.5);   // moves both keys
    CHECK(bakes.consider(v.build) == KnockBakeState::Waiting);
    // both still applied, their values in place (before: both Auto switches set, the engine on its fallbacks)
    CHECK(v.build.get("ecu.maps.knockLimitAuto") == 0.0);
    CHECK(v.build.get("ecu.maps.camInAuto") == 0.0);
    CHECK(v.build.values(v.build.fieldOf("ecu.maps.knockLimit")) == spark);
    CHECK(v.build.values(v.build.fieldOf("ecu.maps.camIn")) == cam);
    const BakeStatus s = bakes.status();
    CHECK(s.sparkStale);
    CHECK(s.camStale);
    CHECK(s.sparkSetAsideBy.empty());
    CHECK(s.waiting);
    // undone: the tables kept are the build's again by their own keys, current at once (no bake, no cache)
    v.build.set("engine.compression", compression);
    CHECK(bakes.consider(v.build) == KnockBakeState::Current);
    CHECK(knockLimitCurrent(v.build, *v.sim));
    CHECK(intakeCamCurrent(v.build, *v.sim));
    CHECK_FALSE(bakes.status().sparkStale);
    CHECK_FALSE(bakes.status().waiting);
    CHECK(bakes.status().bakesStarted == 0);
}

// The rule a stale table is judged fit by (unfitBy), a line each: each field of the list makes it unfit, by its own
// path; compression (a key's field, nothing of the table's axes or meaning) does not; nor the displacement while the
// redline is stated (redlineSpeed above 0), nor a boost kind within its class (Turbo to Twin)
// Every bake measures at the standard day, 288.15 K and 101325 Pa, whatever air the build states (the lead's ruling, 26
// Nov; docs/handoffs/c-host-tools.md, the X-046 note): one table serves every stated air, read by absolute load, and a
// hot day is the knock control's to hear. spec.env is in no key, so a build stated at 49 C and 70 kPa keys as its twin
// at the standard day, and now bakes the same table to the bit. (Before, each was baked in its own stated air under the
// one key: shown differing below by hand.) Every shipped build states the standard day already, so none moves.
TEST_CASE("a build stated at 322.04 K and 70 kPa bakes the same tables as its twin at the standard day",
          "[engine][sim][bake]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    std::vector<std::string> warnings;
    Build standard(sim->fields());
    REQUIRE(standard.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/economy-four-15.json",
                              BuildPart::Whole, warnings, error));
    unbaked(standard);
    REQUIRE(standard.fieldOf("env.pressure") >= 0);
    standard.set("env.temperature", 288.15);
    standard.set("env.pressure", 101325.0);
    Build hot(sim->fields());
    REQUIRE(hot.load(standard.save(), BuildPart::Whole, warnings, error));
    hot.set("env.temperature", 322.04);
    hot.set("env.pressure", 70000.0);
    CHECK(knockLimitKey(hot, *sim) == knockLimitKey(standard, *sim));   // the air is in no key
    CHECK(intakeCamKey(hot, *sim) == intakeCamKey(standard, *sim));
    // the spark (small: two speeds, full pedal) and the cam (two cells, two speeds)
    KnockBakeOptions so;
    so.speeds = 2;
    so.pedals = {1.0};
    so.predict.threads = 2;
    KnockBakeResult sa, sb;
    REQUIRE(bakeKnockLimit(sim, standard, so, sa, error));
    REQUIRE(bakeKnockLimit(sim, hot, so, sb, error));
    CHECK(sa.limit == sb.limit);
    CHECK(sa.loads == sb.loads);
    CHECK(sa.key == sb.key);
    CamBakeOptions co;
    co.step = 50.0;
    co.halfSteps = false;
    co.accept = false;
    co.predict.points = co.predict.coarse = 2;
    CamBakeResult ca, cb;
    REQUIRE(bakeIntakeCam(sim, standard, co, ca, error));
    REQUIRE(bakeIntakeCam(sim, hot, co, cb, error));
    CHECK(ca.torque == cb.torque);
    CHECK(ca.best == cb.best);
    std::printf("the standard day and 322.04 K / 70 kPa: spark loads %zu, cells %s; cam torques %s\n", sa.loads.size(),
                sa.limit == sb.limit ? "identical" : "DIFFER", ca.torque == cb.torque ? "identical" : "DIFFER");
}

TEST_CASE("the fit rule: each field of a table's axes or meaning, a line each; compression keeps a table fit",
          "[engine][sim][bake]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    Build base(sim->fields());
    std::vector<std::string> warnings;
    REQUIRE(base.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/v12-65.json",
                          BuildPart::Whole, warnings, error));
    const auto copyOf = [&](const Build& b) {
        auto c = std::make_unique<Build>(b.fields());
        std::vector<std::string> w;
        std::string e;
        REQUIRE(c->load(b.save(), BuildPart::Whole, w, e));
        return c;
    };
    // a value other than the base's, within the field's range
    const auto other = [&](const Build& b, const char* f) {
        const FieldInfo* info = b.fields().find(std::string("spec.") + f);
        REQUIRE(info != nullptr);
        const double v = b.get(f);
        const double lo = info->minimum.value_or(v - 1.0), hi = info->maximum.value_or(v + 1.0);
        return v + 1.0 <= hi ? v + 1.0 : v - 1.0 >= lo ? v - 1.0 : (lo + hi) / 2.0;
    };
    CHECK(unfitBy(base, *copyOf(base)).empty());   // nothing moved
    for (const char* f : {"engine.cylinders", "engine.layout", "engine.cycle", "engine.redlineSpeed", "engine.redlineTrim",
                          "ecu.idle.speed", "boost.layout", "fuel.kind", "valve.model", "intake.model", "boost.model",
                          "exhaust.model", "fuel.model", "ecu.model"})
    {
        INFO(f);
        if (base.fieldOf(f) < 0)
            continue;
        auto now = copyOf(base);
        now->set(f, other(base, f));
        CHECK(unfitBy(base, *now) == std::string("spec.") + f);
    }
    // the boost's class: none to a turbine, a turbine to a supercharger; within the class (Turbo to Twin) fit
    {
        auto now = copyOf(base);
        now->set("boost.kind", 1.0);
        CHECK(unfitBy(base, *now) == "spec.boost.kind");
        auto twin = copyOf(*now);
        twin->set("boost.kind", 2.0);
        CHECK(unfitBy(*now, *twin).empty());
        auto sc = copyOf(*now);
        sc->set("boost.kind", 4.0);
        CHECK(unfitBy(*now, *sc) == "spec.boost.kind");
    }
    // the displacement and the bore-stroke: unfit while the redline follows the stroke (redlineSpeed 0), fit while it
    // is stated
    for (const char* f : {"engine.displacement", "engine.boreStroke"})
    {
        INFO(f);
        auto stated = copyOf(base);
        REQUIRE(base.get("engine.redlineSpeed") > 0.0);
        stated->set(f, base.get(f) * 1.05);
        CHECK(unfitBy(base, *stated).empty());
        auto derived = copyOf(base);
        derived->set("engine.redlineSpeed", 0.0);
        auto moved = copyOf(*derived);
        moved->set(f, base.get(f) * 1.05);
        CHECK(unfitBy(*derived, *moved) == std::string("spec.") + f);
    }
    // compression: a key's field, fit (the table plays on while it bakes)
    {
        auto now = copyOf(base);
        now->set("engine.compression", base.get("engine.compression") - 0.5);
        CHECK(unfitBy(base, *now).empty());
    }
}

TEST_CASE("an edit of a table's axes or meaning sets it aside, and says which field", "[engine][sim][bake]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    struct Edit
    {
        const char* field;
        double to;   // the new value (an absolute one)
    };
    const Edit edits[] = {{"engine.cylinders", 8.0},   {"engine.layout", 0.0},     {"engine.redlineSpeed", 600.0},
                          {"ecu.idle.speed", 110.0},   {"boost.kind", 1.0},        {"fuel.model", 0.0},
                          {"valve.model", 0.0},        {"exhaust.model", 0.0}};
    for (const Edit& e : edits)
    {
        ShippedV12 v(sim);
        if (v.build.fieldOf(e.field) < 0 || v.build.get(e.field) == e.to)
            continue;   // (a field this program lacks, or already that value)
        INFO(e.field);
        CalibrationBakeService bakes(v.sim, slowToStart());
        REQUIRE(bakes.consider(v.build) == KnockBakeState::Current);
        v.build.set(e.field, e.to);
        const KnockBakeState st = bakes.consider(v.build);
        if (st == KnockBakeState::Current || st == KnockBakeState::NoTable)
            continue;   // an edit that moved no key (said by the keys, not here)
        const BakeStatus s = bakes.status();
        const std::string want = std::string("spec.") + e.field;
        if (!knockLimitCurrent(v.build, *v.sim) && v.build.fieldOf("ecu.maps.knockLimitAuto") >= 0)
        {
            CHECK(v.build.get("ecu.maps.knockLimitAuto") == 1.0);
            CHECK_FALSE(s.sparkStale);
            CHECK(s.sparkSetAsideBy == want);
        }
        if (!intakeCamCurrent(v.build, *v.sim))
        {
            CHECK(v.build.get("ecu.maps.camInAuto") == 1.0);
            CHECK_FALSE(s.camStale);
            CHECK(s.camSetAsideBy == want);
        }
    }
}

// The spark table of a build with no phaser, so no cam bake whose map would move the spark's key after it: the key alone
// says the table is another engine's (H2's find, 22 Dec: the stated bore and stroke and the redline's fields were in no
// spark key, so the roadster with its stroke edited read "baked", and was never baked again, after a restart either).
namespace
{
    struct KeyEdit
    {
        const char* field;
        double to;
    };

    // Each edit of the shipped build `file`, one at a time: its spark table stale and a bake asked, and so again when
    // the application is started on the edited build as it was saved
    void staleAfterEach(const std::shared_ptr<Sim>& sim, const char* file, const std::vector<KeyEdit>& edits)
    {
        INFO(file);
        std::vector<std::string> warnings;
        std::string error;
        Build shipped(sim->fields());
        REQUIRE(shipped.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes" / file,
                                 BuildPart::Whole, warnings, error));
        REQUIRE(shipped.get("valve.inPhaseRange") == 0.0);
        REQUIRE(shipped.get("ecu.maps.knockLimitAuto") == 0.0);
        // (its table made current by its key: what is asked is what makes it stale, whatever program it was baked on)
        shipped.set("ecu.maps.knockLimitKey", static_cast<double>(knockLimitKey(shipped, *sim)));
        for (const KeyEdit& e : edits)
        {
            INFO(e.field);
            Build b(sim->fields());
            REQUIRE(b.load(shipped.save(), BuildPart::Whole, warnings, error));
            CalibrationBakeService bakes(sim, slowToStart());
            REQUIRE(bakes.consider(b) == KnockBakeState::Current);
            REQUIRE(b.set(e.field, e.to < 0.0 ? shipped.get(e.field) * -e.to : e.to));   // (below 0: a factor)
            REQUIRE(b.get(e.field) != shipped.get(e.field));
            CHECK_FALSE(knockLimitCurrent(b, *sim));
            CHECK(bakes.consider(b) == KnockBakeState::Waiting);   // a bake asked
            Build again(sim->fields());
            REQUIRE(again.load(b.save(), BuildPart::Whole, warnings, error));
            again.set("ecu.maps.knockLimitAuto", 0.0);   // (in use, as the edit left it wherever it played on)
            CalibrationBakeService restarted(sim, slowToStart());
            CHECK(restarted.consider(again) == KnockBakeState::Waiting);
            CHECK(again.get("ecu.maps.knockLimitAuto") == 1.0);
            CHECK(restarted.status().sparkSetAsideBy == "not seen current here");
        }
    }
} // namespace

TEST_CASE("the spark table of a build with no phaser is stale after an edit of its bore, its stroke or its redline",
          "[engine][sim][bake]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    staleAfterEach(sim, "twin-cam-roadster-18.json",
                   {{"engine.stroke", -1.1}, {"engine.bore", -1.1}, {"engine.redlineSpeed", -1.1},
                    {"engine.redlineTrim", 500.0}, {"ecu.limiter.speed", -1.1}, {"engine.custom", 0.0}});
}

// The owner's cam handles stand on this (the lead's ruling, 22 Dec): with its intake durations a tenth shorter the
// supercharged V8 knocked on its old table, 48 knocks in 38 cycles at 1050 rpm at full throttle, and not at all on one
// baked for that cam; and the table read "baked". The whole section is in the key; here a field of each kind in it.
TEST_CASE("the spark table of a build with no phaser is stale after an edit of its valves or its cams", "[engine][sim][bake]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    staleAfterEach(sim, "supercharged-v8-62.json",
                   {{"valve.inDurSeat", -0.9}, {"valve.inDur1mm", -0.9}, {"valve.inLift", -1.1}, {"valve.inCentre", -1.05},
                    {"valve.exDurSeat", -1.1}, {"valve.dIn", -0.9}, {"valve.portIn", -1.1}, {"valve.springRate", -1.1},
                    {"valve.inKind", 1.0}, {"valve.freeInClose", -0.95}, {"valve.stages", 1.0},
                    {"valve.inDurSeatB", -0.95}, {"valve.stageSpeed", -0.9}, {"valve.auxOn", 1.0},
                    {"valve.liftControl", 1.0}, {"valve.model", 0.0}});
}

TEST_CASE("a loaded build plays on no table this service did not see current; a first launch as before",
          "[engine][sim][bake]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    ShippedV12 v(compiled(simDir(), {}, error));
    CalibrationBakeService bakes(v.sim, slowToStart());
    REQUIRE(bakes.consider(v.build) == KnockBakeState::Current);
    // another build loaded, its tables stale here (baked elsewhere: another key)
    Build other(v.sim->fields());
    std::vector<std::string> warnings;
    REQUIRE(other.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/economy-four-15.json",
                           BuildPart::Whole, warnings, error));
    other.set("ecu.maps.knockLimitKey", 12345.0);
    other.set("ecu.maps.camInKey", 12345.0);
    CHECK(bakes.consider(other) == KnockBakeState::Waiting);
    CHECK(other.get("ecu.maps.knockLimitAuto") == 1.0);
    CHECK(other.get("ecu.maps.camInAuto") == 1.0);
    BakeStatus s = bakes.status();
    CHECK_FALSE(s.sparkStale);
    CHECK_FALSE(s.camStale);
    CHECK(s.sparkSetAsideBy == "not seen current here");
    CHECK(s.camSetAsideBy == "not seen current here");
    // the V12 again, as it was: its tables seen current, current at once
    CHECK(bakes.consider(v.build) == KnockBakeState::Current);
    // a first launch: a new service, a stale build: set aside as before
    CalibrationBakeService fresh(v.sim, slowToStart());
    v.build.set("engine.compression", v.build.get("engine.compression") - 0.5);
    CHECK(fresh.consider(v.build) == KnockBakeState::Waiting);
    CHECK(v.build.get("ecu.maps.knockLimitAuto") == 1.0);
    CHECK(fresh.status().sparkSetAsideBy == "not seen current here");
}

TEST_CASE("the wait for the edits to rest: the floor, a share of the expected bake at the measured rate, the ceiling",
          "[engine][sim][bake]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    ShippedV12 v(compiled(simDir(), {}, error));
    const double compression = v.build.get("engine.compression");
    // no rate measured yet: the floor
    {
        CalibrationBakeService bakes(v.sim, slowToStart(30.0));
        REQUIRE(bakes.consider(v.build) == KnockBakeState::Current);
        v.build.set("engine.compression", compression - 0.5);
        bakes.consider(v.build);
        CHECK(bakes.status().waitSeconds == 30.0);
        v.build.set("engine.compression", compression);
        REQUIRE(bakes.consider(v.build) == KnockBakeState::Current);
    }
    // a rate: the share of the expected bake, within the floor and the ceiling
    for (const double rate : {0.01, 0.5, 100.0})
    {
        CalibrationBakeOptions o;
        o.lowered = false;   // what a bake computes, not the application's road: at our priority (Bake.h)
        o.debounceSeconds = 1.5;
        o.debounceMostSeconds = 15.0;
        o.secondsPerPoint = rate;
        CalibrationBakeService bakes(v.sim, o);
        REQUIRE(bakes.consider(v.build) == KnockBakeState::Current);
        v.build.set("engine.compression", compression - 0.5);
        bakes.consider(v.build);
        const BakeStatus s = bakes.status();
        INFO("rate " << rate << " s a point: wait " << s.waitSeconds << " s");
        CHECK(s.waitSeconds >= 1.5);
        CHECK(s.waitSeconds <= 15.0);
        if (rate == 0.01)
            CHECK(s.waitSeconds == 1.5);    // a fast machine: the floor
        if (rate == 100.0)
            CHECK(s.waitSeconds == 15.0);   // a slow one: the ceiling
        if (rate == 0.5)
            CHECK((s.waitSeconds > 1.5 && s.waitSeconds < 15.0));
        CHECK(s.secondsLeft <= s.waitSeconds);
        v.build.set("engine.compression", compression);
        REQUIRE(bakes.consider(v.build) == KnockBakeState::Current);   // undone: no bake
    }
    // a load (nothing plays meanwhile): the floor whatever the rate
    {
        CalibrationBakeOptions o;
        o.lowered = false;   // what a bake computes, not the application's road: at our priority (Bake.h)
        o.debounceSeconds = 1.5;
        o.secondsPerPoint = 100.0;
        CalibrationBakeService bakes(v.sim, o);
        Build other(v.sim->fields());
        std::vector<std::string> warnings;
        REQUIRE(other.load(v.build.save(), BuildPart::Whole, warnings, error));
        other.set("ecu.maps.knockLimitKey", 12345.0);
        bakes.consider(other);
        CHECK(bakes.status().waitSeconds == 1.5);
        CHECK(other.get("ecu.maps.knockLimitAuto") == 1.0);
    }
}

TEST_CASE("edits a little apart start one bake; one undone during the wait starts none; the service may go while it "
          "waits",
          "[engine][sim][bake]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    ShippedV12 v(compiled(simDir(), {}, error));
    const double compression = v.build.get("engine.compression");
    // a rate that makes the wait 4 s (the ceiling); three edits 1.6 s apart: under the old 1.5 s each would have
    // started a bake of its own, cancelled by the next
    {
        CalibrationBakeOptions o;
        o.lowered = false;   // what a bake computes, not the application's road: at our priority (Bake.h)
        o.debounceSeconds = 1.5;
        o.debounceMostSeconds = 4.0;
        o.secondsPerPoint = 100.0;
        CalibrationBakeService bakes(v.sim, o);
        REQUIRE(bakes.consider(v.build) == KnockBakeState::Current);
        // The debounce runs on the service's real clock (no clock can be put in: host/ is frozen), so "no bake yet" is
        // judged only where the clock let it be: the time since the edit is taken before the edit and read after the
        // status, so under 4.0 s by it is under 4.0 s by the service's too; and the edit before's, read after this edit's
        // consider(), so that its wait cannot have ended unseen (H2, 22 Dec: a pause between a check and the next edit).
        // A runner that slept past the wait (M3's audit, row 8: 2.4 s of margin a sleep) says so and judges no further:
        // never a red for a slow machine.
        std::string movedBy;
        bool judged = true;
        const auto notJudged = [&](double seconds) {
            std::printf("debounce: %.2f s since an edit, the wait is 4.0 s: not judged on this machine\n", seconds);
            judged = false;
        };
        std::chrono::steady_clock::time_point before{};   // the edit before this one (H2: the wait it began may end too)
        for (int k = 1; k <= 3 && judged; ++k)
        {
            const auto edited = std::chrono::steady_clock::now();
            v.build.set("engine.compression", compression - 0.1 * k);
            bakes.consider(v.build);
            if (k > 1)
            {
                const double gap = std::chrono::duration<double>(std::chrono::steady_clock::now() - before).count();
                if (gap >= 4.0)   // the wait the edit before began may have ended before this one restarted it
                {
                    notJudged(gap);
                    break;
                }
            }
            before = edited;
            CHECK(bakes.status().waitSeconds == 4.0);
            if (k > 1)
            {
                CHECK(bakes.status().restarted);   // the wait started again, by this field
                movedBy = bakes.status().restartedBy;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(1600));
            const int started = bakes.status().bakesStarted;
            const double since = std::chrono::duration<double>(std::chrono::steady_clock::now() - edited).count();
            if (since >= 4.0)
            {
                notJudged(since);
                break;
            }
            CHECK(started == 0);
        }
        if (judged)
        {
            CHECK(movedBy == "spec.engine.compression");
            const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(30);   // a guard: a state
            while (bakes.status().bakesStarted == 0 && std::chrono::steady_clock::now() < until)
                std::this_thread::sleep_for(std::chrono::milliseconds(20));
            CHECK(bakes.status().bakesStarted == 1);
        }
        // the service goes while it bakes: its cancel ends it (the crash cases of 27 Nov cover what the bake does)
        v.build.set("engine.compression", compression);
    }
    // undone during the wait: none starts
    {
        CalibrationBakeOptions o;
        o.lowered = false;   // what a bake computes, not the application's road: at our priority (Bake.h)
        o.debounceSeconds = 1.0;
        CalibrationBakeService bakes(v.sim, o);
        REQUIRE(bakes.consider(v.build) == KnockBakeState::Current);
        v.build.set("engine.compression", compression - 0.5);
        bakes.consider(v.build);
        v.build.set("engine.compression", compression);
        CHECK(bakes.consider(v.build) == KnockBakeState::Current);
        // (one-sided: a sleep longer than asked only waits longer past the 1.0 s debounce; no machine makes it red)
        std::this_thread::sleep_for(std::chrono::milliseconds(1500));
        CHECK(bakes.status().bakesStarted == 0);
        CHECK(bakes.state() == KnockBakeState::Current);
    }
    // the service goes while it waits: at once, no bake
    {
        auto bakes = std::make_unique<CalibrationBakeService>(v.sim, slowToStart());
        REQUIRE(bakes->consider(v.build) == KnockBakeState::Current);
        v.build.set("engine.compression", compression - 0.5);
        bakes->consider(v.build);
        const auto t0 = std::chrono::steady_clock::now();
        bakes.reset();
        CHECK(std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count() < 2.0);
        v.build.set("engine.compression", compression);
    }
}

namespace
{
    // A host of the real program started warm, not held (LoadOptions::initial), running at idle; `blocks` of 512
    double oilAfter(SimHost& host, int blocks)
    {
        std::vector<float> l(512), r(512);
        for (int i = 0; i < blocks; ++i)
        {
            host.process(l.data(), r.data(), 512);
            host.service();
        }
        TelemetryFrame t;
        REQUIRE(host.telemetry(t));
        return tel(host, t, "tel.engine.oilTemperature");
    }
} // namespace

TEST_CASE("an engine started warm (LoadOptions::initial): its working temperatures at the first block, then its own",
          "[engine][sim][simhost]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    SimHost host;
    LoadOptions load = offline(48000.0, 512);
    load.initial = warmEngine();
    REQUIRE(host.attach(sim, load, error));
    SimControls c;
    c.mode = 1;
    c.ignition = 2;
    host.setControls(c);
    const double first = oilAfter(host, 1);
    CHECK(first == Catch::Approx(378.0).margin(0.5));   // the thermostat's 368 and 10
    c.ignition = 1;
    host.setControls(c);
    const double later = oilAfter(host, static_cast<int>(30.0 * 48000.0 / 512));
    INFO("oil " << first << " K at the first block, " << later << " K after 30 s at idle");
    CHECK(std::fabs(later - first) > 0.01);   // not held (a held value stays 378 exactly): it moved by itself
    CHECK(later > 340.0);                     // and from warm, not from cold
}

TEST_CASE("a quality change keeps the engine's heat as it was, not its initial temperatures", "[engine][sim][simhost][nightly]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    SimHost host;
    LoadOptions load = offline(48000.0, 512);
    load.initial = warmEngine();
    REQUIRE(host.attach(sim, load, error));
    SimControls c;
    c.mode = 1;
    c.ignition = 2;
    host.setControls(c);
    oilAfter(host, 100);
    c.ignition = 1;
    host.setControls(c);
    const double before = oilAfter(host, static_cast<int>(30.0 * 48000.0 / 512));
    if (!host.setQuality(SimHost::Quality::Economy, error))
        SKIP("the program does not take TEE_ENGINE_RATE_48000: " << error);
    const double after = oilAfter(host, 20);
    INFO("oil " << before << " K before the swap, " << after << " K after it");
    CHECK(after == Catch::Approx(before).margin(0.2));
    CHECK(std::fabs(after - 378.0) > 0.05);   // not its initial value again
}

TEST_CASE("the knock limit's corrections: a cell whose mean retard was over 12 degrees measured again with the table "
          "applied, its residual added, said when it still knocks",
          "[engine][sim][bake][nightly]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    Build build(sim->fields());
    std::vector<std::string> warnings;
    REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR)
                               / "content/builds/archetypes/straight-six-twin-turbo-30.json",
                           BuildPart::Whole, warnings, error));
    unbaked(build);   // as before the content's tables were baked
    if (build.fieldOf("ecu.maps.knockLimitAuto") < 0)
        SKIP("the program has no knock-limit table yet");
    KnockBakeOptions options;
    // the speeds where the six's retard sits at its ceiling (N2's proof: 2450 rpm), pinned: on a grid between the idle
    // and the redline they moved with the top speed's margin (300 rpm since bda6a728), and the largest mean fell to 11.2
    options.predict.speeds = {2200.0 * M_PI / 30.0, 2450.0 * M_PI / 30.0, 2686.0 * M_PI / 30.0, 3000.0 * M_PI / 30.0};
    options.speeds = 4;
    options.pedals = {1.0};
    options.boostSteps = 1;   // the build's own level: where the retard sits at its ceiling
    PlanCount count;   // through its corrections passes: each said before its points
    count.attach(options);
    KnockBakeResult r;
    REQUIRE(bakeKnockLimit(sim, build, options, r, error));
    count.check();
    int corrected = 0;
    for (std::size_t s = 0; s < r.measured.size(); ++s)
        for (const KnockBakeCell& c : r.measured[s])
        {
            INFO("speed " << r.speeds[s] << ": mean " << c.retardMean << ", corrections " << c.corrections
                          << ", residual " << c.residual << ", cell " << c.limit);
            if (c.valid && c.retardMean > options.correctAbove)
            {
                CHECK(c.corrections >= 1);
                CHECK(c.corrections <= options.corrections);
                CHECK(c.limit >= c.retardMean + options.margin);
                CHECK(c.stillKnocking == (c.residual >= options.knockLimit));
                ++corrected;
            }
            else
            {
                CHECK(c.corrections == 0);
                CHECK_FALSE(c.stillKnocking);
            }
        }
    CHECK(corrected >= 1);   // the six at its full boost has a cell at the ceiling (N2's proof: 2450 rpm)
    REQUIRE(r.stillKnocking.size() == r.speeds.size());
}

TEST_CASE("the first frame of every telemetry field is a value the program wrote: finite, and no denormal garbage",
          "[engine][sim][simhost]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    const auto written = [](double v) {
        return std::isfinite(v) && (v == 0.0 || std::fabs(v) >= static_cast<double>(std::numeric_limits<float>::min()));
    };
    // the host's: a timeline's rows, every number of the tel block (no columns asked), its first block a short one
    SimHost host;
    REQUIRE(host.attach(sim, offline(48000.0, 512), error));
    Build build(sim->fields());
    build.attach(&host);
    Timeline timeline;
    timeline.seconds = 0.05;
    timeline.block = 512;
    timeline.events.push_back({0.0, TimelineEvent::Kind::Control, "ignition", 2.0, {}, 0.0});
    timeline.events.push_back({0.001, TimelineEvent::Kind::Control, "mode", 1.0, {}, 0.0});
    RunResult run;
    REQUIRE(runTimeline(host, build, timeline, {}, run, error));
    REQUIRE(run.rowTime.size() >= 2);
    for (std::size_t c = 0; c < run.columns.size(); ++c)
    {
        INFO(run.columns[c] << " at the first frame: " << run.at(0, c));
        CHECK(written(run.at(0, c)));
    }
    // K3's EnginePlayer's: each telemetry field before and after its first call
    auto player = EnginePlayer::create(compiled(simDir(), {}, error), 48000.0, error);   // (the run's one compile)
    REQUIRE(player != nullptr);
    for (std::size_t k = 0; k < player->telemetryNames().size(); ++k)
    {
        INFO(player->telemetryNames()[k] << " before the first call: " << player->telemetry(k));
        CHECK(written(player->telemetry(k)));
    }
}

// The cam bake without a knock gate, its ties inside a point's floor to the neighbours' choice (the lead's rulings,
// 25 Nov, from C's trace of P's knock-limit pass). The economy four's cam baked twice: on knock control alone and on
// its own baked spark table. The old gate (a cell set aside at 2 degrees of control's retard over parked's) chose 10
// degrees alone at 1786 rpm and 35 on the table: the table's cell knows the speed and load, not the cam, so every
// advance gave up the same 7.2 degrees there. On knock-limited torque the two bakes choose the same advance at every
// speed. Their torques differ by the spark (the table's margin of 2 degrees over the mean retard against control's
// sawtooth): stated, not bounded
// Restated on its property (25 Nov, the bake's nightly red at 2571 rpm: on knock control alone 40 deg, 134.7 N m; on its
// table 30 deg, 133.6, 0.6 % under that row's best, to match its neighbour; on control alone 30 deg would cost 1.04 %):
// the rule (v3) lets a row give up capLoss of its own best to match its neighbours (1 %: judgement, the lead's ruling),
// so the same angle both ways was more than the rule promises at the cap's edge. What it promises (the lead's form,
// with C): each bake's choice within capLoss of its own row's best, and the two bakes' torques at their choices within
// capLoss and the point's floor of each other (the two sparks' cells differ by some 1 % for reasons not the choice). It
// still bites: a pick some 3 % under a row's best fails, and so does v2's knock gate chosen from the same cells.
TEST_CASE("the cam bake on the economy four: on its spark table and on knock control alone each choice within the cap "
          "of its row's best and the two within the cap and the floor of each other",
          "[engine][sim][bake][nightly]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    Build build(sim->fields());
    std::vector<std::string> warnings;
    REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/economy-four-15.json",
                           BuildPart::Whole, warnings, error));
    if (build.fieldOf("ecu.maps.knockLimitAuto") < 0)
        SKIP("the program has no knock-limit table yet");
    build.set("ecu.maps.knockLimitAuto", 1.0);
    build.set("ecu.maps.camInAuto", 1.0);
    // its spark table, at full throttle over the cam's speeds
    KnockBakeOptions ko;
    ko.pedals = {1.0};
    ko.boostSteps = 0;
    ko.speeds = 6;
    ko.predict.from = 1500.0 * M_PI / 30.0;
    ko.predict.to = 3000.0 * M_PI / 30.0;
    KnockBakeResult kr;
    REQUIRE(bakeKnockLimit(sim, build, ko, kr, error));
    Build tabled(build.fields());
    REQUIRE(tabled.load(build.save(), BuildPart::Whole, warnings, error));
    REQUIRE(applyKnockLimit(tabled, kr, error));
    CamBakeOptions co;
    co.step = 5.0;
    co.halfSteps = false;
    co.accept = false;
    co.predict.speeds = {1786.0 * M_PI / 30.0, 2571.0 * M_PI / 30.0};
    CamBakeResult a, b;
    REQUIRE(bakeIntakeCam(sim, build, co, a, error));
    REQUIRE(bakeIntakeCam(sim, tabled, co, b, error));
    REQUIRE(a.speeds.size() == 2);
    REQUIRE(b.speeds.size() == 2);
    bool knocked = false, gateBites = false;
    // the loss of `adv`'s cell against the row's best, on result `on`
    const auto loss = [](const CamBakeResult& on, double adv, std::size_t s) {
        double best = 0.0, at = 0.0;
        for (std::size_t c = 0; c < on.advances.size(); ++c)
        {
            best = std::max(best, on.torque[c][s]);
            if (std::fabs(on.advances[c] - adv) < 1e-6)
                at = on.torque[c][s];
        }
        return best > 0.0 ? 1.0 - at / best : 1.0;
    };
    for (std::size_t s = 0; s < 2; ++s)
    {
        std::printf("[e] %.0f rpm: alone %.0f deg %.1f N m, on its table %.0f deg %.1f N m (%+.2f %%)\n",
                    a.speeds[s] * 30.0 / M_PI, a.best[s], a.bestTorque[s], b.best[s], b.bestTorque[s],
                    100.0 * (b.bestTorque[s] / a.bestTorque[s] - 1.0));
        for (const CamBakeResult* r : {&a, &b})
        {
            std::printf("[e]   %s, deg:N m/spark given up:", r == &a ? "alone" : "table");
            for (std::size_t c = 0; c < r->advances.size(); ++c)
            {
                std::printf(" %.0f:%.1f/%.1f", r->advances[c], r->torque[c][s], r->knock[c][s]);
                knocked = knocked || r->knock[c][s] >= 2.0;
            }
            std::printf("\n");
        }
        INFO(s);
        // (1) each bake's own choice within capLoss of its own row's best
        CAPTURE(loss(a, a.best[s], s), loss(b, b.best[s], s));
        CHECK(loss(a, a.best[s], s) <= co.capLoss);
        CHECK(loss(b, b.best[s], s) <= co.capLoss);
        // (2) the two bakes' torques at their choices within capLoss and the floor of each other
        const double apart = std::fabs(a.bestTorque[s] - b.bestTorque[s]) / std::max(a.bestTorque[s], b.bestTorque[s]);
        CAPTURE(apart);
        CHECK(apart <= co.capLoss + co.floor);
        // (3) it bites: the cell nearest 3 % under the row's best, and v2's knock gate (the least spark given up, then
        // the best torque) chosen from the same cells, each fail (1)
        for (const CamBakeResult* r : {&a, &b})
        {
            std::size_t near3 = 0, g = 0;
            for (std::size_t c = 0; c < r->advances.size(); ++c)
            {
                if (std::fabs(loss(*r, r->advances[c], s) - 0.03) < std::fabs(loss(*r, r->advances[near3], s) - 0.03))
                    near3 = c;
                if (r->knock[c][s] < r->knock[g][s] - 1e-9
                    || (std::fabs(r->knock[c][s] - r->knock[g][s]) <= 1e-9 && r->torque[c][s] > r->torque[g][s]))
                    g = c;
            }
            CAPTURE(loss(*r, r->advances[near3], s));
            CHECK(loss(*r, r->advances[near3], s) > co.capLoss);   // a 3 % pick is refused
            gateBites = gateBites || loss(*r, r->advances[g], s) > co.capLoss;
        }
    }
    CHECK(knocked);     // (the case is one where the engine knocks: else it proves nothing about a gate)
    CHECK(gateBites);   // (the property fails v2's gate on these cells: it would catch a choice that follows the spark)
}

TEST_CASE("the calibration baked in the background: the spark, the cam on that spark, the spark again; applied, both "
          "current; an edit makes both stale",
          "[engine][sim][bake][nightly]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    Build build(sim->fields());
    std::vector<std::string> warnings;
    REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/v12-65.json",
                           BuildPart::Whole, warnings, error));
    unbaked(build);   // as before the content's tables were baked
    if (build.fieldOf("ecu.maps.camInKey") < 0 || build.fieldOf("ecu.maps.knockLimitKey") < 0)
        SKIP("the program has no knock-limit or cam key yet");
    REQUIRE(build.get("valve.inPhaseRange") > 0.0);
    CalibrationBakeOptions options;   // small, for the test
    options.lowered = false;   // what a bake computes, not the application's road: at our priority (Bake.h)
    options.spark.speeds = 3;
    options.spark.pedals = {1.0};
    options.cam.step = 25.0;
    options.cam.predict.points = options.cam.predict.coarse = 3;
    options.debounceSeconds = 0.05;
    CalibrationBakeService bakes(sim, options);

    CHECK(bakes.consider(build) != KnockBakeState::Current);   // nothing baked: stale, asked
    CHECK(build.get("ecu.maps.knockLimitAuto") == 1.0);
    std::set<std::string> stages;
    bool applied = false;
    const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(300);
    while (!applied && std::chrono::steady_clock::now() < until)
    {
        REQUIRE(bakes.state() != KnockBakeState::Failed);
        if (const std::string st = bakes.stage(); !st.empty())
            stages.insert(st);
        applied = bakes.takeAndApply(build, error);
        INFO(error);
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }
    REQUIRE(applied);
    CHECK(intakeCamCurrent(build, *sim));
    CHECK(knockLimitCurrent(build, *sim));
    CHECK(bakes.consider(build) == KnockBakeState::Current);   // spark, cam, spark: and it ends
    INFO("stages seen: " << stages.size());
    CHECK(stages.count("cam") == 1);

    // an edit of what moves both (the compression): both stale, a bake asked; both seen current here and the edit
    // moving neither's axes, so both play on while it bakes (the owner's choice 27 Nov: before, both were set aside)
    build.set("engine.compression", build.get("engine.compression") - 0.5);
    CHECK(bakes.consider(build) != KnockBakeState::Current);
    CHECK(build.get("ecu.maps.knockLimitAuto") == 0.0);
    CHECK(build.get("ecu.maps.camInAuto") == 0.0);
    CHECK(bakes.status().sparkStale);
    CHECK(bakes.status().camStale);
}

// The calibration's own chain (spark, cam, spark again) on the hot vee: its last table is not 0.0 where a bake from no
// table knocks (P and VER, 24 Dec: the spark map again baked over the first stage's table and wrote 0.0 there, the
// full-boost cells 19.6 / 15.0 at 2571 / 3357 rpm; the same chain as cams.py's). A cam baked between may move a cell,
// never to nothing where it knocked by 4 degrees or more.
TEST_CASE("the calibration's spark map again is measured with no table: on the hot vee no cell is 0.0 where a bake from "
          "no table knocks",
          "[engine][sim][bake][nightly]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    Build build(sim->fields());
    std::vector<std::string> warnings;
    REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/twin-turbo-hot-vee-v8-40.json",
                           BuildPart::Whole, warnings, error));
    unbaked(build);
    REQUIRE(build.get("valve.inPhaseRange") > 0.0);
    CalibrationBakeOptions options;   // small, for the test
    options.spark.speeds = 5;
    options.spark.pedals = {1.0};
    options.cam.step = 25.0;
    options.cam.predict.points = options.cam.predict.coarse = 3;
    options.debounceSeconds = 0.05;

    // the first stage's table, as the service's first stage bakes it: from no table
    Build fresh(sim->fields());
    REQUIRE(fresh.load(build.save(), BuildPart::Whole, warnings, error));
    KnockBakeResult first;
    REQUIRE(bakeKnockLimit(sim, fresh, options.spark, first, error));

    CalibrationBakeService bakes(sim, options);
    CHECK(bakes.consider(build) != KnockBakeState::Current);
    bool applied = false;
    const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(900);
    while (!applied && std::chrono::steady_clock::now() < until)
    {
        REQUIRE(bakes.state() != KnockBakeState::Failed);
        applied = bakes.takeAndApply(build, error);
        INFO(error);
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
    REQUIRE(applied);
    REQUIRE(knockLimitCurrent(build, *sim));
    // the table as applied (its cells by [speed][load], as the bake writes them: the same speeds as the first stage's
    // grid; the loads' axis the most a sample read, so a cell's row and column, not its load to the digit)
    const int m = build.fieldOf("ecu.maps.knockLimit");
    REQUIRE(m >= 0);
    const FieldInfo& f = build.fields().all()[static_cast<std::size_t>(m)];
    const std::vector<double>& v = build.values(m);
    std::size_t z = 0, at = 0, nx = 0, ny = 0;
    for (const FieldInfo::Leaf& leaf : f.leaves)
    {
        if (leaf.name == "z")
            z = at;
        else if (leaf.name == "nx" && at < v.size())
            nx = static_cast<std::size_t>(v[at]);
        else if (leaf.name == "ny" && at < v.size())
            ny = static_cast<std::size_t>(v[at]);
        at += leaf.count;
    }
    REQUIRE(nx == first.limit.size());
    int knocked = 0, zeroed = 0;
    for (std::size_t s = 0; s < first.limit.size(); ++s)
        for (std::size_t j = 0; j < first.limit[s].size() && j < ny; ++j)
            if (first.limit[s][j] >= 4.0)
            {
                ++knocked;
                if (v[z + s * 16 + j] == 0.0)
                    ++zeroed;
            }
    CAPTURE(knocked, zeroed);
    REQUIRE(knocked > 0);
    CHECK(zeroed == 0);
}

// The CalibrationBakeService under the owner's hand: an edit lands while a bake runs, in each of its phases (the spark
// map; the cam's sweep, its last curve; the cam's stage rows; its half steps; its acceptance; the spark map again), and
// at last the service goes while it bakes. Each edit cancels the bake in progress (the build changed) and asks one of the
// edited build: the app stays up and the service bakes the next build, never Failed. (The owner's app on 25 and 26 Nov
// died in bakeIntakeCam on such an edit.) The turbo four: two-stage cams and an intake phaser, so every phase runs.
TEST_CASE("the calibration bake service survives an edit in every phase of a bake and bakes the next build",
          "[engine][sim][bake][nightly]")
{
    // the default run's guards beside it: "a cam bake cancelled inside its sweep's last curve says cancelled" and
    // "... inside its stage rows says cancelled" (the two crashes, on the bake's own functions)
    // Before the fix this case read past a short row (a cancel lands after a curve's first point, so the row is short,
    // not empty): no segfault in a plain build, but built with -D_GLIBCXX_ASSERTIONS it aborted at the cam's sweep
    // ("__n < this->size()"); the two default cases' rows are empty and segfault in any build. With the fix it passes in
    // both builds.
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    std::vector<std::string> warnings;
    Build base(sim->fields());
    REQUIRE(base.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/turbo-four-20-gdi.json",
                          BuildPart::Whole, warnings, error));
    unbaked(base);
    // (the service counts each stage's points itself, progress(); it owns the bakes' onPoint)
    CalibrationBakeOptions options;   // small: every phase in a few points
    options.lowered = false;   // what a bake computes, not the application's road: at our priority (Bake.h)
    options.debounceSeconds = 0.0;
    options.spark.speeds = 2;
    options.spark.pedals = {1.0};
    options.spark.boostSteps = 1;
    options.spark.corrections = 1;
    options.spark.predict.threads = 1;
    options.cam.step = 50.0;
    options.cam.predict.points = options.cam.predict.coarse = 2;
    options.cam.predict.threads = 1;
    options.cam.predict.shares = 1;
    struct Phase
    {
        const char* stage;   // the service's stage() while it runs
        int after;           // the edit once this many of the stage's points are measured
        const char* name;
    };
    // the cam's points, one thread and one share: the sweep 2 curves of 2 (1 to 4), the stage rows 2 advances of 2 (5
    // to 8), then its half steps and its acceptance's two curves
    const Phase phases[] = {{"spark map", 1, "the spark map"},       {"cam", 3, "the cam's sweep, its last curve"},
                            {"cam", 7, "the cam's stage rows"},       {"cam", 9, "the cam's half steps"},
                            {"cam", 11, "the cam's half steps or acceptance"},
                            {"cam", 13, "the cam's acceptance"},      {"spark map again", 1, "the spark map again"}};
    auto service = std::make_unique<CalibrationBakeService>(sim, options);
    int edits = 0;
    const auto edited = [&](int n) {
        auto b = std::make_unique<Build>(sim->fields());
        std::vector<std::string> w;
        std::string e;
        REQUIRE(b->load(base.save(), BuildPart::Whole, w, e));
        b->set("engine.compression", base.get("engine.compression") - 0.1 * n);   // a build of its own: a bake of its own
        return b;
    };
    auto build = edited(edits);
    service->consider(*build);
    for (const Phase& phase : phases)
    {
        INFO("an edit in " << phase.name);
        // wait for the stage, then for its points (the stage's own count, from its start)
        bool reached = false;
        const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(600);
        while (std::chrono::steady_clock::now() < until)
        {
            REQUIRE(service->state() != KnockBakeState::Failed);
            if (service->state() == KnockBakeState::Ready)
                break;   // this bake ended before the phase (a phase this build's grid did not need)
            if (service->stage() == phase.stage && service->progress().done >= phase.after)
            {
                reached = true;
                break;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
        }
        const int at = service->progress().done;
        std::printf("calibration bake: %s %s (the stage's points %d)\n", phase.name,
                    reached ? "edited" : "not reached: the bake ended first", at);
        // the edit, as the owner makes one: the bake in progress set aside, a bake of the edited build asked
        build = edited(++edits);
        service->consider(*build);
        // the service bakes the next build: its spark map under way, a point of it measured (a state, not a time)
        const auto next = std::chrono::steady_clock::now() + std::chrono::seconds(180);
        bool baking = false;
        while (!baking && service->state() != KnockBakeState::Failed && std::chrono::steady_clock::now() < next)
        {
            baking = service->state() == KnockBakeState::Baking && service->stage() == "spark map"
                     && service->progress().done > 0;
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
        CHECK(service->state() != KnockBakeState::Failed);
        CHECK(baking);
        CHECK(reached);   // every phase is met: a test that edits before its phase tests nothing
    }
    // and the service goes while it bakes (its destructor's cancel): no crash, no hang
    service.reset();
    SUCCEED("the service went while baking");
}

TEST_CASE("a prediction asked while a calibration bake runs goes first: its time within a stated factor of its time "
          "alone",
          "[engine][sim][bake][predict]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    std::vector<std::string> warnings;
    Build econ(sim->fields());
    REQUIRE(econ.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/economy-four-15.json",
                          BuildPart::Whole, warnings, error));
    unbaked(econ);   // as before the content's tables were baked
    Build turbo(sim->fields());
    REQUIRE(turbo.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/turbo-four-20-gdi.json",
                           BuildPart::Whole, warnings, error));
    unbaked(turbo);   // as before the content's tables were baked
    if (turbo.fieldOf("ecu.maps.knockLimitAuto") < 0)
        SKIP("the program has no knock-limit table yet");
    PredictOptions po;
    po.points = 8;      // long enough that a bake not yielding makes several points meanwhile
    po.coarse = 2;
    po.threads = 2;
    po.cacheSize = 0;   // every request measured
    const auto refinedAfter = [&](PredictService& predict, Build& b) {
        const auto t0 = std::chrono::steady_clock::now();
        predict.request(b);
        PredictCurve curve;
        const auto until = t0 + std::chrono::seconds(120);
        while (std::chrono::steady_clock::now() < until)
        {
            if (predict.take(curve) && curve.refined)
                break;
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
        REQUIRE(curve.refined);
        return std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    };
    PredictService predict(sim, po);
    const double alone = refinedAfter(predict, econ);
    econ.set("engine.compression", econ.get("engine.compression") - 0.1);   // another curve: not from the cache

    CalibrationBakeOptions bo;
    bo.lowered = false;   // what a bake computes, not the application's road: at our priority (Bake.h)
    bo.debounceSeconds = 0.0;
    bo.bakeCam = false;
    bo.spark.predict.threads = 2;
    CalibrationBakeService bakes(sim, bo);
    bakes.yieldTo(predict);
    bakes.consider(turbo);
    const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(30);
    while (bakes.state() != KnockBakeState::Baking && std::chrono::steady_clock::now() < until)
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    REQUIRE(bakes.state() == KnockBakeState::Baking);
    // the bake's workers under way: a point of it measured (a state, not a time)
    const auto working = std::chrono::steady_clock::now() + std::chrono::seconds(60);
    while (bakes.progress().done == 0 && std::chrono::steady_clock::now() < working)
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    REQUIRE(bakes.progress().done > 0);
    const int bakedBefore = bakes.progress().done;
    const double during = refinedAfter(predict, econ);
    const int bakedDuring = bakes.progress().done - bakedBefore;
    INFO("the curve alone " << alone << " s, with a bake running " << during << " s");
    std::printf("predicted curve alone %.2f s, with a calibration bake running (yielding) %.2f s; bake points meanwhile %d\n",
                alone, during, bakedDuring);
    // the bake waits between its points: the curve waits at most for the points under way (some 0.3 s each)
    CHECK(during <= 2.5 * alone + 1.0);
    // and the yield itself, whatever the machine's cores (on four, the two services' threads do not even compete):
    // while the curve was wanted the bake finished only the points under way, one a worker (one more, if a worker
    // ended a point and began the next in the instant before the curve's flag went up), and began none. Not yielding
    // (its wait taken out by hand), it made 5 over this curve on four cores
    INFO("bake points while the curve was wanted: " << bakedDuring);
    CHECK(bakedDuring <= bo.spark.predict.threads + 1);
    // the PredictService may go first (a reload that makes it again): the bake holds its flag, not the service
    {
        PredictService other(sim, po);
        bakes.yieldTo(other);
        other.request(econ);   // busy when it goes: its going must let the bake go on
        const auto busyBy = std::chrono::steady_clock::now() + std::chrono::seconds(10);
        while (!other.busy() && std::chrono::steady_clock::now() < busyBy)
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        REQUIRE(other.busy());
    }
    // the bake goes on, reading the flag of a service that is gone (a state, not a time): more points than were under
    // way when it went (those end and count before their wait), so one begun after it, or the bake finished
    const int before = bakes.progress().done;
    const auto moved = std::chrono::steady_clock::now() + std::chrono::seconds(60);
    const auto past = [&] {
        const KnockBakeState s = bakes.state();
        return s == KnockBakeState::Ready || s == KnockBakeState::Failed
               || bakes.progress().done > before + bo.spark.predict.threads;
    };
    while (!past() && std::chrono::steady_clock::now() < moved)
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    REQUIRE(past());
    CHECK(bakes.state() != KnockBakeState::Failed);
    bakes.stopYielding();
}

TEST_CASE("a slowly spooling turbo diesel's unflagged predicted points at its lug are its long hold's within 4 %",
          "[engine][sim][predict][dyno][nightly]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    // the tractor's VGT takes 6 to 8 s to arrive: its stepped points held 20 s. Not about 1060 rpm: there the turbo
    // spools or not by the path to it (held 30 s: 1544 N m at 1058 rpm, 1917 to 2023 at 1061), a knife's edge of
    // the engine's own, not a reading of the predictor's
    // At 1100 rpm, since spec.ecu.afc 0.77, the held engine settles on the smoke limit (1922 N m) while the predictor's
    // boost hunts and does not settle (2664 to 2708): a point outside the bound must be flagged so, and one at least
    // (1300: 2735 against 2761) must be within it, flagged or not, so that flagging everything cannot pass.
    const int within = predictedMatchesSteps("tractor-15-inline-six.json", {115.19, 136.14}, 0.04, 20.0, true);
    CHECK(within >= 1);
}

TEST_CASE("a diesel has no spark table to bake: the calibration reads current, and nothing is asked", "[engine][sim][bake]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    Build build(sim->fields());
    std::vector<std::string> warnings;
    REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/tractor-15-inline-six.json",
                           BuildPart::Whole, warnings, error));
    if (build.fieldOf("ecu.maps.knockLimitAuto") < 0)
        SKIP("the program has no knock-limit table yet");
    REQUIRE(build.get("fuel.kind") == 1.0);   // diesel
    CalibrationBakeOptions options;
    options.lowered = false;   // what a bake computes, not the application's road: at our priority (Bake.h)
    options.debounceSeconds = 0.0;
    CalibrationBakeService bakes(sim, options);
    const double knockAuto = build.get("ecu.maps.knockLimitAuto");
    const KnockBakeState state = bakes.consider(build);
    if (build.fieldOf("valve.inPhaseRange") < 0 || build.get("valve.inPhaseRange") <= 0.0)
    {
        // no spark, no phaser: nothing to bake, nothing said. consider() decides at once (a stale build is Waiting
        // when it returns, and only then is the coordinator woken), so no wait is needed to know nothing was asked
        CHECK(state == KnockBakeState::Current);
        CHECK(bakes.state() == KnockBakeState::Current);
        CHECK(bakes.stage().empty());
    }
    else
        CHECK(bakes.stage() != "spark map");   // a phaser: its cam baked, never a spark map
    CHECK(build.get("ecu.maps.knockLimitAuto") == knockAuto);   // the spark table left as it was
}

namespace
{
    // A copy of sim/ in a scratch folder with one text replaced (the planted change), removed with the guard
    struct PlantedSim
    {
        std::filesystem::path dir;
        PlantedSim(const std::filesystem::path& root, const char* name, const char* file, const std::string& from,
                   const std::string& to)
        {
            dir = root / name;
            std::filesystem::remove_all(dir);
            std::filesystem::copy(simDir(), dir, std::filesystem::copy_options::recursive);
            const std::filesystem::path path = dir / file;
            std::ifstream in(path, std::ios::binary);
            std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
            in.close();
            const std::size_t at = text.find(from);
            REQUIRE(at != std::string::npos);
            REQUIRE(text.find(from, at + 1) == std::string::npos);
            text.replace(at, from.size(), to);
            std::ofstream out(path, std::ios::binary | std::ios::trunc);
            out << text;
        }
    };

    struct ScratchFolder
    {
        std::filesystem::path dir;
        explicit ScratchFolder(const char* name)
            : dir(std::filesystem::temp_directory_path() / (std::string(name) + "-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count())))
        {
            std::filesystem::create_directories(dir);
        }
        ~ScratchFolder()
        {
            std::error_code ec;
            std::filesystem::remove_all(dir, ec);
        }
    };

    // Runs the service on `build` until it has something to take (or `seconds`); the states it went through
    std::set<KnockBakeState> bakeUntilReady(CalibrationBakeService& service, Build& build, double seconds)
    {
        std::set<KnockBakeState> seen;
        seen.insert(service.consider(build));
        const auto until = std::chrono::steady_clock::now() + std::chrono::duration<double>(seconds);
        while (std::chrono::steady_clock::now() < until)
        {
            const KnockBakeState s = service.state();
            seen.insert(s);
            if (std::getenv("TEE_TRACE_BAKE") != nullptr)   // each state and stage as it comes
                if (static std::string last; last != std::string(knockBakeStateName(s)) + service.stage())
                {
                    last = std::string(knockBakeStateName(s)) + service.stage();
                    std::printf("  bake: %s %s\n", knockBakeStateName(s), service.stage().c_str());
                }
            if (s == KnockBakeState::Ready || s == KnockBakeState::Failed || s == KnockBakeState::Current)
                break;
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
        return seen;
    }
} // namespace

TEST_CASE("the verified reuse: a table baked under another program is checked, not baked, when the change cannot reach "
          "it; a change that moves it is baked again",
          "[engine][sim][bake][nightly]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    Build build(sim->fields());
    std::vector<std::string> warnings;
    REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/economy-four-15.json",
                           BuildPart::Whole, warnings, error));
    if (build.fieldOf("ecu.maps.knockLimitAuto") < 0)
        SKIP("the program has no knock-limit table yet");
    unbaked(build);
    const std::string unbakedJson = build.save();

    ScratchFolder scratch("tee-reuse");
    CalibrationBakeOptions options;
    options.lowered = false;   // what a bake computes, not the application's road: at our priority (Bake.h)
    options.debounceSeconds = 0.0;
    options.bakeCam = true;    // the cam's check too: its full-load row and a warm idle
    options.spark.pedals = {1.0};
    options.spark.speeds = 4;
    options.cacheDirectory = scratch.dir / "cache";
    options.idleScenarios = std::filesystem::path(TEE_SOURCE_DIR) / "content/validation/scenarios";

    // baked on today's program: a cache entry with its fields key and its check set
    std::vector<std::pair<std::string, std::vector<double>>> table;
    {
        CalibrationBakeService service(sim, options);
        const auto seen = bakeUntilReady(service, build, 300.0);
        REQUIRE(service.state() == KnockBakeState::Ready);
        CHECK(seen.count(KnockBakeState::Baking) == 1);
        REQUIRE(service.takeAndApply(build, error));
        CHECK(knockLimitCurrent(build, *sim));
        CHECK(intakeCamCurrent(build, *sim));
        CHECK_FALSE(service.lastWasChecked());
        BakedFields last;
        REQUIRE(service.lastSpark(last));
        CHECK(last.fieldsKey == knockLimitFieldsKey(build));
        CHECK(last.check.speeds.size() == 4);
        table = last.fields;
    }

    // a change the dyno cannot see (the listener's speed of sound): the table checked and taken, re-keyed, in seconds
    {
        PlantedSim planted(scratch.dir, "sim-listener", "listen/scene.fm", "const float c = 343.2f;",
                           "const float c = 343.0f;");
        const auto other = compiled(planted.dir, {}, error);
        INFO(error);
        REQUIRE(other != nullptr);
        REQUIRE(other->sourceHash() != sim->sourceHash());
        Build again(other->fields());
        REQUIRE(again.load(build.save(), BuildPart::Whole, warnings, error));
        CHECK_FALSE(knockLimitCurrent(again, *other));   // the exact key is the program's: stale
        CHECK(knockLimitFieldsKey(again) == knockLimitFieldsKey(build));
        CalibrationBakeService service(other, options);
        const auto t0 = std::chrono::steady_clock::now();
        const auto seen = bakeUntilReady(service, again, 120.0);
        const double wall = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
        REQUIRE(service.state() == KnockBakeState::Ready);
        CHECK(seen.count(KnockBakeState::Checking) == 1);
        REQUIRE(service.takeAndApply(again, error));
        CHECK(service.lastWasChecked());
        CHECK(knockLimitCurrent(again, *other));
        CHECK(intakeCamCurrent(again, *other));   // the cam checked too (its row and the warm idle)
        CHECK(seen.count(KnockBakeState::Baking) == 0);
        BakedFields last;
        REQUIRE(service.lastSpark(last));
        CHECK(last.checked);
        for (const auto& [path, values] : table)
            if (path != "ecu.maps.knockLimitKey")
            {
                INFO(path);
                CHECK(again.values(again.fieldOf(path)) == values);   // the same table, not another bake
            }
        std::printf("the verified reuse: a listener-only change checked in %.1f s\n", wall);
    }

    // a change that moves knock (the octane index's K, 0 to 0.5: the motor octane counts): checked, disagrees, baked
    {
        PlantedSim planted(scratch.dir, "sim-octane", "combustion/fuels.fm", "const float kOctaneK = 0.0f;",
                           "const float kOctaneK = 0.5f;");
        const auto other = compiled(planted.dir, {}, error);
        INFO(error);
        REQUIRE(other != nullptr);
        Build again(other->fields());
        REQUIRE(again.load(unbakedJson, BuildPart::Whole, warnings, error));
        CalibrationBakeService service(other, options);
        const auto seen = bakeUntilReady(service, again, 300.0);
        REQUIRE(service.state() == KnockBakeState::Ready);
        CHECK(seen.count(KnockBakeState::Checking) == 1);
        CHECK(seen.count(KnockBakeState::Baking) == 1);   // after the check disagreed
        REQUIRE(service.takeAndApply(again, error));
        CHECK_FALSE(service.lastWasChecked());
        CHECK(knockLimitCurrent(again, *other));
        BakedFields last;
        REQUIRE(service.lastSpark(last));
        CHECK_FALSE(last.checked);
        CHECK(again.values(again.fieldOf("ecu.maps.knockLimit")) != table.front().second);   // another table
    }
}

// (with the cache across launches, grouped here on one bake for the fast tier's cap: the case of its own baked a turbo
// four of its own for it)
TEST_CASE("the calibration bake's cache: a table baked once is taken by its key at a second launch without a measure; "
          "one whose exact key misses is checked and taken; one whose check set disagrees is baked",
          "[engine][sim][bake]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    Build build(sim->fields());
    std::vector<std::string> warnings;
    REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/economy-four-15.json",
                           BuildPart::Whole, warnings, error));
    if (build.fieldOf("ecu.maps.knockLimitAuto") < 0)
        SKIP("the program has no knock-limit table yet");
    unbaked(build);
    const std::string unbakedJson = build.save();
    ScratchFolder scratch("tee-reuse1");
    CalibrationBakeOptions options;
    options.lowered = false;   // what a bake computes, not the application's road: at our priority (Bake.h)
    options.debounceSeconds = 0.0;
    options.bakeCam = false;
    options.spark.pedals = {1.0};
    options.spark.speeds = 4;
    options.cacheDirectory = scratch.dir / "cache";

    std::int64_t key = 0;
    {
        CalibrationBakeService service(sim, options);
        bakeUntilReady(service, build, 120.0);
        REQUIRE(service.takeAndApply(build, error));
        key = knockLimitKey(build, *sim);
    }
    // another service (another launch), the same build: taken from the cache by its key at once, the same values
    {
        Build again(sim->fields());
        REQUIRE(again.load(unbakedJson, BuildPart::Whole, warnings, error));
        CalibrationBakeService service(sim, options);
        const auto t0 = std::chrono::steady_clock::now();
        const auto seen = bakeUntilReady(service, again, 60.0);
        const double seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
        // "at once" judged by what it did, not by the clock (M3's audit, row 6): no bake's state and no check's, which a
        // build missing from the cache shows (made to miss by hand: Baking seen, 5.2 s); its time printed
        std::printf("a cached bake ready in %.3f s\n", seconds);
        CHECK(seen.count(KnockBakeState::Baking) == 0);
        CHECK(seen.count(KnockBakeState::Checking) == 0);
        REQUIRE(service.takeAndApply(again, error));
        CHECK_FALSE(service.lastWasChecked());
        BakedFields taken;
        REQUIRE(service.lastSpark(taken));
        CHECK(taken.cached);
        CHECK(taken.key == key);
        CHECK(knockLimitCurrent(again, *sim));
        CHECK(again.values(again.fieldOf("ecu.maps.knockLimit")) == build.values(build.fieldOf("ecu.maps.knockLimit")));
    }
    // the entry moved to another key, as if baked under another program: the exact key misses, the fields key finds it
    const std::filesystem::path entry = options.cacheDirectory / ("spark-" + std::to_string(key) + ".json");
    REQUIRE(std::filesystem::exists(entry));
    const auto rekey = [&](double torqueFactor) {
        // (the entry as cacheWrite writes it: one line of JSON, "key":N and "torque":[...] in it once each)
        std::ifstream in(entry, std::ios::binary);
        std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        in.close();
        const std::string oldKey = "\"key\":" + std::to_string(key);
        const std::size_t k = text.find(oldKey);
        REQUIRE(k != std::string::npos);
        text.replace(k, oldKey.size(), "\"key\":" + std::to_string(key + 1));
        const std::size_t t0 = text.find("\"torque\":[");
        REQUIRE(t0 != std::string::npos);
        const std::size_t from = t0 + 10, to = text.find(']', from);
        std::string numbers = text.substr(from, to - from), scaled;
        for (std::size_t at = 0; at <= numbers.size();)
        {
            const std::size_t comma = std::min(numbers.find(',', at), numbers.size());
            char value[64];
            std::snprintf(value, sizeof value, "%.17g", std::stod(numbers.substr(at, comma - at)) * torqueFactor);
            scaled += (scaled.empty() ? "" : ",") + std::string(value);
            at = comma + 1;
        }
        text.replace(from, to - from, scaled);
        std::filesystem::remove(entry);
        std::ofstream(options.cacheDirectory / ("spark-" + std::to_string(key + 1) + ".json"), std::ios::binary) << text;
    };
    rekey(1.0);
    {
        Build again(sim->fields());
        REQUIRE(again.load(unbakedJson, BuildPart::Whole, warnings, error));
        CalibrationBakeService service(sim, options);
        const auto seen = bakeUntilReady(service, again, 60.0);
        CHECK(seen.count(KnockBakeState::Checking) == 1);
        CHECK(seen.count(KnockBakeState::Baking) == 0);
        REQUIRE(service.takeAndApply(again, error));
        CHECK(service.lastWasChecked());
        CHECK(knockLimitCurrent(again, *sim));
        CHECK(std::filesystem::exists(entry));   // kept again under this program's key
    }
    // the stored check moved 2 % (more than the floor): the candidate disagrees, and the stage is baked
    std::filesystem::remove(options.cacheDirectory / ("spark-" + std::to_string(key + 1) + ".json"));
    rekey(1.02);
    {
        Build again(sim->fields());
        REQUIRE(again.load(unbakedJson, BuildPart::Whole, warnings, error));
        CalibrationBakeService service(sim, options);
        const auto seen = bakeUntilReady(service, again, 120.0);
        CHECK(seen.count(KnockBakeState::Checking) == 1);
        CHECK(seen.count(KnockBakeState::Baking) == 1);
        REQUIRE(service.takeAndApply(again, error));
        CHECK_FALSE(service.lastWasChecked());
        CHECK(knockLimitCurrent(again, *sim));
    }
}

// A bake's cache in a folder named outside Windows' ANSI code page (A's finding, 18 Dec: on Windows a path's narrow
// forms throw for such a name, and the app's cache is under the user's profile, so a profile so named broke every cached
// table's write; the temporary's name was built as text, Bake.cpp: file.string() + ".part"). The table is written there,
// by its key, and taken from there by a second service. On Linux and macOS the narrow forms are UTF-8 and this passes
// either way: the bite is on Windows.
TEST_CASE("the calibration bake's cache in a folder named outside the ANSI code page: written and taken", "[engine][sim][bake]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    Build build(sim->fields());
    std::vector<std::string> warnings;
    REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/economy-four-15.json",
                           BuildPart::Whole, warnings, error));
    if (build.fieldOf("ecu.maps.knockLimitAuto") < 0)
        SKIP("the program has no knock-limit table yet");
    unbaked(build);
    const std::string unbakedJson = build.save();
    ScratchFolder scratch("tee-cache-names");
    const std::filesystem::path cache = scratch.dir / std::filesystem::path(u8"bakes-\u03b5\u03bb\u03bb\u03b7\u03bd\u03b9\u03ba\u03ac-\u65e5\u672c");
    CalibrationBakeOptions options;
    options.lowered = false;   // what a bake computes, not the application's road: at our priority (Bake.h)
    options.debounceSeconds = 0.0;
    options.bakeCam = false;
    options.spark.pedals = {1.0};
    options.spark.speeds = 2;
    options.cacheDirectory = cache;
    {
        CalibrationBakeService service(sim, options);
        bakeUntilReady(service, build, 120.0);
        REQUIRE(service.takeAndApply(build, error));
        INFO(error);
    }
    int entries = 0;
    for (const auto& e : std::filesystem::directory_iterator(cache))
        if (e.path().extension() == ".json")
            ++entries;
    CHECK(entries >= 1);   // the table, written whole under the folder's own name
    // another service (another launch): taken from there by its key, without a measure
    Build again(sim->fields());
    REQUIRE(again.load(unbakedJson, BuildPart::Whole, warnings, error));
    CalibrationBakeService service(sim, options);
    bakeUntilReady(service, again, 60.0);
    REQUIRE(service.takeAndApply(again, error));
    CHECK(knockLimitCurrent(again, *sim));
    CHECK(service.status().bakesStarted <= 1);
}

// The owner's undo across the bake's writes (B's measure in the app, 30 Nov: Ctrl+Z took back the bake's table, not
// the owner's compression, and each apply after it emptied redo; the lead's ruling: a table the owner never set is not
// theirs to undo). Neither of the service's writes to the build is an undo step or touches redo: the set-aside (a table
// not seen current here, its Auto switch set) and the apply of a bake. So undo takes back the owner's own last edit and
// redo brings it back, whatever the bake writes between; undoStep() (the assistant's card's Undo) is the owner's step.
// And the bake's count is never over its total, read every few ms through status() as the interface reads it (it read
// "Baking the cam 58 of 40": the points of a later phase, here the check set the cache measures after the stage, were
// counted against the stage's first plan). The economy four, the spark alone at two speeds at full load, a cache of
// the test's own: two short bakes; the undo's and the redo's tables are taken from the cache by their keys.
TEST_CASE("the bake's writes are no undo step: undo takes back the owner's edit and redo brings it back across the "
          "bake's applies; the bake's count is never over its total",
          "[engine][sim][bake]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    Build build(sim->fields());
    std::vector<std::string> warnings;
    REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/economy-four-15.json",
                           BuildPart::Whole, warnings, error));
    if (build.fieldOf("ecu.maps.knockLimitAuto") < 0)
        SKIP("the program has no knock-limit table yet");
    ScratchFolder scratch("tee-undo");
    CalibrationBakeOptions options;
    options.lowered = false;   // what a bake computes, not the application's road: at our priority (Bake.h)
    options.debounceSeconds = 0.05;
    options.bakeCam = false;
    options.spark.pedals = {1.0};
    options.spark.speeds = 2;
    options.cacheDirectory = scratch.dir / "cache";
    CalibrationBakeService bakes(sim, options);

    // the app's frame (ui/app/host/HostSources.cpp, ServiceBake::tick): a change considered, what finished applied, the
    // apply's own write considered; until the table is current, every status read on the way
    int overs = 0, polls = 0, mostTotal = 0;
    const auto applyWhenBaked = [&](double seconds) {
        std::uint64_t seen = 0;
        bool first = true, applied = false;
        const auto until = std::chrono::steady_clock::now() + std::chrono::duration<double>(seconds);
        while (!applied && std::chrono::steady_clock::now() < until)
        {
            if (first || build.hash() != seen)
            {
                first = false;
                bakes.consider(build);
                seen = build.hash();
            }
            REQUIRE(bakes.state() != KnockBakeState::Failed);
            const BakeStatus s = bakes.status();
            ++polls;
            mostTotal = std::max(mostTotal, s.total);
            if (s.done > s.total)
            {
                ++overs;
                UNSCOPED_INFO("the count over its total: " << s.stage << " " << s.done << " of " << s.total);
            }
            applied = bakes.takeAndApply(build, error);
            INFO(error);
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
        }
        if (applied)
            bakes.consider(build);
        return applied;
    };

    // a table of another build in use (a key not this one's): an owner's step, set aside by the service at once
    build.set("ecu.maps.knockLimitAuto", 0.0);
    build.set("ecu.maps.knockLimitKey", 12345.0);
    const double compression = build.get("engine.compression");
    const std::uint64_t opened = build.undoStep();
    REQUIRE(opened != 0);
    bakes.consider(build);
    CHECK(build.get("ecu.maps.knockLimitAuto") == 1.0);   // set aside ...
    CHECK(build.undoStep() == opened);                    // ... no step of the owner's
    REQUIRE(applyWhenBaked(120.0));
    CHECK(knockLimitCurrent(build, *sim));
    CHECK(build.undoStep() == opened);   // the apply: no step either
    // the table's speeds the bake's own two (its grid has no top point: PredictOptions::topPointRpm 0 in the bake);
    // Map16's values: x[16], y[16], z[16][16], nx, ny
    CHECK(build.values(build.fieldOf("ecu.maps.knockLimit"))[16 + 16 + 256] == 2.0);
    CHECK_FALSE(build.canRedo());

    // the owner's edit, baked and applied: undo takes back the edit, not the table
    build.set("engine.compression", compression + 0.5);
    const std::uint64_t edited = build.undoStep();
    REQUIRE(edited != opened);
    REQUIRE(applyWhenBaked(120.0));
    CHECK(knockLimitCurrent(build, *sim));
    CHECK(build.undoStep() == edited);   // the assistant's card's Undo still on top
    const std::int64_t editedKey = knockLimitKey(build, *sim);
    // the count through both bakes (each measured its check set for the cache after its stage)
    CHECK(overs == 0);
    REQUIRE(build.undo());
    CHECK(build.get("engine.compression") == compression);   // the owner's edit taken back
    CHECK(build.canRedo());
    CHECK(build.redoStep() == edited);
    // the bake writes again (the undone build's table, from the cache by its key): redo is kept
    REQUIRE(applyWhenBaked(60.0));
    CHECK(knockLimitCurrent(build, *sim));
    CHECK(build.get("engine.compression") == compression);
    CHECK(build.canRedo());
    CHECK(build.undoStep() == opened);
    // redo: the edit back, its table back from the cache; one more undo takes the edit back again
    REQUIRE(build.redo());
    CHECK(build.get("engine.compression") == compression + 0.5);
    REQUIRE(applyWhenBaked(60.0));
    CHECK(knockLimitKey(build, *sim) == editedKey);
    CHECK(knockLimitCurrent(build, *sim));
    CHECK(build.undoStep() == edited);
    REQUIRE(build.undo());
    CHECK(build.get("engine.compression") == compression);

    // the count, every read of it: never over its total (a stage's points, a phase announced before its points)
    INFO(polls << " reads of the status; the most total " << mostTotal);
    CHECK(polls > 10);
    CHECK(mostTotal >= 2);
    CHECK(overs == 0);
}

TEST_CASE("the fuel's octane number moves the knock and cam keys; at 0 (the grade's own) it keys as before it was there",
          "[engine][sim][bake]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    Build build(sim->fields());
    std::vector<std::string> warnings;
    REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/economy-four-15.json",
                           BuildPart::Whole, warnings, error));
    if (build.fieldOf("fuel.octane") < 0)
        SKIP("the program has no spec.fuel.octane yet");
    REQUIRE(build.set("fuel.octane", 0.0));
    const std::int64_t spark = knockLimitKey(build, *sim), base = knockLimitBaseKey(build, *sim),
                       cam = intakeCamKey(build, *sim), fields = knockLimitFieldsKey(build);
    // a number: every key moves, so a baked table is stale
    REQUIRE(build.set("fuel.octane", 87.0));
    CHECK(knockLimitKey(build, *sim) != spark);
    CHECK(knockLimitBaseKey(build, *sim) != base);
    CHECK(intakeCamKey(build, *sim) != cam);
    CHECK(knockLimitFieldsKey(build) != fields);
    const std::int64_t at87 = knockLimitKey(build, *sim);
    REQUIRE(build.set("fuel.octane", 91.0));
    CHECK(knockLimitKey(build, *sim) != at87);
    // back to 0: the keys of a build without the number (the field is not hashed at 0)
    REQUIRE(build.set("fuel.octane", 0.0));
    CHECK(knockLimitKey(build, *sim) == spark);
    CHECK(intakeCamKey(build, *sim) == cam);
    // and a table baked at 0 is current, at a number stale
    KnockBakeResult r;
    r.speeds = {200.0, 400.0};
    r.loads = {0.5, 1.0};
    r.limit = {{0.0, 1.0}, {0.0, 2.0}};
    r.key = knockLimitKey(build, *sim);
    REQUIRE(applyKnockLimit(build, r, error));
    CHECK(knockLimitCurrent(build, *sim));
    REQUIRE(build.set("fuel.octane", 95.0));
    CHECK_FALSE(knockLimitCurrent(build, *sim));
}

// A table is a function of the build, not of the quality it is played at (the lead's ruling, 24 Dec, on N3's measures):
// the bakes' keys hold the program (Sim::bakeHash) without the engine's rate's define, and nothing else is left out, so
// the same build's keys are equal on the program compiled at 96 and at 48 kHz, equal to the full-rate program's keys as
// they were (its bakeHash is its sourceHash), and a service across full, Economy and full again bakes nothing and sets
// nothing aside (that any other define still moves them: the nightly case below, its compiles too slow for this tier).
// The economy four, its tables stamped current at full.
TEST_CASE("the bake's keys do not hold the engine's rate: a quality change bakes nothing", "[engine][sim][bake]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto full = compiled(simDir(), {}, error);
    REQUIRE(full != nullptr);
    const auto economy = simAtInnerRate(full, 48000.0, error);
    if (economy == nullptr)
        SKIP("the program does not take TEE_ENGINE_RATE_48000: " << error);
    CHECK_FALSE(full->rateDefined());
    CHECK(economy->rateDefined());
    CHECK(economy->sourceHash() != full->sourceHash());   // the program as compiled differs
    CHECK(full->bakeHash() == full->sourceHash());        // the full-rate keys as they were
    CHECK(economy->bakeHash() == full->bakeHash());
    Build build(full->fields());
    std::vector<std::string> warnings;
    REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/economy-four-15.json",
                           BuildPart::Whole, warnings, error));
    REQUIRE(build.set("ecu.maps.knockLimitAuto", 0.0));
    REQUIRE(build.set("ecu.maps.knockLimitKey", static_cast<double>(knockLimitKey(build, *full))));
    REQUIRE(build.set("ecu.maps.camInAuto", 0.0));
    REQUIRE(build.set("ecu.maps.camInKey", static_cast<double>(intakeCamKey(build, *full))));
    REQUIRE(knockLimitCurrent(build, *full));
    REQUIRE(intakeCamCurrent(build, *full));
    Build atEconomy(economy->fields());
    REQUIRE(atEconomy.load(build.save(), BuildPart::Whole, warnings, error));
    CHECK(knockLimitKey(atEconomy, *economy) == knockLimitKey(build, *full));
    CHECK(knockLimitBaseKey(atEconomy, *economy) == knockLimitBaseKey(build, *full));
    CHECK(intakeCamKey(atEconomy, *economy) == intakeCamKey(build, *full));
    CHECK(knockLimitCurrent(atEconomy, *economy));
    CHECK(intakeCamCurrent(atEconomy, *economy));

    // full, Economy, full again: as LateBake makes a service on each new program
    int step = 0;
    for (const auto& sim : {full, economy, full})
    {
        CAPTURE(++step);
        Build b(sim->fields());
        REQUIRE(b.load(build.save(), BuildPart::Whole, warnings, error));
        CalibrationBakeOptions computing;
        computing.lowered = false;   // what a bake computes: at our priority (Bake.h)
        CalibrationBakeService bakes(sim, computing);
        CHECK(bakes.consider(b) == KnockBakeState::Current);
        const BakeStatus s = bakes.status();
        CHECK(s.sparkSetAsideBy.empty());
        CHECK(s.camSetAsideBy.empty());
        CHECK(s.bakesStarted == 0);
        CHECK(b.save() == build.save());   // nothing written
    }

    // a Full program and its Economy twin are one full-rate program (B's, 24 Dec: the DYNO card and GARAGE hold the
    // Full one; a switch to Economy then compiles nothing, and their curves stand: program() the same shared_ptr)
    {
        const int compilesThen = FullRateProgram::compilesStarted();
        const auto own = FullRateProgram::of(full);
        REQUIRE(own->ready());
        CHECK(own->program() == full);
        const auto twin = FullRateProgram::of(economy);
        CHECK(twin == own);
        CHECK(twin->ready());
        CHECK(twin->program() == full);
        CHECK(FullRateProgram::compilesStarted() == compilesThen);
    }   // (let go: the case below finds no full-rate program held)

    // an Economy service dropped while it prepares returns at once (VER's, 24 Dec: LateBake drops it on the frame's
    // thread when the quality changes, and the application on close; it waited out the full-rate compile, seconds):
    // the compile goes on alone and its service does not wait for it. By the fact, not a tenth of a second (macOS 31
    // Dec: 0.114 s): its very compile still runs once the drop has returned; the wall line a backstop in seconds
    {
        Build edited(economy->fields());
        REQUIRE(edited.load(build.save(), BuildPart::Whole, warnings, error));
        REQUIRE(edited.set("engine.compression", edited.get("engine.compression") + 0.1));   // both tables stale
        CalibrationBakeOptions quick;
        quick.lowered = false;   // what a bake computes, not the application's road: at our priority (Bake.h)
        quick.debounceSeconds = 0.0;
        FullRateProgram::finishAll();   // a compile another case let go of, still running, would be found: none started (1 Jan)
        const int compilesBefore = FullRateProgram::compilesStarted();
        const auto dropWhilePreparing = [&] {
            auto bakes = std::make_unique<CalibrationBakeService>(economy, quick);
            REQUIRE(bakes->consider(edited) != KnockBakeState::Current);
            const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(60);
            while (!bakes->status().preparing && std::chrono::steady_clock::now() < until)
                std::this_thread::sleep_for(std::chrono::milliseconds(2));
            REQUIRE(bakes->status().preparing);
            const auto from = std::chrono::steady_clock::now();
            bakes.reset();
            return std::chrono::duration<double>(std::chrono::steady_clock::now() - from).count();
        };
        const double seconds = dropWhilePreparing();
        const int n = FullRateProgram::compilesStarted();   // (of() below finds the one in flight, or starts one)
        const bool compileRanOn = !FullRateProgram::of(economy)->ready() && FullRateProgram::compilesStarted() == n;
        CAPTURE(seconds);
        CHECK(compileRanOn);     // it returned before the compile ended: it did not wait for it
        CHECK(seconds < 1.0);    // (a backstop: a stall of seconds that does not wait for the compile, VER3's, 1 Jan)
        CHECK(FullRateProgram::compilesStarted() - compilesBefore == 1);
    }
}

// A bake asked while the engine plays at Economy measures on the program at its full rate (the lead's ruling, 24 Dec:
// a table is a function of the build; Economy's own bakes are the worse): the service on the 48 kHz program compiles
// the full-rate one when the bake first wants it (BakeStatus::preparing meanwhile), bakes on one worker, and gives the
// full-rate service's tables to the bit. The economy four, a small bake.
TEST_CASE("a bake asked at Economy measures at the full rate: the full-rate service's tables to the bit",
          "[engine][sim][bake][nightly]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto full = compiled(simDir(), {}, error);
    REQUIRE(full != nullptr);
    const auto economy = simAtInnerRate(full, 48000.0, error);
    if (economy == nullptr)
        SKIP("the program does not take TEE_ENGINE_RATE_48000: " << error);
    // the rate's define alone is left out: any other define is the program's, and moves the keys (the lead's 12:04: red
    // if bakeHash dropped the defines wholesale). A made define, read by nothing in the program
    {
        Sim::Options other;
        other.defines["TEE_C_CASE_OTHER_DEFINE"] = "1";
        const auto made = compiled(simDir(), other, error);
        REQUIRE(made != nullptr);
        CHECK_FALSE(made->rateDefined());
        CHECK(made->bakeHash() != full->bakeHash());
        other.defines["TEE_ENGINE_RATE_48000"] = "1";
        const auto madeEconomy = compiled(simDir(), other, error);
        REQUIRE(madeEconomy != nullptr);
        CHECK(madeEconomy->bakeHash() == made->bakeHash());   // and the rate still left out beside it
    }
    // a full-rate program that cannot be made fails the bake, with its words, and nothing is baked at 48 kHz in its
    // place (VER's, 24 Dec): the program compiled from memory, its files given (no directory to compile again)
    {
        Program::Files files;
        for (const auto& entry : std::filesystem::recursive_directory_iterator(simDir()))
            if (entry.is_regular_file() && entry.path().extension() == ".fm")
            {
                std::ifstream in(entry.path(), std::ios::binary);
                std::ostringstream text;
                text << in.rdbuf();
                files[std::filesystem::relative(entry.path(), simDir()).generic_string()] = text.str();
            }
        Sim::Options rate;
        rate.defines["TEE_ENGINE_RATE_48000"] = "1";
        const auto fromMemory = Sim::compileFiles(std::move(files), rate, error);
        REQUIRE(fromMemory != nullptr);
        REQUIRE(fromMemory->rateDefined());
        REQUIRE(fromMemory->directory().empty());
        Build b(fromMemory->fields());
        std::vector<std::string> loaded;
        REQUIRE(b.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/economy-four-15.json",
                           BuildPart::Whole, loaded, error));
        REQUIRE(b.set("engine.compression", b.get("engine.compression") + 0.1));
        Build before(fromMemory->fields());
        REQUIRE(before.load(b.save(), BuildPart::Whole, loaded, error));
        CalibrationBakeOptions quick;
        quick.lowered = false;   // what a bake computes, not the application's road: at our priority (Bake.h)
        quick.debounceSeconds = 0.0;
        CalibrationBakeService bakes(fromMemory, quick);
        REQUIRE(bakes.consider(b) != KnockBakeState::Current);
        const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(60);
        while (bakes.state() != KnockBakeState::Failed && std::chrono::steady_clock::now() < until)
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        CHECK(bakes.state() == KnockBakeState::Failed);
        CHECK(bakes.error().find("compiled from memory") != std::string::npos);
        CHECK_FALSE(bakes.status().preparing);
        CHECK_FALSE(bakes.takeAndApply(b, error));
        // no table written (the stale tables are set aside as at any bake's start: their Autos on, the formula played)
        for (const char* path : {"ecu.maps.knockLimit", "ecu.maps.knockLimitKey", "ecu.maps.camIn", "ecu.maps.camInKey"})
        {
            CAPTURE(path);
            CHECK(b.values(b.fieldOf(path)) == before.values(before.fieldOf(path)));
        }
    }
    // what can pile up is bounded (the lead's, 19:38): QUALITY toggled with an edit between, ten times (Economy, an
    // edit, Full ...), each Economy service let go mid-compile: the next takes the compile still running; one compile,
    // not ten, and each let go at once
    {
        Build edited(economy->fields());
        std::vector<std::string> loaded;
        REQUIRE(edited.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/economy-four-15.json",
                                BuildPart::Whole, loaded, error));
        CalibrationBakeOptions quick;
        quick.lowered = false;   // what a bake computes, not the application's road: at our priority (Bake.h)
        quick.debounceSeconds = 0.0;
        FullRateProgram::finishAll();   // a compile another case let go of, still running, would be found: none started (1 Jan)
        const int compilesBefore = FullRateProgram::compilesStarted();
        for (int toggle = 0; toggle < 10; ++toggle)
        {
            CAPTURE(toggle);
            REQUIRE(edited.set("engine.compression", edited.get("engine.compression") + 0.1));   // the edit between
            auto bakes = std::make_unique<CalibrationBakeService>(economy, quick);
            REQUIRE(bakes->consider(edited) != KnockBakeState::Current);
            const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(60);
            while (!bakes->status().preparing && std::chrono::steady_clock::now() < until)
                std::this_thread::sleep_for(std::chrono::milliseconds(2));
            REQUIRE(bakes->status().preparing);
            const auto from = std::chrono::steady_clock::now();
            bakes.reset();
            CHECK(std::chrono::duration<double>(std::chrono::steady_clock::now() - from).count() < 0.1);
        }
        CHECK(FullRateProgram::compilesStarted() - compilesBefore == 1);
    }

    CalibrationBakeOptions options;
    options.lowered = false;   // what a bake computes, not the application's road: at our priority (Bake.h)
    options.spark.speeds = 3;
    options.spark.predict.points = 3;
    options.cam.predict.points = options.cam.predict.coarse = 3;
    options.debounceSeconds = 0.05;
    std::vector<std::string> warnings;
    const auto bakeOn = [&](const std::shared_ptr<Sim>& sim, bool& sawPreparing, double& preparingSeconds) {
        Build b(sim->fields());
        REQUIRE(b.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/economy-four-15.json",
                           BuildPart::Whole, warnings, error));
        REQUIRE(b.set("engine.compression", b.get("engine.compression") + 0.1));   // an edit: both tables stale
        CalibrationBakeService bakes(sim, options);
        REQUIRE(bakes.consider(b) != KnockBakeState::Current);
        bool applied = false;
        sawPreparing = false;
        std::chrono::steady_clock::time_point preparingFrom{};
        preparingSeconds = 0.0;
        const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(900);
        while (!applied && std::chrono::steady_clock::now() < until)
        {
            REQUIRE(bakes.state() != KnockBakeState::Failed);
            const BakeStatus s = bakes.status();
            if (s.preparing)
            {
                CHECK(s.state == KnockBakeState::Baking);   // the line is not silent
                if (!sawPreparing)
                    preparingFrom = std::chrono::steady_clock::now();
                sawPreparing = true;
            }
            else if (sawPreparing && preparingSeconds == 0.0)
                preparingSeconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - preparingFrom).count();
            applied = bakes.takeAndApply(b, error);
            INFO(error);
            std::this_thread::sleep_for(std::chrono::milliseconds(20));
        }
        REQUIRE(applied);
        return b.save();
    };
    bool fullPreparing = false, economyPreparing = false;
    double fullSeconds = 0.0, economySeconds = 0.0;
    const std::string atFull = bakeOn(full, fullPreparing, fullSeconds);
    const std::string atEconomy = bakeOn(economy, economyPreparing, economySeconds);
    CHECK_FALSE(fullPreparing);   // the full-rate service measures on its own program
    CHECK(economyPreparing);
    WARN("preparing to bake (the full-rate compile) about " << economySeconds << " s");
    Build a(full->fields()), e(full->fields());
    REQUIRE(a.load(atFull, BuildPart::Whole, warnings, error));
    REQUIRE(e.load(atEconomy, BuildPart::Whole, warnings, error));
    for (const char* path : {"ecu.maps.knockLimit", "ecu.maps.knockLimitAuto", "ecu.maps.knockLimitKey", "ecu.maps.camIn",
                             "ecu.maps.camInAuto", "ecu.maps.camInKey"})
    {
        CAPTURE(path);
        CHECK(e.values(e.fieldOf(path)) == a.values(a.fieldOf(path)));
    }
    CHECK(knockLimitCurrent(e, *full));
    CHECK(intakeCamCurrent(e, *full));

    // a bake given up while it prepares says nothing more (FP's, 24 Dec: a word said after consider() gave it up stood
    // for good): an Economy service asked a bake, then shown a build current while preparing; Current, preparing false,
    // and so it stays past the compile's end
    {
        Build edited(economy->fields());
        REQUIRE(edited.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/economy-four-15.json",
                                BuildPart::Whole, warnings, error));
        Build current(economy->fields());
        REQUIRE(current.load(edited.save(), BuildPart::Whole, warnings, error));
        REQUIRE(current.set("ecu.maps.knockLimitAuto", 0.0));
        REQUIRE(current.set("ecu.maps.knockLimitKey", static_cast<double>(knockLimitKey(current, *economy))));
        REQUIRE(current.set("ecu.maps.camInAuto", 0.0));
        REQUIRE(current.set("ecu.maps.camInKey", static_cast<double>(intakeCamKey(current, *economy))));
        REQUIRE(edited.set("engine.compression", edited.get("engine.compression") + 0.1));
        CalibrationBakeService bakes(economy, options);
        REQUIRE(bakes.consider(edited) != KnockBakeState::Current);
        bool preparing = false;
        const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(120);
        while (!preparing && std::chrono::steady_clock::now() < until)
        {
            preparing = bakes.status().preparing;
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
        REQUIRE(preparing);
        CHECK(bakes.consider(current) == KnockBakeState::Current);
        CHECK_FALSE(bakes.status().preparing);
        const auto watch = std::chrono::steady_clock::now() + std::chrono::seconds(20);   // past the compile's end
        while (std::chrono::steady_clock::now() < watch)
        {
            const BakeStatus s = bakes.status();
            CHECK(s.state == KnockBakeState::Current);
            CHECK_FALSE(s.preparing);
            if (s.state != KnockBakeState::Current || s.preparing)
                break;
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
    }
}

// An Economy player beside the bake, MEASURED, NOT JUDGED (the lead's, 19:38 and 21:54; the mend of 31 Dec, his 08:39
// and 10:34): the 48 kHz engine played as a device plays it (blocks of 512, each due 10.67 ms after the last), ALONE AND
// BESIDE BY TURNS, so that whatever else the machine runs falls on both alike: alone 20 s, beside a service let go
// mid-compile (its compile going on alone) and a new service's bake taking that compile to its end, alone 20 s, beside a
// second edit's bake on the same service (the program kept: no compile), alone 20 s. Each stretch is cut into windows of
// 937 blocks (10 s); a window's figure is its 99.9th-centile block (of 937: its worst), each side's the middle of its
// windows'. The compile and the bake run below the player (ThreadPriority.h). The economy four at 0.3 throttle; the
// bake small.
// WHY NOTHING OF TIME IS ASSERTED. Before, beside's 99.9th was checked within 2 ms of one 20 s alone: on 4 cores with
// three entries beside it the round's night read 6.31 for 5.44 allowed with no block late (N4's, 31 Dec), and alone's
// own 99.9th moved by 2.4 ms between runs with nothing beside. Measured on the round's tree, each run beside three
// entries on 4 cores (C, 31 Dec, docs/handoffs/c-economy-timing.md): this schedule with NOTHING beside, 20 runs: beside
// less alone -1.83 to +1.47 ms (median -0.29); with the bake at the player's own priority (the break,
// CalibrationBakeOptions::lowered false), 10 runs: -1.37 to +4.67; as shipped, 20 runs: -0.55 to +3.30. The null and the
// break overlap: under load the comparison cannot tell a lowered bake from none. And the late blocks' count (beside at
// most alone's rate and 2 more) was red in 1 of the 20 runs with nothing beside (5 late). A check that cannot tell is
// not made to look as if it could: this entry runs BY ITSELF (host.sim.economy.measure, RUN_SERIAL) and PRINTS its
// figures; the bound comes, if it can, from the same sets run quietly and these nightly figures (a card after the
// round), as a file of its own. Asserted: what cannot be a coin: both bakes applied; one compile when the first bake is
// in (the second service took the compile the first let go mid-way) and still one at the run's end (the second edit's
// bake, on the same service as the application's, inside the full-rate program's keep: keepFullRateSeconds). Each late
// block is printed with its time and where it fell (alone, in the compile, a bake), so that one can be placed. The windows' counts are the schedule's own
// (a paced loop gives them whatever the machine does), required only so that a figure is printed from something.
namespace
{
    struct TurnsFigures
    {
        std::size_t aloneBlocks = 0, besideBlocks = 0, aloneLate = 0, besideLate = 0;
        std::vector<double> alone, beside;   // each window's 99.9th, ms
        double aloneMid = 0.0, besideMid = 0.0, seconds = 0.0;
        int compilesFirst = 0, compiles = 0;   // full-rate compiles after the first bake, and over the whole run
        bool applied = true;
        // each late block (s from the run's start, its stretch, ms), and the compile's window (from the first service's
        // "preparing" to the second's first word without it; -1 where none), so that a late block can be placed
        struct Late
        {
            double at = 0.0;
            int stretch = 0;
            double ms = 0.0;
        };
        std::vector<Late> late;
        double compileFrom = -1.0, compileTo = -1.0;
    };

    // The schedule above. work: the compile and the bakes in the beside stretches (false: those stretches as long as
    // `idleBeside` windows each, nothing in them); lowered: the bake and its compile below the player (false: the break)
    TurnsFigures playByTurns(bool work, bool lowered, int idleBeside)
    {
        TurnsFigures out;
        std::string error;
        const auto full = compiled(simDir(), {}, error);
        REQUIRE(full != nullptr);
        const auto economy = simAtInnerRate(full, 48000.0, error);
        REQUIRE(economy != nullptr);
        std::vector<std::string> warnings;
        Build build(economy->fields());
        REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/economy-four-15.json",
                               BuildPart::Whole, warnings, error));
        const auto t0 = std::chrono::steady_clock::now();
        const auto secondsAt = [t0](std::chrono::steady_clock::time_point p) {
            return std::chrono::duration<double>(p - t0).count();
        };
        const auto sinceStart = [&] { return secondsAt(std::chrono::steady_clock::now()); };

        SimHost host;
        LoadOptions lo;
        lo.sampleRate = 48000.0;
        lo.maxBlock = 512;
        REQUIRE(host.attach(economy, lo, error));
        host.prepare(48000.0, 512);
        SimControls c;
        c.ignition = 2;
        host.setControls(c);
        // each block's work in ms, and the stretch it was played in (-1: starting; even: alone; odd: beside)
        std::atomic<int> stretch{-1};
        std::mutex blocksMutex;
        std::vector<std::pair<int, double>> played;
        std::atomic<bool> playing{true};
        std::thread device([&] {
            std::vector<float> l(512), r(512);
            const auto period = std::chrono::nanoseconds(10'666'667);
            auto due = std::chrono::steady_clock::now();
            while (playing.load())
            {
                const auto from = std::chrono::steady_clock::now();
                host.process(l.data(), r.data(), 512);
                const double ms =
                    std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - from).count();
                {
                    const std::lock_guard<std::mutex> lock(blocksMutex);
                    played.emplace_back(stretch.load(), ms);
                    if (ms > 10.666667 && stretch.load() >= 0)
                        out.late.push_back({secondsAt(from), stretch.load(), ms});
                }
                due += period;
                std::this_thread::sleep_until(due);
            }
        });
        std::this_thread::sleep_for(std::chrono::seconds(2));
        c.ignition = 1;
        c.throttle = 0.3f;
        host.setControls(c);
        std::this_thread::sleep_for(std::chrono::seconds(2));

        CalibrationBakeOptions options;
        options.spark.speeds = 3;
        options.spark.predict.points = 3;
        options.cam.predict.points = options.cam.predict.coarse = 3;
        options.debounceSeconds = 0.0;
        options.lowered = lowered;
        const auto alone = [&](int s) {
            stretch = s;
            std::this_thread::sleep_for(std::chrono::seconds(20));
        };
        FullRateProgram::finishAll();   // a compile another case let go of, still running, would be found: none started (1 Jan)
        const int compilesBefore = FullRateProgram::compilesStarted();
        std::unique_ptr<CalibrationBakeService> bakes;   // the second service: both edits' bakes
        alone(0);
        stretch = 1;   // beside: a compile let go and a bake taking it
        if (work)
        {
            Build edited(economy->fields());
            REQUIRE(edited.load(build.save(), BuildPart::Whole, warnings, error));
            REQUIRE(edited.set("engine.compression", edited.get("engine.compression") + 0.1));
            {
                auto dropped = std::make_unique<CalibrationBakeService>(economy, options);
                REQUIRE(dropped->consider(edited) != KnockBakeState::Current);
                REQUIRE(untilByProgress(*dropped, [&] { return dropped->status().preparing; }));
                out.compileFrom = sinceStart();
            }   // let go mid-compile
            // the compile's own end, not the second service's first word (IE-C's, 1 Jan: it may not yet have said
            // "preparing"): the object in flight, found again (no compile begun), held until it is ready
            std::shared_ptr<FullRateProgram> compiling = FullRateProgram::of(economy);
            bakes = std::make_unique<CalibrationBakeService>(economy, options);
            REQUIRE(bakes->consider(edited) != KnockBakeState::Current);
            bool applied = false;
            CHECK(untilByProgress(*bakes, [&] {
                REQUIRE(bakes->state() != KnockBakeState::Failed);
                if (compiling != nullptr && compiling->ready())
                {
                    out.compileTo = sinceStart();
                    compiling.reset();
                }
                applied = bakes->takeAndApply(edited, error);
                return applied;
            }));
            out.applied = out.applied && applied;
            out.compilesFirst = FullRateProgram::compilesStarted() - compilesBefore;
        }
        else
            std::this_thread::sleep_for(std::chrono::seconds(10 * idleBeside));
        alone(2);
        stretch = 3;   // beside: a second edit's bake on the same service (as the application's), inside its keep
        if (work)
        {
            Build edited(economy->fields());
            REQUIRE(edited.load(build.save(), BuildPart::Whole, warnings, error));
            REQUIRE(edited.set("engine.compression", edited.get("engine.compression") + 0.2));
            REQUIRE(bakes->consider(edited) != KnockBakeState::Current);
            bool applied = false;
            CHECK(untilByProgress(*bakes, [&] {
                REQUIRE(bakes->state() != KnockBakeState::Failed);
                applied = bakes->takeAndApply(edited, error);
                return applied;
            }));
            out.applied = out.applied && applied;
        }
        else
            std::this_thread::sleep_for(std::chrono::seconds(10 * idleBeside));
        alone(4);
        out.compiles = FullRateProgram::compilesStarted() - compilesBefore;   // over the whole run, both bakes
        playing = false;
        device.join();
        out.seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();

        // the windows: each stretch's blocks in runs of 937, a last run of under half that left out
        constexpr std::size_t kWindow = 937;
        for (int s = 0; s <= 4; ++s)
        {
            std::vector<double> ms;
            for (const auto& [at, t] : played)
                if (at == s)
                    ms.push_back(t);
            std::size_t& blocks = s % 2 == 0 ? out.aloneBlocks : out.besideBlocks;
            std::size_t& late = s % 2 == 0 ? out.aloneLate : out.besideLate;
            blocks += ms.size();
            for (const double t : ms)
                late += t > 10.666667 ? 1 : 0;
            for (std::size_t from = 0; from + kWindow / 2 <= ms.size(); from += kWindow)
            {
                std::vector<double> w(ms.begin() + static_cast<std::ptrdiff_t>(from),
                                      ms.begin() + static_cast<std::ptrdiff_t>(std::min(ms.size(), from + kWindow)));
                std::sort(w.begin(), w.end());
                const double p999 =
                    w[std::min(w.size() - 1, static_cast<std::size_t>(0.999 * static_cast<double>(w.size())))];
                (s % 2 == 0 ? out.alone : out.beside).push_back(p999);
            }
        }
        const auto middle = [](std::vector<double> v) {
            if (v.empty())
                return 0.0;
            std::sort(v.begin(), v.end());
            const std::size_t n = v.size();
            return n % 2 == 1 ? v[n / 2] : 0.5 * (v[n / 2 - 1] + v[n / 2]);
        };
        out.aloneMid = middle(out.alone);
        out.besideMid = middle(out.beside);
        return out;
    }

    std::string describe(const TurnsFigures& f)
    {
        std::ostringstream o;
        o << "alone: " << f.aloneBlocks << " blocks, " << f.aloneLate << " late, its windows' 99.9th";
        for (const double v : f.alone)
            o << " " << v;
        o << " (middle " << f.aloneMid << " ms); beside: " << f.besideBlocks << " blocks, " << f.besideLate
          << " late, its windows' 99.9th";
        for (const double v : f.beside)
            o << " " << v;
        o << " (middle " << f.besideMid << " ms); beside less alone " << f.besideMid - f.aloneMid << " ms (of 10.67); "
          << f.seconds << " s; the compile " << f.compileFrom << " to " << f.compileTo << " s";
        for (const TurnsFigures::Late& l : f.late)
            o << "; LATE at " << l.at << " s, " << l.ms << " ms, "
              << (l.stretch % 2 == 0 ? "alone"
                  : f.compileFrom >= 0.0 && l.at >= f.compileFrom && (f.compileTo < 0.0 || l.at <= f.compileTo)
                      ? "beside, in the compile"
                      : l.stretch == 1 ? "beside, the first bake" : "beside, the second bake");
        return o.str();
    }
} // namespace

TEST_CASE("an Economy player beside a compile let go and a bake taking it, measured by turns",
          "[engine][sim][bake][nightly][economy-measure]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto full = compiled(simDir(), {}, error);
    REQUIRE(full != nullptr);
    if (simAtInnerRate(full, 48000.0, error) == nullptr)
        SKIP("the program does not take TEE_ENGINE_RATE_48000: " << error);
    const TurnsFigures f = playByTurns(true, true, 0);
    WARN(describe(f));
    // and as a CI warning line, which the soak's summary gathers from every platform (ctest keeps a passing entry's
    // output in LastTest.log alone): the only figure of the player beside the bake off Linux (the lead's, 31 Dec)
    {
#if defined(_WIN32)
        const char* platform = "Windows";
#elif defined(__APPLE__)
        const char* platform = "macOS";
#else
        const char* platform = "Linux";
#endif
        std::string line = describe(f);
        std::replace(line.begin(), line.end(), '\n', ' ');
        std::printf("::warning::the Economy player beside the bake (%s, %d usable cores, %d bake workers): %s\n",
                    platform, usableCores(), std::clamp(usableCores() - 1, 1, 6), line.c_str());
        std::fflush(stdout);
    }
    REQUIRE(f.applied);
    CHECK(f.compilesFirst == 1);   // the second service took the compile the first let go mid-way (not one each)
    CHECK(f.compiles == 1);        // and its second bake, 20 s later, inside the program's keep, compiled nothing
    // the compile's window as the compile had it (its object ready), not a first poll before the second service waited
    // (IE-C's, 1 Jan: it read 0.018 s in two runs of three): a full-rate compile is seconds, never under one
    CHECK(f.compileTo - f.compileFrom > 1.0);
    REQUIRE(f.alone.size() >= 5);
    REQUIRE(f.beside.size() >= 2);
}

namespace
{
    // A small Economy bake of the economy four (compression + `more`) through a service with `options`: the tables it
    // applies, by path
    std::map<std::string, std::vector<double>> economyTables(const std::shared_ptr<Sim>& economy,
                                                             const CalibrationBakeOptions& options, double more)
    {
        std::string error;
        std::vector<std::string> warnings;
        Build edited(economy->fields());
        REQUIRE(edited.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/economy-four-15.json",
                                BuildPart::Whole, warnings, error));
        REQUIRE(edited.set("engine.compression", edited.get("engine.compression") + more));
        CalibrationBakeService bakes(economy, options);
        REQUIRE(bakes.consider(edited) != KnockBakeState::Current);
        bool applied = false;
        REQUIRE(untilByProgress(bakes, [&] {
            REQUIRE(bakes.state() != KnockBakeState::Failed);
            applied = bakes.takeAndApply(edited, error);
            return applied;
        }));
        std::map<std::string, std::vector<double>> tables;
        for (const char* path : {"ecu.maps.knockLimit", "ecu.maps.knockLimitKey", "ecu.maps.camIn", "ecu.maps.camInKey"})
            tables[path] = edited.values(edited.fieldOf(path));
        return tables;
    }

    CalibrationBakeOptions smallEconomyBake()
    {
        CalibrationBakeOptions options;
        options.spark.speeds = 3;
        options.spark.predict.points = 3;
        options.cam.predict.points = options.cam.predict.coarse = 3;
        options.debounceSeconds = 0.0;
        return options;
    }
} // namespace

// An Economy bake runs on the options' own workers (the cores this process may use less one), lowered, where the round
// ran it on one (C's split, 31 Dec: 42 s against 80 on 4 cores, the player whole beside either). The workers decide only
// how many of the fixed shares run at once, so the tables are the same to the bit whatever their number: one worker
// against three, every table and key. (Both on one full-rate program, held here, so one compile.)
TEST_CASE("an Economy bake's tables are the same to the bit on one worker and on several", "[engine][sim][bake][nightly]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto full = compiled(simDir(), {}, error);
    REQUIRE(full != nullptr);
    const auto economy = simAtInnerRate(full, 48000.0, error);
    if (economy == nullptr)
        SKIP("the program does not take TEE_ENGINE_RATE_48000: " << error);
    const auto held = FullRateProgram::of(economy);   // one compile for both services
    REQUIRE(held->waitFor(std::chrono::seconds(300)));
    CalibrationBakeOptions one = smallEconomyBake(), three = smallEconomyBake();
    one.spark.predict.threads = one.cam.predict.threads = 1;
    three.spark.predict.threads = three.cam.predict.threads = 3;
    const auto a = economyTables(economy, one, 0.1);
    const auto b = economyTables(economy, three, 0.1);
    for (const auto& [path, values] : a)
    {
        CAPTURE(path);
        CHECK(b.at(path) == values);
    }
}

// The full-rate program kept a while after an Economy bake (CalibrationBakeOptions::keepFullRateSeconds; the lead's 12:49,
// C's measure: each bake after an idle compiled it again, 7 to 9 s): a second edit's bake inside the keep compiles
// nothing, one after it compiles once. The keep made 3 s here. The first bake's workers are counted: it runs on the
// options' own (the cores this process may use less one), not on the round's one.
TEST_CASE("an Economy service keeps its full-rate program a while after a bake, and lets it go after", "[engine][sim][bake][nightly]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto full = compiled(simDir(), {}, error);
    REQUIRE(full != nullptr);
    const auto economy = simAtInnerRate(full, 48000.0, error);
    if (economy == nullptr)
        SKIP("the program does not take TEE_ENGINE_RATE_48000: " << error);
    CalibrationBakeOptions options = smallEconomyBake();
    options.keepFullRateSeconds = 3.0;
    std::vector<std::string> warnings;
    Build base(economy->fields());
    REQUIRE(base.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/economy-four-15.json",
                          BuildPart::Whole, warnings, error));
    FullRateProgram::finishAll();   // a compile another case let go of, still running, would be found: none started (1 Jan)
    CalibrationBakeService bakes(economy, options);
    const auto bake = [&](double more) {
        Build edited(economy->fields());
        REQUIRE(edited.load(base.save(), BuildPart::Whole, warnings, error));
        REQUIRE(edited.set("engine.compression", edited.get("engine.compression") + more));
        const int before = FullRateProgram::compilesStarted();
        REQUIRE(bakes.consider(edited) != KnockBakeState::Current);
        bool applied = false;
        REQUIRE(untilByProgress(bakes, [&] {
            REQUIRE(bakes.state() != KnockBakeState::Failed);
            applied = bakes.takeAndApply(edited, error);
            return applied;
        }));
        return FullRateProgram::compilesStarted() - before;
    };
    // the first compiles, and runs on the options' own workers: each curve's pool lowers the workers past its first
    // (Predict.cpp), so one worker (the round's line) starts none and this holds the gain (VER3's LOW 2, 31 Dec)
    const int workersBefore = backgroundCount(Background::Worker).asked;
    CHECK(bake(0.1) == 1);
    const int workersStarted = backgroundCount(Background::Worker).asked - workersBefore;
    const int workers = std::clamp(usableCores() - 1, 1, 6);   // the options' default (Predict.h)
    CAPTURE(usableCores(), workers, workersStarted);
    if (workers > 1)
        CHECK(workersStarted > 0);   // three workers on four cores: red with the round's one-worker line
    else
        CHECK(workersStarted == 0);   // one on two cores (the lead's 14:44: the player before the bake's seconds)
    CHECK(bake(0.2) == 0);   // at once after: inside the keep
    std::this_thread::sleep_for(std::chrono::seconds(5));
    CHECK(bake(0.3) == 1);   // after the keep: let go, compiled again
}

// The bound's measure (not a check; run by hand, C's page): the schedule above with nothing beside, its beside stretches
// as long as the work's (TEE_TIMING_IDLE_BESIDE windows each, by default 6); prints the same line
TEST_CASE("an Economy player by turns with nothing beside it (the timing bound's measure)", "[.][timing-calibration]")
{
    const char* n = std::getenv("TEE_TIMING_IDLE_BESIDE");
    const TurnsFigures f = playByTurns(false, true, n != nullptr ? std::atoi(n) : 6);
    WARN(describe(f));
}

// The break (by hand, C's page): the same with the bake and its compile at the player's own priority; prints the same line
TEST_CASE("an Economy player by turns beside a bake at its own priority (the timing case's break)", "[.][timing-break]")
{
    const TurnsFigures f = playByTurns(true, false, 0);
    WARN(describe(f));
}

// The quit within a compile (the lead's, 19:38): the application closes its window and its audio device in run() and
// returns; a full-rate compile still running is joined at the process's end (FullRateProgram's holder). Run in a
// process of its own by the case below: an Economy service asked a bake and let go while it prepares, then the case
// returns, saying when.
TEST_CASE("a quit within a compile: its process (run by the case below)", "[.][quit-within-compile]")
{
    std::string error;
    const auto full = compiled(simDir(), {}, error);
    REQUIRE(full != nullptr);
    const auto economy = simAtInnerRate(full, 48000.0, error);
    REQUIRE(economy != nullptr);
    std::vector<std::string> warnings;
    Build b(economy->fields());
    REQUIRE(b.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/economy-four-15.json",
                       BuildPart::Whole, warnings, error));
    REQUIRE(b.set("engine.compression", b.get("engine.compression") + 0.1));
    CalibrationBakeOptions quick;
    quick.debounceSeconds = 0.0;
    {
        CalibrationBakeService bakes(economy, quick);
        REQUIRE(bakes.consider(b) != KnockBakeState::Current);
        REQUIRE(untilByProgress(bakes, [&] { return bakes.status().preparing; }));
    }
    const double now = std::chrono::duration<double>(std::chrono::system_clock::now().time_since_epoch()).count();
    std::printf("quit-case-returned-at %.3f\n", now);
    std::fflush(stdout);
}

// ... the process ends: the holder's join bounded by the compile (seconds), its exit clean
TEST_CASE("a quit within a compile: the process ends once the compile does", "[engine][sim][bake][nightly]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
#if !defined(__linux__)
    SKIP("the case runs itself again through /proc/self/exe (Linux)");
#else
    const std::filesystem::path self = std::filesystem::read_symlink("/proc/self/exe");
    const std::string command = "\"" + self.string() + "\" \"a quit within a compile: its process*\" 2>&1";
    FILE* child = popen(command.c_str(), "r");
    REQUIRE(child != nullptr);
    std::string out;
    char line[512];
    while (std::fgets(line, sizeof line, child) != nullptr)
        out += line;
    const int status = pclose(child);
    const double ended = std::chrono::duration<double>(std::chrono::system_clock::now().time_since_epoch()).count();
    INFO(out);
    CHECK(status == 0);
    const auto at = out.find("quit-case-returned-at ");
    REQUIRE(at != std::string::npos);
    const double returned = std::stod(out.substr(at + 22));
    const double lingered = ended - returned;
    CHECK(lingered >= 0.0);
    CHECK(lingered < 60.0);   // the compile's seconds, never a hang
    WARN("the process lingered " << lingered << " s past its case, its compile's end");
#endif
}

// The bake's threads are below ours, read back; and on a saturated machine (the lead's of 00:03, VER's measure: the
// paced case alone cannot tell lowered from not on a quiet machine). GATES on the read-back alone: every compile's
// thread, bake coordinator and predictor worker that asked to be lowered reads its class back as asked
// (ThreadPriority.h; red with VER's break, a lowering recorded but not made). REPORTS, does not gate (its name says so),
// what discriminates: the paced 48 kHz player alone, beside twice nproc busy threads at our priority, and beside them
// lowered; then a frame thread at 60 Hz reading the bake's status (CalibrationBakeService's mutex_) and the full-rate
// program (FullRateProgram's registry and the object's own lock) while a Full bake and an Economy compile run, lowered,
// beside those busy threads at our priority: its worst wait on each, the priority inversion VER named.
TEST_CASE("the bake's threads read back below ours; a saturated machine's player and frame figures (reports)",
          "[engine][sim][bake][nightly]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    const auto full = compiled(simDir(), {}, error);
    REQUIRE(full != nullptr);
    const auto economy = simAtInnerRate(full, 48000.0, error);
    if (economy == nullptr)
        SKIP("the program does not take TEE_ENGINE_RATE_48000: " << error);
    const unsigned cores = std::max(1u, std::thread::hardware_concurrency());
    FullRateProgram::finishAll();   // the player alone is alone: no compile another case let go of still running (1 Jan)

    // the paced player, its blocks' work in ms by phase
    SimHost host;
    LoadOptions lo;
    lo.sampleRate = 48000.0;
    lo.maxBlock = 512;
    REQUIRE(host.attach(economy, lo, error));
    host.prepare(48000.0, 512);
    SimControls c;
    c.ignition = 2;
    host.setControls(c);
    std::atomic<int> phase{0};
    std::mutex playedMutex;
    std::vector<std::pair<int, double>> played;
    std::atomic<bool> playing{true};
    std::thread device([&] {
        std::vector<float> l(512), r(512);
        const auto period = std::chrono::nanoseconds(10'666'667);
        auto due = std::chrono::steady_clock::now();
        while (playing.load())
        {
            const auto from = std::chrono::steady_clock::now();
            host.process(l.data(), r.data(), 512);
            const double ms =
                std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - from).count();
            {
                const std::lock_guard<std::mutex> lock(playedMutex);
                played.emplace_back(phase.load(), ms);
            }
            due += period;
            std::this_thread::sleep_until(due);
        }
    });
    std::this_thread::sleep_for(std::chrono::seconds(2));
    c.ignition = 1;
    c.throttle = 0.3f;
    host.setControls(c);
    std::this_thread::sleep_for(std::chrono::seconds(2));

    // busy threads: twice the cores, spinning, at our priority or lowered
    std::atomic<bool> busy{false};
    std::vector<std::thread> spinners;
    const auto startBusy = [&](bool lowered) {
        busy = true;
        for (unsigned i = 0; i < 2 * cores; ++i)
            spinners.emplace_back([&busy, lowered] {
                if (lowered)
                    lowerThisThread(Background::Worker);
                volatile double x = 1.0;
                while (busy.load(std::memory_order_relaxed))
                    x = x * 1.0000001 + 1e-9;
            });
    };
    const auto stopBusy = [&] {
        busy = false;
        for (std::thread& t : spinners)
            t.join();
        spinners.clear();
    };
    phase = 1;   // alone
    std::this_thread::sleep_for(std::chrono::seconds(10));
    phase = 2;   // beside busy threads at our priority
    startBusy(false);
    std::this_thread::sleep_for(std::chrono::seconds(10));
    stopBusy();
    phase = 3;   // beside busy threads lowered
    startBusy(true);
    std::this_thread::sleep_for(std::chrono::seconds(10));
    stopBusy();

    // The counts from here on are the bake's and the compile's alone: taken after phase 3, whose spinners are lowered
    // as Background::Worker too (VER2's read, 30 Dec: taken before, they met the workers' count by themselves, and the
    // case stayed green with the predictor's own lowering, Predict.cpp, taken out: on Windows the one line that lowers
    // the workers). Phase 4's spinners are at our priority: they ask nothing.
    const BackgroundCount compileBefore = backgroundCount(Background::Compile);
    const BackgroundCount bakeBefore = backgroundCount(Background::Bake);
    const BackgroundCount workerBefore = backgroundCount(Background::Worker);

    // the frame's waits on the bake's and the compile's locks, beside busy threads at our priority
    phase = 4;
    startBusy(false);
    std::vector<std::string> warnings;
    Build edited(full->fields());
    REQUIRE(edited.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/economy-four-15.json",
                            BuildPart::Whole, warnings, error));
    REQUIRE(edited.set("engine.compression", edited.get("engine.compression") + 0.1));
    CalibrationBakeOptions options;
    options.debounceSeconds = 0.0;
    // what the frame does each tick (ServiceBake::tick and its status line: takeAndApply, state, status: the service's
    // mutex_), and what B's readers will (FullRateProgram's of and ready: the registry's lock, the object's)
    std::vector<double> bakeWaits, programWaits;
    {
        CalibrationBakeService bakes(full, options);   // the Full bake: its coordinator and the predictor's workers
        REQUIRE(bakes.consider(edited) != KnockBakeState::Current);
        const auto compile = FullRateProgram::of(economy);   // an Economy compile: its thread
        Build shown(full->fields());
        REQUIRE(shown.load(edited.save(), BuildPart::Whole, warnings, error));
        const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(30);
        auto due = std::chrono::steady_clock::now();
        while (std::chrono::steady_clock::now() < until)
        {
            auto from = std::chrono::steady_clock::now();
            std::string taken;
            (void)bakes.takeAndApply(shown, taken);
            (void)bakes.state();
            (void)bakes.status();
            bakeWaits.push_back(
                std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - from).count());
            from = std::chrono::steady_clock::now();
            (void)FullRateProgram::of(economy)->ready();
            programWaits.push_back(
                std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - from).count());
            due += std::chrono::microseconds(16'667);
            std::this_thread::sleep_until(due);
        }
        // the read-back below wants the predictor's workers asked: they come with the bake's first point, which may
        // come after the 30 s measured (lowered beside busy threads of ours): waited for by the bake's progress
        // (or until the bake is over: a bake ended with no worker asked is then red below, at once, not after the stall)
        CHECK(untilByProgress(bakes, [&] {
            const KnockBakeState s = bakes.state();
            return backgroundCount(Background::Worker).asked > workerBefore.asked || s == KnockBakeState::Ready
                   || s == KnockBakeState::Current || s == KnockBakeState::Failed;
        }));
    }   // the service let go at once; the compile goes on alone (joined at the run's end)
    const auto worstAndTail = [](std::vector<double> v) {
        std::sort(v.begin(), v.end());
        std::ostringstream o;
        if (v.empty())
            return std::string("none");
        o << "worst " << v.back() << " ms, 99.9th "
          << v[std::min(v.size() - 1, static_cast<std::size_t>(0.999 * static_cast<double>(v.size())))] << " ms";
        return o.str();
    };
    stopBusy();
    playing = false;
    device.join();

    // the read-back: every one asked is held (the gate)
    const BackgroundCount compileAfter = backgroundCount(Background::Compile);
    const BackgroundCount bakeAfter = backgroundCount(Background::Bake);
    const BackgroundCount workerAfter = backgroundCount(Background::Worker);
    CAPTURE(compileAfter.asked - compileBefore.asked, bakeAfter.asked - bakeBefore.asked,
            workerAfter.asked - workerBefore.asked);
    CHECK(compileAfter.asked - compileBefore.asked >= 1);
    CHECK(bakeAfter.asked - bakeBefore.asked >= 1);
    CHECK(workerAfter.asked - workerBefore.asked >= 1);
    CHECK(compileAfter.held - compileBefore.held == compileAfter.asked - compileBefore.asked);
    CHECK(bakeAfter.held - bakeBefore.held == bakeAfter.asked - bakeBefore.asked);
    CHECK(workerAfter.held - workerBefore.held == workerAfter.asked - workerBefore.asked);

    // the figures, reported
    const auto figures = [&](int which) {
        std::vector<double> ms;
        for (const auto& [p, t] : played)
            if (p == which)
                ms.push_back(t);
        std::ostringstream o;
        if (ms.empty())
            return std::string("no blocks");
        std::sort(ms.begin(), ms.end());
        std::size_t late = 0;
        for (const double t : ms)
            late += t > 10.666667 ? 1 : 0;
        o << ms.size() << " blocks, " << late << " late, worst " << ms.back() << " ms, 99.9th "
          << ms[std::min(ms.size() - 1, static_cast<std::size_t>(0.999 * static_cast<double>(ms.size())))] << " ms";
        return o.str();
    };
    WARN(cores << " cores; the player alone: " << figures(1) << "; beside " << 2 * cores
               << " busy threads at our priority: " << figures(2) << "; beside them lowered: " << figures(3)
               << "; beside busy threads, a bake and a compile: " << figures(4) << ". The frame ("
               << bakeWaits.size() << " frames at 60 Hz): on the bake's lock (takeAndApply, state, status) "
               << worstAndTail(bakeWaits) << "; on the full-rate program's (of, ready) " << worstAndTail(programWaits));
}

// The shipped form (the bake lowered, ThreadPriority.h) finishes beside a busy machine's OTHER programs (the lead's (c),
// 30 Dec). On Linux, nice counts only within a session's autogroup (sched(7), autogroup on here and on most desktops):
// a lowered bake beside busy threads of its own session waits for them (the stall rule above, 188.6 s to a first
// point), beside other sessions' it has its session's share. So: 2 x nproc busy processes, each in a session of its
// own (setsid: a new autogroup), and the bake of the cache case above (the economy four, the spark at two speeds at full
// load) as shipped, waited for by its progress. Measured before the case was written: 43 s to its table so, against
// 141 s and still red with the same load in the bake's own session. Linux only: elsewhere the case has no sessions to
// make.
TEST_CASE("a lowered bake finishes beside busy programs in other sessions", "[engine][sim][bake][nightly]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
#if !defined(__linux__)
    SKIP("the case makes sessions with setsid (Linux)");
#else
    std::string error;
    const auto sim = compiled(simDir(), {}, error);
    REQUIRE(sim != nullptr);
    Build build(sim->fields());
    std::vector<std::string> warnings;
    REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/archetypes/economy-four-15.json",
                           BuildPart::Whole, warnings, error));
    if (build.fieldOf("ecu.maps.knockLimitAuto") < 0)
        SKIP("the program has no knock-limit table yet");
    unbaked(build);
    ScratchFolder scratch("tee-lowered-beside");
    CalibrationBakeOptions options;   // lowered: the shipped default
    REQUIRE(options.lowered);
    options.debounceSeconds = 0.0;
    options.bakeCam = false;
    options.spark.pedals = {1.0};
    options.spark.speeds = 2;
    options.cacheDirectory = scratch.dir / "cache";

    struct Busy
    {
        std::vector<pid_t> pids;
        ~Busy()
        {
            for (const pid_t p : pids)
                ::kill(p, SIGKILL);
            for (const pid_t p : pids)
                ::waitpid(p, nullptr, 0);
        }
    } busy;
    const unsigned n = 2 * std::max(1u, std::thread::hardware_concurrency());
    const pid_t parent = ::getpid();
    for (unsigned i = 0; i < n; ++i)
    {
        const pid_t p = ::fork();
        REQUIRE(p >= 0);
        if (p == 0)
        {
            // gone with the test, however it ends (ctest's TIMEOUT, a crash, kill -9: VER2's read, 30 Dec, found
            // them living on under init): the parent's death kills the child; and a parent already gone is checked
            ::prctl(PR_SET_PDEATHSIG, SIGKILL);
            if (::getppid() != parent)
                ::_exit(0);
            ::setsid();   // a session (and an autogroup) of its own
            volatile double x = 1.0;
            for (;;)
                x = x * 1.0000001 + 1e-9;
        }
        busy.pids.push_back(p);
    }
    // each in its own session before the bake is asked
    const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(10);
    for (const pid_t p : busy.pids)
        while (::getsid(p) != p && std::chrono::steady_clock::now() < until)
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
    for (const pid_t p : busy.pids)
        REQUIRE(::getsid(p) == p);
    REQUIRE(::getsid(busy.pids.front()) != ::getsid(0));

    const auto from = std::chrono::steady_clock::now();
    CalibrationBakeService service(sim, options);
    REQUIRE(service.consider(build) != KnockBakeState::Current);
    bool applied = false;
    CHECK(untilByProgress(service, [&] {
        REQUIRE(service.state() != KnockBakeState::Failed);
        applied = service.takeAndApply(build, error);
        return applied;
    }));
    const double seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - from).count();
    INFO(error);
    REQUIRE(applied);
    CHECK(knockLimitCurrent(build, *sim));
    CHECK(backgroundCount(Background::Bake).held >= 1);   // it ran lowered
    WARN("a lowered bake beside " << n << " busy processes in other sessions: its table in " << seconds << " s");
#endif
}
