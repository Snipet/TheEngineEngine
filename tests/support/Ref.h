// tests/support/Ref.h: the reference, its presets and its scenarios, as the tests reach them (namespace tee::test).
#pragma once

#include "tee/Render.h"

#include <catch2/catch_test_macros.hpp>

#include <cstdint>
#include <filesystem>
#include <fstream>
#include <map>
#include <memory>
#include <mutex>
#include <sstream>
#include <stdexcept>
#include <string>
#include <system_error>
#include <vector>

namespace tee::test
{
    inline std::unique_ptr<RefPlayer> refPlayer(double rate = 48000.0, bool checks = false, int optimisation = 2)
    {
        RefPlayer::Options options;
        options.directory = TEE_SOURCE_SIM_DIR;
        options.sampleRate = rate;
        options.checks = checks;
        options.optimisation = optimisation;
        std::string errors;
        std::unique_ptr<RefPlayer> player = RefPlayer::create(options, errors);
        INFO(errors);
        REQUIRE(player != nullptr);
        return player;
    }

#ifdef TEE_REF_MENDED_DIR
    // The null test's reference: sim/ref copied into the build tree with its STATED DEPARTURES applied, each a unified
    // diff under tests/sim/ headed with what it is and why, applied in this order, each on the text the ones before it
    // left. sim/ref itself is never touched (docs/plan/01-rules.md rule 1). Every hunk must match its file exactly
    // once, or nothing is built and the test fails, naming the patch and the hunk. Made once a process.
    // TO ADD ONE: put its file in tests/sim/ (its header in the first one's form) and append its name here; no other
    // place names them.
    inline const std::vector<std::string>& refStatedPatches()
    {
        static const std::vector<std::string> list = {
            "ref-car-speed.patch",      // the car's speed and its wheels' doubles (card D, 24 Dec)
            "ref-exhaust-walls.patch",  // the exhaust's five walls doubles (HEAT, 25 Dec)
            "ref-starter-paddles.patch",    // the starter in gear on the paddles (card D, 31 Dec)
            "ref-reverse-paddles.patch",    // the paddles' reverse stays in past 5 km/h (card D, 31 Dec)
        };
        return list;
    }

    inline std::string applyUnifiedDiff(const std::string& diff, std::map<std::string, std::string>& files)
    {
        std::istringstream in(diff);
        std::string line, file;
        std::vector<std::string> oldBlock, newBlock;
        bool inHunk = false;
        auto split = [](const std::string& text) {
            std::vector<std::string> out;
            std::string cur;
            for (char c : text)
            {
                if (c == '\n')
                {
                    out.push_back(cur);
                    cur.clear();
                }
                else
                    cur += c;
            }
            out.push_back(cur);
            return out;
        };
        auto join = [](const std::vector<std::string>& lines) {
            std::string out;
            for (std::size_t i = 0; i < lines.size(); ++i)
                out += (i ? "\n" : "") + lines[i];
            return out;
        };
        auto flush = [&]() -> std::string {
            if (!inHunk)
                return {};
            inHunk = false;
            auto it = files.find(file);
            if (it == files.end())
                return "no file " + file + " for a hunk";
            std::vector<std::string> lines = split(it->second);
            int found = -1, count = 0;
            for (std::size_t i = 0; i + oldBlock.size() <= lines.size(); ++i)
            {
                bool same = true;
                for (std::size_t k = 0; k < oldBlock.size() && same; ++k)
                    same = lines[i + k] == oldBlock[k];
                if (same)
                {
                    found = int(i);
                    ++count;
                }
            }
            if (count != 1)
                return file + ": a hunk starting \"" + (oldBlock.empty() ? std::string() : oldBlock[0]) + "\" matches " +
                       std::to_string(count) + " times";
            lines.erase(lines.begin() + found, lines.begin() + found + long(oldBlock.size()));
            lines.insert(lines.begin() + found, newBlock.begin(), newBlock.end());
            it->second = join(lines);
            oldBlock.clear();
            newBlock.clear();
            return {};
        };
        while (std::getline(in, line))
        {
            if (line.rfind("--- ", 0) == 0 || line.rfind("+++ ", 0) == 0)
            {
                if (std::string e = flush(); !e.empty())
                    return e;
                if (line.rfind("+++ ", 0) == 0)
                    file = line.substr(line.rfind('/') + 1);
                continue;
            }
            if (line.rfind("@@", 0) == 0)
            {
                if (std::string e = flush(); !e.empty())
                    return e;
                inHunk = true;
                continue;
            }
            if (!inHunk || line.empty())
                continue;
            if (line[0] == ' ' || line[0] == '-')
                oldBlock.push_back(line.substr(1));
            if (line[0] == ' ' || line[0] == '+')
                newBlock.push_back(line.substr(1));
        }
        return flush();
    }

    // `files` as a directory under `to`, which no reader ever sees half written, however many processes and threads ask at
    // once (ctest -j starts several that want the null's reference): each writes a copy of its own, in the first numbered
    // directory it is the one to make (making one is the system's to do once, whoever asks), then gives it, whole, by one
    // rename, the name its content has. Another's that came first stands: it is the same. Where the rename is
    // refused and no other's stands (Windows, while a scanner holds a file of it open), the copy is used by its own name.
    // (Written in place, as it was, one read another's file cut short: "syntax error" in 5 of 80 runs, eight at a time.)
    inline std::filesystem::path stagedWhole(const std::filesystem::path& to, const std::map<std::string, std::string>& files)
    {
        namespace fs = std::filesystem;
        std::uint64_t key = 14695981039346656037ull;
        const auto take = [&key](const std::string& text) {
            for (const char c : text)
                key = (key ^ static_cast<unsigned char>(c)) * 1099511628211ull;
            key = (key ^ 0xffu) * 1099511628211ull;
        };
        for (const auto& [name, text] : files)
        {
            take(name);
            take(text);
        }
        const fs::path whole = to / std::to_string(key);
        std::error_code none;
        if (fs::exists(whole, none))
            return whole;
        fs::create_directories(to);
        fs::path own;
        std::error_code taken;
        for (int n = 0; own.empty() && n < 10000; ++n)
            if (const fs::path one = to / (std::to_string(key) + "-" + std::to_string(n)); fs::create_directory(one, taken))
                own = one;
        if (own.empty())
            throw std::runtime_error("could not make a directory of its own in " + to.string() + ": " + taken.message());
        for (const auto& [name, text] : files)
        {
            std::ofstream f(own / name, std::ios::binary | std::ios::trunc);
            f << text;
            f.close();
            if (!f)
                throw std::runtime_error("could not write " + (own / name).string());
        }
        std::error_code refused;
        fs::rename(own, whole, refused);
        if (!refused)
            return whole;
        if (!fs::exists(whole, none))
            return own;
        fs::remove_all(own, none);
        return whole;
    }

    inline std::filesystem::path refMendedDirectory()
    {
        static std::once_flag once;
        static std::string error;
        static std::filesystem::path made;
        std::call_once(once, [] {
            namespace fs = std::filesystem;
            const fs::path from = TEE_SOURCE_SIM_DIR, to = TEE_REF_MENDED_DIR;
            std::map<std::string, std::string> files;
            for (const auto& e : fs::directory_iterator(from))
                if (e.is_regular_file())
                {
                    std::ifstream f(e.path(), std::ios::binary);
                    std::ostringstream text;
                    text << f.rdbuf();
                    files[e.path().filename().string()] = text.str();
                }
            for (const std::string& name : refStatedPatches())
            {
                const fs::path path = fs::path(TEE_REF_PATCHES_DIR) / name;
                std::ifstream p(path, std::ios::binary);
                std::ostringstream diff;
                diff << p.rdbuf();
                if (diff.str().empty())
                {
                    error = "no patch at " + path.string();
                    return;
                }
                error = applyUnifiedDiff(diff.str(), files);
                if (!error.empty())
                {
                    error = name + ": " + error;
                    return;
                }
            }
            made = stagedWhole(to, files);
        });
        INFO("the null's reference (sim/ref with its stated departures, tests/sim/*.patch): " << error);
        REQUIRE(error.empty());
        return made;
    }

    inline std::unique_ptr<RefPlayer> refPlayerMended(double rate = 48000.0)
    {
        RefPlayer::Options options;
        options.directory = refMendedDirectory();
        options.sampleRate = rate;
        std::string errors;
        std::unique_ptr<RefPlayer> player = RefPlayer::create(options, errors);
        INFO(errors);
        REQUIRE(player != nullptr);
        return player;
    }
#endif

    inline Preset preset(const std::string& name)
    {
        Preset out;
        std::string error;
        const bool ok = loadPreset(std::filesystem::path(TEE_SOURCE_CONTENT_DIR) / "presets" / (name + ".json"), out, error);
        INFO(error);
        REQUIRE(ok);
        return out;
    }

    inline Scenario scenario(const std::string& name)
    {
        Scenario out;
        std::string error;
        const bool ok =
            loadScenario(std::filesystem::path(TEE_SOURCE_CONTENT_DIR) / "scenarios" / (name + ".json"), out, error);
        INFO(error);
        REQUIRE(ok);
        return out;
    }

    // A render that must succeed and must not have been stopped by a check.
    inline RenderResult rendered(RefPlayer& player, const Preset& p, const Scenario& s, int block = 512, double seconds = 0.0)
    {
        RenderOptions options;
        options.blockSize = block;
        options.seconds = seconds;
        RenderResult result;
        std::string error;
        const bool ok = render(player, p, s, options, result, error);
        INFO(error);
        REQUIRE(ok);
        INFO(result.stopReason);
        REQUIRE_FALSE(result.stopped);
        return result;
    }

    // The engine's state in a row of the panel's lamps: 0 off, 1 cranking, 2 running, 3 running down.
    inline int stateOf(float lamps) { return static_cast<int>(lamps) & 3; }
    inline bool limiterOf(float lamps) { return (static_cast<int>(lamps) & 4) != 0; }
} // namespace tee::test
