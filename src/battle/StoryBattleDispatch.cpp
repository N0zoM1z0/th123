#include "battle/BattleManagerStory.hpp"
#include "battle/BattleController.hpp"
#include "battle/BattleInputReady.hpp"
#include "input/InputManager.hpp"
#include "ui/MenuBattle.hpp"
#include "ui/UiSelectionState.hpp"

namespace th123 {

bool __cdecl is_menu_initial_press(unsigned char, bool, bool, bool);
struct MenuInput;
MenuInput *get_combined_menu_input();

int CBattleManagerStory::slot_0c()
{
    int frame_count = 1;
    if (has_ui_selection_state_changed())
        return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(this) + 0x84);
    if (is_menu_initial_press(static_cast<unsigned char>(1), false, false, false)) {
        if (get_session_setup_option() == 2)
            return 2;
        dispatch_indexed_event(0x29);
        install_menu_object(new CMenuBattle(reinterpret_cast<BattleController *>(this)));
        return 0;
    }
    if (get_session_setup_option() == 2) {
        while (!reinterpret_cast<BattleInputReadyView *>(get_player2_input())->is_ready_4712b0()) {
            if (reinterpret_cast<CInputManager *>(get_combined_menu_input())->hold.buttons[1] == 2)
                break;
            if (phase_88 == 0) {
                ++frame_counter_04;
                run_scenario_gate_471590();
            } else if (phase_88 == 6) {
                ++frame_counter_04;
                run_story_pipeline_4717e0();
            } else if (phase_88 == 4) {
                ++frame_counter_04;
                run_interlude_pipeline();
            } else {
                goto select_speed;
            }
        }
        return 2;
select_speed:

        if (reinterpret_cast<CInputManager *>(get_combined_menu_input())->hold.buttons[0])
            frame_count = 0;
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
        case 0: result = run_scenario_gate_471590(); break;
        case 1: result = run_countdown_pipeline_4715d0(); break;
        case 2: result = slot_18(); break;
        case 3: result = run_threshold_pipeline_471670(); break;
        case 4: result = run_interlude_pipeline(); break;
        case 5: result = run_180_300_pipeline_471740(); break;
        case 6: result = run_story_pipeline_4717e0(); break;
        case 7: result = slot_28(); break;
        default: continue;
        }
        if (result)
            return result;
    }
    return 0;
}
}
