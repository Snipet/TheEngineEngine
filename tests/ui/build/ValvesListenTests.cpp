// tests/ui/build/ValvesListenTests.cpp: what a drag on VALVES sounds like in a running engine, listened to sample by sample
// (package IE-C; the listening rule of 22 Dec: a pilot that writes sizes into a running engine is listened to).
//
//   ui.build.valvesnightly.listen   nightly: a lobe's top, the seat marks and the valves' rims taken by hand on the pilot's
//                                   stage, the engine idling: nothing in the output that the same engine left alone has not
//
// The simulator plays in the test, no sound device in it. A frame of the stage is 800 samples at 48 kHz, and what the hand wrote
// is sent before it, as the application does. ENGINE's is EngineListenTests.cpp (IE-3), whose way this follows; the meter is the
// reviewer's (docs/handoffs/ver-g.md, section 15): the sharpest corner of the sound, its largest second difference, over one
// sample for a tick and over a millisecond for a thump, which has no sharp corner.
// By hand: tee-ui-build-tests build.valvesnightly.listen
#include "build/BuildKit.h"

#include "app/Demo.h"
#include "kit/handles/Handles.h"
#include "views/valves/ValvesWorkspace.h"

#include "tee/EnginePlayer.h"

#include <algorithm>
#include <cmath>
#include <string>
#include <utility>
#include <vector>

namespace
{
    using namespace tee::test::build;

    constexpr int kFrame = 800;                        // samples a frame of the stage, 1/60 s
    constexpr int kPress = 240, kDrag = 60, kEnd = 540;   // the hand goes down at 4 s and moves for a second; the listening ends at 9 s
    constexpr int kInRim = 18, kExRim = 19;            // in the stage's set: after the cams' three times six

    // What each hand does: which of the set's handles, how far (px), and a field it must have moved, by how much.
    struct Hand
    {
        const char* name;
        int handle;                                    // -1: nothing is done
        float dx, dy;
        const char* field;
        double least;                                  // the field's change, its sign in it
    };

    struct Heard
    {
        std::vector<float> sound[2];                   // each side, from the hand's going down on
        bool written = false;                          // a new value was sent, the first at the sample `wrote`
        std::size_t wrote = 0;
        double least = 1e9, most = 0.0;                // rpm

        double peak() const
        {
            double loudest = 0.0;
            for (const auto& s : sound)
                for (const float x : s)
                    loudest = std::max(loudest, std::fabs(static_cast<double>(x)));
            return loudest;
        }
        // What the first write alone sets going: the first `ms` after it, less the same engine's left alone (until then they are the
        // same samples). One bump, which hides under the idle's own beat, stands here by itself (IE-X's find, IE-3's measure).
        Heard begun(const Heard& alone, std::size_t ms) const
        {
            Heard d;
            for (int side = 0; side < 2; ++side)
            {
                d.sound[side].assign(96, 0.0f);        // (the corner's two sides, before it)
                for (std::size_t i = wrote; i < std::min(wrote + 48 * ms, sound[side].size()); ++i)
                    d.sound[side].push_back(sound[side][i] - alone.sound[side][i]);
            }
            return d;
        }
        // The sharpest corner, its two sides `over` samples long; and when it is (s).
        std::pair<double, double> corner(std::size_t over) const
        {
            double sharpest = 0.0, at = 0.0;
            for (const auto& s : sound)
                for (std::size_t i = 2 * over; i < s.size(); ++i)
                    if (const double c = std::fabs(static_cast<double>(s[i]) - 2.0 * static_cast<double>(s[i - over]) + static_cast<double>(s[i - 2 * over])); c > sharpest)
                    {
                        sharpest = c;
                        at = kPress / 60.0 + static_cast<double>(i) / 48000.0;
                    }
            return { sharpest, at };
        }
    };

    Heard listen(Rig& rig, tee::EnginePlayer& player, const std::string& file, const Hand& hand)
    {
        Heard heard;
        std::string error, warnings;
        std::vector<std::string> notes;
        tee::Build b(rig.sim->fields());
        CHECK_MSG(b.loadFile(std::filesystem::path(TEE_UI_BUILDS_DIR) / file, tee::BuildPart::Whole, notes, error), error);
        tee::EngineBuild build;
        CHECK_MSG(tee::parseBuild(player, b.save(), "doc", build, error, warnings, false), file + ": " + error);
        CHECK_MSG(warnings.empty(), file + " is not the engine listened to: " + warnings);
        player.reset();
        tee::applyBuild(player, build);
        tee::ui::BuildDoc doc(b);
        tee::ui::DemoRig demo;
        tee::ui::WorkspaceContext ctx{ doc, demo.engine, demo.engine, demo.engine, demo.units, demo.selection, demo.app };
        const auto stage = tee::ui::makeValvesPilotWorkspace(ctx);
        funkgui::HeadlessHost host(*stage, 0, 1.0f);
        host.resize(1600, 1000);                       // (the cams and the head both on the stage)
        stage->place(tee::ui::AppFrame::stageFor(1600, 1000));
        host.tick(5);
        const int speed = player.telemetryIndex("engine.speed"), state = player.telemetryIndex("engine.state");
        std::vector<double> sent;
        for (int i = 0; i < doc.count(); ++i)
            sent.push_back(doc.get(i));
        const std::vector<double> before = sent;
        funkgui::Point grip{};
        float buffer[2][kFrame];
        for (int f = 0; f < kEnd; ++f)
        {
            player.controls().ignition = f < 30 ? tee::EnginePlayer::kIgnitionStart : tee::EnginePlayer::kIgnitionOn;
            if (hand.handle >= 0 && f >= kPress && f <= kPress + kDrag + 1)
            {
                const int step = f - kPress;
                if (step == 0)
                {
                    const funkgui::Rect g = tee::ui::valvesHandles(*stage)->gripRect(hand.handle);
                    CHECK_MSG(g.w > 0.0f, file + ", " + hand.name + ": no such handle on the stage");
                    grip = { g.centreX(), g.centreY() };
                    host.press(grip.x, grip.y);
                }
                else if (step <= kDrag)
                    host.moveTo(grip.x + hand.dx * static_cast<float>(step) / kDrag, grip.y + hand.dy * static_cast<float>(step) / kDrag);
                else
                    host.release();
                host.tick(1);
                for (int i = 0; i < doc.count(); ++i)
                    if (const double v = doc.get(i); v != sent[static_cast<std::size_t>(i)])
                    {
                        sent[static_cast<std::size_t>(i)] = v;
                        const int spec = player.specIndex(doc.info(i).path);
                        CHECK_MSG(spec >= 0, doc.info(i).path + " is no field of the simulator's");
                        if (!heard.written)
                            heard.wrote = heard.sound[0].size();
                        heard.written = true;
                        if (spec >= 0)
                            player.setSpec(static_cast<std::size_t>(spec), v);
                    }
            }
            player.process(buffer[0], buffer[1], kFrame);
            if (f < kPress)
                continue;
            for (int side = 0; side < 2; ++side)
                heard.sound[side].insert(heard.sound[side].end(), buffer[side], buffer[side] + kFrame);
            const double rpm = player.telemetry(static_cast<std::size_t>(speed)) * 9.5492966;
            heard.least = std::min(heard.least, rpm);
            heard.most = std::max(heard.most, rpm);
            CHECK_MSG(player.telemetry(static_cast<std::size_t>(state)) == 2.0, file + ", " + hand.name + ": the engine stopped at " + std::to_string(f / 60.0) + " s");
        }
        if (hand.handle >= 0)
        {
            const int field = doc.find(hand.field);
            CHECK_MSG(field >= 0, hand.field);
            const double by = field >= 0 ? doc.get(field) - before[static_cast<std::size_t>(field)] : 0.0;
            CHECK_MSG(by * hand.least > 0.0 && std::fabs(by) >= std::fabs(hand.least), file + ", " + hand.name + ": the hand moved " + hand.field + " by " + std::to_string(by));
            std::string moved;                         // (for the reader of a failure)
            for (int i = 0; i < doc.count(); ++i)
                if (const double was = before[static_cast<std::size_t>(i)]; doc.get(i) != was)
                    moved += " " + doc.info(i).path + " " + std::to_string(was) + " to " + std::to_string(doc.get(i));
            std::printf("   %s\n", moved.c_str());
        }
        return heard;
    }

    // Fails under: a hand the engine does not hear; the sound's stores emptied when a valve's size changes; a bump of 2 ms or a
    // single sample added at each write; one bump of 2 ms, 0.001 at the first write or 0.01 where the first new table sounds; a
    // bore written beside the drag before the pipes' glide (N1's n1-pipes-glide). Not under one bump of 0.006 a third of a second
    // on, where the two engines have parted (one of 0.02 fails), nor a cylinder taking a valve's new table while the valve is
    // open: at idle, some 1000 rpm, that makes no tick.
    BUILD_TEST(valvesListenTest, "build.valvesnightly.listen")
    {
        std::string error;
        auto player = tee::EnginePlayer::create(rig.sim, 48000.0, error);
        CHECK_MSG(player != nullptr, error);
        if (player == nullptr)
            return 1;
        const Hand hands[] = { { "no hand", -1, 0.0f, 0.0f, "", 0.0 },
                               { "the intake lobe's top, down and earlier", 0, -20.0f, 26.0f, "valve.inLift", -0.0005 },
                               { "the intake's seat mark in, to its stop", 2, -90.0f, 0.0f, "valve.inDurSeat", -20.0 },
                               { "the exhaust's seat mark out", 4, -18.0f, 0.0f, "valve.exDurSeat", 10.0 },
                               { "the intakes' rim in", kInRim, -20.0f, 0.0f, "valve.dIn", -0.004 },
                               { "the intakes' rim out", kInRim, 12.0f, 0.0f, "valve.dIn", 0.001 },
                               { "the exhausts' rim in", kExRim, 14.0f, 0.0f, "valve.dEx", -0.003 } };
        for (const char* file : { "archetypes/twin-cam-roadster-18.json", "first.json" })
        {
            Heard alone;
            for (const Hand& hand : hands)
            {
                const Heard h = listen(rig, *player, file, hand);
                const std::string what = std::string(file) + ", " + hand.name;
                if (hand.handle < 0)
                    alone = h;
                else
                    CHECK_MSG(h.sound[0] != alone.sound[0] && h.sound[1] != alone.sound[1], what + ": the engine did not hear the hand");
                const double peak = h.peak(), idle = alone.peak(), tickAlone = alone.corner(1).first, thumpAlone = alone.corner(48).first;
                const auto [tick, tickAt] = h.corner(1);
                const auto [thump, thumpAt] = h.corner(48);
                std::printf("  %-38s %-42s peak %.4f, tick %.6f (%.2f) at %.4f s, thump %.5f (%.2f) at %.4f s, %4.0f to %4.0f rpm\n", file, hand.name, peak, tick, tick / tickAlone, tickAt,
                            thump, thump / thumpAlone, thumpAt, h.least, h.most);
                CHECK_MSG(idle > 0.005 && peak < 2.0 * idle, what + ": a sample of " + std::to_string(peak) + "; left alone " + std::to_string(idle));
                // A tick is a corner out of proportion to the sound it is in: three times the idle's own, or, in an idle as smooth
                // as first.json's (0.00014), a fiftieth of its loudest sample, 0.0008 there (the reviewer's figure: less than that
                // is barely heard, if at all). A thump: 1.7 times the idle's own, over a millisecond (a bump 2 ms long of a third of its loudest reads 1.9).
                CHECK_MSG(tick < std::max(3.0 * tickAlone, 0.02 * idle), what + ": a tick of " + std::to_string(tick) + " at " + std::to_string(tickAt) + " s; left alone " + std::to_string(tickAlone));
                CHECK_MSG(thump < 1.7 * thumpAlone, what + ": a thump of " + std::to_string(thump) + " at " + std::to_string(thumpAt) + " s; left alone " + std::to_string(thumpAlone));
                if (hand.handle >= 0)
                {
                    // The write itself: nothing of a valve is in the sound for 10 ms, wherever in the engine's cycle the hand goes down.
                    // By 50 ms the first cylinders have its new table (each takes it when its valves are shut), and the drags read up to
                    // 1.11 and 0.77 of the idle's own, by where in the cycle: measured at 57 moments over a cycle and a half.
                    const struct { std::size_t ms; double tick, thump; } windows[] = { { 10, 0.3, 0.1 }, { 50, 1.5, 1.0 } };
                    for (const auto& w : windows)
                    {
                        const Heard begun = h.begun(alone, w.ms);
                        const double first = begun.corner(1).first / tickAlone, slow = begun.corner(48).first / thumpAlone;
                        std::printf("  %-38s %-42s the first write's %zu ms: tick %.3f, thump %.3f of the idle's\n", file, hand.name, w.ms, first, slow);
                        CHECK_MSG(h.written && first < w.tick && slow < w.thump, what + ": in " + std::to_string(w.ms) + " ms the first write sets going a tick of " + std::to_string(first) + " and a thump of "
                                      + std::to_string(slow) + " of the idle's own");
                    }
                }
                CHECK_MSG(h.least > 0.85 * alone.least && h.most < 1.15 * alone.most, what + ": " + std::to_string(h.least) + " to " + std::to_string(h.most) + " rpm");
            }
        }
        return 0;
    }
}
