#include "battle/BattleManagerStory.hpp"
#include "battle/BattleController.hpp"
#include "battle/NativeBattlePhaseBlock.hpp"
#include "battle/NativeTransitionFighter.hpp"
#include "battle/FighterCardRuntime.hpp"
#include "battle/CollisionPhaseRuntime.hpp"
#include "battle/InfoManagerResources.hpp"
#include "battle/ScenarioTransition.hpp"
#include "config/ScoreArcadeRewards.hpp"

namespace th123 {

#define FIRST reinterpret_cast<NativeTransitionFighter *>(fighter_0c)
#define SECOND reinterpret_cast<NativeTransitionFighter *>(fighter_10)
#define CARD reinterpret_cast<FighterCardRuntimeView *>(fighter_10)
#define STORY reinterpret_cast<NativeBattlePhaseBlock *>(g_battle_phase_block)
#define DAMAGE reinterpret_cast<collision_phase::PhaseFighter *>(fighter_0c)->accumulated_hit_quantity_188

void CBattleManagerStory::slot_30()
{
    bool delay = false;
    if (FIRST->terminal_pending_574) {
        outcome_latched_91 = 1;
        if (FIRST->terminal_delay_573 <= 0) {
            FIRST->terminal_finalize_576 = 1;
            CARD->select_front_card(0);
            CARD->statistic_candidate_6ec = -1;
            if (g_battle_phase_block) {
                mode_90 = static_cast<signed char>(
                    reinterpret_cast<ScenarioTransitionView *>(g_battle_phase_block)->consume_transition_code_458d90());
                if (mode_90 == 3 || mode_90 == 4 || mode_90 == 5)
                    FIRST->terminal_pending_574 = 3;
                reinterpret_cast<ScoreArcadeView *>(get_score_data())->unlock_common_character_card(FIRST->character_key_34c);
            }
            transition_slot_34(5);
            return;
        }
        --FIRST->terminal_delay_573;
        delay = true;
    }
    if (SECOND->terminal_pending_574) {
        if (CARD->post_advance_value_6f0 > 0) {
            if (!CARD->story_statistic_pending_6f5 || outcome_latched_91) {
                CARD->story_statistic_pending_6f5 = 0;
                --tally_third_9c;
            }
            if (CARD->statistic_candidate_6ec == 0)
                --tally_second_98;
        }
        outcome_latched_91 = 0;
        if (SECOND->terminal_pending_574 == 3) {
            if (DAMAGE > 5000)
                outcome_band_94 = -3;
            else if (DAMAGE > 2500)
                outcome_band_94 = -2;
            else if (DAMAGE > 0)
                outcome_band_94 = -1;
            if (g_battle_phase_block)
                STORY->scenario_068.result_3a0.add_nonnegative(outcome_band_94, tally_second_98, tally_third_9c);
            transition_slot_34(5);
            return;
        }
        if (CARD->advance_story_card()) {
            mode_90 = static_cast<signed char>(reinterpret_cast<ScenarioTransitionView *>(g_battle_phase_block)->consume_transition_code_458d90());
            if (mode_90 >= 10) {
                transition_slot_34(4);
                reinterpret_cast<InfoManagerResourceView *>(info_8c)->bind_story_values_471d00();
                return;
            }
            reinterpret_cast<InfoManagerResourceView *>(info_8c)->bind_story_values_471d00();
            delay = true;
            goto transition_if_delayed;
        }
        if (DAMAGE > 5000)
            outcome_band_94 = -3;
        else if (DAMAGE > 2500)
            outcome_band_94 = -2;
        else if (DAMAGE > 0)
            outcome_band_94 = -1;
        SECOND->terminal_finalize_576 = 1;
        if (g_battle_phase_block)
            STORY->scenario_068.result_3a0.add_nonnegative(outcome_band_94, tally_second_98, tally_third_9c);
        FIRST->terminal_pending_574 = 0;
        FIRST->terminal_finalize_576 = 0;
        reinterpret_cast<ScoreArcadeView *>(get_score_data())->unlock_common_character_card(SECOND->character_key_34c);
        transition_slot_34(5);
        return;
    }
transition_if_delayed:
    if (delay)
        transition_slot_34(3);
}
}
