#include "battle/CollisionPhaseRuntime.hpp"
#include "battle/BattleManagerStory.hpp"
#include "battle/BattleController.hpp"
#include "battle/NativeTransitionFighter.hpp"
#include "battle/NativeBattlePhaseBlock.hpp"
#include "battle/PostSequenceTransition.hpp"
#include "battle/ScenarioTransition.hpp"
#include "config/ScoreArcadeRewards.hpp"
#include "ui/MenuEnd.hpp"
#include "ui/MenuContinue.hpp"
#include <windows.h>

namespace th123 {
unsigned char __cdecl start_async_engine_scene_load(int request);
extern unsigned char g_battle_transition_mode;

#define FIRST reinterpret_cast<NativeTransitionFighter *>(fighter_0c)
#define SECOND reinterpret_cast<NativeTransitionFighter *>(fighter_10)
#define STORY reinterpret_cast<NativeBattlePhaseBlock *>(g_battle_phase_block)
#define LABEL reinterpret_cast<ScenarioTransitionView *>(g_battle_phase_block)
#define INFO reinterpret_cast<PostSequenceTransitionView *>(info_8c)

void CBattleManagerStory::transition_slot_34(int phase)
{
    phase_88 = phase;
    switch (phase) {
    case 0:
        outcome_band_94 = 0;
        tally_second_98 = 0;
        tally_third_9c = 0;
        outcome_latched_91 = 0;
        reinterpret_cast<collision_phase::PhaseFighter *>(fighter_0c)->accumulated_hit_quantity_188 = 0;
        break;
    case 1:
        FIRST->reset_round_counters();
        SECOND->reset_round_counters();
        INFO->publish_transition_effect_46e040(13);
        INFO->publish_transition_effect_at_46e130(480.0f);
        break;
    case 2:
        FIRST->round_complete_577 = 0;
        SECOND->round_complete_577 = 0;
        break;
    case 3:
        FIRST->round_complete_577 = FIRST->terminal_pending_574 == 0;
        SECOND->round_complete_577 = SECOND->terminal_pending_574 == 0;
        if (SECOND->terminal_pending_574) {
            switch (mode_90) {
            case 0: case 3: INFO->publish_transition_effect_46e040(22); break;
            case 1: case 4: INFO->publish_transition_effect_46e040(18); break;
            case 2: case 5: INFO->publish_transition_effect_46e040(17); break;
            }
        } else if (FIRST->terminal_pending_574) {
            mode_90 = 0;
            INFO->publish_transition_effect_46e040(22);
        }
        break;
    case 4: {
        FIRST->round_complete_577 = FIRST->terminal_pending_574 == 0;
        SECOND->round_complete_577 = SECOND->terminal_pending_574 == 0;
        char label[64];
        wsprintfA(label,"Intermission%d",mode_90);
        LABEL->dispatch_owned_string_458e80(label);
        INFO->publish_transition_effect_46e040(18);
        break;
    }
    case 5:
        if (FIRST->terminal_finalize_576) {
            if (FIRST->terminal_pending_574 == 3) {
                if (g_battle_phase_block) {
                    if (STORY->page_index_8e8 < STORY->story_character_8e9)
                        start_async_engine_scene_load(4);
                    else
                        reinterpret_cast<ScoreArcadeView *>(get_score_data())->unlock_deck_cards(FIRST->character_key_34c,&FIRST->cards_5fc);
                }
            } else
                reinterpret_cast<ScoreArcadeView *>(get_score_data())->unlock_deck_cards(FIRST->character_key_34c,&FIRST->cards_5fc);
            INFO->publish_transition_effect_46e040(17);
        } else {
            if (g_battle_phase_block) {
                if (STORY->page_index_8e8 >= STORY->story_character_8e9)
                    reinterpret_cast<ScoreArcadeView *>(get_score_data())->unlock_deck_cards(FIRST->character_key_34c,&FIRST->cards_5fc);
                else
                    start_async_engine_scene_load(4);
            }
            if (SECOND->terminal_pending_574 != 3)
                INFO->publish_transition_effect_46e040(17);
        }
        break;
    case 6:
        if (FIRST->terminal_finalize_576) {
            if (FIRST->terminal_pending_574 == 3)
                LABEL->dispatch_owned_string_458e80("Timeout");
            else if (g_battle_transition_mode == 6)
                transition_slot_34(7);
            else
                LABEL->dispatch_owned_string_458e80("Lose");
        } else {
            if (SECOND->terminal_pending_574 == 3)
                LABEL->dispatch_owned_string_458e80("Timeout");
            else
                LABEL->dispatch_owned_string_458e80("Win");
        }
        break;
    case 7: {
        void *menu;
        if (continue_count_a0 > 0)
            menu = new CMenuContinue(this);
        else
            menu = new CMenuEnd(this);
        install_menu_object(menu);
        break;
    }
    }
    frame_counter_04 = 0;
}
}
