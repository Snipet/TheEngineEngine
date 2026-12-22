// tests/ui/views/HeadBelowTests.cpp: the head from below (ui/views/valves/HeadBelow.h; docs/handoffs/ieh.md): what the build
// says of a head, the ring its valves are drawn in, a rim under a grip and back, the words and their inks, and the pictures
// (the software rasteriser's). The drawing is on no stage yet: HeadStage below holds it alone.
//
// Its goldens, each for what no other shows:
//   valves.head.four       the usual head, at the least size it is made for (300 x 180), density 2
//   valves.head.two        two valves on one line; the simulator's own sizes, and the words that say so
//   valves.head.five       three and two; density 1
//   valves.head.touching   amber rims over one another, the doubt in words
//   valves.head.paper      the light theme; a valve stated over the bore, drawn at it
//   valves.head.ghost      the rims as they were when a hand took a valve
//   valves.head.none       no head: the words alone
#include "ViewKit.h"

#include "app/Look.h"
#include "views/valves/HeadBelow.h"
#include "views/valves/ValvesDemo.h"

#include <funkgui/canvas/Prim.h>

#include <algorithm>
#include <limits>
#include <optional>

namespace
{
    using namespace tee::test::views;
    namespace vv = tee::ui::valves;
    using tee::ui::FieldInfo;
    using vv::HeadPlan;
    using vv::HeadSizes;

    constexpr int kIn[6] = { 0, 0, 1, 2, 2, 3 }, kEx[6] = { 0, 0, 1, 1, 2, 2 };   // by the count (area.fm)

    HeadSizes head(int valves, double bore, double dIn, double dEx)
    {
        HeadSizes s;
        s.bore = bore;
        s.in = { kIn[valves], std::min(dIn, bore), dIn, 0.08 };
        s.ex = { kEx[valves], std::min(dEx, bore), dEx, 0.07 };
        return s;
    }

    FieldInfo field(const char* path, double value, double most)
    {
        FieldInfo f;
        f.path = path;
        f.min = 0.0;
        f.max = most;
        f.def = value;
        return f;
    }
    // An engine of its own bore, with the lab's head.
    std::vector<FieldInfo> build(double bore, double valves, double dIn, double dEx, double model = 1.0)
    {
        return { field("engine.custom", 1, 1),       field("engine.cylinders", 4, 16), field("engine.bore", bore, 0.2),
                 field("engine.stroke", 0.09, 0.2),  field("valve.model", model, 1),   field("valve.valves", valves, 5),
                 field("valve.dIn", dIn, 0.08),      field("valve.dEx", dEx, 0.07),    field("engine.rotors", 0, 4),
                 field("engine.cycle", 0, 1),        field("engine.displacement", 0.002, 0.03) };
    }
    HeadSizes headOf(std::vector<FieldInfo> f) { return vv::headOf(tee::ui::MemoryDoc(std::move(f))); }

    // The drawing alone, filling its stage; a demo document gives it a context, `sizes` what it draws.
    std::optional<HeadSizes> g_now, g_before;
    class HeadStage final : public tee::ui::Workspace
    {
    public:
        explicit HeadStage(tee::ui::WorkspaceContext& c) : Workspace(c) {}
        const char* id() const override { return "valves"; }
        const char* title() const override { return "HEAD"; }
        std::vector<std::string> sections() const override { return { "valve" }; }

    protected:
        void layout(const funkgui::Rect& s) override { at_ = s; }
        void drawStage(funkgui::Canvas& c, const funkgui::Theme& th) const override
        {
            vv::drawHead(c, at_, *g_now, ctx_.units, tee::ui::look::Palette::of(th), g_before ? &*g_before : nullptr);
        }

    private:
        funkgui::Rect at_{};
    };
    std::unique_ptr<tee::ui::Workspace> makeHeadStage(tee::ui::WorkspaceContext& c) { return std::make_unique<HeadStage>(c); }
    StageRig shown(const HeadSizes& s, float dpi = 2.0f, int w = 300, int h = 180)
    {
        g_now = s;
        g_before.reset();
        return StageRig(makeHeadStage, w, h, dpi);
    }

    // A colour as a primitive holds it. A golden records shapes and text and no colour: what an ink says is checked by it.
    std::uint32_t packed(funkgui::Col c)
    {
        return static_cast<std::uint32_t>(c.r) | static_cast<std::uint32_t>(c.g) << 8 | static_cast<std::uint32_t>(c.b) << 16 | 0xFF000000u;
    }
    bool isKind(const funkgui::Prim& p, funkgui::PrimKind k) { return static_cast<int>(p.d2[2] + 0.5f) == static_cast<int>(k); }

    // What the build says: the split by the count, the simulator's own sizes, a stated one, one over the bore; and why
    // there is no head.
    VIEW_TEST(testHeadFields, "valves.head.fields")
    {
        const double own[6][2] = { {}, {}, { 0.48, 0.39 }, { 0.37, 0.44 }, { 0.39, 0.33 }, { 0.32, 0.33 } };   // area.fm
        for (int v = 2; v <= 5; ++v)
        {
            const HeadSizes s = headOf(build(0.086, v, 0, 0));
            CHECK(s.known() && s.in.n == kIn[v] && s.ex.n == kEx[v]);
            CHECK(s.in.derived() && s.ex.derived());
            CHECK_NEAR(s.bore, 0.086, 1e-9);
            CHECK_NEAR(s.in.d, own[v][0] * 0.086, 1e-9);
            CHECK_NEAR(s.ex.d, own[v][1] * 0.086, 1e-9);
        }
        const HeadSizes stated = headOf(build(0.086, 4, 0.034, 0.028));
        CHECK(!stated.in.derived() && !stated.held(stated.in));
        CHECK_NEAR(stated.in.d, 0.034, 1e-12);
        CHECK_NEAR(stated.ex.d, 0.028, 1e-12);
        CHECK_NEAR(stated.in.most, 0.08, 1e-12);
        CHECK_NEAR(stated.ex.most, 0.07, 1e-12);
        // wider than a 60 mm bore: used at it, what was stated kept
        const HeadSizes over = headOf(build(0.060, 2, 0.078, 0.065));
        CHECK(over.held(over.in) && over.held(over.ex));
        CHECK_NEAR(over.in.d, over.bore, 1e-12);
        CHECK_NEAR(over.ex.d, over.bore, 1e-12);
        CHECK_NEAR(over.in.stated, 0.078, 1e-12);

        const auto why = [](std::vector<FieldInfo> f, const char* path, double value) {
            for (FieldInfo& i : f)
                if (i.path == path)
                    i.def = value;
            const HeadSizes s = headOf(std::move(f));
            return s.known() ? std::string("a head") : s.none;
        };
        const std::vector<FieldInfo> b = build(0.086, 4, 0, 0);
        CHECK(why(b, "valve.model", 1.0) == "a head");
        CHECK(why(b, "valve.model", 0.0).find("cam dial") != std::string::npos);
        CHECK(why(b, "engine.rotors", 1.0).find("rotary") != std::string::npos);
        CHECK(why(b, "engine.cycle", 1.0).find("two-stroke") != std::string::npos);
        CHECK(headOf({}).none.find("nothing of its valves") != std::string::npos);
        CHECK(headOf({ field("valve.valves", 4, 5) }).none.find("no bore") != std::string::npos);
        // with no head every call is safe and shows nothing
        const HeadSizes none = headOf({});
        const funkgui::Rect at{ 0, 0, 300, 180 };
        CHECK(vv::planOf(none).n == 0 && !vv::placesOf(none, at).shown);
        CHECK(std::isfinite(vv::diameterAt(none, at, true, { 40.0f, 40.0f })));
        return 0;
    }

    // The ring: the gap is the same to the wall and between neighbours; nothing passes the bore; intakes left, exhausts right.
    VIEW_TEST(testHeadRing, "valves.head.ring")
    {
        const double B = 0.086;
        for (int v = 2; v <= 5; ++v)
        {
            for (const double di : { 0.10, 0.22, 0.30, 0.36, 0.48, 0.70, 1.00 })
                for (const double de : { 0.10, 0.20, 0.33, 0.44, 0.80 })
                {
                    const HeadPlan p = vv::planOf(head(v, B, di * B, de * B));
                    const std::string what = std::to_string(v) + " valves, " + std::to_string(di) + " and " + std::to_string(de);
                    CHECK(p.n == v);
                    double least = 1.0, inX = 0.0, exX = 0.0;
                    bool any = false;
                    for (int i = 0; i < v; ++i)
                    {
                        const HeadPlan::Valve& a = p.valve[static_cast<std::size_t>(i)];
                        const double wall = 0.5 * B - std::hypot(a.x, a.y) - a.r;
                        CHECK_MSG(wall > -1e-9, what + ": past the bore");
                        CHECK_MSG(a.intake == (i < kIn[v]), what);
                        CHECK_NEAR(a.r, 0.5 * (a.intake ? di : de) * B, 1e-12);
                        CHECK_NEAR(wall, p.gap, 1e-9);
                        (a.intake ? inX : exX) += a.x / (a.intake ? kIn[v] : kEx[v]);
                        any = any || a.overlaps;
                        for (int j = 0; j < i; ++j)
                        {
                            const HeadPlan::Valve& u = p.valve[static_cast<std::size_t>(j)];
                            least = std::min(least, std::hypot(a.x - u.x, a.y - u.y) - a.r - u.r);
                        }
                    }
                    CHECK_MSG(inX <= 1e-9 && exX >= -1e-9, what + ": a kind on the wrong side");
                    CHECK_MSG(p.touching == any, what + ": touching, and no valve overlaps (or the other way)");
                    CHECK_MSG(p.touching ? least < 0.0 : least > p.gap - 1e-7, what + ": nearest " + std::to_string(least * 1e3) + " mm");
                    if (!p.touching && di > 0.2 && de > 0.19)
                        CHECK_NEAR(least, p.gap, 1e-7);   // the widest: some pair is that near
                }
            // where equal valves stop fitting: the known packings of equal circles in a circle
            const double equal[6] = { 0, 0, 0.5, 0.46410, 0.41421, 0.37019 };
            CHECK_MSG(!vv::planOf(head(v, B, (equal[v] - 1e-4) * B, (equal[v] - 1e-4) * B)).touching, std::to_string(v));
            CHECK_MSG(vv::planOf(head(v, B, (equal[v] + 1e-4) * B, (equal[v] + 1e-4) * B)).touching, std::to_string(v));
        }
        // shipped heads, by the study's own figures: the 2.0 turbo four's and the 7.0 V8's
        CHECK_NEAR(vv::planOf(head(4, 0.0825, 0.0338, 0.028)).gap, 0.00218, 1e-5);
        CHECK_NEAR(vv::planOf(head(2, 0.1048, 0.056, 0.041)).gap, 0.0026, 1e-8);
        return 0;
    }

    // Two and four valves fit when N1's packing says so (docs/handoffs/patches/n1-packing.patch, written out here).
    VIEW_TEST(testHeadPacking, "valves.head.packing")
    {
        const auto slack4 = [](double di, double de) {
            const double ri = 0.5 * di, re = 0.5 * de, wi = (0.5 - ri) * (0.5 - ri) - ri * ri, we = (0.5 - re) * (0.5 - re) - re * re;
            return wi < 0.0 || we < 0.0 ? -1.0 : std::sqrt(wi) + std::sqrt(we) - 2.0 * std::sqrt(ri * re);
        };
        int fit = 0, not4 = 0;
        for (double di = 0.05; di < 1.0; di += 0.0237)
            for (double de = 0.05; de < 1.0; de += 0.0231)
            {
                const std::string what = std::to_string(di) + " and " + std::to_string(de);
                if (std::fabs(1.0 - di - de) > 1e-6)
                    CHECK_MSG(vv::planOf(head(2, 1.0, di, de)).touching == (di + de > 1.0), what);
                const double k = slack4(di, de);
                if (std::fabs(k) > 1e-6)
                    CHECK_MSG(vv::planOf(head(4, 1.0, di, de)).touching == (k < 0.0), what);
                ++(k < 0.0 ? not4 : fit);
            }
        CHECK(fit > 100 && not4 > 100);
        return 0;
    }

    // The scale is the bore's alone; the grip's rim always moves the way its valve grows, and gives its diameter back.
    VIEW_TEST(testHeadRim, "valves.head.rim")
    {
        const funkgui::Rect at{ 40.0f, 25.0f, 300.0f, 180.0f };
        const double B = 0.070;   // under both fields' ranges, so that each reaches the bore
        for (int v = 2; v <= 5; ++v)
            for (const bool intake : { true, false })
                for (const double other : { 0.15, 0.33, 0.45, 0.80 })
                {
                    float last = 0.0f;
                    for (int i = 10; i <= 100; i += 3)
                    {
                        const double d = 0.01 * i * B;
                        const HeadSizes s = intake ? head(v, B, d, other * B) : head(v, B, other * B, d);
                        const vv::HeadPlaces h = vv::placesOf(s, at);
                        const vv::HeadPlaces::Grip& g = intake ? h.in : h.ex;
                        const std::string what = std::to_string(v) + (intake ? " intake " : " exhaust ") + std::to_string(i)
                                               + " % beside " + std::to_string(other);
                        CHECK(h.shown);
                        CHECK_NEAR(h.pxPerM * B, 2.0 * h.radius, 1e-3);
                        CHECK_NEAR(h.radius, vv::placesOf(head(v, B, 0.02, 0.02), at).radius, 0.0);
                        CHECK_NEAR(g.r, 0.5 * d * h.pxPerM, 1e-3);
                        CHECK_NEAR(std::hypot(g.rim.x - g.centre.x, g.rim.y - g.centre.y), g.r, 2e-3);
                        const float out = intake ? g.rim.x : -g.rim.x;
                        CHECK_MSG(i == 10 || out > last, what + ": the rim went back");
                        last = out;
                        // from another size of the same valve, as a drag asks
                        HeadSizes taken = s;
                        (intake ? taken.in : taken.ex).d = 0.3 * B;
                        CHECK_MSG(std::fabs(vv::diameterAt(taken, at, intake, g.rim) - d) < 2e-6,
                                  what + ": back as " + std::to_string(vv::diameterAt(taken, at, intake, g.rim) / B));
                    }
                }
        // the two grips of a two-valve head are apart: on one line they would be the gap's 2.6 mm from one another
        const vv::HeadPlaces two = vv::placesOf(head(2, 0.1048, 0.056, 0.041), at);
        CHECK(std::hypot(two.in.rim.x - two.ex.rim.x, two.in.rim.y - two.ex.rim.y) > 40.0f);
        // which valve carries the grip and which side of it: two valves, the intake's up and to the right, the exhaust's down
        // and to the left; a pair, its upper intake or its lower exhaust; three intakes, the middle one, at the far left
        CHECK(two.in.rim.x > two.in.centre.x && two.in.rim.y < two.in.centre.y - 10.0f);
        CHECK(two.ex.rim.x < two.ex.centre.x && two.ex.rim.y > two.ex.centre.y + 10.0f);
        const vv::HeadPlaces four = vv::placesOf(head(4, 0.0825, 0.0338, 0.028), at), five = vv::placesOf(head(5, 0.086, 0.0275, 0.0284), at);
        CHECK(four.in.centre.y < four.centre.y - 10.0f && four.ex.centre.y > four.centre.y + 10.0f);
        CHECK_NEAR(five.in.centre.y, five.centre.y, 0.01);
        CHECK(five.in.centre.x < five.centre.x - 10.0f && five.ex.centre.y > five.centre.y + 10.0f);
        // past the bore it goes on, so that a handle meets its stop; it keeps to the field's range; never NaN
        const HeadSizes s = head(2, B, 0.03, 0.03);
        const float full = vv::placesOf(head(2, B, B, 0.03), at).in.rim.x;
        const double past = vv::diameterAt(s, at, true, { full + 5.0f, 0.0f });
        CHECK(past > B && past < s.in.most);
        CHECK_NEAR(vv::diameterAt(s, at, true, { 5000.0f, 0.0f }), s.in.most, 1e-12);
        CHECK_NEAR(vv::diameterAt(s, at, false, { -5000.0f, 0.0f }), s.ex.most, 1e-12);
        CHECK_NEAR(vv::diameterAt(s, at, true, { -5000.0f, 0.0f }), 0.0, 1e-9);
        CHECK_NEAR(vv::diameterAt(s, at, true, { std::numeric_limits<float>::quiet_NaN(), 0.0f }), 0.03, 1e-12);
        CHECK(!vv::placesOf(s, {}).shown);
        return 0;
    }

    // The words: sizes in the units chosen, the drawing's convention always, the doubt and the held size when there is one,
    // the gap never; and in the least rect the drawing is made for, none of them leaves it, meets another or meets the bore.
    VIEW_TEST(testHeadWords, "valves.head.words")
    {
        const auto said = [](const HeadSizes& s, const tee::ui::Units& u) {
            std::string all;
            for (const vv::HeadWord& w : vv::headWords(s, u))
                all += (w.kind == vv::HeadWord::Kind::doubt ? "! " : "") + w.text + "\n";
            return all;
        };
        tee::ui::Units mm, in;
        CHECK(in.choose(tee::ui::Quantity::length, "in"));
        const HeadSizes fits = head(4, 0.0825, 0.0338, 0.028), worst = head(4, 0.060, 0.078, 0.065);
        CHECK_MSG(said(fits, mm) == "82.5 mm\n2 x 33.8 mm\n2 x 28.0 mm\nDrawn evenly spaced: the simulator knows sizes, not places.\n",
                  said(fits, mm));
        CHECK_MSG(said(fits, in).find("2 x 1.33") != std::string::npos, said(fits, in));
        const std::string w = said(worst, mm);
        CHECK_MSG(w.find("! Valves touch. Canted ones have more room than this flat view.") != std::string::npos, w);
        CHECK_MSG(w.find("Stated 78.0 mm and 65.0 mm, used at the bore.") != std::string::npos, w);
        const HeadSizes one = head(2, 0.060, 0.078, 0.030), other = head(2, 0.060, 0.030, 0.065);
        CHECK_MSG(said(one, mm).find("Intake stated 78.0 mm, used at the bore.") != std::string::npos, said(one, mm));
        CHECK_MSG(said(other, mm).find("Exhaust stated 65.0 mm, used at the bore.") != std::string::npos, said(other, mm));
        CHECK_MSG(w.find("Drawn evenly spaced") != std::string::npos, w);

        // words that say whose a size is: none when both are stated, one sentence with a held size's
        const HeadSizes own = headOf(build(0.086, 5, 0, 0)), ownEx = headOf(build(0.086, 4, 0.034, 0)), heldOwn = headOf(build(0.060, 4, 0.078, 0));
        CHECK_MSG(said(own, mm).find("\nDim: the simulator's own sizes.\n") != std::string::npos, said(own, mm));
        CHECK_MSG(said(ownEx, mm).find("\nDim: the simulator's own size.\n") != std::string::npos, said(ownEx, mm));
        CHECK_MSG(said(heldOwn, mm).find("Intake stated 78.0 mm, used at the bore; exhaust the simulator's own.") != std::string::npos, said(heldOwn, mm));
        CHECK(said(headOf(build(0.060, 4, 0, 0.065)), mm).find("used at the bore; intake the simulator's own.") != std::string::npos);
        CHECK(vv::headWords(ownEx, mm)[2].derived && !vv::headWords(ownEx, mm)[1].derived && !vv::headWords(ownEx, mm)[0].derived);

        // the least rect it is made for, then the pilot's three (docs/handoffs/iec.md): a tab, a panel of its own, a wide low
        // stage; with the most words each head can have
        struct Case
        {
            float w, h;
        };
        const std::vector<HeadSizes> heads{ worst, one, head(5, 0.060, 0.078, 0.065), heldOwn, headOf(build(0.060, 4, 0, 0.065)),
                                            headOf(build(0.086, 4, 0.060, 0)), own };
        for (const Case r : { Case{ 300, 180 }, Case{ 363, 189 }, Case{ 304, 180 }, Case{ 300, 254 } })
            for (std::size_t k = 0; k < heads.size(); ++k)
                for (const bool inches : { false, true })
                {
                    const HeadSizes& most = heads[k];
                    const std::string what = std::to_string(static_cast<int>(r.w)) + " x " + std::to_string(static_cast<int>(r.h)) + ", head "
                                           + std::to_string(k) + (inches ? ", in" : ", mm");
                    StageRig rig = shown(most, 1.0f, static_cast<int>(r.w), static_cast<int>(r.h));
                    CHECK(rig.demo.units.choose(tee::ui::Quantity::length, inches ? "in" : "mm"));
                    rig.settle();
                    const vv::HeadPlaces h = vv::placesOf(most, { 0, 0, r.w, r.h });
                    const funkgui::PrimList& frame = TEE_DRAW(*rig.host);
                    std::vector<funkgui::Prim> glyphs;
                    for (const funkgui::Prim& p : frame.prims)
                        if (isKind(p, funkgui::PrimKind::text))
                            glyphs.push_back(p);
                    CHECK(glyphs.size() > 100);
                    int clash = 0;
                    for (std::size_t i = 0; i < glyphs.size(); ++i)
                    {
                        const funkgui::Prim& a = glyphs[i];
                        CHECK_MSG(a.x0 > h.centre.x + h.radius && a.x1 < r.w + 1.0f && a.y0 > -1.0f && a.y1 < r.h + 1.0f,
                                  what + ": a glyph at " + std::to_string(a.x0) + ", " + std::to_string(a.y0));
                        for (std::size_t j = 0; j < i; ++j)   // (a glyph's box has 1 to 2 px of apron; lines stand 13 px apart)
                        {
                            const funkgui::Prim& b = glyphs[j];
                            clash += std::min(a.x1, b.x1) - std::max(a.x0, b.x0) > 3.0f && std::min(a.y1, b.y1) - std::max(a.y0, b.y0) > 1.0f;
                        }
                    }
                    CHECK_MSG(clash == 0, std::to_string(clash) + " glyphs over others, " + what);
                }
        return 0;
    }

    // The words' inks, on both themes: INTAKE and EXHAUST each in its valves' own, on their own lines; the doubt, all of it
    // and nothing else, in amber; no amber when the valves fit.
    VIEW_TEST(testHeadInks, "valves.head.inks")
    {
        const auto letters = [](const std::string& t) { return static_cast<int>(t.size()) - static_cast<int>(std::count(t.begin(), t.end(), ' ')); };
        for (int theme = 0; theme < 2; ++theme)
            for (const bool touching : { false, true })
            {
                const HeadSizes s = touching ? head(4, 0.086, 0.041, 0.035) : head(4, 0.0825, 0.0338, 0.028);
                StageRig rig = shown(s, 1.0f);
                funkgui::HeadlessHost host(*rig.ws, theme, 1.0f);
                host.resize(300, 180);
                host.tick(60);
                const tee::ui::look::Palette p = tee::ui::look::Palette::of(funkgui::Theme::byIndex(theme));
                struct Found
                {
                    int n = 0;
                    float top = 1e9f, bottom = -1e9f;
                };
                const auto in = [&](funkgui::Col ink) {
                    Found f;
                    for (const funkgui::Prim& g : TEE_DRAW(host).prims)
                        if (isKind(g, funkgui::PrimKind::text) && g.c0 == packed(ink))
                            f = { f.n + 1, std::min(f.top, g.y0), std::max(f.bottom, g.y1) };
                    return f;
                };
                std::string doubt;
                for (const vv::HeadWord& w : vv::headWords(s, rig.demo.units))
                    if (w.kind == vv::HeadWord::Kind::doubt)
                        doubt += w.text;
                const Found cold = in(p.cold), hot = in(p.hot), amber = in(p.warning);
                const std::string what = "theme " + std::to_string(theme) + (touching ? ", touching: " : ", fitting: ");
                CHECK_MSG(cold.n == letters("INTAKE"), what + std::to_string(cold.n) + " glyphs in the intake's ink");
                CHECK_MSG(hot.n == letters("EXHAUST"), what + std::to_string(hot.n) + " glyphs in the exhaust's ink");
                CHECK_MSG(hot.top > cold.top + 10.0f && hot.bottom < 50.0f, what + "INTAKE is the line over EXHAUST");
                CHECK_MSG(doubt.empty() != touching, what + doubt);
                CHECK_MSG(in(p.dim).n == 0, what + "a stated size in the derived ink");
                CHECK_MSG(amber.n == letters(doubt), what + std::to_string(amber.n) + " glyphs in amber");
            }
        // a size the simulator chose itself is dim, its own line's and no other's
        for (const int which : { 1, 2, 3 })   // the intake's, the exhaust's, both
        {
            const HeadSizes s = headOf(build(0.086, 4, (which & 1) != 0 ? 0.0 : 0.034, (which & 2) != 0 ? 0.0 : 0.028));
            StageRig rig = shown(s, 1.0f);
            const tee::ui::look::Palette p = tee::ui::look::Palette::of(funkgui::Theme::byIndex(0));
            int dim[2] = {}, value[2] = {};
            for (const funkgui::Prim& g : TEE_DRAW(*rig.host).prims)
                if (isKind(g, funkgui::PrimKind::text) && g.y0 > 12.0f && g.y0 < 44.0f)   // the two kinds' lines, 14 px apart
                {
                    dim[g.y0 > 27.0f] += g.c0 == packed(p.dim);
                    value[g.y0 > 27.0f] += g.c0 == packed(p.value);
                }
            for (const int k : { 0, 1 })
            {
                const bool own = (which >> k & 1) != 0;
                const int n = letters(vv::headWords(s, rig.demo.units)[static_cast<std::size_t>(k + 1)].text);
                CHECK_MSG(dim[k] == (own ? n : 0) && value[k] == (own ? 0 : n),
                          std::to_string(which) + ", line " + std::to_string(k) + ": " + std::to_string(dim[k]) + " dim, " + std::to_string(value[k]));
            }
        }
        return 0;
    }

    // The pictures, and what only they can say: amber on the valves that overlap and nowhere else, the ghost's rims.
    VIEW_TEST(testHeadPictures, "valves.head")
    {
        const auto rims = [](funkgui::HeadlessHost& host, funkgui::Col ink) {
            int n = 0;
            for (const funkgui::Prim& p : TEE_DRAW(host).prims)
                n += isKind(p, funkgui::PrimKind::rrect) && p.c1 == packed(ink) && p.d2[0] > 0.0f;
            return n;
        };
        const tee::ui::look::Palette dark = tee::ui::look::Palette::of(funkgui::Theme::byIndex(0));
        const HeadSizes four = head(4, 0.0825, 0.0338, 0.028);
        {
            StageRig rig = shown(four);
            golden("valves.head.four", *rig.host);
            CHECK(rims(*rig.host, dark.cold) == 2 && rims(*rig.host, dark.hot) == 2 && rims(*rig.host, dark.warning) == 0);
            g_before = head(4, 0.0825, 0.030, 0.028);
            CHECK(rims(*rig.host, dark.dim) == 4);
            golden("valves.head.ghost", *rig.host);
            g_before = head(2, 0.0825, 0.030, 0.028);   // another head's sizes are no ghost of this one
            CHECK(rims(*rig.host, dark.dim) == 0);
            g_before = head(4, 0.0800, 0.030, 0.028);   // nor another bore's: its scale is another
            CHECK(rims(*rig.host, dark.dim) == 0);
        }
        {
            StageRig rig = shown(headOf(build(0.086, 2, 0, 0)));
            golden("valves.head.two", *rig.host);
        }
        {
            StageRig rig = shown(headOf(build(0.086, 5, 0, 0)), 1.0f);
            golden("valves.head.five", *rig.host);
        }
        {
            StageRig rig = shown(head(4, 0.086, 0.041, 0.035));
            golden("valves.head.touching", *rig.host);
            CHECK(rims(*rig.host, dark.warning) == 4 && rims(*rig.host, dark.cold) == 0);
            g_now = head(2, 0.060, 0.078, 0.030);
            funkgui::HeadlessHost paper(*rig.ws, 1, 2.0f);
            paper.resize(300, 180);
            paper.tick(60);
            golden("valves.head.paper", paper);
        }
        {
            StageRig rig = shown(headOf(build(0.086, 4, 0, 0, 0.0)), 1.0f);
            golden("valves.head.none", *rig.host);
        }
        {
            // two intakes too wide for each other, the exhaust clear of neither: those that overlap are amber
            const HeadSizes s = head(3, 0.086, 0.045, 0.010);
            const HeadPlan p = vv::planOf(s);
            int over = 0;
            for (int i = 0; i < p.n; ++i)
                over += p.valve[static_cast<std::size_t>(i)].overlaps;
            StageRig rig = shown(s, 1.0f);
            CHECK(p.touching && over == 2);
            CHECK(rims(*rig.host, dark.warning) == over && rims(*rig.host, dark.hot) == 1);
        }
        return 0;
    }
}
