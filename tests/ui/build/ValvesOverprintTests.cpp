// tests/ui/build/ValvesOverprintTests.cpp: words over words on VALVES, on the shipped builds that had them (package IE-C; the
// reviewer's findings, docs/handoffs/ver-g.md section 10, T2 and T13), in the application's frame over the real Spec.
//
//   ui.build.valves.overprint   v10-52, both phasers waiting for warm oil or for its pressure; x036-random103, a free intake
//                               whose middle stands by the exhaust's; v10-52 warm. At the reviewer's sizes and between: no
//                               letter's ink over a letter of another word
//
// THE INK. A glyph's quad is its ink and seven texels of the atlas round it. Two glyphs of different words may share one texel each
// (the antialiased edge), no more. A word is what is drawn in one line and one ink, letter after letter.
#include "build/BuildKit.h"

#include "views/valves/ValvesModel.h"
#include "views/valves/ValvesWorkspace.h"

#include <funkgui/text/FontService.h>

#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

namespace
{
    namespace vv = tee::ui::valves;

    struct Told final : tee::TelemetrySource
    {
        std::vector<std::pair<std::string, double>> all;
        int findValue(std::string_view n) const override
        {
            for (std::size_t i = 0; i < all.size(); ++i)
                if (all[i].first == n)
                    return static_cast<int>(i);
            return -1;
        }
        double value(int i) const override { return all[static_cast<std::size_t>(i)].second; }
        float outputPeak() const override { return 0.0f; }
    };

    // The worst of the stage's overprints ("": none).
    std::string overprint(const funkgui::PrimList& prims, const funkgui::Rect& stage, int& count)
    {
        struct Ink
        {
            float x0, y0, x1, y1, texel;
            int word;
        };
        std::vector<Ink> all;
        const float atlas = static_cast<float>(funkgui::FontAtlasSdf::kAtlasW);
        int word = 0;
        uint32_t ink = 0;
        float right = -1e9f, line = -1e9f;
        for (const funkgui::Prim& g : prims.prims)
        {
            if (static_cast<int>(g.d2[2] + 0.5f) != static_cast<int>(funkgui::PrimKind::text))
            {
                ++word;
                continue;
            }
            const float texels = (g.e0[0] - g.d0[0]) * atlas, t = texels > 0.0f ? (g.x1 - g.x0) / texels : 0.0f;
            if (!(t > 0.0f) || !stage.contains({ g.x0, g.y0 }))
                continue;
            const Ink i{ g.x0 + 7.0f * t, g.y0 + 7.0f * t, g.x1 - 7.0f * t, g.y1 - 7.0f * t, t, 0 };
            const float size = 25.0f * t;   // some of a letter's height: the next letter of a word stands nearer than this
            if (g.c0 != ink || i.x0 < right - 2.0f * t || i.x0 > right + size || std::fabs(0.5f * (i.y0 + i.y1) - line) > size)
                ++word;
            ink = g.c0;
            right = i.x1;
            line = 0.5f * (i.y0 + i.y1);
            all.push_back(i);
            all.back().word = word;
        }
        count = static_cast<int>(all.size());
        std::string worst;
        float most = 0.0f;
        for (std::size_t a = 0; a < all.size(); ++a)
            for (std::size_t b = a + 1; b < all.size(); ++b)
            {
                const Ink &p = all[a], &q = all[b];
                if (p.word == q.word)
                    continue;
                const float ox = std::min(p.x1, q.x1) - std::max(p.x0, q.x0), oy = std::min(p.y1, q.y1) - std::max(p.y0, q.y0);
                const float over = std::min(ox, oy), may = p.texel + q.texel;
                if (over > may + 0.01f && over > most)
                {
                    most = over;
                    worst = std::to_string(over) + " px of ink over ink at " + std::to_string(p.x0) + ", " + std::to_string(p.y0);
                }
            }
        return worst;
    }

    BUILD_TEST(valvesOverprintTest, "build.valves.overprint")
    {
        struct Case
        {
            const char* file;
            double waiting;
            const char* what;
        };
        for (const Case& m : { Case{ "archetypes/v10-52.json", 4.0, "cold oil" }, Case{ "archetypes/v10-52.json", 3.0, "no oil pressure" },
                               Case{ "archetypes/v10-52.json", 0.0, "warm" }, Case{ "combo/findings/x036-random103.json", 0.0, "a free intake" } })
        {
            std::vector<std::string> warnings;
            std::string error;
            CHECK_MSG(rig.build->loadFile(std::filesystem::path(TEE_UI_BUILDS_DIR) / m.file, tee::BuildPart::Whole, warnings, error), error);
            const vv::Train t = vv::trainOf(*rig.doc);
            CHECK_MSG(m.waiting == 0.0 || (t.inPhaseRange > 0.0 && t.exPhaseRange > 0.0), std::string(m.file) + " has no two phasers: the case shows nothing");
            CHECK_MSG(std::string(m.what) != "a free intake" || t.in.free, std::string(m.file) + " has no free intake");
            Told tel;
            tel.all = { { "engine.state", 2.0 }, { "engine.speed", 100.0 }, { "engine.crank", 1.0 }, { "engine.oilTemperature", m.waiting == 4.0 ? 300.0 : 370.0 },
                        { "valve.waiting", m.waiting }, { "valve.inPhase", 0.0 }, { "valve.exPhase", 0.0 }, { "valve.inPhaseTarget", 0.0 }, { "valve.exPhaseTarget", 0.0 } };
            tee::ui::FrameServices services = tee::ui::buildServices(*rig.build, TEE_UI_BUILDS_DIR, rig.user, {});
            tee::ui::Units units;
            tee::ui::AppFrame frame(*rig.doc, units, tel, services);
            funkgui::HeadlessHost host(frame, 0, 1.0f);
            frame.show(frame.find("valves"));
            const auto look = [&](int w, int h) {
                host.resize(w, h);
                host.tick(10);
                int n = 0;
                const std::string worst = overprint(TEE_DRAW(host), frame.workspace(frame.find("valves")).stage(), n);
                const std::string at = std::string(m.file) + ", " + m.what + ", " + std::to_string(w) + " x " + std::to_string(h);
                CHECK_MSG(n > 100, at + ": " + std::to_string(n) + " letters: the stage is not there");
                CHECK_MSG(worst.empty(), at + ": " + worst);
            };
            for (const auto& [w, h] : { std::pair{ 1100, 700 }, { 1280, 800 }, { 1440, 900 }, { 1600, 1000 }, { 1920, 1080 } })
                look(w, h);
            for (int w = 1100; w <= 2000; w += 52)   // and between
                look(w, 700 + (w - 1100) / 3);
        }
        return 0;
    }
}
