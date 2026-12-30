// ui/kit/bind/host/LoadWords.cpp: LoadWords.h.
#include "kit/bind/host/LoadWords.h"

#include "kit/bind/Binding.h"

#include <cmath>
#include <cstdio>

namespace tee::ui
{
    namespace
    {
        using Kind = LoadNote::Kind;

        std::string plain(double v)
        {
            char text[40];
            std::snprintf(text, sizeof text, "%.6g", v);
            return text;
        }

        // A note's field as the document has it: an array's element is a field of its own there
        int fieldOf(const LoadNote& n, const FieldDoc& doc)
        {
            const std::string path = n.path.rfind("spec.", 0) == 0 ? n.path.substr(5) : n.path;
            if (const int f = doc.find(path); f >= 0)
                return f;
            const std::vector<int> elements = arrayElements(doc, path);
            return n.index < elements.size() ? elements[n.index] : -1;
        }

        struct Said
        {
            std::string name, had, has, unit;   // "Idle trim", "1500", "800", " rpm"
        };

        // Both numbers in the person's unit and to the same decimals; more of them when they would read alike
        Said said(const LoadNote& n, const FieldDoc& doc, const Units& units)
        {
            const int f = fieldOf(n, doc);
            if (f < 0)
                return { n.path, plain(n.had), plain(n.has), "" };
            const FieldInfo& info = doc.info(f);
            Said s;
            const bool whole = n.kind == Kind::kind || n.kind == Kind::shortened;
            s.name = info.label.empty() ? info.path : whole && !info.array.empty() ? info.arrayLabel : info.label;
            if (n.kind == Kind::shortened)
                return s.had = plain(n.had), s.has = plain(n.has), s;
            if (info.table() || info.kind == FieldKind::toggle || info.kind == FieldKind::choice)
                return s.had = plain(n.had), s.has = info.table() ? std::string("empty") : fieldText(info, n.has, units), s;
            double had = n.had, has = n.has;
            int decimals = info.kind == FieldKind::integer ? 0 : info.decimals;
            s.unit = info.unit.empty() ? "" : " " + info.unit;
            if (info.kind == FieldKind::number && info.quantity != Quantity::none)
            {
                const Unit& u = units.unit(info.quantity, info.preferUnit);
                had = units.toUser(info.quantity, had, info.preferUnit);
                has = units.toUser(info.quantity, has, info.preferUnit);
                s.unit = std::string(u.name).empty() ? "" : " " + std::string(u.name);
                if (decimals < 0)
                    decimals = u.decimals;
            }
            s.had = formatNumber(had, decimals);
            s.has = formatNumber(has, decimals);
            if (n.kind == Kind::whole || s.had == s.has)
                s.had = plain(had);
            if (s.had == s.has)
            {
                char text[40];
                std::snprintf(text, sizeof text, "%.12g", had);
                s.had = text;
            }
            return s;
        }

        // "Idle trim 1500 to 800 rpm"
        std::string shortly(const LoadNote& n, const FieldDoc& doc, const Units& units)
        {
            const Said s = said(n, doc, units);
            switch (n.kind)
            {
                case Kind::refused: return s.name + " " + s.had + s.unit + " to derived";
                case Kind::kind: return s.name + " to its default, " + s.has + s.unit;
                case Kind::shortened: return s.name + " " + s.had + " entries to " + s.has;
                case Kind::cut:
                case Kind::whole:
                case Kind::kept:
                case Kind::other: break;
            }
            return s.name + " " + s.had + " to " + s.has + s.unit;
        }
    }

    std::string loadNoteLine(const LoadNote& n, const FieldDoc& doc, const Units& units)
    {
        if (n.kind == Kind::other)
            return n.line;
        if (n.kind == Kind::kept)
            return (n.path.rfind("spec.", 0) == 0 ? n.path.substr(5) : n.path)
                   + ": this version does not know it; kept, and written back when you save";
        const Said s = said(n, doc, units);
        switch (n.kind)
        {
            case Kind::cut: return s.name + ": " + s.had + " in the file, out of its range; cut to " + s.has + s.unit;
            case Kind::whole: return s.name + ": " + s.had + " in the file, not a whole number; read as " + s.has + s.unit;
            case Kind::kind: return s.name + ": not a value it can take in the file; its default, " + s.has + s.unit;
            case Kind::refused:
            {
                const int f = fieldOf(n, doc);   // (one of a list refused: the loader derives them all)
                return s.name + ": " + s.had + s.unit + " in the file, under the least it can be; "
                       + (f >= 0 && !doc.info(f).array.empty() ? "the whole list derived instead" : "derived instead");
            }
            case Kind::shortened: return s.name + ": " + s.had + " entries in the file; the first " + s.has + " read";
            case Kind::kept:
            case Kind::other: break;
        }
        return s.name;
    }

    std::vector<std::string> loadNoteLines(const tee::Build& build, const FieldDoc& doc, const Units& units)
    {
        std::vector<std::string> out;
        for (const bool changed : { true, false })   // (what differs from the file first)
            for (const LoadNote& n : build.loadNotes())
                if (build.stands(n) && n.changed() == changed)
                    out.push_back(loadNoteLine(n, doc, units));
        return out;
    }

    std::vector<std::string> loadSentences(const tee::Build& build, const FieldDoc& doc, const Units& units)
    {
        const LoadNote* first = nullptr;
        std::size_t count = 0;
        bool cut = true;
        for (const LoadNote& n : build.loadNotes())
            if (n.load == build.loads() && n.changed() && build.stands(n))
            {
                if (first == nullptr)
                    first = &n;
                ++count;
                cut = cut && n.kind == Kind::cut;
            }
        if (first == nullptr)
            return {};
        const std::string what = shortly(*first, doc, units), see = "see GARAGE";
        if (count > 1)
        {
            const std::string many = std::to_string(count) + (cut ? " values were cut: " : " values changed: ");
            const std::string more = ", and " + std::to_string(count - 1) + " more: " + see;
            return { many + what + more, std::to_string(count) + (cut ? " cut: " : " changed: ") + what + more, many + see };
        }
        const std::string one = cut ? "1 value was cut: " : "1 value changed: ";
        return { (cut ? "1 value was out of its range and was cut: " : "1 value is not as the file has it: ") + what, one + what,
                 one + see };
    }

    std::string loadSentence(const tee::Build& build, const FieldDoc& doc, const Units& units)
    {
        const std::vector<std::string> forms = loadSentences(build, doc, units);
        return forms.empty() ? std::string() : forms.front();
    }

    std::string cutWords(const std::vector<LoadNote>& cut, const FieldDoc& doc, const Units& units)
    {
        if (cut.empty())
            return {};
        const LoadNote& n = cut.front();
        const Said s = said(n, doc, units);
        std::string line;
        if (n.kind == Kind::kind)
            line = "The file has a value of " + s.name + " that could not be read; this build has " + s.has + s.unit;
        else if (n.kind == Kind::shortened)
            line = "The file has " + s.had + " entries of " + s.name + "; this build has " + s.has;
        else
            line = "The file has " + s.name + " " + s.had + "; this build has " + (n.kind == Kind::refused ? "it derived" : s.has);
        if (cut.size() > 1)
            line += ", and " + std::to_string(cut.size() - 1) + (cut.size() == 2 ? " more value differs" : " more values differ");
        return line + ".";
    }
}
