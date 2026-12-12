#include "battle/BattleManagerVirtuals.hpp"
#include "battle/FighterNativeInput.hpp"
#include "battle/BattleController.hpp"
#include "ui/MenuPractice.hpp"
#include "ui/MenuBattle.hpp"
#include "input/InputManager.hpp"
#include <deque>

extern template short &std::deque<short>::operator[](std::deque<short>::size_type);
extern template void std::deque<short>::push_back(const short &);
namespace th123 {

extern PracticeBattleSettingsView *g_practice_settings;
struct CNetworkBase;
CNetworkBase *get_network_session();
bool __cdecl is_menu_initial_press(unsigned char,bool,bool,bool);
void __cdecl set_menu_input_state(unsigned char,bool);

#define PRACTICE reinterpret_cast<PracticeInputState *>(g_practice_settings)
#define FIRST reinterpret_cast<NativeScriptedInputView *>(fighter_0c)
#define SECOND reinterpret_cast<NativeScriptedInputView *>(fighter_10)

// Native practice/replay input handling. The last record-word packing
// sequence still has a code-generation mismatch; not an exact owner.
void CBattleManager::pre_reset_slot_40()
{
    if (get_session_setup_option() == 2)
        get_player2_input()->publish_synchronized_control_bits_427ac0();
    if (get_game_mode() == GAME_MODE_PRACTICE &&
            PRACTICE->practice_mode_34 == 3 &&
            PRACTICE->record_mode_10 == 2 && SECOND->link_750 &&
            !PRACTICE->recording_18.empty()) {
        if (PRACTICE->playback_position_14 >= PRACTICE->recording_18.size())
            PRACTICE->playback_position_14 = 0;
        unsigned short bits = PRACTICE->recording_18[PRACTICE->playback_position_14];
        CInputManagerEx *input = SECOND->link_750->input_00;
        input->injected_mask = bits;
        set_menu_input_state(60, (bits & 0x4000) > 0);
        set_menu_input_state(61, (bits & 0x2000) > 0);
        ++PRACTICE->playback_position_14;
    }
    FIRST->update_scripted_input();
    SECOND->update_scripted_input();
    if (!get_network_session() && get_session_setup_option()!=2) {
        NativeScriptedInputView **fighter = reinterpret_cast<NativeScriptedInputView **>(&fighter_0c);
        int count = 2;
        do {
            PracticeInputLink *link = (*fighter)->link_750;
            if (link && link->input_00->hold.buttons[6]==1) {
                dispatch_indexed_event(0x29);
                void *menu;
                if (get_game_mode()==GAME_MODE_PRACTICE)
                    menu = new CMenuPractice(reinterpret_cast<PracticeOwnerView *>(this));
                else
                    menu = new CMenuBattle(reinterpret_cast<BattleController *>(this));
                install_menu_object(menu);
            }
            ++fighter;
        } while (--count != 0);
    }
    PRACTICE->update_local_practice_battle_controls_427190();
    if (get_session_setup_option() == 1)
        get_player2_input()->collect_battle_control_bits_42a560();

    if (get_game_mode()==GAME_MODE_PRACTICE &&
        PRACTICE->practice_mode_34==3 && PRACTICE->record_mode_10==1 && SECOND->link_750) {
        unsigned char first = is_menu_initial_press(static_cast<unsigned char>(60),false,false,false);
        unsigned char second = is_menu_initial_press(static_cast<unsigned char>(61),false,false,false);
        unsigned short bits = (static_cast<unsigned short>(first)<<14) | (static_cast<unsigned short>(second)<<13);
        PRACTICE->recording_18.push_back(SECOND->link_750->input_00->resolved_mask | bits);
    }
}
}
