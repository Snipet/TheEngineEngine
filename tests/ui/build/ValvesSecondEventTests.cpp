// tests/ui/build/ValvesSecondEventTests.cpp: VALVES' amber line for a second exhaust event the engine does not start with, over the
// shipped builds and the real Spec (package IE-C; the rule: docs/handoffs/v-cams-start.md, section 7).
//
//   ui.build.valves.second   no shipped whole engine is spoken of as it comes; each one is with the event turned on at the Spec's own
//                            defaults, but a rotary and a two-stroke (not measured), and one on the Reference model
#include "build/BuildKit.h"

#include "views/engine/EngineModel.h"
#include "views/engine/TwoStroke.h"
#include "views/valves/ValvesModel.h"

#include <algorithm>

namespace
{
    namespace vv = tee::ui::valves;

    BUILD_TEST(valvesSecondTest, "build.valves.second")
    {
        std::vector<std::filesystem::path> files;
        for (const auto& e : std::filesystem::recursive_directory_iterator(TEE_UI_BUILDS_DIR))
            if (e.path().extension() == ".json" && (e.path().parent_path().filename() == "archetypes" || e.path().filename() == "first.json" || e.path().parent_path().filename() == "engines"))
                files.push_back(e.path());
        std::sort(files.begin(), files.end());
        int spoken = 0, rotaries = 0, twoStrokes = 0, reference = 0;
        for (const std::filesystem::path& file : files)
        {
            std::vector<std::string> warnings;
            std::string error;
            rig.reset();
            const std::string name = file.filename().string();
            CHECK_MSG(rig.build->loadFile(file, tee::BuildPart::Whole, warnings, error), name + ": " + error);
            tee::ui::BuildDoc& doc = *rig.doc;
            CHECK_MSG(vv::auxFault(doc) == vv::AuxFault::none, name + " is spoken of as it is shipped");
            const auto set = [&](const char* path, double v) {
                const int f = doc.find(path);
                CHECK_MSG(f >= 0, path);
                if (f >= 0)
                    doc.set(f, v);
            };
            const bool rotary = tee::ui::engine::layoutOf(doc).rotors > 0, two = tee::ui::engine::twoStrokeOf(doc).on;
            if (rotary || two)   // (with the Lab model on: silent for what they are, and not for their model)
                set("valve.model", 1.0);
            set("valve.auxOn", 1.0);
            set("valve.auxOpen", doc.info(doc.find("valve.auxOpen")).def);
            set("valve.auxDur", doc.info(doc.find("valve.auxDur")).def);
            const bool dial = doc.get(doc.find("valve.model")) < 0.5;
            const vv::AuxFault says = vv::auxFault(doc);
            CHECK_MSG(says == (rotary || two || dial ? vv::AuxFault::none : vv::AuxFault::cannotStart), name + " with the event on: " + std::to_string(static_cast<int>(says)));
            rotaries += rotary;
            twoStrokes += two;
            reference += dial;
            spoken += says != vv::AuxFault::none;
        }
        std::printf("  %d builds: spoken of %d; rotaries %d, two-strokes %d, on the Reference model %d\n", static_cast<int>(files.size()), spoken, rotaries, twoStrokes, reference);
        CHECK_MSG(spoken > 20 && rotaries > 0 && twoStrokes > 0, "a kind of engine is not among them");
        return 0;
    }
}
