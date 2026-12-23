// ui/app/BeforeCurve.h: which predicted curve is "before" (IE-1; docs/plan/interactive-editing.md, section 5). The
// frame's dynos keep one each (ServiceDyno, the demo's); it knows no simulator and no document, only what it is told.
//
// "Before" is the curve of the build as it RESTED before the edit now shown: outside a gesture, the last refined curve;
// for a drag, the one from when the drag began, however often the hand pauses and is answered on the way. A build seen
// while a gesture is open is no resting build (nobody has settled on it): its curve is shown as the prediction and is
// never "before" anything, unless the gesture ends just there. A drag taken back (Escape), or one that comes back to
// where it began, has the "before" that was there when it began.
//
// Told once a frame, so two gestures that both begin and end between two frames are seen as one.
#pragma once

#include "app/Workspace.h"

#include <cstdint>
#include <string_view>
#include <utility>

namespace tee::ui
{
    class BeforeCurve
    {
    public:
        // The document now: its revision (the build's hash) and whether a gesture is open. Every frame, before the rest.
        void watch(std::uint64_t build, bool gestureOpen)
        {
            if (gestureOpen && !open_)
                under_ = build_;   // as last seen: this frame's change is the gesture's already
            open_ = gestureOpen;
            build_ = build;
            settle();
        }
        // A prediction was asked for, of that revision; the curves that follow are its.
        void asked(std::uint64_t build)
        {
            asked_ = build;
            first_ = true;
            rests_ = held_ = false;
            settle();
        }
        // A curve for the newest request came.
        void arrived(const DynoTrace& curve, bool refined)
        {
            if (std::exchange(first_, false))
            {
                if (has_ && asked_ == restedFor_)
                    before_ = beforeRested_;   // back where it was
                else if (has_)
                    before_ = rested_;
                if (!before_.empty())
                {
                    before_.name = "before";
                    before_.source = "predicted, before the last edit";
                }
            }
            if (refined)
            {
                refined_ = curve;
                held_ = true;
                settle();
            }
        }
        const DynoTrace& before() const noexcept { return before_; }

    private:
        // The curve held is of a build at rest: it is what the next edit's "before" will be.
        void settle()
        {
            rests_ = rests_ || asked_ == (open_ ? under_ : build_);
            if (!held_ || !rests_)
                return;
            held_ = false;
            has_ = true;
            rested_ = std::move(refined_);
            restedFor_ = asked_;
            beforeRested_ = before_;
        }

        std::uint64_t build_ = 0, under_ = 0;      // the revision last seen; the one the open gesture began on
        std::uint64_t asked_ = 0, restedFor_ = 0;
        bool open_ = false, first_ = false;
        bool rests_ = false;                       // the newest request is of a build at rest
        bool held_ = false, has_ = false;          // refined_ waits to be settled; rested_ is there
        DynoTrace before_, refined_, rested_, beforeRested_;
    };
}
