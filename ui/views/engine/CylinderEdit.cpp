// ui/views/engine/CylinderEdit.cpp: see CylinderEdit.h.
#include "views/engine/CylinderEdit.h"

#include <algorithm>
#include <cmath>

namespace tee::ui::engine
{
    namespace
    {
        constexpr double kArea = kPi / 4.0;

        void write(FieldDoc& doc, EF f, double v)
        {
            if (const int i = findField(doc, kEngineFields[static_cast<int>(f)]); i >= 0)
                doc.set(i, v);
        }
        double most(const FieldDoc& doc, EF f)
        {
            const int i = findField(doc, kEngineFields[static_cast<int>(f)]);
            return i >= 0 ? doc.info(i).max : std::numeric_limits<double>::infinity();
        }
        double least(const FieldDoc& doc, EF f)
        {
            const int i = findField(doc, kEngineFields[static_cast<int>(f)]);
            return i >= 0 ? doc.info(i).min : 0.0;
        }
        // One number as the Spec holds it.
        bool same(double a, double b) { return static_cast<float>(a) == static_cast<float>(b); }

        // The limits on the size of the engine the document describes.
        struct Limits
        {
            double sweptLo = kSweptMin, sweptHi = kSweptMax;   // m^3 a cylinder
            std::string sweptLoWhy = "a cylinder is 30 cc at least", sweptHiWhy = "a cylinder is 5 L at most";
            double ratioLo = 0.3, ratioHi = 3.0;               // bore over stroke
            std::string ratioLoWhy = "the bore is 0.3 of the stroke at least", ratioHiWhy = "the bore is 3 strokes at most";
        };
        Limits limitsOf(const FieldDoc& doc)
        {
            Limits l;
            if (sizeIn(doc) != SizeIn::listed)
                return l;
            l.ratioLo = 0.5;
            l.ratioHi = 2.0;
            l.ratioLoWhy = "a listed engine's bore is half its stroke at least";
            l.ratioHiWhy = "a listed engine's bore is twice its stroke at most";
            const int n = std::max(1, sizeOf(doc).count);
            if (const double lo = least(doc, EF::displacement) / n; lo > l.sweptLo)
            {
                l.sweptLo = lo;
                l.sweptLoWhy = "the displacement is at its least";
            }
            if (const double hi = most(doc, EF::displacement) / n; hi < l.sweptHi)
            {
                l.sweptHi = hi;
                l.sweptHiWhy = "the displacement is at its most";
            }
            return l;
        }
        void atLeast(Reach& r, double v, const std::string& why)
        {
            if (v > r.lo)
            {
                r.lo = v;
                r.loWhy = why;
            }
        }
        void atMost(Reach& r, double v, const std::string& why)
        {
            if (v < r.hi)
            {
                r.hi = v;
                r.hiWhy = why;
            }
        }
        // A rod somebody stated and the simulator reads; NaN: none.
        double statedRod(const FieldDoc& doc)
        {
            const double rod = fieldValue(doc, EF::rod);
            return rodTaken(doc) && std::isfinite(rod) && rod > 0.0 ? rod : kNaN;
        }
        constexpr double kRodLo = 1.1, kRodHi = 3.0;   // strokes: engine.fm's 2.2 to 6 crank radii
    }

    SizeIn sizeIn(const FieldDoc& doc)
    {
        if (twoStrokeRuns(doc))
            return SizeIn::none;
        switch (sizeOf(doc).kind)
        {
            case SizeKind::preset: return SizeIn::listed;
            case SizeKind::customDials: return SizeIn::ownUnset;
            case SizeKind::customBore: return SizeIn::own;
            case SizeKind::none:
            case SizeKind::rotary:
            case SizeKind::twoStroke: break;
        }
        return SizeIn::none;
    }

    BoreStroke sizeNow(const FieldDoc& doc)
    {
        const SizeIn in = sizeIn(doc);
        if (in == SizeIn::none)
            return {};
        const EngineSize z = sizeOf(doc);
        BoreStroke s{ z.bore, z.stroke };
        if (in == SizeIn::own)
        {
            // the fields themselves, unless the simulator holds them to another size
            const BoreStroke f{ fieldValue(doc, EF::bore), fieldValue(doc, EF::stroke) };
            return std::fabs(f.bore - s.bore) <= 1e-6 * s.bore && std::fabs(f.stroke - s.stroke) <= 1e-6 * s.stroke ? f : s;
        }
        const BoreStroke round{ std::round(s.bore * 1e7) / 1e7, std::round(s.stroke * 1e7) / 1e7 };
        const double disp = fieldValue(doc, EF::displacement), ratio = fieldValue(doc, EF::boreStroke);
        if (round.stroke > 0.0 && same(z.count * kArea * round.bore * round.bore * round.stroke, disp)
            && same(round.bore / round.stroke, ratio))
            return round;
        return s;
    }

    void writeSize(FieldDoc& doc, double bore, double stroke)
    {
        if (!(bore > 0.0 && stroke > 0.0))
            return;
        switch (sizeIn(doc))
        {
            case SizeIn::none: return;
            case SizeIn::listed:
            {
                const int n = std::max(1, sizeOf(doc).count);
                write(doc, EF::displacement, n * kArea * bore * bore * stroke);
                write(doc, EF::boreStroke, bore / stroke);
                return;
            }
            case SizeIn::own:
            case SizeIn::ownUnset:
                write(doc, EF::bore, bore);
                write(doc, EF::stroke, stroke);
                return;
        }
    }

    void clearSize(FieldDoc& doc)
    {
        if (sizeIn(doc) != SizeIn::own)
            return;
        write(doc, EF::bore, 0.0);
        write(doc, EF::stroke, 0.0);
    }

    Reach boreReach(const FieldDoc& doc)
    {
        Reach r;
        const double s = sizeNow(doc).stroke;
        if (!(s > 0.0))
            return r;
        const Limits l = limitsOf(doc);
        atLeast(r, std::sqrt(l.sweptLo / (kArea * s)), l.sweptLoWhy);
        atLeast(r, l.ratioLo * s, l.ratioLoWhy);
        atMost(r, std::sqrt(l.sweptHi / (kArea * s)), l.sweptHiWhy);
        atMost(r, l.ratioHi * s, l.ratioHiWhy);
        if (sizeIn(doc) != SizeIn::listed)
        {
            atLeast(r, least(doc, EF::bore), "the narrowest bore there is");
            atMost(r, most(doc, EF::bore), "the widest bore there is");
        }
        return r;
    }

    Reach strokeReach(const FieldDoc& doc)
    {
        Reach r;
        const double b = sizeNow(doc).bore;
        if (!(b > 0.0))
            return r;
        const Limits l = limitsOf(doc);
        atLeast(r, l.sweptLo / (kArea * b * b), l.sweptLoWhy);
        atLeast(r, b / l.ratioHi, l.ratioHiWhy);
        atMost(r, l.sweptHi / (kArea * b * b), l.sweptHiWhy);
        atMost(r, b / l.ratioLo, l.ratioLoWhy);
        if (sizeIn(doc) != SizeIn::listed)
        {
            atLeast(r, least(doc, EF::stroke), "the shortest stroke there is");
            atMost(r, most(doc, EF::stroke), "the longest stroke there is");
        }
        if (const double rod = statedRod(doc); std::isfinite(rod))
        {
            atLeast(r, rod / kRodHi, "the rod is 3 strokes at most");
            atMost(r, rod / kRodLo, "the rod is 1.1 strokes at least");
        }
        return r;
    }

    Reach rodReach(const FieldDoc& doc)
    {
        Reach r;
        const double s = sizeNow(doc).stroke;
        if (!(s > 0.0) || !rodTaken(doc))
            return r;
        atLeast(r, kRodLo * s, "the rod is 1.1 strokes at least");
        atMost(r, kRodHi * s, "the rod is 3 strokes at most");
        atLeast(r, least(doc, EF::rod), "the shortest rod there is");
        atMost(r, most(doc, EF::rod), "the longest rod there is");
        return r;
    }

    std::string refusal(const FieldDoc& doc, double bore, double stroke)
    {
        if (!(bore > 0.0 && stroke > 0.0))
            return "a bore and a stroke are more than 0";
        const SizeIn in = sizeIn(doc);
        if (in == SizeIn::none)
            return "no cylinder to size";
        const Limits l = limitsOf(doc);
        const double swept = kArea * bore * bore * stroke, ratio = bore / stroke;
        // (a hair's grace: a stop's own value, typed back, is taken)
        constexpr double up = 1.0 + 1e-6, down = 1.0 - 1e-6;
        if (ratio < l.ratioLo * down)
            return l.ratioLoWhy;
        if (ratio > l.ratioHi * up)
            return l.ratioHiWhy;
        if (swept < l.sweptLo * down)
            return l.sweptLoWhy;
        if (swept > l.sweptHi * up)
            return l.sweptHiWhy;
        if (in != SizeIn::listed)
        {
            if (bore < least(doc, EF::bore) * down)
                return "the narrowest bore there is";
            if (bore > most(doc, EF::bore) * up)
                return "the widest bore there is";
            if (stroke < least(doc, EF::stroke) * down)
                return "the shortest stroke there is";
            if (stroke > most(doc, EF::stroke) * up)
                return "the longest stroke there is";
        }
        if (const double rod = statedRod(doc); std::isfinite(rod))
        {
            if (rod < kRodLo * stroke * down)
                return "the rod is 1.1 strokes at least";
            if (rod > kRodHi * stroke * up)
                return "the rod is 3 strokes at most";
        }
        return {};
    }

    bool rodTaken(const FieldDoc& doc)
    {
        const SizeIn in = sizeIn(doc);
        return (in == SizeIn::own || in == SizeIn::ownUnset) && findField(doc, kEngineFields[static_cast<int>(EF::rod)]) >= 0;
    }

    double runsTo(const FieldDoc& doc, double fallback)
    {
        const RevLimit rev = revLimitOf(doc);
        return rev.known() ? rev.rpm * 2.0 * kPi / 60.0 : fallback;
    }
}
