// ui/views/engine/EngineSidebar.cpp: what ENGINE's sidebar shows and does (EngineSidebar.h). Every rule here is read
// from sim/ (the table in docs/handoffs/u2-engine-sidebar.md section 1), not from the fields' labels.
#include "views/engine/EngineSidebar.h"

#include "views/engine/TwoStroke.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

namespace tee::ui::engine
{
    namespace
    {
        constexpr double kRpm = 30.0 / kPi;   // rad/s to rpm

        double get(const FieldDoc& doc, const std::string& path)
        {
            const int i = doc.find(path);
            return i < 0 ? kNaN : doc.get(i);
        }
        bool has(const FieldDoc& doc, const std::string& path) { return doc.find(path) >= 0; }
        std::string at(const char* base, int i) { return std::string(base) + "[" + std::to_string(i) + "]"; }

        // The state the sidebar is drawn for.
        struct State
        {
            EngineSize size;
            bool custom = false, rotary = false, two = false, physicalFriction = false;
            int n = 0;          // a custom piston engine's cylinders (the fields' count), a custom rotary's rotors
            int banks = 1;      // the banks a custom piston engine's cylinders stand in
        };
        State stateOf(const FieldDoc& doc)
        {
            State s;
            s.size = sizeOf(doc);
            s.custom = s.size.custom;
            s.rotary = s.size.kind == SizeKind::rotary;
            s.two = s.size.kind == SizeKind::twoStroke;
            // friction by part: a custom engine, or card H's burn (engine.fm physicalFriction)
            s.physicalFriction = s.custom || get(doc, "fuel.model") >= 0.5;
            const double cyl = get(doc, "engine.cylinders");
            s.n = s.rotary ? s.size.count : (std::isfinite(cyl) ? std::clamp(static_cast<int>(std::lround(cyl)), 1, kMaxCyl) : 0);
            for (int c = 0; c < s.n && !s.rotary; ++c)
            {
                const double b = get(doc, at("engine.bank", c));
                if (std::isfinite(b))
                    s.banks = std::max(s.banks, std::clamp(static_cast<int>(std::lround(b)), 0, kMaxBanks - 1) + 1);
            }
            return s;
        }

        void put(FieldDoc& doc, const std::string& path, double v)
        {
            const int i = doc.find(path);
            if (i >= 0)
                doc.set(i, v);
        }

        const char* kFriction[] = { "engine.fricConst", "engine.fricPeak", "engine.fricSpeed", "engine.fricSpeed2",
                                    "engine.fricBearing", "engine.frictionValvetrain", "engine.alternator", "engine.airCon" };
        const char* kAlways[] = { "engine.compression", "engine.flywheel", "engine.idleTrim", "engine.redlineTrim",
                                  "engine.rough", "engine.benchLoad", "engine.wallHeat" };
        const char* kRotaryPorts[] = { "engine.portExOpen", "engine.portExDur", "engine.portInOpen", "engine.portInDur" };

        std::string litres(double m3)
        {
            char b[48];
            std::snprintf(b, sizeof b, "%.2f L", m3 * 1000.0);
            return b;
        }
        std::string cc(double m3)
        {
            char b[48];
            std::snprintf(b, sizeof b, "%.0f cc", m3 * 1.0e6);
            return b;
        }
        std::string mm(double m)
        {
            char b[32];
            std::snprintf(b, sizeof b, "%.1f", m * 1000.0);
            return b;
        }
        const char* noun(int n, bool rotors) { return rotors ? (n == 1 ? "rotor" : "rotors") : (n == 1 ? "cylinder" : "cylinders"); }
    }

    // ---- what is shown ---------------------------------------------------------------------------------------------------
    std::vector<std::string> liveFields(const FieldDoc& doc)
    {
        const State s = stateOf(doc);
        std::vector<std::string> out;
        const auto add = [&](const std::string& p) {
            if (has(doc, p) && std::find(out.begin(), out.end(), p) == out.end())
                out.push_back(p);
        };
        // the layout dial: a preset's layout; a custom engine's "based on" (its headers, idle, redline base, inertia)
        add("engine.layout");
        if (!s.custom)
        {
            add("engine.displacement");
            if (!s.rotary)
                add("engine.boreStroke");
        }
        else if (s.rotary)
        {
            add("engine.rotors");
            add("engine.bankAngle[0]");
            for (int r = 0; r < s.size.count; ++r)
            {
                add(at("engine.pin", r));
                add(at("engine.place", r));
            }
            add("engine.displacement");
            for (const char* p : kRotaryPorts)
                add(p);
        }
        else
        {
            add("engine.cycle");
            add("engine.rotors");
            if (s.two)
            {
                add("engine.tsCylinders");
                add("engine.tsFiring");
            }
            else
            {
                add("engine.cylinders");
                for (int b = 0; b < s.banks; ++b)
                    add(at("engine.bankAngle", b));
                for (int c = 0; c < s.n; ++c)
                    for (const char* f : { "engine.bank", "engine.pin", "engine.fireRev", "engine.place" })
                        add(at(f, c));
            }
            if (s.size.byBoreStroke || s.two)
            {
                add("engine.bore");
                add("engine.stroke");
            }
            if (!s.size.byBoreStroke)
            {
                add("engine.displacement");
                add("engine.boreStroke");
            }
            add("engine.rodLength");
            add("engine.pistonMass");
            add("engine.rodMass");
            add("engine.rodRecip");
            add("engine.balance1");
            add("engine.balance2");
        }
        for (const char* p : kAlways)
            add(p);
        if (s.custom)
        {
            add("engine.flywheelInertia");
            add("engine.redlineSpeed");
        }
        if (s.physicalFriction)
            for (const char* p : kFriction)
                add(p);
        // card T's own (its ports, crankcase, burn, chamber, silencer): every engine.ts* field
        if (s.two)
            for (int i = 0; i < doc.count(); ++i)
            {
                const std::string& p = doc.info(i).path;
                if (p.rfind("engine.ts", 0) == 0)
                    add(p);
            }
        return out;
    }

    std::string hiddenReason(const FieldDoc& doc, const std::string& path)
    {
        const std::vector<std::string> live = liveFields(doc);
        if (std::find(live.begin(), live.end(), path) != live.end())
            return {};
        const State s = stateOf(doc);
        const auto is = [&](std::initializer_list<const char*> names) {
            for (const char* n : names)
                if (path == n || path.rfind(std::string(n) + "[", 0) == 0)
                    return true;
            return false;
        };
        if (path.rfind("engine.ts", 0) == 0)
            return s.rotary ? "A rotary stays a four-stroke: the two-stroke's settings are not used."
                 : !s.custom ? "The two-stroke is a kind of your own engine: press MY OWN ENGINE, then set Cycle."
                             : "Used when Cycle is Two-stroke.";
        if (!s.custom)
            return "Part of your own engine: press MY OWN ENGINE to set it. A layout from the list has its own.";
        if (s.rotary)
        {
            if (is({ "engine.bore", "engine.stroke", "engine.rodLength", "engine.boreStroke", "engine.pistonMass",
                     "engine.rodMass", "engine.rodRecip", "engine.balance1", "engine.balance2" }))
                return "A rotary has no pistons: no bore, stroke or rods.";
            if (is({ "engine.cylinders", "engine.bank", "engine.fireRev", "engine.cycle" }))
                return "A rotary is its rotors: Rotors says how many, each rotor's pin where it fires.";
            return "Not used by this rotary.";
        }
        if (is({ "engine.portExOpen", "engine.portExDur", "engine.portInOpen", "engine.portInDur" }))
            return "A rotary's ports: used when Rotors is above 0.";
        if (s.two && is({ "engine.cylinders", "engine.bank", "engine.pin", "engine.fireRev", "engine.place", "engine.bankAngle" }))
            return "A two-stroke's cylinders stand in a row: its own Cylinders and Firing say how many and how they fire.";
        if (is({ "engine.displacement", "engine.boreStroke" }) && s.size.byBoreStroke)
            return "The size is the bore and stroke: the displacement is worked out from them (press SIZE BY DISPLACEMENT "
                   "INSTEAD to set it).";
        if (is({ "engine.bore", "engine.stroke" }))
            return "Bore and stroke are 0 in this build: the displacement and bore / stroke size each cylinder (press SET "
                   "BORE AND STROKE INSTEAD).";
        if (is({ "engine.bank", "engine.pin", "engine.fireRev", "engine.place", "engine.bankAngle" }))
            return "Beyond this engine's cylinders or banks.";
        if (is({ "engine.fricConst", "engine.fricPeak", "engine.fricSpeed", "engine.fricSpeed2", "engine.fricBearing",
                 "engine.frictionValvetrain", "engine.alternator", "engine.airCon" }))
            return "Friction by part is your own engine's, or the physical burn's.";
        return "Not used by this engine.";
    }

    // ---- the actions -----------------------------------------------------------------------------------------------------
    double presetRedlineRpm(const FieldDoc& doc, int preset, double stroke)
    {
        // core/layouts.fm rl[17]
        static const double kRedline[kPresetCount] = { 8500, 9500, 10000, 5800, 7000, 7000, 6800, 14000, 6800,
                                                       6800, 7000, 8500, 6500, 9000, 8500, 8500, 9000 };
        if (preset < 0 || preset >= kPresetCount)
            return kNaN;
        const double rl = kRedline[preset];
        // a diesel (fuel.kind not 0): engine.fm boreStroke(): min(0.6 rl, 405 / stroke)
        if (get(doc, "fuel.kind") >= 0.5 && std::isfinite(stroke) && stroke > 0.0)
            return std::min(0.6 * rl, 405.0 / std::max(stroke, 0.01));
        return rl;
    }

    namespace
    {
        int dialPreset(const FieldDoc& doc)
        {
            const double v = fieldValue(doc, EF::layout);
            return std::isfinite(v) ? std::clamp(static_cast<int>(std::lround(v)), 0, kPresetCount - 1) : -1;
        }
    }

    namespace
    {
        // What MY OWN ENGINE writes, in order (path, value): the dial's layout as a custom engine of the same cylinders,
        // banks, crank pins and firing, the same bore and stroke and redline, four-stroke.
        std::vector<std::pair<std::string, double>> toCustomWrites(const FieldDoc& doc)
        {
            std::vector<std::pair<std::string, double>> w;
            const State s = stateOf(doc);
            const int k = dialPreset(doc);
            if (k < 0)
                return w;
            const Layout p = presetLayout(k);
            w.push_back({ "engine.custom", 1.0 });
            w.push_back({ "engine.cycle", 0.0 });   // a cycle 1 the preset never read stays unread: four-stroke, as it ran
            if (p.rotors > 0)
            {
                w.push_back({ "engine.rotors", p.rotors });
                w.push_back({ "engine.cylinders", p.rotors });
                w.push_back({ "engine.bankAngle[0]", 0.0 });
                for (int r = 0; r < p.rotors; ++r)
                    w.push_back({ at("engine.pin", r), p.pin[static_cast<std::size_t>(r)] });
            }
            else
            {
                w.push_back({ "engine.rotors", 0.0 });
                w.push_back({ "engine.cylinders", p.n });
                for (int b = 0; b < kMaxBanks; ++b)
                    w.push_back({ at("engine.bankAngle", b), b < p.banks ? p.bankAngle[static_cast<std::size_t>(b)] : 0.0 });
                // each cylinder's revolution so that layout.fm's derivation gives the preset's firing: its top centre
                // (the bank's angle less its pin) and cylinder 1's differ by its firing angle, less a turn where the
                // second
                const auto tdc = [&](int c) {
                    const auto i = static_cast<std::size_t>(c);
                    return wrap(p.bankAngle[static_cast<std::size_t>(p.bank[i])] - p.pin[i], 360.0);
                };
                for (int c = 0; c < p.n; ++c)
                {
                    const auto i = static_cast<std::size_t>(c);
                    const double d = wrap(p.fire[i] + tdc(0) - tdc(c), 720.0);
                    w.push_back({ at("engine.bank", c), p.bank[i] });
                    w.push_back({ at("engine.pin", c), p.pin[i] });
                    w.push_back({ at("engine.fireRev", c), d > 180.0 && d < 540.0 ? 1.0 : 0.0 });
                }
                // the same cylinder: the bore and stroke the dials give it (the 30 cc..5 L hold included)
                w.push_back({ "engine.bore", s.size.bore });
                w.push_back({ "engine.stroke", s.size.stroke });
            }
            // the same redline: the preset's table's (engine.fm: a custom engine's redlineSpeed, else 25 m/s of piston)
            const double rl = presetRedlineRpm(doc, k, s.size.stroke);
            if (std::isfinite(rl))
                w.push_back({ "engine.redlineSpeed", rl / kRpm });
            return w;
        }

        // The own engine the build already holds, in words ("6 cylinders, 83.0 x 92.0 mm"), when the press would replace
        // it with another: its count, a pin, a bank, a firing revolution, its bore or stroke unlike what is written.
        // "" when the custom fields hold nothing of a person's (the Spec's defaults: 8 cylinders, every pin 0, no bore)
        // or the same engine.
        std::string earlierOwnEngine(const FieldDoc& doc, const std::vector<std::pair<std::string, double>>& writes)
        {
            const double cyl = get(doc, "engine.cylinders"), rotors = get(doc, "engine.rotors");
            const double bore = get(doc, "engine.bore"), stroke = get(doc, "engine.stroke");
            const int n = std::isfinite(cyl) ? std::clamp(static_cast<int>(std::lround(cyl)), 1, kMaxCyl) : 0;
            const int rot = std::isfinite(rotors) && rotors >= 0.5 ? static_cast<int>(std::lround(rotors)) : 0;
            // anything of a person's in the custom fields?
            bool own = rot > 0 || (std::isfinite(bore) && bore > 0.0) || (std::isfinite(stroke) && stroke > 0.0);
            for (int c = 0; c < kMaxCyl && !own; ++c)
                own = get(doc, at("engine.pin", c)) != 0.0 || get(doc, at("engine.bank", c)) != 0.0
                      || get(doc, at("engine.fireRev", c)) != 0.0;
            for (int b = 0; b < kMaxBanks && !own; ++b)
                own = get(doc, at("engine.bankAngle", b)) != 0.0;
            if (!own)
                return {};
            // would the press change it? (the count, the crank, the cylinder: not custom, cycle and redline, which the
            // words say on their own)
            bool differs = false;
            for (const auto& [path, v] : writes)
            {
                if (path == "engine.custom" || path == "engine.cycle" || path == "engine.redlineSpeed")
                    continue;
                const double now = get(doc, path);
                if (std::isfinite(now) && std::fabs(now - v) > 1e-9 * std::max(1.0, std::fabs(v)))
                    differs = true;
            }
            if (!differs)
                return {};
            std::string w = rot > 0 ? std::to_string(rot) + " " + noun(rot, true) : std::to_string(n) + " " + noun(n, false);
            if (rot == 0 && std::isfinite(bore) && bore > 0.0 && std::isfinite(stroke) && stroke > 0.0)
                w += ", " + mm(bore) + " x " + mm(stroke) + " mm";
            return w;
        }
    }

    std::string toCustomWords(const FieldDoc& doc)
    {
        const State s = stateOf(doc);
        if (s.custom)
            return {};
        const int k = dialPreset(doc);
        if (k < 0)
            return "This build has no layout dial to start from.";
        const Layout p = presetLayout(k);
        std::string w = "Starts from this " + p.name + ": ";
        if (p.rotors > 0)
            w += std::to_string(p.rotors) + " rotors, " + cc(s.size.swept) + " a chamber";
        else
            w += std::to_string(p.n) + " " + noun(p.n, false) + ", " + mm(s.size.bore) + " x " + mm(s.size.stroke)
                 + " mm, its firing order";
        const double rl = presetRedlineRpm(doc, k, s.size.stroke);
        if (std::isfinite(rl))
        {
            char b[48];
            std::snprintf(b, sizeof b, " and its %.0f rpm redline", rl);
            w += b;
        }
        w += ".";
        // what the press replaces, said before it (the lead's ruling, 29 Nov: no work destroyed silently; one undo
        // brings it back)
        if (const std::string earlier = earlierOwnEngine(doc, toCustomWrites(doc)); !earlier.empty())
            w += " Your earlier own engine, " + earlier + ", will be replaced by this " + p.name + "'s (Undo brings it back).";
        if (get(doc, "engine.cycle") >= 0.5)
            w += " The build was set as a two-stroke: it runs as the four-stroke it is now.";
        w += " Friction is then worked out part by part, and the pistons' weight loads the crank: expect a few percent off "
             "the torque.";
        return w;
    }

    bool toCustom(FieldDoc& doc, std::string* why)
    {
        const State s = stateOf(doc);
        const int k = dialPreset(doc);
        const auto no = [&](const char* w) {
            if (why != nullptr)
                *why = w;
            return false;
        };
        if (s.custom)
            return no("It is your own engine already.");
        if (k < 0 || !has(doc, "engine.custom"))
            return no("This build has no layout dial or no custom engine to make.");
        const auto writes = toCustomWrites(doc);
        doc.beginGesture();
        for (const auto& [path, v] : writes)
            put(doc, path, v);
        doc.endGesture();
        return true;
    }

    std::string toPresetWords(const FieldDoc& doc)
    {
        const State s = stateOf(doc);
        if (!s.custom)
            return {};
        const int k = dialPreset(doc);
        if (k < 0)
            return "This build has no layout dial to go back to.";
        const Layout p = presetLayout(k);
        std::string w = "The engine becomes the " + p.name + " from the list: your ";
        if (s.rotary)
            w += std::to_string(s.size.count) + " " + noun(s.size.count, true) + ", their pins";
        else if (s.two)
            w += "two-stroke's " + std::to_string(s.size.count) + " " + noun(s.size.count, false) + ", its ports";
        else
            w += std::to_string(s.n) + " " + noun(s.n, false) + ", their banks and crank";
        w += ", the rod, the weights, the redline and the friction by part are kept in the build but not used.";
        if (s.size.known())
        {
            const int n = p.rotors > 0 ? p.rotors : p.n;
            const double each = p.rotors > 0 ? s.size.total / n : s.size.total / n;
            w += " Its size stays " + litres(s.size.total) + " (" + cc(each) + " a " + (p.rotors > 0 ? "chamber" : "cylinder");
            if (!s.rotary && std::isfinite(s.size.swept) && std::fabs(each - s.size.swept) > 0.5e-6)
                w += " instead of " + cc(s.size.swept);
            w += ").";
        }
        if (s.two)
            w += " It stops being a two-stroke.";
        if (s.rotary && p.rotors == 0)
            w += " It stops being a rotary.";
        else if (s.rotary && s.size.count != 2)
            w += " The list's rotary has two rotors.";
        return w;
    }

    bool toPreset(FieldDoc& doc, std::string* why)
    {
        const State s = stateOf(doc);
        if (!s.custom)
        {
            if (why != nullptr)
                *why = "It is a layout from the list already.";
            return false;
        }
        const int k = dialPreset(doc);
        const Layout p = k >= 0 ? presetLayout(k) : Layout{};
        doc.beginGesture();
        put(doc, "engine.custom", 0.0);
        if (s.size.known())
        {
            // the size kept: the list's rotary's two chambers, or the total over the list's cylinders
            const double total = p.rotors > 0 && s.rotary ? 2.0 * s.size.swept : s.size.total;
            put(doc, "engine.displacement", std::clamp(total, 0.00005, 0.03));
            if (std::isfinite(s.size.bore) && std::isfinite(s.size.stroke) && s.size.stroke > 0.0)
                put(doc, "engine.boreStroke", std::clamp(s.size.bore / s.size.stroke, 0.5, 2.0));
        }
        doc.endGesture();
        return true;
    }

    bool sizeByDisplacement(FieldDoc& doc, std::string* why)
    {
        const State s = stateOf(doc);
        const auto no = [&](const std::string& w) {
            if (why != nullptr)
                *why = w;
            return false;
        };
        if (s.size.kind != SizeKind::customBore)
            return no(s.two ? "A two-stroke needs its bore and stroke." : "The size is not set by the bore and stroke here.");
        const double bs = s.size.bore / s.size.stroke;
        if (bs < 0.5 || bs > 2.0)
        {
            char b[160];
            std::snprintf(b, sizeof b, "Bore over stroke is %.2f: the bore / stroke dial goes from 0.50 to 2.00, so this "
                                       "cylinder cannot be said by the dials.", bs);
            return no(b);
        }
        doc.beginGesture();
        put(doc, "engine.displacement", std::clamp(s.size.total, 0.00005, 0.03));
        put(doc, "engine.boreStroke", bs);
        put(doc, "engine.bore", 0.0);
        put(doc, "engine.stroke", 0.0);
        doc.endGesture();
        return true;
    }

    bool sizeByBoreStroke(FieldDoc& doc, std::string* why)
    {
        const State s = stateOf(doc);
        if (s.size.kind != SizeKind::customDials && !(s.two && !s.size.byBoreStroke))
        {
            if (why != nullptr)
                *why = "The size is not set by the dials here.";
            return false;
        }
        doc.beginGesture();
        put(doc, "engine.bore", s.size.bore);
        put(doc, "engine.stroke", s.size.stroke);
        doc.endGesture();
        return true;
    }
}
