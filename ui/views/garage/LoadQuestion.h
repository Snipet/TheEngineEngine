// ui/views/garage/LoadQuestion.h: GARAGE's question before a load over unsaved changes ("Load X in place of this build?"),
// the same for the workspace and its pilot. The answer comes later, on a frame of GARAGE's own; until then the build can
// change (Claude's edits come through no control of the window) and another workspace can be shown. So the question keeps
// what it is of, and a yes loads only while that stands (docs/handoffs/fp-stamps.md, rows 4 and 5).
// SaveQuestion: the same before a save over a file whose value the load cut (docs/handoffs/fp-load-warnings.md).
#pragma once

#include "app/Workspace.h"
#include "views/garage/Library.h"

#include <chrono>
#include <functional>
#include <future>
#include <string>

namespace tee::ui::garage
{
    class LoadQuestion
    {
    public:
        enum class Answer
        {
            none,      // none open, or not answered yet
            load,      // LOAD: load id() now
            kept,      // KEEP, or no answer
            changed    // LOAD, of a build that has changed since: its yes was not to that
        };

        bool open() const noexcept { return answer_.valid(); }
        const std::string& id() const noexcept { return id_; }

        // Asks for the load of build `id`, named `name`; nothing while a question is open.
        void ask(const WorkspaceContext& ctx, Library& library, const std::string& id, const std::string& name)
        {
            if (open())
                return;
            id_ = id;
            still_ = library.stillThis();
            answer_ = ctx.ask("Load \"" + name + "\" in place of this build? Its unsaved changes would be lost.", "Load", "Keep");
        }

        // The answer, once.
        Answer take()
        {
            if (!open() || answer_.wait_for(std::chrono::seconds(0)) != std::future_status::ready)
                return Answer::none;
            if (!answer_.get())
                return Answer::kept;
            return still_ && still_() ? Answer::load : Answer::changed;
        }

        // GARAGE is left with the question still open: whatever is answered later loads nothing.
        void forget() { answer_ = {}; }

        // What GARAGE says when nothing was loaded.
        static const char* words(Answer a) noexcept
        {
            return a == Answer::changed ? "This build changed while you were asked: nothing was loaded."
                                        : "Kept this build: nothing was loaded.";
        }

    private:
        std::future<bool> answer_;
        std::string id_;
        std::function<bool()> still_;   // the build is the one asked about
    };

    class SaveQuestion
    {
    public:
        enum class Answer
        {
            none,
            save,      // SAVE OVER IT: save now, as name() ("": the build's own file)
            kept,      // the file left as it is, or no answer
            changed    // a yes, of a build that has changed since
        };

        bool open() const noexcept { return answer_.valid(); }
        const std::string& name() const noexcept { return name_; }

        // Asks when a save (as `name`; "": over the build's own file) would lose something, and says whether it did:
        // false, and the save is the caller's to make now.
        bool ask(const WorkspaceContext& ctx, Library& library, const std::string& name)
        {
            const std::string loses = library.wouldLose(name);
            if (loses.empty() || !ctx.ask)
                return false;
            if (open())
                return true;
            name_ = name;
            still_ = library.stillThis();
            answer_ = ctx.ask(loses + " Save over it?", "Save", "Keep the file");
            return true;
        }

        Answer take()
        {
            if (!open() || answer_.wait_for(std::chrono::seconds(0)) != std::future_status::ready)
                return Answer::none;
            if (!answer_.get())
                return Answer::kept;
            return still_ && still_() ? Answer::save : Answer::changed;
        }

        void forget() { answer_ = {}; }

        static const char* words(Answer a) noexcept
        {
            return a == Answer::changed ? "This build changed while you were asked: nothing was saved."
                                        : "Kept the file as it was: nothing was saved.";
        }

    private:
        std::future<bool> answer_;
        std::string name_;
        std::function<bool()> still_;
    };
}
