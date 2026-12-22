// ui/views/valves/HeadBelow.h: a cylinder head seen from below: the bore, and each valve's rim inside it, to scale (package
// IE-H; docs/handoffs/ieh.md). Free functions with no state: a view gives them a rect and the build.
//
//   headOf       what the build says of the head: the count, the bore, the diameters in use, or the words for why none
//   planOf       where each valve is drawn, and whether they touch
//   placesOf     the drawing's scale in a rect, and for each kind the one valve that carries a grip
//   diameterAt   the diameter whose rim is under a grip: what a drag of it means
//   drawHead     the drawing. No grip, no number on a valve and no focus mark: those are the handles' (kit/handles/)
//
// SIZES, NOT PLACES. The simulator has one count and two diameters for the whole engine (sim/valvetrain/area.fm,
// Head::setup) and nowhere a valve's place, its cant, its seat or a plug. So the places are this drawing's convention, and
// the drawing says so: seen from below, intakes at the left and exhausts at the right, in a ring against the bore's wall
// with the widest equal gap g between neighbours and to the wall. Two valves lie side by side, three are a pair and one,
// four two pairs, five three and two. No plug is drawn.
//
// TOUCHING. No g of 0 or more keeps them apart in that ring, flat in the bore's plane: a doubt and never a stop, as canted
// valves have more room than a flat view shows. They are then drawn at the places of the largest pair of the same ratio that
// fits, each at its full size against the wall, so that a rim always moves the way its valve grows.
//
// A SIZE THE SIMULATOR CHOSE ITSELF (its field at 0) is written dim, and words say it is the simulator's own.
//
// A STATED VALVE WIDER THAN THE BORE is used at the bore, as the simulator uses it (the owner's ruling of 21 Dec).
#pragma once

#include "app/Look.h"
#include "kit/bind/Fields.h"
#include "kit/bind/Units.h"

#include <funkgui/canvas/Canvas.h>
#include <funkgui/core/Geometry.h>

#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace tee::ui::valves
{
    struct HeadSizes
    {
        struct Kind
        {
            int n = 0;                 // valves of this kind a cylinder
            double d = 0.0;            // m, the diameter in use
            double stated = 0.0;       // m, as the field says; 0: the simulator's own, from the bore
            double most = 0.0;         // m, the field's own range
            bool derived() const noexcept { return !(stated > 0.0); }
        };
        Kind in, ex;
        double bore = 0.0;             // m
        std::string none;              // why there is no head to draw ("" : there is one)
        bool known() const noexcept { return none.empty() && bore > 0.0 && in.n > 0 && ex.n > 0 && in.d > 0.0 && ex.d > 0.0; }
        bool held(const Kind& k) const noexcept { return k.stated > bore; }   // stated wider than the bore, used at it
    };
    HeadSizes headOf(const FieldDoc& doc);

    struct HeadPlan
    {
        struct Valve
        {
            double x = 0.0, y = 0.0, r = 0.0;   // m, from the bore's centre: x right, y up
            bool intake = false;
            bool overlaps = false;              // another valve lies over it, as drawn
        };
        std::array<Valve, 5> valve{};           // the intakes, then the exhausts, round the ring from the upper left
        int n = 0;
        double gap = 0.0;                       // m: g above; 0 when they touch. The drawing's own: never shown as the engine's
        bool touching = false;
    };
    HeadPlan planOf(const HeadSizes& s);        // n 0 when there is no head

    struct HeadPlaces
    {
        // The one valve of a kind that carries the grip, in window px. Its rim point moves right as an intake grows and left
        // as an exhaust does, always; it may drift up or down a little too, so a drag is read across.
        struct Grip
        {
            funkgui::Point centre{}, rim{}, number{};
            float r = 0.0f;
        };
        Grip in, ex;
        funkgui::Point centre{};                // the bore's
        float radius = 0.0f;
        double pxPerM = 0.0;                    // from the bore alone: it does not change while a valve is dragged
        funkgui::Rect words{};                  // beside the bore
        bool shown = false;                     // false: no head, or no room; the rest is then zero
    };
    // Room for all its words from 300 x 180 px.
    HeadPlaces placesOf(const HeadSizes& s, funkgui::Rect at);

    // The diameter (m) of the intakes (or the exhausts) at which placesOf's rim point stands at `grip`, read across, the
    // other kind's size held; within 0 and the field's range, never NaN. Past the bore, where the drawing has nothing more
    // to give, it goes on at 2 m a metre, so that a handle finds its stop at the bore and says why.
    double diameterAt(const HeadSizes& taken, funkgui::Rect at, bool intake, funkgui::Point grip);

    // What the drawing says beside the bore, a line or a sentence each; `doubt` marks the amber ones.
    struct HeadWord
    {
        enum class Kind : std::uint8_t { bore, intake, exhaust, note, doubt };
        Kind kind = Kind::note;
        std::string text;
        bool derived = false;   // a size the simulator chose itself: drawn dim, and a sentence says what dim means
    };
    std::vector<HeadWord> headWords(const HeadSizes& s, const Units& units);

    // `before`: the sizes as they were when a hand took a valve, drawn as thin rims (nullptr, or another count or bore: none).
    void drawHead(funkgui::Canvas& c, funkgui::Rect at, const HeadSizes& s, const Units& units, const look::Palette& p,
                  const HeadSizes* before = nullptr);
}
