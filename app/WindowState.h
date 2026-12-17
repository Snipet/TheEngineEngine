// app/WindowState.h: what the application's window says of the build it shows, and how it closes over unsaved work
// (FG2 step c). Header only, no SDL and no FunkGui (the shell's files for the keep): app/Main.cpp wires it to the window
// (funkgui::desktop::Window), and tests/shell/app/WindowStateTest.cpp tests it over the application's own frame.
//
// The title: "<build> - TheEngineEngine", the document's own title (files::BuildFile::title(): its name, " *" after it
// while it has unsaved changes, "Untitled" when it has none), and "TheEngineEngine" alone when the window shows no
// document (the reference, the plain Panel).
//
// Closing (the lead's ruling, 17 Dec): no question on an ordinary close, since nothing is lost. A build with unsaved
// changes is kept in the user's folder as "Unsaved changes" (it opens at the next start), as the window always did; what
// is new is that the keep is written at the close request, while the window is still there, and not after it has gone.
// Only when that keep FAILS does a person's window that can be seen refuse to close and ask in the frame's own dialog
// (AppFrame::ask): "The build's unsaved changes could not be kept: <why>", CLOSE ANYWAY or CANCEL. A second close while
// that question is open closes. A machine's run, a minimised or hidden window, no dialog to ask with, or a dialog taken
// by another question (the assistant's, the key dialog: the close's would wait unseen behind it): it closes, and says so.
#pragma once

#include "files/BuildFiles.h"

#include <chrono>
#include <filesystem>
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

    // The unsaved changes kept as "Unsaved changes" in the user's folder (BuildLibrary::save: the document becomes that
    // file), the build's own name kept on it. True when kept, with `keptIn` the file; false with `why`.
    inline bool keepUnsaved(files::BuildFile& document, const files::BuildLibrary& library, std::string& why,
                            std::filesystem::path& keptIn)
    {
        const std::string name = document.build().name;
        const bool kept = library.save(document, "Unsaved changes", why);
        if (kept)
            keptIn = document.file();
        document.build().name = name;
        return kept;
    }

    class CloseGuard
    {
    public:
        // The question, any thread's future: true for yes (the frame's AppFrame::ask, through Shown::ask)
        using Ask = std::function<std::future<bool>(std::string question, std::string yes, std::string no)>;
        // Writes the unsaved changes now: true when kept (`why` empty) or nothing needed keeping; false with `why`.
        using Keep = std::function<bool(std::string& why)>;

        static constexpr const char* kQuestion = "The build's unsaved changes could not be kept: ";

        // `busy`: the frame's dialog is taken now (another question, the key dialog: Shown::askBusy), so a question
        // asked now would wait behind it, unseen (REV's finding 16). Then the close asks nothing and closes, as before
        // FG2, and says why (skipped()).
        CloseGuard(std::function<bool()> unsaved, Keep keep, Ask ask, std::function<bool()> busy = {})
            : unsaved_(std::move(unsaved)), keep_(std::move(keep)), ask_(std::move(ask)), busy_(std::move(busy))
        {
        }

        // Window::onCloseRequested: true lets the window close now. `canAsk`: a person's window that can be seen.
        bool requested(bool canAsk)
        {
            if (asking())
                return true;                    // a second close while the question is open: it closes
            if (!unsaved_ || !unsaved_())
                return true;
            std::string why;
            if (!keep_ || keep_(why))
                return true;                    // kept: nothing is lost
            lastWhy_ = why;
            skipped_.clear();
            if (!canAsk || !ask_)
                return true;
            if (busy_ && busy_())
            {
                skipped_ = "the window's dialog is taken by another question: the close asked nothing";
                return true;
            }
            question_ = ask_(kQuestion + why, "Close anyway", "Cancel");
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

        // On the main thread, each frame: true once, when the answer is CLOSE ANYWAY (then close the window).
        bool closeAnswered()
        {
            if (!question_.valid() || question_.wait_for(std::chrono::seconds(0)) != std::future_status::ready)
                return false;
            return question_.get();
        }

        const std::string& lastWhy() const noexcept { return lastWhy_; }
        // Why the last close that could not keep the changes asked nothing (empty: it asked, or had no need to).
        const std::string& skipped() const noexcept { return skipped_; }

    private:
        std::function<bool()> unsaved_;
        Keep keep_;
        Ask ask_;
        std::future<bool> question_;
        std::string lastWhy_;
        std::function<bool()> busy_;
        std::string skipped_;
    };
}
