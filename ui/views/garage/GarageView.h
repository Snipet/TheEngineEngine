// ui/views/garage/GarageView.h: GARAGE as a funkgui::ui::View (card UI-P1, the phase 2 pilot): the whole of
// GarageWorkspace's behaviour (GarageWorkspace.h says what GARAGE is) built from elements instead of laid out and drawn
// by hand, BESIDE the present GARAGE, which stays whole and the default. It is a StageView hosted by a ViewWorkspace
// (contract A, ui/app/ViewWorkspace.h), registered as the pilot of "garage" (pilot.h): chosen by `--pilot garage` or a
// test's slot; off, nothing here runs.
//
// What is the View's and what is shared. The library, the builds' words and the comparison are the same objects the
// present screen uses (Library.h, Describe.h, Listing.h: one copy each). What `ui` does here and the hand-laid screen
// does by hand: the bar that wraps (flexWrap), the cards packed N a row into a virtualList's rows (N from the width;
// FunkGui has no virtualised grid, finding M-7), the column built from the bottom (flexColReverse), scrolling with its
// bar, focus and Tab, text cut with an ellipsis, hit-testing, accessibility, hover help (Element::tooltip). Drawn by
// hand still: a card's power curve (one canvas()) and the comparison's plot (the existing ScopePlot in a canvas()).
// Its text fields are ui::textInput and ui::textArea, which keep UTF-8 (the kit's TextField keeps ASCII: M-9).
//
// Its look is the shared sheet's (ui/app/Sheet.h, card UI-P1c: the tokens of the proposal's 6.1 and the classes
// .num-l .num-m .num-s .unit .caps .title .body); each colour it reads is a token with today's constant as the
// fallback, so it draws the same before and after the sheet is installed. No fingerprint golden yet (the owner's).
//
// At rest it draws nothing: it rebuilds when the model moves (the library's revision, the document's, the units', a
// question answered) and repaints without a rebuild (requestFrame) when only what its canvases read moved.
#pragma once

#include "app/ViewWorkspace.h"
#include "app/Workspace.h"
#include "views/garage/Describe.h"
#include "views/garage/Library.h"
#include "views/garage/Listing.h"
#include "views/garage/LoadQuestion.h"

#include <funkgui/ui/Ui.h>

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace funkgui
{
    class GestureController;
}

namespace tee::ui
{
    class ScopePlot;

    // The ids a test or a tool finds the View's elements by (View::bounds(id), focusedId(), the accessibility list's
    // bounds): stable, one each.
    namespace garage_ids
    {
        inline constexpr const char* kStage = "garage";           // the stage's content (inside StageView's "stage")
        inline constexpr const char* kBar = "bar";
        inline constexpr const char* kSearch = "search";          // the search field (its text area: "search/field")
        inline constexpr const char* kSort = "sort";              // the sort group; its buttons "sort/name" ...
        inline constexpr const char* kFilter = "filter";          // the part filter; its buttons "filter/all" ...
        inline constexpr const char* kCards = "cards";            // the virtualList of card rows
        inline constexpr const char* kRing = "ring";              // the chosen card's ring (inside its box)
        inline constexpr const char* kDetail = "detail";          // the chosen card's column
        inline constexpr const char* kMessage = "message";        // what the last action did
        inline constexpr const char* kLoad = "load";              // LOAD THIS BUILD / PUT THIS ENGINE IN / ...
        inline constexpr const char* kItsEngine = "its-engine";
        inline constexpr const char* kItsCar = "its-car";
        inline constexpr const char* kItsTune = "its-tune";
        inline constexpr const char* kCompare = "compare";
        inline constexpr const char* kDuplicate = "duplicate";
        inline constexpr const char* kDelete = "delete";          // DELETE, then CONFIRM DELETE
        inline constexpr const char* kKeep = "keep";              // KEEP IT
        inline constexpr const char* kSave = "save";
        inline constexpr const char* kRevert = "revert";
        inline constexpr const char* kSaveAs = "save-as";         // a textInput: Enter saves
        inline constexpr const char* kLoadNotes = "load-notes";   // what was found as it was loaded, a line each
        inline constexpr const char* kNotes = "notes";            // a textArea (the current build's notes)
        inline constexpr const char* kBack = "back";              // BACK TO BUILDS (compare)
        inline constexpr const char* kCurves = "curves";          // the comparison's plot
        inline constexpr const char* kDiffs = "diffs";            // the comparison's list of differences
        // A build's card ("card:" + the library's id) and its power curve ("curve:" + id).
        std::string card(const std::string& buildId);
        std::string curve(const std::string& buildId);
        // A sort's or a filter's button.
        std::string sort(garage::Sort s);
        std::string filter(garage::Filter f);
    }

    class GarageView final : public StageView
    {
    public:
        using Sort = garage::Sort;
        using Filter = garage::Filter;

        // As GarageWorkspace: `library` nullptr: the context's, else a ServicesLibrary when the frame's services list
        // builds, else a DemoLibrary over the document (the stage then says DEMO).
        explicit GarageView(WorkspaceContext& c, garage::Library* library = nullptr);
        ~GarageView() override;

        // ---- for tests (GarageWorkspace's, the same meanings) -----------------------------------------------------------
        garage::Library& library() const noexcept { return *lib_; }
        bool demo() const noexcept { return demo_; }
        const std::vector<int>& shown() const noexcept { return shown_; }
        const std::string& chosen() const noexcept { return chosen_; }
        // Its workspace is shown, or another (Workspace::shownChanged).
        void shownChanged(bool shown);
        bool loadAsking() const noexcept { return loadAsked_.open(); }
        bool saveAsking() const noexcept { return saveAsked_.open(); }
        void choose(const std::string& id);
        void setSearch(const std::string& text);
        const std::string& search() const noexcept { return query_; }
        void setSort(Sort s);
        void setFilter(Filter f);
        bool comparing() const noexcept { return comparing_; }
        void compareWith(const std::string& id);   // "" : back to the cards
        const std::vector<garage::Difference>& differences() const noexcept { return diffs_; }
        const std::string& message() const noexcept { return message_; }
        const std::string& saveAsText() const noexcept { return saveAsText_; }
        // The comparison's plot (the present GARAGE's ScopePlot, drawn in a canvas()).
        ScopePlot& curves() noexcept { return *curves_; }
        // Cards a row (from the list's width at the last build).
        int columns() const noexcept { return columns_; }
        // The build shown k-th (an index into shown()): its card's id ("card:" + build id), or "".
        std::string cardId(int k) const;

        // ---- funkgui::ui::View --------------------------------------------------------------------------------------
        void update(float dt) override;
        void onAttach() override;

    protected:
        funkgui::ui::Element buildStage(funkgui::ui::BuildContext& cx) override;

    private:
        using Element = funkgui::ui::Element;
        using BuildContext = funkgui::ui::BuildContext;

        const garage::BuildSummary* find(const std::string& id) const;
        const garage::BuildSummary* currentBuild() const;
        void refilter();
        void refreshCompare();
        void act(const char* what, bool ok, const std::string& error);
        void loadChosen();
        void loadNow(const std::string& id, garage::Part part);
        void loadPart(garage::Part part, const char* what);
        void duplicateChosen();
        void deleteChosen();

        Element bar(BuildContext& cx);
        Element cards(BuildContext& cx);
        Element card(const garage::BuildSummary& b);
        Element detail(BuildContext& cx);
        void addLoadNotes(Element& d, const garage::BuildSummary* chosen, const funkgui::Col& ink, const funkgui::Col& head) const;
        Element actions(BuildContext& cx, const garage::BuildSummary& b);
        Element compareBody(BuildContext& cx);
        Element leavable(Element field);
        Element pressable(const std::string& id, const std::string& words, const std::string& help,
                          std::function<void()> press);

        // What the canvases read that a rebuild does not: a repaint (requestFrame) when it moves.
        std::uint64_t paintKey() const;

        WorkspaceContext& ctx_;
        std::unique_ptr<garage::Library> own_;
        garage::Library* lib_;
        std::unique_ptr<ScopePlot> curves_;
        std::unique_ptr<funkgui::GestureController> gestures_;   // the plot's wheel takes one (it uses none of it)

        void takeLoadAnswer();   // the question's answer, once it is there
        garage::LoadQuestion loadAsked_;
        // SAVE, and SAVE AS over the build's own file: asks while that would lose a value the load cut
        bool saveNow(const std::string& name);   // "": over its own file
        void takeSaveAnswer();
        garage::SaveQuestion saveAsked_;
        std::uint64_t foundLoads_ = 0;   // the load whose list is shown (FrameServices::loads): another begins at its top

        std::string query_, chosen_, compareId_, armed_, message_, saveAsText_;
        bool messageBad_ = false;
        Sort sort_ = Sort::name;
        Filter filter_ = Filter::all;
        bool comparing_ = false, demo_ = false;
        std::vector<int> shown_;
        std::vector<std::string> hay_;   // garage::haystacks of the builds, made when they or the document moved
        std::uint64_t hayLib_ = 0, hayDoc_ = 0;
        const garage::Library* hayOf_ = nullptr;
        std::vector<garage::Difference> diffs_;
        int columns_ = 1;
        float peakRoom_ = 100.0f;                 // px for one peak's words on a card (buildStage)
        double mostPower_ = 1.0;
        std::uint64_t libSeen_ = 0, docSeen_ = 0, unitsSeen_ = 0, paintSeen_ = 0;
    };

    // Contract C (card UI-P1): GARAGE as a View hosted as a workspace (a ViewWorkspace over a GarageView, the slot's
    // names), registered as the pilot of "garage" (ui/views/garage/pilot.h).
    std::unique_ptr<Workspace> makeGarageViewWorkspace(WorkspaceContext& c);
    // The GarageView inside a workspace that makeGarageViewWorkspace made (nullptr for any other): for tests.
    GarageView* garageViewOf(Workspace& ws);
}
