// ui/views/engine/PageText.h: an inspector page (a `.gui` text, docs/gui-language.md) made of titled sections of
// fields, in the order given, naming only the fields the build has. A section none of whose fields is there is left
// out; a page with nothing says so. The ENGINE and VALVES workspaces arrange their pages with it where order matters.
#pragma once

#include "kit/bind/Fields.h"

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
        std::vector<std::string> labels;  // a short label for each (the section's title says the rest); "" : the field's
        std::vector<std::string> warnings;   // amber lines in words under the section's fields (the build's oddities)
        std::vector<std::string> before;     // .gui elements before its fields (result, action: J2's, 29 Nov)
        std::vector<std::string> after;      // and after them
        std::vector<std::string> tables;     // arrays shown as one row of cells each (`array <path>`), after the fields
    };

    inline std::string quoted(const std::string& s)
    {
        std::string q;
        for (const char c : s)
            q += c == '"' ? '\'' : c;   // (a .gui text holds no quote of its own)
        return "\"" + q + "\"";
    }

    // Text in lines of at most 46 characters (a label's most is 48), broken at spaces.
    inline std::vector<std::string> lines(const std::string& text)
    {
        std::vector<std::string> out;
        for (std::size_t at = 0; at < text.size();)
        {
            std::size_t end = std::min(text.size(), at + 46);
            if (end < text.size())
                if (const std::size_t sp = text.rfind(' ', end); sp != std::string::npos && sp > at)
                    end = sp;
            out.push_back(text.substr(at, end - at));
            at = end + (end < text.size() && text[end] == ' ' ? 1 : 0);
        }
        return out;
    }

    // J2's elements (docs/ui-kit.md, 29 Nov): a read-only result (label and value, each at most 48 characters; "" label:
    // the value alone), an action (an id the workspace answers, its label, lit when in force, its help), a field left
    // out with its reason (a search answers it).
    inline std::string result(const std::string& label, const std::string& value)
    {
        return " result " + quoted(label.substr(0, 48)) + " " + quoted(value.substr(0, 48)) + " ;";
    }
    // Words as results of no label, a line each (the neutral ink: never the accent a note takes).
    inline std::string words(const std::string& text)
    {
        std::string out;
        for (const std::string& line : lines(text))
            out += result("", line);
        return out;
    }
    inline std::string action(const std::string& id, const std::string& label, bool lit, const std::string& help)
    {
        return " action " + quoted(id) + " " + quoted(label.substr(0, 48)) + (lit ? " lit=1" : "") + " help="
               + quoted(help.substr(0, 240)) + " ;";
    }
    inline std::string absent(const std::string& path, const std::string& reason)
    {
        return " absent " + quoted(path) + " " + quoted(reason.substr(0, 160)) + " ;";
    }

    inline std::string page(const FieldDoc& doc, const std::vector<Section>& sections, const std::string& note = {},
                            const std::vector<std::string>& absentLines = {})
    {
        std::string out = "column gap=12 pad=4 {";
        bool any = false;
        std::vector<int> seen;   // a field named twice (a fallback that is also listed) is shown once
        // the note in lines of at most 46 characters (a label's most is 48), broken at spaces
        for (std::size_t at = 0; at < note.size();)
        {
            std::size_t end = std::min(note.size(), at + 46);
            if (end < note.size())
                if (const std::size_t sp = note.rfind(' ', end); sp != std::string::npos && sp > at)
                    end = sp;
            out += " label " + quoted(note.substr(at, end - at)) + " size=small ;";
            at = end + (end < note.size() && note[end] == ' ' ? 1 : 0);
        }
        for (const Section& s : sections)
        {
            std::string row, tables;
            for (std::size_t k = 0; k < s.paths.size(); ++k)
            {
                const int f = doc.find(s.paths[k]);
                if (f < 0 || doc.info(f).hidden || std::find(seen.begin(), seen.end(), f) != seen.end())
                    continue;
                seen.push_back(f);
                const FieldInfo& i = doc.info(f);
                const std::string lab = k < s.labels.size() && !s.labels[k].empty() ? " label=" + quoted(s.labels[k]) : "";
                switch (i.kind)
                {
                    case FieldKind::number:
                    case FieldKind::integer: row += " knob " + i.path + lab + " ;"; break;
                    case FieldKind::choice: row += " menu " + i.path + lab + " ;"; break;
                    case FieldKind::toggle: row += " switch " + i.path + " \"OFF\" \"ON\"" + lab + " ;"; break;
                    case FieldKind::curve: tables += " curve " + i.path + " label=" + quoted(i.label) + " ;"; break;
                    case FieldKind::map: tables += " map " + i.path + " label=" + quoted(i.label) + " ;"; break;
                }
            }
            for (const std::string& a : s.tables)
                if (doc.find(a + "[0]") >= 0)
                    tables += " array " + a + " ;";
            if (row.empty() && tables.empty() && s.before.empty() && s.after.empty())
                continue;
            any = true;
            out += " section " + quoted(s.title) + " layout=column gap=10 {";
            for (const std::string& b : s.before)
                out += b;
            if (!row.empty())
                out += " row wrap gap=12 {" + row + " } ;";
            out += tables;
            for (const std::string& a : s.after)
                out += a;
            for (const std::string& w : s.warnings)
                for (const std::string& line : lines(w))
                    out += " label " + quoted(line) + " size=small color=yellow ;";
            out += " } ;";
        }
        if (!any)
            out += " label \"NOTHING TO SET HERE IN THIS BUILD YET\" size=small ;";
        for (const std::string& a : absentLines)
            out += a;
        return out + " }";
    }
}
