// app/DetachedWindow.h: what the application decides for a workspace in a window of its own (card FG3,
// docs/handoffs/fg3-detached.md), apart from SDL's and FunkGui's calls so that a test can ask it with no display.
//
// - Where it opens (FunkGui's App centres a window on a display, or puts it at a stated place: finding M-2). With two
//   displays or more: centred on the first that is not the main window's (the second monitor while driving). With one:
//   to the right of the main window where it fits in the display's usable bounds, else centred on that display.
// - A key the window's commands took (F2, F9, Cmd/Ctrl with N, O or S: app/WindowCommands.h) pressed while another of
//   our windows had the focus opens its menu or dialog in the main window, where FunkGui draws them (a menu never
//   leaves its window): the main window is raised so that it is seen. Every other key acts as it does from the main
//   window: app/WindowEvents.h's order reads no window id (the driving keys drive whichever window has the focus).
#pragma once

#include <SDL3/SDL_events.h>

#include <algorithm>
#include <cstdint>
#include <functional>
#include <vector>

namespace tee::app
{
    struct ScreenRect
    {
        int x = 0, y = 0, w = 0, h = 0;
    };

    // The gap between the main window's right edge and a detached window placed beside it (desktop units).
    inline constexpr int kDetachedGap = 8;

    struct DetachedPlace
    {
        int display = -1;          // WindowOptions::display: centred on it (-1: the one SDL chooses)
        bool positioned = false;   // WindowOptions::positioned, x and y: its top-left there
        int x = 0, y = 0;
    };

    // `usable`: each display's usable bounds, in SDL's order; `mainDisplay`: the main window's index among them (-1:
    // unknown); `main`: the main window's place and size, desktop coordinates; w x h: the new window's size, the same
    // units (SDL's: points on macOS, pixels elsewhere).
    inline DetachedPlace placeDetached(const std::vector<ScreenRect>& usable, int mainDisplay, const ScreenRect& main, int w,
                                       int h)
    {
        DetachedPlace p;
        if (usable.size() >= 2)
        {
            p.display = mainDisplay == 0 ? 1 : 0;
            return p;
        }
        if (usable.size() == 1)
        {
            const ScreenRect& d = usable[0];
            const int gap = kDetachedGap, x = main.x + main.w + gap;
            if (main.w > 0 && x + w <= d.x + d.w && main.y >= d.y && main.y + h <= d.y + d.h)
            {
                p.positioned = true;
                p.x = x;
                p.y = main.y;
                return p;
            }
            p.display = 0;
        }
        return p;
    }

    // The window an SDL key event names (0: none).
    inline std::uint32_t eventWindow(const SDL_Event& e)
    {
        return e.type == SDL_EVENT_KEY_DOWN || e.type == SDL_EVENT_KEY_UP ? e.key.windowID : 0u;
    }
    // A key event from one of our windows that is not the main one (`mainId`): a command it opens is raised into view.
    inline bool fromOtherWindow(const SDL_Event& e, std::uint32_t mainId)
    {
        const std::uint32_t w = eventWindow(e);
        return w != 0 && mainId != 0 && w != mainId;
    }

    // The window's commands as app/WindowEvents.h's order takes them (app/Main.cpp makes its Parts::commands with this,
    // and tests/shell/app/DetachedKeysTest.cpp the same, so the rule is tested where it lives: REV's finding 19a): a
    // command's key from another of our windows brings the main one forward, where its menu or dialog is drawn.
    inline std::function<bool(const SDL_Event&)> commandsRaisingMain(std::function<bool(const SDL_Event&)> commands,
                                                                     std::function<std::uint32_t()> mainId,
                                                                     std::function<void()> bringMainForward)
    {
        return [commands = std::move(commands), mainId = std::move(mainId),
                bring = std::move(bringMainForward)](const SDL_Event& e) {
            const bool took = commands && commands(e);
            if (took && bring && fromOtherWindow(e, mainId ? mainId() : 0u))
                bring();
            return took;
        };
    }
}
