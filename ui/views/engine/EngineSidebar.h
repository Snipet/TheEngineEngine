// ui/views/engine/EngineSidebar.h: what ENGINE's sidebar shows and does, as functions of the document
// (docs/handoffs/u2-engine-sidebar.md, approved 2026-11-29).
//
//   liveFields     the fields the simulator reads in this build's state (a preset, a custom engine sized by its bore
//                  and stroke or by the dials, a rotary, a two-stroke): the sidebar's rows, none else
//   hiddenReason   for a field of the engine that is not shown, the one line why ("" : it is shown): what a search for
//                  it answers
//   toCustom ...   the four actions, each one edit (one undo step), each with the words that say beforehand exactly
//                  what it will write: MY OWN ENGINE (toCustom), FROM THE LAYOUT LIST (toPreset), SIZE BY
//                  DISPLACEMENT INSTEAD (sizeByDisplacement), SET BORE AND STROKE INSTEAD (sizeByBoreStroke)
//
// Nothing here writes on its own: an action writes only when called. The assistant's tools (card A) may call the
// actions or mirror them, so that a switch made there meets the same engine.
#pragma once

#include "app/Workspace.h"
#include "views/engine/EngineModel.h"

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

    // MY OWN ENGINE: from the layout dial's preset, a custom engine of the same cylinders, banks, crank pins and firing,
    // the same bore and stroke, the same redline (the preset's table's), four-stroke.
    bool toCustom(FieldDoc& doc, std::string* why = nullptr);
    std::string toCustomWords(const FieldDoc& doc);   // "Starts from this Inline 4: 4 cylinders, ..."
    // FROM THE LAYOUT LIST: the layout dial's engine again, at the custom engine's displacement and bore over stroke;
    // the custom fields kept in the build, unread.
    bool toPreset(FieldDoc& doc, std::string* why = nullptr);
    std::string toPresetWords(const FieldDoc& doc);
    // A custom piston engine sized by its bore and stroke, sized by the dials instead (the same engine), and back.
    bool sizeByDisplacement(FieldDoc& doc, std::string* why = nullptr);
    bool sizeByBoreStroke(FieldDoc& doc, std::string* why = nullptr);

    // The preset's redline as the simulator takes it (core/layouts.fm's table; a diesel's: six tenths of it at most, and
    // what keeps its pistons under 13.5 m/s), rpm; NaN for no preset.
    double presetRedlineRpm(const FieldDoc& doc, int preset, double stroke);
}
