// ui/views/exhaust/ExhaustSizes.cpp: see ExhaustSizes.h. The lines named are sim/exhaust/slots.fm's.
#include "ExhaustSizes.h"

#include "views/engine/EngineModel.h"

#include <algorithm>
#include <cmath>
#include <string>

namespace tee::ui::exhaust
{
    namespace
    {
        constexpr double kPi4 = 0.785398163397448;
        constexpr double kBoreFloor = 0.010;   // line 50: a stated bore under it is raised to it
        // sim/core/layouts.fm: a cylinder's volume (m^3), the main pipe's and the tail's bore (m), a motorcycle's pipes
        const double kSwept[17] = { 0.60e-3, 0.45e-3, 0.45e-3, 0.90e-3, 0.333e-3, 0.50e-3, 0.625e-3, 0.25e-3, 0.50e-3,
                                    0.58e-3, 0.50e-3, 0.60e-3, 0.72e-3, 0.50e-3, 0.50e-3, 0.50e-3, 0.654e-3 };
        const double kPipeBore[17] = { 0.045, 0.045, 0.045, 0.045, 0.045, 0.052, 0.057, 0.050, 0.057, 0.055, 0.060, 0.057,
                                       0.064, 0.060, 0.060, 0.060, 0.060 };
        const double kTailBore[17] = { 0.040, 0.040, 0.040, 0.045, 0.040, 0.050, 0.060, 0.050, 0.055, 0.055, 0.060, 0.055,
                                       0.064, 0.060, 0.060, 0.060, 0.064 };
        const bool kBike[17] = { true, true, true, true, false, false, false, true };

        Size bore(double stated, double derived)
        {
            return stated > 0.0 ? Size{ std::max(stated, kBoreFloor), false } : Size{ derived, true };
        }
        Size length(double stated, double derived) { return stated > 0.0 ? Size{ stated, false } : Size{ derived, true }; }

        // A size that is never 0, with a default of its own: stated once it is another than that (a default is nobody's word).
        Size given(const FieldDoc& doc, const char* path, int i, double fallback)
        {
            const int f = doc.find(i >= 0 ? std::string(path) + "[" + std::to_string(i) + "]" : std::string(path));
            const double v = f >= 0 ? doc.get(f) : fallback;
            return { v, std::fabs(v - (f >= 0 ? doc.info(f).def : fallback)) < 1e-6 };
        }

        // One of the reference's dials, 0..1 (the demo's fields of these names are other things: then `fallback`).
        double dial(const FieldDoc& doc, const char* path, double fallback)
        {
            const int f = doc.find(path);
            if (f < 0 || doc.info(f).kind != FieldKind::number || doc.info(f).max > 1.0)
                return fallback;
            return std::clamp(doc.get(f), 0.0, 1.0);
        }
    }

    double SideSize::length() const noexcept
    {
        double sum = tip;
        for (const ChainPipe& p : chain)
            sum += p.length.v;
        return sum;
    }

    double SideSize::from(ChainPipe::Kind first) const noexcept
    {
        double sum = tip;
        bool on = false;
        for (const ChainPipe& p : chain)
        {
            on = on || p.kind == first;
            sum += on ? p.length.v : 0.0;
        }
        return sum;
    }

    ExhaustSizes sizesOf(const FieldDoc& doc, const ExhaustBuild& b, double gasK)
    {
        using P = ExhaustPaths;
        using K = ChainPipe::Kind;
        ExhaustSizes z;
        const auto L = static_cast<std::size_t>(std::clamp(b.layout, 0, 16));
        const bool bike = kBike[L];

        // the cylinder, and with it the layout's pipes (engine.fm 455 to 464: a bigger engine than the layout's own
        // breathes through bigger pipes)
        const engine::EngineSize e = engine::sizeOf(doc);
        const double cylinderBore = std::isfinite(e.bore) ? e.bore : e.kind == engine::SizeKind::rotary ? 0.09 : std::cbrt(kSwept[L] / kPi4);
        const double grow = std::pow(std::max(1.0, std::isfinite(e.swept) ? e.swept / kSwept[L] : 1.0), 0.45);
        const double pipeBore = kPipeBore[L] * grow, tailBore = kTailBore[L] * grow;

        // the primaries (1084 to 1118)
        const double stepAt = fieldOr(doc, "exhaust.primStepAt", -1, 0.0), stepD = fieldOr(doc, "exhaust.primStepD", -1, 1.1);
        for (int i = 0; i < kPorts; ++i)
        {
            PrimarySize& p = z.prim[static_cast<std::size_t>(i)];
            p.built = b.primLen[static_cast<std::size_t>(i)];
            p.length = length(fieldOr(doc, P::primLen, i, 0.0), p.built);
            p.bore = bore(fieldOr(doc, "exhaust.primD", i, 0.0), 0.46 * cylinderBore);
            if (stepAt > 0.01)
            {
                p.stepAt = std::clamp(stepAt, 0.05, 0.95);
                p.stepBore = p.bore.v * stepD;
            }
        }

        // the collectors' pipes (1150 to 1176)
        int used = 0;
        for (int c = 0; c < kCollectors; ++c)
            used += b.colOn[static_cast<std::size_t>(c)] ? 1 : 0;
        for (int c = 0; c < kCollectors; ++c)
        {
            const auto k = static_cast<std::size_t>(c);
            z.colLen[k] = length(fieldOr(doc, P::colLen, c, 0.0), bike ? 0.25 : 0.38);
            z.colBore[k] = bore(fieldOr(doc, "exhaust.colD", c, 0.0), pipeBore * (used == 1 ? 1.0 : std::sqrt(0.85)));
            z.volBore[k] = b.colVol[k] > 1.0e-6f ? std::sqrt(static_cast<double>(b.colVol[k]) / 0.06 / kPi4) : 0.0;
        }

        // each side's chain
        const bool machine = fieldOr(doc, "boost.model", -1, 0.0) > 0.5 && b.turbos != Turbos::none;
        z.crossAt = b.cross != 0 && machine ? 1 : b.crossAt;   // 544: behind a turbine a crossover sits after the main pipes
        z.narrowed = b.turbos != Turbos::none && !machine;
        z.gate = machine && fieldOr(doc, "boost.gate", -1, 0.0) > 0.5;
        const double c = std::sqrt(1.35 * 287.0 * (std::isfinite(gasK) && gasK > 0.0 ? gasK : 700.0));   // heat2.fm cOf()
        for (int s = 0; s < b.sides; ++s)
        {
            const auto k = static_cast<std::size_t>(s);
            if (!b.sideOn[k])
                continue;
            SideSize& side = z.side[k];
            const auto at = [&](const char* path, double def) { return fieldOr(doc, path, s, def); };
            const auto add = [&](K kind, int slot, Size len, Size d) { side.chain.push_back({ kind, slot, len, d }); };
            const auto own = [](double v) { return Size{ v, true }; };
            const Size d = bore(at("exhaust.mainD", 0.0), pipeBore);
            const Size same = own(d.v);   // a pipe whose bore is the main pipe's
            add(K::main, 0, length(at(P::mainLen, 0.0), b.mainLen[k]), d);
            if (b.cross != 0 && z.crossAt == 1)
                add(K::post, 1, given(doc, "exhaust.postLen", -1, 0.4), same);
            const double hz = std::max(1.0, at("exhaust.resHz", 200.0));
            if (b.res[k] == 1)        // 1263 to 1274
            {
                side.stub = own(std::max(c / (4.0 * hz), 0.03));
                side.stubBore = bore(at("exhaust.resD", 0.0), d.v);
            }
            else if (b.res[k] == 2)   // 1275 to 1296
            {
                side.stubBore = bore(at("exhaust.resD", 0.0), 0.5 * d.v);
                const double volume = at("exhaust.resVol", 0.003), w = 6.28318531 * hz;
                side.stub = own(std::clamp(kPi4 * side.stubBore.v * side.stubBore.v * c * c / (volume * w * w), 0.02, 2.0));
                side.chamber = 0.12;
                side.chamberBore = std::sqrt(volume / 0.12 / kPi4);
            }
            z.sound = z.sound || side.stub.v > 0.0;
            if (b.res[k] == 1 || b.res[k] == 2)
                add(K::link, 4, given(doc, "exhaust.linkLen", -1, 0.4), same);
            else if (b.res[k] == 3)
                add(K::bottle, 4, given(doc, "exhaust.resLen", s, 0.4), same);
            // the muffler (1314 to 1470)
            const double size = at("exhaust.mufSize", -1.0), mu = size >= 0.0 ? size : dial(doc, "exhaust.muffler", 0.5);
            const Size m = length(at(P::mufLen, 0.0), b.mufLen[k]);
            const auto of = [&](double share) { return Size{ m.v * share, m.derived }; };
            const auto wide = [&](double times) { return own(d.v * std::sqrt(times)); };
            if (b.byp[k] != 0)
                add(K::tube, 14, own(0.25), same);
            const double before = side.length();
            const double between = bike ? 0.12 : 0.20;
            if (b.muf[k] == 1)
                add(K::core, 5, Size{ 1.6 * m.v + between, m.derived }, same);
            else if (b.muf[k] == 2)
            {
                add(K::can, 5, m, wide(1.0 + 15.0 * mu));
                add(K::tube, 6, own(between), same);
                add(K::can, 7, of(0.6), wide(1.0 + 9.0 * mu));
            }
            else if (b.muf[k] == 3)
            {
                add(K::can, 5, of(0.45), wide(1.0 + 6.0 * mu));
                add(K::tube, 6, of(0.8), same);
                add(K::can, 7, of(0.45), wide(1.0 + 6.0 * mu));
                add(K::tube, 8, of(0.8), same);
            }
            if (b.byp[k] != 0)
            {
                side.bypass = own(side.length() - before + 0.5);   // 1531: as long as the can and its two tubes
                side.bypassBore = bore(fieldOr(doc, "exhaust.bypassD", -1, 0.0), d.v);
                add(K::tube, 9, own(0.25), same);
            }
            add(K::tail, 11, length(at(P::tailLen, 0.0), b.tailLen[k]), bore(at("exhaust.tailD", 0.0), tailBore));
            if (b.tips[k] == 2)
            {
                side.tip = 0.15;
                side.tipBore = 0.7071 * side.chain.back().bore.v;
            }
        }

        // an H (1572 to 1582): its bore against the first side's main pipe
        if (b.cross == 1 && !z.side[0].chain.empty())
        {
            z.crossLen = given(doc, "exhaust.crossLen", -1, 0.25);
            const double share = std::max(dial(doc, P::crossover, 0.0), 0.001);
            z.crossBore = bore(fieldOr(doc, "exhaust.crossD", -1, 0.0), z.side[0].chain.front().bore.v * std::sqrt(share));
        }
        return z;
    }
}
