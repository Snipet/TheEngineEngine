// ui/app/ViewWorkspace.cpp: see ViewWorkspace.h.
#include "app/ViewWorkspace.h"

#include "app/Sheet.h"

#include <algorithm>

namespace tee::ui
{
    namespace fui = funkgui::ui;

    // ---- StageView --------------------------------------------------------------------------------------------------

    void StageView::setStage(const funkgui::Rect& stage)
    {
        if (stage.x == stage_.x && stage.y == stage_.y && stage.w == stage_.w && stage.h == stage_.h)
            return;
        stage_ = stage;
        invalidate();
    }

    funkgui::Rect StageView::stage() const
    {
        if (!stage_.isEmpty())
            return stage_;
        const fui::Size s = viewSize();
        return { 0.0f, 0.0f, s.w, s.h };
    }

    fui::Element StageView::build(fui::BuildContext& cx)
    {
        const funkgui::Rect s = stage();
        fui::Element box = fui::div();
        box.id("stage").absolute().left(s.x).top(s.y).w(s.w).h(s.h).child(buildStage(cx));
        fui::Element root = fui::div();
        root.sizeFull().child(std::move(box));
        return root;
    }

    // ---- ViewWorkspace ----------------------------------------------------------------------------------------------

    ViewWorkspace::ViewWorkspace(WorkspaceContext& context, Names names, std::unique_ptr<StageView> view)
        : Workspace(context), names_(std::move(names)), view_(std::move(view))
    {
        view_->resize(width(), height());
    }

    ViewWorkspace::~ViewWorkspace() = default;

    bool ViewWorkspace::moving() const { return view_->wantsFullRate() || Workspace::moving(); }

    std::uint64_t ViewWorkspace::drawKey() const
    {
        // The frame draws when its key differs from the one it took after its last frame (AppFrame::needsDraw, draw).
        // The key moves at every asking while the View has something new to draw, so the frame draws whatever key it
        // took (a View animating by requestFrame() is still asking after the frame drew it); an idle View's stays put.
        if (view_->needsDraw())
            ++asked_;
        return asked_;
    }

    void ViewWorkspace::resize(int w, int h)
    {
        view_->resize(w, h);
        Workspace::resize(w, h);   // arrange(): layout() for the stage
    }

    void ViewWorkspace::layout(const funkgui::Rect& stage) { view_->setStage(stage); }

    void ViewWorkspace::attached()
    {
        if (host() == nullptr)
            return;
        sheet::follow(host()->themeIndex());   // the shared sheet (UI-P1c, contract B) before the View's first build
        view_->attach(*host());
    }

    void ViewWorkspace::tick(float dt)
    {
        // The theme can move between any two ticks (the window's preference): the sheet follows it before the View's
        // tick, which sees the theme and the tokens move together and rebuilds once. Two compares when nothing moved.
        if (host() != nullptr)
            sheet::follow(host()->themeIndex());
        Workspace::tick(dt);
    }

    void ViewWorkspace::remap() const
    {
        const uint32_t rev = view_->a11yRevision();
        if (mapped_ && rev == remapped_)
            return;
        mapped_ = true;
        remapped_ = rev;
        std::vector<funkgui::A11yItem> items;
        view_->accessibility(items);
        listed_ = items.size();
        // Ids keep their small number while the View keeps the element; the table is started again only when it has
        // grown far past what the View lists (elements come and go: a list's rows), so it stays small.
        if (toView_.size() > 4 * items.size() + 1024)
        {
            toHost_.clear();
            toView_.clear();
        }
        for (const funkgui::A11yItem& it : items)
            if (it.id != 0 && toHost_.find(it.id) == toHost_.end())
            {
                toView_.push_back(it.id);
                toHost_.emplace(it.id, static_cast<uint32_t>(toView_.size()));
            }
    }

    uint32_t ViewWorkspace::hostId(uint32_t id) const
    {
        remap();
        const auto it = toHost_.find(id);
        return it == toHost_.end() ? 0u : it->second;
    }

    uint32_t ViewWorkspace::viewId(uint32_t id) const
    {
        remap();
        return id >= 1 && id <= toView_.size() ? toView_[id - 1] : 0u;
    }

    void ViewWorkspace::accessibility(std::vector<funkgui::A11yItem>& out) const
    {
        const std::size_t first = out.size();
        remap();
        Workspace::accessibility(out);   // the View's (Board's inner Panel) first: listed_ of them; then the Board's own
        const std::size_t end = std::min(out.size(), first + listed_);   // items (none today), whose ids stay as they are
        for (std::size_t i = first; i < end; ++i)
        {
            funkgui::A11yItem& it = out[i];
            it.id = hostId(it.id);
            if (it.parent != 0)
                it.parent = hostId(it.parent);
        }
    }

    void ViewWorkspace::a11yAction(uint32_t id, funkgui::A11yAction a, double value)
    {
        if (id >= Board::kIdBase)
            return Workspace::a11yAction(id, a, value);
        if (const uint32_t v = viewId(id); v != 0)
            view_->a11yAction(v, a, value);
    }

    // ---- the pilot's switch -----------------------------------------------------------------------------------------

    WorkspaceFactory pilotFactory(const std::string& id, const std::vector<PilotEntry>& pilots)
    {
        for (const PilotEntry& p : pilots)
            if (id == p.id)
                return p.make;
        return nullptr;
    }

    std::vector<WorkspaceSlot> slotsWithPilots(const std::vector<std::string>& ids, std::string& why,
                                               const std::vector<PilotEntry>& pilots)
    {
        std::vector<WorkspaceSlot> slots = defaultSlots();
        for (const std::string& id : ids)
        {
            const auto slot = std::find_if(slots.begin(), slots.end(), [&](const WorkspaceSlot& s) { return s.id == id; });
            const WorkspaceFactory make = pilotFactory(id, pilots);
            if (slot == slots.end() || make == nullptr)
            {
                std::string have;
                for (const PilotEntry& p : pilots)
                    have += std::string(have.empty() ? "" : ", ") + p.id;
                why += (why.empty() ? "" : "; ") + std::string("no pilot for '") + id + "' (there are: "
                       + (have.empty() ? std::string("none") : have) + ")";
                continue;
            }
            slot->make = make;
        }
        return slots;
    }
}
