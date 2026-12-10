// tests/sim/ecu/OverrunSparkTest.cpp: a fuelled overrun's retarded spark reaches the charge under the baked spark (card
// N1, the lead's ruling of 10 Dec on docs/handoffs/n1-overrun-bangs.md, mend (i)). Under ecu.maps.sparkAuto each charge's
// spark is the formula's again, and its dilution terms (an earlier spark for a dilute charge's slow burn) gave back the
// overrun's retard: on first.json's overrun clip (G's, the listening pack's line 105: a quarter of the overrun's firings
// fuelled, 30 deg late, Burned in the pipe) every fuelled charge was lit before the top, none left fuel late and the pipe
// burned nothing (0 bangs, 0 J, in all three lifts). With the overrun's retard taken from the undiluted spark, its
// charges burn on past the exhaust's opening and the pipe burns them: here, at least one bang in each of the three
// lifts and some 100 J in all (measured 21 bangs, 852 J; P's measure: a new exhaust.bangTime with exhaust.bangEnergy
// over 0 inside a lift). Played as tee-render plays it (the timeline's runner, 512-sample blocks).
#include "Sim.h"
#include "tee/Timeline.h"

#include <catch2/catch_test_macros.hpp>

#include <cstdlib>
#include <filesystem>
#include <string>
#include <vector>

using namespace tee;

TEST_CASE("a fuelled overrun's retard reaches its charges under the baked spark: first.json's overrun clip burns in the "
          "pipe in every lift",
          "[ecu][integrated][nightly]")
{
    const std::filesystem::path root = TEE_SOURCE_DIR;
    std::string error;
    const char* other = std::getenv("TEE_SIM_DIR");   // (another sim tree, as the harness reads it)
    const std::shared_ptr<Sim> sim =
        Sim::compile(other != nullptr && *other != '\0' ? std::filesystem::path(other) : root / "sim", {}, error);
    INFO(error);
    REQUIRE(sim != nullptr);
    Timeline t;
    REQUIRE(loadTimeline(root / "content" / "scenarios" / "pops" / "pops-overrun-fuelled-burned.json", t, error));
    SimHost host;
    LoadOptions load;
    load.sampleRate = t.rate;
    load.maxBlock = t.block;
    load.worker = false;
    REQUIRE(host.attach(sim, load, error));
    Build build(sim->fields());
    std::vector<std::string> warnings;
    REQUIRE(build.loadFile(root / "content" / "builds" / "first.json", BuildPart::Whole, warnings, error));
    build.attach(&host);
    RunOptions options;
    options.telemetry = {"exhaust.bangTime", "exhaust.bangEnergy"};
    RunResult run;
    REQUIRE(runTimeline(host, build, t, options, run, error));
    const int ct = run.column("exhaust.bangTime"), ce = run.column("exhaust.bangEnergy");
    REQUIRE(ct >= 0);
    REQUIRE(ce >= 0);
    // the clip's three lifts (the throttle shut at 3.5, 6.0 and 8.5 s, each followed by its overrun)
    const double lifts[3][2] = {{3.6, 5.4}, {6.1, 7.9}, {8.6, 10.4}};
    int bangs[3] = {0, 0, 0};
    double energy = 0.0;
    double last = -1.0;
    for (std::size_t r = 0; r < run.rowCount(); ++r)
    {
        const double bt = run.at(r, std::size_t(ct)), be = run.at(r, std::size_t(ce));
        const double time = run.rowTime[r];
        if (bt != last && be > 0.0)
            for (int k = 0; k < 3; ++k)
                if (time >= lifts[k][0] && time < lifts[k][1])
                    bangs[k] += 1, energy += be;
        last = bt;
    }
    INFO("bangs a lift " << bangs[0] << ", " << bangs[1] << ", " << bangs[2] << "; " << energy << " J in all");
    CHECK(bangs[0] >= 1);
    CHECK(bangs[1] >= 1);
    CHECK(bangs[2] >= 1);
    CHECK(energy > 100.0);
}

// The same in the default tier, in seconds: one build, one lift, played as the clip plays it (first.json in neutral,
// started, one blip and its lift, 5.4 s). Mend (i)'s own mark: a fuelled overrun charge sparked after the top (only such a
// charge leaves fuel late, charge1.fm's inCyl under 1). Before it, none (the dilution's advance put all 123 of the clip's
// 0 to 26 deg before the top). (The pipe's bangs do not tell it: mend (ii)'s toll alone hands the pipe fuel, 7 bangs and
// 45 J in this lift, 372 J with both; nor does the V8 in drive, its overrun too little diluted.)
TEST_CASE("a fuelled overrun's retard reaches its charges under the baked spark: the clip's first lift sparks after the top",
          "[ecu][integrated]")
{
    tee::test::h::Sim s("first");
    s.set("env.temperature", 300.0);
    s.set("ecu.overrun.fuel", 0.25);
    s.set("ecu.overrun.retard", 30.0);
    s.set("exhaust.bang", 1);
    s.ctl().mode = tee::EnginePlayer::kModeDrive;
    s.ctl().lever = 0;
    s.ctl().clutch = 0.0;
    s.ctl().ignition = tee::EnginePlayer::kIgnitionOn;
    s.run(0.25);
    s.ctl().ignition = tee::EnginePlayer::kIgnitionStart;
    s.run(1.75);
    s.ctl().ignition = tee::EnginePlayer::kIgnitionOn;
    s.run(1.0);
    s.ctl().throttle = 1.0;
    s.run(0.5);
    s.ctl().throttle = 0.0;
    const double before = s.read("comb.lateSparks");
    s.run(1.9);
    const double late = s.read("comb.lateSparks") - before;
    INFO("fuelled overrun charges sparked after the top in the lift: " << late);
    CHECK(late >= 1.0);
}

// Mend (ii) (the same page): the fuel the dilution's toll leaves (combustion's cb) no longer vanishes. A fuelled overrun
// charge's leaves with it for the pipe; any other charge's is counted out of the tail. The balance, every kilogram of the
// charges' mixtures: burned in the cylinders + the toll counted out + handed to the pipe + flushed out unburned + still
// held (each cylinder's charge until its exhaust opens, the slugs waiting, the stores), within 0.1 % (the float's sums).
// (With this mend the clip's lifts burn in the pipe without mend (i) too, the toll's fuel alone: 7, 8, 6 bangs, 117 J;
// mend (i)'s own mark is the sparks after the top, above.)
// The V8 with both models, the pipe's burn, a fuelled overrun: three blips and lifts

#include <catch2/catch_approx.hpp>

TEST_CASE("a fuelled overrun's fuel is all accounted for: burned in the cylinder, out by the toll, to the pipe, flushed "
          "or held",
          "[ecu][integrated]")
{
    // twice, the second on the same player after its reset (the test helper reuses one): each balance alone, so the
    // tallies start with the account's (zeroed in Combustion's setup and the account's reset, both in the engine's init)
    for (int pass = 0; pass < 2; ++pass)
    {
        tee::test::h::Sim s("v8");
        s.set("ecu.model", 1);
        s.set("fuel.model", 1);
        s.set("engine.wallHeat", 1);
        s.set("exhaust.model", 1);
        s.set("exhaust.bang", 1);
        s.set("env.temperature", 300.0);
        s.set("ecu.overrun.fuel", 0.5);
        s.set("ecu.overrun.retard", 35.0);
        s.ctl().mode = tee::EnginePlayer::kModeDrive;
        s.ctl().ignition = tee::EnginePlayer::kIgnitionStart;
        s.run(1.0);
        s.ctl().ignition = tee::EnginePlayer::kIgnitionOn;
        s.run(1.0);
        for (int k = 0; k < 3; ++k)
        {
            s.ctl().throttle = 1.0;
            s.run(0.5);
            s.ctl().throttle = 0.0;
            s.run(1.8);
        }
        double held = 0.0;
        for (int c = 0; c < 16; ++c)
            held += s.read("ecu.one.account.hFuelP[" + std::to_string(c) + "]") +
                    s.read("ecu.one.account.hFuelU[" + std::to_string(c) + "]");
        for (int b = 0; b < 2; ++b)
        {
            held += s.read("ecu.one.account.fuel[" + std::to_string(b) + "]");
            for (int i = 0; i < 4; ++i)
                held += s.read("ecu.one.account.sFuel[" + std::to_string(b) + "][" + std::to_string(i) + "]");
        }
        const double mixed = s.read("comb.fuelMixed"), burned = s.read("comb.fuelBurned"), toll = s.read("comb.fuelToll");
        const double pipe = s.read("ecu.one.account.total"), flushed = s.read("ecu.one.account.flushed");
        INFO("pass " << pass << ": mixed " << mixed * 1e6 << " mg: burned " << burned * 1e6 << ", toll out " << toll * 1e6 << ", to the pipe "
                      << pipe * 1e6 << ", flushed " << flushed * 1e6 << ", held " << held * 1e6);
        REQUIRE(mixed > 0.0);
        CHECK(pipe > 0.0);
        CHECK(burned + toll + pipe + flushed + held == Catch::Approx(mixed).epsilon(0.001));
    }
}
