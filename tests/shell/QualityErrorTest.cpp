// tests/shell/QualityErrorTest.cpp: a quality's error is said of that quality only (docs/handoffs/fp-stamps.md, row 9; FP,
// 24 Dec). Economy asked for and given up before it was made, its failure was said while Full, the one asked for, played.
#include "player/SimAdapter.h"

#include <catch2/catch_test_macros.hpp>

#include <chrono>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <memory>
#include <string>
#include <thread>

using namespace tee;
namespace fs = std::filesystem;

TEST_CASE("shell: a quality given up while it is made leaves no error; one still wanted says it", "[shell][sim][quality]")
{
    // the simulator, broken at the economy's rate alone
    const fs::path dir = fs::path(TEE_SOURCE_DIR) / "out" / "shell" / "sim-no-economy";
    std::error_code ec;
    fs::remove_all(dir, ec);
    fs::create_directories(dir);
    fs::copy(fs::path(TEE_SOURCE_SIM_DIR), dir, fs::copy_options::recursive | fs::copy_options::overwrite_existing);
    std::string engine;
    {
        std::ifstream in(dir / "engine.fm", std::ios::binary);
        engine.assign(std::istreambuf_iterator<char>(in), {});
    }
    const std::string rate = "rate = 48000.0f;";
    REQUIRE(engine.find(rate) != std::string::npos);
    engine.replace(engine.find(rate), rate.size(), "rate = notThere;");
    std::ofstream(dir / "engine.fm", std::ios::binary) << engine;

    player::SimAdapter::Options o;
    o.directory = dir;
    o.optimisation = 0;
    std::string errors;
    const std::unique_ptr<player::SimAdapter> sim = player::SimAdapter::create(o, errors);
    INFO(errors);
    REQUIRE(sim != nullptr);
    const auto rest = [&] {
        for (int i = 0; i < 12000 && sim->qualitySwitching(); ++i)
        {
            sim->frame();
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
        sim->frame();
        return !sim->qualitySwitching();
    };
    sim->requestQuality(1);
    REQUIRE(sim->qualitySwitching());
    sim->requestQuality(0);
    REQUIRE(rest());
    CHECK(sim->quality() == 0);
    CHECK(sim->qualityError().empty());
    // asked for and kept to: it fails, and says why
    sim->requestQuality(1);
    REQUIRE(rest());
    CHECK(sim->qualityError().find("notThere") != std::string::npos);
    // given up after it failed: nothing is wrong with what plays
    sim->requestQuality(0);
    CHECK(sim->qualityError().empty());
}
