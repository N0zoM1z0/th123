#include "ui/ProfileMenu.hpp"

#include "input/InputManager.hpp"

extern "C" th123::CInputManager *g_active_menu_input;
extern "C" void __cdecl dispatch_indexed_event(unsigned index);
extern "C" bool __cdecl is_menu_initial_press(
    int primary, int modifier_a, int modifier_b, int modifier_c);
extern "C" th123::ProfileMenuController g_profile_menu_controller;

namespace th123 {

bool CProfileMenu::update_primary()
{
    HoldCounters *input = &g_active_menu_input->hold;
    guides_a54[0].visible = true;

    if (cursor_84c.update())
        dispatch_indexed_event(0x27);

    if (input->buttons[0] == 1) {
        dispatch_indexed_event(0x28);
        substate_7f4 = 0;
        switch (cursor_84c.selection) {
        case 0:
            state_7f0 = 2;
            break;
        case 1:
            state_7f0 = 3;
            break;
        case 2:
            state_7f0 = 1;
            label_82c->enabled = true;
            g_profile_menu_controller.set_mode(1);
            break;
        case 3:
            state_7f0 = 4;
            break;
        case 4:
            state_7f0 = 5;
            break;
        case 5:
            state_7f0 = 6;
            break;
        case 6:
            return false;
        }
    } else if (input->buttons[1] == 1 || is_menu_initial_press(1, 0, 0, 0)) {
        dispatch_indexed_event(0x29);
        return false;
    }
    return true;
}

} // namespace th123
