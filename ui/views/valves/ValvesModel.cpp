// ui/views/valves/ValvesModel.cpp: see ValvesModel.h.
#include "views/valves/ValvesModel.h"

#include "views/engine/EngineModel.h"
#include "views/engine/TwoStroke.h"

#include <algorithm>
#include <cmath>
#include <string>

namespace tee::ui::valves
{
    namespace
    {
        constexpr double kSeat = 0.0001524;   // m: the seat's checking height, 0.006 in (cam.fm)
        constexpr double kOneMm = 0.001;
        using engine::wrap;

        double raw(double u, double p, double k)
        {
            const double s = std::sin(kPi * u);
            if (s <= 0.0)
                return 0.0;
            return std::pow(s, p) * (1.0 - std::exp(-k * k * s * s));
        }
        // where the rising side reaches h (a share of its most): u in [0, 0.5] (cam.fm riseTo)
        double riseTo(double h, double p, double k)
        {
            const double top = 1.0 - std::exp(-k * k);
            double lo = 0.0, hi = 0.5;
            for (int i = 0; i < 40; ++i)
            {
                const double mid = 0.5 * (lo + hi);
                (raw(mid, p, k) < h * top ? lo : hi) = mid;
            }
            return 0.5 * (lo + hi);
        }
    }

    namespace
    {
        // The 1 mm duration over the seat's that the ramp k makes (h1, hs: the two heights as shares of the lift)
        double shareAt(double h1, double hs, double p, double k)
        {
            return (1.0 - 2.0 * riseTo(h1, p, k)) / (1.0 - 2.0 * riseTo(hs, p, k));
        }
    }

    double fieldValue(const FieldDoc& doc, VF f) { return engine::fieldValue(doc, path(f)); }

    // ---- a lobe (cam.fm's generator) ---------------------------------------------------------------------------------
    void Lobe::build()
    {
        if (!known())
            return;
        if (free)
        {
            span = std::max(durSeat, 2.0 * flank + 1.0);   // (its two flanks and a degree at the least, as cam.fm runs it)
            open = wrap(centre - 0.5 * span, 720.0);
            return;
        }
        const double liftUse = std::max(std::isfinite(lift) ? lift : 0.010, 0.0012);
        p = 2.0 - 1.5 * std::clamp(std::isfinite(fat) ? fat : 0.5, 0.0, 1.0);
        const double hs = kSeat / liftUse, h1 = kOneMm / liftUse;
        // no 1 mm duration in the build: the reference cam's ramp (231 degrees at the seat, 212 at 1 mm)
        const double d1 = std::isfinite(dur1mm) ? dur1mm : durSeat * 212.0 / 231.0;
        const double want = std::clamp(d1 / std::max(durSeat, 1.0), 0.05, 1.0);
        double lo = -3.0, hi = 4.0;
        for (int i = 0; i < 32; ++i)
        {
            const double mid = 0.5 * (lo + hi), kk = std::exp(mid);
            const double r = (1.0 - 2.0 * riseTo(h1, p, kk)) / (1.0 - 2.0 * riseTo(hs, p, kk));
            (r < want ? lo : hi) = mid;
        }
        k = std::exp(0.5 * (lo + hi));
        // Asked for more than the solve could follow, the simulator takes the sharpest ramp worth having (cam.fm build: the
        // share rises with k only up to a peak), or the k under it that makes what was asked.
        const auto share = [&](double logK) { return (1.0 - 2.0 * riseTo(h1, p, std::exp(logK))) / (1.0 - 2.0 * riseTo(hs, p, std::exp(logK))); };
        // (Only where a 1 mm duration is stated: the ramp above for a build without one is the reference's, and stays)
        if (const double made = share(std::log(k)); std::isfinite(dur1mm) && made < want && want - made >= 0.002)
        {
            double top = 0.0;
            for (double x = 0.0, best = 0.0; x <= 4.0; x += 0.25)   // a coarse look, then thirds about the best
                if (const double s = share(x); s > best)
                {
                    best = s;
                    top = x;
                }
            double a = std::max(top - 0.25, 0.0), b = std::min(top + 0.25, 4.0);
            for (int i = 0; i < 8; ++i)
            {
                const double x = a + (b - a) / 3.0, y = b - (b - a) / 3.0;
                if (share(x) < share(y))
                    a = x;
                else
                    b = y;
            }
            top = 0.5 * (a + b);
            if (share(top) > want)
            {
                a = -3.0;
                b = top;
                for (int i = 0; i < 24; ++i)
                {
                    const double mid = 0.5 * (a + b);
                    (share(mid) < want ? a : b) = mid;
                }
                top = 0.5 * (a + b);
            }
            k = std::exp(top);
        }
        kNorm = 1.0 / (1.0 - std::exp(-k * k));
        span = durSeat / (1.0 - 2.0 * riseTo(hs, p, k));
        made1mm = durSeat * shareAt(h1, hs, p, k);
        open = wrap(centre - 0.5 * span, 720.0);
    }

    RampBand rampBand(double lift, double fat)
    {
        const auto made = [&](double asked) {
            Lobe l;
            l.durSeat = 240.0;   // any: the band is a share, the same for every seat duration
            l.dur1mm = 240.0 * asked;
            l.lift = lift;
            l.fat = fat;
            l.centre = 0.0;
            l.build();
            return l.made1mm / 240.0;
        };
        RampBand b;
        const double liftUse = std::max(lift, 0.0012);
        b.least = shareAt(kOneMm / liftUse, kSeat / liftUse, 2.0 - 1.5 * std::clamp(fat, 0.0, 1.0), std::exp(-3.0));   // the solve's floor (Lobe::build)
        double lo = b.least, hi = 1.0;
        for (int i = 0; i < 14; ++i)
        {
            const double asked = 0.5 * (lo + hi);
            (std::fabs(made(asked) - asked) < 0.002 ? lo : hi) = asked;
        }
        b.most = lo;
        return b;
    }

    double Lobe::lift01(double a) const
    {
        if (!std::isfinite(span) || !std::isfinite(open))
            return 0.0;
        const double s = wrap(a - open, 720.0);
        if (s <= 0.0 || s >= span)
            return 0.0;
        const double u = s / span;
        if (free)
        {
            const double f = std::min(flank / span, 0.5), t = std::min(std::min(u, 1.0 - u) / f, 1.0);
            return t * t * t * (10.0 + t * (-15.0 + 6.0 * t));
        }
        return raw(u, p, k) * kNorm;
    }

    double Lobe::liftAt(double a) const { return lift01(a) * (std::isfinite(lift) ? lift : 1.0); }

    double Lobe::seatOpen() const { return known() ? wrap(centre - 0.5 * durSeat, 720.0) : kNaN; }
    double Lobe::seatClose() const { return known() ? wrap(centre + 0.5 * durSeat, 720.0) : kNaN; }

    // ---- the train -------------------------------------------------------------------------------------------------
    Train trainOf(const FieldDoc& doc)
    {
        Train t;
        const auto v = [&](VF f) { return fieldValue(doc, f); };
        const auto lobe = [&](VF dur, VF d1, VF lift, VF centre, VF fat, bool intake, VF kind) {
            Lobe l;
            l.durSeat = v(dur);
            l.dur1mm = v(d1);
            l.lift = v(lift);
            const double c = v(centre);   // a cam card's: the intake's after the overlap's top, the exhaust's before
            l.centre = std::isfinite(c) ? (intake ? 360.0 + c : 360.0 - c) : kNaN;
            const double f = v(fat);
            l.fat = std::isfinite(f) ? f : 0.5;
            l.free = v(kind) >= 0.5;
            if (l.free)
            {
                // a free valve: where it opens and closes outright (the cycle's degrees), over its flanks
                const double o = v(intake ? VF::freeInOpen : VF::freeExOpen), cl = v(intake ? VF::freeInClose : VF::freeExClose);
                if (std::isfinite(o) && std::isfinite(cl))
                {
                    l.durSeat = wrap(cl - o, 720.0);
                    l.centre = wrap(o + 0.5 * l.durSeat, 720.0);
                }
                const double fl = v(VF::freeFlank);
                if (std::isfinite(fl))
                    l.flank = fl;
                l.lift = v(intake ? VF::inLift : VF::exLift);   // (one lift, on either stage)
            }
            l.build();
            return l;
        };
        t.in = lobe(VF::inDurSeat, VF::inDur1mm, VF::inLift, VF::inCentre, VF::inFat, true, VF::inKind);
        t.ex = lobe(VF::exDurSeat, VF::exDur1mm, VF::exLift, VF::exCentre, VF::exFat, false, VF::exKind);
        t.editable = t.in.known() && t.ex.known();
        const double model = v(VF::model);
        t.labOff = std::isfinite(model) && model < 0.5;
        if (!t.editable)
        {
            // the reference's dial: 0 a mild cam (224 degrees each, 112 apart), 1 a wild one (300, 106)
            const double cam = v(VF::cam);
            if (std::isfinite(cam))
            {
                t.reference = true;
                const double dur = 224.0 + 76.0 * cam, lsa = 112.0 - 6.0 * cam;
                t.in.durSeat = t.ex.durSeat = dur;
                t.in.centre = 360.0 + lsa;
                t.ex.centre = 360.0 - lsa;
                t.in.build();
                t.ex.build();
            }
        }
        t.stages = v(VF::stages) >= 0.5;
        if (t.stages)
        {
            t.inB = lobe(VF::inDurSeatB, VF::inDur1mmB, VF::inLiftB, VF::inCentreB, VF::inFat, true, VF::inKind);
            t.exB = lobe(VF::exDurSeatB, VF::exDur1mmB, VF::exLiftB, VF::exCentreB, VF::exFat, false, VF::exKind);
        }
        if (v(VF::auxOn) >= 0.5)
        {
            const double o = v(VF::auxOpen), d = v(VF::auxDur);
            if (std::isfinite(o) && std::isfinite(d))
            {
                t.aux.durSeat = d;
                t.aux.centre = wrap(o + 0.5 * d, 720.0);
                t.aux.lift = v(VF::auxLift);
                // no cam: the simulator moves it as a free valve, its flanks no more than 0.4 of it (lab.fm apply)
                t.aux.free = true;
                t.aux.flank = std::min(0.4 * d, v(VF::freeFlank));
                t.aux.build();
            }
        }
        t.inPhaseRange = v(VF::inPhaseRange);
        t.exPhaseRange = v(VF::exPhaseRange);
        t.stageSpeed = v(VF::stageSpeed);
        return t;
    }

    AuxFault auxFault(const FieldDoc& doc)
    {
        const auto v = [&](VF f) { return fieldValue(doc, f); };
        // (written so that a field the build has not is no fault)
        if (!(v(VF::auxOn) >= 0.5 && v(VF::model) >= 0.5) || engine::twoStrokeOf(doc).on || engine::layoutOf(doc).rotors > 0)
            return AuxFault::none;
        const double open = v(VF::auxOpen), end = open + v(VF::auxDur);   // degrees of the cycle, 0 and 720 the firing top
        if (end >= 720.0 || open <= 0.0)
            return AuxFault::cannotStart;
        if (end > 660.0 || open < 60.0)   // (within 60 degrees of the firing top, before it or after)
            return AuxFault::mayNotStart;
        return open <= 460.0 && end >= 460.0 ? AuxFault::breathesExhaust : AuxFault::none;
    }

    AuxFaultWords auxFaultWords(AuxFault f)
    {
        switch (f)
        {
            case AuxFault::cannotStart:
                return { "SECOND EXHAUST EVENT LETS THE COMPRESSION OUT AT THE FIRING TOP: THE ENGINE CANNOT START. MOVE IT OR TURN IT OFF", "CANNOT START: SECOND EXHAUST EVENT AT THE FIRING TOP" };
            case AuxFault::mayNotStart:
                return { "SECOND EXHAUST EVENT LETS THE COMPRESSION OUT NEAR THE FIRING TOP: THE ENGINE MAY NOT START. MOVE IT OR TURN IT OFF", "MAY NOT START: SECOND EXHAUST EVENT NEAR THE FIRING TOP" };
            case AuxFault::breathesExhaust:
                return { "SECOND EXHAUST EVENT IS OPEN AS THE ENGINE BREATHES IN: IT MAY NOT START OR IDLE. MOVE IT OR TURN IT OFF", "MAY NOT START: SECOND EXHAUST EVENT IN THE INTAKE STROKE" };
            case AuxFault::none: break;
        }
        return { "", "" };
    }

    std::vector<VF> unreadByFree(const FieldDoc& doc)
    {
        std::vector<VF> out;
        const bool in = fieldValue(doc, VF::inKind) >= 0.5, ex = fieldValue(doc, VF::exKind) >= 0.5;
        if (in)
            out.insert(out.end(), { VF::inDurSeat, VF::inDur1mm, VF::inCentre, VF::inFat, VF::inDurSeatB, VF::inDur1mmB, VF::inLiftB, VF::inCentreB });
        if (ex)
            out.insert(out.end(), { VF::exDurSeat, VF::exDur1mm, VF::exCentre, VF::exFat, VF::exDurSeatB, VF::exDur1mmB, VF::exLiftB, VF::exCentreB });
        if (in && ex)
            out.insert(out.end(), { VF::stages, VF::stageSpeed, VF::stageHyst });
        return out;
    }

    const char* whyUnread(VF f)
    {
        switch (f)
        {
            case VF::inDurSeat: case VF::inDur1mm: case VF::inCentre: case VF::inFat:
            case VF::exDurSeat: case VF::exDur1mm: case VF::exCentre: case VF::exFat:
                return "A free valve has its own events, not a lobe: this does nothing until it is a cam's again.";
            case VF::stages: case VF::stageSpeed: case VF::stageHyst:
                return "Both valves are free, and a free valve is the same on both stages: there is no second cam to change to.";
            default:
                return "A free valve is the same on both stages: its second cam does nothing until it is a cam's again.";
        }
    }

    Events eventsOf(const Lobe& in, const Lobe& ex)
    {
        Events e;
        if (in.known())
        {
            e.ivo = 360.0 - in.seatOpen();
            e.ivc = in.seatClose() - 540.0;
        }
        if (ex.known())
        {
            e.evo = 180.0 - ex.seatOpen();
            e.evc = ex.seatClose() - 360.0;
        }
        if (in.known() && ex.known())
        {
            e.overlap = std::max(0.0, e.ivo + e.evc);
            e.lsa = 0.5 * (in.centre - ex.centre);
        }
        return e;
    }

    // ---- the flow bench ----------------------------------------------------------------------------------------------
    double benchFlow(int n, double d, double q, double l)
    {
        if (l <= 0.0 || !(d > 0.0))
            return 0.0;
        const double area = n * q * 0.4 * 0.785398 * d * d * std::tanh(6.8 * l / d) / 0.9354;   // area.fm areaOf
        return area * std::sqrt(2.0 * 6974.0 / 1.204);                                              // bench.fm
    }

    Bench benchOf(const FieldDoc& doc, double bore)
    {
        Bench b;
        const double valves = fieldValue(doc, VF::valves);
        if (!std::isfinite(valves))
            return b;
        const int nv = std::clamp(static_cast<int>(std::lround(valves)), 2, 5);
        double fi = 0.48, fe = 0.39;
        b.nIn = b.nEx = 1;
        if (nv == 3) { b.nIn = 2; fi = 0.37; fe = 0.44; }
        else if (nv == 4) { b.nIn = b.nEx = 2; fi = 0.39; fe = 0.33; }
        else if (nv == 5) { b.nIn = 3; b.nEx = 2; fi = 0.32; fe = 0.33; }
        const double di = fieldValue(doc, VF::dIn), de = fieldValue(doc, VF::dEx);
        // a stated valve wider than the bore is used at the bore, as the simulator uses it (area.fm, Head::setup)
        const auto held = [&](double d) { return std::isfinite(bore) ? std::min(d, bore) : d; };
        b.dIn = std::isfinite(di) && di > 0.0 ? held(di) : fi * bore;
        b.dEx = std::isfinite(de) && de > 0.0 ? held(de) : fe * bore;
        if (!std::isfinite(b.dIn) || !std::isfinite(b.dEx))
            return b;
        const double qi = fieldValue(doc, VF::portIn), qe = fieldValue(doc, VF::portEx);
        const double qIn = std::isfinite(qi) && qi > 0.0 ? qi : 1.0, qEx = std::isfinite(qe) && qe > 0.0 ? qe : 1.0;
        for (int i = 0; i < 16; ++i)
        {
            const double l = 0.00127 * (i + 1);
            b.lift[static_cast<std::size_t>(i)] = l;
            b.flowIn[static_cast<std::size_t>(i)] = benchFlow(b.nIn, b.dIn, qIn, l);
            b.flowEx[static_cast<std::size_t>(i)] = benchFlow(b.nEx, b.dEx, qEx, l);
        }
        b.known = true;
        return b;
    }

    namespace
    {
        int waitBits(const Live& live)
        {
            const double w = live.get(kTelWaiting);
            return std::isfinite(w) ? static_cast<int>(std::lround(w)) : 0;
        }
    }

    std::string phaserWaitWords(const Live& live, const Units& units, bool intake, bool brief)
    {
        const int w = waitBits(live);
        if ((w & (intake ? kWaitInParked : kWaitExParked)) != 0)
            return "PARKED: NO OIL PRESSURE";
        if ((w & kWaitSlowed) != 0)
        {
            const double t = live.get(kTelOilTemp);
            if (brief || !std::isfinite(t))
                return "SLOWED: COLD OIL";
            return "SLOWED: COLD OIL, " + units.format(Quantity::temperature, t, 0);
        }
        return {};
    }

    std::string stageWaitWords(const Live& live, const Units& units)
    {
        const int w = waitBits(live);
        if ((w & kWaitCoolant) != 0)
        {
            const double now = live.get(kTelCoolant), need = live.get(kTelWaitTemp);
            std::string s = "B WAITS: COOLANT";
            if (std::isfinite(now))
                s += " " + units.format(Quantity::temperature, now, 0);
            if (std::isfinite(need) && need > 0.0)
                s += std::string(std::isfinite(now) ? "," : "") + " NEEDS " + units.format(Quantity::temperature, need, 0);
            return s;
        }
        if ((w & kWaitOilPressure) != 0)
            return "B WAITS: OIL PRESSURE LOW";
        return {};
    }

    Bench benchOf(const FieldDoc& doc, double bore, const Live& live)
    {
        Bench b = benchOf(doc, bore);
        Bench sim = b;
        for (int i = 0; i < 16; ++i)
        {
            const auto at = [&](const char* path) {
                std::string n(path);
                n.replace(n.find("%d"), 2, std::to_string(i));
                return live.get(n);
            };
            const double l = at(kTelBenchLift), qi = at(kTelBenchIn), qe = at(kTelBenchEx);
            if (!(std::isfinite(l) && std::isfinite(qi) && std::isfinite(qe) && l > 0.0))
                return b;
            sim.lift[static_cast<std::size_t>(i)] = l;
            sim.flowIn[static_cast<std::size_t>(i)] = qi;
            sim.flowEx[static_cast<std::size_t>(i)] = qe;
        }
        sim.known = sim.simulated = true;
        return sim;
    }
}
