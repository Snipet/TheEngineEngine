// ui/views/engine/EngineOf.h: the engine a document runs, by the one function that says it (views/engine/EngineName.h: which
// of its three counts is whose).
#pragma once

#include "views/engine/EngineName.h"

namespace tee::ui
{
    class FieldDoc;
}

namespace tee::ui::engine
{
    EngineNamed engineOf(const FieldDoc& doc);
}
