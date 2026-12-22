// tests/ui/build/DragBackTests.cpp: a drag brought back to where it began, through the application's document (IE-2): the
// value to the bit, no undo step, the redo steps kept, and the field's source, which the drag's first write removes, still
// there. On a handle (ui/kit/handles) and on an inspector's row. MemoryDoc has no sources, so only the real build shows it.
#include "BuildKit.h"

#include "kit/handles/Handles.h"
#include "kit/inspect/FieldInspector.h"

namespace
{
    BUILD_TEST(dragBackTest, "build.dragback")
    {
        tee::ui::FieldDoc& doc = *rig.doc;
        tee::Build& build = *rig.build;
        const std::string path = "engine.compression";
        const int comp = doc.find(path), idle = doc.find("engine.idleTrim");
        CHECK(comp >= 0 && idle >= 0);
        if (comp < 0 || idle < 0)
            return 0;
        for (const bool row : { false, true })
        {
            const std::string where = row ? "a row" : "a handle";
            doc.set(comp, 10.123456789);                 // no round step's value, nor one a float carries
            const double was = doc.get(comp);
            CHECK(build.setSource(path, { "the maker's sheet", "published" }));
            doc.set(idle, doc.get(idle) + 5.0);
            build.undo();
            const std::uint64_t step = build.undoStep(), redo = build.redoStep();
            CHECK(redo != 0);

            tee::ui::Board board{ 600, 400 };
            funkgui::HeadlessHost host{ board, 0, 2.0f };
            funkgui::Point at{ 300, 200 };
            if (row)
            {
                auto& rows = board.make<tee::ui::FieldInspector>(doc, rig.units, tee::ui::FieldInspector::Style::rows);
                rows.setOutline(tee::ui::outlineOf(doc, { comp }));
                rows.setPlace({ 20, 20, 340, 300 }, true);
                host.tick(3);
                funkgui::Rect r, v;
                CHECK(rows.fieldRect(comp, r, v));
                at = { v.centreX(), v.centreY() };
            }
            else
            {
                auto& set = board.make<tee::ui::HandleSet>(doc, rig.units);
                tee::ui::HandleDef d;
                d.name = "Compression";
                d.x = tee::ui::fieldValue(doc, path);
                tee::ui::HandlePlace p;
                p.grip = at;
                p.xPerPx = 0.05;
                p.numberShown = false;
                set.place(set.add(d), p);
                set.setPlace({ 0, 0, 600, 400 }, true);
                host.tick(3);
            }
            host.press(at.x, at.y);
            host.moveTo(at.x + 20.0f, at.y);
            tee::Build::FieldSource s;
            CHECK_MSG(doc.get(comp) != was && !build.source(path, s), where + ": the drag did not write");
            host.moveTo(at.x, at.y);
            host.release();
            CHECK_MSG(doc.get(comp) == was, where + ": the value is not back to the bit");
            CHECK_MSG(build.source(path, s) && s.confidence == "published", where + ": the field's source is lost");
            CHECK_MSG(build.undoStep() == step && build.redoStep() == redo, where + ": the undo or redo steps moved");
            CHECK(!doc.gestureOpen());
        }
        return 0;
    }
}
