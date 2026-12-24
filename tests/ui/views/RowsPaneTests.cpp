// tests/ui/views/RowsPaneTests.cpp: what the frame does with a page shown as rows, where it once went by the panel hidden
// under them (INSP-1): the page turned or covered with a control held or a burst open, a value's rectangle, the frame
// drawn again, the window's key releases and the loss of the keyboard. Written and green while the panel was still made.
#include "ViewKit.h"

#include "kit/bind/Binding.h"
#include "kit/inspect/Outline.h"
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
    // Fails under: Panes::set() not letting go of a pane that leaves (a drag; a burst has closeInspectorBursts() too).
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

    // A burst of the wheel on the part's card, which is over the stage and no pane, as the inspector's page is turned and as
    // the chat opens over it: closed at once, one step to undo.
    // Fails under: showInspectorPage() or openChat() without closeInspectorBursts(), whose card it is here.
    VIEW_TEST(testCardLeft, "frame.rows.card")
    {
        for (const bool chat : { false, true })
        {
            RowsRig rig;
            AppFrame& f = *rig.frame;
            f.mountChat(std::make_unique<tee::ui::Button>(f.nextId(), "Chat"));
            const auto wheelled = [&] {
                funkgui::Rect row, value;
                for (const int field : fieldsOf(f.partCardItem().outline()))
                    if (f.partCardItem().fieldRect(field, row, value) && !value.isEmpty())
                    {
                        rig.host->move(value.centreX(), value.centreY());
                        rig.host->wheel(value.centreX(), value.centreY(), 1.0f);
                        if (rig.demo.doc.gestureOpen())
                            return true;
                    }
                return false;
            };
            // presses over the stages until one opens a card, beside an inspector of two pages or more
            bool open = false;
            for (int w = 0; w < f.workspaceCount() && !open; ++w)
            {
                f.show(w);
                rig.host->tick(5);
                const funkgui::Rect st = f.stageRect();
                for (float y = st.y + 40.0f; y < st.bottom() - 20.0f && !open; y += 40.0f)
                    for (float x = st.x + 40.0f; x < st.right() - 20.0f && !open; x += 40.0f)
                    {
                        rig.host->click(x, y);
                        rig.host->tick(5);
                        open = f.partCard().isOpen() && (chat || f.inspectorPageCount() > 1) && wheelled();
                    }
            }
            const std::string at = chat ? "the chat opened" : "the page turned";
            CHECK_MSG(open, at + ": no card with a value to wheel");
            if (!open)
                continue;
            const int steps = rig.demo.doc.steps();
            if (chat)
                f.openChat(true);
            else
                f.showInspectorPage(f.inspectorPageIndex() == 0 ? 1 : 0);
            CHECK(f.partCard().isOpen() == !chat);
            CHECK_MSG(!rig.demo.doc.gestureOpen() && rig.demo.doc.steps() == steps + 1, at + ": the card's burst is still open");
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

    // A table's burst from the controller (MapEdit::edit) as the window loses the keyboard: closed at once, one step to
    // undo, and with the pointer holding the stage too, where closeBursts() leaves all as it is. A table's page left with
    // a burst open closed it as it was left: nothing is held on a page not shown.
    // Fails under: Panes::keysLost() going past a GuiPanel, or AppFrame::keysLost() without it; a page left with neither
    // closeInspectorBursts() nor Panes::set() to close its burst.
    VIEW_TEST(testTableKeysLost, "frame.rows.tablekeys")
    {
        enum class How { lost, lostHeld, left };
        for (const How how : { How::lost, How::lostHeld, How::left })
        {
            const std::string at = how == How::lost ? "lost" : how == How::lostHeld ? "lost, the pointer down" : "left";
            RowsRig rig;
            AppFrame& f = *rig.frame;
            f.showInspectorPage(rig.tablePage());
            rig.host->tick(5);
            CHECK(f.inspectorRows() == nullptr && f.inspector() != nullptr);
            tee::ui::MapEdit* cells = nullptr;
            for (const std::unique_ptr<tee::ui::Item>& item : f.inspector()->items())
                if (cells == nullptr)
                    cells = dynamic_cast<tee::ui::MapEdit*>(item.get());
            CHECK(cells != nullptr);
            if (cells == nullptr)
                return 0;
            const funkgui::Rect cell = cells->cellRect(1, 1);
            rig.host->press(cell.centreX(), cell.centreY());
            rig.host->release();
            CHECK(!rig.demo.doc.gestureOpen());
            const int steps = rig.demo.doc.steps();
            if (how == How::lostHeld)
                rig.host->press(f.stageRect().centreX(), f.stageRect().bottom() - 2.0f);
            CHECK_MSG(!rig.demo.doc.gestureOpen(), at + ": the press is a gesture of its own");
            CHECK_MSG(cells->edit(tee::ui::EditCommand::valueUp, false) || cells->edit(tee::ui::EditCommand::valueDown, false), at + ": no nudge");
            CHECK_MSG(rig.demo.doc.gestureOpen(), at + ": no burst");
            if (how == How::left)
                f.showInspectorPage(rig.page("BOOST"));
            else
                f.keysLost();
            CHECK_MSG(!rig.demo.doc.gestureOpen() && rig.demo.doc.steps() == steps + 1, at + ": the table's burst is still open");
            if (how == How::lostHeld)
                rig.host->release();
        }
        return 0;
    }

    // A table's page, a panel among pages of rows, follows the window: laid out again when it is resized, shown or not, and
    // inside the inspector's room. One made before the window's host (the workspace the application starts on) has the host
    // once there is one, and one made after has it as it is made: a drag on either is a gesture.
    // Fails under: placeInspector() or attached() going past a page's panel; makePanel() without its attach().
    VIEW_TEST(testTablePlaced, "frame.rows.table")
    {
        RowsRig rig;
        AppFrame& f = *rig.frame;
        const int table = rig.tablePage();
        CHECK(table >= 0);
        const auto dragged = [](AppFrame& frame, funkgui::HeadlessHost& at, const auto& doc) {
            for (const std::unique_ptr<tee::ui::Item>& item : frame.inspector()->items())
                if (auto* cells = dynamic_cast<tee::ui::MapEdit*>(item.get()))
                {
                    const funkgui::Rect cell = cells->cellRect(1, 1);
                    at.press(cell.centreX(), cell.centreY());
                    at.moveTo(cell.centreX(), cell.centreY() - 12.0f, 3);
                    const bool open = doc.gestureOpen();
                    at.release();
                    return open && !doc.gestureOpen() && doc.steps() == 1;
                }
            return false;
        };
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
        CHECK(early.inspectorMade() == made);
        CHECK_MSG(dragged(early, host, demo.doc), "a table's page made before the host takes no drag");
        // made after the host
        f.showInspectorPage(table);
        rig.host->tick(5);
        CHECK_MSG(dragged(f, *rig.host, rig.demo.doc), "a table's page made after the host takes no drag");
        return 0;
    }

    // An own page of rows on AIR's place that counts the times its text is asked for.
    int textsAsked = 0;
    std::uint64_t countingKey = 0;
    class CountingWorkspace final : public tee::ui::Workspace
    {
    public:
        explicit CountingWorkspace(tee::ui::WorkspaceContext& c) : Workspace(c) {}
        const char* id() const override { return "air"; }
        const char* title() const override { return "AIR"; }
        std::vector<std::string> sections() const override { return { "boost" }; }
        tee::ui::Outline inspectorOutline() const override
        {
            namespace outline = tee::ui::outline;
            tee::ui::Outline page{ outline::heading("COUNTED"), outline::field(ctx_.doc.find("boost.level")),
                                   outline::action("press", "PRESS", false, "Does nothing.") };
            return outline::page(std::move(page));
        }
        std::string inspectorPage() const override
        {
            ++textsAsked;
            return tee::ui::pageGui(ctx_.doc, { ctx_.doc.find("boost.level") });
        }
        bool inspectorAction(const std::string&) override { return true; }
        std::uint64_t inspectorKey() const override { return countingKey; }

    protected:
        void layout(const funkgui::Rect&) override {}
    };

    // A page of rows is never made from text: a workspace's own is not asked for its text while its page is made, shown,
    // made again (its key, an action, the units), searched, wheeled, turned and covered; and over every workspace of the
    // rail only a page with no rows has a FieldPage. A test that asks for one gets it, and only that page.
    // Fails under: makeInspector() asking inspectorPage() of a workspace that gives an outline, or making a panel under rows;
    // the constructor asking for the text; showInspectorPage(), openChat() or frameKey() going by inspector() under rows.
    VIEW_TEST(testRowsNoText, "frame.rows.notext")
    {
        tee::ui::DemoRig demo{ 4.6, true };
        tee::ui::FrameServices services;
        services.app = demo.app;
        std::vector<tee::ui::WorkspaceSlot> slots = tee::ui::defaultSlots();
        for (tee::ui::WorkspaceSlot& sl : slots)
            if (sl.id == "air")
                sl.make = [](tee::ui::WorkspaceContext& c) -> std::unique_ptr<tee::ui::Workspace> {
                    return std::make_unique<CountingWorkspace>(c);
                };
        textsAsked = 0;
        AppFrame f(demo.doc, demo.units, demo.engine, std::move(services), &demo.engine, &demo.engine, std::move(slots), 1280, 800);
        f.mountChat(std::make_unique<tee::ui::Button>(f.nextId(), "Chat"));
        tee::test::GestureWatch watch(f, demo.doc, TEE_GESTURE_FAIL);
        funkgui::HeadlessHost host(watch, 0, 1.0f);
        f.show(f.find("air"));
        host.settle();
        CHECK(f.inspectorPageCount() == 1 && f.inspectorRows() != nullptr && f.inspectorOutline(0).size() == 3);
        const int made = f.inspectorMade();
        ++countingKey;
        host.tick(2);
        demo.units.choose(tee::ui::Quantity::pressure, 1);
        host.tick(2);
        CHECK(f.inspectorAction("press"));
        host.tick(2);
        CHECK_MSG(f.inspectorMade() >= made + 3, std::to_string(f.inspectorMade() - made) + " remakes");
        const funkgui::Rect v = f.inspectorValueRect("boost.level");
        host.move(v.centreX(), v.centreY());
        host.wheel(v.centreX(), v.centreY(), 1.0f);
        host.tick(60);
        f.inspectorRows()->rows().setFilter("level");
        host.tick(5);
        f.openChat(true);
        host.tick(2);
        f.openChat(false);
        f.setKeyReleases(true);
        f.keysLost();
        TEE_DRAW(host);
        (void)f.fieldsShown();
        (void)f.fieldsNotRead();
        CHECK_MSG(textsAsked == 0, "asked for its text " + std::to_string(textsAsked) + " times");
        int rows = 0, texts = 0;
        for (int w = 0; w < f.workspaceCount(); ++w)
        {
            f.show(w);
            host.tick(2);
            std::vector<bool> fromText;
            for (int p = 0; p < f.inspectorPageCount(); ++p)
            {
                f.showInspectorPage(p);
                host.tick(1);
                const bool shownAsRows = f.inspectorRows() != nullptr;
                (void)f.needsDraw();
                CHECK_MSG(f.inspectorFromText(p) != shownAsRows, f.slot(w).id + " / " + f.inspectorTitle(p));
                (shownAsRows ? rows : texts) += 1;
                fromText.push_back(!shownAsRows);
            }
            for (int p = 0; p < f.inspectorPageCount(); ++p)   // (and once each has been turned from)
                CHECK_MSG(f.inspectorFromText(p) == fromText[static_cast<std::size_t>(p)], f.slot(w).id + " / " + f.inspectorTitle(p) + ", turned from");
        }
        CHECK(rows > 5 && texts > 0 && textsAsked == 0);
        f.show(f.find("air"));
        host.tick(1);
        CHECK(f.inspector() != nullptr && f.inspectorFromText(0) && textsAsked == 1 && f.inspectorRows() != nullptr);
        std::printf("  %d pages of rows made from no text; %d pages with no rows, each a panel from text\n", rows, texts);
        return 0;
    }
}
