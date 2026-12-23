// tests/ui/views/ExhaustTests.cpp: the EXHAUST workspace (ui/views/exhaust/): the system as built over several builds,
// what a press selects, what an absent value draws, the stage at rest, the slow switch; goldens and pictures at density
// 1 and 2, at 1100x700 and 1600x1000, in both themes. Every picture is the software rasteriser's.
#include "ViewKit.h"

#include "app/AppFrame.h"
#include "app/Look.h"
#include "kit/bind/Binding.h"
#include "kit/inspect/FieldInspector.h"
#include "views/exhaust/ExhaustDemo.h"
#include "views/exhaust/ExhaustModel.h"
#include "views/exhaust/ExhaustStage.h"
#include "views/exhaust/ExhaustWorkspace.h"
#include "views/fx/Fx.h"

#include <funkgui/core/Theme.h>
#include <funkgui/text/FontService.h>

#include "views/air/AirDemo.h"
#include "views/air/AirWorkspace.h"

#include <algorithm>
#include <cstdio>
#include <cstring>


namespace tee::test::u3
{
    // The stage the frame gives a workspace in a window of w x h (U1's AppFrame over the demo): the AIR and EXHAUST
    // stages are tested and pictured at the frame's smallest (1100 x 700) and at a 1600 x 1000 window's.
    // Text that collides: each text() call's glyphs, taken as runs (glyph quads following each other on one line), and
    // any two runs whose boxes overlap by more than a pixel. Returns a line for each collision ("" : none).
    std::string textCollisions(const funkgui::PrimList& frame)
    {
        struct Run
        {
            float x0, y0, x1, y1, lastX;
        };
        std::vector<Run> runs;
        bool open = false;
        for (const funkgui::Prim& q : frame.prims)
        {
            if (static_cast<int>(q.d2[2]) != static_cast<int>(funkgui::PrimKind::text))
            {
                open = false;
                continue;
            }
            if (open)
            {
                Run& r = runs.back();
                const bool sameLine = std::fabs(q.y0 - r.y0) < 3.0f && std::fabs(q.y1 - r.y1) < 3.0f;
                if (sameLine && q.x0 > r.lastX && q.x0 <= r.x1 + 14.0f)
                {
                    r.x1 = std::max(r.x1, q.x1);
                    r.lastX = q.x0;
                    r.y0 = std::min(r.y0, q.y0);
                    r.y1 = std::max(r.y1, q.y1);
                    continue;
                }
            }
            runs.push_back({ q.x0, q.y0, q.x1, q.y1, q.x0 });
            open = true;
        }
        std::string out;
        const float in = 1.0f;   // the glyphs' quads carry an apron: overlaps smaller than this are no collision
        for (std::size_t i = 0; i < runs.size(); ++i)
            for (std::size_t j = i + 1; j < runs.size(); ++j)
            {
                const Run& a = runs[i];
                const Run& b = runs[j];
                if (a.x0 + in < b.x1 - in && b.x0 + in < a.x1 - in && a.y0 + in < b.y1 - in && b.y0 + in < a.y1 - in)
                {
                    char t[160];
                    std::snprintf(t, sizeof t, "text at (%.0f,%.0f)-(%.0f,%.0f) meets text at (%.0f,%.0f)-(%.0f,%.0f)\n", a.x0,
                                  a.y0, a.x1, a.y1, b.x0, b.y0, b.x1, b.y1);
                    out += t;
                }
            }
        return out;
    }

    // Lines through text: a text run (as above) that a drawn segment (a trace, a mark) crosses by more than a pixel.
    // Short segments only (a trace's pieces, each at most 24 px): a long rule's box would cover what it only passes.
    std::string linesThroughText(const funkgui::PrimList& frame)
    {
        struct Box
        {
            float x0, y0, x1, y1;
        };
        std::vector<Box> texts, lines;
        bool open = false;
        for (const funkgui::Prim& q : frame.prims)
        {
            const int kind = static_cast<int>(q.d2[2]);
            if (kind == static_cast<int>(funkgui::PrimKind::segment))
            {
                if (q.x1 - q.x0 <= 24.0f && q.y1 - q.y0 <= 24.0f)
                    lines.push_back({ q.x0, q.y0, q.x1, q.y1 });
            }
            if (kind != static_cast<int>(funkgui::PrimKind::text))
            {
                open = false;
                continue;
            }
            if (open && std::fabs(q.y0 - texts.back().y0) < 3.0f && q.x0 <= texts.back().x1 + 14.0f && q.x0 > texts.back().x0)
            {
                texts.back().x1 = std::max(texts.back().x1, q.x1);
                texts.back().y1 = std::max(texts.back().y1, q.y1);
                continue;
            }
            texts.push_back({ q.x0, q.y0, q.x1, q.y1 });
            open = true;
        }
        std::string out;
        const float in = 2.0f;   // both quads carry an apron
        for (const Box& t : texts)
            for (const Box& l : lines)
                if (t.x0 + in < l.x1 - in && l.x0 + in < t.x1 - in && t.y0 + in < l.y1 - in && l.y0 + in < t.y1 - in)
                {
                    char m[160];
                    std::snprintf(m, sizeof m, "a line at (%.0f,%.0f)-(%.0f,%.0f) crosses text at (%.0f,%.0f)-(%.0f,%.0f)\n", l.x0,
                                  l.y0, l.x1, l.y1, t.x0, t.y0, t.x1, t.y1);
                    out += m;
                    break;
                }
        return out;
    }

    funkgui::Rect frameStage(int w, int h)
    {
        tee::ui::DemoRig demo(4.6);
        tee::ui::FrameServices s;
        s.app = demo.app;
        tee::ui::AppFrame frame(demo.doc, demo.units, demo.engine, std::move(s), &demo.engine, &demo.engine,
                                tee::ui::defaultSlots(), w, h);
        funkgui::HeadlessHost host(frame, 0, 1.0f);
        host.resize(w, h);
        host.tick(2);
        return frame.stageRect();
    }
}

namespace
{
    using namespace tee::test::views;
    namespace ex = tee::ui::exhaust;

    // The Scope as card T's two-stroke gives it (sim/engine.fm), over the demo's for a two-stroke build: a turn of 360
    // degrees, the port's pressure each degree (absolute; ExhaustDemo's, from card T's measures), and pipePressure's
    // seven (six along cylinder 1's chamber, absolute, then its crankcase). Any other build: the demo's own.
    struct TwoStrokeScope final : tee::ui::ScopeSource
    {
        tee::ui::ScopeSource& base;
        tee::ui::FieldDoc& doc;
        TwoStrokeScope(tee::ui::ScopeSource& b, tee::ui::FieldDoc& d) : base(b), doc(d) {}
        bool twoStroke() const { return ex::resolveExhaust(doc).ts.on; }
        int find(std::string_view name) const override
        {
            if (twoStroke())
                for (int i = 0; i < 4; ++i)
                    if (name == kOwn[i])
                        return 1000 + i;
            return base.find(name);
        }
        int read(int handle, float* out, int max) override
        {
            if (handle < 1000)
                return base.read(handle, out, max);
            if (max < 1)
                return 0;
            switch (handle - 1000)
            {
                case 0: out[0] = 360.0f; return 1;
                case 1: return ex::exhaustTwoStrokePort(ex::resolveExhaust(doc), out, max);
                case 2:
                {
                    // the pulse along the chamber (its phase from the demo's copy count), then the crankcase
                    float g[1] = { 0.0f };
                    const int hg = base.find("cycles");
                    const double ph = hg >= 0 && base.read(hg, g, 1) == 1 ? 0.37 * g[0] : 0.0;
                    const int m = std::min(max, 7);
                    for (int k = 0; k < m; ++k)
                        out[k] = k == 6 ? 128e3f
                                        : static_cast<float>(101325.0 + 42e3 * std::sin(6.2831853 * (ph - k / 6.0)) * (1.0 - 0.1 * k));
                    return m;
                }
                default: out[0] = 7.0f; return 1;
            }
        }
        std::uint64_t generation() const override { return base.generation(); }
        static constexpr const char* kOwn[4] = { "degrees", "portExhaust", "pipePressure", "pipePoints" };
    };

    // The demo with the exhaust builder's fields (ExhaustDemo.h) and one of its builds; the workspace alone in a
    // headless host, its stage the whole window.
    // The demo's fields and the silencer's packing, which it lacks.
    std::vector<tee::ui::FieldInfo> rigFields()
    {
        std::vector<tee::ui::FieldInfo> out = ex::exhaustDemoFields();
        tee::ui::FieldInfo pack;
        pack.path = "engine.tsSilencerPack";
        pack.label = "Silencer's packing";
        pack.max = 30.0;
        pack.def = 6.0;
        out.push_back(pack);
        return out;
    }

    struct ExRig
    {
        tee::ui::DemoRig demo;
        tee::ui::MemoryDoc doc{ rigFields() };
        TwoStrokeScope scope{ demo.engine, doc };
        tee::ui::WorkspaceContext ctx{ doc, demo.engine, scope, demo.engine, demo.units, demo.selection, demo.app };
        std::unique_ptr<tee::ui::Workspace> ws;
        std::unique_ptr<funkgui::HeadlessHost> host;
        int w, h;

        ExRig(const char* build, int width = 1100, int height = 700, float dpi = 2.0f, double t = 4.6, int theme = 0,
              bool mid = true)
            : demo(t, false), w(width), h(height)
        {
            if (build != nullptr)
                ex::setExhaustDemoBuild(doc, build);
            ex::exhaustDemoLive(demo.engine);
            // every pipe's pressure at its ends, for this rig's own build (the hook's follow U1's demo document)
            for (int which = 0; which < (mid ? 4 : 3); ++which)
                demo.engine.addScope(which == 0 ? "ductUsed" : which == 1 ? "ductNear" : which == 2 ? "ductFar" : "ductMid",
                                     [this, which](const tee::ui::DemoEngine& e, float* out, int max) {
                                         float u[84], n[84], f[84], md[84];
                                         ex::exhaustDucts(ex::resolveExhaust(doc), e.phase(), e.rpm(), e.throttle(), u, n, f, md);
                                         const float* src = which == 0 ? u : which == 1 ? n : which == 2 ? f : md;
                                         const int m = std::min(max, 84);
                                         for (int i = 0; i < m; ++i)
                                             out[i] = src[i];
                                         return m;
                                     });
            ws = tee::ui::makeExhaustWorkspace(ctx);
            host = std::make_unique<funkgui::HeadlessHost>(*ws, theme, dpi);
            host->resize(w, h);
            ws->place({ 0.0f, 0.0f, static_cast<float>(w), static_cast<float>(h) });
            host->tick(90);
        }
        // The geometry the workspace lays out (the same arithmetic, from the same build and stage).
        ex::Geo geo() const
        {
            const float W = static_cast<float>(w), H = static_cast<float>(h);
            return ex::layoutExhaust(ex::resolveExhaust(doc), { 20.0f, 84.0f, W - 40.0f, H - 84.0f - 74.0f });
        }
        const ex::Hit* hit(const std::string& id) const
        {
            static ex::Geo g;
            g = geo();
            for (const ex::Hit& x : g.hits)
                if (x.id == id)
                {
                    static ex::Hit keep;
                    keep = x;
                    return &keep;
                }
            return nullptr;
        }
    };

    // The model resolves each build as the simulator's builder would (sim/exhaust/slots.fm resolve()).
    VIEW_TEST(testExhaustModel, "exhaust.model")
    {
        tee::ui::MemoryDoc doc{ ex::exhaustDemoFields() };
        CHECK(ex::setExhaustDemoBuild(doc, "na4-421"));
        ex::ExhaustBuild b = ex::resolveExhaust(doc);
        CHECK(b.layout == 5 && b.ports == 4 && b.sides == 1 && b.anyMerge() && b.turbos == ex::Turbos::none);
        CHECK(b.portTo[0] == 0 && b.portTo[1] == 1 && b.portTo[2] == 1 && b.portTo[3] == 0);
        CHECK(b.colOn[2] && b.colFed[2] && b.colTo[0] == 4 && b.colTo[2] == 0 && b.res[0] == 1 && b.muf[0] == 2);

        CHECK(ex::setExhaustDemoBuild(doc, "tt-v8-x"));
        b = ex::resolveExhaust(doc);
        CHECK(b.layout == 12 && b.ports == 8 && b.sides == 2 && b.cross == 2 && b.turbos == ex::Turbos::perBank);
        CHECK(b.portTo[0] == 0 && b.portTo[1] == 1 && b.colTo[0] == 0 && b.colTo[1] == 1);   // a collector a bank
        CHECK(b.tips[0] == 2 && b.byp[1] == 3 && b.conv[0] == 2 && b.tag[0] == ex::Tag::rearLeft);

        CHECK(ex::setExhaustDemoBuild(doc, "sc-v8-180"));
        b = ex::resolveExhaust(doc);
        CHECK(b.supercharger && b.turbos == ex::Turbos::none && b.cross == 1 && b.crossAt == 1 && b.muf[1] == 3);
        CHECK(b.portTo[1] == 1 && b.portTo[2] == 1 && b.bank[2] == 0);   // cylinder 3 (left bank) to the right collector
        CHECK(b.primLen[2] > b.primLen[0]);                               // the crossing primaries are longer

        CHECK(ex::setExhaustDemoBuild(doc, "single-stack"));
        b = ex::resolveExhaust(doc);
        CHECK(b.ports == 1 && b.openStacks() && !b.sideOn[0] && !b.sideOn[1]);

        CHECK(ex::setExhaustDemoBuild(doc, "flat4"));
        b = ex::resolveExhaust(doc);
        CHECK(b.ports == 4 && b.bank[1] == 1 && b.primLen[1] > b.primLen[0] * 1.5f);   // the boxer's unequal lengths

        // the demo's own Spec (no builder fields): the layout by its label, the crossover by its switch
        tee::ui::MemoryDoc plain{ tee::ui::demoFields(false) };
        b = ex::resolveExhaust(plain);
        CHECK(b.layout == 12 && b.sides == 2 && b.cross == 2 && b.turbos == ex::Turbos::one);
        CHECK(ex::layoutFromLabel("I4") == 5 && ex::layoutFromLabel("V8 flat-plane") == 13 && ex::layoutFromLabel("x") == -1);
        return 0;
    }

    // The stage over U1's demo alone (its made-up Spec, no builder fields): the default system, density 2 and 1.
    VIEW_TEST(testExhaustStage, "exhaust.stage")
    {
        StageRig rig(tee::ui::makeExhaustWorkspace, 1100, 700, 2.0f);
        ex::exhaustDemoLive(rig.demo.engine);
        rig.settle();
        golden("exhaust.stage", *rig.host);
        StageRig one(tee::ui::makeExhaustWorkspace, 1100, 700, 1.0f);
        ex::exhaustDemoLive(one.demo.engine);
        one.settle();
        golden("exhaust.stage.dpi1", *one.host);
        return 0;
    }

    // The four builds the card names, and two more, each its own picture and golden (density 2; the first also at 1).
    VIEW_TEST(testExhaustBuilds, "exhaust.builds")
    {
        const char* const builds[] = { "na4-421", "tt-v8-x", "sc-v8-180", "single-stack", "v12-log", "flat4", "ts-125", "ts-twin" };
        for (const char* b : builds)
        {
            ExRig rig(b);
            golden(std::string("exhaust.build.") + b, *rig.host);
        }
        ExRig one("na4-421", 1100, 700, 1.0f);
        golden("exhaust.build.na4-421.dpi1", *one.host);
        return 0;
    }

    // A press on each element selects its prefix; the selected one is ringed and named; a press on nothing keeps it.
    VIEW_TEST(testExhaustSelect, "exhaust.select")
    {
        ExRig rig("tt-v8-x");
        const char* const ids[] = { "exhaust.primary[0]", "exhaust.collector[1]", "boost", "exhaust.converter[0]",
                                    "exhaust.main[1]",    "exhaust.crossover",    "exhaust.muffler[0]",
                                    "exhaust.bypass[1]",  "exhaust.tail[0]",      "exhaust.primary[7]" };
        for (const char* id : ids)
        {
            const ex::Hit* h = rig.hit(id);
            CHECK_MSG(h != nullptr, id);
            if (h == nullptr)
                continue;
            rig.host->click(h->r.centreX(), h->r.centreY());
            CHECK_MSG(rig.demo.selection.path() == id, std::string(id) + " selected " + rig.demo.selection.path());
        }
        rig.host->click(rig.w * 0.5f, 60.0f);   // the header: nothing
        CHECK(rig.demo.selection.path() == "exhaust.primary[7]");
        const ex::Hit* m = rig.hit("exhaust.muffler[1]");
        rig.host->click(m->r.centreX(), m->r.centreY());
        CHECK(rig.demo.selection.is("exhaust.muffler") && rig.demo.selection.is("exhaust.muffler[1]"));
        rig.host->move(rig.hit("exhaust.converter[1]")->r.centreX(), rig.hit("exhaust.converter[1]")->r.centreY());
        CHECK(rig.demo.selection.hovered() == "exhaust.converter[1]");
        rig.host->tick(20);
        golden("exhaust.select", *rig.host);

        // the 4-2-1's merge and the single's stack
        ExRig four("na4-421");
        const ex::Hit* merge = four.hit("exhaust.collector[2]");
        CHECK(merge != nullptr && merge->name == "MERGE 3");
        ExRig single("single-stack");
        const ex::Hit* stack = single.hit("exhaust.primary[0]");
        CHECK(stack != nullptr);
        single.host->click(stack->r.right() - 4.0f, stack->r.centreY());
        CHECK(single.demo.selection.path() == "exhaust.primary[0]");
        CHECK(single.hit("exhaust.tail[0]") == nullptr);   // no chain on an open stack
        return 0;
    }

    // Nothing live: the walls neutral, every number a dash, no trace; nothing crashes and nothing is invented.
    VIEW_TEST(testExhaustAbsent, "exhaust.absent")
    {
        ExRig rig("tt-v8-x");
        for (const char* n : { "exhaust.portTemperature", "exhaust.collectorTemperature", "exhaust.tailTemperature",
                               "exhaust.wallPrimaries", "exhaust.wallCollectors", "exhaust.wallMerges", "exhaust.wallMain",
                               "exhaust.wallLink", "exhaust.wallMufflers", "exhaust.wallTails", "exhaust.tailLevel[0]",
                               "exhaust.tailLevel[1]", "exhaust.valve[0]", "exhaust.valve[1]" })
            rig.demo.engine.forget(n);
        rig.host->tick(5);
        golden("exhaust.absent", *rig.host);
        return 0;
    }

    // At rest the stage asks for nothing: not moving, its key the same frame after frame. A new Scope copy moves it.
    VIEW_TEST(testExhaustRest, "exhaust.rest")
    {
        ExRig rig("sc-v8-180");
        CHECK(!rig.ws->moving());
        const std::uint64_t k = rig.ws->drawKey();
        rig.host->tick(30);
        CHECK(rig.ws->drawKey() == k && !rig.ws->moving());
        rig.demo.engine.set("engine.state", 2);   // running: the demo's script moves, a new Scope copy
        rig.demo.engine.tick(1.0f / 60.0f);
        rig.host->tick(1);
        CHECK(rig.ws->drawKey() != k);
        return 0;
    }

    // What the network costs: card G's counts priced by docs/models/exhaust.md's table, for G's two topologies (the
    // typical build, the V8's reference), as a line at the stage's foot; a dash when the counts are absent.
    VIEW_TEST(testExhaustCost, "exhaust.cost")
    {
        ex::NetworkCost typical{};
        typical.pipes = 32, typical.nodes = 9, typical.pairs = 8, typical.openEnds = 2;
        CHECK(std::fabs(typical.ns() - 2201.0) < 0.5);
        CHECK(typical.line() == "32 pipes, 9 junctions, 8 joints, 2 open ends: about 1.1 of the reference engine");
        ex::NetworkCost reference{};
        reference.pipes = 21, reference.nodes = 4, reference.pairs = 8, reference.openEnds = 2;
        CHECK(std::fabs(reference.ns() - 1539.0) < 0.5);
        CHECK(reference.line() == "21 pipes, 4 junctions, 8 joints, 2 open ends: about 0.8 of the reference engine");
        ex::NetworkCost one{};
        one.pipes = 1, one.nodes = 1, one.pairs = 1, one.openEnds = 1;
        CHECK(one.line().rfind("1 pipe, 1 junction, 1 joint, 1 open end:", 0) == 0);
        // on the stage: the counts move its key; with them absent it still draws (a dash)
        ExRig rig("tt-v8-x", 1100, 700, 1.0f);
        const std::uint64_t k = rig.ws->drawKey();
        rig.demo.engine.set("exhaust.pipes", 21.0);
        rig.demo.engine.set("exhaust.nodes", 4.0);
        rig.host->tick(1);
        CHECK(rig.ws->drawKey() != k);
        CHECK(tee::test::u3::textCollisions(TEE_DRAW(*rig.host)).empty());
        // with the host's load: the exhaust's share of it, a share of a core (typical: 2201 / (1962 - 765 + 2201) of 0.4)
        CHECK(typical.line(0.4) == "32 pipes, 9 junctions, 8 joints, 2 open ends: about 26 % of a core, of the 40 % the simulator takes");
        CHECK(typical.line(0.0) == typical.line());
        tee::ui::FrameServices services;
        services.simLoad = [] { return 0.4f; };
        rig.ctx.services = &services;
        const std::uint64_t k2 = rig.ws->drawKey();
        services.simLoad = [] { return 0.5f; };
        CHECK(rig.ws->drawKey() != k2);
        {
            // the longer line fits the frame's narrowest stage, clear of every other text
            const funkgui::Rect st = tee::test::u3::frameStage(1100, 700);
            ExRig narrow("tt-v8-x", static_cast<int>(st.w), static_cast<int>(st.h), 1.0f);
            narrow.ctx.services = &services;
            narrow.host->tick(1);
            const std::string hits = tee::test::u3::textCollisions(TEE_DRAW(*narrow.host));
            CHECK_MSG(hits.empty(), hits);
            picture("exhaust.cost.load", *narrow.host);
            narrow.ctx.services = nullptr;
        }
        services.simLoad = [] { return 0.0f; };   // compiling: absent, back to the reference
        CHECK(!TEE_DRAW(*rig.host).prims.empty());
        rig.ctx.services = nullptr;
        rig.demo.engine.set("exhaust.pipes", std::nan(""));
        rig.host->tick(1);
        CHECK(!TEE_DRAW(*rig.host).prims.empty());
        return 0;
    }

    // card G's ductMid: each pipe's trace bends through its middle's pressure; without it the trace runs straight
    // between the ends, and the stage draws either way.
    VIEW_TEST(testExhaustDuctMid, "exhaust.ductmid")
    {
        ExRig with("tt-v8-x", 1100, 700, 1.0f);
        ExRig without("tt-v8-x", 1100, 700, 1.0f, 4.6, 0, false);
        CHECK(with.ws->drawKey() != without.ws->drawKey());
        const funkgui::PrimList a = TEE_DRAW(*with.host);
        const funkgui::PrimList b = TEE_DRAW(*without.host);
        CHECK(!a.prims.empty() && !b.prims.empty());
        CHECK(tee::test::u3::textCollisions(a).empty());
        return 0;
    }

    // SLOW: the copies replayed at an eighth of their pace, so the stage keeps moving while it catches up.
    VIEW_TEST(testExhaustSlow, "exhaust.slow")
    {
        ExRig rig("tt-v8-x");
        rig.demo.engine.set("engine.state", 2);   // running: each tick of the demo a new Scope copy
        rig.host->click(rig.w - 16.0f - 32.0f, 25.0f);   // the SLOW button
        for (int i = 0; i < 12; ++i)
        {
            rig.demo.engine.tick(1.0f / 60.0f);
            rig.host->tick(1);
        }
        CHECK(rig.ws->moving());
        const std::uint64_t a = rig.ws->drawKey();
        rig.host->tick(1);
        CHECK(rig.ws->drawKey() != a);         // still replaying, with no new copy
        picture("exhaust.slow", *rig.host);
        rig.host->click(rig.w - 16.0f - 32.0f, 25.0f);   // off: the newest at once
        rig.host->tick(30);
        CHECK(!rig.ws->moving());
        return 0;
    }

    // The large window and the paper theme, both densities.
    VIEW_TEST(testExhaustSizes, "exhaust.sizes")
    {
        ExRig big("tt-v8-x", 1600, 1000, 2.0f);
        golden("exhaust.large", *big.host);
        ExRig big1("tt-v8-x", 1600, 1000, 1.0f);
        golden("exhaust.large.dpi1", *big1.host);
        ExRig paper("sc-v8-180", 1100, 700, 2.0f, 4.6, 1);
        golden("exhaust.paper", *paper.host);
        ExRig paper1("sc-v8-180", 1100, 700, 1.0f, 4.6, 1);
        golden("exhaust.paper.dpi1", *paper1.host);
        return 0;
    }
}

namespace
{
    // Each element's inspector page holds its own fields (the side's, the port's), and only those the build has.
    VIEW_TEST(testExhaustInspector, "exhaust.inspector")
    {
        ExRig rig("tt-v8-x");
        CHECK(rig.ws->inspectorPage().empty());          // nothing selected: the frame's section pages
        const struct
        {
            const char* id;
            const char* has;
            const char* hasNot;
        } cases[] = {
            { "exhaust.muffler[1]", "exhaust.mufLen[1]", "exhaust.mufLen[0]" },
            { "exhaust.primary[3]", "exhaust.primLen[3]", "exhaust.primLen[2]" },
            { "exhaust.collector[1]", "exhaust.colVol[1]", "exhaust.tailLen[0]" },
            { "exhaust.crossover", "exhaust.crossKind", "exhaust.mufKind[0]" },
            { "exhaust.bypass[0]", "exhaust.bypassRpm", "exhaust.bypass[1]" },
            { "exhaust.tail[1]", "exhaust.exitAt[1]", "exhaust.exitAt[0]" },
            { "boost", "boost.kind", "exhaust.sides" },
        };
        for (const auto& k : cases)
        {
            const tee::ui::exhaust::Hit* h = rig.hit(k.id);
            CHECK_MSG(h != nullptr, k.id);
            if (h == nullptr)
                continue;
            rig.host->click(h->r.centreX(), h->r.centreY());
            const std::string page = rig.ws->inspectorPage();
            CHECK_MSG(page.find(k.has) != std::string::npos, std::string(k.id) + " lacks " + k.has);
            CHECK_MSG(page.find(k.hasNot) == std::string::npos, std::string(k.id) + " has " + k.hasNot);
        }
        // U1's demo with this package's hook (ExhaustDemo.cpp) has the builder's fields: a tail's page is its own
        StageRig hooked(tee::ui::makeExhaustWorkspace, 1100, 700, 1.0f);
        hooked.demo.selection.select("exhaust.tail[0]");
        CHECK(hooked.ws->inspectorPage().find("exhaust.exitAt[0]") != std::string::npos);
        for (const char* id : { "exhaust.primary[0]", "exhaust.collector[0]", "boost", "exhaust.converter[1]", "exhaust.main[0]",
                                "exhaust.crossover", "exhaust.resonator[0]", "exhaust.muffler[1]", "exhaust.bypass[0]",
                                "exhaust.tail[1]", "engine" })
        {
            hooked.demo.selection.select(id);
            const std::string notes = inspectorNotes(*hooked.ws, hooked.demo);
            CHECK_MSG(notes.empty(), std::string(id) + ": " + notes);
        }
        return 0;
    }
}

namespace
{
    // U3's contact sheet, out/ui/sheet.u3.png: a row a workspace (AIR, then EXHAUST and a second EXHAUST build), each at
    // 1100 x 700 and 1600 x 1000, density 1 then 2, scaled into tiles of the same size. The software rasteriser's.
    VIEW_TEST(testU3Sheet, "exhaust.sheet.pictures")
    {
        constexpr int kTileW = 560, kTileH = 360, kGap = 16, kCols = 4, kRows = 3;
        funkgui::Image out;
        out.w = kCols * kTileW + (kCols + 1) * kGap;
        out.h = kRows * kTileH + (kRows + 1) * kGap;
        out.rgba.assign(static_cast<std::size_t>(out.w) * static_cast<std::size_t>(out.h) * 4, 8);
        for (std::size_t i = 3; i < out.rgba.size(); i += 4)
            out.rgba[i] = 255;
        const int sizes[2][2] = { { 1100, 700 }, { 1600, 1000 } };
        const float dpis[2] = { 1.0f, 2.0f };
        for (int row = 0; row < kRows; ++row)
            for (int col = 0; col < kCols; ++col)
            {
                const int w = sizes[col / 2][0], h = sizes[col / 2][1];
                const float dpi = dpis[col % 2];
                std::unique_ptr<ExRig> ex;
                tee::ui::DemoRig demo(2.0);
                tee::ui::MemoryDoc doc{ tee::ui::air::airDemoFields() };
                tee::ui::WorkspaceContext ctx{ doc, demo.engine, demo.engine, demo.engine, demo.units, demo.selection, demo.app };
                std::unique_ptr<tee::ui::Workspace> ws;
                std::unique_ptr<funkgui::HeadlessHost> host;
                funkgui::HeadlessHost* shown = nullptr;
                if (row == 0)
                {
                    tee::ui::air::setAirDemoBuild(doc, "tt-v8");
                    ws = tee::ui::makeAirWorkspace(ctx);
                    host = std::make_unique<funkgui::HeadlessHost>(*ws, 0, dpi);
                    host->resize(w, h);
                    ws->place({ 0.0f, 0.0f, static_cast<float>(w), static_cast<float>(h) });
                    for (double t = 2.0; t <= 4.6; t += 0.05)
                    {
                        demo.engine.setTime(t);
                        tee::ui::air::airDemoLive(demo.engine, doc);
                        host->tick(1);
                    }
                    host->tick(60);
                    shown = host.get();
                }
                else
                {
                    ex = std::make_unique<ExRig>(row == 1 ? "tt-v8-x" : "sc-v8-180", w, h, dpi);
                    shown = ex->host.get();
                }
                const funkgui::Image img = funkgui::rasterise(TEE_DRAW(*shown), funkgui::FontService::get().atlas(), 1);
                const int ox = kGap + col * (kTileW + kGap), oy = kGap + row * (kTileH + kGap);
                const double sc = std::max(static_cast<double>(img.w) / kTileW, static_cast<double>(img.h) / kTileH);
                for (int y = 0; y < kTileH; ++y)
                    for (int x = 0; x < kTileW; ++x)
                    {
                        const int x0 = static_cast<int>(x * sc), x1 = std::max(x0 + 1, static_cast<int>((x + 1) * sc));
                        const int y0 = static_cast<int>(y * sc), y1 = std::max(y0 + 1, static_cast<int>((y + 1) * sc));
                        if (x0 >= img.w || y0 >= img.h)
                            continue;
                        unsigned sum[3] = { 0, 0, 0 }, n = 0;
                        for (int yy = y0; yy < y1 && yy < img.h; ++yy)
                            for (int xx = x0; xx < x1 && xx < img.w; ++xx)
                            {
                                const std::size_t k = (static_cast<std::size_t>(yy) * static_cast<std::size_t>(img.w) + static_cast<std::size_t>(xx)) * 4;
                                for (int ch = 0; ch < 3; ++ch)
                                    sum[ch] += img.rgba[k + static_cast<std::size_t>(ch)];
                                ++n;
                            }
                        const std::size_t d = (static_cast<std::size_t>(oy + y) * static_cast<std::size_t>(out.w) + static_cast<std::size_t>(ox + x)) * 4;
                        for (int ch = 0; ch < 3; ++ch)
                            out.rgba[d + static_cast<std::size_t>(ch)] = static_cast<uint8_t>(n > 0 ? sum[ch] / n : 0);
                    }
                host.reset();
                ws.reset();
            }
        const std::string path = (outDir() / "sheet.u3.png").string();
        CHECK_MSG(tee::test::writePng(out, path), path);
        std::printf("  contact sheet: %s (software rasteriser; rows AIR, EXHAUST twin-turbo V8, EXHAUST supercharged V8 180;"
                    " columns 1100x700 at density 1 and 2, 1600x1000 at 1 and 2)\n", path.c_str());
        return 0;
    }
}

namespace
{
    // At the frame's own stage sizes: the whole system inside the stage (every part's bounds), nothing cut off.
    VIEW_TEST(testExhaustFrameStage, "exhaust.framestage")
    {
        for (const auto& win : { std::pair<int, int>{ 1100, 700 }, std::pair<int, int>{ 1600, 1000 } })
        {
            const funkgui::Rect st = tee::test::u3::frameStage(win.first, win.second);
            CHECK(st.w > 400.0f && st.h > 400.0f);
            const int w = static_cast<int>(st.w), h = static_cast<int>(st.h);
            for (const char* b : { "na4-421", "tt-v8-x", "sc-v8-180", "single-stack", "v12-log", "flat4", "ts-125", "ts-twin" })
            {
                ExRig rig(b, w, h, 1.0f);
                for (const tee::ui::exhaust::Hit& x : rig.geo().hits)
                    CHECK_MSG(x.r.x >= 0.0f && x.r.right() <= static_cast<float>(w) && x.r.y >= 0.0f
                                  && x.r.bottom() <= static_cast<float>(h) - 60.0f,
                              std::string(b) + " " + x.id + " at " + std::to_string(win.first));
                // the ends' tags: room for them after the last column
                const tee::ui::exhaust::Geo g = rig.geo();
                if (g.endX > 0)
                    CHECK_MSG(g.endX + 100.0f <= static_cast<float>(w), std::string(b) + " tags cut");
            }
            const std::string tag = win.first == 1100 ? "small" : "large";
            ExRig two("tt-v8-x", w, h, 2.0f);
            golden("exhaust.frame." + tag, *two.host);
            ExRig one("sc-v8-180", w, h, 1.0f);
            golden("exhaust.frame." + tag + ".dpi1", *one.host);
        }
        return 0;
    }
}

namespace
{
    // No two texts meet, on any build, at the frame's two stages, in both densities' layouts (density 1 drawn).
    VIEW_TEST(testExhaustText, "exhaust.text")
    {
        for (const auto& win : { std::pair<int, int>{ 1100, 700 }, std::pair<int, int>{ 1600, 1000 } })
        {
            const funkgui::Rect st = tee::test::u3::frameStage(win.first, win.second);
            for (const char* b : { "na4-421", "tt-v8-x", "sc-v8-180", "single-stack", "v12-log", "flat4", "ts-125", "ts-twin" })
            {
                ExRig rig(b, static_cast<int>(st.w), static_cast<int>(st.h), 1.0f);
                const std::string hits = tee::test::u3::textCollisions(TEE_DRAW(*rig.host));
                CHECK_MSG(hits.empty(), std::string(b) + " at " + std::to_string(win.first) + ":\n" + hits);
                // the two-stroke's port plot: its OPENS and CLOSES stand clear of the trace
                if (b[0] == 't' && b[1] == 's')
                {
                    const std::string lines = tee::test::u3::linesThroughText(TEE_DRAW(*rig.host));
                    CHECK_MSG(lines.empty(), std::string(b) + " at " + std::to_string(win.first) + ":\n" + lines);
                }
            }
        }
        return 0;
    }
}

namespace
{
    // The atmosphere carries no fact: with the effects on or off the software rasteriser's frame is the same, and a
    // stage at rest is still at rest (the effects draw nothing here, so nothing flickers).
    VIEW_TEST(testExhaustEffects, "exhaust.effects")
    {
        ExRig rig("tt-v8-x", 1100, 700, 1.0f);
        rig.demo.engine.set("engine.flags", 2);      // the overrun's fuel cut
        rig.demo.engine.set("engine.throttle", 0.0);
        rig.host->tick(2);
        tee::ui::fx::setEnabled(true);
        const funkgui::PrimList& a = TEE_DRAW(*rig.host);
        const std::vector<funkgui::Prim> on = a.prims;
        const std::size_t onShaders = a.shaders.size();
        tee::ui::fx::setEnabled(false);
        const funkgui::PrimList& b = TEE_DRAW(*rig.host);
        tee::ui::fx::setEnabled(true);
        CHECK(on.size() == b.prims.size() && onShaders == b.shaders.size() && b.shaders.empty());
        CHECK(on.size() == b.prims.size() && std::memcmp(on.data(), b.prims.data(), on.size() * sizeof(funkgui::Prim)) == 0);
        CHECK(!rig.ws->moving());
        return 0;
    }
}

namespace
{
    // A two-stroke (engine.cycle 1): its pipes drawn to scale instead of the four-stroke's system; the speed the pipe
    // is tuned for as card T computes it (PipeTest's predicted(): its default pipe at 800 K, 10614 rpm); a press on a
    // section selects it, its page its fields.
    VIEW_TEST(testExhaustTwoStroke, "exhaust.twostroke")
    {
        tee::ui::MemoryDoc doc{ ex::exhaustDemoFields() };
        CHECK(ex::setExhaustDemoBuild(doc, "ts-125"));
        const ex::ExhaustBuild b = ex::resolveExhaust(doc);
        CHECK(b.ts.on && b.ts.cylinders == 1 && b.ts.chamber);
        CHECK_NEAR(b.ts.tunedLength(), 0.73, 1e-6);
        CHECK_MSG(std::fabs(b.ts.tunedRpm(800.0) / 10614.0 - 1.0) < 0.01, std::to_string(b.ts.tunedRpm(800.0)));
        CHECK(b.ts.tunedRpm(900.0) > b.ts.tunedRpm(700.0));   // a hotter pipe is tuned higher
        CHECK(ex::setExhaustDemoBuild(doc, "ts-twin"));
        const ex::ExhaustBuild t = ex::resolveExhaust(doc);
        CHECK(t.ts.cylinders == 2 && t.ts.silencer && t.ts.tunedRpm(800.0) < b.ts.tunedRpm(800.0));   // longer: lower
        CHECK(ex::setExhaustDemoBuild(doc, "tt-v8-x") && !ex::resolveExhaust(doc).ts.on);   // a four-stroke again

        ExRig rig("ts-125", 696, 574, 2.0f);
        rig.demo.engine.set("engine.tsPipeTemperature", 760.0);
        rig.host->tick(3);
        golden("exhaust.twostroke", *rig.host);
        // the belly: a click in the middle of the pipe's length selects a section, its page its own fields
        rig.host->click(696.0f * 0.5f, 84.0f + (574.0f - 84.0f - 74.0f - std::clamp((574.0f - 84.0f - 74.0f) * 0.34f, 110.0f, 200.0f) - 16.0f) * 0.5f);
        CHECK_MSG(rig.demo.selection.path().rfind("engine.ts", 0) == 0, rig.demo.selection.path());
        CHECK(!rig.ws->inspectorPage().empty());
        ExRig twin("ts-twin", 1128, 874, 1.0f);
        golden("exhaust.twostroke.twin.dpi1", *twin.host);
        return 0;
    }
}

namespace
{
    // A two-stroke's silencer fitted by hand (docs/handoffs/v-drag-defects.md item 3), pressing only what the stage has:
    // on an expansion chamber the stinger's page and on a straight pipe the pipe's own have the silencer's choice, and none
    // its sizes; fitted there, the silencer stands on the stage, its page has its sizes, and its choice takes it off again.
    VIEW_TEST(testExhaustSilencerByHand, "exhaust.twostroke.silencer")
    {
        for (const bool chamber : { true, false })
        {
            const std::string pipe = chamber ? "chamber: " : "straight pipe: ";
            ExRig rig("ts-125", 1100, 700, 1.0f);
            rig.doc.set(rig.doc.find("engine.tsChamber"), chamber ? 1.0 : 0.0);
            rig.host->tick(2);
            // presses along the pipe until one selects `part`: its page ("" : no press reaches it)
            const float laneY = 84.0f + (542.0f - 542.0f * 0.34f - 16.0f) * 0.5f;
            const auto pageOf = [&](const std::string& part) -> std::string {
                rig.demo.selection.select("");
                for (float x = 22.0f; x < 1078.0f; x += 4.0f)
                {
                    rig.host->click(x, laneY);
                    if (rig.demo.selection.path() == part)
                        return rig.ws->inspectorPage();
                }
                return {};
            };
            const auto has = [](const std::string& page, const char* field) {
                return page.find(std::string(field) + " ") != std::string::npos;
            };
            // the wheel over the silencer's own row of a page, as the frame's column makes it: up to Packed, down to None
            const auto turn = [&](const std::string& page, float dy) {
                tee::ui::Board board{ 380, 900 };
                funkgui::HeadlessHost host{ board, 0, 1.0f };
                auto& column = board.make<tee::ui::FieldInspector>(rig.doc, rig.demo.units, tee::ui::FieldInspector::Style::rows);
                column.setOutline(tee::ui::outlineOf(rig.doc, tee::ui::fieldsOfGui(rig.doc, page)));
                column.setPlace({ 20, 20, 340, 820 }, true);
                host.tick(10);
                funkgui::Rect row, value;
                const bool there = column.fieldRect(rig.doc.find("engine.tsSilencer"), row, value);
                if (there)
                    host.wheel(value.centreX(), value.centreY(), dy);
                host.tick(60);
                rig.host->tick(2);
                return there;
            };
            const auto fitted = [&] { return rig.doc.get(rig.doc.find("engine.tsSilencer")) > 0.5; };
            const char* const from = chamber ? "engine.tsStinger" : "engine.tsHeader";
            const std::string open = pageOf(from);
            CHECK_MSG(has(open, "engine.tsSilencer"), pipe + from + "'s page has no silencer to fit: " + open);
            CHECK_MSG(!has(open, "engine.tsSilencerLen"), pipe + "a silencer that is not fitted has its sizes on a page");
            CHECK_MSG(pageOf("engine.tsSilencer").empty(), pipe + "a silencer on the stage before it is fitted");
            CHECK_MSG(turn(open, 1.0f) && fitted(), pipe + "the row does not fit it");
            const std::string page = pageOf("engine.tsSilencer");
            CHECK_MSG(has(page, "engine.tsSilencerLen") && has(page, "engine.tsSilencerDiam"), pipe + "no sizes: " + page);
            CHECK_MSG(has(page, "engine.tsSilencerPack"), pipe + "no packing: " + page);
            CHECK_MSG(turn(page, -1.0f) && !fitted(), pipe + "it cannot be taken off");
            CHECK_MSG(pageOf("engine.tsSilencer").empty(), pipe + "taken off, it still stands on the stage");
        }
        return 0;
    }
}
