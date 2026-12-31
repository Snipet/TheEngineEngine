// ui/views/engine/EngineChoice.cpp: see EngineChoice.h.
#include "views/engine/EngineChoice.h"

#include "views/engine/EngineModel.h"
#include "views/engine/EngineName.h"
#include "views/engine/EngineSidebar.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <utility>

namespace tee::ui::engine
{
    const char* shapeName(Shape s)
    {
        static const char* const kNames[kShapes] = { "Inline", "V", "Flat", "W", "Rotary" };
        return kNames[static_cast<int>(s)];
    }

    const std::vector<Choice>& choices()
    {
        // each from the build named after it
        static const std::vector<Choice> all = {
            { Shape::row, 1, "", 0, { 0 }, { 0 },
              { 0 }, { 0 },
              { 0 } },   // ref-00-single
            { Shape::row, 2, "360 deg", 1, { 0 }, { 0, 0 },
              { 0, 0 }, { 0, 1 },
              { 0, 0.1 } },   // ref-01-twin-360
            { Shape::row, 2, "270 deg", 2, { 0 }, { 0, 0 },
              { 0, 90 }, { 0, 0 },
              { 0, 0.1 } },   // ref-02-twin-270
            { Shape::row, 2, "180 deg", 1, { 0 }, { 0, 0 },
              { 0, 180 }, { 0, 0 },
              { 0, 0.1 } },   // twin-180
            { Shape::row, 3, "", 4, { 0 }, { 0, 0, 0 },
              { 0, 120, 240 }, { 0, 0, 1 },
              { 0, 0.1, 0.2 } },   // ref-04-inline-3
            { Shape::row, 4, "Ordinary", 5, { 0 }, { 0, 0, 0, 0 },
              { 0, 180, 180, 0 }, { 0, 1, 0, 1 },
              { 0, 0.1, 0.2, 0.3 } },   // ref-05-inline-4
            { Shape::row, 4, "Crossplane", 7, { 0 }, { 0, 0, 0, 0 },
              { 0, 270, 90, 180 }, { 0, 1, 0, 1 },
              { 0, 0.1, 0.2, 0.3 } },   // ref-07-xplane-i4
            { Shape::row, 5, "", 8, { 0 }, { 0, 0, 0, 0, 0 },
              { 0, 216, 144, 72, 288 }, { 0, 0, 1, 0, 1 },
              { 0, 0.1, 0.2, 0.3, 0.4 } },   // ref-08-inline-5
            { Shape::row, 6, "", 10, { 0 }, { 0, 0, 0, 0, 0, 0 },
              { 0, 240, 120, 120, 240, 0 }, { 0, 1, 0, 1, 0, 1 },
              { 0, 0.1, 0.2, 0.3, 0.4, 0.5 } },   // ref-10-inline-6
            { Shape::row, 8, "", 10, { 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 },
              { 0, 180, 270, 90, 90, 270, 180, 0 }, { 0, 0, 1, 1, 0, 0, 1, 1 },
              { 0, 0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7 } },   // inline-8
            { Shape::vee, 2, "45 deg", 3, { 22.5, -22.5 }, { 0, 1 },
              { 22.5, 22.5 }, { 0, 0 },
              { 0, 0.033 } },   // ref-03-vtwin-45
            { Shape::vee, 2, "60 deg", 3, { 30, -30 }, { 0, 1 },
              { 30, 30 }, { 0, 0 },
              { 0, 0.033 } },   // vtwin-60
            { Shape::vee, 2, "90 deg", 2, { 45, -45 }, { 0, 1 },
              { 45, 45 }, { 0, 0 },
              { 0, 0.033 } },   // vtwin-90
            { Shape::vee, 4, "Even", 7, { 45, -45 }, { 0, 1, 0, 1 },
              { 45, 135, 45, 135 }, { 0, 0, 1, 1 },
              { 0, 0, 0.035, 0.035 } },   // bike-v4-screamer
            { Shape::vee, 4, "Uneven", 7, { 45, -45 }, { 0, 1, 0, 1 },
              { 45, 45, 225, 225 }, { 0, 0, 0, 1 },
              { 0, 0.033, 0.1, 0.133 } },   // v4-90
            { Shape::vee, 6, "60 deg", 9, { -30, 30 }, { 0, 1, 0, 1, 0, 1 },
              { 330, 270, 90, 30, 210, 150 }, { 0, 0, 0, 1, 1, 1 },
              { 0, 0.033, 0.1, 0.133, 0.2, 0.233 } },   // ref-09-v6-60
            { Shape::vee, 6, "90 deg", 9, { 45, -45 }, { 0, 1, 0, 1, 0, 1 },
              { 45, 75, 285, 315, 165, 195 }, { 0, 1, 1, 1, 0, 0 },
              { 0, 0.033, 0.1, 0.133, 0.2, 0.233 } },   // v6-90-split
            { Shape::vee, 6, "15 deg", 10, { 7.5, -7.5 }, { 0, 1, 0, 1, 0, 1 },
              { 7.5, 232.5, 127.5, 112.5, 247.5, 352.5 }, { 0, 1, 0, 1, 0, 1 },
              { 0, 0.05, 0.1, 0.15, 0.2, 0.25 } },   // vr6
            { Shape::vee, 8, "Crossplane", 12, { 45, -45 }, { 0, 1, 0, 1, 0, 1, 0, 1 },
              { 45, 45, 135, 135, 315, 315, 225, 225 }, { 0, 1, 0, 0, 1, 1, 1, 0 },
              { 0, 0.033, 0.1, 0.133, 0.2, 0.233, 0.3, 0.333 } },   // ref-12-v8-cross
            { Shape::vee, 8, "Flat-plane", 13, { -45, 45 }, { 0, 0, 0, 0, 1, 1, 1, 1 },
              { 315, 135, 135, 315, 315, 135, 135, 315 }, { 0, 1, 0, 1, 0, 1, 0, 1 },
              { 0, 0.1, 0.2, 0.3, 0.033, 0.133, 0.233, 0.333 } },   // ref-13-v8-flat
            { Shape::vee, 10, "", 14, { -45, 45 }, { 0, 0, 0, 0, 0, 1, 1, 1, 1, 1 },
              { 315, 27, 243, 99, 171, 333, 45, 261, 117, 189 }, { 0, 0, 1, 1, 0, 0, 1, 1, 1, 0 },
              { 0, 0.1, 0.2, 0.3, 0.4, 0.033, 0.133, 0.233, 0.333, 0.433 } },   // v10-90
            { Shape::vee, 12, "", 15, { -30, 30 }, { 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1 },
              { 330, 210, 90, 90, 210, 330, 330, 210, 90, 90, 210, 330 }, { 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1 },
              { 0, 0.1, 0.2, 0.3, 0.4, 0.5, 0.033, 0.133, 0.233, 0.333, 0.433, 0.533 } },   // ref-15-v12-60
            { Shape::vee, 16, "", 15, { -22.5, 22.5 }, { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 },
              { 337.5, 157.5, 247.5, 67.5, 67.5, 247.5, 157.5, 337.5, 337.5, 157.5, 247.5, 67.5, 67.5, 247.5, 157.5, 337.5 }, { 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1 },
              { 0, 0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.033, 0.133, 0.233, 0.333, 0.433, 0.533, 0.633, 0.733 } },   // v16-45
            { Shape::flat, 2, "", 1, { 90, -90 }, { 0, 1 },
              { 90, 270 }, { 0, 1 },
              { 0, 0 } },   // bike-boxer-twin
            { Shape::flat, 4, "", 6, { 90, -90 }, { 0, 1, 0, 1 },
              { 90, 270, 270, 90 }, { 0, 1, 0, 1 },
              { 0, 0.1, 0.2, 0.3 } },   // ref-06-flat-4
            { Shape::flat, 6, "", 11, { 90, -90 }, { 0, 0, 0, 1, 1, 1 },
              { 90, 210, 330, 270, 30, 150 }, { 0, 0, 1, 1, 1, 0 },
              { 0, 0.12, 0.24, 0.05, 0.17, 0.29 } },   // ref-11-flat-6
            { Shape::w, 12, "", 15, { -43.5, -28.5, 28.5, 43.5 }, { 0, 1, 0, 1, 0, 1, 2, 3, 2, 3, 2, 3 },
              { 316.5, 211.5, 76.5, 91.5, 196.5, 331.5, 328.5, 223.5, 88.5, 103.5, 208.5, 343.5 }, { 0, 1, 0, 1, 0, 1, 1, 0, 1, 0, 1, 0 },
              { 0, 0.05, 0.1, 0.15, 0.2, 0.25, 0.3, 0.35, 0.4, 0.45, 0.5, 0.55 } },   // w12
            { Shape::w, 16, "", 15, { -52.5, -37.5, 37.5, 52.5 }, { 0, 1, 0, 1, 0, 1, 0, 1, 2, 3, 2, 3, 2, 3, 2, 3 },
              { 307.5, 97.5, 217.5, 187.5, 37.5, 7.5, 127.5, 187.5, 307.5, 7.5, 127.5, 97.5, 217.5, 7.5, 37.5, 187.5 }, { 0, 1, 1, 0, 1, 0, 0, 1, 0, 1, 0, 1, 1, 0, 1, 0 },
              { 0, 0.05, 0.1, 0.15, 0.2, 0.25, 0.3, 0.35, 0.4, 0.45, 0.5, 0.55, 0.6, 0.65, 0.7, 0.75 } },   // w16
            { Shape::rotary, 2, "", 16, { 0 }, { 0, 0 },
              { 0, 180 }, { 0, 0 },
              { 0, 0.1 } },   // ref-16-rotary-2
            { Shape::rotary, 3, "", 16, { 0 }, { 0, 0, 0 },
              { 0, 240, 120 }, { 0, 0, 0 },
              { 0, 0.1, 0.2 } },   // rotary-3
            { Shape::rotary, 4, "", 16, { 0 }, { 0, 0, 0, 0 },
              { 0, 180, 270, 90 }, { 0, 0, 0, 0 },
              { 0, 0.1, 0.2, 0.3 } },   // rotary-4
        };
        return all;
    }

    std::vector<int> countsOf(Shape s)
    {
        std::vector<int> out;
        for (const Choice& c : choices())
            if (c.shape == s && (out.empty() || out.back() != c.count))
                out.push_back(c.count);
        return out;
    }

    std::vector<const Choice*> kindsOf(Shape s, int count)
    {
        std::vector<const Choice*> out;
        for (const Choice& c : choices())
            if (c.shape == s && c.count == count)
                out.push_back(&c);
        return out;
    }

    namespace
    {
        double get(const FieldDoc& doc, const std::string& path)
        {
            const int i = doc.find(path);
            return i < 0 ? kNaN : doc.get(i);
        }
        std::string at(const char* base, std::size_t i) { return std::string(base) + "[" + std::to_string(i) + "]"; }
        bool apart(double a, double b, double cycle)
        {
            const double d = wrap(a - b, cycle);
            return std::min(d, cycle - d) > 0.5;
        }
        std::size_t u(int i) { return static_cast<std::size_t>(i); }

        // How an engine fires, in order: the degrees to the next firing, and the angle of the bank that fires.
        using Beats = std::vector<std::pair<double, double>>;
        Beats beatsOf(std::vector<std::pair<double, double>> fired, double cycle)   // (when, its bank's angle)
        {
            for (auto& [at, angle] : fired)
                at = wrap(at, cycle);
            std::sort(fired.begin(), fired.end());
            Beats out;
            for (std::size_t i = 0; i < fired.size(); ++i)
            {
                const bool last = i + 1 == fired.size();
                out.emplace_back(fired[last ? 0 : i + 1].first + (last ? cycle : 0.0) - fired[i].first, fired[i].second);
            }
            return out;
        }
        // The same banks and the same firing. Which cylinder is called the first, how the banks are numbered, which way the
        // whole engine leans and the order along the crank that gives one firing make no other layout.
        bool isChoice(const Layout& l, const Choice& c)
        {
            const bool rotary = c.shape == Shape::rotary;
            if (rotary != (l.rotors > 0) || c.count != (rotary ? l.rotors : l.n))
                return false;
            const double cycle = rotary ? 360.0 : 720.0;   // (a rotor's three faces a turn apart: one turn says it)
            std::vector<std::pair<double, double>> has, wants;
            for (int k = 0; k < c.count; ++k)
            {
                has.emplace_back(l.fire[u(rotary ? 3 * k : k)], l.bankAngle[u(l.bank[u(rotary ? 3 * k : k)])]);
                const double angle = c.bankAngle[u(c.bank[u(k)])];
                wants.emplace_back(wrap(angle - c.pin[u(k)], 360.0) + 360.0 * c.fireRev[u(k)], angle);
            }
            const Beats a = beatsOf(has, cycle), b = beatsOf(wants, cycle);
            for (std::size_t from = 0; from < b.size(); ++from)
            {
                bool all = true;
                for (std::size_t i = 0; i < a.size() && all; ++i)
                {
                    const auto& [gap, angle] = b[(from + i) % b.size()];
                    all = std::fabs(a[i].first - gap) < 0.5 && !apart(a[i].second - a[0].second, angle - b[from].second, 360.0);
                }
                if (all)
                    return true;
            }
            return false;
        }

        Shape shapeOf(const Layout& l)
        {
            if (l.rotors > 0)
                return Shape::rotary;
            std::vector<double> fire, angle;
            for (int c = 0; c < l.n; ++c)
            {
                fire.push_back(l.fire[u(c)]);
                angle.push_back(l.bankAngle[u(l.bank[u(c)])]);
            }
            switch (engine_name::firesOf(fire, angle, l.cyc).stand)
            {
                case engine_name::Stand::row: return Shape::row;
                case engine_name::Stand::vr:
                case engine_name::Stand::vee: return Shape::vee;
                case engine_name::Stand::flat: return Shape::flat;
                case engine_name::Stand::w: return Shape::w;
            }
            return Shape::row;
        }
    }

    Chosen chosenOf(const FieldDoc& doc)
    {
        Chosen out;
        Layout l = layoutOf(doc);
        out.offered = std::isfinite(get(doc, "engine.custom")) && !l.twoStroke && doc.find("engine.layout") >= 0;
        out.listed = !l.custom && !l.twoStroke;
        if (l.custom && !l.ok)
        {
            out.refused = true;
            l = dialLayoutOf(doc);
        }
        out.known = !l.empty();
        if (!out.known)
            return out;
        out.shape = shapeOf(l);
        out.count = l.rotors > 0 ? l.rotors : l.n;
        const Layout dial = dialLayoutOf(doc);
        out.likeDial = !dial.empty() && shapeOf(dial) == out.shape && (dial.rotors > 0 ? dial.rotors : dial.n) == out.count;
        if (!l.twoStroke)
            for (const Choice& c : choices())
                if (isChoice(l, c))
                {
                    out.choice = &c;
                    break;
                }
        return out;
    }

    bool choose(FieldDoc& doc, const Choice& to, std::string* why)
    {
        const Chosen now = chosenOf(doc);
        const auto no = [&](const char* w) {
            if (why != nullptr)
                *why = w;
            return false;
        };
        if (!now.offered)
            return no("A two-stroke's cylinders stand in a row: set Cycle to four-stroke to choose a layout.");
        if (now.choice == &to && !now.refused)
            return true;
        const EngineSize size = sizeOf(doc);
        if (!size.known())
            return no("This build does not say how large its cylinders are.");
        const bool rotary = to.shape == Shape::rotary, was = size.kind == SizeKind::rotary;
        const double dial = get(doc, "engine.layout");
        // a listed engine's redline is its layout's: kept, as its cylinders are
        const double redline = now.listed ? presetRedlineRpm(doc, static_cast<int>(std::lround(dial)), size.stroke) : kNaN;
        double bore = size.bore, stroke = size.stroke;
        if (was)
        {
            // a chamber's volume as a cylinder's, of the shape the build last had
            const double b = get(doc, "engine.bore"), s = get(doc, "engine.stroke"), d = get(doc, "engine.boreStroke");
            const double over = b > 0.0 && s > 0.0 ? b / s : d > 0.0 ? d : 1.0;
            stroke = std::cbrt(4.0 * size.swept / (kPi * over * over));
            bore = over * stroke;
        }

        doc.beginGesture();
        const auto put = [&](const std::string& path, double v) {
            if (const int i = doc.find(path); i >= 0)
                doc.set(i, v);
        };
        put("engine.custom", 1.0);
        put("engine.cycle", 0.0);   // what the rows are for runs as a four-stroke: a listed engine and a rotary never read it
        put("engine.layout", to.listed);
        put("engine.rotors", rotary ? to.count : 0.0);
        put("engine.cylinders", to.count);
        for (std::size_t b = 0; b < u(kMaxBanks); ++b)
            put(at("engine.bankAngle", b), b < to.bankAngle.size() ? to.bankAngle[b] : 0.0);
        for (std::size_t c = 0; c < u(kMaxCyl); ++c)
        {
            const bool in = c < u(to.count);
            put(at("engine.bank", c), in ? to.bank[c] : 0.0);
            put(at("engine.pin", c), in ? to.pin[c] : 0.0);
            put(at("engine.fireRev", c), in ? to.fireRev[c] : 0.0);
            put(at("engine.place", c), in ? to.place[c] : 0.0);
        }
        if (!rotary)
        {
            put("engine.bore", bore);
            put("engine.stroke", stroke);
        }
        // (the simulator sizes a chamber as the dial over two, whatever the rotors)
        put("engine.displacement", std::clamp((rotary ? 2 : to.count) * size.swept, 0.00005, 0.03));
        if (std::isfinite(redline))
            put("engine.redlineSpeed", redline * kPi / 30.0);
        // the headers as the layout has them: joins set for other cylinders leave some of these with no pipe
        put("exhaust.sides", 0.0);
        for (std::size_t p = 0; doc.find(at("exhaust.primaryTo", p)) >= 0; ++p)
            put(at("exhaust.primaryTo", p), -2.0);
        for (std::size_t p = 0; doc.find(at("exhaust.collectorTo", p)) >= 0; ++p)
            put(at("exhaust.collectorTo", p), -1.0);
        doc.endGesture();
        return true;
    }

    bool chooseById(FieldDoc& doc, const std::string& id, std::string* why)
    {
        const Chosen now = chosenOf(doc);
        const std::size_t dot = id.find('.');
        const std::string row = id.substr(0, dot);
        const int n = dot == std::string::npos ? -1 : std::atoi(id.c_str() + dot + 1);
        std::vector<const Choice*> kinds;
        std::size_t k = 0;
        if (row == "shape" && n >= 0 && n < kShapes)
        {
            const Shape shape = static_cast<Shape>(n);
            if (shape == now.shape && now.choice != nullptr)
                return choose(doc, *now.choice, why);
            int count = 0;   // the nearest, the larger of two as near
            for (const int c : countsOf(shape))
                if (count == 0 || std::abs(c - now.count) <= std::abs(count - now.count))
                    count = c;
            kinds = kindsOf(shape, count);
        }
        else if (row == "count")
        {
            if (n == now.count && now.choice != nullptr)
                return choose(doc, *now.choice, why);
            kinds = kindsOf(now.shape, n);
        }
        else if (row == "kind" && n >= 0)
        {
            kinds = kindsOf(now.shape, now.count);
            k = static_cast<std::size_t>(n);
        }
        if (k < kinds.size())
            return choose(doc, *kinds[k], why);
        if (why != nullptr)
            *why = "No such layout: " + id;
        return false;
    }
}
