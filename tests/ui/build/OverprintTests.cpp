// tests/ui/build/OverprintTests.cpp: no word over another on EXHAUST and AIR, on the shipped builds where one was (VER-G's
// T4, T5 and T14, docs/handoffs/ver-g.md section 10), at every size of the stage and wherever the two compressors work.
//
//   ui.build.overprint.exhaust   TURBINES and CONVERTER or HIGH-FLOW, over one lane
//   ui.build.overprint.air       the operating points' names on the compressor's map
//   ui.build.overprint.small     every word of AIR in a window of its own, from its smallest (640 x 440) up
//   ui.build.overprint.near      that they stay by their points, with the simulator running: a quick form, some 5 s
//   ui.build.overprint.near.pictures   the same, 24 s of three drives. Nightly (its name's ending is what CMake goes by)
//   ui.build.overprint.steady    and that they keep their places while the points slide past each other
//
// Its rule: a glyph's ink is its quad less the seven texels of padding the atlas gives it a side; two glyphs share at most a
// texel each, both ways at once.
#include "build/BuildKit.h"

#include "app/Demo.h"
#include "app/Detached.h"
#include "app/Look.h"
#include "app/Workspace.h"
#include "tee/EnginePlayer.h"
#include "views/air/AirWorkspace.h"
#include "views/exhaust/ExhaustWorkspace.h"

#include <funkgui/canvas/Prim.h>
#include <funkgui/text/FontAtlasSdf.h>

#include <algorithm>
#include <cmath>
#include <memory>
#include <set>
#include <string>
#include <vector>

namespace
{
    using tee::test::build::Rig;

    struct Glyph
    {
        float x0, y0, x1, y1, texel;
    };
    std::vector<Glyph> inkOf(const funkgui::PrimList& frame)
    {
        std::vector<Glyph> out;
        for (const funkgui::Prim& p : frame.prims)
        {
            if (static_cast<int>(p.d2[2] + 0.5f) != static_cast<int>(funkgui::PrimKind::text))
                continue;
            const float texel = (p.x1 - p.x0) / ((p.e0[0] - p.d0[0]) * funkgui::FontAtlasSdf::kAtlasW), pad = 7.0f * texel;
            out.push_back({ p.x0 + pad, p.y0 + pad, p.x1 - pad, p.y1 - pad, texel });
        }
        // (a check that sees no glyph, or none with any ink in it, would pass on anything)
        const auto seen = std::count_if(out.begin(), out.end(), [](const Glyph& g) { return g.x1 - g.x0 > 1.0f && g.y1 - g.y0 > 3.0f; });
        CHECK_MSG(seen >= 100, std::to_string(seen) + " glyphs with ink, of " + std::to_string(out.size()));
        return out;
    }
    // The most ink over ink, px, less what two edges may share (0 or less: none); where.
    float mostOver(const std::vector<Glyph>& glyphs, std::string& where)
    {
        float most = -1.0f;
        for (std::size_t i = 0; i < glyphs.size(); ++i)
            for (std::size_t j = i + 1; j < glyphs.size(); ++j)
            {
                const Glyph &a = glyphs[i], &b = glyphs[j];
                const float over = std::min(std::min(a.x1, b.x1) - std::max(a.x0, b.x0), std::min(a.y1, b.y1) - std::max(a.y0, b.y0)) - a.texel - b.texel;
                if (over > most)
                {
                    most = over;
                    where = std::to_string(over) + " px at " + std::to_string(static_cast<int>(a.x0)) + ", " + std::to_string(static_cast<int>(a.y0));
                }
            }
        return most;
    }

    // The most glyphs in a row on the map's flow axis with under 4 px of ground between each two: a number's four, or several numbers
    // read as one, though no ink meets ("0.000.050.10"). In a window `h` high; 0: no axis there.
    int flowRun(std::vector<Glyph> glyphs, int h)
    {
        const float y = static_cast<float>(h) - 50.0f;   // the numbers' top (the plot ends 54 px over the window's foot)
        glyphs.erase(std::remove_if(glyphs.begin(), glyphs.end(), [&](const Glyph& g) { return g.y1 < y + 3.0f || g.y0 > y + 9.0f || g.x0 > 262.0f; }), glyphs.end());
        std::sort(glyphs.begin(), glyphs.end(), [](const Glyph& a, const Glyph& b) { return a.x0 < b.x0; });
        int most = 0, run = 0;
        for (std::size_t i = 0; i < glyphs.size(); ++i)
        {
            run = i > 0 && glyphs[i].x0 - glyphs[i - 1].x1 < 4.0f ? run + 1 : 1;
            most = std::max(most, run);
        }
        return most;
    }

    // The operating points' names, which follow their dots in the list: the most of a name's ink over a dot, px (-1: none).
    float mostOnDots(const funkgui::PrimList& frame)
    {
        float most = -1.0f;
        const auto kind = [](const funkgui::Prim& p) { return static_cast<funkgui::PrimKind>(static_cast<int>(p.d2[2] + 0.5f)); };
        for (std::size_t i = 0; i < frame.prims.size(); ++i)
        {
            const funkgui::Prim& d = frame.prims[i];
            const float r = 0.5f * (d.x1 - d.x0);   // (its antialiased edge in it, some 1.5 px)
            if (kind(d) != funkgui::PrimKind::rrect || std::fabs(r - 0.5f * (d.y1 - d.y0)) > 0.1f || r < 5.0f || r > 9.0f)
                continue;
            for (std::size_t k = i + 1; k < std::min(i + 5, frame.prims.size()); ++k)
                if (const funkgui::Prim& t = frame.prims[k]; kind(t) == funkgui::PrimKind::text)
                {
                    const float pad = 7.0f * (t.x1 - t.x0) / ((t.e0[0] - t.d0[0]) * funkgui::FontAtlasSdf::kAtlasW);
                    most = std::max(most, std::min(std::min(d.x1 - 2.5f, t.x1 - pad) - std::max(d.x0 + 2.5f, t.x0 + pad),
                                                   std::min(d.y1 - 2.5f, t.y1 - pad) - std::max(d.y0 + 2.5f, t.y0 + pad)));
                }
        }
        return most;
    }

    // A stage over the rig's build, its telemetry held where a case sets it.
    struct Stage
    {
        tee::ui::DemoEngine engine;
        tee::ui::Selection selection;
        tee::AppServices app;
        tee::ui::WorkspaceContext ctx;
        std::unique_ptr<tee::ui::Workspace> ws;
        std::unique_ptr<funkgui::HeadlessHost> host;
        Stage(Rig& rig, std::unique_ptr<tee::ui::Workspace> (*make)(tee::ui::WorkspaceContext&))
            : engine(rig.doc.get(), false), ctx{ *rig.doc, engine, engine, engine, rig.units, selection, app }
        {
            engine.setTime(4.6);
            engine.hold(true);
            ws = make(ctx);
            host = std::make_unique<funkgui::HeadlessHost>(*ws, 0, 1.0f);
        }
        void size(int w, int h)
        {
            host->resize(w, h);
            ws->place({ 0.0f, 0.0f, static_cast<float>(w), static_cast<float>(h) });
            host->tick(2);
        }
        std::vector<Glyph> ink() { return inkOf(TEE_DRAW(*host)); }
    };

    bool load(Rig& rig, const std::string& file)
    {
        std::vector<std::string> warnings;
        std::string error;
        const bool ok = rig.build->loadFile(std::filesystem::path(TEE_UI_BUILDS_DIR) / file, tee::BuildPart::Whole, warnings, error);
        CHECK_MSG(ok, file + ": " + error);
        return ok;
    }

    BUILD_TEST(testOverprintExhaust, "build.overprint.exhaust")
    {
        for (const char* file : { "archetypes/straight-six-twin-turbo-30.json", "archetypes/flat-plane-v8-39-twin-turbo.json" })
        {
            if (!load(rig, file))
                continue;
            Stage stage(rig, tee::ui::makeExhaustWorkspace);
            for (const int h : { 520, 700 })
                for (int w = 640; w <= 1700; w += 20)
                {
                    stage.size(w, h);
                    std::string where;
                    CHECK_MSG(mostOver(stage.ink(), where) <= 0.0f, std::string(file) + " at " + std::to_string(w) + " x " + std::to_string(h) + ": " + where);
                }
        }
        return 0;
    }

    BUILD_TEST(testOverprintAir, "build.overprint.air")
    {
        for (const char* file : { "archetypes/twin-turbo-hot-vee-v8-40.json", "archetypes/rotary-twin-13.json" })
        {
            if (!load(rig, file))
                continue;
            Stage stage(rig, tee::ui::makeAirWorkspace);
            for (const auto& [w, h] : { std::pair{ 700, 560 }, std::pair{ 1100, 700 }, std::pair{ 1500, 960 } })
            {
                stage.size(w, h);
                const auto at = [&](double f1, double r1, double f2, double r2) {
                    stage.engine.set("boost.flow[0]", f1);
                    stage.engine.set("boost.ratio[0]", r1);
                    stage.engine.set("boost.flow[1]", f2);
                    stage.engine.set("boost.ratio[1]", r2);
                    stage.host->tick(1);
                    std::string where;
                    CHECK_MSG(mostOver(stage.ink(), where) <= 0.0f, std::string(file) + " at " + std::to_string(w) + " x " + std::to_string(h) + ", working at "
                                                                        + std::to_string(f1) + " kg/s, " + std::to_string(r1) + ": " + where);
                    const float onDot = mostOnDots(TEE_DRAW(*stage.host));
                    CHECK_MSG(onDot <= 0.5f, std::string(file) + ", working at " + std::to_string(f1) + " kg/s, " + std::to_string(r1) + ": a name "
                                                 + std::to_string(onDot) + " px over a dot");
                };
                // a point off the card has no name on it, and the other keeps its own
                at(0.04, 1.5, 0.06, 1.5);
                const std::size_t both = stage.ink().size();
                at(0.04, 1.5, 0.04, 9.0);
                CHECK_MSG(stage.ink().size() == both - 1, std::to_string(stage.ink().size()) + " glyphs of " + std::to_string(both));
                // over the whole map: the second at the first's place, beside it, and far from it
                for (double f = 0.0; f <= 0.36; f += 0.02)
                    for (double r = 1.0; r <= 3.6; r += 0.2)
                    {
                        at(f, r, f, r);
                        at(f, r, f - 0.007, r);
                        at(f, r, f, r + 0.06);
                        at(f, r, 0.1, 1.5);
                    }
            }
        }
        return 0;
    }

    // Two compressors at full throttle trade places several times a second (seen in the running simulator): each name steps
    // aside once, not at every passing.
    BUILD_TEST(testOverprintSteady, "build.overprint.steady")
    {
        if (!load(rig, "archetypes/twin-turbo-hot-vee-v8-40.json"))
            return 0;
        // sliding past each other along the flow, then along the ratio; then apart and only trembling
        for (const char* way : { "side by side", "one over the other", "apart" })
        {
            const bool level = way[0] == 's', apart = way[0] == 'a';
            Stage stage(rig, tee::ui::makeAirWorkspace);
            stage.size(1100, 700);
            float was[2][2]{};
            int moves[2]{}, seen = 0;
            for (int i = 0; i < 240; ++i)
            {
                const double slide = std::cos(0.13 * i);   // (apart at first)
                stage.engine.set("boost.flow[0]", 0.15);
                stage.engine.set("boost.ratio[0]", 1.9);
                stage.engine.set("boost.flow[1]", 0.15 + (level ? 0.020 * slide : apart ? 0.05 + 0.001 * slide : 0.0));
                stage.engine.set("boost.ratio[1]", 1.9 + (level || apart ? 0.0 : 0.25 * slide));
                stage.host->tick(1);
                // in the list: the two dots, then the names "2" and "1"
                const auto& prims = TEE_DRAW(*stage.host).prims;
                const auto text = [&](std::size_t k) { return static_cast<int>(prims[k].d2[2] + 0.5f) == static_cast<int>(funkgui::PrimKind::text); };
                const auto dot = [&](std::size_t k) {
                    const float w = prims[k].x1 - prims[k].x0;
                    return !text(k) && std::fabs(w - (prims[k].y1 - prims[k].y0)) < 0.1f && w > 10.0f && w < 18.0f;
                };
                for (std::size_t k = 0; k + 3 < prims.size(); ++k)
                    if (dot(k) && dot(k + 1) && text(k + 2) && text(k + 3))
                    {
                        for (std::size_t n = 0; n < 2; ++n)
                        {
                            const funkgui::Prim &d = prims[k + n], &t = prims[k + 3 - n];
                            const float at[2] = { t.x0 - d.x0, t.y0 - d.y0 };
                            if (seen > 0 && (std::fabs(at[0] - was[n][0]) > 1.5f || std::fabs(at[1] - was[n][1]) > 1.5f))
                                ++moves[n];
                            was[n][0] = at[0];
                            was[n][1] = at[1];
                        }
                        ++seen;
                        break;
                    }
            }
            const int most = apart ? 0 : 1;
            CHECK_MSG(seen == 240, std::string(way) + ": the names seen in " + std::to_string(seen) + " frames of 240");
            CHECK_MSG(moves[0] <= most && moves[1] <= most, std::string(way) + ": moved " + std::to_string(moves[0]) + " and " + std::to_string(moves[1]) + " times");
        }
        return 0;
    }

    // The page's telemetry and Scope, read out of the running simulator.
    struct Running final : tee::TelemetrySource, tee::ui::ScopeSource
    {
        std::unique_ptr<tee::EnginePlayer> player;
        bool sketch = false;   // no map in the Scope: the page draws its own, a smaller one here, that a point may run off
        mutable std::vector<std::string> names;
        double get(const std::string& path) const
        {
            double v = std::nan("");
            std::string error;
            return player->read(path, v, error) ? v : std::nan("");
        }
        int handle(const std::string& path) const
        {
            double v = 0.0;
            std::string error;
            if (!player->read(path, v, error))
                return -1;
            const auto it = std::find(names.begin(), names.end(), path);
            if (it != names.end())
                return static_cast<int>(it - names.begin());
            names.push_back(path);
            return static_cast<int>(names.size()) - 1;
        }
        int findValue(std::string_view name) const override { return handle("tel." + std::string(name)); }
        double value(int h) const override { return h < 0 ? 0.0 : get(names[static_cast<std::size_t>(h)]); }
        float outputPeak() const override { return 0.0f; }
        // (the compressor's map alone, not its trail: an array is read a number at a time here)
        int find(std::string_view name) const override
        {
            const std::string at = "scope." + std::string(name);
            if (sketch)
                return -1;
            if (name.find("boostMapRev") == 0)
                return handle(at);
            if (name.find("boostLine") != 0 && name.find("boostContour") != 0)
                return -1;
            const int rows = handle(at + "[0][0]");   // (a line's or a contour's sixteen points; else one number each)
            return rows >= 0 ? rows : handle(at + "[0]");
        }
        int read(int h, float* out, int max) override
        {
            std::string at = names[static_cast<std::size_t>(h)];
            if (at.back() != ']')
            {
                out[0] = static_cast<float>(get(at));
                return 1;
            }
            const bool rows = at.size() > 6 && at.compare(at.size() - 6, 6, "[0][0]") == 0;
            at.resize(at.size() - (rows ? 5 : 2));
            for (int i = 0; i < max; ++i)
                out[i] = static_cast<float>(get(at + (rows ? std::to_string(i / 16) + "][" + std::to_string(i % 16) : std::to_string(i)) + "]"));
            return max;
        }
        std::uint64_t generation() const override { return 1; }
    };

    // AIR in a window of its own, narrow and low: no word meets another, on the page's sketch of the map (the longer words),
    // and the map still says what it is.
    BUILD_TEST(testOverprintSmall, "build.overprint.small")
    {
        for (const char* file : { "archetypes/twin-turbo-hot-vee-v8-40.json", "archetypes/inline-five-turbo-rally.json", "archetypes/tractor-15-inline-six.json",
                                  "archetypes/supercharged-v8-62.json", "archetypes/v12-65.json" })
        {
            if (!load(rig, file))
                continue;
            Stage stage(rig, tee::ui::makeAirWorkspace);
            tee::ui::DetachedWorkspace window(tee::ui::makeAirWorkspace(stage.ctx));
            funkgui::HeadlessHost host(window, 0, 1.0f);
            std::set<std::string> met, unnamed;
            const funkgui::Col ink = tee::ui::look::Palette::of(funkgui::Theme::byIndex(0)).warning;
            const std::uint32_t amber = ink.r | static_cast<std::uint32_t>(ink.g) << 8 | static_cast<std::uint32_t>(ink.b) << 16 | static_cast<std::uint32_t>(ink.a) << 24;
            const bool map = std::string(file).find("supercharged") == std::string::npos && std::string(file).find("v12") == std::string::npos;
            std::string first;
            bool warned = false;
            const auto look = [&](int w, int h) {
                host.resize(w, h);
                host.tick(2);
                std::string where;
                const funkgui::PrimList& frame = TEE_DRAW(host);
                // (nor is a word lost for it: SURGE, five letters of amber, stands on every map)
                if (map && !warned && std::count_if(frame.prims.begin(), frame.prims.end(), [&](const funkgui::Prim& t) {
                        return static_cast<int>(t.d2[2] + 0.5f) == static_cast<int>(funkgui::PrimKind::text) && t.c0 == amber;
                    }) < 5)
                    unnamed.insert(std::to_string(w) + "x" + std::to_string(h));
                if (mostOver(inkOf(frame), where) > 0.0f && met.insert(std::to_string(w) + "x" + std::to_string(h)).second && first.empty())
                    first = std::to_string(w) + " x " + std::to_string(h) + ": " + where;
            };
            // no operating point yet; two; and with every warning of a mismatched charge system, a line each off the map's height
            for (const char* with : { "nothing", "points", "warnings" })
            {
                if (with[0] == 'p')
                    for (const auto& [name, v] : { std::pair{ "boost.flow[0]", 0.15 }, std::pair{ "boost.ratio[0]", 1.9 }, std::pair{ "boost.flow[1]", 0.13 }, std::pair{ "boost.ratio[1]", 1.8 } })
                        stage.engine.set(name, v);
                if (with[0] == 'w')
                {
                    stage.engine.set("boost.mismatch", 159.0);
                    warned = true;
                }
                for (int w = 640; w <= 1300; w += 110)
                    for (const int h : { 440, 470, 520, 600, 700 })
                        look(w, h);
            }
            CHECK_MSG(met.empty(), std::string(file) + ": words meet at " + std::to_string(met.size()) + " sizes, first " + first);
            CHECK_MSG(unnamed.empty(), std::string(file) + ": no SURGE at " + std::to_string(unnamed.size()) + " sizes, first " + (unnamed.empty() ? "" : *unnamed.begin()));
        }
        // and on the simulator's map, whose flow is in finer steps
        if (load(rig, "archetypes/twin-turbo-hot-vee-v8-40.json"))
        {
            Running run;
            std::string error, warnings, where;
            run.player = tee::EnginePlayer::create(rig.sim, 48000.0, error);
            tee::EngineBuild b;
            const bool ok = run.player && tee::parseBuild(*run.player, rig.build->save(), "doc", b, error, warnings, false);
            CHECK_MSG(ok, error);
            if (!ok)
                return 0;
            tee::applyBuild(*run.player, b);
            run.player->controls().scopeOn = 1;
            std::vector<float> l(800), r(800);
            for (int i = 0; i < 30; ++i)
                run.player->process(l.data(), r.data(), 800);
            CHECK(run.find("boostMapRev") >= 0 && run.get("scope.boostMapRev") > 0.0);
            tee::ui::Selection selection;
            tee::AppServices app;
            tee::ui::DemoEngine dyno(rig.doc.get(), false);
            tee::ui::WorkspaceContext ctx{ *rig.doc, run, run, dyno, rig.units, selection, app };
            tee::ui::DetachedWorkspace window(tee::ui::makeAirWorkspace(ctx));
            funkgui::HeadlessHost host(window, 0, 1.0f);
            for (const auto& [w, h] : { std::pair{ 640, 440 }, std::pair{ 640, 560 }, std::pair{ 640, 700 }, std::pair{ 700, 600 }, std::pair{ 1000, 440 } })
            {
                host.resize(w, h);
                host.tick(2);
                const std::vector<Glyph> ink = inkOf(TEE_DRAW(host));
                CHECK_MSG(mostOver(ink, where) <= 0.0f, "the simulator's map at " + std::to_string(w) + " x " + std::to_string(h) + ": " + where);
                if (w == 640)
                    CHECK_MSG(flowRun(ink, h) == 4, "the flow's numbers at " + std::to_string(h) + " high: " + std::to_string(flowRun(ink, h)) + " signs in one run");
            }
        }
        return 0;
    }

    // The running simulator into the page: each name within 20 px of its point, always there while its point is on the map, and
    // seldom moved. (A name once driven far out stayed there, 125 px off, on the page's own map: VER-F.)
    struct Drive
    {
        const char* file;
        bool sketch;
        int frames;   // at 60 a second: started, from 150 on full throttle with the speed held rising, from 990 let go, then blips
    };
    void near(Rig& rig, const std::vector<Drive>& drives)
    {
        for (const auto& [file, sketch, frames] : drives)
        {
            if (!load(rig, file))
                continue;
            Running run;
            run.sketch = sketch;
            std::string error, warnings;
            run.player = tee::EnginePlayer::create(rig.sim, 48000.0, error);
            CHECK_MSG(run.player != nullptr, error);
            tee::EngineBuild b;
            if (!run.player || !tee::parseBuild(*run.player, rig.build->save(), "doc", b, error, warnings, false))
            {
                CHECK_MSG(false, error);
                continue;
            }
            tee::applyBuild(*run.player, b);
            tee::ui::Selection selection;
            tee::AppServices app;
            tee::ui::DemoEngine dyno(rig.doc.get(), false);
            tee::ui::WorkspaceContext ctx{ *rig.doc, run, run, dyno, rig.units, selection, app };
            const std::unique_ptr<tee::ui::Workspace> ws = tee::ui::makeAirWorkspace(ctx);
            funkgui::HeadlessHost host(*ws, 0, 1.0f);
            host.resize(1100, 700);
            ws->place({ 0.0f, 0.0f, 1100.0f, 700.0f });
            std::vector<float> l(800), r(800);
            int moves[2]{}, seen = 0, nameless = 0;
            float worst = 0.0f, was[2][2]{};
            for (int i = 0; i < frames; ++i)
            {
                auto& u = run.player->controls();
                u.scopeOn = 1;
                u.ignition = i < 90 ? tee::EnginePlayer::kIgnitionStart : tee::EnginePlayer::kIgnitionOn;
                const bool pull = i >= 150 && i < 990, blip = i >= 1080 && i % 60 < 25;
                u.throttle = pull || blip ? 1.0f : 0.0f;
                u.holdSpeed = pull ? static_cast<float>((1500.0 + 7500.0 * (i - 150) / 840.0) / 9.5493) : 0.0f;
                run.player->process(l.data(), r.data(), 800);
                if (i < 150)
                    continue;
                host.tick(1);
                const auto& prims = TEE_DRAW(host).prims;
                const auto text = [&](std::size_t k) { return static_cast<int>(prims[k].d2[2] + 0.5f) == static_cast<int>(funkgui::PrimKind::text); };
                const auto dot = [&](std::size_t k) {
                    const float w = prims[k].x1 - prims[k].x0;
                    return !text(k) && std::fabs(w - (prims[k].y1 - prims[k].y0)) < 0.1f && w > 10.0f && w < 18.0f;
                };
                bool found = false;
                for (std::size_t k = 0; k + 3 < prims.size() && !found; ++k)
                    if (dot(k) && dot(k + 1) && text(k + 2) && text(k + 3))
                    {
                        found = true;
                        for (std::size_t n = 0; n < 2; ++n)
                        {
                            const funkgui::Prim &d = prims[k + n], &t = prims[k + 3 - n];
                            const float dx = 0.5f * (t.x0 + t.x1 - d.x0 - d.x1), dy = 0.5f * (t.y0 + t.y1 - d.y0 - d.y1), away = std::hypot(dx, dy);
                            worst = std::max(worst, away);
                            if (seen > 0 && (std::fabs(dx - was[n][0]) > 1.5f || std::fabs(dy - was[n][1]) > 1.5f))
                                ++moves[n];
                            was[n][0] = dx;
                            was[n][1] = dy;
                        }
                        ++seen;
                    }
                // (air pushed back through a compressor is off the map, to its left)
                nameless += !found && run.get("tel.boost.flow[0]") >= 0.0 && run.get("tel.boost.flow[1]") >= 0.0;
            }
            const std::string at = std::string(file) + (sketch ? ", the page's own map: " : ": ");
            CHECK_MSG(worst <= 20.0f, at + "a name " + std::to_string(worst) + " px from its point");
            CHECK_MSG(seen > (frames - 150) / 4, at + "both names in " + std::to_string(seen) + " frames only");
            if (!sketch)
                CHECK_MSG(nameless == 0, at + std::to_string(nameless) + " frames with a point on the map and no name");
            CHECK_MSG(moves[0] + moves[1] <= 100, at + "moved " + std::to_string(moves[0]) + " and " + std::to_string(moves[1]) + " times");
        }
    }

    BUILD_TEST(testOverprintNear, "build.overprint.near")
    {
        near(rig, { { "archetypes/twin-turbo-hot-vee-v8-40.json", false, 450 }, { "archetypes/rotary-twin-13.json", true, 450 } });
        return 0;
    }

    BUILD_TEST(testOverprintNearNightly, "build.overprint.near.pictures")
    {
        near(rig, { { "archetypes/flat-plane-v8-39-twin-turbo.json", false, 1440 }, { "archetypes/rotary-twin-13.json", false, 1440 },
                    { "archetypes/rotary-twin-13.json", true, 1440 } });
        return 0;
    }
}
