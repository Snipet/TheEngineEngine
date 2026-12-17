// tests/ui/pilot/PilotHook.cpp: see Pilot.h. The pilot of "garage" as contract A registers it (ui/app/ViewWorkspace.h:
// a ui/views/<dir>/pilot.h of one line, TEE_UI_PILOT(garage, makeGarageViewWorkspace)); nullptr while none is.
#include "pilot/Pilot.h"

#include "app/ViewWorkspace.h"

namespace tee::test::pilot
{
    tee::ui::WorkspaceFactory newGarage() { return tee::ui::pilotFactory("garage"); }
}
