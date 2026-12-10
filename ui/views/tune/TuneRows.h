// ui/views/tune/TuneRows.h: TUNE's rows the engine does not read in the build's present state (docs/handoffs/
// u2-tune-dead-rows.md, ruled by the lead on 10 Dec): by three facts only, the ECU model, the fuel's kind and the fuel's
// model, each row to its reader in sim/ (the page's table). TUNE's generated `ecu` page leaves them out (sectionOmits)
// and says why once a reason (sectionNotes); case T1 (build.tune.rows) proves each on the model, bit for bit.
#pragma once

#include "kit/bind/Fields.h"

#include <string>
#include <vector>

namespace tee::ui::tune
{
    struct RowsState
    {
        bool known = false;     // the document has ecu.model (a real Spec): else nothing is left out
        bool maps = false;      // ecu.model 1 (Maps)
        bool diesel = false;    // fuel.kind 1
        bool burn1 = false;     // fuel.model 1 (the physical burn)
    };
    RowsState rowsState(const FieldDoc& doc);
    // Whether the engine reads ecu.<path> in that state (a table's or a curve's element paths too: "ecu.maps.spark.z").
    bool ecuRowRead(const RowsState& s, const std::string& path);

    // Each ecu.* path of the document the engine does not read now, in the document's order.
    std::vector<std::string> ecuRowsNotRead(const FieldDoc& doc);
    // Whether the engine reads a map's TABLE (sim/ecu/maps.fm:131-136, Maps::read): its formula switch off AND the table
    // has its axes (nx and ny at least 1, what the bake writes). Else the ECU reads the formula, whatever the switch says.
    bool mapTableRead(const FieldDoc& doc, int mapField, int autoField);

    // One line a reason that applies (TUNE's words, upper case), for the section's notes.
    std::vector<std::string> ecuRowsNotes(const FieldDoc& doc);
}
