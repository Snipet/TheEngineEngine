// tests/ui/build/EngineListenTests.cpp: what a size written into a running engine sounds like, listened to sample by sample
// (package IE-3; the lead's rule of 22 Dec 20:46, after a bore's change clicked near full scale for three samples).
//
//   ui.build.enginenightly.listen   nightly: the bore, the stroke, the rod and the compression taken by hand on the pilot's
//                                   drawing, and the bore written at once as a typed number is, the engine idling: heard,
//                                   and no click, tick or thump that the same engine left alone has not
//
// The simulator plays in the test, no sound device in it: the same samples on every machine but for the last bits. A frame of
// the stage is 800 samples at 48 kHz, and what the hand wrote is sent before it, as the application does.
// Inside CTest's ui.build.enginenightly. By hand: tee-ui-build-tests build.enginenightly.listen
#include "build/BuildKit.h"

#include "app/Demo.h"
#include "kit/handles/Handles.h"
#include "views/engine/EngineWorkspace.h"

#include "tee/EnginePlayer.h"

#include <algorithm>
#include <cmath>
#include <string>
#include <utility>
#include <vector>

namespace
{
    using namespace tee::test::build;

    constexpr int kFrame = 800;                       // samples a frame of the stage, 1/60 s
    constexpr int kWrite = 240, kEnd = 540;           // the frames at which the hand begins and the listening ends (4 s, 9 s)

    struct Heard
    {
        std::vector<float> sound[2];                  // each side, from the hand's going down on
        double least = 1e9, most = 0.0;               // rpm

        double peak() const
        {
            double loudest = 0.0;
            for (const auto& s : sound)
                for (const float x : s)
                    loudest = std::max(loudest, std::fabs(static_cast<double>(x)));
            return loudest;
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
                        at = kWrite / 60.0 + static_cast<double>(i) / 48000.0;
                    }
            return { sharpest, at };
        }
    };

    // What each hand does: which handle, to which value; and one write with no hand.
    struct Hand
    {
        const char* name;
        const char* field;                            // empty: nothing is done
        double by;                                    // the value's change
        int handle;                                   // -1: written at once
        float px;                                     // the hand's way, in the direction of the handle's own axis; 0: from the drawing's scale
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
        const auto stage = tee::ui::makeEnginePilotWorkspace(ctx);
        funkgui::HeadlessHost host(*stage, 0, 1.0f);
        host.resize(1600, 1000);
        stage->place(tee::ui::AppFrame::stageFor(1600, 1000));
        host.tick(5);
        const int field = doc.find(hand.field), speed = player.telemetryIndex("engine.speed"), state = player.telemetryIndex("engine.state");
        const int spec = player.specIndex(hand.field);
        const double from = field >= 0 ? doc.get(field) : 0.0;
        funkgui::Point grip{};
        float way = hand.px;
        const bool across = hand.handle == 0;         // the bore's wall goes to the right, the others down
        float buffer[2][kFrame];
        for (int f = 0; f < kEnd; ++f)
        {
            player.controls().ignition = f < 30 ? tee::EnginePlayer::kIgnitionStart : tee::EnginePlayer::kIgnitionOn;
            if (field >= 0 && f >= kWrite)
            {
                const int step = f - kWrite;
                if (hand.handle < 0 && step == 0)
                    doc.set(field, from + hand.by);
                else if (hand.handle >= 0 && step <= 31)
                {
                    if (step == 0)
                    {
                        const funkgui::Rect g = tee::ui::engineHandles(*stage)->gripRect(hand.handle);
                        grip = { g.centreX(), g.centreY() };
                        if (way == 0.0f)              // (the bore's two walls share its change)
                            way = static_cast<float>(hand.by * tee::ui::engineSection(*stage).scale * (across ? 0.5 : 1.0));
                        host.press(grip.x, grip.y);
                    }
                    else if (step <= 30)
                    {
                        const float d = way * static_cast<float>(step) / 30.0f;
                        host.moveTo(grip.x + (across ? d : 0.0f), grip.y + (across ? 0.0f : d));
                    }
                    else
                        host.release();
                    host.tick(1);
                }
                player.setSpec(static_cast<std::size_t>(spec), doc.get(field));
            }
            player.process(buffer[0], buffer[1], kFrame);
            if (f < kWrite)
                continue;
            for (int side = 0; side < 2; ++side)
                heard.sound[side].insert(heard.sound[side].end(), buffer[side], buffer[side] + kFrame);
            const double rpm = player.telemetry(static_cast<std::size_t>(speed)) * 9.5492966;
            heard.least = std::min(heard.least, rpm);
            heard.most = std::max(heard.most, rpm);
            CHECK_MSG(player.telemetry(static_cast<std::size_t>(state)) == 2.0, file + ", " + hand.name + ": the engine stopped at " + std::to_string(f / 60.0) + " s");
        }
        if (field >= 0)
            // (the hand was on its handle: the compression's way in px gives more or less of it by the engine's clearance)
            CHECK_MSG(std::fabs(doc.get(field) - from - hand.by) < (hand.px > 0.0f ? 0.6 : 0.15) * std::fabs(hand.by), std::string(hand.name) + ": the hand came to " + std::to_string(doc.get(field)));
        return heard;
    }

    // Fails under: a part of the engine's size set in one step while it runs (the exhaust's pipes, on 22 Dec: 0.62 for three
    // samples over an idle of 0.03, half a second after a bore was written); a size that stops the engine or shakes its idle;
    // a hand the engine does not hear; a bump of 2 ms, or one sample of 0.0035, or a click in the right ear alone, at each write. Not
    // under one sample of 0.0015 on first.json: see the bound of a tick.
    BUILD_TEST(engineListenTest, "build.enginenightly.listen")
    {
        std::string error;
        auto player = tee::EnginePlayer::create(rig.sim, 48000.0, error);
        CHECK_MSG(player != nullptr, error);
        if (player == nullptr)
            return 1;
        const Hand hands[] = { { "no hand", "", 0.0, -1, 0.0f },
                               { "the bore dragged", "engine.bore", 0.0095, 0, 0.0f },
                               { "the bore written at once", "engine.bore", 0.0095, -1, 0.0f },
                               { "the stroke dragged", "engine.stroke", 0.0100, 1, 0.0f },
                               { "the rod dragged", "engine.rodLength", 0.0300, 2, 0.0f },
                               { "the compression dragged", "engine.compression", 1.5, 3, 9.0f } };
        for (const char* file : { "archetypes/twin-cam-roadster-18.json", "first.json" })
        {
            Heard alone;
            for (const Hand& hand : hands)
            {
                const Heard h = listen(rig, *player, file, hand);
                const std::string what = std::string(file) + ", " + hand.name;
                if (hand.field[0] == '\0')
                    alone = h;
                else
                    CHECK_MSG(h.sound[0] != alone.sound[0] && h.sound[1] != alone.sound[1], what + ": the engine did not hear the hand");
                const double peak = h.peak(), idle = alone.peak(), tickAlone = alone.corner(1).first, thumpAlone = alone.corner(48).first;
                const auto [tick, tickAt] = h.corner(1);
                const auto [thump, thumpAt] = h.corner(48);
                std::printf("  %-38s %-25s peak %.4f, tick %.6f (%.2f) at %.4f s, thump %.5f (%.2f) at %.4f s, %4.0f to %4.0f rpm\n", file, hand.name, peak, tick, tick / tickAlone, tickAt,
                            thump, thump / thumpAlone, thumpAt, h.least, h.most);
                CHECK_MSG(idle > 0.005 && peak < 2.0 * idle, what + ": a sample of " + std::to_string(peak) + "; left alone " + std::to_string(idle));
                // A tick is a corner out of proportion to the sound it is in, which is what an ear picks out: 3.5 times the idle's own, or,
                // in an idle as smooth as first.json's (0.00014), a tenth of its loudest sample. THE BOUND IS TO COME DOWN: the pipes'
                // glide leaves one of 0.0055 on the roadster and 0.0028 on first.json, half a second after the bore, where nothing in
                // that idle covers it (VER-G's reading; faint, and nobody has listened). VALVES', which has none, is held to a fiftieth.
                CHECK_MSG(tick < std::max(3.5 * tickAlone, 0.1 * idle), what + ": a tick of " + std::to_string(tick) + " at " + std::to_string(tickAt) + " s; left alone " + std::to_string(tickAlone));
                // A thump has no sharp corner; over a millisecond it has (a bump 2 ms long, as loud as the idle, reads 4.6 and 6.5 times its own).
                CHECK_MSG(thump < 1.7 * thumpAlone, what + ": a thump of " + std::to_string(thump) + " at " + std::to_string(thumpAt) + " s; left alone " + std::to_string(thumpAlone));
                CHECK_MSG(h.least > 0.85 * alone.least && h.most < 1.15 * alone.most, what + ": " + std::to_string(h.least) + " to " + std::to_string(h.most) + " rpm");
            }
        }
        return 0;
    }
}
