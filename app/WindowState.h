// app/WindowState.h: what the application's window says of the build it shows, and how it closes over unsaved work
// (FG2 step c). Header only, no SDL and no FunkGui: app/Main.cpp wires it to the window (funkgui::desktop::Window), and
// tests/shell/app/WindowStateTest.cpp tests it over the application's own frame.
//
// The title: "<build> - TheEngineEngine", the document's own title (files::BuildFile::title(): its name, " *" after it
// while it has unsaved changes, "Untitled" when it has none), and "TheEngineEngine" alone when the window shows no
// document (the reference, the plain Panel).
//
// Closing: before FG2 the window closed at once, and a build with unsaved changes was kept in the user's folder as
// "Unsaved changes" (opened at the next start). That still happens; what is new is a question first. A close asked by
// the person (the close button, Cmd-Q, the system's quit) while the build has unsaved changes and the window can show
// a dialog is refused, and the frame's own dialog asks (AppFrame::ask): CLOSE closes (the changes kept as before),
// CANCEL keeps the window. Asked again while the question is open, it refuses without asking twice. No question, the
// window closes as before: a clean build; no dialog to ask with; a window that cannot be seen (minimised, hidden:
// nobody would see the question); a machine's run.
#pragma once

#include <chrono>
#include <functional>
#include <future>
#include <string>
#include <utility>

namespace tee::app
{
    // `documentTitle`: the document's own (files::BuildFile::title(): "name", "name *" while unsaved, "Untitled").
    inline std::string windowTitle(bool hasDocument, const std::string& documentTitle)
    {
        return hasDocument ? documentTitle + " - TheEngineEngine" : std::string("TheEngineEngine");
    }

    class CloseGuard
    {
    public:
        // The question, any thread's future: true for yes (the frame's AppFrame::ask, through Shown::ask)
        using Ask = std::function<std::future<bool>(std::string question, std::string yes, std::string no)>;

        static constexpr const char* kQuestion =
            "The build has unsaved changes. Close? They are kept as \"Unsaved changes\" and open at the next start.";

        CloseGuard(std::function<bool()> unsaved, Ask ask) : unsaved_(std::move(unsaved)), ask_(std::move(ask)) {}

        // Window::onCloseRequested: true lets the window close now. `canAsk`: a person's window that can be seen.
        bool requested(bool canAsk)
        {
            if (asking())
                return false;                   // the question is open: it answers
            if (!canAsk || !ask_ || !unsaved_ || !unsaved_())
                return true;
            question_ = ask_(kQuestion, "Close", "Cancel");
            if (!question_.valid())
                return true;
            if (question_.wait_for(std::chrono::seconds(0)) == std::future_status::ready)
            {
                question_ = {};                 // answered at once: no dialog asked (the frame gone): it closes
                return true;
            }
            return false;
        }

        // The question is open (asked, not yet answered).
        bool asking() const
        {
            return question_.valid() && question_.wait_for(std::chrono::seconds(0)) != std::future_status::ready;
        }

        // On the main thread, each frame: true once, when the answer is CLOSE (then close the window).
        bool closeAnswered()
        {
            if (!question_.valid() || question_.wait_for(std::chrono::seconds(0)) != std::future_status::ready)
                return false;
            return question_.get();
        }

    private:
        std::function<bool()> unsaved_;
        Ask ask_;
        std::future<bool> question_;
    };
}
