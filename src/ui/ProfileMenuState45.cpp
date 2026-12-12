#include "ui/ProfileMenu.hpp"

extern "C" int __cdecl update_profile_confirmation();
extern "C" int __cdecl update_profile_message();
th123::ProfileStringTemporary __cdecl concatenate_profile_string(
    const th123::MenuString28 &value,
    const char *suffix);

namespace th123 {

bool CProfileMenu::update_state_four()
{
    switch (substate_7f4) {
    case 0:
        guides_a54[4].visible = true;
        switch (select_profile(reinterpret_cast<MenuString28 *>(&string_9c8),
            reinterpret_cast<MenuString28 *>(&string_9e4))) {
        case 1:
            reinterpret_cast<MenuString28 *>(&string_a38)->assign(
                concatenate_profile_string(
                    *reinterpret_cast<MenuString28 *>(&string_9e4),
                    "\x20\x82\xf0\x83\x52\x83\x73\x81\x5b\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81\x48"));
            show_profile_message(string_a38.c_str(), 0);
            substate_7f4 = 3;
            return true;
        case 2:
            state_7f0 = 0;
            return true;
        }
        break;
    case 1:
    case 2:
        guides_a54[2].visible = true;
        if (update_profile_confirmation() != 0)
            substate_7f4 = 0;
        break;
    case 3:
        guides_a54[3].visible = true;
        switch (update_profile_message()) {
        case 2:
        case 4:
            substate_7f4 = 0;
            break;
        case 3:
            substate_7f4 = commit_state_four() ? 1 : 2;
            break;
        default:
            return true;
        }
        break;
    }
    return true;
}

bool CProfileMenu::update_state_five()
{
    switch (substate_7f4) {
    case 0:
        guides_a54[4].visible = true;
        switch (select_profile(reinterpret_cast<MenuString28 *>(&string_9c8),
            reinterpret_cast<MenuString28 *>(&string_9e4))) {
        case 1:
            reinterpret_cast<MenuString28 *>(&string_a38)->assign(
                concatenate_profile_string(
                    *reinterpret_cast<MenuString28 *>(&string_9e4),
                    "\x20\x82\xf0\x8d\xed\x8f\x9c\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81\x48"));
            show_profile_message(string_a38.c_str(), 0);
            substate_7f4 = 3;
            return true;
        case 2:
            state_7f0 = 0;
            return true;
        }
        break;
    case 1:
    case 2:
        guides_a54[2].visible = true;
        if (update_profile_confirmation() != 0)
            substate_7f4 = 0;
        break;
    case 3:
        guides_a54[3].visible = true;
        switch (update_profile_message()) {
        case 2:
        case 4:
            substate_7f4 = 0;
            break;
        case 3:
            substate_7f4 = commit_state_five() ? 1 : 2;
            break;
        default:
            return true;
        }
        break;
    }
    return true;
}

} // namespace th123
