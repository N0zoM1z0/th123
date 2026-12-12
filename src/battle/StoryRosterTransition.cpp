#include "battle/BattleManagerStory.hpp"
#include "battle/BattleController.hpp"
#include "battle/NativeBattlePhaseBlock.hpp"
#include "battle/NativeFighterSlotContext.hpp"
#include "battle/NativeTransitionFighter.hpp"
#include "battle/GlobalBattlePairState.hpp"

namespace th123 {
struct CInfoManagerStoryBindingView {
    void refresh_roster_state_471ec0();
};
struct StoryRosterFighterView {
#define SLOT(n) virtual void slot_##n();
    SLOT(00) SLOT(04) SLOT(08) SLOT(0c) SLOT(10) SLOT(14) SLOT(18) SLOT(1c)
    SLOT(20) SLOT(24) SLOT(28) SLOT(2c) SLOT(30) SLOT(34) SLOT(38) SLOT(3c) SLOT(40)
#undef SLOT
    virtual void reset_round();
};
extern GlobalBattlePairState g_global_battle_setup_state;

void CBattleManagerStory::prepare_match_roster_470060()
{
    if (get_session_setup_option() == 2) {
        signed char page = reinterpret_cast<NativeBattlePhaseBlock *>(g_battle_phase_block)->page_index_8e8;
        MatchSetup *setup = get_match_setup();
        get_player2_input()->load_battle_setup_slot(page, setup);
    } else if (get_session_setup_option() == 1) {
        signed char page = reinterpret_cast<NativeBattlePhaseBlock *>(g_battle_phase_block)->page_index_8e8;
        MatchSetup *setup = get_match_setup();
        get_player2_input()->save_battle_setup_slot(page, setup);
    }
    g_effect_sink->publish_roster_fighter_20(fighter_10);
    reinterpret_cast<NativeFighterSlotContext *>(g_fighter_phase_context)->release_slot(1);
    reinterpret_cast<NativeFighterSlotContext *>(g_fighter_phase_context)->swap_slots(1, 2);
    fighter_10 = reinterpret_cast<Fighter *>(reinterpret_cast<NativeFighterSlotContext *>(g_fighter_phase_context)->get_slot(1));
    if (!reinterpret_cast<NativeFighterSlotContext *>(g_fighter_phase_context)->slot_active(1)) {
        fighter_10->reset_for_roster_45e040(fighter_0c);
        reinterpret_cast<StoryRosterFighterView *>(fighter_10)->reset_round();
        reinterpret_cast<NativeFighterSlotContext *>(g_fighter_phase_context)->activate_slot(1);
    }
    fighter_0c->reset_for_roster_45e040(fighter_10);
    g_global_battle_setup_state.copy_roster_metadata(&fighter_0c->x_ec, &fighter_0c->y_f0, &fighter_10->x_ec, &fighter_10->y_f0);
    frame_counter_04 = 0;
    pending_08 = 0;
    reinterpret_cast<NativeTransitionFighter *>(fighter_0c)->health_184 = reinterpret_cast<NativeTransitionFighter *>(fighter_0c)->max_health_186;
    reinterpret_cast<CInfoManagerStoryBindingView *>(info_8c)->refresh_roster_state_471ec0();
    g_battle_phase_block->advance_scenario_script_page_458d10();
    transition_slot_34(0);
}
}
