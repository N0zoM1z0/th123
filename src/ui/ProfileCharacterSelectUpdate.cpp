#include "ui/ProfileSubmenus.hpp"
#include "ui/ProfileDeckEdit.hpp"
#include "input/InputManager.hpp"
#include "input/Input.hpp"
#include "config/ScoreData.hpp"

extern "C" CInputManager *g_active_menu_input;

namespace th123 {
void __cdecl dispatch_indexed_event(unsigned index);
bool __cdecl is_menu_initial_press(unsigned char key, bool modifier0, bool modifier1, bool modifier2);
void __cdecl install_menu_object(void *object);

bool CProfileCharacterSelect::update()
{
    guide_e64.update();
    CInputManager *input = g_active_menu_input;
    if (input->hold.buttons[0] == 1) {
        dispatch_indexed_event(0x28);
        if (row_e50.selection <= last_full_row_f10) {
            CProfileDeckEdit *menu = new CProfileDeckEdit(player_9c, character_a0, &stand_08);
            install_menu_object(menu);
            return true;
        }
        return false;
    } else if (input->hold.buttons[1] == 1 ||
               is_menu_initial_press(1, false, false, false)) {
        dispatch_indexed_event(0x29);
        return false;
    }
    MenuCursorState *cursor = &column_e3c;
    unsigned char changed = static_cast<unsigned char>(2 * cursor[1].update());
    changed = static_cast<unsigned char>(changed | static_cast<unsigned char>(cursor[0].update()));
    if (changed != 0) {
        dispatch_indexed_event(0x27);
        if (row_e50.selection > last_full_row_f10) {
            column_e3c.selection = 0;
            character_a0 = -1;
            refresh_character_preview();
            return true;
        }
        if (row_e50.selection == last_full_row_f10) {
            int remainder = item_count_f0c % 3;
            if (remainder == 1)
                column_e3c.selection = 0;
            else if (remainder == 2 && column_e3c.selection == 2)
                column_e3c.selection = reinterpret_cast<CInputManager *>(get_combined_menu_input())->hold.horizontal <= 0;
        }
        character_a0 = get_score_data()->secondary_indices_6c[3 * row_e50.selection + column_e3c.selection];
        refresh_character_preview();
    }
    return true;
}
}
