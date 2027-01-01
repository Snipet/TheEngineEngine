// tests/ui/build/TableLeftTests.cpp: a page of the inspector gone within the half second of a step on it (IE-1). A table
// left right after a step on its cell (found by tests/ui/GestureWatch.h); a row whose own step makes its page again (the
// reviewer's finding). The table's burst closes by itself once it has rested, but a page that is not shown is not
// ticked and a page made again is gone, so the gesture stayed open for good: undo did nothing for the rest of the session.
#include "BuildKit.h"

#include <functional>

namespace
{
    using tee::ui::EditCommand;

    // Left by a controller's back, by another page, by another workspace, by the units: the step is made, nothing is open,
    // and undo takes it back. Fails under: AppFrame::showInspectorPage or makeInspector without its closeInspectorBursts().
    BUILD_TEST(tableLeftTest, "build.table.left")
    {
        const std::vector<std::pair<const char*, std::function<void(tee::ui::AppFrame&, int)>>> ways = {
            { "back", [](tee::ui::AppFrame& f, int) { f.edit(EditCommand::back); } },
            { "another page", [](tee::ui::AppFrame& f, int rows) { f.showInspectorPage(rows); } },
            { "another workspace", [](tee::ui::AppFrame& f, int) { f.show(f.find("car")); } },
            { "the settings", [](tee::ui::AppFrame& f, int) { f.showUnits(true); } },
        };
        for (const auto& [what, leave] : ways)
        {
            rig.reset();   // each on a document of its own
            tee::ui::AppFrame& f = *rig.frame;
            f.show(f.find("exhaust"));
            rig.host->tick(5);
            int first = -1, rowsPage = -1;
            for (int p = 0; p < f.inspectorPageCount() && first < 0; ++p)
            {
                f.showInspectorPage(p);
                rig.host->tick(2);
                if (tee::ui::RowsPage* rows = f.inspectorRows(); rows != nullptr && !rows->tables().empty())
                {
                    first = rows->tables().front().fields.front();
                    rowsPage = p;
                    CHECK(rows->focusTable(first));
                }
            }
            CHECK_MSG(first >= 0, "no page of EXHAUST holds a table");
            if (first < 0)
                return 0;
            CHECK(f.edit(EditCommand::activate));
            rig.host->tick(2);
            const double was = rig.doc->get(first);
            const std::uint64_t step = rig.build->undoStep();
            CHECK(f.edit(EditCommand::valueUpCoarse));
            CHECK(rig.doc->gestureOpen() && rig.doc->get(first) != was);
            leave(f, rowsPage);
            rig.host->tick(60);
            CHECK_MSG(!rig.doc->gestureOpen(), std::string("a table left by ") + what + ": its gesture is open for good");
            CHECK_MSG(rig.build->undoStep() != step, std::string("left by ") + what + ", the step was not made");
            PRESS_KEYS(*rig.host, "cmd+z");
            CHECK_MSG(rig.doc->get(first) == was, std::string("after a table left by ") + what + ", undo does nothing");
        }
        return 0;
    }

    // A step on a row whose field decides the page (the cylinders, the displacement, the bore): the page is made again
    // under the row's own burst, by the wheel and by a controller (the reviewer's finding: one notch over the cylinders, and
    // no undo for the session). Nothing stays open, and undo takes the step back; the compression, which remakes nothing, too.
    // Fails under: AppFrame::makeInspector without its closeInspectorBursts().
    BUILD_TEST(rowRemadeTest, "build.row.remade")
    {
        for (const char* path : { "engine.cylinders", "engine.displacement", "engine.bore", "engine.compression" })
            for (const bool wheel : { true, false })
            {
                rig.reset();
                tee::ui::AppFrame& f = *rig.frame;
                const std::string what = std::string(path) + (wheel ? ", a notch of the wheel" : ", a controller's step");
                std::vector<std::string> warnings;
                std::string error;
                if (std::string(path) == "engine.bore")   // on the page of an engine of one's own that states it
                    CHECK_MSG(rig.build->loadFile(std::filesystem::path(TEE_UI_BUILDS_DIR) / "archetypes/twin-cam-roadster-18.json",
                                                  tee::BuildPart::Whole, warnings, error), error);
                else
                    rig.doc->set(rig.doc->find("engine.custom"), 1.0);
                f.show(f.find("engine"));
                f.inspectorRows()->rows().fold("BY HAND", false);   // (the crank's own rows)
                rig.host->tick(30);
                const int field = rig.doc->find(path);
                const auto opened = f.openInspectorValue(path);
                CHECK_MSG(field >= 0 && opened == tee::ui::AppFrame::Opened::typing, what + ": " + tee::ui::AppFrame::openedWords(opened));
                if (opened != tee::ui::AppFrame::Opened::typing)
                    continue;
                PRESS_KEYS(*rig.host, "escape");
                rig.host->tick(20);
                const double was = rig.doc->get(field);
                const std::uint64_t step = rig.build->undoStep();
                const funkgui::Rect v = f.inspectorValueRect(path);
                if (wheel)
                    rig.host->wheel(v.centreX(), v.centreY(), 1.0f);
                else
                    CHECK(f.edit(EditCommand::valueUp));
                CHECK_MSG(rig.doc->get(field) != was, what + " did nothing");
                rig.host->tick(180);
                CHECK_MSG(!rig.doc->gestureOpen(), what + ": the gesture is open for good");
                CHECK_MSG(rig.build->undoStep() != step, what + ": the step was not made");
                PRESS_KEYS(*rig.host, "cmd+z");
                CHECK_MSG(rig.doc->get(field) == was, what + ", then undo: nothing");
            }
        return 0;
    }
}
