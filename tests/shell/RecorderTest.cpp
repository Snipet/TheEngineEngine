// tests/shell/RecorderTest.cpp: the recorder (shell/audio/Recorder.h): what an audio thread plays through a
// RecordingSource is in the file, sample for sample, and a ring that is full drops and counts, never waits.
#include "audio/Recorder.h"
#include "player/TonePlayer.h"

#include <catch2/catch_test_macros.hpp>

#include <atomic>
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

#if !defined(_WIN32)
 #include <csignal>
 #include <ctime>
 #include <sys/mman.h>
 #include <unistd.h>
#endif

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

// A block under way as the recording is stopped: held up for longer than stop() used to sleep (20 ms), it ended up at the
// head of the next recording (docs/handoffs/fp-stamps.md, row 11). stop() waits for it, and it is in its own file.
TEST_CASE("shell: a block begun before a recording stops is in that file, not in the next", "[shell][audio]")
{
    audio::Recorder recorder;
    const std::filesystem::path first = outFile("test-block-first.wav"), next = outFile("test-block-next.wav");
    std::string why;
    const std::vector<float> old(256, 0.5f), fresh(128, -0.25f);
    REQUIRE(recorder.start(first, 48000, why));
    recorder.push(old.data(), old.data(), 256);

    std::atomic<bool> stopped{ false };
    std::thread user;
    {
        audio::Recorder::Block block(recorder);           // the audio thread's, begun and not yet written
        user = std::thread([&] {
            recorder.stop();
            stopped = true;
        });
        while (recorder.recording())
            std::this_thread::yield();
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        CHECK_FALSE(stopped);
        block.write(old.data(), old.data(), 256);
    }
    user.join();
    CHECK(recorder.written() == 512);
    CHECK(samplesOf(first) == std::vector<float>(1024, 0.5f));

    {
        audio::Recorder::Block between(recorder);         // begun with no recording: of none, though one starts now
        REQUIRE(recorder.start(next, 48000, why));
        between.write(old.data(), old.data(), 256);
    }
    recorder.push(fresh.data(), fresh.data(), 128);
    CHECK(recorder.stop());
    CHECK(samplesOf(next) == std::vector<float>(256, -0.25f));
}

#if !defined(_WIN32)
// The same through push() itself, the audio thread's one call: its samples lie on a page that answers only when the case
// lets it, so the thread stands still inside its copy (VER-S's way, 24 Dec), with nothing in the recorder for it. Without
// the block that stop() waits for, stop() returns, and what push() was copying begins the next recording. (Windows has no
// such signal.)
namespace
{
    std::atomic<bool> gStalled{ false }, gAnswer{ false };
    void* gPage = nullptr;
    std::size_t gPageBytes = 0;

    // The page's fault, on the thread that reads it: held until gAnswer, then the page is there and the read goes on.
    void answerLate(int, siginfo_t* info, void*)
    {
        const char* at = static_cast<const char*>(info->si_addr);
        const char* page = static_cast<const char*>(gPage);
        if (at < page || at >= page + gPageBytes)
            _exit(99);                                      // (a fault that is not ours)
        gStalled.store(true);
        const timespec ms{ 0, 1000000 };
        while (!gAnswer.load())
            nanosleep(&ms, nullptr);
        mprotect(gPage, gPageBytes, PROT_READ | PROT_WRITE);
    }
}

TEST_CASE("shell: a push() held up across a stop ends in its own recording, not in the next", "[shell][audio]")
{
    gPageBytes = static_cast<std::size_t>(sysconf(_SC_PAGESIZE));
    gPage = mmap(nullptr, gPageBytes, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    REQUIRE(gPage != MAP_FAILED);
    auto* late = static_cast<float*>(gPage);
    for (int i = 0; i < 256; ++i)
        late[i] = 0.5f;
    gStalled = gAnswer = false;
    // (a page not to be read is SIGSEGV on Linux and may be SIGBUS on a Mac)
    struct sigaction ours{}, segv{}, bus{};
    ours.sa_sigaction = answerLate;
    ours.sa_flags = SA_SIGINFO;
    sigemptyset(&ours.sa_mask);
    sigaction(SIGSEGV, &ours, &segv);
    sigaction(SIGBUS, &ours, &bus);
    mprotect(gPage, gPageBytes, PROT_NONE);

    audio::Recorder recorder;
    const std::filesystem::path first = outFile("test-late-first.wav"), next = outFile("test-late-next.wav");
    std::string why, whyNext;
    const std::vector<float> fresh(128, -0.25f);
    const bool started = recorder.start(first, 48000, why);
    std::thread audio([&] { recorder.push(late, late, 256); });
    while (started && !gStalled)
        std::this_thread::yield();
    std::atomic<bool> stopped{ false };
    std::thread user([&] {
        recorder.stop();
        stopped = true;
    });
    for (int i = 0; i < 200 && !stopped; ++i)
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    const bool early = stopped;                             // it did not wait: the next begins with the push still in its copy
    bool startedNext = early && recorder.start(next, 48000, whyNext);
    gAnswer = true;
    audio.join();
    user.join();
    sigaction(SIGSEGV, &segv, nullptr);
    sigaction(SIGBUS, &bus, nullptr);
    munmap(gPage, gPageBytes);
    if (!early)
        startedNext = recorder.start(next, 48000, whyNext);
    recorder.push(fresh.data(), fresh.data(), 128);
    recorder.stop();

    REQUIRE(started);
    REQUIRE(startedNext);
    CHECK_FALSE(early);
    CHECK(samplesOf(first) == std::vector<float>(512, 0.5f));
    CHECK(samplesOf(next) == std::vector<float>(256, -0.25f));
}
#endif

// A recording's folder and file are paths down to the open. Before, they were narrow strings, by path::string() and
// std::fopen, both the ANSI code page on Windows: this Greek name throws there under code page 1252. That is this
// program's to show, on a Windows runner (it carries no app/windows/utf8.manifest). In the application no person met it:
// its folder comes from getenv (Presets::userDirectory), which has already lost what the code page does not hold. On
// Linux and macOS a narrow name is the file's own bytes: what keeps the rule there is the first two checks.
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
