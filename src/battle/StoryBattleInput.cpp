#include "battle/BattleManagerStory.hpp"
#include "battle/FighterNativeInput.hpp"
#include "battle/BattleController.hpp"
#include "ui/MenuBattle.hpp"
#include "ui/MenuPractice.hpp"

namespace th123 {

extern PracticeBattleSettingsView *g_practice_settings;
struct CNetworkBase;
CNetworkBase *get_network_session();
void __fastcall reset_fighter_fields_6bc_728(void *context);
void __fastcall reset_fighter_fields_6b4_728(void *context);

void CBattleManagerStory::pre_reset_slot_40()
{
    if (get_session_setup_option() == 2)
        get_player2_input()->publish_synchronized_control_bits_427ac0();
    reinterpret_cast<NativeScriptedInputView *>(fighter_0c)->update_scripted_input();
    reinterpret_cast<NativeScriptedInputView *>(fighter_10)->update_scripted_input();
    if (!get_network_session() && get_session_setup_option() != 2) {
        NativeScriptedInputView **fighter = reinterpret_cast<NativeScriptedInputView **>(&fighter_0c);
        int count = 2;
        do {
            PracticeInputLink *link = (*fighter)->link_750;
            if (link && link->input_00->hold.buttons[6] == 1) {
                dispatch_indexed_event(0x29);
                install_menu_object(new CMenuBattle(reinterpret_cast<BattleController *>(this)));
            }
            ++fighter;
        } while (--count);
    }
    reinterpret_cast<PracticeInputState *>(g_practice_settings)->update_local_practice_battle_controls_427190();
    if (get_session_setup_option() == 1)
        get_player2_input()->collect_battle_control_bits_42a560();

    if (phase_88 == 2 || phase_88 == 3)
        return;
    if (phase_88 != 1)
        reset_fighter_fields_6bc_728(this);
    else
        reset_fighter_fields_6b4_728(this);
}

} // namespace th123
