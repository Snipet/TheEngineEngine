// tests/ui/views/ScopeTests.cpp: SCOPE (ui/views/scope/): its stage over the demo and over nothing, the FFT, the
// speed map filled by a sweep, FREEZE, LOG P-V, at rest. Pictures by FunkGui's software rasteriser, at density 2 and 1.
#include "ViewKit.h"

#include "views/scope/ScopeWorkspace.h"
#include "views/scope/Spectrum.h"

#include "app/AppFrame.h"

#include <funkgui/canvas/Prim.h>
#include <funkgui/core/Theme.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace tee::test::u5
{
    // The stage the frame gives a workspace in a window of w x h (U1's AppFrame over the demo).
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

    // What a frame's text does wrong, in words ("" : nothing): a glyph outside the stage, a glyph across the edge of
    // one of `panels` (inside one or outside all, never half), two glyphs of different words overlapping. Glyph boxes
    // are the text prims' quads less their antialiasing apron.
    std::string textFaults(const funkgui::PrimList& prims, const funkgui::Rect& stage, const std::vector<funkgui::Rect>& panels)
    {
        struct Box
        {
            float x0, y0, x1, y1;
        };
        std::vector<Box> glyphs;
        for (const funkgui::Prim& p : prims.prims)
            if (static_cast<int>(p.d2[2] + 0.5f) == static_cast<int>(funkgui::PrimKind::text))
                glyphs.push_back({ p.x0 + 1.5f, p.y0 + 1.5f, p.x1 - 1.5f, p.y1 - 1.5f });
        const auto inside = [](const Box& b, const funkgui::Rect& r) {
            return b.x0 >= r.x - 0.5f && b.y0 >= r.y - 0.5f && b.x1 <= r.right() + 0.5f && b.y1 <= r.bottom() + 0.5f;
        };
        const auto meets = [](const Box& b, const funkgui::Rect& r) {
            return b.x1 > r.x && b.x0 < r.right() && b.y1 > r.y && b.y0 < r.bottom();
        };
        char buf[160];
        for (const Box& b : glyphs)
        {
            if (!inside(b, stage))
            {
                std::snprintf(buf, sizeof buf, "a glyph at %.0f,%.0f leaves the stage", b.x0, b.y0);
                return buf;
            }
            for (const funkgui::Rect& r : panels)
                if (!r.isEmpty() && meets(b, r) && !inside(b, r))
                {
                    std::snprintf(buf, sizeof buf, "a glyph at %.0f,%.0f crosses the edge of the panel at %.0f,%.0f", b.x0,
                                  b.y0, r.x, r.y);
                    return buf;
                }
        }
        if (glyphs.size() < 20)
            return "too few glyphs to judge: " + std::to_string(glyphs.size());
        // Overlaps: glyphs of one word sit side by side on one line and do not overlap by more than a sliver.
        for (std::size_t i = 0; i < glyphs.size(); ++i)
            for (std::size_t j = i + 1; j < glyphs.size(); ++j)
            {
                const Box& a = glyphs[i];
                const Box& b = glyphs[j];
                const float ox = std::min(a.x1, b.x1) - std::max(a.x0, b.x0), oy = std::min(a.y1, b.y1) - std::max(a.y0, b.y0);
                if (ox > 1.0f && oy > 1.0f)
                {
                    std::snprintf(buf, sizeof buf, "glyphs overlap at %.0f,%.0f and %.0f,%.0f", a.x0, a.y0, b.x0, b.y0);
                    return buf;
                }
            }
        return {};
    }
}

namespace
{
    using namespace tee::test::views;
    using tee::ui::ScopeWorkspace;
    using tee::ui::WorkspaceContext;
    namespace scope = tee::ui::scope;

    // SCOPE over U1's demo (its port pressures and spark advance included).
    struct ScopeRig
    {
        tee::ui::DemoRig demo;
        WorkspaceContext ctx{ demo.doc, demo.engine, demo.engine, demo.engine, demo.units, demo.selection, demo.app };
        std::unique_ptr<ScopeWorkspace> ws;
        std::unique_ptr<funkgui::HeadlessHost> host;

        explicit ScopeRig(int w = 1100, int h = 700, float dpi = 2.0f, double t = 4.6, int theme = 0)
            : demo(t, tee::ui::DemoHooks::of({ "scope", "garage", "tune" }))   // TUNE's knock names
        {
            ws = std::make_unique<ScopeWorkspace>(ctx);
            host = std::make_unique<funkgui::HeadlessHost>(*ws, theme, dpi);
            host->resize(w, h);
            ws->place({ 0.0f, 0.0f, static_cast<float>(w), static_cast<float>(h) });
            settle();
        }
        // The demo moved to `t` and its Scope's newer copy taken (the engine's tick moves its generation).
        void at(double t, int frames = 4)
        {
            demo.at(t);
            for (int i = 0; i < frames; ++i)
            {
                demo.engine.advance(0.0);
                host->tick(1);
            }
        }
        void settle() { host->tick(90); }
    };

    // The stage over the demo: the numbers it reads are the cycle's, the orders are where the speed puts them.
    VIEW_TEST(testScopeStage, "scope.stage")
    {
        ScopeRig rig;
        const ScopeWorkspace::Facts& f = rig.ws->facts();
        CHECK(f.degrees == 720);
        CHECK(f.cylinders == 8 && f.firingOrder == 4.0);
        CHECK(f.peakPa > 3e6 && f.peakDeg > 0.0 && f.peakDeg < 40.0);   // the peak a little after firing top centre
        CHECK(std::isfinite(f.evo) && std::isfinite(f.evc) && std::isfinite(f.ivo) && std::isfinite(f.ivc));
        CHECK(f.evo > 90.0 && f.evo < 180.0);                           // the exhaust opens before bottom centre
        CHECK(f.ivc > -180.0 && f.ivc < -60.0);                        // the intake closes after its bottom centre
        CHECK(std::isfinite(f.sparkDeg) && f.sparkDeg > 0.0 && f.sparkDeg < 60.0);
        CHECK_NEAR(f.firingHz, f.rpm / 60.0 * 4.0, 1e-6);
        // The demo's output is a sawtooth at the firing frequency: the spectrum's peak is there.
        const double peak = rig.ws->spectrum().peakHz(20.0, 2000.0);
        CHECK_MSG(std::fabs(peak - f.firingHz) <= rig.ws->spectrum().binHz() * 1.5,
                  std::to_string(peak) + " Hz against " + std::to_string(f.firingHz));
        golden("scope.stage", *rig.host);
        ScopeRig one(1100, 700, 1.0f);
        golden("scope.stage.dpi1", *one.host);
        return 0;
    }

    // The valves' marks are the longest stretch each is off its seat: not a compression brake's second exhaust event, nor a
    // bounce after the intake lands.
    VIEW_TEST(testScopeEvents, "scope.events")
    {
        struct Hump
        {
            int open, close;   // the first degree off the seat and the first on it again, after firing top centre
            float lift;        // a share of its lobe's
        };
        // A cycle of 720 degrees, the firing at 0, with these humps.
        struct Curves final : tee::ui::ScopeSource
        {
            std::vector<Hump> intake, exhaust;
            std::uint64_t taken = 1;
            int find(std::string_view name) const override
            {
                const char* const names[] = { "degrees", "pressure", "volume", "liftIntake", "liftExhaust" };
                for (int k = 0; k < 5; ++k)
                    if (name == names[k])
                        return k;
                return -1;
            }
            int read(int handle, float* out, int max) override
            {
                if (handle == 0)
                {
                    out[0] = 720.0f;
                    return 1;
                }
                const int n = std::min(max, 720);
                for (int i = 0; i < n; ++i)
                {
                    const float turn = static_cast<float>(i) * 0.01745329f;
                    out[i] = handle == 1 ? 1e5f + 6e6f * std::exp(-0.001f * static_cast<float>(std::min(i, 720 - i) * std::min(i, 720 - i)))
                             : handle == 2 ? 5e-5f + 2.5e-4f * (1.0f - std::cos(turn)) : 0.0f;
                    for (const Hump& h : handle == 3 ? intake : handle == 4 ? exhaust : std::vector<Hump>{})
                        if ((i - h.open + 720) % 720 < (h.close - h.open + 720) % 720)
                            out[i] = h.lift;
                }
                return n;
            }
            std::uint64_t generation() const override { return taken; }
        };
        const struct
        {
            const char* what;
            std::vector<Hump> intake, exhaust;
            double ivo, ivc, evo, evc;   // as the facts have them, -360 to 360
        } cases[] = {
            // (S1's curves, docs/handoffs/s1-scope-lift-curves.csv: a V8 with a compression brake, whose second event goes on over
            // the cycle's end or is a tall one, and a four whose intake floats)
            { "a lobe each", { { 356, 585, 0.833f } }, { { 136, 365, 0.909f } }, 356, 585 - 720, 136, 365 - 720 },
            { "a brake's event", { { 356, 585, 0.833f } }, { { 136, 365, 0.909f }, { 696, 25, 0.182f } }, 356, 585 - 720, 136, 365 - 720 },
            { "a tall second event", { { 356, 585, 0.833f } }, { { 136, 365, 0.909f }, { 567, 654, 0.546f } }, 356, 585 - 720, 136, 365 - 720 },
            { "a bounce", { { 356, 585, 0.833f }, { 596, 627, 0.227f } }, { { 136, 365, 0.909f } }, 356, 585 - 720, 136, 365 - 720 },
            { "a bounce in two", { { 356, 585, 0.833f }, { 596, 614, 0.227f }, { 616, 627, 0.1f } }, { { 136, 365, 0.909f } }, 356, 585 - 720, 136, 365 - 720 },
            // and made up: an event before the lobe, and a lobe over the cycle's end
            { "an event before the lobe", { { 300, 310, 0.1f }, { 332, 596, 0.8f } }, { { 20, 60, 0.2f }, { 112, 389, 0.8f } }, 332, 596 - 720, 112, 389 - 720 },
            { "a lobe over the cycle's end", { { 640, 150, 0.8f }, { 200, 230, 0.1f } }, { { 112, 389, 0.8f } }, 640 - 720, 150, 112, 389 - 720 },
        };
        for (const auto& c : cases)
        {
            tee::ui::DemoRig demo(4.6);
            Curves curves;
            curves.intake = c.intake;
            curves.exhaust = c.exhaust;
            WorkspaceContext ctx{ demo.doc, demo.engine, curves, demo.engine, demo.units, demo.selection, demo.app };
            ScopeWorkspace ws(ctx);
            funkgui::HeadlessHost host(ws, 0, 1.0f);
            host.resize(900, 700);
            ws.place({ 0.0f, 0.0f, 900.0f, 700.0f });
            host.tick(4);
            const ScopeWorkspace::Facts& f = ws.facts();
            const std::string said = std::string(c.what) + ": IVO " + std::to_string(f.ivo) + " IVC " + std::to_string(f.ivc) + " EVO "
                                   + std::to_string(f.evo) + " EVC " + std::to_string(f.evc);
            CHECK_MSG(f.degrees == 720 && f.ivo == c.ivo && f.ivc == c.ivc, said);
            CHECK_MSG(f.evo == c.evo && f.evc == c.evc, said);
        }
        return 0;
    }

    // A large window, both densities, and the paper theme.
    VIEW_TEST(testScopeLarge, "scope.large")
    {
        ScopeRig big(1600, 1000, 2.0f);
        golden("scope.large", *big.host);
        ScopeRig one(1600, 1000, 1.0f);
        golden("scope.large.dpi1", *one.host);
        ScopeRig paper(1100, 700, 2.0f, 4.6, 1);
        golden("scope.paper", *paper.host);
        return 0;
    }

    // The FFT: a sine's level and place; a band narrower than a bin; nothing in, the floor out.
    VIEW_TEST(testScopeFft, "scope.fft")
    {
        scope::Spectrum s;
        CHECK(s.empty() && std::isnan(s.peakHz(20.0, 2000.0)));
        std::vector<float> x(scope::Spectrum::kSize);
        const double f = 1000.0, rate = 48000.0;
        for (std::size_t i = 0; i < x.size(); ++i)
            x[i] = static_cast<float>(0.5 * std::sin(2.0 * scope::kPi * f * static_cast<double>(i) / rate));
        s.analyse(x.data(), static_cast<int>(x.size()), rate, 0.0f);
        CHECK(!s.empty());
        CHECK(std::fabs(s.peakHz(100.0, 10000.0) - f) <= s.binHz());
        // 0.5 full scale is -6 dB; Hann's scalloping takes at most 1.5 dB off between bins.
        CHECK(s.bandDb(f * 0.98, f * 1.02) <= -6.0 + 0.2 && s.bandDb(f * 0.98, f * 1.02) >= -6.0 - 1.6);
        CHECK(s.bandDb(5000.0, 6000.0) < -60.0);   // far from it, the window's leakage is small
        const float narrow = s.bandDb(1000.0, 1001.0);
        CHECK(narrow > -10.0f);
        // Fewer samples than the transform: zeros before them, no crash.
        s.clear();
        s.analyse(x.data(), 100, rate, 0.0f);
        CHECK(!s.empty());
        // Silence reads the floor.
        std::vector<float> zero(scope::Spectrum::kSize, 0.0f);
        s.clear();
        s.analyse(zero.data(), static_cast<int>(zero.size()), rate, 0.0f);
        CHECK(s.db(10) == scope::Spectrum::kFloorDb);
        // The speed map: a spectrum at a speed fills its column, nothing else.
        scope::Campbell m(10, 8, 0.0, 1000.0, 100.0, 10000.0);
        s.clear();
        s.analyse(x.data(), static_cast<int>(x.size()), rate, 0.0f);
        m.take(450.0, s);
        CHECK(m.filled() == 1 && m.columnOf(450.0) == 4);
        CHECK(std::isfinite(m.cell(4, 3)) && std::isnan(m.cell(3, 3)));
        m.take(2000.0, s);   // outside its speeds: not kept
        CHECK(m.filled() == 1);
        m.clear();
        CHECK(m.filled() == 0 && std::isnan(m.cell(4, 3)));
        return 0;
    }

    // The speed map filled in by the demo's pull through the gears; CLEAR MAP empties it.
    VIEW_TEST(testScopeCampbell, "scope.campbell")
    {
        ScopeRig rig;
        CHECK(rig.ws->campbell().filled() <= 1);
        for (double t = 2.0; t < 6.2; t += 0.04)
            rig.at(t, 3);
        rig.settle();
        CHECK_MSG(rig.ws->campbell().filled() > 30, std::to_string(rig.ws->campbell().filled()));
        golden("scope.campbell", *rig.host);
        // CLEAR MAP: the button at the bar's right.
        rig.host->click(1100.0f - 10.0f - 12.0f - 48.0f, 10.0f + 29.0f);
        rig.settle();
        CHECK(rig.ws->campbell().filled() == 0);
        return 0;
    }

    // At the frame's own stages (its smallest window and a 1600 x 1000 one): a small stage shows the chosen plots, a
    // large one all six; no text leaves its panel or the stage, none overlaps another. Goldens at both densities.
    VIEW_TEST(testScopeFrameStage, "scope.framestage")
    {
        for (const auto& win : { std::pair<int, int>{ 1100, 700 }, std::pair<int, int>{ 1600, 1000 } })
        {
            const funkgui::Rect st = tee::test::u5::frameStage(win.first, win.second);
            CHECK(st.w > 400.0f && st.h > 400.0f);
            const int w = static_cast<int>(st.w), h = static_cast<int>(st.h);
            const std::string tag = win.first == 1100 ? "small" : "large";
            for (const float dpi : { 2.0f, 1.0f })
            {
                ScopeRig rig(w, h, dpi);
                CHECK(rig.ws->compact() == (win.first == 1100));
                std::vector<funkgui::Rect> panels(rig.ws->panels().begin(), rig.ws->panels().end());
                panels.push_back(rig.ws->bar());
                const std::string why = tee::test::u5::textFaults(TEE_DRAW(*rig.host), { 0.0f, 0.0f, st.w, st.h }, panels);
                CHECK_MSG(why.empty(), tag + ": " + why);
                golden("scope.frame." + tag + (dpi == 1.0f ? ".dpi1" : ""), *rig.host);
            }
            // Every choice of plots on the small stage reads too.
            if (win.first == 1100)
            {
                ScopeRig rig(w, h, 1.0f);
                for (int i = 0; i < 6; ++i)
                {
                    rig.ws->choosePlot(i);
                    rig.settle();
                    CHECK(rig.ws->chosenPlots().size() <= 3);
                    std::vector<funkgui::Rect> panels(rig.ws->panels().begin(), rig.ws->panels().end());
                    panels.push_back(rig.ws->bar());
                    const std::string why = tee::test::u5::textFaults(TEE_DRAW(*rig.host), { 0.0f, 0.0f, st.w, st.h }, panels);
                    CHECK_MSG(why.empty(), "with plot " + std::to_string(i) + ": " + why);
                }
            }
        }
        return 0;
    }

    // FREEZE holds every plot: a newer Scope and output are not read; the stage is at rest; again, it reads.
    VIEW_TEST(testScopeFreeze, "scope.freeze")
    {
        ScopeRig rig;
        const double peak = rig.ws->facts().peakPa;
        const int reads = rig.ws->scopeReads();
        // FREEZE: the third button from the right.
        rig.host->click(1100.0f - 10.0f - 12.0f - 96.0f * 2.0f - 16.0f - 48.0f, 10.0f + 29.0f);
        rig.settle();
        CHECK(rig.ws->frozen());
        rig.at(2.5, 6);   // the engine elsewhere in its script
        CHECK(rig.ws->scopeReads() == reads && rig.ws->facts().peakPa == peak);
        CHECK(!rig.ws->moving());
        const std::uint64_t key = rig.ws->drawKey();
        rig.host->tick(30);
        CHECK(rig.ws->drawKey() == key);
        rig.ws->setFrozen(false);
        rig.host->tick(2);
        CHECK(rig.ws->scopeReads() > reads && rig.ws->facts().peakPa != peak);
        return 0;
    }

    // LOG P-V: both axes logarithmic, the loop's straight lines (the polytropes) as they should be.
    VIEW_TEST(testScopeLogPv, "scope.logpv")
    {
        ScopeRig rig;
        rig.host->click(1100.0f - 10.0f - 12.0f - 96.0f - 8.0f - 48.0f, 10.0f + 29.0f);
        rig.settle();
        CHECK(rig.ws->logPv());
        golden("scope.logpv", *rig.host);
        return 0;
    }

    // At rest: a still demo asks for no redraw, and its draw key does not move.
    VIEW_TEST(testScopeRest, "scope.rest")
    {
        ScopeRig rig;
        rig.host->tick(5);
        CHECK(!rig.ws->moving());
        const std::uint64_t key = rig.ws->drawKey();
        rig.host->tick(30);
        CHECK(rig.ws->drawKey() == key);
        // Reading the Scope only while shown: a hidden workspace is not ticked, so a newer copy is not read.
        const int reads = rig.ws->scopeReads();
        rig.demo.engine.advance(0.0);
        CHECK(rig.ws->scopeReads() == reads);
        rig.host->tick(1);
        CHECK(rig.ws->scopeReads() == reads + 1);
        // It is registered.
        bool found = false;
        for (const auto& e : tee::ui::registeredWorkspaces())
            found = found || std::string(e.id) == "scope";
        CHECK(found);
        return 0;
    }

    // Nothing to read: no telemetry, no Scope, no output. Every plot empty with its words, every number a dash.
    struct Nothing final : tee::TelemetrySource, tee::ui::ScopeSource
    {
        int findValue(std::string_view) const override { return -1; }
        double value(int) const override { return 0.0; }
        float outputPeak() const override { return 0.0f; }
        int find(std::string_view) const override { return -1; }
        int read(int, float*, int) override { return 0; }
        std::uint64_t generation() const override { return 0; }
    };

    VIEW_TEST(testScopeAbsent, "scope.absent")
    {
        tee::ui::DemoRig demo;
        Nothing none;
        WorkspaceContext ctx{ demo.doc, none, none, demo.engine, demo.units, demo.selection, demo.app };
        ScopeWorkspace ws(ctx);
        funkgui::HeadlessHost host(ws, 0, 2.0f);
        host.resize(1100, 700);
        ws.place({ 0.0f, 0.0f, 1100.0f, 700.0f });
        host.tick(90);
        CHECK(ws.facts().degrees == 0 && std::isnan(ws.facts().peakPa) && std::isnan(ws.facts().rpm));
        CHECK(ws.spectrum().empty() && ws.campbell().filled() == 0);
        CHECK(!ws.moving());
        golden("scope.absent", host);
        // The demo without the ports: that plot alone says so.
        tee::ui::DemoRig plain(4.6, tee::ui::DemoHooks::of({ "scope", "garage", "tune" }));
        plain.engine.forget("ecu.advance");   // U1's demo has it now (the lead's ask); this case wants it absent
        WorkspaceContext pctx{ plain.doc, plain.engine, plain.engine, plain.engine, plain.units, plain.selection, plain.app };
        ScopeWorkspace pws(pctx);
        funkgui::HeadlessHost phost(pws, 0, 1.0f);
        phost.resize(1100, 700);
        pws.place({ 0.0f, 0.0f, 1100.0f, 700.0f });
        phost.tick(90);
        CHECK(pws.facts().degrees == 720 && std::isnan(pws.facts().sparkDeg));
        return 0;
    }

    // Pictures, no checks (labelled nightly by its name's ".pictures": the soak tier makes them at every push, the
    // default run leaves them out, 01-rules.md section 3).
    VIEW_TEST(testScopePictures, "scope.pictures")
    {
        {
            // FREEZE held while the engine went on.
            ScopeRig rig;
            rig.ws->setFrozen(true);
            rig.settle();
            rig.at(2.5, 6);
            picture("scope.frozen", *rig.host);
        }
        {
            // The small stage after every plot chosen in turn.
            const funkgui::Rect st = tee::test::u5::frameStage(1100, 700);
            ScopeRig rig(static_cast<int>(st.w), static_cast<int>(st.h), 1.0f);
            for (int i = 0; i < 6; ++i)
            {
                rig.ws->choosePlot(i);
                rig.settle();
            }
            picture("scope.frame.small.others", *rig.host);
        }
        {
            // The demo without the ports.
            tee::ui::DemoRig plain(4.6, tee::ui::DemoHooks::of({ "scope", "garage", "tune" }));
            plain.engine.forget("ecu.advance");
            WorkspaceContext pctx{ plain.doc, plain.engine, plain.engine, plain.engine, plain.units, plain.selection, plain.app };
            ScopeWorkspace pws(pctx);
            funkgui::HeadlessHost phost(pws, 0, 1.0f);
            phost.resize(1100, 700);
            pws.place({ 0.0f, 0.0f, 1100.0f, 700.0f });
            phost.tick(90);
            picture("scope.noports.dpi1", phost);
        }
        return 0;
    }
}
