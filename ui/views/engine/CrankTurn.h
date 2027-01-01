// ui/views/engine/CrankTurn.h: a bank's angle or a crank pin moved by hand, and the revolution a cylinder fires on
// (docs/handoffs/ie3-bank-drag.md).
//
// The simulator takes a cylinder's top centre from 0 to 360 degrees (its bank's angle less its pin: sim/core/layout.fm derive()) and
// a turn more where its fireRev is 1. So a cylinder at 0 moved by -1 reads as 359 on the same revolution, where the crank moved it by
// -1: it has changed places with another, and the two fire all but together. Where a move carries a cylinder over the turn, its
// revolution goes over with it: that is all this says. For a hand on a row; a default, a file and the assistant state both.
#pragma once

#include <cmath>

namespace tee::ui::engine
{
    // As the simulator has it (layout.fm wrap()): in its own precision, for at the turn itself the last bit decides.
    inline double topCentre(double bankAngle, double pin)
    {
        const float x = static_cast<float>(bankAngle) - static_cast<float>(pin);
        float r = x - 360.0f * std::floor(x / 360.0f);
        if (r >= 360.0f)
            r -= 360.0f;
        if (r < 0.0f)
            r = 0.0f;
        return static_cast<double>(r);
    }

    // The revolution of a cylinder that fired on `rev`, its bank's angle and its pin moved from (angle, pin) to (toAngle, toPin):
    // the one that leaves its firing moved by as much, and no more.
    inline int carriedRevolution(double angle, double pin, int rev, double toAngle, double toPin)
    {
        const double fires = topCentre(angle, pin) + (rev != 0 ? 360.0 : 0.0) + (toAngle - toPin) - (angle - pin);
        const long turns = std::lround((fires - topCentre(toAngle, toPin)) / 360.0);
        return static_cast<int>(((turns % 2) + 2) % 2);
    }
}
