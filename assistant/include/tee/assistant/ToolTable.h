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

    // set_fields' most changes in one call (Tools.h's Limits::batchChanges by default).
    inline constexpr std::size_t kBatchChanges = 64;

    // The nine tools, in their order. `batchChanges` is set_fields' maxItems.
    std::vector<ToolInfo> toolTable(std::size_t batchChanges = kBatchChanges);

    // The table as MCP's tools/list gives it: name, title, description, inputSchema and annotations.
    nlohmann::json mcpToolList(const std::vector<ToolInfo>& tools);
}
