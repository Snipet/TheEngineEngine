// tests/ui/views/TablePageTests.cpp: the page the frame gives a table that a workspace's own page holds among other things.
// The real Spec's tables are pressed one by one in build.outline.tables; there each is a map, a curve or a long array, which
// its first field alone tells whole. Here is one that it does not: an array of five, which a page may show as a table.
#include "ViewKit.h"

#include "kit/inspect/Outline.h"
#include "kit/inspect/RowsPage.h"

namespace
{
    using namespace tee::test::views;

    class ShortArrayWorkspace final : public tee::ui::Workspace
    {
    public:
        explicit ShortArrayWorkspace(tee::ui::WorkspaceContext& c) : Workspace(c) {}
        const char* id() const override { return "air"; }
        const char* title() const override { return "AIR"; }
        std::vector<std::string> sections() const override { return { "boost" }; }
        std::string inspectorPage() const override
        {
            return "section \"SHORT\" layout=column { knob boost.level\n array made.cells\n array made.others\n }\n";
        }

    protected:
        void layout(const funkgui::Rect&) override {}
    };

    // A table's row opens a page with every field of that table, and of no other.
    // Fails under: the table's page made from its first field alone (the lead's break); openTable() taking any table's page.
    VIEW_TEST(testTableOwn, "frame.table.own")
    {
        tee::ui::DemoRig demo{ 4.6, true };
        std::vector<tee::ui::FieldInfo> fields;
        for (int i = 0; i < demo.doc.count(); ++i)
            fields.push_back(demo.doc.info(i));
        for (const char* array : { "made.cells", "made.others" })
            for (int i = 0; i < 5; ++i)
            {
                tee::ui::FieldInfo f;
                f.array = array;
                f.path = f.array + "[" + std::to_string(i) + "]";
                f.arrayLabel = f.array == "made.cells" ? "Cells" : "Others";
                f.label = f.arrayLabel + " " + std::to_string(i + 1);
                f.element = i;
                f.extent = 5;
                fields.push_back(f);
            }
        tee::ui::MemoryDoc doc(fields);
        CHECK(!tee::ui::arrayAsTable(doc.info(doc.find("made.cells[0]"))));
        tee::ui::FrameServices services;
        services.app = demo.app;
        std::vector<tee::ui::WorkspaceSlot> slots = tee::ui::defaultSlots();
        for (tee::ui::WorkspaceSlot& sl : slots)
            if (sl.id == "air")
                sl.make = [](tee::ui::WorkspaceContext& c) -> std::unique_ptr<tee::ui::Workspace> {
                    return std::make_unique<ShortArrayWorkspace>(c);
                };
        tee::ui::AppFrame f(doc, demo.units, demo.engine, std::move(services), &demo.engine, &demo.engine, std::move(slots), 1280, 800);
        funkgui::HeadlessHost host(f, 0, 1.0f);
        f.show(f.find("air"));
        host.tick(5);
        CHECK(f.inspectorPageCount() == 3 && f.inspectorRows() != nullptr);
        if (f.inspectorRows() == nullptr)
            return 0;
        const std::vector<tee::ui::RowsPage::Table> tables = f.inspectorRows()->tables();
        CHECK(tables.size() == 2);
        for (const tee::ui::RowsPage::Table& t : tables)
        {
            f.showInspectorPage(0);
            CHECK(t.fields.size() == 5 && f.inspectorRows() != nullptr && f.inspectorRows()->focusTable(t.fields.front()));
            CHECK(f.edit(tee::ui::EditCommand::activate) && f.inspectorRows() == nullptr);
            const std::vector<int> came = fieldsOf(f.inspectorOutline(f.inspectorPageIndex()));
            CHECK_MSG(came == t.fields && f.inspectorTitle(f.inspectorPageIndex()) == tee::ui::upper(t.title),
                      t.title + ": opens " + f.inspectorTitle(f.inspectorPageIndex()) + " with " + std::to_string(came.size()) + " fields");
        }
        return 0;
    }
}
