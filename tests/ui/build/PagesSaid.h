// tests/ui/build/PagesSaid.h: an inspector page in words, a line a section, so that a case can state what a page holds
// (build.outline.valves, .listen, .engine): "HEAD: valves dIn dEx". A field by its path without `prefix`; a table in
// brackets; a result "=its label", or "=words" for lines of words; an action ">its id"; a note in quotes, on a line of its own; the absent fields last.
#pragma once

#include "kit/bind/Fields.h"
#include "kit/inspect/Outline.h"

#include <string>
#include <string_view>
#include <vector>

namespace tee::test::build
{
    inline std::vector<std::string> pageSaid(const tee::ui::FieldDoc& doc, const tee::ui::Outline& page, std::string_view prefix)
    {
        using Kind = tee::ui::OutlineEntry::Kind;
        const auto bare = [prefix](const std::string& path) { return path.starts_with(prefix) ? path.substr(prefix.size()) : path; };
        std::vector<std::string> out;
        bool noted = false, away = false;
        const auto add = [&out](const std::string& word) {
            if (out.empty())
                out.emplace_back();
            out.back() += " " + word;
        };
        for (const tee::ui::OutlineEntry& e : page)
        {
            if (e.kind == Kind::note)
            {
                if (noted)
                    out.back().insert(out.back().size() - 1, " " + e.text);   // (one note, wrapped)
                else
                    out.push_back("'" + e.text + "'");
                noted = true;
                continue;
            }
            noted = false;
            switch (e.kind)
            {
                case Kind::heading: out.push_back(e.text + ":"); break;
                case Kind::field: add(bare(doc.info(e.field).path)); break;
                case Kind::table:
                {
                    const tee::ui::FieldInfo& f = doc.info(e.fields.front());
                    add("[" + bare(f.array.empty() ? f.path : f.array) + "]");
                    break;
                }
                case Kind::result:
                    if (!e.text.empty())
                        add("=" + e.text);
                    else if (out.empty() || !out.back().ends_with(" =words"))   // (words, a line each)
                        add("=words");
                    break;
                case Kind::action: add(">" + e.value + (e.lit ? "*" : "")); break;
                case Kind::absent:
                    if (!away)
                        out.emplace_back("absent:");
                    away = true;
                    add(bare(e.value));
                    break;
                case Kind::note: break;
            }
        }
        return out;
    }

    // "" when the two are the same, else the first line where they part.
    inline std::string partsAt(const std::vector<std::string>& have, const std::vector<std::string>& want)
    {
        for (std::size_t i = 0; i < have.size() || i < want.size(); ++i)
        {
            const std::string h = i < have.size() ? have[i] : "nothing", w = i < want.size() ? want[i] : "nothing";
            if (h != w)
                return "line " + std::to_string(i + 1) + " holds \"" + h + "\"; wanted \"" + w + "\"";
        }
        return {};
    }
}
