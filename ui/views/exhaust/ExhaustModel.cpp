// ui/views/exhaust/ExhaustModel.cpp: see ExhaustModel.h. The tables are sim/core/layouts.fm's; the rules are
// sim/exhaust/slots.fm's resolve() and shape() (the primaries' lengths), kept in the same order so a reader can hold
// the two side by side.
#include "ExhaustModel.h"

#include "views/engine/EngineModel.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>
#include <utility>
#include <vector>

namespace tee::ui::exhaust
{
    namespace
    {
        constexpr int kLayouts = 17;
        const char* const kLayoutNames[kLayouts] = {
            "Single", "Twin 360", "Twin 270", "V-twin 45", "Inline 3", "Inline 4", "Flat 4", "Crossplane I4", "Inline 5",
            "V6", "Inline 6", "Flat 6", "V8 crossplane", "V8 flat-plane", "V10", "V12", "Rotary",
        };
        // sim/core/layouts.fm: cylinders, each one's bank (12 a layout), the exhaust's topology, the header length (m),
        // the main pipe (m), the muffler's first chamber (m), a motorcycle's.
        const int kCyl[kLayouts] = { 1, 2, 2, 2, 3, 4, 4, 4, 5, 6, 6, 6, 8, 8, 10, 12, 6 };
        const int kBank[kLayouts][12] = {
            {}, {}, {}, {}, {}, {}, { 0, 1, 0, 1 }, {}, {}, { 0, 1, 0, 1, 0, 1 }, { 0, 0, 0, 1, 1, 1 },
            { 0, 0, 0, 1, 1, 1 }, { 0, 1, 0, 1, 0, 1, 0, 1 }, { 0, 0, 0, 0, 1, 1, 1, 1 }, { 0, 0, 0, 0, 0, 1, 1, 1, 1, 1 },
            { 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1 }, {},
        };
        const float kFire[kLayouts][12] = {
            {}, { 0, 360 }, { 0, 270 }, { 0, 315 }, { 0, 240, 480 }, { 0, 540, 180, 360 }, { 0, 360, 180, 540 },
            { 0, 450, 270, 540 }, { 0, 144, 576, 288, 432 }, { 0, 120, 240, 360, 480, 600 }, { 0, 480, 240, 600, 120, 360 },
            { 0, 240, 480, 360, 600, 120 }, { 0, 630, 270, 180, 450, 360, 540, 90 }, { 0, 540, 180, 360, 90, 630, 270, 450 },
            { 0, 288, 432, 576, 144, 72, 360, 504, 648, 216 }, { 0, 480, 240, 600, 120, 360, 60, 540, 300, 660, 180, 420 },
            { 0, 360, 720, 180, 540, 900 },
        };
        const int kTopo[kLayouts] = { 0, 0, 0, 0, 0, 0, 1, 0, 0, 2, 1, 2, 2, 2, 2, 2, 0 };
        const float kHdr[kLayouts] = { 0.60f, 0.55f, 0.55f, 0.95f, 0.55f, 0.60f, 0.45f, 0.50f, 0.65f, 0.55f, 0.55f, 0.60f,
                                       0.75f, 0.70f, 0.65f, 0.65f, 0.45f };
        const float kMain[kLayouts] = { 0.45f, 0.45f, 0.45f, 0.35f, 1.80f, 2.20f, 2.10f, 0.40f, 2.30f, 2.40f, 2.40f, 1.60f,
                                        2.60f, 2.20f, 2.30f, 2.40f, 2.10f };
        const float kMuff[kLayouts] = { 0.22f, 0.25f, 0.25f, 0.30f, 0.35f, 0.42f, 0.42f, 0.25f, 0.45f, 0.45f, 0.45f, 0.40f,
                                        0.50f, 0.45f, 0.45f, 0.45f, 0.45f };
        const bool kBike[kLayouts] = { true, true, true, true, false, false, false, true, false, false, false, false,
                                       false, false, false, false, false };

        bool contains(std::string_view hay, std::string_view needle)
        {
            if (needle.size() > hay.size())
                return false;
            for (std::size_t i = 0; i + needle.size() <= hay.size(); ++i)
            {
                bool same = true;
                for (std::size_t k = 0; k < needle.size() && same; ++k)
                {
                    const char a = hay[i + k], b = needle[k];
                    same = (a >= 'A' && a <= 'Z' ? a + 32 : a) == (b >= 'A' && b <= 'Z' ? b + 32 : b);
                }
                if (same)
                    return true;
            }
            return false;
        }

        // A choice field's label for its value ("" when the field is not a choice).
        std::string choiceLabel(const FieldDoc& doc, std::string_view path)
        {
            const int f = doc.find(path);
            if (f < 0)
                return {};
            const FieldInfo& info = doc.info(f);
            const int k = static_cast<int>(std::lround(doc.get(f) - info.min));
            if (info.kind != FieldKind::choice || k < 0 || k >= static_cast<int>(info.choices.size()))
                return {};
            return info.choices[static_cast<std::size_t>(k)];
        }

        // sim/engine.fm splitEvenly(): a one-bank engine's cylinders into two headers that each fire evenly, every other
        // one in firing order to each; false (nothing changed) where the firing is not even.
        bool splitEvenly(const engine::Layout& l, std::array<int, kPorts>& bank)
        {
            const double step = 2.0 * l.cyc / l.n;
            const auto at = [&](int i) { return l.fire[static_cast<std::size_t>(l.order[static_cast<std::size_t>(i % l.n)])]; };
            for (int i = 0; i < l.n; ++i)
                if (std::fabs(at(i + 2) + (i + 2 >= l.n ? l.cyc : 0.0) - at(i) - step) > 0.5)
                    return false;
            for (int i = 0; i < l.n; ++i)
                bank[static_cast<std::size_t>(l.order[static_cast<std::size_t>(i)])] = i % 2;
            return true;
        }

        // How an engine fires, for its name: each firing's bank and the degrees to the next, in order.
        struct Firing
        {
            std::vector<std::pair<double, int>> beats;

            Firing(const double* fire, const int* bank, int n, double cycle)
            {
                std::vector<int> order(static_cast<std::size_t>(n));
                for (int i = 0; i < n; ++i)
                    order[static_cast<std::size_t>(i)] = i;
                std::stable_sort(order.begin(), order.end(), [&](int a, int c) { return fire[a] < fire[c]; });
                for (int i = 0; i < n; ++i)
                {
                    const int now = order[static_cast<std::size_t>(i)], next = order[static_cast<std::size_t>((i + 1) % n)];
                    beats.push_back({ fire[next] - fire[now] + (i + 1 == n ? cycle : 0.0), bank[now] });
                }
            }
            // The same engine whichever cylinder is called the first, whichever bank the left, and run either way round (the
            // layouts' tables run their orders the other way: sim/engine.fm customLayout()).
            bool same(const Firing& o) const
            {
                const std::size_t n = beats.size();
                if (n != o.beats.size())
                    return false;
                for (std::size_t from = 0; from < n; ++from)
                    for (const int swap : { 0, 1 })
                        for (const bool back : { false, true })
                        {
                            bool all = true;
                            for (std::size_t i = 0; i < n && all; ++i)
                            {
                                // (backwards, a firing's gap to the next is the gap that led to it)
                                const std::size_t j = back ? (from + n - i) % n : (from + i) % n;
                                all = std::fabs(beats[i].first - o.beats[back ? (j + n - 1) % n : j].first) < 1.0
                                   && beats[i].second == (o.beats[j].second ^ swap);
                            }
                            if (all)
                                return true;
                        }
                return false;
            }
        };
        // A listed layout's; its banks as the cylinders stand (the table's of a straight six are its headers', and a
        // V-twin's it does not say).
        Firing firingOf(int layout)
        {
            double fire[12]{};
            int bank[12]{};
            for (int i = 0; i < kCyl[layout]; ++i)
            {
                fire[i] = kFire[layout][i];
                bank[i] = layout == 10 ? 0 : layout == 3 ? i : kBank[layout][i];
            }
            return { fire, bank, kCyl[layout], 720.0 };
        }

        // What a custom engine is called: the dial's name where it fires as that layout does; else, one bank, the listed
        // engine it does fire as; else its count.
        std::string nameOf(const engine::Layout& l, int dial)
        {
            if (l.rotors > 0)
                return l.rotors == 2 ? kLayoutNames[16] : std::to_string(l.rotors) + (l.rotors == 1 ? " rotor" : " rotors");
            int bank[kPorts]{};
            bool oneBank = true;
            for (int c = 0; c < l.n; ++c)
            {
                bank[c] = l.bank[static_cast<std::size_t>(c)] % 2;
                oneBank = oneBank && bank[c] == 0;
            }
            const Firing own(l.fire.data(), bank, l.n, l.cyc);
            if (dial != 16 && own.same(firingOf(dial)))
                return kLayoutNames[dial];
            for (const int k : { 0, 1, 2, 4, 5, 7, 8, 10 })
                if (oneBank && own.same(firingOf(k)))
                    return kLayoutNames[k];
            return std::to_string(l.n) + (l.n == 1 ? " cylinder" : " cylinders");
        }

        // A custom engine's ports, banks and firing over the layout dial's (sim/engine.fm customLayout(), in its order);
        // the pipes' sizes stay the dial's. One the simulator refuses (two cylinders firing together, a bank with no angle)
        // runs the dial's engine, so nothing changes. Returns the exhaust's topology: 0 one collector, 1 two into one
        // pipe, 2 two pipes.
        int customPorts(const FieldDoc& doc, ExhaustBuild& b, int topo)
        {
            const engine::Layout l = engine::layoutOf(doc, false);
            if (!l.custom || !l.ok)
                return topo;
            b.name = nameOf(l, b.layout);
            const int dialCylinders = kCyl[b.layout];
            const bool rotary = l.rotors > 0;
            bool twoBanks = false;
            for (int c = 0; c < l.n && !rotary; ++c)
                twoBanks = twoBanks || l.bank[static_cast<std::size_t>(c)] % 2 != 0;
            // (one bank, its table's cylinder count and its table's split: the split is kept)
            const bool keepSplit = !twoBanks && !rotary && l.n == dialCylinders && topo == 1;
            b.ports = rotary ? l.rotors : l.n;
            b.cycle = rotary ? 1080.0f : 720.0f;
            for (int i = 0; i < kPorts; ++i)
            {
                const auto k = static_cast<std::size_t>(i);
                if (!keepSplit)
                    b.bank[k] = !rotary && i < l.n ? l.bank[k] % 2 : 0;
                const double f = i < b.ports ? l.fire[static_cast<std::size_t>(rotary ? 3 * i : i)] : 0.0;
                b.fire[k] = f > 0.0 ? static_cast<float>(l.cyc - f) : 0.0f;
            }
            const bool twins = fieldOr(doc, ExhaustPaths::boostModel, -1, 0.0) > 0.5
                            && (b.turbos == Turbos::perBank || b.turbos == Turbos::fourPerBank);
            const bool split = !keepSplit && !twoBanks && !rotary && l.n >= 4 && l.n % 2 == 0 && (topo == 1 || twins)
                            && splitEvenly(l, b.bank);
            return keepSplit || split ? 1 : twoBanks ? (topo == 0 ? 2 : topo) : 0;
        }

        int clampi(double v, int lo, int hi) { return std::clamp(static_cast<int>(std::lround(v)), lo, hi); }
    }

    const char* tagName(Tag t) noexcept
    {
        switch (t)
        {
            case Tag::rearCentre: return "REAR CENTRE";
            case Tag::rearLeft: return "REAR LEFT";
            case Tag::rearRight: return "REAR RIGHT";
            case Tag::sideLeft: return "SIDE LEFT";
            case Tag::sideRight: return "SIDE RIGHT";
            case Tag::front: return "FRONT";
            case Tag::up: return "UP";
        }
        return "-";
    }

    const char* layoutName(int layout) noexcept
    {
        return layout >= 0 && layout < kLayouts ? kLayoutNames[layout] : "-";
    }

    int layoutFromLabel(std::string_view label) noexcept
    {
        for (int k = 0; k < kLayouts; ++k)
            if (label == kLayoutNames[k])
                return k;
        // the demo's and other short names
        struct Alias
        {
            const char* name;
            int layout;
        };
        static const Alias kAliases[] = {
            { "I3", 4 }, { "I4", 5 }, { "I5", 8 }, { "I6", 10 }, { "Flat 4", 6 }, { "Flat 6", 11 }, { "Boxer 4", 6 },
            { "V6", 9 }, { "V8 flat", 13 }, { "V8", 12 }, { "V10", 14 }, { "V12", 15 }, { "Single", 0 },
        };
        for (const Alias& a : kAliases)
            if (label == a.name)
                return a.layout;
        return -1;
    }

    double fieldOr(const FieldDoc& doc, std::string_view path, int i, double fallback)
    {
        int f = -1;
        if (i >= 0)
        {
            const std::string el = std::string(path) + "[" + std::to_string(i) + "]";
            f = doc.find(el);
        }
        else
            f = doc.find(path);
        return f < 0 ? fallback : doc.get(f);
    }

    bool ExhaustBuild::openStacks() const noexcept
    {
        for (int i = 0; i < ports; ++i)
            if (portTo[static_cast<std::size_t>(i)] >= 0)
                return false;
        return ports > 0;
    }

    bool ExhaustBuild::anyMerge() const noexcept
    {
        for (int c = 0; c < kCollectors; ++c)
            if (colOn[static_cast<std::size_t>(c)] && colFed[static_cast<std::size_t>(c)])
                return true;
        return false;
    }

    std::string ExhaustBuild::sentence() const
    {
        if (ts.on)
        {
            static const char* const kN[] = { "", "single", "twin", "triple", "four" };
            std::string t = std::string("Two-stroke ") + kN[std::clamp(ts.cylinders, 1, 4)];
            t += ts.chamber ? ", an expansion chamber a cylinder" : ", a straight pipe a cylinder";
            t += ts.silencer ? ", silenced" : ", open stingers";
            return t;
        }
        std::string s = name.empty() ? layoutName(layout) : name;
        int first = 0, merges = 0;
        bool log = false;
        for (int c = 0; c < kCollectors; ++c)
        {
            const auto k = static_cast<std::size_t>(c);
            if (!colOn[k])
                continue;
            (colFed[k] ? merges : first) += 1;
            log = log || colVol[k] > 0.0f;
        }
        int stacks = 0;
        for (int i = 0; i < ports; ++i)
            stacks += portTo[static_cast<std::size_t>(i)] < 0 ? 1 : 0;
        char b[64];
        if (stacks == ports)
            s += ports == 1 ? ", an open pipe" : ", open stacks";
        else
        {
            if (log)
                s += ", log manifold";
            else
            {
                std::snprintf(b, sizeof b, ", %d into %d", ports - stacks, first);
                s += b;
                if (merges > 0)
                {
                    std::snprintf(b, sizeof b, " into %d", merges);
                    s += b;
                }
            }
            if (turbos != Turbos::none)
                s += turbos == Turbos::one ? ", a turbine" : ", turbines";
            if (sides == 2)
                s += cross == 2 ? ", dual with an X" : cross == 1 ? ", dual with an H" : ", dual";
            else
                s += ", single pipe";
            static const char* const kMuf[] = { "no muffler", "straight-through", "chambered", "three-pass" };
            s += ", ";
            s += kMuf[std::clamp(muf[0], 0, 3)];
        }
        return s;
    }

    std::string NetworkCost::line(double load) const
    {
        const auto count = [](int n, const char* one, const char* many) {
            return std::to_string(n) + " " + (n == 1 ? one : many);
        };
        char share[96];
        if (std::isfinite(load) && load > 0.0)
            std::snprintf(share, sizeof share, "about %.0f %% of a core, of the %.0f %% the simulator takes",
                          100.0 * ofEngine() * load, 100.0 * load);
        else
            std::snprintf(share, sizeof share, "about %.1f of the reference engine", ofReference());
        return count(pipes, "pipe", "pipes") + ", " + count(nodes, "junction", "junctions") + ", " + count(pairs, "joint", "joints")
               + ", " + count(openEnds, "open end", "open ends") + ": " + share;
    }

    std::vector<float> TwoStrokePipe::sectionMids() const
    {
        std::vector<float> mids;
        float at = 0.0f;
        const auto section = [&](float len) {
            mids.push_back(at + 0.5f * len);
            at += len;
        };
        const int k = std::clamp(coneSteps, 1, 16);
        if (!chamber)
        {
            const float total = length();
            const int k0 = static_cast<int>(total / 0.9f) + 1;
            for (int i = 0; i < k0; ++i)
                section(total / static_cast<float>(k0));
        }
        else
        {
            section(header);
            for (int j = 0; j < k; ++j)
                section(diffuser / static_cast<float>(k));
            if (belly > 0.005f)
                section(belly);
            for (int j = 0; j < k; ++j)
                section(baffle / static_cast<float>(k));
            section(stinger);
        }
        if (silencer)
        {
            section(silLen);
            if (!(silDiam < 2.0f * dStinger))
                section(0.08f);
        }
        return mids;
    }

    std::array<float, 6> TwoStrokePipe::scopePoints() const
    {
        const std::vector<float> m = sectionMids();
        const int last = static_cast<int>(m.size()) - 1;
        std::array<float, 6> out{};
        for (int k = 0; k < 6; ++k)
            out[static_cast<std::size_t>(k)] = m[static_cast<std::size_t>((k * last) / 5)];
        return out;
    }

    double TwoStrokePipe::tunedRpm(double gasK) const noexcept
    {
        const double l = tunedLength();
        if (!(l > 0.0) || !(gasK > 0.0))
            return 0.0;
        const double c = std::sqrt(1.35 * 287.0 * gasK);
        return c * (static_cast<double>(exhaustDur) - 25.0) / (12.0 * l);
    }

    ExhaustBuild resolveExhaust(const FieldDoc& doc)
    {
        using P = ExhaustPaths;
        ExhaustBuild b;

        // the layout: the real Spec's index, or the demo's by its label
        int layout = 12;
        if (const int f = doc.find(P::layout); f >= 0)
        {
            const std::string label = choiceLabel(doc, P::layout);
            const int byLabel = label.empty() ? -1 : layoutFromLabel(label);
            layout = byLabel >= 0 ? byLabel : clampi(doc.get(f), 0, kLayouts - 1);
        }
        b.layout = layout;
        const bool rotary = layout == 16;
        b.ports = rotary ? 2 : kCyl[layout];
        for (int i = 0; i < kPorts; ++i)
        {
            b.bank[static_cast<std::size_t>(i)] = i < 12 && !rotary ? kBank[layout][i] : 0;
            b.fire[static_cast<std::size_t>(i)] = i < 12 ? kFire[layout][i] : 0.0f;
        }
        if (rotary)   // a rotor's port: its first face's
            b.fire = { 0.0f, 180.0f };
        b.cycle = rotary ? 1080.0f : 720.0f;
        int topo = kTopo[layout];
        const bool bike = kBike[layout];

        // the aspiration: by label where it is a choice (the demo's and the real names differ), else the index
        {
            const std::string kind = choiceLabel(doc, P::boostKind);
            int k = 0;
            if (!kind.empty())
                k = contains(kind, "super") ? 4 : contains(kind, "quad") ? 3 : contains(kind, "twin") ? 2
                    : contains(kind, "turbo") ? 1 : 0;
            else
                k = clampi(fieldOr(doc, P::boostKind, -1, 0.0), 0, 4);
            b.supercharger = k == 4;
            const int arr = clampi(fieldOr(doc, P::boostLayout, -1, 0.0), 0, 5);
            if (k >= 1 && k <= 3)
                b.turbos = arr == 1 ? Turbos::one : arr == 2 ? Turbos::perBank : arr == 3 ? Turbos::sequential
                         : arr == 4 ? Turbos::compound : arr == 5 ? Turbos::fourPerBank
                         : k == 1 ? Turbos::one : k == 2 ? Turbos::perBank : Turbos::fourPerBank;
        }

        topo = customPorts(doc, b, topo);

        // the dials (numbers only: the demo's "exhaust.headers" is a choice of its own)
        const auto dial = [&](const char* path) {
            const int f = doc.find(path);
            if (f < 0 || doc.info(f).kind != FieldKind::number || doc.info(f).max > 1.0)
                return 0.5;
            return std::clamp(doc.get(f), 0.0, 1.0);
        };
        const double hk = std::exp(0.9808293 * (dial(P::headersDial) - 0.5));
        const double pk = std::exp(1.3862944 * (dial(P::pipeDial) - 0.5));

        // resolve(): the sides, each port's collector, the collectors' pipes
        const int sidesField = clampi(fieldOr(doc, P::sides, -1, 0.0), 0, 2);
        b.sides = sidesField > 0 ? sidesField : (topo == 2 ? 2 : 1);
        const double spread = fieldOr(doc, P::primSpread, -1, 0.06);
        for (int i = 0; i < kPorts; ++i)
        {
            const auto k = static_cast<std::size_t>(i);
            int to = static_cast<int>(std::lround(fieldOr(doc, P::primaryTo, i, -2.0)));
            if (to == -2 || to < -2 || to >= kCollectors)
                to = topo == 0 ? 0 : b.bank[k];
            b.portTo[k] = i < b.ports ? to : -1;
            if (i < b.ports && to >= 0)
                b.colOn[static_cast<std::size_t>(to)] = true;
            // shape(): each primary a little different (the reference's pattern), the second bank's own factor
            const double own = 1.0 + spread * static_cast<double>((i * 7) % 5 - 2) / 2.0;
            const double set = fieldOr(doc, P::primLen, i, 0.0);
            const double bank1 = layout == 6 && b.bank[k] == 1 ? 1.75 : 1.0;
            b.primLen[k] = static_cast<float>(set > 0.0 ? set * own : kHdr[layout] * hk * own * bank1);
        }
        for (int c = 0; c < kCollectors; ++c)
        {
            int to = static_cast<int>(std::lround(fieldOr(doc, P::collectorTo, c, -1.0)));
            if (to < 0 || to > kCollectors + 1)
                to = b.sides == 2 ? (c & 1) : 0;
            if (to >= 2 && to - 2 == c)
                to = 0;
            b.colTo[static_cast<std::size_t>(c)] = to;
            const double len = fieldOr(doc, P::colLen, c, 0.0);
            b.colLen[static_cast<std::size_t>(c)] = static_cast<float>(len > 0.0 ? len : (bike ? 0.25 : 0.38));
            b.colVol[static_cast<std::size_t>(c)] = static_cast<float>(fieldOr(doc, P::colVol, c, 0.0));
        }
        for (int c = 0; c < kCollectors; ++c)
        {
            const int to = b.colTo[static_cast<std::size_t>(c)];
            if (to >= 2 && b.colTo[static_cast<std::size_t>(to - 2)] >= 2)
                b.colTo[static_cast<std::size_t>(to - 2)] = 0;
        }
        for (int c = 0; c < kCollectors; ++c)
        {
            const auto k = static_cast<std::size_t>(c);
            if (b.colOn[k] && b.colTo[k] >= 2)
            {
                b.colOn[static_cast<std::size_t>(b.colTo[k] - 2)] = true;
                b.colFed[static_cast<std::size_t>(b.colTo[k] - 2)] = true;
            }
        }
        for (int c = 0; c < kCollectors; ++c)
        {
            const auto k = static_cast<std::size_t>(c);
            if (b.colOn[k] && b.colTo[k] < 2)
            {
                if (b.colTo[k] >= b.sides)
                    b.colTo[k] = b.sides - 1;
                b.sideOn[static_cast<std::size_t>(b.colTo[k])] = true;
            }
        }

        // the crossover: a choice of three, or the demo's switch (an X), or the reference's dial (an H when open)
        {
            const int fk = doc.find(P::crossKind), f = doc.find(P::crossover);
            int cross = 1;
            if (fk >= 0)
                cross = clampi(doc.get(fk), 0, 2);
            else if (f >= 0)
            {
                const FieldInfo& info = doc.info(f);
                const double v = doc.get(f);
                if (info.kind == FieldKind::toggle)
                    cross = v > 0.5 ? 2 : 0;
                else if (info.kind == FieldKind::number)
                    cross = v > 0.01 ? 1 : 0;
                else
                    cross = clampi(v, 0, 2);
            }
            b.cross = b.sides == 2 ? cross : 0;
        }
        if (b.cross != 0 && (b.sideOn[0] || b.sideOn[1]))
            b.sideOn = { true, true };
        if (b.cross != 0 && !b.sideOn[0])
            b.cross = 0;
        // (behind a machine's turbines a crossover sits after the main pipes, whatever the field says: slots.fm build())
        const bool machine = b.turbos != Turbos::none && fieldOr(doc, P::boostModel, -1, 0.0) > 0.5;
        b.crossAt = machine || fieldOr(doc, P::crossAt, -1, 0.0) > 0.5 ? 1 : 0;

        for (int s = 0; s < kSides; ++s)
        {
            const auto k = static_cast<std::size_t>(s);
            b.conv[k] = clampi(fieldOr(doc, P::converter, s, 1.0), 0, 2);
            b.res[k] = clampi(fieldOr(doc, P::resonator, s, 0.0), 0, 3);
            b.muf[k] = clampi(fieldOr(doc, P::mufKind, s, fieldOr(doc, P::muffler, s, 2.0)), 0, 3);
            b.byp[k] = b.muf[k] != 0 ? clampi(fieldOr(doc, P::bypass, s, 0.0), 0, 4) : 0;
            b.tips[k] = fieldOr(doc, P::tips, s, 1.0) >= 1.5 ? 2 : 1;
            const int ea = static_cast<int>(std::lround(fieldOr(doc, P::exitAt, s, -1.0)));
            b.tag[k] = ea < 0 || ea > 6 ? (b.sides == 2 ? (s == 0 ? Tag::rearLeft : Tag::rearRight) : Tag::rearCentre)
                                        : static_cast<Tag>(ea);
            const double ml = fieldOr(doc, P::mainLen, s, 0.0), mu = fieldOr(doc, P::mufLen, s, 0.0);
            const double tl = fieldOr(doc, P::tailLen, s, 0.0);
            b.mainLen[k] = static_cast<float>(ml > 0.0 ? ml : kMain[layout] * pk);
            b.mufLen[k] = static_cast<float>(mu > 0.0 ? mu : kMuff[layout]);
            b.tailLen[k] = static_cast<float>(tl > 0.0 ? tl : (bike ? 0.10 : 0.40));
        }
        // a two-stroke's pipe (card T's fields, their defaults as sim/spec/engine.fm has them)
        if (fieldOr(doc, P::cycle, -1, 0.0) > 0.5)
        {
            TwoStrokePipe& t = b.ts;
            const auto f = [&](const char* name, double def) { return static_cast<float>(fieldOr(doc, std::string("engine.") + name, -1, def)); };
            t.on = true;
            t.cylinders = std::clamp(static_cast<int>(std::lround(f("tsCylinders", 1))), 1, 4);
            t.chamber = f("tsChamber", 1) > 0.5f;
            t.header = f("tsHeaderLen", 0.16);
            t.diffuser = f("tsDiffuserLen", 0.33);
            t.belly = f("tsBellyLen", 0.12);
            t.baffle = f("tsBaffleLen", 0.24);
            t.stinger = f("tsStingerLen", 0.22);
            t.dHeader = f("tsHeaderDiam", 0.038);
            t.dBelly = f("tsBellyDiam", 0.115);
            t.dStinger = f("tsStingerDiam", 0.022);
            t.silencer = f("tsSilencer", 0) > 0.5f;
            t.coneSteps = std::clamp(static_cast<int>(std::lround(f("tsConeSteps", 8))), 1, 16);
            t.silLen = f("tsSilencerLen", 0.40);
            t.silDiam = f("tsSilencerDiam", 0.026);
            t.exhaustDur = f("tsExhaustDur", 192);
            b.ports = t.cylinders;
        }
        return b;
    }
}
