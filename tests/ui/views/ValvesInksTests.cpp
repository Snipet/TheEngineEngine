// tests/ui/views/ValvesInksTests.cpp: what an ink says on VALVES' pilot stage (package IE-C). A golden records shapes and
// text and no colour, so each amber and each strong against faint is held here, by the letters and lines as they are drawn,
// on both themes.
//
//   valves.edit.inks   amber: the page's lines and their count, the room under 1 mm and no other room; nothing amber on a
//                      build that has none. The lobe that runs in its cam's ink, stage B's fainter, and the lobe as it was
//                      in the ink of the cam in the hand, never the other's
#include "ViewKit.h"

#include "app/Look.h"
#include "kit/handles/Handles.h"
#include "views/valves/ValvesModel.h"
#include "views/valves/ValvesWorkspace.h"

#include <algorithm>
#include <cmath>
#include <map>

namespace
{
    using namespace tee::test::views;
    using funkgui::PrimKind;
    namespace vv = tee::ui::valves;

    uint32_t packed(funkgui::Col c)
    {
        return static_cast<uint32_t>(c.r) | static_cast<uint32_t>(c.g) << 8 | static_cast<uint32_t>(c.b) << 16 | static_cast<uint32_t>(c.a) << 24;
    }
    int letters(const std::string& t) { return static_cast<int>(std::count_if(t.begin(), t.end(), [](char c) { return c != ' '; })); }

    // The pilot's stage in a theme, and what it draws of a kind in an ink.
    struct InkRig : StageRig
    {
        std::unique_ptr<funkgui::HeadlessHost> themed;
        tee::ui::look::Palette p;

        explicit InkRig(int theme) : StageRig(tee::ui::makeValvesPilotWorkspace, FrameSize::large, 1.0f), p(tee::ui::look::Palette::of(funkgui::Theme::byIndex(theme)))
        {
            themed = std::make_unique<funkgui::HeadlessHost>(*watch, theme, 1.0f);
            themed->resize(1600, 1000);
            // a calm build: room over the piston, float far above the redline, no pressure said of the overlap
            set("valve.inCentre", 125.0);
            set("valve.exCentre", 125.0);
            say("engine.redline", 6000.0);
            say("valve.floatSpeed", 9000.0);
            say("valve.floatSpeedEx", 9000.0);
        }
        void set(const char* path, double v)
        {
            demo.doc.set(demo.doc.find(path), v);
            themed->tick(3);
        }
        void say(const char* name, double rpm)
        {
            demo.engine.set(name, rpm * vv::kPi / 30.0);
            demo.ctx.live.reset();
            themed->tick(3);
        }
        int count(PrimKind kind, funkgui::Col ink)
        {
            int n = 0;
            for (const funkgui::Prim& g : TEE_DRAW(*themed).prims)
                n += static_cast<int>(g.d2[2] + 0.5f) == static_cast<int>(kind) && g.c0 == packed(ink);
            return n;
        }
        int amber() { return count(PrimKind::text, p.warning); }
    };

    VIEW_TEST(testValvesInks, "valves.edit.inks")
    {
        for (int theme = 0; theme < 2; ++theme)
        {
            const std::string in = "theme " + std::to_string(theme) + ": ";
            InkRig rig(theme);
            const double in1mm = rig.demo.doc.get(rig.demo.doc.find("valve.inDur1mm")), ex1mm = rig.demo.doc.get(rig.demo.doc.find("valve.exDur1mm"));
            CHECK_MSG(rig.amber() == 0 && tee::ui::valvesWarnings(*rig.ws).empty(), in + std::to_string(rig.amber()) + " amber letters on a calm build");
            // one line, every letter of it; and the springs' panel: the margin to float, three figures, within 500 rpm of it
            rig.say("valve.floatSpeedEx", 5350.0);
            std::vector<std::string> w = tee::ui::valvesWarnings(*rig.ws);
            CHECK_MSG(w.size() == 1 && rig.amber() == letters(w[0]) + 3, in + std::to_string(rig.amber()) + " amber letters");
            // more than fit: the first and the count of the rest
            rig.set("valve.inDur1mm", 200.0);
            rig.set("valve.exDur1mm", 200.0);
            w = tee::ui::valvesWarnings(*rig.ws);
            CHECK_MSG(w.size() == 3 && rig.amber() == letters(w[0]) + letters("+2 MORE") + 3, in + std::to_string(rig.amber()) + " amber letters of " + std::to_string(w.size()) + " lines");
            rig.set("valve.inDur1mm", in1mm);
            rig.set("valve.exDur1mm", ex1mm);
            rig.say("valve.floatSpeedEx", 9000.0);
            CHECK(rig.amber() == 0);
            // the same of the intake's
            rig.say("valve.floatSpeed", 5350.0);
            w = tee::ui::valvesWarnings(*rig.ws);
            CHECK_MSG(w.size() == 1 && rig.amber() == letters(w[0]) + 3, in + std::to_string(rig.amber()) + " amber letters near float");
            rig.say("valve.floatSpeed", 9000.0);
            // the intake's room under 1 mm: its number, three or four letters, and not the exhaust's
            rig.set("valve.inCentre", 100.0);
            CHECK_MSG(rig.amber() >= 3 && rig.amber() <= 5, in + std::to_string(rig.amber()) + " amber letters for one room");
            rig.set("valve.inCentre", 125.0);

            // strong and faint: what runs, and the other stage behind it
            const auto lines = [&](funkgui::Col ink) { return rig.count(PrimKind::segment, ink); };
            CHECK_MSG(lines(rig.p.cold) > 100 && lines(rig.p.hot) > 100, in + "the lobes that run");
            CHECK_MSG(lines(rig.p.over(rig.p.cold, 0.5f)) > 100 && lines(rig.p.over(rig.p.hot, 0.5f)) > 100, in + "stage B's, faint");
            // the lobe as it was, in its own cam's ink
            const funkgui::Col coldWas = rig.p.over(rig.p.cold, 0.6f), hotWas = rig.p.over(rig.p.hot, 0.6f);
            CHECK(lines(coldWas) == 0 && lines(hotWas) == 0);
            for (const int h : { 0, 3 })
            {
                const funkgui::Point q = tee::ui::valvesHandle(*rig.ws, h);
                rig.themed->press(q.x, q.y);
                rig.themed->moveTo(q.x + (h == 0 ? 30.0f : -30.0f), q.y, 6);
                rig.themed->tick(3);
                const int own = lines(h == 0 ? coldWas : hotWas), other = lines(h == 0 ? hotWas : coldWas);
                CHECK_MSG(own > 100 && other == 0, in + (h == 0 ? "intake" : "exhaust") + " held: " + std::to_string(own) + " in its ink, " + std::to_string(other) + " in the other's");
                rig.themed->release();
                rig.themed->tick(3);
            }
        }
        return 0;
    }
}
