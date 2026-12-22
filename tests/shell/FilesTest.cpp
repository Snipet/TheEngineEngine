// tests/shell/FilesTest.cpp: the PNG and WAV writers, the script reader and the command line.
#include "Options.h"
#include "Script.h"
#include "audio/Wav.h"
#include "files/Png.h"

#include <catch2/catch_test_macros.hpp>

#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>
#include <type_traits>
#include <vector>

using namespace tee;

namespace
{
    std::uint32_t be32(const std::uint8_t* p)
    {
        return (std::uint32_t{ p[0] } << 24) | (std::uint32_t{ p[1] } << 16) | (std::uint32_t{ p[2] } << 8) | p[3];
    }

    std::uint32_t le32(const std::uint8_t* p)
    {
        return (std::uint32_t{ p[3] } << 24) | (std::uint32_t{ p[2] } << 16) | (std::uint32_t{ p[1] } << 8) | p[0];
    }

    // CRC-32 a bit at a time: another way than the writer's table, so the two can disagree
    std::uint32_t crc(const std::uint8_t* p, std::size_t n)
    {
        std::uint32_t c = 0xffffffffu;
        for (std::size_t i = 0; i < n; ++i)
        {
            c ^= p[i];
            for (int k = 0; k < 8; ++k)
                c = (c >> 1) ^ (0xedb88320u & (0u - (c & 1u)));
        }
        return ~c;
    }

    std::vector<std::uint8_t> readFile(const std::filesystem::path& path)
    {
        std::ifstream in(path, std::ios::binary);
        return { std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>() };
    }

    std::filesystem::path outDir()
    {
        const std::filesystem::path dir = std::filesystem::path(TEE_SOURCE_DIR) / "out" / "shell";
        std::filesystem::create_directories(dir);
        return dir;
    }
}

TEST_CASE("shell: a PNG reads back as the picture that was written", "[shell][files]")
{
    // a picture large enough to need more than one stored block (65535 bytes each)
    const int w = 301, h = 97;
    std::vector<std::uint8_t> rgba(static_cast<std::size_t>(w) * h * 4);
    for (std::size_t i = 0; i < rgba.size(); ++i)
        rgba[i] = static_cast<std::uint8_t>((i * 2654435761u) >> 13);
    const std::vector<std::uint8_t> png = files::encodePng(rgba.data(), w, h);
    REQUIRE(png.size() > 8 + 25 + 12);
    static const std::uint8_t signature[8] = { 0x89, 'P', 'N', 'G', 0x0d, 0x0a, 0x1a, 0x0a };
    REQUIRE(std::memcmp(png.data(), signature, 8) == 0);

    // the chunks: each one's CRC, IHDR's fields, the IDAT's zlib stream
    std::size_t at = 8;
    std::vector<std::uint8_t> zlib;
    std::vector<std::string> types;
    while (at + 12 <= png.size())
    {
        const std::uint32_t length = be32(png.data() + at);
        REQUIRE(at + 12 + length <= png.size());
        const std::string type(reinterpret_cast<const char*>(png.data() + at + 4), 4);
        CHECK(crc(png.data() + at + 4, 4 + length) == be32(png.data() + at + 8 + length));
        if (type == "IHDR")
        {
            REQUIRE(length == 13);
            CHECK(be32(png.data() + at + 8) == static_cast<std::uint32_t>(w));
            CHECK(be32(png.data() + at + 12) == static_cast<std::uint32_t>(h));
            CHECK(png[at + 16] == 8);       // bits a channel
            CHECK(png[at + 17] == 6);       // RGBA
        }
        if (type == "IDAT")
            zlib.assign(png.begin() + static_cast<std::ptrdiff_t>(at + 8),
                        png.begin() + static_cast<std::ptrdiff_t>(at + 8 + length));
        types.push_back(type);
        at += 12 + length;
    }
    CHECK(at == png.size());
    REQUIRE(types == std::vector<std::string>{ "IHDR", "IDAT", "IEND" });

    // inflate the stored blocks and check the Adler-32
    REQUIRE(zlib.size() > 6);
    CHECK(((zlib[0] << 8) | zlib[1]) % 31 == 0);            // the zlib header's check
    CHECK((zlib[0] & 0x0f) == 8);                           // deflate
    std::vector<std::uint8_t> raw;
    std::size_t z = 2;
    bool last = false;
    while (!last)
    {
        REQUIRE(z + 5 <= zlib.size());
        last = (zlib[z] & 1) != 0;
        REQUIRE((zlib[z] & 6) == 0);                        // stored
        const unsigned len = zlib[z + 1] | (zlib[z + 2] << 8);
        const unsigned nlen = zlib[z + 3] | (zlib[z + 4] << 8);
        REQUIRE((len ^ nlen) == 0xffffu);
        REQUIRE(z + 5 + len + 4 <= zlib.size());
        raw.insert(raw.end(), zlib.begin() + static_cast<std::ptrdiff_t>(z + 5),
                   zlib.begin() + static_cast<std::ptrdiff_t>(z + 5 + len));
        z += 5 + len;
    }
    REQUIRE(z + 4 == zlib.size());
    std::uint32_t a = 1, b = 0;
    for (const std::uint8_t byte : raw)
    {
        a = (a + byte) % 65521u;
        b = (b + a) % 65521u;
    }
    CHECK(((b << 16) | a) == be32(zlib.data() + z));
    // the rows: a filter byte 0, then the pixels as given
    REQUIRE(raw.size() == static_cast<std::size_t>(h) * (static_cast<std::size_t>(w) * 4 + 1));
    bool same = true;
    for (int y = 0; y < h && same; ++y)
    {
        const std::size_t row = static_cast<std::size_t>(y) * (static_cast<std::size_t>(w) * 4 + 1);
        same = raw[row] == 0
               && std::memcmp(raw.data() + row + 1, rgba.data() + static_cast<std::size_t>(y) * w * 4,
                              static_cast<std::size_t>(w) * 4) == 0;
    }
    CHECK(same);

    CHECK(files::encodePng(rgba.data(), 0, 5).empty());
    std::string why;
    CHECK_FALSE(files::writePng((outDir() / "no-such-folder" / "x.png").string(), rgba.data(), w, h, why));
    CHECK_FALSE(why.empty());
    CHECK(files::writePng((outDir() / "test-noise.png").string(), rgba.data(), w, h, why));
    CHECK(readFile(outDir() / "test-noise.png") == png);

    // a name outside the ANSI code page ("Δέλτα Łukáš.png"): that file, written wide on Windows (RecorderTest.cpp's case
    // says what went wrong before and that only a Windows runner shows it); the words name it as it is
    STATIC_CHECK(std::is_same_v<decltype(&files::writePng),
                                bool (*)(const std::filesystem::path&, const std::uint8_t*, int, int, std::string&)>);
    const std::filesystem::path named(u8"\u0394\u03AD\u03BB\u03C4\u03B1 \u0141uk\u00E1\u0161.png");
    std::error_code ec;
    std::filesystem::remove(outDir() / named, ec);          // (an earlier run's must not answer for this one)
    CHECK(files::writePng(outDir() / named, rgba.data(), w, h, why));
    CHECK(readFile(outDir() / named) == png);
    CHECK_FALSE(files::writePng(outDir() / "no-such-folder" / named, rgba.data(), w, h, why));
    CHECK(why.find("\xCE\x94\xCE\xAD\xCE\xBB\xCF\x84\xCE\xB1 \xC5\x81uk\xC3\xA1\xC5\xA1.png") != std::string::npos);
}

TEST_CASE("shell: a WAV file's header says what was written", "[shell][files]")
{
    const std::filesystem::path path = outDir() / "test-ramp.wav";
    std::vector<float> l(1000), r(1000);
    for (std::size_t i = 0; i < l.size(); ++i)
    {
        l[i] = static_cast<float>(i) / 1000.0f;
        r[i] = -l[i];
    }
    {
        audio::WavWriter wav;
        std::string why;
        REQUIRE(wav.open(path.string(), 44100, why));
        CHECK(wav.write(l.data(), r.data(), 600));
        CHECK(wav.write(l.data() + 600, r.data() + 600, 400));
        CHECK(wav.frames() == 1000);
        CHECK(wav.close());
    }
    const std::vector<std::uint8_t> f = readFile(path);
    REQUIRE(f.size() == 58 + 1000 * 8);
    CHECK(std::memcmp(f.data(), "RIFF", 4) == 0);
    CHECK(le32(f.data() + 4) == f.size() - 8);
    CHECK(std::memcmp(f.data() + 8, "WAVEfmt ", 8) == 0);
    CHECK((f[20] | (f[21] << 8)) == 3);                     // floats
    CHECK((f[22] | (f[23] << 8)) == 2);                     // stereo
    CHECK(le32(f.data() + 24) == 44100);
    CHECK((f[34] | (f[35] << 8)) == 32);
    CHECK(std::memcmp(f.data() + 38, "fact", 4) == 0);
    CHECK(le32(f.data() + 46) == 1000);
    CHECK(std::memcmp(f.data() + 50, "data", 4) == 0);
    CHECK(le32(f.data() + 54) == 8000);
    float sample = 0.0f;
    std::memcpy(&sample, f.data() + 58 + 8 * 500, 4);
    CHECK(sample == l[500]);
    std::memcpy(&sample, f.data() + 58 + 8 * 500 + 4, 4);
    CHECK(sample == r[500]);

    audio::WavWriter none;
    std::string why;
    CHECK_FALSE(none.open((outDir() / "no-such-folder" / "x.wav").string(), 48000, why));
    CHECK_FALSE(why.empty());
}

TEST_CASE("shell: a script is read by time, and a line that is none is refused with its number", "[shell][app]")
{
    app::Script s;
    std::string why;
    REQUIRE(app::parseScript("# a comment\n"
                             "2.0 key w up\n"
                             "0.5 key w down   # the throttle\n"
                             "1.0 tap e 0.3\n"
                             "1.1 set size 6.2\n"
                             "1.2 pointer click 40 300\n"
                             "1.3 wheel 40 300 -1\n"
                             "1.4 shot out/a.png\n"
                             "1.5 expect engine.state == 2\n"
                             "1.6 expect param size >= 6\n"
                             "3.0 end\n"
                             "\n# (a comment after the end is no line)\n",
                             s, why));
    CHECK(s.end == 3.0);
    REQUIRE(s.events.size() == 11);
    CHECK(s.events[0].time == 0.5);
    CHECK(s.events[0].kind == app::ScriptEvent::Kind::key);
    CHECK(s.events[0].name == "w");
    CHECK(s.events[0].a == 1.0);
    CHECK(s.events[1].time == 1.0);                         // the tap's down
    CHECK(s.events[3].time == 1.2);
    CHECK(s.events[2].kind == app::ScriptEvent::Kind::set);
    CHECK(s.events[2].a == 6.2);
    CHECK(s.events[4].time == 1.3);                         // the tap's up, 0.3 s after its down, in its place
    CHECK(s.events[4].kind == app::ScriptEvent::Kind::key);
    CHECK(s.events[4].a == 0.0);
    CHECK(s.events[8].name == "param size");
    CHECK(s.events[8].op == ">=");
    CHECK(s.events.back().kind == app::ScriptEvent::Kind::end);

    // a drop on the window, and with no window (`drop app`)
    REQUIRE(app::parseScript("0.5 drop out/a.json\n0.6 drop app out/b.json\n", s, why));
    REQUIRE(s.events.size() == 2);
    CHECK((s.events[0].kind == app::ScriptEvent::Kind::drop && s.events[0].files == std::vector<std::string>{ "out/a.json" }
           && s.events[0].a == 0.0));
    CHECK((s.events[1].kind == app::ScriptEvent::Kind::drop && s.events[1].files == std::vector<std::string>{ "out/b.json" }
           && s.events[1].a == 1.0));
    // several files on one line are one drop, on the window or with none
    REQUIRE(app::parseScript("0.5 drop out/a.json b.txt\n0.5 drop app c.txt out/d.json e.txt\n", s, why));
    REQUIRE(s.events.size() == 2);
    CHECK((s.events[0].files == std::vector<std::string>{ "out/a.json", "b.txt" } && s.events[0].a == 0.0));
    CHECK((s.events[1].files == std::vector<std::string>{ "c.txt", "out/d.json", "e.txt" } && s.events[1].a == 1.0));
    CHECK_FALSE(app::parseScript("0.5 drop app\n", s, why));
    // a name with a space is one word in quotes, for every verb that takes a file; a # inside them is the name's
    REQUIRE(app::parseScript("0.5 drop \"my build #2.json\" b.txt # said\n0.6 open \"a b.json\"\r\n0.7 drop app \"c d.json\"#x\n",
                             s, why));
    REQUIRE(s.events.size() == 3);
    CHECK(s.events[0].files == std::vector<std::string>{ "my build #2.json", "b.txt" });
    CHECK(s.events[1].name == "a b.json");
    CHECK((s.events[2].files == std::vector<std::string>{ "c d.json" } && s.events[2].a == 1.0));
    CHECK_FALSE(app::parseScript("0.5 key w down\n0.6 drop \"my build.json\n", s, why));
    CHECK(why.find("line 2") != std::string::npos);
    CHECK_FALSE(app::parseScript("0.6 drop \"my\"build.json\n", s, why));
    CHECK_FALSE(app::parseScript("0.5 drop\n", s, why));
    CHECK_FALSE(app::parseScript("0.5 drop window out/a.json\n", s, why));
    CHECK_FALSE(app::parseScript("0.5 key w down\n1.0 dance\n", s, why));
    CHECK(why.find("line 2") != std::string::npos);
    CHECK_FALSE(app::parseScript("soon key w down\n", s, why));
    CHECK_FALSE(app::parseScript("1 expect rpm ~ 3\n", s, why));

    // a key no board has, a windowkey past f12: refused with the line's number, before any run
    for (const char* line : { "key retrun down", "tap ee", "tap ee 0.3", "windowkey f13", "windowkey f0", "windowkey f1.5",
                              "windowkey f", "windowkey 11" })
    {
        INFO(line);
        why.clear();
        CHECK_FALSE(app::parseScript(std::string("0.5 tap e\n0.6 ") + line + "\n", s, why));
        CHECK(why.find("line 2") != std::string::npos);
    }
    REQUIRE(app::parseScript("0.5 windowkey F12\n", s, why));
    CHECK(s.events[0].a == 12.0);

    // a line after the end is refused, with its number (it was dropped in silence)
    CHECK_FALSE(app::parseScript("0.5 end\n0.8 expect rpm >= 0\n", s, why));
    CHECK(why.find("line 2") != std::string::npos);

    // how much of it a run has done: a tap is one line of two events, a check read is one to make, the end is no line
    REQUIRE(app::parseScript("0.1 tap e 0.3\n0.2 expect rpm > 0\n0.5 await rpm > 0 within 1\n0.6 print\n0.7 end\n", s, why));
    REQUIRE(s.events.size() == 6);
    app::ScriptCount c = app::countScript(s, 0);
    CHECK((c.lines == 4 && c.linesRun == 0 && c.checks == 2));
    CHECK(c.unrun == std::vector<int>{ 1, 2, 3, 4 });
    c = app::countScript(s, 2);                             // the tap's down and the expect: its up is still to come
    CHECK((c.linesRun == 1 && c.unrun == std::vector<int>{ 1, 3, 4 }));
    c = app::countScript(s, 5);
    CHECK((c.linesRun == 4 && c.unrun.empty()));            // all but the end
    CHECK(app::sayScriptDone(s, 5, 2) == 0);
    CHECK(app::sayScriptDone(s, 4, 2) == 1);                // the print never run
    CHECK(app::sayScriptDone(s, 6, 1) == 1);                // every line read, a check not made

    const app::Script d = app::defaultScript(10.0);
    CHECK(d.end == 10.0);
    CHECK(d.events.size() == 6);
}

TEST_CASE("shell: a script's await waits for a state with a bound, and its clock stands meanwhile", "[shell][app]")
{
    app::Script s;
    std::string why;
    REQUIRE(app::parseScript("1.0 await valve.stage == 1 within 3\n"
                             "1.0 await sent valve.stages == 0 within 0.5\n"
                             "2.0 set valve.stages 1\n",
                             s, why));
    REQUIRE(s.events.size() == 3);
    CHECK(s.events[0].kind == app::ScriptEvent::Kind::await);
    CHECK(s.events[0].name == "valve.stage");
    CHECK(s.events[0].op == "==");
    CHECK(s.events[0].a == 1.0);
    CHECK(s.events[0].b == 3.0);
    CHECK(s.events[1].name == "sent valve.stages");
    CHECK(s.events[1].b == 0.5);
    CHECK_FALSE(app::parseScript("1 await rpm > 3 within 0\n", s, why));     // a bound above 0
    CHECK_FALSE(app::parseScript("1 await rpm > 3\n", s, why));              // and always one
    CHECK_FALSE(app::parseScript("1 await rpm > 3 in 2\n", s, why));

    app::ScriptEvent e;
    REQUIRE(app::parseScript("1.0 await rpm > 3000 within 2\n", s, why));
    e = s.events[0];
    app::ScriptClock clock;
    CHECK(clock.time(1.0) == 1.0);
    clock.wait(e, 1.0);
    CHECK(clock.time(1.7) == 1.0);                                          // it stands
    CHECK(clock.read(1.7, true, 2500.0) == app::ScriptClock::Read::waiting);
    CHECK(clock.read(2.5, true, 3100.0) == app::ScriptClock::Read::held);   // held: 1.5 s stood
    CHECK(clock.awaiting == nullptr);
    CHECK(clock.time(3.0) == 1.5);
    clock.wait(e, 3.0);
    CHECK(clock.read(4.75, true, 2500.0) == app::ScriptClock::Read::waiting);
    CHECK(clock.read(5.25, false, 3100.0) == app::ScriptClock::Read::missed); // unknown is not held; 2 s passed
    CHECK(clock.time(5.25) == 1.5);
}

TEST_CASE("shell: the command line", "[shell][app]")
{
    const auto parse = [](std::vector<std::string> words, app::Options& o, std::string& why) {
        std::vector<char*> argv;
        static std::string program = "tee";
        argv.push_back(program.data());
        for (std::string& w : words)
            argv.push_back(w.data());
        return app::parseOptions(static_cast<int>(argv.size()), argv.data(), o, why);
    };
    app::Options o;
    std::string why;
    REQUIRE(parse({ "--seconds", "2.5", "--wav", "a.wav", "--frames", "300", "--shot", "a.png", "--preset", "v8", "--set",
                    "size=6.2", "--set", "drive=0", "--engine", "tone", "--rate", "44100", "--block", "64", "--info" },
                  o, why));
    CHECK(o.seconds == 2.5);
    CHECK(o.wav == "a.wav");
    CHECK(o.frames == 300);
    CHECK(o.shot == "a.png");
    CHECK(o.preset == "v8");
    REQUIRE(o.sets.size() == 2);
    CHECK(o.sets[0].first == "size");
    CHECK(o.sets[0].second == 6.2);
    CHECK(o.engine == "tone");
    CHECK(o.rate == 44100);
    CHECK(o.block == 64);
    CHECK(o.info);

    app::Options bad;
    CHECK_FALSE(parse({ "--frames" }, bad, why));
    CHECK_FALSE(parse({ "--frames", "many" }, bad, why));
    CHECK_FALSE(parse({ "--set", "size" }, bad, why));
    CHECK_FALSE(parse({ "--engine", "v12" }, bad, why));
    CHECK_FALSE(parse({ "--loud" }, bad, why));
    CHECK(why.find("--loud") != std::string::npos);
    CHECK_FALSE(app::usage("tee").empty());

    // UI-P1's switch: --pilot ID, repeatable, none by default (the frame as it was); a --pilot with no id is refused
    CHECK(o.pilots.empty());
    app::Options pilots;
    REQUIRE(parse({ "--pilot", "garage", "--pilot", "engine" }, pilots, why));
    CHECK(pilots.pilots == std::vector<std::string>{ "garage", "engine" });
    CHECK_FALSE(parse({ "--pilot" }, bad, why));
    CHECK(app::usage("tee").find("--pilot ID") != std::string::npos);
}

TEST_CASE("shell: a bare path is the build to open, and options that would do nothing are refused", "[shell][app]")
{
    const auto parse = [](std::vector<std::string> words, std::string& why) {
        std::vector<char*> argv;
        static std::string program = "tee";
        argv.push_back(program.data());
        for (std::string& w : words)
            argv.push_back(w.data());
        app::Options o;
        const bool ok = app::parseOptions(static_cast<int>(argv.size()), argv.data(), o, why);
        return std::make_pair(ok, o);
    };
    std::string why;
    // one bare path ("Open With" gives one), among the options, as given (UTF-8 bytes kept)
    auto [ok, o] = parse({ "--frames", "10", "C:/Users/Jos\xc3\xa9/v8.json", "--no-audio" }, why);
    REQUIRE(ok);
    CHECK(o.open == "C:/Users/Jos\xc3\xa9/v8.json");
    CHECK(o.frames == 10);
    CHECK(parse({}, why).second.open.empty());
    // a second is refused, naming both
    CHECK_FALSE(parse({ "a.json", "b.json" }, why).first);
    CHECK(why == "one build file at a time: 'a.json' and 'b.json' were given");
    // a bare path beside an option that names the build, or with no window
    CHECK_FALSE(parse({ "a.json", "--preset", "v8" }, why).first);
    CHECK(why.find("--preset both name the build") != std::string::npos);
    CHECK_FALSE(parse({ "--reference", "a.json" }, why).first);
    CHECK(why.find("--reference both name the build") != std::string::npos);
    CHECK_FALSE(parse({ "a.json", "--seconds", "2" }, why).first);
    CHECK(why.find("--seconds renders with no window") != std::string::npos);
    // an option alone still reads as one
    CHECK_FALSE(parse({ "-x" }, why).first);
    CHECK(why.find("no option '-x'") != std::string::npos);

    // options that do nothing without another, refused
    CHECK_FALSE(parse({ "--detached-shot", "d.png" }, why).first);
    CHECK(why.find("--detached-shot") != std::string::npos);
    CHECK(parse({ "--detach", "scope", "--detached-shot", "d.png" }, why).first);
    CHECK_FALSE(parse({ "--info", "--screenshot", "s.png" }, why).first);
    CHECK(why.find("--screenshot would write nothing") != std::string::npos);
    CHECK(parse({ "--info" }, why).first);
    CHECK(parse({ "--screenshot", "s.png" }, why).first);
    CHECK_FALSE(parse({ "--resize-quick" }, why).first);
    CHECK(why.find("--resize-quick") != std::string::npos);
    CHECK(parse({ "--resize-sweep", "out/r", "--resize-quick" }, why).first);
}

// --workspace all's pictures (app/Offline.cpp): the name stays a path. Before, it went through path::string(), which
// throws on this one where the code page is not UTF-8 (a Windows runner's to show).
TEST_CASE("app: each workspace's picture is named after --shot's, whatever its letters", "[shell][app]")
{
    namespace fs = std::filesystem;
    const fs::path dir(u8"out/Jos\u00E9");
    CHECK(app::workspacePicture(dir / fs::path(u8"\u0394\u03AD\u03BB\u03C4\u03B1.png"), "garage")
          == dir / fs::path(u8"\u0394\u03AD\u03BB\u03C4\u03B1-garage.png"));
    CHECK(app::workspacePicture("frame.png", "dyno") == fs::path("frame-dyno.png"));
}
