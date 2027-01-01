// tests/host/AfterFirstTest.cpp: LoadOptions::afterFirst, the same engine at another moment (docs/handoffs/
// heat-seeds.md, kind 2: X's ask for the judge, the lead's order of 17:32). The build `first` over the default engine,
// as the application opens it: its configure at the first block draws the cylinders' biases. A seed written after that
// block leaves them as they were and changes the draws after it; the same seed in LoadOptions::initial (before the
// first block) gives another engine, its biases drawn anew from the seed (kind 3).
#include "Support.h"

#include "tee/Build.h"
#include "tee/SimHost.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <vector>
#include <catch2/catch_test_macros.hpp>

using namespace tee;
using namespace tee::test;

namespace
{
    struct Played
    {
        std::vector<double> bias;   // cylinders 1 to 4, after the first block
        double rsAfterFirst = 0.0;  // noise.rs after the first block
        std::vector<float> later;   // a second of sound, from the second block on
    };

    // `first`: the frames of the first call to process() (VER3's, 30 Dec: one sample; less than maxBlock; more, so that
    // process() cuts it into chunks of maxBlock and afterFirst lands after the first chunk, inside the call)
    Played play(const std::shared_ptr<Sim>& sim, const LoadOptions& options, int first)
    {
        SimHost host;
        std::string errors;
        REQUIRE(host.attach(sim, options, errors));
        // a build over the default engine, sent before the first block, as the application does: its configure at that
        // block draws the cylinders' biases from the stream as it stands (heat-seeds.md: `first`, -2.28 % and +0.67 %)
        Build build(host.fields());
        std::vector<std::string> warnings;
        REQUIRE(build.loadFile(std::filesystem::path(TEE_SOURCE_DIR) / "content/builds/first.json", BuildPart::Whole,
                               warnings, errors));
        build.attach(&host);
        build.flush();
        SimControls c;
        c.ignition = 2;
        c.throttle = 0.2f;
        host.setControls(c);
        const int block = options.maxBlock;
        std::vector<float> left(static_cast<std::size_t>(std::max(block, first))),
            right(static_cast<std::size_t>(std::max(block, first)));
        host.process(left.data(), right.data(), first);
        Played p;
        for (int cyl = 0; cyl < 4; ++cyl)
        {
            double b = 0.0;
            REQUIRE(host.readState("cyl[" + std::to_string(cyl) + "].bias", b));
            p.bias.push_back(b);
        }
        REQUIRE(host.readState("noise.rs", p.rsAfterFirst));
        const int blocks = static_cast<int>(options.sampleRate / block);
        for (int i = 0; i < blocks; ++i)
        {
            host.process(left.data(), right.data(), block);
            p.later.insert(p.later.end(), left.begin(), left.end());
        }
        return p;
    }
} // namespace

TEST_CASE("a seed after the first block keeps the engine's biases and changes its moment; one at load, another engine",
          "[engine][sim][simhost]")
{
    std::string error;
    const auto sim = compiled(std::filesystem::path(TEE_SOURCE_DIR) / "sim", {}, error);
    REQUIRE(sim != nullptr);
    LoadOptions plain = offline(48000.0, 512);
    constexpr double kSeed = 1.0 + 1000003.0;   // heat-seeds.md's first: 1 + 1000003 k, k = 1
    LoadOptions later = plain, atLoad = plain;
    later.afterFirst.push_back({"noise.rs", kSeed});
    atLoad.initial.push_back({"noise.rs", kSeed});

    for (const int first : {512, 1, 300, 1536})
    {
        CAPTURE(first);
        const Played a = play(sim, plain, first), b = play(sim, later, first), c = play(sim, atLoad, first);

        // the same engine: the biases the build's configure drew, to the bit, whatever the first call's length (the
        // configure runs in the first chunk, before the write after it)
        CHECK(b.bias == a.bias);
        // another engine off the line: its biases drawn anew from the seed
        CHECK(c.bias != a.bias);
        // written once, after the first chunk: within a first call of one chunk the stream stands at the seed when it
        // returns; a first call cut into chunks has drawn on from the seed in its later chunks
        if (first <= plain.maxBlock)
            CHECK(b.rsAfterFirst == kSeed);
        else
            CHECK(b.rsAfterFirst != a.rsAfterFirst);
        CHECK(a.rsAfterFirst != kSeed);
        // and the moment moved: the sound after it is not the plain run's
        double differ = 0.0;
        REQUIRE(a.later.size() == b.later.size());
        for (std::size_t k = 0; k < a.later.size(); ++k)
            differ += std::fabs(static_cast<double>(a.later[k]) - b.later[k]);
        CHECK(differ > 0.0);
        // heat-seeds.md's figures for `first` opened over the default engine, cylinders 1 and 2: -2.28 % and +0.67 %
        CAPTURE(a.bias, c.bias);
        CHECK(std::fabs(a.bias[0] - -0.0228) < 0.00005);
        CHECK(std::fabs(a.bias[1] - 0.0067) < 0.00005);
    }
    // a path the program lacks is skipped, as `initial`'s
    LoadOptions missing = plain;
    missing.afterFirst.push_back({"no.such.path", 1.0});
    const Played a = play(sim, plain, 512), d = play(sim, missing, 512);
    CHECK(d.bias == a.bias);
    CHECK(d.rsAfterFirst == a.rsAfterFirst);
}
