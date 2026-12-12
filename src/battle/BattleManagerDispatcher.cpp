#include "battle/BattleManagerVirtuals.hpp"
#include "battle/BattleInputReady.hpp"
#include "input/Input.hpp"
#include "input/InputManager.hpp"
#include "input/InputSelection.hpp"
#include "ui/MenuPractice.hpp"
#include "ui/MenuBattle.hpp"
#include "ui/UiSelectionState.hpp"

namespace th123 {

bool __cdecl is_menu_initial_press(unsigned char, bool, bool, bool);
void __cdecl dispatch_indexed_event(unsigned index);
void __cdecl install_menu_object(void *object);

int CBattleManager::dispatch_battle_state_frame_472b20()
{
    int frame_count = 1;
    if (has_ui_selection_state_changed())
        return reinterpret_cast<PracticeOwnerView *>(this)->menu_state_084;

    if (get_network_session()) {
        if (is_menu_initial_press(1, false, false, false)) {
            dispatch_indexed_event(0x29);
            return 1;
        }
    } else if (is_menu_initial_press(1, false, false, false)) {
        dispatch_indexed_event(0x29);
        if (get_session_setup_option() == 2)
            return 2;
        void *menu;
        if (get_game_mode() == GAME_MODE_PRACTICE)
            menu = new CMenuPractice(reinterpret_cast<PracticeOwnerView *>(this));
        else
            menu = new CMenuBattle(reinterpret_cast<BattleController *>(this));
        install_menu_object(menu);
        return 0;
    }
    if (get_session_setup_option() == 2) {
        if (reinterpret_cast<CInputManager *>(get_combined_menu_input())->hold.buttons[0])
            frame_count = 0;
        if (reinterpret_cast<BattleInputReadyView *>(get_player2_input())->is_ready_4712b0() ||
            is_menu_initial_press(1, false, false, false) ||
            reinterpret_cast<CInputManager *>(get_combined_menu_input())->hold.buttons[1] == 1)
            return 2;
        if (reinterpret_cast<CInputManager *>(get_combined_menu_input())->hold.buttons[2])
            frame_count = 2;
        if (reinterpret_cast<CInputManager *>(get_combined_menu_input())->hold.buttons[3])
            frame_count = 4;
        if (reinterpret_cast<CInputManager *>(get_combined_menu_input())->hold.buttons[4])
            frame_count = 8;
        if (reinterpret_cast<CInputManager *>(get_combined_menu_input())->hold.buttons[5])
            frame_count = 16;
    }
    for (int i = 0; i < frame_count; ++i) {
        ++frame_counter_04;
        int result;
        switch (phase_88) {
        case 0: result = run_pipeline_and_transition_472d80(); break;
        case 1: result = run_reset_pipeline_472dc0(); break;
        case 2: result = run_full_pipeline_471630(); break;
        case 3: result = run_120_frame_pipeline_472e10(); break;
        case 5: result = run_180_frame_pipeline_472ea0(); break;
        case 6: result = run_info_phase_pipeline_472f10(); break;
        case 7: result = constant_one_471920(); break;
        default: continue;
        }
        if (result)
            return result;
    }
    return 0;
}
}
