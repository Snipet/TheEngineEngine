// tests/ui/build/EngineTextTests.cpp: no text over text on ENGINE's stage, whatever is loaded (package IE-3; VER-G's finding).
//
//   ui.build.engine.text    every shipped build, the stage at five window sizes, each tab, metric and imperial: no
//                           glyph's ink on another's
//
// Inside CTest's one ui.build.engine (BuildKit.h). By hand: tee-ui-build-tests build.engine.text
#include "build/BuildKit.h"

#include "app/Demo.h"
#include "views/engine/EngineWorkspace.h"

#include <funkgui/text/FontAtlasSdf.h>

#include <algorithm>
#include <cmath>
#include <set>

namespace
{
    using namespace tee::test::build;

    // A glyph's ink is its quad less the atlas's room round it (the spread and the antialiased edge, in texels).
    struct Ink
    {
        float x0, y0, x1, y1, texel;
    };
    std::vector<Ink> inks(const funkgui::PrimList& prims)
    {
        std::vector<Ink> all;
        for (const funkgui::Prim& p : prims.prims)
        {
            if (static_cast<int>(p.d2[2] + 0.5f) != static_cast<int>(funkgui::PrimKind::text))
                continue;
            const float wide = std::fabs(p.e0[0] - p.d0[0]) * static_cast<float>(funkgui::FontAtlasSdf::kAtlasW);
            const float texel = wide > 0.0f ? (p.x1 - p.x0) / wide : 0.0f;
            const float room = texel * static_cast<float>(funkgui::FontAtlasSdf::kSpread + 1);
            all.push_back({ p.x0 + room, p.y0 + room, p.x1 - room, p.y1 - room, texel });
        }
        std::sort(all.begin(), all.end(), [](const Ink& a, const Ink& b) { return a.x0 < b.x0; });
        return all;
    }
    // The first two glyphs whose ink meets, in words; empty: none. Two may share a texel both ways: the edge's.
    std::string inkOverInk(const std::vector<Ink>& all)
    {
        for (std::size_t i = 0; i < all.size(); ++i)
            for (std::size_t j = i + 1; j < all.size() && all[j].x0 < all[i].x1; ++j)
            {
                const Ink &a = all[i], &b = all[j];
                const float over = std::min(std::min(a.x1, b.x1) - b.x0, std::min(a.y1, b.y1) - std::max(a.y0, b.y0));
                if (over > std::max(a.texel, b.texel) * 1.05f)
                {
                    char s[96];
                    std::snprintf(s, sizeof s, "%.2f px of ink over ink at %.0f, %.0f", static_cast<double>(over), static_cast<double>(b.x0),
                                  static_cast<double>(std::max(a.y0, b.y0)));
                    return s;
                }
            }
        return {};
    }
    // The middles (px across) of the glyphs inside `r`, left to right.
    std::vector<float> across(const std::vector<Ink>& all, const funkgui::Rect& r)
    {
        std::vector<float> x;
        for (const Ink& a : all)
            if (a.x0 >= r.x && a.x1 <= r.right() && a.y0 >= r.y && a.y1 <= r.bottom())
                x.push_back(0.5f * (a.x0 + a.x1));
        return x;
    }

    BUILD_TEST(engineTextTest, "build.engine.text")
    {
        int builds = 0, looks = 0, tabs = 0, held = 0;
        std::set<std::string> seen;   // (a car, its parts and its tunes have one engine: it is looked at once)
        for (const auto& e : std::filesystem::recursive_directory_iterator(TEE_UI_BUILDS_DIR))
        {
            if (e.path().extension() != ".json")
                continue;
            tee::Build b(rig.sim->fields());
            std::vector<std::string> notes;
            std::string error;
            if (!b.loadFile(e.path(), tee::BuildPart::Whole, notes, error))
                continue;
            ++builds;
            tee::ui::BuildDoc doc(b);
            std::string engine;
            for (int i = 0; i < doc.count(); ++i)
                if (const std::string& path = doc.info(i).path; path.starts_with("engine.") || path.starts_with("valve."))
                    engine += path + "=" + std::to_string(doc.get(i)) + ";";
            if (!seen.insert(engine).second)
                continue;
            tee::ui::DemoRig demo;
            demo.engine.set("engine.redline", 1099.6);   // 10500 rpm: as wide as a redline is written
            tee::ui::WorkspaceContext ctx{ doc, demo.engine, demo.engine, demo.engine, demo.units, demo.selection, demo.app };
            const auto stage = tee::ui::makeEngineWorkspace(ctx);
            funkgui::HeadlessHost host(*stage, 0, 1.0f);
            for (const auto& [w, h] : { std::pair{ 1100, 700 }, std::pair{ 1280, 800 }, std::pair{ 1440, 900 }, std::pair{ 1600, 1000 }, std::pair{ 1920, 1080 } })
            {
                host.resize(w, h);
                stage->place(tee::ui::AppFrame::stageFor(w, h));
                host.tick(3);
                const auto look = [&](const std::string& what) {
                    ++looks;
                    const std::string why = inkOverInk(inks(TEE_DRAW(host)));
                    CHECK_MSG(why.empty(), e.path().filename().string() + " at " + std::to_string(w) + " x " + std::to_string(h) + ", " + what + ": " + why);
                };
                look("the stage");
                // nothing was left out to make room, on the four that had the most over one another (at the smallest size)
                const std::string name = e.path().filename().string();
                const funkgui::Rect block = tee::ui::enginePanels(*stage)[0];
                if (w == 1100 && name == "w16.json")   // four banks, a line each: "A -52.5"
                {
                    const auto x = across(inks(TEE_DRAW(host)), { block.right() - 62.0f, block.y + 45.0f, 62.0f, block.h * 0.62f - 45.0f });
                    CHECK_MSG(x.size() == 24, "the W16's banks: " + std::to_string(x.size()) + " glyphs");
                    ++held;
                }
                if (w == 1100 && name == "bike-v4-bigbang.json")   // four pins, a pair nearer one another than the next pair
                {
                    const auto x = across(inks(TEE_DRAW(host)), { block.x, block.y + block.h * 0.85f, block.w, block.h * 0.15f });
                    CHECK_MSG(x.size() == 4 && x[1] - x[0] < x[2] - x[1] - 3.0f && x[3] - x[2] < x[2] - x[1] - 3.0f, "the V4's four pins: " + std::to_string(x.size()));
                    // each pair about its own cylinders' place: their numbers, front to back
                    const auto bores = across(inks(TEE_DRAW(host)), { block.x + 70.0f, block.y + 45.0f, block.w - 140.0f, block.h * 0.62f - 45.0f });
                    CHECK_MSG(bores.size() == 4 && x.size() == 4 && std::fabs(x[0] + x[1] - bores[0] - bores[1]) < 2.0f && std::fabs(x[2] + x[3] - bores[2] - bores[3]) < 2.0f,
                              "the V4's pins stand off their cylinders: " + std::to_string(bores.size()));
                    ++held;
                }
                if (name == "w16.json" && w >= 1600)   // each figure has its words, or shorter: "at 10500 rpm (redline)"; and at 1920 "rod 3.3 r"
                {
                    const std::size_t n = across(inks(TEE_DRAW(host)), tee::ui::enginePanels(*stage).back()).size();
                    CHECK_MSG(n == (w == 1600 ? 207 : 192), std::to_string(n) + " glyphs in DERIVED at " + std::to_string(w));
                    ++held;
                }
                for (int tab = 6; tee::ui::engineCompact(*stage) && tab <= 8; ++tab)   // P-V LOOP, DERIVED, and FIRING again (a large window shows all three)
                {
                    const funkgui::Point at = stage->item(tab == 8 ? 5 : tab).centre();
                    host.click(at.x, at.y);
                    host.tick(3);
                    look("tab " + std::to_string(tab - 4));
                    ++tabs;
                }
                CHECK(demo.units.choose(tee::ui::Quantity::speed, "mph") && demo.units.choose(tee::ui::Quantity::length, "in"));
                host.tick(2);
                look("imperial");
                CHECK(demo.units.choose(tee::ui::Quantity::speed, "km/h") && demo.units.choose(tee::ui::Quantity::length, "mm"));
            }
        }
        CHECK_MSG(builds > 250, std::to_string(builds));
        CHECK(held == 4);
        CHECK_MSG(seen.size() > 100 && looks > 1000 && tabs > 300, std::to_string(seen.size()) + ", " + std::to_string(looks) + ", " + std::to_string(tabs));
        std::printf("  %d builds, %d engines, %d looks, %d of them at a tab\n", builds, static_cast<int>(seen.size()), looks, tabs);
        return 0;
    }
}
