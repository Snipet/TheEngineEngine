// tests/assistant/view/ChatViewTest.cpp: the key chat's panel (assistant/view/ChatView.h) over a made-up ChatPort: what
// it shows (the empty chat's why and its Add a key, the conversation with markdown, tool rows and notices, Claude's
// question), what typing, Enter, Send and Stop do, and that it lays out again only when the port moved. Pictures from
// FunkGui's software rasteriser go to out/assistant/ (nobody here has a display); no golden is kept.
#include "ChatView.h"

#include <funkgui/canvas/Canvas.h>
#include <funkgui/canvas/SoftRaster.h>
#include <funkgui/core/Theme.h>
#include <funkgui/text/FontService.h>

#include "kit/gui/ProseFace.h"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <filesystem>
#include <string>
#include <vector>

using namespace tee::assistant;
using tee::assistant::view::ChatView;

namespace
{
    struct FakePort final : ChatPort
    {
        std::uint64_t rev = 1;
        std::vector<ChatItem> list;
        bool isBusy = false, canChat = true;
        std::string why = "no API key is saved: add one in the chat's settings";
        std::string asked;
        std::vector<std::string> sent, answers;
        int stops = 0;
        mutable int reads = 0;
        bool refuse = false;

        std::uint64_t revision() const override { return rev; }
        std::vector<ChatItem> items() const override
        {
            ++reads;
            return list;
        }
        bool busy() const override { return isBusy; }
        bool ready(std::string& w) const override
        {
            if (!canChat)
                w = why;
            return canChat;
        }
        bool send(const std::string& text, std::string& w) override
        {
            if (refuse)
            {
                w = "Claude is still answering: stop it or wait";
                return false;
            }
            sent.push_back(text);
            return true;
        }
        void stop() override { ++stops; }
        int clears = 0;
        std::string returned;
        void clear() override
        {
            ++clears;
            list.clear();
            ++rev;
        }
        bool canClear() const override { return isBusy || !list.empty(); }
        std::string takeReturned() override
        {
            std::string r;
            r.swap(returned);
            return r;
        }
        std::string question() const override { return asked; }
        bool answer(const std::string& text) override
        {
            answers.push_back(text);
            asked.clear();
            ++rev;
            return true;
        }
        void add(ChatItem::Kind k, std::string text, bool error = false, std::string tool = {})
        {
            ChatItem i;
            i.kind = k;
            i.text = std::move(text);
            i.error = error;
            i.tool = std::move(tool);
            list.push_back(std::move(i));
            ++rev;
        }
    };

    void tick(ChatView& v)
    {
        v.tick(1.0f / 60.0f, false, true, {-1.0e4f, -1.0e4f});
    }

    void typeText(ChatView& v, const std::string& s)
    {
        for (const char c : s)
        {
            funkgui::KeyEvent e;
            if (c == ' ')
                e.key = funkgui::Key::space;
            else
            {
                e.key = funkgui::Key::character;
                e.ch = static_cast<char32_t>(c);
            }
            v.type(e);
        }
    }

    void key(ChatView& v, funkgui::Key k)
    {
        funkgui::KeyEvent e;
        e.key = k;
        v.type(e);
    }

    // The view drawn by the software rasteriser.
    funkgui::Image render(const ChatView& v, int w, int h)
    {
        const funkgui::Theme th = funkgui::Theme::graphite();
        const auto& atlas = funkgui::FontService::get().atlas();
        funkgui::Canvas c(atlas);
        funkgui::FrameInfo info;
        info.logicalW = w;
        info.logicalH = h;
        info.clear = th.ground;
        c.begin(info);
        v.draw(c, th, false);
        const funkgui::PrimList& frame = c.end();
        REQUIRE(frame.rejected == 0);                        // no Canvas call refused (tests/ui/Frames.h says why)
        return funkgui::rasterise(frame, atlas);
    }

    // The pixels inside `r` that differ between two pictures of the same size.
    std::size_t differing(const funkgui::Image& a, const funkgui::Image& b, const funkgui::Rect& r)
    {
        REQUIRE(a.w == b.w);
        REQUIRE(a.h == b.h);
        const float sx = static_cast<float>(a.w) / 420.0f;   // (the pictures here are 420 logical points wide)
        std::size_t n = 0;
        for (int y = static_cast<int>(r.y * sx); y < static_cast<int>(r.bottom() * sx) && y < a.h; ++y)
            for (int x = static_cast<int>(r.x * sx); x < static_cast<int>(r.right() * sx) && x < a.w; ++x)
            {
                const std::size_t i = (static_cast<std::size_t>(y) * static_cast<std::size_t>(a.w) + static_cast<std::size_t>(x)) * 4;
                if (a.rgba[i] != b.rgba[i] || a.rgba[i + 1] != b.rgba[i + 1] || a.rgba[i + 2] != b.rgba[i + 2])
                    ++n;
            }
        return n;
    }

    // The view drawn by the software rasteriser, written to out/assistant/<name>.png; the count of pixels not the ground.
    std::size_t picture(const ChatView& v, const std::string& name, int w, int h)
    {
        const funkgui::Theme th = funkgui::Theme::graphite();
        const auto& atlas = funkgui::FontService::get().atlas();
        funkgui::Canvas c(atlas);
        funkgui::FrameInfo info;
        info.logicalW = w;
        info.logicalH = h;
        info.clear = th.ground;
        c.begin(info);
        v.draw(c, th, false);
        const funkgui::PrimList& frame = c.end();
        REQUIRE(frame.rejected == 0);                        // no Canvas call refused (tests/ui/Frames.h says why)
        const funkgui::Image img = funkgui::rasterise(frame, atlas);
        const std::filesystem::path dir = std::filesystem::path(TEE_SOURCE_DIR) / "out" / "assistant";
        std::filesystem::create_directories(dir);
        funkgui::writePng(img, (dir / (name + ".png")).string().c_str());
        std::size_t inked = 0;
        for (std::size_t i = 0; i + 3 < img.rgba.size(); i += 4)
            if (img.rgba[i] != th.ground.r || img.rgba[i + 1] != th.ground.g || img.rgba[i + 2] != th.ground.b)
                ++inked;
        return inked;
    }
}

TEST_CASE("assistant: the chat panel, empty: why it cannot chat yet, and its Add a key", "[assistant][view]")
{
    FakePort port;
    port.canChat = false;
    int dialogs = 0;
    ChatView v({[&] { ++dialogs; }});
    v.attach(&port);
    v.setBounds({0.0f, 0.0f, 420.0f, 560.0f});
    tick(v);
    CHECK(v.shownText().find("no API key") != std::string::npos);
    REQUIRE(v.centreOfAddKey().has_value());
    v.press(*v.centreOfAddKey());
    CHECK(dialogs == 1);
    CHECK(picture(v, "chat-empty", 420, 560) > 1000);
    // the button is drawn where it is pressed: its place differs from the same chat with no key dialog to offer (no
    // button), over most of its area (the words' line above it is not in it)
    {
        const auto button = v.addKeyButton();
        REQUIRE(button.has_value());
        ChatView bare({});
        bare.attach(&port);
        bare.setBounds({0.0f, 0.0f, 420.0f, 560.0f});
        tick(bare);
        CHECK_FALSE(bare.addKeyButton().has_value());
        CHECK_FALSE(bare.centreOfAddKey().has_value());
        const std::size_t changed = differing(render(v, 420, 560), render(bare, 420, 560), *button);
        INFO("pixels of the button's place that differ: " << changed);
        CHECK(changed > static_cast<std::size_t>(button->w * button->h * 0.5f));
        // a press beside it, in the words, opens nothing
        v.press({button->right() + 40.0f, button->centreY()});
        CHECK(dialogs == 1);
        std::vector<funkgui::A11yItem> a11y;
        v.accessibility(a11y);
        CHECK(std::any_of(a11y.begin(), a11y.end(), [](const funkgui::A11yItem& i) { return i.title == "Add a key"; }));
    }
    // with a key: what the chat is for, and no dialog on a press
    port.canChat = true;
    ++port.rev;
    tick(v);
    CHECK(v.shownText().find("Ask Claude about the engine") != std::string::npos);
    CHECK_FALSE(v.addKeyButton().has_value());   // nothing to add: no button
    v.press({60.0f, 60.0f});
    CHECK(dialogs == 1);
}

TEST_CASE("assistant: the chat panel's New chat: drawn when there is a conversation, and it empties it", "[assistant][view]")
{
    FakePort port;
    ChatView v({[] {}});
    v.attach(&port);
    v.setBounds({0.0f, 0.0f, 420.0f, 560.0f});
    tick(v);
    CHECK_FALSE(v.newChatButton().has_value());   // nothing to clear: no row, the empty chat as it was
    port.add(ChatItem::Kind::User, "What does the cam do?");
    port.add(ChatItem::Kind::Assistant, "It sets when the valves open.");
    tick(v);
    const auto button = v.newChatButton();
    REQUIRE(button.has_value());
    // drawn: its place differs from the same panel with nothing to clear
    {
        FakePort none;
        ChatView bare({[] {}});
        bare.attach(&none);
        bare.setBounds({0.0f, 0.0f, 420.0f, 560.0f});
        tick(bare);
        const std::size_t changed = differing(render(v, 420, 560), render(bare, 420, 560), *button);
        INFO("pixels of the button's place that differ: " << changed);
        CHECK(changed > static_cast<std::size_t>(button->w * button->h * 0.5f));
    }
    std::vector<funkgui::A11yItem> a11y;
    v.accessibility(a11y);
    CHECK(std::any_of(a11y.begin(), a11y.end(), [](const funkgui::A11yItem& i) { return i.title == "New chat"; }));
    v.press({button->centreX(), button->centreY()});
    CHECK(port.clears == 1);
    tick(v);
    CHECK(v.shownText().find("valves") == std::string::npos);
    CHECK_FALSE(v.newChatButton().has_value());
    // a message handed back (the API could not take it) lands in the empty box, and not over what the owner typed
    port.returned = "my long question";
    port.add(ChatItem::Kind::Notice, "This conversation is now longer than Claude can read.", true);
    tick(v);
    CHECK(v.draft() == "my long question");
    v.setDraft("typed since");
    port.returned = "older";
    ++port.rev;
    tick(v);
    CHECK(v.draft() == "typed since");
}

TEST_CASE("assistant: the chat panel shows the conversation: markdown answers, tool rows, notices", "[assistant][view]")
{
    FakePort port;
    port.add(ChatItem::Kind::User, "Raise the idle a little");
    port.add(ChatItem::Kind::Assistant,
             "I changed **engine.idleTrim** from 0 to 50.\n\n- measured: idle at `812 rpm`\n- assumed: smoother\n\n"
             "```\nengine.idleTrim 50\n```");
    port.add(ChatItem::Kind::Tool, "done", false, "set_fields");
    port.add(ChatItem::Kind::Tool, "the build has no field \"x\"", true, "describe_field");
    port.add(ChatItem::Kind::Notice, "Claude declined this request (cyber)", true);
    ChatView v({});
    v.attach(&port);
    v.setBounds({0.0f, 0.0f, 420.0f, 560.0f});
    tick(v);
    const std::string s = v.shownText();
    INFO(s);
    CHECK(s.find("you: Raise the idle a little") != std::string::npos);
    CHECK(s.find("engine.idleTrim") != std::string::npos);
    CHECK(s.find("**") == std::string::npos);   // the marks are read, not shown
    CHECK(s.find("tool: set_fields: done") != std::string::npos);
    CHECK(s.find("tool (error): describe_field:") != std::string::npos);
    CHECK(s.find("note (error): Claude declined") != std::string::npos);
    CHECK(picture(v, "chat-conversation", 420, 560) > 5000);
}

TEST_CASE("assistant: the chat panel's box: typing, Enter sends, a refusal shown as its hint", "[assistant][view]")
{
    FakePort port;
    ChatView v({});
    v.attach(&port);
    v.setBounds({0.0f, 0.0f, 420.0f, 560.0f});
    tick(v);
    typeText(v, "What is open?");
    CHECK(v.draft() == "What is open?");
    key(v, funkgui::Key::backspace);
    CHECK(v.draft() == "What is open");
    key(v, funkgui::Key::enter);
    REQUIRE(port.sent.size() == 1);
    CHECK(port.sent[0] == "What is open");
    CHECK(v.draft().empty());
    // refused: the draft kept, the why as the box's hint
    port.refuse = true;
    typeText(v, "Again");
    v.press(*v.centreOfSend());
    CHECK(port.sent.size() == 1);
    CHECK(v.draft() == "Again");
    CHECK(v.hint().find("still answering") != std::string::npos);
    // a non-ASCII character typed is kept whole (UTF-8), and goes back whole
    port.refuse = false;
    v.setDraft("");
    funkgui::KeyEvent e;
    e.key = funkgui::Key::character;
    e.ch = U'é';
    v.type(e);
    CHECK(v.draft() == "\xC3\xA9");
    key(v, funkgui::Key::backspace);
    CHECK(v.draft().empty());
}

TEST_CASE("assistant: the chat panel while Claude answers: Stop, by the button and by Escape", "[assistant][view]")
{
    FakePort port;
    port.add(ChatItem::Kind::User, "Tell me a story");
    port.isBusy = true;
    ChatView v({});
    v.attach(&port);
    v.setBounds({0.0f, 0.0f, 420.0f, 560.0f});
    tick(v);
    v.press(*v.centreOfSend());
    CHECK(port.stops == 1);
    key(v, funkgui::Key::escape);
    CHECK(port.stops == 2);
    CHECK(port.sent.empty());
}

TEST_CASE("assistant: the chat panel puts Claude's question over the box, and Enter answers it", "[assistant][view]")
{
    FakePort port;
    port.add(ChatItem::Kind::User, "Load a build");
    port.asked = "Which build: the V8 or the V10?";
    ++port.rev;
    ChatView v({});
    v.attach(&port);
    v.setBounds({0.0f, 0.0f, 420.0f, 560.0f});
    tick(v);
    CHECK(v.shownText().find("question: Claude asks: Which build") != std::string::npos);
    typeText(v, "the V10");
    key(v, funkgui::Key::enter);
    REQUIRE(port.answers.size() == 1);
    CHECK(port.answers[0] == "the V10");
    CHECK(port.sent.empty());
    tick(v);
    CHECK(v.shownText().find("question:") == std::string::npos);
}

TEST_CASE("assistant: the chat panel lays out again only when the port moved, and follows the end", "[assistant][view]")
{
    FakePort port;
    ChatView v({});
    v.attach(&port);
    v.setBounds({0.0f, 0.0f, 420.0f, 300.0f});
    tick(v);
    const int reads = port.reads;
    for (int i = 0; i < 10; ++i)
        tick(v);
    CHECK(port.reads == reads);   // nothing moved: nothing read
    for (int i = 0; i < 30; ++i)
        port.add(i % 2 == 0 ? ChatItem::Kind::User : ChatItem::Kind::Assistant, "line " + std::to_string(i));
    tick(v);
    CHECK(port.reads == reads + 1);
    CHECK(v.contentHeight() > 300.0f);
    CHECK(v.atEnd());
    CHECK(picture(v, "chat-long", 420, 300) > 3000);
}

TEST_CASE("assistant: the chat panel is honest about the wait: thinking, and working, shown", "[assistant][view]")
{
    FakePort port;
    port.add(ChatItem::Kind::User, "Why is the torque low at 2000 rpm?");
    port.isBusy = true;
    ChatView v({});
    v.attach(&port);
    v.setBounds({0.0f, 0.0f, 420.0f, 560.0f});
    tick(v);
    CHECK(v.shownText().find("Claude is working") != std::string::npos);   // nothing of Claude's yet
    ChatItem t;
    t.kind = ChatItem::Kind::Thinking;
    t.streaming = true;
    port.list.push_back(t);
    ++port.rev;
    tick(v);
    CHECK(v.shownText().find("thinking: Thinking...") != std::string::npos);   // thinking, no summary yet
    port.list.back().text = "Reading the cam timing and the intake's length.";
    ++port.rev;
    tick(v);
    CHECK(v.shownText().find("Thinking: Reading the cam timing") != std::string::npos);
    CHECK(v.shownText().find("Claude is working") == std::string::npos);
    // its hover help, as every widget of the frame has
    std::string title, body;
    funkgui::Rect anchor;
    REQUIRE(v.help(title, body, anchor));
    CHECK(title == "Chat with Claude");
    CHECK(body.find("Undo") != std::string::npos);
    CHECK(picture(v, "chat-thinking", 420, 560) > 1000);
}

namespace
{
    // The view's frame as recorded (what a sink would draw), for its counts.
    struct Recorded
    {
        uint32_t missing = 0, rejected = 0;
        std::size_t proseRuns = 0, codeRuns = 0, otherRuns = 0;
    };

    Recorded record(const ChatView& v, int w, int h)
    {
        const funkgui::Theme th = funkgui::Theme::graphite();
        funkgui::Canvas c(funkgui::FontService::get().atlas());
        funkgui::FrameInfo info;
        info.logicalW = w;
        info.logicalH = h;
        info.clear = th.ground;
        c.begin(info);
        v.draw(c, th, false);
        const funkgui::PrimList& pl = c.end();
        Recorded r;
        r.missing = pl.missingGlyphs;
        r.rejected = pl.rejected;
        for (const funkgui::TextRun& run : pl.textRuns)
            (run.font == tee::ui::prose::face() ? r.proseRuns : run.font == tee::ui::prose::codeFace() ? r.codeRuns : r.otherRuns)++;
        return r;
    }
}

TEST_CASE("assistant: the chat keeps UTF-8 whole, and marks what no face draws, never dropping it", "[assistant][view]")
{
    REQUIRE(tee::ui::prose::face() != 0);
    FakePort port;
    port.add(ChatItem::Kind::User, "Caf\u00E9 at 85 \u00B0C \u2014 \u201Cwarm\u201D?");
    port.add(ChatItem::Kind::Assistant,
             "The idle **rises** \u2192 850 rpm (\u2264 900, \u2248 3 %). Ratio \u03B3 \u2248 1.35, torque \u221D p. \u6F22 \U0001F642\n\n"
             "```\nidle = 850 // caf\u00E9 \u2014 ok\n```");
    port.add(ChatItem::Kind::Notice, "bad \xFF byte");
    ChatView v({});
    v.attach(&port);
    v.setBounds({0.0f, 0.0f, 420.0f, 560.0f});
    tick(v);
    typeText(v, "x");
    for (const char32_t ch : { U'\u00E9', U'\u00B0', U'\u2192' })
    {
        funkgui::KeyEvent e;
        e.key = funkgui::Key::character;
        e.ch = ch;
        v.type(e);
    }
    CHECK(v.draft() == "x\u00E9\u00B0\u2192");
    const std::string s = v.shownText();
    INFO(s);
    // kept as themselves (Inter, or the bundled face for the signs Inter lacks)
    CHECK(s.find("Caf\u00E9 at 85 \u00B0C \u2014 \u201Cwarm\u201D?") != std::string::npos);
    CHECK(s.find("\u2192 850 rpm (\u2264 900, \u2248 3 %)") != std::string::npos);
    // Greek and the signs drawn (the step 3 ruling); marked, never dropped: what no face draws, and a malformed byte
    CHECK(s.find("Ratio \u03B3 \u2248 1.35") != std::string::npos);
    CHECK(s.find("torque [U+221D] p") != std::string::npos);
    CHECK(s.find("[U+6F22] [U+1F642]") != std::string::npos);
    CHECK(s.find("bad [?] byte") != std::string::npos);
    // drawn: nothing missing, nothing refused, prose in the prose face and code in the code face
    const Recorded r = record(v, 420, 560);
    CHECK(r.missing == 0);
    CHECK(r.rejected == 0);
    CHECK(r.proseRuns > 0);
    CHECK(r.codeRuns > 0);
    CHECK(r.otherRuns == 0);
    CHECK(picture(v, "chat-unicode", 420, 560) > 5000);
}

TEST_CASE("assistant: the chat wraps prose by measure, not by counting characters", "[assistant][view]")
{
    REQUIRE(tee::ui::prose::face() != 0);
    namespace md = tee::assistant::view::markdown;
    const md::Metrics m;
    // forty narrow words and forty wide ones, each word the same number of characters: in a proportional face the
    // narrow ones take fewer lines (in columns they took the same)
    std::string narrow, wide;
    for (int i = 0; i < 40; ++i)
    {
        narrow += "iiil ";
        wide += "MMWW ";
    }
    md::Layout a, b;
    const float ya = md::flow(a, m, narrow, md::Role::body, 0.0f, 300.0f, 0.0f, 19.0f, false);
    const float yb = md::flow(b, m, wide, md::Role::body, 0.0f, 300.0f, 0.0f, 19.0f, false);
    CHECK(ya < 0.5f * yb);
    // and no line is wider than the column
    for (const md::Layout* l : { &a, &b })
        for (const md::Span& sp : l->spans)
            CHECK(sp.x + m.width(sp.text, sp.role) <= 300.0f + 0.01f);
    // a word longer than the line is broken at a codepoint, never inside a UTF-8 sequence
    md::Layout c;
    std::string longWord;
    for (int i = 0; i < 60; ++i)
        longWord += "\u00E9";
    md::flow(c, m, longWord, md::Role::body, 0.0f, 100.0f, 0.0f, 19.0f, false);
    REQUIRE(c.spans.size() > 1);
    std::string joined;
    for (const md::Span& sp : c.spans)
    {
        CHECK(sp.x + m.width(sp.text, sp.role) <= 100.0f + 0.01f);
        CHECK(tee::ui::prose::proseText(sp.text) == sp.text);   // each piece whole UTF-8
        joined += sp.text;
    }
    CHECK(joined == longWord);
}
