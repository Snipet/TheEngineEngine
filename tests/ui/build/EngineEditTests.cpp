// tests/ui/build/EngineEditTests.cpp: the size taken by hand in ENGINE's pilot on the real Spec (package IE-3;
// ui/views/engine/CylinderEdit.h; docs/handoffs/ie3.md).
//
//   ui.build.engine.edit     every shipped four-stroke piston build made 86 x 86: read back so exactly, kept so through a file, one
//                            undo step, a listed engine still listed; and the simulator's own bore, stroke and rod of one
//   ui.build.engine.valves   the section's two valves against the running simulator's, on every shipped build
#include "build/BuildKit.h"

#include "views/engine/CylinderEdit.h"
#include "views/engine/EngineModel.h"
#include "views/engine/SectionValves.h"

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

    // Fails under: another share of the bore for a size at 0, the two kinds swapped. (No shipped build states a valve over its bore.)
    BUILD_TEST(engineSectionValvesTest, "build.engine.valves")
    {
        std::string error, warnings;
        auto player = tee::EnginePlayer::create(rig.sim, 48000.0, error);
        CHECK_MSG(player != nullptr, error);
        if (player == nullptr)
            return 1;
        int real = 0, own = 0, dial = 0;
        std::vector<float> l(256), r(256);
        for (const auto& e : std::filesystem::recursive_directory_iterator(TEE_UI_BUILDS_DIR))
        {
            if (e.path().extension() != ".json")
                continue;
            tee::Build b(rig.sim->fields());
            std::vector<std::string> notes;
            if (!b.loadFile(e.path(), tee::BuildPart::Whole, notes, error))
                continue;
            tee::ui::BuildDoc doc(b);
            if (en::sizeIn(doc) == en::SizeIn::none)
                continue;   // (a rotary, a two-stroke: no valves)
            const std::string name = e.path().filename().string();
            const en::SectionValves s = en::sectionValves(doc, en::sizeOf(doc).bore, rig.units);
            const int model = doc.find("valve.model");
            if (model >= 0 && doc.get(model) < 0.5)
            {
                ++dial;
                CHECK_MSG(!s.words.empty() && s.words[0].text.find("CAM DIAL") != std::string::npos, name + ": the cam dial not said");
                continue;
            }
            tee::EngineBuild build;
            CHECK_MSG(tee::parseBuild(*player, b.save(), "doc", build, error, warnings, false), name + ": " + error);
            player->reset();
            tee::applyBuild(*player, build);
            // (on the starter: a lab over an engine that was already the size asked takes its bore at the first turn of the crank)
            player->controls().ignition = tee::EnginePlayer::kIgnitionStart;
            for (int i = 0; i < 8; ++i)
                player->process(l.data(), r.data(), 256);
            double in = 0.0, ex = 0.0;
            CHECK_MSG(player->read("vt.lab.head.dIn", in, error) && player->read("vt.lab.head.dEx", ex, error), name + ": " + error);
            CHECK_MSG(std::fabs(in - s.dIn) < 1e-6 && std::fabs(ex - s.dEx) < 1e-6,
                      name + ": drawn " + std::to_string(s.dIn * 1e3) + " / " + std::to_string(s.dEx * 1e3) + ", runs " + std::to_string(in * 1e3) + " / " + std::to_string(ex * 1e3));
            ++real;
            own += s.words[1].ink == en::SectionValves::Word::Ink::own || s.words[3].ink == en::SectionValves::Word::Ink::own ? 1 : 0;
        }
        CHECK_MSG(real > 50, std::to_string(real));
        std::printf("  the section's valves as the simulator runs them on %d builds (%d with a size of its own); %d under the cam dial\n", real, own, dial);
        return 0;
    }
}
