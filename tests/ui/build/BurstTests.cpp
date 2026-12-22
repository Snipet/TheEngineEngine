// tests/ui/build/BurstTests.cpp: a burst of steps on a table's cell, then undo by the keys (IE-1): the frame closes the
// burst first, so that it is the step undone (AppFrame::closeBursts). The rows, the card and the stage have theirs in
// tests/ui/views/HandleKeysTests.cpp; a table needs the real Spec's page.
#include "BuildKit.h"

namespace
{
    using tee::ui::EditCommand;

    // Fails under: AppFrame::closeBursts without its table line.
    BUILD_TEST(burstTableTest, "build.burst.table")
    {
        tee::ui::AppFrame& f = *rig.frame;
        f.show(f.find("exhaust"));
        rig.host->tick(5);
        int first = -1;
        for (int p = 0; p < f.inspectorPageCount() && first < 0; ++p)
        {
            f.showInspectorPage(p);
            rig.host->tick(2);
            if (tee::ui::RowsPage* rows = f.inspectorRows(); rows != nullptr && !rows->tables().empty())
            {
                first = rows->tables().front().fields.front();
                CHECK(rows->focusTable(first));
            }
        }
        CHECK_MSG(first >= 0, "no page of EXHAUST holds a table");
        if (first < 0 || !f.edit(EditCommand::activate))
            return 0;
        rig.host->tick(2);
        CHECK(f.inspectorRows() == nullptr);
        const double was = rig.doc->get(first);
        const std::uint64_t step = rig.build->undoStep();
        CHECK(f.edit(EditCommand::valueUpCoarse));
        CHECK_MSG(rig.doc->gestureOpen() && rig.doc->get(first) != was, "the step made no burst");
        PRESS_KEYS(*rig.host, "cmd+z");
        CHECK_MSG(!rig.doc->gestureOpen(), "the table's burst is still open after an undo");
        CHECK_MSG(rig.doc->get(first) == was && rig.build->undoStep() == step, "the table's burst was not the step undone");
        return 0;
    }
}
