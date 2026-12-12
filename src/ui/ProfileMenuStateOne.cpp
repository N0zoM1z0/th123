#include "ui/ProfileMenu.hpp"
extern "C" th123::ProfileNameList g_profile_name_list;
extern "C" int __cdecl update_profile_confirmation();
extern "C" int __cdecl update_profile_message();
extern template bool std::operator==(const std::string &, const char *);
extern "C" void __cdecl dispatch_indexed_event(unsigned);
th123::ProfileStringTemporary __cdecl concatenate_profile_string(
    const th123::MenuString28 &, const char *);
namespace th123 {
bool CProfileMenu::update_state_one()
{
    switch (substate_7f4) {
    case 0: {
        guides_a54[1].visible = true;
        signed char result = editor_860.update_selection();
        if (result > 0) {
            dispatch_indexed_event(0x28);
            label_82c->enabled = false;
            editor_860.read_profile_name(reinterpret_cast<MenuString28 *>(&string_a1c));
            if (!(string_a1c == "")) {
                reinterpret_cast<MenuString28 *>(&string_a00)->assign(
                    concatenate_profile_string(*reinterpret_cast<MenuString28 *>(&string_a1c), "\x2e\x70\x66"));
                if (g_profile_name_list.contains(reinterpret_cast<MenuString28 *>(&string_a00))) {
                    reinterpret_cast<MenuString28 *>(&string_a38)->assign(
                        concatenate_profile_string(*reinterpret_cast<MenuString28 *>(&string_a1c), "\x20\x82\xc9\x8f\xe3\x8f\x91\x82\xab\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81\x48"));
                    show_profile_message(string_a38.c_str(), 0);
                    substate_7f4 = 3;
                } else {
                    substate_7f4 = commit_state_one() ? 1 : 2;
                }
            } else {
                state_7f0 = 0;
                return true;
            }
        } else if (result < 0) {
            dispatch_indexed_event(0x29);
            label_82c->enabled = false;
            state_7f0 = 0;
            return true;
        }
        break;
    }
    case 1:
    case 2:
        guides_a54[2].visible = true;
        if (update_profile_confirmation() != 0) state_7f0 = 0;
        break;
    case 3:
        guides_a54[3].visible = true;
        switch (update_profile_message()) {
        case 2:
        case 4:
            state_7f0 = 0;
            break;
        case 3:
            substate_7f4 = commit_state_one() ? 1 : 2;
            break;
        }
        break;
    }
    return true;
}
}
