// tests/ui/HostKeys.h: keys pressed and text typed through FunkGui's HeadlessHost, each followed by the requirement
// that every key was sent (card FG1, 17 Dec). HeadlessHost::keys() skips a key its grammar does not name ("enter",
// "f1", a word such as "Milk", an empty key between two commas) and type() a control character or a malformed byte;
// since 0.29.0 each is counted in log.keysIgnored, which nothing read before, so a rig that mis-named a key typed
// nothing and failed nothing. The UI programs, the shell's and the assistant's include this header.
//
// The grammar is FunkGui's (include/funkgui/panel/HeadlessHost.h, keys()): comma-separated keys, spaces around a key
// ignored; a key is one character (one UTF-8 code point) or one of return tab escape backspace delete space up down
// left right home end pageup pagedown, after any of shift+ cmd+ alt+ ctrl+. type(utf8) sends one key a code point,
// '\n' as Enter, '\t' as Tab and ' ' as Space (the same events keys("return"), "tab" and "space" send).
//
// What neither can say (finding M-4 of docs/handoffs/funkgui-0.29-findings.md): a key's release, a repeat, F1 to
// F12 and Insert. A case that needs one calls Panel::key / Panel::keyUp by hand (FG4's tests/ui/KeyTests.inc); so
// does a case that requires the Panel's answer to a key, which keys() and type() do not return.
#pragma once

#include <funkgui/panel/HeadlessHost.h>

#include <string>
#include <string_view>

namespace tee::test
{
    namespace hostkeys
    {
        inline std::string lost(const char* call, std::string_view what, int was, int now)
        {
            if (now == 0)
                return {};
            return std::string(call) + "(\"" + std::string(what) + "\"): log.keysIgnored is " + std::to_string(now) + " ("
                 + std::to_string(now - was) + " of these keys sent nothing; HeadlessHost's grammar: tests/ui/HostKeys.h)";
        }
    }

    // HeadlessHost::keys(spec), then "" when log.keysIgnored is 0, else what was lost. The requirement is the whole
    // log's, not only this call's: a direct host.keys() earlier in the case that lost a key is caught here too.
    inline std::string pressKeys(funkgui::HeadlessHost& host, const char* spec)
    {
        const int was = host.log.keysIgnored;
        host.keys(spec);
        return hostkeys::lost("keys", spec == nullptr ? std::string_view{} : std::string_view(spec), was, host.log.keysIgnored);
    }

    // HeadlessHost::type(utf8), then the same requirement.
    inline std::string typeText(funkgui::HeadlessHost& host, std::string_view utf8)
    {
        const int was = host.log.keysIgnored;
        host.type(utf8);
        return hostkeys::lost("type", utf8, was, host.log.keysIgnored);
    }
}

// At the caller's line, in a program whose CHECK_MSG(cond, msg) reports a failure and carries on (the three UI
// programs define it alike). A Catch case writes `const std::string why = tee::test::pressKeys(...); INFO(why);
// CHECK(why.empty());`.
#define PRESS_KEYS(host, spec)                                                                                         \
    do                                                                                                                 \
    {                                                                                                                  \
        const std::string hostKeysWhy_ = ::tee::test::pressKeys((host), (spec));                                      \
        CHECK_MSG(hostKeysWhy_.empty(), hostKeysWhy_);                                                                 \
    } while (false)
#define TYPE_TEXT(host, utf8)                                                                                          \
    do                                                                                                                 \
    {                                                                                                                  \
        const std::string hostKeysWhy_ = ::tee::test::typeText((host), (utf8));                                       \
        CHECK_MSG(hostKeysWhy_.empty(), hostKeysWhy_);                                                                 \
    } while (false)
