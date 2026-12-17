// tests/ui/views/FrameA11yTests.cpp: an accessibility action through the frame reaches the pane it names
// (AppFrame::a11yAction). The frame lists each pane's items with the pane's number in bits 28 to 31 (ui/app/Panes.h);
// Board alone sent only ids below its kIdBase (2^24) to its inner Panel, so a press through the frame on anything of
// the stage or the inspector was dropped (found by card UI-P1, 17 Dec; nothing tested it). Behaviour only: no frame is
// drawn here.
#include "ViewKit.h"

#include "app/AppFrame.h"
#include "app/Panes.h"

namespace
{
    using namespace tee::test::views;
    using tee::ui::AppFrame;

    // The frame over the demo with every registered workspace (GARAGE as it is), at rest.
    struct A11yRig
    {
        tee::ui::DemoRig demo{ 4.6, false };
        std::unique_ptr<AppFrame> frame;
        std::unique_ptr<funkgui::HeadlessHost> host;
        A11yRig()
        {
            demo.engine.hold(true);
            tee::ui::FrameServices s;
            s.app = demo.app;
            s.undo = [this] { demo.doc.undo(); };
            s.redo = [this] { demo.doc.redo(); };
            frame = std::make_unique<AppFrame>(demo.doc, demo.units, demo.engine, std::move(s), &demo.engine, &demo.engine,
                                               tee::ui::defaultSlots(), 1280, 800);
            host = std::make_unique<funkgui::HeadlessHost>(*frame, 0, 2.0f);
            host->tick(10);
        }
        void show(const char* id)
        {
            frame->show(frame->find(id));
            host->tick(10);
        }
        // The items of pane `pane` (1: the stage, 2: the inspector) as the frame lists them.
        std::vector<funkgui::A11yItem> ofPane(uint32_t pane) const
        {
            std::vector<funkgui::A11yItem> out;
            for (const funkgui::A11yItem& it : host->accessibility())
                if ((it.id >> tee::ui::Panes::kShift) == pane)
                    out.push_back(it);
            return out;
        }
    };

    // A control of a present Board workspace on the stage: GARAGE's filter ENGINES, pressed through the frame, leaves
    // only the engines' cards in the list. Fails without AppFrame::a11yAction's line to Panes: nothing changes.
    VIEW_TEST(testFrameA11yStage, "frame.a11y.stage")
    {
        A11yRig rig;
        rig.show("garage");
        const auto cards = [&rig] {
            int n = 0;
            for (const funkgui::A11yItem& it : rig.ofPane(1))
                if (it.role == funkgui::A11yRole::listItem)
                    ++n;
            return n;
        };
        const int before = cards();
        uint32_t engines = 0;
        for (const funkgui::A11yItem& it : rig.ofPane(1))
            if (it.title == "ENGINES" && it.role == funkgui::A11yRole::button)
                engines = it.id;
        CHECK_MSG(engines != 0, "GARAGE's filter ENGINES is not listed on the stage's pane");
        CHECK(before > 0);
        rig.frame->a11yAction(engines, funkgui::A11yAction::press, 0.0);
        rig.host->tick(10);
        const int after = cards();
        CHECK_MSG(after > 0 && after < before, "a press through the frame on ENGINES: " + std::to_string(before) + " cards, then "
                                                   + std::to_string(after));
        return 0;
    }

    // An inspector row (pane 2), stepped through the frame: its field's value moves. Fails without the fix: it stays.
    VIEW_TEST(testFrameA11yInspector, "frame.a11y.inspector")
    {
        A11yRig rig;
        rig.show("engine");
        const tee::ui::FieldDoc& doc = rig.demo.doc;
        std::vector<double> was(static_cast<std::size_t>(doc.count()));
        for (int i = 0; i < doc.count(); ++i)
            was[static_cast<std::size_t>(i)] = doc.get(i);
        uint32_t row = 0;
        std::string title;
        for (const funkgui::A11yItem& it : rig.ofPane(2))
            if (it.role == funkgui::A11yRole::slider && it.visible)
            {
                row = it.id;
                title = it.title;
                break;
            }
        CHECK_MSG(row != 0, "no slider row listed on the inspector's pane");
        if (row == 0)
            return 0;
        rig.frame->a11yAction(row, funkgui::A11yAction::increment, 0.0);
        rig.host->tick(5);
        bool moved = false;
        for (int i = 0; i < doc.count(); ++i)
            moved = moved || doc.get(i) != was[static_cast<std::size_t>(i)];
        CHECK_MSG(moved, "an increment through the frame on the inspector's row '" + title + "' changed no field");
        return 0;
    }
}
