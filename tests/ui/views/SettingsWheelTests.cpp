// tests/ui/views/SettingsWheelTests.cpp: the settings page's wheel by the inspector list's rule, and the list as it was when the
// settings close (IE-1; the lead, 23 Dec).
#include "views/ViewKit.h"

#include "GestureWatch.h"

#include "app/AppFrame.h"
#include "app/Demo.h"
#include "kit/inspect/FieldInspector.h"
#include "kit/inspect/RowsPage.h"

#include <funkgui/widgets/Scroll.h>

#include <future>

namespace
{
    using namespace tee::test::views;
    using tee::ui::AppFrame;
    using tee::ui::Stepper;

    // The frame at the smallest window with every row of the settings served: the page scrolls. `rows` false: it fits.
    struct SettingsRig
    {
        tee::ui::DemoRig demo;
        std::unique_ptr<AppFrame> frame;
        std::unique_ptr<tee::test::GestureWatch> watch;
        std::unique_ptr<funkgui::HeadlessHost> host;
        tee::test::GestureWatch::End end;

        explicit SettingsRig(bool rows = true) : demo(4.6, false)
        {
            demo.engine.hold(true);
            tee::ui::FrameServices s;
            s.app = demo.app;
            if (rows)
            {
                s.coldStart = [] { return false; };
                s.setColdStart = [](bool) {};
                s.desktopAllowed = [] { return false; };
                s.allowDesktop = [](bool, std::string&) { return true; };
                s.wheelOn = [] { return true; };
                s.setWheelOn = [](bool) {};
                s.wheelStatus = [] { return std::string("wheel: none"); };
                s.clutchMode = [] { return 0; };
                s.setClutchMode = [](int) {};
                s.autoClutchSays = [] { return std::string("Manual."); };
            }
            frame = std::make_unique<AppFrame>(demo.doc, demo.units, demo.engine, std::move(s), &demo.engine, &demo.engine, tee::ui::defaultSlots(), 1100, rows ? 700 : 1000);
            watch = std::make_unique<tee::test::GestureWatch>(*frame, demo.doc, TEE_GESTURE_FAIL);
            host = std::make_unique<funkgui::HeadlessHost>(*watch, 0, 1.0f);
            end.of(*watch);
            host->tick(10);
        }
        // Straight to the frame: the host's own wheel sends a move of its own first.
        void move(float x, float y)
        {
            funkgui::PointerEvent e;
            e.x = x;
            e.y = y;
            watch->pointerMove(e);
        }
        void wheel(float x, float y, float dy, bool smooth = false)
        {
            funkgui::WheelEvent w;
            w.x = x;
            w.y = y;
            w.dy = dy;
            w.smooth = smooth;
            watch->wheel(w);
        }
        void rest()
        {
            for (int i = 0; i < 6; ++i)
                watch->tick(0.1f);
            host->tick(1);
        }
        // Each quantity at its last unit: a roll down the page can step every one (at its first none would move, and nothing be tried).
        void lastUnits()
        {
            for (int q = 0; q < tee::ui::kQuantities; ++q)
            {
                const auto quantity = static_cast<tee::ui::Quantity>(q);
                demo.units.choose(quantity, static_cast<int>(tee::ui::unitsOf(quantity).size()) - 1);
            }
            host->tick(3);
        }
        // The unit chosen of each quantity.
        std::vector<int> units() const
        {
            std::vector<int> out;
            for (int q = 0; q < tee::ui::kQuantities; ++q)
                out.push_back(demo.units.chosen(static_cast<tee::ui::Quantity>(q)));
            return out;
        }
    };

    // Which stepper's signs or value is there, -1: none.
    int stepperAt(const AppFrame& f, float x, float y)
    {
        for (std::size_t i = 0; i < f.unitSteppers().size(); ++i)
            if (const Stepper* st = f.unitSteppers()[i]; st->shown() && st->bounds().contains({ x, y }) && x >= st->minusRect().x && x <= st->plusRect().right())
                return static_cast<int>(i);
        return -1;
    }
    int differ(const std::vector<int>& a, const std::vector<int>& b)
    {
        int n = 0;
        for (std::size_t i = 0; i < a.size(); ++i)
            n += a[i] != b[i] ? 1 : 0;
        return n;
    }

    // THE BOUNDS, stated before the cure (23 Dec; before it 13 units changed over twenty rolls, 7 of them from rolls begun beside a
    // stepper, the hand still or trembling, by notches or a trackpad alike): a roll down the page begun beside the steppers changes 0
    // units, whatever passes under it; one begun on a stepper that stepper's alone. After half a second's rest a stepper takes the wheel.
    // Fails under: AppFrame::settingsWheel without its rest, or without `settingsUnder_`.
    VIEW_TEST(testSettingsRoll, "frame.settings.roll")
    {
        for (const bool trembling : { false, true })
            for (const bool smooth : { false, true })
            {
                const std::string how = std::string(trembling ? "the hand trembling, " : "the hand still, ") + (smooth ? "a trackpad" : "notches");
                int beside = 0, on = 0, passed = 0;
                for (int k = 0; k < 20; ++k)
                {
                    SettingsRig rig;
                    AppFrame& f = *rig.frame;
                    rig.lastUnits();
                    f.showUnits(true);
                    rig.host->tick(3);
                    CHECK(f.settingsScrollMax() > 100.0f);
                    const funkgui::Rect room = f.inspectorRect();
                    const Stepper* first = f.unitSteppers().front();
                    const float x = (first->minusRect().x + first->plusRect().right()) * 0.5f, y = room.y + 5.0f + (room.h - 10.0f) * static_cast<float>(k) / 20.0f;
                    const std::vector<int> was = rig.units();
                    rig.move(x, y);
                    const int at = stepperAt(f, x, y);
                    for (int n = 0; n < (smooth ? 60 : 12); ++n)
                    {
                        const float dx = trembling ? static_cast<float>(n % 2) : 0.0f;
                        if (trembling)
                            rig.move(x + dx, y);
                        rig.wheel(x + dx, y, smooth ? -0.1f * funkgui::scroll::kWheelNotch : -0.34f, smooth);
                        rig.host->tick(3);
                        passed += at < 0 && stepperAt(f, x, y) >= 0 ? 1 : 0;
                    }
                    const int changed = differ(was, rig.units());
                    CHECK_MSG(changed <= (at < 0 ? 0 : 1), how + ", a roll from " + std::to_string(static_cast<int>(y)) + " px, " + (at < 0 ? "beside" : "on") + " a stepper, changed "
                                                               + std::to_string(changed) + " units");
                    CHECK_MSG(at < 0 || f.settingsScroll() == 0.0f, how + ": the page moved under a stepper's wheel");
                    (at < 0 ? beside : on) += at < 0 ? 1 : changed;
                    if (at >= 0)
                        continue;
                    // Rested: the stepper the pointer goes to takes it.
                    rig.rest();
                    for (std::size_t i = 0; i < f.unitSteppers().size(); ++i)
                        if (const Stepper* st = f.unitSteppers()[i]; st->shown())
                        {
                            const float cy = st->bounds().centreY();
                            rig.move(x, cy);
                            rig.wheel(x, cy, -1.0f);
                            rig.host->tick(2);
                            CHECK_MSG(differ(was, rig.units()) == 1, how + ": after the rest a stepper did not take the wheel");
                            break;
                        }
                    rig.rest();
                }
                CHECK_MSG(beside > 5 && on > 2 && passed > 20, how + ": " + std::to_string(beside) + " beside, " + std::to_string(on) + " on, " + std::to_string(passed) + " passed: nothing is tried here");
            }
        return 0;
    }

    // The rest is half a second and begins again at every notch that scrolls (VER-E's breaks: 0.1 s and 0.4 s failed nothing): a roll of a
    // notch each three tenths of a second, the hand trembling, writes to nothing it passes; nor does a notch 0.4 s after a scroll; one after
    // 0.6 s does. Fails under: a rest of 0.1, 0.3 or 0.4 s in AppFrame::settingsWheel; its clock doubled.
    VIEW_TEST(testSettingsRest, "frame.settings.rest")
    {
        int rolls = 0, passed = 0;
        for (int k = 0; k < 20; ++k)
        {
            SettingsRig rig;
            AppFrame& f = *rig.frame;
            const auto wait = [&](int tenths) {
                for (int i = 0; i < tenths; ++i)
                    rig.watch->tick(0.1f);
            };
            rig.lastUnits();
            f.showUnits(true);
            rig.host->tick(3);
            const funkgui::Rect room = f.inspectorRect();
            const Stepper* first = f.unitSteppers().front();
            const float x = (first->minusRect().x + first->plusRect().right()) * 0.5f, y = room.y + 5.0f + (room.h - 10.0f) * static_cast<float>(k) / 20.0f;
            rig.move(x, y);
            if (stepperAt(f, x, y) >= 0)
                continue;
            ++rolls;
            const std::vector<int> was = rig.units();
            for (int n = 0; n < 16; ++n)
            {
                rig.move(x + static_cast<float>(n % 2), y);
                rig.wheel(x + static_cast<float>(n % 2), y, -0.2f);
                wait(3);
                passed += stepperAt(f, x, y) >= 0 ? 1 : 0;
            }
            CHECK_MSG(differ(was, rig.units()) == 0, "a slow roll from " + std::to_string(static_cast<int>(y)) + " px changed " + std::to_string(differ(was, rig.units())) + " units");
            if (rolls > 1)
                continue;
            for (const int tenths : { 4, 6 })
            {
                rig.rest();
                rig.move(room.x + 4.0f, y);
                rig.wheel(room.x + 4.0f, y, -0.01f);
                wait(tenths);
                const Stepper* st = nullptr;
                for (const Stepper* s : f.unitSteppers())
                    st = s->shown() ? s : st;
                CHECK(st != nullptr);
                if (st == nullptr)
                    break;
                rig.move(x, st->bounds().centreY());
                rig.wheel(x, st->bounds().centreY(), -1.0f);
                CHECK_MSG(differ(was, rig.units()) == (tenths == 4 ? 0 : 1), "0." + std::to_string(tenths) + " s after a scroll a notch over a stepper changed " + std::to_string(differ(was, rig.units())) + " units");
            }
            rig.rest();
        }
        CHECK_MSG(rolls > 5 && passed > 20, std::to_string(rolls) + " rolls, over a stepper " + std::to_string(passed) + " times: nothing is tried here");
        return 0;
    }

    // Three more a person can see (VER-E's breaks that failed nothing). A notch up at the page's top moves nothing and counts as a scroll:
    // a stepper gone to within the half second is not stepped. A press on a stepper makes it the wheel's where the pointer lay still. And with a
    // question open over the settings a notch changes no unit and the page does not move under it. Fails under: AppFrame::scrollSettings'
    // answer asked before the rest begins; pointerAt without `pressed`; the wheel taken by the page with askOpen().
    VIEW_TEST(testSettingsTop, "frame.settings.over")
    {
        SettingsRig rig;
        AppFrame& f = *rig.frame;
        rig.lastUnits();
        const auto open = [&] {
            f.showUnits(true);
            rig.host->tick(3);
            rig.rest();
        };
        open();
        const Stepper* st = f.unitSteppers().front();
        CHECK(st->shown() && f.settingsScrollMax() > 0.0f);
        const funkgui::Rect room = f.inspectorRect();
        const float x = (st->minusRect().right() + st->plusRect().x) * 0.5f, y = st->bounds().centreY();   // on its value, between the signs
        std::vector<int> was = rig.units();
        rig.move(room.x + 4.0f, y);
        rig.wheel(room.x + 4.0f, y, 1.0f);
        CHECK(f.settingsScroll() == 0.0f);
        rig.move(x, y);
        rig.wheel(x, y, -0.01f);
        CHECK_MSG(differ(was, rig.units()) == 0, "straight after a notch up at the page's top a stepper took the wheel");
        rig.rest();

        // The settings opened from the keys, the pointer still on the value: a press there, and it is the wheel's.
        f.showUnits(false);
        rig.host->tick(3);
        rig.move(x, y);
        open();
        was = rig.units();
        funkgui::PointerEvent e;
        e.x = x;
        e.y = y;
        rig.watch->pointerDown(e);
        rig.watch->pointerUp(e);
        rig.host->tick(1);
        CHECK_MSG(differ(was, rig.units()) == 0, "a press on the value stepped the unit: nothing is tried here");
        rig.wheel(x, y, -1.0f);
        CHECK_MSG(differ(was, rig.units()) == 1, "a stepper pressed did not take the wheel");
        rig.rest();

        // Closed straight after a scroll of theirs and opened again: what is left of its half second runs out by itself, and then a stepper
        // gone to takes the wheel; within it, no other's unit changes.
        rig.move(room.x + 4.0f, y);
        rig.wheel(room.x + 4.0f, y, -0.01f);
        f.showUnits(false);
        rig.host->tick(1);
        f.showUnits(true);
        rig.host->tick(1);
        was = rig.units();
        rig.move(x, y);
        rig.wheel(x, y, -0.01f);
        CHECK_MSG(differ(was, rig.units()) <= 1, "the settings opened again on a scroll, and a notch changed " + std::to_string(differ(was, rig.units())) + " units");
        f.showUnits(true);   // (at the top)
        rig.host->tick(1);
        rig.rest();
        was = rig.units();
        rig.move(x, y + 2.0f);
        rig.wheel(x, y + 2.0f, 1.0f);
        CHECK_MSG(differ(was, rig.units()) == 1, "the settings opened again on a scroll, and half a second later a stepper did not take the wheel");
        rig.rest();

        // A question over them.
        rig.move(x, y + 1.0f);
        was = rig.units();
        std::future<bool> answer = f.ask("A question", "YES", "NO");
        rig.host->tick(2);
        CHECK(f.askOpen());
        rig.wheel(x, y + 1.0f, -1.0f);
        rig.move(room.x + 4.0f, y);
        rig.wheel(room.x + 4.0f, y, -1.0f);
        CHECK_MSG(differ(was, rig.units()) == 0 && f.settingsScroll() == 0.0f, "under a question the settings' page took the wheel: at " + std::to_string(f.settingsScroll()));
        PRESS_KEYS(*rig.host, "escape");
        rig.host->tick(2);
        CHECK(!f.askOpen());
        rig.rest();
        return 0;
    }

    // The settings come under a pointer that lies where a stepper will be (opened from the keys): the wheel steps none until it moves.
    // A trackpad's small events add up to a step, as over the inspector's values (each was a step). Where the page fits it does not
    // scroll, and a stepper takes the wheel at once. Fails under: the settings' coming not seen in listWaits; steps by the event;
    // what is left over kept; the stepper come back; the rest asked of a page that fits.
    VIEW_TEST(testSettingsWheel, "frame.settings.wheel")
    {
        for (const bool scrolls : { true, false })
        {
            SettingsRig rig(scrolls);
            AppFrame& f = *rig.frame;
            rig.lastUnits();
            f.showUnits(true);
            rig.host->tick(3);
            CHECK((f.settingsScrollMax() > 0.0f) == scrolls);
            const Stepper* st = f.unitSteppers().front();
            CHECK(st->shown());
            const float x = (st->minusRect().x + st->plusRect().right()) * 0.5f, y = st->bounds().centreY();
            rig.move(x, y);
            for (const bool again : { false, true })
            {
                f.showUnits(false);
                rig.host->tick(3);
                if (again)
                    rig.move(x + 1.0f, y);
                f.showUnits(true);
                rig.host->tick(3);
                const std::vector<int> was = rig.units();
                rig.wheel(x + (again ? 1.0f : 0.0f), y, -1.0f);
                rig.host->tick(2);
                CHECK_MSG(differ(was, rig.units()) == 0, "the settings came under a still pointer, and a notch changed a unit");
                rig.rest();
            }
            f.showUnits(true);   // (at its top)
            rig.host->tick(3);
            rig.rest();
            rig.move(x, y);
            std::vector<int> was = rig.units();
            for (int n = 0; n < 9; ++n)
                rig.wheel(x, y, -0.1f * funkgui::scroll::kWheelNotch, true);
            CHECK_MSG(differ(was, rig.units()) == 0, "nine tenths of a notch stepped a unit");
            rig.wheel(x, y, -0.1f * funkgui::scroll::kWheelNotch, true);
            CHECK_MSG(differ(was, rig.units()) == 1, "a trackpad's notch did not step the unit");
            rig.rest();
            // What is left over of a turn does not count after a rest.
            was = rig.units();
            for (int n = 0; n < 9; ++n)
                rig.wheel(x, y, -0.1f * funkgui::scroll::kWheelNotch, true);
            rig.rest();
            rig.wheel(x, y, -0.1f * funkgui::scroll::kWheelNotch, true);
            CHECK_MSG(differ(was, rig.units()) == 0, "nine tenths of a notch, a rest and a tenth stepped a unit");
            rig.rest();
            // Nor over the next stepper.
            const float next = f.unitSteppers()[1]->bounds().centreY();
            CHECK(f.unitSteppers()[1]->shown());
            for (int n = 0; n < 9; ++n)
                rig.wheel(x, y, -0.1f * funkgui::scroll::kWheelNotch, true);
            rig.move(x, next);
            rig.wheel(x, next, -0.1f * funkgui::scroll::kWheelNotch, true);
            CHECK_MSG(differ(was, rig.units()) == 0, "nine tenths over one stepper counted for the next");
            rig.rest();
            rig.move(x, y);
            if (scrolls)
            {
                // Tab scrolls the page under the still pointer; notches up, each after a rest, bring the first stepper back under it: the
                // list brought it, not the hand.
                const int first = stepperAt(f, x, y);
                for (int k = 0; k < 60 && stepperAt(f, x, y) == first; ++k)
                {
                    PRESS_KEYS(*rig.host, "tab");
                    rig.host->tick(1);
                }
                CHECK_MSG(f.settingsScroll() > 0.0f && stepperAt(f, x, y) != first, "Tab did not scroll the page: nothing is tried here");
                was = rig.units();
                for (int n = 0, more = 0; n < 12 && more < 2; ++n)
                {
                    more += f.settingsScroll() <= 0.0f ? 1 : 0;
                    rig.wheel(x, y, 1.0f);
                    rig.rest();
                }
                CHECK_MSG(f.settingsScroll() == 0.0f && stepperAt(f, x, y) == first && differ(was, rig.units()) == 0, "a stepper came back under the still pointer, and a notch changed "
                                                                                                                         + std::to_string(differ(was, rig.units())) + " units");
                continue;
            }
            was = rig.units();
            rig.wheel(f.inspectorRect().x + 4.0f, y, -1.0f);   // beside it: nothing scrolls here
            rig.move(x + 2.0f, y);
            rig.wheel(x + 2.0f, y, 1.0f);
            CHECK_MSG(differ(was, rig.units()) == 1, "a page that fits: a stepper did not take the wheel at once");
            rig.rest();
        }
        return 0;
    }
}
