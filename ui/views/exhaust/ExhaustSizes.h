// ui/views/exhaust/ExhaustSizes.h: every length and bore of the exhaust as built, as the simulator works them
// (sim/exhaust/slots.fm shape(); the layouts' own sizes sim/core/layouts.fm, their bores with the engine's size
// sim/engine.fm configure()): what a build states, and where it states nothing (0) the simulator's own, marked derived.
// For the drawing to scale (ExhaustScale.h). docs/handoffs/iex.md has the table, line by line, and how it was checked.
#pragma once

#include "ExhaustModel.h"

#include <array>
#include <vector>

namespace tee::ui::exhaust
{
    // A size in use (m) and whether nobody stated it.
    struct Size
    {
        double v = 0.0;
        bool derived = true;
    };

    struct PrimarySize
    {
        Size length;            // as stated, or as derived for this one
        double built = 0.0;     // m: with this primary's own share of exhaust.primSpread (slots.fm 1088)
        Size bore;
        double stepAt = 0.0, stepBore = 0.0;   // a stepped primary: where along it (0: no step), and its bore after
    };

    // One pipe of a side's chain, in the gas's order. `slot` is slots.fm's within its side (XO_*), -1 none.
    struct ChainPipe
    {
        enum class Kind : int { main, post, link, bottle, tube, can, core, tail };
        Kind kind = Kind::main;
        int slot = -1;
        Size length, bore;
    };

    struct SideSize
    {
        std::vector<ChainPipe> chain;
        Size stub, stubBore;              // a quarter-wave stub's, or a Helmholtz's neck's; 0: none
        double chamber = 0.0, chamberBore = 0.0;   // the Helmholtz's chamber, as the simulator's short wide pipe
        Size bypass, bypassBore;          // 0: none
        double tip = 0.0, tipBore = 0.0;  // each of two tips; 0: one end
        double length() const noexcept;   // main pipe to the tail's end
        double from(ChainPipe::Kind first) const noexcept;   // that of everything from the first pipe of a kind on
    };

    struct ExhaustSizes
    {
        std::array<PrimarySize, kPorts> prim{};
        std::array<Size, kCollectors> colLen{}, colBore{};
        std::array<double, kCollectors> volBore{};   // a log manifold's chamber: 0.06 m long, this wide; 0: none
        std::array<SideSize, kSides> side{};
        Size crossLen, crossBore;         // an H's
        int crossAt = 0;                  // 0 at the head, 1 after the main pipes (always, behind a machine's turbines)
        bool narrowed = false;            // a turbo of the older boost model: it stands as a narrowing of the collectors'
                                          // pipes (slots.fm 1141 to 1154), which are given here at their own bore
        bool gate = false;                // an external wastegate, with a pipe of its own
        bool sound = false;               // a length here hangs on the gas's temperature (a stub's, a neck's)
    };

    // `gasK`: the gas in the main pipes (K), for the stub and the neck, whose lengths follow the speed of sound there.
    ExhaustSizes sizesOf(const FieldDoc& doc, const ExhaustBuild& b, double gasK);
}
