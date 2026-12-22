// tests/ui/build/OverprintTests.cpp: no word over another on EXHAUST, on the shipped builds where one was (VER-G's T4,
// docs/handoffs/ver-g.md section 10), at every size of the stage.
//
//   ui.build.overprint.exhaust   TURBINES and CONVERTER or HIGH-FLOW, over one lane
//
// Its rule: a glyph's ink is its quad less the seven texels of padding the atlas gives it a side; two glyphs share at most a
// texel each, both ways at once.
#include "build/BuildKit.h"

#include "app/Demo.h"
#include "app/Workspace.h"
#include "views/exhaust/ExhaustWorkspace.h"

#include <funkgui/canvas/Prim.h>
#include <funkgui/text/FontAtlasSdf.h>

#include <algorithm>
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
}
