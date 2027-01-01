// ui/views/engine/EngineSidebar.cpp: what ENGINE's sidebar shows and does (EngineSidebar.h). Every rule here is read
// from sim/ (the table in docs/handoffs/u2-engine-sidebar.md section 1), not from the fields' labels.
#include "views/engine/EngineSidebar.h"

#include "views/engine/CrankTurn.h"
#include "views/engine/EngineChoice.h"
#include "views/engine/EngineOf.h"
#include "views/engine/PageText.h"
#include "views/engine/TwoStroke.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <utility>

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
        // Every engine field the sidebar places by its state (an array by its name): a field it does not know (a
        // build's, a stand-in's) is never hidden for want of a reason; it is shown under MORE.
        bool known(const std::string& path)
        {
            static const char* const kKnown[] = {
                "engine.layout", "engine.displacement", "engine.boreStroke", "engine.bore", "engine.stroke", "engine.custom",
                "engine.cycle", "engine.rotors", "engine.cylinders", "engine.bankAngle", "engine.bank", "engine.pin",
                "engine.fireRev", "engine.place", "engine.rodLength", "engine.pistonMass", "engine.rodMass",
                "engine.rodRecip", "engine.balance1", "engine.balance2", "engine.flywheelInertia", "engine.redlineSpeed",
                "engine.portExOpen", "engine.portExDur", "engine.portInOpen", "engine.portInDur", "engine.fricConst",
                "engine.fricPeak", "engine.fricSpeed", "engine.fricSpeed2", "engine.fricBearing", "engine.frictionValvetrain",
                "engine.alternator", "engine.airCon", "engine.compression", "engine.flywheel", "engine.idleTrim",
                "engine.redlineTrim", "engine.rough", "engine.benchLoad", "engine.wallHeat" };
            if (path.rfind("engine.ts", 0) == 0)
                return true;
            const std::string base = path.substr(0, path.find('['));
            for (const char* k : kKnown)
                if (base == k)
                    return true;
            return false;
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
        // under ECU model Maps with a limiter speed, TUNE's limiter IS the redline: the trim and your Redline are not read
        const bool limited = revLimitOf(doc).source == RevSource::limiter;
        for (const char* p : kAlways)
            if (!(limited && std::string(p) == "engine.redlineTrim"))
                add(p);
        for (int i = 0; i < doc.count(); ++i)
            if (doc.info(i).path.rfind("engine.", 0) == 0 && !known(doc.info(i).path))
                add(doc.info(i).path);
        if (s.custom)
        {
            add("engine.flywheelInertia");
            if (!limited)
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
        if (path == "engine.redlineTrim" || (path == "engine.redlineSpeed" && s.custom))
            if (const RevLimit r = revLimitOf(doc); r.source == RevSource::limiter)
            {
                char b[160];
                std::snprintf(b, sizeof b, "TUNE's limiter speed (%.0f rpm) is the redline while it is set (ECU model Maps): "
                              "this is not used.", r.base);
                return b;
            }
        if (path == "engine.custom")
            return "Set by the layout chosen at the top: the engine is this build's own once another is.";
        if (path.rfind("engine.ts", 0) == 0)
            return s.rotary ? "A rotary stays a four-stroke: the two-stroke's settings are not used."
                 : !s.custom ? "A two-stroke starts from this build's own crank: under BY HAND press SET THIS CRANK HERE, then set Cycle."
                             : "Used when Cycle is Two-stroke.";
        if (!s.custom)
            return "This layout has its own. To set it: choose another layout, or press SET THIS CRANK HERE, under BY HAND.";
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
        // What SET THIS CRANK HERE writes, in order (path, value): the dial's layout as a custom engine of the same cylinders,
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
        // (no writes given: whatever it holds, which any other layout replaces)
        std::string earlierOwnEngine(const FieldDoc& doc, const std::vector<std::pair<std::string, double>>& writes = {})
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
            bool differs = writes.empty();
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

    namespace
    {
        // A press's words in two parts: what the press does (the button's hover help) and what it would replace or end
        // (said on the page, before the press: requirement 4, nothing changed silently)
        enum class Said { does, warns, all };
    }

    static std::string customWords(const FieldDoc& doc, Said said)
    {
        const State s = stateOf(doc);
        if (s.custom)
            return {};
        const int k = dialPreset(doc);
        if (k < 0)
            return "This build has no layout dial to start from.";
        const Layout p = presetLayout(k);
        std::string w = "Starts from this " + p.name + ": ", warn;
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
        w += ". Friction is then worked out part by part, and the pistons' weight loads the crank: expect a few percent "
             "off the torque.";
        // what the press replaces, said before it (the lead's ruling, 29 Nov: no work destroyed silently; one undo
        // brings it back)
        if (const std::string earlier = earlierOwnEngine(doc, toCustomWrites(doc)); !earlier.empty())
            warn += " Your earlier own engine, " + earlier + ", will be replaced by this " + p.name + "'s (Undo brings it back).";
        if (get(doc, "engine.cycle") >= 0.5)
            warn += " The build was set as a two-stroke: it runs as the four-stroke it is now.";
        return said == Said::does ? w : said == Said::warns ? (warn.empty() ? warn : warn.substr(1)) : w + warn;
    }
    std::string toCustomWords(const FieldDoc& doc) { return customWords(doc, Said::all); }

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

namespace tee::ui::engine
{
    namespace
    {
        // The figures of the size as results: the displacement in litres and cc (cubic inches too when the person's
        // volume unit is ci), a cylinder's or a chamber's, the bore and stroke when they are worked out.
        Outline sizeResults(const EngineSize& z, const Units& units)
        {
            Outline out;
            if (!z.known())
                return { outline::result("Displacement", "-") };
            const bool ci = std::string(units.unit(Quantity::volume).name) == "ci";
            if (z.kind == SizeKind::rotary)
            {
                char v[64];
                std::snprintf(v, sizeof v, "%.2f L (%d x %.0f cc)", z.total * 1000.0, z.count, z.swept * 1.0e6);
                out.push_back(outline::result("Displacement", v));
                out.push_back(outline::result("Counted as a four-stroke", litresText(z.fourStroke, ci)));
                return out;
            }
            if (z.byBoreStroke)
                out.push_back(outline::result("Displacement", litresText(z.total, ci)));   // worked out: the headline
            else
            {
                // Displacement is the dial above: no second row of that name (the lead, 29 Nov). Only what the dial does
                // not say: what it runs as when the hold moved it, else the other unit.
                if (std::isfinite(z.dial) && std::fabs(z.dial - z.total) > 0.5e-6)
                    out.push_back(outline::result("Runs as", litresText(z.total, ci)));
                else if (ci)
                    out.push_back(outline::result("In litres", litresText(z.total, false)));
                else
                {
                    char c[48];
                    std::snprintf(c, sizeof c, "%.0f cc", z.total * 1.0e6);
                    out.push_back(outline::result("In cc", c));
                }
            }
            char each[48];
            std::snprintf(each, sizeof each, "%.0f cc", z.swept * 1.0e6);
            out.push_back(outline::result(z.count == 1 ? "The cylinder" : "A cylinder", each));
            if (!z.byBoreStroke && std::isfinite(z.bore))
            {
                char bs[48];
                std::snprintf(bs, sizeof bs, "%.1f x %.1f mm", z.bore * 1000.0, z.stroke * 1000.0);
                out.push_back(outline::result("Bore x stroke", bs));
            }
            return out;
        }

        // The redline the engine runs to, and in words where it comes from (docs/handoffs/u2-rev-limits.md): one figure,
        // the one TUNE and CAR quote too
        Outline redlineResult(const FieldDoc& doc, const Units& units)
        {
            const RevLimit r = revLimitOf(doc);
            if (!r.known())
                return {};   // the document cannot say (a stand-in without the custom switch): no row
            const auto rpm = [&](double v) { return units.format(Quantity::rotation, v / kRpm, 0); };   // v in rpm
            const auto with = [&](const char* label, const std::string& words) {
                Outline out{ outline::result(label, rpm(r.rpm)) };
                pages::add(out, pages::words(words));
                return out;
            };
            std::string trim;
            if (std::fabs(r.trim) >= 0.5)
            {
                char b[32];
                std::snprintf(b, sizeof b, ", trim %+.0f rpm", r.trim);
                trim = b;
            }
            std::string from;
            switch (r.source)
            {
                case RevSource::limiter:
                {
                    // what the person set here and does not get, by its figure, and where the one in force is set
                    const double own = get(doc, "engine.redlineSpeed");
                    const std::string mine = std::isfinite(own) && own > 0.0 && get(doc, "engine.custom") >= 0.5
                                                 ? "your Redline (" + rpm(own * kRpm) + ")"
                                                 : "this engine's own redline";
                    from = "Set by TUNE's limiter speed (TUNE, Limiter; ECU model Maps). While it is set, " + mine
                           + " and the trim are not used.";
                    break;
                }
                case RevSource::ownRedline: from = "Your Redline" + trim + "."; break;
                case RevSource::ownPistonSpeed:
                    from = std::string("No Redline set: your pistons at ") + (get(doc, "fuel.kind") >= 0.5 ? "13.5" : "25")
                           + " m/s" + trim + ".";
                    break;
                case RevSource::diesel:
                    from = "A diesel: the " + r.layout + "'s, held to " + rpm(r.base) + " by its stroke" + trim + ".";
                    break;
                case RevSource::layout: from = "The " + r.layout + "'s " + rpm(r.base) + trim + "."; break;
                case RevSource::none: break;
            }
            if (r.floored)
                from += r.source == RevSource::limiter ? " At least the idle + 200 rpm." : " At least the idle + 1500 rpm "
                                                                                           "(higher while cold).";
            // a diesel's governor holds it under that (item 19): the figure is its high idle, and the redline above it is
            // said as one the engine never reaches
            if (r.capped)
            {
                char d[48];
                const double droop = get(doc, "ecu.droop");
                std::snprintf(d, sizeof d, "%.1f", 100.0 * std::max(std::isfinite(droop) ? droop : 0.0, 0.005));
                const std::string by = r.capFromRated ? "its Rated speed + " + std::string(d) + " % droop" : "its High idle";
                return with("Governed to", "The diesel governor's high idle (TUNE, Heavy diesel): " + by + ". The redline, "
                                               + rpm(r.uncapped) + ", is never reached: " + from);
            }
            return with("Redline", from);
        }

        const char* kRunning[] = { "engine.flywheel", "engine.idleTrim", "engine.redlineTrim", "engine.rough",
                                   "engine.benchLoad", "engine.wallHeat" };
    }

    namespace
    {
        // the words of a button's hover help, cut at a word
        std::string help(std::string t)
        {
            if (t.size() > 240)   // kMaxGuiHelp
                t = t.substr(0, t.rfind(' ', 237)) + "...";
            return t;
        }

        // The rows that set the crank by hand (the arrays beside them).
        std::vector<std::string> handFields()
        {
            std::vector<std::string> out{ "engine.layout", "engine.rotors", "engine.cylinders" };
            for (int b = 0; b < kMaxBanks; ++b)
                out.push_back(at("engine.bankAngle", b));
            return out;
        }

        // How far apart a crank set by hand fires, in order: "evenly, 90 deg apart", "85, 90 and 95 deg apart", "45 to 135 deg apart".
        std::string firesWords(const Layout& l)
        {
            std::vector<double> gaps;
            for (int i = 0; i < l.n; ++i)
            {
                const double g = std::round(l.interval[static_cast<std::size_t>(i)] * 10.0) / 10.0;
                if (std::none_of(gaps.begin(), gaps.end(), [&](double x) { return std::fabs(x - g) < 0.15; }))
                    gaps.push_back(g);
            }
            std::sort(gaps.begin(), gaps.end());
            const auto text = [](double g) {
                char b[24];
                std::snprintf(b, sizeof b, std::fabs(g - std::round(g)) < 0.05 ? "%.0f" : "%.1f", g);
                return std::string(b);
            };
            if (gaps.empty())
                return {};
            const std::string first = gaps.size() == 1 ? "evenly, " : text(gaps.front()) + (gaps.size() == 2 ? " and " : gaps.size() == 3 ? ", " + text(gaps[1]) + " and " : " to ");
            return first + text(gaps.back()) + " deg apart";
        }
        // Two that fire all but together, in amber: a word, never a refusal (racing engines have done it on purpose). 20 is judgement:
        // of the shipped engines that run, the closest fire 45 apart (docs/handoffs/ie3-bank-drag.md).
        constexpr double kCloseFiring = 20.0;
        std::string closeWords(const Layout& l)
        {
            int at = -1;
            for (int i = 0; i < l.n; ++i)
                if (at < 0 || l.interval[static_cast<std::size_t>(i)] < l.interval[static_cast<std::size_t>(at)])
                    at = i;
            if (l.n < 2 || l.interval[static_cast<std::size_t>(at)] >= kCloseFiring)
                return {};
            const int a = l.order[static_cast<std::size_t>(at)], b = l.order[static_cast<std::size_t>((at + 1) % l.n)];
            char t[96];
            std::snprintf(t, sizeof t, "CYLINDERS %d AND %d FIRE %.0f DEG APART", std::min(a, b) + 1, std::max(a, b) + 1, l.interval[static_cast<std::size_t>(at)]);
            return t;
        }

        // Why the crank set by hand does not run, and what does.
        std::string refusedWords(const FieldDoc& doc, const std::string& runs)
        {
            const Layout asked = layoutOf(doc);
            const int n = asked.rotors > 0 ? asked.rotors : asked.n;
            const std::string set = std::to_string(n) + " " + noun(n, asked.rotors > 0);
            bool banks = true;   // each has a bank
            for (int c = 0; c < asked.n; ++c)
            {
                const int b = asked.bank[static_cast<std::size_t>(c)];
                banks = banks && b >= 0 && b < kMaxBanks;
            }
            const char* why = banks ? "two of them fire together" : "one has no bank";
            return "The " + set + " set here cannot run: " + why + ". The " + runs + " runs.";
        }

        // Of a crank set by hand, what it is from (in sight whether the rows are folded or not); of a choice, nothing.
        Outline handLine(const FieldDoc& doc, const Chosen& now)
        {
            Outline out;
            if (now.choice == nullptr || now.refused)
            {
                const double dial = get(doc, "engine.layout");
                const int k = std::isfinite(dial) ? std::clamp(static_cast<int>(std::lround(dial)), 0, kPresetCount - 1) : 0;
                out.push_back(outline::result("Layout", now.refused    ? std::string("By hand, refused")
                                                        : now.likeDial ? std::string("By hand, from ") + presetName(k)
                                                                       : std::string("By hand")));
                if (!now.refused)
                    out.push_back(outline::result("Fires", firesWords(layoutOf(doc))));
            }
            return out;
        }
        // The engine that runs, and what tells it from others of its shape and count where its name does not: "V6, 60 deg".
        std::string runsWords(const EngineNamed& runs, const Chosen& now)
        {
            const std::string kind = now.offered && now.choice != nullptr ? now.choice->kind : "";
            const std::string word = kind.substr(0, kind.find(' '));
            if (word.empty() || word == "Ordinary" || upper(runs.name).find(upper(word)) != std::string::npos)
                return runs.name;
            return runs.name + ", " + (word == "Even" ? "even firing" : word == "Uneven" ? "uneven firing" : kind);
        }

        Outline layoutRows(const FieldDoc& doc, const Chosen& now)
        {
            Outline out;
            // what another press does, beside another layout
            std::string does = "Each cylinder keeps its size; the headers go back to the layout's.";
            if (now.listed)
                does += " The engine becomes this build's own: friction is worked out part by part, expect a few percent off the torque.";
            for (int i = 0; i < kShapes; ++i)
                out.push_back(outline::action("shape." + std::to_string(i), shapeName(static_cast<Shape>(i)), i == static_cast<int>(now.shape), does));
            const bool rotary = now.shape == Shape::rotary;
            out.push_back(outline::result(rotary ? "Rotors" : "Cylinders", std::to_string(now.count)));
            for (const int n : countsOf(now.shape))
                out.push_back(outline::action("count." + std::to_string(n), std::to_string(n), n == now.count, does));
            if (const std::vector<const Choice*> kinds = kindsOf(now.shape, now.count); kinds.size() > 1)
            {
                const std::string first = kinds.front()->kind;
                const bool angle = first.ends_with("deg") && now.shape == Shape::vee;
                out.push_back(outline::result(angle ? "Angle" : now.shape == Shape::vee && now.count == 4 ? "Firing" : "Crank",
                                              now.choice != nullptr ? now.choice->kind : "By hand"));
                for (std::size_t i = 0; i < kinds.size(); ++i)
                    out.push_back(outline::action("kind." + std::to_string(i), kinds[i]->kind, kinds[i] == now.choice, does));
            }
            if (const std::string earlier = now.listed ? earlierOwnEngine(doc) : std::string(); !earlier.empty())
                pages::add(out, pages::words("Another layout replaces the build's earlier own engine, " + earlier + " (Undo brings it back)."));
            return out;
        }
    }

    std::string sidebarPage(const FieldDoc& doc, const Units& units, SidebarPart part, int cylinder)
    {
        return pages::page(doc, sidebar(doc, units, part, cylinder));
    }

    pages::Page sidebar(const FieldDoc& doc, const Units& units, SidebarPart part, int cylinder)
    {
        const State s = stateOf(doc);
        const std::vector<std::string> live = liveFields(doc);
        const auto isLive = [&](const std::string& p) { return std::find(live.begin(), live.end(), p) != live.end(); };
        const auto only = [&](std::vector<std::string> paths) {
            std::vector<std::string> out;
            for (std::string& p : paths)
                if (isLive(p))
                    out.push_back(std::move(p));
            return out;
        };
        std::vector<pages::Section> secs;
        const bool all = part == SidebarPart::all;

        // THE ENGINE: what runs, by its name; its layout as rows (a shape, its counts, its cranks); its crank by hand, folded
        const Chosen now = chosenOf(doc);
        if (all || part == SidebarPart::layout)
        {
            const EngineNamed runs = engineOf(doc);
            pages::Section e;
            e.title = "THE ENGINE";
            if (!runs.name.empty())
                e.before.push_back(outline::result("Runs", runsWords(runs, now) + (std::isfinite(runs.litres) ? ", " + litres(runs.litres) : std::string())));
            const bool rows = now.offered && now.known;
            pages::Section y;
            y.title = "LAYOUT";
            y.folded = true;
            if (rows)
            {
                pages::add(e.before, handLine(doc, now));
                pages::add(y.before, layoutRows(doc, now));
            }
            else if (s.two)
                pages::add(e.before, pages::words("A two-stroke's cylinders stand in a row: these say how many and how they fire."));
            e.paths = only({ "engine.cycle", "engine.tsCylinders", "engine.tsFiring" });
            if (rows && s.custom && !s.rotary && !now.refused)
                if (const std::string close = closeWords(layoutOf(doc)); !close.empty())
                    e.warnings.push_back(close);
            secs.push_back(e);
            if (rows)
                secs.push_back(y);
            {
                pages::Section c;
                c.title = has(doc, "engine.custom") ? "BY HAND" : "LAYOUT";
                c.folded = has(doc, "engine.custom");
                if (now.refused)
                    pages::add(c.before, pages::words(refusedWords(doc, runs.name)));
                if (!s.custom && has(doc, "engine.custom"))
                {
                    c.before.push_back(outline::action("toCustom", "SET THIS CRANK HERE", false, help(customWords(doc, Said::does))));
                    if (const std::string warn = customWords(doc, Said::warns); !warn.empty())
                        pages::add(c.before, pages::words(warn));
                }
                c.paths = only(handFields());
                if (s.custom && s.rotary && !now.refused)
                    c.tables = { "engine.pin", "engine.place" };
                else if (s.custom && !s.two)
                    c.tables = { "engine.bank", "engine.pin", "engine.fireRev", "engine.place" };
                secs.push_back(c);
            }
        }

        // SIZE: the inputs of this state, the results, the action that changes which inputs
        if (all || part == SidebarPart::size)
        {
            pages::Section z;
            z.title = "SIZE";
            z.paths = only({ "engine.displacement", "engine.boreStroke", "engine.bore", "engine.stroke" });
            if (s.custom && !s.rotary && s.size.byBoreStroke)
                pages::add(z.before, pages::words("The displacement is worked out from the bore, stroke and cylinders."));
            else if (s.custom && !s.rotary)
                pages::add(z.before, pages::words("Bore and stroke are 0 in this build: the dials size each cylinder."));
            if (s.two && !s.size.byBoreStroke)
                z.warnings.push_back("A TWO-STROKE NEEDS ITS BORE AND STROKE SET");
            pages::add(z.after, sizeResults(s.size, units));
            if (s.size.kind == SizeKind::customBore)
                z.after.push_back(outline::action("sizeByDisplacement", "SIZE BY DISPLACEMENT INSTEAD", false,
                                                "The same engine, sized by its displacement and bore over stroke."));
            else if (s.size.kind == SizeKind::customDials)
                z.after.push_back(outline::action("sizeByBoreStroke", "SET BORE AND STROKE INSTEAD", false,
                                                "The same engine, sized by its bore and stroke."));
            secs.push_back(z);
            secs.push_back({ "CYLINDER", only({ "engine.compression", "engine.rodLength" }) });
        }

        // one cylinder: its bank, pin, revolution and place (a custom piston engine's), else why there is none
        if (part == SidebarPart::cylinder)
        {
            pages::Section c;
            c.title = "CYLINDER " + std::to_string(cylinder + 1);
            if (s.custom && !s.rotary && !s.two)
                c.paths = only({ at("engine.bank", cylinder), at("engine.pin", cylinder), at("engine.fireRev", cylinder),
                                 at("engine.place", cylinder) });
            if (c.paths.empty())
                pages::add(c.before, pages::words(!s.custom ? "The cylinders are the layout's: on the whole page, under BY HAND, "
                                                            "SET THIS CRANK HERE lets you place them one by one."
                                                : s.rotary ? "A rotary's rotors: each one's pin and place are on the whole page."
                                                           : "A two-stroke's cylinders stand in a row: its Cylinders and Firing "
                                                             "say how they fire."));
            secs.push_back(c);
        }

        if (all)
        {
            std::vector<std::string> running = only({ std::begin(kRunning), std::end(kRunning) });
            for (const std::string& p : only({ "engine.redlineSpeed", "engine.flywheelInertia" }))
                running.push_back(p);
            {
                pages::Section r{ "RUNNING", running };
                pages::add(r.after, redlineResult(doc, units));
                secs.push_back(r);
            }
            secs.push_back({ "MOVING PARTS", only({ "engine.pistonMass", "engine.rodMass", "engine.rodRecip",
                                                    "engine.balance1", "engine.balance2" }) });
            {
                pages::Section f{ "FRICTION BY PART", only({ "engine.fricConst", "engine.fricPeak", "engine.fricSpeed",
                                                             "engine.fricSpeed2", "engine.fricBearing",
                                                             "engine.frictionValvetrain", "engine.alternator",
                                                             "engine.airCon" }) };
                if (!s.custom && !f.paths.empty())
                    pages::add(f.before, pages::words("Read because the burn is the physical one (fuel model 1)."));
                secs.push_back(f);
            }
            secs.push_back({ "ROTARY PORTS", only({ "engine.portExOpen", "engine.portExDur", "engine.portInOpen",
                                                    "engine.portInDur" }) });
            {
                pages::Section m{ "MORE", {} };
                for (int i = 0; i < doc.count(); ++i)
                    if (const FieldInfo& info = doc.info(i);
                        !info.hidden && info.path.rfind("engine.", 0) == 0 && !known(info.path))
                        m.paths.push_back(info.path);
                secs.push_back(m);
            }
            // card T's own, by their Spec groups, in the Spec's order
            if (s.two)
            {
                pages::Section g;
                for (int i = 0; i < doc.count(); ++i)
                {
                    const FieldInfo& info = doc.info(i);
                    if (info.path.rfind("engine.ts", 0) != 0 || info.path == "engine.tsCylinders" || info.path == "engine.tsFiring"
                        || !isLive(info.path))
                        continue;
                    if (!info.group.empty() && info.group != "Two-stroke" && (g.title.empty() || g.title != upper(info.group)))
                    {
                        if (!g.paths.empty())
                            secs.push_back(g);
                        g = {};
                        g.title = upper(info.group);
                    }
                    if (g.title.empty())
                        g.title = "TWO-STROKE";
                    g.paths.push_back(info.path);
                }
                if (!g.paths.empty())
                    secs.push_back(g);
            }
        }

        // what is not read, each field once with its reason: the declaration the frame's every-field check collects
        // (AppFrame::fieldsNotRead) and what a search answers
        Outline absent;
        if (all)
            for (int i = 0; i < doc.count(); ++i)
            {
                const FieldInfo& info = doc.info(i);
                if (info.hidden || info.path.rfind("engine.", 0) != 0 || isLive(info.path))
                    continue;
                absent.push_back(outline::absent(doc, info.path, hiddenReason(doc, info.path)));
            }
        return { secs, {}, absent, {} };
    }

    std::uint64_t sidebarKey(const FieldDoc& doc)
    {
        // the state, and every figure the results and the words show
        const State s = stateOf(doc);
        std::uint64_t k = 1469598103934665603ull;
        const auto mix = [&](double v) {
            const std::int64_t q = std::isfinite(v) ? static_cast<std::int64_t>(std::llround(v * 1.0e6)) : -1;
            k = (k ^ static_cast<std::uint64_t>(q)) * 1099511628211ull;
        };
        mix(static_cast<int>(s.size.kind));
        mix(s.custom);
        mix(s.n);
        mix(s.banks);
        mix(s.size.count);
        mix(s.size.total);
        mix(s.size.bore);
        mix(s.size.stroke);
        mix(get(doc, "engine.layout"));
        for (int b = 0; b < kMaxBanks; ++b)
            mix(get(doc, at("engine.bankAngle", b)));
        {
            const Chosen now = chosenOf(doc);
            mix(now.choice != nullptr ? static_cast<double>(now.choice - choices().data()) : -1.0);
            mix(now.refused);
            mix(get(doc, "engine.rotors"));
        }
        mix(get(doc, "engine.cycle"));
        mix(get(doc, "fuel.model"));
        mix(get(doc, "fuel.kind"));
        {
            const RevLimit r = revLimitOf(doc);
            mix(static_cast<int>(r.source));
            mix(r.rpm);
            mix(r.base);
            mix(r.trim);
            mix(r.capped ? 1 + static_cast<int>(r.capFromRated) : 0);
        }
        for (int c = 0; c < kMaxCyl; ++c)
            mix(get(doc, at("engine.pin", c)) + 7.0 * get(doc, at("engine.bank", c)) + 13.0 * get(doc, at("engine.fireRev", c)));
        return k;
    }

    std::vector<std::pair<int, double>> goesAlong(const FieldDoc& doc, int field, double from, double to)
    {
        std::vector<std::pair<int, double>> along;
        const std::string& path = doc.info(field).path;
        const bool bank = path.rfind("engine.bankAngle[", 0) == 0, pin = path.rfind("engine.pin[", 0) == 0;
        const State s = stateOf(doc);
        if ((!bank && !pin) || !s.custom || s.two || get(doc, "engine.rotors") >= 0.5)
            return along;
        const int moved = std::atoi(path.c_str() + path.find('[') + 1);
        for (int c = 0; c < s.n; ++c)
        {
            const int b = static_cast<int>(std::lround(get(doc, at("engine.bank", c)))), rev = get(doc, at("engine.fireRev", c)) >= 0.5 ? 1 : 0;
            if ((bank ? b : c) != moved)
                continue;
            const double angle = get(doc, at("engine.bankAngle", b)), p = get(doc, at("engine.pin", c));
            const int now = carriedRevolution(bank ? from : angle, pin ? from : p, rev, bank ? to : angle, pin ? to : p);
            if (now != rev)
                along.emplace_back(doc.find(at("engine.fireRev", c)), now);
        }
        return along;
    }

    void carryRevolutions(FieldDoc& doc, int field, double was)
    {
        for (const auto& [f, v] : goesAlong(doc, field, was, doc.get(field)))
            doc.set(f, v);
    }

    bool sidebarAction(FieldDoc& doc, const std::string& id, std::string* why)
    {
        if (id == "toCustom")
            return toCustom(doc, why);
        if (id.starts_with("shape.") || id.starts_with("count.") || id.starts_with("kind."))
            return chooseById(doc, id, why);
        if (id == "sizeByDisplacement")
            return sizeByDisplacement(doc, why);
        if (id == "sizeByBoreStroke")
            return sizeByBoreStroke(doc, why);
        if (why != nullptr)
            *why = "No such action: " + id;
        return false;
    }
}
