// tests/host/BakeGivenUpTest.cpp: a bake given up says nothing more of itself (docs/handoffs/fp-stamps.md, row 3; FP,
// 23 Dec). The worker reads the cache before it says what it does; a build made current meanwhile (an edit undone, another
// opened) sets the state Current, and the worker's "Checking" after it stood for good: nothing ran, nothing was asked, and
// the application's status never read Settled. Aimed at by the clock it came 7 times in 200; here the cache's file is a
// pipe, so the worker waits in the middle of its reading until the case lets it go on. (No such pipes on Windows.)
#if !defined(_WIN32)

#include "Support.h"
#include "tee/Bake.h"
#include "tee/Build.h"
#include "tee/Sim.h"

#include <catch2/catch_test_macros.hpp>

#include <chrono>
#include <filesystem>
#include <fstream>
#include <future>
#include <string>
#include <sys/stat.h>
#include <thread>
#include <vector>

using namespace tee;
using namespace tee::test;
namespace fs = std::filesystem;

namespace
{
    const fs::path kSim = fs::path(TEE_SOURCE_DIR) / "sim";

    void open(Build& build, const char* archetype)
    {
        std::vector<std::string> warnings;
        std::string error;
        REQUIRE(build.loadFile(fs::path(TEE_SOURCE_DIR) / "content" / "builds" / "archetypes" / (std::string(archetype) + ".json"),
                               BuildPart::Whole, warnings, error));
    }

    // One spark table of the cache, for the fields of `fieldsKey`, with a check set
    std::string entry(const Build& build, std::int64_t key, std::int64_t fieldsKey)
    {
        std::string table;
        for (const double v : build.values(build.fieldOf("ecu.maps.knockLimit")))
            table += (table.empty() ? "" : ",") + std::to_string(v);
        const std::string k = std::to_string(key);
        return R"({"format":"tee-bake-cache","key":)" + k + R"(,"fields":[["ecu.maps.knockLimit",[)" + table
               + R"(]],["ecu.maps.knockLimitAuto",[0]],["ecu.maps.knockLimitKey",[)" + k + R"(]]],"stillKnocking":[],"fieldsKey":)"
               + std::to_string(fieldsKey) + R"(,"check":{"speeds":[300],"torque":[300],"retard":[0],"valid":[true]}})";
    }

    // A pipe in the cache's place for a file: the worker that opens it waits until let go
    class Held
    {
    public:
        explicit Held(const fs::path& file) : file_(file) { REQUIRE(::mkfifo(file.c_str(), 0600) == 0); }
        // The worker is in the file now (a writer's open returns only once a reader has it).
        bool reached()
        {
            std::future<void> open = std::async(std::launch::async, [this] { out_.open(file_, std::ios::binary); });
            const bool there = open.wait_for(std::chrono::seconds(30)) == std::future_status::ready;
            if (!there)
                std::ifstream(file_).get();   // nobody came: a reader of our own, so that the open returns
            open.get();
            return there && out_.is_open();
        }
        void letGo(const std::string& text)
        {
            out_ << text;
            out_.close();
            CHECK(out_.good());
        }

    private:
        fs::path file_;
        std::ofstream out_;
    };

    struct Bench
    {
        std::shared_ptr<Sim> sim;
        Build stale, current;
        std::int64_t key = 0, fieldsKey = 0;
        fs::path cache;

        Bench(std::shared_ptr<Sim> s, const char* folder)
            : sim(std::move(s)), stale(sim->fields()), current(sim->fields()),
              cache(fs::path(TEE_SOURCE_DIR) / "out" / "host" / "bake-given-up" / folder)
        {
            open(stale, "small-block-57-carb");      // (no cam map in either: the spark is the whole bake)
            open(current, "big-block-74-pushrod-v8");
            REQUIRE(stale.set("engine.compression", stale.get("engine.compression") - 0.5));
            // current by its own key whatever program ships it: the case is not of the shipped tables
            REQUIRE(current.set("ecu.maps.knockLimitKey", static_cast<double>(knockLimitKey(current, *sim))));
            REQUIRE(knockLimitCurrent(current, *sim));
            Build aside = stale;
            aside.set("ecu.maps.knockLimitAuto", 1.0);
            key = knockLimitKey(aside, *sim);
            fieldsKey = knockLimitFieldsKey(aside);
            std::error_code ec;
            fs::remove_all(cache, ec);
            fs::create_directories(cache);
        }
        CalibrationBakeOptions options() const
        {
            CalibrationBakeOptions o;
            o.debounceSeconds = 0.0;
            o.cacheDirectory = cache;
            o.lowered = false;   // what a bake computes, not the application's road: at our priority (Bake.h)
            return o;
        }
    };

    // Current, and still so a while after the worker was let go
    bool staysCurrent(const CalibrationBakeService& bakes)
    {
        for (int i = 0; i < 100; ++i)
        {
            if (bakes.state() != KnockBakeState::Current)
                return false;
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
        return true;
    }
}

TEST_CASE("a bake given up while it reads the cache does not say Checking after it", "[engine][sim][bake]")
{
    std::string error;
    Bench b(compiled(kSim, {}, error), "checking");
    // a table to check, and beside it, newer, the file the worker is held in on its way
    const fs::path candidate = b.cache / "spark-2.json";
    std::ofstream(candidate, std::ios::binary) << entry(b.stale, 2, b.fieldsKey);
    fs::last_write_time(candidate, fs::file_time_type::clock::now() - std::chrono::hours(1));
    Held held(b.cache / "spark-1.json");
    CalibrationBakeService bakes(b.sim, b.options());
    REQUIRE(bakes.consider(b.stale) == KnockBakeState::Waiting);
    REQUIRE(held.reached());
    REQUIRE(bakes.consider(b.current) == KnockBakeState::Current);
    held.letGo("not an entry");
    CHECK(staysCurrent(bakes));
    CHECK(bakes.status().state == KnockBakeState::Current);
}

TEST_CASE("a bake given up as it takes a table from the cache does not say it was kept", "[engine][sim][bake]")
{
    std::string error;
    Bench b(compiled(kSim, {}, error), "kept");
    Held held(b.cache / ("spark-" + std::to_string(b.key) + ".json"));
    CalibrationBakeService bakes(b.sim, b.options());
    REQUIRE(bakes.consider(b.stale) == KnockBakeState::Waiting);
    REQUIRE(held.reached());
    REQUIRE(bakes.consider(b.current) == KnockBakeState::Current);
    held.letGo(entry(b.stale, b.key, b.fieldsKey));
    CHECK(staysCurrent(bakes));
    CHECK(bakes.status().kept.empty());
    CalibrationBakeResult none;
    CHECK_FALSE(bakes.take(none));
}

TEST_CASE("a bake still wanted says what it does, and what it took", "[engine][sim][bake]")
{
    std::string error;
    Bench b(compiled(kSim, {}, error), "wanted");
    {
        Held held(b.cache / ("spark-" + std::to_string(b.key) + ".json"));
        CalibrationBakeService bakes(b.sim, b.options());
        REQUIRE(bakes.consider(b.stale) == KnockBakeState::Waiting);
        REQUIRE(held.reached());
        held.letGo(entry(b.stale, b.key, b.fieldsKey));
        for (int i = 0; i < 2000 && bakes.state() != KnockBakeState::Ready; ++i)
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        CHECK(bakes.state() == KnockBakeState::Ready);
        CHECK(bakes.status().kept == std::vector<std::string>{ "spark map" });
    }
    fs::remove(b.cache / ("spark-" + std::to_string(b.key) + ".json"));
    std::ofstream(b.cache / "spark-2.json", std::ios::binary) << entry(b.stale, 2, b.fieldsKey);
    CalibrationBakeService bakes(b.sim, b.options());
    REQUIRE(bakes.consider(b.stale) == KnockBakeState::Waiting);
    for (int i = 0; i < 20000 && bakes.state() == KnockBakeState::Waiting; ++i)
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    CHECK(bakes.state() == KnockBakeState::Checking);
    CHECK(bakes.stage() == "spark map");
}
#endif
