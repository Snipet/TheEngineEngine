// tests/assistant/McpTest.cpp: Claude Desktop's path end to end, without Claude Desktop: the bridge (tee-mcp, run as
// Claude Desktop runs it, JSON-RPC on its stdin and stdout) and the app's link (McpLink.h) over a socket in a folder this
// test made, the app a real simulator, document and library on the simulated clock (Rig.h). Nothing leaves the machine.
// macOS and Linux (Windows has no link in this version).
#include "Rig.h"
#include "tee/assistant/Cards.h"
#include "tee/assistant/McpLink.h"
#include "tee/assistant/McpWire.h"
#include "tee/assistant/Session.h"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <vector>

#include <sstream>

#include <fstream>

#if !defined(_WIN32)
 #include <csignal>
 #include <poll.h>
 #include <sys/ioctl.h>
 #include <sys/stat.h>
 #include <sys/wait.h>
 #include <unistd.h>

using namespace tee;
using namespace tee::test;
using namespace tee::assistant;
using nlohmann::json;
namespace fs = std::filesystem;

namespace
{
    // Counts SIGPIPEs while it lives, in place of the default (which ends the process). No case here ignores SIGPIPE:
    // a write that would raise it must not happen at all (the library guards every one: McpWire.h's sendAll), and a
    // case checks the count is still 0, so Linux's MSG_NOSIGNAL cannot hide a guard that macOS lacks.
    std::atomic<int> gSigpipes{0};
    struct SigpipeWatch
    {
        struct sigaction was{};
        SigpipeWatch()
        {
            struct sigaction sa{};
            sa.sa_handler = [](int) { gSigpipes.fetch_add(1); };
            sigemptyset(&sa.sa_mask);
            sigaction(SIGPIPE, &sa, &was);
        }
        ~SigpipeWatch() { sigaction(SIGPIPE, &was, nullptr); }
        int count() const { return gSigpipes.load(); }
    };

    // The socket's path must fit sockaddr_un's sun_path, here and on every platform the app runs on (104 bytes with its
    // terminating zero on macOS, the smallest; 108 on Linux): a case fails with those words and both numbers, never at
    // link.start() with no reason. (27 Nov: a socket under <source>/out was 109 bytes on the macOS runner.)
    void socketFits(const std::string& socket)
    {
        constexpr std::size_t kSmallest = 104;   // macOS's sun_path
        const std::size_t here = sizeof(sockaddr_un{}.sun_path);
        INFO("the socket's path is " << socket.size() + 1 << " bytes with its zero (" << socket << "); sun_path holds "
                                     << here << " here and " << kSmallest << " on macOS");
        REQUIRE(socket.size() + 1 <= here);
        REQUIRE(socket.size() + 1 <= kSmallest);
    }

    // A private folder of the case's own for the link (0700), short on every runner: made by mkdtemp under /tmp (the
    // system's temporary folder, P_tmpdir; never the source tree, whose path a runner may make long), and removed with
    // everything in it when the case ends.
    struct LinkDir
    {
        std::string path;
        explicit LinkDir(const std::string& name)
        {
            std::string pattern = "/tmp/tee-" + name.substr(0, 8) + "-XXXXXX";
            REQUIRE(mkdtemp(pattern.data()) != nullptr);
            path = pattern;
            chmod(path.c_str(), 0700);
            socketFits(wire::socketIn(path));
            socketFits(wire::socketIn(wire::folderIn(path)));   // (the folder under it, when it is a base)
        }
        ~LinkDir()
        {
            std::error_code ec;
            fs::remove_all(path, ec);
        }
        LinkDir(const LinkDir&) = delete;
        LinkDir& operator=(const LinkDir&) = delete;
    };

    // The environment Claude Desktop gives a local server's binary: the MCP SDK's stdio transport passes only these
    // (getDefaultEnvironment, DEFAULT_INHERITED_ENV_VARS off Windows) and the manifest's "env", which is empty.
    std::vector<std::string> bareEnvironment()
    {
        std::vector<std::string> env;
        for (const char* k : {"HOME", "LOGNAME", "PATH", "SHELL", "TERM", "USER"})
            if (const char* v = std::getenv(k))
                env.push_back(std::string(k) + "=" + v);
        return env;
    }

    // tee-mcp run under exactly `env` with `args`; its stdout, stderr and exit status once it ends (stdin closed).
    struct Ran
    {
        std::string out, err;
        int status = -1;
    };
    Ran runBare(const std::vector<std::string>& args)
    {
        int o[2], e[2];
        REQUIRE(pipe(o) == 0);
        REQUIRE(pipe(e) == 0);
        const std::vector<std::string> env = bareEnvironment();
        const pid_t pid = fork();
        REQUIRE(pid >= 0);
        if (pid == 0)
        {
            dup2(o[1], 1);
            dup2(e[1], 2);
            close(o[0]);
            close(e[0]);
            std::vector<char*> av{const_cast<char*>("tee-mcp")}, ev;
            for (const auto& a : args)
                av.push_back(const_cast<char*>(a.c_str()));
            av.push_back(nullptr);
            for (const auto& v : env)
                ev.push_back(const_cast<char*>(v.c_str()));
            ev.push_back(nullptr);
            execve(TEE_MCP_EXE, av.data(), ev.data());
            _exit(127);
        }
        close(o[1]);
        close(e[1]);
        Ran r;
        char buf[4096];
        for (ssize_t n; (n = read(o[0], buf, sizeof buf)) > 0;)
            r.out.append(buf, static_cast<std::size_t>(n));
        for (ssize_t n; (n = read(e[0], buf, sizeof buf)) > 0;)
            r.err.append(buf, static_cast<std::size_t>(n));
        close(o[0]);
        close(e[0]);
        int status = 0;
        waitpid(pid, &status, 0);
        r.status = WIFEXITED(status) ? WEXITSTATUS(status) : -1;
        return r;
    }

    // Sets an environment variable for its lifetime (unset: null), and puts the old value back.
    struct EnvFor
    {
        std::string key;
        bool had = false;
        std::string was;
        EnvFor(std::string k, const char* value) : key(std::move(k))
        {
            if (const char* v = std::getenv(key.c_str()))
            {
                had = true;
                was = v;
            }
            if (value != nullptr)
                setenv(key.c_str(), value, 1);
            else
                unsetenv(key.c_str());
        }
        ~EnvFor()
        {
            if (had)
                setenv(key.c_str(), was.c_str(), 1);
            else
                unsetenv(key.c_str());
        }
    };

    // tee-mcp as Claude Desktop starts it: its stdin and stdout pipes, TEE_MCP_DIR the test's folder.
    struct Bridge
    {
        pid_t pid = -1;
        int in = -1, out = -1;
        wire::Lines lines;

        explicit Bridge(const std::string& dir)
        {
            int toChild[2], fromChild[2];
            REQUIRE(pipe(toChild) == 0);
            REQUIRE(pipe(fromChild) == 0);
            pid = fork();
            REQUIRE(pid >= 0);
            if (pid == 0)
            {
                dup2(toChild[0], 0);
                dup2(fromChild[1], 1);
                close(toChild[1]);
                close(fromChild[0]);
                setenv("TEE_MCP_DIR", dir.c_str(), 1);
                execl(TEE_MCP_EXE, "tee-mcp", static_cast<char*>(nullptr));
                _exit(127);
            }
            close(toChild[0]);
            close(fromChild[1]);
            in = toChild[1];
            out = fromChild[0];
        }

        // As Claude Desktop really starts it: the bare environment (bareEnvironment(): no TEE_MCP_DIR, no TMPDIR, no
        // XDG_RUNTIME_DIR), `args` its arguments; its stderr kept (errText()).
        Bridge(const std::vector<std::string>& args, bool bare)
        {
            REQUIRE(bare);
            int toChild[2], fromChild[2], errPipe[2];
            REQUIRE(pipe(toChild) == 0);
            REQUIRE(pipe(fromChild) == 0);
            REQUIRE(pipe(errPipe) == 0);
            const std::vector<std::string> env = bareEnvironment();
            pid = fork();
            REQUIRE(pid >= 0);
            if (pid == 0)
            {
                dup2(toChild[0], 0);
                dup2(fromChild[1], 1);
                dup2(errPipe[1], 2);
                close(toChild[1]);
                close(fromChild[0]);
                close(errPipe[0]);
                std::vector<char*> av{const_cast<char*>("tee-mcp")}, ev;
                for (const auto& a : args)
                    av.push_back(const_cast<char*>(a.c_str()));
                av.push_back(nullptr);
                for (const auto& v : env)
                    ev.push_back(const_cast<char*>(v.c_str()));
                ev.push_back(nullptr);
                execve(TEE_MCP_EXE, av.data(), ev.data());
                _exit(127);
            }
            close(toChild[0]);
            close(fromChild[1]);
            close(errPipe[1]);
            in = toChild[1];
            out = fromChild[0];
            err = errPipe[0];
        }

        // What it has written to stderr so far (a bare bridge's).
        std::string errText()
        {
            for (;;)
            {
                pollfd p{err, POLLIN, 0};
                if (err < 0 || ::poll(&p, 1, 0) <= 0)
                    break;
                char buf[4096];
                const ssize_t n = read(err, buf, sizeof buf);
                if (n <= 0)
                    break;
                errs.append(buf, static_cast<std::size_t>(n));
            }
            return errs;
        }
        int err = -1;
        std::string errs;

        ~Bridge()
        {
            if (in >= 0)
                close(in);   // the client gone: the bridge ends
            int status = 0;
            for (int i = 0; i < 200 && waitpid(pid, &status, WNOHANG) == 0; ++i)
                usleep(10000);
            if (waitpid(pid, &status, WNOHANG) == 0)
            {
                kill(pid, SIGKILL);
                waitpid(pid, &status, 0);
            }
            close(out);
            if (err >= 0)
                close(err);
        }

        void send(const json& msg)
        {
            const std::string s = msg.dump() + "\n";
            REQUIRE(write(in, s.data(), s.size()) == static_cast<ssize_t>(s.size()));
        }

        // The next line from the bridge within `seconds` (real time), the rig's frames run meanwhile; null when none.
        json next(Rig* rig, double seconds)
        {
            const auto end = std::chrono::steady_clock::now() + std::chrono::milliseconds(static_cast<int>(seconds * 1000));
            std::string line;
            while (std::chrono::steady_clock::now() < end)
            {
                if (lines.next(line))
                    return json::parse(line);
                pollfd p{out, POLLIN, 0};
                if (::poll(&p, 1, 2) > 0)
                {
                    char buf[16384];
                    const ssize_t n = read(out, buf, sizeof buf);
                    if (n <= 0)
                        return nullptr;
                    lines.add(buf, static_cast<std::size_t>(n));
                }
                if (rig != nullptr)
                    rig->frame();
            }
            return nullptr;
        }

        // A request's reply (other lines, notifications, are kept aside in `seen`).
        json ask(Rig* rig, int id, const std::string& method, json params = json::object(), double seconds = 60.0)
        {
            send({{"jsonrpc", "2.0"}, {"id", id}, {"method", method}, {"params", std::move(params)}});
            const auto end = std::chrono::steady_clock::now() + std::chrono::milliseconds(static_cast<int>(seconds * 1000));
            while (std::chrono::steady_clock::now() < end)
            {
                json m = next(rig, 0.5);
                if (m.is_null())
                    continue;
                if (m.contains("id") && m["id"] == id)
                    return m;
                seen.push_back(m);
            }
            return nullptr;
        }

        std::vector<json> seen;
    };

    json toolResult(const json& reply)
    {
        REQUIRE(reply.contains("result"));
        return json::parse(reply["result"]["content"][0]["text"].get<std::string>());
    }

    struct App
    {
        Rig rig;
        Drivers drivers;
        Cards cards;
        McpLink link;
        std::atomic<bool> clockThrows{false};   // a fault on the link's own worker (X-063's last guard)
        App(const std::string& name, const std::string& dir, long user = -1, EngineHands engine = {}, Limits limits = {},
            std::function<double()> now = {})
            : rig(name, limits, std::move(now), std::move(engine)), link(*rig.tools, drivers, cards,
                              [this] {
                                  if (clockThrows)
                                      throw std::runtime_error("a fault in the app");
                                  return rig.clock.load();
                              },
                              McpLinkOptions{dir, user, "0.2.0", {}})
        {
        }
        ~App() { link.stop(); }
    };
}

TEST_CASE("assistant: Claude Desktop's path, bridge to app: tools, a change with its card and Undo, a cancel",
          "[assistant][sharedsim]")
{
    const LinkDir heldDir("path");
    const std::string& dir = heldDir.path;
    App app("mcp-path", dir);
    std::string why;
    const bool started = app.link.start(why);
    INFO(why);
    REQUIRE(started);
    CHECK(fs::exists(wire::socketIn(dir)));
    Bridge bridge(dir);

    const json init = bridge.ask(&app.rig, 1, "initialize",
                                 {{"protocolVersion", "2025-06-18"}, {"capabilities", json::object()},
                                  {"clientInfo", {{"name", "test"}, {"version", "0"}}}});
    REQUIRE(init.contains("result"));
    CHECK(init["result"]["protocolVersion"] == "2025-06-18");
    CHECK(init["result"]["capabilities"]["tools"]["listChanged"] == false);   // (the list never changes)
    // what Claude is told the owner sees is what the app draws: the app's Undo and its status line, no card (the app
    // draws none yet: nothing outside assistant/ calls Session::cards())
    {
        const std::string said = init["result"].value("instructions", std::string());
        INFO(said);
        CHECK(said.find("Undo") != std::string::npos);
        CHECK(said.find("get_status with wait_seconds") != std::string::npos);   // when to wait, said once
        // as a word ("card", "cards", "Card"), not as letters inside one ("discards")
        const auto letter = [](char ch) { return std::isalpha(static_cast<unsigned char>(ch)) != 0; };
        std::string lower = said;
        for (char& ch : lower)
            ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
        bool word = false;
        for (std::size_t at = lower.find("card"); at != std::string::npos; at = lower.find("card", at + 1))
        {
            std::size_t end = at + 4;
            if (end < lower.size() && lower[end] == 's')
                ++end;
            word = word || ((at == 0 || !letter(lower[at - 1])) && (end == lower.size() || !letter(lower[end])));
        }
        CHECK_FALSE(word);
    }
    bridge.send({{"jsonrpc", "2.0"}, {"method", "notifications/initialized"}});

    const json list = bridge.ask(&app.rig, 2, "tools/list");
    REQUIRE(list.contains("result"));
    const json& tools = list["result"]["tools"];
    CHECK(tools.size() == app.rig.tools->list().size());
    for (const json& t : tools)
    {
        INFO(t.dump());
        CHECK(t.contains("inputSchema"));
        const bool readOnly = t["annotations"]["readOnlyHint"].get<bool>();
        const std::string name = t["name"].get<std::string>();
        CHECK(readOnly == (name != "set_fields" && name != "load_build" && name != "save_build_as" && name != "engine"));
        CHECK(t["annotations"]["openWorldHint"] == false);
    }

    // a change: answered, and a card with its Undo, live while its step is on top
    const auto fields = app.rig.settable(2);
    const double before = app.rig.build().get(fields[0].first->path);
    const json set = bridge.ask(&app.rig, 3, "tools/call",
                                {{"name", "set_fields"},
                                 {"arguments", {{"changes", {{{"path", shortPath(*fields[0].first)}, {"value", fields[0].second}}}}}}});
    REQUIRE(set.contains("result"));
    CHECK(set["result"]["isError"] == false);
    const json done = toolResult(set);
    const std::uint64_t step = done["undoStep"].get<std::uint64_t>();
    const std::vector<Card> cards = app.cards.list();
    REQUIRE(cards.size() == 1);
    CHECK(cards[0].step == step);
    CHECK(cards[0].tool == "set_fields");
    CHECK(cards[0].summary.find(shortPath(*fields[0].first)) != std::string::npos);
    CHECK(app.cards.canUndo(cards[0].id, app.rig.build()));
    // something else done since: its Undo is not live, and refuses
    app.rig.build().set(fields[1].first->path, fields[1].second);
    CHECK_FALSE(app.cards.canUndo(cards[0].id, app.rig.build()));
    CHECK_FALSE(app.cards.undo(cards[0].id, app.rig.build(), why));
    CHECK(app.rig.build().get(fields[0].first->path) != before);
    // that undone, the card's step is on top again: its Undo takes back exactly its change
    REQUIRE(app.rig.build().undo());
    REQUIRE(app.cards.canUndo(cards[0].id, app.rig.build()));
    REQUIRE(app.cards.undo(cards[0].id, app.rig.build(), why));
    CHECK(app.rig.build().get(fields[0].first->path) == before);
    CHECK_FALSE(app.cards.canUndo(cards[0].id, app.rig.build()));

    // an error is an error result, never a protocol error, and leaves no card
    const json bad = bridge.ask(&app.rig, 4, "tools/call",
                                {{"name", "set_fields"},
                                 {"arguments", {{"changes", {{{"path", "ctl.throttle"}, {"value", 1}}}}}}});
    CHECK(bad["result"]["isError"] == true);
    CHECK(app.cards.list().size() == 1);

    // a call the client cancels: never answered; the app's call stops, and the next call is answered
    bridge.send({{"jsonrpc", "2.0"}, {"id", 5}, {"method", "tools/call"}, {"params", {{"name", "predict_curve"}}}});
    while (!app.link.view().running)
        app.rig.frame();
    bridge.send({{"jsonrpc", "2.0"}, {"method", "notifications/cancelled"}, {"params", {{"requestId", 5}}}});
    const auto t0 = std::chrono::steady_clock::now();
    while (app.link.view().running && std::chrono::steady_clock::now() - t0 < std::chrono::seconds(10))
        app.rig.frame();
    CHECK_FALSE(app.link.view().running);
    const json after = bridge.ask(&app.rig, 6, "tools/call", {{"name", "get_status"}});
    CHECK(after["result"]["isError"] == false);
    for (const json& m : bridge.seen)
        CHECK_FALSE((m.contains("id") && m["id"] == 5));

    // a tool that does not exist: a protocol error (MCP: -32602), not a tool's failure
    const json unknown = bridge.ask(&app.rig, 9, "tools/call", {{"name", "delete_everything"}});
    REQUIRE(unknown.contains("error"));
    CHECK(unknown["error"]["code"] == -32602);
    CHECK(bridge.ask(&app.rig, 7, "ping").contains("result"));
    CHECK(bridge.ask(&app.rig, 8, "no/such")["error"]["code"] == -32601);

    // a load leaves a card with no Undo, whatever step the owner's work has on top: a load of the open build's own file
    // makes none (C, 22 Dec)
    {
        app.rig.build().set(fields[1].first->path, before + 1.0);
        const std::size_t had = app.cards.list().size();
        const json saved = bridge.ask(&app.rig, 31, "tools/call",
                                      {{"name", "save_build_as"}, {"arguments", {{"name", "its own"}}}});
        REQUIRE(saved["result"]["isError"] == false);
        const std::uint64_t owners = app.rig.build().undoStep();
        REQUIRE(owners != 0);
        const json load = bridge.ask(&app.rig, 32, "tools/call",
                                     {{"name", "load_build"}, {"arguments", {{"name", "its own"}}}});
        REQUIRE(load["result"]["isError"] == false);
        const std::vector<Card> now = app.cards.list();
        REQUIRE(now.size() == had + 2);
        CHECK(now.back().tool == "load_build");
        CHECK(now.back().step == 0);
        CHECK_FALSE(app.cards.canUndo(now.back().id, app.rig.build()));
        CHECK_FALSE(app.cards.undo(now.back().id, app.rig.build(), why));
        CHECK(app.rig.build().undoStep() == owners);
    }
}

TEST_CASE("assistant: the switch: off, nothing listens and a call says so; on, the same tools are called", "[assistant][sharedsim]")
{
    const LinkDir heldDir("switch");
    const std::string& dir = heldDir.path;
    App app("mcp-switch", dir);
    CHECK_FALSE(fs::exists(wire::socketIn(dir)));
    Bridge bridge(dir);
    bridge.ask(&app.rig, 1, "initialize", {{"protocolVersion", "2025-11-25"}});
    bridge.send({{"jsonrpc", "2.0"}, {"method", "notifications/initialized"}});
    const json listedOff = bridge.ask(&app.rig, 2, "tools/list");
    CHECK(listedOff["result"]["tools"].size() == app.rig.tools->list().size());   // listed all the same
    const json off = bridge.ask(&app.rig, 3, "tools/call", {{"name", "get_status"}});
    CHECK(off["result"]["isError"] == true);
    CHECK(toolResult(off)["error"].get<std::string>().find("Allow Claude Desktop") != std::string::npos);

    std::string why;
    const bool started = app.link.start(why);
    INFO(why);
    REQUIRE(started);
    // the bridge finds the app at the next call: the same list, the call served
    CHECK(bridge.ask(&app.rig, 4, "tools/list")["result"] == listedOff["result"]);
    const json on = bridge.ask(&app.rig, 6, "tools/call", {{"name", "get_status"}});
    CHECK(on["result"]["isError"] == false);

    // off again: the socket gone, the bridge's next call refused in words
    app.link.stop();
    CHECK_FALSE(fs::exists(wire::socketIn(dir)));
    CHECK_FALSE(app.link.view().listening);
    const json gone = bridge.ask(&app.rig, 5, "tools/call", {{"name", "get_status"}});
    CHECK(gone["result"]["isError"] == true);
}

TEST_CASE("assistant: the link refuses another user's peer, a folder open to others, and a second app", "[assistant][sharedsim]")
{
    // a peer of another user: the link expects a user this process is not; the connection is closed unanswered
    {
        const LinkDir heldDir("peer");
    const std::string& dir = heldDir.path;
        App app("mcp-peer", dir, static_cast<long>(geteuid()) + 1);
        std::string why;
        const bool started = app.link.start(why);
    INFO(why);
    REQUIRE(started);
        const int fd = wire::connectTo(dir, why);
        REQUIRE(fd >= 0);
        const std::string hello = "{\"id\":1,\"method\":\"tools\"}\n";
        wire::noSigpipe(fd);
        wire::sendAll(fd, hello.data(), hello.size());   // (the link may have closed it already: never a signal)
        char buf[256];
        pollfd p{fd, POLLIN, 0};
        REQUIRE(::poll(&p, 1, 5000) > 0);
        CHECK(read(fd, buf, sizeof buf) <= 0);   // closed, nothing said
        close(fd);
        const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(10);
        while (app.link.view().refused == 0 && std::chrono::steady_clock::now() < until)
            usleep(1000);
        CHECK(app.link.view().refused == 1);
        CHECK(app.link.view().connections == 0);
    }
    // a folder open to others: the link is not made, and the bridge does not connect through it
    {
        const LinkDir heldDir("open");
    const std::string& dir = heldDir.path;
        chmod(dir.c_str(), 0755);
        App app("mcp-open", dir);
        std::string why;
        CHECK_FALSE(app.link.start(why));
        CHECK(why.find("open to other users") != std::string::npos);
        CHECK(wire::connectTo(dir, why) < 0);
    }
    // a second app: refused while the first listens; the first's socket untouched
    {
        const LinkDir heldDir("second");
    const std::string& dir = heldDir.path;
        App first("mcp-first", dir);
        App second("mcp-second", dir);
        std::string why;
        REQUIRE(first.link.start(why));
        CHECK_FALSE(second.link.start(why));
        CHECK(why.find("another") != std::string::npos);
        const int fd = wire::connectTo(dir, why);
        CHECK(fd >= 0);
        if (fd >= 0)
            close(fd);
    }
}

TEST_CASE("assistant: shutting down with a call waiting on the frame cancels it at once, and the frame need not drain",
          "[assistant][sharedsim]")
{
    const LinkDir heldDir("shutdown");
    const std::string& dir = heldDir.path;
    Rig rig("mcp-shutdown");
    auto session = std::make_unique<Session>(SessionParts{
        *rig.file, *rig.library, [&]() -> SimHost* { return &rig.sim->host(); },
        [&] { return rig.sim->host().sim(); }, [&] { return rig.clock.load(); }, nullptr, nullptr, McpLinkOptions{dir, -1, "0.2.0", {}}});
    std::string why;
    REQUIRE(session->allowDesktop(true, why));
    CHECK(session->desktopAllowed());
    Bridge bridge(dir);
    bridge.ask(nullptr, 1, "initialize", {{"protocolVersion", "2025-11-25"}}, 5.0);
    // a person holds a knob: the batch's job waits on the frame; then the frame stops draining (the app closing)
    const auto fields = rig.settable(1);
    rig.build().beginGesture();
    bridge.send({{"jsonrpc", "2.0"}, {"id", 2}, {"method", "tools/call"},
                 {"params", {{"name", "set_fields"},
                             {"arguments", {{"changes", {{{"path", shortPath(*fields[0].first)}, {"value", fields[0].second}}}}}}}}});
    while (!session->desktop().running)
        session->frame();
    const double stored = rig.build().get(fields[0].first->path);
    const auto t0 = std::chrono::steady_clock::now();
    session->stop();   // no frame drains from here on
    // "at once": milliseconds here; the bound is wide for a loaded runner and still far from the alternative (the job
    // waiting on a frame that never comes, for the turn's 300 s)
    CHECK(std::chrono::steady_clock::now() - t0 < std::chrono::seconds(5));
    CHECK_FALSE(fs::exists(wire::socketIn(dir)));
    rig.build().endGesture();
    CHECK(rig.build().get(fields[0].first->path) == stored);
    // the bridge answered its client: the call ended, nothing changed
    const json r = bridge.next(nullptr, 5.0);
    REQUIRE(r.is_object());
    CHECK(r["id"] == 2);
    CHECK(r["result"]["isError"] == true);
    session.reset();
}

namespace
{
    int threadsOfThisProcess()
    {
        std::error_code ec;
        int n = 0;
        for (auto it = fs::directory_iterator("/proc/self/task", ec); !ec && it != fs::directory_iterator(); it.increment(ec))
            ++n;
        return n;   // 0 where there is no /proc (macOS): the check below is then the folder's alone
    }

    // The threads of this process, once they are `want` again or 10 s have passed. A thread the link has joined has
    // ended, but the kernel may list it for a moment more (glibc's join returns when the kernel clears the thread's
    // id, before the thread leaves /proc/self/task): seen in 24 cycles of 5000 on and off, gone within 0.1 ms each.
    // So the count is waited for, never read at an instant.
    int threadsSettledAt(int want)
    {
        const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(10);
        int n = threadsOfThisProcess();
        while (n != want && std::chrono::steady_clock::now() < until)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
            n = threadsOfThisProcess();
        }
        return n;
    }
}

TEST_CASE("assistant: the switch off is the shipped default and costs nothing: no thread, no socket, no folder",
          "[assistant][sharedsim]")
{
    const LinkDir held("never");
    const fs::path dir = fs::path(held.path) / "link";   // not made: the switch off makes nothing
    socketFits(wire::socketIn(dir.string()));
    std::error_code ec;
    Rig rig("mcp-never");
    rig.inbox.close();   // (the rig's own inbox is not used here)
    const int before = threadsOfThisProcess();
    {
        // as the app's frame makes it (app/Offline.cpp, Kept), the switch off
        Session session(SessionParts{*rig.file, *rig.library, [&]() -> SimHost* { return &rig.sim->host(); },
                                     [&] { return rig.sim->host().sim(); }, [&] { return rig.clock.load(); }, nullptr, nullptr,
                                     McpLinkOptions{dir.string(), -1, "0.2.0", {}}});
        for (int i = 0; i < 30; ++i)
        {
            session.frame(false);
            rig.sim->frame();
        }
        CHECK_FALSE(session.desktopAllowed());
        CHECK(session.statusNote().empty());
        CHECK(threadsSettledAt(before) == before);
        CHECK_FALSE(fs::exists(dir));
        // turned on and off again: everything it made is gone
        std::string why;
        REQUIRE(session.allowDesktop(true, why));
        CHECK(session.statusNote() == "Claude Desktop allowed");
        CHECK(fs::exists(wire::socketIn(dir.string())));
        REQUIRE(session.allowDesktop(false, why));
        CHECK_FALSE(fs::exists(wire::socketIn(dir.string())));
        CHECK(threadsSettledAt(before) == before);
    }
    // and a load over unsaved changes, with no one to ask (the frame's dialog not drawn yet): refused, never silent
    {
        Rig asked("mcp-noask");
        Tools tools(Host{asked.inbox, *asked.file, *asked.library, [&]() -> SimHost* { return &asked.sim->host(); },
                         [&] { return asked.sim->host().sim(); }, [&] { return asked.clock.load(); }, nullptr, Limits{}, nullptr});
        const auto fields = asked.settable(1);
        asked.build().set(fields[0].first->path, fields[0].second);
        REQUIRE(asked.file->dirty());
        const std::uint64_t hash = asked.build().hash();
        const Result r = asked.whileFrames([&] { return tools.call("load_build", {{"name", "v8"}}); });
        CHECK(r.isError);
        CHECK(r.value["error"].get<std::string>().find("cannot be asked") != std::string::npos);
        CHECK(asked.build().hash() == hash);
    }
}

TEST_CASE("assistant: tee-mcp answers a batch and an over-long request, and goes on", "[assistant]")
{
    const LinkDir held("batch");   // no app: the bridge alone
    Bridge bridge(held.path);
    // a JSON-RPC batch: one error, id null, and the server still there
    bridge.send(json::array({{{"jsonrpc", "2.0"}, {"id", 1}, {"method", "ping"}}}));
    const json batch = bridge.next(nullptr, 10.0);
    INFO(batch.dump());
    REQUIRE(batch.is_object());
    CHECK(batch["error"]["code"] == -32600);
    CHECK(batch["id"].is_null());
    CHECK(bridge.ask(nullptr, 2, "ping", json::object(), 10.0).contains("result"));
    // a request over 4 MB: answered, dropped whole (its tail too), and the next one read
    const std::string huge = "{\"jsonrpc\":\"2.0\",\"id\":3,\"method\":\"ping\",\"params\":{\"pad\":\""
                             + std::string(wire::kMaxLine + 1000, 'x') + "\"}}\n";
    REQUIRE(write(bridge.in, huge.data(), huge.size()) == static_cast<ssize_t>(huge.size()));
    const json over = bridge.next(nullptr, 20.0);
    INFO(over.dump());
    REQUIRE(over.is_object());
    CHECK(over["error"]["code"] == -32600);
    CHECK(bridge.ask(nullptr, 4, "ping", json::object(), 10.0).contains("result"));
}

TEST_CASE("assistant: the status line counts the field changes Claude made, not its loads or saves", "[assistant][sharedsim]")
{
    const LinkDir held("status");
    Rig rig("mcp-status");
    rig.inbox.close();
    Session session(SessionParts{*rig.file, *rig.library, [&]() -> SimHost* { return &rig.sim->host(); },
                                 [&] { return rig.sim->host().sim(); }, [&] { return rig.clock.load(); }, nullptr, nullptr,
                                 McpLinkOptions{held.path, -1, "0.2.0", {}}});
    std::string why;
    REQUIRE(session.allowDesktop(true, why));
    const int fd = wire::connectTo(held.path, why);
    REQUIRE(fd >= 0);
    const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(10);
    while (session.desktop().connections == 0 && std::chrono::steady_clock::now() < until)
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    REQUIRE(session.desktop().connections == 1);
    session.cards().add({0, "set_fields", "Bore 0.086 m -> 0.0861 m", 7, false});
    session.cards().add({0, "load_build", "Loaded v10", 0, false});
    session.cards().add({0, "save_build_as", "Saved as mine", 0, false});
    CHECK(session.statusNote() == "Claude Desktop connected, 1 change made");
    session.cards().add({0, "set_fields", "Idle 800 rpm -> 850 rpm", 8, false});
    CHECK(session.statusNote() == "Claude Desktop connected, 2 changes made");
    close(fd);
    session.stop();
}

TEST_CASE("assistant: the session's limits never read the frame's clock (X-064)", "[assistant][sharedsim]")
{
    // The app's clock (SessionParts::clock) is its frame count: it stands still while the window is minimised. A
    // Claude Desktop call's turn and a batch's wait for a held control run on real time instead.
    const LinkDir held("frameclock");
    Rig rig("mcp-frameclock");
    std::atomic<int> reads{0};
    Session session(SessionParts{*rig.file, *rig.library, [&]() -> SimHost* { return &rig.sim->host(); },
                                 [&] { return rig.sim->host().sim(); },
                                 [&] {
                                     ++reads;
                                     return rig.clock.load();
                                 },
                                 nullptr, nullptr, McpLinkOptions{held.path, -1, "0.2.0", {}}});
    std::string why;
    REQUIRE(session.allowDesktop(true, why));
    const int fd = wire::connectTo(held.path, why);
    INFO(why);
    REQUIRE(fd >= 0);
    const std::string ask = "{\"id\":7,\"method\":\"call\",\"params\":{\"name\":\"get_status\"}}\n";
    REQUIRE(wire::sendAll(fd, ask.data(), ask.size()));
    // the call's job served by the session's frame (its own inbox), until the reply comes
    std::string got;
    const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(10);
    while (got.find('\n') == std::string::npos && std::chrono::steady_clock::now() < until)
    {
        session.frame();
        pollfd p{fd, POLLIN, 0};
        if (poll(&p, 1, 5) > 0)
        {
            char buf[4096];
            const ssize_t n = read(fd, buf, sizeof buf);
            if (n <= 0)
                break;
            got.append(buf, static_cast<std::size_t>(n));
        }
    }
    INFO(got);
    REQUIRE(got.find("\"id\":7") != std::string::npos);
    CHECK(got.find("timed out") == std::string::npos);
    CHECK(reads.load() == 0);
    close(fd);
    session.stop();
}

TEST_CASE("assistant: a peer gone mid-reply, or at shutdown, never ends the app with SIGPIPE", "[assistant][sharedsim]")
{
    const SigpipeWatch watch;
    const int before = watch.count();
    const LinkDir heldDir("gone");
    const std::string& dir = heldDir.path;
    App app("mcp-gone", dir);
    std::string why;
    REQUIRE(app.link.start(why));
    // a peer that asks for a large answer and leaves before reading it, many times over: the poll thread's own replies
    // (tools: several KB) and the worker's (a call) both go to a closed socket
    // Each peer is accepted and seen gone before the next connects: the loop tests a peer's going, not the listener's
    // queue (a burst would hang on the backlog's size, which differs between systems).
    for (int i = 0; i < 20; ++i)
    {
        const int fd = wire::connectTo(dir, why);
        const int err = errno;
        INFO("peer " << i << ": " << why << " (errno " << err << ")");
        REQUIRE(fd >= 0);
        const std::string ask = "{\"id\":1,\"method\":\"tools\"}\n{\"id\":2,\"method\":\"call\",\"params\":{\"name\":\"get_status\"}}\n";
        wire::sendAll(fd, ask.data(), ask.size());
        close(fd);
        const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(10);
        while ((app.link.view().accepted < static_cast<std::uint64_t>(i + 1) || app.link.view().connections != 0)
               && std::chrono::steady_clock::now() < until)
        {
            app.rig.frame();
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
        REQUIRE(app.link.view().accepted == static_cast<std::uint64_t>(i + 1));
        REQUIRE(app.link.view().connections == 0);
    }
    // the link sees every one go
    const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(10);
    while ((app.link.view().connections != 0 || app.link.view().running) && std::chrono::steady_clock::now() < until)
    {
        app.rig.frame();
        std::this_thread::sleep_for(std::chrono::milliseconds(2));
    }
    CHECK(app.link.view().connections == 0);
    CHECK_FALSE(app.link.view().running);
    // a peer still connected while the switch goes off, and writing after: the app ends nothing but the link
    const int late = wire::connectTo(dir, why);
    REQUIRE(late >= 0);
    for (int f = 0; f < 5; ++f)
        app.rig.frame();
    app.link.stop();
    const std::string more = std::string(64 * 1024, 'x') + "\n";
    CHECK_FALSE(wire::sendAll(late, more.data(), more.size()));   // the link is gone: an error, not a signal
    close(late);
    CHECK(watch.count() == before);
    // and the link starts again and answers
    REQUIRE(app.link.start(why));
    Bridge bridge(dir);
    CHECK(bridge.ask(&app.rig, 1, "ping").contains("result"));
    CHECK(watch.count() == before);
}

// Finding 1 (27 Nov): Claude Desktop starts tee-mcp with the bare environment, where the app has its session's (a
// TMPDIR on macOS, an XDG_RUNTIME_DIR on Linux). The folder must come out the same in both, or the bridge looks where
// the app is not and says "not open" with the app open and the switch on. The app's environment is given a TMPDIR and
// an XDG_RUNTIME_DIR of this test's own folder, and nothing of the folder may follow them.
TEST_CASE("assistant: the link's folder is found the same in Claude Desktop's bare environment as in the app's",
          "[assistant]")
{
    const LinkDir heldMade("env");
    const std::string& made = heldMade.path;   // a folder of the test's own: never the folder's base, if all is well
    const EnvFor noDir("TEE_MCP_DIR", nullptr);
    const EnvFor tmp("TMPDIR", made.c_str());
    const EnvFor xdg("XDG_RUNTIME_DIR", made.c_str());
    const std::string inApp = wire::folder();      // computed only: --where and folder() make nothing
    const Ran bare = runBare({"--where"});
    INFO("the app's folder: " << inApp << "; the bridge's in the bare environment: " << bare.out << bare.err);
    REQUIRE(bare.status == 0);
    std::string where = bare.out;
    while (!where.empty() && (where.back() == '\n' || where.back() == '\r'))
        where.pop_back();
    CHECK(where == inApp);
    CHECK(inApp.find(made) == std::string::npos);  // the environment steers nothing
    CHECK(inApp == wire::folderIn(wire::systemBase()));
}

// The whole of Claude Desktop's path in its bare environment: the app's link at its default folder under a base this
// test made (McpLinkOptions::base, tee-mcp --base: the seam names the base only, so the real per-user folder is never
// touched), tee-mcp with nothing but the six variables: initialize, the tools listed, one call answered. And before the
// app listens, the bridge says on stderr (Claude Desktop's log) the folder it looked in.
TEST_CASE("assistant: tee-mcp in Claude Desktop's bare environment reaches the app at the link's default folder",
          "[assistant][sharedsim]")
{
    const LinkDir heldBase("bare-base");
    const std::string& base = heldBase.path;
    const std::string folder = wire::folderIn(base);
    const EnvFor noDir("TEE_MCP_DIR", nullptr);
    Rig rig("mcp-bare");
    Drivers drivers;
    Cards cards;
    McpLink link(*rig.tools, drivers, cards, [&] { return rig.clock.load(); }, McpLinkOptions{"", -1, "0.2.0", base});
    Bridge bridge({"--base", base}, true);
    const json init = bridge.ask(&rig, 1, "initialize", {{"protocolVersion", "2025-11-25"}}, 10.0);
    REQUIRE(init.contains("result"));
    bridge.send({{"jsonrpc", "2.0"}, {"method", "notifications/initialized"}});
    // the app not listening yet: the tools listed all the same, a call refused, and the log names where it looked
    CHECK(bridge.ask(&rig, 2, "tools/list", json::object(), 10.0)["result"]["tools"].size() == rig.tools->list().size());
    CHECK(bridge.ask(&rig, 99, "tools/call", {{"name", "get_status"}}, 10.0)["result"]["isError"] == true);
    {
        std::string said;
        const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(10);
        while (said.find(folder + "/app.sock") == std::string::npos && std::chrono::steady_clock::now() < until)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
            said = bridge.errText();
        }
        INFO(said);
        CHECK(said.find(folder + "/app.sock") != std::string::npos);
    }
    std::string why;
    REQUIRE(link.start(why));
    CHECK(fs::exists(wire::socketIn(folder)));
    // reached once the app is there: the next call is served
    INFO(bridge.errText());
    const json call = bridge.ask(&rig, 100, "tools/call", {{"name", "get_status"}}, 30.0);
    REQUIRE(call.contains("result"));
    CHECK(call["result"]["isError"] == false);
    CHECK(bridge.errText().find("connected to the app at " + folder) != std::string::npos);
    link.stop();
}


TEST_CASE("assistant: a fault during a call from Claude Desktop answers that call in words, and the next is served (X-063)",
          "[assistant][sharedsim]")
{
    const LinkDir held("guard");
    App app("mcp-guard", held.path);
    std::string why;
    REQUIRE(app.link.start(why));
    Bridge bridge(held.path);
    bridge.ask(&app.rig, 1, "initialize", {{"protocolVersion", "2025-11-25"}});
    app.clockThrows = true;   // without the guard the link's worker ends the process here
    const json bad = bridge.ask(&app.rig, 2, "tools/call", {{"name", "get_status"}}, 10.0);
    INFO(bad.dump(-1, ' ', false, json::error_handler_t::replace));
    REQUIRE(bad.contains("result"));
    CHECK(bad["result"]["isError"] == true);
    CHECK(toolResult(bad)["error"].get<std::string>().find("could not complete") != std::string::npos);
    CHECK(toolResult(bad)["error"].get<std::string>().find("it may be partly done") != std::string::npos);   // never "nothing was done"
    app.clockThrows = false;
    const json good = bridge.ask(&app.rig, 3, "tools/call", {{"name", "get_status"}}, 10.0);
    REQUIRE(good.contains("result"));
    CHECK(good["result"]["isError"] == false);
    CHECK_FALSE(app.link.view().running);   // (the order that makes this hold: the case below)
}

TEST_CASE("assistant: the link ends a call before it answers it, so an answer never finds its call running",
          "[assistant][sharedsim]")
{
    // A peer that asks and never reads: the link's answers fill the socket until one cannot be written, and the worker
    // waits inside that write. What view() says then is what anyone reading it on an answer would see. Ended first,
    // nothing runs; answered first, the call that cannot be answered is still "running", every time.
    // The socket's buffers fill (here after some 170 builds; on macOS, whose buffers are smaller, sooner). That a write is
    // held is said by the link itself and by nothing else: it gives up on one after 5 s (SO_SNDTIMEO) and drops the peer,
    // which it does to no peer whose answer is only late. So each call ends here either answered whole, however late, or
    // with the peer dropped; and what view() said for most of the held write is the verdict (a call is counted a moment
    // before it is ended, so it may be seen running at first: a look is not enough). (Before, 22 Dec: "held" was no byte more for 1.1 s, which a stall says too: M3's audit.)
    const LinkDir held("order");
    App app("mcp-order", held.path);
    std::string why;
    REQUIRE(app.link.start(why));
    const int fd = wire::connectTo(held.path, why);
    INFO(why);
    REQUIRE(fd >= 0);
    // The peer and the frames, owned: on every way out (a REQUIRE that throws among them) the peer is closed first,
    // so that a held write fails and the link's worker goes on, then the frames stop and their thread is joined. A
    // failure is then reported with its message, not an abort that takes the binary's other cases with it.
    struct Owned
    {
        explicit Owned(int f) : fd(f) {}
        Owned(const Owned&) = delete;
        Owned& operator=(const Owned&) = delete;
        int fd;
        std::atomic<bool> stop{false};
        std::thread frames;
        ~Owned()
        {
            close(fd);
            stop = true;
            if (frames.joinable())
                frames.join();
        }
    } owned(fd);
    owned.frames = std::thread([&] {
        while (!owned.stop.load())
        {
            app.rig.frame();
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
    });
    const auto unread = [fd] {
        int n = -1;
        return ioctl(fd, FIONREAD, &n) == 0 ? n : -1;
    };
    // the answers arrived whole, counted without reading them
    const auto answered = [&] {
        std::vector<char> peek(static_cast<std::size_t>(std::max(unread(), 0)) + 1);
        const ssize_t n = recv(fd, peek.data(), peek.size(), MSG_PEEK | MSG_DONTWAIT);
        return n <= 0 ? std::uint64_t{0} : static_cast<std::uint64_t>(std::count(peek.begin(), peek.begin() + n, '\n'));
    };
    bool dropped = false;
    long running = 0, ended = 0;   // the looks at the last call, counted and not answered
    for (std::uint64_t id = 1; id <= 2000 && !dropped; ++id)
    {
        const std::string ask = "{\"id\":" + std::to_string(id) + ",\"method\":\"call\",\"params\":{\"name\":\"get_build\"}}\n";
        REQUIRE(wire::sendAll(fd, ask.data(), ask.size()));
        // counted, then answered whole or dropped (a minute each: a hang, said as one)
        auto until = std::chrono::steady_clock::now() + std::chrono::seconds(60);
        while (app.link.view().calls < id && std::chrono::steady_clock::now() < until)
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        REQUIRE(app.link.view().calls >= id);
        until = std::chrono::steady_clock::now() + std::chrono::seconds(60);
        bool whole = false;
        running = ended = 0;
        while (!whole && !dropped && std::chrono::steady_clock::now() < until)
        {
            const McpLink::View v = app.link.view();
            whole = answered() >= id;
            dropped = !whole && v.connections == 0;
            if (!whole)
            {
                ++(v.running ? running : ended);
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
            }
        }
        REQUIRE((whole || dropped));
    }
    INFO("calls answered before the socket filled: " << app.link.view().calls << "; bytes unread: " << unread());
    REQUIRE(dropped);   // the answers filled the socket: the link gave up on one
    INFO("looks at the held call: " << running << " running, " << ended << " ended");
    CHECK(ended > running);   // ended before it is answered: 5 s of looks
}

TEST_CASE("assistant: a build's name that is not UTF-8 reaches Claude Desktop replaced, and the app lives (X-063)",
          "[assistant][sharedsim]")
{
    const LinkDir held("badname");
    App app("mcp-badname", held.path);
    app.rig.build().name = std::string("v8") + static_cast<char>(0xFF);
    // through Result::text(): valid JSON, the bad byte U+FFFD
    const Result direct = app.rig.call("get_status");
    const json parsed = json::parse(direct.text(), nullptr, false);
    REQUIRE(parsed.is_object());
    CHECK(parsed["build"] == "v8\xEF\xBF\xBD");
    // through the link and the bridge, as Claude Desktop sees it
    std::string why;
    REQUIRE(app.link.start(why));
    Bridge bridge(held.path);
    bridge.ask(&app.rig, 1, "initialize", {{"protocolVersion", "2025-11-25"}});
    const json r = bridge.ask(&app.rig, 2, "tools/call", {{"name", "get_status"}}, 10.0);
    REQUIRE(r.contains("result"));
    CHECK(toolResult(r)["build"] == "v8\xEF\xBF\xBD");
}

TEST_CASE("assistant: a whole build whose file name is not UTF-8 is listed replaced, and loading it says why it cannot (X-063)",
          "[assistant][sharedsim]")
{
    Rig rig("mcp-badstem");
    // a whole build in the owner's folder, its "name" taken away so that its file's stem is its name
    std::ifstream in(fs::path(TEE_SOURCE_DIR) / "content" / "builds" / "v8.json");
    std::stringstream text;
    text << in.rdbuf();
    json build = json::parse(text.str());
    build.erase("name");
    const std::string stem = std::string("v8") + static_cast<char>(0xFF);
    const fs::path folder = rig.user;
    {
        std::ofstream out(folder / (stem + ".json"));
        out << build.dump(2);
    }
    // The file system decides whether such a name exists at all (APFS, for one, refuses a name that is not UTF-8;
    // NTFS holds UTF-16, so on Windows the byte goes through the ANSI code page and the file is "v8ÿ", valid text):
    // made only if the folder now holds an entry whose name, as UTF-8 bytes, is exactly those bytes.
    bool made = false;
    std::error_code ec;
    for (const fs::directory_entry& e : fs::directory_iterator(folder, ec))
    {
        const std::u8string u = e.path().filename().u8string();
        made = made || std::string(u.begin(), u.end()) == stem + ".json";
    }
    if (!made)
    {
        // (On Windows such a name cannot exist: NTFS holds names as UTF-16, so bytes that are not UTF-8 become a valid
        // name on their way in. Its Windows-shaped twin, a name holding a lone surrogate, is B's case in
        // tests/shell/BuildFilesTest.cpp, with b-file-names-utf8.)
        WARN("this file system has no name of bytes that are not UTF-8 (NTFS holds UTF-16; APFS refuses them): nothing "
             "to list here; on Windows the same fault is a name with a lone surrogate (B's case) ("
             << folder.string() << ")");
        return;
    }
    const std::vector<json> listed = rig.allBuilds();
    bool seen = false;
    for (const json& b : listed)
        seen = seen || (b["name"].get<std::string>() == "v8\xEF\xBF\xBD" && b.contains("nameNote"));
    CHECK(seen);   // listed with U+FFFD where the bad byte is, and a note that the name changed
    CHECK(dumpText(json(listed)).find("v8\xEF\xBF\xBD") != std::string::npos);
    // Claude can only send the name back as it read it (U+FFFD), which is not the file's name: refused in words
    const Result load = rig.call("load_build", {{"name", "v8\xEF\xBF\xBD"}});
    CHECK(load.isError);
    INFO(load.text());
    CHECK(load.value["error"].get<std::string>().find("not valid text") != std::string::npos);
}

// ---- the list is never empty (the owner's report, 29 Nov: Claude Desktop said "no_tools" with the app connected) -----

namespace
{
    // The app's own list, as its end of the link answers the "tools" request (McpLink::toolList).
    json appListAt(const std::string& dir)
    {
        std::string why;
        const int fd = wire::connectTo(dir, why);
        INFO(why);
        REQUIRE(fd >= 0);
        const std::string ask = "{\"id\":1,\"method\":\"tools\"}\n";
        REQUIRE(wire::sendAll(fd, ask.data(), ask.size()));
        wire::Lines lines;
        std::string line;
        const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(10);
        while (!lines.next(line) && std::chrono::steady_clock::now() < until)
        {
            pollfd p{fd, POLLIN, 0};
            if (::poll(&p, 1, 5) > 0)
            {
                char buf[65536];
                const ssize_t n = read(fd, buf, sizeof buf);
                if (n <= 0)
                    break;
                lines.add(buf, static_cast<std::size_t>(n));
            }
        }
        close(fd);
        const json reply = json::parse(line, nullptr, false);
        REQUIRE(reply.is_object());
        return reply["result"]["tools"];
    }
}

TEST_CASE("assistant: tee-mcp lists every tool with no app at all, field for field the app's own list", "[assistant][sharedsim]")
{
    const LinkDir held("nolist");
    Bridge bridge(held.path);   // no app: nothing listens in this folder
    const json init = bridge.ask(nullptr, 1, "initialize", {{"protocolVersion", "2025-11-25"}}, 10.0);
    REQUIRE(init.contains("result"));
    const json listed = bridge.ask(nullptr, 2, "tools/list", json::object(), 10.0);
    REQUIRE(listed.contains("result"));
    const json& tools = listed["result"]["tools"];
    REQUIRE(tools.size() == 10);
    // a call with the app closed: refused in words that say what to ask the owner
    const json call = bridge.ask(nullptr, 3, "tools/call", {{"name", "get_status"}}, 10.0);
    REQUIRE(call.contains("result"));
    CHECK(call["result"]["isError"] == true);
    const std::string said = toolResult(call)["error"].get<std::string>();
    CHECK(said.find("not open") != std::string::npos);
    CHECK(said.find("ask the owner") != std::string::npos);
    // the app's own list, from its end of the link: the same, field for field
    App app("mcp-nolist", held.path);
    std::string why;
    REQUIRE(app.link.start(why));
    const json own = appListAt(held.path);
    REQUIRE(own.size() == tools.size());
    for (std::size_t i = 0; i < tools.size(); ++i)
    {
        INFO(tools[i].value("name", std::string()));
        CHECK(tools[i] == own[i]);
    }
}

TEST_CASE("assistant: the app arriving after the list changes nothing in it, and nothing is announced", "[assistant][sharedsim]")
{
    const LinkDir held("later");
    Bridge bridge(held.path);
    REQUIRE(bridge.ask(nullptr, 1, "initialize", {{"protocolVersion", "2025-11-25"}}, 10.0).contains("result"));
    bridge.send({{"jsonrpc", "2.0"}, {"method", "notifications/initialized"}});
    const json before = bridge.ask(nullptr, 2, "tools/list", json::object(), 10.0)["result"]["tools"];
    REQUIRE(before.size() == 10);
    App app("mcp-later", held.path);
    std::string why;
    REQUIRE(app.link.start(why));
    // no call made: the bridge finds the app by itself within a few seconds (the app's SETTINGS says "connected"),
    // and nothing comes unasked on its stdout (tee-mcp 0.2.3 sent list_changed within 2 s of finding the app)
    json unasked;
    const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(8);
    while (app.link.view().connections == 0 && unasked.is_null() && std::chrono::steady_clock::now() < until)
        unasked = bridge.next(&app.rig, 0.2);
    CHECK(app.link.view().connections == 1);
    unasked = unasked.is_null() ? bridge.next(&app.rig, 3.0) : unasked;
    INFO(unasked.dump());
    CHECK(unasked.is_null());
    // the link dropped (the app's switch off and on again): found again, still nothing said
    app.link.stop();
    REQUIRE(app.link.start(why));
    const auto again = std::chrono::steady_clock::now() + std::chrono::seconds(8);
    while (app.link.view().connections == 0 && unasked.is_null() && std::chrono::steady_clock::now() < again)
        unasked = bridge.next(&app.rig, 0.2);
    CHECK(app.link.view().connections == 1);
    CHECK(unasked.is_null());
    const json on = bridge.ask(&app.rig, 3, "tools/call", {{"name", "get_status"}}, 30.0);
    REQUIRE(on.contains("result"));
    CHECK(on["result"]["isError"] == false);
    CHECK(bridge.ask(&app.rig, 4, "tools/list", json::object(), 10.0)["result"]["tools"] == before);
    for (const json& m : bridge.seen)
        CHECK(m.value("method", "") != "notifications/tools/list_changed");
}

TEST_CASE("assistant: the units are said once, in set_fields and in tee-mcp's instructions, and they are the stored ones",
          "[assistant][sharedsim]")
{
    // the owner's report of 29 Nov: an agent converted millimetres to inches by hand because the app showed inches
    const std::string convention = kUnitsConvention;
    for (const char* said : {"never the unit the app displays", "73 mm is 0.073", "never inches or millimetres",
                             "6800 rpm is 712.1", "angle degrees", "62 % is 0.62"})
        CHECK(convention.find(said) != std::string::npos);
    // the examples are right
    CHECK(std::abs(6800.0 * 2.0 * 3.14159265358979323846 / 60.0 - 712.1) < 0.05);
    // set_fields says it, in the table both ends list
    const ToolInfo* set = nullptr;
    const std::vector<ToolInfo> table = toolTable();
    for (const ToolInfo& t : table)
        if (t.name == "set_fields")
            set = &t;
    REQUIRE(set != nullptr);
    CHECK(set->description.find(convention) != std::string::npos);
    // and tee-mcp's instructions, which an agent reads first: the convention, and no duplicate, delete or discard
    const LinkDir held("units");
    Bridge bridge(held.path);
    const json init = bridge.ask(nullptr, 1, "initialize", {{"protocolVersion", "2025-11-25"}}, 10.0);
    REQUIRE(init.contains("result"));
    const std::string instructions = init["result"].value("instructions", std::string());
    CHECK(instructions.find(convention) != std::string::npos);
    CHECK(instructions.find("No tool duplicates, deletes or overwrites a build") != std::string::npos);
    // what it says of angles and rotation is what the fields hold: a cam's centreline in degrees, a speed in rad/s
    Rig rig("mcp-units");
    const Fields& fields = rig.build().fields();
    const FieldInfo* centre = fields.find("spec.valve.inCentre");
    REQUIRE(centre != nullptr);
    CHECK(centre->quantity == "angle");
    REQUIRE(centre->hasRange());
    CHECK(*centre->minimum >= 30.0);    // tens of degrees, never radians
    CHECK(*centre->maximum <= 360.0);
    const FieldInfo* redline = fields.find("spec.engine.redlineSpeed");
    REQUIRE(redline != nullptr);
    CHECK(redline->quantity == "rotation");
    REQUIRE(redline->hasRange());
    CHECK(*redline->maximum > 300.0);    // rad/s: its top is 2500 (some 23,900 rpm), never tens of thousands as rpm
    CHECK(*redline->maximum < 3000.0);
}

TEST_CASE("assistant: Claude Desktop's engine call: a start or stop made is a card, one that pressed nothing is not",
          "[assistant][sharedsim]")
{
    const LinkDir heldDir("engine");
    FakeKey key;
    Limits limits;
    limits.engineSeconds = 1.0;   // a start that never catches runs its limit out: on real time, as the app's (X-064)
    App app("mcp-engine", heldDir.path, -1, key.hands(), limits, [] { return realSeconds(); });
    std::string why;
    REQUIRE(app.link.start(why));
    Bridge bridge(heldDir.path);
    bridge.ask(&app.rig, 1, "initialize",
               {{"protocolVersion", "2025-06-18"}, {"capabilities", json::object()},
                {"clientInfo", {{"name", "test"}, {"version", "0"}}}});
    bridge.send({{"jsonrpc", "2.0"}, {"method", "notifications/initialized"}});

    const json start = bridge.ask(&app.rig, 2, "tools/call", {{"name", "engine"}, {"arguments", {{"action", "start"}}}});
    REQUIRE(start.contains("result"));
    CHECK(start["result"]["isError"] == false);
    CHECK(toolResult(start)["engine"] == "running");
    std::vector<Card> cards = app.cards.list();
    REQUIRE(cards.size() == 1);
    CHECK(cards[0].tool == "engine");
    CHECK(cards[0].summary == "started the engine");
    CHECK(cards[0].step == 0);   // no Undo: a start is no change to the build

    // already running: nothing pressed, no card; and the status line's count is of field changes only
    bridge.ask(&app.rig, 3, "tools/call", {{"name", "engine"}, {"arguments", {{"action", "start"}}}});
    CHECK(app.cards.list().size() == 1);
    const json stop = bridge.ask(&app.rig, 4, "tools/call", {{"name", "engine"}, {"arguments", {{"action", "stop"}}}});
    CHECK(toolResult(stop)["engine"] == "stopped");
    cards = app.cards.list();
    REQUIRE(cards.size() == 2);
    CHECK(cards[1].summary == "stopped the engine");
    CHECK(key.released.size() == 2);

    // a card says what happened: none for a start that did not start, none when the owner took the key
    key.starts = false;
    const json failed = bridge.ask(&app.rig, 5, "tools/call", {{"name", "engine"}, {"arguments", {{"action", "start"}}}});
    CHECK(failed["result"]["isError"] == true);
    CHECK(app.cards.list().size() == 2);
    key.now = "stopped";
    key.target.clear();
    key.starts = true;
    key.owner = true;
    key.settle = 1000000;
    const json taken = bridge.ask(&app.rig, 6, "tools/call", {{"name", "engine"}, {"arguments", {{"action", "start"}}}});
    CHECK(toolResult(taken)["taken"] == true);
    CHECK(app.cards.list().size() == 2);
}

#endif
