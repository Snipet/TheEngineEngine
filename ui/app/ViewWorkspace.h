// ui/app/ViewWorkspace.h: a funkgui::ui::View as a workspace on the frame's stage, and the pilot's switch (card UI-P1,
// step 1; docs/plan/fg-phase2-proposal.md sections 3.3 and 7). CONTRACT A of UI-P1's three sessions: a change here is
// a message to the lead first.
//
// How a View is handed to the frame and told its stage
// ----------------------------------------------------
// The View derives from StageView (below) and builds the stage's content in buildStage(); a ViewWorkspace owns it and
// is the Workspace the frame shows. The View is as large as the WINDOW (as every workspace is: a pane of the frame's
// Panes is a whole-window Panel kept to its rectangle), and StageView's own build() places buildStage()'s element in
// an absolutely positioned box exactly on the stage (id "stage", border box = Workspace::stage(), window px), over a
// transparent root. So every bounds(id) of the View is in window coordinates, as the Board's items are, and a test
// clicks at view.bounds("search") through the frame's host unchanged.
//
// Why a base class with setStage() and not the adapter laying out a root of its own: FunkGui gives no way to put one
// View's tree inside another's, nor to move a Panel's drawing (the Canvas clips, it has no translation: Canvas.h), so
// the adapter cannot place a View that does not know its stage; and a View sized to the stage alone would need every
// event, accessibility rectangle and text-input rectangle translated by hand in both directions. One call
// (setStage(), from Workspace::layout()) and one wrapper in build() are the whole of it, and the same View runs alone
// on a HeadlessHost by calling setStage() itself (UI-P1b's tests: the window 1100 x 700, the stage
// AppFrame::stageFor(1100, 700)).
//
// What the adapter does (proposal 7.1, 7.3):
// - inner() is the View: Board forwards tick, draw, pointer, wheel, keys, cursor and closeGestures to it;
// - layout() gives the View the stage (StageView::setStage) and resize() its window size; attached() attaches it;
// - drawKey() moves while the View's needsDraw() is true (so the frame draws when the View has something new, and an
//   idle View costs the frame nothing); moving() is the View's wantsFullRate();
// - no ground of its own (the View's root is transparent; the frame's stage shows through outside the View's boxes);
// - the shared sheet (ui/app/Sheet.h, UI-P1c's contract B) installed and kept to the host's theme: sheet::follow() in
//   attached() and at each tick() before the View's (nothing but a ui::View reads StyleSheet::global());
// - accessibility: the View's ids are 31-bit hashes, and the frame's Panes keeps bits 28 to 31 for the pane's number
//   (finding M-6), while Board sends an id to its inner Panel only below Board::kIdBase (2^24). So each View id is
//   given a small id of its own, 1, 2, 3, ... in the order first seen (stable while the View keeps the element), from a
//   table brought up to date whenever the View's a11yRevision() moves; a11yAction maps it back. (The frame sends a
//   pane's id to its Panes: AppFrame::a11yAction.)
//
// How a factory is registered as the pilot of an id
// -------------------------------------------------
// A pilot is a second workspace for an id the rail already has (UI-P1: GarageView for "garage"), OFF by default: the
// present workspace stays the one the frame makes unless a pilot is asked for. A package registers its factory in a
// file `ui/views/<dir>/pilot.h` of one line, as register.h registers a workspace:
//
//     TEE_UI_PILOT(garage, makeGarageViewWorkspace)
//
// (ui/CMakeLists.txt lists every pilot.h in a generated source; the factory is a WorkspaceFactory, declared there as
// `std::unique_ptr<Workspace> makeGarageViewWorkspace(WorkspaceContext&)`). It is turned on:
// - in the application by `--pilot garage` (app/Options.cpp; repeatable; an id with no pilot is refused);
// - in a test by the slot's own factory: `slots = tee::ui::slotsWithPilots({ "garage" }, why)`, or by hand
//   `slot.make = tee::ui::pilotFactory("garage")`, then `AppFrame(..., std::move(slots), w, h)`.
// UI thread only.
#pragma once

#include "app/AppFrame.h"
#include "app/Workspace.h"

#include <funkgui/ui/View.h>

#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace tee::ui
{
    // A View that knows the frame's stage. Its build() is StageView's: a transparent root the size of the window and,
    // in it, the box "stage" on the stage, holding buildStage()'s element (laid out in the stage's size: sizeFull()
    // fills it). Before setStage() the stage is the whole window.
    class StageView : public funkgui::ui::View
    {
    public:
        explicit StageView(funkgui::ui::ViewOptions options = {}) : funkgui::ui::View(std::move(options)) {}

        // The stage (window px); a change rebuilds the View. Called by ViewWorkspace::layout(), or by a test.
        void setStage(const funkgui::Rect& stage);
        // The stage given; empty before setStage(): then the whole window.
        funkgui::Rect stage() const;

    protected:
        // The stage's content. Its coordinates (bounds(), events) are window px all the same.
        virtual funkgui::ui::Element buildStage(funkgui::ui::BuildContext& cx) = 0;

        funkgui::ui::Element build(funkgui::ui::BuildContext& cx) final;

    private:
        funkgui::Rect stage_{};
    };

    // A workspace whose stage is a StageView. A pilot's factory makes one (a subclass, for a page or notes of its own)
    // over the context it is given:
    //
    //     std::unique_ptr<Workspace> makeGarageViewWorkspace(WorkspaceContext& ctx)
    //     {
    //         return std::make_unique<ViewWorkspace>(ctx, ViewWorkspace::Names{ "garage", "GARAGE", {} },
    //                                                std::make_unique<GarageView>(ctx));
    //     }
    class ViewWorkspace : public Workspace
    {
    public:
        // Workspace::id(), title(), sections() and ribbon(): the slot's (AppFrame's defaultSlots() has them).
        struct Names
        {
            std::string id, title;
            std::vector<std::string> sections;
            bool ribbon = true;
        };

        ViewWorkspace(WorkspaceContext& context, Names names, std::unique_ptr<StageView> view);
        ~ViewWorkspace() override;

        StageView& view() const noexcept { return *view_; }

        // Workspace
        const char* id() const override { return names_.id.c_str(); }
        const char* title() const override { return names_.title.c_str(); }
        std::vector<std::string> sections() const override { return names_.sections; }
        bool ribbon() const override { return names_.ribbon; }
        bool moving() const override;
        // funkgui::Panel: the shared sheet (ui/app/Sheet.h: sheet::follow) kept to the host's theme, then the View
        void tick(float dt) override;
        std::uint64_t drawKey() const override;

        // funkgui::Panel (Board's, with the View's ids remapped below 2^24: see the top)
        void resize(int w, int h) override;
        void accessibility(std::vector<funkgui::A11yItem>& out) const override;
        void a11yAction(uint32_t id, funkgui::A11yAction a, double value) override;

        // The small id the frame sees for one of the View's ids (0: not seen yet), and back (0: none). For tests.
        uint32_t hostId(uint32_t viewId) const;
        uint32_t viewId(uint32_t hostId) const;

    protected:
        void layout(const funkgui::Rect& stage) override;
        funkgui::Panel* inner() const override { return view_.get(); }
        void attached() override;
        void drawGround(funkgui::Canvas&, const funkgui::Theme&) const override {}

    private:
        void remap() const;   // the table up to date with the View's a11yRevision()

        Names names_;
        std::unique_ptr<StageView> view_;
        mutable std::uint64_t asked_ = 0;   // drawKey(): moved at each asking while the View needs a frame
        mutable std::unordered_map<uint32_t, uint32_t> toHost_;
        mutable std::vector<uint32_t> toView_;   // toView_[hostId - 1]
        mutable uint32_t remapped_ = 0;
        mutable std::size_t listed_ = 0;   // the items the View lists at that revision
        mutable bool mapped_ = false;
    };

    // ---- the pilot's switch -----------------------------------------------------------------------------------------
    struct PilotEntry
    {
        const char* id;          // the rail's id it stands in for ("garage")
        WorkspaceFactory make;
    };
    // The pilots this build has (generated by ui/CMakeLists.txt from ui/views/*/pilot.h).
    const std::vector<PilotEntry>& registeredPilots();
    // The pilot of `id` in `pilots`; nullptr: none.
    WorkspaceFactory pilotFactory(const std::string& id, const std::vector<PilotEntry>& pilots = registeredPilots());
    // The frame's slots (defaultSlots()) with each named pilot as its slot's own factory (WorkspaceSlot::make). No ids:
    // defaultSlots() unchanged. An id that is no slot or has no pilot: `why` says so, and that id is left as it was.
    std::vector<WorkspaceSlot> slotsWithPilots(const std::vector<std::string>& ids, std::string& why,
                                               const std::vector<PilotEntry>& pilots = registeredPilots());
}
