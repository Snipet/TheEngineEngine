// ui/kit/inspect/Outline.cpp: see Outline.h.
#include "kit/inspect/Outline.h"

#include "kit/gui/GuiSpec.h"

#include <algorithm>
#include <set>

namespace tee::ui
{
    Outline outlineOf(const FieldPage& page, const FieldDoc& doc)
    {
        Outline out, absent;
        std::set<int> seen;
        const std::vector<GuiNode>& nodes = page.spec().gui.nodes;
        FieldParams& params = const_cast<FieldPage&>(page).params();
        for (std::size_t n = 0; n < nodes.size(); ++n)
        {
            const GuiNode& node = nodes[n];
            switch (node.kind)
            {
                case GuiKind::section:
                    if (!node.text.empty())
                        out.push_back({ OutlineEntry::Kind::heading, node.text, -1, {}, {}, {}, {}, false });
                    break;
                case GuiKind::page:
                    if (!node.text.empty())
                        out.push_back({ OutlineEntry::Kind::heading, node.text, -1, {}, {}, {}, {}, false });
                    break;
                case GuiKind::label:
                    if (node.role == GuiRole::result && !node.value.empty())
                        out.push_back({ OutlineEntry::Kind::result, node.text, -1, {}, {}, node.value, {}, false });
                    else if (node.role == GuiRole::action && !node.value.empty())
                        out.push_back({ OutlineEntry::Kind::action, node.text, -1, {}, {}, node.value, node.help, node.lit });
                    else if (!node.text.empty())
                        out.push_back({ OutlineEntry::Kind::note, node.text, -1, {}, {}, {}, {}, false });
                    break;
                case GuiKind::spacer:
                    if (node.role == GuiRole::absent && !node.value.empty())
                        absent.push_back({ OutlineEntry::Kind::absent, node.text, doc.find(node.value), {}, {}, node.value, {}, false });
                    break;
                case GuiKind::knob: case GuiKind::slider: case GuiKind::toggle: case GuiKind::buttons: case GuiKind::menu:
                    if (node.slot >= 0 && node.slot < params.count())
                    {
                        const int f = params.field(node.slot);
                        if (seen.insert(f).second)
                            out.push_back({ OutlineEntry::Kind::field, {}, f, {}, {}, {}, {}, false });
                    }
                    break;
                case GuiKind::widget:
                {
                    std::vector<int> fs = fieldsOfWidget(doc, node);
                    if (fs.empty())
                        break;
                    std::string title = node.text;
                    if (title.empty())
                    {
                        const FieldInfo& f = doc.info(fs.front());
                        title = !f.arrayLabel.empty() ? f.arrayLabel : (f.label.empty() ? f.path : f.label);
                    }
                    for (const int f : fs)
                        seen.insert(f);
                    out.push_back({ OutlineEntry::Kind::table, title, -1, std::move(fs), node.widget, {}, {}, false });
                    break;
                }
                default: break;
            }
        }
        // Headings with nothing under them before the next go.
        Outline kept;
        for (std::size_t i = 0; i < out.size(); ++i)
        {
            if (out[i].kind == OutlineEntry::Kind::heading
                && (i + 1 == out.size() || out[i + 1].kind == OutlineEntry::Kind::heading))
                continue;
            kept.push_back(std::move(out[i]));
        }
        // The absent fields last (they make no row), each once, none the page shows.
        std::set<std::string> said;
        for (OutlineEntry& a : absent)
            if ((a.field < 0 || seen.count(a.field) == 0) && said.insert(a.value).second)
                kept.push_back(std::move(a));
        return kept;
    }

    Outline outlineOf(const FieldDoc& doc, const std::vector<int>& fields)
    {
        Outline out;
        std::string at;
        std::set<std::string> arrays;
        for (const int f : fields)
        {
            const FieldInfo& info = doc.info(f);
            const std::string head = std::string(info.section()) + "|" + info.group;
            if (head != at)
            {
                at = head;
                out.push_back({ OutlineEntry::Kind::heading, upper(info.group.empty() ? std::string(info.section()) : info.group), -1, {}, {}, {}, {}, false });
            }
            if (info.table())
                out.push_back({ OutlineEntry::Kind::table, info.label.empty() ? info.path : info.label, -1, { f },
                                info.kind == FieldKind::map ? "map" : "curve", {}, {}, false });
            else if (arrayAsTable(info))
            {
                if (arrays.insert(info.array).second)
                    out.push_back({ OutlineEntry::Kind::table, info.arrayLabel, -1, arrayElements(doc, info.array), "array", {}, {}, false });
            }
            else
                out.push_back({ OutlineEntry::Kind::field, {}, f, {}, {}, {}, {}, false });
        }
        return out;
    }

    std::vector<int> fieldsOf(const Outline& outline)
    {
        std::vector<int> out;
        for (const OutlineEntry& e : outline)
        {
            if (e.kind == OutlineEntry::Kind::absent)
                continue;
            if (e.field >= 0)
                out.push_back(e.field);
            out.insert(out.end(), e.fields.begin(), e.fields.end());
        }
        return out;
    }

    namespace outline
    {
        namespace
        {
            using Kind = OutlineEntry::Kind;

            // A text as the .gui reader hands it on.
            std::string read(std::string s, std::size_t max)
            {
                for (char& c : s)
                    if (c == '"' || c == '\n' || c == '\r')
                        c = '\'';
                return cutText(s, max);
            }

            std::string nameOfPath(const std::string& path)
            {
                const std::size_t dot = path.rfind('.');
                return dot == std::string::npos ? path : path.substr(dot + 1);
            }

            // An entry with what its kind must have: the reader leaves out one without.
            bool says(const OutlineEntry& e)
            {
                switch (e.kind)
                {
                    case Kind::heading:
                    case Kind::note: return !e.text.empty();
                    case Kind::result: return !e.value.empty();
                    case Kind::action:
                    case Kind::absent: return !e.text.empty() && !e.value.empty();
                    case Kind::table: return !e.fields.empty();
                    case Kind::field: return e.field >= 0;
                }
                return false;
            }

            OutlineEntry entry(Kind kind, std::string text)
            {
                OutlineEntry e;
                e.kind = kind;
                e.text = std::move(text);
                return e;
            }
        }

        OutlineEntry heading(const std::string& title, bool folded)
        {
            OutlineEntry e = entry(Kind::heading, read(title, kMaxSectionTitle));
            e.folded = folded;
            return e;
        }
        OutlineEntry note(const std::string& line) { return entry(Kind::note, read(line, kMaxGuiText)); }

        OutlineEntry field(int f)
        {
            OutlineEntry e;
            e.field = f;
            return e;
        }

        OutlineEntry table(const FieldDoc& doc, int f)
        {
            const FieldInfo& info = doc.info(f);
            OutlineEntry e = entry(Kind::table, read(info.label.empty() ? info.path : info.label, kMaxGuiText));
            e.fields = { f };
            e.widget = info.kind == FieldKind::map ? "map" : "curve";
            return e;
        }

        OutlineEntry array(const FieldDoc& doc, const std::string& path)
        {
            OutlineEntry e = entry(Kind::table, {});
            e.fields = arrayElements(doc, path);
            e.widget = "array";
            if (!e.fields.empty())
            {
                const FieldInfo& f = doc.info(e.fields.front());
                e.text = read(!f.arrayLabel.empty() ? f.arrayLabel : f.label.empty() ? f.path : f.label, kMaxGuiText);
            }
            return e;
        }

        OutlineEntry result(const std::string& label, const std::string& value)
        {
            OutlineEntry e = entry(Kind::result, read(label, kMaxGuiText));
            e.value = read(value, kMaxGuiText);
            return e;
        }

        OutlineEntry action(const std::string& id, const std::string& label, bool lit, const std::string& help)
        {
            OutlineEntry e = entry(Kind::action, read(label, kMaxGuiText));
            e.value = id;
            e.help = read(help, kMaxGuiHelp);
            e.lit = lit;
            return e;
        }

        OutlineEntry absent(const FieldDoc& doc, const std::string& path, const std::string& reason)
        {
            OutlineEntry e = entry(Kind::absent, read(reason, kMaxGuiReason));
            e.field = doc.find(path);
            e.value = path;
            return e;
        }

        std::vector<std::string> lines(const std::string& text)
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

        Outline ofFields(const FieldDoc& doc, const std::vector<int>& fields, std::string_view title)
        {
            Outline out;
            if (fields.empty())
                return { note("NOTHING TO SET HERE YET") };
            std::set<std::string> arrays;
            for (std::size_t i = 0; i < fields.size();)
            {
                const std::string& group = doc.info(fields[i]).group;
                out.push_back(heading(upper(!group.empty() ? std::string_view(group)
                                            : !title.empty() ? title
                                                             : std::string_view(doc.info(fields[i]).section()))));
                Outline tables;
                for (; i < fields.size() && doc.info(fields[i]).group == group; ++i)
                {
                    const FieldInfo& f = doc.info(fields[i]);
                    if (arrayAsTable(f))
                    {
                        if (!arrays.insert(f.array).second)
                            continue;
                        tables.push_back(array(doc, f.array));
                        if (f.arrayLabel.empty())
                            tables.back().text = nameOfPath(f.array);
                    }
                    else if (f.table())
                    {
                        tables.push_back(table(doc, fields[i]));
                        if (f.label.empty())
                            tables.back().text = nameOfPath(f.path);
                    }
                    else
                        out.push_back(field(fields[i]));
                }
                out.insert(out.end(), tables.begin(), tables.end());
            }
            return out;
        }

        std::string text(const FieldDoc& doc, const Outline& page)
        {
            const auto quoted = [](const std::string& t) { return "\"" + t + "\""; };   // (no entry's text holds a quote: read())
            std::string out = "column gap=12 pad=4 {", row;
            bool open = false;
            const auto endRow = [&] {
                if (!row.empty())
                    out += " row wrap gap=12 {" + row + " } ;";
                row.clear();
            };
            for (const OutlineEntry& e : page)
            {
                if (e.kind != Kind::field)
                    endRow();
                switch (e.kind)
                {
                    case Kind::heading:
                        out += (open ? std::string(" } ;") : std::string()) + " section " + quoted(e.text) + " layout=column gap=10 {";
                        open = true;
                        break;
                    case Kind::field:
                    {
                        const FieldInfo& f = doc.info(e.field);
                        row += f.kind == FieldKind::choice ? " menu " + f.path + " ;"
                               : f.kind == FieldKind::toggle ? " switch " + f.path + " \"OFF\" \"ON\" ;"
                                                             : " knob " + f.path + " ;";
                        break;
                    }
                    case Kind::table:
                    {
                        const FieldInfo& f = doc.info(e.fields.front());
                        out += " " + e.widget + " " + (e.widget == "array" ? f.array : f.path) + " label=" + quoted(e.text) + " ;";
                        break;
                    }
                    case Kind::note: out += " label " + quoted(e.text) + " size=small color=yellow ;"; break;
                    case Kind::result: out += " result " + quoted(e.text) + " " + quoted(e.value) + " ;"; break;
                    case Kind::action:
                        out += " action " + quoted(e.value) + " " + quoted(e.text) + (e.lit ? " lit=1" : "") + " help=" + quoted(e.help) + " ;";
                        break;
                    case Kind::absent: out += " absent " + quoted(e.value) + " " + quoted(e.text) + " ;"; break;
                }
            }
            endRow();
            return out + (open ? " } ; }" : " }");
        }

        Outline page(Outline entries)
        {
            Outline shown, away, out;
            std::set<int> seen;
            for (OutlineEntry& e : entries)
            {
                if (!says(e))
                    continue;
                if (e.kind == Kind::absent)
                    away.push_back(std::move(e));
                else if (e.kind != Kind::field || seen.insert(e.field).second)
                {
                    seen.insert(e.fields.begin(), e.fields.end());
                    shown.push_back(std::move(e));
                }
            }
            for (std::size_t i = 0; i < shown.size(); ++i)
                if (shown[i].kind != Kind::heading || (i + 1 < shown.size() && shown[i + 1].kind != Kind::heading))
                    out.push_back(std::move(shown[i]));
            std::set<std::string> said;
            for (OutlineEntry& a : away)
                if ((a.field < 0 || seen.count(a.field) == 0) && said.insert(a.value).second)
                    out.push_back(std::move(a));
            return out;
        }
    }
}
