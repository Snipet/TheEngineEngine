// ui/views/dyno/Dyno.h: the DYNO workspace's factory and what its tests reach (DynoWorkspace.cpp).
#pragma once

#include "app/Workspace.h"

#include <funkgui/core/Geometry.h>

#include <string>

namespace tee::ui
{
    std::unique_ptr<Workspace> makeDynoWorkspace(WorkspaceContext& c);
    // Where a control of the stage is: "start", "stop", "name", "copy", "engine", "chassis", "sweep", "steps", "settle",
    // "none", "boost",
    // "lambda", "advance" (an empty rect: no such control).
    funkgui::Rect dynoControl(Workspace& w, const char* which);
    // A row's name as the runs list says it (-2 predicted, -1 before the last edit, 0.. the runs).
    std::string dynoRowName(Workspace& w, int row);
    // The legend's words for a marked (limited) point: "LIMITER, NOT MEASURED", or on a diesel (fuel.kind) "GOVERNOR,
    // FUEL HELD BACK".
    std::string dynoLimitedWords(Workspace& w);
    // A row's trace as DYNO draws it (a run's points past its limiter marked: DynoTrace::limited); nullptr: no such row.
    const DynoTrace* dynoRowTrace(Workspace& w, int row);
    // What made a row's curve (DynoTrace::source, fixed: renaming the row keeps it): "measured: sweep 600 rpm/s, 1,500
    // to 7,000 rpm", "predicted: steady, warm, to 6,500 rpm", "predicted, before the last edit".
    std::string dynoRowSource(Workspace& w, int row);
    // Whether the last draw cut a name short in the cursor's card (each row there says its short name: "Predicted",
    // "Before", "Engine 1"; the list beside the plot keeps the long one).
    bool dynoReadoutClipped(Workspace& w);
    // (U1 for U4, 26 Nov) The words the cursor says of a row's curve at a speed (SI): its knock's, the program's doubt
    // (DynoTrace::distrustText) and its boost's ripple (rippleText), a line each; "" for an ordinary point. And the
    // dashed rings (points the program distrusts) the last draw made on the plot.
    std::string dynoWordsAt(Workspace& w, int row, double si);
    int dynoUnsteadyDrawn(Workspace& w);
    // What the page last said of a run, a name or a copy, whole ("" : nothing).
    std::string dynoMessage(Workspace& w);
    float dynoPlotX(Workspace& w, double si);   // where a speed (SI) is across the plot, px (NaN: not DYNO)
    // Whether a curve's knock is its state (three quarters of its measured points knock-limited, four measured at the
    // least; a limiter's point is not measured): then the ticks under the plot say it, no ring on each point.
    bool dynoKnockIsState(const DynoTrace& t);
}
