// tests/ui/build/PageStandsTests.cpp: ENGINE's page is made again when the bore, the stroke, the cylinders or the layout move
// (Workspace::inspectorKey), half a second after a wheel's notch or as a control is let go, with the pointer where it was. It
// stood at its top then, its search, CHANGED and folds forgotten, and the next notch wrote to whatever row had come under the
// pointer (VER-E's find; IE-1). The rule: A NOTCH NEVER CHANGES A ROW THE HAND DID NOT GO TO.
#include "build/BuildKit.h"

#include <funkgui/widgets/Scroll.h>

#include <algorithm>
#include <cmath>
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

    void open(Rig& rig)
    {
        rig.reset();
        std::vector<std::string> notes;
        std::string error;
        CHECK_MSG(rig.build->loadFile(std::filesystem::path(TEE_UI_BUILDS_DIR) / "archetypes/twin-cam-roadster-18.json", tee::BuildPart::Whole, notes, error), error);
        rig.frame->show(rig.frame->find("engine"));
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
        rig.host->tick(20);   // the list stands still
        const funkgui::Rect view = rowsOf(rig).viewRect();
        return rowsOf(rig).fieldRect(field, row, value) && value.y >= view.y && value.bottom() <= view.bottom() ? value : funkgui::Rect{};
    }
    void notch(Rig& rig, const funkgui::Rect& at, float dy)
    {
        rig.host->wheel(at.centreX(), at.centreY(), dy);
        rig.host->tick(33);   // over half a second's rest: the burst is closed, the page made again
    }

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
            rig.host->tick(30);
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
                                  && std::any_of(rows.rows().begin(), rows.rows().end(), [](const auto& r) { return r.folded; }) == (setup == "a fold"),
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
    // by an undo from the keys: its page stays, and the list alone is another. Fails under: FieldInspector::wheel without its wheelWaits_; standAs, or
    // step's rebuild, without setting it; pointerAt without clearing it.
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
            rig.host->tick(40);
            funkgui::Rect v = stand(rig, field, 0.5f);
            CHECK(!v.isEmpty());
            notch(rig, v, 1.0f);
            CHECK(rig.doc->get(field) != rig.doc->info(field).def);
            rowsOf(rig).setChangedOnly(true);
            rig.host->tick(40);
            v = stand(rig, field, 0.5f);
            CHECK(!v.isEmpty());
            rig.host->moveTo(v.centreX(), v.centreY());
            if (std::string(path) == "engine.cylinders")
                notch(rig, v, -1.0f);
            else
            {
                PRESS_KEYS(*rig.host, "cmd+z");
                rig.host->tick(40);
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
    // search's keyboard, the action or `waits`.
    BUILD_TEST(pageStandsTyped, "build.page.stands.typed")
    {
        const auto another = [&] {
            const int stroke = rig.doc->find("engine.stroke");
            rig.doc->beginGesture();
            rig.doc->set(stroke, rig.doc->get(stroke) + 0.001);
            rig.doc->endGesture();
            rig.host->tick(40);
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
        rig.host->tick(40);
        notch(rig, stand(rig, trim, 0.5f), 1.0f);
        rowsOf(rig).setChangedOnly(true);
        rig.host->tick(40);
        const funkgui::Rect v = stand(rig, trim, 0.5f);
        CHECK(!v.isEmpty());
        rig.host->moveTo(v.centreX(), v.centreY());
        PRESS_KEYS(*rig.host, "cmd+z");
        rig.host->tick(40);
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
    // page's values in sight. Fails under: remakeInspectorKeepingPage, or the units' remake, without listWaits; listWaits without either of its two.
    BUILD_TEST(pageStandsOther, "build.page.stands.other")
    {
        struct Way { const char *workspace, *field, *page; };
        for (const auto& way : { Way{ "engine", "engine.custom", "BANK" }, Way{ "tune", "ecu.model", "KNOCK LIMIT" }, Way{ "engine", nullptr, nullptr } })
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
                }
                if (!first)
                    rig.host->moveTo(at.back().centreX(), at.back().centreY());
                if (way.page != nullptr)
                    PRESS_KEYS(*rig.host, "cmd+z");
                else
                    rig.units.choose(tee::ui::Quantity::length, (inches = !inches) ? "in" : "mm");
                rig.host->tick(3);
                CHECK_MSG(f.inspectorRows() != nullptr && (way.page == nullptr || f.inspectorTitle(f.inspectorPageIndex()) != way.page), what + " is there still");
            };
            away(true);
            for (const auto& r : rowsOf(rig).rows())
                if (funkgui::Rect row, value; r.field >= 0 && rowsOf(rig).fieldRect(r.field, row, value) && value.y >= rowsOf(rig).viewRect().y
                                              && value.bottom() <= rowsOf(rig).viewRect().bottom() && at.size() < 6)
                    at.push_back(value);
            CHECK_MSG(at.size() > 3, what + ": no values to try");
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
                // The pointer moves: it writes again.
                rig.host->moveTo(at.back().centreX() + 2.0f, at.back().centreY());
                rig.host->wheel(at.back().centreX() + 2.0f, at.back().centreY(), -1.0f);
                rig.host->tick(33);
                wrote += changed(rig, was).empty() ? 0 : 1;
                while (!changed(rig, was).empty() && rig.build->undo())
                    ;
                at.pop_back();
            }
            CHECK_MSG(wrote > 0, what + ": after a move " + std::to_string(wrote) + " wrote");
        }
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
                rig.host->tick(60);
                CHECK_MSG(changed(rig, was) == path, std::string("the ") + which + " drag of " + path + " changed " + changed(rig, was));
            }
        }
        open(rig);
        CHECK(rig.frame->openInspectorValue("engine.bore") == tee::ui::AppFrame::Opened::typing);
        PRESS_KEYS(*rig.host, "escape");
        rig.host->tick(30);
        const int bore = rig.doc->find("engine.bore");
        CHECK(rowsOf(rig).focusedField() == bore);
        for (const char* which : { "first", "second", "third" })
        {
            const std::vector<double> was = values(rig);
            PRESS_KEYS(*rig.host, "right");
            rig.host->tick(60);
            CHECK_MSG(changed(rig, was) == "engine.bore", std::string("the ") + which + " step from the keys changed " + changed(rig, was));
            CHECK_MSG(rowsOf(rig).focusedField() == bore, std::string("after the ") + which + " step the focus is off Bore");
        }
        return 0;
    }
}
