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
        std::unique_ptr<tee::test::GestureWatch> watch;   // no script leaves a gesture open (GestureWatch.h)
        std::unique_ptr<funkgui::HeadlessHost> host;
        tee::test::GestureWatch::End end;
        int undos = 0;                                   // the frame's services.undo, called
        A11yRig()
        {
            demo.engine.hold(true);
            tee::ui::FrameServices s;
            s.app = demo.app;
            s.undo = [this] {
                ++undos;
                demo.doc.undo();
            };
            s.redo = [this] { demo.doc.redo(); };
            frame = std::make_unique<AppFrame>(demo.doc, demo.units, demo.engine, std::move(s), &demo.engine, &demo.engine,
                                               tee::ui::defaultSlots(), 1280, 800);
            watch = std::make_unique<tee::test::GestureWatch>(*frame, demo.doc, TEE_GESTURE_FAIL);
            host = std::make_unique<funkgui::HeadlessHost>(*watch, 0, 2.0f);
            end.of(*watch);
            host->tick(10);
        }
        void show(const char* id)
        {
            frame->show(frame->find(id));
            host->tick(10);
        }
        // The frame's own item (no pane's number: the top bar, the rail) titled `title` and of `role`; 0: none.
        uint32_t own(const std::string& title, funkgui::A11yRole role) const
        {
            for (const funkgui::A11yItem& it : host->accessibility())
                if ((it.id >> tee::ui::Panes::kShift) == 0u && it.title == title && it.role == role)
                    return it.id;
            return 0;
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

namespace
{
    // The frame's OWN items (no pane's number: the Board's, from its kIdBase) stay the Board's (VER's gap, 17 Dec: a
    // variant sending every id to Panes passed the two cases above). After an edit, the top bar's Undo pressed through
    // the frame calls services.undo once and the edit is gone; from GARAGE, the rail's ENGINE pressed through the frame
    // shows ENGINE. It guards the other half of AppFrame::a11yAction: with every id sent to Panes it fails at the Undo
    // check and the ENGINE check; with the fix removed it passes (the Board keeps its own items), as the two above fail.
    VIEW_TEST(testFrameA11yOwn, "frame.a11y.own")
    {
        A11yRig rig;
        rig.show("garage");
        tee::ui::FieldDoc& doc = rig.demo.doc;
        const int f = doc.find("engine.compression");
        CHECK(f >= 0);
        if (f < 0)
            return 0;
        const double was = doc.get(f);
        doc.set(f, was + 0.5);
        rig.host->tick(2);
        const uint32_t undo = rig.own("Undo", funkgui::A11yRole::button);
        const uint32_t engine = rig.own("ENGINE", funkgui::A11yRole::button);
        CHECK_MSG(undo != 0 && engine != 0, "the top bar's Undo or the rail's ENGINE is not among the frame's own items");
        if (undo == 0 || engine == 0)
            return 0;
        rig.frame->a11yAction(undo, funkgui::A11yAction::press, 0.0);
        rig.host->tick(5);
        CHECK_MSG(rig.undos == 1 && doc.get(f) == was, "Undo through the frame: services.undo called " + std::to_string(rig.undos)
                                                            + " times; compression " + std::to_string(doc.get(f)));
        CHECK(rig.frame->shown() == rig.frame->find("garage"));
        rig.frame->a11yAction(engine, funkgui::A11yAction::press, 0.0);
        rig.host->tick(10);
        CHECK_MSG(rig.frame->shown() == rig.frame->find("engine"),
                  "ENGINE through the frame: the stage shows " + rig.frame->slot(rig.frame->shown()).id);
        return 0;
    }
}
