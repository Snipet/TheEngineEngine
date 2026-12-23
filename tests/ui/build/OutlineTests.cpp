// tests/ui/build/OutlineTests.cpp: a page built directly (outline::ofFields and page(), INSP-1) is, entry for entry, the
// page the .gui text gives when it is read back (outlineOf a FieldPage), over the real Spec.
//
//   build.outline.selections   every path that selects something: each field's, each array's, each section's
//   build.outline.generated    every shipped build: the frame's generated pages, with their notes and absent lines
//   build.outline.corners      what no shipped page has: texts too long, double quotes, no labels, a field twice
#include "build/BuildKit.h"

#include "kit/inspect/Outline.h"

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

    std::string said(const OutlineEntry& e)
    {
        static const char* const kinds[] = { "heading", "field", "table", "note", "result", "action", "absent" };
        std::string s = std::string(kinds[static_cast<int>(e.kind)]) + " '" + e.text + "' field " + std::to_string(e.field) + " of";
        for (const int f : e.fields)
            s += " " + std::to_string(f);
        return s + " widget '" + e.widget + "' value '" + e.value + "' help '" + e.help + "'" + (e.lit ? " lit" : "");
    }

    // Where the two part, or "".
    std::string parts(const Outline& direct, const Outline& read)
    {
        for (std::size_t i = 0; i < std::max(direct.size(), read.size()); ++i)
        {
            const std::string a = i < direct.size() ? said(direct[i]) : "nothing", b = i < read.size() ? said(read[i]) : "nothing";
            if (a != b)
                return "entry " + std::to_string(i) + ": built " + a + "; read " + b;
        }
        return {};
    }

    // The outline a page of text gives when it is read back, as the frame reads it.
    Outline readBack(tee::ui::FieldDoc& doc, const std::string& gui, std::string* notes = nullptr)
    {
        static tee::test::build::NoTelemetry none;
        const tee::ui::Units units;
        tee::ui::GuiPanel::Options o;
        o.width = 340;
        o.height = 600;
        const tee::ui::FieldPage page(doc, units, none, tee::ui::Sources{ { "page.gui", gui } }, o);
        if (notes != nullptr)
            *notes = page.notes();
        return outlineOf(page, doc);
    }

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

    // Fails under: the notes after the fields; an absent line kept in its place, or without its reason.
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
                for (const std::string& section : sections)
                {
                    const std::vector<std::string> omits = ws.sectionOmits(section);
                    std::vector<int> scalars;
                    Outline top;
                    for (const std::string& n : ws.sectionNotes(section))
                        for (const std::string& line : outline::lines(n))
                            top.push_back(outline::note(line));
                    for (const int i : tee::ui::sectionFields(*rig.doc, section))
                    {
                        const std::string& path = rig.doc->info(i).path;
                        if (std::find(omits.begin(), omits.end(), path) == omits.end())
                        {
                            if (!rig.doc->info(i).table())
                                scalars.push_back(i);
                            continue;
                        }
                        const std::string why = ws.omitReason(section, path);
                        top.push_back(outline::absent(*rig.doc, path, why.empty() ? std::string("Not read by this build.") : why));
                    }
                    if (scalars.empty())
                        continue;
                    const std::vector<std::vector<int>> split = tee::ui::splitPages(*rig.doc, scalars, 60);
                    for (std::size_t k = 0; k < split.size(); ++k)
                    {
                        Outline entries = k == 0 ? top : Outline{};
                        const Outline fields = outline::ofFields(*rig.doc, split[k]);
                        entries.insert(entries.end(), fields.begin(), fields.end());
                        const std::string title = tee::ui::upper(section) + (split.size() > 1 ? " " + std::to_string(k + 1) : std::string());
                        const std::string at = file.filename().string() + ", " + ws.id() + " / " + title;
                        int p = 0;
                        while (p < f.inspectorPageCount() && f.inspectorTitle(p) != title)
                            ++p;
                        CHECK_MSG(p < f.inspectorPageCount(), at + ": no such page");
                        f.showInspectorPage(p);
                        if (f.inspector() == nullptr || f.inspectorTitle(f.inspectorPageIndex()) != title)
                            continue;
                        const Outline direct = outline::page(std::move(entries));
                        const std::string why = parts(direct, outlineOf(*f.inspector(), *rig.doc));
                        CHECK_MSG(why.empty(), at + ": " + why);
                        ++pages;
                        for (const OutlineEntry& e : direct)
                        {
                            notes += e.kind == OutlineEntry::Kind::note;
                            absent += e.kind == OutlineEntry::Kind::absent;
                        }
                    }
                }
            }
        }
        CHECK(builds > 0 && notes > 0 && absent > 0);
        std::printf("  %d builds, a workspace's generated pages %d times, %zu of them different: %d pages, %d notes and %d absent"
                    " lines, the same built and read\n", builds, states, read.size(), pages, notes, absent);
        return 0;
    }

    // Fails under: a text handed on longer than the reader keeps it, cut inside a UTF-8 letter, or with its double quote;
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
