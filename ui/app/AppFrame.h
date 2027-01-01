// ui/app/AppFrame.h: the application's window (docs/plan/ui-design.md section 2; package U1, grown from J2's frame).
//
//   +------+---------------------------------------------------------------------------------------------+
//   | top bar: the wordmark, the build's name (* unsaved), the engine in a sentence; load, output, units, |
//   |          undo, redo                                                                                  |
//   +------+------------------------------------------------------------+--------------------------------+
//   | rail |  STAGE: the workspace's picture of its part of the machine  |  INSPECTOR: what is selected,  |
//   |GARAGE|  (a Workspace, Workspace.h), live; click a part to select it|  its fields (J2's generated    |
//   |ENGINE|                                                            |  pages, or the workspace's     |
//   | ...  |                                                            |  .gui page), tabs when several |
//   |      |                                                            +--------------------------------+
//   |      |                                                            |  DYNO RIBBON (folds away)      |
//   +------+------------------------------------------------------------+--------------------------------+
//   | cockpit: START, mode, the rpm bar (numerals, redline, shift lights), gear, speed, boost, lambda,     |
//   |          temperatures, the three pedals                                                            |
//   +---------------------------------------------------------------------------------------------------+
//
// The workspaces: GARAGE ENGINE VALVES AIR EXHAUST TUNE CAR DYNO DRIVE SCOPE. Each is the one its package registered
// (ui/views/<id>/register.h), or until then a placeholder (Placeholders.h) whose stage says what will be there and
// whose inspector is the generated pages of its Spec sections, so every field is reachable from the first day. A
// section no workspace names is added to ENGINE's inspector.
//
// The frame is a Board (its own items: the rail, the top bar, the inspector's header and tabs, the ribbon, the
// cockpit) over Panes (the workspace's stage and the inspector's page: rows, or a table's FieldPage). Smallest window 1100 x 700; the rail
// narrows to short words under 1280 wide. needsDraw() is true only when something drawn changed: an input, an ease
// still moving, a live value, a field, the dyno. As every Panel: time only from tick(dt), draw() changes nothing.
// F6 (Shift: back) moves the keyboard between the inspector and the stage, where Tab goes from handle to handle.
// The keys of docs/controls.md are the shell's: the frame takes only Cmd/Ctrl-Z (undo, Shift: redo) and Cmd/Ctrl-Y,
// and lets every other key through unless a text field has the caret.
#pragma once

#include <array>
#include <atomic>

#include "app/AskDialog.h"
#include "app/Cockpit.h"
#include "app/KeyDialog.h"
#include "app/LoadMeter.h"
#include "app/TryFirst.h"
#include "app/Panes.h"
#include "app/Workspace.h"
#include "kit/bind/Binding.h"
#include "kit/bind/Fields.h"
#include "kit/bind/Units.h"
#include "kit/inspect/PartCard.h"
#include "kit/inspect/RowsPage.h"
#include "kit/inspect/WheelSteps.h"
#include "kit/widgets/Basic.h"
#include "kit/widgets/Board.h"

#include <tee/app/Sources.h>

#include <algorithm>
#include <deque>
#include <functional>
#include <future>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <vector>

namespace tee::ui
{
    // A workspace on the rail: its id, its words (whole and short), the Spec sections a placeholder shows, what its
    // stage will show (a placeholder's text), and the package that makes it.
    struct WorkspaceSlot
    {
        std::string id, title, shortTitle;
        std::vector<std::string> sections;
        std::string promise;
        std::string package;
        bool ribbon = true;
        WorkspaceFactory make = nullptr;   // the slot's own workspace (a test's frame); none: the registered one, else a placeholder
    };
    // The ten of ui-design.md section 3, in the rail's order.
    std::vector<WorkspaceSlot> defaultSlots();

    class AppFrame final : public Board
    {
    public:
        static constexpr float kTopH = 48.0f, kRailW = 112.0f, kRailNarrowW = 64.0f, kCockpitH = 78.0f;
        static constexpr float kInspectorW = 340.0f, kRibbonH = 210.0f, kRibbonFoldedH = 30.0f, kHeadH = 34.0f;
        static constexpr int kMinW = 1100, kMinH = 700;

        // `dyno` and `scope` may be null (a source that has none: an empty curve, no arrays).
        AppFrame(FieldDoc& doc, Units& units, TelemetrySource& telemetry, FrameServices services,
                 DynoSource* dyno = nullptr, ScopeSource* scope = nullptr, std::vector<WorkspaceSlot> slots = defaultSlots(),
                 int width = 1280, int height = 800);
        ~AppFrame() override;

        // The workspaces.
        int workspaceCount() const noexcept { return static_cast<int>(workspaces_.size()); }
        Workspace& workspace(int i) const { return *workspaces_[static_cast<std::size_t>(i)]; }
        const WorkspaceSlot& slot(int i) const { return slots_[static_cast<std::size_t>(i)]; }
        int find(std::string_view id) const;                 // -1: none
        int shown() const noexcept { return shown_; }
        Workspace& current() const { return workspace(shown_); }
        void show(int i);
        bool placeholder(int i) const;                       // the stand-in of a package not here yet
        // A workspace in a window of its own (card FG3; FrameServices::detach): its Panel, a second instance of the
        // workspace `id` over this frame's context (app/Detached.h), so it must go before this frame. nullptr: no such
        // workspace, or a placeholder. While FrameServices::detached(id) says it is open, that workspace's stage here is
        // a card (SHOW raises the window, BRING BACK closes it) and the frame's own instance is neither ticked nor drawn:
        // one live instance at a time.
        // `beforeTick`: DetachedWorkspace::setBeforeTick's, for a shell that hands the Panel on as a funkgui::Panel.
        std::unique_ptr<funkgui::Panel> makeDetached(const std::string& id, std::function<void()> beforeTick = {});
        bool detachedShown() const;                          // the shown workspace is in its own window now
        funkgui::Rect detachedShowRect() const;              // the card's SHOW and BRING BACK (empty: no card)
        funkgui::Rect detachedBackRect() const;

        // J2's names, kept for the shell's --workspace (app/Offline.cpp): a "screen" is a workspace, named by its id;
        // its "page" an inspector page. show(s, page) shows the workspace, then the page (kept in range).
        struct Screen
        {
            std::string name;
        };
        int screenCount() const noexcept { return workspaceCount(); }
        Screen screenDef(int s) const { return { slot(s).id }; }
        int pageCount(int s) const { return s == shown_ ? inspectorPageCount() : 64; }
        void show(int s, int page)
        {
            show(s);
            showInspectorPage(std::clamp(page, 0, std::max(0, inspectorPageCount() - 1)));
        }

        // The selection and the inspector.
        Selection& selection() noexcept { return selection_; }
        void select(std::string path) { selection_.select(std::move(path)); }
        int inspectorPageCount() const noexcept { return static_cast<int>(pages_.size()); }
        int inspectorPageIndex() const noexcept { return page_; }
        // The ribbon's caption while the engine plays on tables from before an edit ("ON THE OLD TABLES UNTIL BAKED"; ""
        // otherwise): the predicted curve is the new build on the old calibration and moves when the bake lands.
        std::string ribbonStaleCaption() const;
        // A page as a .gui text, written when asked: for tests (a page shown as rows is never made from text); "" past the
        // last.
        std::string inspectorGui(int i) const { return i >= 0 && i < inspectorPageCount() ? textOf(pages_[static_cast<std::size_t>(i)]) : std::string(); }
        // What a page holds, as its rows show it (a table's page too); empty past the last.
        Outline inspectorOutline(int i) const { return i >= 0 && i < inspectorPageCount() ? pages_[static_cast<std::size_t>(i)].outline : Outline{}; }
        const std::string& inspectorTitle(int p) const;
        // Whether page i has a FieldPage, made from text: a table's, a note alone, a page given as text; never one of rows
        // the frame made (until a test asks for inspector() there).
        bool inspectorFromText(int i) const { return i >= 0 && i < inspectorPageCount() && pages_[static_cast<std::size_t>(i)].panel != nullptr; }
        // The page shown as a FieldPage (nullptr: the units page): a table's own; under rows, where the frame has none, one
        // made when a test asks (the frame itself asks only where no rows are shown).
        FieldPage* inspector() const;
        // The shown page as Rows (J2's RowsPage, the owner's pick, 25 Nov): what the inspector shows and gives the
        // pointer and keys to; nullptr while a FieldPage is shown (a table's page, the settings).
        RowsPage* inspectorRows() const;
        // How many times the inspector's pages have been made. Any tick may make them again (an action row, a key that
        // decides the pages, the units, the selection): the page inspectorRows() gives lives until the next remake, and
        // this count says when. A caller that keeps the page (or a row, a rect inside it) across a tick reads the count
        // before and compares it before using what it kept; a remake is never told by a page's address, which the
        // allocator may hand straight back (X-082).
        int inspectorMade() const { return inspectorMade_; }
        // A field's control in the inspector as shown, in window px: Rows' value box (a horizontal drag scrubs it, a
        // click types it or opens its menu), else the FieldPage's control (a vertical drag turns a knob). Empty: not
        // shown on the page in view.
        funkgui::Rect inspectorValueRect(const std::string& path) const;
        // The card on the picture (J2's PartCard, the owner's next pick): a press that selects a part on the stage
        // opens a card beside it with the part's first fields; a press on no part, Escape, another workspace, the chat
        // or the settings close it.
        const PartCard& partCard() const { return *card_; }
        FieldInspector& partCardItem() { return *cardItem_; }
        void showInspectorPage(int p);
        // The settings page (the top bar's SETTINGS; the inspector of a workspace with no Spec section): the audio
        // device, the theme, the units, the keys. unitsShown/showUnits are J2's names for it.
        bool unitsShown() const noexcept { return unitsPage_; }
        // The column's one line when the shown workspace has nothing of the Spec to set (GARAGE, DYNO, SCOPE) and neither
        // the settings nor the chat is open; "" otherwise. SETTINGS opens the settings there as everywhere, and closes them.
        std::string nothingLine() const;
        bool settingsShown() const noexcept { return unitsPage_; }
        void showUnits(bool on);
        void showSettings(bool on) { showUnits(on); }
        // The settings' CLAUDE DESKTOP row's line (FrameServices::desktopAllowed, allowDesktop, desktopStatus): a
        // refusal's why, the status (Session::statusNote), or what off means. Empty: no row.
        std::string desktopLine() const;
        // The settings' WHEEL row's line (FrameServices::wheelOn, setWheelOn, wheelStatus: card B's G29): its status, or
        // what off and on mean. Empty: no row.
        std::string wheelLine() const;
        // The CLUTCH row's line (FrameServices::autoClutchSays; "" when the row is not served), and the mode lit (-1: none).
        std::string clutchLine() const;
        int clutchLit() const;
        // The settings page's scroll, px, and its most (0: it fits); for tests.
        float settingsScroll() const noexcept { return settingsScroll_; }
        float settingsScrollMax() const noexcept { return settingsMax_; }

        // The key chat (card A's ChatView: a kit Widget the shell makes and hands over, so ui/ links nothing of the
        // assistant). The top bar's CHAT opens it in the inspector's column (the page, its tabs and the ribbon give it
        // the room and come back as they were when it closes); closed at first. Its key dialog (KeyDialog.h) opens from
        // the chat's "Add a key" (the shell's hook calls openKeyDialog) and from KEY in the column's header. With no
        // chat mounted there is no CHAT and no dialog.
        Widget& mountChat(std::unique_ptr<Widget> chat);
        bool chatMounted() const noexcept { return chat_ != nullptr; }
        bool chatOpen() const noexcept { return chatOpen_; }
        void openChat(bool on);
        funkgui::Rect chatRect() const;                      // the chat's room in the column (empty: closed)
        void openKeyDialog();
        bool keyDialogOpen() const noexcept { return keyDialog_ != nullptr && keyDialog_->isOpen(); }
        KeyDialog* keyDialog() const noexcept { return keyDialog_; }

        // A question the assistant puts to the owner (card A's SessionParts::ask): from any thread. The frame shows one
        // at a time (the next once the one open is answered and no key dialog is open), with the asker's words for yes
        // and no (none: YES and NO); the future answers true for yes. NO, Escape, and a frame that goes before it is
        // answered: false (nothing is lost by a question unanswered).
        // `withdrawn` (may be null; card A's, 27 Nov): raised by the asker, from any thread, when it no longer waits for
        // the answer. A queued question so raised is never shown (its future false); an open one closes on the frame's
        // next tick, its answer set to no (which nobody reads), and the next question opens in its place.
        std::future<bool> ask(std::string question, std::string yes = {}, std::string no = {},
                              std::shared_ptr<const std::atomic<bool>> withdrawn = {});
        bool askOpen() const noexcept { return askDialog_ != nullptr && askDialog_->isOpen(); }
        // Whether the keyboard is with a text field (the owner's report, 29 Nov, item 3): ONE rule for every field, the
        // item holding the keys anywhere down the focus (the frame's own, then the pane with the keys, a Rows page, a
        // workspace, a field page, and so on) says Item::takesAllKeys(). True while a value, a search, a name, a note,
        // a key or the chat's line is typed, and while the ask or key dialog is open. While it is, the application's
        // loop gives the driver no key (B's half: Controls::setTyping): Return goes to the field, Space types a space.
        // The walk knows Board (the frame, every workspace, a Rows page), GuiPanel (a field page) and Panes; any other
        // Panel answers false. None other holds a text entry today (29 Nov): every workspace is a Board, and only the
        // frame has an inner Panel (its Panes).
        bool keysToText() const;
        // Whether a control is being dragged with the pointer: held, and its gesture open on the document (a handle opens
        // it at the press, so that a Shift between the press and the first move is the drag's too). While it is, a Shift pressed is the drag's own, its
        // fine step, and not the driver's clutch (the lead's ruling, 22 Dec; the application's loop asks:
        // app/WindowEvents.h). A burst of the wheel or of the keys is a gesture and no drag.
        bool dragOpen() const { return pointerHeld_ && doc_.gestureOpen(); }
        // For a test that types (B's, through real SDL events; frame.keys.text): each opens a text entry as a person
        // would (the wheel over the inspector to bring a value's row into view; a press and a release at its place,
        // through the frame's own pointer handling) and says what came of it, so a failure says which step failed. By
        // its accessible title ("Save as", "Notes", "Search": a kit TextField of the shown workspace or the frame); the
        // inspector's value of a field path; the inspector's search box.
        enum class Opened
        {
            typing,      // pressed, and keysToText() is true
            none,        // no such entry: no field of that path, no row for it on the page shown, no such title
            outOfView,   // its row could not be brought into view (the wheel ran out)
            notTyping    // pressed, and keysToText() is still false
        };
        static const char* openedWords(Opened o);
        Opened openTextEntry(const std::string& title);
        Opened openInspectorValue(const std::string& path);
        Opened openInspectorSearch();
        // A text entry's text now, by its accessible title (as typed while it is open, else what it shows); "" when none.
        std::string textEntryText(const std::string& title) const;
        AskDialog* askDialog() const noexcept { return askDialog_; }
        bool ribbonFolded() const noexcept { return folded_; }
        void foldRibbon(bool folded);

        // A game controller's command (kit/gui/EditCommand.h: the owner's card, 26 Nov; card B maps the G29's buttons), on
        // the interface's thread; true when something took it. Offered first to the item in focus: the frame's own, then
        // the inspector's (the rows, given the focus first when nothing has it: RowsPage::focusFirst; a table's page: its
        // table). What comes back false the frame does: the workspaces in the rail's order, wrapping; the inspector's
        // pages, stopping at the ends; undo and redo as the buttons; back closes the part card, the chat, the settings,
        // or leaves a table's page for the rows it was opened from (its row in focus). False while a dialog asks.
        bool edit(EditCommand c, bool fine = false);

        // The builds on disk (GARAGE's; the shell's implementation): ticked once a frame. None: GARAGE uses its own.
        void setLibrary(garage::Library* library);
        // The stage the frame gives a workspace in a window of w x h (the same whatever the ribbon does): at the
        // smallest window, 1100 x 700, {64, 48, 696, 574}; at 1600 x 1000, {112, 48, 1128, 874}.
        static funkgui::Rect stageFor(int w, int h);

        // Where things are (window px), for tests and probes.
        float railWidth() const noexcept;
        funkgui::Rect railRect(int i) const;
        funkgui::Rect stageRect() const;
        funkgui::Rect inspectorRect() const;                 // the page's room (under the header and tabs)
        funkgui::Rect ribbonRect() const;                    // empty: no ribbon in this workspace
        funkgui::Rect cockpitRect() const;
        funkgui::Rect startRect() const;
        funkgui::Rect pedalRect(int pedal) const;            // 0 throttle, 1 brake, 2 clutch
        funkgui::Rect inspectorTabRect(int p) const;
        RpmBar& rpmBar() const { return *rpm_; }
        const std::vector<Stepper*>& unitSteppers() const noexcept { return unitSteppers_; }
        int railFocus() const;                               // the rail button with the keyboard's focus; -1: none
        PedalBar& pedal(int i) const { return *pedals_[static_cast<std::size_t>(i)]; }
        const PanelControls& panelControls() const noexcept { return controls_; }
        std::string engineSentence() const;

        // Every field an inspector page shows a control or a widget for, by the document's index, over every workspace
        // with nothing selected (it shows each in turn and comes back): every field that is not hidden must be in it.
        std::vector<int> fieldsShown();
        // Every field an inspector page says is absent in the build as it is now (J2's `absent "path" "reason"` lines: a
        // workspace's own page writes them, the generated pages write one for each sectionOmits() path), by the document's
        // index, over every workspace with nothing selected (each shown in turn, as fieldsShown): such a field needs no row.
        std::vector<int> fieldsNotRead();
        // A press on the inspector's action row `id` (J2's `action` element, RowsPage::setOnAction): the shown workspace's
        // inspectorAction, in one gesture (one step of undo, none when it writes nothing). The inspector is made again on
        // the frame's next tick, on the same page, never inside this call (the press comes from inside the page's own
        // handlers: J2's seam); pressed from the keys, the keys go back to the action's row. True: the workspace did it.
        bool inspectorAction(const std::string& id);
        bool inspectorActionPending() const noexcept { return actionRemake_; }
        // The keys to the inspector's page (as a Tab into it gives them); false when it has none.
        bool giveInspectorKeys();
        bool inspectorHasKeys() const { return panes_->hasKeys(inspectorPane()); }   // and whether it has them

        // How many frames were drawn (draw() calls), and whether one is wanted now.
        int drawCount() const noexcept { return draws_; }

        // funkgui::Panel
        void tick(float dt) override;
        void draw(funkgui::Canvas& c, const funkgui::Theme& th) override;
        bool needsDraw() const override;
        // An id the frame's Panes listed (a pane's number in bits 28 to 31: the stage, the inspector) goes to Panes;
        // the rest are the Board's (its items from kIdBase). Board alone sent only ids below kIdBase to its inner Panel,
        // so a press through the frame reached no pane (card UI-P1, found with ViewWorkspace's ids).
        void a11yAction(uint32_t id, funkgui::A11yAction a, double value) override;
        bool key(const funkgui::KeyEvent& e) override;
        void setKeyReleases(bool on) override;   // FG4: the frame and its field pages
        void keysLost() override;                // FG4: the frame and its panes (the inspector's page is one)
        void pointerDown(const funkgui::PointerEvent& e) override;
        void pointerDrag(const funkgui::PointerEvent& e) override;
        void pointerUp(const funkgui::PointerEvent& e) override;
        void pointerMove(const funkgui::PointerEvent& e) override;
        bool wheel(const funkgui::WheelEvent& e) override;
        bool wantsFullRate() const override;

    protected:
        void arrange() override;
        void attached() override;
        funkgui::Panel* inner() const override { return panes_.get(); }
        void drawGround(funkgui::Canvas& c, const funkgui::Theme& th) const override;
        void drawOver(funkgui::Canvas& c, const funkgui::Theme& th) const override;

    private:
        struct Page
        {
            std::string title, gui;                          // gui: a workspace's own page given as text alone, else ""
            Outline outline;                                 // what the page holds: built, or read back from such a text
            bool own = false;                                // the workspace's own page, not a generated one
            mutable std::unique_ptr<FieldPage> panel;        // a page with no rows (a table's); under rows only once a test
                                                             // has asked for inspector()
            std::unique_ptr<RowsPage> rows;                  // after panel: destroyed first
        };
        std::string textOf(const Page& page) const;          // its .gui text, written now
        void makePanel(const Page& page) const;
        funkgui::Panel* inspectorPane() const;               // the shown page's rows, else its FieldPage
        void openTable(const RowsPage::Table& t);            // a table's row in Rows: its own page
        Item* tableItem() const;                             // the shown table page's table (nullptr: none)
        void makeWorkspaces();
        void makeCockpit();
        void makeInspector();                                // the pages for the current workspace and selection
        int inspectorMade_ = 0;
        void remakeInspectorKeepingPage();                   // the same, on the page of the same title (else the nearest)
        void listWaits();                // the list shown is another: its wheel writes nothing until the pointer moves
        // A list that comes from under something, the settings, the chat, another page: its wheel has rested, and no row is the wheel's until
        // the pointer moves.
        void comesAgain(FieldInspector::Stand& list) const;
        // The page and its list as they stand, for one made again in their place. The settings take the page's place: `beforeSettings_`
        // is what it was, given back as they close (the keyboard's row among it). Another workspace or part closes them by itself.
        struct Kept
        {
            std::string title;
            int page = 0;
            std::optional<FieldInspector::Stand> list;
            bool focused = false, keys = false;
        };
        Kept keepPage() const;
        void givePage(const Kept& was);         // after makeInspector(): its page chosen, the frame laid out, its list as it was
        std::optional<Kept> beforeSettings_;
        std::pair<int, int> listSeen_{ -1, -1 };   // the list shown at the last arrange(): the making of its pages, its page
        bool actionRemake_ = false;                          // an action row was pressed: the inspector again at the tick
        std::string actionFocus_;                            // ... and the keys back on that action (pressed from the keys)
        bool keysLast_ = false;                              // the last input was a key (not a press)
        int homeWorkspace() const;                           // ENGINE's index (else 0): rest_'s pages go there
        void placeInspector();
        void setPanes();
        int tabRows() const noexcept;
        std::vector<std::string> sectionsOf(int ws) const;
        std::uint64_t frameKey() const;
        void report();

        FieldDoc& doc_;
        Units& units_;
        TelemetrySource& telemetry_;
        FrameServices services_;
        std::unique_ptr<DynoSource> ownDyno_;
        std::unique_ptr<ScopeSource> ownScope_;
        DynoSource* dyno_;
        ScopeSource* scope_;
        Selection selection_;
        std::unique_ptr<WorkspaceContext> ctx_;
        std::vector<WorkspaceSlot> slots_;
        std::vector<std::unique_ptr<Workspace>> workspaces_;
        std::vector<bool> placeholders_;
        std::vector<std::string> rest_;                      // sections no workspace names (ENGINE's inspector)
        std::unique_ptr<Panes> panes_;
        int shown_ = 0;
        // the inspector
        std::vector<Page> pages_;
        int page_ = 0;
        int tableFrom_ = -1, tableField_ = -1;               // openTable's: the Rows page it left, the table's first field
        bool unitsPage_ = false, folded_ = false;
        std::uint32_t selectionSeen_ = 0, unitsSeen_ = 0;
        std::uint64_t inspectorKeySeen_ = 0;   // the shown workspace's inspectorKey() the pages were made for
        std::string inspectorHead_, pagesFor_;
        std::vector<Button*> tabs_;
        Button *clear_ = nullptr, *fold_ = nullptr, *unitsButton_ = nullptr;
        // the settings page (unitsPage_): audio, theme, units, keys
        Label* audioLine_ = nullptr;
        Button *audioMenu_ = nullptr, *graphite_ = nullptr, *paper_ = nullptr, *full_ = nullptr, *economy_ = nullptr;
        Button *warmStart_ = nullptr, *coldStart_ = nullptr;   // ENGINE START (FrameServices::coldStart)
        Button *desktopOff_ = nullptr, *desktopOn_ = nullptr;  // CLAUDE DESKTOP (FrameServices::allowDesktop)
        float desktopNoteY_ = -1.0f;
        Button *wheelOff_ = nullptr, *wheelOn_ = nullptr;      // WHEEL (FrameServices::wheelOn)
        std::array<Button*, 3> clutch_{};                      // CLUTCH (FrameServices::clutchMode): shifter's, automatic, yours
        // The settings page's scroll (placeSettings): px moved up, and its most (0: the rows fit, no scroll); the widgets
        // out of the room with their places; the window size it was for (a new size: back to the top).
        float settingsScroll_ = 0.0f, settingsMax_ = 0.0f;
        std::vector<std::pair<Widget*, funkgui::Rect>> settingsClipped_;
        std::pair<int, int> settingsSize_{ 0, 0 };
        void placeSettings(const funkgui::Rect& room);
        std::vector<Widget*> settingsWidgets() const;
        bool scrollSettings(float to);   // clamped to [0, most]; true: it moved (the page laid out again)
        bool bringSettingsIn(const Item& it);   // a stop out of the room scrolled in whole; false: it was not out
        bool pointerHeld_ = false;              // between a press and its release (the page does not scroll under it)
        funkgui::Point pointer_{ -1.0f, -1.0f };   // where it was last
        void pointerAt(funkgui::Point p, bool pressed = false);
        // The settings page's wheel, by the inspector list's rule (FieldInspector::wheel): a unit is stepped only where the pointer went
        // to it or pressed it, and what began by scrolling the page goes on scrolling it until it has rested half a second.
        Stepper* stepperAt(funkgui::Point p) const;   // the stepper whose signs or value is there, nullptr: none
        bool settingsWheel(const funkgui::WheelEvent& e);
        Stepper* settingsUnder_ = nullptr;      // the one the pointer went to
        WheelSteps settingsSteps_;              // a trackpad's small events add up to a step
        float settingsRest_ = 1.0f, settingsStepped_ = 1.0f;   // s since the page was scrolled, and since a stepper took the wheel
        bool settingsSeen_ = false;             // the page was shown at the last arrange()
        float clutchNoteY_ = -1.0f;
        float wheelNoteY_ = -1.0f;
        std::string desktopWhy_;                               // the switch's last refusal (cleared by a change)
        void setDesktop(bool on);
        // the card on the picture
        FieldInspector* cardItem_ = nullptr;
        std::unique_ptr<PartCard> card_;
        // the key chat
        Widget* chat_ = nullptr;
        ChatSlot* chatSlot_ = nullptr;   // made before the dialogs: they draw over the chat
        // the assistant's questions (ask): queued from any thread, shown on the frame's
        struct Question
        {
            std::string text, yes, no;
            std::shared_ptr<std::promise<bool>> answer;
            std::shared_ptr<const std::atomic<bool>> withdrawn;   // the asker's: raised, it no longer waits
            bool isWithdrawn() const { return withdrawn && withdrawn->load(std::memory_order_acquire); }
        };
        std::mutex askMutex_;
        std::deque<Question> asks_;
        AskDialog* askDialog_ = nullptr;
        int askIndex_ = -1;
        void nextQuestion();
        std::shared_ptr<const std::atomic<bool>> openWithdrawn_;   // the open question's flag (the frame's thread only)
        bool withdrawing_ = false;                                  // closing a withdrawn question: its close lays out nothing
        bool closing_ = false;           // the destructor runs: an answer given now lays nothing out
        KeyDialog* keyDialog_ = nullptr;
        int keyDialogIndex_ = -1;
        Button *chatButton_ = nullptr, *keyButton_ = nullptr;
        bool chatOpen_ = false;
        float startNoteY_ = -1.0f;
        float qualityNoteY_ = 0.0f, settingsHeadX_ = 0.0f;
        std::vector<std::pair<std::string, float>> settingsHeads_;   // a heading and its y (arrange's)
        float keysY_ = 0.0f;
        std::vector<Stepper*> unitSteppers_;
        std::vector<std::unique_ptr<funkgui::ParamPort>> unitPorts_;
        DynoRibbon* ribbon_ = nullptr;
        // the card of a workspace in its own window (FG3)
        Label* detachedLine_ = nullptr;
        Button *detachedShow_ = nullptr, *detachedBack_ = nullptr;
        bool detachedSeen_ = false;      // detachedShown() as last laid out
        std::shared_ptr<int> detachedAlive_ = std::make_shared<int>(0);   // makeDetached's Panels alive (the destructor's check)
        // the top bar and the rail
        std::vector<Button*> rail_;
        Widget* railMarks_ = nullptr;
        Label *name_ = nullptr, *sentence_ = nullptr, *status_ = nullptr;
        Label* staleLine_ = nullptr;   // under the status line while the engine plays on tables from before an edit
        Bar *level_ = nullptr, *limiter_ = nullptr;
        LoadMeter* load_ = nullptr;       // the simulator's peak share of a core, its verdict, the dropouts
        LoadAdvice* advice_ = nullptr;    // the sentence while the build does not fit at this quality
        Button* adviceButton_ = nullptr;  // QUALITY: the settings page
        TryFirstCard* tryFirst_ = nullptr;    // the first launch's card, over the stage's top right
        Button* tryFirstClose_ = nullptr;
        std::string tryFirstNotes_;           // what the card shows now (empty: none)
        bool tryFirstClosed_ = false, sawRunning_ = false;
        void closeTryFirst();
        // A burst of steps still open (the wheel, the arrows or a controller, on a row, a table or the stage: a gesture
        // until it has rested) closed now; a drag with the pointer left as it is.
        void closeBursts();
        // The inspector's part of it (the rows, the card, a table): also before a page is left or the pages are made again.
        // A burst closes itself once it has rested, but a page not shown is not ticked, and one made again is gone: its
        // gesture would stay open for good, and undo do nothing.
        void closeInspectorBursts();
        void keysToNextPane(bool back);  // F6 and Shift+F6: the keys from the inspector to the stage and on round
        // Every way to undo and redo (the buttons, the keys, a controller, the detached window's keys): the service's,
        // after closeBursts(), and nothing while a gesture is still open (FieldDoc::gestureOpen: a drag under way).
        void undoRedo(bool redo);
        void writeHelp();                // hover help for the frame's own items
        std::string bakeWords() const;   // the bake's state as the status line says it (empty: nothing to say)
        BakeStatus bakeStatus() const;   // FrameServices::bakeStatus, else its sparkMap parsed (BakeStatus.h)
    public:
        // SETTLED (the owner's report of 29 Nov, item 9: "no explicit settled signal an agent can wait on, so I used fixed
        // waits"; the lead's ruling 19:30): what the build waits on before what is shown is of it as it stands, in words,
        // "" when nothing: the calibration bake current (baked, checked or none: not resting, baking or checking), and the
        // dyno's prediction made of the build as it is (none being made, and the last made after the last change). While
        // the window does not tick (FrameServices::windowTicking false: minimised) neither finishes (each is made in the
        // background but asked for and taken in on the tick), and the answer says so, naming which, or one who waits
        // would wait out a limit for nothing; it then begins "the window is minimised: ". Card A's get_status carries settled()
        // through FrameServices (B's wiring). The status line says "Settled" while it holds over a bake that is current.
        std::string waitingOn() const;
        bool settled() const { return waitingOn().empty(); }
    private:
        // What stopped the engine, while it does; else what the last load changed of its file, for this long: said in the
        // status line's place, over the bake's words
        static constexpr float kSaidSeconds = 20.0f;
        std::vector<std::string> loadSaid_;   // its forms, the longest first
        float loadSaidLeft_ = 0.0f;
        std::uint64_t loadsSeen_ = 0;
        std::pair<std::string, std::string> loadSaidLines(float room) const;   // the first that fits one line or two, whole
        bool saidShown_ = false;
        // The bake's reason ("restarted: compression changed") follows its count where both fit the line. Where they do not
        // it has the line below: for as long as it stands, or, while old tables are in use and that line is theirs, for its
        // first seconds (it is news, and they are a state that lasts).
        static constexpr float kReasonSeconds = 6.0f;
        std::string bakeReasonSeen_;
        float bakeReasonLeft_ = 0.0f;
        float statusSpan_ = 0.0f;       // from the name's left edge to the load, as last laid out
        bool bakeReason_ = false;       // there was a reason, as last laid out
        bool bakeReasonBelow_ = false;  // on the line below, as last laid out
        bool bakeReasonBelowNow(float span) const;
        bool bakeShown_ = false, staleShown_ = false;   // the bake's words and its stale line, as last laid out
        Button *undo_ = nullptr, *redo_ = nullptr;
        // the cockpit
        Button* start_ = nullptr;
        std::vector<Button*> modes_;
        RpmBar* rpm_ = nullptr;
        std::vector<Readout*> readouts_;
        BrakeLamp* brake_ = nullptr;   // a truck's engine brake (card D2): shown while engineBrakeState(ctx).shown
        std::vector<PedalBar*> pedals_;
        PanelControls controls_{};
        int localMode_ = 0;
        // drawing only when something changed
        bool dirty_ = true;
        std::uint64_t drawnKey_ = 0;
        int draws_ = 0;
    };

    // The frame over a document: what the shell shows once it has a Build (docs/handoffs/u1-frame.md).
    // `slots`: the rail (UI-P1's pilots: slotsWithPilots, ui/app/ViewWorkspace.h).
    std::unique_ptr<AppFrame> makeAppFrame(FieldDoc& doc, Units& units, TelemetrySource& telemetry, FrameServices services,
                                           DynoSource* dyno = nullptr, ScopeSource* scope = nullptr,
                                           std::vector<WorkspaceSlot> slots = defaultSlots());
}
