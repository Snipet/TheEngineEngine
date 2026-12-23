// tests/ui/views/ViewHostTests.cpp: a funkgui::ui::View as a workspace on the real frame's stage (card UI-P1, step 1:
// ui/app/ViewWorkspace.h, the clause of keysToTextIn and the pilot's switch). A small stand-in View of its own, the
// shape of FG6's spike (a search field, sort tabs, a few cards that are buttons with a canvas()), is the GARAGE slot's
// own factory inside the real AppFrame over the demo. Behaviour only: no golden (UI-P1, "What stays the owner's").
// Every frame through TEE_DRAW (rejected == 0), every key through HostKeys.h (keysIgnored == 0). Software rasteriser
// only, no picture written.
#include "ViewKit.h"

#include "app/Look.h"
#include "app/Sheet.h"
#include "app/ViewWorkspace.h"

#include <funkgui/ui/Components.h>
#include <funkgui/ui/Element.h>

namespace
{
    using namespace tee::test::views;
    using tee::ui::AppFrame;
    namespace fui = funkgui::ui;

    // The stand-in: what the spike had, and what each case reads back.
    class StandInView final : public tee::ui::StageView
    {
    public:
        std::string search;
        int sort = 0;
        int chosen = -1;
        int builds = 0;
        bool animating = false;
        bool firstHadPanel = false;   // the first build (at attach, before any tick) read the sheet's token `panel`
        funkgui::Col firstPanel{};   // update() asks for every next frame (a live drawing's requestFrame())
        const std::vector<std::string> names = { "Big Block", "Hot Cam", "Twin Turbo", "Flat Six" };

        void update(float) override
        {
            if (animating)
                requestFrame();
        }

    protected:
        fui::Element buildStage(fui::BuildContext& cx) override
        {
            if (++builds == 1)
            {
                firstHadPanel = cx.tokens().has(tee::ui::sheet::tok::panel);
                firstPanel = cx.tokens().color(tee::ui::sheet::tok::panel);
            }
            fui::TextInputOptions o;
            o.placeholder = "Search";
            o.label = "Search";
            fui::Element grid = fui::div();
            grid.id("grid").flex().gap(8);
            for (std::size_t i = 0; i < names.size(); ++i)
            {
                if (!search.empty() && names[i].find(search) == std::string::npos)
                    continue;
                fui::Element card = fui::div();
                card.id("card:" + std::to_string(i)).role(funkgui::A11yRole::button).label(names[i]).w(140).h(90)
                    .onClick([this, i] { chosen = static_cast<int>(i); })
                    .child(fui::canvas([](funkgui::Canvas& c, const funkgui::Rect& r, const fui::PaintInfo& p) {
                               c.rrect(r.x, r.y, r.w, r.h, 4.0f, p.theme != nullptr ? p.theme->ink32 : funkgui::Col{});
                           }).sizeFull());
                grid.child(std::move(card));
            }
            fui::Element col = fui::div();
            col.sizeFull().p(12).gap(8)
                .child(fui::textInput(cx, "search", search, [this](const std::string& s) { search = s; }, o))
                .child(fui::tabs(cx, "sort", sort, { "NAME", "DATE" }, [this](int s) { sort = s; }, fui::div()))
                .child(std::move(grid))
                .child(fui::div().id("panel").h(10).bg(cx.tokens().color(tee::ui::sheet::tok::panel)));
            return col;
        }
    };

    StandInView* made = nullptr;   // the last stand-in the factory made (the frame's: it makes each slot's once)
    std::unique_ptr<tee::ui::Workspace> makeStandIn(tee::ui::WorkspaceContext& ctx)
    {
        auto view = std::make_unique<StandInView>();
        made = view.get();
        return std::make_unique<tee::ui::ViewWorkspace>(ctx, tee::ui::ViewWorkspace::Names{ "garage", "GARAGE", {} },
                                                        std::move(view));
    }

    // The frame over the demo with GARAGE's slot made by the stand-in, as a pilot (a test's registry), shown.
    struct HostRig
    {
        tee::ui::DemoRig demo{ 4.6, false };
        std::unique_ptr<AppFrame> frame;
        std::unique_ptr<tee::test::GestureWatch> watch;   // no script leaves a gesture open (GestureWatch.h)
        std::unique_ptr<funkgui::HeadlessHost> host;
        tee::test::GestureWatch::End end;
        StandInView* view = nullptr;
        tee::ui::ViewWorkspace* ws = nullptr;

        explicit HostRig(int w = 1280, int h = 800, float dpi = 2.0f, int theme = 0)
        {
            demo.engine.hold(true);
            demo.engine.set("engine.state", 0.0);   // at rest: nothing live moves the frame
            tee::ui::FrameServices s;
            s.app = demo.app;
            s.undo = [this] { demo.doc.undo(); };
            s.redo = [this] { demo.doc.redo(); };
            std::string why;
            const std::vector<tee::ui::PilotEntry> pilots = { { "garage", &makeStandIn } };
            std::vector<tee::ui::WorkspaceSlot> slots = tee::ui::slotsWithPilots({ "garage" }, why, pilots);
            CHECK_MSG(why.empty(), why);
            made = nullptr;
            frame = std::make_unique<AppFrame>(demo.doc, demo.units, demo.engine, std::move(s), &demo.engine,
                                               &demo.engine, std::move(slots), w, h);
            view = made;
            const int g = frame->find("garage");
            if (g >= 0)
                ws = dynamic_cast<tee::ui::ViewWorkspace*>(&frame->workspace(g));
            watch = std::make_unique<tee::test::GestureWatch>(*frame, demo.doc, TEE_GESTURE_FAIL);
            host = std::make_unique<funkgui::HeadlessHost>(*watch, theme, dpi);
            end.of(*watch);
            frame->show(g);
            host->tick(10);
            host->settle();
        }
        bool ok() const { return view != nullptr && ws != nullptr && frame->shown() == frame->find("garage"); }
        funkgui::Rect at(const char* id) const { return view->bounds(id); }
        void click(const char* id)
        {
            const funkgui::Rect r = at(id);
            host->click(r.centreX(), r.centreY());
            host->tick(1);
        }
        const funkgui::A11yItem* item(const std::string& title, std::vector<funkgui::A11yItem>& items) const
        {
            items = host->accessibility();
            for (const funkgui::A11yItem& it : items)
                if (it.title == title)
                    return &it;
            return nullptr;
        }
    };

    bool same(const funkgui::Rect& a, const funkgui::Rect& b)
    {
        return std::fabs(a.x - b.x) < 0.5f && std::fabs(a.y - b.y) < 0.5f && std::fabs(a.w - b.w) < 0.5f
               && std::fabs(a.h - b.h) < 0.5f;
    }

    // Contract A: the View is handed to the frame by a pilot's factory in the slot, is the shown workspace, and is told
    // the frame's stage (its box "stage" lies exactly on AppFrame::stageRect(), at the window's size and after a
    // resize); the frame draws it with nothing refused. slotsWithPilots: no ids, the slots unchanged; an id with no
    // pilot, refused by name. Fails under: ViewWorkspace::layout() not calling setStage (the box is the whole window),
    // resize() not resizing the View, slotsWithPilots not setting the slot's make (GARAGE the placeholder).
    VIEW_TEST(testViewHostStage, "viewhost.stage")
    {
        HostRig rig;
        CHECK(rig.ok());
        if (!rig.ok())
            return 0;
        CHECK(!rig.frame->placeholder(rig.frame->find("garage")));
        CHECK_MSG(same(rig.at("stage"), rig.frame->stageRect()), "the View's stage box is not the frame's stage");
        CHECK(same(rig.view->stage(), rig.frame->stageRect()));
        CHECK(rig.at("search").w > 0.0f && rig.frame->stageRect().contains({ rig.at("search").centreX(), rig.at("search").centreY() }));
        TEE_DRAW(*rig.host);
        CHECK(rig.host->resize(1600, 1000));
        rig.host->tick(2);
        CHECK_MSG(same(rig.at("stage"), rig.frame->stageRect()), "after a resize, the View's stage box is not the frame's stage");
        CHECK(rig.view->viewSize().w == 1600.0f && rig.view->viewSize().h == 1000.0f);
        TEE_DRAW(*rig.host);

        std::string why;
        const std::vector<tee::ui::WorkspaceSlot> plain = tee::ui::slotsWithPilots({}, why);
        CHECK(why.empty() && plain.size() == tee::ui::defaultSlots().size());
        CHECK(std::none_of(plain.begin(), plain.end(), [](const tee::ui::WorkspaceSlot& s) { return s.make != nullptr; }));
        tee::ui::slotsWithPilots({ "nonesuch" }, why, {});
        CHECK_MSG(why.find("no pilot for 'nonesuch'") != std::string::npos, why);
        CHECK(tee::ui::pilotFactory("garage", { { "garage", &makeStandIn } }) == &makeStandIn);
        CHECK(tee::ui::pilotFactory("engine", { { "garage", &makeStandIn } }) == nullptr);
        return 0;
    }

    // Gap 1 (proposal 3.3): a click on the View's field focuses it; letters typed reach the field and every key is
    // sent; AppFrame::keysToText() is true while the field holds the keys (so the driver's keys leave the letters alone:
    // app/WindowEvents.h), and false again once a press elsewhere on the stage takes the focus away.
    // Fails under: the View clause of keysToTextIn (ui/app/AppFrame.cpp, `return view->wantsTextInput();`) removed.
    VIEW_TEST(testViewHostKeys, "viewhost.keys")
    {
        HostRig rig;
        CHECK(rig.ok());
        if (!rig.ok())
            return 0;
        CHECK(!rig.frame->keysToText());
        rig.click("search");
        CHECK_MSG(rig.view->focusedId() == "search", std::string(rig.view->focusedId()));
        CHECK_MSG(rig.frame->keysToText(), "the View's field has the keys and keysToText() is false");
        TYPE_TEXT(*rig.host, "Big");
        rig.host->tick(1);
        CHECK_MSG(rig.view->search == "Big", rig.view->search);
        CHECK(rig.host->log.keysIgnored == 0);
        CHECK(rig.frame->keysToText());
        TEE_DRAW(*rig.host);
        // the grid filtered: one card left
        CHECK(rig.at("card:0").w > 0.0f && rig.at("card:1").w <= 0.0f);
        // a press on the stage away from the field: the field lets go of the keys
        const funkgui::Rect st = rig.frame->stageRect();
        rig.host->click(st.right() - 8.0f, st.bottom() - 8.0f);
        rig.host->tick(1);
        CHECK(rig.view->focusedId().empty());
        CHECK_MSG(!rig.frame->keysToText(), "nothing has the keys and keysToText() is still true");
        TEE_DRAW(*rig.host);
        return 0;
    }

    // Gap 3: with the View's field focused, Cmd+Z (a host whose command key is Meta) and Ctrl+Z (one whose is not)
    // undo the FIELD, and the build's last change stays; with nothing typing, Cmd+Z undoes the build as before.
    // Fails under: AppFrame::key's View clause before its undo (`keysToTextIn(this, 0, true) && Board::key(e)`) removed:
    // the frame undoes the build and the field keeps "ab".
    VIEW_TEST(testViewHostUndo, "viewhost.undo")
    {
        HostRig rig;
        CHECK(rig.ok());
        if (!rig.ok())
            return 0;
        const int fld = rig.demo.doc.find("exhaust.muffler");
        CHECK(fld >= 0);
        const double was = rig.demo.doc.get(fld);
        const auto change = [&](double v) {
            rig.demo.doc.beginGesture();
            rig.demo.doc.set(fld, v);
            rig.demo.doc.endGesture();
        };
        for (const bool meta : { true, false })
        {
            const char* undo = meta ? "cmd+z" : "ctrl+z";
            rig.host->setCommandKeyIsMeta(meta);
            change(was == 0.9 ? 0.8 : 0.9);
            const double changed = rig.demo.doc.get(fld);
            rig.click("search");
            CHECK(rig.frame->keysToText());
            TYPE_TEXT(*rig.host, "ab");
            rig.host->tick(1);
            CHECK_MSG(rig.view->search == "ab", rig.view->search);
            PRESS_KEYS(*rig.host, undo);
            rig.host->tick(1);
            CHECK_MSG(rig.view->search.empty(), std::string(undo) + ": the field reads '" + rig.view->search + "', not ''");
            CHECK_MSG(rig.demo.doc.get(fld) == changed, std::string(undo) + ": the build's change was undone");
            TEE_DRAW(*rig.host);
            // nothing typing: the same key undoes the build, as it always did
            const funkgui::Rect st = rig.frame->stageRect();
            rig.host->click(st.right() - 8.0f, st.bottom() - 8.0f);
            rig.host->tick(1);
            CHECK(!rig.frame->keysToText());
            PRESS_KEYS(*rig.host, undo);
            rig.host->tick(1);
            CHECK_MSG(rig.demo.doc.get(fld) == was, std::string(undo) + ": with nothing typing, the build was not undone");
        }
        // The field focused with NOTHING to undo: the key is still the field's (funkgui::ui::textInput takes Cmd/Ctrl Z
        // whatever its history holds), so it does nothing, and the build's change stays. Chosen so: undo goes where the
        // focus is, as in every desktop text field; a build change undone out of sight while a person types would be
        // the surprise. To undo the build: leave the field (a press elsewhere), or the top bar's Undo.
        rig.host->setCommandKeyIsMeta(true);
        change(0.7);
        rig.click("search");
        CHECK(rig.frame->keysToText());
        PRESS_KEYS(*rig.host, "cmd+z");
        rig.host->tick(1);
        CHECK_MSG(rig.demo.doc.get(fld) == 0.7, "the field had nothing to undo, and the build's change was undone");
        CHECK(rig.view->search.empty() && rig.frame->keysToText());
        // A kit text field (the inspector's search, a pane's, not a View's) is as it was: typing there, Cmd+Z undoes the
        // BUILD (the frame's undo; the field keeps what was typed). Fails under: the clause's `viewsOnly` dropped
        // (keysToTextIn(this) alone: the search would take the key and the build stay changed).
        rig.frame->show(rig.frame->find("engine"));
        rig.host->tick(2);
        change(0.6);
        CHECK(rig.frame->openInspectorSearch() == AppFrame::Opened::typing);
        rig.host->tick(2);
        TYPE_TEXT(*rig.host, "mu");
        rig.host->tick(1);
        CHECK(rig.frame->keysToText());
        PRESS_KEYS(*rig.host, "cmd+z");
        rig.host->tick(1);
        CHECK_MSG(rig.demo.doc.get(fld) == 0.7, "typing in the inspector's search, Cmd+Z no longer undoes the build");
        TEE_DRAW(*rig.host);
        return 0;
    }

    // Gap 2 (finding M-6): the frame lists the View's cards by their labels, every id the frame shows is below 2^28
    // (the pane's number in bits 28 to 31 stays the frame's), and a press through AppFrame::a11yAction on a card acts:
    // it chooses that card. (In FG6's spike, without the remapping, the same press reached no pane.)
    // Fails under: ViewWorkspace::accessibility() not remapping (`it.id = hostId(it.id)` removed): the press does nothing.
    VIEW_TEST(testViewHostA11y, "viewhost.a11y")
    {
        HostRig rig;
        CHECK(rig.ok());
        if (!rig.ok())
            return 0;
        std::vector<funkgui::A11yItem> items;
        for (const std::string& name : rig.view->names)
            CHECK_MSG(rig.item(name, items) != nullptr, "no item '" + name + "' through the frame");
        // the View's items as the frame lists them: the stage's pane (the first: 1 in bits 28 to 31) over a small id
        constexpr uint32_t kLow = (1u << tee::ui::Panes::kShift) - 1u;
        for (const std::string& name : rig.view->names)
            if (const funkgui::A11yItem* it = rig.item(name, items))
                CHECK_MSG((it->id >> tee::ui::Panes::kShift) == 1u && (it->id & kLow) != 0u
                              && (it->id & kLow) < tee::ui::Board::kIdBase,
                          name + ": id " + std::to_string(it->id));
        const funkgui::A11yItem* hot = rig.item("Hot Cam", items);
        CHECK(hot != nullptr);
        if (hot == nullptr)
            return 0;
        rig.frame->a11yAction(hot->id, funkgui::A11yAction::press, 0.0);
        rig.host->tick(1);
        CHECK_MSG(rig.view->chosen == 1, "a press through the frame on 'Hot Cam' chose " + std::to_string(rig.view->chosen));
        // the table survives a rebuild: the same card, the same id; a press on the search item focuses the field
        const uint32_t id = hot->id;
        rig.view->invalidate();
        rig.host->tick(1);
        const funkgui::A11yItem* again = rig.item("Hot Cam", items);
        CHECK(again != nullptr && again->id == id);
        const funkgui::A11yItem* search = rig.item("Search", items);
        CHECK(search != nullptr && search->role == funkgui::a11yrole::editableText);
        if (search != nullptr)
            rig.frame->a11yAction(search->id, funkgui::A11yAction::focus, 0.0);
        rig.host->tick(1);
        CHECK_MSG(rig.view->focusedId() == "search", std::string(rig.view->focusedId()));
        CHECK(unnamedControls(*rig.host).empty());
        TEE_DRAW(*rig.host);
        return 0;
    }

    // An idle View costs the frame nothing: after one frame at rest, 300 ticks in the frame want no frame (a host draws
    // only when needsDraw() says so) and no full rate; a click on a card wants one, and once drawn the frame is idle
    // again. Fails under: ViewWorkspace::drawKey() returning a key that moves every call (or draw() not counting the
    // View's frame): every tick wants a frame; drawKey() returning a constant: the click's change wants none.
    VIEW_TEST(testViewHostIdle, "viewhost.idle")
    {
        HostRig rig;
        CHECK(rig.ok());
        if (!rig.ok())
            return 0;
        rig.host->move(5000.0f, 5000.0f);
        rig.host->settle();
        TEE_DRAW(*rig.host);
        int drawn = 0;
        for (int k = 0; k < 300; ++k)
        {
            rig.host->tick(1);
            if (rig.frame->needsDraw())
            {
                ++drawn;
                TEE_DRAW(*rig.host);
            }
        }
        CHECK_MSG(drawn == 0, std::to_string(drawn) + " of 300 idle ticks drew a frame");
        CHECK(!rig.frame->wantsFullRate());
        // the View's own change (no frame input): a choice made by the program, then invalidate()
        rig.view->chosen = 3;
        rig.view->invalidate();
        rig.host->tick(1);
        CHECK_MSG(rig.frame->needsDraw(), "the View rebuilt and the frame wants no frame");
        TEE_DRAW(*rig.host);
        rig.host->tick(1);
        CHECK(!rig.frame->needsDraw());
        // a frame drawn between an invalidate() from outside the View and its rebuild (View.h: the stale tree's draw
        // keeps needsDraw() true): after the next tick rebuilds, the frame still wants the whole picture
        rig.view->chosen = 2;
        rig.view->invalidate();
        TEE_DRAW(*rig.host);
        rig.host->tick(1);
        CHECK_MSG(rig.frame->needsDraw(), "a frame drawn from a stale tree, rebuilt since, and the frame wants no frame");
        TEE_DRAW(*rig.host);
        rig.host->tick(1);
        CHECK(!rig.frame->needsDraw());
        // a View animating (requestFrame() at each update): every tick wants a frame, drawn or not before; still again,
        // the frame is idle
        rig.view->animating = true;
        int wanted = 0;
        for (int k = 0; k < 20; ++k)
        {
            rig.host->tick(1);
            if (rig.frame->needsDraw())
                ++wanted;
            TEE_DRAW(*rig.host);
        }
        CHECK_MSG(wanted == 20, "an animating View: " + std::to_string(wanted) + " of 20 ticks wanted a frame");
        CHECK(rig.frame->wantsFullRate());
        rig.view->animating = false;
        rig.host->tick(2);
        TEE_DRAW(*rig.host);
        rig.host->tick(1);
        CHECK(!rig.frame->needsDraw() && !rig.frame->wantsFullRate());
        return 0;
    }

    // The host's zoom at 125 %: the frame and the View keep their logical size, and a click on the field still focuses it
    // (headless only: a real window's zoom is not tried).
    VIEW_TEST(testViewHostZoom, "viewhost.zoom")
    {
        HostRig rig;
        CHECK(rig.ok());
        if (!rig.ok())
            return 0;
        rig.host->setZoom({ 100, 125, 150 }, 125);
        rig.host->tick(2);
        CHECK(rig.host->zoomPercent() == 125);
        CHECK(rig.frame->width() == 1280 && rig.frame->height() == 800);
        CHECK(rig.view->viewSize().w == 1280.0f && rig.view->viewSize().h == 800.0f);
        CHECK(same(rig.at("stage"), rig.frame->stageRect()));
        rig.click("search");
        CHECK_MSG(rig.view->focusedId() == "search", std::string(rig.view->focusedId()));
        TEE_DRAW(*rig.host);
        return 0;
    }

    // The pilot's switch is off by default: the frame's own slots name no factory, and a frame over them shows the
    // present GARAGE (no ViewWorkspace); with "garage" asked for and a pilot registered, that slot's factory is it.
    VIEW_TEST(testViewHostSwitch, "viewhost.switch")
    {
        for (const tee::ui::WorkspaceSlot& s : tee::ui::defaultSlots())
            CHECK_MSG(s.make == nullptr, s.id);
        std::string why;
        const std::vector<tee::ui::PilotEntry> pilots = { { "garage", &makeStandIn } };
        const std::vector<tee::ui::WorkspaceSlot> on = tee::ui::slotsWithPilots({ "garage" }, why, pilots);
        CHECK(why.empty());
        for (const tee::ui::WorkspaceSlot& s : on)
            CHECK_MSG((s.make == &makeStandIn) == (s.id == "garage"), s.id);
        tee::ui::DemoRig demo{ 4.6, false };
        AppFrame off(demo.doc, demo.units, demo.engine, tee::ui::FrameServices{}, &demo.engine, &demo.engine,
                     tee::ui::defaultSlots(), 1280, 800);
        const int g = off.find("garage");
        CHECK(g >= 0 && dynamic_cast<tee::ui::ViewWorkspace*>(&off.workspace(g)) == nullptr);
        return 0;
    }

    bool sameCol(funkgui::Col a, funkgui::Col b) { return a.r == b.r && a.g == b.g && a.b == b.b && a.a == b.a; }

    // The shared sheet (UI-P1c's contract B) is the hosted View's: ViewWorkspace installs it for its host's theme when
    // attached and keeps it to that theme at every tick, so the View's token `panel` and the box painted with it are
    // look::Palette's colour in each theme; moved to the other theme behind its back (another window's follow()), the
    // next tick brings it back. Fails under: ViewWorkspace::tick() without its sheet::follow (the other theme's colour
    // after the tick), attached() without it (the View's first build, at attach, had no token).
    VIEW_TEST(testViewHostSheet, "viewhost.sheet")
    {
        namespace sheet = tee::ui::sheet;
        sheet::uninstall();
        sheet::setOptions({});
        CHECK(funkgui::Theme::kCount >= 2);
        for (int i = 0; i < funkgui::Theme::kCount; ++i)
        {
            const funkgui::Theme& th = funkgui::Theme::byIndex(i);
            const funkgui::Col want = tee::ui::look::Palette::of(th).panel;
            const std::string theme = " (theme " + std::to_string(i) + ")";
            {
                HostRig rig(1280, 800, 2.0f, i);
                CHECK(rig.ok());
                if (!rig.ok())
                    continue;
                CHECK_MSG(sheet::installed() && sheet::themeIndex() == i, "the sheet is not the host's" + theme);
                CHECK_MSG(rig.view->firstHadPanel && sameCol(rig.view->firstPanel, want),
                          "the View's first build (at attach) had no sheet, or another theme's" + theme);
                const funkgui::ui::Style* st = rig.view->computedStyle("panel");
                CHECK_MSG(rig.view->tokens().has(sheet::tok::panel) && sameCol(rig.view->tokens().color(sheet::tok::panel), want),
                          "the View's token panel is not look::Palette's" + theme);
                CHECK_MSG(st != nullptr && sameCol(st->visual.background, want), "the box painted with it" + theme);
                TEE_DRAW(*rig.host);
                // the other theme followed elsewhere (a second window): the next tick here takes this one back
                sheet::follow((i + 1) % funkgui::Theme::kCount);
                rig.host->tick(1);
                CHECK_MSG(sheet::themeIndex() == i, "the sheet stayed on the other theme after a tick" + theme);
                CHECK_MSG(sameCol(rig.view->tokens().color(sheet::tok::panel), want), "after a tick, not this theme's" + theme);
                rig.host->settle();
                st = rig.view->computedStyle("panel");
                CHECK_MSG(st != nullptr && sameCol(st->visual.background, want), "the box after the switch back" + theme);
                TEE_DRAW(*rig.host);
            }
            sheet::uninstall();   // the next theme's rig installs it afresh (attached())
        }
        return 0;
    }
}

