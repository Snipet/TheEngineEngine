// tests/ui/build/AirRunnersTests.cpp: ui.build.air.twostrokes: AIR's runners on the five shipped two-strokes, beside the
// running simulator's own: how many, how wide, how long, and the engine's volume.
#include "build/BuildKit.h"

#include "views/air/AirModel.h"

#include "tee/EnginePlayer.h"

#include <cmath>
#include <string>
#include <vector>

namespace
{
    BUILD_TEST(testAirTwoStrokes, "build.air.twostrokes")
    {
        std::string error;
        const std::unique_ptr<tee::EnginePlayer> player = tee::EnginePlayer::create(rig.sim, 48000.0, error);
        CHECK_MSG(player != nullptr, error);
        if (!player)
            return 0;
        for (const char* name : { "kart", "mx125", "road-twin", "triple", "utility" })
        {
            const std::string file = std::string("engines/two-stroke-") + name + ".json";
            std::vector<std::string> notes;
            CHECK_MSG(rig.build->loadFile(std::filesystem::path(TEE_UI_BUILDS_DIR) / file, tee::BuildPart::Whole, notes, error), file + ": " + error);
            tee::EngineBuild b;
            std::string warnings;
            CHECK_MSG(tee::parseBuild(*player, rig.build->save(), "doc", b, error, warnings, false), error);
            CHECK_MSG(warnings.empty(), file + ": " + warnings);
            player->reset();
            tee::applyBuild(*player, b);
            std::vector<float> l(256), r(256);
            for (int i = 0; i < 40; ++i)
                player->process(l.data(), r.data(), 256);
            const auto read = [&](const char* path) {
                double v = std::nan("");
                CHECK_MSG(player->read(path, v, error), std::string(path) + ": " + error);
                return v;
            };
            CHECK_MSG(read("cycleUse") > 0.5, file + " does not run as a two-stroke");
            const tee::ui::air::AirBuild a = tee::ui::air::resolveAir(*rig.doc);
            const auto near = [](double x, double y) { return std::fabs(x / y - 1.0) < 0.002; };
            CHECK_MSG(a.cylinders == static_cast<int>(read("lay.ports")), file + ": " + std::to_string(a.cylinders) + " runners");
            CHECK_MSG(near(a.runnerArea, read("intk.run[0].area")), file + ": runners of " + std::to_string(a.runnerArea * 1e6) + " mm^2");
            CHECK_MSG(near(a.runner, read("intk.run[0].len")), file + ": runners " + std::to_string(a.runner) + " m long");
            CHECK_MSG(near(a.displacement, read("vTotal")), file + ": " + std::to_string(a.displacement * 1000.0) + " L");
        }
        return 0;
    }
}
