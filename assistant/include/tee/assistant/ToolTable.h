// assistant/include/tee/assistant/ToolTable.h: the tools' table, one source for both ends of Claude Desktop's link and
// for the key chat: each tool's name, title, description and input schema, and their MCP form. It needs nothing of the
// app (no simulator, no build), so tee-mcp lists the tools itself whatever the app's state (the owner's report of 29
// Nov: a list answered empty before the app was reachable stayed empty in Claude Desktop), and the app's own Tools
// (Tools.h) is made from the same table. A test holds the two lists equal, field for field.
#pragma once

#include <nlohmann/json.hpp>

#include <cstddef>
#include <string>
#include <vector>

namespace tee::assistant
{
    struct ToolInfo
    {
        std::string name;
        std::string title;
        std::string description;
        nlohmann::json inputSchema;
        bool readOnly = true;        // MCP's readOnlyHint: true only when it changes nothing at all (chat-audit DOCS-2)
    };

    // How every number a tool reads or sets is written: in the field's stored unit, never the one the app shows (the
    // owner's report of 29 Nov: an agent converted millimetres to inches by hand because the app showed inches).
    // Said in set_fields' description and in tee-mcp's instructions. The stored units are the kit's base units
    // (ui/kit/bind/Units.cpp): SI, except angles, which are degrees.
    // Where the engine's own figures (what the program works out from the fields) appear after a change: set_fields'
    // description and reply say it (the lead's ruling of 30 Nov, (a): no field follows another, so a batch moves no
    // other field).
    inline constexpr const char* kFiguresAfterChange =
        "The redline and idle the engine runs at, worked out from the fields (the Redline and Idle speed fields "
        "override them only when set), torque, power and the gauges, are figures, not in this reply: read them with "
        "get_status and wait_seconds, once the app has settled.";

    inline constexpr const char* kUnitsConvention =
        "Every number is in the field's stored unit, never the unit the app displays (get_build and describe_field give "
        "each field's quantity or unit). By quantity: length in metres (73 mm is 0.073; never inches or millimetres), "
        "area m^2, volume m^3, mass kg, inertia kg m^2, pressure Pa absolute, temperature K, speed m/s, rotation rad/s "
        "(6800 rpm is 712.1), torque N m, power W, angle degrees, time s, frequency Hz, flow kg/s, fraction 0 to 1 (62 % "
        "is 0.62), ratio a plain number. A field given a unit rather than a quantity (rpm, deg, dB, N) is in that unit.";

    // set_fields' most changes in one call (Tools.h's Limits::batchChanges by default).
    inline constexpr std::size_t kBatchChanges = 64;

    // The nine tools, in their order. `batchChanges` is set_fields' maxItems.
    std::vector<ToolInfo> toolTable(std::size_t batchChanges = kBatchChanges);

    // The table as MCP's tools/list gives it: name, title, description, inputSchema and annotations.
    nlohmann::json mcpToolList(const std::vector<ToolInfo>& tools);
}
