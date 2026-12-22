// ui/kit/inspect/ValueEdit.cpp: see ValueEdit.h. The rules are J2's, moved here from FieldInspector.cpp unchanged.
#include "kit/inspect/ValueEdit.h"

#include "kit/bind/Binding.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace tee::ui
{
    namespace
    {
        bool united(const FieldInfo& f) noexcept { return f.quantity != Quantity::none; }
        std::string lowered(std::string_view s)
        {
            std::string out(s);
            for (char& c : out)
                c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
            return out;
        }
    }

    std::string valueNumber(const FieldInfo& f, double si, const Units& units)
    {
        if (f.kind == FieldKind::integer)
            return formatNumber(si, 0);
        if (united(f))
            return units.number(f.quantity, si, f.decimals);
        return formatNumber(si, f.decimals);
    }

    std::string valueUnit(const FieldInfo& f, const Units& units)
    {
        if (f.kind != FieldKind::number && f.kind != FieldKind::integer)
            return {};
        return united(f) ? units.unit(f.quantity).name : f.unit;
    }

    std::string valueRange(const FieldInfo& f, const Units& units)
    {
        if (f.kind == FieldKind::choice)
            return std::to_string(f.choices.size()) + " choices";
        const std::string u = valueUnit(f, units);
        return valueNumber(f, f.min, units) + " to " + valueNumber(f, f.max, units) + (u.empty() ? "" : " " + u);
    }

    std::string storedNumber(const FieldInfo& f, double si, const Units& units)
    {
        // The figure in the unit shown (Units::number's, without its rounding).
        const double shown = united(f) ? units.toUser(f.quantity, si) : si;
        const auto reads = [&](const std::string& t) {
            double back = 0.0;
            if (united(f))
                return units.parse(f.quantity, t, back) && back == si;
            char* end = nullptr;
            back = std::strtod(t.c_str(), &end);
            return end != t.c_str() && back == si;
        };
        // p significant digits, written as a person types it (no exponent): its decimals from the figure's size.
        const auto fixed = [&](int p) {
            const int mag = shown == 0.0 ? 0 : static_cast<int>(std::floor(std::log10(std::fabs(shown))));
            const int decimals = std::clamp(p - 1 - mag, 0, 12);
            char buf[48];
            std::snprintf(buf, sizeof buf, "%.*f", decimals, shown);
            std::string t = buf;
            if (t.find('.') != std::string::npos)   // no trailing zeros, nor a bare point
            {
                while (t.back() == '0')
                    t.pop_back();
                if (t.back() == '.')
                    t.pop_back();
            }
            return t == "-0" ? std::string("0") : t;
        };
        for (int p = 1; p <= 9; ++p)
            if (const std::string t = fixed(p); reads(t))
                return t;
        // No text of nine figures or fewer reads back exactly: the nearest nine. A value typed in another unit ("73 mm"
        // into a field shown in inches) therefore begins its next edit as nine figures of inches (2.87401575). That is
        // honest and deliberate (the lead, 29 Nov): fewer figures would be the rounding this replaced, and left
        // unchanged it writes nothing (ValueEdit::untouched), so the stored metres stay bit for bit. Do not round it
        // shorter.
        return fixed(9);
    }

    bool readValue(const FieldInfo& f, std::string_view text, const Units& units, const ValueRule& rule, double& si,
                   std::string& refusal)
    {
        std::string t(text);
        while (!t.empty() && t.back() == ' ')
            t.pop_back();
        double v = 0.0;
        bool ok = false;
        if (f.kind == FieldKind::choice)
        {
            ok = parseField(f, t, units, v);
            if (!ok)
            {
                char* end = nullptr;
                const long n = std::strtol(t.c_str(), &end, 10);   // a choice by its number, counted from 1
                if (end != t.c_str() && *end == '\0' && n >= 1 && n <= static_cast<long>(f.choices.size()))
                {
                    v = f.min + static_cast<double>(n - 1);
                    ok = true;
                }
            }
            if (!ok)
            {
                std::string names;
                for (std::size_t k = 0; k < f.choices.size() && k < 6; ++k)
                    names += (k > 0 ? ", " : "") + f.choices[k];
                refusal = "One of: " + names + (f.choices.size() > 6 ? ", ..." : "");
                return false;
            }
        }
        else if (united(f) && f.kind == FieldKind::number)
            ok = units.parse(f.quantity, t, v);
        else
        {
            char* end = nullptr;
            v = std::strtod(t.c_str(), &end);
            ok = end != t.c_str() && std::isfinite(v);
            if (ok)
            {
                std::string rest(end);
                while (!rest.empty() && rest.front() == ' ')
                    rest.erase(0, 1);
                ok = rest.empty() || lowered(rest) == lowered(f.unit);
            }
        }
        if (!ok)
        {
            const std::string u = valueUnit(f, units);
            refusal = "Not a number" + (u.empty() ? std::string() : " of " + u) + ": " + valueRange(f, units);
            return false;
        }
        if (f.kind == FieldKind::integer && std::fabs(v - std::round(v)) > 1e-9)
        {
            refusal = "A whole number: " + valueRange(f, units);
            return false;
        }
        const double eps = 1e-9 * (1.0 + std::fabs(f.max - f.min));
        if (v < f.min - eps || v > f.max + eps)
        {
            refusal = "Out of range: " + valueRange(f, units);
            return false;
        }
        v = std::clamp(v, f.min, f.max);
        std::string why;
        if (rule && !rule(v, &why))
        {
            refusal = "Out of range: " + why;   // the document's own rule (BuildDoc: the host's least stated bore)
            return false;
        }
        si = v;
        return true;
    }

    void ValueEdit::begin(std::string stored)
    {
        line_.set(stored, kMaxChars);
        from_ = std::move(stored);
        open_ = true;
    }

    void ValueEdit::selectAll() noexcept
    {
        line_.allSelected = !line_.buffer.empty();
        line_.caret = static_cast<int>(line_.buffer.size());
    }

    bool ValueEdit::key(const funkgui::KeyEvent& e)
    {
        using funkgui::Key;
        if (e.key == Key::enter || e.key == Key::escape || e.key == Key::tab)
            return false;
        // Cmd or Ctrl + A selects the whole text (funkgui's LineEdit leaves chords to its owner).
        if (e.key == Key::character && (e.mods.cmd || e.mods.ctrl) && (e.ch == U'a' || e.ch == U'A'))
        {
            selectAll();
            return true;
        }
        line_.key(e, kMaxChars);
        return true;
    }
}
