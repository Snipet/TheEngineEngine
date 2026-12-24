// tests/ui/build/OutlineTests.cpp: a page built directly (outline::ofFields and page(), INSP-1) is, entry for entry, the
// page the .gui text gives when it is read back (outlineOf a FieldPage), over the real Spec.
//
//   build.outline.selections   every path that selects something: each field's, each array's, each section's
//   build.outline.generated    every shipped build: the frame's generated pages, with their notes and absent lines
//   build.outline.own          every shipped build: each workspace's own pages, for all its stage can select
//   build.outline.edited       the same after an edit: every choice, switch and count of a few builds at each value
//   build.outline.room         a two-stroke's ENGINE page, of more fields than a page of text has room for
//   build.outline.corners      what no shipped page has: texts too long, double quotes, no labels, a field twice
#include "OutlineSame.h"
#include "build/BuildKit.h"

#include "kit/inspect/Outline.h"
#include "kit/inspect/RowsPage.h"

#include <algorithm>
#include <cstdio>
#include <set>

namespace
{
    using tee::test::build::Rig;
    using tee::ui::FieldInfo;
    using tee::ui::FieldKind;
    using tee::ui::Outline;
    using tee::ui::OutlineEntry;
    namespace outline = tee::ui::outline;

    using tee::test::parts;
    using tee::test::readBack;

    // Fails under: the tables left in their places among a group's fields; a heading made where the section changes and
    // the group does not; an array's table made at each of its elements.
    BUILD_TEST(outlineSelectionsTest, "build.outline.selections")
    {
        tee::ui::FieldDoc& doc = *rig.doc;
        std::set<std::string> paths;
        for (int i = 0; i < doc.count(); ++i)
        {
            const std::string& p = doc.info(i).path;
            for (std::size_t at = 0; at < p.size(); ++at)
                if (p[at] == '.' || p[at] == '[')
                    paths.insert(p.substr(0, at));
            paths.insert(p);
        }
        int pages = 0, tables = 0, headings = 0;
        for (const std::string& path : paths)
        {
            std::vector<int> fields;
            for (int i = 0; i < doc.count(); ++i)
            {
                const FieldInfo& f = doc.info(i);
                if (!f.hidden && f.path.starts_with(path)
                    && (f.path.size() == path.size() || f.path[path.size()] == '.' || f.path[path.size()] == '['))
                    fields.push_back(i);
            }
            const std::vector<std::vector<int>> split = tee::ui::splitPages(doc, fields, 60);
            for (const std::vector<int>& page : split)
                for (const char* title : { "", "Intercooler" })   // (a workspace's own page has a title: AIR's, CAR's, EXHAUST's)
                {
                    const Outline direct = outline::page(outline::ofFields(doc, page, title));
                    const std::string why = parts(direct, readBack(doc, tee::ui::pageGui(doc, page, title)));
                    CHECK_MSG(why.empty(), path + ", titled '" + title + "': " + why);
                    ++pages;
                    for (const OutlineEntry& e : direct)
                    {
                        tables += e.kind == OutlineEntry::Kind::table;
                        headings += e.kind == OutlineEntry::Kind::heading;
                    }
                }
        }
        // the sections' fields in one list, as no page has them: a group may go on over a section's end
        std::vector<int> every;
        for (int i = doc.count(); i-- > 0;)
            if (!doc.info(i).hidden)
                every.push_back(i);
        for (std::size_t at = 0; at < every.size(); at += 40)
        {
            const std::vector<int> some(every.begin() + static_cast<long>(at),
                                        every.begin() + static_cast<long>(std::min(every.size(), at + 40)));
            const std::string why = parts(outline::page(outline::ofFields(doc, some)), readBack(doc, tee::ui::pageGui(doc, some)));
            CHECK_MSG(why.empty(), "forty fields backwards from " + std::to_string(at) + ": " + why);
        }
        CHECK(tables > 0 && headings > pages);
        std::printf("  %zu paths, %d pages (each with a title and without), %d headings, %d tables: the same built and read\n",
                    paths.size(), pages, headings, tables);
        return 0;
    }

    // Every page the frame has now, against its text read back; how many.
    int same(Rig& rig, const std::string& at, int* notes = nullptr, int* absent = nullptr)
    {
        tee::ui::AppFrame& f = *rig.frame;
        for (int p = 0; p < f.inspectorPageCount(); ++p)
        {
            f.showInspectorPage(p);
            const Outline direct = f.inspectorOutline(p);
            const std::string page = at + ", " + f.slot(f.shown()).id + " / " + f.inspectorTitle(p);
            const std::string why = parts(direct, readBack(*rig.doc, f.inspectorGui(p)));
            CHECK_MSG(why.empty(), page + ": " + why);
            if (f.inspectorRows() != nullptr)
            {
                const std::string shown = parts(f.inspectorRows()->rows().outline(), direct);
                CHECK_MSG(shown.empty(), page + ": the rows are not the page's: " + shown);
            }
            for (const OutlineEntry& e : direct)
            {
                if (notes != nullptr)
                    *notes += e.kind == OutlineEntry::Kind::note;
                if (absent != nullptr)
                    *absent += e.kind == OutlineEntry::Kind::absent;
            }
        }
        return f.inspectorPageCount();
    }

    // Fails under: the notes after the fields; the second page of a section with the first one's notes; an absent line kept in its place, or without its reason.
    BUILD_TEST(outlineGeneratedTest, "build.outline.generated")
    {
        tee::ui::AppFrame& f = *rig.frame;
        std::vector<std::filesystem::path> files;
        for (const auto& e : std::filesystem::recursive_directory_iterator(TEE_UI_BUILDS_DIR))
            if (e.path().extension() == ".json")
                files.push_back(e.path());
        std::sort(files.begin(), files.end());
        std::set<std::string> read;
        int builds = 0, states = 0, pages = 0, notes = 0, absent = 0;
        for (const std::filesystem::path& file : files)
        {
            std::vector<std::string> warnings;
            std::string error;
            if (!rig.build->loadFile(file, tee::BuildPart::Whole, warnings, error))
                continue;                    // a part's file, not a whole build
            ++builds;
            f.select({});
            for (int w = 0; w < f.workspaceCount(); ++w)
            {
                const tee::ui::Workspace& ws = f.workspace(w);
                if (!ws.inspectorPage().empty())
                    continue;                // a page of its own
                const std::vector<std::string> sections = ws.sections();
                // The fields are the Spec's, whatever the build: a page is its section, its notes and what it leaves out.
                // One that another build has had is not read again.
                std::string key = ws.id();
                for (const std::string& section : sections)
                {
                    key += "\n" + section;
                    for (const std::string& n : ws.sectionNotes(section))
                        key += "\nnote " + n;
                    for (const std::string& o : ws.sectionOmits(section))
                        key += "\nabsent " + o + " " + ws.omitReason(section, o);
                }
                ++states;
                if (!read.insert(key).second)
                    continue;
                f.show(f.find("garage"));    // (no page of the Spec: the one after it is made for this build)
                f.show(w);
                rig.host->tick(1);
                pages += same(rig, file.filename().string(), &notes, &absent);
                // (the frame writes a generated page's text from its outline, when a test asks: so the notes and the absent
                // lines against what the workspace says, at the first page of a section with numbers)
                for (const std::string& section : sections)
                {
                    Outline want, have;
                    for (const std::string& n : ws.sectionNotes(section))
                        for (const std::string& line : outline::lines(n))
                            want.push_back(outline::note(line));
                    for (const std::string& o : ws.sectionOmits(section))
                    {
                        const std::string why = ws.omitReason(section, o);
                        want.push_back(outline::absent(*rig.doc, o, why.empty() ? std::string("Not read by this build.") : why));
                    }
                    const std::string title = tee::ui::upper(section);
                    int first = 0;
                    while (first < f.inspectorPageCount() && f.inspectorTitle(first) != title && f.inspectorTitle(first) != title + " 1")
                        ++first;
                    const Outline page = f.inspectorOutline(first);
                    for (std::size_t i = 0; i < page.size(); ++i)
                        if (page[i].kind == OutlineEntry::Kind::note || page[i].kind == OutlineEntry::Kind::absent)
                        {
                            have.push_back(page[i]);
                            CHECK_MSG(page[i].kind == OutlineEntry::Kind::absent || i < want.size(), title + ": a note under the fields");
                        }
                    const auto kindThenPath = [](const OutlineEntry& a, const OutlineEntry& b) {
                        return a.kind != b.kind ? a.kind < b.kind : a.field < b.field;
                    };
                    std::stable_sort(want.begin(), want.end(), kindThenPath);   // (the frame's are in the Spec's order)
                    std::stable_sort(have.begin(), have.end(), kindThenPath);
                    const std::string why = parts(have, want);
                    CHECK_MSG(why.empty(), file.filename().string() + ", " + title + ": " + why);
                }
            }
        }
        // a selection's pages, whose fields are the Spec's: every path, in a workspace with no page of its own
        f.show(f.find("garage"));
        std::set<std::string> paths;
        for (int i = 0; i < rig.doc->count(); ++i)
        {
            const std::string& p = rig.doc->info(i).path;
            for (std::size_t at = 0; at < p.size(); ++at)
                if (p[at] == '.' || p[at] == '[')
                    paths.insert(p.substr(0, at));
            paths.insert(p);
        }
        int selected = 0;
        for (const std::string& path : paths)
        {
            f.select(path);
            rig.host->tick(1);
            selected += same(rig, "selected " + path);
        }
        CHECK(selected >= static_cast<int>(paths.size()) / 2);
        CHECK(builds > 0 && notes > 0 && absent > 0);
        std::printf("  %d builds, a workspace's generated pages %d times, %zu of them different: %d pages, %d notes and %d absent"
                    " lines; %d pages of %zu paths selected; the same built and read\n", builds, states, read.size(), pages, notes,
                    absent, selected, paths.size());
        return 0;
    }

    // Every page of its own that the build has now, for all that can be selected.
    void ownPages(Rig& rig, tee::test::OwnPages& own, const std::string& at, bool few = false)
    {
        tee::ui::AppFrame& f = *rig.frame;
        for (int w = 0; w < f.workspaceCount(); ++w)
        {
            const std::string id = f.slot(w).id;
            for (const std::string& s : tee::test::ownSelections(id, few))
            {
                f.selection().select(s);
                const std::string why = own.compare(f.workspace(w));
                CHECK_MSG(why.empty(), at + ", " + id + " / " + s + ": " + why);
            }
        }
        f.selection().select({});
    }

    // Fails under: a workspace's outline without its title, or with a field its text leaves out.
    BUILD_TEST(outlineOwnTest, "build.outline.own")
    {
        tee::ui::AppFrame& f = *rig.frame;
        tee::test::OwnPages own(*rig.doc);
        std::vector<std::filesystem::path> files;
        for (const auto& e : std::filesystem::recursive_directory_iterator(TEE_UI_BUILDS_DIR))
            if (e.path().extension() == ".json")
                files.push_back(e.path());
        std::sort(files.begin(), files.end());
        int builds = 0;
        for (const std::filesystem::path& file : files)
        {
            std::vector<std::string> warnings;
            std::string error;
            if (!rig.build->loadFile(file, tee::BuildPart::Whole, warnings, error))
                continue;
            ++builds;
            ownPages(rig, own, file.filename().string());
        }
        const int pages = own.compared;
        // TUNE's: a map's row pressed on its stage, down the whole list (which maps there are is the Spec's)
        const int tune = f.find("tune");
        rig.host->resize(1600, 1000);        // (a narrow stage has no list)
        f.show(tune);
        rig.host->tick(5);
        std::set<std::string> maps;
        const funkgui::Rect stage = f.workspace(tune).stage();
        for (float y = stage.y + 40.0f; y < stage.y + 560.0f; y += 10.0f)
        {
            f.select({});                    // (the card a press opens would lie over the rows)
            rig.host->tick(1);
            rig.host->click(stage.x + 60.0f, y);
            const std::string why = own.compare(f.workspace(tune));
            CHECK_MSG(why.empty(), "tune / " + f.selection().path() + ": " + why);
            if (!f.workspace(tune).inspectorPage().empty())
            {
                maps.insert(f.selection().path());
                rig.host->tick(1);
                same(rig, "a map pressed");
            }
        }
        CHECK_MSG(maps.size() >= 5, std::to_string(maps.size()) + " maps pressed");
        CHECK(builds > 0 && pages > 20 * builds);
        std::printf("  %d builds: %d pages of their own, %zu different; %zu of TUNE's maps: the same built and read\n", builds, pages,
                    own.different(), maps.size());
        return 0;
    }

    // ENGINE's page of a two-stroke has 69 fields. Read back from its text it had room for 64, and the five at the Spec's end
    // had no row and no answer from the search, on each of the five shipped two-strokes (docs/handoffs/insp1.md, ruling 1).
    // Every field the page names has its row, the five come into view and take a value, and the search finds them.
    // Fails under: the 64 kept (each of the five without a row).
    BUILD_TEST(outlineRoomTest, "build.outline.room")
    {
        const std::set<std::string> five = { "engine.wallHeat", "engine.tsSilencer", "engine.tsSilencerLen", "engine.tsSilencerDiam",
                                             "engine.tsSilencerPack" };
        tee::ui::AppFrame& f = *rig.frame;
        for (const char* name : { "kart", "mx125", "road-twin", "triple", "utility" })
        {
            std::vector<std::string> warnings;
            std::string error;
            const std::string file = std::string("engines/two-stroke-") + name + ".json";
            CHECK_MSG(rig.build->loadFile(std::filesystem::path(TEE_UI_BUILDS_DIR) / file, tee::BuildPart::Whole, warnings, error), file);
            f.select({});
            f.show(f.find("garage"));
            f.show(f.find("engine"));
            rig.host->tick(5);
            tee::ui::RowsPage* rows = f.inspectorRows();
            CHECK_MSG(rows != nullptr && f.inspectorPageIndex() == 0, file);
            if (rows == nullptr)
                continue;
            const std::string gui = f.inspectorGui(0);
            const std::vector<int> named = tee::ui::fieldsOfGui(*rig.doc, gui);
            const std::vector<int> shown = rows->fields();
            for (const int i : named)
                CHECK_MSG(std::find(shown.begin(), shown.end(), i) != shown.end(), file + ": " + rig.doc->info(i).path + " has no row");
            CHECK_MSG(named.size() == 69, file + ": " + std::to_string(named.size()) + " fields named");
            for (const std::string& path : five)
            {
                const tee::ui::AppFrame::Opened opened = f.openInspectorValue(path);
                CHECK_MSG(opened != tee::ui::AppFrame::Opened::none && opened != tee::ui::AppFrame::Opened::outOfView,
                          file + ": " + path + ": " + tee::ui::AppFrame::openedWords(opened));
                PRESS_KEYS(*rig.host, "escape");
                PRESS_KEYS(*rig.host, "escape");
                rig.host->tick(5);
                f.inspectorRows()->rows().setFilter(rig.doc->info(rig.doc->find(path)).label);
                rig.host->tick(5);
                funkgui::Rect row, value;
                CHECK_MSG(f.inspectorRows()->rows().fieldRect(rig.doc->find(path), row, value), file + ": the search does not find " + path);
                f.inspectorRows()->rows().setFilter("");
                rig.host->tick(5);
            }
        }
        std::printf("  five two-strokes: 69 fields named, 69 with a row; the five in view, taken and found\n");
        return 0;
    }

    // Fails under: a page that follows a value in its text and not in its outline.
    BUILD_TEST(outlineEditedTest, "build.outline.edited")
    {
        tee::test::OwnPages own(*rig.doc);
        int edits = 0;
        for (const char* name : { "v8.json", "engines/two-stroke-triple.json", "diesel-v8-truck.json", "bike-superbike.json" })
        {
            std::vector<std::string> warnings;
            std::string error;
            CHECK_MSG(rig.build->loadFile(std::filesystem::path(TEE_UI_BUILDS_DIR) / name, tee::BuildPart::Whole, warnings, error), name);
            for (int i = 0; i < rig.doc->count(); ++i)
            {
                const FieldInfo& f = rig.doc->info(i);
                const std::string_view section = f.section();   // (no page that follows a value reads these four)
                if (f.table() || f.kind == FieldKind::number || f.element > 0 || section == "exhaust" || section == "boost"
                    || section == "intake" || section == "env")
                    continue;
                const double was = rig.doc->get(i);
                for (const double v : { f.min, f.min + 1.0, f.max })
                {
                    if (v == was || v > f.max)
                        continue;
                    rig.doc->set(i, v);
                    ownPages(rig, own, std::string(name) + ", " + f.path + " " + std::to_string(v), true);
                    ++edits;
                }
                rig.doc->set(i, was);
            }
            ownPages(rig, own, std::string(name) + ", every edit put back");
        }
        for (int q = 0; q < tee::ui::kQuantities; ++q)
        {
            rig.units.choose(static_cast<tee::ui::Quantity>(q), 1);
            ownPages(rig, own, "the units changed, quantity " + std::to_string(q));
        }
        CHECK(edits > 100);
        std::printf("  %d edits: %d pages of their own, %zu different: the same built and read\n", edits, own.compared, own.different());
        return 0;
    }

    // Fails under: a text handed on longer than the reader keeps it (an action's help at a label's length), cut inside a UTF-8 letter, or with its double quote;
    // a field shown twice; a heading with nothing under it; an absent line of a field that is shown, or said twice.
    BUILD_TEST(outlineCornersTest, "build.outline.corners")
    {
        (void)rig;
        const auto field = [](const char* path, FieldKind kind, const char* group, const char* label) {
            FieldInfo f;
            f.path = path;
            f.kind = kind;
            f.group = group;
            f.label = label;
            f.choices = kind == FieldKind::choice ? std::vector<std::string>{ "One", "Two" } : std::vector<std::string>{};
            return f;
        };
        std::vector<FieldInfo> made = {
            field("a.number", FieldKind::number, "", "Number"),
            field("a.map", FieldKind::map, "", ""),                                   // no label: its name
            field("a.switch", FieldKind::toggle, "A group with a \"quoted\" name far too long", "Switch"),
            field("a.curve", FieldKind::curve, "A group with a \"quoted\" name far too long",
                  "A curve's label with a \"quote\" and past the forty-eight characters"),
            field("a.choice", FieldKind::choice, "Vingt-trois octets lus \xC3\xA9t\xC3\xA9", "Choice"),   // the cut falls in a letter
            field("b.number", FieldKind::number, "", "Number"),
        };
        for (int i = 0; i < 12; ++i)
        {
            FieldInfo e = field("", FieldKind::number, i < 6 ? "" : "Late", "Cell");
            e.path = "b.cells[" + std::to_string(i) + "]";
            e.array = "b.cells";
            e.element = i;
            e.extent = 12;
            made.push_back(e);
        }
        tee::ui::MemoryDoc doc(made);
        CHECK(tee::ui::arrayAsTable(doc.info(doc.find("b.cells[0]"))));
        std::vector<int> all;
        for (int i = 0; i < doc.count(); ++i)
            all.push_back(i);
        std::vector<int> twice = all;
        twice.insert(twice.end(), all.begin(), all.begin() + 3);
        for (const std::vector<int>& fields : { all, twice, std::vector<int>{}, std::vector<int>(all.rbegin(), all.rend()) })
        {
            const std::string why = parts(outline::page(outline::ofFields(doc, fields)), readBack(doc, tee::ui::pageGui(doc, fields)));
            CHECK_MSG(why.empty(), std::to_string(fields.size()) + " fields: " + why);
        }
        // each length a text may have: at it, one over it, a letter of two bytes that ends at it and one across it; and
        // what no text of a page may hold
        std::string measured = "column {\n";
        Outline by;
        const std::string two = "\xC3\xA9";
        for (const std::size_t max : { std::size_t{ 24 }, std::size_t{ 48 }, std::size_t{ 160 } })
            for (const std::string& t : { std::string(max, 'x'), std::string(max, 'x') + "y", std::string(max, 'x') + "z",
                                          std::string(max - 2, 'x') + two, std::string(max - 1, 'x') + two, std::string("back\\slash"),
                                          std::string() })
            {
                const std::string path = "no.such" + std::to_string(by.size());
                measured += " section \"" + t + "\" { knob a.number } ;\n label \"" + t + "\" ;\n absent \"" + path + "\" \"" + t + "\" ;\n";
                by.push_back(outline::heading(t));
                by.push_back(outline::field(0));
                by.push_back(outline::note(t));
                by.push_back(outline::absent(doc, path, t));
            }
        const std::string lengths = parts(outline::page(by), readBack(doc, measured + "}\n"));
        CHECK_MSG(lengths.empty(), lengths);
        CHECK(outline::note("a \"b\"\r\nc").text == "a 'b'''c");
        // results and actions the same: a label and a value of 48, a help of 240; a result of no value, an action of no id or
        // no label are none
        std::string pressed = "column {\n section \"PRESSED\" {\n";
        Outline buttons{ outline::heading("PRESSED") };
        const auto press = [&](const std::string& id, const std::string& label, bool lit, const std::string& help) {
            pressed += " result \"" + label + "\" \"" + id + "\" ;\n action \"" + id + "\" \"" + label + "\"" + (lit ? " lit=1" : "") + " help=\"" + help + "\" ;\n";
            buttons.push_back(outline::result(label, id));
            buttons.push_back(outline::action(id, label, lit, help));
        };
        for (const std::size_t max : { std::size_t{ 48 }, std::size_t{ 240 } })
            for (const std::string& t : { std::string(max, 'x'), std::string(max, 'x') + "y", std::string(max - 2, 'x') + two, std::string(max - 1, 'x') + two })
                press("id", t, max == 48, t);
        press("", "no id", false, "help");
        press("id", "", true, "");
        press("id", "Plain", true, "");
        const std::string elements = parts(outline::page(buttons), readBack(doc, pressed + "}\n}\n"));
        CHECK_MSG(elements.empty(), elements);
        // a field a table has shown: not again after it, not absent; before it, both (VER-E's three)
        const int cell = doc.find("b.cells[0]"), map = doc.find("a.map");
        const std::pair<std::string, Outline> tabled[] = {
            { "array b.cells\nknob b.cells[0]\nabsent \"b.cells[1]\" \"away\"\n",
              { outline::array(doc, "b.cells"), outline::field(cell), outline::absent(doc, "b.cells[1]", "away") } },
            { "map a.map\nabsent \"a.map\" \"away\"\n", { outline::table(doc, map), outline::absent(doc, "a.map", "away") } },
            { "knob b.cells[0]\narray b.cells\n", { outline::field(cell), outline::array(doc, "b.cells") } },
        };
        for (const auto& [gui, entries] : tabled)
        {
            const Outline built = outline::page(entries);
            const std::string differ = parts(built, readBack(doc, gui));
            CHECK_MSG(differ.empty(), gui + differ);
            CHECK_MSG(built.size() == (gui.starts_with("knob") ? 2u : 1u), gui + std::to_string(built.size()) + " entries");
        }
        // a page's lines by hand: the two forms side by side
        const std::string longWords(200, 'w');
        const std::string text = "column {\n label \"" + longWords + "\" ;\n absent \"b.number\" \"" + longWords + "\" ;\n absent \"b.number\" \"again\" ;\n"
                               + " absent \"a.number\" \"shown below\" ;\n absent \"no.such\" \"not in the document\" ;\n section \"\" { knob a.number } ;\n"
                               + " section \"EMPTY\" { } ;\n section \"A HEADING OF MORE THAN TWENTY-FOUR\" { switch a.switch \"OFF\" \"ON\" } ;\n"
                               + " section \"LAST\" { } ;\n}\n";
        const Outline direct = outline::page({ outline::note(longWords), outline::absent(doc, "b.number", longWords),
                                               outline::absent(doc, "b.number", "again"), outline::absent(doc, "a.number", "shown below"),
                                               outline::absent(doc, "no.such", "not in the document"), outline::heading(""),
                                               outline::field(doc.find("a.number")), outline::heading("EMPTY"),
                                               outline::heading("A HEADING OF MORE THAN TWENTY-FOUR"),
                                               outline::field(doc.find("a.switch")), outline::heading("LAST") });
        const std::string why = parts(direct, readBack(doc, text));
        CHECK_MSG(why.empty(), why);
        CHECK_MSG(direct.size() == 6, std::to_string(direct.size()) + " entries");   // the note, two fields, a heading, two absent
        return 0;
    }
}
