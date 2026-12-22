// ui/kit/inspect/WheelSteps.h: how many steps a wheel event is worth to a value under the pointer, by one rule for the
// inspector's rows and the handles on a drawing (package IE-2). A notched wheel's event is one step. A trackpad sends many
// small smooth ones: they add up, a step for each whole notch (funkgui::scroll::kWheelNotch; a swipe of 100 points), and
// what is left over counts on only while its owner's burst lasts (rest()).
#pragma once

#include <funkgui/panel/Input.h>
#include <funkgui/widgets/Scroll.h>

#include <algorithm>
#include <cmath>

namespace tee::ui
{
    class WheelSteps
    {
    public:
        // Up is positive; 0: not a whole notch yet.
        int take(const funkgui::WheelEvent& e) noexcept
        {
            if (!std::isfinite(e.dy) || e.dy == 0.0f)
                return 0;
            if (!e.smooth)
                return e.dy > 0.0f ? 1 : -1;
            sum_ = std::clamp(sum_ + e.dy / funkgui::scroll::kWheelNotch, -64.0f, 64.0f);
            const int k = static_cast<int>(std::trunc(sum_ + std::copysign(1.0e-3f, sum_)));   // (ten tenths are one)
            sum_ -= static_cast<float>(k);
            return k;
        }
        void rest() noexcept { sum_ = 0.0f; }

    private:
        float sum_ = 0.0f;                                // notches not yet a step
    };
}
