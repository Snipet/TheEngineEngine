// ui/views/engine/EngineName.h: which engine a build runs, in one answer for every place that names it, counts its cylinders
// or reads its firing (docs/handoffs/iex-engine-named.md). Nothing but the standard library: plain values in (spec.engine's,
// each by its own name), a small struct out, so that the host, the tools and the assistant can ask it as the interface does.
// The interface asks it of a document by views/engine/EngineOf.h.
//
// spec.engine.layout is the listed engine's alone, and spec.engine.cylinders the custom one's, 8 in every other build: a place
// that reads one of them by itself is wrong for the other kind. The rules are the simulator's: sim/engine.fm configure()
// and customLayout(), sim/core/layout.fm derive(), sim/core/layouts.fm.
#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <limits>
#include <string>
#include <utility>
#include <vector>

namespace tee
{
    struct EngineValues
    {
        int layout = -1;                      // the listed layout, 0 to 16 (-1: none)
        bool custom = false;
        // the custom engine's, read only where `custom`
        int cylinders = 1, rotors = 0;        // rotors above 0: a rotary of so many
        std::array<double, 4> bankAngle{};    // degrees
        std::array<int, 16> bank{}, fireRev{};
        std::array<double, 16> pin{};         // degrees (a rotary's: its rotors')
        double bore = 0.0, stroke = 0.0;      // m; both above 0: they size the cylinder
        bool twoStroke = false;               // spec.engine.cycle's (no rotary runs as one)
        int tsCylinders = 1;
        // every engine's
        double displacement = std::numeric_limits<double>::quiet_NaN();   // m^3, the dial
    };

    struct EngineNamed
    {
        // What it is, for a title: "V8 crossplane", "Inline 4", "V16", "3 rotors" ("" : the values say no engine). A listed
        // engine has its name on the list. A custom one has the name of the listed engine that stands and fires as it does,
        // the dial's first; else how many stand how: "Parallel twin", "Inline 8", "Flat twin", "V4", "VR6", "W12".
        std::string name;
        // Three counts, apart: a reader takes the one it means.
        // What a person counts: the cylinders, or a rotary's rotors (SCOPE's facts, AIR's runners).
        int count = 0;
        // What burns and knocks, as the simulator numbers it (tel.engine.cylinders): a rotor's three faces each (TUNE's knock
        // bars, SCOPE's knock figures, the engine brake's lamp).
        int chambers = 0;
        // Firings a turn of the crank, or of a rotary's shaft; 0: unknown (SCOPE's firing frequency and its orders).
        double firingsPerTurn = 0.0;
        // m^3: count times the volume one sweeps, a rotary's one chamber a rotor (the makers' way: a title's litres)
        double litres = std::numeric_limits<double>::quiet_NaN();
        bool rotary = false, twoStroke = false;
        bool custom = false;   // a custom engine runs (one the simulator refuses: the listed one does, and this is false)
    };

    namespace engine_name
    {
        inline constexpr int kListed = 17, kRotary = 16;
        // The listed engines (sim/core/layouts.fm): each one's name (spec.engine.layout's choices), cylinders, the degrees each
        // fires after the first, and how it stands: its banks and the angle between them.
        struct Listed
        {
            const char* name;
            int n;
            double fire[12];
            int bank[12];
            double between;
        };
        inline const Listed& listed(int k)
        {
            static const Listed all[kListed] = {
                { "Single", 1, { 0 }, {}, 0 },
                { "Twin 360", 2, { 0, 360 }, {}, 0 },
                { "Twin 270", 2, { 0, 270 }, {}, 0 },
                { "V-twin 45", 2, { 0, 315 }, { 0, 1 }, 45 },
                { "Inline 3", 3, { 0, 240, 480 }, {}, 0 },
                { "Inline 4", 4, { 0, 540, 180, 360 }, {}, 0 },
                { "Flat 4", 4, { 0, 360, 180, 540 }, { 0, 1, 0, 1 }, 180 },
                { "Crossplane I4", 4, { 0, 450, 270, 540 }, {}, 0 },
                { "Inline 5", 5, { 0, 144, 576, 288, 432 }, {}, 0 },
                { "V6", 6, { 0, 120, 240, 360, 480, 600 }, { 0, 1, 0, 1, 0, 1 }, 60 },
                { "Inline 6", 6, { 0, 480, 240, 600, 120, 360 }, {}, 0 },
                { "Flat 6", 6, { 0, 240, 480, 360, 600, 120 }, { 0, 0, 0, 1, 1, 1 }, 180 },
                { "V8 crossplane", 8, { 0, 630, 270, 180, 450, 360, 540, 90 }, { 0, 1, 0, 1, 0, 1, 0, 1 }, 90 },
                { "V8 flat-plane", 8, { 0, 540, 180, 360, 90, 630, 270, 450 }, { 0, 0, 0, 0, 1, 1, 1, 1 }, 90 },
                { "V10", 10, { 0, 288, 432, 576, 144, 72, 360, 504, 648, 216 }, { 0, 0, 0, 0, 0, 1, 1, 1, 1, 1 }, 90 },
                { "V12", 12, { 0, 480, 240, 600, 120, 360, 60, 540, 300, 660, 180, 420 }, { 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1 }, 60 },
                { "Rotary", 2, {}, {}, 0 },   // (its rotors: the custom rotary's name asks no more)
            };
            return all[k];
        }

        // How the cylinders stand: in a row, in a V (or a VR's narrow one), flat, or in a W of three banks and more.
        enum class Stand { row, vr, vee, flat, w };

        // An engine as its name sees it: how it stands, and each firing's bank and the degrees to the next, in order.
        struct Fires
        {
            Stand stand = Stand::row;
            std::vector<std::pair<double, int>> beats;
            bool ok = true;   // false: two fire together
        };
        inline double turned(double x, double by)
        {
            const double r = std::fmod(x, by);
            return r < 0.0 ? r + by : r;
        }
        // From the degrees each fires after the first, and the angle its bank stands at. Banks at one angle are one bank,
        // whatever their numbers.
        inline Fires firesOf(const std::vector<double>& fire, const std::vector<double>& angle, double cycle)
        {
            Fires out;
            const std::size_t n = fire.size();
            std::vector<double> angles;
            std::vector<int> bank(n);
            for (std::size_t c = 0; c < n; ++c)
            {
                std::size_t k = 0;
                while (k < angles.size() && std::fabs(angles[k] - angle[c]) > 0.5)
                    ++k;
                if (k == angles.size())
                    angles.push_back(angle[c]);
                bank[c] = static_cast<int>(k);
            }
            if (angles.size() > 2)
                out.stand = Stand::w;
            else if (angles.size() == 2)
            {
                const double a = turned(angles[1] - angles[0], 360.0), between = std::min(a, 360.0 - a);
                out.stand = between > 170.0 ? Stand::flat : between < 30.0 ? Stand::vr : Stand::vee;
            }
            std::vector<std::size_t> order(n);
            for (std::size_t c = 0; c < n; ++c)
                order[c] = c;
            std::stable_sort(order.begin(), order.end(), [&](std::size_t a, std::size_t b) { return fire[a] < fire[b]; });
            for (std::size_t i = 0; i < n; ++i)
            {
                const double gap = (i + 1 < n ? fire[order[i + 1]] : cycle) - fire[order[i]];
                out.ok = out.ok && (i + 1 == n || gap >= 0.5);
                out.beats.push_back({ gap, bank[order[i]] });
            }
            return out;
        }
        inline Fires firesOf(const Listed& l)
        {
            std::vector<double> angle;
            for (int c = 0; c < l.n; ++c)
                angle.push_back(l.bank[c] * l.between);
            return firesOf(std::vector<double>(l.fire, l.fire + l.n), angle, 720.0);
        }
        // sim/core/layout.fm derive(): a cylinder fires when its pin comes under its bank, in the turn its fireRev says; a
        // rotor's three faces a turn apart
        inline Fires firesOf(const EngineValues& v)
        {
            const bool rotary = v.rotors > 0;
            const double cycle = rotary ? 1080.0 : 720.0;
            std::vector<double> fire, angle;
            bool banks = true;
            for (int c = 0; c < (rotary ? 3 * v.rotors : v.cylinders); ++c)
            {
                const auto i = static_cast<std::size_t>(rotary ? c / 3 : c);
                const int b = rotary ? 0 : v.bank[i];
                banks = banks && b >= 0 && b < 4;
                const double at = v.bankAngle[static_cast<std::size_t>(std::clamp(b, 0, 3))];
                fire.push_back(turned(at - v.pin[i], 360.0) + 360.0 * (rotary ? c % 3 : v.fireRev[i] != 0 ? 1 : 0));
                angle.push_back(at);
            }
            const double first = fire.front();
            for (double& f : fire)
            {
                f = turned(f - first, cycle);
                if (cycle - f < 1e-3)
                    f = 0.0;
            }
            Fires out = firesOf(fire, angle, cycle);
            out.ok = out.ok && banks;
            return out;
        }
        // The same engine whichever cylinder is called the first and whatever its banks are numbered. (Which way round it runs
        // needs no asking: every listed engine backwards is itself so.)
        inline bool same(const Fires& a, const Fires& b)
        {
            const std::size_t n = a.beats.size();
            if (a.stand != b.stand || n != b.beats.size())
                return false;
            for (std::size_t from = 0; from < n; ++from)
            {
                std::array<int, 16> to, back;   // each bank's other number, both ways
                to.fill(-1);
                back.fill(-1);
                bool all = true;
                for (std::size_t i = 0; i < n && all; ++i)
                {
                    const auto& [gap, bank] = b.beats[(from + i) % n];
                    int& t = to[static_cast<std::size_t>(a.beats[i].second)];
                    int& u = back[static_cast<std::size_t>(bank)];
                    if (t < 0 && u < 0)
                    {
                        t = bank;
                        u = a.beats[i].second;
                    }
                    all = std::fabs(a.beats[i].first - gap) < 1.0 && t == bank && u == a.beats[i].second;
                }
                if (all)
                    return true;
            }
            return false;
        }
        inline std::string standName(int n, Stand stand)
        {
            const std::string count = std::to_string(n);
            switch (stand)
            {
                case Stand::row: break;
                case Stand::flat: return n == 2 ? "Flat twin" : "Flat " + count;
                case Stand::vr: return n == 2 ? "V-twin" : "VR" + count;
                case Stand::vee: return n == 2 ? "V-twin" : "V" + count;
                case Stand::w: return "W" + count;
            }
            return n == 1 ? "Single" : n == 2 ? "Parallel twin" : "Inline " + count;
        }
        inline std::string rotaryName(int rotors)
        {
            return rotors == 2 ? listed(kRotary).name : std::to_string(rotors) + (rotors == 1 ? " rotor" : " rotors");
        }
        inline std::string customName(const Fires& own, int dial)
        {
            if (dial >= 0 && dial < kRotary && same(own, firesOf(listed(dial))))
                return listed(dial).name;
            for (int k = 0; k < kRotary; ++k)
                if (same(own, firesOf(listed(k))))
                    return listed(k).name;
            return standName(static_cast<int>(own.beats.size()), own.stand);
        }
    }

    inline EngineNamed engineNamed(const EngineValues& given)
    {
        namespace en = engine_name;
        EngineValues v = given;
        v.cylinders = std::clamp(v.cylinders, 1, 16);
        v.rotors = std::clamp(v.rotors, 0, 4);
        v.tsCylinders = std::clamp(v.tsCylinders, 1, 4);
        const bool onList = v.layout >= 0 && v.layout < en::kListed;
        EngineNamed e;
        const en::Fires own = v.custom ? en::firesOf(v) : en::Fires{};
        // two cylinders that fire together, or a bank there is not: refused, and the listed engine runs, with the custom one's
        // sizes (engine.fm customLayout())
        e.custom = v.custom && own.ok;
        const int rotors = e.custom ? v.rotors : onList && v.layout == en::kRotary ? 2 : 0;
        e.rotary = rotors > 0;
        e.twoStroke = v.custom && v.twoStroke && v.rotors == 0 && !e.rotary;   // (nor the listed rotary, a refused one's)
        const int cylinders = e.rotary ? 0 : e.custom ? v.cylinders : onList ? en::listed(v.layout).n : 0;
        e.count = e.rotary ? rotors : e.twoStroke ? v.tsCylinders : cylinders;
        e.chambers = e.rotary ? 3 * e.count : e.count;
        e.firingsPerTurn = e.rotary || e.twoStroke ? e.count : 0.5 * e.count;
        e.name = e.rotary                   ? en::rotaryName(rotors)
                 : e.twoStroke              ? en::standName(e.count, en::Stand::row)   // (it stands in a row: tsCylinders)
                 : e.custom                 ? en::customName(own, v.layout)
                 : onList                   ? std::string(en::listed(v.layout).name)
                                            : std::string();
        // what one sweeps: a custom cylinder's bore and stroke, or the dial over the cylinders (a rotary's: over two chambers,
        // whatever its rotors), 30 cc to 5 L (engine.fm configure())
        const bool bored = v.custom && !e.rotary && v.bore > 0.0 && v.stroke > 0.0;
        const int over = e.rotary ? 2 : cylinders;
        const double dial = std::clamp(v.displacement, 0.05e-3, 30.0e-3);
        const double one = bored ? 0.78539816339744831 * v.bore * v.bore * v.stroke
                                 : over > 0 ? dial / over : std::numeric_limits<double>::quiet_NaN();
        e.litres = e.count * std::clamp(one, 3.0e-5, 5.0e-3);
        return e;
    }
}
