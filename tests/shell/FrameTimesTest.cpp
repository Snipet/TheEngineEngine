// tests/shell/FrameTimesTest.cpp: the frame recorder's sums (app/FrameTimes.h) on frames made up here, whose cause is
// known: the page must name that cause and no other. No window, no GPU, no clock.
#include "FrameTimes.h"
#include "Options.h"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

using tee::app::FrameTimes;

namespace
{
    std::int64_t ns(double ms) { return static_cast<std::int64_t>(ms * 1e6); }

    // A loop on a clock of its own. frame(): one turn, its parts' lengths in ms.
    struct Loop
    {
        FrameTimes times;
        double now = 1000.0;            // ms
        std::uint64_t callbacks = 0, audio = 0;
        double clockSet = 0.0;          // ms: the renderer's clock off from the loop's

        explicit Loop(double hz, std::size_t capacity = 8192) : times(capacity)
        {
            FrameTimes::Facts f;
            f.displayHz = hz;
            f.lines = { "display 1: made up" };
            times.setFacts(f);
        }
        struct Parts
        {
            double wait = 0.0, work = 0.2, tick = 1.0, draw = 1.5, submit = 0.3, render = 0.8, present = 0.1;
            int blocks = 1;
            bool full = true, drawn = true;
        };
        void frame(const Parts& p)
        {
            times.turnBegins(ns(now));
            times.frameBegins(ns(now += p.wait));
            times.tickBegins(ns(now), 0.0167f);
            times.workEnds(ns(now += p.work));
            times.tickEnds(ns(now += p.tick));
            if (p.drawn)
            {
                times.drawBegins(ns(now));
                times.drawEnds(ns(now += p.draw));
            }
            times.askedFullRate(p.full);
            const double begin = now + p.submit;
            if (p.drawn)
                now = begin + p.render;
            const double done = now;
            now += p.present;
            callbacks += static_cast<std::uint64_t>(p.blocks);
            audio += static_cast<std::uint64_t>(p.blocks) * 480;
            times.turnEnds(ns(now), p.drawn, callbacks, audio);
            if (p.drawn)
                times.rendered(ns(begin + clockSet), ns(done + clockSet));
        }
    };

    bool says(const std::string& page, const char* what) { return page.find(what) != std::string::npos; }
}

TEST_CASE("frame times: an even 60 a second held by the display points to nothing", "[shell][frametimes]")
{
    Loop loop(60.0);
    for (int i = 0; i < 600; ++i)
    {
        Loop::Parts p;
        p.tick = 1.0 + 0.5 * (i % 3);       // the work varies; the present makes it up
        p.present = 1000.0 / 60.0 - (p.work + p.tick + p.draw + p.submit + p.render);
        loop.frame(p);
    }
    const FrameTimes::Sums s = loop.times.sums();
    CHECK(s.intervals == 599);
    CHECK(s.median == Catch::Approx(16.667).margin(0.01));
    CHECK(s.late == 0);
    CHECK(s.uneven == 0.0);
    CHECK(s.blocks[1] == 599);
    CHECK(s.blockFrames == Catch::Approx(480.0));
    const std::string page = loop.times.summary();
    CAPTURE(page);
    CHECK(says(page, "none of the four"));
    CHECK_FALSE(says(page, "PACE"));
    CHECK_FALSE(says(page, "LATE FRAMES"));
    CHECK_FALSE(says(page, "HEAVY FRAMES"));
    CHECK_FALSE(says(page, "AUDIO BLOCKS"));
}

TEST_CASE("frame times: a loop paced by its own clock on a faster display is named", "[shell][frametimes]")
{
    // 12.9 ms from start to start on a display of 8.33: the pictures stand one refresh and two by turns
    Loop loop(120.0);
    for (int i = 0; i < 1200; ++i)
    {
        Loop::Parts p;
        p.wait = 12.9 - (p.work + p.tick + p.draw + p.submit + p.render + p.present);
        loop.frame(p);
    }
    const FrameTimes::Sums s = loop.times.sums();
    CHECK(s.median == Catch::Approx(12.9).margin(0.01));
    CHECK(s.uneven == Catch::Approx(0.452).margin(0.02));     // 12.9 / 8.333 = 1.548: 45 % one refresh, 55 % two
    CHECK(s.stood[1] + s.stood[2] == s.intervals);
    CHECK(s.late == 0);
    CHECK(says(loop.times.summary(), "PACE: 45 %"));
}

TEST_CASE("frame times: a late frame is laid to the part that was late", "[shell][frametimes]")
{
    using P = Loop::Parts;
    static constexpr double P::* kOf[] = { &P::wait, &P::work, &P::tick, &P::draw, &P::submit, &P::render, &P::present };
    static_assert(std::size(kOf) == FrameTimes::kParts);
    for (int part = 0; part < FrameTimes::kParts; ++part)
    {
        CAPTURE(FrameTimes::partName(part));
        Loop loop(60.0);
        for (int i = 0; i < 600; ++i)
        {
            Loop::Parts p;
            p.present = 1000.0 / 60.0 - (p.work + p.tick + p.draw + p.submit + p.render);
            if (i % 50 == 49)       // twelve frames, 30 ms more in the one part
                p.*kOf[part] += 30.0;
            loop.frame(p);
        }
        const FrameTimes::Sums s = loop.times.sums();
        CHECK(s.late == 12);
        CHECK(s.lateBy[part] == 12);
        CHECK(s.overPeriods == 12);
        CHECK(s.longest == Catch::Approx(46.667).margin(0.01));
        CHECK(says(loop.times.summary(), (std::string("12 of 12 of them for: ") + FrameTimes::partName(part)).c_str()));
    }
}

TEST_CASE("frame times: an uneven number of audio blocks from frame to frame is named", "[shell][frametimes]")
{
    Loop loop(60.0);
    for (int i = 0; i < 600; ++i)
    {
        Loop::Parts p;
        p.present = 1000.0 / 60.0 - (p.work + p.tick + p.draw + p.submit + p.render);
        p.blocks = i % 3 == 0 ? 1 : 2;              // 10 ms blocks against 16.7 ms frames
        loop.frame(p);
    }
    const FrameTimes::Sums s = loop.times.sums();
    CHECK(s.blocks[1] == 199);
    CHECK(s.blocks[2] == 400);
    CHECK(says(loop.times.summary(), "AUDIO BLOCKS"));

    // blocks of a third of a frame come three or four at a time: nothing to see
    Loop small(60.0);
    for (int i = 0; i < 600; ++i)
    {
        Loop::Parts p;
        p.present = 1000.0 / 60.0 - (p.work + p.tick + p.draw + p.submit + p.render);
        p.blocks = i % 2 == 0 ? 3 : 4;
        small.frame(p);
    }
    CHECK_FALSE(says(small.times.summary(), "AUDIO BLOCKS"));
}

TEST_CASE("frame times: an idle window's pace, a frame not drawn and a tick outside a turn's frames are no stutter",
          "[shell][frametimes]")
{
    Loop loop(60.0);
    Loop::Parts idle;
    idle.full = false;
    idle.wait = 79.0;                               // FunkGui's twelve a second
    for (int i = 0; i < 50; ++i)
        loop.frame(idle);
    CHECK(loop.times.sums().intervals == 0);
    CHECK(says(loop.times.summary(), "nothing moved"));

    Loop::Parts unchanged;
    unchanged.drawn = false;
    loop.frame(unchanged);
    CHECK(loop.times.size() == 51);
    CHECK(loop.times.sums().intervals == 0);

    // FunkGui's event watch ticks the Panel inside a turn's events (a resize): before frameBegins, so no row's
    loop.times.turnBegins(ns(loop.now));
    loop.times.tickBegins(ns(loop.now), 0.01f);
    loop.times.tickEnds(ns(loop.now + 1.0));
    loop.times.turnEnds(ns(loop.now + 2.0), true, loop.callbacks, loop.audio);
    CHECK(loop.times.size() == 51);
    // and a turn of events alone is counted in the next row
    loop.frame(idle);
    CHECK(loop.times.row(51).emptyTurns == 1);
    loop.frame(idle);
    CHECK(loop.times.row(52).emptyTurns == 0);
}

TEST_CASE("frame times: a renderer's stamps read a turn late go to the turn they fall in", "[shell][frametimes]")
{
    FrameTimes t(8);
    const auto turn = [&](std::int64_t at) {
        t.turnBegins(at);
        t.frameBegins(at + 1);
        t.tickBegins(at + 2, 0.016f);
        t.workEnds(at + 3);
        t.tickEnds(at + 4);
        t.drawBegins(at + 5);
        t.drawEnds(at + 6);
        t.askedFullRate(true);
    };
    turn(100);
    t.turnEnds(120, true, 0, 0);
    turn(200'000);
    t.turnEnds(200'020, true, 0, 0);
    t.rendered(108, 112);           // the turn's before
    CHECK(t.row(0).render == 108);
    CHECK(t.row(0).rendered == 112);
    CHECK(t.row(1).render == 0);
}

// CI's Windows page, 23 Dec: "3 frames have no split", each with four or more frames ticked and not drawn before the next one
TEST_CASE("frame times: a drawn frame's stamps find it past any number that drew nothing", "[shell][frametimes]")
{
    FrameTimes t(1024);
    std::int64_t now = 1'000'000;
    const auto turn = [&](bool draws) {
        t.turnBegins(now);
        t.frameBegins(now + 10'000);
        t.tickBegins(now + 20'000, 0.016f);
        t.workEnds(now + 30'000);
        t.tickEnds(now + 40'000);
        if (draws)
        {
            t.drawBegins(now + 50'000);
            t.drawEnds(now + 60'000);
        }
        t.askedFullRate(true);
        t.turnEnds(now + 100'000, draws, 0, 0);
        now += 1'000'000;
    };
    turn(true);
    const std::int64_t first = now - 1'000'000;
    for (int i = 0; i < 390; ++i)
        turn(false);
    turn(true);
    t.rendered(first + 70'000, first + 80'000);
    CHECK(t.row(0).render == first + 70'000);
    CHECK(t.row(0).rendered == first + 80'000);
    CHECK(t.row(391).render == 0);

    // the last drawn frame has no stamps yet, whatever was ticked after it: no frame's split is missing
    turn(true);
    t.rendered(now - 2'000'000 + 70'000, now - 2'000'000 + 80'000);
    REQUIRE(t.row(391).render != 0);
    CHECK(t.sums().unsplit == 0);
    for (int i = 0; i < 5; ++i)
        turn(false);
    CHECK(t.sums().unsplit == 0);
    // and one that is missing is counted all the same
    turn(true);
    turn(true);
    CHECK(t.sums().unsplit == 1);
}

// The stamps may be of a frame drawn up to four ago, and of none older
TEST_CASE("frame times: the stamps are looked for in the last four drawn frames", "[shell][frametimes]")
{
    for (int ago = 1; ago <= 6; ++ago)
    {
        CAPTURE(ago);
        Loop loop(60.0);
        loop.clockSet = 1.0e6;          // no stamps of their own
        for (int i = 0; i < 10; ++i)
            loop.frame({});
        const std::size_t at = 10 - static_cast<std::size_t>(ago);
        const FrameTimes::Row r = loop.times.row(at);
        loop.times.rendered(r.drawn + 1000, r.drawn + 2000);
        CHECK((loop.times.row(at).render != 0) == (ago <= 4));
    }
}

// bx's clock is the wall's on macOS and Linux: while it is off, the stamps fall in no frame (VER-G's finding, 23 Dec: taken as
// they came, a clock set forward made present negative and late frames its fault)
TEST_CASE("frame times: a renderer's clock that was set splits no frame, and the page says how many", "[shell][frametimes]")
{
    for (const double off : { 1000.0, -1000.0, 14.0, -2.0 })
    {
        CAPTURE(off);
        Loop loop(60.0);
        for (int i = 0; i < 300; ++i)
        {
            Loop::Parts p;
            p.present = 1000.0 / 60.0 - (p.work + p.tick + p.draw + p.submit + p.render);
            loop.clockSet = i >= 100 && i < 110 ? off : 0.0;
            loop.frame(p);
        }
        const FrameTimes::Sums s = loop.times.sums();
        CHECK(s.unsplit == 10);
        CHECK(s.partMedian[FrameTimes::kPresent] == Catch::Approx(12.867).margin(0.01));
        for (std::size_t i = 0; i < loop.times.size(); ++i)
        {
            const FrameTimes::Row& r = loop.times.row(i);
            if (r.render != 0)
                REQUIRE((r.render >= r.drawn && r.rendered >= r.render && r.end >= r.rendered));
        }
        CHECK(says(loop.times.summary(), "10 frames have no split"));
    }
    Loop loop(60.0);
    for (int i = 0; i < 300; ++i)
        loop.frame({});
    CHECK(loop.times.sums().unsplit == 0);
    CHECK_FALSE(says(loop.times.summary(), "no split"));
}

TEST_CASE("frame times: the shares are the value that share is at or under", "[shell][frametimes]")
{
    // a hundred intervals of 11, 12, ... 110 ms, in a mixed order
    Loop loop(0.0);
    loop.frame({});
    for (int i = 0; i < 100; ++i)
    {
        Loop::Parts p;
        p.present = 0.0;
        p.wait = 11.0 + (i * 37) % 100 - (p.work + p.tick + p.draw + p.submit + p.render);
        loop.frame(p);
    }
    const FrameTimes::Sums s = loop.times.sums();
    REQUIRE(s.intervals == 100);
    CHECK(s.p1 == Catch::Approx(11.0).margin(0.001));
    CHECK(s.median == Catch::Approx(60.0).margin(0.001));
    CHECK(s.p95 == Catch::Approx(105.0).margin(0.001));
    CHECK(s.p99 == Catch::Approx(109.0).margin(0.001));
    CHECK(s.longest == Catch::Approx(110.0).margin(0.001));
}

TEST_CASE("frame times: the newest rows are kept, and written one a line", "[shell][frametimes]")
{
    Loop loop(60.0, 100);
    for (int i = 0; i < 250; ++i)
        loop.frame({});
    CHECK(loop.times.size() == 100);
    CHECK(loop.times.dropped() == 150);
    CHECK(loop.times.row(99).end > loop.times.row(0).end);

    const std::filesystem::path dir = std::filesystem::path(TEE_SOURCE_DIR) / "out" / "shell";
    std::filesystem::create_directories(dir);
    std::string why;
    REQUIRE(loop.times.writeRows(dir / "frame-rows-test.tsv", why));
    std::ifstream f(dir / "frame-rows-test.tsv");
    std::vector<std::string> lines;
    for (std::string l; std::getline(f, l);)
        lines.push_back(l);
    REQUIRE(lines.size() == 101);
    CHECK(lines[0].rfind("turn\tframe\ttick", 0) == 0);
    CHECK(std::count(lines[100].begin(), lines[100].end(), '\t') == std::count(lines[0].begin(), lines[0].end(), '\t'));
    CHECK_FALSE(loop.times.writeRows(dir / "no-such-folder" / "rows.tsv", why));
    CHECK_FALSE(why.empty());
}

TEST_CASE("frame times: the options", "[shell][frametimes]")
{
    const auto parse = [](std::vector<std::string> args, tee::app::Options& o, std::string& why) {
        args.insert(args.begin(), "TheEngineEngine");
        std::vector<char*> argv;
        for (std::string& a : args)
            argv.push_back(a.data());
        return tee::app::parseOptions(static_cast<int>(argv.size()), argv.data(), o, why);
    };
    std::string why;
    {
        tee::app::Options o;
        REQUIRE(parse({}, o, why));
        CHECK_FALSE(o.frameTimes);
    }
    {
        tee::app::Options o;
        REQUIRE(parse({ "--frame-rows", "rows.tsv" }, o, why));
        CHECK(o.frameTimes);
        CHECK(o.frameRows == "rows.tsv");
    }
    {
        tee::app::Options o;
        CHECK_FALSE(parse({ "--frame-times", "--seconds", "1" }, o, why));
        CHECK(why.find("--seconds") != std::string::npos);
    }
}
