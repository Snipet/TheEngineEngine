// tests/ui/views/StageHelpTests.cpp: hover help on the workspaces' stages (the owner's ask, 25 Nov: "tooltips for when
// the user hovers over a dial"). U1's ui.build checks every Spec field a person sets has its ui::help, and so every
// bound control on an inspector page says something; this checks the rest: every item on every registered stage that
// the pointer can rest on (a button, a dial, a plot, a list, a lamp...) has its sentence (Widget::setHelp,
// Item::help), so the next control added without one fails here. A label takes no pointer (Label::contains is false):
// it is the text it shows.
#include "ViewKit.h"

#include "app/AppFrame.h"
#include "kit/bind/Binding.h"
#include "kit/widgets/Basic.h"
#include "kit/widgets/Board.h"
#include "kit/widgets/Widget.h"

#include <funkgui/panel/HeadlessHost.h>

#include <vector>

#include <string>
#include <utility>

namespace
{
    using namespace tee::test::views;

    // "" when every item the pointer can rest on says something; else a line each (its kind and title).
    std::string unhelped(tee::ui::Workspace& ws)
    {
        std::string out;
        for (int i = 0; i < ws.count(); ++i)
        {
            tee::ui::Item& it = ws.item(i);
            if (!it.shown() || !it.contains(it.centre()))
                continue;
            std::string title, body;
            funkgui::Rect anchor{};
            const bool says = it.help(title, body, anchor);
            char spec[160];
            it.specLine(spec, sizeof spec);
            if (!says || body.empty())
                out += std::string("  ") + ws.id() + ": " + spec + " has no help\n";
            else if (body == title)
                out += std::string("  ") + ws.id() + ": " + spec + "'s help only repeats its title\n";
        }
        return out;
    }

    // The shown item titled `title` (a Widget's title), or nullptr.
    tee::ui::Widget* titled(tee::ui::Workspace& ws, const std::string& title)
    {
        for (int i = 0; i < ws.count(); ++i)
            if (auto* w = dynamic_cast<tee::ui::Widget*>(&ws.item(i)); w != nullptr && w->shown() && w->title() == title)
                return w;
        return nullptr;
    }

    // The pointer rested on `title`'s item long enough for its help: the tooltip's text ("" if none showed).
    std::string hover(StageRig& rig, const std::string& title)
    {
        tee::ui::Widget* w = titled(*rig.ws, title);
        if (w == nullptr)
            return {};
        rig.host->moveTo(w->bounds().centreX(), w->bounds().centreY(), 2);
        rig.host->tick(40);
        return rig.ws->tooltip().shown() ? rig.ws->tooltip().text() : std::string();
    }

    // Every registered workspace's stage, at the smallest window's stage and the large one's, each with its own demo
    // hook; every item the pointer can rest on says what it does or shows.
    VIEW_TEST(testStagesHelp, "stages.help")
    {
        int seen = 0;
        for (const tee::ui::WorkspaceEntry& e : tee::ui::registeredWorkspaces())
            for (const FrameSize size : { FrameSize::smallest, FrameSize::large })
            {
                StageRig rig(e.make, size);
                const std::string why = unhelped(*rig.ws);
                CHECK_MSG(why.empty(), std::string("\n") + why);
                ++seen;
            }
        CHECK(seen >= 2);
        // And it shows: the pointer resting on SCOPE's FREEZE brings its line, beside it and not over it.
        for (const tee::ui::WorkspaceEntry& e : tee::ui::registeredWorkspaces())
            if (std::string(e.id) == "scope")
            {
                StageRig rig(e.make, FrameSize::smallest);
                const std::string text = hover(rig, "FREEZE");
                CHECK_MSG(text.find("Hold every plot") != std::string::npos, text);
                const funkgui::Rect box = rig.ws->tooltip().box(), at = titled(*rig.ws, "FREEZE")->bounds();
                CHECK(!(box.x < at.right() && at.x < box.right() && box.y < at.bottom() && at.y < box.bottom()));
            }
        return 0;
    }

    // Pictures, no checks (labelled nightly by its name's ".pictures"): a tooltip showing on four stages, for a person
    // to look at (out/ui/stages.help.*.png).
    VIEW_TEST(testStagesHelpPictures, "stages.help.pictures")
    {
        const std::pair<const char*, const char*> shots[] = { { "scope", "Cylinder pressure" }, { "dyno", "Steps" },
                                                              { "listen", "TUNNEL" }, { "garage", "POWER" } };
        for (const tee::ui::WorkspaceEntry& e : tee::ui::registeredWorkspaces())
            for (const auto& [id, title] : shots)
                if (std::string(e.id) == id)
                {
                    StageRig rig(e.make, FrameSize::smallest);
                    hover(rig, title);
                    picture(std::string("stages.help.") + id, *rig.host);
                }
        return 0;
    }

    // The accessibility tree carries the hover help (docs/plan/accessibility.md section 1's two holes): a screen
    // reader speaks what the tooltip shows. A kit widget's setHelp sentence is its item's help (Board::accessibility),
    // and a bound control's Options::help is its row's (GuiPanel::accessibility).
    const funkgui::A11yItem* titledItem(const std::vector<funkgui::A11yItem>& items, const std::string& title)
    {
        for (const funkgui::A11yItem& it : items)
            if (it.title == title)
                return &it;
        return nullptr;
    }

    // A widget whose accessibility() says a help of its own: the hover sentence does not replace it.
    class OwnWords final : public tee::ui::Widget
    {
    public:
        explicit OwnWords(uint32_t id) : Widget(id) { setTitle("Own"); }
        void draw(funkgui::Canvas&, const funkgui::Theme&, bool) const override {}
        void accessibility(std::vector<funkgui::A11yItem>& out) const override
        {
            funkgui::A11yItem it;
            it.id = id_;
            it.role = funkgui::A11yRole::staticText;
            it.title = "Own";
            it.help = "its own words";
            it.bounds = bounds_;
            out.push_back(std::move(it));
        }
        bool a11yAction(uint32_t, funkgui::A11yAction, double, funkgui::GestureController&) override { return false; }

    protected:
        const char* kind() const override { return "own"; }
    };

    class HelpBoard final : public tee::ui::Board
    {
    public:
        HelpBoard() : Board(400, 200)
        {
            said_ = &make<tee::ui::Button>("Say", [] {});
            said_->setHelp("Says what this button does");
            make<tee::ui::Button>("Quiet", [] {});
            make<OwnWords>().setHelp("the hover sentence");
        }

    protected:
        void arrange() override
        {
            item(0).setPlace({ 10.0f, 10.0f, 80.0f, 24.0f }, true);
            item(1).setPlace({ 100.0f, 10.0f, 80.0f, 24.0f }, true);
            item(2).setPlace({ 190.0f, 10.0f, 80.0f, 24.0f }, true);
        }

    private:
        tee::ui::Button* said_ = nullptr;
    };

    VIEW_TEST(testA11yHelpKit, "a11y.help.kit")
    {
        HelpBoard board;
        funkgui::HeadlessHost host(board, 0, 1.0f);
        host.tick(2);
        std::vector<funkgui::A11yItem> items;
        board.accessibility(items);
        const funkgui::A11yItem* say = titledItem(items, "Say");
        const funkgui::A11yItem* quiet = titledItem(items, "Quiet");
        CHECK(say != nullptr && quiet != nullptr);
        if (say != nullptr)
            CHECK_MSG(say->help == "Says what this button does", "Say's help: \"" + say->help + "\"");
        if (quiet != nullptr)
            CHECK(quiet->help.empty());   // nothing said: nothing made up
        const funkgui::A11yItem* own = titledItem(items, "Own");
        CHECK(own != nullptr);
        if (own != nullptr)   // an item's own help stays (Board::accessibility's guard)
            CHECK_MSG(own->help == "its own words", "Own's help: \"" + own->help + "\"");
        return 0;
    }

    VIEW_TEST(testA11yHelpInspector, "a11y.help.inspector")
    {
        tee::ui::DemoRig demo;
        const std::string gui = "knob engine.compression\nknob engine.cylinders\n";
        tee::ui::GuiPanel::Options o;
        o.width = 320;
        tee::ui::FieldPage page(demo.doc, demo.units, demo.engine, { { "page.gui", gui } }, o);
        funkgui::HeadlessHost host(page, 0, 1.0f);
        host.tick(2);
        std::vector<funkgui::A11yItem> items;
        page.accessibility(items);
        const funkgui::A11yItem* c = titledItem(items, "COMPRESSION");
        CHECK_MSG(c != nullptr, "no COMPRESSION in the page's tree");
        if (c != nullptr)
            CHECK_MSG(c->help.find("volume at the bottom of the stroke") != std::string::npos,
                      "Compression's help: \"" + c->help + "\"");
        // a field with no help of its own (the demo's Cylinders) gets none made up
        if (const funkgui::A11yItem* n = titledItem(items, "CYLINDERS"))
            CHECK_MSG(n->help.empty(), "Cylinders' help: \"" + n->help + "\"");
        return 0;
    }
}
