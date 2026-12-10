// docs/plan/accessibility/spike_sdl_accesskit.cpp: the spike of docs/plan/accessibility.md section 5 (route (a)'s
// smallest form). NOT BUILT BY THIS PROJECT: no CMake names it. It shows what a bridge in FunkGui's DesktopHost would do:
// an SDL3 window, three of FunkGui's A11yItems (a button, a slider, a read-only readout) mapped to AccessKit nodes under
// a window node, the tree given to AccessKit's adapter, and an assistive technology's actions (press, set a value,
// focus) carried back to the main thread as an SDL user event, where they would call Panel::a11yAction.
//
// What ran (the page says it fully): this file compiled with -fsyntax-only against accesskit-c 0.24.0's checked-in
// header, SDL 3.4.20's headers and FunkGui 0.28.0's A11yItem.h. Building accesskit-c itself (cargo) and linking were
// not run in the container, so nothing here was run or read back over AT-SPI.
//
//   c++ -std=c++20 -fsyntax-only -I<accesskit-c>/include -I<sdl3>/include -I<funkgui>/include spike_sdl_accesskit.cpp
#include <accesskit.h>
#include <SDL3/SDL.h>

#include <funkgui/a11y/A11yItem.h>

#include <cstdint>
#include <cstdio>
#include <mutex>
#include <string>
#include <vector>

namespace
{
    constexpr accesskit_node_id kWindowId = 1;   // the window node; every A11yItem's id is shifted past it

    // The Panel's list, as AppFrame::accessibility gives it (logical px). Three items, as the lead asked.
    std::vector<funkgui::A11yItem> panelItems()
    {
        std::vector<funkgui::A11yItem> v(3);
        v[0].id = 16778176;
        v[0].role = funkgui::A11yRole::button;
        v[0].title = "ENGINE";
        v[0].bounds = { 8, 98, 96, 30 };
        v[1].id = 553648198;
        v[1].role = funkgui::A11yRole::slider;
        v[1].title = "Cylinders";
        v[1].value = "8";
        v[1].v = 8;
        v[1].lo = 1;
        v[1].hi = 16;
        v[1].step = 1;
        v[1].bounds = { 940, 402, 340, 42 };
        v[2].id = 16782080;
        v[2].role = funkgui::A11yRole::progressBar;
        v[2].title = "Engine speed";
        v[2].value = "5010 rpm";
        v[2].readOnly = true;
        v[2].bounds = { 188, 734, 424, 54 };
        return v;
    }

    accesskit_role roleOf(const funkgui::A11yItem& it)
    {
        if (it.role == funkgui::a11yrole::group) return ACCESSKIT_ROLE_GROUP;
        if (it.role == funkgui::a11yrole::list) return ACCESSKIT_ROLE_LIST;
        if (it.role == funkgui::a11yrole::editableText) return ACCESSKIT_ROLE_TEXT_INPUT;
        switch (it.role)
        {
            case funkgui::A11yRole::slider: return ACCESSKIT_ROLE_SLIDER;
            case funkgui::A11yRole::toggleButton: return ACCESSKIT_ROLE_CHECK_BOX;
            case funkgui::A11yRole::button: return it.checkable ? ACCESSKIT_ROLE_CHECK_BOX : ACCESSKIT_ROLE_BUTTON;
            case funkgui::A11yRole::radioGroup: return ACCESSKIT_ROLE_RADIO_GROUP;
            case funkgui::A11yRole::radioButton: return ACCESSKIT_ROLE_RADIO_BUTTON;
            case funkgui::A11yRole::comboBox: return ACCESSKIT_ROLE_COMBO_BOX;
            case funkgui::A11yRole::listItem: return ACCESSKIT_ROLE_LIST_ITEM;
            case funkgui::A11yRole::progressBar: return it.readOnly ? ACCESSKIT_ROLE_METER : ACCESSKIT_ROLE_PROGRESS_INDICATOR;
            case funkgui::A11yRole::image: return ACCESSKIT_ROLE_IMAGE;
            case funkgui::A11yRole::staticText:
            default: return ACCESSKIT_ROLE_LABEL;
        }
    }

    struct State
    {
        std::mutex lock;                         // AccessKit's Unix adapter calls its handlers from its own thread
        std::vector<funkgui::A11yItem> items;
        float scale = 1.0f;                      // physical px per logical px (AccessKit's bounds are physical)
        Uint32 actionEvent = 0;
        SDL_WindowID window = 0;
    };

    accesskit_tree_update* buildTree(State& s)
    {
        accesskit_node* root = accesskit_node_new(ACCESSKIT_ROLE_WINDOW);
        accesskit_node_set_label(root, "TheEngineEngine");
        for (const funkgui::A11yItem& it : s.items)
            if (it.parent == 0)
                accesskit_node_push_child(root, kWindowId + it.id);
        accesskit_tree_update* u = accesskit_tree_update_with_capacity_and_focus(s.items.size() + 1, kWindowId);
        accesskit_tree_update_set_tree_info(u, accesskit_tree_info_new(kWindowId));
        accesskit_tree_update_push_node(u, kWindowId, root);
        for (const funkgui::A11yItem& it : s.items)
        {
            accesskit_node* n = accesskit_node_new(roleOf(it));
            accesskit_node_set_label(n, it.title.c_str());
            if (!it.help.empty())
                accesskit_node_set_description(n, it.help.c_str());
            if (!it.value.empty())
                accesskit_node_set_value(n, it.value.c_str());
            const double k = s.scale;
            accesskit_node_set_bounds(n, accesskit_rect_new(it.bounds.x * k, it.bounds.y * k, (it.bounds.x + it.bounds.w) * k,
                                                            (it.bounds.y + it.bounds.h) * k));
            if (it.role == funkgui::A11yRole::slider || it.role == funkgui::A11yRole::progressBar)
            {
                accesskit_node_set_numeric_value(n, it.v);
                accesskit_node_set_min_numeric_value(n, it.lo);
                accesskit_node_set_max_numeric_value(n, it.hi);
                if (it.step > 0)
                    accesskit_node_set_numeric_value_step(n, it.step);
            }
            if (it.checkable)
                accesskit_node_set_toggled(n, it.checked ? ACCESSKIT_TOGGLED_TRUE : ACCESSKIT_TOGGLED_FALSE);
            if (it.readOnly)
                accesskit_node_set_read_only(n);
            if (!it.enabled)
                accesskit_node_set_disabled(n);
            if (!it.readOnly && it.enabled)
            {
                accesskit_node_add_action(n, ACCESSKIT_ACTION_FOCUS);
                if (it.role == funkgui::A11yRole::slider)
                {
                    accesskit_node_add_action(n, ACCESSKIT_ACTION_SET_VALUE);
                    accesskit_node_add_action(n, ACCESSKIT_ACTION_INCREMENT);
                    accesskit_node_add_action(n, ACCESSKIT_ACTION_DECREMENT);
                }
                else
                    accesskit_node_add_action(n, ACCESSKIT_ACTION_CLICK);
            }
            accesskit_tree_update_push_node(u, kWindowId + it.id, n);
        }
        return u;
    }

    accesskit_tree_update* initialTree(void* userdata)
    {
        State& s = *static_cast<State*>(userdata);
        std::lock_guard<std::mutex> g(s.lock);
        return buildTree(s);
    }

    accesskit_tree_update* treeFactory(void* userdata) { return initialTree(userdata); }

    // An assistive technology's request: carried to the main thread, where the host would call
    // Panel::a11yAction(id, press | setValue | increment | decrement | focus, value).
    void onAction(accesskit_action_request* request, void* userdata)
    {
        State& s = *static_cast<State*>(userdata);
        SDL_Event e;
        SDL_zero(e);
        e.type = s.actionEvent;
        e.user.windowID = s.window;
        e.user.code = static_cast<Sint32>(request->action);
        e.user.data1 = reinterpret_cast<void*>(static_cast<uintptr_t>(request->target_node - kWindowId));
        SDL_PushEvent(&e);
        accesskit_action_request_free(request);
    }

    void onDeactivate(void*) {}
}

int main()
{
    if (!SDL_Init(SDL_INIT_VIDEO))
        return 1;
    SDL_Window* window = SDL_CreateWindow("TheEngineEngine (spike)", 1280, 800, SDL_WINDOW_HIGH_PIXEL_DENSITY);
    if (window == nullptr)
        return 1;
    State s;
    s.items = panelItems();
    s.scale = SDL_GetWindowDisplayScale(window);
    s.actionEvent = SDL_RegisterEvents(1);
    s.window = SDL_GetWindowID(window);
#if defined(__linux__)
    accesskit_unix_adapter* adapter = accesskit_unix_adapter_new(initialTree, &s, onAction, &s, onDeactivate, &s);
#endif
    bool running = true;
    while (running)
    {
        SDL_Event e;
        while (SDL_WaitEventTimeout(&e, 100))
        {
            if (e.type == SDL_EVENT_QUIT)
                running = false;
            else if (e.type == s.actionEvent)
                std::printf("action %d on item %u\n", e.user.code,
                            static_cast<unsigned>(reinterpret_cast<uintptr_t>(e.user.data1)));
#if defined(__linux__)
            else if (e.type == SDL_EVENT_WINDOW_FOCUS_GAINED || e.type == SDL_EVENT_WINDOW_FOCUS_LOST)
                accesskit_unix_adapter_update_window_focus_state(adapter, e.type == SDL_EVENT_WINDOW_FOCUS_GAINED);
#endif
        }
#if defined(__linux__)
        // what the host would do on a change of Panel::a11yRevision() (structure) or at <= 10 Hz (values)
        accesskit_unix_adapter_update_if_active(adapter, treeFactory, &s);
#endif
    }
#if defined(__linux__)
    accesskit_unix_adapter_free(adapter);
#endif
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
