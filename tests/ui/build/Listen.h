// tests/ui/build/Listen.h: a stage that writes sizes into a running engine, listened to sample by sample (the lead's rule of 22 Dec,
// after a bore's change clicked near full scale for three samples). Every stage's case plays this one listener; it gives its own
// hands, moments and bounds. ENGINE's is EngineListenTests.cpp, VALVES' ValvesListenTests.cpp.
//
// THE PLAYING. The simulator plays in the test, no sound device in it: the same samples on every machine but for the last bits. A
// frame of the stage is 800 samples at 48 kHz, and what the hand wrote is sent before it, as the application does. The key is
// turned at 0, the hand comes at 4 s, the listening goes on to 9 s (Stage::end).
//
// THE METERS, each against the same engine left alone:
//   - the hand is heard: the sound differs, in each ear, and the engine has every field where the hand left it;
//   - the loudest sample;
//   - the sharpest corner, the sound's largest second difference: over one sample a tick, over a millisecond a thump, which has no
//     sharp corner (VER-G's, docs/handoffs/ver-g.md, section 15);
//   - what the first write alone sets going (IE-X's find: one bump hides under the idle's own beat): the first milliseconds after it,
//     less the engine left alone, by the same corners. Until that write the two are the same samples. A window has to fit the part:
//     a tight one before anything of it can be in the sound, one with room for its first cylinders;
//   - when the two first differ (IE-X's `reached`);
//   - the idle's speed, and that the engine runs.
//
// THE MOMENTS. What a write leaves depends on where in the engine's cycle it comes, and a machine whose last bits are others idles
// elsewhere in it: a bound drawn from one moment has twice been red with nothing wrong. So a case names three moments at least for
// each engine, the worst it found among them, and play() fails one that does not. TO FIND THEM, and before a bound is filed:
//
//     TEE_LISTEN_EVERY=80 tee-ui-build-tests build.valvesnightly.listen
//
// plays every hand at every moment of a cycle, 0 to 123 ms on in steps of so many samples (a multiple of 80; 75 moments at 80), in place of the case's
// own. The last lines say the most of each meter and where it was, as a share of its bound.
//
// A CHECK OF EVERY SIMULATOR WINDOW (the lead's ruling of 23 Dec), run on purpose on the window's own simulator and tables, before
// the bake, for each listening case; no nightly entry, for only such a window moves the idle's beat:
//
//     TEE_LISTEN_EVERY=80 TEE_LISTEN_ROOM=0.9 tee-ui-build-tests build.valvesnightly.listen
//
// is red when any moment of the cycle reaches 0.9 of any bound: the room is gone before the bound is. A window that moves the worst
// moment and leaves the room says where it is now in the last lines. (The nearest was 0.82, on the third window's.)
// A row that stood over the room the day its case was filed is NAMED in the case, with its figure (Bounds::filed): the check is red
// for it when it rises by more than 0.03 over what was filed, or reaches the bound, and prints it each time. Over the whole cycle, at
// every 80, it is red too when the row reads within the room: the name is to be taken out, or it keeps its leave for nothing.
// (At fewer moments it may be under by chance: that is only said.)
#pragma once

#include "build/BuildKit.h"

#include "app/Demo.h"

#include "tee/EnginePlayer.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <map>
#include <set>

namespace tee::test::listen
{
    constexpr int kFrame = 800;       // samples a frame of the stage, 1/60 s
    constexpr int kHand = 240;        // the frame at which the hand comes: 4 s
    constexpr int kCycle = 6000;      // samples: a cycle of the slowest idle listened to, some 1000 rpm

    struct Heard
    {
        std::vector<float> sound[2];  // each ear, from the hand's coming on
        bool written = false;         // a new value was sent, the first at the sample `wrote`
        std::size_t wrote = 0;
        double least = 1e9, most = 0.0;   // rpm
        std::vector<std::pair<int, double>> left;   // the fields the hand moved, where it left them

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
                        at = kHand / 60.0 + static_cast<double>(i) / 48000.0;
                    }
            return { sharpest, at };
        }
        // What the first write sets going: the first `ms` after it, less the engine left alone.
        Heard begun(const Heard& alone, std::size_t ms) const
        {
            Heard d;
            for (int ear = 0; ear < 2; ++ear)
            {
                d.sound[ear].assign(96, 0.0f);    // (the corner's two sides, before it)
                for (std::size_t i = wrote; i < std::min(wrote + 48 * ms, sound[ear].size()); ++i)
                    d.sound[ear].push_back(sound[ear][i] - alone.sound[ear][i]);
            }
            return d;
        }
        // The first sample after the first write at which the two differ, in either ear.
        std::size_t reached(const Heard& alone) const
        {
            std::size_t i = wrote;
            while (i < sound[0].size() && sound[0][i] == alone.sound[0][i] && sound[1][i] == alone.sound[1][i])
                ++i;
            return i - wrote;
        }
    };

    struct Hand;

    // What the hand is on. `step` 0 is its going down; hand.frames + 1 its letting go.
    struct Page
    {
        virtual ~Page() = default;
        virtual void step(const Hand& hand, int step) = 0;
    };

    // The page a case listens to: a stage, 1600 x 1000 in the application's window (`make`); or one the case opens itself over the
    // build, the whole frame with its inspector say (`open`); or neither, for hands that write by themselves.
    struct Stage
    {
        std::unique_ptr<ui::Workspace> (*make)(ui::WorkspaceContext&) = nullptr;
        int end = 540;                // the frame at which the listening ends
        std::function<std::unique_ptr<Page>(ui::BuildDoc&)> open = {};
        std::function<void(ui::BuildDoc&)> prepare = {};   // what is stated before the key is turned, with a hand and without alike
    };

    // What a hand does: it takes what is at `grip` and goes `way` (px) in `frames` frames; or, with no grip, `field` is written once, as
    // a typed number is; or `write` says what is in the build at each step, as a row's slider does. `least`: what the field must have changed by at the least, its sign in it (any build has its own scale: no
    // more is asked of a drag than that the hand was on its handle). `once`: played at the first moment only.
    struct Hand
    {
        std::string name;
        const char* field;
        double least;
        std::function<funkgui::Point(const ui::Workspace&)> grip = {}, way = {};
        int frames = 60;
        double typed = 0.0;           // with no grip: the change written
        bool once = false;
        std::function<void(ui::BuildDoc&, int step)> write = {};
    };

    // A stage and a pointer on it.
    struct StagePage final : Page
    {
        ui::DemoRig demo;
        ui::WorkspaceContext ctx;
        std::unique_ptr<ui::Workspace> stage;
        funkgui::HeadlessHost host;
        funkgui::Point grip{}, way{};

        StagePage(std::unique_ptr<ui::Workspace> (*make)(ui::WorkspaceContext&), ui::BuildDoc& doc)
            : ctx{ doc, demo.engine, demo.engine, demo.engine, demo.units, demo.selection, demo.app }, stage(make(ctx)), host(*stage, 0, 1.0f)
        {
            host.resize(1600, 1000);
            stage->place(ui::AppFrame::stageFor(1600, 1000));
            host.tick(5);
        }
        void step(const Hand& hand, int step) override
        {
            if (hand.grip && step == 0)
            {
                grip = hand.grip(*stage);
                way = hand.way(*stage);
                host.press(grip.x, grip.y);
            }
            else if (hand.grip && step <= hand.frames)
                host.moveTo(grip.x + way.x * static_cast<float>(step) / static_cast<float>(hand.frames), grip.y + way.y * static_cast<float>(step) / static_cast<float>(hand.frames));
            else if (hand.grip)
                host.release();
            host.tick(1);
        }
    };

    // An engine and a moment: the starter is held so many samples longer (by the 80).
    struct Turn
    {
        const char* file;
        int later;
    };

    // Of what the first write sets going in the first `ms`: the most, of the idle's own tick and thump.
    struct Window
    {
        std::size_t ms;
        double tick, thump;
    };

    // A row filed over the room: whose it is, on which meter ("sample", "tick", "thump", "speed", or of the first write "tick in 50 ms",
    // "thump in 50 ms"), its share of the bound, the most over a cycle, and the moment it was read at.
    struct Filed
    {
        std::string file, hand, meter;
        double share;
        int later;
    };
    constexpr double kFiledStep = 0.03;   // of the bound: so much a filed row may rise before the check is red

    struct Bounds
    {
        double tick, tickOfPeak;      // so many times the idle's own, or this share of its loudest sample where that is more
        double thump;                 // times the idle's own
        std::vector<Window> begun;
        std::size_t silent = 0;       // samples after the first write in which nothing of it can be in the sound yet
        double peak = 2.0, speed = 0.15;
        // Another size is another idle for good, and it may be the louder or the rougher one. With this the engine is played once more
        // for each hand, stated from the start where the hand leaves it, and what is held is held to the greater of the two idles.
        // That idle is held too, or a fault of the size itself would raise its own bound: its tick to twice the old one's (or
        // `tickOfPeak`), its loudest sample to `peak` times, its thump to 2.5 times (a longer exhaust duration on
        // twin-turbo-hot-vee-v8-40 idles at 1.99 with nothing wrong; one bump of 0.05, 2 ms long, reads 9.7).
        bool there = false;
        std::vector<Filed> filed = {};
    };

    inline Heard play(build::Rig& rig, tee::EnginePlayer& player, const Stage& stage, const Turn& turn, const Hand* hand, const std::vector<std::pair<int, double>>& stated = {})
    {
        Heard heard;
        const std::string file = turn.file, what = file + ", " + std::to_string(turn.later) + " samples on, " + (hand != nullptr ? hand->name : "no hand");
        std::string error, warnings;
        std::vector<std::string> notes;
        tee::Build b(rig.sim->fields());
        CHECK_MSG(b.loadFile(std::filesystem::path(TEE_UI_BUILDS_DIR) / file, tee::BuildPart::Whole, notes, error), error);
        ui::BuildDoc doc(b);
        if (stage.prepare)
            stage.prepare(doc);
        for (const auto& [i, v] : stated)
            doc.set(i, v);
        tee::EngineBuild engine;
        CHECK_MSG(tee::parseBuild(player, b.save(), "doc", engine, error, warnings, false), file + ": " + error);
        CHECK_MSG(warnings.empty(), file + " is not the engine listened to: " + warnings);
        player.reset();
        tee::applyBuild(player, engine);
        std::unique_ptr<Page> page;
        if (stage.open)
            page = stage.open(doc);
        else if (stage.make != nullptr)
            page = std::make_unique<StagePage>(stage.make, doc);
        const int speed = player.telemetryIndex("engine.speed"), state = player.telemetryIndex("engine.state");
        std::vector<double> sent;
        for (int i = 0; i < doc.count(); ++i)
            sent.push_back(doc.get(i));
        const std::vector<double> before = sent;
        const int field = hand != nullptr ? doc.find(hand->field) : -1;
        CHECK_MSG(hand == nullptr || field >= 0, std::string(hand != nullptr ? hand->field : "") + " is no field of a build");
        const double from = field >= 0 ? doc.get(field) : 0.0;
        float buffer[2][kFrame];
        player.controls().ignition = tee::EnginePlayer::kIgnitionStart;
        for (int i = 0; i < turn.later; i += 80)
            player.process(buffer[0], buffer[1], 80);
        for (int f = 0; f < stage.end; ++f)
        {
            player.controls().ignition = f < 30 ? tee::EnginePlayer::kIgnitionStart : tee::EnginePlayer::kIgnitionOn;
            const int step = f - kHand;
            if (field >= 0 && step >= 0 && step <= hand->frames + 1)
            {
                if (hand->write)
                    hand->write(doc, step);
                else if (hand->typed != 0.0 && step == 0)
                    doc.set(field, from + hand->typed);
                if (page != nullptr)
                    page->step(*hand, step);
                for (int i = 0; i < doc.count(); ++i)
                    if (const double v = doc.get(i); v != sent[static_cast<std::size_t>(i)])
                    {
                        sent[static_cast<std::size_t>(i)] = v;
                        const std::string& path = doc.info(i).path;
                        const std::size_t bracket = path.find('[');   // (an array's element is sent by its number)
                        const int spec = player.specIndex(path.substr(0, bracket));
                        CHECK_MSG(spec >= 0, path + " is no field of the simulator's");
                        if (!heard.written)
                            heard.wrote = heard.sound[0].size();
                        heard.written = true;
                        if (spec >= 0)
                            player.setSpec(static_cast<std::size_t>(spec), v, bracket == std::string::npos ? 0 : std::stoul(path.substr(bracket + 1)));
                    }
            }
            player.process(buffer[0], buffer[1], kFrame);
            if (f < kHand)
                continue;
            for (int ear = 0; ear < 2; ++ear)
                heard.sound[ear].insert(heard.sound[ear].end(), buffer[ear], buffer[ear] + kFrame);
            const double rpm = player.telemetry(static_cast<std::size_t>(speed)) * 9.5492966;
            heard.least = std::min(heard.least, rpm);
            heard.most = std::max(heard.most, rpm);
            CHECK_MSG(player.telemetry(static_cast<std::size_t>(state)) == 2.0, what + ": the engine stopped at " + std::to_string(f / 60.0) + " s");
        }
        for (int i = 0; i < doc.count(); ++i)
            if (const double v = doc.get(i); v != before[static_cast<std::size_t>(i)])
            {
                heard.left.emplace_back(i, v);
                // the engine has it where the hand left it: read back out of the engine, not out of the build (IE-X's)
                double has = std::nan("");
                CHECK_MSG(player.read("spec." + doc.info(i).path, has, error) && std::fabs(has - v) <= 1e-6 * std::max(1.0, std::fabs(v)),
                          what + ": the engine has " + doc.info(i).path + " at " + std::to_string(has) + ", the hand left it at " + std::to_string(v));
            }
        if (field >= 0)
        {
            const double by = doc.get(field) - from;
            CHECK_MSG(by * hand->least > 0.0 && std::fabs(by) >= std::fabs(hand->least), what + ": the hand moved " + hand->field + " by " + std::to_string(by));
        }
        return heard;
    }

    // Every hand at every moment, each engine against itself left alone at that moment.
    inline void play(build::Rig& rig, const Stage& stage, const std::vector<Hand>& hands, std::vector<Turn> turns, const Bounds& bounds)
    {
        std::string error;
        const auto player = tee::EnginePlayer::create(rig.sim, 48000.0, error);
        CHECK_MSG(player != nullptr, error);
        if (player == nullptr)
            return;
        std::map<std::string, std::set<int>> moments;
        for (const Turn& t : turns)
            moments[t.file].insert(t.later);
        for (const auto& [file, at] : moments)
            CHECK_MSG(at.size() >= 3, file + " is listened to at " + std::to_string(at.size()) + " moments of its cycle: three at least, the worst among them (Listen.h)");
        const char* every = std::getenv("TEE_LISTEN_EVERY");
        const int apart = every != nullptr ? std::atoi(every) : 0;
        if (every != nullptr && (apart < 80 || apart % 80 != 0))
        {
            BUILD_CHECK_FAIL(std::string("TEE_LISTEN_EVERY=") + every + ": the starter is held by blocks of 80 samples, so 80, 160 and so on");
            return;
        }
        const char* some = std::getenv("TEE_LISTEN_ROOM");
        const double room = some != nullptr ? std::atof(some) : 1.0;   // the share of a bound that may be reached
        if (!(room > 0.0 && room <= 1.0))
        {
            BUILD_CHECK_FAIL(std::string("TEE_LISTEN_ROOM=") + some + ": a share of every bound, over 0 and 1 at the most");
            return;
        }
        for (const Turn& t : turns)
            CHECK_MSG(t.later >= 0 && t.later % 80 == 0, std::string(t.file) + ": " + std::to_string(t.later) + " samples on is no whole number of blocks of 80");
        if (apart >= 80)
        {
            std::vector<Turn> all;
            std::set<std::string> done;
            for (const Turn& t : turns)
                if (done.insert(t.file).second)
                    for (int later = 0; later < kCycle; later += apart)
                        all.push_back({ t.file, later });
            turns = all;
        }
        // What is due, from the lists alone: at which moments of its file each hand is to be heard. A case that hears fewer is red, however
        // few of its bounds it broke (a case with no hand played had none to break, and passed: VER-E).
        CHECK_MSG(!hands.empty() && !turns.empty(), "a case that listens to nothing: " + std::to_string(hands.size()) + " hands, " + std::to_string(turns.size()) + " moments");
        std::map<std::pair<std::string, std::size_t>, std::vector<int>> due, heardAt;   // of a file and a hand
        for (std::size_t h = 0; h < hands.size(); ++h)
            for (const Turn& t : turns)
                if (auto& at = due[{ t.file, h }]; at.empty() || !hands[h].once || apart >= 80)
                    at.push_back(t.later);
        // (a name that fits no row is a row nobody checks)
        std::set<std::string> meters = { "sample", "tick", "thump", "speed" };
        for (const Window& w : bounds.begun)
        {
            meters.insert("tick in " + std::to_string(w.ms) + " ms");
            meters.insert("thump in " + std::to_string(w.ms) + " ms");
        }
        for (const Filed& f : bounds.filed)
            CHECK_MSG(moments.count(f.file) == 1 && std::any_of(hands.begin(), hands.end(), [&](const Hand& h) { return h.name == f.hand; }) && meters.count(f.meter) == 1 && f.share > 0.0 && f.share < 1.0,
                      "filed over the room, and no row of this case: " + f.file + ", " + f.hand + ", " + f.meter + ", " + std::to_string(f.share));
        std::set<std::string> named;
        for (const Filed& f : bounds.filed)
            CHECK_MSG(named.insert(f.file + "|" + f.hand + "|" + f.meter).second, "filed over the room twice: " + f.file + ", " + f.hand + ", " + f.meter);
        std::vector<std::pair<double, int>> filedRead(bounds.filed.size(), { 0.0, 0 });   // the most of each now, and where
        std::map<std::string, std::pair<double, std::string>> most;   // of each meter: its share of its bound, and whose it is
        std::string before;
        std::size_t soonest = 48000;
        for (const Turn& turn : turns)
        {
            const bool again = turn.file == before;
            before = turn.file;
            const auto playsHere = [&](const Hand& h) { return !(again && h.once && apart < 80); };
            // The engine alone is what the hands of this moment are heard against, and nothing else: each playing begins from a reset. So
            // where no hand plays it is not played either, and the moment is said, for it is named and not listened to (over a whole
            // cycle every hand plays at every moment).
            if (std::none_of(hands.begin(), hands.end(), playsHere))
            {
                std::printf("  %s, %d samples on: no hand plays here, and so the engine alone does not\n", turn.file, turn.later);
                continue;
            }
            const Heard alone = play(rig, *player, stage, turn, nullptr);
            const double idleAlone = alone.peak(), tickAlone = alone.corner(1).first, thumpAlone = alone.corner(48).first;
            CHECK_MSG(idleAlone > 0.005, std::string(turn.file) + " is not heard");
            for (const Hand& hand : hands)
            {
                if (!playsHere(hand))
                    continue;
                const Heard h = play(rig, *player, stage, turn, &hand);
                heardAt[{ turn.file, static_cast<std::size_t>(&hand - hands.data()) }].push_back(turn.later);
                const std::string what = std::string(turn.file) + ", " + std::to_string(turn.later) + " samples on, " + hand.name;
                const auto hold = [&](const std::string& key, const std::string& meter, double read, double bound, const std::string& where) {
                    double share = room;
                    for (std::size_t k = 0; k < bounds.filed.size(); ++k)
                        if (const Filed& f = bounds.filed[k]; f.file == turn.file && f.hand == hand.name && f.meter == key)
                        {
                            if (room < 1.0)
                                share = std::max(room, std::min(1.0, f.share + kFiledStep));
                            if (read / bound > filedRead[k].first)
                                filedRead[k] = { read / bound, turn.later };
                        }
                    if (auto& m = most[meter]; m.second.empty() || read / bound > m.first)
                        m = { read / bound, what };
                    CHECK_MSG(read < share * bound, what + ": " + meter + " " + std::to_string(read) + where + ", for " + std::to_string(share * bound) + " at the most"
                                  + (share < 1.0 ? ", which is " + std::to_string(share) + " of its bound" : ""));
                };
                CHECK_MSG(h.written && h.sound[0] != alone.sound[0] && h.sound[1] != alone.sound[1], what + ": the engine did not hear the hand");
                double idle = idleAlone, tickIdle = tickAlone, thumpIdle = thumpAlone, least = alone.least, fastest = alone.most;
                if (bounds.there)
                {
                    const Heard there = play(rig, *player, stage, turn, nullptr, h.left);
                    const auto [tickThere, tickThereAt] = there.corner(1);
                    const double thumpThere = there.corner(48).first;
                    std::printf("  %s: stated so from the start, its idle: peak %.4f, tick %.6f (%.2f of the old idle's), thump %.5f (%.2f), %.0f to %.0f rpm\n", what.c_str(), there.peak(), tickThere,
                                tickThere / tickAlone, thumpThere, thumpThere / thumpAlone, there.least, there.most);
                    CHECK_MSG(tickThere < std::max(2.0 * tickAlone, bounds.tickOfPeak * idleAlone), what + ": the engine stated so from the start ticks by itself, " + std::to_string(tickThere) + " at "
                                  + std::to_string(tickThereAt) + " s, for " + std::to_string(tickAlone) + " of the old idle's: no measure for the hand");
                    CHECK_MSG(thumpThere < 2.5 * thumpAlone && there.peak() < bounds.peak * idleAlone, what + ": the engine stated so from the start thumps by itself, " + std::to_string(thumpThere) + " for "
                                  + std::to_string(thumpAlone) + " of the old idle's, its loudest sample " + std::to_string(there.peak()) + " for " + std::to_string(idleAlone) + ": no measure for the hand");
                    idle = std::max(idle, there.peak());
                    tickIdle = std::max(tickIdle, tickThere);
                    thumpIdle = std::max(thumpIdle, thumpThere);
                    least = std::min(least, there.least);
                    fastest = std::max(fastest, there.most);
                }
                const auto [tick, tickAt] = h.corner(1);
                const auto [thump, thumpAt] = h.corner(48);
                const std::size_t reached = h.reached(alone);
                soonest = std::min(soonest, reached);
                std::printf("  %s: peak %.4f, tick %.6f (%.2f) at %.4f s, thump %.5f (%.2f) at %.4f s, %.0f to %.0f rpm; the first write: heard after %zu samples", what.c_str(), h.peak(), tick,
                            tick / tickIdle, tickAt, thump, thump / thumpIdle, thumpAt, h.least, h.most, reached);
                std::vector<std::pair<double, double>> begun;   // each window's tick and thump, of the idle's own
                for (const Window& w : bounds.begun)
                {
                    const Heard d = h.begun(alone, w.ms);
                    begun.emplace_back(d.corner(1).first / tickAlone, d.corner(48).first / thumpAlone);
                    std::printf(", in %zu ms %.2f and %.2f", w.ms, begun.back().first, begun.back().second);
                }
                std::printf("\n");
                for (std::size_t k = 0; k < begun.size(); ++k)
                {
                    const Window& w = bounds.begun[k];
                    hold("tick in " + std::to_string(w.ms) + " ms", "the first write's tick in " + std::to_string(w.ms) + " ms, of the idle's own,", begun[k].first, w.tick, "");
                    hold("thump in " + std::to_string(w.ms) + " ms", "the first write's thump in " + std::to_string(w.ms) + " ms, of the idle's own,", begun[k].second, w.thump, "");
                }
                hold("sample", "a sample of", h.peak(), bounds.peak * idle, "");
                hold("tick", "a tick of", tick, std::max(bounds.tick * tickIdle, bounds.tickOfPeak * idle), " at " + std::to_string(tickAt) + " s");
                hold("thump", "a thump of", thump, bounds.thump * thumpIdle, " at " + std::to_string(thumpAt) + " s");
                CHECK_MSG(room * static_cast<double>(reached) >= static_cast<double>(bounds.silent),
                          what + ": the sound jumps " + std::to_string(reached) + " samples after the first write, where nothing of it can be yet");
                hold("speed", "the idle's speed off by a share of", std::max({ 0.0, 1.0 - h.least / least, h.most / fastest - 1.0 }), bounds.speed, ", " + std::to_string(h.least) + " to " + std::to_string(h.most) + " rpm");
            }
        }
        std::size_t drags = 0, dueDrags = 0;
        for (const auto& [whose, at] : due)
        {
            const std::vector<int>& has = heardAt[whose];
            drags += has.size();
            dueDrags += at.size();
            const auto said = [](const std::vector<int>& moments) {
                std::string text;
                for (const int m : moments)
                    text += (text.empty() ? "" : ", ") + std::to_string(m);
                return text.empty() ? std::string("none") : text;
            };
            CHECK_MSG(has == at, whose.first + ", " + hands[whose.second].name + ": heard at " + said(has) + " samples on, due at " + said(at));
        }
        std::printf("  %zu drags heard, of %zu due\n", drags, dueDrags);
        std::printf("  a first write is heard after %zu samples at the soonest\n", soonest);
        for (std::size_t k = 0; k < bounds.filed.size(); ++k)
        {
            const Filed& f = bounds.filed[k];
            std::printf("  FILED OVER THE ROOM: %s, %s, %s: %.2f of its bound at %d samples on; read now %.2f at %d%s\n", f.file.c_str(), f.hand.c_str(), f.meter.c_str(), f.share, f.later,
                        filedRead[k].first, filedRead[k].second, room < 1.0 && filedRead[k].first < room ? " (within the room at the moments played)" : "");
            CHECK_MSG(apart != 80 || room >= 1.0 || filedRead[k].first >= room, "filed over the room at " + std::to_string(f.share) + " of its bound and within it at every moment of the cycle now, " + std::to_string(filedRead[k].first)
                          + ": this filing is no longer needed, take it out: " + f.file + ", " + f.hand + ", " + f.meter);
        }
        for (const auto& [meter, m] : most)
            std::printf("  the most of its bound: %s %.2f, %s\n", meter.c_str(), m.first, m.second.c_str());
    }
}
