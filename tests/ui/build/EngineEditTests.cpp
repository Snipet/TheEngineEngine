// tests/ui/build/EngineEditTests.cpp: the size taken by hand in ENGINE's pilot on the real Spec (package IE-3;
// ui/views/engine/CylinderEdit.h; docs/handoffs/ie3.md).
//
//   ui.build.engine.edit     every shipped four-stroke piston build made 86 x 86: read back so exactly, kept so through a file, one
//                            undo step, a listed engine still listed; and the simulator's own bore, stroke and rod of one
#include "build/BuildKit.h"

#include "views/engine/CylinderEdit.h"
#include "views/engine/EngineModel.h"

#include "tee/EnginePlayer.h"

#include <cmath>

namespace
{
    using tee::test::build::Rig;
    namespace en = tee::ui::engine;

    // Fails under: sizeNow() without its round reading.
    BUILD_TEST(engineEditSizeTest, "build.engine.edit")
    {
        int listed = 0, own = 0, other = 0;
        for (const auto& e : std::filesystem::recursive_directory_iterator(TEE_UI_BUILDS_DIR))
        {
            if (e.path().extension() != ".json")
                continue;
            tee::Build b(rig.sim->fields());
            std::vector<std::string> warnings;
            std::string error;
            if (!b.loadFile(e.path(), tee::BuildPart::Whole, warnings, error))
                continue;   // (not a build: content/builds/parts and the generators' data)
            tee::ui::BuildDoc doc(b);
            const en::SizeIn in = en::sizeIn(doc);
            const std::string name = e.path().filename().string();
            if (in == en::SizeIn::none)
            {
                ++other;
                continue;
            }
            const std::string before = b.save();
            doc.beginGesture();
            en::writeSize(doc, 0.086, en::sizeNow(doc).stroke);
            en::writeSize(doc, 0.086, 0.086);
            doc.endGesture();
            const auto exact = [](const tee::ui::FieldDoc& d) {
                const en::BoreStroke s = en::sizeNow(d);
                return static_cast<float>(s.bore) == 0.086f && static_cast<float>(s.stroke) == 0.086f
                    && (en::sizeIn(d) != en::SizeIn::listed || (s.bore == 0.086 && s.stroke == 0.086));
            };
            CHECK_MSG(exact(doc), name + ": " + std::to_string(en::sizeNow(doc).bore * 1e3) + " x " + std::to_string(en::sizeNow(doc).stroke * 1e3));
            CHECK_MSG((in == en::SizeIn::listed) == (en::sizeIn(doc) == en::SizeIn::listed), name + ": no longer the engine it was");
            tee::Build again(rig.sim->fields());
            CHECK_MSG(again.load(b.save(), tee::BuildPart::Whole, warnings, error), name + ": " + error);
            CHECK_MSG(exact(tee::ui::BuildDoc(again)), name + ": not kept through its file");
            if (b.save() != before)   // (one ships at 86 x 86: nothing written, no step owed)
                CHECK_MSG(b.undo() && b.save() == before, name + ": undo did not put it back");
            ++(in == en::SizeIn::listed ? listed : own);
        }
        CHECK_MSG(listed > 100 && own > 100, std::to_string(listed) + " listed, " + std::to_string(own) + " own");
        // the simulator's own: a listed four at 86 x 86, and a rod stated on it, which it does not read
        tee::ui::FieldDoc& doc = *rig.doc;
        doc.set(doc.find("engine.layout"), 5.0);
        en::writeSize(doc, 0.086, 0.086);
        doc.set(doc.find("engine.rodLength"), 0.200);
        CHECK(!en::rodTaken(doc));
        std::string error, warnings;
        auto player = tee::EnginePlayer::create(rig.sim, 48000.0, error);
        CHECK_MSG(player != nullptr, error);
        if (player == nullptr)
            return 1;
        tee::EngineBuild build;
        CHECK_MSG(tee::parseBuild(*player, rig.build->save(), "doc", build, error, warnings, false), error + warnings);
        tee::applyBuild(*player, build);
        std::vector<float> l(256), r(256);
        for (int i = 0; i < 8; ++i)
            player->process(l.data(), r.data(), 256);
        double bore = 0.0, stroke = 0.0, rod = 0.0;
        CHECK(player->read("bore", bore, error) && player->read("strokeUse", stroke, error) && player->read("rodRatio", rod, error));
        CHECK_MSG(std::fabs(bore - 0.086) < 1e-7 && std::fabs(stroke - 0.086) < 1e-7, std::to_string(bore) + " x " + std::to_string(stroke));
        CHECK_MSG(std::fabs(rod - 3.3) < 1e-5, "the simulator reads a listed engine's rod: " + std::to_string(rod));
        std::printf("  86 x 86 on %d listed and %d own engines, read back exactly (%d with no such cylinder)\n", listed, own, other);
        return 0;
    }
}
