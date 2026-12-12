#include "BattleManagerArcade.hpp"
#include "battle/NativeFighterSlotContext.hpp"
#include "ui/SceneTransitionState.hpp"
#include "audio/BgmTransition.hpp"
#include "battle/PostSequenceTransition.hpp"
#include "config/ScoreArcadeRewards.hpp"
#include "ui/MenuEnd.hpp"
#include <deque>

extern "C" __declspec(dllimport) int __cdecl wsprintfA(char *,const char *,...);
extern "C" void __cdecl load_bgm_source(const char *);

extern template std::list<int>::iterator std::list<int>::erase(std::list<int>::iterator);

namespace th123 {
struct ArcadeFighterView {
    unsigned char observed_prefix_000[0x34c];
    int character_key_34c;
    unsigned char combat_fields_350[0x223];
    unsigned char terminal_delay_573,terminal_pending_574,terminal_secondary_575,terminal_finalize_576;
    unsigned char resource_fields_577[0x85];
    std::deque<short> cards_5fc;
};
struct BattleObjectManagerResetView { void reset_battle_render_state_and_signal_465f70(); };
struct BattleObjectManager;
extern BattleObjectManager *g_battle_object_manager;
struct BattleAudioSetupView { void set_stage_music_433860(int,int); };
struct ArcadePairSetupView { void initialize_battle_fighter_pair_46a490(); };
void install_menu_object(void *);
struct ArcadeInfoView { unsigned char prefix_000[0x494]; int counter_494; };
struct ArcadeSharedPhaseView {
    void reset_fighter_fields_6b4_728_view();
    void run_post_update_callbacks_view();
};
#define FIRST reinterpret_cast<ArcadeFighterView *>(fighter_0c)
#define SECOND reinterpret_cast<ArcadeFighterView *>(fighter_10)

void CBattleManagerArcade::prepare_arcade_transition()
{
    char path[260];
    MatchSetup *setup=get_match_setup();
    reinterpret_cast<BattleObjectManagerResetView *>(g_battle_object_manager)->reset_battle_render_state_and_signal_465f70();
    reinterpret_cast<BattleAudioSetupView *>(&frame_counter_04)->set_stage_music_433860(setup->stage_04,0);
    wsprintfA(path,"data/bgm/st%02d.ogg",setup->bgm_id_05);
    load_bgm_source(path);
    reinterpret_cast<NativeFighterSlotContext *>(g_fighter_phase_context)->release_slot(1);
    reinterpret_cast<NativeFighterSlotContext *>(g_fighter_phase_context)->swap_slots(1,2);
    terminal_state_904=0;
    reinterpret_cast<ArcadePairSetupView *>(this)->initialize_battle_fighter_pair_46a490();
    ++phase_counter_914;
    opponents_908.erase(opponents_908.begin());
}
int CBattleManagerArcade::run_info_phase_pipeline_472f10()
{
    if (fade_pending_918) {
        if (static_cast<unsigned char>(is_scene_fade_in_progress()) != 0)
            return 0;
        if (get_async_scene_load_request() != 0)
            return 0;
        prepare_arcade_transition();
        start_scene_fade_out(0xff000000u,60);
        fade_pending_918=0;
        return 0;
    }
    pre_reset_slot_40();
    reinterpret_cast<ArcadeSharedPhaseView *>(this)->reset_fighter_fields_6b4_728_view();
    if (reinterpret_cast<ArcadeInfoView *>(g_info_manager)->counter_494 < 30)
        reinterpret_cast<ArcadeInfoView *>(g_info_manager)->counter_494 += 1;
    if (phase_object_8c.status_08() <= 0) {
        if (!opponents_908.empty() && FIRST->terminal_finalize_576 == 0) {
            fade_bgm(1000,0);
            start_scene_fade_in(0xff000000u,60);
            fade_pending_918=1;
        } else {
            transition_slot_34(7);
        }
    }
    run_global_action_owned_phase_view();
    run_global_position_status_timer_phase_view();
    reinterpret_cast<ArcadeSharedPhaseView *>(this)->run_post_update_callbacks_view();
    return 0;
}
// Publish the round result, award the earned cards and enter the results menu.
void CBattleManagerArcade::transition_slot_34(int phase)
{
    phase_88 = phase;
    switch (phase) {
    case 5:
        reinterpret_cast<PostSequenceTransitionView *>(g_info_manager)->publish_transition_effect_46e040(17);
        if (SECOND->terminal_finalize_576 != 0) {
            reinterpret_cast<ScoreArcadeView *>(get_score_data())->unlock_common_character_card(SECOND->character_key_34c);
            if (SECOND->terminal_delay_573 != 0)
                ++wins_91c;
            else
                wins_91c += 2;
            finalize_arcade_round();
        } else {
            reinterpret_cast<ScoreArcadeView *>(get_score_data())->unlock_common_character_card(FIRST->character_key_34c);
        }
        break;
    case 7: {
        ArcadeFighterView *fighter = FIRST;
        reinterpret_cast<ScoreArcadeView *>(get_score_data())->unlock_deck_cards(
            fighter->character_key_34c, &fighter->cards_5fc);
        int awarded = 0;
        if (awarded < wins_91c) {
            do {
                reinterpret_cast<ScoreArcadeView *>(get_score_data())->award_random_card();
                ++awarded;
            } while (awarded < wins_91c);
        }
        CMenuEnd *menu = new CMenuEnd(this);
        install_menu_object(menu);
        frame_counter_04 = 0;
        return;
    }
    default:
        CBattleManager::transition_slot_34(phase);
        break;
    }
    frame_counter_04 = 0;
}
}
