// assistant/include/tee/assistant/Chat.h: the in-app chat by the owner's API key (docs/plan/w3-a-assistant.md, "The key
// path"): the conversation, its turn loop over the Messages API, and ChatPort, what its view polls.
//
// The request (checked line by line against the Claude API reference at the time of writing, through the claude-api
// skill's raw-HTTP guidance; C++ has no official SDK), each line said once, in Chat.cpp's buildRequest:
//   POST {url}, headers content-type, x-api-key (the key: only here, never logged or kept elsewhere),
//   anthropic-version 2026-10-21, anthropic-beta server-side-fallback-2026-07-01;
//   body: model (kDefaultModel, the one constant), max_tokens, stream true, system (byte-stable for the chat's life),
//   tools (the tool table's, plus ask_user; byte-stable), messages, cache_control ephemeral (the API places it on the
//   last cacheable block), thinking {type adaptive, display summarized} (the model always thinks; the summary gives the
//   panel something to show during the wait, where the default display streams empty thinking blocks),
//   output_config.effort, fallbacks "default". No tool_choice (forced tool use is refused by the model), no sampling
//   parameters, no thinking budget (refused by the model).
//
// The loop's rules, each tested on a scripted transport (tests/assistant/ChatTest.cpp):
//   - the app's state rides in the newest user message only; the system prompt never changes;
//   - every block the model returns is appended back unchanged (thinking and its signature included): the history is
//     append-only. After a fallback, the blocks the reference says to omit before the last fallback block (thinking,
//     redacted_thinking, tool_use, unknown model-internal ones) are omitted when the message is echoed;
//   - a tool's input is parsed strictly and validated against its schema (Tools.h) before it runs; invalid JSON is
//     answered with an INVALID_JSON error result, never run;
//   - nothing runs after max_tokens or a refusal: a refusal's partial reply is dropped whole; a reply cut at max_tokens
//     is kept and each of its tool calls answered "not run";
//   - on cancel the partial reply is dropped whole, and every tool call already appended gets a result;
//   - an empty reply is never appended (TestingPlayground's chat-audit TURN-2);
//   - retries: 408, 409, 429, 500, 502, 503, 504, 529, a broken connection, an error event mid-stream (overloaded or
//     api_error), unless x-should-retry is false or a 429 is the spend cap; retry-after honoured up to a ceiling (above
//     it: refused, with when to try again); at most `attempts` in all. A retry repeats the round from the start: nothing
//     of a failed attempt is kept;
//   - a turn's limits: the tools' Turn (calls, seconds, result bytes) and the output tokens; one driver at a time
//     (Claude Desktop's calls refuse the chat while they run, and the other way round).
//   - compaction on demand (docs/plan/w3-a-compaction.md, the API's compaction-on-demand page): when the last
//     response's usage (input, both cache counts, output) reached `compactAtTokens`, the owner's next turn first sends
//     the history so far with a top-level "compaction" member (and without "fallbacks"), beta compact-2026-09-04 alone.
//     The returned block, kept as it came, replaces the summarized messages, first in what is sent; the last turn is
//     kept word for word when it follows an assistant message and is small. Every later request carries the beta.
//     A failure (an error, a 200 without the block) leaves the history whole, says the service's reason once, and the
//     next try waits for `compactRetryTokens` more.
//
// Threads: ChatPort's methods from the frame's (the view's) thread; the turn on a worker of the chat's own.
#pragma once

#include "tee/assistant/Tools.h"
#include "tee/assistant/Transport.h"

#include <nlohmann/json.hpp>

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

namespace tee
{
    class Fields;
}

namespace tee::assistant
{
    // The default model: the one place a model id is written (the owner's answer 5, 25 Nov).
    inline constexpr const char* kDefaultModel = "claude-opus-5-5";
    inline constexpr const char* kApiUrl = "https://api.anthropic.com/v1/messages";
    inline constexpr const char* kApiVersion = "2026-10-21";
    inline constexpr const char* kFallbackBeta = "server-side-fallback-2026-07-01";
    inline constexpr const char* kCompactBeta = "compact-2026-09-04";
    // The environment variable that sets the compaction trigger, in tokens, for a deliberate check (read once, when
    // the session is made: docs/handoffs/a-owner-compaction-check.md); below the floor it is raised to it, so that it
    // cannot fire every turn.
    inline constexpr const char* kCompactAtVariable = "TEE_CHAT_COMPACT_AT";
    inline constexpr long long kCompactFloorTokens = 30000;
    // The trigger from the environment, else `fallback`: a whole positive number of tokens, raised to the floor.
    long long compactAtFromEnvironment(long long fallback);

    // One line of the conversation as the view shows it.
    struct ChatItem
    {
        enum class Kind
        {
            User,
            Assistant,      // Claude's words (streaming while the reply comes)
            Tool,           // a tool Claude used: its name and what came of it
            Notice,         // the chat's own words: a refusal, a cut reply, an error, a limit, a cancel
            Thinking,       // a summary of Claude's thinking (streaming while it comes; empty while none is given)
        };
        Kind kind = Kind::Notice;
        std::string text;
        std::string tool;               // Kind::Tool
        bool error = false;             // Kind::Tool and Kind::Notice
        bool streaming = false;         // Kind::Assistant, while it arrives
    };

    // What the chat's view needs (TestingPlayground's ChatPort, in shape): it polls revision() each frame and reads
    // the rest when it moved.
    class ChatPort
    {
    public:
        virtual ~ChatPort() = default;
        virtual std::uint64_t revision() const = 0;
        virtual std::vector<ChatItem> items() const = 0;
        virtual bool busy() const = 0;                       // a turn runs
        virtual bool ready(std::string& why) const = 0;      // a message could be sent now (a key, a transport)
        virtual bool send(const std::string& text, std::string& why) = 0;
        virtual void stop() = 0;                             // the turn running cancelled
        virtual std::string question() const = 0;           // Claude's question waiting for the owner ("" none)
        virtual bool answer(const std::string& text) = 0;    // the owner's answer to it
        // A new chat: the conversation (what is sent, and what is shown) emptied. A turn running is stopped, and the
        // chat empties once it has ended (never under it).
        // (Defaults: nothing to clear, nothing returned, so a port that predates them still compiles.)
        virtual void clear() {}
        virtual bool canClear() const { return false; }      // there is something to clear (or a turn to stop first)
        // A message handed back to the owner's box, once ("" none): one the API could not take (the conversation is
        // longer than Claude can read), so that it is not lost.
        virtual std::string takeReturned() { return {}; }
    };

    struct ChatOptions
    {
        std::string url = kApiUrl;
        std::string model = kDefaultModel;
        int maxTokens = 32000;
        std::string effort = "medium";
        int attempts = 3;                       // tries of one round in all
        double retryCeilingSeconds = 30.0;      // a retry-after above it is not waited for
        long long turnOutputTokens = 200000;    // output tokens of a turn in all
        int continuations = 5;                  // pause_turn resumes in one turn
        double askSeconds = 300.0;              // the owner's answer to ask_user
        long long compactAtTokens = 200000;     // the last response's usage that makes the next turn compact first
        long long compactRetryTokens = 50000;   // after a failed compaction: this much more before the next try
        std::size_t keepTailBytes = 150 * 1024; // the last turn is kept word for word only when it is this small
        // Why there is no transport, or no key store, in this build (the platform's own words: "the chat by API key is
        // for macOS and Linux in this version"); ready() says it rather than asking for a key it could not keep.
        std::string noTransportWhy;
        std::string noKeyStoreWhy;
        // Why there is no key now, when the key function gives none ("" : none is saved): "reading your saved key...",
        // or that it could not be read. May be empty.
        std::function<std::string()> keyWhy;
        // Waits `seconds` unless `cancel` is raised first (tests give one that does not wait). Empty: the real clock.
        std::function<void(double seconds, const std::atomic<bool>& cancel)> sleep;
    };

    class Chat final : public ChatPort
    {
    public:
        // `key`: the owner's key, read when a request is made (KeyStore.h); empty string: none. `systemPrompt`: fixed
        // for the chat's life (systemPromptFor). `clock`: real time, seconds, for a turn's limit (empty: Tools::now).
        Chat(Tools& tools, Drivers& drivers, Transport* transport, std::function<std::string()> key,
             std::string systemPrompt, std::function<double()> clock, ChatOptions options = {});
        ~Chat() override;
        Chat(const Chat&) = delete;
        Chat& operator=(const Chat&) = delete;

        std::uint64_t revision() const override;
        std::vector<ChatItem> items() const override;
        bool busy() const override;
        bool ready(std::string& why) const override;
        bool send(const std::string& text, std::string& why) override;
        void stop() override;
        std::string question() const override;
        bool answer(const std::string& text) override;
        void clear() override;
        bool canClear() const override;
        std::string takeReturned() override;

        // Something the panel shows changed outside a turn (the saved key read): laid out again. Any thread.
        void refresh();
        // Tests: the transport the chat uses in place of the one it was made with (and the reason there was none goes
        // with it). Before the chat is used.
        void useTransport(Transport* transport);

        // The history as it would be sent (a copy), for tests and for nothing else.
        nlohmann::json history() const;
        // The same in the order it is sent, key for key (the API's own order for what Claude wrote).
        nlohmann::ordered_json historyAsSent() const;
        // Waits for the turn to end (tests).
        void wait();

    private:
        struct Round;
        void turn(std::string text);
        void turnBody(std::string text);
        bool round(Round& r, const std::string& requestBody, const std::string& beta);
        std::string buildRequest() const;
        // The request's body for these messages: the chat's own, or (compaction) the compaction request's.
        std::string requestBody(const nlohmann::ordered_json& messages, bool compaction) const;
        // The history from `from` to `to`, as it is sent (assistant messages echoed). mutex_ held.
        nlohmann::ordered_json messagesLocked(std::size_t from, std::size_t to) const;
        // The anthropic-beta header of an ordinary request: with the compaction beta while a block is in the history.
        std::string betaHeader() const;
        // Before the owner's message is added: compacts when due. False: the owner stopped it (nothing changed).
        bool compactIfDue();
        nlohmann::json toolDefinitions() const;
        Result runTool(Turn& t, const std::string& name, const nlohmann::json& input, bool inputValid,
                       const std::string& rawInput);
        void add(ChatItem item);
        void notice(const std::string& text, bool error = true);
        void sleepFor(double seconds);

        Tools& tools_;
        Drivers& drivers_;
        Transport* transport_;
        std::function<std::string()> key_;
        const std::string system_;
        std::function<double()> clock_;
        ChatOptions options_;
        const std::string toolsJson_;           // made once: byte-stable

        mutable std::mutex mutex_;
        // What is sent, in the API's own key order for what Claude wrote (a tool call's input as it was streamed): an
        // earlier message is sent again byte for byte, never re-sorted (preserved thinking's check of earlier messages).
        nlohmann::ordered_json history_ = nlohmann::ordered_json::array();
        std::vector<ChatItem> items_;
        std::uint64_t revision_ = 0;
        std::string question_;
        std::string answer_;
        bool answered_ = false;
        bool busy_ = false;
        bool clearAfter_ = false;               // clear() during a turn: emptied when it ends
        std::string returned_;                  // for the owner's box (takeReturned)
        long long lastTotal_ = 0;               // the last whole response's usage: input, both caches, output
        long long retryAt_ = 0;                 // after a failed compaction: no new try below this
        bool compactNoticeShown_ = false;       // a failure's notice, once per chat
        void clearLocked();                     // (mutex_ held)

        std::atomic<bool> cancel_{false};
        std::thread worker_;
    };

    // This app's system prompt: what the app is, how to work (change little, say what changed, tell measured from
    // assumed), and the build's sections with their fields' labels, from the program's Schema. Fixed for a chat's life.
    std::string systemPromptFor(const Fields& fields);

    // Server-sent events, a line at a time: each whole event (its type and data) handed on.
    class SseParser
    {
    public:
        // `onEvent(type, data)`; returning false stops the parse.
        bool feed(std::string_view bytes, const std::function<bool(const std::string&, const std::string&)>& onEvent);

    private:
        std::string line_, event_, data_;
        bool hasData_ = false;
    };

    // A message's content echoed back after a fallback (the reference's rule): before the last "fallback" block,
    // thinking, redacted_thinking, tool_use and any block type not known to be the conversation's own are omitted;
    // the fallback block stays where it is; everything after it is kept. Without a fallback block: unchanged.
    nlohmann::json echoContent(const nlohmann::json& content);
    nlohmann::ordered_json echoContent(const nlohmann::ordered_json& content);   // (the same, keys in their order)
}
