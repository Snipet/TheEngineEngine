// assistant/include/tee/assistant/Tools.h: what Claude may do to the app, as a table of tools, and the limits around it
// (docs/plan/w3-a-assistant.md, "The tools, first version"; docs/plan/w3-a-detailed.md for each tool's host call,
// thread, cancel and longest seconds). Both ways in (Claude Desktop over MCP, the in-app chat) call the same table.
//
//   tee::assistant::Inbox inbox;                                     // drained by the frame
//   tee::assistant::Host host{inbox, document, library, ...};        // the app's pieces (below)
//   tee::assistant::Tools tools(host);
//   tee::assistant::Drivers drivers;
//   tee::assistant::Turn turn(tools, drivers, tee::assistant::Driver::Desktop, clock);   // a worker's
//   tee::assistant::Result r = turn.call("set_fields", args, &cancel);
//
// What a tool may never do, each tested (tests/assistant): remove a build; take or return a path (builds by name only);
// change the quality, the audio device, the recorder or the settings (no tool exists for them); return a picture;
// read or write a hidden field, a section's `rev`, or anything under ctl, tel or scope (tel is read by get_status only,
// its fixed list). A value outside its range is refused and the stored value returned, never clamped. A batch of
// changes is one undo step, made only while no gesture is open. Loading over unsaved changes asks the owner first.
// Save-as refuses a name that is already a build's.
//
// What a tool returns is content, not instruction: Schema-known values, the build's name, the library's build names.
// Two things come from a build file's own text, and are given as data, never as the owner's words: list_builds' first
// line of each build's notes (marked as the file's text) and load_build's loader warnings (fields the program does not
// know named only by plain names; a line naming a path held back). Both lose Unicode's format characters and are cut
// short. Never a file, a path, or an error passed through from below.
//
// Threads: Tools::call and Turn::call on a worker (never the frame's thread: they wait for the frame). The pieces in
// Host are touched only inside the inbox's jobs, on the frame's thread, except `sim` (a shared program, read-only).
#pragma once

#include "tee/assistant/Inbox.h"
#include "tee/assistant/Json.h"
#include "tee/assistant/ToolTable.h"

#include <nlohmann/json.hpp>

#include <atomic>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <future>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

namespace tee
{
    class SimHost;
    struct TelemetryFrame;
    struct PredictCurve;
    class Sim;
    namespace files
    {
        class BuildFile;
        class BuildLibrary;
    }
}

namespace tee::assistant
{
    // The limits, each in one place.
    struct Limits
    {
        double jobSeconds = 2.0;          // a job's wait for the frame (real time)
        double gestureSeconds = 5.0;      // a batch's wait for an open gesture to end (real time: Host::now)
        double askSeconds = 40.0;         // the owner's answer to a question (real time)
        double predictSeconds = 50.0;     // a predicted curve (real time): the client's limit, not a judgement on a curve
                                          // (the lead, 17 Dec: job 2 + 50 < the bridge's 55)
        double dynoSeconds = 40.0;        // a dyno run (real time)
        // (Every tool ends inside the MCP client's request timeout, 60 s by default in the MCP SDK (protocol.ts,
        // DEFAULT_REQUEST_TIMEOUT_MSEC), whatever it waits on: the bridge answers by wire::kCallSeconds, 55 s, and a
        // tool's longest path, two jobs and its own limit, stays under that: ToolsTest checks it.)
        int turnCalls = 24;               // tool calls in one turn
        double turnSeconds = 300.0;       // a turn (real time: the Turn's clock)
        std::size_t resultBytes = 32 * 1024;      // one tool's result
        std::size_t turnBytes = 256 * 1024;       // a turn's results in all
        std::size_t batchChanges = kBatchChanges;   // changes in one set_fields (ToolTable.h)
        double engineSeconds = 10.0;      // the engine tool's wait for the engine to start or stop (real time)
        double settleSeconds = 20.0;      // get_status's longest wait_seconds (real time)
    };

    // The app's start key, as the engine tool presses it (B's Controls: the Driver's Source::assistant). All five on the
    // frame's thread, inside a job, and none blocks. An empty `press`: no engine in this app (the others are then empty).
    // How U1's waitingOn() words begin while the window does not tick: waiting does not help then.
    inline constexpr const char* kMinimisedWords = "the window is minimised";

    // The words the assistant is given for an engine its own faults stopped (SimHost::stopReason): through fileText, as
    // every string from outside is; the program's own, but for a last reason that names a path (cut out); a reason that
    // is not the policy's yet ("stopped: ...") is said in the policy's own words.
    std::string faultStopWords(const std::string& reason);

    struct EngineHands
    {
        // A press of the start key as the assistant's own source: a tap to start, held for the stop's hold to stop; the
        // Driver lets go of it on its own clock. 0 when refused, with `why` in words for the owner ("the owner is
        // holding the start key", "the app's window is minimised: the engine was not started").
        std::function<std::uint64_t(bool start, std::string& why)> press;
        std::function<void(std::uint64_t token)> release;          // idempotent: twice, after done or taken, or 0
        std::function<std::string(std::uint64_t token)> outcome;   // "pressing", "done", "taken" (the owner took the key)
        std::function<std::string()> state;                         // "starting", "running", "stopping", "stopped"
        std::function<double()> rpm;                                // NaN when not running
    };

    // The system's steady clock, seconds: what every limit of the tools runs on in the app.
    double realSeconds();

    // The app's pieces the tools work on. Everything but `sim` is the frame's thread's, reached only in a job.
    struct Host
    {
        Inbox& inbox;
        files::BuildFile& document;
        files::BuildLibrary& library;
        std::function<SimHost*()> simHost;                 // the playing host, null while the engine is not ready
        std::function<std::shared_ptr<Sim>()> sim;         // the compiled program for the private copies, or null
        // Real time, seconds, for the tools' own limits (never the frame's clock, which stands still while the window
        // is minimised: X-064). Empty: the system's steady clock (realSeconds). A test may hold it and step it.
        std::function<double()> now;
        // Puts a question to the owner in the app (called in a job, on the frame's thread) and returns the answer to
        // come: true yes. `withdrawn` is raised (release) when the asker stops waiting, for any reason (its time is
        // up, the call is cancelled, the session stops): the app then takes the question down (AppFrame::ask).
        // Empty function: nobody can be asked, and what needs asking is refused.
        std::function<std::future<bool>(const std::string& question, std::shared_ptr<const std::atomic<bool>> withdrawn)> ask;
        Limits limits{};
        // The app's own heavy work a person waits for is running: the ribbon's predicted curve
        // (PredictService::busyFlag) or the calibration bake (CalibrationBakeService::state() Baking or Checking).
        // Called from the worker, so it reads only what any thread may. The assistant's curves yield to it, as the bake
        // yields to the ribbon: they do not start while it is true, and they wait between their points while it is.
        // Nothing waits on the assistant's runs, so no order of them deadlocks. Empty: nothing to yield to.
        std::function<bool()> othersBusy;
        // The start key (EngineHands). Empty: the engine tool answers that this app has no engine.
        EngineHands engine{};
        // What the app is still working on after a change, in words ("" when settled: U1's AppFrame::waitingOn()), read
        // in a job on the frame's thread. Empty: get_status says nothing of it.
        std::function<std::string()> waitingOn{};
        // Tests only (empty in the app): called at named points inside a job ("set_fields: before a change",
        // "save_build_as: before the save"); a test makes it throw to show what a fault part-way leaves behind.
        std::function<void(const char* where)> fault{};
        // Tests only (empty in the app): told the seconds a job is given to be answered in, on the worker's thread as its
        // wait begins, so that a case may judge the limits by what was given and not by how long anything took.
        std::function<void(double seconds)> jobGiven{};
    };

    // A tool's answer, as MCP and the chat both carry it: the JSON text of the value, and whether it is an error.
    struct Result
    {
        bool isError = false;
        nlohmann::json value;        // the structured answer ({"error": "..."} for an error)
        std::string text() const { return dumpText(value); }
    };

    // What predict_curve says of its curve's peaks: {"peakTorque": {"Nm", "rpm", "places"}, "peakPower": {"kW", "rpm",
    // "places"}}. `rpm` is the highest point's; `places` where the peak is, the highest top first (tee/PeakPlace.h, as the
    // cards say it): {"from_rpm", "to_rpm"} a flat top, to the nearest 50, {"rpm"} one no wider than the curve's step. The
    // limiter's points and invalid ones are no part of it.
    nlohmann::json peaksOf(const PredictCurve& curve);

    // ToolInfo, the table itself: ToolTable.h (one source with tee-mcp).

    class Tools
    {
    public:
        explicit Tools(Host host);

        const std::vector<ToolInfo>& list() const noexcept { return infos_; }
        const ToolInfo* find(const std::string& name) const noexcept;
        const Limits& limits() const noexcept { return host_.limits; }
        // Real time, seconds: Host::now, or the steady clock.
        double now() const { return host_.now ? host_.now() : realSeconds(); }

        // Runs one tool on this (a worker's) thread. `cancel` (may be null) stops it as soon as it can.
        Result call(const std::string& name, const nlohmann::json& arguments = nlohmann::json::object(),
                    const std::atomic<bool>* cancel = nullptr);

        // Points the assistant's curves have run, and whether one runs now (any thread): what a test watches.
        std::uint64_t pointsRun() const noexcept { return points_.load(); }
        bool curveRunning() const noexcept { return running_.load(); }

        // For tests only: how the engine tool reads the host's newest telemetry (empty: SimHost::telemetry). A test makes
        // a read fail (false), or hands back a copy a block behind the host's flag. Set before any call.
        void setHostRead(std::function<bool(SimHost&, TelemetryFrame&)> read) { hostRead_ = std::move(read); }

    private:
        Result status(const nlohmann::json& a, const std::atomic<bool>* cancel);
        Result describe(const nlohmann::json& a, const std::atomic<bool>* cancel);
        Result getBuild(const nlohmann::json& a, const std::atomic<bool>* cancel);
        Result listBuilds(const nlohmann::json& a, const std::atomic<bool>* cancel);
        Result setFields(const nlohmann::json& a, const std::atomic<bool>* cancel);
        Result loadBuild(const nlohmann::json& a, const std::atomic<bool>* cancel);
        Result saveAs(const nlohmann::json& a, const std::atomic<bool>* cancel);
        Result predict(const nlohmann::json& a, const std::atomic<bool>* cancel);
        Result dyno(const nlohmann::json& a, const std::atomic<bool>* cancel);
        Result engine(const nlohmann::json& a, const std::atomic<bool>* cancel);

        Result job(Inbox::Job j, const std::atomic<bool>* cancel, double seconds = -1.0);

        // Waits while othersBusy() (polling), until `stop` or `cancel` or `deadline`: false when it gave up.
        bool yieldToOthers(const std::atomic<bool>* stop, const std::atomic<bool>* cancel,
                           std::chrono::steady_clock::time_point deadline);

        Host host_;
        std::vector<ToolInfo> infos_;
        // A start of Claude's that its faults stopped again (engine): the build's hash and the host's restarts then.
        // Claude's next start is refused, nothing pressed, while the engine is still stopped by its faults, the build's
        // values are the same and nobody has started it since (the owner's START is a restart). The frame thread's.
        struct FaultBound
        {
            bool armed = false;
            std::uint64_t hash = 0;
            std::uint32_t restarts = 0;
        };
        FaultBound faultBound_;
        // The host's counts the engine tool goes by, all from one read of its telemetry (read false: none to be had)
        struct HostCount
        {
            bool read = false;
            bool stopped = false;        // HostStats::faultStopped, in the same copy as the counts
            std::uint64_t faults = 0;    // guardTrips + engineFaults: the faults the restart policy counts
            std::uint32_t restarts = 0;  // HostStats::restarts: the owner's START after a faults' stop is one
        };
        HostCount countsOf(SimHost* host) const;
        std::function<bool(SimHost&, TelemetryFrame&)> hostRead_;
        std::atomic<std::uint64_t> points_{0};
        std::atomic<bool> running_{false};
    };

    // Who drives: one at a time (TestingPlayground's chat-audit TURN-3: a chat turn and a Claude Desktop call side by
    // side on one document).
    enum class Driver
    {
        Chat,
        Desktop,
    };
    const char* driverName(Driver d) noexcept;

    class Drivers
    {
    public:
        // Takes the wheel for `who`; false, with `why`, while the other holds it. The same driver may take it again
        // (a second Claude Desktop call while one runs is the link's to order, not refused here).
        bool take(Driver who, std::string& why);
        void release(Driver who);
        bool held() const;

    private:
        mutable std::mutex mutex_;
        int count_ = 0;
        Driver holder_ = Driver::Chat;
    };

    // One turn of a driver: the wheel taken for its life, and its limits counted. A Claude Desktop call is a turn of
    // one call; a chat turn is the model's rounds until it stops.
    class Turn
    {
    public:
        // `clock`: real time, seconds, for turnSeconds (the app's session gives the steady clock; empty: Tools::now).
        Turn(Tools& tools, Drivers& drivers, Driver who, std::function<double()> clock);
        ~Turn();
        Turn(const Turn&) = delete;
        Turn& operator=(const Turn&) = delete;

        // The wheel was taken (else every call is refused with why()).
        bool active() const noexcept { return active_; }
        const std::string& why() const noexcept { return why_; }

        // A tool call within the turn's limits: refused, as an error result, when a limit is spent.
        Result call(const std::string& name, const nlohmann::json& arguments = nlohmann::json::object(),
                    const std::atomic<bool>* cancel = nullptr);

        int calls() const noexcept { return calls_; }
        std::size_t bytes() const noexcept { return bytes_; }

    private:
        Tools& tools_;
        Drivers& drivers_;
        Driver who_;
        std::function<double()> clock_;
        bool active_ = false;
        std::string why_;
        double started_ = 0.0;
        int calls_ = 0;
        std::size_t bytes_ = 0;
    };

    // Whether `name` may be a build's name here: what BuildLibrary::validName takes, and no separator of any system,
    // no "..", no leading dot, no drive, no control character, at most 64 bytes. The tools take nothing else.
    bool safeBuildName(const std::string& name, std::string& why);
    // Whether `name` may be asked for as a listed build (load_build): 1 to 200 bytes, "/" only between folders, no "..",
    // no leading dot or tilde, no backslash, drive or control character. Only a name the library's wholeBuilds() lists
    // is then handed to the library, in the listing's spelling.
    bool listedBuildName(const std::string& name, std::string& why);
}
