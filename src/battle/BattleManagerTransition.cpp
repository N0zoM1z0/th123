#include "battle/BattleManagerVirtuals.hpp"
#include "battle/NativeTransitionFighter.hpp"
#include "battle/PostSequenceTransition.hpp"
#include "config/ScoreArcadeRewards.hpp"
#include "ui/MenuEnd.hpp"

namespace th123 {

struct NativeTransitionState {
    unsigned char prefix_000[0x904];
    signed char round_904;
};

void install_menu_object(void *);

#define FIRST reinterpret_cast<NativeTransitionFighter *>(fighter_0c)
#define SECOND reinterpret_cast<NativeTransitionFighter *>(fighter_10)
#define ROUND reinterpret_cast<NativeTransitionState *>(this)->round_904
#define INFO reinterpret_cast<PostSequenceTransitionView *>(g_info_manager)

// Native phase transition, including the distinct two-player reward paths.
void CBattleManager::transition_slot_34(int phase)
{
    phase_88 = phase;
    switch (phase) {
    case 1:
        FIRST->reset_round_counters();
        SECOND->reset_round_counters();
        INFO->publish_transition_effect_46e040(ROUND + 10);
        if (ROUND == 0)
            INFO->publish_transition_effect_at_46e130(390.0f);
        FIRST->health_184 = FIRST->max_health_186;
        SECOND->health_184 = SECOND->max_health_186;
        break;
    case 2:
        FIRST->round_complete_577 = 0;
        SECOND->round_complete_577 = 0;
        break;
    case 3:
        FIRST->round_complete_577 = FIRST->terminal_pending_574 == 0;
        SECOND->round_complete_577 = SECOND->terminal_pending_574 == 0;
        INFO->publish_transition_effect_46e040(16);
        break;
    case 5:
        if (FIRST->terminal_delay_573 >= 2)
            FIRST->round_complete_577 = FIRST->terminal_pending_574 == 0;
        if (SECOND->terminal_delay_573 >= 2)
            SECOND->round_complete_577 = SECOND->terminal_pending_574 == 0;
        INFO->publish_transition_effect_46e040(17);
        break;
    case 6:
        if (FIRST->terminal_finalize_576 != 0)
            reinterpret_cast<ScoreArcadeView *>(get_score_data())->unlock_common_character_card(FIRST->character_key_34c);
        if (SECOND->terminal_finalize_576 != 0)
            reinterpret_cast<ScoreArcadeView *>(get_score_data())->unlock_common_character_card(SECOND->character_key_34c);
        switch (get_game_mode()) {
        case 2:
        case 4:
            {
                NativeTransitionFighter *f = FIRST;
                reinterpret_cast<ScoreArcadeView *>(get_score_data())->unlock_deck_cards(
                    f->character_key_34c, &f->cards_5fc);
            }
            {
                NativeTransitionFighter *f = SECOND;
                reinterpret_cast<ScoreArcadeView *>(get_score_data())->unlock_secondary_deck_cards(
                    f->character_key_34c, &f->cards_5fc);
            }
            break;
        case 3:
            {
                NativeTransitionFighter *f = FIRST;
                reinterpret_cast<ScoreArcadeView *>(get_score_data())->unlock_deck_cards(
                    f->character_key_34c, &f->cards_5fc);
            }
            {
                NativeTransitionFighter *f = SECOND;
                reinterpret_cast<ScoreArcadeView *>(get_score_data())->unlock_deck_cards(
                    f->character_key_34c, &f->cards_5fc);
            }
            break;
        case 5:
            {
                NativeTransitionFighter *f = FIRST;
                reinterpret_cast<ScoreArcadeView *>(get_score_data())->unlock_secondary_deck_cards(
                    f->character_key_34c, &f->cards_5fc);
            }
            {
                NativeTransitionFighter *f = SECOND;
                reinterpret_cast<ScoreArcadeView *>(get_score_data())->unlock_deck_cards(
                    f->character_key_34c, &f->cards_5fc);
            }
            break;
        }
        run_transition_phase_5_4724e0();
        break;
    case 7:
        install_menu_object(new CMenuEnd(this));
        break;
    }
    frame_counter_04 = 0;
}
}
