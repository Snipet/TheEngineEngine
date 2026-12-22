// tests/ui/views/ValvesTests.cpp: the VALVES workspace (ui/views/valves/; docs/ui/valves.md). The cam generator against
// cam.fm's promises, the events a cam card quotes, a handle's drag as one step of undo, what is absent, and the
// pictures (the software rasteriser's) at both densities, two sizes and both themes.
//
// The demo's document lacks package E's lab fields; LabRig adds them (ui/views/valves/ValvesDemo.cpp) until U1's demo
// hook carries them.
#include "ViewKit.h"

#include "views/engine/EngineModel.h"
#include "views/valves/ValvesDemo.h"
#include "views/valves/ValvesModel.h"
#include "views/valves/ValvesWorkspace.h"

#include <funkgui/core/Theme.h>

#include <algorithm>
#include <cstring>

namespace
{
    using namespace tee::test::views;
    namespace vv = tee::ui::valves;

    std::vector<tee::ui::FieldInfo> labFields(bool withLab = true, bool withDemoValves = true)
    {
        std::vector<tee::ui::FieldInfo> f;
        for (tee::ui::FieldInfo& i : tee::ui::demoFields(false))
            if (withDemoValves || i.section() != "valve")
                f.push_back(std::move(i));
        if (withLab)
            for (tee::ui::FieldInfo& i : tee::ui::valvesDemoFields())
                f.push_back(std::move(i));
        return f;
    }

    // The demo with the lab's fields: a whole context, a workspace and a host (as StageRig, over another document).
    struct LabRig
    {
        tee::ui::MemoryDoc doc;
        tee::ui::Units units;
        tee::ui::DemoEngine engine;
        tee::ui::Selection selection;
        tee::AppServices app{ [](const tee::PanelControls&) {}, [] { return tee::ControlsFrame{}; },
                                  [] { return std::string("valves lab"); } };
        tee::ui::WorkspaceContext ctx{ doc, engine, engine, engine, units, selection, app };
        std::unique_ptr<tee::ui::Workspace> ws;
        std::unique_ptr<funkgui::HeadlessHost> host;

        explicit LabRig(int w = 1100, int h = 700, float dpi = 2.0f, double t = 4.6,
                        std::vector<tee::ui::FieldInfo> fields = labFields(), bool hooks = true)
            : doc(std::move(fields)), engine(&doc, hooks)
        {
            engine.setTime(t);
            ws = tee::ui::makeValvesWorkspace(ctx);
            host = std::make_unique<funkgui::HeadlessHost>(*ws, 0, dpi);
            host->resize(w, h);
            ws->place({ 0.0f, 0.0f, static_cast<float>(w), static_cast<float>(h) });
            host->tick(90);
        }
        // E's telemetry, as it will be named (ValvesModel.h): a phaser part way, stage B, the float speed, two resting
        void live()
        {
            engine.set("valve.inPhase", 18.0);
            engine.set("valve.stage", 1.0);
            engine.set("valve.floatSpeed", 7200.0 * vv::kPi / 30.0);
            engine.set("valve.active", static_cast<double>(0xFF & ~0x06));
            ctx.live.reset();   // Live keeps a handle once found (the hook's): ask again
            host->tick(30);
        }
    };

    // The generator keeps cam.fm's promises: the lift at the peak, 0.15 mm at the seat events, the 1 mm duration, no
    // negative lift; a cam card's events from the demo's 268/274 degree cam on 108/116.
    VIEW_TEST(testValvesCam, "valves.cam")
    {
        tee::ui::MemoryDoc doc(labFields());
        const vv::Train t = vv::trainOf(doc);
        CHECK(t.editable && !t.reference && !t.labOff && t.stages);
        for (const vv::Lobe* l : { &t.in, &t.ex })
        {
            CHECK_NEAR(l->liftAt(l->centre), l->lift, l->lift * 1e-6);
            CHECK_NEAR(l->liftAt(l->seatOpen()), 0.0001524, 2e-5);
            CHECK_NEAR(l->liftAt(l->seatClose()), 0.0001524, 2e-5);
            // the 1 mm duration, measured
            double open = 0.0;
            for (double a = 0.0; a < 720.0; a += 0.05)
                open += l->liftAt(a) >= 0.001 ? 0.05 : 0.0;
            CHECK_NEAR(open, l->dur1mm, 1.0);
            for (double a = 0.0; a < 720.0; a += 1.0)
                CHECK(l->liftAt(a) >= 0.0);
        }
        const vv::Events e = vv::eventsOf(t.in, t.ex);
        CHECK_NEAR(e.ivo, 26.0, 1e-9);
        CHECK_NEAR(e.ivc, 62.0, 1e-9);
        CHECK_NEAR(e.evo, 73.0, 1e-9);
        CHECK_NEAR(e.evc, 21.0, 1e-9);
        CHECK_NEAR(e.overlap, 47.0, 1e-9);
        CHECK_NEAR(e.lsa, 112.0, 1e-9);
        // the reference's dial alone: 224 degrees on 112 when mild, 300 on 106 when wild
        std::vector<tee::ui::FieldInfo> ref;
        tee::ui::FieldInfo cam;
        cam.path = "valve.cam";
        cam.def = 1.0;
        ref.push_back(cam);
        tee::ui::MemoryDoc rd(ref);
        const vv::Train r = vv::trainOf(rd);
        CHECK(r.reference && !r.editable);
        CHECK_NEAR(r.in.durSeat, 300.0, 1e-9);
        CHECK_NEAR(vv::eventsOf(r.in, r.ex).lsa, 106.0, 1e-9);
        // the bench: a small-block's head (an intake of 0.48 of a 4 in bore) at 0.500 in flows what E measured
        // (docs/models/valvetrain.md): 172 CFM at q 1, 232 at 1.35
        CHECK_NEAR(vv::benchFlow(1, 0.48 * 0.1016, 1.0, 0.0127) * 2118.88, 172.0, 0.5);
        CHECK_NEAR(vv::benchFlow(1, 0.48 * 0.1016, 1.35, 0.0127) * 2118.88, 232.0, 0.5);
        return 0;
    }

    // A drag of the intake's peak is one step of undo through the document, selects the intake, and moves the
    // centreline the way it was dragged; a seat mark changes the duration and keeps the ramps.
    VIEW_TEST(testValvesDrag, "valves.drag")
    {
        LabRig rig(1100, 700, 1.0f);
        const vv::Train t0 = vv::trainOf(rig.doc);
        const int fc = rig.doc.find("valve.inCentre"), fd = rig.doc.find("valve.inDurSeat"), f1 = rig.doc.find("valve.inDur1mm");
        // the intake's peak handle, pressed where the stage says it is: the press selects the intake, starts a gesture
        funkgui::Point at = tee::ui::valvesHandle(*rig.ws, 0);
        CHECK(at.x >= 0.0f);
        rig.host->press(at.x, at.y);
        CHECK(rig.doc.depth() > 0);
        CHECK(rig.selection.path() == "valve.intake");
        rig.host->moveTo(at.x + 30.0f, at.y, 4);
        rig.host->release();
        CHECK(rig.doc.steps() == 1 && rig.doc.depth() == 0);
        CHECK(rig.doc.get(fc) > t0.in.centre - 360.0 + 15.0);   // dragged later: a later centreline
        rig.doc.undo();
        CHECK_NEAR(rig.doc.get(fc), 108.0, 1e-9);
        // the intake's closing seat mark, dragged out: a longer duration, the 1 mm duration the same distance under it
        rig.host->tick(5);
        at = tee::ui::valvesHandle(*rig.ws, 2);
        CHECK(at.x >= 0.0f);
        rig.host->press(at.x, at.y);
        CHECK(rig.doc.depth() > 0);
        rig.host->moveTo(at.x + 20.0f, at.y, 4);
        rig.host->release();
        CHECK(rig.doc.get(fd) > 268.0 + 10.0);
        CHECK_NEAR(rig.doc.get(fd) - rig.doc.get(f1), 268.0 - 244.0, 1e-6);
        return 0;
    }

    // What is absent: no lab fields (the demo's own three per cam draw, without a 1 mm duration or a head); no valve
    // fields at all; no telemetry of E's.
    VIEW_TEST(testValvesAbsent, "valves.absent")
    {
        {
            StageRig rig(tee::ui::makeValvesWorkspace, 1100, 700, 1.0f);
            golden("valves.demo", *rig.host);   // the demo with every hook (E's fields from ValvesDemo.cpp), at stage A
        }
        LabRig rig(1100, 700, 1.0f, 4.6, labFields(false, false));
        CHECK(!vv::trainOf(rig.doc).editable);
        CHECK(!rig.ws->moving());
        picture("valves.empty", *rig.host);
        return 0;
    }

    // A stage at rest asks for nothing; a change of E's telemetry is something to draw.
    VIEW_TEST(testValvesRest, "valves.rest")
    {
        LabRig rig(1100, 700, 1.0f);
        CHECK(!rig.ws->moving());
        const std::uint64_t k = rig.ws->drawKey();
        rig.host->tick(10);
        CHECK(rig.ws->drawKey() == k);
        rig.engine.set("valve.stage", 1.0);
        rig.ctx.live.reset();
        CHECK(rig.ws->drawKey() != k);
        return 0;
    }

    // The pictures: 1100 x 700 and 1600 x 1000, density 1 and 2, graphite; paper at 1100 x 700; E's telemetry live.
    VIEW_TEST(testValvesStage, "valves.stage")
    {
        {
            LabRig rig(1100, 700, 2.0f, 4.6);
            rig.live();
            golden("valves.stage", *rig.host);
            funkgui::HeadlessHost paper(*rig.ws, 1, 2.0f);
            paper.resize(1100, 700);
            paper.tick(60);
            golden("valves.stage.paper", paper);
        }
        {
            LabRig rig(1100, 700, 1.0f, 4.6);
            rig.live();
            golden("valves.stage.dpi1", *rig.host);
        }
        {
            LabRig rig(1600, 1000, 1.0f, 2.3);
            rig.live();
            golden("valves.large.dpi1", *rig.host);
        }
        {
            LabRig rig(1600, 1000, 2.0f, 2.3);
            rig.live();
            golden("valves.large", *rig.host);
        }
        return 0;
    }
}

#include "kit/bind/Binding.h"

namespace
{
    // Each selection's page opens with no notes; a cam's page leads with the stage that runs.
    VIEW_TEST(testValvesInspector, "valves.inspector")
    {
        LabRig rig(1100, 700, 1.0f);
        CHECK(rig.ws->inspectorPage().empty());
        const auto open = [&](const char* path, const char* picture) {
            rig.selection.select(path);
            const std::string gui = rig.ws->inspectorPage();
            tee::ui::GuiPanel::Options o;
            o.width = 320;
            tee::ui::FieldPage page(rig.doc, rig.units, rig.engine, { { "page.gui", gui } }, o);
            CHECK_MSG(page.notes().empty(), page.notes());
            if (picture != nullptr)
            {
                funkgui::HeadlessHost host(page, 0, 1.0f);
                host.tick(2);
                tee::test::views::picture(picture, host);
            }
            return tee::ui::fieldsOfGui(rig.doc, gui);
        };
        std::vector<int> in = open("valve.intake", "valves.inspector.intake");
        CHECK(!in.empty() && rig.doc.info(in.front()).path == "valve.inKind");
        CHECK(rig.ws->inspectorPage().find("valve.inDurSeat ") < rig.ws->inspectorPage().find("valve.inDurSeatB"));
        CHECK(rig.ws->inspectorPage().find("valve.intakeDuration") == std::string::npos);   // E's path, not the demo's too
        rig.engine.set("valve.stage", 1.0);
        rig.ctx.live.reset();
        in = open("valve.intake", nullptr);
        CHECK(rig.ws->inspectorPage().find("valve.inDurSeatB") < rig.ws->inspectorPage().find("valve.inDurSeat "));
        for (const char* p : { "valve.exhaust", "valve.timing", "valve.head", "valve.phasers", "valve.springs" })
            CHECK_MSG(!open(p, nullptr).empty(), p);
        open("valve.springs", "valves.inspector.springs");
        return 0;
    }
}

#include "views/engine/EngineWorkspace.h"

#include <funkgui/text/FontService.h>

namespace
{
    // The contact sheet of package U2 (out/ui/sheet.u2.png): ENGINE then VALVES a row each; across, each at 1100 x 700
    // and 1600 x 1000, at density 1 then 2. Every tile is the software rasteriser's, shrunk to half its logical size.
    VIEW_TEST(testU2Sheet, "u2.sheet")
    {
        struct Size
        {
            int w, h;
            float dpi;
        };
        const Size cols[] = { { 1100, 700, 1.0f }, { 1600, 1000, 1.0f }, { 1100, 700, 2.0f }, { 1600, 1000, 2.0f } };
        constexpr int kGap = 24;
        int sheetW = kGap;
        for (const Size& c : cols)
            sheetW += c.w / 2 + kGap;
        const int rowH = 1000 / 2 + kGap, sheetH = kGap + 2 * rowH;
        funkgui::Image out;
        out.w = sheetW;
        out.h = sheetH;
        out.rgba.assign(static_cast<std::size_t>(sheetW) * static_cast<std::size_t>(sheetH) * 4, 255);
        for (std::size_t i = 0; i < out.rgba.size(); i += 4)
            out.rgba[i] = out.rgba[i + 1] = out.rgba[i + 2] = 8;
        const auto tile = [&](funkgui::HeadlessHost& host, const Size& col, int ox, int oy) {
            const funkgui::Image img = funkgui::rasterise(TEE_DRAW(host), funkgui::FontService::get().atlas(), 1);
            const int tw = col.w / 2, th = col.h / 2;
            const double sc = static_cast<double>(img.w) / tw;
            for (int y = 0; y < th; ++y)
                for (int x = 0; x < tw; ++x)
                {
                    const int x0 = static_cast<int>(x * sc), x1 = std::max(x0 + 1, static_cast<int>((x + 1) * sc));
                    const int y0 = static_cast<int>(y * sc), y1 = std::max(y0 + 1, static_cast<int>((y + 1) * sc));
                    unsigned sum[3] = { 0, 0, 0 }, n = 0;
                    for (int yy = y0; yy < y1 && yy < img.h; ++yy)
                        for (int xx = x0; xx < x1 && xx < img.w; ++xx)
                        {
                            const std::size_t k = (static_cast<std::size_t>(yy) * static_cast<std::size_t>(img.w) + static_cast<std::size_t>(xx)) * 4;
                            for (int ch = 0; ch < 3; ++ch)
                                sum[ch] += img.rgba[k + static_cast<std::size_t>(ch)];
                            ++n;
                        }
                    const std::size_t d = (static_cast<std::size_t>(oy + y) * static_cast<std::size_t>(sheetW) + static_cast<std::size_t>(ox + x)) * 4;
                    for (int ch = 0; ch < 3; ++ch)
                        out.rgba[d + static_cast<std::size_t>(ch)] = static_cast<uint8_t>(n > 0 ? sum[ch] / n : 0);
                }
        };
        int ox = kGap;
        for (const Size& col : cols)
        {
            {
                StageRig rig(tee::ui::makeEngineWorkspace, col.w, col.h, col.dpi, 4.6);
                tile(*rig.host, col, ox, kGap);
            }
            {
                LabRig rig(col.w, col.h, col.dpi, 4.6);
                rig.live();
                tile(*rig.host, col, ox, kGap + rowH);
            }
            ox += col.w / 2 + kGap;
        }
        const std::string path = (outDir() / "sheet.u2.png").string();
        CHECK_MSG(tee::test::writePng(out, path), path);
        std::printf("  contact sheet: %s (software rasteriser; rows ENGINE, VALVES; columns 1100 x 700 and 1600 x 1000 "
                    "at density 1, then at 2)\n", path.c_str());
        return 0;
    }
}

namespace tee::test::u2
{
    std::string textFaults(const funkgui::PrimList& prims, const funkgui::Rect& stage, const std::vector<funkgui::Rect>& panels);
}

namespace
{
    // At the frame's own stages (its smallest window's and a 1600 x 1000 window's), with E's fields and telemetry, and
    // with none of them (the lower panels folded to a line each, the editor taller): no text leaves the stage, crosses
    // a panel's edge or overlaps other text. Goldens at both densities.
    VIEW_TEST(testValvesFrameStage, "valves.framestage")
    {
        for (const FrameSize size : { FrameSize::smallest, FrameSize::large })
        {
            const std::string tag = size == FrameSize::smallest ? "small" : "large";
            for (const float dpi : { 2.0f, 1.0f })
            {
                StageRig rig(tee::ui::makeValvesWorkspace, size, dpi);
                const funkgui::Rect st = rig.ws->stage();
                const std::string why = tee::test::u2::textFaults(TEE_DRAW(*rig.host), st, tee::ui::valvesPanels(*rig.ws));
                CHECK_MSG(why.empty(), tag + ": " + why);
                golden("valves.frame." + tag + (dpi == 1.0f ? ".dpi1" : ""), *rig.host);
            }
            // a build with no lab and no valve telemetry: the panels fold, the editor grows
            const funkgui::Rect st = size == FrameSize::smallest ? funkgui::Rect{ 64, 48, 696, 574 } : funkgui::Rect{ 112, 48, 1128, 874 };
            LabRig bare(static_cast<int>(st.w), static_cast<int>(st.h), 1.0f, 4.6, labFields(false, true), false);
            const std::vector<funkgui::Rect> panels = tee::ui::valvesPanels(*bare.ws);
            CHECK(panels.size() == 5);
            if (size == FrameSize::large)
                CHECK(panels[3].h < 40.0f && panels[4].h < 40.0f);
            const std::string why = tee::test::u2::textFaults(TEE_DRAW(*bare.host), { 0, 0, st.w, st.h }, panels);
            CHECK_MSG(why.empty(), tag + ", bare: " + why);
            picture("valves.frame." + tag + ".bare", *bare.host);
        }
        return 0;
    }
}

namespace
{
    // E's integration: a free valve is drawn where it opens and closes, and dragged there (one undo step); the second
    // exhaust event is drawn when on; the ring takes the simulator's events when telemetry has them; the bench
    // takes the simulator's own when telemetry has every element.
    VIEW_TEST(testValvesLab, "valves.lab")
    {
        tee::ui::MemoryDoc doc(labFields());
        const auto set = [&](const char* path, double v) { doc.set(doc.find(path), v); };
        set("valve.inKind", 1.0);
        set("valve.auxOn", 1.0);
        const vv::Train t = vv::trainOf(doc);
        CHECK(t.in.free && !t.ex.free);
        CHECK_NEAR(t.in.seatOpen(), 350.0, 1e-9);
        CHECK_NEAR(t.in.seatClose(), 590.0, 1e-9);
        CHECK_NEAR(t.in.liftAt(470.0), 0.0124, 1e-9);   // dwelling at its lift between the flanks
        CHECK_NEAR(t.in.liftAt(350.0), 0.0, 1e-9);
        CHECK(t.aux.known());
        CHECK_NEAR(t.aux.liftAt(710.0), 0.002, 0.002 * 1e-6);   // the brake's lobe peaks mid-event (680 + 30)

        LabRig rig(1100, 700, 1.0f);
        rig.doc.set(rig.doc.find("valve.inKind"), 1.0);
        rig.doc.set(rig.doc.find("valve.auxOn"), 1.0);
        rig.host->tick(5);
        const int fo = rig.doc.find("valve.freeInOpen"), fc = rig.doc.find("valve.freeInClose");
        const int steps = rig.doc.steps();
        // the free valve's handle, pressed where the stage says it is, and dragged later
        const funkgui::Point at = tee::ui::valvesHandle(*rig.ws, 0);
        CHECK(at.x >= 0.0f);
        rig.host->press(at.x, at.y);
        CHECK(rig.doc.depth() > 0);
        CHECK(rig.selection.path() == "valve.intake");
        rig.host->moveTo(at.x + 20.0f, at.y, 4);
        rig.host->release();
        CHECK(rig.doc.steps() == steps + 1);
        CHECK(rig.doc.get(fo) > 350.0 + 5.0 && rig.doc.get(fc) > 590.0 + 5.0);
        CHECK_NEAR(rig.doc.get(fc) - rig.doc.get(fo), 240.0, 1e-6);   // moved, not stretched
        golden("valves.lab", *rig.host);   // a free intake, the brake's lobe, the demo's live events on the ring

        // the bench: the simulator's when every element is in telemetry
        tee::ui::DemoRig demo;
        for (int i = 0; i < 16; ++i)
        {
            const std::string n = std::to_string(i);
            demo.engine.set("valve.benchLift[" + n + "]", 0.00127 * (i + 1));
            demo.engine.set("valve.benchIntake[" + n + "]", 0.05 + 0.001 * i);
            demo.engine.set("valve.benchExhaust[" + n + "]", 0.04);
        }
        const vv::Bench b = vv::benchOf(demo.doc, 0.1016, demo.ctx.live);
        CHECK(b.simulated && b.known);
        CHECK_NEAR(b.flowIn[3], 0.053, 1e-12);
        demo.engine.forget("valve.benchExhaust[7]");
        demo.ctx.live.reset();
        CHECK(!vv::benchOf(demo.doc, 0.1016, demo.ctx.live).simulated);   // one missing: this port's
        return 0;
    }
}

namespace tee::test::u2
{
    class TwoStrokeScope;
    void makeTwoStroke(tee::ui::MemoryDoc& doc, int cylinders);
    std::unique_ptr<tee::ui::ScopeSource> twoStrokeScope(const tee::ui::FieldDoc& doc, bool inlet = false);
}

namespace
{
    // A two-stroke (card T's engine.cycle 1): VALVES becomes PORT TIMING. At the frame's stages, every tab of the small
    // one, no text out of place; the inspector's pages read clean; a port's mark dragged is one undo step that sets its
    // duration about bottom dead centre.
    VIEW_TEST(testValvesTwoStroke, "valves.twostroke")
    {
        const funkgui::Rect sizes[] = { { 64, 48, 696, 574 }, { 112, 48, 1128, 874 } };
        for (const funkgui::Rect& st : sizes)
        {
            const std::string tag = st.w < 700.0f ? "small" : "large";
            for (const float dpi : { 2.0f, 1.0f })
            {
                tee::ui::DemoRig demo;
                tee::test::u2::makeTwoStroke(demo.doc, 1);
                demo.engine.set("engine.crank", 150.0);
                demo.engine.set("engine.speed", 9000.0 * vv::kPi / 30.0);
                const auto scope = tee::test::u2::twoStrokeScope(demo.doc);
                tee::ui::WorkspaceContext ctx{ demo.doc, demo.engine, *scope, demo.engine, demo.units, demo.selection, demo.app };
                auto ws = tee::ui::makeValvesWorkspace(ctx);
                funkgui::HeadlessHost host(*ws, 0, dpi);
                host.resize(static_cast<int>(st.w), static_cast<int>(st.h));
                ws->place({ 0, 0, st.w, st.h });
                host.tick(60);
                const auto faults = [&](const std::string& when) {
                    const std::string why = tee::test::u2::textFaults(TEE_DRAW(host), { 0, 0, st.w, st.h }, tee::ui::valvesPanels(*ws));
                    CHECK_MSG(why.empty(), tag + ", " + when + ": " + why);
                };
                faults("at rest");
                golden("valves.twostroke." + tag + (dpi == 1.0f ? ".dpi1" : ""), host);
                if (dpi != 1.0f)
                    continue;
                if (tag == "small")
                    for (int t = 0; t < 3; ++t)
                    {
                        const funkgui::Point c = ws->item(t).centre();
                        host.click(c.x, c.y);
                        host.tick(5);
                        faults("tab " + std::to_string(t));
                        picture("valves.twostroke.small.tab" + std::to_string(t), host);
                    }
                // the pages
                for (const char* path : { "", "valve.ports", "valve.powervalve", "valve.crankcase", "valve.scavenging" })
                {
                    demo.selection.select(path);
                    const std::string gui = ws->inspectorPage();
                    tee::ui::GuiPanel::Options o;
                    o.width = 320;
                    tee::ui::FieldPage page(demo.doc, demo.units, demo.engine, { { "page.gui", gui } }, o);
                    CHECK_MSG(page.notes().empty(), std::string(path) + ": " + page.notes());
                    CHECK_MSG(!tee::ui::fieldsOfGui(demo.doc, gui).empty(), path);
                }
                // the exhaust's opening mark, dragged later: a shorter duration, one step of undo
                if (tag == "large")
                {
                    const int f = demo.doc.find("engine.tsExhaustDur");
                    const funkgui::Point at = tee::ui::valvesHandle(*ws, 100);
                    CHECK(at.x > 0.0f);
                    const int steps = demo.doc.steps();
                    host.drag(at.x, at.y - 3.0f, at.x + 20.0f, at.y - 3.0f, 6);
                    CHECK(demo.doc.steps() == steps + 1 && demo.doc.get(f) < 192.0 - 5.0);
                    CHECK(demo.selection.path() == "valve.ports");
                    demo.doc.undo();
                    CHECK_NEAR(demo.doc.get(f), 192.0, 1e-9);
                }
            }
        }
        return 0;
    }
}

namespace
{
    // Card T's measured inlet (scope.inletOpen): drawn in place of the window and the reed's words, its span on the
    // ring; without it the stage is as before. No text out of place either way.
    VIEW_TEST(testValvesInletOpen, "valves.inlet")
    {
        const auto frame = [](bool inlet, std::string* why, const char* pictureName) {
            tee::ui::DemoRig demo;
            tee::test::u2::makeTwoStroke(demo.doc, 1);
            demo.engine.set("engine.crank", 300.0);
            const auto scope = tee::test::u2::twoStrokeScope(demo.doc, inlet);
            tee::ui::WorkspaceContext ctx{ demo.doc, demo.engine, *scope, demo.engine, demo.units, demo.selection, demo.app };
            auto ws = tee::ui::makeValvesWorkspace(ctx);
            funkgui::HeadlessHost host(*ws, 0, 1.0f);
            host.resize(1128, 874);
            ws->place({ 0, 0, 1128, 874 });
            host.tick(30);
            const funkgui::PrimList& prims = TEE_DRAW(host);
            *why = tee::test::u2::textFaults(prims, { 0, 0, 1128, 874 }, tee::ui::valvesPanels(*ws));
            std::uint64_t h = 1469598103934665603ull;
            for (const funkgui::Prim& p : prims.prims)
                h = (h ^ static_cast<std::uint64_t>(std::lround(p.y0 * 4.0f) + 7919 * std::lround(p.x0 * 4.0f))) * 1099511628211ull;
            if (pictureName != nullptr)
                picture(pictureName, host);
            return h;
        };
        std::string why;
        const std::uint64_t without = frame(false, &why, nullptr);
        CHECK_MSG(why.empty(), why);
        const std::uint64_t with = frame(true, &why, "valves.twostroke.inlet");
        CHECK_MSG(why.empty(), why);
        CHECK(with != without);
        return 0;
    }
}

namespace
{
    // What the simulator says holds the cams back (tel.valve.waiting: a phaser parked without oil pressure, slowed by
    // cold oil; the stage waiting for the coolant at tel.valve.waitTemp, or for oil pressure): said in amber words in the PHASERS AND STAGES panel and on the editor's phaser band, at the frame's
    // stages with no text out of place, and gone once the oil is warm.
    VIEW_TEST(testValvesOil, "valves.oil")
    {
        const funkgui::Rect sizes[] = { { 64, 48, 696, 574 }, { 112, 48, 1128, 874 } };
        for (const funkgui::Rect& st : sizes)
        {
            const std::string tag = st.w < 700.0f ? "small" : "large";
            LabRig rig(static_cast<int>(st.w), static_cast<int>(st.h), 1.0f);
            rig.live();
            rig.engine.set("valve.stage", 0.0);
            // just started cold: the intake phaser without oil pressure yet, the stage waiting for the coolant
            rig.engine.set(vv::kTelOilTemp, 288.0);
            rig.engine.set(vv::kTelCoolant, 278.0);
            rig.engine.set(vv::kTelWaitTemp, 283.0);
            rig.engine.set(vv::kTelWaiting, vv::kWaitInParked | vv::kWaitSlowed | vv::kWaitCoolant);
            rig.ctx.live.reset();
            const std::uint64_t k = rig.ws->drawKey();
            rig.host->tick(5);
            if (st.w < 700.0f)
            {
                // the small stage: the PHASERS tab (the workspace's second item: BENCH, PHASERS, SPRINGS)
                const funkgui::Point tab = rig.ws->item(1).centre();
                rig.host->click(tab.x, tab.y);
                rig.host->tick(5);
            }
            const std::string words = tee::ui::valvesOilWords(*rig.ws);
            CHECK_MSG(words.find("PARKED: NO OIL PRESSURE") != std::string::npos && words.find("B WAITS: COOLANT 5") != std::string::npos
                          && words.find("NEEDS 10") != std::string::npos, words);
            const std::string why = tee::test::u2::textFaults(TEE_DRAW(*rig.host), { 0, 0, st.w, st.h }, tee::ui::valvesPanels(*rig.ws));
            CHECK_MSG(why.empty(), tag + ": " + why);
            picture("valves.oil." + tag, *rig.host);
            // warm enough for the phasers, not for B; then warm
            // oil pressure up, still cold: the phaser moves, slowly; the stage still waits
            rig.engine.set(vv::kTelWaiting, vv::kWaitSlowed | vv::kWaitCoolant);
            CHECK(rig.ws->drawKey() != k);
            CHECK_MSG(tee::ui::valvesOilWords(*rig.ws).find("SLOWED: COLD OIL, 15") != std::string::npos, tee::ui::valvesOilWords(*rig.ws));
            CHECK(tee::ui::valvesOilWords(*rig.ws).find("B WAITS") != std::string::npos);
            rig.engine.set(vv::kTelWaiting, 0.0);
            CHECK(tee::ui::valvesOilWords(*rig.ws).empty());
        }
        return 0;
    }
}

namespace
{
    // The overlap's pressure (N1's tel.valve.dpOverlap): a stat over the cam editor beside the overlap, "+12 kPa
    // SCAVENGES" in the intake's ink, "-63 kPa BACK-FILLS" in amber; nothing with no reading (absent or 0). At the
    // frame's stages with no text out of place.
    VIEW_TEST(testValvesOverlapPressure, "valves.overlap")
    {
        const funkgui::Rect sizes[] = { { 64, 48, 696, 574 }, { 112, 48, 1128, 874 } };
        for (const funkgui::Rect& st : sizes)
        {
            const std::string tag = st.w < 700.0f ? "small" : "large";
            LabRig rig(static_cast<int>(st.w), static_cast<int>(st.h), 1.0f);
            rig.live();
            CHECK(tee::ui::valvesOverlapWords(*rig.ws).empty());   // the demo gives none
            const std::uint64_t k = rig.ws->drawKey();
            rig.engine.set(vv::kTelDpOverlap, -63000.0);           // the turbo four at 4040 rpm
            rig.ctx.live.reset();
            CHECK(rig.ws->drawKey() != k);
            rig.host->tick(5);
            CHECK_MSG(tee::ui::valvesOverlapWords(*rig.ws) == "-63.0 kPa BACK-FILLS", tee::ui::valvesOverlapWords(*rig.ws));
            std::string why = tee::test::u2::textFaults(TEE_DRAW(*rig.host), { 0, 0, st.w, st.h }, tee::ui::valvesPanels(*rig.ws));
            CHECK_MSG(why.empty(), tag + ": " + why);
            picture("valves.overlap." + tag, *rig.host);
            rig.engine.set(vv::kTelDpOverlap, 12000.0);            // an NA engine near its top
            CHECK_MSG(tee::ui::valvesOverlapWords(*rig.ws) == "+12.0 kPa SCAVENGES", tee::ui::valvesOverlapWords(*rig.ws));
            why = tee::test::u2::textFaults(TEE_DRAW(*rig.host), { 0, 0, st.w, st.h }, tee::ui::valvesPanels(*rig.ws));
            CHECK_MSG(why.empty(), tag + ": " + why);
            rig.engine.set(vv::kTelDpOverlap, 0.0);                // no reading
            CHECK(tee::ui::valvesOverlapWords(*rig.ws).empty());
        }
        return 0;
    }
}

namespace
{
    // Both phasers (the EA888's 60 and 30 degrees): each band's words on its outer side, the exhaust's at its left and
    // the intake's at its right, so they never meet between the cams. At the frame's stages, with no text out of place.
    VIEW_TEST(testValvesTwoPhasers, "valves.twophasers")
    {
        const funkgui::Rect sizes[] = { { 64, 48, 696, 574 }, { 112, 48, 1128, 874 } };
        for (const funkgui::Rect& st : sizes)
        {
            const std::string tag = st.w < 700.0f ? "small" : "large";
            LabRig rig(static_cast<int>(st.w), static_cast<int>(st.h), 1.0f);
            const int f = rig.doc.find("valve.exPhaseRange");
            CHECK(f >= 0);
            if (f < 0)
                return 0;
            rig.doc.set(f, 30.0);
            rig.live();
            rig.engine.set("valve.exPhase", 12.0);
            rig.engine.set("valve.exPhaseTarget", 20.0);
            rig.ctx.live.reset();
            rig.host->tick(5);
            const std::string why = tee::test::u2::textFaults(TEE_DRAW(*rig.host), { 0, 0, st.w, st.h }, tee::ui::valvesPanels(*rig.ws));
            CHECK_MSG(why.empty(), tag + ": " + why);
            picture("valves.twophasers." + tag, *rig.host);
        }
        return 0;
    }
}

namespace
{
    // A valve stated wider than the bore is used at the bore (the owner's ruling of 21 Dec; sim/valvetrain/area.fm,
    // Head::setup): the bench's flow, its valve and so its mark at a quarter of the diameter are the bore-wide valve's,
    // each valve held by itself. The stage's drawing is then the same as with the valve stated at the bore.
    VIEW_TEST(testValvesBenchCap, "valves.benchcap")
    {
        constexpr double kBore = 0.060;
        const auto bench = [&](double dIn, double dEx) {
            tee::ui::MemoryDoc doc(labFields());
            doc.set(doc.find("valve.dIn"), dIn);
            doc.set(doc.find("valve.dEx"), dEx);
            return vv::benchOf(doc, kBore);
        };
        const vv::Bench at = bench(kBore, kBore), in = bench(0.075, 0.030), ex = bench(0.030, 0.068), under = bench(0.059, 0.030);
        CHECK(at.known && in.known && ex.known);
        CHECK_NEAR(in.dIn, kBore, 1e-12);
        CHECK_NEAR(ex.dEx, kBore, 1e-12);
        CHECK_NEAR(in.dEx, 0.030, 1e-12);      // the other as stated
        CHECK_NEAR(ex.dIn, 0.030, 1e-12);
        CHECK_NEAR(under.dIn, 0.059, 1e-12);   // and one that goes in
        for (std::size_t i = 0; i < at.lift.size(); ++i)
        {
            CHECK_NEAR(in.flowIn[i], at.flowIn[i], 1e-12);
            CHECK_NEAR(ex.flowEx[i], at.flowEx[i], 1e-12);
        }
        CHECK(under.flowIn.back() < at.flowIn.back());
        // only just over it, and well over: the bore all the same
        for (const double over : { 1.0001, 1.01, 1.05, 1.3 })
        {
            const vv::Bench just = bench(kBore * over, kBore * over);
            CHECK_NEAR(just.dIn, kBore, 1e-12);
            CHECK_NEAR(just.dEx, kBore, 1e-12);
            CHECK_NEAR(just.flowIn.back(), at.flowIn.back(), 1e-12);
            CHECK_NEAR(just.flowEx.back(), at.flowEx.back(), 1e-12);
        }

        const auto drawn = [&](double dIn) {
            LabRig rig(1100, 700, 1.0f);
            rig.doc.set(rig.doc.find("engine.bore"), kBore);
            rig.doc.set(rig.doc.find("valve.dIn"), dIn);
            rig.host->tick(5);
            const funkgui::Fingerprint f = funkgui::fingerprint(TEE_DRAW(*rig.host));
            return std::pair{ f.geometry, f.text };
        };
        CHECK(drawn(0.075) == drawn(kBore));
        CHECK(drawn(0.050) != drawn(kBore));
        return 0;
    }
}

namespace
{
    // The flow bench's two "D/4" words: each over its mark where there is room, apart where the valves are nearly of a size,
    // never one over the other nor out of the panel; the smaller valve's at the left.
    VIEW_TEST(testValvesBenchWords, "valves.benchwords")
    {
        const tee::ui::look::Palette p = tee::ui::look::Palette::of(funkgui::Theme::byIndex(0));
        const auto packed = [](funkgui::Col c) {
            return static_cast<uint32_t>(c.r) | static_cast<uint32_t>(c.g) << 8 | static_cast<uint32_t>(c.b) << 16 | static_cast<uint32_t>(c.a) << 24;
        };
        const std::vector<std::pair<double, double>> sizes = { { 0.045, 0.030 }, { 0.034, 0.028 }, { 0.030, 0.028 }, { 0.028, 0.030 }, { 0.029, 0.029 }, { 0.070, 0.070 }, { 0.080, 0.070 } };   // (the last two: as far right as two valves nearly of a size go, and the fields' ends)
        double perM = 0.0, zero = 0.0;   // the lift's axis, from the first pair's marks
        for (const auto& [dIn, dEx] : sizes)
        {
            LabRig rig(1100, 700, 1.0f);
            rig.doc.set(rig.doc.find("valve.dIn"), dIn);
            rig.doc.set(rig.doc.find("valve.dEx"), dEx);
            rig.host->tick(5);
            const std::string at = std::to_string(dIn) + " and " + std::to_string(dEx);
            const std::string why = tee::test::u2::textFaults(TEE_DRAW(*rig.host), rig.ws->stage(), tee::ui::valvesPanels(*rig.ws));
            CHECK_MSG(why.empty(), at + ": " + why);
            // the lowest letters in a valve's ink are its D/4; the lowest line in it, its mark
            struct Drawn
            {
                float y = 0.0f, left = 1e9f, right = 0.0f, mark = 0.0f, markY = 0.0f;
            };
            const auto drawn = [&](funkgui::Col ink) {
                Drawn d;
                for (const funkgui::Prim& g : TEE_DRAW(*rig.host).prims)
                {
                    if (g.c0 != packed(ink) || g.x0 < 760.0f)   // the bench is at the right
                        continue;
                    const auto kind = static_cast<int>(g.d2[2] + 0.5f);
                    if (kind == static_cast<int>(funkgui::PrimKind::segment) && g.y1 >= d.markY && g.x1 - g.x0 < 6.0f)
                    {
                        d.markY = g.y1;
                        d.mark = 0.5f * (g.x0 + g.x1);
                    }
                    if (kind != static_cast<int>(funkgui::PrimKind::text))
                        continue;
                    if (g.y0 > d.y + 4.0f)
                        d = { g.y0, 1e9f, 0.0f, d.mark, d.markY };
                    if (g.y0 > d.y - 4.0f)
                    {
                        d.left = std::min(d.left, g.x0);
                        d.right = std::max(d.right, g.x1);
                    }
                }
                return d;
            };
            const Drawn in = drawn(p.cold), ex = drawn(p.hot);
            CHECK_MSG(in.right - in.left < 40.0f && ex.right - ex.left < 40.0f && std::fabs(in.y - ex.y) < 1.0f, at + ": not the words looked for");
            CHECK_MSG(dIn == dEx || (dIn > dEx) == (in.left > ex.left), at + ": the words in the other order than the sizes");
            // the marks stay at a quarter of each diameter, whatever their words do
            if (perM == 0.0)
            {
                perM = static_cast<double>(in.mark - ex.mark) / (0.25 * (dIn - dEx));
                zero = static_cast<double>(in.mark) - perM * 0.25 * dIn;
            }
            CHECK_MSG(std::fabs(in.mark - (zero + perM * 0.25 * dIn)) < 0.3 && std::fabs(ex.mark - (zero + perM * 0.25 * dEx)) < 0.3,
                      at + ": marks at " + std::to_string(in.mark) + " and " + std::to_string(ex.mark));
            // and the words about the middle of the two marks, pushed neither way
            CHECK_MSG(std::fabs(0.25f * (in.left + in.right + ex.left + ex.right) - 0.5f * (in.mark + ex.mark)) < 1.5f,
                      at + ": the words' middle at " + std::to_string(0.25f * (in.left + in.right + ex.left + ex.right)) + ", the marks' at " + std::to_string(0.5f * (in.mark + ex.mark)));
            if (dIn == 0.045)   // room for both: over their marks
                CHECK_MSG(std::fabs(0.5f * (in.left + in.right) - in.mark) < 2.5f && std::fabs(0.5f * (ex.left + ex.right) - ex.mark) < 2.5f,
                          std::to_string(in.left) + " to " + std::to_string(in.right) + " over " + std::to_string(in.mark));
        }
        return 0;
    }
}

namespace
{
    // Valves that never float (the simulator says 0: no spring stated, or air springs): "never" and why, and no margin and
    // nothing amber, on an engine that turns; no text over text on either stage.
    VIEW_TEST(testValvesNeverFloat, "valves.neverfloat")
    {
        const auto amber = [](funkgui::HeadlessHost& host) {
            const funkgui::Col c = tee::ui::look::Palette::of(funkgui::Theme::byIndex(0)).warning;
            const uint32_t ink = static_cast<uint32_t>(c.r) | static_cast<uint32_t>(c.g) << 8 | static_cast<uint32_t>(c.b) << 16 | static_cast<uint32_t>(c.a) << 24;
            int n = 0;
            for (const funkgui::Prim& g : TEE_DRAW(host).prims)
                n += static_cast<int>(g.d2[2] + 0.5f) == static_cast<int>(funkgui::PrimKind::text) && g.c0 == ink;
            return n;
        };
        for (const FrameSize size : { FrameSize::smallest, FrameSize::large })
            for (const bool air : { false, true })
            {
                StageRig rig(tee::ui::makeValvesWorkspace, size, 1.0f);
                for (const funkgui::A11yItem& it : rig.host->accessibility())
                    if (it.title == "Springs" && it.visible && it.bounds.w > 0.0f)
                    {
                        rig.host->press(it.bounds.centreX(), it.bounds.centreY());
                        rig.host->release();
                        break;
                    }
                const auto set = [&](const char* path, double v) { rig.demo.doc.set(rig.demo.doc.find(path), v); };
                const auto say = [&](const char* name, double v) {
                    rig.demo.engine.set(name, v);
                    rig.demo.ctx.live.reset();
                    rig.host->tick(5);
                    return funkgui::fingerprint(TEE_DRAW(*rig.host)).text;
                };
                const std::string at = std::string(size == FrameSize::smallest ? "small" : "large") + (air ? ", air springs" : ", no spring");
                set("valve.inCentre", 125.0);   // room over the piston: nothing else is amber
                const int calm = amber(*rig.host);
                set(air ? "valve.train" : "valve.springRate", air ? 4.0 : 0.0);
                const auto never = say("valve.floatSpeed", 0.0);
                CHECK_MSG(amber(*rig.host) == calm, at + ": " + std::to_string(amber(*rig.host) - calm) + " letters more in amber");
                const std::string why = tee::test::u2::textFaults(TEE_DRAW(*rig.host), rig.ws->stage(), tee::ui::valvesPanels(*rig.ws));
                CHECK_MSG(why.empty(), at + ": " + why);
                // it says so, and why: other words for the other reason, none of them a number that moves with the engine
                set(air ? "valve.train" : "valve.springRate", air ? 0.0 : 52500.0);
                CHECK_MSG(say("valve.floatSpeed", 0.0) != never, at + ": the reason is not said");
                set(air ? "valve.train" : "valve.springRate", air ? 4.0 : 0.0);
                // floating all the same, if the simulator says so: said, in amber
                say("valve.floating", 1.0);
                CHECK_MSG(funkgui::fingerprint(TEE_DRAW(*rig.host)).text != never, at + ": floating, and still \"never\"");
                say("valve.floating", 0.0);
                picture(size == FrameSize::smallest ? "valves.neverfloat.small" : "valves.neverfloat.large", *rig.host);
            }
        return 0;
    }
}

namespace
{
    // The springs' panel by its letters: what a picture or a count of all of them would not hold (the reviewer's breaks).
    VIEW_TEST(testValvesFloatWords, "valves.neverfloat.words")
    {
        constexpr double kRpm = vv::kPi / 30.0;
        const tee::ui::look::Palette p = tee::ui::look::Palette::of(funkgui::Theme::byIndex(0));
        const auto packed = [](funkgui::Col c) {
            return static_cast<uint32_t>(c.r) | static_cast<uint32_t>(c.g) << 8 | static_cast<uint32_t>(c.b) << 16 | static_cast<uint32_t>(c.a) << 24;
        };
        StageRig rig(tee::ui::makeValvesWorkspace, FrameSize::large, 1.0f);
        const auto set = [&](const char* path, double v) {
            CHECK_MSG(rig.demo.doc.find(path) >= 0, path);
            rig.demo.doc.set(rig.demo.doc.find(path), v);
            rig.host->tick(5);
        };
        const auto say = [&](const char* name, double v) {
            rig.demo.engine.set(name, v);
            rig.demo.ctx.live.reset();
            rig.host->tick(5);
        };
        // the letters of the panel (the last of the stage's), by ink: how many, and each one's place
        const auto letters = [&](funkgui::Col ink) {
            const funkgui::Rect live = tee::ui::valvesPanels(*rig.ws).back();
            std::vector<funkgui::Prim> out;
            for (const funkgui::Prim& g : TEE_DRAW(*rig.host).prims)
                if (static_cast<int>(g.d2[2] + 0.5f) == static_cast<int>(funkgui::PrimKind::text) && g.c0 == packed(ink) && live.contains({ g.x0, g.y0 }))
                    out.push_back(g);
            return out;
        };
        const auto amber = [&] { return letters(p.warning).size(); };
        const auto text = [&] { return funkgui::fingerprint(TEE_DRAW(*rig.host)).text; };
        const auto count = [](const char* words) { return static_cast<std::size_t>(std::count_if(words, words + std::strlen(words), [](char c) { return c != ' '; })); };
        const std::size_t outlined = count("OUTLINED: MAY REST");   // the panel's other words in the dim ink

        // a real margin: amber from 500 rpm down, and not over it; a low float speed is a speed
        say("engine.speed", 2000.0 * kRpm);
        say("valve.floatSpeed", 2600.0 * kRpm);
        CHECK_MSG(amber() == 0 && letters(p.dim).size() == outlined, "600 rpm from float: " + std::to_string(amber()) + " amber letters");
        say("valve.floatSpeed", 2400.0 * kRpm);
        CHECK_MSG(amber() == 3, "400 rpm from float: " + std::to_string(amber()) + " amber letters of its margin");
        say("valve.floatSpeed", 1900.0 * kRpm);
        CHECK_MSG(amber() == 4, "100 rpm past float: " + std::to_string(amber()) + " amber letters");

        // never: each reason by its own words; one build, one field changed at a time
        say("valve.floatSpeed", 0.0);
        set("valve.springRate", 0.0);
        const auto none = text();
        CHECK_MSG(letters(p.dim).size() == outlined + count("SPRING RATE 0: NO FLOAT"), std::to_string(letters(p.dim).size()) + " letters");
        set("valve.train", 4.0);
        const auto air = text();
        CHECK_MSG(air != none && letters(p.dim).size() == outlined + count("AIR SPRINGS: NO FLOAT"), std::to_string(letters(p.dim).size()) + " letters");
        set("valve.train", 0.0);
        CHECK(text() == none);
        set("valve.springRate", 52500.0);   // a rate stated, and not run
        set("valve.model", 0.0);
        CHECK_MSG(text() != air && letters(p.dim).size() == outlined + count("THE CAM DIAL: NO FLOAT"), std::to_string(letters(p.dim).size()) + " letters");
        set("valve.model", 1.0);
        set("valve.springRate", 0.0);

        // the reason stands on the value's line and clear of every other word, by whole letters: not over CYLINDERS
        const std::vector<funkgui::Prim> why = letters(p.dim), value = letters(p.value), label = letters(p.label);
        CHECK(!why.empty() && !value.empty() && !label.empty());
        for (const funkgui::Prim& a : why)
            for (const std::vector<funkgui::Prim>* others : { &value, &label })
                for (const funkgui::Prim& b : *others)
                    CHECK_MSG(a.x1 <= b.x0 || b.x1 <= a.x0 || a.y1 <= b.y0 + 0.5f || b.y1 <= a.y0 + 0.5f,
                              "a letter at " + std::to_string(a.x0) + ", " + std::to_string(a.y0) + " over one at " + std::to_string(b.x0) + ", " + std::to_string(b.y0));
        // "never" has no unit after it: nothing in the labels' ink on its line
        for (const funkgui::Prim& b : label)
            CHECK_MSG(b.y1 <= value.front().y0 + 1.0f || b.y0 >= value.front().y1 - 1.0f, "a unit after \"never\", at " + std::to_string(b.x0));

        // with no telemetry of it, a spring rate of 0 is still said
        LabRig silent(1100, 700, 1.0f, 4.6, labFields(), false);
        silent.ctx.live.reset();
        const auto words = [&](double rate) {
            silent.doc.set(silent.doc.find("valve.springRate"), rate);
            silent.host->tick(5);
            return funkgui::fingerprint(TEE_DRAW(*silent.host)).text;
        };
        CHECK(!std::isfinite(silent.ctx.live.get(vv::kTelFloat)));
        CHECK(words(0.0) != words(52500.0));
        return 0;
    }
}

namespace
{
    // Words of the cam editor that a build puts at one place stand apart (the reviewer's findings, docs/handoffs/ver-g.md
    // section 10, T2 and T13): both phasers' while the oil is cold, on the smallest stage; the lobes' names with a free
    // intake whose middle stands by the exhaust's. On today's stage and the pilot's. By whole letters, in the two cams' inks.
    VIEW_TEST(testValvesWordsApart, "valves.wordsapart")
    {
        const tee::ui::look::Palette p = tee::ui::look::Palette::of(funkgui::Theme::byIndex(0));
        const auto packed = [](funkgui::Col c) {
            return static_cast<uint32_t>(c.r) | static_cast<uint32_t>(c.g) << 8 | static_cast<uint32_t>(c.b) << 16 | static_cast<uint32_t>(c.a) << 24;
        };
        const auto over = [&](StageRig& rig) {
            const funkgui::Rect editor = tee::ui::valvesPanels(*rig.ws).front();
            std::vector<funkgui::Prim> cold, hot;
            for (const funkgui::Prim& g : TEE_DRAW(*rig.host).prims)
                if (static_cast<int>(g.d2[2] + 0.5f) == static_cast<int>(funkgui::PrimKind::text) && editor.contains({ g.x0, g.y0 }))
                {
                    if (g.c0 == packed(p.cold))
                        cold.push_back(g);
                    if (g.c0 == packed(p.hot))
                        hot.push_back(g);
                }
            CHECK(cold.size() > 5 && hot.size() > 6);
            int n = 0;
            constexpr float kPad = 1.5f;   // a glyph's quad past its ink
            for (const funkgui::Prim& a : cold)
                for (const funkgui::Prim& b : hot)
                    n += a.x0 + kPad < b.x1 - kPad && b.x0 + kPad < a.x1 - kPad && a.y0 + kPad < b.y1 - kPad && b.y0 + kPad < a.y1 - kPad;
            return n;
        };
        // letters in `ink`, along the plot's top, that a rounded shape lies on (the bands, the rings and discs on them)
        const auto underRound = [&](StageRig& rig, funkgui::Col ink) {
            const funkgui::Rect editor = tee::ui::valvesPanels(*rig.ws).front();
            const auto& prims = TEE_DRAW(*rig.host).prims;
            int n = 0;
            for (const funkgui::Prim& a : prims)
                if (static_cast<int>(a.d2[2] + 0.5f) == static_cast<int>(funkgui::PrimKind::text) && a.c0 == packed(ink) && editor.contains({ a.x0, a.y0 }))
                    for (const funkgui::Prim& b : prims)
                        n += static_cast<int>(b.d2[2] + 0.5f) == static_cast<int>(funkgui::PrimKind::rrect) && b.x1 - b.x0 < 120.0f && b.y1 - b.y0 < 20.0f && editor.contains({ b.x0, b.y0 })
                             && b.y0 < editor.y + 110.0f && a.x0 + 2.0f < b.x1 - 2.0f && b.x0 + 2.0f < a.x1 - 2.0f && a.y0 + 2.0f < b.y1 - 2.0f && b.y0 + 2.0f < a.y1 - 2.0f;
            return n;
        };
        for (const tee::ui::WorkspaceFactory make : { tee::ui::makeValvesWorkspace, tee::ui::makeValvesPilotWorkspace })
            for (const FrameSize size : { FrameSize::smallest, FrameSize::large })
            {
                const std::string at = std::string(make == tee::ui::makeValvesWorkspace ? "today's" : "the pilot's") + (size == FrameSize::smallest ? ", small" : ", large");
                {
                    StageRig rig(make, size, 1.0f);
                    rig.demo.doc.set(rig.demo.doc.find("valve.inPhaseRange"), 50.0);
                    rig.demo.doc.set(rig.demo.doc.find("valve.exPhaseRange"), 40.0);
                    for (const double waiting : { 4.0, 3.0, 0.0 })   // slowed by cold oil; parked with no pressure; neither
                    {
                        rig.demo.engine.set("valve.waiting", waiting);
                        rig.demo.engine.set("engine.oilTemperature", 288.0);
                        rig.demo.ctx.live.reset();
                        rig.host->tick(5);
                        CHECK_MSG(over(rig) == 0, at + ", waiting " + std::to_string(waiting) + ": " + std::to_string(over(rig)) + " letters over others");
                        // nor under the other phaser's band or its rings: every letter of both lines is there to read
                        for (const funkgui::Col ink : { p.cold, p.hot })
                            CHECK_MSG(underRound(rig, ink) == 0, at + ", waiting " + std::to_string(waiting) + ": " + std::to_string(underRound(rig, ink)) + " letters under a band");
                        // each on its band's line, whatever it waits for (shorter words there where the long ones do not fit)
                        const auto top = [&](funkgui::Col ink) {
                            const funkgui::Rect editor = tee::ui::valvesPanels(*rig.ws).front();
                            float y = 1e9f;
                            for (const funkgui::Prim& g : TEE_DRAW(*rig.host).prims)
                                if (static_cast<int>(g.d2[2] + 0.5f) == static_cast<int>(funkgui::PrimKind::text) && g.c0 == packed(ink) && editor.contains({ g.x0, g.y0 }))
                                    y = std::min(y, g.y0);
                            return y;
                        };
                        CHECK_MSG(std::fabs(top(p.cold) - top(p.hot)) < 2.0f, at + ", waiting " + std::to_string(waiting) + ": lines at " + std::to_string(top(p.cold)) + " and " + std::to_string(top(p.hot)));
                        if (waiting == 4.0)
                            picture(std::string("valves.wordsapart.oil") + (make == tee::ui::makeValvesWorkspace ? "" : ".pilot") + (size == FrameSize::smallest ? ".small" : ".large"), *rig.host);
                    }
                }
                {
                    StageRig rig(make, size, 1.0f);
                    rig.demo.doc.set(rig.demo.doc.find("valve.inKind"), 1.0);
                    for (const double open : { 120.0, 110.0, 130.0, 126.0 })   // its middle on the exhaust's, before it and after
                    {
                        rig.demo.doc.set(rig.demo.doc.find("valve.freeInOpen"), open);
                        rig.demo.doc.set(rig.demo.doc.find("valve.freeInClose"), open + 240.0);
                        rig.host->tick(5);
                        CHECK_MSG(over(rig) == 0, at + ", a free intake from " + std::to_string(open) + ": " + std::to_string(over(rig)) + " letters over others");
                    }
                    picture(std::string("valves.wordsapart.names") + (make == tee::ui::makeValvesWorkspace ? "" : ".pilot") + (size == FrameSize::smallest ? ".small" : ".large"), *rig.host);
                }
            }
        return 0;
    }
}

namespace
{
    // The same words by their letters (the reviewer's breaks of the mend): what each phaser waits for, by its own name, short
    // where the long line does not fit and whole where it does; a lobe's name one line lower, no more, and clear of the other.
    VIEW_TEST(testValvesWordsWhich, "valves.wordsapart.which")
    {
        const tee::ui::look::Palette p = tee::ui::look::Palette::of(funkgui::Theme::byIndex(0));
        struct Line
        {
            int n = 0;
            float y = 1e9f, left = 1e9f, right = -1e9f;
        };
        // the uppermost line of the cam editor's letters in an ink
        const auto top = [&](StageRig& rig, funkgui::Col c) {
            const uint32_t ink = static_cast<uint32_t>(c.r) | static_cast<uint32_t>(c.g) << 8 | static_cast<uint32_t>(c.b) << 16 | static_cast<uint32_t>(c.a) << 24;
            const funkgui::Rect editor = tee::ui::valvesPanels(*rig.ws).front();
            std::vector<funkgui::Prim> all;
            Line l;
            for (const funkgui::Prim& g : TEE_DRAW(*rig.host).prims)
                if (static_cast<int>(g.d2[2] + 0.5f) == static_cast<int>(funkgui::PrimKind::text) && g.c0 == ink && editor.contains({ g.x0, g.y0 }))
                {
                    all.push_back(g);
                    l.y = std::min(l.y, g.y0);
                }
            for (const funkgui::Prim& g : all)
                if (g.y0 < l.y + 5.0f)
                {
                    ++l.n;
                    l.left = std::min(l.left, g.x0 + 1.5f);
                    l.right = std::max(l.right, g.x1 - 1.5f);
                }
            return l;
        };
        const auto letters = [](const std::string& t) { return static_cast<int>(std::count_if(t.begin(), t.end(), [](char c) { return c != ' '; })); };
        for (const tee::ui::WorkspaceFactory make : { tee::ui::makeValvesWorkspace, tee::ui::makeValvesPilotWorkspace })
        {
            const std::string at = make == tee::ui::makeValvesWorkspace ? "today's: " : "the pilot's: ";
            for (const FrameSize size : { FrameSize::smallest, FrameSize::large })
            {
                StageRig rig(make, size, 1.0f);
                rig.demo.doc.set(rig.demo.doc.find("valve.inPhaseRange"), 50.0);
                rig.demo.doc.set(rig.demo.doc.find("valve.exPhaseRange"), 40.0);
                const auto words = [&](double waiting, const std::string& in, const std::string& ex) {
                    rig.demo.engine.set("valve.waiting", waiting);
                    rig.demo.ctx.live.reset();
                    rig.host->tick(5);
                    const Line cold = top(rig, p.cold), hot = top(rig, p.hot);
                    CHECK_MSG(cold.n == letters(in), at + in + ": " + std::to_string(cold.n) + " letters");
                    CHECK_MSG(hot.n == letters(ex), at + ex + ": " + std::to_string(hot.n) + " letters");
                    CHECK_MSG(cold.left > hot.right, at + "the exhaust's words are not at the left of the intake's");
                };
                if (size == FrameSize::smallest)
                {
                    words(4.0, "INTAKE: COLD OIL", "EXHAUST: COLD OIL");
                    words(3.0, "INTAKE: NO OIL PRESSURE", "EXHAUST: NO OIL PRESSURE");
                }
                else
                    words(4.0, "INTAKE PHASER SLOWED: COLD OIL", "EXHAUST PHASER SLOWED: COLD OIL");
                words(0.0, "INTAKE PHASER 50 DEG", "EXHAUST PHASER 40 DEG");
            }
            {
                // a late intake with a long range: no room at its right even for the short words, and the exhaust's band where
                // they stand at its left: a line under the band
                StageRig rig(make, FrameSize::smallest, 1.0f);
                for (const auto& [path, v] : { std::pair{ "valve.inPhaseRange", 80.0 }, { "valve.exPhaseRange", 60.0 }, { "valve.inCentre", 160.0 } })
                    rig.demo.doc.set(rig.demo.doc.find(path), v);
                rig.demo.engine.set("valve.waiting", 3.0);
                rig.demo.ctx.live.reset();
                rig.host->tick(5);
                const Line cold = top(rig, p.cold), hot = top(rig, p.hot);
                CHECK_MSG(cold.n == letters("INTAKE: NO OIL PRESSURE") && hot.n == letters("EXHAUST: NO OIL PRESSURE"), at + std::to_string(cold.n) + ", " + std::to_string(hot.n));
                CHECK_MSG(cold.y > hot.y + 10.0f && cold.y < hot.y + 20.0f, at + "the intake's words " + std::to_string(cold.y - hot.y) + " px under the exhaust's band");
            }
            // two lobes' names, the free intake's middle carried past the exhaust's: on one line with clear space between, or
            // the one a line under the other
            StageRig rig(make, FrameSize::smallest, 1.0f);
            for (const char* path : { "valve.inPhaseRange", "valve.exPhaseRange", "valve.stages" })
                rig.demo.doc.set(rig.demo.doc.find(path), 0.0);
            rig.demo.engine.set("valve.inPhase", 0.0);
            rig.demo.ctx.live.reset();
            rig.demo.doc.set(rig.demo.doc.find("valve.inKind"), 1.0);
            rig.demo.doc.set(rig.demo.doc.find("valve.inLift"), rig.demo.doc.get(rig.demo.doc.find("valve.exLift")));   // peaks of one height
            int under = 0, beside = 0;
            for (double open = 20.0; open <= 230.0; open += 3.0)
            {
                rig.demo.doc.set(rig.demo.doc.find("valve.freeInOpen"), open);
                rig.demo.doc.set(rig.demo.doc.find("valve.freeInClose"), open + 240.0);
                rig.host->tick(5);
                const Line cold = top(rig, p.cold), hot = top(rig, p.hot);
                const float gap = std::max(cold.left - hot.right, hot.left - cold.right), lower = cold.y - hot.y;
                const std::string where = at + "opened at " + std::to_string(open) + ": " + std::to_string(gap) + " px apart, " + std::to_string(lower) + " px lower";
                CHECK_MSG(cold.n == letters("INTAKE") && hot.n == letters("EXHAUST"), where);
                if (std::fabs(lower) < 2.0f)
                {
                    ++beside;
                    CHECK_MSG(gap >= 3.0f, where);
                }
                else
                {
                    ++under;
                    CHECK_MSG(lower > 10.0f && lower < 16.0f, where);
                }
            }
            CHECK_MSG(under > 5 && beside > 5, at + std::to_string(under) + " under, " + std::to_string(beside) + " beside: the case shows nothing");
        }
        return 0;
    }
}
