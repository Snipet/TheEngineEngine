// ui/views/engine/EngineWorkspace.h: the ENGINE workspace (docs/ui/engine.md).
//
// Its stage, from the build and moved by the crank:
//   BLOCK        the block from above: each bank's cylinders as bores, numbered, lit as each fires; the crank's pins
//                beneath it, seen from the front, turning. Click a cylinder to select it, the block for the layout.
//   FIRING       720 degrees as a ring (a rotary's 1080): a tick and a number at each firing, a ring for each bank
//                inside it, the intervals in words, a marker going round with the crank.
//   SECTION      one cylinder cut through at its true proportions: the piston on its rod and crank, both valves
//                lifting by the Scope's lift curves, the gas tinted by its pressure with the number beside it, the
//                spark. LIVE follows the crank; SLOW plays the Scope's last cycle at a chosen pace.
//   DERIVED      displacement, bore over stroke, rod over stroke, mean piston speed at the limiter, compression.
//   PV LOOP      the Scope's pressure against volume, linear or log-log, the point now marked.
#pragma once

#include "app/Workspace.h"

#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace tee::ui
{
    std::unique_ptr<Workspace> makeEngineWorkspace(WorkspaceContext& c);
    // The same stage with the cylinder in section drawn to be taken by hand (`--pilot engine`; docs/handoffs/ie3.md): its
    // bore, stroke, rod and compression always dimensioned, thin; the scale held while one is held, the old outline
    // then a ghost; the size and ratios worked out from it under the drawing. A rotary and a two-stroke: as before.
    std::unique_ptr<Workspace> makeEnginePilotWorkspace(WorkspaceContext& c);
    // For tests: the panels drawn now (no text may cross one's edge), and whether the stage is the small one (the block
    // over a panel of tabs: FIRING, P-V LOOP, DERIVED).
    std::vector<funkgui::Rect> enginePanels(const Workspace& w);
    bool engineCompact(const Workspace& w);
    // For tests: how many times the stage has worked out its numbers from the build (at rest it does not do it again).
    int engineModelsMade(const Workspace& w);
    // For tests: the name of the layout the block draws (the dial's while the simulator refuses a custom one).
    std::string engineRunningLayout(const Workspace& w);
    // For tests: the full lifts (m, intake and exhaust) the section scales the Scope's lift shares to: the taller of a
    // two-stage lab's cams, as the simulator's Scope divides by.
    std::pair<double, double> engineFullLifts(const Workspace& w);
    // For tests: the cam stage the section names ("STAGE A", "STAGE B"; "" without two stages) and why B is held
    // while the speed asks for it (VALVES' words; "" none).
    std::pair<std::string, std::string> engineStageWords(const Workspace& w);
    // For tests: the pilot's section as it is drawn now, window px (scale 0: another workspace's, or nothing drawn to take).
    struct EngineSectionPlaces
    {
        double scale = 0.0;                    // px a metre
        float centreX = 0.0f, deckY = 0.0f, tdcY = 0.0f, bdcY = 0.0f, crankY = 0.0f, wallX = 0.0f;   // wallX: the right wall
        bool held = false;
    };
    EngineSectionPlaces engineSection(const Workspace& w);
    // For tests: the pilot's handles, in Tab's order: 0 the bore, 1 the stroke, 2 the rod, 3 the compression (nullptr: none).
    class HandleSet;
    const HandleSet* engineHandles(const Workspace& w);
}
