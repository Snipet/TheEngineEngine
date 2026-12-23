// tests/ui/views/OutlineViewTests.cpp: the workspaces' own pages over the demo's document, each built directly and read
// back from its text (tests/ui/OutlineSame.h; INSP-1). The real Spec's are tests/ui/build/OutlineTests.cpp's: the demo has
// fields and labels of its own, and some of its maps have no formula switch, so their page is a table alone.
#include "OutlineSame.h"
#include "ViewKit.h"

#include "views/engine/EngineModel.h"
#include "views/engine/EngineWorkspace.h"
#include "views/tune/Tune.h"
#include "views/tune/TuneDemo.h"

#include <set>

namespace
{
    using namespace tee::test::views;

    // Fails under: TUNE's outline with a switch for a map that has none.
    VIEW_TEST(testOutlineDemo, "frame.outline.demo")
    {
        int pages = 0;
        for (const tee::ui::WorkspaceEntry& e : tee::ui::registeredWorkspaces())
        {
            const std::string id = e.id;
            StageRig rig(e.make, 1100, 700, 1.0f);
            tee::test::OwnPages own(rig.demo.doc);
            std::set<std::string> paths;
            for (int i = 0; i < rig.demo.doc.count(); ++i)
                paths.insert(rig.demo.doc.info(i).path);
            for (const std::string& s : tee::test::ownSelections(id))
                paths.insert(s);
            for (const std::string& s : paths)
            {
                rig.demo.selection.select(s);
                const std::string why = own.compare(*rig.ws);
                CHECK_MSG(why.empty(), id + " / " + s + ": " + why);
            }
            pages += own.compared;
        }
        CHECK_MSG(pages > 30, std::to_string(pages) + " pages");
        // ENGINE's amber lines: a piston too heavy, and a layout the simulator refused
        {
            StageRig rig(tee::ui::makeEngineWorkspace, 1100, 700, 1.0f);
            tee::test::OwnPages own(rig.demo.doc);
            rig.demo.doc.set(rig.demo.doc.find("engine.pistonMass"), 18.4);
            rig.demo.engine.set(tee::ui::engine::kTelLayoutRefused, 1.0);
            rig.demo.ctx.live.reset();
            rig.host->tick(1);
            for (const char* s : { "", "engine.layout", "engine.bore", "engine.cylinder[0]" })
            {
                rig.demo.selection.select(s);
                const std::string why = own.compare(*rig.ws);
                CHECK_MSG(why.empty(), std::string("engine, amber / ") + s + ": " + why);
            }
            rig.demo.selection.select("");
            const tee::ui::Outline o = rig.ws->inspectorOutline();
            const auto notes = std::count_if(o.begin(), o.end(), [](const tee::ui::OutlineEntry& e) { return e.kind == tee::ui::OutlineEntry::Kind::note; });
            CHECK_MSG(notes >= 3 && o.front().text.starts_with("THIS CUSTOM LAYOUT WAS REFUSED"), std::to_string(notes) + " amber lines");
        }
        // TUNE's maps, by their rows
        StageRig rig(tee::ui::makeTuneWorkspace, 1100, 700, 1.0f, 4.6);
        tee::ui::tunedemo::fillDocument(rig.demo.doc);
        rig.settle();
        tee::test::OwnPages own(rig.demo.doc);
        std::set<std::string> alone, switched;
        for (float y = 90.0f; y < 420.0f; y += 8.0f)
        {
            rig.host->click(100.0f, y);
            const std::string why = own.compare(*rig.ws);
            CHECK_MSG(why.empty(), "tune / " + rig.demo.selection.path() + ": " + why);
            const tee::ui::Outline o = rig.ws->inspectorOutline();
            if (!o.empty())
                (o.size() == 2 ? alone : switched).insert(rig.demo.selection.path());
        }
        CHECK_MSG(!alone.empty() && !switched.empty(), std::to_string(alone.size()) + " and " + std::to_string(switched.size()));
        std::printf("  %d pages of their own; TUNE's maps: %zu a table alone, %zu with a switch: the same built and read\n", pages,
                    alone.size(), switched.size());
        return 0;
    }
}
