#include "ui/ContinueOwnerRuntime.hpp"
#include "battle/BattleController.hpp"
#include "battle/NativeBattlePhaseBlock.hpp"
#include "battle/NativeTransitionFighter.hpp"
#include "battle/GlobalBattlePairState.hpp"
#include "battle/SharedEventState.hpp"
#include "battle/Collision.hpp"
#include "battle/ScenarioTransition.hpp"
#include "config/ScoreData.hpp"
#include <string.h>

extern float stage_surface_heights[0x500];

namespace th123 {
void set_session_setup_option(unsigned);
extern GlobalBattlePairState g_global_battle_setup_state;
extern unsigned g_frame_counter;

struct RoundResetFighterView {
#define SLOT(n) virtual void slot_##n();
    SLOT(00) SLOT(04) SLOT(08) SLOT(0c) SLOT(10) SLOT(14) SLOT(18) SLOT(1c)
    SLOT(20) SLOT(24) SLOT(28) SLOT(2c) SLOT(30) SLOT(34) SLOT(38) SLOT(3c) SLOT(40)
#undef SLOT
    virtual void reset_round();
};
struct RoundPostVirtual {
    virtual void slot_00();
    virtual void slot_04();
    virtual void slot_08();
    virtual void bind_fighters();
};

void ContinueOwnerRuntimeView::reset_battle_round_471180()
{
    set_session_setup_option(0);
    reinterpret_cast<RoundResetFighterView *>(fighter_0c)->reset_round();
    reinterpret_cast<RoundResetFighterView *>(fighter_10)->reset_round();
    g_global_battle_setup_state.update_second();
    reinterpret_cast<SharedEventState *>(&g_global_battle_setup_state)->synchronize_targets();

    reinterpret_cast<NativeBattlePhaseBlock *>(g_battle_phase_block)->reset_round_runtime();

    g_effect_sink->unknown_10();
    reinterpret_cast<CollisionContext *>(this)->reset_collision_extents();
    end_pending_84 = 0;
    g_frame_counter = 0;
    frame_04 = 0;
    field_08 = 0;
    get_score_data()->clear_record_keys();
    memset(stage_surface_heights,0,sizeof(stage_surface_heights));
    post_8c->bind_fighters();
    reinterpret_cast<NativeTransitionFighter *>(fighter_0c)->terminal_delay_573 = 3;
    if (reinterpret_cast<ScenarioTransitionView *>(g_battle_phase_block)->dispatch_owned_string_458e80("Continue")) {
        while (g_battle_phase_block->run_scenario_step()) {}
    }
    dispatch34(1);
}
}
