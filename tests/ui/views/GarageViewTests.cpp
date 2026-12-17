// tests/ui/views/GarageViewTests.cpp: the GARAGE pilot (ui/views/garage/GarageView.h, card UI-P1): each case of
// GarageTests.cpp (garage.*) and of frame.garage again on the View, the cards found by view.bounds("card:<id>") where
// those find them by cardRect(k); and what only the View does: typed text kept whole (UTF-8) in its three fields, every
// control named, Tab's order, hover help, nothing drawn at rest, a repaint without a rebuild. No fingerprint golden:
// the View's look is the owner's to judge from the contact sheet (pictures under out/ui/ only). Every frame through
// TEE_DRAW, every key through HostKeys.h. Pictures by FunkGui's software rasteriser.
#include "ViewKit.h"

#include "app/Sheet.h"
#include "app/ViewWorkspace.h"
#include "views/garage/DemoLibrary.h"
#include "views/garage/Describe.h"
#include "views/garage/GarageView.h"
#include "views/garage/GarageWorkspace.h"
#include "views/scope/ScopePlot.h"

#include <funkgui/ui/TextArea.h>
#include <funkgui/widgets/Scroll.h>

#include <algorithm>
#include <cmath>
#include <future>
#include <memory>
#include <string>
#include <vector>

namespace tee::test::u5
{
    funkgui::Rect frameStage(int w, int h);   // ScopeTests.cpp
    std::string textFaults(const funkgui::PrimList& prims, const funkgui::Rect& stage, const std::vector<funkgui::Rect>& panels);
}

namespace
{
    using namespace tee::test::views;
    using tee::ui::GarageView;
    namespace garage = tee::ui::garage;
    namespace ids = tee::ui::garage_ids;

    // The View alone on its own host over the demo (the garage's hook only), the whole window its stage unless given.
    struct ViewRig
    {
        tee::ui::DemoRig demo;
        std::unique_ptr<GarageView> view;
        std::unique_ptr<funkgui::HeadlessHost> host;

        explicit ViewRig(int w = 1100, int h = 700, float dpi = 2.0f, funkgui::Rect stage = {}, int theme = 0)
            : demo(4.6, tee::ui::DemoHooks::of({ "garage" }))
        {
            tee::ui::sheet::follow(theme);   // the shared sheet, as the frame installs it
            view = std::make_unique<GarageView>(demo.ctx);
            host = std::make_unique<funkgui::HeadlessHost>(*view, theme, dpi);
            host->resize(w, h);
            if (!stage.isEmpty())
                view->setStage(stage);
            settle();
        }
        void settle() { host->tick(90); }
        funkgui::Rect at(const std::string& id) const { return view->bounds(id); }
        // A click on the element `id`'s centre; false when it is not laid out.
        bool click(const std::string& id)
        {
            const funkgui::Rect r = at(id);
            if (r.isEmpty())
                return false;
            host->click(r.centreX(), r.centreY());
            settle();
            return true;
        }
        // Presses the control whose accessible title is `title`; false when none is shown (GarageTests.cpp's press).
        bool press(const std::string& title)
        {
            for (const funkgui::A11yItem& it : host->accessibility())
                if (it.title == title && it.visible && !it.bounds.isEmpty())
                {
                    host->click(it.bounds.centreX(), it.bounds.centreY());
                    settle();
                    return true;
                }
            return false;
        }
        double field(const char* path) { return demo.doc.get(demo.doc.find(path)); }
        const garage::BuildSummary* named(const std::string& name) const
        {
            for (const auto& b : view->library().builds())
                if (b.name == name)
                    return &b;
            return nullptr;
        }
        int indexOf(const std::string& name) const
        {
            const auto& all = view->library().builds();
            for (int k = 0; k < static_cast<int>(view->shown().size()); ++k)
                if (all[static_cast<std::size_t>(view->shown()[static_cast<std::size_t>(k)])].name == name)
                    return k;
            return -1;
        }
        std::string cardOf(const std::string& name) const { return ids::card(named(name)->id); }
        const funkgui::PrimList& frame() { return TEE_DRAW(*host); }
    };

    // ---- the twins of GarageTests.cpp --------------------------------------------------------------------------------

    // garage.stage: the cards over the demo library, the current one chosen, a card pressed is chosen; every card listed.
    VIEW_TEST(testGarageViewStage, "garage.view.stage")
    {
        ViewRig rig;
        GarageView& g = *rig.view;
        CHECK(g.demo());
        CHECK(g.shown().size() == 10);
        const garage::BuildSummary* cur = rig.named("Street V8");
        CHECK(cur != nullptr && cur->current && g.chosen() == cur->id);
        CHECK(!g.library().unsaved());
        CHECK(garage::sentence(*rig.named("Hot Six"), rig.demo.doc) == "3.0 L straight six, twin turbo, E85");
        CHECK(rig.indexOf("Big Block") == 0);
        CHECK(g.cardId(0) == rig.cardOf("Big Block"));
        // A card pressed is chosen.
        CHECK(rig.click(rig.cardOf("Big Block")));
        CHECK(g.chosen() == rig.named("Big Block")->id);
        CHECK(rig.frame().rejected == 0);
        picture("garage.view.stage", *rig.host);
        ViewRig one(1100, 700, 1.0f);
        one.frame();
        picture("garage.view.stage.dpi1", *one.host);
        // Every card is listed for a screen reader, the chosen one checked.
        int cards = 0, checked = 0;
        for (const funkgui::A11yItem& it : rig.host->accessibility())
            if (it.role == funkgui::A11yRole::listItem)
            {
                ++cards;
                checked += it.checked ? 1 : 0;
                CHECK(it.checkable);
            }
        CHECK(cards == 10 && checked == 1);
        return 0;
    }

    // garage.large: the large window and the paper theme; the cards N a row from the width.
    VIEW_TEST(testGarageViewLarge, "garage.view.large")
    {
        ViewRig big(1600, 1000);
        CHECK(big.view->columns() == 5);
        CHECK(big.frame().rejected == 0);
        picture("garage.view.large", *big.host);
        ViewRig one(1600, 1000, 1.0f);
        one.frame();
        picture("garage.view.large.dpi1", *one.host);
        ViewRig paper(1100, 700, 2.0f, {}, 1);
        CHECK(paper.frame().rejected == 0);
        picture("garage.view.paper", *paper.host);
        // A row holds `columns` cards side by side, all inside the list.
        ViewRig rig;
        const funkgui::Rect list = rig.at(ids::kCards);
        CHECK(rig.view->columns() == 3);
        const funkgui::Rect a = rig.at(rig.view->cardId(0)), b = rig.at(rig.view->cardId(1)), c = rig.at(rig.view->cardId(3));
        CHECK(a.y == b.y && b.x > a.right() && c.y > a.bottom() && c.x == a.x);
        CHECK(a.x >= list.x && rig.at(rig.view->cardId(2)).right() <= list.right() + 0.5f);
        return 0;
    }

    // garage.search: search as it is typed; sorting; the part filter.
    VIEW_TEST(testGarageViewSearch, "garage.view.search")
    {
        ViewRig rig;
        GarageView& g = *rig.view;
        CHECK(rig.click(ids::kSearch));
        CHECK(g.focusedId() == ids::kSearch || g.focusedId() == std::string(ids::kSearch) + "/field");
        TYPE_TEXT(*rig.host, "six");
        rig.settle();
        CHECK(g.search() == "six");
        CHECK(rig.indexOf("Hot Six") >= 0 && rig.indexOf("Tow Diesel") >= 0);   // "straight six" in its sentence
        CHECK(rig.indexOf("Street V8") < 0);
        CHECK(rig.at(rig.cardOf("Street V8")).isEmpty());                       // its card is gone from the tree
        PRESS_KEYS(*rig.host, "escape");
        rig.host->tick(1);
        CHECK(g.focusedId().empty());   // Escape leaves the field, as the kit's TextField's editing ends
        g.setSearch("");
        rig.settle();
        CHECK(g.shown().size() == 10);
        g.setSort(GarageView::Sort::power);
        rig.settle();
        double last = 1e30;
        bool tail = false;
        for (int i : g.shown())
        {
            const double pw = g.library().builds()[static_cast<std::size_t>(i)].curve.peakPower().value;
            if (!std::isfinite(pw))
                tail = true;
            else
            {
                CHECK(!tail && pw <= last);
                last = pw;
            }
        }
        CHECK(rig.click(ids::sort(GarageView::Sort::displacement)));
        CHECK(g.library().builds()[static_cast<std::size_t>(g.shown()[0])].name == "Big Block");
        CHECK(rig.press("ENGINES"));
        CHECK(g.shown().size() == 1 && rig.indexOf("Supercharged V6") == 0);
        CHECK(rig.press("TUNES"));
        CHECK(g.shown().size() == 1 && rig.indexOf("Track Tune") == 0);
        CHECK(rig.press("ALL"));
        CHECK(g.shown().size() == 10);
        // What a search looks in follows the builds: notes written now are found.
        g.library().setNotes("zebra stripes on the bonnet");
        rig.settle();
        g.setSearch("zebra");
        rig.settle();
        CHECK(g.shown().size() == 1 && rig.indexOf("Street V8") == 0);
        g.setSearch("");
        rig.settle();
        return 0;
    }

    // garage.parts: the three parts load apart; the whole build replaces all, one step of undo.
    VIEW_TEST(testGarageViewParts, "garage.view.parts")
    {
        ViewRig rig;
        GarageView& g = *rig.view;
        const double mass = rig.field("car.mass");
        CHECK(rig.click(rig.cardOf("Hot Six")));
        CHECK(rig.press("ITS ENGINE"));
        CHECK(rig.field("engine.layout") == 1.0 && rig.field("fuel.kind") == 1.0);
        CHECK(rig.field("car.mass") == mass);
        CHECK(rig.named("Street V8")->current && g.library().unsaved());
        CHECK(g.message().find("engine") != std::string::npos);
        g.choose(rig.named("Track Tune")->id);
        rig.settle();
        CHECK(rig.press("TRY THIS TUNE"));
        CHECK(rig.field("ecu.pops") == 1.0 && rig.field("engine.layout") == 1.0);
        g.choose(rig.named("Hot Six")->id);
        rig.settle();
        CHECK(rig.press("LOAD THIS BUILD"));
        CHECK(rig.named("Hot Six")->current && !rig.named("Street V8")->current && !g.library().unsaved());
        CHECK(rig.field("car.mass") == 1480.0);
        rig.demo.doc.undo();
        CHECK(rig.field("car.mass") == mass);
        return 0;
    }

    // garage.compare: the curves overlaid (the ScopePlot in a canvas), the differences by section; back.
    VIEW_TEST(testGarageViewCompare, "garage.view.compare")
    {
        ViewRig rig;
        GarageView& g = *rig.view;
        g.choose(rig.named("Hot Six")->id);
        rig.settle();
        CHECK(rig.press("COMPARE"));
        CHECK(g.comparing());
        bool layout = false, mass = false;
        for (const garage::Difference& d : g.differences())
        {
            if (d.path == "engine.layout")
                layout = d.a == "V8" && d.b == "I6";
            if (d.path == "car.mass")
                mass = d.a != d.b && d.a.find("kg") != std::string::npos;
        }
        CHECK(layout && mass);
        CHECK(!rig.at(ids::kCurves).isEmpty() && !rig.at(ids::kDiffs).isEmpty());
        CHECK(rig.at(ids::kCards).isEmpty() && rig.at(ids::kDetail).isEmpty());
        const funkgui::PrimList& f = rig.frame();
        CHECK(f.rejected == 0 && !f.prims.empty());
        picture("garage.view.compare", *rig.host);
        // The plot's own gestures: its cursor under the pointer; the wheel zooms it (the view moves, the list not).
        const funkgui::Rect plot = rig.at(ids::kCurves);
        rig.host->moveTo(plot.centreX(), plot.centreY());
        rig.host->tick(2);
        CHECK(g.curves().cursorOn());
        const std::uint64_t key = g.curves().drawKey();
        rig.host->wheel(plot.centreX(), plot.centreY(), 1.0f);
        rig.host->tick(1);
        CHECK(g.curves().drawKey() != key);
        rig.host->moveTo(plot.x - 4.0f, plot.y - 4.0f);
        rig.host->tick(2);
        CHECK(!g.curves().cursorOn());
        CHECK(rig.press("BACK TO BUILDS"));
        CHECK(!g.comparing() && !rig.at(ids::kCards).isEmpty());
        return 0;
    }

    // garage.framestage: at the frame's own stages, the cards inside the stage, no text faults; the comparison too.
    VIEW_TEST(testGarageViewFrameStage, "garage.view.framestage")
    {
        for (const auto& win : { std::pair<int, int>{ 1100, 700 }, std::pair<int, int>{ 1600, 1000 } })
        {
            const funkgui::Rect st = tee::test::u5::frameStage(win.first, win.second);
            const int w = static_cast<int>(st.w), h = static_cast<int>(st.h);
            const std::string tag = win.first == 1100 ? "small" : "large";
            for (const float dpi : { 2.0f, 1.0f })
            {
                ViewRig rig(w, h, dpi);
                GarageView& g = *rig.view;
                for (int k = 0; k < static_cast<int>(g.shown().size()); ++k)
                {
                    const funkgui::Rect r = rig.at(g.cardId(k));
                    if (!r.isEmpty())
                        CHECK_MSG(r.x >= 0.0f && r.right() <= st.w, tag + " card " + std::to_string(k));
                }
                std::string why = tee::test::u5::textFaults(rig.frame(), { 0.0f, 0.0f, st.w, st.h }, {});
                CHECK_MSG(why.empty(), tag + " cards: " + why);
                picture("garage.view.frame." + tag + (dpi == 1.0f ? ".dpi1" : ""), *rig.host);
                g.compareWith(rig.named("Hot Six")->id);
                rig.settle();
                why = tee::test::u5::textFaults(rig.frame(), { 0.0f, 0.0f, st.w, st.h }, {});
                CHECK_MSG(why.empty(), tag + " compare: " + why);
                picture("garage.view.frame." + tag + ".compare" + (dpi == 1.0f ? ".dpi1" : ""), *rig.host);
            }
        }
        // The narrow stage: the bar wraps to more lines, nothing of it leaves the stage.
        ViewRig narrow(696, 574);
        const funkgui::Rect bar = narrow.at(ids::kBar);
        CHECK_MSG(bar.h > 44.0f, std::to_string(bar.h));
        CHECK(narrow.at(ids::filter(GarageView::Filter::tune)).right() <= bar.right());
        return 0;
    }

    // garage.files: delete asks first; a shipped build has no delete; duplicate; save as a typed name.
    VIEW_TEST(testGarageViewFiles, "garage.view.files")
    {
        ViewRig rig;
        GarageView& g = *rig.view;
        g.choose(rig.named("Big Block")->id);
        rig.settle();
        CHECK(!rig.press("DELETE"));
        g.choose(rig.named("My V10")->id);
        rig.settle();
        CHECK(rig.press("DELETE"));
        CHECK(rig.named("My V10") != nullptr);
        CHECK(rig.press("KEEP IT"));
        CHECK(rig.press("DELETE") && rig.press("CONFIRM DELETE"));
        CHECK(rig.named("My V10") == nullptr && g.shown().size() == 9);
        g.choose(rig.named("Big Block")->id);
        rig.settle();
        CHECK(rig.press("DUPLICATE"));
        CHECK(rig.named("Big Block copy") != nullptr && rig.named("Big Block copy")->user);
        CHECK(g.chosen() == rig.named("Big Block copy")->id);
        g.choose(rig.named("Street V8")->id);
        rig.settle();
        const int f = rig.demo.doc.find("engine.compression");
        rig.demo.doc.beginGesture();
        rig.demo.doc.set(f, 11.0);
        rig.demo.doc.endGesture();
        rig.settle();
        CHECK(g.library().unsaved());
        CHECK(rig.click(ids::kSaveAs));
        TYPE_TEXT(*rig.host, "Mine\n");
        rig.settle();
        CHECK(rig.named("Mine") != nullptr && rig.named("Mine")->current && !g.library().unsaved());
        CHECK(g.focusedId().empty());   // saved: the field closes (Enter), as the kit's TextField does
        CHECK(!rig.named("Street V8")->current);
        CHECK(g.chosen() == rig.named("Mine")->id && g.message().empty());   // as today: the new build chosen, afresh
        // Save over one's own, revert.
        rig.demo.doc.beginGesture();
        rig.demo.doc.set(f, 12.0);
        rig.demo.doc.endGesture();
        rig.settle();
        CHECK(g.library().unsaved() && rig.press("REVERT"));
        CHECK(!g.library().unsaved() && rig.field("engine.compression") == 11.0);
        rig.demo.doc.beginGesture();
        rig.demo.doc.set(f, 12.5);
        rig.demo.doc.endGesture();
        rig.settle();
        CHECK(rig.press("SAVE"));
        CHECK(!g.library().unsaved() && g.message() == "Saved Mine");
        return 0;
    }

    // garage.rest: at rest nothing is built or drawn; the wheel scrolls the cards and rests again; a library given
    // later takes over.
    VIEW_TEST(testGarageViewRest, "garage.view.rest")
    {
        ViewRig rig;
        GarageView& g = *rig.view;
        rig.frame();
        const std::uint64_t builds = g.stats().builds;
        for (int i = 0; i < 30; ++i)
        {
            rig.host->tick(1);
            CHECK(!g.needsDraw() && !g.wantsFullRate());
        }
        CHECK(g.stats().builds == builds);
        const funkgui::Rect r = rig.at(g.cardId(0));
        rig.host->wheel(r.centreX(), r.centreY(), -3.0f);
        rig.settle();
        rig.frame();
        CHECK(rig.at(g.cardId(0)).y < r.y);
        rig.host->tick(1);
        CHECK(!g.needsDraw());
        garage::DemoLibrary given(rig.demo.doc);
        rig.demo.ctx.library = &given;
        rig.host->tick(2);
        CHECK(&g.library() == &given && !g.demo());
        rig.demo.ctx.library = nullptr;
        return 0;
    }

    // garage.trackpad: a trackpad a px a point; a notch 48 px.
    VIEW_TEST(testGarageViewTrackpad, "garage.view.trackpad")
    {
        ViewRig rig;
        GarageView& g = *rig.view;
        const std::string first = g.cardId(0);
        const funkgui::Rect r = rig.at(first);
        constexpr float kFivePoints = -5.0f * 0.5f / 256.0f;
        for (int i = 0; i < 6; ++i)
            rig.host->wheel(r.centreX(), r.centreY(), kFivePoints, true);
        rig.settle();
        CHECK_MSG(std::fabs(rig.at(first).y - (r.y - 30.0f)) < 0.5f, std::to_string(r.y - rig.at(first).y) + " px");
        rig.host->wheel(r.centreX(), r.centreY(), 2.0f * funkgui::scroll::kWheelNotch);
        rig.settle();
        CHECK(rig.at(first).y == r.y);
        rig.host->wheel(r.centreX(), r.centreY(), -funkgui::scroll::kWheelNotch);
        rig.settle();
        CHECK_MSG(std::fabs(rig.at(first).y - (r.y - 48.0f)) < 0.5f, std::to_string(r.y - rig.at(first).y) + " px");
        return 0;
    }

    // garage.pictures: pictures, no checks (".pictures": nightly).
    VIEW_TEST(testGarageViewPictures, "garage.view.pictures")
    {
        {
            ViewRig rig;
            rig.click(ids::kSearch);
            TYPE_TEXT(*rig.host, "six");
            rig.settle();
            rig.frame();
            picture("garage.view.search", *rig.host);
        }
        {
            ViewRig rig;
            rig.view->choose(rig.named("My V10")->id);
            rig.settle();
            rig.press("DELETE");
            rig.frame();
            picture("garage.view.confirm", *rig.host);
        }
        return 0;
    }

    // ---- what only the View does --------------------------------------------------------------------------------------

    // FG1's "é°→" (the kit's TextField drops it: M-9) typed into the search, Save as and the notes: kept whole.
    VIEW_TEST(testGarageViewUnicode, "garage.view.unicode")
    {
        ViewRig rig;
        GarageView& g = *rig.view;
        CHECK(rig.click(ids::kSearch));
        TYPE_TEXT(*rig.host, "1é°→2");
        rig.settle();
        CHECK_MSG(g.search() == "1é°→2", g.search());
        CHECK(g.shown().empty());
        PRESS_KEYS(*rig.host, "cmd+a, backspace");
        rig.settle();
        CHECK(g.search().empty() && g.shown().size() == 10);
        CHECK(rig.click(ids::kSaveAs));
        TYPE_TEXT(*rig.host, "Été°→");
        rig.settle();
        CHECK_MSG(g.saveAsText() == "Été°→", g.saveAsText());
        TYPE_TEXT(*rig.host, "\n");
        rig.settle();
        CHECK(rig.named("Été°→") != nullptr && rig.named("Été°→")->current);
        CHECK(rig.click(ids::kNotes));
        // (a Meta host: textArea's shortcuts take Cmd there and only Ctrl elsewhere, while textInput's take Cmd
        // anywhere: reported to the lead, ComponentText.cpp:434 against TextArea.cpp:1269 at 4195214)
        rig.host->setCommandKeyIsMeta(true);
        PRESS_KEYS(*rig.host, "cmd+a");
        TYPE_TEXT(*rig.host, "é°→");
        rig.settle();
        CHECK_MSG(g.library().notes() == "é°→", g.library().notes());
        CHECK(rig.frame().rejected == 0);
        return 0;
    }

    // Every control named; the cards, the fields and the buttons in Tab's order; hover help on each.
    VIEW_TEST(testGarageViewNames, "garage.view.names")
    {
        ViewRig rig;
        CHECK_MSG(unnamedControls(*rig.host).empty(), unnamedControls(*rig.host));
        rig.view->choose(rig.named("Hot Six")->id);
        rig.settle();
        CHECK_MSG(unnamedControls(*rig.host).empty(), unnamedControls(*rig.host));
        rig.view->compareWith(rig.named("Hot Six")->id);
        rig.settle();
        CHECK_MSG(unnamedControls(*rig.host).empty(), unnamedControls(*rig.host));
        rig.view->compareWith({});
        rig.settle();
        // Tab from the search: the sort buttons, the filters, the cards, then the column's.
        CHECK(rig.click(ids::kSearch));
        std::vector<std::string> order;
        for (int i = 0; i < 24; ++i)
        {
            PRESS_KEYS(*rig.host, "tab");
            rig.host->tick(1);
            order.emplace_back(rig.view->focusedId());
        }
        const auto pos = [&](const std::string& id) {
            for (std::size_t i = 0; i < order.size(); ++i)
                if (order[i] == id)
                    return static_cast<int>(i);
            return -1;
        };
        const int sortName = pos(ids::sort(GarageView::Sort::name)), filterAll = pos(ids::filter(GarageView::Filter::all));
        const int card0 = pos(rig.view->cardId(0)), compare = pos(ids::kCompare);
        CHECK_MSG(sortName == 0 && filterAll > sortName && card0 > filterAll && compare > card0,
                  std::to_string(sortName) + " " + std::to_string(filterAll) + " " + std::to_string(card0) + " "
                      + std::to_string(compare));
        // Enter on a focused card chooses it.
        rig.view->focus(rig.view->cardId(1));
        rig.host->tick(1);
        PRESS_KEYS(*rig.host, "return");
        rig.settle();
        CHECK(ids::card(rig.view->chosen()) == rig.view->cardId(1));
        // Hover help: the pointer rests on POWER, its words are shown.
        const funkgui::Rect power = rig.at(ids::sort(GarageView::Sort::power));
        rig.host->moveTo(power.centreX(), power.centreY());
        rig.host->tick(60);
        bool shown = false;
        for (const funkgui::A11yItem& it : rig.host->accessibility())
            shown = shown || it.title == garage::kSortHelp[1];
        CHECK(shown);
        return 0;
    }

    // LOAD BUILD over unsaved changes asks the frame's question; KEEP keeps them, LOAD loads.
    VIEW_TEST(testGarageViewAsk, "garage.view.ask")
    {
        ViewRig rig;
        GarageView& g = *rig.view;
        std::promise<bool> answer;
        std::string asked;
        rig.demo.ctx.ask = [&](std::string q, std::string, std::string) {
            asked = q;
            answer = std::promise<bool>();
            return answer.get_future();
        };
        const int f = rig.demo.doc.find("engine.compression");
        rig.demo.doc.beginGesture();
        rig.demo.doc.set(f, 11.5);
        rig.demo.doc.endGesture();
        rig.settle();
        g.choose(rig.named("Hot Six")->id);
        rig.settle();
        CHECK(rig.press("LOAD THIS BUILD"));
        CHECK(g.loadAsking() && asked.find("Hot Six") != std::string::npos);
        CHECK(rig.named("Street V8")->current);
        answer.set_value(false);
        rig.host->tick(1);
        CHECK(!g.loadAsking() && rig.named("Street V8")->current && g.library().unsaved());
        CHECK(g.message() == "Kept this build: nothing was loaded.");
        CHECK(rig.press("LOAD THIS BUILD"));
        answer.set_value(true);
        rig.host->tick(1);
        CHECK(!g.loadAsking() && rig.named("Hot Six")->current && !g.library().unsaved());
        // Nothing unsaved: no question.
        asked.clear();
        g.choose(rig.named("Big Block")->id);
        rig.settle();
        CHECK(rig.press("LOAD THIS BUILD"));
        CHECK(asked.empty() && rig.named("Big Block")->current);
        rig.demo.ctx.ask = {};
        return 0;
    }

    // At rest for 300 ticks: nothing built, nothing to draw. The comparison's plot repaints when only it moved
    // (requestFrame), without a rebuild; the model moved rebuilds.
    VIEW_TEST(testGarageViewIdle, "garage.view.idle")
    {
        ViewRig rig;
        GarageView& g = *rig.view;
        rig.frame();
        const std::uint64_t builds = g.stats().builds;
        int wanted = 0;
        for (int i = 0; i < 300; ++i)
        {
            rig.host->tick(1);
            wanted += g.needsDraw() ? 1 : 0;
        }
        CHECK_MSG(wanted == 0 && g.stats().builds == builds, std::to_string(wanted));
        g.compareWith(rig.named("Hot Six")->id);
        rig.settle();
        rig.frame();
        const std::uint64_t compared = g.stats().builds;
        rig.host->tick(1);
        CHECK(!g.needsDraw());
        // A new view of the plot (what the plot alone reads, as a zoom would make): a repaint, no build.
        CHECK(!rig.at(ids::kCurves).isEmpty());
        g.curves().zoomX(0.5, 3000.0);
        rig.host->tick(1);
        CHECK(g.needsDraw() && g.stats().builds == compared);
        rig.frame();
        rig.host->tick(1);
        CHECK(!g.needsDraw());
        // The model moved: the units (the cards' numbers and the plot's axis read them): a build.
        const std::uint64_t before = g.stats().builds;
        rig.demo.units.choose(tee::ui::Quantity::power, "hp");
        rig.host->tick(1);
        CHECK(g.stats().builds > before);
        CHECK(g.curves().yAxis().label.find("hp") != std::string::npos);
        return 0;
    }

    // ---- in the frame (contract A: the pilot of "garage" in the real AppFrame) ----------------------------------------

    // The frame over the demo with GARAGE's slot made by the pilot (contract C through the registered pilots, as
    // `--pilot garage` does), with frame.garage's services: three builds by name, load, save, the build's name.
    struct FramePilotRig
    {
        tee::ui::DemoRig demo{ 4.6, false };
        std::string name = "Demo V8";
        std::vector<std::string> saved = { "Hot cam", "Demo V8", "Twin turbo" };
        std::string loaded;
        std::unique_ptr<tee::ui::AppFrame> frame;
        std::unique_ptr<funkgui::HeadlessHost> host;
        GarageView* view = nullptr;

        explicit FramePilotRig(int w = 1280, int h = 800, float dpi = 2.0f)
        {
            demo.engine.hold(true);
            demo.engine.set("engine.state", 0.0);   // at rest: nothing live moves the frame
            tee::ui::FrameServices s;
            s.app = demo.app;
            s.buildName = [this] { return name; };
            s.rename = [this](const std::string& n) { name = n; return true; };
            s.undo = [this] { demo.doc.undo(); };
            s.redo = [this] { demo.doc.redo(); };
            s.builds = [this] { return saved; };
            s.load = [this](const std::string& n, std::string&) { loaded = n; name = n; return true; };
            s.save = [this](const std::string& n, std::string& error) {
                if (n.empty())
                    return error = "no name", false;
                if (std::find(saved.begin(), saved.end(), n) == saved.end())
                    saved.push_back(n);
                name = n;
                return true;
            };
            s.unsaved = [this] { return demo.doc.canUndo(); };
            std::string why;
            std::vector<tee::ui::WorkspaceSlot> slots = tee::ui::slotsWithPilots({ "garage" }, why);
            CHECK_MSG(why.empty(), why);
            frame = std::make_unique<tee::ui::AppFrame>(demo.doc, demo.units, demo.engine, std::move(s), &demo.engine,
                                                        &demo.engine, std::move(slots), w, h);
            const int g = frame->find("garage");
            if (g >= 0)
                view = tee::ui::garageViewOf(frame->workspace(g));
            host = std::make_unique<funkgui::HeadlessHost>(*frame, 0, dpi);
            frame->show(g);
            host->tick(10);
            host->settle();
        }
        bool ok() const { return view != nullptr && frame->shown() == frame->find("garage"); }
        funkgui::Rect at(const std::string& id) const { return view->bounds(id); }
        bool click(const std::string& id)
        {
            const funkgui::Rect r = at(id);
            if (r.isEmpty())
                return false;
            host->click(r.centreX(), r.centreY());
            host->tick(5);
            return true;
        }
        bool press(const std::string& title)
        {
            for (const funkgui::A11yItem& it : host->accessibility())
                if (it.title == title && it.visible && !it.bounds.isEmpty())
                {
                    host->click(it.bounds.centreX(), it.bounds.centreY());
                    host->tick(5);
                    return true;
                }
            return false;
        }
        std::string cardOf(const std::string& buildName) const
        {
            for (const auto& b : view->library().builds())
                if (b.name == buildName)
                    return ids::card(b.id);
            return {};
        }
    };

    // frame.garage's twin: the pilot is the frame's GARAGE; the column says GARAGE has no Spec section; a build loaded
    // by its card and LOAD THIS BUILD through the frame's services; the build saved as a typed name (the services' save);
    // the View on the frame's stage, nothing refused.
    VIEW_TEST(testGarageViewFrame, "garage.view.frame")
    {
        FramePilotRig rig;
        CHECK(rig.ok());
        if (!rig.ok())
            return 0;
        tee::ui::AppFrame& f = *rig.frame;
        CHECK(!f.unitsShown() && f.inspectorPageCount() == 0 && !f.nothingLine().empty());
        CHECK(!rig.view->demo() && rig.view->library().builds().size() == 3);   // the frame's services' builds
        // The View's stage is the frame's.
        const funkgui::Rect st = f.stageRect(), box = rig.at(ids::kStage);
        CHECK_MSG(std::fabs(box.x - st.x) < 0.5f && std::fabs(box.right() - st.right()) < 0.5f, "the stage moved");
        CHECK(rig.click(rig.cardOf("Twin turbo")));
        CHECK(rig.press("LOAD THIS BUILD"));
        CHECK(rig.loaded == "Twin turbo" && !f.askOpen());
        // The current build (now Twin turbo) chosen; Save as typed, Enter saves it through the services.
        for (const auto& b : rig.view->library().builds())
            if (b.current)
                rig.view->choose(b.id);
        rig.host->tick(5);
        CHECK(rig.click(ids::kSaveAs));
        CHECK(f.keysToText());
        TYPE_TEXT(*rig.host, "My build\n");
        rig.host->tick(5);
        CHECK_MSG(rig.saved.size() == 4 && rig.saved.back() == "My build", std::to_string(rig.saved.size()));
        CHECK(rig.name == "My build");
        CHECK(TEE_DRAW(*rig.host).rejected == 0);
        CHECK_MSG(unnamedControls(*rig.host).empty(), unnamedControls(*rig.host));
        return 0;
    }

    // In the frame: a letter typed in the View's search reaches the field and never the driver (keysToText);
    // "é°→" kept whole; a press through the frame (AppFrame::a11yAction, the ids remapped: M-6) chooses a card; 300
    // idle ticks draw nothing.
    VIEW_TEST(testGarageViewFrameKeys, "garage.view.frame.keys")
    {
        FramePilotRig rig;
        CHECK(rig.ok());
        if (!rig.ok())
            return 0;
        tee::ui::AppFrame& f = *rig.frame;
        CHECK(!f.keysToText());
        CHECK(rig.click(ids::kSearch));
        CHECK(f.keysToText());
        TYPE_TEXT(*rig.host, "twé°→");
        rig.host->tick(3);
        CHECK_MSG(rig.view->search() == "twé°→", rig.view->search());
        PRESS_KEYS(*rig.host, "backspace, backspace, backspace");
        rig.host->tick(3);
        CHECK(rig.view->search() == "tw" && rig.view->shown().size() == 1);
        // Focused, the field's caret blinks (a repaint at its rate, no build); Escape leaves the field, as today's.
        const std::uint64_t builds = rig.view->stats().builds;
        int blinks = 0;
        for (int k = 0; k < 120; ++k)
        {
            rig.host->tick(1);
            if (f.needsDraw())
            {
                ++blinks;
                TEE_DRAW(*rig.host);
            }
        }
        CHECK_MSG(blinks > 0 && blinks <= 6 && rig.view->stats().builds == builds, std::to_string(blinks));
        PRESS_KEYS(*rig.host, "escape");
        rig.host->tick(1);
        CHECK(rig.view->focusedId().empty() && !f.keysToText());
        rig.view->setSearch("");
        rig.host->tick(3);
        // A press through the frame on "Hot cam"'s card chooses it.
        const std::string hot = rig.cardOf("Hot cam");
        uint32_t id = 0;
        for (const funkgui::A11yItem& it : rig.host->accessibility())
            if (it.title == "Hot cam" && it.role == funkgui::A11yRole::listItem)
                id = it.id;
        CHECK(id != 0);
        f.a11yAction(id, funkgui::A11yAction::press, 0.0);
        rig.host->tick(3);
        CHECK(ids::card(rig.view->chosen()) == hot);
        // At rest in the frame: nothing drawn in 300 ticks.
        rig.host->move(5000.0f, 5000.0f);
        rig.host->settle();
        TEE_DRAW(*rig.host);
        int drawn = 0;
        for (int k = 0; k < 300; ++k)
        {
            rig.host->tick(1);
            if (f.needsDraw())
            {
                ++drawn;
                TEE_DRAW(*rig.host);
            }
        }
        CHECK_MSG(drawn == 0, std::to_string(drawn) + " of 300 idle ticks drew a frame");
        return 0;
    }

    // The chosen card's ring holds whatever has the focus: inside the card's own box (an outline is cut by the list's
    // clip once its element loses the focus), with the focus on the search field, on LOAD, and the question open.
    VIEW_TEST(testGarageViewRing, "garage.view.ring")
    {
        ViewRig rig;
        GarageView& g = *rig.view;
        std::promise<bool> answer;
        rig.demo.ctx.ask = [&](std::string, std::string, std::string) { return answer.get_future(); };
        const auto holds = [&](const char* when) {
            const funkgui::Rect ring = rig.at(ids::kRing), card = rig.at(ids::card(g.chosen()));
            // (an absolute box's insets are to the padding box: the ring lies on the card's 1-px edge, inside it)
            CHECK_MSG(!ring.isEmpty() && std::fabs(ring.x - card.x) <= 1.5f && std::fabs(ring.y - card.y) <= 1.5f
                          && std::fabs(ring.right() - card.right()) <= 1.5f && std::fabs(ring.bottom() - card.bottom()) <= 1.5f,
                      std::string(when) + ": ring " + std::to_string(ring.x) + "," + std::to_string(ring.y) + " "
                          + std::to_string(ring.w) + "x" + std::to_string(ring.h) + ", card " + std::to_string(card.x) + ","
                          + std::to_string(card.y) + " " + std::to_string(card.w) + "x" + std::to_string(card.h));
            CHECK(rig.frame().rejected == 0);
        };
        CHECK(rig.click(rig.cardOf("Hot Six")));
        holds("the card focused");
        CHECK(rig.click(ids::kSearch));
        holds("the search focused");
        const int f = rig.demo.doc.find("engine.compression");
        rig.demo.doc.beginGesture();
        rig.demo.doc.set(f, 11.5);
        rig.demo.doc.endGesture();
        rig.settle();
        CHECK(rig.click(ids::kLoad) && g.loadAsking());
        holds("LOAD pressed, the question open");
        answer.set_value(false);
        rig.settle();
        rig.demo.ctx.ask = {};
        return 0;
    }

    // The two GARAGEs name the same controls in the same states (the tool and the assistant find them by name): the
    // titles of the buttons, the fields and the cards of the present GARAGE equal the View's, at rest, a card chosen,
    // in compare.
    VIEW_TEST(testGarageViewSameNames, "garage.view.samenames")
    {
        const auto names = [](funkgui::HeadlessHost& host) {
            std::vector<std::string> out;
            for (const funkgui::A11yItem& it : host.accessibility())
                if (it.visible && !it.bounds.isEmpty()
                    && (it.role == funkgui::A11yRole::button || it.role == funkgui::A11yRole::listItem
                        || it.role == funkgui::a11yrole::editableText))
                    out.push_back(it.title);
            std::sort(out.begin(), out.end());
            out.erase(std::unique(out.begin(), out.end()), out.end());
            return out;
        };
        const auto diff = [](const std::vector<std::string>& a, const std::vector<std::string>& b) {
            std::string why;
            for (const std::string& n : a)
                if (!std::binary_search(b.begin(), b.end(), n))
                    why += " old only: '" + n + "'";
            for (const std::string& n : b)
                if (!std::binary_search(a.begin(), a.end(), n))
                    why += " new only: '" + n + "'";
            return why;
        };
        StageRig old(tee::ui::makeGarageWorkspace, 1100, 700);
        ViewRig rig;
        auto& og = dynamic_cast<tee::ui::GarageWorkspace&>(*old.ws);
        std::string why = diff(names(*old.host), names(*rig.host));
        CHECK_MSG(why.empty(), "at rest:" + why);
        for (const char* name : { "Hot Six", "My V10", "Track Tune" })
        {
            og.choose(rig.named(name)->id);
            old.settle();
            rig.view->choose(rig.named(name)->id);
            rig.settle();
            why = diff(names(*old.host), names(*rig.host));
            CHECK_MSG(why.empty(), std::string(name) + " chosen:" + why);
        }
        og.compareWith(rig.named("Hot Six")->id);
        old.settle();
        rig.view->compareWith(rig.named("Hot Six")->id);
        rig.settle();
        why = diff(names(*old.host), names(*rig.host));
        CHECK_MSG(why.empty(), "compare:" + why);
        return 0;
    }

    // The bar's buttons are today's widths (GarageWorkspace's rule, Listing.h wordsWidth: 24 + 8 a character): the
    // View's NAME, DISPLACEMENT, ENGINES and BACK TO BUILDS as wide as the present GARAGE's.
    VIEW_TEST(testGarageViewWidths, "garage.view.widths")
    {
        StageRig old(tee::ui::makeGarageWorkspace, 1100, 700);
        ViewRig rig;
        const auto oldWidth = [&](const std::string& title) {
            for (const funkgui::A11yItem& it : old.host->accessibility())
                if (it.title == title && it.visible)
                    return it.bounds.w;
            return -1.0f;
        };
        const std::pair<std::string, std::string> buttons[] = { { "NAME", ids::sort(GarageView::Sort::name) },
                                                                 { "DISPLACEMENT", ids::sort(GarageView::Sort::displacement) },
                                                                 { "ENGINES", ids::filter(GarageView::Filter::engine) } };
        for (const auto& [title, id] : buttons)
            CHECK_MSG(std::fabs(rig.at(id).w - oldWidth(title)) < 0.5f && rig.at(id).w == garage::wordsWidth(title),
                      title + ": " + std::to_string(rig.at(id).w) + " against " + std::to_string(oldWidth(title)));
        auto& og = dynamic_cast<tee::ui::GarageWorkspace&>(*old.ws);
        og.compareWith(rig.named("Hot Six")->id);
        old.settle();
        rig.view->compareWith(rig.named("Hot Six")->id);
        rig.settle();
        CHECK_MSG(std::fabs(rig.at(ids::kBack).w - oldWidth("BACK TO BUILDS")) < 0.5f, std::to_string(rig.at(ids::kBack).w));
        return 0;
    }
}
