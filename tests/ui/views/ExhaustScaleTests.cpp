// tests/ui/views/ExhaustScaleTests.cpp: EXHAUST drawn to scale, the pilot's (ui/views/exhaust/ExhaustScale.h): its sizes are
// the simulator's pipe by pipe, every pipe it draws is on its drawing's one scale, and it says what it does not know.
#include "ViewKit.h"

#include "app/Look.h"
#include "app/ViewWorkspace.h"
#include "views/exhaust/ExhaustDemo.h"
#include "views/exhaust/ExhaustModel.h"
#include "views/exhaust/ExhaustScale.h"
#include "views/exhaust/ExhaustSizes.h"
#include "views/exhaust/ExhaustWorkspace.h"

#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <vector>

namespace tee::test::u3
{
    std::string textCollisions(const funkgui::PrimList& frame);   // ExhaustTests.cpp
}

namespace
{
    using namespace tee::test::views;
    namespace ex = tee::ui::exhaust;
    using Sets = std::vector<std::pair<std::string, double>>;

    // The demo's fields and the rest of the exhaust's that its sizes come from, and the custom engine's.
    std::vector<tee::ui::FieldInfo> fields()
    {
        std::vector<tee::ui::FieldInfo> out = ex::exhaustDemoFields();
        // (the demo's own fields under three of the Spec's names are other things: the Spec's dials instead)
        std::erase_if(out, [](const tee::ui::FieldInfo& f) {
            return f.path == "exhaust.headers" || f.path == "exhaust.pipe" || f.path == "exhaust.crossover" || f.path == "exhaust.muffler"
                || f.path == "engine.bore" || f.path == "engine.stroke";
        });
        const auto add = [&](const std::string& path, double lo, double hi, double def, tee::ui::FieldKind kind = tee::ui::FieldKind::number) {
            for (const tee::ui::FieldInfo& f : out)
                if (f.path == path)
                    return;
            tee::ui::FieldInfo f;
            f.path = path;
            f.label = path;
            f.kind = kind;
            f.min = lo;
            f.max = hi;
            f.def = def;
            out.push_back(f);
        };
        for (const char* dial : { "exhaust.headers", "exhaust.pipe", "exhaust.muffler" })
            add(dial, 0, 1, 0.5);
        add("exhaust.crossover", 0, 1, 0);
        add("engine.displacement", 0.00005, 0.03, 0.00576);
        add("engine.boreStroke", 0.5, 2, 1);
        add("exhaust.postLen", 0.1, 2, 0.4);
        add("exhaust.linkLen", 0.1, 2, 0.4);
        add("exhaust.bypassD", 0, 0.13, 0);
        add("boost.model", 0, 1, 0, tee::ui::FieldKind::integer);
        add("boost.gate", 0, 1, 0, tee::ui::FieldKind::integer);
        for (const char* side : { "[0]", "[1]" })
        {
            add(std::string("exhaust.resD") + side, 0, 0.13, 0);
            add(std::string("exhaust.resVol") + side, 0.0002, 0.02, 0.003);
            add(std::string("exhaust.resLen") + side, 0.1, 1, 0.4);
        }
        add("engine.custom", 0, 1, 0, tee::ui::FieldKind::toggle);
        add("engine.cylinders", 1, 16, 8, tee::ui::FieldKind::integer);
        add("engine.rotors", 0, 4, 0, tee::ui::FieldKind::integer);
        for (int i = 0; i < 16; ++i)
        {
            const std::string at = "[" + std::to_string(i) + "]";
            if (i < 4)
                add("engine.bankAngle" + at, -360, 360, 0);
            add("engine.bank" + at, 0, 3, 0, tee::ui::FieldKind::integer);
            add("engine.pin" + at, 0, 720, 0);
            add("engine.fireRev" + at, 0, 1, 0, tee::ui::FieldKind::integer);
        }
        return out;
    }

    void setAll(tee::ui::FieldDoc& doc, const Sets& sets)
    {
        for (const auto& [path, v] : sets)
        {
            const int f = doc.find(path);
            CHECK_MSG(f >= 0, "no field " + path);
            if (f >= 0)
                doc.set(f, v);
        }
    }

    // The systems drawn: the demo's builds by name, and three of their own that have every part between them.
    const Sets kEverything{ { "engine.layout", 5 }, { "engine.displacement", 0.0018 }, { "boost.kind", 0 }, { "exhaust.primLen[0]", 0.6 },
                            { "exhaust.primD[0]", 0.042 }, { "exhaust.primStepAt", 0.4 }, { "exhaust.primStepD", 1.2 },
                            { "exhaust.colLen[0]", 0.5 }, { "exhaust.colVol[0]", 0.0012 }, { "exhaust.mainLen[0]", 1.9 },
                            { "exhaust.mainD[0]", 0.054 }, { "exhaust.resonator[0]", 3 }, { "exhaust.resLen[0]", 0.3 },
                            { "exhaust.mufSize[0]", 0.7 }, { "exhaust.bypass[0]", 2 }, { "exhaust.bypassD", 0.048 }, { "exhaust.tips[0]", 2 },
                            { "exhaust.tailLen[0]", 0.7 }, { "exhaust.tailD[0]", 0.05 }, { "exhaust.headers", 0.6 }, { "exhaust.pipe", 0.4 } };
    const Sets kStubs{ { "engine.layout", 12 }, { "engine.displacement", 0.0062 }, { "boost.kind", 0 }, { "exhaust.crossKind", 2 },
                       { "exhaust.crossAt", 1 }, { "exhaust.postLen", 0.3 }, { "exhaust.resonator[0]", 1 }, { "exhaust.resonator[1]", 1 },
                       { "exhaust.resHz[0]", 180 }, { "exhaust.resHz[1]", 240 }, { "exhaust.linkLen", 0.5 }, { "exhaust.mufKind[0]", 1 },
                       { "exhaust.mufKind[1]", 3 }, { "exhaust.mufLen[0]", 0.4 }, { "exhaust.mufLen[1]", 0.3 }, { "exhaust.muffler", 0.35 } };
    const Sets kMerges{ { "engine.layout", 13 }, { "engine.displacement", 0.0045 }, { "boost.kind", 0 }, { "exhaust.crossLen", 0.4 },
                        { "exhaust.crossover", 0.5 }, { "exhaust.resonator[0]", 2 }, { "exhaust.resonator[1]", 2 }, { "exhaust.resHz[0]", 120 },
                        { "exhaust.resHz[1]", 120 }, { "exhaust.resVol[0]", 0.004 }, { "exhaust.resVol[1]", 0.002 }, { "exhaust.resD[1]", 0.03 },
                        { "exhaust.mufKind[0]", 0 }, { "exhaust.primaryTo[0]", 0 }, { "exhaust.primaryTo[1]", 1 }, { "exhaust.primaryTo[2]", 2 },
                        { "exhaust.primaryTo[3]", 3 }, { "exhaust.primaryTo[4]", 0 }, { "exhaust.primaryTo[5]", 1 }, { "exhaust.primaryTo[6]", 2 },
                        { "exhaust.primaryTo[7]", 3 }, { "exhaust.collectorTo[0]", 6 }, { "exhaust.collectorTo[1]", 7 },
                        { "exhaust.collectorTo[2]", 6 }, { "exhaust.collectorTo[3]", 7 }, { "exhaust.collectorTo[4]", 0 },
                        { "exhaust.collectorTo[5]", 1 } };
    Sets v16()
    {
        Sets out{ { "engine.custom", 1 }, { "engine.cylinders", 16 }, { "boost.kind", 0 }, { "engine.bankAngle[0]", -22.5 }, { "engine.bankAngle[1]", 22.5 } };
        const double pin[8] = { 337.5, 157.5, 247.5, 67.5, 67.5, 247.5, 157.5, 337.5 };
        for (int i = 0; i < 16; ++i)
        {
            const std::string at = "[" + std::to_string(i) + "]";
            out.push_back({ "engine.bank" + at, i < 8 ? 0 : 1 });
            out.push_back({ "engine.pin" + at, pin[i % 8] });
            out.push_back({ "engine.fireRev" + at, i / 2 % 2 });
        }
        return out;
    }

    struct Rig
    {
        tee::ui::DemoRig demo;
        tee::ui::MemoryDoc doc{ fields() };
        tee::ui::WorkspaceContext ctx{ doc, demo.engine, demo.engine, demo.engine, demo.units, demo.selection, demo.app };
        std::unique_ptr<tee::ui::Workspace> ws;
        // (no case may leave a gesture open on the document: the watch outlives the host, and `end` runs first of all)
        std::unique_ptr<tee::test::GestureWatch> watch;
        std::unique_ptr<funkgui::HeadlessHost> host;
        tee::test::GestureWatch::End end;
        int w, h;

        Rig(const char* build, const Sets& sets, int width = 1128, int height = 874, float dpi = 1.0f, int theme = 0,
            tee::ui::WorkspaceFactory make = tee::ui::makeExhaustPilotWorkspace)
            : demo(4.6, false), w(width), h(height)
        {
            if (build != nullptr)
                ex::setExhaustDemoBuild(doc, build);
            setAll(doc, sets);
            ex::exhaustDemoLive(demo.engine);
            for (int which = 0; which < 4; ++which)
                demo.engine.addScope(which == 0 ? "ductUsed" : which == 1 ? "ductNear" : which == 2 ? "ductFar" : "ductMid",
                                     [this, which](const tee::ui::DemoEngine& e, float* out, int max) {
                                         std::array<std::array<float, 84>, 4> v{};
                                         ex::exhaustDucts(ex::resolveExhaust(doc), e.phase(), e.rpm(), e.throttle(), v[0].data(), v[1].data(),
                                                          v[2].data(), v[3].data());
                                         const int m = std::min(max, 84);
                                         for (int i = 0; i < m; ++i)
                                             out[i] = v[static_cast<std::size_t>(which)][static_cast<std::size_t>(i)];
                                         return m;
                                     });
            ws = make(ctx);
            watch = std::make_unique<tee::test::GestureWatch>(*ws, doc, TEE_GESTURE_FAIL);
            host = std::make_unique<funkgui::HeadlessHost>(*watch, theme, dpi);
            end.of(*watch);
            host->resize(w, h);
            ws->place({ 0.0f, 0.0f, static_cast<float>(w), static_cast<float>(h) });
            host->tick(90);
        }
        // What the workspace lays out: the same arithmetic from the same document, at 700 K.
        ex::ScaleGeo scale(ex::Geo& g) const
        {
            const ex::ExhaustBuild b = ex::resolveExhaust(doc);
            return ex::layoutScale(b, ex::sizesOf(doc, b, 700.0), { 20.0f, 64.0f, static_cast<float>(w) - 40.0f, static_cast<float>(h) - 138.0f },
                                   demo.units, g);
        }
        ex::ScaleGeo scale() const
        {
            ex::Geo g;
            return scale(g);
        }
    };

    struct System
    {
        const char* name;
        const char* build;
        Sets sets;
    };
    std::vector<System> systems()
    {
        return { { "na4-421", "na4-421", {} }, { "tt-v8-x", "tt-v8-x", {} }, { "sc-v8-180", "sc-v8-180", {} },
                 { "single-stack", "single-stack", {} }, { "v12-log", "v12-log", {} }, { "flat4", "flat4", {} },
                 { "everything", nullptr, kEverything }, { "stubs", nullptr, kStubs }, { "merges", nullptr, kMerges },
                 { "v16", nullptr, v16() } };
    }
    constexpr std::pair<int, int> kStages[] = { { 696, 574 }, { 1128, 874 } };   // the frame's, at 1100 x 700 and 1600 x 1000

    // Every pipe's length and bore against the simulator's own, read out of the running program stopped at 300 K with these
    // three systems (docs/handoffs/iex.md): the slot, metres, metres.
    VIEW_TEST(testScaleSizes, "exhaust.scale.sizes")
    {
        struct Pipe
        {
            int slot;
            double length, bore;
        };
        const std::vector<Pipe> everything{
            { 0, 0.22560, 0.04200 }, { 1, 0.26473, 0.03821 }, { 2, 0.28062, 0.03821 }, { 3, 0.25679, 0.03821 },
            { 16, 0.33840, 0.05040 }, { 17, 0.39710, 0.04585 }, { 18, 0.42093, 0.04585 }, { 19, 0.38519, 0.04585 },
            { 32, 0.50000, 0.05200 }, { 40, 0.06000, 0.15958 }, { 48, 1.90000, 0.05400 }, { 52, 0.30000, 0.05400 },
            { 53, 0.42000, 0.18312 }, { 54, 0.20000, 0.05400 }, { 55, 0.25200, 0.14590 }, { 57, 0.25000, 0.05400 },
            { 58, 1.37200, 0.04800 }, { 59, 0.70000, 0.05000 }, { 60, 0.15000, 0.03535 }, { 61, 0.15000, 0.03535 },
            { 62, 0.25000, 0.05400 },
        };
        const std::vector<Pipe> stubs{
            { 0, 0.70500, 0.04580 }, { 1, 0.75000, 0.04580 }, { 2, 0.79500, 0.04580 }, { 3, 0.72750, 0.04580 },
            { 4, 0.77250, 0.04580 }, { 5, 0.70500, 0.04580 }, { 6, 0.75000, 0.04580 }, { 7, 0.79500, 0.04580 },
            { 32, 0.38000, 0.06099 }, { 33, 0.38000, 0.06099 }, { 48, 2.60000, 0.06616 }, { 49, 0.30000, 0.06616 },
            { 50, 0.47352, 0.06616 }, { 52, 0.50000, 0.06616 }, { 53, 0.84000, 0.06616 }, { 59, 0.40000, 0.06616 },
            { 63, 2.60000, 0.06616 }, { 64, 0.30000, 0.06616 }, { 65, 0.35514, 0.06616 }, { 67, 0.50000, 0.06616 },
            { 68, 0.13500, 0.11648 }, { 69, 0.24000, 0.06616 }, { 70, 0.13500, 0.11648 }, { 71, 0.24000, 0.06616 },
            { 74, 0.40000, 0.06616 },
        };
        const std::vector<Pipe> merges{
            { 0, 0.65800, 0.04116 }, { 1, 0.70000, 0.04116 }, { 2, 0.74200, 0.04116 }, { 3, 0.67900, 0.04116 },
            { 4, 0.72100, 0.04116 }, { 5, 0.65800, 0.04116 }, { 6, 0.70000, 0.04116 }, { 7, 0.74200, 0.04116 },
            { 32, 0.38000, 0.05833 }, { 33, 0.38000, 0.05833 }, { 34, 0.38000, 0.05833 }, { 35, 0.38000, 0.05833 },
            { 36, 0.38000, 0.05833 }, { 37, 0.38000, 0.05833 }, { 48, 2.20000, 0.06327 }, { 50, 0.04017, 0.03163 },
            { 51, 0.12000, 0.20601 }, { 52, 0.40000, 0.06327 }, { 59, 0.40000, 0.06327 }, { 63, 2.20000, 0.06327 },
            { 65, 0.07226, 0.03000 }, { 66, 0.12000, 0.14567 }, { 67, 0.40000, 0.06327 }, { 68, 0.45000, 0.18445 },
            { 69, 0.20000, 0.06327 }, { 70, 0.27000, 0.14837 }, { 74, 0.40000, 0.06327 }, { 78, 0.40000, 0.04474 },
        };
        const struct
        {
            const char* name;
            const Sets& sets;
            const std::vector<Pipe>& sim;
        } cases[] = { { "everything", kEverything, everything }, { "stubs", kStubs, stubs }, { "merges", kMerges, merges } };
        for (const auto& c : cases)
        {
            tee::ui::MemoryDoc doc{ fields() };
            setAll(doc, c.sets);
            const ex::ExhaustBuild b = ex::resolveExhaust(doc);
            tee::ui::Units units;
            ex::Geo g;
            const ex::ExhaustSizes z = ex::sizesOf(doc, b, 300.0);
            const ex::ScaleGeo s = ex::layoutScale(b, z, { 0.0f, 0.0f, 1088.0f, 736.0f }, units, g);
            std::map<int, std::pair<double, double>> drawn;
            for (const ex::ScalePipe& q : s.pipes)
                if (!q.header)
                    drawn[q.slot] = { q.metres, q.metresBore };
            if (b.cross == 1)   // (the H stands across the lanes: lines, not a pipe along them)
                drawn[78] = { z.crossLen.v, z.crossBore.v };
            CHECK_MSG(drawn.size() == c.sim.size(), std::string(c.name) + " draws " + std::to_string(drawn.size()) + " of " + std::to_string(c.sim.size()));
            for (const Pipe& p : c.sim)
            {
                const auto it = drawn.find(p.slot);
                const std::string slot = std::string(c.name) + " slot " + std::to_string(p.slot);
                CHECK_MSG(it != drawn.end(), slot + " is not drawn");
                if (it == drawn.end())
                    continue;
                CHECK_MSG(std::fabs(it->second.first / p.length - 1.0) < 0.001, slot + " is long " + std::to_string(it->second.first));
                CHECK_MSG(std::fabs(it->second.second / p.bore - 1.0) < 0.001, slot + " is wide " + std::to_string(it->second.second));
            }
        }
        return 0;
    }

    // The seventeen listed layouts at 5.76 L with nothing stated: the simulator's own sizes (content/builds/engines/ref-00 to
    // ref-16, read out of the running program; the V-twin's by the layout alone, for ref-03 has two pipes):
    // cylinder 1's primary, its collector's pipe, the main pipe, the tail.
    VIEW_TEST(testScaleLayouts, "exhaust.scale.layouts")
    {
        const double sim[17][8] = {
            { 0.56400, 0.08525, 0.25000, 0.11684, 0.45000, 0.11684, 0.10000, 0.10386 },
            { 0.51700, 0.07093, 0.25000, 0.10375, 0.45000, 0.10375, 0.10000, 0.09222 },
            { 0.51700, 0.07093, 0.25000, 0.10375, 0.45000, 0.10375, 0.10000, 0.09222 },
            { 0.89300, 0.07093, 0.25000, 0.07595, 0.35000, 0.07595, 0.10000, 0.07595 },
            { 0.51700, 0.06197, 0.38000, 0.09899, 1.80000, 0.09899, 0.40000, 0.08799 },
            { 0.56400, 0.05630, 0.38000, 0.08370, 2.20000, 0.08370, 0.40000, 0.08048 },
            { 0.42300, 0.05630, 0.38000, 0.07651, 2.10000, 0.08298, 0.40000, 0.08735 },
            { 0.47000, 0.05630, 0.25000, 0.10994, 0.40000, 0.10994, 0.10000, 0.10994 },
            { 0.61100, 0.05227, 0.38000, 0.08298, 2.30000, 0.08298, 0.40000, 0.08007 },
            { 0.51700, 0.04918, 0.38000, 0.06361, 2.40000, 0.06900, 0.40000, 0.06900 },
            { 0.51700, 0.04918, 0.38000, 0.07419, 2.40000, 0.08047, 0.40000, 0.08047 },
            { 0.56400, 0.04918, 0.38000, 0.06493, 1.60000, 0.07043, 0.40000, 0.06795 },
            { 0.70500, 0.04469, 0.38000, 0.05901, 2.60000, 0.06400, 0.40000, 0.06400 },
            { 0.65800, 0.04469, 0.38000, 0.06518, 2.20000, 0.07070, 0.40000, 0.07070 },
            { 0.61100, 0.04148, 0.38000, 0.05895, 2.30000, 0.06394, 0.40000, 0.06394 },
            { 0.61100, 0.03904, 0.38000, 0.05532, 2.40000, 0.06000, 0.40000, 0.06000 },
            { 0.42300, 0.04140, 0.38000, 0.11691, 2.10000, 0.11691, 0.40000, 0.12471 },
        };
        for (int k = 0; k < 17; ++k)
        {
            tee::ui::MemoryDoc doc{ fields() };
            setAll(doc, { { "engine.layout", k }, { "boost.kind", 0 } });
            const ex::ExhaustSizes z = ex::sizesOf(doc, ex::resolveExhaust(doc), 700.0);
            const ex::SideSize& side = z.side[0];
            const double own[8] = { z.prim[0].built, z.prim[0].bore.v, z.colLen[0].v, z.colBore[0].v, side.chain.front().length.v,
                                    side.chain.front().bore.v, side.chain.back().length.v, side.chain.back().bore.v };
            for (int i = 0; i < 8; ++i)
                CHECK_MSG(std::fabs(own[i] / sim[k][i] - 1.0) < 0.001, std::string(ex::layoutName(k)) + "'s size " + std::to_string(i) + " is " + std::to_string(own[i]));
        }
        // and a motorcycle's can has the shorter tube in it (slots.fm 1361)
        tee::ui::MemoryDoc doc{ fields() };
        setAll(doc, { { "engine.layout", 7 }, { "boost.kind", 0 } });
        const auto tube = [&] {
            const ex::ExhaustSizes s = ex::sizesOf(doc, ex::resolveExhaust(doc), 700.0);   // (named: a loop does not keep it through side's [])
            for (const ex::ChainPipe& q : s.side[0].chain)
                if (q.slot == 6)
                    return q.length.v;
            return 0.0;
        };
        CHECK_NEAR(tube(), 0.12, 1e-6);
        setAll(doc, { { "engine.layout", 5 } });
        CHECK_NEAR(tube(), 0.20, 1e-6);
        // a bore stated under 10 mm is raised to it (slots.fm pipeBore())
        setAll(doc, { { "exhaust.primD[0]", 0.004 }, { "exhaust.mainD[0]", 0.006 } });
        const ex::ExhaustSizes thin = ex::sizesOf(doc, ex::resolveExhaust(doc), 700.0);
        CHECK(thin.prim[0].bore.v == 0.010 && thin.side[0].chain.front().bore.v == 0.010 && !thin.prim[0].bore.derived);
        // The lengths that are never 0: at the field's default nobody's word, at any other the build's
        setAll(doc, { { "engine.layout", 12 }, { "exhaust.crossKind", 2 }, { "exhaust.crossAt", 1 }, { "exhaust.resonator[0]", 1 }, { "exhaust.resonator[1]", 3 } });
        struct Given
        {
            const char* path;
            int slot;   // its pipe's (sim/exhaust/slots.fm)
            int side;
            double def;
        };
        for (const Given& g : { Given{ "exhaust.postLen", 1, 0, 0.4 }, { "exhaust.linkLen", 4, 0, 0.4 }, { "exhaust.resLen[1]", 4, 1, 0.4 } })
        {
            const auto now = [&] {
                const ex::ExhaustSizes s = ex::sizesOf(doc, ex::resolveExhaust(doc), 700.0);
                for (const ex::ChainPipe& q : s.side[static_cast<std::size_t>(g.side)].chain)
                    if (q.slot == g.slot)
                        return q.length;
                return ex::Size{};
            };
            CHECK_MSG(std::fabs(now().v - g.def) < 1e-6 && now().derived, g.path);
            setAll(doc, { { g.path, 0.7 } });
            CHECK_MSG(std::fabs(now().v - 0.7) < 1e-6 && !now().derived, g.path);
        }
        return 0;
    }

    // While the stage is open: a change of units redraws its numbers, and the gas warming in the main pipe lengthens a stub.
    VIEW_TEST(testScaleLive, "exhaust.scale.live")
    {
        const auto glyphs = [](Rig& rig) {
            std::vector<float> out;   // where each glyph of the drawing's texts stands: other digits, other places
            for (const funkgui::Prim& q : TEE_DRAW(*rig.host).prims)
                if (static_cast<int>(q.d2[2]) == static_cast<int>(funkgui::PrimKind::text))
                    out.insert(out.end(), { q.x0, q.d0[0], q.d0[1] });
            return out;
        };
        Rig rig(nullptr, kStubs);
        const auto drawnAs = [&](Rig& other) { return glyphs(rig) == glyphs(other); };
        Rig same(nullptr, kStubs);
        CHECK(drawnAs(same));
        rig.demo.units.choose(tee::ui::Quantity::length, "in");
        rig.host->tick(2);
        CHECK_MSG(!drawnAs(same), "the numbers keep the old unit");
        rig.demo.units.choose(tee::ui::Quantity::length, "mm");
        rig.host->tick(2);
        CHECK(drawnAs(same));
        const auto stubEnd = [](Rig& on) {
            for (float x = 1100.0f; x > 600.0f; x -= 1.0f)
                for (float y = 470.0f; y < 640.0f; y += 6.0f)
                {
                    on.demo.selection.select("");
                    on.host->click(x, y);
                    if (on.demo.selection.path() == "exhaust.resonator[0]")
                        return x;
                }
            return 0.0f;
        };
        rig.demo.engine.set("exhaust.gasTemperature[3]", 500.0);
        rig.host->tick(2);
        const float cool = stubEnd(rig);
        rig.demo.engine.set("exhaust.gasTemperature[3]", 1000.0);
        rig.host->tick(2);
        const float hot = stubEnd(rig);
        CHECK_MSG(cool > 0.0f && hot > cool + 10.0f, "the stub ends at " + std::to_string(cool) + ", and hot at " + std::to_string(hot));
        return 0;
    }

    // Every pipe of each drawing on that drawing's one scale, length and bore; the way of the pulses as long as the pipes in it;
    // everything on the stage and no two texts on each other, at the frame's two stages.
    VIEW_TEST(testScaleTrue, "exhaust.scale.true")
    {
        for (const System& sys : systems())
            for (const auto& size : kStages)
            {
                Rig rig(sys.build, sys.sets, size.first, size.second);
                const std::string at = std::string(sys.name) + " at " + std::to_string(size.first) + ": ";
                ex::Geo g;
                const ex::ScaleGeo s = rig.scale(g);
                const ex::ExhaustBuild b = ex::resolveExhaust(rig.doc);
                CHECK_MSG(s.headerScale > 0.0f && (b.openStacks() || s.headerScale > 1.3f * s.systemScale), at + "the header is no closer");
                for (const ex::ScalePipe& q : s.pipes)
                {
                    const double k = q.header ? s.headerScale : s.systemScale;
                    CHECK_MSG(std::fabs(q.len - q.metres * k) < 0.01 && std::fabs(q.bore - q.metresBore * k) < 0.01, at + q.id + " is off its scale");
                    CHECK_MSG(q.x >= 0.0f && q.x + q.len <= static_cast<float>(size.first) && q.y - q.bore * 0.5f >= 60.0f
                                  && q.y + q.bore * 0.5f <= static_cast<float>(size.second) - 72.0f,
                              at + q.id + " leaves the stage");
                }
                for (int i = 0; i < b.ports; ++i)
                {
                    const auto k = static_cast<std::size_t>(i);
                    CHECK_MSG(std::fabs((g.primEnd[k] - g.headX) / s.headerScale - b.primLen[k]) < 1e-3, at + "primary " + std::to_string(i + 1));
                }
                CHECK_MSG(g.endX + 100.0f <= static_cast<float>(size.first), at + "the ends' words are cut");
                for (const ex::ScaleText& t : s.texts)
                    CHECK_MSG(t.x >= 0.0f && (t.align >= 0 || t.x + 6.0f * static_cast<float>(t.text().size()) <= static_cast<float>(size.first)),
                              at + "cut off: " + t.text());
                float mouth = static_cast<float>(size.first);
                for (const ex::ScalePipe& q : s.pipes)
                    if (q.header && q.section != 0)
                        mouth = std::min(mouth, q.x);
                for (const ex::ScaleText& t : s.texts)
                    if (t.align == -1 && t.patch >= 0)   // (a number longer than its pipe)
                        CHECK_MSG(t.x + 6.0f * static_cast<float>(t.text().size()) < mouth, at + "runs into the collector: " + t.text());
                float way = 0.0f;
                for (const ex::Piece& p : g.path)
                    way += p.metres;
                CHECK_MSG(std::fabs(way - g.pathMetres) < 1e-3f && way > 0.0f, at + "the pulses' way");
                const std::string hits = tee::test::u3::textCollisions(TEE_DRAW(*rig.host));
                CHECK_MSG(hits.empty(), at + "\n" + hits);
                picture(std::string("exhaust.scale.") + sys.name + "." + std::to_string(size.first), *rig.host);
            }
        return 0;
    }

    // A stated size stands as stated and is lit; built otherwise it says so; one nobody stated is dim, as built.
    VIEW_TEST(testScaleNumbers, "exhaust.scale.numbers")
    {
        using Ink = ex::ScaleText::Ink;
        const auto texts = [](const ex::ScaleGeo& s) {
            std::string out;
            for (const ex::ScaleText& t : s.texts)
                out += t.text() + "\n";
            return out;
        };
        const auto inkOf = [](const ex::ScaleGeo& s, const std::string& whole) {
            for (const ex::ScaleText& t : s.texts)
                if (t.text() == whole)
                    return std::pair<Ink, Ink>{ t.pieces.front().ink, t.pieces.at(2).ink };
            return std::pair<Ink, Ink>{ Ink::word, Ink::word };
        };
        const Sets four{ { "engine.layout", 5 }, { "engine.displacement", 0.0018 }, { "boost.kind", 0 } };
        Rig rig(nullptr, four);
        CHECK_MSG(inkOf(rig.scale(), "564 x 38") == std::pair(Ink::derived, Ink::derived), texts(rig.scale()));   // 0.6 m less its 6 %
        CHECK(texts(rig.scale()).find("built") == std::string::npos);
        setAll(rig.doc, { { "exhaust.primLen[0]", 0.6 }, { "exhaust.primLen[1]", 0.6 }, { "exhaust.primD[2]", 0.041 } });
        CHECK_MSG(inkOf(rig.scale(), "600 x 38  built 564") == std::pair(Ink::stated, Ink::derived), texts(rig.scale()));
        CHECK(inkOf(rig.scale(), "600 x 38") == std::pair(Ink::stated, Ink::derived));                            // the second is built as stated
        CHECK(inkOf(rig.scale(), "636 x 41") == std::pair(Ink::derived, Ink::stated));
        setAll(rig.doc, { { "exhaust.primSpread", 0.0 } });
        CHECK(texts(rig.scale()).find("built") == std::string::npos);
        rig.demo.units.choose(tee::ui::Quantity::length, "in");
        CHECK_MSG(texts(rig.scale()).find("600") == std::string::npos, texts(rig.scale()));

        // an H nobody opened (the Crossover dial at 0): its 2 mm said and drawn as thin as it is
        Rig dual(nullptr, { { "engine.layout", 12 }, { "boost.kind", 0 } });
        CHECK_MSG(texts(dual.scale()).find("H-PIPE 250 x 2.0") != std::string::npos, texts(dual.scale()));
        // (its 250 is the field's default, nobody's word: faint until it is another)
        const auto hInk = [&] {
            for (const ex::ScaleText& t : dual.scale().texts)
                if (t.pieces.front().s == "H-PIPE ")
                    return t.pieces.at(1).ink;
            return Ink::word;
        };
        CHECK(hInk() == Ink::derived);
        setAll(dual.doc, { { "exhaust.crossLen", 0.3 } });
        CHECK(hInk() == Ink::stated);
        setAll(dual.doc, { { "exhaust.crossLen", 0.25 } });
        // what it cannot know, in words
        CHECK(texts(dual.scale()).find("Not drawn: bends, the car.") != std::string::npos);
        setAll(dual.doc, { { "exhaust.mufKind[0]", 1 }, { "exhaust.mufKind[1]", 3 } });
        CHECK_MSG(texts(dual.scale()).find("A packed shell's size is not known. A three-pass is shown unfolded.") != std::string::npos, texts(dual.scale()));
        // each drawing's scale is in the unit its numbers are in
        CHECK_MSG(texts(dual.scale()).find("1 px = ") != std::string::npos && texts(dual.scale()).find(" in") == std::string::npos, texts(dual.scale()));
        dual.demo.units.choose(tee::ui::Quantity::length, "in");
        const std::string inches = texts(dual.scale());
        CHECK_MSG(inches.find("HEADER, CLOSER   1 px = 0.") != std::string::npos && inches.find(" in. Strong") != std::string::npos
                      && inches.find("WHOLE SYSTEM   1 px = 0.") != std::string::npos && inches.find(" mm") == std::string::npos, inches);
        char px[48];   // (to a thousandth of an inch: a pixel of the header is some five hundredths)
        std::snprintf(px, sizeof px, "HEADER, CLOSER   1 px = %.3f in", 1.0 / static_cast<double>(dual.scale().headerScale) / 0.0254);
        CHECK_MSG(inches.find(px) != std::string::npos, std::string(px) + " is not in " + inches);
        dual.demo.units.choose(tee::ui::Quantity::length, "mm");
        // a turbo of the older boost model stands as a narrowing the drawing does not have: said, and only then
        const char* const narrow = "The collectors' pipes run narrower than drawn";
        CHECK(texts(dual.scale()).find(narrow) == std::string::npos);
        for (const double turbos : { 1.0, 2.0 })   // (one turbo, and one a bank)
        {
            setAll(dual.doc, { { "boost.kind", turbos } });
            CHECK_MSG(texts(dual.scale()).find(narrow) != std::string::npos, std::to_string(turbos) + ": " + texts(dual.scale()));
        }
        setAll(dual.doc, { { "boost.model", 1 } });
        CHECK(texts(dual.scale()).find(narrow) == std::string::npos);
        setAll(dual.doc, { { "boost.kind", 0 }, { "boost.model", 0 } });
        // behind a machine's turbines the crossover stands after the main pipes, whatever the field says (slots.fm 544)
        const auto post = [](const ex::ScaleGeo& s) {
            for (const ex::ScalePipe& q : s.pipes)
                if (q.slot == 49)
                    return true;
            return false;
        };
        CHECK(!post(dual.scale()));
        setAll(dual.doc, { { "boost.kind", 2 } });
        CHECK(!post(dual.scale()));
        setAll(dual.doc, { { "boost.model", 1 }, { "boost.gate", 1 } });
        CHECK(post(dual.scale()) && texts(dual.scale()).find("the wastegate's pipe") != std::string::npos);
        return 0;
    }

    // Strong for a stated size and faint for a derived one, as it reaches the screen (a golden does not see colour): the glyphs'
    // own ink, piece by piece, of every text the drawing has, in both themes; and the three inks are three.
    VIEW_TEST(testScaleInk, "exhaust.scale.ink")
    {
        using Ink = ex::ScaleText::Ink;
        for (const int theme : { 0, 1 })
        {
            Rig rig(nullptr, { { "engine.layout", 5 }, { "engine.displacement", 0.0018 }, { "boost.kind", 0 }, { "exhaust.primLen[0]", 0.6 },
                               { "exhaust.primD[2]", 0.041 }, { "exhaust.mainD[0]", 0.06 } }, 1128, 874, 1.0f, theme);
            const tee::ui::look::Palette p = tee::ui::look::Palette::of(funkgui::Theme::byIndex(theme));
            const auto packed = [&](Ink ink) {
                const funkgui::Col c = ink == Ink::stated ? p.value : ink == Ink::derived ? p.label : p.text;
                return static_cast<std::uint32_t>(c.r) | static_cast<std::uint32_t>(c.g) << 8 | static_cast<std::uint32_t>(c.b) << 16 | 0xFF000000u;
            };
            CHECK(packed(Ink::stated) != packed(Ink::derived) && packed(Ink::derived) != packed(Ink::word) && packed(Ink::stated) != packed(Ink::word));
            const std::vector<funkgui::Prim> prims = TEE_DRAW(*rig.host).prims;
            int stated = 0, derived = 0;
            for (const ex::ScaleText& t : rig.scale().texts)
            {
                // the inks its glyphs should have, in their order (a space has no glyph)
                std::vector<std::uint32_t> want;
                for (const ex::ScaleText::Piece& q : t.pieces)
                    for (const char ch : q.s)
                        if (ch != ' ')
                        {
                            want.push_back(packed(q.ink));
                            stated += q.ink == Ink::stated ? 1 : 0;
                            derived += q.ink == Ink::derived ? 1 : 0;
                        }
                // the run of glyphs drawn on its line, one after the other, that has as many and those inks
                bool found = false;
                for (std::size_t i = 0; i + want.size() <= prims.size() && !found; ++i)
                {
                    bool all = true;
                    for (std::size_t j = 0; j < want.size() && all; ++j)
                    {
                        const funkgui::Prim& q = prims[i + j];
                        const float x = t.align < 0 ? t.x : t.align > 0 ? t.x - 7.0f * static_cast<float>(t.text().size()) : t.x - 3.5f * static_cast<float>(t.text().size());
                        all = static_cast<int>(q.d2[2]) == static_cast<int>(funkgui::PrimKind::text) && q.c0 == want[j] && q.y0 > t.y - 4.0f
                           && q.y1 < t.y + 18.0f && q.x0 > x - 8.0f && q.x0 < x + 7.0f * static_cast<float>(t.text().size()) + 8.0f;
                    }
                    found = all;
                }
                CHECK_MSG(found, "theme " + std::to_string(theme) + ": not in its ink: " + t.text());
            }
            CHECK(stated > 10 && derived > 20);
            bool told = false;   // and what the two mean stands on the drawing
            for (const ex::ScaleText& t : rig.scale().texts)
                told = told || t.text().find("Strong sizes are stated, faint ones derived") != std::string::npos;
            CHECK(told);
        }
        return 0;
    }

    // The same parts to press as today's stage, each selecting the same path; the header's and the system's both.
    VIEW_TEST(testScaleSelect, "exhaust.scale.select")
    {
        for (const System& sys : systems())
        {
            Rig rig(sys.build, sys.sets);
            Rig today(sys.build, sys.sets, 1128, 874, 1.0f, 0, tee::ui::makeExhaustWorkspace);
            ex::Geo g;
            (void)rig.scale(g);
            const ex::Geo was = ex::layoutExhaust(ex::resolveExhaust(today.doc), { 20.0f, 84.0f, 1088.0f, 716.0f });
            for (const ex::Hit& h : was.hits)
            {
                if (h.id == "engine")   // the heads are not drawn: a layout is chosen in ENGINE
                    continue;
                bool found = false;
                for (const ex::Hit& n : g.hits)
                    found = found || (n.id == h.id && n.name == h.name);
                CHECK_MSG(found, std::string(sys.name) + " has no " + h.id + " " + h.name);
            }
            for (const ex::Hit& h : g.hits)
            {
                rig.host->click(h.r.right() - 3.0f, h.r.centreY());
                CHECK_MSG(rig.demo.selection.path() == h.id, std::string(sys.name) + ": " + h.id + " selected " + rig.demo.selection.path());
            }
            CHECK(!rig.ws->moving());
            const std::uint64_t key = rig.ws->drawKey();
            rig.host->tick(30);
            CHECK(rig.ws->drawKey() == key);
        }
        return 0;
    }

    // The pilot's pictures: a 4-2-1, turbos with an X and valves, H and 180-degree headers, a V16 at its tightest, an open stack,
    // and the three that have every part between them; one at density 2, one on paper.
    VIEW_TEST(testScaleGoldens, "exhaust.scale.goldens")
    {
        for (const System& sys : systems())
        {
            const std::string name = sys.name;
            if (name == "v12-log" || name == "flat4")   // (their parts are in the others)
                continue;
            const bool small = name == "v16" || name == "tt-v8-x";
            Rig rig(sys.build, sys.sets, small ? 696 : 1128, small ? 574 : 874);
            golden("exhaust.scale." + name, *rig.host);
        }
        Rig sharp("na4-421", {}, 696, 574, 2.0f);
        golden("exhaust.scale.dpi2", *sharp.host);
        Rig paper("sc-v8-180", {}, 1128, 874, 1.0f, 1);
        golden("exhaust.scale.paper", *paper.host);
        return 0;
    }

    // Behind the switch: `exhaust` has a pilot, off unless asked for; a two-stroke's stage is today's in both.
    VIEW_TEST(testScalePilot, "exhaust.scale.pilot")
    {
        CHECK(tee::ui::pilotFactory("exhaust") == &tee::ui::makeExhaustPilotWorkspace);
        std::string why;
        for (const tee::ui::WorkspaceSlot& s : tee::ui::slotsWithPilots({}, why))
            CHECK(s.id != "exhaust" || s.make != &tee::ui::makeExhaustPilotWorkspace);
        bool on = false;
        for (const tee::ui::WorkspaceSlot& s : tee::ui::slotsWithPilots({ "exhaust" }, why))
            on = on || (s.id == "exhaust" && s.make == &tee::ui::makeExhaustPilotWorkspace);
        CHECK_MSG(on && why.empty(), why);
        const auto same = [](const char* build) {
            Rig a(build, {}, 696, 574);
            Rig b(build, {}, 696, 574, 1.0f, 0, tee::ui::makeExhaustWorkspace);
            const std::vector<funkgui::Prim> now = TEE_DRAW(*a.host).prims, was = TEE_DRAW(*b.host).prims;
            return now.size() == was.size() && std::memcmp(now.data(), was.data(), now.size() * sizeof(funkgui::Prim)) == 0;
        };
        CHECK(same("ts-125") && same("ts-twin"));
        CHECK(!same("na4-421"));
        return 0;
    }
}
