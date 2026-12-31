// tests/ui/build/TextPastTests.cpp: no word lies across a card's edge, sideways or up and down, on any page, at 21 widths of
// the window from the smallest, before an engine plays as after (FP, and the rule VER-E's; the lead's rulings, 24 Dec:
// docs/handoffs/fp-text-past-its-card.md). Before a start is when a card says why it is empty, in a sentence where a number will be.
//
//   car.window.past   CAR alone, as in a window of its own, at six widths from the smallest it takes.
//   frame.text.past   ui.build's, some seven seconds: the cards (180 x 60 and up). One build at every width; every shipped
//                     build at the smallest, before a start, and its CAR page, whose list grows with the gears, at two more.
// The small boxes, the drawn parts' blocks and the buttons, are frame.text.over's to ask (TextOverTests.cpp), over the builds
// it starts.
// NOT SEEN: what TextInk.h says at textPast: above all a word cut by a clip, or left out for want of room.
#include "build/EngineRig.h"

#include "TextInk.h"

#include <algorithm>

namespace
{
    namespace fs = std::filesystem;
    constexpr float kCardW = 180.0f, kCardH = 60.0f;

    // The words past their cards on each page of `frame`, said; how many frames were looked at
    int look(funkgui::HeadlessHost& host, tee::ui::AppFrame& frame, int width, const std::string& state, std::string_view page = {})
    {
        int frames = 0;
        host.resize(width, page.empty() ? width * 7 / 11 : width * 5 / 8);
        for (const tee::ui::WorkspaceSlot& slot : tee::ui::defaultSlots())
        {
            if (!page.empty() && page != slot.id)
                continue;
            frame.show(frame.find(slot.id));
            host.tick(8);
            for (const tee::test::InkPast& w : tee::test::textPast(TEE_DRAW(host), kCardW, kCardH))
                CHECK_MSG(false, std::string(slot.id) + ", " + std::to_string(width) + " wide, " + state + ": " + w.words());
            ++frames;
        }
        return frames;
    }

    // Fails under: WHEELBASE written between the axles of a short car whatever its card's edge.
    BUILD_TEST(carWindowPast, "car.window.past")
    {
        std::vector<std::string> notes;
        std::string error;
        int builds = 0;
        for (const char* const name : { "v8", "truck-15l-six", "bike-naked-twin", "archetypes/economy-four-15", "archetypes/kei-660-triple-turbo" })
        {
            CHECK_MSG(rig.build->loadFile(fs::path(TEE_UI_BUILDS_DIR) / (std::string(name) + ".json"), tee::BuildPart::Whole, notes, error), error);
            ++builds;
            for (const int w : { 640, 700, 760, 820, 900, 1000 })
            {
                const int h = w * 5 / 8;
                tee::ui::Workspace& car = rig.frame->workspace(rig.frame->find("car"));
                funkgui::HeadlessHost host(car, 0, 1.0f);
                host.resize(w, h);
                car.place({ 0.0f, 0.0f, static_cast<float>(w), static_cast<float>(h) });
                host.tick(5);
                for (const tee::test::InkPast& past : tee::test::textPast(TEE_DRAW(host), kCardW, kCardH))
                    CHECK_MSG(false, std::string(name) + ", CAR alone, " + std::to_string(w) + " wide: " + past.words());
            }
        }
        CHECK(builds == 5);
        return 0;
    }

    BUILD_TEST(textPastTest, "frame.text.past")
    {
        std::vector<std::string> notes;
        std::string error;
        const fs::path builds = TEE_UI_BUILDS_DIR;
        const auto services = [&] { return rig.servicesOf(*rig.build); };
        int frames = 0;
        const fs::path six = builds / "archetypes" / "straight-six-twin-turbo-30.json";
        CHECK_MSG(rig.build->loadFile(six, tee::BuildPart::Whole, notes, error), error);
        {
            tee::ui::AppFrame frame(*rig.doc, rig.units, rig.telemetry, services(), nullptr, nullptr, tee::ui::defaultSlots());
            funkgui::HeadlessHost host(frame, 0, 1.0f);
            for (int w = 1100; w <= 1920; w += 41)
                frames += look(host, frame, w, "before a start");
            // every shipped build: other names, other parts
            std::vector<fs::path> files;
            for (const auto& e : fs::recursive_directory_iterator(builds))
                if (e.path().extension() == ".json")
                    files.push_back(e.path());
            std::sort(files.begin(), files.end());
            int whole = 0;
            for (const fs::path& f : files)
                if (rig.build->loadFile(f, tee::BuildPart::Whole, notes, error))
                {
                    ++whole;
                    frames += look(host, frame, 1100, f.stem().string() + ", before a start");
                    for (const int w : { 1280, 1440 })
                        frames += look(host, frame, w, f.stem().string() + ", before a start", "car");
                }
            CHECK_MSG(whole > 40, std::to_string(whole) + " builds are there");
        }
        {
            CHECK_MSG(rig.build->loadFile(six, tee::BuildPart::Whole, notes, error), error);
            tee::test::build::PlayedEngine engine(rig);
            CHECK_MSG(engine.player != nullptr, engine.error);
            if (engine.player == nullptr)
                return 0;
            CHECK(engine.start(*rig.build, "straight-six-twin-turbo-30"));
            engine.run(130);
            tee::ui::AppFrame frame(*rig.doc, rig.units, engine.telemetry, services(), nullptr, nullptr, tee::ui::defaultSlots());
            funkgui::HeadlessHost host(frame, 0, 1.0f);
            for (int w = 1100; w <= 1920; w += 41)
                frames += look(host, frame, w, "running");
        }
        std::printf("  %d frames looked at\n", frames);
        return 0;
    }
}
