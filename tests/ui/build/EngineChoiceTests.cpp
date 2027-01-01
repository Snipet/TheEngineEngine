// tests/ui/build/EngineChoiceTests.cpp: ENGINE's layout as rows (ui/views/engine/EngineChoice.h; docs/handoffs/ie3-engine-layout.md).
//
//   ui.build.engine.choice          every choice picked on four builds: the engine the simulator runs is the one the page
//                                   names, each cylinder as it was, no join of the headers left from before; one step, undone
//   ui.build.engine.choice.files    every shipped build with a crank of its own read as its choice, but the six set by hand;
//                                   the choice that runs pressed again writes nothing
//   ui.build.engine.choice.combo    the combo builds left out of that walk, their path written as any platform writes it
//   ui.build.engine.choice.running  picked on an engine that runs: it runs on, as the one named
//   ui.build.engine.choice.folded   the rows under LAYOUT, folded at first; what is chosen said over it, in sight
//   ui.build.engine.choice.says     each cylinder's place along the crank, the count a shape takes, what the buttons and a refusal say
//   ui.build.engine.choice.hand     BY HAND through the frame: opened, nothing written; a crank that cannot run names the one
//                                   that does, on the line and in the rows
#include "build/BuildKit.h"
#include "build/EngineRig.h"
#include "build/ShippedBuilds.h"

#include "views/engine/EngineChoice.h"
#include "views/engine/EngineModel.h"
#include "views/engine/EngineOf.h"
#include "views/engine/EngineSidebar.h"

#include <algorithm>
#include <cmath>
#include <map>
#include <set>
#include <string>
#include <tuple>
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
    std::string idOf(const en::Choice& c)
    {
        return std::string(en::shapeName(c.shape)) + " " + std::to_string(c.count) + (*c.kind != 0 ? std::string(" ") + c.kind : std::string());
    }
    // The page's rows: the value beside a label, and the lit button of a row ("" : none).
    std::string beside(const tee::ui::Outline& page, const std::string& label)
    {
        for (const tee::ui::OutlineEntry& e : page)
            if (e.kind == tee::ui::OutlineEntry::Kind::result && e.text == label)
                return e.value;
        return {};
    }
    std::string lit(const tee::ui::Outline& page, const std::string& row)
    {
        std::string out;
        for (const tee::ui::OutlineEntry& e : page)
            if (e.kind == tee::ui::OutlineEntry::Kind::action && e.lit && e.value.starts_with(row + "."))
                out += e.text + ";";
        return out;
    }
    tee::ui::Outline pageOf(Rig& rig) { return tee::ui::pages::outline(*rig.doc, en::sidebar(*rig.doc, rig.units)); }

    // The three rows pressed as a person would, from whatever is there.
    bool press(tee::ui::FieldDoc& doc, const en::Choice& c, std::string& why)
    {
        const std::vector<const en::Choice*> kinds = en::kindsOf(c.shape, c.count);
        const auto kind = std::find(kinds.begin(), kinds.end(), &c) - kinds.begin();
        return en::chooseById(doc, "shape." + std::to_string(static_cast<int>(c.shape)), &why)
               && en::chooseById(doc, "count." + std::to_string(c.count), &why)
               && en::chooseById(doc, "kind." + std::to_string(kind), &why);
    }

    BUILD_TEST(engineChoiceTest, "build.engine.choice")
    {
        CHECK_MSG(en::choices().size() == 31, std::to_string(en::choices().size()));
        tee::test::build::PlayedEngine played(rig);
        CHECK_MSG(played.player != nullptr, played.error);
        if (!played.player)
            return 0;
        const auto read = [&](const char* path) {
            double v = std::nan("");
            CHECK_MSG(played.player->read(path, v, played.error), std::string(path) + ": " + played.error);
            return v;
        };
        // an own engine, a listed one, one whose headers' joins are its six cylinders', and a rotary
        for (const char* file : { "archetypes/v6-35-na.json", "boost/turbo-four.json", "archetypes/straight-six-twin-turbo-30.json", "archetypes/rotary-twin-13.json" })
        {
            if (!load(rig, file))
                continue;
            tee::ui::FieldDoc& doc = *rig.doc;
            const std::string saved = rig.build->save();
            const double each = en::sizeOf(doc).swept;
            const bool listed = en::chosenOf(doc).listed;
            played.player->reset();
            CHECK_MSG(played.follow(*rig.build, file), std::string(file) + ": " + played.error);
            played.run(8);
            const double redline = read("ecu.redRpm");
            for (const en::Choice& c : en::choices())
            {
                const std::string what = std::string(file) + " to " + idOf(c);
                const bool already = en::chosenOf(doc).choice == &c;
                std::string why;
                CHECK_MSG(en::choose(doc, c, &why), what + ": " + why);
                played.player->reset();   // (from rest: the running one is below)
                CHECK_MSG(played.follow(*rig.build, what), what + ": " + played.error);
                played.run(8);
                const en::Chosen now = en::chosenOf(doc);
                const tee::EngineNamed named = en::engineOf(doc);
                const bool rotary = c.shape == en::Shape::rotary;
                CHECK_MSG(read("layoutRefused") == 0.0 && !now.refused, what + ": refused");
                CHECK_MSG(now.choice == &c, what + ": read as " + (now.choice != nullptr ? idOf(*now.choice) : std::string("by hand")));
                CHECK_MSG(named.count == c.count && read("lay.n") == named.chambers, what + ": " + std::to_string(read("lay.n")) + " run, " + named.name);
                CHECK_MSG(std::fabs(en::sizeOf(doc).swept - each) < 1e-4 * each, what + ": a cylinder of " + std::to_string(en::sizeOf(doc).swept * 1e6) + " cc");
                if (!rotary)
                    CHECK_MSG(std::fabs(read("vTotal") - c.count * each) < 1e-3 * c.count * each, what + ": " + std::to_string(read("vTotal") * 1000.0) + " L run");
                CHECK_MSG(static_cast<int>(doc.get(doc.find("engine.layout"))) == c.listed, what + ": the list's " + std::to_string(doc.get(doc.find("engine.layout"))));
                if (listed)   // (the list's redline is its layout's: the one it had, kept)
                    CHECK_MSG(std::fabs(read("ecu.redRpm") - redline) < 1.0, what + ": the redline " + std::to_string(redline) + " to " + std::to_string(read("ecu.redRpm")));
                const tee::ui::Outline page = pageOf(rig);
                CHECK_MSG(beside(page, "Runs").starts_with(named.name + ", "), what + ": " + beside(page, "Runs"));
                CHECK_MSG(lit(page, "shape") == std::string(en::shapeName(c.shape)) + ";" && lit(page, "count") == std::to_string(c.count) + ";",
                          what + ": lit " + lit(page, "shape") + lit(page, "count"));
                CHECK_MSG(lit(page, "kind") == (*c.kind != 0 ? std::string(c.kind) + ";" : std::string()), what + ": lit " + lit(page, "kind"));
                for (int p = 0; doc.find("exhaust.primaryTo[" + std::to_string(p) + "]") >= 0 && !already; ++p)
                    CHECK_MSG(doc.get(doc.find("exhaust.primaryTo[" + std::to_string(p) + "]")) == -2.0, what + ": a primary's join left");
                if (!already)
                    CHECK_MSG(rig.build->undo(), what + ": no step");
                CHECK_MSG(rig.build->save() == saved, what + ": not one step");
            }
            // and by the rows, one after another, from choice to choice
            for (const en::Choice& c : en::choices())
            {
                std::string why;
                CHECK_MSG(press(doc, c, why) && en::chosenOf(doc).choice == &c, std::string(file) + ": the rows to " + idOf(c) + ": " + why);
                CHECK_MSG(std::fabs(en::sizeOf(doc).swept - each) < 1e-3 * each, std::string(file) + ": the rows to " + idOf(c) + ": the cylinder moved");
            }
        }
        // a V6 made a rotary, its chamber then set, and a V6 again: cylinders of that chamber's size, of the shape they had
        if (load(rig, "archetypes/v6-35-na.json"))
        {
            tee::ui::FieldDoc& doc = *rig.doc;
            const double over = doc.get(doc.find("engine.bore")) / doc.get(doc.find("engine.stroke"));
            CHECK(en::choose(doc, *en::kindsOf(en::Shape::rotary, 2).front()));
            doc.set(doc.find("engine.displacement"), 0.0013);
            doc.set(doc.find("engine.boreStroke"), 0.8);   // (the dial's ratio, which nothing here is sized by)
            CHECK(en::choose(doc, *en::kindsOf(en::Shape::vee, 6).front()));
            const en::EngineSize now = en::sizeOf(doc);
            CHECK_MSG(now.byBoreStroke && std::fabs(now.swept - 0.00065) < 1e-7 && std::fabs(now.bore / now.stroke - over) < 1e-3,
                      "a rotary's 650 cc back in a V6: " + std::to_string(now.swept * 1e6) + " cc, " + std::to_string(now.bore / now.stroke));
        }
        // a rotary whose Cycle says two-stroke, which none reads (VER-G's find): a piston layout picked on it is the one pressed, not a two-stroke
        const auto runsAsPressed = [&](const std::string& from) {
            tee::ui::FieldDoc& doc = *rig.doc;
            CHECK_MSG(doc.get(doc.find("engine.cycle")) == 1.0 && !en::twoStrokeRuns(doc), from + " does not run as a four-stroke with the cycle of a two-stroke: nothing is tried here");
            const std::string saved = rig.build->save();
            std::string why;
            CHECK_MSG(en::chooseById(doc, "shape.1", &why) && en::choose(doc, *en::kindsOf(en::Shape::vee, 6).front(), &why), from + ": " + why);
            played.player->reset();
            CHECK_MSG(played.follow(*rig.build, from), from + ": " + played.error);
            played.run(8);
            CHECK_MSG(!en::twoStrokeRuns(doc) && en::engineOf(doc).name == "V6" && read("lay.n") == 6.0,
                      from + ", V and 6 pressed: " + en::engineOf(doc).name + ", " + std::to_string(read("lay.n")) + " cylinders run");
            CHECK_MSG(rig.build->undo() && (rig.build->save() == saved || (rig.build->undo() && rig.build->save() == saved)), from + ": undo left something");
        };
        if (load(rig, "engines/two-stroke-road-twin.json"))
        {
            rig.doc->set(rig.doc->find("engine.rotors"), 2.0);
            runsAsPressed("a two-stroke twin given two rotors by hand");
        }
        if (load(rig, "combo/findings/x025-two-stroke-rotary-silent.json"))
            runsAsPressed("x025");
        if (load(rig, "boost/turbo-four.json"))   // (a listed engine reads no Cycle either)
        {
            rig.doc->set(rig.doc->find("engine.cycle"), 1.0);
            runsAsPressed("a listed four");
        }
        // the headers' other two: the sides a build states, and where its collectors join, go back to the layout's with the primaries
        if (load(rig, "archetypes/v6-35-na.json"))
        {
            tee::ui::FieldDoc& doc = *rig.doc;
            const int sides = doc.find("exhaust.sides"), joins = doc.find("exhaust.collectorTo[1]"), length = doc.find("exhaust.colLen[0]");
            CHECK(sides >= 0 && joins >= 0 && length >= 0);
            doc.set(sides, 2.0);
            doc.set(joins, 3.0);
            doc.set(length, 0.4);
            CHECK(en::choose(doc, *en::kindsOf(en::Shape::row, 4).front()));
            CHECK_MSG(doc.get(sides) == 0.0, "a pick leaves the sides " + std::to_string(doc.get(sides)));
            CHECK_MSG(doc.get(joins) == -1.0, "a pick leaves a collector's join " + std::to_string(doc.get(joins)));
            CHECK_MSG(std::fabs(doc.get(length) - 0.4) < 1e-9, "a pick moves a collector's length");
        }
        // each of the list's seventeen is a choice; a count in no row, a shape there is not: nothing
        if (load(rig, "boost/turbo-four.json"))
        {
            tee::ui::FieldDoc& doc = *rig.doc;
            for (int k = 0; k < en::kPresetCount; ++k)
            {
                doc.set(doc.find("engine.layout"), k);
                CHECK_MSG(en::chosenOf(doc).choice != nullptr, std::string(en::presetName(k)) + " is no choice");
            }
            const std::string saved = rig.build->save();
            CHECK(!en::chooseById(doc, "count.5") && !en::chooseById(doc, "shape.7") && !en::chooseById(doc, "kind.9") && rig.build->save() == saved);
        }
        return 0;
    }

    // The layout's rows stand under LAYOUT, which starts folded (the owner's word, 31 Dec: "Fold under LAYOUT"): at the first start and
    // on a build opened from a file. Opened, or another heading folded, it stays so while the page is made again, by a pick and by an
    // opening alike; another workspace and back begins the list anew, for every heading. What is chosen is read without it: the line over
    // it is another for each of the 31, and is in sight in the smallest window. Fails under: the heading not folded; the rows left under
    // THE ENGINE; the kind not said beside the name; the hand's line under the fold.
    BUILD_TEST(engineChoiceFoldedTest, "build.engine.choice.folded")
    {
        using Row = tee::ui::FieldInspector::Row;
        tee::ui::FieldDoc& doc = *rig.doc;
        tee::ui::AppFrame& f = *rig.frame;
        const auto list = [&]() -> tee::ui::FieldInspector& { return f.inspectorRows()->rows(); };
        const auto entry = [&](const Row& r) { return list().outline()[static_cast<std::size_t>(r.entry)]; };
        const auto folded = [&](const std::string& heading) {
            for (const Row& r : list().rows())
                if (r.kind == Row::Kind::heading && list().sections().size() > 0 && entry(r).text == heading)
                    return r.folded;
            CHECK_MSG(false, "no heading " + heading);
            return false;
        };
        const auto buttons = [&] {   // the rows' own, laid out
            const std::vector<Row>& rows = list().rows();
            return std::count_if(rows.begin(), rows.end(), [&](const Row& r) { return r.kind == Row::Kind::action && entry(r).value.starts_with("shape."); });
        };
        f.show(f.find("engine"));
        f.selection().clear();
        rig.host->tick(5);
        CHECK_MSG(folded("LAYOUT") && buttons() == 0, "LAYOUT is open at the first start");
        if (!load(rig, "archetypes/v6-35-na.json"))
            return 0;
        rig.host->tick(5);
        CHECK_MSG(folded("LAYOUT") && buttons() == 0, "LAYOUT is open on a build opened");
        list().fold("LAYOUT", false);
        list().fold("SIZE", true);
        CHECK(f.inspectorAction("count.8"));
        rig.host->tick(5);
        CHECK_MSG(!folded("LAYOUT") && buttons() == 1 && folded("SIZE"), "a pick folded the rows under the hand");
        CHECK(load(rig, "boost/turbo-four.json"));
        rig.host->tick(5);
        CHECK_MSG(!folded("LAYOUT") && folded("SIZE"), "an opening keeps one heading and not the other");
        f.edit(tee::ui::EditCommand::workspaceNext, false);
        rig.host->tick(5);
        f.edit(tee::ui::EditCommand::workspacePrev, false);
        rig.host->tick(5);
        CHECK_MSG(folded("LAYOUT") && !folded("SIZE"), "another workspace and back begins one heading anew and not the other");
        // what is chosen, folded: said, in sight, and no two alike
        rig.host->resize(1100, 700);
        CHECK(load(rig, "archetypes/v6-35-na.json"));
        std::set<std::string> said;
        for (const en::Choice& c : en::choices())
        {
            CHECK(en::choose(doc, c));
            rig.host->tick(3);
            const std::string words = beside(pageOf(rig), "Runs"), name = words.substr(0, words.rfind(','));
            said.insert(name);
            bool seen = false;
            for (std::size_t i = 0; i < list().rows().size(); ++i)
                if (const Row& r = list().rows()[i]; r.kind == Row::Kind::result && entry(r).text == "Runs" && entry(r).value == words)
                {
                    const funkgui::Rect at = list().rowRect(static_cast<int>(i)), view = list().viewRect();
                    seen = at.y >= view.y && at.bottom() <= view.bottom();
                }
            CHECK_MSG(seen && folded("LAYOUT"), idOf(c) + ": \"" + words + "\" is not in sight");
            std::printf("%s%s", c.count == 1 ? "  " : "; ", name.c_str());
        }
        std::printf("\n");
        CHECK_MSG(said.size() == en::choices().size(), std::to_string(said.size()) + " names for " + std::to_string(en::choices().size()) + " choices");
        // a crank by hand: said over the fold too
        CHECK(en::choose(doc, *en::kindsOf(en::Shape::vee, 6).front()));
        doc.set(doc.find("engine.bankAngle[1]"), 40.0);
        rig.host->tick(5);
        CHECK(folded("LAYOUT"));
        CHECK_MSG(std::any_of(list().rows().begin(), list().rows().end(), [&](const Row& r) { return r.kind == Row::Kind::result && entry(r).value == "By hand, from V6"; }), "\"By hand\" is under the fold");
        return 0;
    }

    // What no case held (VER-G's breaks of 31 Dec). Fails under: the place along the crank not written; a shape's nearest count the
    // smaller of two as near; the buttons' help silent of the cylinder or of the headers; the refusal's words lost.
    BUILD_TEST(engineChoiceSaysTest, "build.engine.choice.says")
    {
        tee::ui::FieldDoc& doc = *rig.doc;
        const auto at = [&](const std::string& path, int k) { return doc.get(doc.find(path + "[" + std::to_string(k) + "]")); };
        if (!load(rig, "archetypes/v6-35-na.json"))
            return 0;
        // each cylinder stands along the crank where the choice has it, and nothing of a longer engine is left behind
        for (const en::Choice& c : en::choices())
        {
            CHECK(en::choose(doc, c));
            for (int k = 0; k < en::kMaxCyl; ++k)
            {
                const double wants = k < c.count ? c.place[static_cast<std::size_t>(k)] : 0.0;
                CHECK_MSG(std::fabs(at("engine.place", k) - wants) < 1e-6, idOf(c) + ": cylinder " + std::to_string(k + 1) + " stands at " + std::to_string(at("engine.place", k)));
            }
        }
        // a shape pressed takes the count there is, else the nearest, the larger of two as near
        for (const auto& [from, count, to, wants] : { std::tuple{ en::Shape::row, 5, en::Shape::vee, 6 }, { en::Shape::row, 3, en::Shape::flat, 4 },
                                                      { en::Shape::row, 6, en::Shape::vee, 6 }, { en::Shape::vee, 16, en::Shape::row, 8 } })
        {
            CHECK(en::choose(doc, *en::kindsOf(from, count).front()));
            CHECK(en::chooseById(doc, "shape." + std::to_string(static_cast<int>(to))));
            const en::Chosen now = en::chosenOf(doc);
            CHECK_MSG(now.shape == to && now.count == wants, std::string(en::shapeName(from)) + " " + std::to_string(count) + " to " + en::shapeName(to) + ": " + std::to_string(now.count));
        }
        // every button of the rows says what a press does beside another layout
        int buttons = 0;
        for (const tee::ui::OutlineEntry& e : pageOf(rig))
            if (e.kind == tee::ui::OutlineEntry::Kind::action && (e.value.starts_with("shape.") || e.value.starts_with("count.") || e.value.starts_with("kind.")))
            {
                ++buttons;
                CHECK_MSG(e.help.find("Each cylinder keeps its size") != std::string::npos && e.help.find("headers go back to the layout's") != std::string::npos, e.value + ": " + e.help);
            }
        CHECK_MSG(buttons >= 12, std::to_string(buttons) + " buttons");
        // why a crank set by hand does not run, and what does
        const auto says = [&] {
            std::string all;
            for (const tee::ui::OutlineEntry& e : pageOf(rig))
                if (e.kind == tee::ui::OutlineEntry::Kind::result && e.text.empty())
                    all += e.value + " ";
            return all;
        };
        CHECK(en::choose(doc, *en::kindsOf(en::Shape::vee, 6).front()));
        doc.set(doc.find("engine.cylinders"), 8.0);
        CHECK_MSG(says().find("The 8 cylinders set here cannot run: two of them fire together. The V6 runs.") != std::string::npos, says());
        return 0;
    }

    BUILD_TEST(engineChoiceFilesTest, "build.engine.choice.files")
    {
        // the cranks set by hand, and what the page says of each: from a listed layout only where that stands and counts as what runs
        // does (VER-G's find: a triple was called "from V8 crossplane", the list's setting it never had to do with)
        const std::map<std::string, std::string> hand{ { "bike-v4-bigbang.json", "By hand" }, { "ref-14-v10-72.json", "By hand, from V10" },
                                                       { "triple-tplane.json", "By hand" }, { "v4-65.json", "By hand" }, { "v6-90-common.json", "By hand" } };
        int own = 0;
        std::set<const en::Choice*> seen;
        std::vector<std::filesystem::path> files;
        for (const auto& e : std::filesystem::recursive_directory_iterator(TEE_UI_BUILDS_DIR))
            if (tee::test::build::shippedBuild(e.path(), TEE_UI_BUILDS_DIR))
                files.push_back(e.path());
        std::sort(files.begin(), files.end());
        for (const auto& file : files)
        {
            std::vector<std::string> warnings;
            std::string error;
            if (!rig.build->loadFile(file, tee::BuildPart::Whole, warnings, error))
                continue;
            tee::ui::FieldDoc& doc = *rig.doc;
            const std::string name = file.filename().string(), saved = rig.build->save();
            const en::Chosen now = en::chosenOf(doc);
            CHECK_MSG(!now.refused && now.known, name);
            const tee::ui::Outline page = pageOf(rig);
            CHECK_MSG(beside(page, "Runs").starts_with(en::engineOf(doc).name + ", "), name + ": " + beside(page, "Runs"));
            if (!now.offered)   // a two-stroke: its own count, and no row
            {
                CHECK_MSG(lit(page, "shape").empty() && en::twoStrokeRuns(doc), name);
                continue;
            }
            own += now.listed ? 0 : 1;
            CHECK_MSG((now.choice == nullptr) == hand.contains(name), name + (now.choice != nullptr ? ": read as " + idOf(*now.choice) : std::string(": by hand")));
            CHECK_MSG(beside(page, "Layout") == (hand.contains(name) ? hand.at(name) : std::string()), name + ": " + beside(page, "Layout"));
            if (now.choice == nullptr)
                continue;
            seen.insert(now.choice);
            const std::uint64_t step = rig.build->undoStep();
            std::string why;
            CHECK_MSG(press(doc, *now.choice, why) && rig.build->undoStep() == step && rig.build->save() == saved, name + ": its own choice pressed wrote");
        }
        std::printf("  %d builds with a crank of their own, all but %zu a choice; %zu choices seen\n", own, hand.size(), seen.size());
        CHECK(own > 90);
        CHECK_MSG(seen.size() == en::choices().size(), std::to_string(seen.size()));
        return 0;
    }

    // The same walk on the three platforms: Windows writes the path with backslashes (its run of 1 Jan took in twelve builds more, four
    // of them kept for a crank that cannot run). Fails under: a search for "/combo" alone.
    BUILD_TEST(engineChoiceComboTest, "build.engine.choice.combo")
    {
        for (const char* path : { "combo/findings/x001-custom-defaults.json", "combo\\findings\\x001-custom-defaults.json", "combo/pack/a.json", "combo\\pack\\a.json",
                                  "D:\\a\\content\\builds\\combo\\findings\\a.json", "/a/content/builds/combo/a.json", "combo\\findings/a.json" })
            CHECK_MSG(tee::test::build::ofCombo(path), path);
        for (const char* path : { "first.json", "archetypes/v6-35-na.json", "archetypes\\v6-35-na.json", "cars\\combo.json", "cars/combo.json", "cars\\combo-drive.json", "my-combo/a.json" })
            CHECK_MSG(!tee::test::build::ofCombo(path), path);
        const std::filesystem::path builds(TEE_UI_BUILDS_DIR);
        int walked = 0, combo = 0;
        for (const auto& e : std::filesystem::recursive_directory_iterator(builds))
            if (e.path().extension() == ".json")
            {
                // by the folder's own name, no text searched
                const auto under = e.path().lexically_relative(builds);
                const bool its = !under.empty() && *under.begin() == "combo" && under.has_parent_path();
                CHECK_MSG(!under.empty(), e.path().string() + " is not under the builds");
                CHECK_MSG(tee::test::build::shippedBuild(e.path(), builds) != its, e.path().string());
                walked += its ? 0 : 1;
                combo += its ? 1 : 0;
            }
        std::printf("  %d shipped builds, %d combo builds left out\n", walked, combo);
        CHECK(walked > 200 && combo > 20);
        return 0;
    }

    BUILD_TEST(engineChoiceRunningTest, "build.engine.choice.running")
    {
        tee::test::build::PlayedEngine played(rig);
        if (!load(rig, "archetypes/v6-35-na.json"))
            return 0;
        CHECK_MSG(played.player != nullptr && played.start(*rig.build, "the V6"), played.error);
        double v = 0.0;
        const auto read = [&](const char* path) {
            CHECK_MSG(played.player->read(path, v, played.error), std::string(path) + ": " + played.error);
            return v;
        };
        CHECK_MSG(read("tel.engine.speed") > 42.0, "the V6 does not idle: " + std::to_string(v));
        // four, then the shapes and counts either side of it
        for (const auto& [shape, count] : { std::pair{ en::Shape::vee, 8 }, { en::Shape::row, 4 }, { en::Shape::vee, 16 }, { en::Shape::row, 1 },
                                            { en::Shape::rotary, 2 }, { en::Shape::vee, 6 } })
        {
            const en::Choice& c = *en::kindsOf(shape, count).front();
            std::string why;
            CHECK_MSG(en::choose(*rig.doc, c, &why) && played.follow(*rig.build, idOf(c)), idOf(c) + ": " + why + played.error);
            played.run(375);   // two seconds
            CHECK_MSG(read("tel.engine.speed") > 42.0, idOf(c) + ": stopped, " + std::to_string(v) + " rad/s");
            CHECK_MSG(read("lay.n") == en::engineOf(*rig.doc).chambers && read("layoutRefused") == 0.0, idOf(c) + ": another engine runs");
        }
        return 0;
    }

    BUILD_TEST(engineChoiceHandTest, "build.engine.choice.hand")
    {
        if (!load(rig, "archetypes/v6-35-na.json"))
            return 0;
        tee::ui::FieldDoc& doc = *rig.doc;
        tee::ui::AppFrame& f = *rig.frame;
        f.show(f.find("engine"));
        f.selection().clear();
        rig.host->tick(5);
        const auto page = [&] { return f.workspace(f.shown()).inspectorOutline(); };
        const auto list = [&]() -> tee::ui::FieldInspector& { return f.inspectorRows()->rows(); };
        const auto shows = [&](const char* path) {   // a row of its own, laid out
            const std::vector<tee::ui::FieldInspector::Row>& rows = list().rows();
            return std::any_of(rows.begin(), rows.end(), [&](const auto& r) { return r.field == doc.find(path); });
        };
        const auto tables = [&] {
            const std::vector<tee::ui::FieldInspector::Row>& rows = list().rows();
            return std::count_if(rows.begin(), rows.end(), [](const auto& r) { return r.kind == tee::ui::FieldInspector::Row::Kind::table; });
        };
        const std::string saved = rig.build->save();
        const std::uint64_t step = rig.build->undoStep();
        CHECK_MSG(!shows("engine.cylinders") && !shows("engine.layout") && tables() == 0, "BY HAND is open at first");
        // a search finds what is under it, as rows and not as words
        const std::initializer_list<std::pair<const char*, const char*>> found{ { "cylinders", "engine.cylinders" }, { "layout", "engine.layout" }, { "bank angle", "engine.bankAngle[0]" } };
        for (const auto& [typed, path] : found)
        {
            list().setFilter(typed);
            rig.host->tick(2);
            CHECK_MSG(shows(path), std::string("a search for ") + typed + " finds no row of " + path);
        }
        list().setFilter("pin");
        CHECK_MSG(tables() == 1, "a search for pin finds no table of the pins");
        list().setFilter({});
        CHECK_MSG(!shows("engine.cylinders"), "BY HAND is open after a search");
        list().fold("BY HAND", false);
        rig.host->tick(5);
        CHECK_MSG(shows("engine.cylinders") && shows("engine.layout") && tables() == 4, "BY HAND opened shows no crank");
        CHECK_MSG(rig.build->save() == saved && rig.build->undoStep() == step, "opening BY HAND wrote");
        // a table under it, opened from its row and left: the list as it was, BY HAND open
        const int pins = doc.find("engine.pin[0]");
        CHECK(f.giveInspectorKeys() && f.inspectorRows()->focusTable(pins) && f.edit(tee::ui::EditCommand::activate) && f.inspectorRows() == nullptr);
        rig.host->tick(5);
        CHECK(f.edit(tee::ui::EditCommand::back) && f.inspectorRows() != nullptr);
        rig.host->tick(5);
        CHECK_MSG(f.inspectorRows() != nullptr && shows("engine.cylinders") && tables() == 4, "back from a table, BY HAND is folded");
        const auto key = [&] { return f.workspace(f.shown()).inspectorKey(); };   // (the frame makes the page again when it moves)
        // eight cylinders on six pins: two fire together, and the V6 runs
        doc.set(doc.find("engine.cylinders"), 8.0);
        rig.host->tick(5);
        CHECK(en::chosenOf(doc).refused);
        CHECK_MSG(beside(page(), "Runs").starts_with("V6, "), beside(page(), "Runs"));
        CHECK_MSG(lit(page(), "count") == "6;" && beside(page(), "Cylinders") == "6", "a row says " + lit(page(), "count") + " over a six");
        CHECK_MSG(beside(page(), "Layout") == "By hand, refused", beside(page(), "Layout"));
        // the lit six pressed: the V6's own crank again, the build as it was
        CHECK(f.inspectorAction("count.6"));
        rig.host->tick(5);
        CHECK(en::chosenOf(doc).choice != nullptr && doc.get(doc.find("engine.cylinders")) == 6.0 && beside(page(), "Layout").empty());
        // a bank's angle by hand: a V6 still, and no choice
        const std::uint64_t was60 = key();
        doc.set(doc.find("engine.bankAngle[1]"), 40.0);
        rig.host->tick(5);
        CHECK_MSG(key() != was60, "the frame would not show the choice gone");
        CHECK_MSG(beside(page(), "Layout") == "By hand, from V6" && lit(page(), "count") == "6;" && lit(page(), "kind").empty(), beside(page(), "Layout"));
        CHECK_MSG(shows("engine.cylinders"), "BY HAND closed itself when the page was made again");
        list().fold("BY HAND", true);
        CHECK(!shows("engine.cylinders"));
        // a listed engine: its crank is set here first, the same engine
        if (load(rig, "boost/turbo-four.json"))
        {
            list().fold("BY HAND", false);
            rig.host->tick(5);
            CHECK(!shows("engine.cylinders") && beside(page(), "Layout").empty());
            const en::Choice* was = en::chosenOf(doc).choice;
            CHECK(f.inspectorAction("toCustom"));
            rig.host->tick(5);
            CHECK(shows("engine.cylinders") && en::chosenOf(doc).choice == was && !en::chosenOf(doc).listed);
        }
        // a listed build that holds an earlier engine of its own: another layout replaces it, and the rows say so before
        if (load(rig, "archetypes/straight-six-32-high-rev.json"))
        {
            const auto said = [&] {
                std::string all;
                for (const tee::ui::OutlineEntry& e : page())
                    if (e.kind == tee::ui::OutlineEntry::Kind::heading && e.text == "BY HAND")
                        break;   // (the rows' own words, not SET THIS CRANK HERE's)
                    else if (e.kind == tee::ui::OutlineEntry::Kind::result && e.text.empty())
                        all += e.value + " ";
                return all;
            };
            CHECK_MSG(said().find("earlier") == std::string::npos, said());
            doc.set(doc.find("engine.custom"), 0.0);
            doc.set(doc.find("engine.layout"), 5.0);
            CHECK_MSG(said().find("Another layout replaces the build's earlier own engine, 6 cylinders") != std::string::npos, said());
        }
        return 0;
    }
}
