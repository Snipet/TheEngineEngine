// ui/views/exhaust/ExhaustScale.h: EXHAUST drawn to scale, the pilot's (--pilot exhaust; pilot.h): the header, closer,
// over the whole system, each on one scale for lengths and bores alike, from the sizes the simulator uses
// (ExhaustSizes.h). docs/handoffs/iex.md has the reasons.
//
// Every pipe lies straight along the gas's way, so its length on the stage is its length and a ruler in metres is true.
// What the simulator gives no length (a collector, a merge, an X, a turbine) is thin lines in a gap of fixed width, where
// the ruler breaks; a pipe that ends before the longest beside it reaches the joint by a dotted line. A number is dim
// where nobody stated the size, and stands where a handle will later sit.
#pragma once

#include "ExhaustSizes.h"
#include "ExhaustStage.h"

#include "app/Look.h"
#include "kit/bind/Units.h"

#include <functional>
#include <string>
#include <vector>

namespace tee::ui::exhaust
{
    // A pipe on the stage: its left end, its centreline's height, its length and bore in px.
    struct ScalePipe
    {
        enum class Look : int { pipe, can, core, chamber };   // core: a pipe in a packed shell whose size is not known
        std::string id;           // its selection path
        int slot = -1;            // slots.fm's pipe slot, for its pressures (-1 none)
        int section = 0;          // its heat section
        float x = 0, y = 0, len = 0, bore = 0;
        double metres = 0, metresBore = 0;
        Look look = Look::pipe;
        bool header = false;      // in the header's drawing (else the whole system's)
    };
    struct ScaleLine
    {
        funkgui::Point a, b;
        bool dotted = false;
        std::string id;           // a joint one can press, drawn a little stronger ("" : none)
    };
    // A text: pieces one after the other, each in its own ink.
    struct ScaleText
    {
        enum class Ink : int { stated, derived, word };
        struct Piece
        {
            std::string s;
            Ink ink = Ink::word;
        };
        float x = 0, y = 0;       // its top
        int align = 0;            // -1 begins at x, 0 is centred on it, 1 ends there
        std::vector<Piece> pieces;
        int patch = -1;           // a pipe's number, on a patch over it: its heat section (a wide pipe's fill), or
                                  // kSections, the ground (a pipe thinner than the text); -1 none
        std::string text() const;
    };
    struct ScaleGeo
    {
        float headerScale = 0, systemScale = 0;   // px a metre; the system's 0: every primary is an open stack
        std::vector<ScalePipe> pipes;
        std::vector<ScaleLine> lines;
        std::vector<ScaleText> texts;
        std::vector<funkgui::Point> stacks;                 // open primaries' ends in the header's drawing
        std::vector<Housing> turbines;
        std::array<funkgui::Point, kSides> end{}, valve{};  // the last end; the bypass's butterfly (x 0: none)
        std::array<float, kSides> cat{};                    // the converter's mark's left (0: none)
        float headX = 0;
        funkgui::Rect system{};                             // the whole system's part of the stage
    };

    // Lays both drawings out in `d`; `g` gets what the rest of the workspace reads: the hits and cylinder 1's path.
    ScaleGeo layoutScale(const ExhaustBuild& b, const ExhaustSizes& z, const funkgui::Rect& d, const Units& units, Geo& g);

    // Draws the pipes and the joints, then (over what the workspace lays on them: the pressures) the words and numbers.
    // `tint` gives a heat section's ink.
    using Tint = std::function<funkgui::Col(int)>;
    void drawScale(funkgui::Canvas& c, const look::Palette& p, const ScaleGeo& s, const Tint& tint);
    void drawScaleTexts(funkgui::Canvas& c, const look::Palette& p, const ScaleGeo& s, const Tint& tint);
}
