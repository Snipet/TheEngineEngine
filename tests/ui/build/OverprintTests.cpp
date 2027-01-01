// tests/ui/build/OverprintTests.cpp: no word over another on EXHAUST and AIR, on the shipped builds where one was (VER-G's
// T4, T5 and T14, docs/handoffs/ver-g.md section 10), at every size of the stage and wherever the two compressors work.
//
//   ui.build.overprint.exhaust   TURBINES and CONVERTER or HIGH-FLOW, over one lane
//   ui.build.overprint.air       the operating points' names on the compressor's map
//   ui.build.overprint.small     every word of AIR in a window of its own, from its smallest (640 x 440) up
//   ui.build.overprint.near      that they stay by their points, with the simulator running: a quick form, some 5 s
//   ui.build.overprint.named     that each has a name wherever its point is on the map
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
#include <funkgui/text/FontService.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <memory>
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

    // What a frame says, its spaces left out, in the order it is drawn: each glyph read back by its place in the atlas.
    std::string said(const funkgui::PrimList& frame)
    {
        using At = std::array<float, 4>;   // both its corners there: a glyph cut by a clip is none of them, and reads '?'
        static const std::map<At, char> letters = [] {
            std::map<At, char> out;
            funkgui::Canvas c(funkgui::FontService::get().atlas());
            funkgui::FrameInfo info;
            info.logicalW = 100;
            info.logicalH = 100;
            for (char ch = '!'; ch <= '~'; ++ch)
            {
                c.begin(info);
                c.text(std::string(1, ch).c_str(), 20.0f, 20.0f, tee::ui::look::kCaps, funkgui::Col{ 255, 255, 255, 255 });
                for (const funkgui::Prim& p : c.end().prims)
                    out[{ p.d0[0], p.d0[1], p.e0[0], p.e0[1] }] = ch;
            }
            return out;
        }();
        std::string out;
        for (const funkgui::Prim& p : frame.prims)
            if (static_cast<int>(p.d2[2] + 0.5f) == static_cast<int>(funkgui::PrimKind::text))
            {
                const auto it = letters.find({ p.d0[0], p.d0[1], p.e0[0], p.e0[1] });
                out += it == letters.end() ? '?' : it->second;
            }
        return out;
    }
    // The first of the words that must be there and is not ("": all are).
    std::string missing(const std::string& text, const std::vector<std::string>& words)
    {
        for (const std::string& w : words)
            if (text.find(w) == std::string::npos)
                return w;
        return {};
    }
    // The map's own numbers a frame lacks ("": none): the ratio's on its axis, then, between "kg/s" and SURGE as they are drawn,
    // the efficiency and the speed lines' (three or more in thousands).
    std::string unnumbered(const std::string& text)
    {
        const std::size_t unit = text.rfind("kg/s"), surge = text.find("SURGE", unit);
        if (unit == std::string::npos || surge == std::string::npos)
            return "kg/s before SURGE";
        const std::string on = text.substr(unit + 4, surge - unit - 4), axis = text.substr(unit - std::min<std::size_t>(unit, 40), std::min<std::size_t>(unit, 40));
        return axis.find("1.00") == std::string::npos || axis.find("2.00") == std::string::npos ? "ratio's numbers"
             : on.find('%') == std::string::npos ? "efficiency on the map"
             : std::count(on.begin(), on.end(), 'k') < 3 ? "three speed lines' numbers" : "";
    }
    // The most any glyph under the cards' top stands out of the card it is on, or of the window, px (0 or less: none).
    float offCard(const funkgui::PrimList& frame, float w)
    {
        std::vector<const funkgui::Prim*> cards;
        float top = 1e9f;
        for (const funkgui::Prim& p : frame.prims)
            if (static_cast<int>(p.d2[2] + 0.5f) == static_cast<int>(funkgui::PrimKind::rrect) && p.x1 - p.x0 > 200.0f && p.x1 - p.x0 < w - 200.0f && p.y1 - p.y0 > 24.0f)
            {
                cards.push_back(&p);
                top = std::min(top, p.y0);
            }
        CHECK_MSG(cards.size() == 2, std::to_string(cards.size()) + " cards seen");
        float most = -1.0f;
        for (const Glyph& g : inkOf(frame))
        {
            if (g.y0 < top)
                continue;
            float out = 1e9f;
            for (const funkgui::Prim* p : cards)
                out = std::min(out, std::max({ p->x0 - g.x0, g.x1 - p->x1, p->y0 - g.y0, g.y1 - p->y1 }));
            most = std::max(most, out);
        }
        return most;
    }

    // The most of a glyph's ink over the cards that an upright bar drawn after it (the blow-off valve's stub) covers, px (-1: none).
    float mostCovered(const funkgui::PrimList& frame)
    {
        float most = -1.0f;
        const auto is = [](const funkgui::Prim& p, funkgui::PrimKind k) { return static_cast<int>(p.d2[2] + 0.5f) == static_cast<int>(k); };
        for (std::size_t i = 0; i < frame.prims.size(); ++i)
        {
            const funkgui::Prim& b = frame.prims[i];
            if (!is(b, funkgui::PrimKind::segment) || b.x1 - b.x0 > 14.0f || b.y1 - b.y0 < 30.0f)
                continue;
            for (std::size_t j = 0; j < i; ++j)
                if (const funkgui::Prim& t = frame.prims[j]; is(t, funkgui::PrimKind::text))
                {
                    const float pad = 7.0f * (t.x1 - t.x0) / ((t.e0[0] - t.d0[0]) * funkgui::FontAtlasSdf::kAtlasW);
                    most = std::max(most, std::min(std::min(b.x1 - 1.0f, t.x1 - pad) - std::max(b.x0 + 1.0f, t.x0 + pad), std::min(b.y1, t.y1 - pad) - std::max(b.y0, t.y0 + pad)));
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
                    const std::string text = said(TEE_DRAW(*stage.host)), lost = missing(text, { "TURBINES", text.find("CONVERTER") == std::string::npos ? "HIGH-FLOW" : "CONVERTER" });
                    CHECK_MSG(lost.empty(), std::string(file) + " at " + std::to_string(w) + " x " + std::to_string(h) + ": no " + lost);
                }
        }
        return 0;
    }

    BUILD_TEST(testOverprintAir, "build.overprint.air")
    {
        int looks = 0;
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
                    // (read back now and then: it costs more than the drawing)
                    const std::string lost = looks++ % 32 == 0 ? missing(said(TEE_DRAW(*stage.host)), { "COMPRESSORMAP", "SURGE", "CHOKE", "kg/s", "TURBO2" }) : "";
                    CHECK_MSG(lost.empty(), std::string(file) + " at " + std::to_string(w) + " x " + std::to_string(h) + ": no " + lost);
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

    // What is wrong with a low AIR's frame, w px wide; "": nothing. `cards`: no word off its card; `map`: a compressor map is on it.
    std::string lowFault(const funkgui::PrimList& frame, float w, bool cards, bool map)
    {
        std::string where;
        if (mostOver(inkOf(frame), where) > 0.0f)
            return "words meet, " + where;
        if (const float out = offCard(frame, w); out > 0.0f && cards)
            return "a word " + std::to_string(out) + " px off its card";
        if (const float covered = mostCovered(frame); covered > 1.5f)
            return "a bar over " + std::to_string(covered) + " px of a word";
        // (a word cut by the map's clip is one the atlas does not have)
        const std::string text = said(frame);
        if (text.find('?') != std::string::npos)
            return "a sign cut, after " + text.substr(0, text.find('?')).substr(text.find('?') > 12 ? text.find('?') - 12 : 0);
        // (thinned or not, the ratio's axis is numbered from 1)
        if (const std::size_t unit = text.rfind("0kg/s"); map && unit != std::string::npos && unit < text.find("SURGE")
                                                              && text.substr(unit - std::min<std::size_t>(unit, 40), 40).find("1.00") == std::string::npos)
            return "no 1.00 on the ratio's axis";
        return {};
    }

    // AIR in a window of its own at EVERY height from the least to where all its warnings have room, with none of them to all: the
    // warnings give way, not the cards (AirWorkspace.cpp, kCardsLeast: a pixel less of it fails here).
    BUILD_TEST(testOverprintHeights, "build.overprint.heights")
    {
        const std::pair<const char*, bool> builds[] = { { "archetypes/twin-turbo-hot-vee-v8-40.json", true }, { "archetypes/inline-five-turbo-rally.json", true }, { "archetypes/tractor-15-inline-six.json", true },
                                                        { "archetypes/supercharged-v8-62.json", false }, { "archetypes/v12-65.json", false } };
        for (const auto& [file, map] : builds)
        {
            if (!load(rig, file))
                continue;
            Stage stage(rig, tee::ui::makeAirWorkspace);
            tee::ui::DetachedWorkspace window(tee::ui::makeAirWorkspace(stage.ctx));
            funkgui::HeadlessHost host(window, 0, 1.0f);
            for (const auto& [name, v] : { std::pair{ "boost.flow[0]", 0.15 }, std::pair{ "boost.ratio[0]", 1.9 }, std::pair{ "boost.efficiency[0]", 0.71 }, std::pair{ "boost.shaftSpeed[0]", 10e3 } })
                stage.engine.set(name, v);
            for (const int bits : { 0, 1, 3, 7, 15, 31, 159 })
            {
                stage.engine.set("boost.mismatch", bits);
                std::string first;
                int bad = 0;
                for (const double flags : { 0.0, 1.0 })
                {
                    // (SURGING is a line more in the numbers: with no warning, some and all)
                    if (flags > 0.0 && bits != 0 && bits != 7 && bits < 159)
                        continue;
                    stage.engine.set("boost.flags", flags);
                    for (const int w : { 640, 1290 })
                        for (int h = 440; h <= 599; ++h)
                        {
                            host.resize(w, h);
                            host.tick(2);
                            const std::string what = lowFault(TEE_DRAW(host), static_cast<float>(w), true, map);
                            if (!what.empty() && ++bad == 1)
                                first = std::to_string(w) + " x " + std::to_string(h) + (flags > 0.0 ? ", surging: " : ": ") + what;
                        }
                }
                CHECK_MSG(bad == 0, std::string(file) + ", warnings " + std::to_string(bits) + ": at " + std::to_string(bad) + " sizes, first " + first);
            }
        }
        return 0;
    }

    // AIR in a window of its own, narrow and low: no word meets another, on the page's sketch of the map (the longer words),
    // and the map still says what it is.
    BUILD_TEST(testOverprintSmall, "build.overprint.small")
    {
        // each build, and what must be there by name whatever the size, once the engine runs
        const std::vector<std::string> onMap{ "COMPRESSORMAP", "ASKETCH", "SURGE", "CHOKE", "kg/s", "1.90", "0.150", "71", "DRIVE1.23", "SHAFT", "BOOST", "TARGET", "OPEN47%" };
        struct Case
        {
            const char* file;
            std::vector<std::string> words;
            bool map;
        };
        for (const Case& k : { Case{ "archetypes/twin-turbo-hot-vee-v8-40.json", { "TURBO2", "WASTEGATE", "LIFT12%" }, true },
                               Case{ "archetypes/inline-five-turbo-rally.json", { "ANTI-LAGARMED", "LIFT12%" }, true },
                               Case{ "archetypes/tractor-15-inline-six.json", { "VANES64%" }, true },
                               Case{ "archetypes/supercharged-v8-62.json", { "TWIN-SCREW", "PULLEYRATIO", "BYPASS", "POWERITTAKES", "LIFT12%", "BOOST", "TARGET" }, false },
                               Case{ "archetypes/v12-65.json", { "MANIFOLDPRESSURE", "VACUUM", "EXTRAS" }, false } })
        {
            if (!load(rig, k.file))
                continue;
            Stage stage(rig, tee::ui::makeAirWorkspace);
            tee::ui::DetachedWorkspace window(tee::ui::makeAirWorkspace(stage.ctx));
            funkgui::HeadlessHost host(window, 0, 1.0f);
            std::vector<std::string> words = k.words;
            if (k.map)
                words.insert(words.end(), onMap.begin(), onMap.end());
            // no operating point yet; the engine running; surging; and with every warning of a mismatched charge system, a line
            // each off the cards' height, where the numbers may give way but none stands half on its card
            for (const std::string with : { "nothing", "running", "surging", "warnings" })
            {
                if (with == "running")
                    for (const auto& [name, v] : { std::pair{ "boost.flow[0]", 0.15 }, std::pair{ "boost.ratio[0]", 1.9 }, std::pair{ "boost.flow[1]", 0.13 }, std::pair{ "boost.ratio[1]", 1.8 },
                                                   std::pair{ "boost.efficiency[0]", 0.71 }, std::pair{ "boost.shaftSpeed[0]", 10e3 }, std::pair{ "boost.shaftSpeed[1]", 9.8e3 },
                                                   std::pair{ "boost.drive[0]", 1.23 }, std::pair{ "boost.vanes[0]", 0.64 }, std::pair{ "boost.gate[0]", 0.47 }, std::pair{ "boost.blowOffValve", 0.12 },
                                                   std::pair{ "boost.pressure", 104.1e3 }, std::pair{ "boost.chargePipe", 116.3e3 }, std::pair{ "boost.superchargerPower", 47e3 }, std::pair{ "boost.flags", 0.0 },
                                                   std::pair{ "boost.intercoolerOut", 311.0 }, std::pair{ "boost.throttleIn", 321.0 }, std::pair{ "boost.compressorOut[0]", 370.0 } })
                        stage.engine.set(name, v);
                if (with == "surging")
                    stage.engine.set("boost.flags", 1.0);
                if (with == "warnings")
                    stage.engine.set("boost.mismatch", 159.0);
                std::string first;
                int bad = 0;
                for (int w = 640; w <= 1300; w += 130)
                    for (const int h : { 440, 450, 460, 470, 480, 490, 500, 520, 602, 700 })   // (602: a stage of 574, the frame's lowest)
                    {
                        host.resize(w, h);
                        host.tick(2);
                        const funkgui::PrimList& frame = TEE_DRAW(host);
                        const std::string text = said(frame);
                        std::string what = lowFault(frame, static_cast<float>(w), h < 600 || with != "warnings", k.map);
                        if (what.empty() && k.map && with == "nothing" && h >= 600 && text.find("nooperatingpointyet") == std::string::npos)
                            what = "not said that there is no operating point";
                        else if (what.empty() && (with == "running" || with == "surging"))
                        {
                            std::string lost = missing(text, words);
                            if (lost.empty() && with == "surging" && k.map)
                                lost = missing(text, { "SURGING" });
                            if (lost.empty() && k.map && h >= 600)   // (a low card has not always the room for all)
                                lost = unnumbered(text);
                            if (!lost.empty())
                                what = "no " + lost;
                            // (a blower's name stands clear over its pressure: a px of ground at the least)
                            else if (const std::size_t at = text.find("TWIN-SCREW"); at != std::string::npos)
                            {
                                const std::vector<Glyph> ink = inkOf(frame);
                                const Glyph &a = ink[at], &z = ink[at + 9];
                                for (const Glyph& g : ink)
                                    if (g.x0 < z.x1 && g.x1 > a.x0 && g.y0 > a.y0 + 3.0f && g.y0 < a.y1 + 1.0f)
                                        what = "the blower's name against its pressure, " + std::to_string(g.y0 - a.y1) + " px";
                            }
                        }
                        if (!what.empty() && ++bad == 1)
                            first = std::to_string(w) + " x " + std::to_string(h) + ": " + what;
                    }
                CHECK_MSG(bad == 0, std::string(k.file) + ", " + with + ": at " + std::to_string(bad) + " sizes, first " + first);
            }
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
                const std::string lost = missing(said(TEE_DRAW(host)), { "FROMTHESIMULATOR", "SURGE", "CHOKE", "kg/s" });
                CHECK_MSG(lost.empty(), "the simulator's map at " + std::to_string(w) + " x " + std::to_string(h) + ": no " + lost);
                if (w == 640)
                    CHECK_MSG(flowRun(ink, h) == 4, "the flow's numbers at " + std::to_string(h) + " high: " + std::to_string(flowRun(ink, h)) + " signs in one run");
            }
        }
        return 0;
    }

    // Both names are there wherever the first point is on the map, the second beside it or far off, on the narrowest card whose map
    // is 200 px high: by CHOKE, by the lines' numbers and by the axis's the eight places next to a point can all be taken. (A
    // rotary's blip had one such frame in 1290, and the nightly drive was red on it.)
    BUILD_TEST(testOverprintNamed, "build.overprint.named")
    {
        if (!load(rig, "archetypes/twin-turbo-hot-vee-v8-40.json"))
            return 0;
        Stage stage(rig, tee::ui::makeAirWorkspace);
        tee::ui::DetachedWorkspace window(tee::ui::makeAirWorkspace(stage.ctx));
        funkgui::HeadlessHost host(window, 0, 1.0f);
        host.resize(640, 700);
        host.tick(2);
        // the two points' middles and their names' middles, when both names are drawn after them
        struct Seen
        {
            bool points = false, names = false;
            float x[2]{}, y[2]{}, away = 0.0f;
            bool strays = false;   // a name past the eight is nearer the other point
        };
        const auto look = [&](double flow, double ratio, double flow2, double ratio2) {
            for (const auto& [name, v] : { std::pair{ "boost.flow[0]", flow }, std::pair{ "boost.ratio[0]", ratio }, std::pair{ "boost.flow[1]", flow2 }, std::pair{ "boost.ratio[1]", ratio2 } })
                stage.engine.set(name, v);
            host.tick(1);
            const auto& prims = TEE_DRAW(host).prims;
            const auto text = [&](std::size_t k) { return k < prims.size() && static_cast<int>(prims[k].d2[2] + 0.5f) == static_cast<int>(funkgui::PrimKind::text); };
            const auto dot = [&](std::size_t k) {
                const float w = prims[k].x1 - prims[k].x0;
                return !text(k) && std::fabs(w - (prims[k].y1 - prims[k].y0)) < 0.1f && w > 10.0f && w < 18.0f;
            };
            Seen s;
            for (std::size_t k = 0; k + 1 < prims.size() && !s.points; ++k)
                if (dot(k) && dot(k + 1))
                {
                    s.points = true;
                    s.names = text(k + 2) && text(k + 3);
                    for (std::size_t n = 0; n < 2; ++n)
                    {
                        const funkgui::Prim& d = prims[k + n];
                        s.x[n] = 0.5f * (d.x0 + d.x1);
                        s.y[n] = 0.5f * (d.y0 + d.y1);
                        if (s.names)
                        {
                            const funkgui::Prim& t = prims[k + 3 - n];
                            s.away = std::max(s.away, std::hypot(0.5f * (t.x0 + t.x1) - s.x[n], 0.5f * (t.y0 + t.y1) - s.y[n]));
                        }
                    }
                    for (std::size_t n = 0; n < 2 && s.names; ++n)
                    {
                        const funkgui::Prim& t = prims[k + 3 - n];
                        const float x = 0.5f * (t.x0 + t.x1), y = 0.5f * (t.y0 + t.y1), own = std::hypot(x - s.x[n], y - s.y[n]);
                        s.strays = s.strays || (own > 17.6f && std::hypot(x - s.x[1 - n], y - s.y[1 - n]) < own);
                    }
                }
            return s;
        };
        // the map's scale, off the page itself: the second point at its corner, the first at a known place
        const Seen scale = look(0.1, 2.0, 0.0, 1.0);
        CHECK(scale.points);
        const double px = 0.1 / static_cast<double>(scale.x[0] - scale.x[1]), py = 1.0 / static_cast<double>(scale.y[1] - scale.y[0]);
        constexpr int kWide = 160, kHigh = 230, kStep = 2;   // the plot, px
        int asked = 0, seen = 0, nameless = 0, further = 0, strayed = 0;
        float worst = 0.0f;
        std::string first, where;
        for (const auto& [dx, dy] : { std::pair{ 1000, 0 }, std::pair{ 7, 7 } })   // (1000: the second point is at the corner)
            for (int y = 0; y <= kHigh; y += kStep)
                for (int x = 0; x <= kWide; x += kStep)
                {
                    const bool far = dx == 1000;
                    if (!far && (x + dx > kWide || y + dy > kHigh))   // (past the map's edge a name may go)
                        continue;
                    ++asked;
                    const Seen s = look(x * px, 1.0 + y * py, far ? 0.0 : (x + dx) * px, far ? 1.0 : 1.0 + (y + dy) * py);
                    seen += s.points;
                    worst = std::max(worst, s.away);
                    if (s.away > 17.6f)   // (further than any of the eight: over no word there either)
                    {
                        ++further;
                        strayed += s.strays;
                        CHECK_MSG(mostOver(inkOf(TEE_DRAW(host)), where) <= 0.0f, "at " + std::to_string(x) + ", " + std::to_string(y) + ": " + where);
                    }
                    if (!s.names && ++nameless == 1)
                        first = std::to_string(x) + " px along and " + std::to_string(y) + " px up" + (far ? "" : ", the second beside it");
                }
        std::printf("  %d places, %d nameless, %d with a name past the eight, %d of them nearer the other point, %.2f px off at the most\n", seen, nameless, further, strayed, static_cast<double>(worst));
        CHECK_MSG(seen == asked, std::to_string(seen) + " places seen of " + std::to_string(asked));
        CHECK(further > 0);
        // (134 places need one; a name that kept it once in the open again had 1376)
        CHECK_MSG(further <= 200, std::to_string(further) + " places with a name past the eight: is it kept there where a nearer one is free?");
        // (13 have no free place nearer their own point; 55 without asking for one)
        CHECK_MSG(strayed <= 20, std::to_string(strayed) + " names past the eight are nearer the other point");
        CHECK_MSG(nameless == 0, std::to_string(nameless) + " places of the point with a name left out, first " + first);
        CHECK_MSG(worst <= 20.0f, "a name " + std::to_string(worst) + " px from its point");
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
                // (air pushed back through a compressor is off the map, to its left; one that lowers the pressure, as for a frame of a
                // blip, is under the map's foot, a ratio of 1: by 0.1 it is among the axis's numbers)
                const auto onMap = [&](const char* n) { return run.get(std::string("tel.boost.flow[") + n + "]") >= 0.0 && run.get(std::string("tel.boost.ratio[") + n + "]") > 0.9; };
                nameless += !found && onMap("0") && onMap("1");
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
