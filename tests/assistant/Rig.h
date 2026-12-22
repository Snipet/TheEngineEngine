// tests/assistant/Rig.h: the application as tee-headless runs it, for the assistant's tests: the simulator playing (one
// compiled program for the whole executable: tests/shell/support/SharedSim.h), its document, the library (shipped:
// content/builds; the owner's: a folder of the case's own under out/assistant/), the inbox drained by the frame, at 60
// frames a second on a simulated clock; the owner scripted.
#pragma once

#include "files/BuildFiles.h"
#include "player/SimAdapter.h"
#include "support/SharedSim.h"
#include "tee/Build.h"
#include "tee/Fields.h"
#include "tee/SimHost.h"
#include "tee/assistant/Tools.h"

#include <catch2/catch_test_macros.hpp>

#include <atomic>
#include <chrono>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <functional>
#include <future>
#include <memory>
#include <optional>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

namespace tee::test
{
    using namespace tee::assistant;
    using nlohmann::json;
    namespace fs = std::filesystem;

    inline std::string readAll(const fs::path& p)
    {
        std::ifstream in(p, std::ios::binary);
        std::stringstream s;
        s << in.rdbuf();
        return s.str();
    }

    // The start key as B's Controls gives it (EngineHands), as a script: a press settles after `settle` looks at the
    // state (the frames), or never when the engine will not start. On the frame's thread only, as the real one.
    struct FakeKey
    {
        std::string now = "stopped";
        std::string target;              // where the press is taking it ("" when none)
        int settle = 3, polls = 0;
        bool starts = true;              // a start that cranks and never catches when false
        std::string refuse;              // press refused with these words when set
        bool owner = false;              // the owner presses the key during Claude's press
        std::function<void()> onPress;   // a test's hook, after a press is made
        std::uint64_t next = 1, down = 0;
        int presses = 0;
        std::vector<std::uint64_t> released;

        EngineHands hands()
        {
            EngineHands h;
            h.press = [this](bool start, std::string& why) -> std::uint64_t {
                // the real key's refusals, in its order (B's Controls::assistantPress)
                if (!refuse.empty())
                    why = refuse;
                else if (down != 0)
                    why = "Claude's press of the start key is still down";
                else if (now == "starting" || now == "stopping")
                    why = "already " + now;
                else if (start && now == "running")
                    why = "already running";
                else if (!start && now == "stopped")
                    why = "already stopped";
                if (!why.empty())
                    return 0;
                ++presses;
                down = next++;
                target = start ? "running" : "stopped";
                now = start ? "starting" : "stopping";   // a stop's hold on a turning engine is not a crank
                polls = 0;
                if (onPress)
                    onPress();
                return down;
            };
            h.release = [this](std::uint64_t t) {
                released.push_back(t);
                if (t == down)
                    down = 0;
            };
            h.outcome = [this](std::uint64_t t) -> std::string {
                if (owner && t == down)
                    return "taken";
                return target.empty() ? "done" : "pressing";
            };
            h.state = [this]() -> std::string {
                if (!target.empty() && ++polls >= settle && (starts || target == "stopped"))
                {
                    now = target;
                    target.clear();
                }
                return now;
            };
            h.rpm = [this]() { return now == "running" || now == "stopping" ? 812.4 : std::nan(""); };
            return h;
        }
    };

    // The application as tee-headless has it, without the window: the simulator playing, its document, the library
    // (shipped: content/builds; the owner's: a folder of this case's own), the inbox drained by the frame.
    struct Rig
    {
        static constexpr int kRate = 48000;
        static constexpr int kFrame = kRate / 60;

        std::unique_ptr<player::SimAdapter> sim;
        std::unique_ptr<files::BuildFile> file;
        std::unique_ptr<files::BuildLibrary> library;
        Inbox inbox;
        std::atomic<double> clock{0.0};         // the simulated clock: frames / 60 (atomic: a call's worker reads it too)
        long frames = 0;
        std::vector<float> left = std::vector<float>(kFrame), right = std::vector<float>(kFrame);
        fs::path user;
        // the owner, as a script: each question's answer (std::nullopt: never answered), and what to do before
        // answering, on the frame's thread
        std::vector<std::string> questions;
        std::vector<std::shared_ptr<const std::atomic<bool>>> withdrawals;   // each question's flag, as asked
        std::optional<bool> answer;
        std::function<void()> whileAsked;
        std::vector<std::shared_ptr<std::promise<bool>>> pending;
        std::unique_ptr<Tools> tools;
        std::vector<std::string> replies;       // every reply's text, for the "never a path" property
        std::atomic<bool> othersBusy{false};    // the app's own heavy work (the ribbon's curve, the bake), as a test sets it
        std::function<bool()> busyToo;          // and a real service's busy flag, when a case has one
        std::function<void(const char*)> fault; // Host::fault: a case makes it throw at a named point inside a job
        std::function<void(double)> jobGiven;   // Host::jobGiven, on the caller's thread: set before the call

        // `now`: the tools' real clock (Host::now); empty: this rig's simulated clock, which the frames step.
        // `engine`: the start key (a test's fake); empty, no engine.
        explicit Rig(const std::string& name, Limits limits = {}, std::function<double()> now = {}, EngineHands engine = {},
                     std::function<std::string()> waitingOn = {})
        {
            std::string errors;
            sim = test::sharedAdapter(errors);
            INFO(errors);
            REQUIRE(sim != nullptr);
            REQUIRE(sim->waitReady(120.0));
            sim->prepare(kRate, kFrame);
            file = std::make_unique<files::BuildFile>(sim->build());
            user = fs::path(TEE_SOURCE_DIR) / "out" / "assistant" / name;
            std::error_code ec;
            fs::remove_all(user, ec);
            fs::create_directories(user);
            library = std::make_unique<files::BuildLibrary>(fs::path(TEE_SOURCE_DIR) / "content" / "builds", user);
            Host host{inbox,
                      *file,
                      *library,
                      [this]() -> SimHost* { return sim->ready() ? &sim->host() : nullptr; },
                      [this]() { return sim->ready() ? sim->host().sim() : std::shared_ptr<Sim>(); },
                      now ? std::move(now) : std::function<double()>([this]() { return clock.load(); }),
                      [this](const std::string& q, std::shared_ptr<const std::atomic<bool>> withdrawn) {
                          questions.push_back(q);
                          withdrawals.push_back(std::move(withdrawn));
                          auto p = std::make_shared<std::promise<bool>>();
                          if (whileAsked)
                              whileAsked();
                          if (answer)
                              p->set_value(*answer);
                          pending.push_back(p);   // never answered: kept, so its future waits
                          return p->get_future();
                      },
                      limits,
                      [this]() { return othersBusy.load() || (busyToo && busyToo()); },
                      std::move(engine),
                      std::move(waitingOn),
                      [this](const char* where) {
                          if (fault)
                              fault(where);
                      },
                      [this](double seconds) {
                          if (jobGiven)
                              jobGiven(seconds);
                      }};
            tools = std::make_unique<Tools>(host);
            for (int i = 0; i < 6; ++i)
                frame();
        }

        ~Rig()
        {
            inbox.close();
        }

        // One frame: the inbox drained in beforeTick, the adapter's frame, the frame's audio.
        void frame()
        {
            inbox.drain();
            sim->frame();
            sim->process(left.data(), right.data(), kFrame);
            ++frames;
            clock = static_cast<double>(frames) / 60.0;
        }

        // Runs `work` on a worker while the frame runs here, until it is done.
        template <class F>
        auto whileFrames(F work)
        {
            auto f = std::async(std::launch::async, std::move(work));
            while (f.wait_for(std::chrono::milliseconds(0)) != std::future_status::ready)
            {
                frame();
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
            }
            return f.get();
        }

        Result call(const std::string& name, const json& args = json::object())
        {
            Result r = whileFrames([&] { return tools->call(name, args); });
            replies.push_back(r.text());
            return r;
        }

        // Every build list_builds gives, page after page; each page within three quarters of a result.
        std::vector<json> allBuilds()
        {
            std::vector<json> all;
            for (int page = 1;; ++page)
            {
                const Result r = call("list_builds", {{"page", page}});
                INFO(r.text().substr(0, 400));
                REQUIRE_FALSE(r.isError);
                CHECK(r.text().size() <= tools->limits().resultBytes * 3 / 4 + 200);
                for (const json& b : r.value["builds"])
                    all.push_back(b);
                if (!r.value.contains("pages") || page >= r.value["pages"].get<int>())
                    return all;
            }
        }

        Build& build() { return sim->build(); }

        // The first few Spec number fields a tool may set, with a range, at a value inside it that differs from the
        // stored one.
        std::vector<std::pair<const FieldInfo*, double>> settable(std::size_t n)
        {
            std::vector<std::pair<const FieldInfo*, double>> out;
            for (const FieldInfo& f : build().fields().all())
                if (f.block == "spec" && !f.hidden && f.kind == FieldKind::Number && f.hasRange() && *f.maximum > *f.minimum
                    && f.section >= 0 && f.path.rfind("spec.engine.", 0) == 0)
                {
                    const double now = build().get(f.path);
                    const double want = now < (*f.minimum + *f.maximum) / 2.0 ? *f.maximum : *f.minimum;
                    out.push_back({&f, want});
                    if (out.size() == n)
                        break;
                }
            return out;
        }
    };

    inline std::string shortPath(const FieldInfo& f)
    {
        return f.path.substr(5);
    }
}
