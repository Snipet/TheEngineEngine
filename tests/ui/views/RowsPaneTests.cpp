// tests/ui/views/RowsPaneTests.cpp: what the frame does with a page shown as rows, where it once went by the panel hidden
// under them (INSP-1): the page turned or covered with a control held or a burst open, a value's rectangle, the frame
// drawn again, the window's key releases and the loss of the keyboard. Written and green while the panel was still made.
#include "ViewKit.h"

#include "kit/inspect/RowsPage.h"
#include "kit/widgets/Basic.h"
#include "kit/widgets/Tables.h"

#include <functional>

namespace
{
    using namespace tee::test::views;
    using tee::ui::AppFrame;

    // The frame over the demo at AIR's BOOST page: rows, with a table's page after it.
    struct RowsRig
    {
        tee::ui::DemoRig demo{ 4.6, true };
        std::unique_ptr<AppFrame> frame;
        std::unique_ptr<tee::test::GestureWatch> watch;
        std::unique_ptr<funkgui::HeadlessHost> host;
        tee::test::GestureWatch::End end;

        RowsRig()
        {
            demo.engine.hold(true);
            tee::ui::FrameServices s;
            s.app = demo.app;
            s.undo = [this] { demo.doc.undo(); };
            s.redo = [this] { demo.doc.redo(); };
            frame = std::make_unique<AppFrame>(demo.doc, demo.units, demo.engine, std::move(s), &demo.engine, &demo.engine,
                                               tee::ui::defaultSlots(), 1280, 800);
            watch = std::make_unique<tee::test::GestureWatch>(*frame, demo.doc, TEE_GESTURE_FAIL);
            host = std::make_unique<funkgui::HeadlessHost>(*watch, 0, 1.0f);
            end.of(*watch);
            demo.engine.set("engine.state", 0.0);
            frame->show(frame->find("air"));
            host->tick(2);
            frame->showInspectorPage(page("BOOST"));
            host->settle();
        }
        int page(const char* title) const
        {
            for (int p = 0; p < frame->inspectorPageCount(); ++p)
                if (frame->inspectorTitle(p) == title)
                    return p;
            return -1;
        }
        // The first page that is a table alone, a FieldPage.
        int tablePage()
        {
            const int was = frame->inspectorPageIndex();
            int found = -1;
            for (int p = 0; p < frame->inspectorPageCount() && found < 0; ++p)
            {
                frame->showInspectorPage(p);
                if (frame->inspectorRows() == nullptr)
                    found = p;
            }
            frame->showInspectorPage(was);
            return found;
        }
        double level() const { return demo.doc.get(demo.doc.find("boost.level")); }
    };

    // A burst of the wheel or a drag on a row's value, and the rows go from under it: nothing is left open, what was done is
    // one step, and undo takes it back.
    // Three things close them, and any one is enough: closeInspectorBursts() (a burst), the page let go of by
    // showInspectorPage() and openChat(), and Panes::set() for a pane that leaves.
    // Fails under: a page turned with none of the three.
    VIEW_TEST(testRowsLeft, "frame.rows.left")
    {
        struct Way
        {
            const char* what;
            std::function<void(RowsRig&)> leave;
        };
        const Way ways[] = {
            { "another page of rows", [](RowsRig& r) { r.frame->showInspectorPage(r.page("INTAKE")); } },
            { "a table's page", [](RowsRig& r) { r.frame->showInspectorPage(r.tablePage()); } },
            { "the chat", [](RowsRig& r) { r.frame->openChat(true); } },
            { "the settings", [](RowsRig& r) { r.frame->showUnits(true); } },
            { "another workspace", [](RowsRig& r) { r.frame->show(r.frame->find("car")); } },
            { "another part", [](RowsRig& r) { r.frame->select("intake"); r.host->tick(1); } },
        };
        for (const Way& way : ways)
            for (const bool held : { false, true })
            {
                RowsRig rig;
                AppFrame& f = *rig.frame;
                f.mountChat(std::make_unique<tee::ui::Button>(f.nextId(), "Chat"));
                CHECK(f.inspectorRows() != nullptr && rig.tablePage() >= 0);
                const std::string at = std::string(way.what) + (held ? ", a drag held" : ", a burst open");
                const double was = rig.level();
                const int steps = rig.demo.doc.steps();
                const funkgui::Rect v = f.inspectorValueRect("boost.level");
                CHECK(!v.isEmpty());
                if (held)
                {
                    rig.host->press(v.centreX(), v.centreY());
                    rig.host->moveTo(v.centreX() + 30.0f, v.centreY(), 3);
                }
                else
                {
                    rig.host->move(v.centreX(), v.centreY());
                    rig.host->wheel(v.centreX(), v.centreY(), 1.0f);
                }
                CHECK_MSG(rig.demo.doc.gestureOpen() && rig.level() != was, at + ": nothing was open");
                way.leave(rig);
                CHECK_MSG(!rig.demo.doc.gestureOpen(), at + ": still open");
                const double now = rig.level();
                if (held)
                {
                    rig.host->moveTo(v.centreX() + 60.0f, v.centreY(), 3);
                    rig.host->release();
                }
                rig.host->tick(60);
                CHECK_MSG(rig.level() == now, at + ": the hand still moves the value it left");
                CHECK_MSG(!rig.demo.doc.gestureOpen() && rig.demo.doc.steps() == steps + 1, at + ": " + std::to_string(rig.demo.doc.steps() - steps) + " steps");
                rig.demo.doc.undo();
                CHECK_MSG(rig.level() == was, at + ": undo does not take it back");
            }
        return 0;
    }

    // A value's rectangle is its row's: none for a field another page has, one the search has taken off the list, one in a
    // folded section; and on a table's page, the panel's own.
    // Fails under: inspectorValueRect() falling through to a panel under the rows when they do not show the field.
    VIEW_TEST(testRowsRect, "frame.rows.rect")
    {
        RowsRig rig;
        AppFrame& f = *rig.frame;
        CHECK(!f.inspectorValueRect("boost.level").isEmpty());
        CHECK(f.inspectorValueRect("intake.plenum").isEmpty() && f.inspectorValueRect("no.such").isEmpty());
        f.inspectorRows()->rows().setFilter("no such words");
        rig.host->tick(30);
        CHECK(f.inspectorValueRect("boost.level").isEmpty());
        f.inspectorRows()->rows().setFilter("");
        std::string head;
        for (const tee::ui::OutlineEntry& e : f.inspectorRows()->rows().outline())
        {
            if (e.kind == tee::ui::OutlineEntry::Kind::heading)
                head = e.text;
            if (e.field >= 0 && rig.demo.doc.info(e.field).path == "boost.level")
                break;
        }
        f.inspectorRows()->rows().fold(head, true);
        rig.host->tick(30);
        CHECK_MSG(f.inspectorValueRect("boost.level").isEmpty(), "in the folded " + head);
        f.inspectorRows()->rows().fold(head, false);
        rig.host->tick(30);
        CHECK(!f.inspectorValueRect("boost.level").isEmpty());
        return 0;
    }

    // At rest the frame is not drawn again; anything the rows show that changes has it drawn.
    // Fails under: frameKey() without the shown rows' own key.
    VIEW_TEST(testRowsDrawn, "frame.rows.drawn")
    {
        RowsRig rig;
        AppFrame& f = *rig.frame;
        const auto rest = [&](const char* what) {
            rig.host->settle();
            int still = 0;                   // ticks with nothing to draw, one after another (the list eases to its place)
            for (int t = 0; t < 120 && still < 5; ++t)
            {
                TEE_DRAW(*rig.host);
                rig.host->tick(1);
                still = f.needsDraw() ? 0 : still + 1;
            }
            CHECK_MSG(still == 5, std::string("no rest after ") + what);
        };
        const auto level = [&] { return rig.demo.doc.find("boost.level"); };
        // each done past the frame's own input, which draws by itself
        const std::pair<const char*, std::function<void()>> changes[] = {
            { "a value written", [&] { rig.demo.doc.set(level(), rig.demo.doc.get(level()) * 0.9); } },
            { "the search", [&] { f.inspectorRows()->rows().setFilter("level"); } },
            { "the search cleared", [&] { f.inspectorRows()->rows().setFilter(""); } },
            { "CHANGED", [&] { f.inspectorRows()->rows().setChangedOnly(true); } },
            { "CHANGED off", [&] { f.inspectorRows()->rows().setChangedOnly(false); } },
            { "the units", [&] { rig.demo.units.choose(tee::ui::Quantity::pressure, 1); } },
        };
        rig.host->move(5.0f, 5.0f);
        rest("the first draw");
        for (const auto& [what, change] : changes)
        {
            change();
            rig.host->tick(1);
            CHECK_MSG(f.needsDraw(), std::string(what) + ": not drawn");
            rest(what);
        }
        // hover help over a row: its box comes after a rest of the pointer, and goes
        funkgui::Rect v;
        for (const int i : f.inspectorRows()->fields())
            if (v.isEmpty())
                v = f.inspectorValueRect(rig.demo.doc.info(i).path);
        CHECK(!v.isEmpty());
        rig.host->move(v.x - 40.0f, v.centreY());
        TEE_DRAW(*rig.host);
        bool drawn = false;
        for (int t = 0; t < 90 && !f.inspectorRows()->tooltip().shown(); ++t)
        {
            rig.host->tick(1);
            drawn = f.needsDraw();
            TEE_DRAW(*rig.host);
        }
        CHECK(f.inspectorRows()->tooltip().shown() && drawn);
        return 0;
    }

    // The window's key releases reach a panel that is shown (a table's page), made before they were said and after; the loss
    // of the keyboard closes a burst on the rows and leaves the page as it is.
    // Fails under: setKeyReleases() passing no panel; a page made again without them. (The burst is closed by closeBursts()
    // and by Panes::keysLost(), either enough: frame.burst.stage.)
    VIEW_TEST(testRowsKeys, "frame.rows.keys")
    {
        RowsRig rig;
        AppFrame& f = *rig.frame;
        const int table = rig.tablePage();
        CHECK(table >= 0);
        for (const bool on : { true, false })
        {
            f.setKeyReleases(on);
            f.showInspectorPage(table);
            CHECK(f.inspectorRows() == nullptr && f.inspector() != nullptr && f.inspector()->keyReleases() == on);
            f.show(f.find("car"));
            f.show(f.find("air"));
            f.showInspectorPage(table);
            CHECK(f.inspectorRows() == nullptr && f.inspector() != nullptr && f.inspector()->keyReleases() == on);
        }
        f.showInspectorPage(rig.page("BOOST"));
        rig.host->settle();
        const funkgui::Rect v = f.inspectorValueRect("boost.level");
        const int steps = rig.demo.doc.steps();
        rig.host->move(v.centreX(), v.centreY());
        rig.host->wheel(v.centreX(), v.centreY(), 1.0f);
        CHECK(rig.demo.doc.gestureOpen());
        const tee::ui::RowsPage* rows = f.inspectorRows();
        f.keysLost();
        CHECK(!rig.demo.doc.gestureOpen() && rig.demo.doc.steps() == steps + 1);
        CHECK(f.inspectorRows() == rows && f.inspectorTitle(f.inspectorPageIndex()) == "BOOST");
        return 0;
    }

    // A table's page, a panel among pages of rows, follows the window: laid out again when it is resized, shown or not, and
    // inside the inspector's room. One made before the window's host (the workspace the application starts on) has the host
    // once there is one: a drag on it is a gesture, as on one made after.
    // Fails under: placeInspector() or attached() going past a page's panel.
    VIEW_TEST(testTablePlaced, "frame.rows.table")
    {
        RowsRig rig;
        AppFrame& f = *rig.frame;
        const int table = rig.tablePage();
        CHECK(table >= 0);
        for (const bool shown : { true, false })
            for (const auto& [w, h] : { std::pair{ 1600, 1000 }, std::pair{ 1100, 700 } })
            {
                f.showInspectorPage(shown ? table : rig.page("BOOST"));
                rig.host->resize(w, h);
                rig.host->tick(3);
                f.showInspectorPage(table);
                const tee::ui::FieldPage& page = *f.inspector();
                const std::string at = std::to_string(w) + (shown ? ", shown" : ", not shown");
                CHECK_MSG(f.inspectorRows() == nullptr && page.width() == w && page.height() == h, at + ": its size is " + std::to_string(page.width()));
                const funkgui::Rect room = f.inspectorRect();
                int inside = 0;
                for (const std::unique_ptr<tee::ui::Item>& item : page.items())
                    if (const auto* map = dynamic_cast<const tee::ui::MapEdit*>(item.get()); map != nullptr && map->shown())
                    {
                        const funkgui::Rect b = map->bounds();
                        CHECK_MSG(!b.isEmpty() && b.x >= room.x && b.right() <= room.right() + 0.5f, at + ": the table is outside the inspector");
                        ++inside;
                    }
                CHECK_MSG(inside == 1, at + ": " + std::to_string(inside) + " tables");
            }
        // made before the host
        tee::ui::DemoRig demo{ 4.6, true };
        tee::ui::FrameServices services;
        services.app = demo.app;
        tee::ui::AppFrame early(demo.doc, demo.units, demo.engine, std::move(services), &demo.engine, &demo.engine, tee::ui::defaultSlots(), 1280, 800);
        early.show(early.find("air"));
        const int made = early.inspectorMade();
        funkgui::HeadlessHost host(early, 0, 1.0f);
        CHECK(early.inspectorMade() == made);
        for (int p = 0; p < early.inspectorPageCount(); ++p)
        {
            early.showInspectorPage(p);
            if (early.inspectorRows() == nullptr)
                break;
        }
        CHECK(early.inspectorRows() == nullptr && early.inspector() != nullptr);
        host.tick(5);
        tee::ui::MapEdit* cells = nullptr;
        for (const std::unique_ptr<tee::ui::Item>& item : early.inspector()->items())
            if (cells == nullptr)
                cells = dynamic_cast<tee::ui::MapEdit*>(item.get());
        CHECK(cells != nullptr && early.inspectorMade() == made);
        if (cells == nullptr)
            return 0;
        const funkgui::Rect cell = cells->cellRect(1, 1);
        host.press(cell.centreX(), cell.centreY());
        host.moveTo(cell.centreX(), cell.centreY() - 12.0f, 3);
        CHECK_MSG(demo.doc.gestureOpen(), "a table's page made before the host takes no drag");
        host.release();
        CHECK(!demo.doc.gestureOpen() && demo.doc.steps() == 1);
        return 0;
    }
}
