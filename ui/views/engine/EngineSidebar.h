// ui/views/engine/EngineSidebar.h: what ENGINE's sidebar shows and does, as functions of the document
// (docs/handoffs/u2-engine-sidebar.md, approved 2026-11-29).
//
//   liveFields     the fields the simulator reads in this build's state (a preset, a custom engine sized by its bore
//                  and stroke or by the dials, a rotary, a two-stroke): the sidebar's rows, none else
//   hiddenReason   for a field of the engine that is not shown, the one line why ("" : it is shown): what a search for
//                  it answers
//   the layout     a shape, its counts, its cranks, as rows of buttons (EngineChoice.h): one press, one edit
//   toCustom ...   the other actions, each one edit (one undo step): SET THIS CRANK HERE (toCustom), SIZE BY DISPLACEMENT
//                  INSTEAD (sizeByDisplacement), SET BORE AND STROKE INSTEAD (sizeByBoreStroke)
//
// Nothing here writes on its own: an action writes only when called. The assistant's tools (card A) may call the
// actions or mirror them, so that a switch made there meets the same engine.
#pragma once

#include "app/Workspace.h"
#include "views/engine/EngineModel.h"
#include "views/engine/PageText.h"

#include <cstdint>
#include <string>
#include <vector>

namespace tee::ui::engine
{
    // The fields (paths, an array's elements each by its index) the simulator reads in this build's state, of the
    // engine section; in the sidebar's order.
    std::vector<std::string> liveFields(const FieldDoc& doc);
    // Why an engine field is not among liveFields ("" when it is), in words for a person.
    std::string hiddenReason(const FieldDoc& doc, const std::string& path);

    // ---- the actions ---------------------------------------------------------------------------------------------------
    // Each returns false, writing nothing, when it does not apply (and `why` says why); else writes inside one gesture.

    // SET THIS CRANK HERE (under BY HAND, a listed layout's): from the layout dial's preset, a custom engine of the same cylinders, banks, crank pins and firing,
    // the same bore and stroke, the same redline (the preset's table's), four-stroke.
    bool toCustom(FieldDoc& doc, std::string* why = nullptr);
    std::string toCustomWords(const FieldDoc& doc);   // "Starts from this Inline 4: 4 cylinders, ..."
    // A custom piston engine sized by its bore and stroke, sized by the dials instead (the same engine), and back.
    bool sizeByDisplacement(FieldDoc& doc, std::string* why = nullptr);
    bool sizeByBoreStroke(FieldDoc& doc, std::string* why = nullptr);

    // ---- the page -------------------------------------------------------------------------------------------------------
    // The sidebar (results, actions and absent fields among its rows; pages::outline makes the inspector's page of it): the whole engine (nothing selected), the layout
    // (the block clicked), the size (the section clicked), or one cylinder (`cylinder`, from 0). Every field it shows is
    // one liveFields gives; every engine field it does not is `absent` with hiddenReason's words, for the search.
    enum class SidebarPart
    {
        all,
        layout,
        size,
        cylinder,
    };
    pages::Page sidebar(const FieldDoc& doc, const Units& units, SidebarPart part = SidebarPart::all, int cylinder = 0);
    // The crank's own rows stand under BY HAND, a heading that starts folded (the list's search finds them there).
    // The same as a .gui text.
    std::string sidebarPage(const FieldDoc& doc, const Units& units, SidebarPart part = SidebarPart::all, int cylinder = 0);
    // What the page shows changes with this (the frame makes the page again when it moves: Workspace::inspectorKey).
    std::uint64_t sidebarKey(const FieldDoc& doc);
    // An action of the page by its id (the layout's rows, toCustom, sizeByDisplacement, sizeByBoreStroke): false, writing
    // nothing, for an id it does not know or an action that does not apply. Its gesture nests in the frame's (one Build
    // undo step either way).
    bool sidebarAction(FieldDoc& doc, const std::string& id, std::string* why = nullptr);

    // A bank's angle or a cylinder's pin moved by hand from `was`: the cylinders it carried over the turn fire on their other revolution
    // (CrankTurn.h). Nothing for any other field, nor where the build's own crank is not read. The caller's gesture is open.
    void carryRevolutions(FieldDoc& doc, int field, double was);
    // What that is, and nothing written: the fields that go along with `field` moved from `from` to `to`, each with its value there.
    // None for a move that carries no cylinder over the turn.
    std::vector<std::pair<int, double>> goesAlong(const FieldDoc& doc, int field, double from, double to);

    // The preset's redline as the simulator takes it (core/layouts.fm's table; a diesel's: six tenths of it at most, and
    // what keeps its pistons under 13.5 m/s), rpm; NaN for no preset.
    double presetRedlineRpm(const FieldDoc& doc, int preset, double stroke);
}
