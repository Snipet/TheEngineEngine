// tests/ui/build/EngineTextTests.cpp: no text over text on ENGINE's stage, whatever is loaded (package IE-3; VER-G's finding).
//
//   ui.build.engine.text          the engines that had text over text and a handful of others, at the sizes that showed it
//   ui.build.enginenightly.text   nightly: every shipped build's engine at five sizes and each tab
//
// Metric and imperial, today's stage and the pilot's: no glyph's ink on another's.
//
// THE RULE THE STAGE KEEPS, which this holds: a row of labels is parted only when something in it meets, moved as little as
// parts it, and otherwise left to the bit (EngineWorkspace.cpp, partRow). So a label out of its place here is a fault too.
//
// Inside CTest's ui.build.engine and ui.build.enginenightly (tests/ui/CMakeLists.txt). By hand: tee-ui-build-tests build.engine.text
#include "build/BuildKit.h"

#include "app/Demo.h"
#include "app/Look.h"
#include "kit/handles/Handles.h"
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
    // The first of the handles' numbers that crosses the section's edge, or has something written under it: text drawn before
    // its box, inside it; or, the bore's, its own line's end. Empty: none.
    std::string numberFault(const funkgui::PrimList& prims, const tee::ui::HandleSet& set, const funkgui::Rect& section)
    {
        for (int h = 0; h < set.count(); ++h)
        {
            const funkgui::Rect n = set.numberRect(h);
            if (n.isEmpty())
                continue;
            if (n.x < section.x + 1.0f || n.right() > section.right() - 1.0f)
                return "the number of handle " + std::to_string(h) + " crosses the panel's edge";
            const auto box = std::find_if(prims.prims.rbegin(), prims.prims.rend(), [&](const funkgui::Prim& p) {
                return static_cast<int>(p.d2[2] + 0.5f) == static_cast<int>(funkgui::PrimKind::rrect) && std::fabs(p.x0 + p.x1 - 2.0f * n.centreX()) < 1.0f
                       && std::fabs(p.y0 + p.y1 - 2.0f * n.centreY()) < 1.0f && std::fabs(p.x1 - p.x0 - n.w) < 4.0f;
            });
            if (box == prims.prims.rend())
                return "handle " + std::to_string(h) + "'s number has no box";
            if (h == 0)   // the bore's, beside its own line: not over the line's end
                for (const funkgui::Prim& p : prims.prims)
                    if (static_cast<int>(p.d2[2] + 0.5f) == static_cast<int>(funkgui::PrimKind::segment) && p.y1 - p.y0 < 5.0f && p.x1 - p.x0 > 24.0f
                        && 0.5f * (p.y0 + p.y1) > n.y && 0.5f * (p.y0 + p.y1) < n.bottom() && p.x0 + 2.0f < n.right() && p.x1 > n.right())
                        return "the bore's number hides its line's end at " + std::to_string(p.x0);
            funkgui::PrimList under;
            under.prims.assign(prims.prims.begin(), box.base() - 1);
            for (const Ink& a : inks(under))
                if (a.x1 > n.x + 1.0f && a.x0 < n.right() - 1.0f && a.y1 > n.y + 1.0f && a.y0 < n.bottom() - 1.0f)
                    return "text under handle " + std::to_string(h) + "'s number at " + std::to_string(a.x0) + ", " + std::to_string(a.y0);
        }
        return {};
    }
    // The box round the text written in `ink` inside `r`, and how many glyphs it is.
    std::pair<funkgui::Rect, int> written(const funkgui::PrimList& prims, const funkgui::Rect& r, funkgui::Col ink)
    {
        const std::uint32_t packed = static_cast<std::uint32_t>(ink.r) | static_cast<std::uint32_t>(ink.g) << 8 | static_cast<std::uint32_t>(ink.b) << 16 | 0xFF000000u;
        funkgui::PrimList of;
        for (const funkgui::Prim& p : prims.prims)
            if (static_cast<int>(p.d2[2] + 0.5f) == static_cast<int>(funkgui::PrimKind::text) && p.c0 == packed)
                of.prims.push_back(p);
        float x0 = 1e9f, y0 = 1e9f, x1 = -1e9f, y1 = -1e9f;
        int n = 0;
        for (const Ink& a : inks(of))
            if (a.x0 >= r.x && a.x1 <= r.right() && a.y0 >= r.y && a.y1 <= r.bottom())
            {
                x0 = std::min(x0, a.x0);
                y0 = std::min(y0, a.y0);
                x1 = std::max(x1, a.x1);
                y1 = std::max(y1, a.y1);
                ++n;
            }
        return { n > 0 ? funkgui::Rect{ x0, y0, x1 - x0, y1 - y0 } : funkgui::Rect{}, n };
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

    using Size = std::pair<int, int>;

    // The builds named (a folder and a file), or every one shipped when none is, each engine once; at each of `sizes`, and at each tab when asked.
    void lookAt(Rig& rig, const std::vector<std::string>& named, const std::vector<Size>& sizes, bool eachTab)
    {
        int builds = 0, looks = 0, tabs = 0, held = 0, typed = 0;
        std::set<std::string> seen;   // (a car, its parts and its tunes have one engine: it is looked at once)
        for (const auto& e : std::filesystem::recursive_directory_iterator(TEE_UI_BUILDS_DIR))
        {
            const std::string file = e.path().generic_string();
            if (e.path().extension() != ".json" || (!named.empty() && std::none_of(named.begin(), named.end(), [&](const std::string& n) { return file.ends_with("/" + n + ".json"); })))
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
            for (const tee::ui::WorkspaceFactory make : { &tee::ui::makeEngineWorkspace, &tee::ui::makeEnginePilotWorkspace })
            {
                const bool pilot = make == &tee::ui::makeEnginePilotWorkspace;
                const auto stage = make(ctx);
                funkgui::HeadlessHost host(*stage, 0, 1.0f);
                for (const auto& [w, h] : sizes)
                {
                    host.resize(w, h);
                    stage->place(tee::ui::AppFrame::stageFor(w, h));
                    host.tick(3);
                    const auto look = [&](const std::string& what) {
                        ++looks;
                        std::string why = inkOverInk(inks(TEE_DRAW(host)));
                        if (const tee::ui::HandleSet* set = tee::ui::engineHandles(*stage); why.empty() && set != nullptr)
                            why = numberFault(TEE_DRAW(host), *set, tee::ui::enginePanels(*stage)[1]);
                        CHECK_MSG(why.empty(), e.path().filename().string() + " at " + std::to_string(w) + " x " + std::to_string(h) + (pilot ? ", the pilot, " : ", ") + what + ": " + why);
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
                    if (name == "w16.json")   // and they stay over the crank's pins: over the C of CRANK PINS, the lowest at the panel's left
                    {
                        float pins = 0.0f, low = 0.0f;
                        for (const Ink& a : inks(TEE_DRAW(host)))
                            if (a.x0 > block.x && a.x1 < block.right() && a.y1 < block.bottom())
                            {
                                pins = a.x0 < block.x + 20.0f ? std::max(pins, a.y0) : pins;
                                low = a.x0 > block.right() - 62.0f && a.y0 < block.y + 0.75f * block.h ? std::max(low, a.y1) : low;
                            }
                        CHECK_MSG(low > 0.0f && low < pins - 3.0f, "the W16's banks reach " + std::to_string(low) + ", the pins' title " + std::to_string(pins) + " at " + std::to_string(w));
                    }
                    if (name == "x007-heavy-piston.json" && w == 1100)
                    {
                        const funkgui::Rect section = tee::ui::enginePanels(*stage)[1], top{ section.x, section.y + 60.0f, section.w, 0.3f * section.h };
                        const tee::ui::look::Palette p = tee::ui::look::Palette::of(funkgui::Theme::byIndex(0));
                        const auto [in, inGlyphs] = written(TEE_DRAW(host), top, p.cold);
                        const auto [ex, exGlyphs] = written(TEE_DRAW(host), top, p.hot);
                        CHECK_MSG(inGlyphs == 6 && exGlyphs == 7 && in.right() < ex.x, "INTAKE is not left of EXHAUST");
                        const auto [figure, digits] = written(TEE_DRAW(host), { ex.right(), top.y, section.right() - ex.right(), top.h }, p.value);
                        const auto [label, letters] = written(TEE_DRAW(host), { ex.right(), top.y, section.right() - ex.right(), top.h }, p.label);
                        if (pilot)   // the gas's figure and its unit on GAS's own line, over the compression's number: "GAS 165.0 kPa", and ": 1" under it
                            CHECK_MSG(digits == 5 && letters == 8 && std::fabs(figure.centreY() - ex.centreY()) < 12.0f,
                                      "the gas's line: " + std::to_string(digits) + " glyphs of its figure, " + std::to_string(letters) + " of its words");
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
                        // (the pilot goes by the build's own redline: a digit fewer, and so room at 1600 for "2 S N," too)
                        const std::size_t want = w == 1600 ? (pilot ? 210 : 207) : (pilot ? 191 : 192);
                        CHECK_MSG(n == want, std::to_string(n) + " glyphs in DERIVED at " + std::to_string(w));
                        ++held;
                    }
                    for (int tab = 6; eachTab && !pilot && tee::ui::engineCompact(*stage) && tab <= 8; ++tab)   // P-V LOOP, DERIVED, and FIRING again (a large window shows all three)
                    {
                        const funkgui::Point at = stage->item(tab == 8 ? 5 : tab).centre();
                        host.click(at.x, at.y);
                        host.tick(3);
                        look("tab " + std::to_string(tab - 4));
                        ++tabs;
                    }
                    // a number being typed is a wider box: inside the panel too
                    if (const tee::ui::HandleSet* set = tee::ui::engineHandles(*stage))
                        for (int k = 0; k < set->count(); ++k)
                            if (const funkgui::Rect at = set->numberRect(k); !at.isEmpty())
                            {
                                host.click(at.centreX(), at.centreY());
                                host.tick(2);
                                const funkgui::Rect n = set->numberRect(k), panel = tee::ui::enginePanels(*stage)[1];
                                typed += n.w > at.w ? 1 : 0;
                                CHECK_MSG(n.x > panel.x + 1.0f && n.right() < panel.right() - 1.0f, name + " at " + std::to_string(w) + ": the number of handle " + std::to_string(k) + " crosses the panel's edge as it is typed");
                                PRESS_KEYS(host, "escape");
                                host.tick(1);
                            }
                    CHECK(demo.units.choose(tee::ui::Quantity::speed, "mph") && demo.units.choose(tee::ui::Quantity::length, "in"));
                    host.tick(2);
                    look("imperial");
                    CHECK(demo.units.choose(tee::ui::Quantity::speed, "km/h") && demo.units.choose(tee::ui::Quantity::length, "mm"));
                }
            }
        }
        CHECK_MSG(typed > 20, std::to_string(typed) + " numbers typed in");
        CHECK_MSG(held == 10, std::to_string(held) + " of the ten that must be looked at closely");
        if (named.empty())
            CHECK_MSG(builds > 250 && seen.size() > 100 && looks > 1000 && tabs > 300, std::to_string(seen.size()) + ", " + std::to_string(looks) + ", " + std::to_string(tabs));
        else
            CHECK_MSG(seen.size() == named.size(), std::to_string(seen.size()) + " engines of " + std::to_string(named.size()) + " named");
        std::printf("  %d builds, %d engines, %d looks, %d of them at a tab\n", builds, static_cast<int>(seen.size()), looks, tabs);
    }

    // Two pins at one place, narrow angles and a W, a bore narrower than its valves' names; and a single, a four, a big V8, a
    // rotary and a two-stroke. DERIVED goes to three columns at 1920.
    BUILD_TEST(engineTextTest, "build.engine.text")
    {
        lookAt(rig, { "engines/bike-v4-bigbang", "engines/w16", "engines/w12", "archetypes/vr6-28", "engines/v16-45", "archetypes/v12-65", "findings/x007-heavy-piston",
                      "engines/bike-single", "archetypes/turbo-four-20-gdi", "archetypes/big-bore-70-pushrod-v8", "archetypes/rotary-twin-13", "engines/two-stroke-triple" },
               { { 1100, 700 }, { 1600, 1000 }, { 1920, 1080 } }, true);
        return 0;
    }
    BUILD_TEST(engineTextAllTest, "build.enginenightly.text")
    {
        lookAt(rig, {}, { { 1100, 700 }, { 1280, 800 }, { 1440, 900 }, { 1600, 1000 }, { 1920, 1080 } }, true);
        return 0;
    }
}
