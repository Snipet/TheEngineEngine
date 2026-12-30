// tests/host/ServiceErrorTest.cpp: the predictor's and the dyno service's error is the newest request's
// (docs/handoffs/fp-stamps.md, row 10; FP, 24 Dec). A request answered "" only once its curve was in: until then the
// error of the one before was said of it. No bake, no whole curve: two speeds.
#include "Support.h"
#include "tee/Build.h"
#include "tee/Dyno.h"
#include "tee/Predict.h"
#include "tee/Sim.h"

#include <catch2/catch_test_macros.hpp>

#include <chrono>
#include <filesystem>
#include <functional>
#include <string>
#include <thread>

using namespace tee;
using namespace tee::test;

namespace
{
    bool until(const std::function<bool()>& done)
    {
        for (int i = 0; i < 12000; ++i)
        {
            if (done())
                return true;   // (asked no more: a curve is taken once)
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
        return false;
    }
}

TEST_CASE("a prediction asked for does not carry the error of the one before", "[engine][sim][predict]")
{
    std::string error;
    const std::shared_ptr<Sim> sim = compiled(std::filesystem::path(TEE_SOURCE_DIR) / "sim", {}, error);
    REQUIRE(sim != nullptr);
    Build build(sim->fields());
    PredictOptions o;
    o.brake = "host";                      // (it refuses a custom engine: an error a build makes)
    o.coarse = o.points = 2;
    PredictService predict(sim, o);
    REQUIRE(build.set("engine.custom", 1.0));
    predict.request(build);
    REQUIRE(until([&] { return !predict.error().empty() && !predict.busy(); }));
    REQUIRE(build.set("engine.custom", 0.0));
    predict.request(build);
    CHECK(predict.error() == "");
    PredictCurve curve;
    REQUIRE(until([&] { return predict.take(curve) && curve.refined; }));
    CHECK(predict.error() == "");
}

TEST_CASE("a dyno run asked for does not carry the error of the one before, nor of one it replaced", "[engine][sim][dyno]")
{
    std::string error;
    const std::shared_ptr<Sim> sim = compiled(std::filesystem::path(TEE_SOURCE_DIR) / "sim", {}, error);
    REQUIRE(sim != nullptr);
    const Build build(sim->fields());
    DynoPlan good;
    good.steps = { 300.0 };
    good.warmup = 0.2;
    good.settle = good.measure = 0.1;
    good.settleExhaust = false;
    DynoPlan bad = good;
    bad.fields = { "not.there" };
    DynoService dyno(sim);
    DynoCurve curve;
    REQUIRE_FALSE(dyno.request(build, bad, curve));
    REQUIRE(until([&] { return !dyno.error().empty(); }));
    REQUIRE_FALSE(dyno.request(build, good, curve));
    CHECK(dyno.error() == "");
    REQUIRE(until([&] { return dyno.take(curve); }));
    CHECK(dyno.error() == "");
    // replaced while it was refused, at each of many moments of it: never the newer one's error
    bool crossed = false;
    for (int i = 0; i < 15 && !crossed; ++i)
    {
        REQUIRE_FALSE(dyno.request(build, bad, curve));
        std::this_thread::sleep_for(std::chrono::microseconds(400 * i));
        good.pedal = 1.0 - 0.001 * (i + 1);   // (another plan each time, or the cache answers)
        REQUIRE_FALSE(dyno.request(build, good, curve));
        crossed = !until([&] { return !dyno.error().empty() || dyno.take(curve); }) || !dyno.error().empty();
    }
    CHECK_FALSE(crossed);
    // and replaced by one from the cache, which runs nothing: the older one's curve or error is nobody's
    for (int i = 0; i < 15 && !crossed; ++i)
    {
        REQUIRE_FALSE(dyno.request(build, bad, curve));
        std::this_thread::sleep_for(std::chrono::microseconds(400 * i));
        REQUIRE(dyno.request(build, good, curve));
        std::this_thread::sleep_for(std::chrono::milliseconds(30));
        crossed = !dyno.error().empty() || dyno.take(curve);
    }
    CHECK_FALSE(crossed);
}
