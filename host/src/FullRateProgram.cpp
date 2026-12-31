// host/src/FullRateProgram.cpp: see the header.
#include "tee/FullRateProgram.h"

#include "tee/PathText.h"
#include "tee/ThreadPriority.h"

#include <atomic>
#include <cstdlib>
#include <map>
#include <thread>
#include <tuple>
#include <utility>
#include <vector>

namespace tee
{
    struct FullRateProgram::Made
    {
    };

    namespace
    {
        std::atomic<int> compilesStarted_{0};

        // The program asked of, less its rate: what makes two askers' full-rate programs one (a Full program and its
        // Economy twin among them)
        using Key = std::tuple<std::uint64_t, std::string, std::string, std::string, int, bool>;

        Key keyOf(const Sim& sim)
        {
            const Sim::Options& o = sim.options();
            return {sim.bakeHash(), pathText(sim.directory()), o.entry, o.module, o.optimisation, o.checks};
        }

        Sim::Options fullRateOptions(const Sim& sim)
        {
            Sim::Options o = sim.options();
            for (auto it = o.defines.begin(); it != o.defines.end();)
                it = it->first.rfind(kEngineRateDefine, 0) == 0 ? o.defines.erase(it) : std::next(it);
            return o;
        }
    } // namespace

    // The process's register of the programs asked, and the threads compiling them. Never destroyed (the macOS rule,
    // docs/plan/01-rules.md: no static that owns a Program may be destroyed at exit): it owns no program. Each entry
    // is a weak reference (the program lives while someone holds it) and, while its compile runs, the object the
    // compile will fill (no program in it yet), so that a compile let go by its asker is still found by the next.
    // The compile's thread hands its program in under the lock; when no one holds the object then, the program is
    // freed on that thread, never by a static.
    struct FullRateCompiles
    {
        struct Entry
        {
            std::weak_ptr<FullRateProgram> program;
            std::shared_ptr<FullRateProgram> compiling;   // while its compile runs (it holds no program yet)
        };
        std::mutex mutex;
        std::map<Key, Entry> programs;
        struct Thread
        {
            std::thread thread;
            std::shared_ptr<std::atomic<bool>> ended;
        };
        std::vector<Thread> threads;

        // Made at the first ask, never deleted (see above). Its finishAll is registered with atexit then: a process
        // whose main did not call it still waits for its compiles, before any static made before that first ask (FMinus's
        // and LLVM's among them, the program asked of having been compiled already) is destroyed.
        static FullRateCompiles& the()
        {
            static FullRateCompiles* const compiles = [] {
                auto* made = new FullRateCompiles();
                std::atexit([] { FullRateCompiles::the().finishAll(); });
                return made;
            }();
            return *compiles;
        }

        // (under mutex) the ended threads joined, and entries no one holds forgotten
        void tidy()
        {
            for (auto it = threads.begin(); it != threads.end();)
                if (it->ended->load())
                {
                    it->thread.join();
                    it = threads.erase(it);
                }
                else
                    ++it;
            for (auto it = programs.begin(); it != programs.end();)
                it = it->second.program.expired() && !it->second.compiling ? programs.erase(it) : std::next(it);
        }

        std::shared_ptr<FullRateProgram> of(const std::shared_ptr<Sim>& sim, bool lowered)
        {
            const Key key = keyOf(*sim);
            const std::lock_guard<std::mutex> lock(mutex);
            tidy();
            Entry& entry = programs[key];
            if (auto found = entry.program.lock())
                return found;
            auto made = std::make_shared<FullRateProgram>(FullRateProgram::Made{});
            entry.program = made;
            if (!sim->rateDefined())   // its own full-rate program: ready at once, and found by its Economy twin
            {
                made->finish(sim, std::string());
                return made;
            }
            if (sim->directory().empty())
            {
                made->finish(nullptr, "the program was compiled from memory, not from a directory");
                return made;
            }
            entry.compiling = made;
            ++compilesStarted_;
            auto ended = std::make_shared<std::atomic<bool>>(false);
            // (the thread holds copies of the directory and the options, never the Sim asked of nor the object)
            std::thread compile([this, key, ended, lowered, directory = sim->directory(), o = fullRateOptions(*sim)] {
                if (lowered)   // below our audio and frame (ThreadPriority.h): the first asker's policy
                    lowerThisThread(Background::Compile);
                std::string error;
                std::shared_ptr<Sim> full = Sim::compile(directory, o, error);
                std::shared_ptr<FullRateProgram> into;
                {
                    const std::lock_guard<std::mutex> handIn(mutex);
                    if (auto it = programs.find(key); it != programs.end())
                        into = std::move(it->second.compiling);
                }
                // Finished whoever holds it: every object made for a compile is finished, once, by its compile's
                // thread (an of() that finds it between the hand-in and the finish waits the microseconds between,
                // never for good: VER's, 24 Dec). When no one else holds it, it and its program are freed here, on
                // this thread, as `into` goes.
                if (into)
                    into->finish(std::move(full), std::move(error));
                into.reset();
                full.reset();
                ended->store(true);
            });
            threads.push_back({std::move(compile), std::move(ended)});
            return made;
        }

        void finishAll()
        {
            std::vector<Thread> running;
            {
                const std::lock_guard<std::mutex> lock(mutex);
                running.swap(threads);
            }
            for (Thread& t : running)
                t.thread.join();
        }
    };

    FullRateProgram::FullRateProgram(const Made&) {}

    std::shared_ptr<FullRateProgram> FullRateProgram::of(const std::shared_ptr<Sim>& sim, bool lowered)
    {
        return FullRateCompiles::the().of(sim, lowered);
    }

    void FullRateProgram::finishAll()
    {
        FullRateCompiles::the().finishAll();
    }

    void FullRateProgram::finish(std::shared_ptr<Sim> program, std::string error)
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        program_ = std::move(program);
        error_ = program_ ? std::string() : std::move(error);
        done_ = true;
        ready_.notify_all();
    }

    bool FullRateProgram::ready() const
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        return done_;
    }

    bool FullRateProgram::waitFor(std::chrono::milliseconds most) const
    {
        std::unique_lock<std::mutex> lock(mutex_);
        return ready_.wait_for(lock, most, [this] { return done_; });
    }

    std::shared_ptr<Sim> FullRateProgram::program() const
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        return program_;
    }

    std::string FullRateProgram::error() const
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        return error_;
    }

    int FullRateProgram::compilesStarted() noexcept
    {
        return compilesStarted_.load();
    }
} // namespace tee
