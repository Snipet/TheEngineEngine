// tests/ui/TextInk.h: the ink of a frame's text, and where one word's lies over another's (IE-1; the measure is VER-G's,
// docs/handoffs/ver-g.md, section 10).
//   A glyph's ink: its quad less the atlas's padding of kSpread + 1 texels a side, at its own scale; a quad that a clip cut
//     keeps its cut edge.
//   A word: glyphs drawn one after another on one baseline, of one size and one colour, each to the right of the last by
//     less than 2.6 times the size: "FLOATS AT" is one, a value and its unit are two.
//   Over: glyphs of two words share more than one texel of each (the antialiased edge: 0.4 px on 10 px type), in both
//     directions at once. Two letters of one word too: two texts of one style drawn one after the other, the second over the
//     end of the first, read as one word (VER-E's find).
//   Covered: something opaque drawn between the two hides the shared place (a card, a help bubble). Not a fault to a reader
//     of the frame, unless what is hidden should have been seen: ask with `covered` to have those too.
// Text all but clear (alpha under 40) and the chat's own face (PrimList's text runs) are not looked at.
#pragma once

#include <funkgui/canvas/PrimList.h>
#include <funkgui/text/FontAtlasSdf.h>
#include <funkgui/text/FontService.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

namespace tee::test
{
    struct Ink
    {
        float x0, y0, x1, y1, texel;
        std::size_t at;   // its primitive
        bool in(const funkgui::Rect& r) const { return x1 > r.x && x0 < r.right() && y1 > r.y && y0 < r.bottom(); }
    };
    struct InkWord
    {
        std::string text;
        std::vector<Ink> ink;
        float baseline = 0.0f, size = 0.0f, pen = 0.0f;
        std::uint32_t colour = 0;
        float x0 = 1e9f, y0 = 1e9f, x1 = -1e9f, y1 = -1e9f;
    };
    struct InkOver
    {
        std::string a, b;
        float px = 0.0f, x = 0.0f, y = 0.0f;   // the deepest place
        int pairs = 0;
        bool hidden = true;                     // every such place is covered by something opaque
        std::string words() const
        {
            char buf[80];
            std::snprintf(buf, sizeof buf, " (%d pairs of glyphs, the worst by %.2f px at %.0f,%.0f)", pairs, static_cast<double>(px),
                          static_cast<double>(x), static_cast<double>(y));
            return "\"" + a + "\" over \"" + b + "\"" + buf;
        }
    };

    inline int primKind(const funkgui::Prim& p) { return static_cast<int>(p.d2[2] + 0.5f); }

    inline std::vector<InkWord> inkWords(const funkgui::PrimList& list)
    {
        using funkgui::FontAtlasSdf;
        static const std::vector<std::uint32_t> kChars = [] {
            std::vector<std::uint32_t> all;
            for (std::uint32_t c = 33; c < 127; ++c)
                all.push_back(c);
            for (const std::uint32_t c : FontAtlasSdf::kExtraChars)
                all.push_back(c);
            return all;
        }();
        const auto utf8 = [](std::uint32_t c) {
            std::string s;
            const auto put = [&](std::uint32_t v) { s += static_cast<char>(v); };
            if (c < 0x80)
                put(c);
            else if (c < 0x800)
                put(0xC0 | c >> 6), put(0x80 | (c & 63));
            else
                put(0xE0 | c >> 12), put(0x80 | (c >> 6 & 63)), put(0x80 | (c & 63));
            return s;
        };
        const FontAtlasSdf& atlas = funkgui::FontService::get().atlas();
        std::vector<InkWord> words;
        for (std::size_t i = 0; i < list.prims.size(); ++i)
        {
            const funkgui::Prim& p = list.prims[i];
            if (primKind(p) != static_cast<int>(funkgui::PrimKind::text) || p.c0 >> 24 < 40 || p.e0[0] <= p.d0[0] || p.e0[1] <= p.d0[1])
                continue;
            // Which glyph: the one whose cell of the atlas holds the quad's middle.
            const float um = 0.5f * (p.d0[0] + p.e0[0]), vm = 0.5f * (p.d0[1] + p.e0[1]);
            const FontAtlasSdf::Glyph* g = nullptr;
            std::uint32_t code = 0;
            for (const std::uint32_t c : kChars)
                if (const auto* q = atlas.glyph(c); q != nullptr && um > q->u0 && um < q->u1 && vm > q->v0 && vm < q->v1)
                {
                    g = q;
                    code = c;
                    break;
                }
            if (g == nullptr)
                continue;
            // Its whole quad, a clip's cut undone, and from that its scale, its pen and its baseline.
            const float sx = (p.x1 - p.x0) / (p.e0[0] - p.d0[0]), sy = (p.y1 - p.y0) / (p.e0[1] - p.d0[1]);
            const float x = p.x0 - (p.d0[0] - g->u0) * sx, y = p.y0 - (p.d0[1] - g->v0) * sy;
            const float w = (g->u1 - g->u0) * sx, h = (g->v1 - g->v0) * sy;
            const float texel = w / std::max(1.0f, g->w), pad = static_cast<float>(FontAtlasSdf::kSpread + 1) * texel;
            const Ink ink{ std::max(p.x0, x + pad), std::max(p.y0, y + pad), std::min(p.x1, x + w - pad), std::min(p.y1, y + h - pad), texel, i };
            if (ink.x1 <= ink.x0 || ink.y1 <= ink.y0)
                continue;
            const float size = texel * 48.0f, baseline = y - g->by * texel, pen = x - g->bx * texel;
            InkWord* last = words.empty() ? nullptr : &words.back();
            const bool same = last != nullptr && last->ink.back().at + 1 == i && std::fabs(last->baseline - baseline) < 0.06f
                           && std::fabs(last->size - size) < 0.05f && last->colour == p.c0 && pen > last->pen && pen - last->pen < 2.6f * size;
            if (!same)
            {
                words.emplace_back();
                last = &words.back();
                last->baseline = baseline;
                last->size = size;
                last->colour = p.c0;
            }
            else if (pen - last->pen > 1.15f * size)
                last->text += ' ';
            last->text += utf8(code);
            last->pen = pen;
            last->ink.push_back(ink);
            last->x0 = std::min(last->x0, ink.x0);
            last->y0 = std::min(last->y0, ink.y0);
            last->x1 = std::max(last->x1, ink.x1);
            last->y1 = std::max(last->y1, ink.y1);
        }
        return words;
    }

    // Every two words of which one lies over the other. `covered`: those hidden by something opaque too.
    inline std::vector<InkOver> textOver(const funkgui::PrimList& list, bool covered = false)
    {
        const std::vector<InkWord> words = inkWords(list);
        const auto hidden = [&](const Ink& under, const Ink& over, float x0, float y0, float x1, float y1) {
            for (std::size_t i = under.at + 1; i < over.at; ++i)
            {
                const funkgui::Prim& r = list.prims[i];   // (1.5 px in from its edges: its apron)
                if (primKind(r) == static_cast<int>(funkgui::PrimKind::rrect) && r.c0 >> 24 >= 245 && r.x0 + 1.5f <= x0 && r.y0 + 1.5f <= y0
                    && r.x1 - 1.5f >= x1 && r.y1 - 1.5f >= y1)
                    return true;
            }
            return false;
        };
        std::vector<InkOver> out;
        for (std::size_t i = 0; i < words.size(); ++i)
            for (std::size_t j = i; j < words.size(); ++j)
            {
                const InkWord &a = words[i], &b = words[j];
                if (std::min(a.x1, b.x1) <= std::max(a.x0, b.x0) || std::min(a.y1, b.y1) <= std::max(a.y0, b.y0))
                    continue;
                InkOver found{ a.text, b.text };
                for (const Ink& g : a.ink)
                    for (const Ink& k : b.ink)
                    {
                        if (k.at <= g.at)
                            continue;   // (each two once; in one word, the later letter over the earlier)
                        const float x0 = std::max(g.x0, k.x0), x1 = std::min(g.x1, k.x1), y0 = std::max(g.y0, k.y0), y1 = std::min(g.y1, k.y1);
                        const float edge = g.texel + k.texel, deep = std::min(x1 - x0, y1 - y0);
                        if (deep <= edge)
                            continue;
                        const bool under = hidden(g, k, x0, y0, x1, y1);
                        if (under && !covered)
                            continue;
                        found.hidden = found.hidden && under;
                        ++found.pairs;
                        if (deep > found.px)
                            found.px = deep, found.x = x0, found.y = y0;
                    }
                if (found.pairs > 0)
                    out.push_back(std::move(found));
            }
        return out;
    }

    // The deepest of them that touches `where`, in words, the covered ones too; empty: none.
    inline std::string inkOverInk(const funkgui::PrimList& list, const funkgui::Rect& where)
    {
        const std::vector<InkOver> all = textOver(list, true);
        const InkOver* worst = nullptr;
        for (const InkOver& o : all)
            if (where.contains({ o.x, o.y }) && (worst == nullptr || o.px > worst->px))
                worst = &o;
        return worst == nullptr ? std::string() : worst->words();
    }
}
