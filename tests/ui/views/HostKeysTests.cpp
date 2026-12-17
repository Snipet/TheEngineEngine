// tests/ui/views/HostKeysTests.cpp: the requirement every rig's PRESS_KEYS and TYPE_TEXT makes (tests/ui/HostKeys.h,
// card FG1) bites: a key HeadlessHost's grammar does not name, or a character type() does not send, is reported, and
// the report stands for the rest of the host's life (the requirement is log.keysIgnored == 0, not "this call lost
// none"). The keys FunkGui 0.29.0 added and HeadlessHost cannot name (finding M-4: F1 to F12, Insert) are among them.
#include "ViewKit.h"

#include "kit/widgets/Board.h"

namespace tee::test::views
{
    namespace
    {
        // What pressKeys / typeText say on a fresh host over an empty board ("" : every key sent).
        std::string pressed(const char* spec)
        {
            tee::ui::Board board{ 200, 100 };
            funkgui::HeadlessHost host{ board, 0, 1.0f };
            return pressKeys(host, spec);
        }
        std::string typed(std::string_view utf8)
        {
            tee::ui::Board board{ 200, 100 };
            funkgui::HeadlessHost host{ board, 0, 1.0f };
            return typeText(host, utf8);
        }
    }

    VIEW_TEST(testHostKeysMisnamed, "keys.misnamed")
    {
        // Named as FunkGui names them: nothing to report.
        for (const char* spec : { "return", "tab,shift+tab", "cmd+a, backspace", "ctrl+f,b,o", "pageup,pagedown,home,end",
                                  "\xC3\xA9", "space,delete,escape,up,down,left,right" })
            CHECK_MSG(pressed(spec).empty(), std::string(spec) + ": " + pressed(spec));
        CHECK_MSG(typed("Hot V8\n\t").empty(), typed("Hot V8\n\t"));
        CHECK_MSG(typed("\xC3\xA9\xC2\xB0\xE2\x86\x92\xCE\xBB").empty(), typed("\xC3\xA9\xC2\xB0\xE2\x86\x92\xCE\xBB"));
        // Mis-named: each reported, with the spec. "enter" is this repository's old helper's word (FunkGui's is
        // "return"); a word is not a key; an empty key between two commas; F1 and Insert (M-4).
        for (const char* spec : { "enter", "Milk", "a,,b", "f1", "F12", "insert", "shift+enter" })
        {
            const std::string why = pressed(spec);
            CHECK_MSG(!why.empty() && why.find(spec) != std::string::npos, std::string(spec) + " was not reported: '" + why + "'");
        }
        // type(): a carriage return, another control character, a malformed byte: reported.
        for (const std::string_view bad : { std::string_view("a\rb"), std::string_view("\x01"), std::string_view("\xC3") })
            CHECK_MSG(!typed(bad).empty(), "type() of a control character or a malformed byte was not reported");
        // The report stands: after one key lost, a good key on the same host still reports (log.keysIgnored is 1).
        {
            tee::ui::Board board{ 200, 100 };
            funkgui::HeadlessHost host{ board, 0, 1.0f };
            CHECK(!pressKeys(host, "enter").empty() && host.log.keysIgnored == 1);
            const std::string after = pressKeys(host, "return");
            CHECK_MSG(!after.empty() && host.log.keysIgnored == 1, "a good key after a lost one: '" + after + "'");
            CHECK(!typeText(host, "x").empty());
        }
        return 0;
    }
}
