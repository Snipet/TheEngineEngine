// tests/ui/build/PageStandsTests.cpp: ENGINE's page is made again when the bore, the stroke, the cylinders or the layout move
// (Workspace::inspectorKey), half a second after a wheel's notch or as a control is let go, with the pointer where it was. It
// stood at its top then, its search, CHANGED and folds forgotten, and the next notch wrote to whatever row had come under the
// pointer (VER-E's find; IE-1). The rule: A NOTCH NEVER CHANGES A ROW THE HAND DID NOT GO TO.
#include "build/BuildKit.h"

#include "views/engine/EngineSidebar.h"

#include <funkgui/widgets/Scroll.h>

#include <algorithm>
#include <cmath>
#include <functional>
#include <set>

namespace
{
    using namespace tee::test::build;

    std::vector<double> values(const Rig& rig)
    {
        std::vector<double> all;
        for (int i = 0; i < rig.doc->count(); ++i)
            all.push_back(rig.doc->get(i));
        return all;
    }
    std::string changed(const Rig& rig, const std::vector<double>& was)
    {
        std::string names;
        for (int i = 0; i < rig.doc->count(); ++i)
            if (rig.doc->get(i) != was[static_cast<std::size_t>(i)])
                names += (names.empty() ? "" : ", ") + rig.doc->info(i).path;
        return names;
    }
    tee::ui::FieldInspector& rowsOf(Rig& rig) { return rig.frame->inspectorRows()->rows(); }

    // Six tenths of a second, in steps of a tenth (a frame at a time it was most of these cases' time): a burst is closed, the page
    // made again, a scroll has rested and stands still.
    void rest(Rig& rig)
    {
        for (int i = 0; i < 6; ++i)
            rig.watch->tick(0.1f);
        rig.host->tick(2);
    }

    void open(Rig& rig)
    {
        rig.reset();
        std::vector<std::string> notes;
        std::string error;
        CHECK_MSG(rig.build->loadFile(std::filesystem::path(TEE_UI_BUILDS_DIR) / "archetypes/twin-cam-roadster-18.json", tee::BuildPart::Whole, notes, error), error);
        rig.frame->show(rig.frame->find("engine"));
        rowsOf(rig).fold("BY HAND", false);   // (the crank's own rows)
        rig.host->tick(10);
    }
    // The field's row wheeled to a height of the view (0 its top, 1 its foot), as a trackpad does beside the value boxes; its
    // value box then, empty when it cannot stand there.
    funkgui::Rect stand(Rig& rig, int field, float height)
    {
        funkgui::Rect row, value;
        const auto wheel = [&](float dy) {
            const funkgui::Rect view = rowsOf(rig).viewRect();
            funkgui::WheelEvent w;
            w.x = view.x + 4.0f;
            w.y = view.centreY();
            w.dy = dy;
            w.smooth = true;
            rig.watch->wheel(w);
            rig.host->tick(1);
        };
        for (int i = 0; i < 12; ++i)
        {
            const funkgui::Rect view = rowsOf(rig).viewRect();
            const auto& all = rowsOf(rig).rows();   // (as laid out: fieldRect knows only the rows in sight)
            const auto it = std::find_if(all.begin(), all.end(), [&](const auto& r) { return r.field == field; });
            if (it == all.end())
                return {};
            const float at = rowsOf(rig).contentRect().y + it->value.centreY() - rowsOf(rig).scroll();
            const float off = at - (view.y + 24.0f + (view.h - 48.0f) * height);   // to scroll, px
            if (std::fabs(off) < 1.0f)
                break;
            wheel(-off / funkgui::scroll::wheelPx(1.0f, true, tee::ui::FieldInspector::kWheelRowH));
        }
        rest(rig);   // the list stands still, and the swipe has rested
        const funkgui::Rect view = rowsOf(rig).viewRect();
        return rowsOf(rig).fieldRect(field, row, value) && value.y >= view.y && value.bottom() <= view.bottom() ? value : funkgui::Rect{};
    }
    void notch(Rig& rig, const funkgui::Rect& at, float dy)
    {
        rig.host->wheel(at.centreX(), at.centreY(), dy);
        rest(rig);   // over half a second's rest: the burst is closed, the page made again
    }

    // The pointer goes to the values in sight, a notch at each, until one has written.
    void goToValues(Rig& rig, const std::vector<double>& was)
    {
        const funkgui::Rect view = rowsOf(rig).viewRect();
        const std::vector<tee::ui::FieldInspector::Row> rows = rowsOf(rig).rows();
        for (const auto& r : rows)
            if (funkgui::Rect at, value; changed(rig, was).empty() && r.field >= 0 && rowsOf(rig).fieldRect(r.field, at, value) && value.y >= view.y && value.bottom() <= view.bottom())
            {
                rig.host->moveTo(value.centreX() + 1.0f, value.centreY());
                notch(rig, { value.x + 1.0f, value.y, value.w, value.h }, 1.0f);
            }
    }

    // A chat that shows nothing and takes nothing: the column it covers is what is tried.
    struct Chat final : tee::ui::Widget
    {
        Chat() : Widget(0x7A000001u) { setTitle("Chat"); }
        const char* kind() const override { return "Chat"; }
        void draw(funkgui::Canvas&, const funkgui::Theme&, bool) const override {}
        void pointerDown(const funkgui::PointerEvent&, funkgui::GestureController&, funkgui::HostServices&) override {}
        void accessibility(std::vector<funkgui::A11yItem>&) const override {}
        bool a11yAction(uint32_t, funkgui::A11yAction, double, funkgui::GestureController&) override { return false; }
    };

    // Two notches with the rest between, the pointer still: both change the row under it, wherever that stands in the view, with
    // CHANGED, a search or a fold on. Fails under: remakeInspectorKeepingPage without standAs; standAs without any of its four.
    BUILD_TEST(pageStandsWheel, "build.page.stands.wheel")
    {
        int views = 0;
        std::set<std::string> seen;
        for (const std::string setup : { "", "CHANGED", "a search", "a fold" })
        {
            open(rig);
            if (setup == "CHANGED")
                rowsOf(rig).setChangedOnly(true);
            else if (setup == "a search")
                rowsOf(rig).setFilter("e");
            else if (setup == "a fold")
                rowsOf(rig).fold(rowsOf(rig).sections().front(), true);
            rest(rig);
            for (const char* path : { "engine.cylinders", "engine.bore" })
            {
                for (const float height : { 0.4f, 0.92f })   // (of a page at its top, Cylinders stands at 0.95)
                {
                    // (a second each, and the entry's time is short: the plain list at both heights, the others once)
                    if (height == 0.4f ? !setup.empty() || path != std::string("engine.bore") : path != std::string("engine.bore") && !setup.empty())
                        continue;
                    const int field = rig.doc->find(path);
                    const funkgui::Rect v = stand(rig, field, height);
                    if (v.isEmpty())
                        continue;
                    ++views;
                    seen.insert(path);
                    const std::string at = std::string(path) + (setup.empty() ? "" : " with " + setup) + " at " + std::to_string(static_cast<int>(v.centreY())) + " px";
                    rig.host->moveTo(v.centreX(), v.centreY());
                    std::vector<double> was = values(rig);
                    notch(rig, v, 1.0f);
                    CHECK_MSG(changed(rig, was) == path, at + ", the first notch: " + changed(rig, was));
                    funkgui::Rect row, now;
                    CHECK_MSG(rowsOf(rig).fieldRect(field, row, now) && std::fabs(now.y - v.y) < 1.0f, at + ": its row went to " + std::to_string(now.centreY()));
                    // And the list is the one the person made: a search, CHANGED or a fold is not undone by a notch.
                    const auto& rows = rowsOf(rig);
                    CHECK_MSG(rows.changedOnly() == (setup == "CHANGED") && rows.filter() == (setup == "a search" ? "e" : "")
                                  && rows.rows().front().folded == (setup == "a fold"),
                              at + ": the list forgot " + setup);
                    was = values(rig);
                    notch(rig, v, -1.0f);
                    CHECK_MSG(changed(rig, was) == path, at + ", the second notch: " + changed(rig, was));
                }
            }
        }
        CHECK_MSG(views == 6 && seen.size() == 2, std::to_string(views) + " views only");
        return 0;
    }

    // The row under the pointer goes: CHANGED is on, and the value is its default again, so the row below, changed too, comes up into
    // its place. The next notches write nothing until the pointer moves. Cylinders by a notch: its page is made again. The idle trim
    // by an undo from the keys: its page stays, and the list alone is another. Fails under: FieldInspector::wheel without its `under_`; standAs, or
    // pointerAt, without setting it.
    BUILD_TEST(pageStandsGone, "build.page.stands.gone")
    {
        for (const auto& [path, below] : { std::pair{ "engine.cylinders", "engine.bankAngle[0]" }, std::pair{ "engine.idleTrim", "engine.rough" } })
        {
            open(rig);
            const int field = rig.doc->find(path), next = rig.doc->find(below);
            CHECK(field >= 0 && next >= 0);
            rig.doc->beginGesture();
            rig.doc->set(field, rig.doc->info(field).def);
            rig.doc->set(next, rig.doc->get(next) + (rig.doc->info(next).max - rig.doc->info(next).min) * 0.05);
            rig.doc->endGesture();
            rest(rig);
            funkgui::Rect v = stand(rig, field, 0.5f);
            CHECK(!v.isEmpty());
            notch(rig, v, 1.0f);
            CHECK(rig.doc->get(field) != rig.doc->info(field).def);
            rowsOf(rig).setChangedOnly(true);
            rest(rig);
            v = stand(rig, field, 0.5f);
            CHECK(!v.isEmpty());
            rig.host->moveTo(v.centreX(), v.centreY());
            if (std::string(path) == "engine.cylinders")
                notch(rig, v, -1.0f);
            else
            {
                PRESS_KEYS(*rig.host, "cmd+z");
                rest(rig);
            }
            funkgui::Rect row, value;
            CHECK_MSG(rig.doc->get(field) == rig.doc->info(field).def && !rowsOf(rig).fieldRect(field, row, value), std::string(path) + ": the row is there still");
            CHECK_MSG(rowsOf(rig).fieldRect(next, row, value) && value.contains({ v.centreX(), v.centreY() }),
                      std::string(path) + ": no other row came under the pointer: nothing is tried here");
            const std::vector<double> was = values(rig);
            for (int i = 0; i < 4; ++i)
                notch(rig, v, i % 2 == 0 ? 1.0f : -1.0f);
            CHECK_MSG(changed(rig, was).empty(), std::string(path) + ": a notch on no row the hand went to changed " + changed(rig, was));
            // The pointer goes to a value: it writes again.
            const funkgui::Rect b = stand(rig, next, 0.5f);
            CHECK(!b.isEmpty());
            rig.host->moveTo(b.centreX() + 3.0f, b.centreY());
            notch(rig, { b.x + 3.0f, b.y, b.w, b.h }, 1.0f);
            CHECK_MSG(changed(rig, was) == below, std::string("the pointer moved to ") + below + ", and a notch changed " + changed(rig, was));
        }
        return 0;
    }

    // A swipe down the list goes on scrolling when the page is made again under it, over whatever values it carries under the pointer
    // (IE-2's find). Fails under: standAs without swipeRest.
    BUILD_TEST(pageStandsSwipe, "build.page.stands.swipe")
    {
        open(rig);
        const int stroke = rig.doc->find("engine.stroke");
        const funkgui::Rect v = stand(rig, stroke, 0.0f);
        CHECK(!v.isEmpty());
        std::vector<double> was = values(rig);
        const float from = rowsOf(rig).scroll();
        int onValue = 0;
        for (int i = 0; i < 80; ++i)
        {
            const funkgui::Rect view = rowsOf(rig).viewRect();
            funkgui::WheelEvent w;
            w.x = i < 2 ? view.x + 4.0f : v.centreX();   // begun over a name, then down the values
            w.y = view.centreY();
            w.dy = -0.25f;
            w.smooth = true;
            if (i % 8 == 2)
            {
                // (another's write, as the chat's: the page is made again within the swipe)
                CHECK_MSG(changed(rig, was).empty(), "a swipe changed " + changed(rig, was));
                rig.doc->beginGesture();
                rig.doc->set(stroke, rig.doc->get(stroke) + 0.0001);
                rig.doc->endGesture();
                rig.host->tick(1);
                was = values(rig);
                for (const auto& r : rowsOf(rig).rows())
                    if (funkgui::Rect row, value; r.field >= 0 && rowsOf(rig).fieldRect(r.field, row, value) && value.contains({ w.x, w.y }))
                        ++onValue;
            }
            rig.watch->wheel(w);
            rig.host->tick(1);
        }
        CHECK_MSG(changed(rig, was).empty(), "the swipe's end changed " + changed(rig, was));
        CHECK_MSG(onValue > 3 && rowsOf(rig).scroll() > from + 20.0f, "the swipe went over " + std::to_string(onValue) + " values: nothing is tried here");
        return 0;
    }

    // The page made again by another's write (the chat's, an undo) while a value or the search is typed: it is typed on. "89" into Bore,
    // the page made again after the 8, wrote 9 mm. And the wheel that was waiting waits on. Fails under: standAs without the text, the
    // search's keyboard, the action or `under`.
    BUILD_TEST(pageStandsTyped, "build.page.stands.typed")
    {
        const auto another = [&] {
            const int stroke = rig.doc->find("engine.stroke");
            rig.doc->beginGesture();
            rig.doc->set(stroke, rig.doc->get(stroke) + 0.001);
            rig.doc->endGesture();
            rest(rig);
        };
        open(rig);
        const int bore = rig.doc->find("engine.bore");
        CHECK(rig.frame->openInspectorValue("engine.bore") == tee::ui::AppFrame::Opened::typing);
        PRESS_KEYS(*rig.host, "8");
        another();
        CHECK_MSG(rowsOf(rig).typedField() == bore && rowsOf(rig).typed() == "8", "typed so far: " + rowsOf(rig).typed());
        funkgui::Rect row, at;
        CHECK(rowsOf(rig).fieldRect(bore, row, at));
        std::vector<double> was = values(rig);
        notch(rig, at, 1.0f);
        CHECK_MSG(changed(rig, was).empty(), "a notch while typing changed " + changed(rig, was));
        PRESS_KEYS(*rig.host, "9");
        PRESS_KEYS(*rig.host, "return");
        rig.host->tick(5);
        CHECK_MSG(std::fabs(rig.doc->get(bore) - 0.089) < 1e-9, "89 typed: the bore is " + std::to_string(rig.doc->get(bore) * 1000.0) + " mm");

        open(rig);
        CHECK(rig.frame->openInspectorValue("engine.bore") == tee::ui::AppFrame::Opened::typing);
        PRESS_KEYS(*rig.host, "escape");
        PRESS_KEYS(*rig.host, "cmd+f");
        PRESS_KEYS(*rig.host, "s");
        another();
        PRESS_KEYS(*rig.host, "t");
        CHECK_MSG(rowsOf(rig).filter() == "st", "searched so far: " + rowsOf(rig).filter());

        // (a button of the page's keeps the keyboard's focus as well)
        open(rig);
        rowsOf(rig).fold("LAYOUT", false);   // (the page's buttons stand under it)
        const auto& outline = rowsOf(rig).outline();
        const auto button = std::find_if(outline.begin(), outline.end(), [](const auto& e) { return e.kind == tee::ui::OutlineEntry::Kind::action; });
        CHECK(button != outline.end());
        if (button != outline.end())
        {
            const std::string id = button->value;
            CHECK(rig.frame->inspectorRows()->focusAction(id));
            another();
            CHECK_MSG(rowsOf(rig).focusedAction() == id, id + " had the focus; now \"" + rowsOf(rig).focusedAction() + "\"");
        }

        // The list in CHANGED drops the row under the pointer (an undo), and then its page is made again: still nothing is written.
        open(rig);
        const int trim = rig.doc->find("engine.idleTrim"), rough = rig.doc->find("engine.rough");
        CHECK(trim >= 0 && rough >= 0);
        rig.doc->beginGesture();
        rig.doc->set(trim, rig.doc->info(trim).def);
        rig.doc->set(rough, rig.doc->get(rough) + (rig.doc->info(rough).max - rig.doc->info(rough).min) * 0.05);
        rig.doc->endGesture();
        rest(rig);
        notch(rig, stand(rig, trim, 0.5f), 1.0f);
        rowsOf(rig).setChangedOnly(true);
        rest(rig);
        const funkgui::Rect v = stand(rig, trim, 0.5f);
        CHECK(!v.isEmpty());
        rig.host->moveTo(v.centreX(), v.centreY());
        PRESS_KEYS(*rig.host, "cmd+z");
        rest(rig);
        another();
        CHECK_MSG(rowsOf(rig).fieldRect(rough, row, at) && at.contains({ v.centreX(), v.centreY() }), "no other row came under the pointer: nothing is tried here");
        was = values(rig);
        notch(rig, v, 1.0f);
        notch(rig, v, -1.0f);
        notch(rig, v, -1.0f);
        CHECK_MSG(changed(rig, was).empty(), "the page made again, a waiting wheel changed " + changed(rig, was));
        return 0;
    }

    // The page the person is on is gone when the pages are made again (an undo from the keys, the units), and another comes up under a
    // still pointer: its wheel writes nothing until the pointer moves (VER-E's find: `voices.level`, `fuel.grade`). At each of the new
    // page's values in sight. Fails under: remakeInspectorKeepingPage, or the units' remake, without listWaits (in arrange()); listWaits without
    // either of its two; the stand of the page that went given to the one that comes.
    BUILD_TEST(pageStandsOther, "build.page.stands.other")
    {
        struct Way { const char *workspace, *field, *page; };
        for (const auto& way : { Way{ "engine", "engine.custom", "BANK" }, Way{ "tune", "ecu.model", "KNOCK LIMIT" }, Way{ "valves", "engine.cycle", "VALVES" }, Way{ "engine", nullptr, nullptr } })
        {
            open(rig);
            tee::ui::AppFrame& f = *rig.frame;
            f.show(f.find(way.workspace));
            const std::string what = way.page != nullptr ? way.page : "the units";
            std::vector<funkgui::Rect> at;   // the values of the page that comes, as they stand
            bool inches = false;
            const auto away = [&](bool first) {
                if (way.page != nullptr)
                {
                    const int field = rig.doc->find(way.field);
                    CHECK(field >= 0);
                    rig.doc->beginGesture();
                    rig.doc->set(field, 1.0);
                    rig.doc->endGesture();
                    rig.host->tick(3);
                    int p = 0;
                    while (p < f.inspectorPageCount() && f.inspectorTitle(p) != way.page)
                        ++p;
                    CHECK_MSG(p < f.inspectorPageCount(), "no page " + what);
                    f.showInspectorPage(p);
                    rig.host->tick(3);
                    // (the first two are tables' pages; VALVES', of a two-stroke, is a list)
                    CHECK_MSG((f.inspectorRows() != nullptr) == (way.workspace == std::string("valves")), what + ": another kind of page");
                    if (f.inspectorRows() != nullptr)
                        rowsOf(rig).setFilter("e");
                }
                if (!first)
                    rig.host->moveTo(at.back().centreX(), at.back().centreY());
                if (way.page != nullptr)
                    PRESS_KEYS(*rig.host, "cmd+z");
                else
                    rig.units.choose(tee::ui::Quantity::length, (inches = !inches) ? "in" : "mm");
                rig.host->tick(3);
                CHECK_MSG(f.inspectorRows() != nullptr && (way.page == nullptr || f.inspectorTitle(f.inspectorPageIndex()) != way.page), what + " is there still");
                CHECK_MSG(rowsOf(rig).filter().empty(), what + " gone, the page that came took its search");
            };
            away(true);
            for (const auto& r : rowsOf(rig).rows())
                if (funkgui::Rect row, value; r.field >= 0 && rowsOf(rig).fieldRect(r.field, row, value) && value.y >= rowsOf(rig).viewRect().y
                                              && value.bottom() <= rowsOf(rig).viewRect().bottom() && at.size() < 3)
                    at.push_back(value);
            CHECK_MSG(at.size() == 3, what + ": no values to try");
            // and a row that is no field's: the first notch scrolls a value under the pointer, the next must not write to it
            for (const auto& r : rowsOf(rig).rows())
                if (const float y = rowsOf(rig).contentRect().y + r.rect.centreY() - rowsOf(rig).scroll(); r.field < 0 && y > rowsOf(rig).viewRect().y + 60.0f)
                {
                    at.push_back({ at.front().x, y, at.front().w, 0.0f });
                    break;
                }
            int wrote = 0;
            while (!at.empty())
            {
                away(false);
                std::vector<double> was = values(rig);
                for (int n = 0; n < 4; ++n)
                {
                    rig.host->wheel(at.back().centreX(), at.back().centreY(), -1.0f);
                    rig.host->tick(4);
                }
                CHECK_MSG(changed(rig, was).empty(), what + " gone, a notch changed " + changed(rig, was));
                // The wheel rests, the pointer moves: it writes again.
                rest(rig);
                rig.host->moveTo(at.back().centreX() + 2.0f, at.back().centreY());
                rig.host->wheel(at.back().centreX() + 2.0f, at.back().centreY(), -1.0f);
                rest(rig);
                wrote += changed(rig, was).empty() ? 0 : 1;
                while (!changed(rig, was).empty() && rig.build->undo())
                    ;
                at.pop_back();
            }
            CHECK_MSG(wrote > 0, what + ": after a move " + std::to_string(wrote) + " wrote");
        }
        return 0;
    }

    // The person has another list come from the keys, the pointer still: the wheel waits as well (the lead's rule, without exceptions).
    // Fails under: listWaits as it was before, at a remake alone; its `now` without the page, the making or the
    // chat; its stand not the list's own.
    BUILD_TEST(pageStandsKeys, "build.page.stands.keys")
    {
        using C = tee::ui::EditCommand;
        open(rig);
        tee::ui::AppFrame& f = *rig.frame;
        f.mountChat(std::make_unique<Chat>());
        struct Way { const char* what; std::function<void()> leave, come; };
        const std::vector<Way> ways{
            { "another workspace", [&] { f.edit(C::workspaceNext, false); }, [&] { f.edit(C::workspacePrev, false); } },
            { "another page", [&] { f.edit(C::pageNext, false); }, [&] { f.edit(C::pagePrev, false); } },
            { "the settings closed", [&] { f.showUnits(true); }, [&] { f.edit(C::back, false); } },
            { "the chat closed", [&] { f.openChat(true); }, [&] { f.edit(C::back, false); } },
            { "All", [&] { f.select("engine"); }, [&] { f.selection().clear(); } },
            { "a part", [&] { f.selection().clear(); }, [&] { f.select("engine"); } },
        };
        for (const Way& way : ways)
        {
            const std::string what = way.what;
            const auto go = [&](const std::function<void()>& by) { by(); rig.host->tick(3); };
            go(way.leave);
            go(way.come);
            CHECK_MSG(f.inspectorRows() != nullptr, what + ": no list");
            std::vector<funkgui::Rect> at;
            for (const auto& r : rowsOf(rig).rows())
                if (funkgui::Rect row, value; r.field >= 0 && rowsOf(rig).fieldRect(r.field, row, value) && value.y >= rowsOf(rig).viewRect().y
                                              && value.bottom() <= rowsOf(rig).viewRect().bottom() && at.size() < 2)
                    at.push_back(value);
            CHECK_MSG(at.size() == 2, what + ": no values to try");
            int wrote = 0;
            for (const funkgui::Rect& v : at)
            {
                // (over the chat's: the pointer was on the row before, and is still)
                if (what == "the chat closed")
                    rig.host->moveTo(v.centreX(), v.centreY());
                go(way.leave);
                rig.host->moveTo(v.centreX(), v.centreY());
                go(way.come);
                const std::vector<double> was = values(rig);
                for (int n = 0; n < 3; ++n)
                {
                    rig.host->wheel(v.centreX(), v.centreY(), 1.0f);   // (up: a list at its top stays, its row under the pointer)
                    rig.host->tick(4);
                }
                CHECK_MSG(changed(rig, was).empty(), what + ": a notch changed " + changed(rig, was));
                goToValues(rig, was);
                wrote += changed(rig, was).empty() ? 0 : 1;
                while (!changed(rig, was).empty() && rig.build->undo())
                    ;
                rig.host->tick(3);
            }
            CHECK_MSG(wrote == static_cast<int>(at.size()), what + ": after a move " + std::to_string(wrote) + " wrote");
        }
        // And the list that comes again is the one that was left: its search is there still.
        rowsOf(rig).setFilter("e");
        f.edit(C::pageNext, false);
        f.edit(C::pagePrev, false);
        CHECK_MSG(rowsOf(rig).filter() == "e", "a page left and come back to forgot its search");
        return 0;
    }

    // A list at its very top, with the pointer elsewhere, stays at its top when lines come in above its rows (CAR's head, gone with the
    // press and back with an undo: its button came back just above what is in sight, VER-E); with the pointer on a row, a value
    // focused, the keyboard in the search or the list scrolled, the row stands.
    // Fails under: the top not kept; kept under the hand, over a focus, over a search.
    BUILD_TEST(pageStandsTop, "build.page.stands.top")
    {
        // The button pressed by the pointer, then away with it, and undone: the button is there again to be seen.
        rig.reset();
        std::vector<std::string> said;
        std::string why;
        CHECK_MSG(rig.build->loadFile(std::filesystem::path(TEE_UI_BUILDS_DIR) / "v8.json", tee::BuildPart::Whole, said, why), why);
        rig.host->resize(1100, 700);
        rig.frame->show(rig.frame->find("car"));
        rig.host->move(500.0f, 400.0f);
        rest(rig);
        const auto button = [&] {
            for (const funkgui::A11yItem& it : rig.host->accessibility())
                if (it.title.find("USE THE VEHICLE") != std::string::npos && it.visible)
                    return it.bounds;
            return funkgui::Rect{};
        };
        const funkgui::Rect first = button();
        CHECK(!first.isEmpty());
        rig.host->click(first.centreX(), first.centreY());
        rest(rig);
        CHECK(rig.build->get("car.model") == 1.0 && button().isEmpty());
        rig.host->move(500.0f, 400.0f);
        rest(rig);
        CHECK(rig.build->undo());
        rest(rig);
        CHECK_MSG(std::fabs(button().y - first.y) < 1.0f, "the button from " + std::to_string(first.y) + " to " + std::to_string(button().y) + ", the list at " + std::to_string(rowsOf(rig).scroll()));

        enum Hand { none, pointer, focus, search, scrolled };
        for (const Hand hand : { none, pointer, focus, search, scrolled })
        {
            rig.reset();
            std::vector<std::string> notes;
            std::string error;
            CHECK_MSG(rig.build->loadFile(std::filesystem::path(TEE_UI_BUILDS_DIR) / "v8.json", tee::BuildPart::Whole, notes, error), error);
            const int model = rig.doc->find("car.model"), mass = rig.doc->find("car.mass");
            rig.doc->set(model, 1.0);
            rig.host->resize(1100, 700);
            rig.frame->show(rig.frame->find("car"));
            rig.host->move(500.0f, 400.0f);
            rest(rig);
            funkgui::Rect row, value;
            CHECK(rowsOf(rig).scroll() == 0.0f && rowsOf(rig).fieldRect(mass, row, value));
            const auto pressed = [&](const funkgui::Rect& at) {   // and the pointer away again
                rig.host->click(at.centreX(), at.centreY());
                rig.host->move(500.0f, 400.0f);
                rig.host->tick(2);
            };
            if (hand == pointer)
                rig.host->move(row.x + 40.0f, row.centreY());
            if (hand == focus)
                pressed(value);
            if (hand == search)
                pressed(rowsOf(rig).filterRect());
            CHECK(rowsOf(rig).scroll() == 0.0f && (rowsOf(rig).focusedField() >= 0) == (hand == focus));
            if (hand == scrolled)
            {
                funkgui::WheelEvent w;
                w.x = row.x + 4.0f, w.y = row.centreY(), w.dy = -0.05f, w.smooth = true;
                rig.host->wheel(w);
                rig.host->move(500.0f, 400.0f);
                rest(rig);
                CHECK(rowsOf(rig).scroll() > 0.0f && rowsOf(rig).fieldRect(mass, row, value));
            }
            const float was = row.y;
            rig.doc->set(model, 0.0);   // the head comes, above the rows
            rest(rig);
            CHECK(rowsOf(rig).fieldRect(mass, row, value));
            // (scrolled: as near as the shorter page lets it)
            CHECK_MSG(hand != none ? (hand == scrolled || std::fabs(row.y - was) < 1.0f) && rowsOf(rig).scroll() > 0.0f : rowsOf(rig).scroll() == 0.0f && row.y > was + 20.0f,
                      "hand " + std::to_string(hand) + ": the row from " + std::to_string(was) + " to " + std::to_string(row.y) + ", the list at " + std::to_string(rowsOf(rig).scroll()));
        }
        return 0;
    }

    // The rows move within the list, the pointer still: a search typed, a fold, the focus brought into view by the keys. The wheel
    // writes to no row that came under the pointer so. Fails under: FieldInspector::wheel without `under_`, or without letting it go; a press without setting it.
    BUILD_TEST(pageStandsRows, "build.page.stands.rows")
    {
        open(rig);
        struct Way { const char* what; std::function<void()> act, back; };
        const std::vector<Way> ways{
            { "a search typed", [&] { PRESS_KEYS(*rig.host, "cmd+f"); PRESS_KEYS(*rig.host, "s"); }, [&] { rowsOf(rig).setFilter(""); } },
            { "a fold", [&] { rowsOf(rig).fold("BY HAND", true); }, [&] { rowsOf(rig).fold("BY HAND", false); } },
            { "the focus brought into view", [&] { PRESS_KEYS(*rig.host, "down"); }, [&] {} },
        };
        for (const Way& way : ways)
        {
            const std::string what = way.what;
            int tried = 0, wrote = 0;
            for (const char* path : { "engine.layout", "engine.cycle", "engine.rotors", "engine.cylinders", "engine.bankAngle[0]", "engine.bore" })
            {
                if (tried == 2)
                    break;
                open(rig);
                const int field = rig.doc->find(path);
                CHECK(field >= 0);
                CHECK(rig.frame->giveInspectorKeys() && rig.frame->inspectorRows()->focusFirst());
                rest(rig);   // (the rows where they stand from now on)
                funkgui::Rect row, v;
                if (!rowsOf(rig).fieldRect(field, row, v))
                    continue;
                rig.host->moveTo(v.centreX(), v.centreY());
                // (the keys go down the list until a value of another row has come under the pointer; the others are done once)
                int came = -1;
                for (int n = 0; came < 0 && n < (way.what[0] == 't' ? 60 : 1); ++n)
                {
                    way.act();
                    rig.host->tick(12);
                    for (const auto& r : rowsOf(rig).rows())
                        if (funkgui::Rect at, value; r.field >= 0 && r.field != field && rowsOf(rig).fieldRect(r.field, at, value) && value.contains({ v.centreX(), v.centreY() }))
                            came = r.field;
                }
                if (came < 0)
                    continue;
                ++tried;
                const std::vector<double> was = values(rig);
                // Notches up, each a roll of its own, to the top and two more: there the first row is under the pointer again, where the
                // list and not the hand brought it.
                for (int n = 0, more = 0; n < 12 && more < 2; ++n)
                {
                    more += rowsOf(rig).scroll() <= 0.0f ? 1 : 0;
                    rig.host->wheel(v.centreX(), v.centreY(), 1.0f);
                    rest(rig);
                }
                CHECK(rowsOf(rig).scroll() <= 0.0f);
                CHECK_MSG(changed(rig, was).empty(), what + " with the pointer on " + path + ": a notch changed " + changed(rig, was));
                rest(rig);
                // It writes again to a value the pointer goes to; or that it presses where it is.
                if (what == "a fold")
                {
                    rig.host->click(v.centreX(), v.centreY());
                    PRESS_KEYS(*rig.host, "escape");
                    notch(rig, v, 1.0f);
                }
                else
                {
                    goToValues(rig, was);
                }
                wrote += changed(rig, was).empty() ? 0 : 1;
                way.back();
            }
            CHECK_MSG(tried > 0 && wrote == tried, what + ": " + std::to_string(tried) + " tried, after a move " + std::to_string(wrote) + " wrote");
        }
        return 0;
    }

    // A roll of the wheel down the values' column, eight notches, the hand trembling by a pixel between them, from twenty places. Begun
    // beside the values it goes on scrolling, whatever passes under it: 0 values changed. Begun on one it writes to that one alone, at
    // every notch. After half a second's rest it writes again (IE-2's measure). Fails under: FieldInspector::wheel with the rest asked
    // of a swipe alone, or never over.
    BUILD_TEST(pageStandsRoll, "build.page.stands.roll")
    {
        open(rig);
        const auto roll = [&](float x, float y, int n, float dy) {
            for (int k = 0; k < n; ++k)
            {
                // (straight to the frame: the host's own wheel sends a move of its own first)
                funkgui::PointerEvent e;
                e.x = x + static_cast<float>(k % 2);
                e.y = y;
                rig.watch->pointerMove(e);
                funkgui::WheelEvent w;
                w.x = e.x;
                w.y = e.y;
                w.dy = dy;
                rig.watch->wheel(w);
                rig.host->tick(2);
            }
        };
        const auto valueAt = [&](funkgui::Point p) {
            for (const auto& r : rowsOf(rig).rows())
                if (funkgui::Rect row, value; r.field >= 0 && rowsOf(rig).fieldRect(r.field, row, value) && value.contains(p))
                    return r.field;
            return -1;
        };
        const funkgui::Rect view = rowsOf(rig).viewRect(), v = stand(rig, rig.doc->find("engine.bore"), 0.4f);
        CHECK(!v.isEmpty());
        const auto toTop = [&] {
            roll(view.x + 4.0f, view.centreY(), 1, 100.0f);
            rest(rig);   // and the wheel has rested
        };
        toTop();
        int beside = 0, on = 0, along = 0, typed = 0;
        // That value alone, and exactly what the page says goes along with this move: nothing, but for a crank's angle that carries a
        // cylinder over the turn (engine::goesAlong, asked of the document as it was)
        const auto asItGoes = [&](int at, const std::vector<double>& was, const std::string& from) {
            const std::vector<double> now = values(rig);
            rest(rig);   // (the roll is closed: a step of undo)
            while (!changed(rig, was).empty() && rig.build->undo())
                ;
            CHECK_MSG(changed(rig, was).empty(), from + ": undo left " + changed(rig, was));
            std::vector<double> wants = was;
            wants[static_cast<std::size_t>(at)] = now[static_cast<std::size_t>(at)];
            for (const auto& [goes, to] : tee::ui::engine::goesAlong(*rig.doc, at, was[static_cast<std::size_t>(at)], now[static_cast<std::size_t>(at)]))
            {
                wants[static_cast<std::size_t>(goes)] = to;
                ++along;
            }
            std::string wrong;
            for (std::size_t i = 0; i < wants.size(); ++i)
                if (wants[i] != now[i] && !(std::isnan(wants[i]) && std::isnan(now[i])))
                    wrong += " " + rig.doc->info(static_cast<int>(i)).path;
            CHECK_MSG(wrong.empty(), from + ", on " + rig.doc->info(at).path + ", not as it goes:" + wrong);
        };
        for (int k = 0; k < 20; ++k)
        {
            const float x = v.centreX(), y = view.y + 30.0f + (view.h - 40.0f) * static_cast<float>(k) / 20.0f;
            const std::vector<double> was = values(rig);
            const int at = valueAt({ x, y });
            const std::string from = "a roll from " + std::to_string(static_cast<int>(y)) + " px";
            roll(x, y, 8, -1.0f);
            if (at < 0 || rig.doc->info(at).kind == tee::ui::FieldKind::toggle)
            {
                ++beside;
                CHECK_MSG(changed(rig, was).empty(), from + ", beside the values, changed " + changed(rig, was));
            }
            else
            {
                on += changed(rig, was).empty() ? 0 : 1;   // (a value at its least stays)
                asItGoes(at, was, from);
            }
            toTop();
            while (!changed(rig, was).empty() && rig.build->undo())
                ;
        }
        CHECK_MSG(along > 0, "no roll of an angle carried a cylinder over the turn: that is not tried here");
        // A number typed is held to the same: on a bank's angle it takes them along, on a bore nothing.
        for (const auto& [path, text] : { std::pair<const char*, const char*>{ "engine.bankAngle[0]", "7" }, { "engine.bankAngle[0]", "-7" }, { "engine.bore", "80" } })
        {
            const int at = rig.doc->find(path), before = along;
            const auto opened = rig.frame->openInspectorValue(path);
            CHECK_MSG(opened == tee::ui::AppFrame::Opened::typing, std::string(path) + ": " + tee::ui::AppFrame::openedWords(opened));
            const std::vector<double> was = values(rig);
            TYPE_TEXT(*rig.host, text);
            PRESS_KEYS(*rig.host, "return");
            rig.host->tick(3);
            CHECK_MSG(rig.doc->get(at) != was[static_cast<std::size_t>(at)], std::string(path) + ": nothing was typed");
            asItGoes(at, was, std::string("typed ") + text);
            typed += along - before;
        }
        CHECK_MSG(typed > 0, "no angle typed carried a cylinder over the turn: that is not tried here");
        toTop();
        CHECK_MSG(beside > 3 && on > 3, std::to_string(beside) + " rolls begun beside the values, " + std::to_string(on) + " wrote to theirs");
        // Begun on Bore: every notch is its own.
        const int bore = rig.doc->find("engine.bore");
        const funkgui::Rect b = stand(rig, bore, 0.4f);
        std::vector<double> was = values(rig);
        double last = rig.doc->get(bore);
        for (int k = 0; k < 8; ++k)
        {
            roll(b.centreX() + static_cast<float>(k % 2), b.centreY(), 1, 1.0f);
            CHECK_MSG(rig.doc->get(bore) > last, "notch " + std::to_string(k + 1) + " on Bore wrote nothing");
            last = rig.doc->get(bore);
        }
        CHECK_MSG(changed(rig, was) == "engine.bore", "a roll on Bore changed " + changed(rig, was));
        return 0;
    }

    // A long roll, a notch each three tenths of a second for seven seconds, the hand trembling: every notch that scrolls begins the half second
    // again, and nothing it passes is written. Four tenths after a scroll a notch over a value scrolls on; at the list's top, where a
    // notch up moves nothing, it counts as a scroll too. After the rest it writes. Fails under: the half second counted from the roll's
    // beginning (VER-E: 36 rolls of 199 wrote); a rest of less than 0.4 s; a notch at the top not counted.
    BUILD_TEST(pageStandsLongRoll, "build.page.stands.longroll")
    {
        open(rig);
        const auto wheel = [&](float x, float y, float dy) {
            funkgui::PointerEvent e;
            e.x = x;
            e.y = y;
            rig.watch->pointerMove(e);
            funkgui::WheelEvent w;
            w.x = x;
            w.y = y;
            w.dy = dy;
            rig.watch->wheel(w);
        };
        const auto wait = [&](int tenths) {
            for (int i = 0; i < tenths; ++i)
                rig.watch->tick(0.1f);
        };
        const auto valueAt = [&](funkgui::Point p) {
            for (const auto& r : rowsOf(rig).rows())
                if (funkgui::Rect row, value; r.field >= 0 && rowsOf(rig).fieldRect(r.field, row, value) && value.contains(p) && rig.doc->info(r.field).kind != tee::ui::FieldKind::toggle)
                    return r.field;
            return -1;
        };
        const funkgui::Rect view = rowsOf(rig).viewRect(), v = stand(rig, rig.doc->find("engine.bore"), 0.4f);
        CHECK(!v.isEmpty());
        int rolls = 0, over = 0;
        for (int k = 0; k < 20; ++k)
        {
            wheel(view.x + 4.0f, view.centreY(), 100.0f);   // to the top
            rest(rig);
            const float x = v.centreX(), y = view.y + 30.0f + (view.h - 40.0f) * static_cast<float>(k) / 20.0f;
            if (valueAt({ x, y }) >= 0)
                continue;
            ++rolls;
            const std::vector<double> was = values(rig);
            for (int n = 0; n < 24; ++n)
            {
                over += valueAt({ x, y }) >= 0 ? 1 : 0;
                wheel(x + static_cast<float>(n % 2), y, -0.34f);
                wait(3);
            }
            CHECK_MSG(changed(rig, was).empty(), "a long roll from " + std::to_string(static_cast<int>(y)) + " px changed " + changed(rig, was));
        }
        CHECK_MSG(rolls > 3 && over > 20, std::to_string(rolls) + " rolls, over values " + std::to_string(over) + " times: nothing is tried here");
        // Beside Bore's value, then on it: at once, and at the top of the list.
        const int bore = rig.doc->find("engine.bore"), layout = rig.doc->find("engine.layout");
        for (const bool top : { false, true })
        {
            const int field = top ? layout : bore;
            wheel(view.x + 4.0f, view.centreY(), 100.0f);
            rest(rig);
            funkgui::Rect row, at = top ? funkgui::Rect{} : stand(rig, field, 0.4f);
            CHECK(rowsOf(rig).fieldRect(field, row, at));
            const std::vector<double> was = values(rig);
            wheel(view.x + 4.0f, at.centreY(), top ? 1.0f : 0.01f);
            wait(4);
            CHECK(rowsOf(rig).fieldRect(field, row, at) && (!top || rowsOf(rig).scroll() == 0.0f));
            wheel(at.centreX(), at.centreY(), top ? 1.0f : -0.01f);
            CHECK_MSG(changed(rig, was).empty(), std::string(top ? "at the top" : "in the list") + ", 0.4 s after a scroll: a notch changed " + changed(rig, was));
            rest(rig);
            CHECK(rowsOf(rig).fieldRect(field, row, at));
            wheel(at.centreX(), at.centreY(), 1.0f);
            CHECK_MSG(changed(rig, was) == rig.doc->info(field).path, std::string(top ? "at the top" : "in the list") + ", after the rest: a notch changed " + changed(rig, was));
            rest(rig);
        }
        return 0;
    }

    // The settings opened and closed from the keys, or by a press: the page is the one that was left, its list where it stood, the keyboard on
    // the row it was on, and the next arrow steps that row (VER-E: lost 24 times of 24). Fails under: showUnits without `beforeSettings_`;
    // givePage without the keys. (Its wheel, rested: build.page.stands.again.)
    BUILD_TEST(pageStandsSettings, "build.page.stands.settings")
    {
        using C = tee::ui::EditCommand;
        for (const char* path : { "engine.bore", "engine.compression" })
        {
            open(rig);
            tee::ui::AppFrame& f = *rig.frame;
            const int field = rig.doc->find(path);
            CHECK(field >= 0 && f.openInspectorValue(path) == tee::ui::AppFrame::Opened::typing);
            PRESS_KEYS(*rig.host, "escape");
            rest(rig);
            CHECK(rowsOf(rig).focusedField() == field && f.inspectorHasKeys());
            const float scroll = rowsOf(rig).scroll();
            f.showUnits(true);
            rig.host->tick(3);
            CHECK(f.edit(C::back, false));
            rig.host->tick(3);
            CHECK_MSG(rowsOf(rig).focusedField() == field && f.inspectorHasKeys(), std::string(path) + ": the settings closed, and the keyboard's row is lost");
            CHECK_MSG(std::fabs(rowsOf(rig).scroll() - scroll) < 1.0f, std::string(path) + ": the list stood at " + std::to_string(scroll) + ", and stands at " + std::to_string(rowsOf(rig).scroll()));
            const std::vector<double> was = values(rig);
            PRESS_KEYS(*rig.host, "right");
            rest(rig);
            CHECK_MSG(changed(rig, was) == path, std::string(path) + ": the settings closed, a step from the keys changed " + changed(rig, was));
        }
        // A page that is not the first; and another workspace in between: its own page, not this one's.
        {
            open(rig);
            tee::ui::AppFrame& f = *rig.frame;
            f.showInspectorPage(1);
            rig.host->tick(3);
            const std::string title = f.inspectorTitle(1);
            f.showUnits(true);
            f.showUnits(false);
            CHECK_MSG(f.inspectorTitle(f.inspectorPageIndex()) == title, "the settings closed on " + f.inspectorTitle(f.inspectorPageIndex()) + ", not on " + title);
            f.showUnits(true);
            f.show(f.find("tune"));
            rig.host->tick(3);
            CHECK(!f.settingsShown() && f.inspectorPageIndex() == 0);
        }
        // The page is found again by its title: made again with other pages before it (TUNE's, as an undo brings its maps back), it is
        // the one the person was on, not the one that has come to its place. The same with the settings open meanwhile.
        for (const bool settings : { false, true })
        {
            open(rig);
            tee::ui::AppFrame& t = *rig.frame;
            t.show(t.find("tune"));
            rig.host->tick(3);
            const auto titles = [&] {
                std::vector<std::string> all;
                for (int p = 0; p < t.inspectorPageCount(); ++p)
                    all.push_back(t.inspectorTitle(p));
                return all;
            };
            const std::vector<std::string> then = titles();
            const int model = rig.doc->find("ecu.model");
            CHECK(model >= 0 && rig.doc->get(model) == 1.0);
            rig.doc->beginGesture();
            rig.doc->set(model, 0.0);
            rig.doc->endGesture();
            rig.host->tick(3);
            const std::vector<std::string> now = titles();
            std::string name;
            for (std::size_t p = 0; p < now.size() && name.empty(); ++p)
                if (const auto it = std::find(then.begin(), then.end(), now[p]); it != then.end() && it - then.begin() != static_cast<std::ptrdiff_t>(p) && p < then.size())
                {
                    name = now[p];
                    t.showInspectorPage(static_cast<int>(p));
                }
            CHECK_MSG(!name.empty(), "no page of TUNE moves: nothing is tried here");
            if (settings)
                t.showUnits(true);
            rig.host->tick(3);
            PRESS_KEYS(*rig.host, "cmd+z");
            rig.host->tick(3);
            if (settings)
                t.showUnits(false);
            rig.host->tick(3);
            CHECK_MSG(t.inspectorTitle(t.inspectorPageIndex()) == name, "on " + name + " with other pages before it, and now on " + t.inspectorTitle(t.inspectorPageIndex()));
        }
        // The search left as the settings open: its words stand, the keys are not in it.
        open(rig);
        PRESS_KEYS(*rig.host, "escape");
        CHECK(rig.frame->openInspectorSearch() == tee::ui::AppFrame::Opened::typing);
        PRESS_KEYS(*rig.host, "s");
        rig.frame->showUnits(true);
        rig.host->tick(3);
        rig.frame->showUnits(false);
        rig.host->tick(3);
        CHECK_MSG(rowsOf(rig).filter() == "s" && !rig.frame->keysToText(), "the settings closed: the search says '" + rowsOf(rig).filter() + "', and the keys are in it");
        rowsOf(rig).setFilter("");
        // A value half typed when the settings open is left, as it was before: nothing is typed on, and nothing written.
        open(rig);
        const std::vector<double> was = values(rig);
        CHECK(rig.frame->openInspectorValue("engine.bore") == tee::ui::AppFrame::Opened::typing);
        PRESS_KEYS(*rig.host, "9");
        rig.frame->showUnits(true);
        rig.host->tick(3);
        rig.frame->showUnits(false);
        rig.host->tick(3);
        CHECK_MSG(!rowsOf(rig).typing() && changed(rig, was).empty(), "typed on after the settings, or written: " + changed(rig, was));
        return 0;
    }

    // The list scrolled, then something else shown for ten seconds, then the list again: its wheel has rested, though it was not ticked
    // meanwhile. A value gone to at once takes the notch, and the list does not scroll (VER-E's find for the chat and a page's turn). Another
    // workspace's return makes the list anew, at its top: tried as the others are. Fails under: AppFrame::comesAgain without `swipeRest`, or with 0.
    BUILD_TEST(pageStandsAgain, "build.page.stands.again")
    {
        using C = tee::ui::EditCommand;
        struct Way { const char* what; std::function<void(tee::ui::AppFrame&)> leave, come; };
        const std::vector<Way> ways{
            { "the settings", [](tee::ui::AppFrame& f) { f.showUnits(true); }, [](tee::ui::AppFrame& f) { f.showUnits(false); } },
            { "the chat", [](tee::ui::AppFrame& f) { f.openChat(true); }, [](tee::ui::AppFrame& f) { f.openChat(false); } },
            { "another page", [](tee::ui::AppFrame& f) { f.showInspectorPage(1); }, [](tee::ui::AppFrame& f) { f.showInspectorPage(0); } },
            { "another workspace", [](tee::ui::AppFrame& f) { f.edit(C::workspaceNext, false); }, [](tee::ui::AppFrame& f) { f.edit(C::workspacePrev, false); } },
        };
        for (const Way& way : ways)
        {
            const std::string what = way.what;
            open(rig);
            rig.frame->mountChat(std::make_unique<Chat>());
            const bool anew = what == "another workspace";
            // (the list made anew stands at its top, where Bore is out of sight: the cycle's row there)
            const char* const path = anew ? "engine.cycle" : "engine.bore";
            const int field = rig.doc->find(path);
            CHECK(!stand(rig, field, anew ? 0.4f : 0.5f).isEmpty());
            const funkgui::Rect view = rowsOf(rig).viewRect();
            rig.host->wheel(view.x + 4.0f, view.centreY(), -0.01f);
            way.leave(*rig.frame);
            for (int i = 0; i < 100; ++i)
                rig.watch->tick(0.1f);
            way.come(*rig.frame);
            rig.host->tick(1);
            funkgui::Rect row, v;
            CHECK_MSG(rowsOf(rig).fieldRect(field, row, v), what + " left: " + path + " is not in view");
            const std::vector<double> before = values(rig);
            const float at = rowsOf(rig).scroll();
            rig.host->moveTo(v.centreX(), v.centreY());
            rig.host->wheel(v.centreX(), v.centreY(), 1.0f);
            CHECK_MSG(rowsOf(rig).scroll() == at, what + " left after ten seconds, and a notch over a value scrolled the list by " + std::to_string(rowsOf(rig).scroll() - at) + " px");
            CHECK_MSG(changed(rig, before) == path, what + " left after ten seconds, and a notch over " + path + " changed " + changed(rig, before));
            rest(rig);
        }
        return 0;
    }

    // The frame lays itself out again by itself (a bake begins, the limiter's bar comes, the window is another size): the list is the same
    // one, and its wheel does not wait. And a list left and come back to has its keyboard's row still (VER-E's two missing cases).
    // Fails under: listWaits without its `listSeen_`; its stand with no focus.
    BUILD_TEST(pageStandsSame, "build.page.stands.same")
    {
        for (const char* path : { "engine.bore", "engine.stroke", "engine.cylinders" })
        {
            open(rig);
            const funkgui::Rect v = stand(rig, rig.doc->find(path), 0.6f);
            CHECK(!v.isEmpty());
            rig.host->moveTo(v.centreX(), v.centreY());
            notch(rig, v, 1.0f);
            rig.host->resize(rig.frame->width() + 2, rig.frame->height());
            rig.host->tick(2);
            funkgui::Rect row, now;
            CHECK_MSG(rowsOf(rig).fieldRect(rig.doc->find(path), row, now) && now.contains({ v.centreX(), v.centreY() }), std::string(path) + " went from under the pointer: nothing is tried here");
            const std::vector<double> was = values(rig);
            notch(rig, v, 1.0f);
            CHECK_MSG(changed(rig, was) == path, std::string(path) + ": the frame laid out again, a notch changed " + changed(rig, was));
        }
        open(rig);
        CHECK(rig.frame->openInspectorValue("engine.bore") == tee::ui::AppFrame::Opened::typing);
        PRESS_KEYS(*rig.host, "escape");
        rest(rig);
        const int bore = rig.doc->find("engine.bore");
        CHECK(rowsOf(rig).focusedField() == bore);
        rig.frame->showInspectorPage(1);
        rig.host->tick(3);
        rig.frame->showInspectorPage(0);
        rig.host->tick(3);
        CHECK_MSG(rowsOf(rig).focusedField() == bore, "the page left and come back to: the keyboard's row is lost");
        return 0;
    }

    // A second drag at the same place drags the same row; and a step from the keys, a rest, a step: the same row, its focus kept.
    // Fails under: remakeInspectorKeepingPage without standAs; without the focus and the keys given back.
    BUILD_TEST(pageStandsHand, "build.page.stands.hand")
    {
        for (const char* path : { "engine.bore", "engine.stroke" })
        {
            open(rig);
            const int field = rig.doc->find(path);
            const funkgui::Rect v = stand(rig, field, 0.7f);
            CHECK(!v.isEmpty());
            for (const char* which : { "first", "second" })
            {
                const std::vector<double> was = values(rig);
                rig.host->drag(v.centreX(), v.centreY(), v.centreX() + 12.0f, v.centreY());
                rest(rig);
                CHECK_MSG(changed(rig, was) == path, std::string("the ") + which + " drag of " + path + " changed " + changed(rig, was));
            }
        }
        open(rig);
        CHECK(rig.frame->openInspectorValue("engine.bore") == tee::ui::AppFrame::Opened::typing);
        PRESS_KEYS(*rig.host, "escape");
        rest(rig);
        const int bore = rig.doc->find("engine.bore");
        CHECK(rowsOf(rig).focusedField() == bore);
        for (const char* which : { "first", "second", "third" })
        {
            const std::vector<double> was = values(rig);
            PRESS_KEYS(*rig.host, "right");
            rest(rig);
            CHECK_MSG(changed(rig, was) == "engine.bore", std::string("the ") + which + " step from the keys changed " + changed(rig, was));
            CHECK_MSG(rowsOf(rig).focusedField() == bore, std::string("after the ") + which + " step the focus is off Bore");
        }
        return 0;
    }
}
