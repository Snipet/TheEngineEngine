// ui/views/engine/CylinderEdit.h: the cylinder's size taken by hand (package IE-3; docs/plan/interactive-editing.md,
// section 4's row "Cylinder size"): what a new bore, stroke, rod or compression writes, and what stops it. No drawing.
//
// WHERE A SIZE IS KEPT. An engine of your own has its bore and its stroke in two fields. A listed engine has neither: it
// has a displacement and a bore over stroke, and stays a listed engine when its bore is taken (the owner, 22 Dec), so
// one writeSize() writes those two:
//
//     displacement = cylinders x pi/4 B^2 S        bore over stroke = B / S
//
// EXACTLY. A Spec's fields hold 7 figures (floats), so the bore worked back out of those two is off by up to some
// millionths of a millimetre: 86 x 86 would read 86.0000017. sizeNow() therefore answers the round size (whole tenths of a micron:
// every 0.0001 mm, and every thousandth of an inch) that writes the very two numbers the document holds, when there is one;
// else the size as worked out. So what was written reads back as it was written, after an undo or a load too.
//
// STOPS are what the simulator holds silently (sim/engine.fm 455-481 and 802): a cylinder of 30 cc to 5 L, the bore over
// stroke (a listed engine's dial 0.5 to 2, your own's 0.3 to 3), a stated rod of 1.1 to 3 strokes; and the
// displacement dial's own range. DOUBTS are EngineModel's geometryWarnings, never a stop.
#pragma once

#include "kit/bind/Fields.h"
#include "kit/bind/Units.h"
#include "views/engine/EngineModel.h"

#include <limits>
#include <string>

namespace tee::ui::engine
{
    enum class SizeIn
    {
        none,        // no piston cylinder to take: a rotary, a two-stroke, no size
        listed,      // the displacement and bore over stroke dials
        own,         // engine.bore and engine.stroke
        ownUnset,    // your own engine with either at 0: the dials' size until it is taken, which states both
    };
    SizeIn sizeIn(const FieldDoc& doc);

    struct BoreStroke
    {
        double bore = kNaN, stroke = kNaN;   // m
    };
    BoreStroke sizeNow(const FieldDoc& doc);
    // Both, inside the caller's gesture (it opens none). Kept to no stop: ask refusal() or the ranges first.
    void writeSize(FieldDoc& doc, double bore, double stroke);
    // Your own engine's size given back to the dials (0 and 0); nothing for a listed one, which has no other.
    void clearSize(FieldDoc& doc);

    // How far one value goes while the rest stands, and why it goes no further.
    struct Reach
    {
        double lo = 0.0, hi = std::numeric_limits<double>::infinity();
        std::string loWhy, hiWhy;
    };
    Reach boreReach(const FieldDoc& doc);
    Reach strokeReach(const FieldDoc& doc);   // a rod you stated holds it too
    Reach rodReach(const FieldDoc& doc);
    // Why a bore and a stroke given together are no engine ("" they are one): "86 x 86" is judged as a pair.
    std::string refusal(const FieldDoc& doc, double bore, double stroke);

    // The simulator reads a rod's length on an engine of your own only; a listed engine's is 3.3 crank radii.
    bool rodTaken(const FieldDoc& doc);

    // The speed the engine runs to with this build (rad/s; revLimitOf), so that the piston speed follows the stroke at once
    // (telemetry's redline is the running engine's, the one before the change); `fallback` where the document cannot say (a
    // view's stand-in).
    double runsTo(const FieldDoc& doc, double fallback);
}
