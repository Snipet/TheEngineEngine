// tests/ui/TextInk.h: the ink of a frame's text, and where the ink of two glyphs lies over one another (IE-1; VER-G's
// measure, docs/handoffs/ver-g.md, section 10). A glyph's quad in the atlas is its outline's box and kPad texels of
// padding a side (funkgui::FontAtlasSdf: kSpread 6 and one more), so its ink is the quad less that. Two glyphs may share
// one texel each, the antialiased edge (0.4 px on 10 px type), and no more in both directions at once.
// What a panel covers or clips is not told apart here: ask of a picture where nothing covers text.
#pragma once

#include <funkgui/canvas/PrimList.h>
#include <funkgui/text/FontAtlasSdf.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

namespace tee::test
{
    struct Ink
    {
        float x0, y0, x1, y1, texel;
        bool in(const funkgui::Rect& r) const { return x1 > r.x && x0 < r.right() && y1 > r.y && y0 < r.bottom(); }
    };

    inline std::vector<Ink> textInk(const funkgui::PrimList& prims)
    {
        constexpr float kPad = static_cast<float>(funkgui::FontAtlasSdf::kSpread + 1);
        std::vector<Ink> out;
        for (const funkgui::Prim& p : prims.prims)
        {
            if (static_cast<int>(p.d2[2] + 0.5f) != static_cast<int>(funkgui::PrimKind::text))
                continue;
            const float texels = (p.e0[0] - p.d0[0]) * static_cast<float>(funkgui::FontAtlasSdf::kAtlasW);
            if (texels <= 2.0f * kPad)
                continue;   // (a space)
            const float t = (p.x1 - p.x0) / texels, pad = kPad * t;
            out.push_back({ p.x0 + pad, p.y0 + pad, p.x1 - pad, p.y1 - pad, t });
        }
        return out;
    }

    // The worst place where two glyphs' ink lies over one another by more than a texel each, in words; empty: none. Only
    // glyphs that touch `where` are looked at.
    inline std::string inkOverInk(const funkgui::PrimList& prims, const funkgui::Rect& where)
    {
        std::vector<Ink> g = textInk(prims);
        std::erase_if(g, [&](const Ink& i) { return !i.in(where); });
        if (g.size() < 5)
            return "too few glyphs to judge: " + std::to_string(g.size());
        float worst = 0.0f;
        int pairs = 0;
        const Ink* at = nullptr;
        for (std::size_t i = 0; i < g.size(); ++i)
            for (std::size_t j = i + 1; j < g.size(); ++j)
            {
                const Ink &a = g[i], &b = g[j];
                const float over = std::min(std::min(a.x1, b.x1) - std::max(a.x0, b.x0), std::min(a.y1, b.y1) - std::max(a.y0, b.y0));
                if (over <= a.texel + b.texel + 1e-3f)
                    continue;
                ++pairs;
                if (over > worst)
                    worst = over, at = &a;
            }
        if (at == nullptr)
            return {};
        char buf[120];
        std::snprintf(buf, sizeof buf, "%d pairs of glyphs over one another, the worst by %.2f px at %.0f,%.0f", pairs, static_cast<double>(worst),
                      static_cast<double>(at->x0), static_cast<double>(at->y0));
        return buf;
    }
}
