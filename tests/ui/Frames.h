// tests/ui/Frames.h: every frame a test draws is checked for Canvas calls FunkGui refused.
//
// EVERY PACKAGE: a new case draws a host's frame with TEE_DRAW(host), never host.draw(); ui.frames.checked fails
// otherwise. tee-headless --shot (app/Offline.cpp) makes the same check on every picture it writes.
//
// Since FunkGui 0.29.0 the Canvas refuses a call with a non-finite number (a NaN or an infinity in a rect, a point, a
// radius, a width) or text at 0 px: the call records nothing and is counted in PrimList::rejected. 0.28.0 drew such a
// call as garbage, or not at all, without a word. A frame of ours with rejected > 0 is a fault of ours (a widget fed a
// NaN), so every frame a rig draws requires rejected == 0.
//
// A test draws a HeadlessHost's frame with TEE_DRAW(host) (a reference, not a pointer), never with host.draw():
//
//     const funkgui::PrimList& frame = TEE_DRAW(*rig.host);
//
// The test ui.frames.checked (tests/ui/FramesChecked.cmake) fails on a `.draw()` or `->draw()` with no arguments in any
// file under tests/ui, tests/shell and tests/assistant but this one, so a new case cannot draw around the check. A
// frame recorded straight from a Canvas (tests/assistant/view) checks rejectedFault() itself.
//
// Each test program defines tee::test::frameFailed, which fails the case that drew (its own failAt).
#pragma once

#include <funkgui/canvas/PrimList.h>
#include <funkgui/panel/HeadlessHost.h>

#include <string>

namespace tee::test
{
    // Fails the running case: `file` and `line` are the TEE_DRAW's. Defined once in each test program.
    void frameFailed(const char* file, int line, const std::string& what);

    // What is wrong with a frame: empty when FunkGui refused none of its Canvas calls.
    inline std::string rejectedFault(const funkgui::PrimList& frame)
    {
        if (frame.rejected == 0)
            return {};
        return "the frame has PrimList::rejected = " + std::to_string(frame.rejected)
               + " (a Canvas call with a non-finite number, or text at 0 px, recorded nothing: a fault of the widget that"
                 " made it)";
    }

    // The case that proves the check bites (tee-ui-tests frame.rejected) sets this to the number of faulty frames it
    // is about to draw; each is then counted in frameFaultsCaught() instead of failing the case.
    inline int& frameFaultsExpected()
    {
        static int n = 0;
        return n;
    }
    inline int& frameFaultsCaught()
    {
        static int n = 0;
        return n;
    }

    // HeadlessHost::draw(), and the check.
    inline const funkgui::PrimList& drawn(funkgui::HeadlessHost& host, const char* file, int line)
    {
        const funkgui::PrimList& frame = host.draw();
        const std::string why = rejectedFault(frame);
        if (!why.empty())
        {
            if (frameFaultsExpected() > 0)
            {
                --frameFaultsExpected();
                ++frameFaultsCaught();
            }
            else
                frameFailed(file, line, why);
        }
        return frame;
    }
}

#define TEE_DRAW(host) ::tee::test::drawn((host), __FILE__, __LINE__)
