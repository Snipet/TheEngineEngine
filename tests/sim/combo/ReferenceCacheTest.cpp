// tests/sim/combo/ReferenceCacheTest.cpp: the reference sets kept across one job's processes (Combo.cpp, the lead's
// ruling of 27 Nov 03:44) are never read where any part of their key differs, and a partial or foreign file is a miss.
// The other half of the proof, that a kept set reads the nightly's figures to the digit, is the nightly itself run with
// TEE_COMBO_REFERENCES=off and with the cache (the commit says what was compared).
#include "Combo.h"

#include <catch2/catch_test_macros.hpp>

#include <chrono>
#include "FileClockText.h"
#include <filesystem>
#include <fstream>
#include <map>
#include <iterator>
#include <cstdlib>
#include <random>
#include <set>
#include <string>
#include <vector>
#if !defined(_WIN32)
#include <sys/wait.h>
#include <unistd.h>
#endif

using namespace combo;

TEST_CASE("the kept reference sets: a key per build, scenario and copies; a changed tree, file or value is a miss", "[fast][fast-1][combo]")
{
    // a key for each part that decides a set: none shared (on a platform without an executable to key on there are
    // no keys at all, and every set is played)
    const std::string a = referenceKey("v8", Kind::Tour, true);
    if (a.empty())
        SKIP("no kept sets on this platform (no executable to key on) or TEE_COMBO_REFERENCES=off");
    const std::set<std::string> keys{a,
                                     referenceKey("v8", Kind::Tour, false),
                                     referenceKey("v8", Kind::Pull, true),
                                     referenceKey("small-four", Kind::Tour, true),
                                     referenceKey("v8 ", Kind::Tour, true)};
    CHECK(keys.size() == 5);
    CHECK(referenceKey("v8", Kind::Tour, true) == a);   // the same parts, the same key

    // a tree's hash moves with any byte, any name and any added file
    const auto dir = std::filesystem::temp_directory_path() / ("tee-refcache-test-" + std::to_string(std::random_device{}()));
    std::filesystem::create_directories(dir / "sub");
    std::ofstream(dir / "a.fm") << "float x = 1.0f;\n";
    std::ofstream(dir / "sub" / "b.fm") << "int y = 2;\n";
    const auto h0 = referenceTreeHash(dir);
    CHECK(h0 != 0);
    CHECK(referenceTreeHash(dir) == h0);
    std::ofstream(dir / "sub" / "b.fm") << "int y = 3;\n";
    const auto h1 = referenceTreeHash(dir);
    CHECK(h1 != h0);
    std::filesystem::rename(dir / "sub" / "b.fm", dir / "sub" / "c.fm");
    CHECK(referenceTreeHash(dir) != h1);
    std::ofstream(dir / "d.fm") << "";
    CHECK(referenceTreeHash(dir) != h1);
    std::filesystem::remove_all(dir);
    CHECK(referenceTreeHash(dir) == 0);   // no tree: no key, so nothing kept

    // a set written is read back exactly (format 2, X-068: each copy's whole-run excess and its worst window per event
    // name, names with spaces and dashes as the judge's are); a partial, foreign, older or unknown file is a miss
    const std::string key = "test-" + std::to_string(std::random_device{}());
    const std::vector<double> excess{2.19, 2.2632323232, 0.1 + 0.2, 2.84, 1.97};
    std::vector<std::map<std::string, double>> events(excess.size());
    for (std::size_t i = 0; i < events.size(); ++i)
        events[i] = {{"start", 1.0 + 0.1 * static_cast<double>(i)}, {"shift 1-2", 1.0 / 3.0}, {"the rest", 0.1 + 0.2},
                     {"limiter", 2.5 * static_cast<double>(i)}};
    events[2].erase("limiter");   // a copy without an event the others have
    keepReference(key, 11.6, excess, events);
    double step = 0.0;
    std::vector<double> back;
    std::vector<std::map<std::string, double>> backEvents;
    REQUIRE(readKeptReference(key, step, back, backEvents));
    CHECK(step == 11.6);
    CHECK(back == excess);         // to the bit
    CHECK(backEvents == events);   // every name and figure, to the bit
    CHECK_FALSE(readKeptReference(key + "-other", step, back, backEvents));
    const auto file = referenceDirectory() / (key + ".ref");
    REQUIRE(std::filesystem::exists(file));
    std::string whole;
    {
        std::ifstream in(file);
        whole.assign((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    }
    // cut short (a writer stopped mid-file: the rename makes this impossible, the reader holds to it anyway)
    std::ofstream(file) << whole.substr(0, whole.size() / 2);
    CHECK_FALSE(readKeptReference(key, step, back, backEvents));
    // another format's tag, and the format before X-068's (its whole-run figures alone: no per-event bound in it)
    std::ofstream(file) << "tee-combo-reference-0 1 0x1p+0 0x1p+0 0 end\n";
    CHECK_FALSE(readKeptReference(key, step, back, backEvents));
    std::ofstream(file) << "tee-combo-reference-1 1 0x1p+0 0x1p+0 end\n";
    CHECK_FALSE(readKeptReference(key, step, back, backEvents));
    // no end mark
    std::ofstream(file) << whole.substr(0, whole.rfind("end"));
    CHECK_FALSE(readKeptReference(key, step, back, backEvents));
    // a name's length that runs past it
    std::ofstream(file) << "tee-combo-reference-2 1 0x1p+0\n0x1p+0 1 99 start 0x1p+0 end\n";
    CHECK_FALSE(readKeptReference(key, step, back, backEvents));
    std::filesystem::remove(file);
    CHECK_FALSE(readKeptReference(key, step, back, backEvents));
}

TEST_CASE("the reference lock: a killed holder's is cleared at once, an untouched one after its age, and a folder that "
          "takes no lock is drawn in, never waited on",
          "[fast][fast-1][combo]")
{
#if defined(_WIN32)
    SKIP("no holder is told on Windows, and no set is kept there (referenceKey)");
#else
    using namespace std::chrono_literals;
    const auto dir = std::filesystem::temp_directory_path() / ("tee-reflock-test-" + std::to_string(std::random_device{}()));
    std::filesystem::create_directories(dir);
    const auto lock = dir / "set.lock";
    std::string boot;
    std::ifstream("/proc/sys/kernel/random/boot_id") >> boot;
    const auto write = [&](long long pid, const std::string& b) { std::ofstream(lock) << pid << " " << b << "\n"; };
    const auto timed = [&](const std::function<bool()>& keptNow, std::chrono::seconds stale, ReferenceLock& got) {
        const auto t0 = std::chrono::steady_clock::now();
        got = takeReferenceLock(lock, keptNow, stale, 20ms);
        return std::chrono::steady_clock::now() - t0;
    };
    int asked = 0;
    const auto never = [&] {
        ++asked;
        return false;
    };
    ReferenceLock got{};

    // a lock left by a killed process (CI's timeout, a cancelled job): the next run takes it at once, no age waited
    const pid_t child = ::fork();
    REQUIRE(child >= 0);
    if (child == 0)
        ::_exit(0);
    REQUIRE(::waitpid(child, nullptr, 0) == child);
    write(child, boot);
    CHECK(referenceLockHolderGone(lock));
    CHECK(timed(never, 15min, got) < 1s);
    CHECK(got == ReferenceLock::Held);
    long long mine = 0;
    std::ifstream(lock) >> mine;
    CHECK(mine == static_cast<long long>(::getpid()));   // the lock now names its holder
    std::filesystem::remove(lock);

    // one made on another machine or before this boot (a folder restored from a cache) is gone, whatever its pid
    if (!boot.empty())
    {
        write(static_cast<long long>(::getpid()), "another-boot");
        CHECK(referenceLockHolderGone(lock));
        std::filesystem::remove(lock);
    }

    // a live holder is waited for until the set is kept, however long it draws (it touches the lock after each copy)
    write(static_cast<long long>(::getpid()), boot);
    CHECK_FALSE(referenceLockHolderGone(lock));
    int left = 3;
    CHECK(timed([&] { return --left < 0; }, 15min, got) >= 60ms);   // three waits of 20 ms, then kept
    CHECK(got == ReferenceLock::Kept);
    CHECK(std::filesystem::exists(lock));   // a waiter never takes a live holder's lock away

    // one untouched for longer than its age (a holder that cannot be told: a pid used again) is cleared; younger is not
    std::filesystem::last_write_time(lock, std::filesystem::file_time_type::clock::now() - 16min);
    asked = 0;
    CHECK(timed(never, 15min, got) < 1s);
    CHECK(got == ReferenceLock::Held);
    CHECK(asked == 1);
    std::filesystem::last_write_time(lock, std::filesystem::file_time_type::clock::now() - 14min);
    left = 1;
    CHECK(timed([&] { return --left < 0; }, 15min, got) >= 20ms);
    CHECK(got == ReferenceLock::Kept);
    touchReferenceLock(lock);   // the holder's mark: its age starts again
    CHECK(std::filesystem::file_time_type::clock::now() - std::filesystem::last_write_time(lock) < 1min);
    std::filesystem::remove(lock);

    // a folder that takes no lock: none (or a file in its place) is never waited on, and no lock is made
    for (const auto& at : {dir / "none" / "set.lock", dir / "a-file" / "set.lock"})
    {
        std::ofstream(dir / "a-file") << "x";
        asked = 0;
        const auto t0 = std::chrono::steady_clock::now();
        CHECK(takeReferenceLock(at, never, 15min, 20ms) == ReferenceLock::Unkept);
        CHECK(std::chrono::steady_clock::now() - t0 < 1s);
        CHECK(asked == 0);
        CHECK_FALSE(std::filesystem::exists(at));
    }
    std::filesystem::remove_all(dir);
#endif
}
