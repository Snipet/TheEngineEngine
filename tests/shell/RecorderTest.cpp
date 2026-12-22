// tests/shell/RecorderTest.cpp: the recorder (shell/audio/Recorder.h): what an audio thread plays through a
// RecordingSource is in the file, sample for sample, and a ring that is full drops and counts, never waits.
#include "audio/Recorder.h"
#include "player/TonePlayer.h"

#include <catch2/catch_test_macros.hpp>

#include <chrono>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <thread>
#include <type_traits>
#include <vector>

using namespace tee;

namespace
{
    std::filesystem::path outFile(const char* name)
    {
        const std::filesystem::path dir = std::filesystem::path(TEE_SOURCE_DIR) / "out" / "shell";
        std::filesystem::create_directories(dir);
        return dir / name;
    }

    std::vector<float> samplesOf(const std::filesystem::path& path)
    {
        std::ifstream in(path, std::ios::binary);
        const std::vector<char> bytes{ std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>() };
        std::vector<float> samples(bytes.size() > 58 ? (bytes.size() - 58) / 4 : 0);
        if (!samples.empty())
            std::memcpy(samples.data(), bytes.data() + 58, samples.size() * 4);
        return samples;
    }
}

TEST_CASE("shell: the recorder writes what was played, sample for sample", "[shell][audio]")
{
    player::TonePlayer tone;
    tone.prepare(48000.0, 256);
    ControlsFrame frame;
    frame.ignition = 2;
    frame.throttle = 0.6f;
    tone.setControls(frame);

    audio::Recorder recorder;
    audio::RecordingSource tap(tone, recorder);
    const std::filesystem::path path = outFile("test-recorded.wav");
    std::string why;

    // before it starts nothing is kept
    std::vector<float> l(256), r(256);
    tap.process(l.data(), r.data(), 256);
    CHECK_FALSE(recorder.recording());

    REQUIRE(recorder.start(path.string(), 48000, why));
    CHECK(recorder.recording());
    // an "audio thread": 400 blocks of uneven sizes, a little apart, as a device's callbacks are
    std::vector<float> played;
    std::thread audio([&] {
        for (int b = 0; b < 400; ++b)
        {
            const int n = 64 + (b * 37) % 193;
            tap.process(l.data(), r.data(), n);
            for (int i = 0; i < n; ++i)
            {
                played.push_back(l[static_cast<std::size_t>(i)]);
                played.push_back(r[static_cast<std::size_t>(i)]);
            }
            if (b % 16 == 0)
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
    });
    audio.join();
    CHECK(recorder.stop());
    CHECK_FALSE(recorder.recording());
    CHECK(recorder.dropped() == 0);
    CHECK(recorder.written() == played.size() / 2);
    const std::vector<float> file = samplesOf(path);
    REQUIRE(file.size() == played.size());
    CHECK(file == played);
    bool heard = false;
    for (const float s : file)
        heard = heard || s != 0.0f;
    CHECK(heard);

    // after it stops nothing more is kept, and a second take starts a new file
    tap.process(l.data(), r.data(), 256);
    CHECK(recorder.written() == played.size() / 2);
    REQUIRE(recorder.start(path.string(), 48000, why));
    tap.process(l.data(), r.data(), 100);
    CHECK(recorder.stop());
    CHECK(samplesOf(path).size() == 200);

    CHECK_FALSE(recorder.start((outFile("no-such-folder") / "x.wav").string(), 48000, why));
    CHECK_FALSE(recorder.recording());
}

// The recordings go under the person's own folder, whose name may hold any letter. Before, the folder and the file were
// narrow strings made by path::string() and opened by std::fopen, both the ANSI code page on Windows: "\xCE\x94" (a
// Greek letter) throws there under code page 1252, and an accent the page does not hold names another folder. ONLY A
// WINDOWS RUNNER SHOWS THAT, and in this program: it carries no app/windows/utf8.manifest, as the application does (which
// makes the code page UTF-8 on Windows 10 1903 and later). On Linux and macOS a narrow name is the file's own bytes, so
// what keeps the rule there is the first two checks: a path goes in, and stays one down to the open.
TEST_CASE("shell: a recording in a folder named outside the ANSI code page is written there, and said as it is",
          "[shell][audio]")
{
    namespace fs = std::filesystem;
    STATIC_CHECK(std::is_same_v<decltype(&audio::Recorder::start),
                                bool (audio::Recorder::*)(const fs::path&, int, std::string&)>);
    STATIC_CHECK(std::is_same_v<decltype(&audio::WavWriter::open),
                                bool (audio::WavWriter::*)(const fs::path&, int, std::string&)>);

    const fs::path under = outFile("recorder-names");
    std::error_code ec;
    fs::remove_all(under, ec);
    for (const char8_t* name : { u8"\u0394\u03AD\u03BB\u03C4\u03B1", u8"Jos\u00E9 \u0141uk\u00E1\u0161" })   // "Δέλτα", "José Łukáš"
    {
        const fs::path folder = under / fs::path(name) / "recordings";
        fs::create_directories(folder);
        const fs::path file = folder / "recording 2026-01-02 030405.wav";
        audio::Recorder recorder;
        std::string why;
        REQUIRE(recorder.start(file, 48000, why));
        const std::vector<float> l(100, 0.25f), r(100, -0.25f);
        recorder.push(l.data(), r.data(), 100);
        CHECK(recorder.stop());
        CHECK(samplesOf(file).size() == 200);
        // that file and no other spelling of it
        CHECK(std::distance(fs::directory_iterator(folder), fs::directory_iterator()) == 1);

        // refused (no such folder): the words hold the name as it is, in UTF-8
        CHECK_FALSE(recorder.start(folder / "none" / "x.wav", 48000, why));
        const std::u8string text(name);
        CHECK(why.find(std::string(text.begin(), text.end())) != std::string::npos);
    }
    CHECK(std::distance(fs::directory_iterator(under), fs::directory_iterator()) == 2);
}
