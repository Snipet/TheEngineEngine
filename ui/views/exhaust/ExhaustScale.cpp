// ui/views/exhaust/ExhaustScale.cpp: see ExhaustScale.h.
#include "ExhaustScale.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

namespace tee::ui::exhaust
{
    using funkgui::Canvas;
    using funkgui::Point;
    using funkgui::Rect;
    using Ink = ScaleText::Ink;
    using Look = ScalePipe::Look;
    using Kind = ChainPipe::Kind;

    namespace
    {
        constexpr float kJoint = 16.0f;       // a joint's room, px: no length
        constexpr float kTurbine = 44.0f;     // with a turbine in it
        constexpr float kTextH = 12.0f;       // a number's height
        constexpr float kFill = 0.22f;        // a pipe's inside: this much of its walls' tint
        constexpr float kEnds = 104.0f;       // right of the last end: its arcs, its place, its level

        std::string mm(const Units& u, double v)
        {
            // whole millimetres (a bore under 10 mm: tenths); another unit's own digits
            const bool metric = std::string_view(u.unit(Quantity::length).name) == "mm";
            return u.number(Quantity::length, v, metric ? (v < 0.010 ? 1 : 0) : -1);
        }
        Ink inkOf(const Size& s) { return s.derived ? Ink::derived : Ink::stated; }

        std::string sideWord(const ExhaustBuild& b, int s) { return b.sides == 2 ? (s == 0 ? ", LEFT" : ", RIGHT") : ""; }
        std::string at(const char* base, int i) { return std::string(base) + "[" + std::to_string(i) + "]"; }

        // The ports from the top: those of one collector together, in the ports' order.
        std::vector<int> portOrder(const ExhaustBuild& b)
        {
            std::vector<int> out;
            for (int i = 0; i < b.ports; ++i)
                out.push_back(i);
            const auto rank = [&](int i) {
                const int c = b.portTo[static_cast<std::size_t>(i)];
                if (c < 0)
                    return 1000;
                // (collectors that merge into one stand together, before the next)
                const int to = b.colTo[static_cast<std::size_t>(c)];
                return (to >= 2 ? std::min(b.colTo[static_cast<std::size_t>(to - 2)], 1) : to) * 100 + c;
            };
            std::stable_sort(out.begin(), out.end(), [&](int a, int c) { return rank(a) < rank(c); });
            return out;
        }

        class Layout
        {
        public:
            Layout(const ExhaustBuild& build, const ExhaustSizes& sizes, const Rect& d, const Units& units, Geo& geo)
                : b(build), z(sizes), u(units), g(geo), area(d), order(portOrder(build))
            {
                for (int c = 0; c < kCollectors; ++c)
                    if (b.colOn[static_cast<std::size_t>(c)])
                        (b.colFed[static_cast<std::size_t>(c)] ? merges : firsts).push_back(c);
                for (int i = 0; i < b.ports; ++i)
                {
                    const PrimarySize& p = z.prim[static_cast<std::size_t>(i)];
                    longest = std::max(longest, p.built);
                    widest = std::max({ widest, p.bore.v, p.stepBore });
                }
                for (const int c : firsts)
                {
                    longestCol = std::max(longestCol, z.colLen[static_cast<std::size_t>(c)].v);
                    widestCol = std::max(widestCol, z.colBore[static_cast<std::size_t>(c)].v);
                }
                for (const int c : merges)
                    longestMerge = std::max(longestMerge, z.colLen[static_cast<std::size_t>(c)].v);
            }

            ScaleGeo run()
            {
                g = Geo{};
                g.diagram = area;
                const bool chain = b.sideOn[0] || b.sideOn[1];
                // the header has the room its rows want, and no more than leaves the system its own
                const float share = !chain ? 1.0f : std::clamp(0.30f + 0.028f * static_cast<float>(b.ports), 0.40f, 0.58f);
                const Rect head{ area.x, area.y, area.w, area.h * share - (chain ? 10.0f : 0.0f) };
                header(head);
                if (chain)
                {
                    s.system = { area.x, area.y + area.h * share, area.w, area.h * (1.0f - share) };
                    system(s.system);
                }
                else   // open stacks alone: the pulses ride the header's own
                {
                    Piece way;
                    way.metres = b.primLen[0];
                    way.pts = { { g.headX, g.portY[0] }, { g.primEnd[0], g.portY[0] } };
                    g.path.push_back(way);
                    g.pathMetres = way.metres;
                }
                return std::move(s);
            }

        private:
            const ExhaustBuild& b;
            const ExhaustSizes& z;
            const Units& u;
            Geo& g;
            Rect area;
            std::vector<int> order, firsts, merges;
            double longest = 0.0, widest = 0.0, longestCol = 0.0, widestCol = 0.0, longestMerge = 0.0;
            ScaleGeo s;

            void say(float x, float y, int align, std::vector<ScaleText::Piece> pieces, int patch = -1)
            {
                s.texts.push_back({ x, y, align, std::move(pieces), patch });
            }
            void line(Point a, Point c, bool dotted = false, std::string id = {}) { s.lines.push_back({ a, c, dotted, std::move(id) }); }
            // A joint's line from a to c, turning up or down in the gap before c.
            void hit(const Rect& r, std::string id, std::string name)
            {
                const float grow = std::max(0.0f, 14.0f - r.h) * 0.5f;
                g.hits.push_back({ { r.x, r.y - grow, r.w, r.h + 2.0f * grow }, std::move(id), std::move(name) });
            }
            // A pipe on the scale k; its px length.
            float pipe(bool inHeader, const std::string& id, int slot, int section, float x, float y, double len, double bore, float k,
                       Look look = Look::pipe)
            {
                ScalePipe p;
                p.id = id;
                p.slot = slot;
                p.section = section;
                p.x = x;
                p.y = y;
                p.len = static_cast<float>(len) * k;
                p.bore = static_cast<float>(bore) * k;
                p.metres = len;
                p.metresBore = bore;
                p.look = look;
                p.header = inHeader;
                s.pipes.push_back(p);
                return p.len;
            }
            std::vector<ScaleText::Piece> sizeText(const Size& len, const Size& bore) const
            {
                return { { mm(u, len.v), inkOf(len) }, { " x ", Ink::word }, { mm(u, bore.v), inkOf(bore) } };
            }
            // A text's width, near enough to lay out by (look::kUnit's figures are all one width).
            static float widthOf(const std::vector<ScaleText::Piece>& t)
            {
                std::size_t n = 0;
                for (const ScaleText::Piece& q : t)
                    n += q.s.size();
                return 6.4f * static_cast<float>(n);
            }
            std::vector<ScaleText::Piece> primaryText(int i) const
            {
                const PrimarySize& p = z.prim[static_cast<std::size_t>(i)];
                std::vector<ScaleText::Piece> t = sizeText(p.length, p.bore);
                // stated 600 is built 564 on cylinder 1: the pipe is drawn as built, and says so
                if (!p.length.derived && mm(u, p.built) != mm(u, p.length.v))
                    t.push_back({ "  built " + mm(u, p.built), Ink::word });
                return t;
            }
            void scaleTitle(const Rect& r, const char* title, float k, const char* rest)
            {
                const std::string unit = u.unit(Quantity::length).name;
                const std::string t = "1 px = " + u.number(Quantity::length, 1.0 / static_cast<double>(k), unit == "mm" ? 1 : 3) + " " + unit + rest;
                say(r.x, r.y, -1, { { std::string(title) + "   ", Ink::stated }, { t, Ink::derived } });
            }

            // ---- the header, closer ----------------------------------------------------------------------------------
            void header(const Rect& r)
            {
                const float left = 30.0f, top = r.y + 20.0f, room = r.h - 22.0f;
                const bool stacks = firsts.empty();
                const float across = r.w - left - (stacks ? kEnds + 40.0f : kJoint + 6.0f);
                const float rows = static_cast<float>(std::max(1, b.ports));
                float k = across / static_cast<float>(std::max(0.05, longest + longestCol));
                k = std::min(k, room / rows / static_cast<float>(std::max(0.005, widest) * 1.3));
                if (!firsts.empty())
                    k = std::min(k, room / static_cast<float>(firsts.size()) / static_cast<float>(widestCol * 1.2));
                s.headerScale = k;
                g.scale = k;
                const float pitch = std::min(room / rows, 62.0f);
                const float x0 = r.x + left, y0 = top + (room - pitch * rows) * 0.5f;
                s.headX = g.headX = x0;
                // the joint past the longest primary, and past the longest number of one shorter than its number
                float reach = static_cast<float>(longest) * k;
                for (int i = 0; i < b.ports; ++i)
                    if (const float w = widthOf(primaryText(i)) + 8.0f; w > static_cast<float>(z.prim[static_cast<std::size_t>(i)].built) * k)
                        reach = std::max(reach, w);
                const float joint = x0 + reach + 4.0f, mouth = joint - 4.0f + kJoint;
                scaleTitle(r, "HEADER, CLOSER", k, stacks ? ". Strong: stated. Faint: derived. Lengths and bores alike" : ". Strong sizes are stated, faint ones derived");
                for (std::size_t row = 0; row < order.size(); ++row)
                {
                    const int i = order[row];
                    const auto ip = static_cast<std::size_t>(i);
                    const PrimarySize& p = z.prim[ip];
                    const float y = y0 + pitch * (static_cast<float>(row) + 0.5f);
                    g.portY[ip] = y;
                    g.order[row] = i;
                    const std::string id = at("exhaust.primary", i);
                    float x = x0;
                    const double before = p.stepAt > 0.0 ? p.built * p.stepAt : p.built;
                    x += pipe(true, id, i, kPrim, x, y, before, p.bore.v, k);
                    if (p.stepAt > 0.0)
                        x += pipe(true, id, 16 + i, kPrim, x, y, p.built - before, p.stepBore, k);
                    g.primEnd[ip] = x;
                    const float half = static_cast<float>(std::max(p.bore.v, p.stepBore)) * k * 0.5f;
                    hit({ x0, y - half, x - x0, 2.0f * half }, id, "PRIMARY " + std::to_string(i + 1));
                    char n[16];
                    std::snprintf(n, sizeof n, "%d", i + 1);
                    say(x0 - 7.0f, y - 6.0f, 1, { { n, Ink::stated } });
                    std::vector<ScaleText::Piece> t = primaryText(i);
                    const int patch = 2.0f * half < kTextH + 4.0f ? kSections : kPrim;
                    if (widthOf(t) + 8.0f > x - x0)   // longer than its pipe: from the port on, over the ground
                        say(x0 + 4.0f, y - kTextH * 0.5f, -1, std::move(t), kSections);
                    else
                        say((x0 + x) * 0.5f, y - kTextH * 0.5f, 0, std::move(t), patch);
                    const int c = b.portTo[ip];
                    if (c < 0)
                        s.stacks.push_back({ x, y });
                    else
                        line({ x + 2.0f, y }, { joint, y }, true);
                }
                for (const int c : firsts)
                {
                    const auto cp = static_cast<std::size_t>(c);
                    float sum = 0;
                    int n = 0;
                    for (int i = 0; i < b.ports; ++i)
                        if (b.portTo[static_cast<std::size_t>(i)] == c)
                        {
                            sum += g.portY[static_cast<std::size_t>(i)];
                            n += 1;
                        }
                    const float y = sum / static_cast<float>(std::max(1, n));
                    const std::string id = at("exhaust.collector", c);
                    for (int i = 0; i < b.ports; ++i)
                        if (b.portTo[static_cast<std::size_t>(i)] == c)
                            line({ joint, g.portY[static_cast<std::size_t>(i)] }, { mouth, y }, false, id);
                    const float d = static_cast<float>(z.colBore[cp].v) * k;
                    if (z.volBore[cp] > 0.0)
                        pipe(true, id, 40 + c, kColl, mouth, y, 0.06, z.volBore[cp], k, Look::chamber);
                    const float len = pipe(true, id, 32 + c, kColl, mouth, y, z.colLen[cp].v, z.colBore[cp].v, k);
                    g.colX[cp] = mouth;
                    g.colY[cp] = y;
                    g.colExit[cp] = mouth + len;
                    hit({ mouth, y - d * 0.5f, len, d }, id, (z.volBore[cp] > 0.0 ? "LOG MANIFOLD " : "COLLECTOR ") + std::to_string(c + 1));
                    say(mouth + len * 0.5f, y - kTextH * 0.5f, 0, sizeText(z.colLen[cp], z.colBore[cp]), d < kTextH + 4.0f ? kSections : kColl);
                }
            }

            // ---- the whole system --------------------------------------------------------------------------------------
            void system(const Rect& r)
            {
                const bool turbines = b.turbos != Turbos::none;
                const float gap = turbines ? kTurbine : kJoint;
                const bool after = b.cross != 0 && z.crossAt == 1;
                // the chains: with a crossover after the main pipes both go on from the longer one's end
                double mainMax = 0.0, rest = 0.0, whole = 0.0, canWidest = 0.0;
                for (int i = 0; i < b.sides; ++i)
                {
                    const SideSize& side = z.side[static_cast<std::size_t>(i)];
                    if (side.chain.empty())
                        continue;
                    const double main = side.chain.front().length.v;
                    mainMax = std::max(mainMax, main);
                    rest = std::max(rest, side.length() - main);
                    whole = std::max(whole, side.length());
                    for (const ChainPipe& p : side.chain)
                        canWidest = std::max(canWidest, p.bore.v);
                }
                const double chain = after ? mainMax + rest : whole;
                const float gaps = kJoint + gap + (merges.empty() ? 0.0f : kJoint) + (after ? kJoint : 0.0f);
                const std::vector<std::string> words = notes(r.w);
                const float x0 = r.x + 8.0f, top = r.y + 18.0f, room = r.bottom() - 28.0f - kTextH * static_cast<float>(words.size()) - top;
                const float bottom = top + room;
                float k = (r.w - 8.0f - gaps - kEnds) / static_cast<float>(longest + longestCol + longestMerge + chain);
                const float lanes = static_cast<float>(b.sides);
                k = std::min(k, room / lanes * 0.42f / static_cast<float>(std::max(0.02, canWidest)));
                k = std::min(k, room / static_cast<float>(std::max(1, b.ports)) / static_cast<float>(std::max(0.005, widest) * 1.05));
                s.systemScale = k;
                scaleTitle(r, "WHOLE SYSTEM", k, ", lengths and bores alike");
                if (b.sides == 2)
                    g.laneY = { top + room * 0.25f, top + room * 0.75f };
                else
                    g.laneY = { top + room * 0.5f, top + room * 0.5f };

                // the primaries, close together
                const float rows = static_cast<float>(std::max(1, b.ports));
                const float pitch = std::min(room / rows, static_cast<float>(widest) * k * 1.9f + 1.0f);
                const float y0 = top + (room - pitch * rows) * 0.5f;
                std::array<float, kPorts> py{};
                for (std::size_t row = 0; row < order.size(); ++row)
                {
                    const int i = order[row];
                    const auto ip = static_cast<std::size_t>(i);
                    const PrimarySize& p = z.prim[ip];
                    py[ip] = y0 + pitch * (static_cast<float>(row) + 0.5f);
                    float x = x0;
                    const double before = p.stepAt > 0.0 ? p.built * p.stepAt : p.built;
                    x += pipe(false, at("exhaust.primary", i), i, kPrim, x, py[ip], before, p.bore.v, k);
                    if (p.stepAt > 0.0)
                        x += pipe(false, at("exhaust.primary", i), 16 + i, kPrim, x, py[ip], p.built - before, p.stepBore, k);
                }

                // the collectors by what they feed, side by side about its lane
                const float joint1 = x0 + static_cast<float>(longest) * k, mouth = joint1 + kJoint;
                const float joint2 = mouth + static_cast<float>(longestCol) * k;
                const float merge = joint2 + (merges.empty() ? 0.0f : kJoint);
                const float joint3 = merge + static_cast<float>(longestMerge) * k;
                std::array<float, kCollectors> cy{};
                const auto laneOf = [&](int c) { return g.laneY[static_cast<std::size_t>(std::clamp(b.colTo[static_cast<std::size_t>(c)], 0, b.sides - 1))]; };
                const auto spreadAbout = [&](const std::vector<int>& cs, float y) {
                    double wide = 0.0;
                    for (const int c : cs)
                        wide = std::max({ wide, z.colBore[static_cast<std::size_t>(c)].v, z.volBore[static_cast<std::size_t>(c)] });
                    const float step = std::min(static_cast<float>(wide) * k + 6.0f, room / lanes / static_cast<float>(cs.size()));
                    for (std::size_t j = 0; j < cs.size(); ++j)
                        cy[static_cast<std::size_t>(cs[j])] = y + step * (static_cast<float>(j) - 0.5f * static_cast<float>(cs.size() - 1));
                };
                for (int side = 0; side < b.sides; ++side)
                {
                    std::vector<int> here, seconds;
                    for (const int c : merges)
                        if (std::min(b.colTo[static_cast<std::size_t>(c)], b.sides - 1) == side)
                            seconds.push_back(c);
                    for (const int c : firsts)
                    {
                        const int to = b.colTo[static_cast<std::size_t>(c)];
                        if (std::min(to >= 2 ? b.colTo[static_cast<std::size_t>(to - 2)] : to, b.sides - 1) == side)
                            here.push_back(c);
                    }
                    if (!here.empty())
                        spreadAbout(here, g.laneY[static_cast<std::size_t>(side)]);
                    if (!seconds.empty())
                        spreadAbout(seconds, g.laneY[static_cast<std::size_t>(side)]);
                }
                for (int i = 0; i < b.ports; ++i)
                {
                    const auto ip = static_cast<std::size_t>(i);
                    const int c = b.portTo[ip];
                    if (c < 0)
                        continue;
                    const float x = x0 + static_cast<float>(z.prim[ip].built) * k;
                    line({ x + 1.0f, py[ip] }, { joint1 + 2.0f, py[ip] }, true);
                    line({ joint1 + 2.0f, py[ip] }, { mouth, cy[static_cast<std::size_t>(c)] });
                }
                const auto collector = [&](int c, float x, float right, int section) {
                    const auto cp = static_cast<std::size_t>(c);
                    const float d = static_cast<float>(z.colBore[cp].v) * k;
                    const std::string id = at("exhaust.collector", c);
                    if (z.volBore[cp] > 0.0)
                        pipe(false, id, 40 + c, section, x, cy[cp], 0.06, z.volBore[cp], k, Look::chamber);
                    const float len = pipe(false, id, 32 + c, section, x, cy[cp], z.colLen[cp].v, z.colBore[cp].v, k);
                    hit({ x, cy[cp] - d * 0.5f, len, d }, id, (b.colFed[cp] ? "MERGE " : "COLLECTOR ") + std::to_string(c + 1));
                    if (x + len + 1.0f < right)
                        line({ x + len + 1.0f, cy[cp] }, { right, cy[cp] }, true);
                };
                for (const int c : firsts)
                {
                    const auto cp = static_cast<std::size_t>(c);
                    const int to = b.colTo[cp];
                    const float right = to >= 2 ? joint2 : joint3;
                    collector(c, mouth, right, kColl);
                    if (to >= 2)
                        line({ joint2, cy[cp] }, { merge, cy[static_cast<std::size_t>(to - 2)] });
                }
                for (const int c : merges)
                {
                    const auto cp = static_cast<std::size_t>(c);
                    collector(c, merge, joint3, kMerge);
                    const float len = static_cast<float>(z.colLen[cp].v) * k;
                    say(merge + len * 0.5f, cy[cp] + static_cast<float>(z.colBore[cp].v) * k * 0.5f + 3.0f, 0, sizeText(z.colLen[cp], z.colBore[cp]));
                }

                // into the sides, through the turbines
                const float start = joint3 + gap;
                std::vector<int> direct;
                for (const std::vector<int>* cs : { &firsts, &merges })
                    for (const int c : *cs)
                        if (b.colTo[static_cast<std::size_t>(c)] < 2)
                            direct.push_back(c);
                turbinesAt(joint3 + gap * 0.5f, k, room);
                for (const int c : direct)
                {
                    const Point from{ joint3, cy[static_cast<std::size_t>(c)] };
                    if (s.turbines.empty())
                        line(from, { start, laneOf(c) });
                    else
                    {
                        const Housing& h = nearest(from.y);
                        line(from, { h.x - h.r, h.y });
                    }
                }
                for (const Housing& h : s.turbines)
                    for (int side = 0; side < b.sides; ++side)
                        if (b.sideOn[static_cast<std::size_t>(side)]
                            && (h.side == side || b.turbos == Turbos::one || b.turbos == Turbos::sequential || b.turbos == Turbos::compound)
                            && !(b.turbos == Turbos::compound && &h == &s.turbines.front()))
                            line({ h.x + h.r, h.y }, { start, g.laneY[static_cast<std::size_t>(side)] });

                for (int side = 0; side < b.sides; ++side)
                    if (b.sideOn[static_cast<std::size_t>(side)] && !z.side[static_cast<std::size_t>(side)].chain.empty())
                        lane(side, start, start + static_cast<float>(mainMax) * k, after, k, room / lanes);
                g.laneX = g.chainX = start;
                if (b.cross != 0)
                    crossover(after ? start + static_cast<float>(mainMax) * k + kJoint * 0.5f : start - 3.0f, k);
                ruler(x0, bottom + 14.0f, k, { longest, longestCol, longestMerge, after ? mainMax : chain, after ? rest : 0.0 },
                      { kJoint, merges.empty() ? 0.0f : kJoint, gap, after ? kJoint : 0.0f, 0.0f });
                for (std::size_t i = 0; i < words.size(); ++i)
                    say(r.x, r.bottom() - 10.0f - kTextH * static_cast<float>(words.size() - 1 - i), -1, { { words[i], Ink::derived } });
                path(x0, py, mouth, merge, cy);
            }

            void turbinesAt(float x, float k, float room)
            {
                (void)k;
                const float mid = (g.laneY[0] + g.laneY[static_cast<std::size_t>(b.sides - 1)]) * 0.5f, r = 9.0f;
                const auto lane = [&](int i) {
                    return b.sides == 2 ? g.laneY[static_cast<std::size_t>(i)] : mid + (i == 0 ? -1.0f : 1.0f) * std::min(14.0f, room * 0.2f);
                };
                const auto add = [&](float hx, float hy, float hr, int side) { s.turbines.push_back({ hx, hy, hr, std::min(side, b.sides - 1) }); };
                switch (b.turbos)
                {
                    case Turbos::none: return;
                    case Turbos::one: add(x, mid, r, 0); break;
                    case Turbos::perBank: add(x, lane(0), r, 0); add(x, lane(1), r, 1); break;
                    case Turbos::sequential: add(x, mid - 11.0f, r, 0); add(x, mid + 11.0f, r, 1); break;
                    case Turbos::compound: add(x - 9.0f, mid, r, 0); add(x + 9.0f, mid, r * 0.8f, 0); break;
                    case Turbos::fourPerBank:
                        for (int i = 0; i < 2; ++i)
                            for (const float dy : { -7.0f, 7.0f })
                                add(x, lane(i) + (b.sides == 2 ? dy : dy * 0.9f), 6.0f, i);
                        break;
                }
                for (std::size_t i = 0; i < s.turbines.size(); ++i)
                {
                    const Housing& h = s.turbines[i];
                    hit({ h.x - h.r - 1.0f, h.y - h.r - 1.0f, 2.0f * h.r + 2.0f, 2.0f * h.r + 2.0f }, "boost",
                        s.turbines.size() > 1 ? "TURBINE " + std::to_string(i + 1) : "TURBINE");
                }
            }
            const Housing& nearest(float y) const
            {
                const Housing* best = &s.turbines.front();
                for (const Housing& h : s.turbines)
                    if (std::fabs(h.y - y) < std::fabs(best->y - y) && b.turbos != Turbos::compound)
                        best = &h;
                return *best;
            }

            // One side: every pipe of its chain from x on; the stub beside it, the bypass over its can.
            void lane(int side, float x, float mainEnd, bool after, float k, float height)
            {
                const auto sp = static_cast<std::size_t>(side);
                const SideSize& z1 = z.side[sp];
                const float y = g.laneY[sp], out = b.sides == 2 && side == 1 ? 1.0f : -1.0f;   // away from the other side
                const int base = 48 + side * 15;
                const std::string word = sideWord(b, side);
                const float half = static_cast<float>(z1.chain.front().bore.v) * k * 0.5f;
                // numbers under the pipe, words over it
                const float below = y + std::max(half, 3.0f) + 3.0f, above = y - std::max(half, 3.0f) - kTextH - 2.0f;
                float canFrom = -1.0f, canTo = 0.0f, canHalf = 0.0f, tubeFrom = -1.0f, tubeTo = 0.0f;
                double canLen = 0.0;
                static const char* const kMuf[] = { "", "STRAIGHT-THROUGH", "CHAMBERED", "THREE-PASS" };
                const float canWord = 6.4f * static_cast<float>(std::string_view(kMuf[b.muf[sp]]).size() + 6);
                bool canDerived = true;
                for (const ChainPipe& p : z1.chain)
                {
                    const float len = static_cast<float>(p.length.v) * k, d = static_cast<float>(p.bore.v) * k;
                    const auto part = [&](const char* what, int section, Look look = Look::pipe) {
                        pipe(false, at(what, side), base + p.slot, section, x, y, p.length.v, p.bore.v, k, look);
                    };
                    switch (p.kind)
                    {
                        case Kind::main:
                        {
                            part("exhaust.main", kMain);
                            hit({ x, y - d * 0.5f, len, d }, at("exhaust.main", side), "MAIN PIPE" + word);
                            const bool cat = b.conv[sp] != 0;
                            const char* catWord = b.conv[sp] == 2 ? "HIGH-FLOW CONVERTER" : "CONVERTER";
                            if (cat)
                            {
                                s.cat[sp] = x + 4.0f;
                                hit({ x, y - std::max(d, 14.0f) * 0.5f, 22.0f, std::max(d, 14.0f) }, at("exhaust.converter", side), catWord + word);
                                if (len > 90.0f)
                                    say(x + (b.cross != 0 && !after ? 10.0f : 0.0f), above, -1, { { catWord, Ink::word } });
                            }
                            if (len > (cat ? 230.0f : 60.0f))
                                say(x + len * 0.5f, above, 0, { { "MAIN PIPE", Ink::word } });
                            say(x + len * 0.5f, below, 0, sizeText(p.length, p.bore));
                            if (after)
                            {
                                if (x + len + 1.0f < mainEnd)
                                    line({ x + len + 1.0f, y }, { mainEnd, y }, true);
                                line({ mainEnd, y }, { mainEnd + kJoint, y });
                                x = mainEnd + kJoint - len;
                            }
                            break;
                        }
                        case Kind::post: part("exhaust.crossover", kLink); break;
                        case Kind::link:
                        case Kind::bottle:
                        {
                            const bool bottle = p.kind == Kind::bottle;
                            part("exhaust.resonator", kLink, bottle ? Look::core : Look::pipe);
                            if (bottle)
                            {
                                hit({ x, y - d, len, 2.0f * d }, at("exhaust.resonator", side), "PACKED BOTTLE" + word);
                                if (len > 44.0f)
                                    say(x + len * 0.5f, above - half, 0, { { "BOTTLE", Ink::word } });
                                break;
                            }
                            // the stub laid along its pipe, on the outer side, from its tee
                            const float sb = static_cast<float>(z1.stubBore.v) * k, sl = static_cast<float>(z1.stub.v) * k;
                            const float cl = static_cast<float>(z1.chamber) * k, cb = static_cast<float>(z1.chamberBore) * k;
                            const float sy = y + out * (half + std::max(sb, cb) * 0.5f + kTextH + 5.0f);
                            const std::string id = at("exhaust.resonator", side);
                            line({ x + 1.0f, y + out * half }, { x + 1.0f, sy }, false, id);
                            pipe(false, id, base + 2, kLink, x, sy, z1.stub.v, z1.stubBore.v, k);
                            if (z1.chamber > 0.0)
                                pipe(false, id, base + 3, kLink, x + sl, sy, z1.chamber, z1.chamberBore, k, Look::can);
                            const float h = std::max(sb, cb);
                            hit({ x, sy - h * 0.5f, sl + cl, h }, id, (z1.chamber > 0.0 ? "HELMHOLTZ" : "QUARTER-WAVE") + word);
                            std::vector<ScaleText::Piece> t{ { z1.chamber > 0.0 ? "NECK " : "STUB ", Ink::word } };
                            for (ScaleText::Piece& q : sizeText(z1.stub, z1.stubBore))
                                t.push_back(std::move(q));
                            say(x - 5.0f, sy - kTextH * 0.5f, 1, std::move(t));
                            break;
                        }
                        case Kind::tube:
                        case Kind::can:
                        case Kind::core:
                            part("exhaust.muffler", kMuff, p.kind == Kind::can ? Look::can : p.kind == Kind::core ? Look::core : Look::pipe);
                            if (p.slot == 14 || p.slot == 9)   // a bypass's own two tubes, where the pipe splits and joins
                            {
                                tubeFrom = tubeFrom < 0.0f ? x : tubeFrom;
                                tubeTo = x + len;
                                break;
                            }
                            canFrom = canFrom < 0.0f ? x : canFrom;
                            canTo = x + len;
                            canHalf = std::max(canHalf, d * (p.kind == Kind::core ? 1.0f : 0.5f));
                            canLen += p.length.v;
                            canDerived = canDerived && p.length.derived;
                            break;
                        case Kind::tail:
                        {
                            part("exhaust.tail", kTail);
                            const float tip = static_cast<float>(z1.tip) * k;
                            if (z1.tip > 0.0)
                                for (int m = 0; m < 2; ++m)
                                    pipe(false, at("exhaust.tail", side), base + 12 + m, kTail, x + len,
                                         y + (m == 0 ? -1.0f : 1.0f) * (static_cast<float>(z1.tipBore) * k * 0.5f + 1.0f), z1.tip, z1.tipBore, k);
                            hit({ x, y - d * 0.5f, len + tip + 24.0f, d }, at("exhaust.tail", side), "TAIL" + word);
                            const std::vector<ScaleText::Piece> t = sizeText(p.length, p.bore);
                            const float mid = std::max(x + len * 0.5f, canTo + 24.0f);
                            // (beside its own end where the can's word or a bypass has the place under it)
                            if ((canFrom >= 0.0f && out < 0.0f && canFrom + canWord > mid - widthOf(t) * 0.5f - 6.0f) || (out > 0.0f && z1.bypass.v > 0.0))
                                say(x + len + tip + 28.0f, y + 17.0f, -1, t);
                            else
                                say(mid, below, 0, t);
                            s.end[sp] = { x + len + tip, y };
                            g.tailX0 = x;
                            g.endX = std::max(g.endX, x + len + tip);
                            break;
                        }
                    }
                    x += len;
                }
                if (canFrom >= 0.0f)
                {
                    hit({ canFrom, y - canHalf, canTo - canFrom, 2.0f * canHalf }, at("exhaust.muffler", side), std::string(kMuf[b.muf[sp]]) + " MUFFLER" + word);
                    // the word and the can's whole length on the side away from a bypass
                    const float ty = out < 0.0f ? y + canHalf + 3.0f : y - canHalf - kTextH - 2.0f;
                    say(canFrom, ty, -1, { { std::string(kMuf[b.muf[sp]]) + " ", Ink::word }, { mm(u, canLen), canDerived ? Ink::derived : Ink::stated } });
                }
                if (z1.bypass.v > 0.0 && tubeFrom >= 0.0f)
                {
                    const float bb = static_cast<float>(z1.bypassBore.v) * k, by = y + out * std::min(canHalf + bb * 0.5f + 6.0f, height * 0.5f - 16.0f);
                    const std::string id = at("exhaust.bypass", side);
                    pipe(false, id, base + 10, kMuff, tubeFrom, by, z1.bypass.v, z1.bypassBore.v, k);
                    line({ tubeFrom + 1.0f, y + out * half }, { tubeFrom + 1.0f, by }, false, id);
                    line({ tubeTo - 1.0f, y + out * half }, { tubeTo - 1.0f, by }, false, id);
                    hit({ tubeFrom, by - bb * 0.5f, tubeTo - tubeFrom, bb }, id, "BYPASS VALVE" + word);
                    s.valve[sp] = { tubeFrom + 12.0f, by };
                }
            }

            // An H at its length between the lanes, or an X, which is a joint.
            void crossover(float x, float k)
            {
                const float mid = (g.laneY[0] + g.laneY[1]) * 0.5f;
                const std::string id = "exhaust.crossover";
                if (b.cross == 1)
                {
                    // (its length may be more than the lanes are apart: then it is drawn at the lanes' distance, and its number says)
                    const float len = std::min(static_cast<float>(z.crossLen.v) * k, g.laneY[1] - g.laneY[0]);
                    const float w = std::max(static_cast<float>(z.crossBore.v) * k, 1.0f);
                    line({ x, g.laneY[0] }, { x, mid - len * 0.5f }, true);
                    line({ x, mid + len * 0.5f }, { x, g.laneY[1] }, true);
                    s.lines.push_back({ { x - w * 0.5f, mid - len * 0.5f }, { x - w * 0.5f, mid + len * 0.5f }, false, id });
                    s.lines.push_back({ { x + w * 0.5f, mid - len * 0.5f }, { x + w * 0.5f, mid + len * 0.5f }, false, id });
                    hit({ x - 7.0f, mid - len * 0.5f, 14.0f, len }, id, "H-PIPE");
                    std::vector<ScaleText::Piece> t{ { "H-PIPE ", Ink::word } };
                    for (ScaleText::Piece& q : sizeText(z.crossLen, z.crossBore))
                        t.push_back(std::move(q));
                    say(x + w * 0.5f + 8.0f, mid - kTextH * 0.5f, -1, std::move(t));
                    return;
                }
                line({ x - 6.0f, g.laneY[0] }, { x + 6.0f, g.laneY[1] }, false, id);
                line({ x + 6.0f, g.laneY[0] }, { x - 6.0f, g.laneY[1] }, false, id);
                hit({ x - 7.0f, g.laneY[0] + 9.0f, 14.0f, g.laneY[1] - g.laneY[0] - 18.0f }, id, "X-PIPE");
                say(x + 12.0f, mid - kTextH * 0.5f, -1, { { "X-PIPE", Ink::word } });
            }

            // Metres from the port, half a metre a tick; it stops at each joint and goes on after it.
            void ruler(float x, float y, float k, std::array<double, 5> stretch, std::array<float, 5> gapAfter)
            {
                double at = 0.0;
                for (std::size_t i = 0; i < stretch.size(); ++i)
                {
                    if (stretch[i] > 0.0)
                    {
                        const float w = static_cast<float>(stretch[i]) * k;
                        line({ x, y }, { x + w, y });
                        for (int t = static_cast<int>(std::ceil(at * 2.0 - 1e-6)); t * 0.5 <= at + stretch[i] + 1e-6; ++t)
                        {
                            const float tx = x + static_cast<float>(t * 0.5 - at) * k;
                            line({ tx, y - (t % 2 == 0 ? 5.0f : 3.0f) }, { tx, y });
                            if (t % 2 == 0)
                                say(tx, y - 17.0f, t == 0 ? -1 : 0, { { t == 0 ? "0" : std::to_string(t / 2) + " m", Ink::derived } });
                        }
                        at += stretch[i];
                        x += w;
                    }
                    x += gapAfter[i];
                }
            }

            // What the drawing leaves out or cannot know, in words: a line, or as many as it takes.
            std::vector<std::string> notes(float width) const
            {
                std::string t = "Not drawn: bends, the car";
                if (z.gate)
                    t += ", the wastegate's pipe";
                t += ". No length: joints";
                if (b.turbos != Turbos::none)
                    t += ", turbines";
                bool cats = false, core = false, pass = false;
                for (std::size_t i = 0; i < kSides; ++i)
                {
                    cats = cats || (b.sideOn[i] && b.conv[i] != 0);
                    core = core || (b.sideOn[i] && (b.muf[i] == 1 || b.res[i] == 3));
                    pass = pass || (b.sideOn[i] && b.muf[i] == 3);
                }
                if (cats)
                    t += ", converters";
                t += ".";
                std::vector<std::string> says{ t };
                if (z.narrowed)
                    says.push_back("The collectors' pipes run narrower than drawn: this boost model's turbine.");
                if (core)
                    says.push_back("A packed shell's size is not known.");
                if (pass)
                    says.push_back("A three-pass is shown unfolded.");
                std::vector<std::string> lines;
                for (const std::string& one : says)
                    if (!lines.empty() && 6.4f * static_cast<float>(lines.back().size() + 1 + one.size()) <= width)
                        lines.back() += " " + one;
                    else
                        lines.push_back(one);
                return lines;
            }

            // Cylinder 1's way to its tail, for the pressure that rides it: each pipe its own length, the joints none.
            void path(float x0, const std::array<float, kPorts>& py, float mouth, float merge, const std::array<float, kCollectors>& cy)
            {
                const auto add = [&](float x, float y, double metres, float k) {
                    Piece p;
                    p.metres = static_cast<float>(metres);
                    p.pts = { { x, y }, { x + static_cast<float>(metres) * k, y } };
                    g.path.push_back(p);
                    g.pathMetres += p.metres;
                };
                const float k = s.systemScale;
                add(x0, py[0], z.prim[0].built, k);
                int c = b.portTo[0];
                if (c < 0)
                    return;
                add(mouth, cy[static_cast<std::size_t>(c)], z.colLen[static_cast<std::size_t>(c)].v, k);
                if (b.colTo[static_cast<std::size_t>(c)] >= 2)
                {
                    c = b.colTo[static_cast<std::size_t>(c)] - 2;
                    add(merge, cy[static_cast<std::size_t>(c)], z.colLen[static_cast<std::size_t>(c)].v, k);
                }
                const int side = std::clamp(b.colTo[static_cast<std::size_t>(c)], 0, b.sides - 1), base = 48 + side * 15;
                const float y = g.laneY[static_cast<std::size_t>(side)];
                for (const ScalePipe& p : s.pipes)   // the chain's own, in its order (not what stands beside it)
                    if (!p.header && p.slot >= base && p.slot < base + 15 && std::fabs(p.y - y) < 0.01f)
                        add(p.x, p.y, p.metres, k);
            }
        };
    }

    std::string ScaleText::text() const
    {
        std::string out;
        for (const Piece& p : pieces)
            out += p.s;
        return out;
    }

    ScaleGeo layoutScale(const ExhaustBuild& b, const ExhaustSizes& z, const Rect& d, const Units& units, Geo& g)
    {
        return Layout(b, z, d, units, g).run();
    }

    void drawScale(Canvas& c, const look::Palette& p, const ScaleGeo& s, const Tint& tint)
    {
        using look::Palette;
        if (s.system.h > 0.0f)
            c.hairlineH(s.system.x, s.system.y - 6.0f, s.system.w, p.grid);
        for (const ScaleLine& l : s.lines)
        {
            const funkgui::Col ink = Palette::mix(p.ground, p.text, l.id.empty() ? 0.45f : 0.7f);
            if (l.dotted && std::fabs(l.a.y - l.b.y) < 0.5f)
                c.dotted(l.a.x, l.a.y, l.b.x - l.a.x, 4.0f, ink);
            else if (l.dotted)
                for (float y = l.a.y; y < l.b.y; y += 4.0f)
                    c.rrect(l.a.x - 0.5f, y, 1.0f, 1.0f, 0.0f, ink);
            else
                c.segment(l.a.x, l.a.y, l.b.x, l.b.y, 1.0f, ink);
        }
        for (const Housing& h : s.turbines)
        {
            const funkgui::Col ink = tint(kColl);
            c.disc(h.x, h.y, h.r, Palette::mix(p.panel, ink, 0.5f), 1.5f, ink);
            c.disc(h.x, h.y, 2.0f, ink);
        }
        for (const ScalePipe& q : s.pipes)
        {
            const funkgui::Col ink = tint(q.section);
            const float y0 = q.y - q.bore * 0.5f, y1 = q.y + q.bore * 0.5f;
            if (q.look == Look::can || q.look == Look::chamber)
            {
                c.rrect(q.x, y0, q.len, q.bore, 0.0f, Palette::mix(p.panel, ink, q.look == Look::can ? 0.3f : 0.2f), 1.25f, ink);
                continue;
            }
            c.rrect(q.x, y0, q.len, q.bore, 0.0f, Palette::mix(p.ground, ink, kFill));
            if (q.bore < 3.0f)   // its two walls would be one line
            {
                c.rrect(q.x, y0, q.len, std::max(1.0f, q.bore), 0.0f, ink);
                continue;
            }
            c.segment(q.x, y0, q.x + q.len, y0, 1.25f, ink);
            c.segment(q.x, y1, q.x + q.len, y1, 1.25f, ink);
            // its two ends: where its length is read
            c.segment(q.x, y0, q.x, y1, 1.0f, Palette::mix(p.ground, ink, 0.6f));
            c.segment(q.x + q.len, y0, q.x + q.len, y1, 1.0f, Palette::mix(p.ground, ink, 0.6f));
            if (q.look == Look::core)   // the shell round it: dotted, its size not known
            {
                c.dotted(q.x, q.y - q.bore, q.len, 3.0f, ink);
                c.dotted(q.x, q.y + q.bore, q.len, 3.0f, ink);
            }
        }
        for (std::size_t i = 0; i < s.cat.size(); ++i)
            if (s.cat[i] > 0.0f)
                for (const ScalePipe& q : s.pipes)
                    if (!q.header && q.slot == 48 + static_cast<int>(i) * 15)
                        for (int n = 0; n < 4; ++n)
                        {
                            const float x = s.cat[i] + 4.0f * static_cast<float>(n);
                            c.segment(x, q.y - q.bore * 0.5f, x, q.y + q.bore * 0.5f, 1.0f, tint(q.section));
                        }
    }

    void drawScaleTexts(Canvas& c, const look::Palette& p, const ScaleGeo& s, const Tint& tint)
    {
        for (const ScaleText& t : s.texts)
        {
            float w = 0.0f;
            for (const ScaleText::Piece& q : t.pieces)
                w += c.textWidth(q.s.c_str(), look::kUnit);
            float x = t.x - w * 0.5f * static_cast<float>(t.align + 1);
            if (t.patch >= 0)
                c.rrect(x - 4.0f, t.y - 1.0f, w + 8.0f, kTextH + 1.0f, 2.0f,
                        t.patch >= kSections ? p.ground : look::Palette::mix(p.ground, tint(t.patch), kFill));
            for (const ScaleText::Piece& q : t.pieces)
            {
                c.text(q.s.c_str(), x, t.y, look::kUnit, q.ink == Ink::stated ? p.value : q.ink == Ink::derived ? p.label : p.text);
                x += c.textWidth(q.s.c_str(), look::kUnit);
            }
        }
    }
}
