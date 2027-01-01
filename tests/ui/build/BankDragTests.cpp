// tests/ui/build/BankDragTests.cpp: a bank's angle or a crank pin dragged by hand (ui/views/engine/CrankTurn.h;
// docs/handoffs/ie3-bank-drag.md).
//
//   ui.build.bank.turn    every layout with banks, every bank and pin moved by a hand's uneven steps both ways and back: each cylinder's
//                         firing moves by as much and no more, in the simulator's own precision, and the fields come back
//   ui.build.bank.drag    through the frame: wheeled, dragged and typed, the revolution goes along, one step of undo; set to its default
//                         it does not, nor does one a person set move without the turn; the simulator fires as the page says
//   ui.build.bank.typed   every bank and pin of every layout with banks: dragged by the pointer, then the first number typed back:
//                         the revolutions as they were before the drag
//   ui.build.bank.card    the card over the drawing: a pin wheeled there carries too
//   ui.build.bank.table   the pins' own table: dragged, typed, stepped by a controller, the same
//   ui.build.bank.says    how far apart a crank by hand fires, over the fold; two all but together, in amber, and no shipped engine
#include "build/BuildKit.h"
#include "build/EngineRig.h"

#include "views/engine/CrankTurn.h"
#include "views/engine/EngineChoice.h"
#include "views/engine/EngineModel.h"
#include "views/engine/EngineSidebar.h"

#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

namespace
{
    using tee::test::build::Rig;
    namespace en = tee::ui::engine;

    bool load(Rig& rig, const std::string& file)
    {
        std::vector<std::string> warnings;
        std::string error;
        const bool ok = rig.build->loadFile(std::filesystem::path(TEE_UI_BUILDS_DIR) / file, tee::BuildPart::Whole, warnings, error);
        CHECK_MSG(ok, file + ": " + error);
        return ok;
    }
    std::string at(const char* base, int i) { return std::string(base) + "[" + std::to_string(i) + "]"; }
    double get(Rig& rig, const std::string& path) { return rig.doc->get(rig.doc->find(path)); }
    // Where cylinder c fires, as the simulator takes the fields.
    double fires(Rig& rig, int c)
    {
        const int b = static_cast<int>(get(rig, at("engine.bank", c)));
        return en::topCentre(get(rig, at("engine.bankAngle", b)), get(rig, at("engine.pin", c))) + 360.0 * get(rig, at("engine.fireRev", c));
    }
    double off(double a, double b)
    {
        const double d = std::fabs(std::remainder(a - b, 720.0));
        return d;
    }
    double least(Rig& rig, int n)
    {
        std::vector<double> f;
        for (int c = 0; c < n; ++c)
            f.push_back(fires(rig, c));
        std::sort(f.begin(), f.end());
        double g = f.front() + 720.0 - f.back();
        for (std::size_t i = 1; i < f.size(); ++i)
            g = std::min(g, f[i] - f[i - 1]);
        return g;
    }

    BUILD_TEST(bankTurnTest, "build.bank.turn")
    {
        if (!load(rig, "archetypes/v6-35-na.json"))
            return 0;
        tee::ui::FieldDoc& doc = *rig.doc;
        int steps = 0, over = 0, layouts = 0;
        for (const en::Choice& c : en::choices())
        {
            if (c.shape == en::Shape::row || c.shape == en::Shape::rotary)
                continue;
            ++layouts;
            CHECK(en::choose(doc, c));
            const std::string saved = rig.build->save();
            std::vector<double> first;
            for (int k = 0; k < c.count; ++k)
                first.push_back(fires(rig, k));
            const int banks = static_cast<int>(c.bankAngle.size());
            for (int d = 0; d < banks + c.count; ++d)
                for (const double way : { -1.0, 1.0 })
                {
                    const bool bank = d < banks;
                    const int who = bank ? d : d - banks, field = doc.find(at(bank ? "engine.bankAngle" : "engine.pin", who));
                    const double from = doc.get(field);
                    // out by steps no two alike, and back by the same, as a hand's pixels fall; ending where it began
                    std::vector<double> path;
                    for (double x = 0.37; x < 60.0; x *= 1.61)
                        path.push_back(from + way * x);
                    for (std::size_t i = path.size(); i-- > 1;)
                        path.push_back(path[i - 1]);
                    path.push_back(from);
                    for (const double to : path)
                    {
                        const double was = doc.get(field);
                        doc.set(field, to);   // (a pin stops at 0 and 360: what the document took is what moved)
                        en::carryRevolutions(doc, field, was);
                        ++steps;
                        const double moved = doc.get(field) - from;
                        for (int k = 0; k < c.count; ++k)
                        {
                            const bool with = bank ? c.bank[static_cast<std::size_t>(k)] == who : k == who;
                            const double wants = first[static_cast<std::size_t>(k)] + (with ? (bank ? moved : -moved) : 0.0);
                            CHECK_MSG(off(fires(rig, k), wants) < 0.001, std::string(en::shapeName(c.shape)) + " " + std::to_string(c.count) + " " + c.kind + ", " + doc.info(field).path + " moved by "
                                                                             + std::to_string(moved) + ": cylinder " + std::to_string(k + 1) + " fires at " + std::to_string(fires(rig, k)) + ", wants " + std::to_string(wants));
                        }
                    }
                    over += 1;
                    for (int k = 0; k < c.count; ++k)
                        CHECK_MSG(off(fires(rig, k), first[static_cast<std::size_t>(k)]) < 0.001, "back, cylinder " + std::to_string(k + 1) + " fires elsewhere");
                }
            CHECK(en::choose(doc, c));
        }
        // at the turn itself the simulator's own precision decides: a hair under 45 is 45 to it, and the cylinder stands at 0
        CHECK(en::topCentre(44.99999999, 45.0) == 0.0 && en::topCentre(44.99, 45.0) > 359.9);
        CHECK(en::carriedRevolution(44.0, 45.0, 1, 44.99999999, 45.0) == 0 && en::carriedRevolution(44.99999999, 45.0, 0, 44.0, 45.0) == 1);
        CHECK_MSG(layouts == 18, std::to_string(layouts) + " layouts with banks");
        std::printf("  %d layouts, %d drags, %d steps\n", layouts, over, steps);
        return 0;
    }

    BUILD_TEST(bankDragTest, "build.bank.drag")
    {
        if (!load(rig, "archetypes/v6-35-na.json"))
            return 0;
        tee::ui::FieldDoc& doc = *rig.doc;
        tee::ui::AppFrame& f = *rig.frame;
        CHECK(en::choose(doc, *en::kindsOf(en::Shape::vee, 8).front()));
        f.show(f.find("engine"));
        rig.host->tick(10);
        f.inspectorRows()->rows().fold("BY HAND", false);
        rig.host->tick(5);
        const char* angle = "engine.bankAngle[0]";
        const auto box = [&] {
            CHECK_MSG(f.openInspectorValue(angle) == tee::ui::AppFrame::Opened::typing, "the bank's angle does not open");
            PRESS_KEYS(*rig.host, "escape");
            rig.host->tick(40);
            const funkgui::Rect v = f.inspectorValueRect(angle);
            CHECK(!v.isEmpty());
            rig.host->moveTo(v.centreX(), v.centreY());
            return v;
        };
        const std::string saved = rig.build->save();
        const double was = get(rig, angle);
        // wheeled down a notch at a time
        funkgui::Rect v = box();
        const std::uint64_t step = rig.build->undoStep();
        rig.host->wheel(v.centreX(), v.centreY(), -1.0f);
        rig.host->tick(60);
        const double moved = get(rig, angle) - was;
        CHECK_MSG(moved < 0.0, "a notch down moved it by " + std::to_string(moved));
        CHECK_MSG(std::fabs(least(rig, 8) - (90.0 + moved)) < 0.01, "wheeled by " + std::to_string(moved) + ": two fire " + std::to_string(least(rig, 8)) + " apart");
        // the simulator, of the build as it is
        tee::test::build::PlayedEngine played(rig);
        CHECK_MSG(played.player != nullptr && played.follow(*rig.build, "the V8, a bank moved"), played.error);
        if (played.player)
        {
            played.run(8);
            std::vector<double> told;
            for (int c = 0; c < 8; ++c)
            {
                double x = std::nan("");
                CHECK_MSG(played.player->read("lay.fire[" + std::to_string(c) + "]", x, played.error), played.error);
                told.push_back(x);
            }
            std::sort(told.begin(), told.end());
            double g = told.front() + 720.0 - told.back();
            for (std::size_t i = 1; i < told.size(); ++i)
                g = std::min(g, told[i] - told[i - 1]);
            CHECK_MSG(std::fabs(g - (90.0 + moved)) < 0.01, "the simulator fires two " + std::to_string(g) + " apart");
        }
        CHECK(rig.build->undo());
        CHECK_MSG(rig.build->save() == saved && rig.build->undoStep() == step, "one undo does not bring the angle and the revolution back");
        rig.host->tick(5);
        // dragged through the turn and back past it, then let go: the same
        v = box();
        rig.host->press(v.centreX(), v.centreY());
        for (const float dx : { -3.0f, -9.0f, -20.0f, 6.0f, 14.0f, -11.0f })
        {
            rig.host->moveTo(v.centreX() + dx, v.centreY());
            rig.host->tick(1);
            const double by = get(rig, angle) - was;
            CHECK_MSG(std::fabs(least(rig, 8) - (90.0 - std::fabs(by))) < 0.01, "dragged by " + std::to_string(by) + ": two fire " + std::to_string(least(rig, 8)) + " apart");
        }
        rig.host->release();
        rig.host->tick(5);
        CHECK(get(rig, angle) < was && rig.build->undo() && rig.build->save() == saved);
        rig.host->tick(5);
        // typed: a hand on the row too
        CHECK(f.openInspectorValue(angle) == tee::ui::AppFrame::Opened::typing);
        PRESS_KEYS(*rig.host, "4,0,return");
        rig.host->tick(5);
        CHECK_MSG(std::fabs(get(rig, angle) - 40.0) < 1e-6 && std::fabs(least(rig, 8) - 85.0) < 0.01, "typed 40: two fire " + std::to_string(least(rig, 8)) + " apart");
        CHECK_MSG(rig.build->undo() && rig.build->save() == saved, "one undo does not take a typed number back");
        rig.host->tick(5);
        // dragged from 45 to 30, then 45 typed back: the V8 it was, to the byte, by the simulator's own firing too
        v = box();
        rig.host->press(v.centreX(), v.centreY());
        for (float dx = -1.0f; dx > -200.0f && get(rig, angle) > 30.0; dx -= 1.0f)
        {
            rig.host->moveTo(v.centreX() + dx, v.centreY());
            rig.host->tick(1);
        }
        rig.host->release();
        rig.host->tick(5);
        CHECK_MSG(was == 45.0 && get(rig, angle) <= 30.0 && get(rig, angle) > 25.0, "dragged to " + std::to_string(get(rig, angle)));
        CHECK(f.openInspectorValue(angle) == tee::ui::AppFrame::Opened::typing);
        PRESS_KEYS(*rig.host, "4,5,return");
        rig.host->tick(5);
        CHECK_MSG(rig.build->save() == saved, "45 typed back: two fire " + std::to_string(least(rig, 8)) + " apart");
        tee::test::build::PlayedEngine again(rig);
        CHECK_MSG(again.player != nullptr && again.follow(*rig.build, "the V8, 45 typed back"), again.error);
        if (again.player)
        {
            again.run(8);
            std::vector<double> told;
            for (int c = 0; c < 8; ++c)
            {
                double x = std::nan("");
                CHECK_MSG(again.player->read("lay.fire[" + std::to_string(c) + "]", x, again.error), again.error);
                told.push_back(x);
            }
            std::sort(told.begin(), told.end());
            for (std::size_t i = 0; i < told.size(); ++i)
                CHECK_MSG(std::fabs(told[i] - told[0] - 90.0 * static_cast<double>(i)) < 0.01, "the simulator fires " + std::to_string(told[i]));
        }
        rig.host->tick(5);
        std::vector<double> revs;
        // a revolution a person set stays theirs where no turn is crossed (up: none is)
        doc.set(doc.find("engine.fireRev[2]"), 1.0 - get(rig, "engine.fireRev[2]"));
        revs.clear();
        for (int c = 0; c < 16; ++c)
            revs.push_back(get(rig, at("engine.fireRev", c)));
        rig.host->tick(5);
        v = box();
        rig.host->wheel(v.centreX(), v.centreY(), 1.0f);
        rig.host->tick(60);
        CHECK(get(rig, angle) > was);
        for (int c = 0; c < 16; ++c)
            CHECK_MSG(get(rig, at("engine.fireRev", c)) == revs[static_cast<std::size_t>(c)], "cylinder " + std::to_string(c + 1) + "'s revolution moved with no turn crossed");
        // another field moved, a listed engine: nothing
        CHECK(load(rig, "boost/turbo-four.json"));
        const std::string listed = rig.build->save();
        en::carryRevolutions(doc, doc.find("engine.bankAngle[0]"), 10.0);
        en::carryRevolutions(doc, doc.find("engine.displacement"), 0.001);
        CHECK(rig.build->save() == listed);
        return 0;
    }

    BUILD_TEST(bankTypedTest, "build.bank.typed")
    {
        if (!load(rig, "archetypes/v6-35-na.json"))
            return 0;
        tee::ui::FieldDoc& doc = *rig.doc;
        tee::ui::AppFrame& f = *rig.frame;
        f.show(f.find("engine"));
        rig.host->tick(10);
        int tried = 0, carried = 0;
        for (const en::Choice& c : en::choices())
        {
            if (c.shape == en::Shape::row || c.shape == en::Shape::rotary)
                continue;
            CHECK(en::choose(doc, c));
            const int banks = static_cast<int>(c.bankAngle.size());
            for (int d = 0; d < banks + c.count; ++d)
                for (const float way : { -1.0f, 1.0f })
                {
                    const bool bank = d < banks;
                    const std::string path = at(bank ? "engine.bankAngle" : "engine.pin", bank ? d : d - banks);
                    const std::string what = std::string(en::shapeName(c.shape)) + " " + std::to_string(c.count) + " " + c.kind + ", " + path + (way < 0.0f ? " down" : " up");
                    f.select(bank ? std::string() : at("engine.cylinder", d - banks));
                    rig.host->tick(3);
                    if (bank)
                        f.inspectorRows()->rows().fold("BY HAND", false);
                    rig.host->tick(2);
                    CHECK_MSG(f.openInspectorValue(path) == tee::ui::AppFrame::Opened::typing, what + ": does not open");
                    PRESS_KEYS(*rig.host, "escape");
                    rig.host->tick(40);
                    std::vector<double> revs;
                    for (int k = 0; k < c.count; ++k)
                        revs.push_back(get(rig, at("engine.fireRev", k)));
                    const double was = get(rig, path);
                    const funkgui::Rect v = f.inspectorValueRect(path);
                    CHECK_MSG(!v.isEmpty(), what);
                    rig.host->press(v.centreX(), v.centreY());
                    rig.host->moveTo(v.centreX() + 12.0f * way, v.centreY(), 4);
                    rig.host->release();
                    rig.host->tick(5);
                    if (get(rig, path) == was)
                        continue;            // (a pin at 0 or 360 goes one way)
                    ++tried;
                    bool over = false;
                    for (int k = 0; k < c.count; ++k)
                        over = over || get(rig, at("engine.fireRev", k)) != revs[static_cast<std::size_t>(k)];
                    carried += over ? 1 : 0;
                    char text[32];
                    std::snprintf(text, sizeof text, "%.10g", was);
                    CHECK_MSG(f.openInspectorValue(path) == tee::ui::AppFrame::Opened::typing, what + ": does not open again");
                    TYPE_TEXT(*rig.host, text);
                    PRESS_KEYS(*rig.host, "return");
                    rig.host->tick(3);
                    CHECK_MSG(std::fabs(get(rig, path) - was) < 1e-6, what + ": typed " + text + ", is " + std::to_string(get(rig, path)));
                    for (int k = 0; k < c.count; ++k)
                        CHECK_MSG(get(rig, at("engine.fireRev", k)) == revs[static_cast<std::size_t>(k)], what + ", then " + text + " typed back: cylinder " + std::to_string(k + 1) + "'s revolution is another");
                }
        }
        std::printf("  %d drags typed back, %d of them over the turn\n", tried, carried);
        CHECK_MSG(carried > 40, std::to_string(carried) + " drags over the turn");
        return 0;
    }

    BUILD_TEST(bankCardTest, "build.bank.card")
    {
        if (!load(rig, "archetypes/v6-35-na.json"))
            return 0;
        tee::ui::AppFrame& f = *rig.frame;
        CHECK(en::choose(*rig.doc, *en::kindsOf(en::Shape::vee, 8).front()));
        f.show(f.find("engine"));
        rig.host->tick(10);
        // a cylinder of the drawing pressed, wherever it stands: its card
        const funkgui::Rect stage = f.stageRect();
        const std::string pre = "engine.cylinder[";
        for (float y = stage.y + 20.0f; y < stage.bottom() && !f.partCard().isOpen(); y += 24.0f)
            for (float x = stage.x + 20.0f; x < stage.right() && !f.partCard().isOpen(); x += 24.0f)
            {
                rig.host->moveTo(x, y);
                if (!f.selection().hovered().starts_with(pre))
                    continue;
                rig.host->click(x, y);
                rig.host->tick(30);
            }
        CHECK_MSG(f.partCard().isOpen() && f.selection().path().starts_with(pre), "no cylinder's card opens");
        const int k = std::atoi(f.selection().path().c_str() + pre.size()), pin = rig.doc->find(at("engine.pin", k));
        funkgui::Rect row, value;
        CHECK_MSG(f.partCardItem().fieldRect(pin, row, value), "the card has no pin");
        // to where a notch crosses the turn: its own bank's angle
        const double angle = get(rig, at("engine.bankAngle", static_cast<int>(get(rig, at("engine.bank", k)))));
        rig.doc->set(pin, angle < 0.0 ? angle + 360.0 : angle);
        CHECK(en::topCentre(angle, rig.doc->get(pin)) == 0.0);
        rig.host->tick(3);
        const double before = fires(rig, k), was = rig.doc->get(pin), rev = get(rig, at("engine.fireRev", k));
        rig.host->moveTo(value.centreX(), value.centreY());
        rig.host->wheel(value.centreX(), value.centreY(), 1.0f);
        rig.host->tick(60);
        const double moved = rig.doc->get(pin) - was;
        CHECK_MSG(moved > 0.0 && get(rig, at("engine.fireRev", k)) != rev && off(fires(rig, k), before - moved) < 0.001, "the card's pin moved by " + std::to_string(moved) + ": fires at " + std::to_string(fires(rig, k)) + ", was " + std::to_string(before));
        return 0;
    }

    // The pins' own table (CRANK PIN, a page of cells): dragged, typed and stepped by a controller, the revolution goes along as in a
    // row, one step of undo. Fails under: the frame giving the table no `moved`; the table writing past it.
    BUILD_TEST(bankTableTest, "build.bank.table")
    {
        if (!load(rig, "archetypes/v6-35-na.json"))
            return 0;
        using C = tee::ui::EditCommand;
        tee::ui::AppFrame& f = *rig.frame;
        CHECK(en::choose(*rig.doc, *en::kindsOf(en::Shape::vee, 8).front()));
        f.show(f.find("engine"));
        rig.host->tick(10);
        const int pin = rig.doc->find("engine.pin[0]");
        const double was = rig.doc->get(pin), rev = get(rig, "engine.fireRev[0]"), fired = fires(rig, 0);
        CHECK_MSG(en::topCentre(get(rig, at("engine.bankAngle", static_cast<int>(get(rig, "engine.bank[0]")))), was) == 0.0, "cylinder 1 does not stand at the turn");
        const std::string saved = rig.build->save();
        const auto table = [&]() -> tee::ui::MapEdit* {   // the table's page open, its first cell chosen
            rig.host->tick(3);
            if (f.inspectorRows() != nullptr)
            {
                f.inspectorRows()->rows().fold("BY HAND", false);
                rig.host->tick(3);
                CHECK(f.inspectorRows()->focusTable(pin) && f.edit(C::activate));
                rig.host->tick(3);
            }
            CHECK(f.inspectorRows() == nullptr && f.inspector() != nullptr);
            for (const auto& item : f.inspector()->items())
                if (auto* t = dynamic_cast<tee::ui::MapEdit*>(item.get()); t != nullptr && t->shown())
                    return t;
            return nullptr;
        };
        const auto carried = [&](const char* how) {
            const double moved = rig.doc->get(pin) - was;
            CHECK_MSG(moved > 0.0, std::string(how) + " moved the pin by " + std::to_string(moved));
            CHECK_MSG(get(rig, "engine.fireRev[0]") != rev && off(fires(rig, 0), fired - moved) < 0.001,
                      std::string(how) + ", by " + std::to_string(moved) + ": fires at " + std::to_string(fires(rig, 0)) + ", was " + std::to_string(fired));
            rig.host->tick(60);
            CHECK_MSG(rig.build->undo() && rig.build->save() == saved, std::string(how) + ": not one step of undo");
        };
        tee::ui::MapEdit* t = table();
        CHECK(t != nullptr);
        if (t == nullptr)
            return 0;
        const funkgui::Rect c = t->cellRect(0, 0);
        rig.host->drag(c.centreX(), c.centreY(), c.centreX(), c.centreY() - 6.0f, 3);
        carried("dragged");
        t = table();
        CHECK(t != nullptr && t->focusFirstCell() && f.edit(C::valueUp));
        carried("a controller's step");
        t = table();
        const funkgui::Rect c2 = t->cellRect(0, 0);
        rig.host->click(c2.centreX(), c2.centreY());
        TYPE_TEXT(*rig.host, "52\n");
        CHECK(std::fabs(rig.doc->get(pin) - 52.0) < 1e-6);
        carried("typed");
        return 0;
    }

    BUILD_TEST(bankSaysTest, "build.bank.says")
    {
        const auto page = [&] { return tee::ui::pages::outline(*rig.doc, en::sidebar(*rig.doc, rig.units, en::SidebarPart::layout)); };   // (what the block clicked shows)
        const auto beside = [&](const std::string& label) {
            for (const tee::ui::OutlineEntry& e : page())
                if (e.kind == tee::ui::OutlineEntry::Kind::result && e.text == label)
                    return e.value;
            return std::string();
        };
        const auto amber = [&] {
            for (const tee::ui::OutlineEntry& e : page())
                if (e.kind == tee::ui::OutlineEntry::Kind::note && e.text.starts_with("CYLINDERS "))
                    return e.text;
            return std::string();
        };
        if (!load(rig, "archetypes/v6-35-na.json"))
            return 0;
        tee::ui::FieldDoc& doc = *rig.doc;
        CHECK(en::choose(doc, *en::kindsOf(en::Shape::vee, 8).front()));
        CHECK_MSG(beside("Fires").empty() && amber().empty(), "a layout of the rows says " + beside("Fires") + amber());
        // moved as a hand moves it, then as a file might state it
        const int angle = doc.find("engine.bankAngle[0]");
        const double was = doc.get(angle);
        doc.set(angle, was - 5.0);
        CHECK_MSG(beside("Fires").starts_with("5 to "), beside("Fires"));
        CHECK_MSG(amber() == "CYLINDERS 1 AND 6 FIRE 5 DEG APART", amber());
        en::carryRevolutions(doc, angle, was);
        CHECK_MSG(beside("Fires") == "85, 90 and 95 deg apart" && amber().empty(), beside("Fires") + amber());
        // the least that is said and the first that is not; and the pair that is the last to fire and the first
        CHECK(en::choose(doc, *en::kindsOf(en::Shape::vee, 8).front()));
        for (const double close : { 19.0, 21.0 })
        {
            doc.set(angle, was - close);
            CHECK_MSG(std::fabs(least(rig, 8) - close) < 0.01 && amber().empty() == (close > 20.0), std::to_string(close) + " apart: " + amber());
        }
        CHECK(en::choose(doc, *en::kindsOf(en::Shape::vee, 8).front()));
        int last = 0;
        for (int c = 1; c < 8; ++c)
            last = fires(rig, c) > fires(rig, last) ? c : last;
        const double to = get(rig, at("engine.bankAngle", static_cast<int>(get(rig, at("engine.bank", last))))) + 5.0;   // its top centre at 355
        doc.set(doc.find(at("engine.pin", last)), to < 0.0 ? to + 360.0 : to);
        doc.set(doc.find(at("engine.fireRev", last)), 1.0);
        CHECK(fires(rig, 0) == 0.0 && std::fabs(fires(rig, last) - 715.0) < 0.01);
        CHECK_MSG(amber() == "CYLINDERS 1 AND " + std::to_string(last + 1) + " FIRE 5 DEG APART", "the last and the first: " + amber());
        // no shipped engine that runs is said to
        int hand = 0;
        for (const auto& e : std::filesystem::recursive_directory_iterator(TEE_UI_BUILDS_DIR))
        {
            std::vector<std::string> w;
            std::string error;
            if (e.path().extension() != ".json" || e.path().parent_path().string().find("/combo") != std::string::npos || !rig.build->loadFile(e.path(), tee::BuildPart::Whole, w, error))
                continue;
            CHECK_MSG(amber().empty(), e.path().filename().string() + ": " + amber());
            const std::string said = beside("Layout");
            CHECK_MSG(beside("Fires").empty() != (said.starts_with("By hand") && said != "By hand, refused"), e.path().filename().string() + ": " + said + ", fires " + beside("Fires"));
            if (!beside("Fires").empty())
            {
                ++hand;
                std::printf("  %s: %s, %s\n", e.path().filename().string().c_str(), said.c_str(), beside("Fires").c_str());
            }
        }
        CHECK_MSG(hand >= 5, std::to_string(hand));
        return 0;
    }
}
