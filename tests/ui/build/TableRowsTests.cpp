// tests/ui/build/TableRowsTests.cpp: build.outline.tables: a table's row in the inspector opens its own table's page, and back
// returns to it, over the real Spec (its made neighbour, a short array: tests/ui/views/TablePageTests.cpp).
#include "build/BuildKit.h"

#include "kit/inspect/Outline.h"
#include "kit/inspect/RowsPage.h"

#include <set>

namespace
{
    // A table's row opens its own table: every table's row of every page of rows, pressed as a controller does; the page that
    // comes holds that table's fields and has its title, and back from it the row has the focus (VER-E's find: with
    // openTable() taking the first page of any table, TUNE's Lambda opened the spark's and no case saw it).
    // Fails under: openTable() not going by the table's first field.
    BUILD_TEST(outlineTablesTest, "build.outline.tables")
    {
        using tee::ui::EditCommand;
        tee::ui::AppFrame& f = *rig.frame;
        int pressed = 0;
        std::set<std::string> opened;
        const int custom = rig.doc->find("engine.custom");   // one's own engine: ENGINE's arrays (BANK, CRANK PIN, ...)
        CHECK(custom >= 0);
        if (custom >= 0)
            rig.doc->set(custom, 1.0);
        std::vector<std::pair<int, const char*>> places;
        for (int w = 0; w < f.workspaceCount(); ++w)
            places.emplace_back(w, "");
        for (const char* selected : { "ecu", "ecu.maps", "boost", "exhaust" })   // a part with several tables: one list of them all
            places.emplace_back(f.find("tune"), selected);
        for (const auto& [w, selected] : places)
        {
            f.show(w);
            f.select(selected);
            rig.host->tick(2);
            for (int p = 0; p < f.inspectorPageCount(); ++p)
            {
                f.showInspectorPage(p);
                if (f.inspectorRows() == nullptr)
                    continue;
                f.inspectorRows()->rows().fold("BY HAND", false);   // (ENGINE's four crank tables stand under it: a heading that starts folded)
                const std::vector<tee::ui::RowsPage::Table> tables = f.inspectorRows()->tables();
                for (const tee::ui::RowsPage::Table& t : tables)
                {
                    const std::string at = f.slot(w).id + " / " + selected + " / " + f.inspectorTitle(p) + " / " + t.title;
                    CHECK_MSG(f.inspectorRows() != nullptr && f.inspectorRows()->focusTable(t.fields.front()), at + ": no row");
                    CHECK_MSG(f.edit(EditCommand::activate) && f.inspectorRows() == nullptr, at + ": opens nothing");
                    const int came = f.inspectorPageIndex();
                    CHECK_MSG(fieldsOf(f.inspectorOutline(came)) == t.fields && f.inspectorTitle(came) == tee::ui::upper(t.title),
                              at + ": opens " + f.inspectorTitle(came));
                    opened.insert(f.inspectorTitle(came));
                    CHECK_MSG(f.edit(EditCommand::back) && f.inspectorPageIndex() == p, at + ": back goes elsewhere");
                    ++pressed;
                    f.showInspectorPage(p);
                }
            }
        }
        // TUNE's maps and the arrays of ENGINE among them, or the walk pressed too few to tell one from another
        CHECK_MSG(pressed >= 10 && opened.size() >= 10, std::to_string(pressed) + " pressed, " + std::to_string(opened.size()) + " different");
        std::printf("  %d tables' rows pressed, %zu different pages: each its own\n", pressed, opened.size());
        return 0;
    }
}
