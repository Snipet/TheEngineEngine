// tests/ui/pilot/Pilot.h: where tee-pilot (Pilot.cpp) finds the NEW GARAGE. One function, so that the moment the
// pilot's factory exists (contract C, UI-P1b's makeGarageViewWorkspace, hosted by contract A's adapter) this is the one
// place that names it; until then it answers nullptr and the tool shows OLD alone.
#pragma once

#include "app/Workspace.h"

namespace tee::test::pilot
{
    // The NEW GARAGE's factory (a ui::View hosted as a workspace), nullptr while there is none.
    tee::ui::WorkspaceFactory newGarage();
}
