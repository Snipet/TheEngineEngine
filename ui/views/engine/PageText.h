// ui/views/engine/PageText.h: an inspector page made of titled sections of fields, in the order given, naming only the
// fields the build has. A section none of whose fields is there is left out; a page with nothing says so. The ENGINE,
// VALVES and LISTEN workspaces arrange their pages with it where order matters. One description (Page), given as the
// Outline the inspector shows (outline()) and as a `.gui` text (page(), docs/gui-language.md; the tests').
#pragma once

#include "kit/bind/Fields.h"
#include "kit/gui/Controls.h"
#include "kit/inspect/Outline.h"

#include <algorithm>
#include <string>
#include <utility>
#include <vector>

namespace tee::ui::pages
{
    struct Section
    {
        Section() = default;
        Section(std::string t, std::vector<std::string> p, std::vector<std::string> l = {})
            : title(std::move(t)), paths(std::move(p)), labels(std::move(l))
        {
        }
        std::string title;                // "CYLINDER", in capitals
        std::vector<std::string> paths;   // fields, in order
        std::vector<std::string> labels;  // a short label for each (the section's title says the rest), the text's alone (the
                                          // Rows show a field's own); "" : the field's
        std::vector<std::string> warnings;   // amber lines in words under the section's fields (the build's oddities)
        Outline before;                      // entries before its fields (results, actions, words: J2's, 29 Nov)
        Outline after;                       // and after them
        std::vector<std::string> tables;     // arrays shown as one row of cells each (`array <path>`), after the fields
    };

    // A page; one of no sections is none (the frame's generated pages).
    struct Page
    {
        std::vector<Section> sections;
        std::string note;                    // words at its top
        Outline absent;                      // the fields it leaves out, each with its reason (outline::absent)
        std::vector<std::string> amber;      // amber lines above everything (the build's oddities)
    };

    // Words as results of no label, a line each (the neutral ink: never the accent a note takes).
    inline Outline words(const std::string& text)
    {
        Outline out;
        const std::vector<std::string> lines = outline::lines(text);
        for (const std::string& line : lines)
            out.push_back(outline::result("", line));
        return out;
    }
    inline void add(Outline& to, const Outline& more) { to.insert(to.end(), more.begin(), more.end()); }

    // A section with the fields and tables the document has, none that a section before it has shown; false: nothing of it.
    struct Shown
    {
        std::vector<std::pair<int, std::string>> fields;   // each with its short label
        std::vector<int> tables;                           // maps and curves
        std::vector<std::string> arrays;
    };
    inline bool shownOf(const FieldDoc& doc, const Section& s, std::vector<int>& seen, Shown& out)
    {
        out = {};
        for (std::size_t k = 0; k < s.paths.size(); ++k)
        {
            const int f = doc.find(s.paths[k]);
            if (f < 0 || doc.info(f).hidden || std::find(seen.begin(), seen.end(), f) != seen.end())
                continue;
            seen.push_back(f);
            if (doc.info(f).table())
                out.tables.push_back(f);
            else
                out.fields.emplace_back(f, k < s.labels.size() ? s.labels[k] : std::string());
        }
        for (const std::string& a : s.tables)
            if (doc.find(a + "[0]") >= 0)
                out.arrays.push_back(a);
        return !(out.fields.empty() && out.tables.empty() && out.arrays.empty() && s.before.empty() && s.after.empty());
    }

    inline constexpr const char* kNothing = "NOTHING TO SET HERE IN THIS BUILD YET";

    // A page of text has room for 64 fields (kMaxControls), the first in the Spec's order, and the Rows showed what was read
    // back: ENGINE's page of a two-stroke names 69 and lacks engine.wallHeat and the silencer's four. Kept so until
    // insp1-five-rows takes this out (docs/handoffs/insp1.md, ruling 1).
    inline Outline asTheTextHadRoom(Outline page)
    {
        std::vector<int> named;
        for (const OutlineEntry& e : page)
            if (e.kind == OutlineEntry::Kind::field)
                named.push_back(e.field);
        std::sort(named.begin(), named.end());
        if (named.size() > static_cast<std::size_t>(kMaxControls))
            std::erase_if(page, [last = named[static_cast<std::size_t>(kMaxControls) - 1]](const OutlineEntry& e) {
                return e.kind == OutlineEntry::Kind::field && e.field > last;
            });
        return page;
    }

    // The page as the inspector shows it; empty for none.
    inline Outline outline(const FieldDoc& doc, const Page& of)
    {
        if (of.sections.empty())
            return {};
        Outline out;
        const auto notes = [&out](const std::string& text) {
            const std::vector<std::string> lines = outline::lines(text);
            for (const std::string& line : lines)
                out.push_back(outline::note(line));
        };
        for (const std::string& a : of.amber)
            notes(a);
        notes(of.note);
        bool any = false;
        std::vector<int> seen;   // a field named twice (a fallback that is also listed) is shown once
        Shown shown;
        for (const Section& s : of.sections)
        {
            if (!shownOf(doc, s, seen, shown))
                continue;
            any = true;
            out.push_back(outline::heading(s.title));
            add(out, s.before);
            for (const auto& [f, label] : shown.fields)
                out.push_back(outline::field(f));
            for (const int f : shown.tables)
                out.push_back(outline::table(doc, f));
            for (const std::string& a : shown.arrays)
                out.push_back(outline::array(doc, a));
            add(out, s.after);
            for (const std::string& w : s.warnings)
                notes(w);
        }
        if (!any)
            out.push_back(outline::note(kNothing));
        add(out, of.absent);
        return outline::page(asTheTextHadRoom(std::move(out)));
    }

    // ---- the page as a .gui text ------------------------------------------------------------------------------------
    inline std::string quoted(const std::string& s)
    {
        std::string q;
        for (const char c : s)
            q += c == '"' ? '\'' : c;   // (a .gui text holds no quote of its own)
        return "\"" + q + "\"";
    }

    // An entry that stands beside the fields, as its element (docs/ui-kit.md, 29 Nov).
    inline std::string element(const OutlineEntry& e)
    {
        switch (e.kind)
        {
            case OutlineEntry::Kind::result: return " result " + quoted(e.text) + " " + quoted(e.value) + " ;";
            case OutlineEntry::Kind::action:
                return " action " + quoted(e.value) + " " + quoted(e.text) + (e.lit ? " lit=1" : "") + " help=" + quoted(e.help) + " ;";
            case OutlineEntry::Kind::absent: return " absent " + quoted(e.value) + " " + quoted(e.text) + " ;";
            default: return {};
        }
    }

    // "" for none.
    inline std::string page(const FieldDoc& doc, const Page& of)
    {
        if (of.sections.empty())
            return {};
        std::string out = "column gap=12 pad=4 {";
        const auto labels = [&out](const std::string& text, const char* look) {
            const std::vector<std::string> lines = outline::lines(text);
            for (const std::string& line : lines)
                out += " label " + quoted(line) + look;
        };
        for (const std::string& a : of.amber)
            labels(a, " size=small color=yellow ;");
        labels(of.note, " size=small ;");
        bool any = false;
        std::vector<int> seen;
        Shown shown;
        for (const Section& s : of.sections)
        {
            if (!shownOf(doc, s, seen, shown))
                continue;
            any = true;
            out += " section " + quoted(s.title) + " layout=column gap=10 {";
            for (const OutlineEntry& b : s.before)
                out += element(b);
            if (!shown.fields.empty())
                out += " row wrap gap=12 {";
            for (const auto& [f, label] : shown.fields)
            {
                const FieldInfo& i = doc.info(f);
                const std::string lab = label.empty() ? std::string() : " label=" + quoted(label);
                if (i.kind == FieldKind::choice)
                    out += " menu " + i.path + lab + " ;";
                else if (i.kind == FieldKind::toggle)
                    out += " switch " + i.path + " \"OFF\" \"ON\"" + lab + " ;";
                else
                    out += " knob " + i.path + lab + " ;";
            }
            if (!shown.fields.empty())
                out += " } ;";
            for (const int f : shown.tables)
                out += (doc.info(f).kind == FieldKind::map ? " map " : " curve ") + doc.info(f).path + " label=" + quoted(doc.info(f).label) + " ;";
            for (const std::string& a : shown.arrays)
                out += " array " + a + " ;";
            for (const OutlineEntry& a : s.after)
                out += element(a);
            for (const std::string& w : s.warnings)
                labels(w, " size=small color=yellow ;");
            out += " } ;";
        }
        if (!any)
            out += " label " + quoted(kNothing) + " size=small ;";
        for (const OutlineEntry& a : of.absent)
            out += element(a);
        return out + " }";
    }
}
