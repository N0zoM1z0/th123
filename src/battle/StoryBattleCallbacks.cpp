#include "battle/BattleManagerStory.hpp"
#include "battle/BattleManagerVirtuals.hpp"
#include "battle/BattleController.hpp"
#include "battle/NativeBattlePhaseBlock.hpp"
#include "battle/NativeTransitionFighter.hpp"
#include "battle/FighterNativeInput.hpp"
#include "battle/FighterCardRuntime.hpp"
#include "config/ScoreArcadeRewards.hpp"

namespace th123 {
void CBattleManagerStory::slot_08()
{
    if (g_battle_phase_block)
        reinterpret_cast<NativeBattlePhaseBlock *>(g_battle_phase_block)->scenario_068.clear_runtime();
}

void CBattleManagerStory::slot_2c(Fighter *fighter)
{
    reinterpret_cast<NativeTransitionFighter *>(fighter)->terminal_pending_574 = 2;
    CollisionContext *context = reinterpret_cast<CollisionContext *>(this);
    if (reinterpret_cast<NativeScriptedInputView *>(fighter)->mode_7cc == 2) {
        if (reinterpret_cast<FighterCardRuntimeView *>(fighter)->resource_level_5e6 > 1)
            context->emit_effect_at_collision_center(64, fighter->facing_104);
        else {
            reinterpret_cast<ScoreArcadeView *>(get_score_data())->award_random_card();
            context->emit_effect_at_collision_center(66, fighter->facing_104);
        }
    } else
        context->emit_effect_at_collision_center(67, fighter->facing_104);
}

void CBattleManagerStory::render()
{
    reinterpret_cast<CBattleManager *>(this)->run_shared_pre_phase_46bf00();
    if (phase_88 == 0 || phase_88 == 6 || phase_88 == 7 || phase_88 == 4)
        g_battle_phase_block->render_scenario();
}
}
