// ui/views/valves/HeadBelow.cpp: see HeadBelow.h.
#include "views/valves/HeadBelow.h"

#include "views/engine/EngineModel.h"
#include "views/engine/StageDraw.h"
#include "views/valves/ValvesModel.h"

#include <algorithm>
#include <cmath>
#include <limits>

namespace tee::ui::valves
{
    namespace
    {
        using funkgui::Canvas;
        using funkgui::Col;
        using funkgui::Point;
        using funkgui::Rect;
        namespace lk = look;

        constexpr double kFull = 2.0 * kPi;
        constexpr double kSlack = 1e-9;      // radians: a ring that just closes fits
        constexpr double kInfinity = std::numeric_limits<double>::infinity();
        constexpr float kEdge = 3.0f;        // px round the bore
        constexpr float kBeside = 14.0f;     // px between the bore and its words

        // The least angle at the bore's centre between two circles of radii a and b against the wall of a bore of radius R:
        // infinite when no diameter of it holds the two.
        double apart(double R, double a, double b)
        {
            if (a + b > R * (1.0 + 1e-12))
                return kInfinity;
            const double x = R - a, y = R - b;
            const double k = (x * x + y * y - (a + b) * (a + b)) / (2.0 * x * y);
            return std::acos(std::clamp(k, -1.0, 1.0));
        }

        // The ring's angles, valve k to the next, for a gap g: each valve g / 2 fatter, the bore g / 2 smaller all round.
        struct Ring
        {
            std::array<double, 5> angle{};
            bool fits = false;
        };
        Ring ringOf(const HeadSizes& s, double dIn, double dEx, double g)
        {
            Ring ring;
            const int n = s.in.n + s.ex.n;
            const double R = 0.5 * (s.bore - g);
            const auto r = [&](int k) { return 0.5 * ((k % n < s.in.n ? dIn : dEx) + g); };
            double sum = 0.0;
            for (int k = 0; k < n; ++k)
                sum += ring.angle[static_cast<std::size_t>(k)] = apart(R, r(k), r(k + 1));
            // (three intakes must clear one another too, the first and the last with small exhausts between them)
            ring.fits = sum <= kFull + kSlack && !(s.in.n == 3 && 3.0 * ring.angle[0] > kFull + kSlack);
            return ring;
        }

        // The most t of [0, hi] that `ok` takes, given that it takes 0 and nothing after the first it refuses.
        template <class Ok>
        double most(double hi, Ok ok)
        {
            double lo = 0.0;
            for (int i = 0; i < 50; ++i)
            {
                const double mid = 0.5 * (lo + hi);
                (ok(mid) ? lo : hi) = mid;
            }
            return lo;
        }

        // The valve that carries a kind's grip: the first of a pair, the middle one of three.
        int gripOf(const HeadSizes& s, bool intake) { return intake ? (s.in.n == 3 ? 1 : 0) : s.in.n; }

        // Its rim point (m): on the side of the other kind. Two valves lie on one line, where the two points would meet: the
        // intake's then stands above it and the exhaust's below.
        struct RimPoint
        {
            double x = 0.0, y = 0.0;
        };
        RimPoint rimOf(const HeadSizes& s, const HeadPlan& p, bool intake)
        {
            const HeadPlan::Valve& v = p.valve[static_cast<std::size_t>(gripOf(s, intake))];
            const double way = intake ? 1.0 : -1.0;
            const double k = p.n == 2 ? std::sqrt(0.5) : 1.0;
            return { v.x + way * k * v.r, p.n == 2 ? v.y + way * k * v.r : v.y };
        }

        // Words broken at spaces to a width.
        std::vector<std::string> wrapped(const Canvas& c, const std::string& text, const funkgui::TextStyle& st, float w)
        {
            std::vector<std::string> out;
            std::string line;
            for (std::size_t i = 0; i < text.size();)
            {
                const std::size_t e = std::min(text.find(' ', i), text.size());
                const std::string word = text.substr(i, e - i);
                const std::string longer = line.empty() ? word : line + " " + word;
                if (line.empty() || c.textWidth(longer.c_str(), st) <= w)
                    line = longer;
                else
                {
                    out.push_back(line);
                    line = word;
                }
                i = e + 1;
            }
            if (!line.empty())
                out.push_back(line);
            return out;
        }
    }

    HeadSizes headOf(const FieldDoc& doc)
    {
        HeadSizes s;
        const engine::EngineSize size = engine::sizeOf(doc);
        const double model = fieldValue(doc, VF::model);
        if (size.kind == engine::SizeKind::rotary)
            s.none = "A rotary breathes through ports: it has no valves.";
        else if (size.kind == engine::SizeKind::twoStroke)
            s.none = "A two-stroke breathes through ports: it has no valves.";
        else if (!std::isfinite(fieldValue(doc, VF::valves)))
            s.none = "This build says nothing of its valves.";
        else if (std::isfinite(model) && model < 0.5)
            s.none = "The engine runs the cam dial, which uses no valve sizes.";
        else if (!(size.bore > 0.0))
            s.none = "This build has no bore to draw valves in.";
        if (!s.none.empty())
            return s;
        s.bore = size.bore;
        // the split by the count and the simulator's own diameters: the flow bench's (area.fm, Head::setup)
        const Bench b = benchOf(doc, s.bore);
        const auto kind = [&](HeadSizes::Kind& k, int n, double inUse, VF f) {
            k.n = n;
            const double v = fieldValue(doc, f);
            k.stated = std::isfinite(v) && v > 0.0 ? v : 0.0;
            k.d = std::min(inUse, s.bore);
            const int at = engine::findField(doc, path(f));
            k.most = at >= 0 ? doc.info(at).max : s.bore;
        };
        kind(s.in, b.nIn, b.dIn, VF::dIn);
        kind(s.ex, b.nEx, b.dEx, VF::dEx);
        return s;
    }

    HeadPlan planOf(const HeadSizes& s)
    {
        HeadPlan p;
        if (!s.known())
            return p;
        p.n = s.in.n + s.ex.n;
        p.touching = !ringOf(s, s.in.d, s.ex.d, 0.0).fits;
        double share = 1.0;
        if (p.touching)
            share = most(1.0, [&](double t) { return ringOf(s, t * s.in.d, t * s.ex.d, 0.0).fits; });
        else
            p.gap = most(s.bore, [&](double g) { return ringOf(s, s.in.d, s.ex.d, g).fits; });
        Ring ring = ringOf(s, share * s.in.d, share * s.ex.d, p.gap);
        // What the ring leaves over goes between the kinds, so that each kind's own stay together.
        double over = kFull;
        for (int k = 0; k < p.n; ++k)
            over -= ring.angle[static_cast<std::size_t>(k)];
        ring.angle[static_cast<std::size_t>(s.in.n - 1)] += 0.5 * over;
        ring.angle[static_cast<std::size_t>(p.n - 1)] += 0.5 * over;
        // The intakes' middle at the left, the ring anticlockwise from the upper left.
        double a = kPi;
        for (int k = 0; k + 1 < s.in.n; ++k)
            a -= 0.5 * ring.angle[static_cast<std::size_t>(k)];
        for (int k = 0; k < p.n; ++k)
        {
            HeadPlan::Valve& v = p.valve[static_cast<std::size_t>(k)];
            v.intake = k < s.in.n;
            v.r = 0.5 * (v.intake ? s.in.d : s.ex.d);
            const double out = std::max(0.0, 0.5 * s.bore - p.gap - v.r);
            v.x = out * std::cos(a);
            v.y = out * std::sin(a);
            a += ring.angle[static_cast<std::size_t>(k)];
        }
        for (int i = 0; i < p.n; ++i)
            for (int j = 0; j < i; ++j)
            {
                HeadPlan::Valve &v = p.valve[static_cast<std::size_t>(i)], &u = p.valve[static_cast<std::size_t>(j)];
                if (std::hypot(v.x - u.x, v.y - u.y) < v.r + u.r - 1e-7)
                    v.overlaps = u.overlaps = true;
            }
        return p;
    }

    HeadPlaces placesOf(const HeadSizes& s, Rect at)
    {
        HeadPlaces h;
        const float across = std::min(at.h, at.w * 0.57f) - 2.0f * kEdge;
        if (!s.known() || !(across > 0.0f))
            return h;
        h.shown = true;
        h.radius = 0.5f * across;
        h.centre = { at.x + kEdge + h.radius, at.centreY() };
        h.pxPerM = static_cast<double>(across) / s.bore;
        const float wx = h.centre.x + h.radius + kBeside;
        h.words = { wx, at.y, std::max(0.0f, at.right() - wx), at.h };
        const HeadPlan p = planOf(s);
        const auto px = [&](double x, double y) {
            return Point{ h.centre.x + static_cast<float>(x * h.pxPerM), h.centre.y - static_cast<float>(y * h.pxPerM) };
        };
        const auto grip = [&](HeadPlaces::Grip& g, bool intake) {
            const HeadPlan::Valve& v = p.valve[static_cast<std::size_t>(gripOf(s, intake))];
            const RimPoint r = rimOf(s, p, intake);
            g.centre = g.number = px(v.x, v.y);
            g.rim = px(r.x, r.y);
            g.r = static_cast<float>(v.r * h.pxPerM);
        };
        grip(h.in, true);
        grip(h.ex, false);
        return h;
    }

    double diameterAt(const HeadSizes& taken, Rect at, bool intake, Point grip)
    {
        const HeadSizes::Kind& k = intake ? taken.in : taken.ex;
        const HeadPlaces h = placesOf(taken, at);
        if (!h.shown || !std::isfinite(grip.x))
            return std::isfinite(k.d) ? k.d : 0.0;
        // how far the rim is from the bore's centre, the way this kind grows
        const double way = intake ? 1.0 : -1.0;
        const double want = way * static_cast<double>(grip.x - h.centre.x) / h.pxPerM;
        HeadSizes t = taken;
        double& d = intake ? t.in.d : t.ex.d;
        const auto rim = [&](double x) {
            d = x;
            return way * rimOf(t, planOf(t), intake).x;
        };
        const double full = rim(taken.bore);
        const double v = want >= full ? taken.bore + 2.0 * (want - full)
                                      : most(taken.bore, [&](double x) { return rim(x) <= want; });
        return std::clamp(v, 0.0, std::max(0.0, k.most));
    }

    std::vector<HeadWord> headWords(const HeadSizes& s, const Units& units)
    {
        using K = HeadWord::Kind;
        if (!s.known())
            return { { K::note, s.none } };
        const auto mm = [&](double v) { return units.format(Quantity::length, v); };
        const auto size = [&](const HeadSizes::Kind& k) {
            return (k.n > 1 ? std::to_string(k.n) + " x " : std::string()) + mm(k.d);
        };
        std::vector<HeadWord> out{ { K::bore, mm(s.bore) }, { K::intake, size(s.in), s.in.derived() },
                                   { K::exhaust, size(s.ex), s.ex.derived() } };
        // (the size stated is the one figure the drawing cannot show; both in one sentence, for the room)
        const bool in = s.held(s.in), ex = s.held(s.ex);
        if (in && ex)
            out.push_back({ K::note, "Stated " + mm(s.in.stated) + " and " + mm(s.ex.stated) + ", used at the bore." });
        else if (in || ex)
        {
            std::string t = (in ? "Intake stated " + mm(s.in.stated) : "Exhaust stated " + mm(s.ex.stated)) + ", used at the bore";
            // (one sentence with the other kind's: the least rect has no room for two beside the doubt)
            if ((in ? s.ex : s.in).derived())
                t += in ? "; exhaust the simulator's own" : "; intake the simulator's own";
            out.push_back({ K::note, t + "." });
        }
        else if (s.in.derived() || s.ex.derived())
            out.push_back({ K::note, s.in.derived() && s.ex.derived() ? "Dim: the simulator's own sizes." : "Dim: the simulator's own size." });
        if (planOf(s).touching)
            out.push_back({ K::doubt, "Valves touch. Canted ones have more room than this flat view." });
        out.push_back({ K::note, "Drawn evenly spaced: the simulator knows sizes, not places." });
        return out;
    }

    void drawHead(Canvas& c, Rect at, const HeadSizes& s, const Units& units, const lk::Palette& p, const HeadSizes* before)
    {
        using K = HeadWord::Kind;
        constexpr float kLine = 13.0f;
        const std::vector<HeadWord> words = headWords(s, units);
        const HeadPlaces h = placesOf(s, at);
        if (!h.shown)
        {
            if (at.isEmpty() || s.none.empty())
                return;
            const std::vector<std::string> lines = wrapped(c, s.none, lk::kBody, at.w - 2.0f * lk::kPad);
            float y = at.centreY() - 0.5f * kLine * static_cast<float>(lines.size() - 1);
            for (const std::string& l : lines)
            {
                stage::putCentred(c, l, at.centreX(), y, lk::kBody, p.dim);
                y += kLine;
            }
            return;
        }
        const HeadPlan plan = planOf(s);
        const auto X = [&](double x) { return h.centre.x + static_cast<float>(x * h.pxPerM); };
        const auto Y = [&](double y) { return h.centre.y - static_cast<float>(y * h.pxPerM); };
        const auto R = [&](double r) { return static_cast<float>(r * h.pxPerM); };
        const auto ink = [&](bool intake) { return intake ? p.cold : p.hot; };
        c.disc(h.centre.x, h.centre.y, h.radius, p.ground, lk::kDiagram.wall, p.label);
        // the faces first, then every rim, so that no valve hides another's
        for (int i = 0; i < plan.n; ++i)
        {
            const HeadPlan::Valve& v = plan.valve[static_cast<std::size_t>(i)];
            c.disc(X(v.x), Y(v.y), R(v.r), p.over(ink(v.intake), 0.14f));
        }
        if (before != nullptr && before->known() && before->bore == s.bore && before->in.n == s.in.n && before->ex.n == s.ex.n)
        {
            const HeadPlan was = planOf(*before);
            for (int i = 0; i < was.n; ++i)
            {
                const HeadPlan::Valve& v = was.valve[static_cast<std::size_t>(i)];
                c.disc(X(v.x), Y(v.y), R(v.r), lk::kClear, lk::kHair, p.dim);
            }
        }
        for (int i = 0; i < plan.n; ++i)
        {
            const HeadPlan::Valve& v = plan.valve[static_cast<std::size_t>(i)];
            c.disc(X(v.x), Y(v.y), R(v.r), lk::kClear, lk::kDiagram.wall, v.overlaps ? p.warning : ink(v.intake));
        }
        // the words: the three sizes from the top, the sentences from the bottom
        const Rect& w = h.words;
        float y = w.y + 2.0f;
        float foot = w.bottom() - 2.0f;
        for (const HeadWord& t : words)
        {
            if (t.kind != K::bore && t.kind != K::intake && t.kind != K::exhaust)
                continue;
            const char* name = t.kind == K::bore ? "BORE" : t.kind == K::intake ? "INTAKE" : "EXHAUST";
            c.text(name, w.x, y, lk::kCaps, t.kind == K::bore ? p.label : ink(t.kind == K::intake));
            stage::put(c, t.text, w.right(), y, lk::kUnit, t.derived ? p.dim : p.value, funkgui::Align::right);
            y += kLine + 1.0f;
        }
        for (auto t = words.rbegin(); t != words.rend(); ++t)
        {
            if (t->kind != K::note && t->kind != K::doubt)
                continue;
            const std::vector<std::string> lines = wrapped(c, t->text, lk::kUnit, w.w);
            foot -= kLine * static_cast<float>(lines.size());
            for (std::size_t i = 0; i < lines.size(); ++i)
                c.text(lines[i].c_str(), w.x, foot + kLine * static_cast<float>(i), lk::kUnit,
                       t->kind == K::doubt ? p.warning : p.label);
            foot -= 4.0f;
        }
    }
}
